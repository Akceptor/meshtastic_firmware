# Prebuilt firmware

Binaries built from this branch. The suffix records any non-default build flags.

## Contents

### 2.7.26.1b6fd3a — ESP32-WROOM-32U Dual Ra-01 Bridge (868 + 433 MHz)
• ESP32-WROOM-32U: https://s.click.aliexpress.com/e/_c3Q3gJUO
• Ra-01 / Ra-01H: https://s.click.aliexpress.com/e/_c2Qzdr9u

| File | Board | Notes |
|---|---|---|
| `firmware-esp32_ra01_dual-2.7.26.1b6fd3a.factory.bin` | ESP32-WROOM-32U (38-pin DevKit) + 2× Ra-01/Ra-01H (SX127x) | Full image incl. bootloader + partitions. Flash to offset `0x0`. |
| `firmware-esp32_ra01_dual-2.7.26.1b6fd3a.ota.bin` | ESP32-WROOM-32U (38-pin DevKit) + 2× Ra-01/Ra-01H (SX127x) | App only (OTA / app partition). |

Simulcast bridge: the primary SX127x follows `config.lora` (set region to **`EU_868`**) and
the second SX127x is locked to **433.125 MHz**. Both radios receive into the same router and
share the same modem preset (SF/BW/CR/syncWord); every outgoing TX/rebroadcast is sent on both
radios. Fail-closed: if either radio fails to init, both are disabled.

**Power:** both modules are **3.3V only** (never 5V). Add a 10–100 µF decoupling cap near each
module's `3V3`/`GND` so dual TX doesn't brown out the devboard regulator.

| Signal | Radio 1 (868 MHz, primary) | Radio 2 (433 MHz, fixed 433.125 MHz) | DevKit header (USB bottom) |
|---|---|---|---|
| `SCK` | GPIO 18 | GPIO 18 (shared) | Right |
| `MISO` | GPIO 19 | GPIO 19 (shared) | Right |
| `MOSI` | GPIO 23 | GPIO 23 (shared) | Right |
| `NSS / CS` | GPIO 27 | GPIO 17 | R1: Left / R2: Right |
| `RST` | GPIO 14 | GPIO 16 | R1: Left / R2: Right |
| `DIO0` | GPIO 26 | GPIO 32 | Left |
| `DIO1` | GPIO 25 | GPIO 33 | Left |
| `VCC` | 3.3V | 3.3V | Left |
| `GND` | GND | GND | Left / Right |

Built with:

```
pio run -e esp32_ra01_dual
```

Flash:

```
esptool.py --chip esp32 --port <PORT> --baud 460800 \
  write_flash 0x0 firmware-esp32_ra01_dual-2.7.26.1b6fd3a.factory.bin
```

### 2.7.26.3e5952e — BAYCKRC 900/2400 Dual Band Gemini RX

| File | Board | Notes |
|---|---|---|
| `firmware-bayckrc_gemini_rx-2.7.26.3e5952e.ota.bin` | BAYCKRC Dual Band Gemini RX | App only — flash to the non-ExpressLRS slot (`0x10000` or `0x1F0000`) with the ElrsDual web flasher. |
| `firmware-bayckrc_gemini_rx-2.7.26.3e5952e.factory.bin` | BAYCKRC Dual Band Gemini RX | Standalone Meshtastic. Flash to offset `0x0`. **Overwrites ExpressLRS / ElrsDual bootloader.** |

ESP32-PICO-D4 + two LR1121, no external PA. Same gateway behaviour as the BAYCKRC TX: the
primary radio follows your region config, the second is locked to **433.125 MHz** and
simulcasts every TX/RX. If either radio fails to init, both are disabled (LED red).
Same **22 dBm max / avoid 1-14 dBm** TX power rule as the other LR1121 RXes; stock sync word
`0x2b`. LED: blue at boot, green when both radios are up, red on failure.

