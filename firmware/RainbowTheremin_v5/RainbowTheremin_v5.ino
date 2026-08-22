// Rainbow glow + theremin v5 — a 5-LED positional-rainbow glow follows the ball
// while a passive buzzer plays position as a four-octave glissando.
// Ball-Sweep Rails · MIT License · github.com/<you>/ball-sweep-rails
//
// Wiring: Test B analog (3V3/GND on rail A's two pads, GPIO 34 on rail B) +
// WS2815 data on GPIO 16 (via 330R) + passive buzzer/piezo on GPIO 25.

#include <Adafruit_NeoPixel.h>

const int SENSE = 34, LED_PIN = 16, BUZZ = 25;
const int NUM_LEDS = 43;
const float CAL_C0 = 4095.0f;               // ball beside FIRST LED (DI end)
const float CAL_C1 = 0.0f;                  // ball beside LAST LED
const float PIXEL_OFFSET = -1.0f;           // registration trim
const float GLOW_HALFWIDTH = 2.5f;          // glow reaches 2.5 px each side ≈ 5 LEDs
const uint16_t HUE_END = 54613;             // violet (300°); hue 0 = red at the DI end

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
uint16_t buf[5], hist[8];
uint32_t n = 0, lastShow = 0, lastTone = 0, lastPrint = 0;

uint16_t median5() {
  uint16_t s[5]; memcpy(s, buf, sizeof(s));
  for (uint8_t a = 0; a < 4; a++)
    for (uint8_t b = a + 1; b < 5; b++)
      if (s[b] < s[a]) { uint16_t t = s[a]; s[a] = s[b]; s[b] = t; }
  return s[2];
}

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(SENSE, ADC_11db);
  pinMode(BUZZ, OUTPUT);
  strip.begin();
  strip.setBrightness(60);
  strip.clear(); strip.show();
}

void loop() {
  buf[n % 5] = analogRead(SENSE);
  if (n % 4 == 3) {                                  // 500 Hz sense updates
    uint16_t filt = median5();
    hist[(n / 4) % 8] = filt;
    uint16_t mn = 4095, mx = 0;
    for (uint8_t k = 0; k < 8; k++) { if (hist[k] < mn) mn = hist[k]; if (hist[k] > mx) mx = hist[k]; }
    bool present = (mx - mn) < 250;                  // stability discriminator
    uint32_t now = millis();

    // ---- light: positional rainbow, proximity brightness ----
    if (now - lastShow >= 8) {                       // ~125 Hz frame rate
      strip.clear();
      if (present) {
        float p = (filt - CAL_C0) * (NUM_LEDS - 1) / (CAL_C1 - CAL_C0) + PIXEL_OFFSET;
        int base = (int)floorf(p);
        for (int i = base - 2; i <= base + 3; i++) {
          if (i < 0 || i >= NUM_LEDS) continue;
          float w = 1.0f - fabsf((float)i - p) / GLOW_HALFWIDTH;   // 1.0 under the ball → 0
          if (w <= 0.0f) continue;
          uint16_t hue = (uint16_t)((uint32_t)i * HUE_END / (NUM_LEDS - 1));
          strip.setPixelColor(i, strip.gamma32(strip.ColorHSV(hue, 255, (uint8_t)(255.0f * w))));
        }
      }
      strip.show();
      lastShow = now;
    }

    // ---- sound: position theremin ----
    if (!present) noTone(BUZZ);
    else if (now - lastTone >= 20) {
      float f = 120.0f * powf(2.0f, filt / 1024.0f); // ~120 Hz → ~1.9 kHz
      tone(BUZZ, (uint16_t)f);
      lastTone = now;
    }

    if (now - lastPrint > 250) { Serial.println(filt); lastPrint = now; }  // cal readout
  }
  n++;
  delayMicroseconds(500);
}
