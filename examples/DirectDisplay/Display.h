#pragma once

#include <Arduino_GFX_Library.h>
#include <IDoomDisplay.h>
#include "hw_conf.h"

class DirectDisplay : public IDoomDisplay
{
public:
  bool begin() override
  {
    pinMode(DOOM_PIN_LCD_CS, OUTPUT);
    digitalWrite(DOOM_PIN_LCD_CS, HIGH);

    if (DOOM_PIN_LCD_BLK >= 0)
    {
      pinMode(DOOM_PIN_LCD_BLK, OUTPUT);
      digitalWrite(DOOM_PIN_LCD_BLK, HIGH);
    }

    _bus = new Arduino_HWSPI(
      DOOM_PIN_LCD_DC,
      DOOM_PIN_LCD_CS,
      DOOM_PIN_LCD_SCK,
      DOOM_PIN_LCD_MOSI,
      DOOM_PIN_SD_MISO,
      &SPI,
      true);

    _gfx = new Arduino_ST7789(_bus, DOOM_PIN_LCD_RST, 3, true, 170, 320, 35, 0, 35, 0);

    if (!_gfx->begin(40000000))
      return false;

    _gfx->fillScreen(0x0000);
    return true;
  }

  void showStatus(const char* msg, uint16_t color = 0xFFE0)
  {
    if (!_gfx) return;
    _gfx->fillScreen(0x0000);
    _gfx->setTextColor(color);
    _gfx->setTextSize(2);
    _gfx->setCursor(10, 40);
    _gfx->println(msg);
  }

  void beginFrame() override {}

  void writeRow(int x, int y, const uint16_t* rgb565, int count) override
  {
    _gfx->draw16bitRGBBitmap(x, y, (uint16_t*)rgb565, count, 1);
  }

  void endFrame() override {}

  int width() const override { return DOOM_PANEL_W; }
  int height() const override { return DOOM_PANEL_H; }

private:
  Arduino_DataBus* _bus = nullptr;
  Arduino_GFX*     _gfx = nullptr;
};