Verified on hardware: both radios init (`Device 3`, FW 1.1, no TCXO) and RX/TX on EU_868 +
433.125 MHz. The status LED and the I2C-excluded build (fixes an intermittent boot hang in the
I2C scan — default Wire pins are `radio_rst_2` and the NeoPixel) are not yet run on hardware.
The adapter-driven reset doesn't reboot this board: power-cycle after flashing.

Pins: SPI SCK 25 / MISO 33 / MOSI 32; radio 1 NSS 27 / RST 26 / BUSY 36 / DIO1 37; radio 2
NSS 13 / RST 21 / BUSY 39 / DIO1 34; NeoPixel GPIO22; button GPIO0.

Built with:

```
pio run -e bayckrc_gemini_rx
```

### 2.7.26.77fec45 — ESP32 LR1121 RX

| File | Board | Notes |
|---|---|---|
| `firmware-unified_esp32_lr1121_rx-2.7.26.77fec45.factory.bin` | ExpressLRS `UNIFIED_ESP32_LR1121_RX` | Standalone Meshtastic. Full image incl. bootloader + partitions. Flash to offset `0x0`. **Overwrites ExpressLRS / ElrsDual bootloader.** |
| `firmware-unified_esp32_lr1121_rx-2.7.26.77fec45.ota.bin` | ExpressLRS `UNIFIED_ESP32_LR1121_RX` | App only. Flash to a slot offset (`0x10000` or `0x1F0000`) to sit alongside ExpressLRS, or use OTA. |

ESP32 sibling of the C3 RX below: same LR1121 radio, same partition layout, same
transceiver-firmware patch, same **22 dBm max / avoid 1-14 dBm** TX power rule. Stock sync
word `0x2b`. Verified on an ESP32-PICO-D4 board: `LR1121 init success` (device `0xF3`,
FW 1.4). App image is 1.84MB against a 1.875MB slot (~125KB headroom).

Pins: radio SCK 25 / MISO 33 / MOSI 32 / NSS 27 / RST 26 / BUSY 36 / DIO1 37, NeoPixel
GPIO22, button GPIO0 (also the boot strap — holding it at power-on enters download mode).

```
esptool.py --chip esp32 --port /dev/cu.usbserial-0001 --baud 460800 \
  write_flash 0x0 firmware-unified_esp32_lr1121_rx-2.7.26.77fec45.factory.bin
```

Built with:

```
pio run -e unified_esp32_lr1121_rx
```

### 2.7.26.9f12caf (current)

| File | Board | Notes |
|---|---|---|
| `firmware-unified_esp32c3_lr1121_rx-2.7.26.9f12caf.factory.bin` | BAYCKRC C3 900/2400 Dual Band Nano RX | Standalone Meshtastic. Full image incl. bootloader + partitions. Flash to offset `0x0`. **Overwrites the ElrsDual bootloader — do not use for dual-boot.** |
| `firmware-unified_esp32c3_lr1121_rx-2.7.26.9f12caf.ota.bin` | BAYCKRC C3 900/2400 Dual Band Nano RX | App only. Flash to a slot offset (`0x10000` or `0x1F0000`) to sit alongside ExpressLRS, or use OTA. |

Stock Meshtastic sync word `0x2b` — this board is LR1121, so it talks to stock Meshtastic
nodes directly and needs no `sync0x12` override.

**TX power: 22 dBm max, and don't set 1-14 dBm from the app.** RadioLib picks the LR1121's
low-power PA at or below 14 dBm and its high-power PA above, so 14 vs 15 swaps amplifier
rather than stepping 1 dB — a request in the 1-14 range is roughly 8 dB down and transmits
very weakly while receive still works normally. Leave `tx_power` unset (defaults to the
region limit, clamped to 22) or set 22. This matches what ExpressLRS runs on this hardware.
EU_433's 10 dBm regulatory limit unavoidably forces the LP PA.

Built with:

```
pio run -e unified_esp32c3_lr1121_rx
```

