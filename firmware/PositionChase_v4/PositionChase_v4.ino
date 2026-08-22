// Position-chase v4 — the LED nearest the ball lights as it rolls.
// Ball-Sweep Rails · MIT License · github.com/<you>/ball-sweep-rails
//
// Wiring (Test B / analog position): 3V3 --> rail A pad 1 ; GND --> rail A pad 2 ;
// GPIO 34 --> rail B (zero-current pickup). WS2815 12V strip: data GPIO 16 via 330R,
// common ground mandatory, 1000uF at strip input. See hardware/ diagrams.
// Calibrate: sketch prints the filtered reading 4x/s — hold ball beside FIRST LED
// (that's CAL_C0), then beside LAST LED (CAL_C1). Descending values are legal.

#include <Adafruit_NeoPixel.h>

const int SENSE = 34, LED_PIN = 16;
const int NUM_LEDS = 43;                    // your strip's pixel count
const float CAL_C0 = 4095.0f;               // counts, ball beside FIRST LED (DI end)
const float CAL_C1 = 0.0f;                  // counts, ball beside LAST LED
const int PIXEL_OFFSET = -1;                // registration trim: - toward DI end, + away
const uint32_t BALL_COLOR = 0x00FFFFFF;     // white; try 0x00FF2000 for amber

Adafruit_NeoPixel strip(NUM_LEDS, LED_PIN, NEO_GRB + NEO_KHZ800);
uint16_t buf[5], hist[8];
uint32_t n = 0, lastPrint = 0;
int lastIdx = -2;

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
  strip.begin();
  strip.setBrightness(60);
  // boot self-test: proves power + data + strip + color order before any sensing
  strip.fill(strip.Color(255, 0, 0)); strip.show(); delay(400);
  strip.fill(strip.Color(0, 255, 0)); strip.show(); delay(400);
  strip.fill(strip.Color(0, 0, 255)); strip.show(); delay(400);
  strip.clear(); strip.show();
}

void loop() {
  buf[n % 5] = analogRead(SENSE);
  if (n % 4 == 3) {                         // 500 Hz position updates
    uint16_t filt = median5();
    hist[(n / 4) % 8] = filt;
    uint16_t mn = 4095, mx = 0;
    for (uint8_t k = 0; k < 8; k++) { if (hist[k] < mn) mn = hist[k]; if (hist[k] > mx) mx = hist[k]; }
    bool present = (mx - mn) < 250;         // ball = stable; floating pin swings wildly

    int idx = -1;
    if (present) {
      idx = (int)lroundf((filt - CAL_C0) * (NUM_LEDS - 1) / (CAL_C1 - CAL_C0)) + PIXEL_OFFSET;
      if (idx < 0) idx = 0;
      if (idx >= NUM_LEDS) idx = NUM_LEDS - 1;
    }

    if (idx != lastIdx) {                   // touch the strip only when the pixel changes
      strip.clear();
      if (idx >= 0) strip.setPixelColor(idx, BALL_COLOR);
      strip.show();
      lastIdx = idx;
    }

    if (millis() - lastPrint > 250) {       // calibration readout
      Serial.println(filt);
      lastPrint = millis();
    }
  }
  n++;
  delayMicroseconds(500);
}
