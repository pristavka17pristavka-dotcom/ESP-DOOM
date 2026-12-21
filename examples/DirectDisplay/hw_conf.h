#pragma once

// Размеры экрана T-Embed CC1101 (альбомная ориентация)
#define DOOM_PANEL_W        320
#define DOOM_PANEL_H        170

// Питание платы и радиомодуля
#define BOARD_POWERON       15
#define CC1101_CS_PIN       12

// Дисплей ST7789 (T-Embed CC1101)
#define DOOM_PIN_LCD_MOSI   9
#define DOOM_PIN_LCD_SCK    11
#define DOOM_PIN_LCD_CS     41
#define DOOM_PIN_LCD_DC     16
#define DOOM_PIN_LCD_RST    -1
#define DOOM_PIN_LCD_BL     21
#define DOOM_PIN_LCD_BLK    21

// SD-карта (общая шина SPI с дисплеем)
#define DOOM_PIN_SD_MISO    10
#define DOOM_PIN_SD_CS      13

// Кнопки управления (энкодер и боковые кнопки)
#define DOOM_PIN_BTN_UP     5
#define DOOM_PIN_BTN_DOWN   4
#define DOOM_PIN_BTN_LEFT   0
#define DOOM_PIN_BTN_RIGHT  6
#define DOOM_PIN_BTN_A      0
#define DOOM_PIN_BTN_B      6
#define DOOM_PIN_BTN_START  0
#define DOOM_PIN_BTN_SELECT 6

// Путь к файлу игры на SD-карте
#define DOOM_WAD_PATH "/DOOM1.WAD"
