#pragma once

#include <Arduino_GFX_Library.h>
#include <string.h>
#include <IDoomDisplay.h>
#include "hw_conf.h"

class CanvasDisplay : public IDoomDisplay
{
public:
    bool begin() override
    {
        if (DOOM_PIN_LCD_BLK >= 0)
        {
            pinMode(DOOM_PIN_LCD_BLK, OUTPUT);
            digitalWrite(DOOM_PIN_LCD_BLK, HIGH);
        }

        bus = new Arduino_HWSPI(
            DOOM_PIN_LCD_DC,
            DOOM_PIN_LCD_CS,
            DOOM_PIN_LCD_SCK,
            DOOM_PIN_LCD_MOSI,
            DOOM_PIN_SD_MISO);

        gfx = new Arduino_ST7789(bus, DOOM_PIN_LCD_RST, 1, true, 170, 320, 35, 0, 35, 0);

        _canvas = new Arduino_Canvas(DOOM_PANEL_W, DOOM_PANEL_H, gfx);

        if (!_canvas->begin(40000000))
            return false;

        _canvas->fillScreen(0x0000);
        _canvas->flush();

        return true;
    }

    void beginFrame() override {}

    void writeRow(int x, int y, const uint16_t* rgb565, int count) override
    {
        uint16_t* fb = _canvas->getFramebuffer();
        fb += y * DOOM_PANEL_W + x;
        memcpy(fb, rgb565, count * sizeof(uint16_t));
    }

    void endFrame() override
    {
        _canvas->flush();
    }

    int width()  const override { return DOOM_PANEL_W; }
    int height() const override { return DOOM_PANEL_H; }

private:
    Arduino_DataBus* bus     = nullptr;
    Arduino_GFX*     gfx     = nullptr;
    Arduino_Canvas*  _canvas = nullptr;
};
