# ESP32-WROOM-32U Dual Ra-01 Bridge (868 + 433 MHz)

Simulcast bridge firmware for a 38-pin **ESP32-WROOM-32U DevKit** with two SX127x radios
(e.g. Ra-01H 868 MHz + Ra-01 433 MHz).

- **Radio 1 (primary, 868 MHz):** follows `config.lora` (set region to **`EU_868`**).
- **Radio 2 (secondary, 433 MHz):** locked to `433.125 MHz` (`BAYCKRC_SECOND_RADIO_FREQ_MHZ`).
- Both radios share the modem preset (SF/BW/CR/syncWord), receive into the same router, and
  simulcast every outgoing TX/rebroadcast.
- Fail-closed: if either radio fails to init, both are disabled.

## Pinout (38-pin DevKit, USB at bottom)

Power both modules from **3.3V** (never 5V). Add a 10–100 µF decoupling cap near each module's
`3V3`/`GND` so dual TX doesn't brown out the regulator.

| Signal | Radio 1 (868 MHz) | Radio 2 (433 MHz) | Header side |
| --- | --- | --- | --- |
| `SCK` | GPIO 18 | GPIO 18 (shared) | Right |
| `MISO` | GPIO 19 | GPIO 19 (shared) | Right |
| `MOSI` | GPIO 23 | GPIO 23 (shared) | Right |
| `NSS / CS` | GPIO 27 | GPIO 17 | R1: Left / R2: Right |
| `RST` | GPIO 14 | GPIO 16 | R1: Left / R2: Right |
| `DIO0` | GPIO 26 | GPIO 32 | Left |
| `DIO1` | GPIO 25 | GPIO 33 | Left |
| `VCC` | 3.3V | 3.3V | Left |
| `GND` | GND | GND | Left / Right |

## Build & flash

```sh
pio run -e esp32_ra01_dual
pio run -e esp32_ra01_dual -t upload --upload-port <PORT>
```

After flashing, check serial at `115200` baud for `RF95 init result 0` on both radios and
`BAYCKRC: second radio (433.125MHz) init success`, then set the node's region to `EU_868`.
