#include <SPI.h>
#include <SD.h>
#include <FS.h>

#include "hw_conf.h"
#include "Display.h"

#include <DoomGlue.h>
#include <IDoomInput.h>

extern "C"
{
#include <doomgeneric_fs.h>
}

#ifndef DOOM_NO_AUDIO
#include <DoomSound.h>
#endif

static volatile int32_t g_encSteps = 0;
static volatile uint8_t g_lastEnc = 0;

static void IRAM_ATTR onEncoderISR()
{
  uint8_t enc = (digitalRead(4) << 1) | digitalRead(5);
  uint8_t sum = (g_lastEnc << 2) | enc;
  if (sum == 0b1110 || sum == 0b0111 || sum == 0b0001 || sum == 0b1000)
  {
    g_encSteps++;
  }
  else if (sum == 0b1101 || sum == 0b0100 || sum == 0b0010 || sum == 0b1011)
  {
    g_encSteps--;
  }
  g_lastEnc = enc;
}

class TEmbedInput : public IDoomInput
{
public:
  void begin() override
  {
    pinMode(4, INPUT_PULLUP);
    pinMode(5, INPUT_PULLUP);
    pinMode(0, INPUT_PULLUP);
    pinMode(6, INPUT_PULLUP);

    g_lastEnc = (digitalRead(4) << 1) | digitalRead(5);
    attachInterrupt(digitalPinToInterrupt(4), onEncoderISR, CHANGE);
    attachInterrupt(digitalPinToInterrupt(5), onEncoderISR, CHANGE);
  }

  void update() override
  {
    _previous = _current;
    _current = 0;

    unsigned long now = millis();

    noInterrupts();
    int32_t steps = g_encSteps;
    g_encSteps = 0;
    interrupts();

    if (steps > 0)
    {
      _turnRightUntil = max(_turnRightUntil, now) + (unsigned long)(steps * 35);
      _turnLeftUntil = 0;
    }
    else if (steps < 0)
    {
      _turnLeftUntil = max(_turnLeftUntil, now) + (unsigned long)((-steps) * 35);
      _turnRightUntil = 0;
    }

    if (now < _turnLeftUntil)  _current |= maskFor(DoomButton::Left);
    if (now < _turnRightUntil) _current |= maskFor(DoomButton::Right);

    if (digitalRead(0) == LOW)
    {
      _current |= maskFor(DoomButton::Up);
      _current |= maskFor(DoomButton::Start);
    }

    if (digitalRead(6) == LOW)
    {
      _current |= maskFor(DoomButton::Select);
    }
  }

  bool down(DoomButton b) override
  {
    return (_current & maskFor(b)) != 0;
  }

  bool pressed(DoomButton b) override
  {
    return (_current & maskFor(b)) && !(_previous & maskFor(b));
  }

  bool released(DoomButton b) override
  {
    return !(_current & maskFor(b)) && (_previous & maskFor(b));
  }

private:
  static int maskFor(DoomButton b) { return 1 << ((int)b); }

  uint16_t _current = 0;
  uint16_t _previous = 0;
  unsigned long _turnLeftUntil = 0;
  unsigned long _turnRightUntil = 0;
};

static DirectDisplay display;
static TEmbedInput input;

void setup()
{
  pinMode(BOARD_POWERON, OUTPUT);
  digitalWrite(BOARD_POWERON, HIGH);
  delay(100);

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
  delay(200);

  input.begin();

  if (!SD.begin(DOOM_PIN_SD_CS, SPI))
  {
    display.showStatus("SD Card Error!", 0xF800);
    while (true) delay(1000);
  }

  if (!SD.exists(DOOM_WAD_PATH))
  {
    display.showStatus("No /DOOM1.WAD on SD!", 0xF800);
    while (true) delay(1000);
  }

  display.showStatus("Starting DOOM...", 0x07E0);
  delay(200);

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
