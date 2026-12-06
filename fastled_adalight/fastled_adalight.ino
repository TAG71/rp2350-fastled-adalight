// ==============================================================================================================
// File        : fastled_adalight.ino
// Description : USB-CDC Adalight WS2812B/NeoPixel receiver for RP2350 (Raspberry Pi Pico 2 / 2 W).
// --------------------------------------------------------------------------------------------------------------
// Date       | Human                | AI            | Description of Change
// -----------+----------------------+---------------+------------------------------------------------------------------
// 2026-11-15 | TAG71                | Google Gemini | Initial RP2350 USB-CDC Adalight receiver and startup LED test sweep
// 2026-12-04 | TAG71                | Google Gemini | Added PIEBOX_NUM_LEDS, PIEBOX_DATA_PIN, and PIEBOX_IDLE_COLOR flags
// ==============================================================================================================

#include <FastLED.h>

// --- Configuration ---
#ifndef PIEBOX_NUM_LEDS
#define PIEBOX_NUM_LEDS 32
#endif
#ifndef PIEBOX_DATA_PIN
#define PIEBOX_DATA_PIN 2
#endif
#ifndef PIEBOX_IDLE_COLOR
#define PIEBOX_IDLE_COLOR CRGB::Blue
#endif
#define NUM_LEDS     PIEBOX_NUM_LEDS
#define DATA_PIN     PIEBOX_DATA_PIN
#define SERIAL_BAUD  115200   // For LEDSpicer

CRGB leds[NUM_LEDS];

// Adalight variables
static const uint8_t prefix[] = { 'A', 'd', 'a' };
enum State { HEADER_START, HEADER_HI, HEADER_LO, HEADER_CHK, HEADER_DATA };
State state = HEADER_START;

uint16_t ledIdx = 0;
uint16_t ledCount = 0;
uint8_t hi = 0, lo = 0, chk = 0;
uint8_t prefixIndex = 0;
uint8_t rgbIdx = 0;
CRGB colorBuffer;

void setup() {
  // Initialize FastLED on GPIO 2
  FastLED.addLeds<WS2812B, DATA_PIN, GRB>(leds, NUM_LEDS);
  FastLED.clear();
  FastLED.show();

  // The obligatory startup delay
  delay(2000);
  
  // Run a test sequence
  fill_solid(leds, CRGB::Red);
  FastLED.show();
  delay(1000);

  fill_solid(leds, CRGB::Green);
  FastLED.show();
  delay(1000);

  fill_solid(leds, CRGB::Blue);
  FastLED.show();
  delay(1000);

  FastLED.clear();
  FastLED.show();

  for (int i = 0; i < NUM_LEDS; i++) 
  {
    // 1. Pure Red
    leds[i] = CRGB(255, 0, 0);
    FastLED.show();
    delay(125);

    // 2. Pure Green
    leds[i] = CRGB(0, 255, 0);
    FastLED.show();
    delay(125);

    // 3. Pure Blue
    leds[i] = CRGB(0, 0, 255);
    FastLED.show();
    delay(125);

    // 4. White (All channels on)
    leds[i] = CRGB(255, 255, 255);
    FastLED.show();
    delay(125);
  }

  for (int i = (NUM_LEDS - 1); i >= 0; i--) 
  {
    // 1. Black (All channels off)
    leds[i] = CRGB(0, 0, 0);
    FastLED.show();
    delay(125);
  }

  // Set the LEDs to PIEBOX_IDLE_COLOR after the intro until LEDSpicer changes them
  fill_solid(leds, PIEBOX_IDLE_COLOR);
  FastLED.show();

  // Initialize USB Serial
  Serial.begin(SERIAL_BAUD);
}

void loop() 
{
  while (Serial.available() > 0) 
  {
    uint8_t b = Serial.read();

    switch (state) 
    {
      case HEADER_START:
        if (b == prefix[prefixIndex]) 
        {
          prefixIndex++;
          if (prefixIndex == sizeof(prefix)) 
          {
            prefixIndex = 0;
            state = HEADER_HI;
          }
        } 
        else 
        {
          prefixIndex = 0;
        }
        break;

      case HEADER_HI:
        hi = b;
        state = HEADER_LO;
        break;

      case HEADER_LO:
        lo = b;
        state = HEADER_CHK;
        break;

      case HEADER_CHK:
        chk = b;
        if (chk == (hi ^ lo ^ 0x55)) 
        {
          ledCount = ((hi << 8) | lo) + 1;
          if (ledCount > NUM_LEDS) 
          {
            ledCount = NUM_LEDS;
          }
          ledIdx = 0;
          rgbIdx = 0;
          state = HEADER_DATA;
        } 
        else 
        {
          state = HEADER_START;
        }
        break;

      case HEADER_DATA:
        if (rgbIdx == 0) 
        {
          colorBuffer.r = b;
          rgbIdx++;
        } 
        else if (rgbIdx == 1) 
        {
          colorBuffer.g = b;
          rgbIdx++;
        } 
        else if (rgbIdx == 2) 
        {
          colorBuffer.b = b;
          
          if (ledIdx < NUM_LEDS) 
          {
            leds[ledIdx] = colorBuffer;
            ledIdx++;
          }
          rgbIdx = 0;

          if (ledIdx >= ledCount) 
          {
            FastLED.show();
            state = HEADER_START;
          }
        }
        break;
    }
  }
}
