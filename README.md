# Ball-Sweep Rails

**Position sensing where the track is the sensor: a rolling steel ball on multi-material 3D-printed conductive rails.**

A standard 1-1/16" (27mm) chrome steel pinball rolling on two co-printed conductive-PLA rails becomes, simultaneously: a switch (2-wire detection), a potentiometer wiper (3-wire absolute position, ±1mm demonstrated), a speedometer and direction sensor (slope of the position signal), and a rolling test probe that localizes the track's own defects and reports its own wear. The entire sensing element is printed in one job on a dual-nozzle FDM printer — no discrete sensors, no mounting, no alignment. Add an LED strip and a buzzer and the track plays light and music; add a game loop and it's an arcade machine.

**See it in a finished device:** [TiltRail](https://github.com/Andy-Hale/TiltRail) is a handheld balance game built on this sensing method, with its own control board, firmware and step-by-step assembly guide.

Built at Andrew Hale's home workshop. Released under the **MIT and CERN Licenses** as an open, broad defensive publication: everything described in this repository is placed in the public domain of ideas — free for anyone to build, sell, and improve, and available to no one to patent.

**First public disclosure date:** 2026-08-21

---

## How It Works

**Detection (2 wires).** Two parallel conductive-PLA rails, printed flush into an insulating HTPLA body, separated by the printed insulator. A conductive ball bridging both rails closes the circuit — read with one GPIO and a pull-up. Measured on the bench rig: 99.4–99.9% raw closure during free rolls at ~110–150mm/s, every gap ≤5ms on clean track; a 20–30ms debounce yields 100% reliable event detection. (Railway track circuits have used this principle at continental scale since 1872 — a train's axles shorting the two running rails. This project shrinks it onto a printer bed.)

**Absolute position (3 wires).** Drive one rail as a voltage divider (3.3V and GND at its two ends); the second rail is a zero-current pickup; the ball is the wiper. Because the ADC draws ~nothing through the pickup, the ball's contact resistance (measured: 3–4kΩ per contact on ProtoPasta, printed-surface skin effect) falls out of the measurement. The readout is ratiometric — filament resistivity drift cancels, and position resolution is set by geometry, not material. Demonstrated: linear response at ~11 counts/mm over a 268mm window, **±1mm noise floor**, through alligator clips, with no filter capacitor.

**Speed & direction** come free as the slope and sign of the position signal. **Quadrature variants** (offset conductive band patterns on the two rail faces, or paired bands with a common rail) give discrete direction-coded encoding. **Capacitive variants** bury a conductive pad 0.8mm under any-color surface and read it with an ESP32 touch pin — contactless detection with zero wear.

**The 2D lattice.** Rows and columns of conductive rails (or raised grid lines) on a plane/contour, scanned matrix-style: a ball bridging a row and column reports its (x, y). Multi-ball capable with standard anti-ghosting scan techniques. The planar quadrature variant encodes 2D position + direction of travel from four bus wires.

**Self-diagnosing tracks.** Because every transit is a measurement, the track inspects itself: an acceptance fingerprint (per-roll closure %, dropout count/length/position) taken at commissioning; defect *localization* by position tagging (a stray PLA stringer on this rig announced itself as repeatable 8–18ms dropouts pinned at 60% of transit — removed, statistics went to 99.85% with perfect rolls); wear trending via contact-resistance drift (a live run-in curve was captured: ~52kΩ → ~31kΩ over 20 passes). Semiconductor-style SPC/FDC process monitoring, on a toy. See `docs/design_guide.md` and the notebook's FDC concept.

## Measured Results (summary — full report in `docs/test_results.md`, raw data in `/data`)

| Quantity | Result |
|---|---|
| As-printed resistivity, ProtoPasta Conductive PLA | 13.5–17.9 Ω·cm (matches 15 Ω·cm spec) |
| As-printed resistivity, Amolen Conductive PLA | 46.9–72.4 Ω·cm (vs. 1.42 claimed!) |
| Ball contact resistance (static, settled) | ~3–4kΩ/contact; improves with seating and run-in |
| Detection closure, clean track, free rolls | 99.4–99.9% raw; all gaps ≤5ms; 3 perfect 100% rolls recorded |
| Characteristic micro-bounce | ~9ms flight ≈ 0.1mm hop off a 3.4mm hole edge (design rule: nothing in the contact path) |
| Analog position | ~11 counts/mm, ±1mm noise, linear; ESP32 ADC honest window measured 0.05–3.2V |
| Run-in | contact resistance ≈halves over first 20 passes (burnish before threshold calibration) |

## Applications (disclosed broadly and deliberately)

Games and kinetic art (tilt-track arcade games — see `docs/applications.md` — light-chase installations, smart transfer ramps for pinball sharing machines, a handheld orbit-ring toy); **education** (a printed ball-and-beam control-lab apparatus for the price of filament; instrumented physics demos); **parts feeding** (printed vibratory-feeder track tooling with integral full-length part sensing: queue length, jam localization, wear self-reporting); **wear-telemetry components** (printed parts whose embedded conductive features report their own wear by resistance trend); **motor-skill assessment and rehabilitation** (the position signal spectrally contains steadiness/tremor information; settle time and dwell stability are motor-control metrics); level/tilt/flow-float readouts; tangible and accessible interfaces; multi-ball planar tracking surfaces via the lattice.

## Prior Art, Acknowledged With Respect

This project stands on old, good ideas: railway track circuits (1872); ball-bridge and rollover switches (pinball, a century of them); the resistive-rail ball-position sensing of classic **ball-and-beam control laboratory apparatus** (e.g., Quanser's, where a steel ball rides a resistive rail as a potentiometer wiper); matrix keyboard scanning; the printed-conductive-sensor research literature; commercial embedded-wear-sensing components. What this repository contributes is the *synthesis*: monolithic multi-material FDM printing of complete sensing tracks and lattices — flush co-planar bands, embedded buses and vias, printed-in capacitive pads — plus the self-diagnosis methodology, working firmware, quantified bench data, and the games. To our knowledge that synthesis was not previously published; it is hereby unpatentable by anyone, including us.

## Repository Map

- `docs/` — start here: **design_guide** (architectures + design rules), **build_and_test_guide** (print → wire → firmware → calibrate), **test_results** (the measured campaign), **applications** (games, art, education, industrial directions, the 2D lattice)
- `docs/lab-notebook/` — the unedited working notes the project was actually built with: full feasibility studies, physics research, test logs, dead ends and all. Kept for provenance and disclosure completeness; personal voice intact.
- `firmware/` — Arduino/ESP32 sketches: roll-QA acceptance test (v2.1), position→LED chase (v4), rainbow glow + theremin (v5), **Lumen Chase** arcade game (v6)
- `hardware/` — wiring diagrams (PNG + editable SVG); track CAD (STL/F3D) *(being added)*
- `data/` — 80 instrumented rolls and static measurements as CSV
- `media/` — photos and demo video *(being added)*

## Quick Start

Print two conductive rails (2×4mm section, ball-gauge spacing) flush into an insulating body — dual-nozzle FDM, conductive PLA + any PLA-family structural filament, pads outside the ball path. Wire 3V3—rail A—GND, rail B—ADC pin. `analogRead()`. That's a position sensor. Everything else in this repo is elaboration and joy.

## License & Citation

This project is fully open source — software *and* hardware:

| Content | License | File |
|---|---|---|
| Firmware, scripts, and code (`firmware/`, `hardware/schematics/gen_schematics.py`) | MIT (`SPDX: MIT`) | [LICENSE](LICENSE) |
| Hardware designs — track geometry/CAD, schematics, wiring diagrams, the printed sensing structures and all mechatronic design material (`hardware/`, hardware content of `docs/`) | CERN Open Hardware Licence v2, Permissive (`SPDX: CERN-OHL-P-2.0`) | [LICENSE-HARDWARE](LICENSE-HARDWARE) |
| Documentation, data, and media (`docs/`, `data/`, `media/`) | MIT or CERN-OHL-P-2.0, at your option | both |

The CERN-OHL-P explicitly grants the rights that matter for physical things: **make, use, modify, sell, and distribute products** based on these designs, with notice preservation as the only ask — and its §6 includes a patent-peace clause (patent-litigate over these designs and your license terminates). Note that what prevents anyone from *patenting* this technology is not the license but this publication itself: everything disclosed here is prior art.

If this work is useful in research, cite the Zenodo DOI: https://doi.org/10.5281/zenodo.22054586

Built by **Andrew Hale** (Past Lives makerspace member), with AI-assisted engineering.
