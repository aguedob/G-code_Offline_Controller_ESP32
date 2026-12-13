#pragma once
#include <Arduino.h>
#ifdef E32R28T
constexpr uint8_t SD_CS_PIN = 5;
// Placeholder only: the optional CH376S is not initialized on this board.
constexpr uint8_t CH376_CS_PIN = 27;
constexpr uint8_t CH376_INT_PIN = 35;
constexpr uint8_t GRBL_RX_PIN = 3;
constexpr uint8_t GRBL_TX_PIN = 1;
constexpr int8_t TFT_BACKLIGHT_PIN = 21;
constexpr int8_t BUZZER_PIN = -1;
constexpr uint8_t TOUCH_CS_PIN = 33;
constexpr uint8_t TOUCH_CLK_PIN = 25;
constexpr uint8_t TOUCH_MOSI_PIN = 32;
constexpr uint8_t TOUCH_MISO_PIN = 39;
constexpr uint8_t TOUCH_IRQ_PIN = 36;
#else
// Screen (TFT_eSPI) - configured in User_Setup, reference only here
// TFT_MISO 19, TFT_MOSI 23, TFT_SCLK 18, TFT_CS 15, TFT_DC 2, TFT_RST 4, TOUCH_CS 5

// microSD card - shares SPI bus with the screen, has its own CS
constexpr uint8_t SD_CS_PIN = 21;
constexpr uint8_t CH376_CS_PIN = 14;
constexpr uint8_t CH376_INT_PIN = 27;

constexpr uint8_t GRBL_RX_PIN = 16;
constexpr uint8_t GRBL_TX_PIN = 17;

constexpr int8_t TFT_BACKLIGHT_PIN = 22;

constexpr int8_t BUZZER_PIN = 13;
#endif
