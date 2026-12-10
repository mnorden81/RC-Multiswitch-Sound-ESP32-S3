/*
 * board_config.h  -  Pin- und Board-Konfiguration RC-Multiswitch-Sound v1.00
 *
 * Platine RC-Multiswitch-Sound-ESP32-S3 v0.9 mit ESP32-S3-DevKitC-1 N16R8
 * (oder Clone), ab v1.22 auch RC-Sound-SD-ESP32-S3 mit ESP32-S3-Zero.
 * Pinbelegung laut README.md (Abschnitt "Belegung") und
 * hardware/RC-Multiswitch-Sound-ESP32-S3.kicad_sch bzw. dem Schaltplan im
 * Repo RC-Sound-SD-ESP32-S3.
 *
 * Arduino-IDE-Einstellungen:
 *   Board:            ESP32S3 Dev Module
 *   USB CDC On Boot:  Enabled  (Debug-Ausgaben ueber USB, UART0 = UART A)
 *   Partition Scheme: Minimal SPIFFS (1.9MB APP with OTA/128KB SPIFFS)
 *                     (OTA-Update per WLAN + Einstellungs-Backup im Flash)
 *   PSRAM:            Disabled (wird nicht gebraucht)
 */
#pragma once
#include <Arduino.h>

#if !defined(CONFIG_IDF_TARGET_ESP32S3)
  #error "Bitte Board 'ESP32S3 Dev Module' waehlen"
#endif

#if !ARDUINO_USB_CDC_ON_BOOT
  #error "Bitte 'USB CDC On Boot: Enabled' einstellen - UART0 wird fuer UART A (CRSF/SBUS) gebraucht"
#endif

#define BOARD_S3

// v1.22: Zwei Platinen mit derselben Firmware, Auswahl "Platine" in Web-UI
// und Lua (NVS "board", wirkt nach einem Neustart, bleibt bei der
// Werkseinstellung erhalten). Ohne gespeicherte Wahl entscheidet der Flash:
// ESP32-S3-Zero (4 MB) = RC-Sound-SD, DevKitC-1 (8/16 MB) = Multiswitch-Sound.
//   0 = RC-Multiswitch-Sound-ESP32-S3 (DevKitC-1, 8 Ausgaenge)
//   1 = RC-Sound-SD-ESP32-S3 (ESP32-S3-Zero, nur Sound, keine Ausgaenge)
struct BoardPins {
    const char* name;           // Kurzname (Version, Lua, Web)
    uint8_t uaRx, uaTx;         // UART A (CN1, Empfaenger) = UART0
    uint8_t ubRx, ubTx;         // UART B (J5) = UART1
    uint8_t ucRx, ucTx;         // UART C (J6) = UART2
    uint8_t bclk, lrc, dout;    // I2S zum PCM5102A (J2)
    bool    outputs;            // Schaltausgaenge S0..S7 vorhanden
    int8_t  ledFixed;           // WS2812 fest an diesem Pin, -1 = waehlbar IO48/IO38
    bool    ledRgb;             // Vorgabe LED-Farbfolge (S3-Zero: RGB)
};
static constexpr uint8_t BOARD_VARIANT_COUNT = 2;
static constexpr BoardPins BOARDS[BOARD_VARIANT_COUNT] = {
    {"S3 Kombi", 18, 17, 40, 39, 42, 41, 14, 21, 47, true,  -1, false},
    {"Sound-SD", 44, 43,  7,  8,  5,  6,  3,  4,  2, false, 21, true},
};
static constexpr const char* BOARD_VARIANT_NAMES[BOARD_VARIANT_COUNT] = {
    "Multiswitch-Sound (DevKitC-1)", "RC-Sound-SD (S3-Zero)"};
extern uint8_t g_board_boot;          // beim Start aktive Platine
#define BRD (BOARDS[g_board_boot])
#define BOARD_NAME (BRD.name)
#define BOARD_HAS_OUTPUTS (BRD.outputs)
#define BOARD_LED_FIXED (BRD.ledFixed)

// Ausgaenge S0..S7 (Kanal 1..8), alle mit LEDC-Kanal (nur Multiswitch-Sound)
static constexpr uint8_t OutPin[8] = {4, 5, 6, 7, 15, 16, 1, 2};
static constexpr bool    OutPwm[8] = {true, true, true, true, true, true, true, true};

// UART A (CN1, Eingang vom Empfaenger) = UART0, CRSF oder SBUS
#define UART_A_SERIAL Serial0
#define UART_A_RX (BRD.uaRx)
#define UART_A_TX (BRD.uaTx)
// UART B (J5) = UART1
#define UART_B_SERIAL Serial1
#define UART_B_RX (BRD.ubRx)
#define UART_B_TX (BRD.ubTx)
// UART C (J6) = UART2
#define UART_C_SERIAL Serial2
#define UART_C_RX (BRD.ucRx)
#define UART_C_TX (BRD.ucTx)

// microSD (J9) ueber SPI, auf beiden Platinen gleich
static constexpr uint8_t SD_CS   = 10;
static constexpr uint8_t SD_MOSI = 11;
static constexpr uint8_t SD_SCK  = 12;
static constexpr uint8_t SD_MISO = 13;

// I2S zum PCM5102A (J2), mono: der Verstaerker haengt am Kanal L
#define I2S_BCLK (BRD.bclk)
#define I2S_LRC  (BRD.lrc)
#define I2S_DOUT (BRD.dout)

static constexpr uint8_t BOOT_BTN_PIN = 0;

// RGB-LED (WS2812): DevKitC-1 v1.0 an IO48, v1.1 an IO38 (in der Web-UI
// gewaehlt, NVS "ledpin"); S3-Zero fest an IO21.
static constexpr int STATUS_LED_PIN_DEFAULT = 48;
static constexpr int STATUS_LED_PIN_ALT     = 38;
#define STATUS_LED_WS2812 1
static constexpr uint8_t STATUS_LED_BRIGHTNESS = 40;  // von 255, ca. 15 %