## ESP32-C3 LR1121 RX — ElrsDual dual-boot

`board_build.partitions = variants/esp32c3/unified_esp32c3_lr1121_rx/partitions-dual.csv`
matches the layout [ElrsDual](https://github.com/Akceptor/ElrsDual)'s slot-switch bootloader
expects, which is ExpressLRS's own `min_spiffs` layout: `ota_0` @ `0x10000` and `ota_1` @
`0x1F0000`, both 1.875MB, LittleFS 128KB @ `0x3D0000`, and the bootloader's power-cycle
counter sector at `0x3F0000`. **3 rapid power cycles flip slots.**

Keep stock ExpressLRS in one slot and this image in the other:

```
esptool.py --chip esp32c3 --port /dev/cu.usbserial-0001 --baud 460800 \
  write_flash 0x1F0000 firmware-unified_esp32c3_lr1121_rx-2.7.26.9f12caf.ota.bin
```

The ElrsDual bootloader and partition table must already be on the board — flash only the
app image, never the `.factory.bin`, or the slot-switch bootloader is lost.

App image is 1.86MB against a 1.875MB slot: **~17KB of headroom.** Any module added to this
variant will likely need a matching `MESHTASTIC_EXCLUDE_*` to keep fitting.

### The LR1121 transceiver-firmware patch

ExpressLRS flashes Semtech's LR1121 *transceiver* firmware image (type `0xF3`, e.g.
`0xF30104`) into the radio and never restores the factory image. RadioLib's `findChip()`
only accepts the factory device byte `0x03`, so stock Meshtastic reports `LR11x0 init
result -2` (`CHIP_NOT_FOUND`) on every boot on any ex-ExpressLRS LR1121 board — the radio
never comes up at all. `extra_scripts/lr11x0_accept_trx_firmware.py` patches the downloaded
RadioLib copy at build time to also accept `0xF3`. Nothing else differs; the command set is
the same. There is no upstream fix as of RadioLib 7.6.0.

### 2.7.26.59f5439

Dual-OTA layout (two 1.875MB app slots) for use with an external dual-boot bootloader
that keeps the original ExpressLRS firmware in the other slot. See "dual-boot" section
below.

Adds the ExpressLRS Lua menu (same as the Emax: canned Send, Messages, Nodes, Settings — see
`variants/esp32/emax_900_tx_oled/README.md`) over the JR-bay CRSF link on GPIO13. Differences on
this board: no screen, so received messages are kept in RAM only (lost on power-off), the canned
list is the Meshtastic default (Hi/Bye/Yes/No/Ok), and there's no Sync Word / PA Fan setting.

| File | Board | Notes |
|---|---|---|
| `firmware-bayckrc_dual_band-2.7.26.3e5952e.factory.bin` | BAYCKRC Dual Band TX (gateway) | Full image incl. bootloader + partitions. Flash to offset `0x0`. |
| `firmware-bayckrc_dual_band-2.7.26.3e5952e.ota.bin` | BAYCKRC Dual Band TX (gateway) | App only. For OTA, or serial flash to offset `0x10000`. |

3e5952e: LR1120 drive capped at ELRS's external-PA levels (+5 dBm max = 2W point), ELRS default
DIO5-8 RF switch table, second radio CS held high during primary init. Not yet re-verified on
hardware.

Stock Meshtastic sync word `0x2b` (single build). This board has no runtime Sync word setting;
for an `0x12` mesh (see "The sync word trap" below) build it yourself with
`PLATFORMIO_BUILD_FLAGS="-DMESHTASTIC_LORA_SYNCWORD=0x12"`.

Built with:

```
pio run -e bayckrc_dual_band
```

## BAYCKRC dual-band gateway — what "gateway" means here

This build runs both onboard LR1120 radios at once: the primary follows your normal
region/channel config, the second is locked at compile time to **433.125 MHz** and mirrors
the primary's modem preset/power automatically. Every outgoing packet goes out both radios;
incoming packets from either feed the same receive path. There's no phone-app UI for this —
the 433.125 MHz frequency is a compile-time constant (see
`variants/esp32/bayckrc_dual_band/variant.h`), not something you can change without
reflashing.

