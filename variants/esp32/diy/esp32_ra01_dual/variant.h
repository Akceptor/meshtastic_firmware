// ESP32-WROOM-32U devboard + dual Ra-01/Ra-01H (SX127x/RF95) 868 + 433 MHz bridge.

#define HAS_SCREEN 0
#define HAS_GPS 0
#undef GPS_RX_PIN
#undef GPS_TX_PIN

#undef EXT_NOTIFY_OUT

#define BUTTON_PIN 0
#define BUTTON_NEED_PULLUP

// Shared SPI (ESP32 VSPI)
#define USE_RF95
#define LORA_SCK 18
#define LORA_MISO 19
#define LORA_MOSI 23

// Primary SX127x (868 MHz, follows config.lora region/frequency)
#define LORA_CS 27
#define LORA_RESET 14
#define LORA_DIO0 26
#define LORA_DIO1 25
#define RF95_CS LORA_CS
#define RF95_RESET LORA_RESET
#define RF95_DIO1 LORA_DIO1

// Secondary SX127x (433 MHz, fixed simulcast bridge frequency)
#define LORA_CS_2 17
#define LORA_RESET_2 16
#define LORA_DIO0_2 32
#define LORA_DIO1_2 33
#define BAYCKRC_SECOND_RADIO_FREQ_MHZ 433.125f
