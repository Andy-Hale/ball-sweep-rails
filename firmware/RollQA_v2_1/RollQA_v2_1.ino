// Roll-QA counter v2.1 — the track acceptance test.
// Ball-Sweep Rails · MIT License · github.com/<you>/ball-sweep-rails
//
// Wiring (Test A / detection): 3V3 --[100k]--+--> rail A pad ; +--> GPIO 34 ; GND --> rail B pad.
// Rolls a ball; firmware prints one summary line per transit: duration, closure %,
// dropout count, longest gap AND ITS POSITION IN TRANSIT (longestAt) — which is how
// this sketch once localized a stray PLA stringer to 60% of track. Serial Monitor @ 115200.

const int SENSE = 34;
const uint16_t THRESH = 2000;      // reading below this = ball in contact
const uint32_t END_GAP_MS = 150;   // open this long = ball has left the track

bool inTransit = false, inGap = false;
uint32_t tStart, tLastClosed, roll = 0;
uint32_t nSamples, nOpen, nDropouts, runOpen, maxRunOpen, maxGapAt;
uint32_t minV, sumClosed, nClosed;

void setup() {
  Serial.begin(115200);
  analogReadResolution(12);
  analogSetPinAttenuation(SENSE, ADC_11db);
  Serial.printf("RollQA v2.1 ready. Threshold=%u, end gap=%lums. Roll when ready.\n",
                THRESH, (unsigned long)END_GAP_MS);
}

void loop() {
  uint16_t v = analogRead(SENSE);
  uint32_t now = millis();

  if (!inTransit) {
    if (v < THRESH) {                          // ball arrived
      inTransit = true; inGap = false;
      tStart = now; tLastClosed = now;
      nSamples = nOpen = nDropouts = runOpen = maxRunOpen = maxGapAt = 0;
      sumClosed = 0; nClosed = 0; minV = 4095;
    }
  } else {
    nSamples++;
    if (v < THRESH) {                          // contact
      tLastClosed = now;
      if (inGap) {                             // a dropout just ended
        if (runOpen > maxRunOpen) { maxRunOpen = runOpen; maxGapAt = now - tStart; }
        inGap = false; runOpen = 0;
      }
      if (v < minV) minV = v;
      sumClosed += v; nClosed++;
    } else {                                   // open: dropout — or the exit
      if (!inGap) { inGap = true; nDropouts++; runOpen = 0; }
      runOpen++; nOpen++;
      if (now - tLastClosed > END_GAP_MS) {    // ball has left
        nDropouts--;                           // trailing gap was the exit, not a dropout
        nOpen -= runOpen; nSamples -= runOpen;
        uint32_t ms = tLastClosed - tStart;
        float closedPct = nSamples ? 100.0f * (nSamples - nOpen) / nSamples : 0.0f;
        roll++;
        Serial.printf("Roll %lu: %lums, closed %.2f%%, dropouts %lu "
                      "(longest %.1fms, longestAt %lums = %.0f%%), minADC %lu, avgClosed %lu\n",
                      (unsigned long)roll, (unsigned long)ms, closedPct,
                      (unsigned long)nDropouts, maxRunOpen * 0.5f,
                      (unsigned long)maxGapAt, ms ? 100.0f * maxGapAt / ms : 0.0f,
                      (unsigned long)minV,
                      (unsigned long)(nClosed ? sumClosed / nClosed : 0));
        inTransit = false; inGap = false;
      }
    }
  }
  delayMicroseconds(500);                      // ~2 kHz sampling
}
