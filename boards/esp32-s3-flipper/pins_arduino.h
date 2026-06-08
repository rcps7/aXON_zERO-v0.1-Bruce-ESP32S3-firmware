#ifndef Pins_Arduino_h
#define Pins_Arduino_h

#include "soc/soc_caps.h"
#include <stdint.h>

// ============================================================================
// USB Identification
// ============================================================================
#define USB_VID 0x303a
#define USB_PID 0x1001

// ============================================================================
// UART
// ============================================================================
static const uint8_t TX = 43;
static const uint8_t RX = 44;

// ============================================================================
// I2C (PN532 RFID, default bus)
// ============================================================================
static const uint8_t SDA = 17;
static const uint8_t SCL = 18;

// ============================================================================
// SPI (Shared: CC1101, ILI9341 TFT, SD Card)
// ============================================================================
static const uint8_t SS = 9;
static const uint8_t MOSI = 11;
static const uint8_t MISO = 13;
static const uint8_t SCK = 12;

#define SPI_SS_PIN SS
#define SPI_MOSI_PIN MOSI
#define SPI_MISO_PIN MISO
#define SPI_SCK_PIN SCK

// ============================================================================
// GPIO Aliases
// ============================================================================
static const uint8_t G0 = 0;
static const uint8_t G1 = 1;
static const uint8_t G2 = 2;
static const uint8_t G4 = 4;
static const uint8_t G5 = 5;
static const uint8_t G7 = 7;
static const uint8_t G9 = 9;
static const uint8_t G10 = 10;
static const uint8_t G11 = 11;
static const uint8_t G12 = 12;
static const uint8_t G13 = 13;
static const uint8_t G14 = 14;
static const uint8_t G15 = 15;
static const uint8_t G16 = 16;
static const uint8_t G17 = 17;
static const uint8_t G18 = 18;
static const uint8_t G38 = 38;
static const uint8_t G39 = 39;
static const uint8_t G40 = 40;
static const uint8_t G41 = 41;
static const uint8_t G42 = 42;
static const uint8_t G43 = 43;
static const uint8_t G44 = 44;

// ============================================================================
// PN532 RFID (I2C mode)
// ============================================================================
#define PN532_SDA 17
#define PN532_SCL 18

// ============================================================================
// CC1101 Sub-GHz RF Module
// ============================================================================
#ifndef USE_CC1101_VIA_SPI
#define USE_CC1101_VIA_SPI
#endif
#define CC1101_GDO0_PIN 2
#define CC1101_SS_PIN 9
#define CC1101_MOSI_PIN 11
#define CC1101_SCK_PIN 12
#define CC1101_MISO_PIN 13

// ============================================================================
// NRF24 2.4GHz Module (optional - uncomment if you add one later)
// ============================================================================
// #define USE_NRF24_VIA_SPI
// #define NRF24_CE_PIN        1
// #define NRF24_SS_PIN        3
// #define NRF24_MOSI_PIN      11
// #define NRF24_SCK_PIN       12
// #define NRF24_MISO_PIN      13

// ============================================================================
// ILI9341 TFT Display (2.8" 240x320)
// ============================================================================
#define HAS_SCREEN 1
#define ROTATION 1
#define USER_SETUP_LOADED 1
#define ILI9341_DRIVER 1
#define TFT_WIDTH 240
#define TFT_HEIGHT 320
#define TFT_MISO 13
#define TFT_MOSI 11
#define TFT_SCLK 12
#define TFT_CS 10
#define TFT_DC 4
#define TFT_RST 5
#define TFT_BL 7
#define TOUCH_CS -1
#define SMOOTH_FONT 1
#define SPI_FREQUENCY 40000000
#define SPI_READ_FREQUENCY 16000000
#define MINBRIGHT 10

// ============================================================================
// SD Card Module
// ============================================================================
#define SDCARD_CS 15
#define SDCARD_SCK 12
#define SDCARD_MISO 13
#define SDCARD_MOSI 11

// ============================================================================
// 5-Way Navigation Buttons (active LOW, pull to GND)
// ============================================================================
#define HAS_5_BUTTONS 1
#define BTN_ALIAS "Mid"
#define SEL_BTN 42
#define UP_BTN 38
#define DW_BTN 39
#define L_BTN 40
#define R_BTN 41
#define BK_BTN 0
#define BTN_ACT LOW

// ============================================================================
// Infrared
// ============================================================================
#define TXLED 14
#define RXLED 16
#define LED_ON HIGH
#define LED_OFF LOW

// ============================================================================
// Font Sizes for UI scaling
// ============================================================================
#define FP 1
#define FM 2
#define FG 3

// ============================================================================
// I2C Bus Alias (used by some Bruce features)
// ============================================================================
#define GROVE_SDA 17
#define GROVE_SCL 18

// ============================================================================
// Serial / BadUSB aliases
// ============================================================================
#define SERIAL_TX 43
#define SERIAL_RX 44
#ifndef BAD_TX
#define BAD_TX SERIAL_TX
#endif
#ifndef BAD_RX
#define BAD_RX SERIAL_RX
#endif

#endif /* Pins_Arduino_h */