## BAYCKRC dual-boot with stock ExpressLRS

`board_build.partitions = variants/esp32/bayckrc_dual_band/partitions-dual.csv` splits
flash into two equal 1.875MB `ota_0`/`ota_1` app slots instead of the default single large
partition. The intent: keep the board's original ExpressLRS firmware in one slot and this
Meshtastic build in the other, switched between by an external dual-boot bootloader (not
part of this repo) — not just an in-place-OTA rollback slot like `emax_900_tx_oled`'s.

To fit, this build trims `MESHTASTIC_EXCLUDE_*` modules more aggressively than
`emax_900_tx_oled` (no GPS/sensors/audio, plus `INPUTBROKER`/`CANNEDMESSAGES` since this
board has no display or input hardware) and excludes unused RadioLib radio families
(`SX127X`/`SX128X`/`LR2021` — this board only uses `LR11X0`). App image is ~1.45MB,
comfortably under the 1.875MB slot.

Partition layout (from 59f5439) matches ElrsDual: two 1.875 MB slots, LittleFS 128 KB, and the
slot-switch bootloader's counter sector at `0x3F0000` reserved. Earlier Emax/BAYCKRC images gave
LittleFS 192 KB, overlapping that sector.

### 2.7.26.59f5439

Adds the ExpressLRS Lua menu: plug the module into an EdgeTX handset's JR bay (external RF
= Crossfire, 400k baud) and run the stock ExpressLRS Lua script. It shows **ELRS->Meshtastic**
with a canned-message selector + Send (channel-0 broadcast), the last 5 received messages
(persisted, survive power loss after ~1 min), the node list with per-node details, a Settings
folder (region, preset, slot, TX power, role, BT/WiFi, sync word, fan, reboot, boot ELRS,
shutdown), and a
CRSF Status diagnostics screen on the device (System → press OK → CRSF Status). The sync word
can also be switched at runtime (LoRa screen → OK → Sync Word); the build flag only sets the
default for a fresh device.

| File | Board | Notes |
|---|---|---|
| `firmware-emax_900_tx_oled-2.7.26.59f5439.factory.bin` | Emax 900 OLED TX | Full image incl. bootloader + partitions. Flash to offset `0x0`. |
| `firmware-emax_900_tx_oled-2.7.26.59f5439.ota.bin` | Emax 900 OLED TX | App only. For OTA, or serial flash to offset `0x10000`. |

Stock Meshtastic sync word `0x2b` (single build); switch to `0x12` at runtime from the Lua
Settings folder or the LoRa screen.

Built with:

```
pio run -e emax_900_tx_oled
```

## Radiomaster TX15 internal module

### 2.7.26.81c6d2b — ELRS Lua menu verified on hardware

Meshtastic for the TX15 handset's **internal** ExpressLRS module (ESP32 + LR1121 + external PA),
to run next to ExpressLRS via the ElrsDual slot-switch bootloader.
Design and verification checklist: `docs/radiomaster-tx15-internal-spec.md`. Includes the ExpressLRS
Lua menu (same as the BAYCKRC: RAM-only messages, default canned list) over full-duplex CRSF on
the internal-module UART (GPIO3/1); the module measures EdgeTX's baud itself (ELRS-style autobaud).

| File | Board | Notes |
|---|---|---|
| `firmware-radiomaster_tx15_internal-2.7.26.81c6d2b.ota.bin` | Radiomaster TX15 (internal) | App only — flash to the non-ExpressLRS slot with the ElrsDual web flasher. |
| `firmware-radiomaster_tx15_internal-2.7.26.81c6d2b.factory.bin` | Radiomaster TX15 (internal) | Full image. **Not for dual-boot** — overwrites the bootloader and slot 0. |

