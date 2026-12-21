#include <SPI.h>
#include <SD.h>
#include <FS.h>

#include "hw_conf.h"
#include "Display.h"

#include <DoomGlue.h>
#include <SimpleButtons.h>

extern "C"
{
#include <doomgeneric_fs.h>
}

#ifndef DOOM_NO_AUDIO
#include <DoomSound.h>
#endif

static CanvasDisplay display;

static SimpleButtons input(
    DOOM_PIN_BTN_UP, DOOM_PIN_BTN_DOWN, DOOM_PIN_BTN_LEFT, DOOM_PIN_BTN_RIGHT,
    DOOM_PIN_BTN_A, DOOM_PIN_BTN_B, DOOM_PIN_BTN_START, DOOM_PIN_BTN_SELECT);

void setup()
{
    pinMode(15, OUTPUT);
    digitalWrite(15, HIGH);
    delay(100);

    pinMode(12, OUTPUT);
    digitalWrite(12, HIGH);
    pinMode(33, OUTPUT);
    digitalWrite(33, HIGH);

    Serial.begin(115200);

    pinMode(DOOM_PIN_SD_CS, OUTPUT);
    digitalWrite(DOOM_PIN_SD_CS, HIGH);

    SPI.begin(DOOM_PIN_LCD_SCK, DOOM_PIN_SD_MISO, DOOM_PIN_LCD_MOSI, DOOM_PIN_SD_CS);

    if (!display.begin())
    {
        Serial.println("Could not start the display.");
        while (true) delay(1000);
    }

    input.begin();

    if (!SD.begin(DOOM_PIN_SD_CS, SPI))
    {
        Serial.println("Could not mount the SD card.");
        while (true) delay(1000);
    }

    DG_FS = &SD;
    DG_Display = &display;
    DG_Input = &input;

#ifndef DOOM_NO_AUDIO
    DoomSound_Init();
#endif

    DoomGlue_Begin(DOOM_WAD_PATH);
}

void loop()
{
    DoomGlue_Tick();
}
