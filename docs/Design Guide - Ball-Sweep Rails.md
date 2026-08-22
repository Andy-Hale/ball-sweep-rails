# **Design Guide**

How ball-sweep rails work, the sensing architectures available, and the design rules that make them reliable. All numbers here were measured on the reference rigs (see `test_results.md`).

## **1\. The Core Idea**

A conductive ball rolling on two conductive rails is a moving electrical contact. Print those rails from conductive filament, flush into an insulating printed body, and the *track itself* becomes the sensor — no discrete components at the sensing location, no mounting, no alignment. A dual filament FDM printer produces the complete sensing structure in one job.

Chrome steel pinballs (1-1/16" / 27mm, 80g) are ideal: excellent conductors, heavy enough for reliable contact pressure (\~0.4N per rail), standardized, cheap.

## **2\. Sensing Architectures**

### **2.1 Detection (2 wires)**

Two parallel rails; the ball bridges them; read with a GPIO and a pull-up resistor (\~100kΩ works well against typical printed-trace resistances). Closed-circuit resistance depends on rail geometry, filament, and where the ball sits — expect \~5–50kΩ with carbon-black conductive PLA. That is far too resistive to ring a bell directly, but trivial for a microcontroller to detect.

Key behavioral facts, measured: raw closure during free rolls on clean track is 99.4–99.9%; the gaps that do occur are 0.5–5ms micro-dropouts from surface texture. **A 20–30ms debounce yields effectively perfect event detection.** Contact quality *improves* over the first \~20 passes as the ball burnishes the rails (contact resistance roughly halves) — it may be good practice to burnish new tracks before calibrating thresholds.

### **2.2 Absolute position (3 wires)**

Drive one rail as a voltage divider — supply at one end pad, ground at the other. The second rail is a pickup connected to an ADC input; the ball is the potentiometer wiper. Because the ADC draws essentially no current through the pickup, **the ball's contact resistance (measured 3–4kΩ per contact) drops out of the measurement**, and the reading is *ratiometric* — filament resistivity and its drift cancel; resolution is set purely by geometry.

Demonstrated performance: linear response, ±1mm noise floor at 500Hz update rate over a 295mm track, with no filter capacitor. Practical notes:

* Keep the divider's total resistance in the \~1–50kΩ range. Source impedance rises with rail resistance; above \~30k, add a 10–47nF reservoir capacitor at the ADC pin and median-filter.  
* Contact resistance *does* matter at the **driven end pads** — use bolted ring-terminal connections, not spring clips, and absorb residual offsets with a two-point calibration (see build guide).  
* ESP32 specifics: the ADC's honest window at 11dB attenuation is \~0.05–3.2V (measured); pad the divider with small end resistors if the full physical span must be resolved, or accept \~4–7mm end dead zones.  
* Speed and direction come free as the slope and sign of the position signal.

### **2.3 Quadrature and banded encodings**

For discrete, drift-proof encoding: alternate conductive bands with insulating gaps along the rail faces. Variants, in increasing capability:

* **2-wire banded**: alternating bands on the two faces; crossing rate gives speed. No direction.  
* **3-wire paired-band**: closely-spaced A/B band pairs on one face, continuous common on the other; intra-pair crossing order (A→B vs B→A) gives direction.  
* **4-wire face quadrature**: bands alternating between buses A/B on one face and C/D on the other, offset a quarter pitch. The ball's two natural contact lines produce a 4-state Gray sequence — direction, speed, and incremental position, scanned with simple drive/sense logic. Geometry floor with 0.4mm nozzles: \~3mm bands, \~2mm isolation gaps → \~10mm pitch, 2.5mm resolution.

A caution from experience: naive "quadrature from 2 wires" schemes are direction-blind — with only two buses, the sole measurable is their mutual continuity, which cannot distinguish the state order. Budget the extra conductors.

### **2.4 Related idea 1: Capacitive (without rails, contactless) detection**

Bury a conductive pad 0.4–0.8mm beneath the running surface and read it with a capacitive-touch-capable pin (ESP32 has 10). The steel ball's mass shifts the pad's capacitance through the insulator: at 0.8mm burial, expect roughly 8–12:1 signal-to-noise. Zero wear, invisible under any surface color, one wire per pad. Best for presence detection at ports and junctions; direct-contact rails remain better for continuous measurement.

### **2.5 Related idea 2: Planar detection**

Rows and columns of conductive traces on a plane (horizontal and vertical rails buried with contact pads above, or rails at crossings), each set on its own bus group, scanned matrix-style: a ball bridging a row and a column reports (x, y). Multi-ball works with standard anti-ghosting scan patterns from keyboard-matrix practice. A planar quadrature variant — paired row buses and paired column buses — yields 2D position *and* direction of travel from four bus wires. Crossings need small printed insulating islands (or layer separation) to keep rows and columns isolated; a 27mm ball spans these gaps trivially.

## **3\. Design Suggestions**

1. **Rails must be smooth and straight.** No holes, seams, fastener heads, or geometry changes where the ball rolls. In early tests, a 3.4mm screw hole was left exposed at the exit of the rails, and produced a metronomic \~9ms dropout (a \~0.1mm ballistic hop off the hole rim) on every roll. Put connection pads *outside* the ball's travel.  
2. **Print conductive features in the XY plane.** Through-layer (Z) conductivity is expected to be several times worse than in-plane. Route rails as continuous in-plane beads; keep printed vias short.  
3. **Isolation gaps ≥2mm** between conductors that must stay separate (guards against inter-material contamination at boundaries).  
4. **Expect as-printed resistivity, not datasheet resistivity.** One tested filament printed at its published spec; another printed 33–51× worse than its listing (possibly a raw-material figure). Print a coupon and measure before designing around a number. (Full comparison in `test_results.md`.)  
5. **Fasteners as connections:** M3 through-bolt \+ nut \+ ring terminal with flat washers on both faces beats heat-set inserts for electrical joints in conductive PLA (clamped-face pressure contact; no reflowed-skin lottery). Snug torque, re-tighten after a day (polymer creep), nyloc nuts where there's vibration.  
6. **Materials:** conductive PLA bonds only to PLA-family structural filament (chemical weld at matched temps, \~215–225°C). Keep carbon-fiber-filled and other filled filaments ≥2–3mm from traces, and never over buried capacitive pads.  
7. **Design for run-in:** contact resistance improves markedly over the first \~20 passes. Burnish, then calibrate.  
8. **The track can inspect itself.** Per-roll statistics (closure %, dropout count, longest gap *and its position in transit*) localize physical defects — a stray PLA stringer across one rail announced itself as repeatable long gaps pinned at 60% of transit, and vanished from the statistics when removed. Consider performing an acceptance test with every track (see `firmware/RollQA_v2_1`), fingerprint at commissioning, and trend contact resistance for wear. Details: `lab-notebook/20260809_track_health_monitoring_fdc_concept.md`.

## **4\. Reference Geometry (the proven starting point)**

Rails 2×4mm cross-section, sunk 1mm into the insulating body (1mm proud), spaced for the ball to ride both; 295mm length; 12×12×5mm end pads outside the ball path with 3.4mm clearance holes for M3 terminals. Conductive filament \~220°C, structural PLA-family \~215–220°C, slow perimeters on conductive, 100% infill on traces. A V-groove or twin-rail cradle self-centers the ball.