#pragma once

// Экран ST7789 на LILYGO T-Embed CC1101 Plus
#define DOOM_PIN_LCD_CS   41
#define DOOM_PIN_LCD_DC   16
#define DOOM_PIN_LCD_RST  40
#define DOOM_PIN_LCD_SCK  11
#define DOOM_PIN_LCD_MOSI 9
#define DOOM_PIN_LCD_BLK  21

// Физическое разрешение панели (в портретной ориентации 170x320, при повороте 1 станет 320x170)
#define DOOM_PANEL_W      320
#define DOOM_PANEL_H      170

#define DOOM_VIEWPORT_W   320
#define DOOM_VIEWPORT_H   170
#define DOOM_VIEWPORT_X   0
#define DOOM_VIEWPORT_Y   0

// Кнопки управления (энкодер и кнопки T-Embed CC1101)
#define DOOM_PIN_BTN_UP     4   // Энкодер А (вперёд/поворот)
#define DOOM_PIN_BTN_DOWN   5   // Энкодер B (назад/поворот)
#define DOOM_PIN_BTN_LEFT   6   // Боковая кнопка (если есть)
#define DOOM_PIN_BTN_RIGHT  -1
#define DOOM_PIN_BTN_A      0   // Нажатие на колесо энкодера (Огонь / Выбор)
#define DOOM_PIN_BTN_B      -1
#define DOOM_PIN_BTN_START  0   // Старт/Меню
#define DOOM_PIN_BTN_SELECT -1

#define DOOM_NO_AUDIO

// SD-карта (общая шина SPI с экраном)
#define DOOM_PIN_SD_CS    13
#define DOOM_PIN_SD_MISO  10

#define DOOM_WAD_PATH     "/doom1.wad"
