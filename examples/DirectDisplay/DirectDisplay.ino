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

static DirectDisplay display;

static SimpleButtons input(
  DOOM_PIN_BTN_UP, DOOM_PIN_BTN_DOWN, DOOM_PIN_BTN_LEFT, DOOM_PIN_BTN_RIGHT,
  DOOM_PIN_BTN_A, DOOM_PIN_BTN_B, DOOM_PIN_BTN_START, DOOM_PIN_BTN_SELECT);

void setup()
{
  pinMode(BOARD_POWERON, OUTPUT);
  digitalWrite(BOARD_POWERON, HIGH);
  delay(100);

  // Отключаем CS радиомодуля CC1101 и других устройств на шине SPI
  pinMode(CC1101_CS_PIN, OUTPUT);
  digitalWrite(CC1101_CS_PIN, HIGH);

  pinMode(DOOM_PIN_SD_CS, OUTPUT);
  digitalWrite(DOOM_PIN_SD_CS, HIGH);

  pinMode(DOOM_PIN_LCD_CS, OUTPUT);
  digitalWrite(DOOM_PIN_LCD_CS, HIGH);

  Serial.begin(115200);

  SPI.begin(DOOM_PIN_LCD_SCK, DOOM_PIN_SD_MISO, DOOM_PIN_LCD_MOSI, DOOM_PIN_SD_CS);

  if (!display.begin())
  {
    Serial.println("Could not start the display.");
    while (true) delay(1000);
  }

  display.showStatus("Display OK! Checking SD...");
  delay(300);

  input.begin();

  if (!SD.begin(DOOM_PIN_SD_CS, SPI))
  {
    display.showStatus("SD Card Error!", 0xF800);
    Serial.println("Could not mount the SD card.");
    while (true) delay(1000);
  }

  if (!SD.exists(DOOM_WAD_PATH))
  {
    display.showStatus("No /DOOM1.WAD on SD!", 0xF800);
    while (true) delay(1000);
  }

  display.showStatus("Starting DOOM...", 0x07E0);
  delay(300);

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