- ⚠ **Set EdgeTX's internal module baud rate to 400k** (SYS → Hardware → Internal module). At 1.87M the module locks and answers, but almost none of the Lua's requests reach it and
  the menu never loads (cause in EdgeTX not found yet).
- Stock Meshtastic sync word `0x2b` only: the LR1121 talks to stock nodes directly, so there is no
  `sync0x12` build (and no Sync word setting in the Lua menu on this board).
- **TX power is capped at 20 dBm (100 mW)** until measured on a power meter; the PA table is
  ExpressLRS's nominal one. Raise `LR11X0_PA_MAX_EIRP_DBM` only after measuring.
- **Never use Meshtastic's in-app OTA update** on this board: it writes the inactive slot,
  which is ExpressLRS.
- RSSI reads ~15 dB high (the module has an external LNA).
- The serial console is moved to Serial2 on the backpack debug pins (GPIO18/5) so UART0 is
  free for CRSF; USB-less logs via EdgeTX passthrough are no longer available.

Built with:

```
pio run -e radiomaster_tx15_internal
```

## ESP32 SX12xx dual-radio board, single-radio build

Dual SX1276/RF95 radio footprint (hardware.json pin export), second radio unused — pins
commented out in `variants/esp32/esp32_sx12xx_dual_single/variant.h`. No screen, no GPS.

| File | Board | Notes |
|---|---|---|
| `firmware-esp32_sx12xx_dual_single-2.7.26.75258da.factory.bin` | ESP32 SX12xx Dual (single radio) | Full image incl. bootloader + partitions. Flash to offset `0x0`. |
| `firmware-esp32_sx12xx_dual_single-2.7.26.75258da.ota.bin` | ESP32 SX12xx Dual (single radio) | App only. For OTA, or serial flash to offset `0x10000`. |

Radio init verified on hardware (RF95 init OK) with the reset fix; RX/TX not yet tested.

Built with:

```
pio run -e esp32_sx12xx_dual_single
```

### Radio probe (diagnostic, not firmware)

`radio-probe-esp32_sx12xx_dual.factory.bin` reads the SX127x version register (expect `0x12`) on both
radio slots every 3 s and prints the result at 115200 baud. Source: `tools/radio-probe/`. Flash to
offset `0x0`. Use it to tell an absent or wrong chip from a firmware problem.

## `sync0x12` — read this before switching

Sync word **`0x12`** (Emax runtime setting, or a custom `-DMESHTASTIC_LORA_SYNCWORD=0x12` build)
replaces Meshtastic's default `0x2b`.

**A node on `0x12` cannot talk to any stock Meshtastic device.** Every node in the mesh must
use the same override.

The reason is upstream issue
[meshtastic/firmware#4775](https://github.com/meshtastic/firmware/issues/4775): `0x2b` is
not one of the two sync words Semtech defines, and **LR11xx receivers cannot detect it from
an SX127x transmitter**. Since this board is SX127x, it is unheard by LR1121/LR1110/LR1120
nodes unless both ends use `0x12`. Fixed upstream in 3.0.

## Flashing

Factory image (erases config):

```
esptool.py --chip esp32 --port /dev/cu.usbserial-0001 --baud 460800 \
  write_flash 0x0 firmware-emax_900_tx_oled-2.7.26.59f5439.factory.bin
```

App only (keeps config):

```
esptool.py --chip esp32 --port /dev/cu.usbserial-0001 --baud 460800 \
  write_flash 0x10000 firmware-emax_900_tx_oled-2.7.26.59f5439.ota.bin
```

## PA calibration

The EMAX image carries a measured PA calibration table, not the ExpressLRS
`power_values` labels, which are ~4.4 dB optimistic on this board. See
`variants/esp32/emax_900_tx_oled/README.md`. The low end (below DAC 50) is extrapolated —
this PA cannot go below roughly 17 dBm, so the menu's 10 and 14 dBm entries clamp to that
floor.
