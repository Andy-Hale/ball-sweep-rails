# **Test Results**

The measured campaign: two twin rigs (identical geometry/print settings/circuit, different conductive filaments), 80 instrumented free rolls, static characterization, and an analog-position validation. Raw data: `../data/roll_tests.csv`, `../data/static_measurements.csv`. Narrative-form logs with full context: `lab-notebook/20260807_prototype_1_test_procedure.md`.

## **1\. Rigs**

295mm twin-rail tracks, rails 2×4mm conductive PLA sunk 1mm into an HTPLA body, ball suspended riding both rails; 12×12×5mm end pads. **Rig A: ProtoPasta Composite Conductive PLA. Rig B: Amolen Conductive PLA (identical geometry — a controlled materials comparison).** Ball: 27mm/80g chrome steel. Electronics: ESP32 DevKitC, 12-bit ADC, 2kHz sampling, median-of-5.

## **2\. As-Printed Resistivity — datasheets vs. reality**

| Filament | Published | Measured as-printed (ρ \= R·A/L) | Verdict |
| ----- | ----- | ----- | ----- |
| ProtoPasta Conductive PLA | 15 Ω·cm (XY, printed part) | **13.5 / 17.9 Ω·cm** (rails A/B) | Spec is honest |
| Amolen Conductive PLA | 1.42 Ω·cm | **72.4 / 46.9 Ω·cm** | 33–51× worse than listed — the figure is evidently raw-material, not printed-part |

Practical lesson: print a coupon and measure before designing to a datasheet. Rail-to-rail isolation on both rigs: open (\>20MΩ). High-pressure probe tests confirmed the discrepancy is bulk trace resistance, not contact artifact.

## **3\. Detection Performance (free rolls on a tilted rail, \~110–150mm/s)**

| Session/Maker | Condition | Mean closure | Dropouts/roll | Longest gap |
| ----- | ----- | ----- | ----- | ----- |
| 1 PP (n=20) | As-built; pads with in-path screw holes | 97.85% | 16.4 | **pinned 8.5–10ms every roll** |
| 2 PP (n=20) | Pad holes masked | 99.37% | 7.6 | median 3.5ms |
| 3 PP (n=20) | \+ insulated release zone | 99.54% | 4.85 | ≤4.5ms (one 11ms outlier) |
| 3 Amolen w/ debris (n=8) | printed stringer across one rail | 99.11% | 3.3 | 7.5–18ms **pinned at \~60% of transit** |
| 3 Amolen clean (n=10) | stringer removed | **99.85%** | **1.7** | ≤4.5ms; three perfect 100.00% rolls |

Findings, in order of discovery:

1. **The pinned 9ms maximum was geometry, not physics-of-the-material:** screw holes centered in the ball path launched the ball (\~0.1mm hop, t=2√(2h/g)≈9ms) at the run's fastest point. Masking the holes eliminated the signature. → Design rule: nothing in the contact path.  
2. **Residual scattered outliers were operator release transients** (evidenced by scattered magnitudes/timings and a visible within-session learning curve: 8.6 → 6.5 → 4.5 dropouts/roll); an insulated drop-in zone removed them.  
3. **Defect localization works:** the gap-position field (`longestAt`) flagged repeatable long gaps at \~60% of transit on the Amolen rig; visual inspection found a PLA stringer lying across one rail at that position; removing it produced the best statistics of the campaign. The track diagnosed its own print defect.  
4. **Dropouts are mechanical, not electrical:** the Amolen rig ran \~2.5× the circuit resistance with *less* margin to threshold and produced *fewer* dropouts — surface mechanics dominate, and resistance headroom is irrelevant within this range.  
5. **Run-in is real and fast:** equivalent contact resistance fell \~52kΩ → \~31kΩ across 20 passes on fresh rails (avgClosed 1398 → 960 counts), monotonically. It might make sense to burnish before calibrating.

Bottom line: on clean track, 20–30ms debounce gives effectively perfect ball-event detection with either filament.

## **4\. Contact Resistance**

Static, settled ball: \~3–4kΩ per ball-rail contact (ProtoPasta), attributed to the resin-rich printed skin; improves with seating (visible settling from \~200 → 60–75 ADC counts over seconds) and with run-in. Rolling contact operates in a partially-seated regime (\~7kΩ equivalent circuit). None of this affects 3-wire position sensing (wiper carries no current) — it matters only for 2-wire threshold margins, which remain enormous.

## **5\. Analog Position Validation (3-wire)**

ProtoPasta rig, 4.96kΩ divider rail, 6.6kΩ pickup rail, no filter capacitor, alligator-clip wiring:

* Linear response \~10.6–12.2 ADC counts/mm across a 268mm window.  
* **Noise floor ±10 counts ≈ ±1mm** with ball present; readings immune to hand proximity.  
* Ball-absent state unambiguous: floating pickup shows large mains-hum swings; the stability contrast (±10 vs. hundreds of counts) is a capacitor-free presence discriminator.  
* End effects: ESP32 ADC honest window measured as \~0.05–3.2V (≈4mm and ≈7mm dead zones at the extremes at this scale); recoverable with small pad resistors at the divider ends if full-span resolution is needed.  
* Driven-pad clip contact resistance introduced fixed end offsets — absorbed entirely by two-point calibration; bolted terminals reduce it at the source.  
* The higher-impedance Amolen rig showed span compression when read capless (source impedance \~34kΩ blending with hum); a 10–47nF ADC capacitor is the specified fix for high-impedance dividers.

Demonstrated downstream of the sensing: single-pixel LED chase locked to the ball, sub-pixel 5-LED rainbow glow, position-to-pitch audio (four-octave glissando), and a complete tilt-controlled arcade game — all from the same three wires.

