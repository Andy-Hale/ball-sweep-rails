# Prototype Queue — One-Page Reference

**Project:** KAM Conductive Filament Sub-System
**Date:** 2026-08-07
**Why this doc:** The prototype numbers (#1, #1A, #5, #1B, #2–4) were defined across four separate documents written in March. This consolidates them so the queue is legible in one place. Numbering preserved from the source docs.

---

## The Queue, In Order

| Order | # | Name | Question it answers | Print time | New cost | Defined in |
|-------|---|------|--------------------|-----------|----------|------------|
| 1 | **#1** | Two-trace detection strip | Does a rolling ball reliably close a circuit across two raised ProtoPasta traces? (THE go/no-go test for the whole sub-system) | ~30 min | $0 | Feasibility study §7.1 |
| 2 | **#1A** | V-groove flush bands | Do flush conductive bands in a V-groove beat raised traces on signal quality? (Decides the standard ramp architecture) | ~45 min | $0 | Rail concepts doc §4 |
| 3 | **#5** | Capacitive port detector | Can a pad buried 0.8mm under the surface detect a passing ball at >8:1 SNR? (Decides the IR break-beam replacement) | ~20 min | $0 | Planar/capacitive doc §5 |
| 4 | **#1B** | Analog position V-groove | Does an Amolen resistive track give clean absolute position + direction via voltage divider? | ~45 min | $0 | Direction sensing doc §6 |
| 5 | **#6** | Port-bridge smart segment *(proposed 2026-08-07, pending approval)* | Does the short exit→inlet bridge work as the standard sensing + LED handoff product? | ~40 min | $0* | This doc, below |
| 6 | **#2** | Transistor-amplified LED ramp | Does the "streak of light" effect work at ProtoPasta resistance levels? | ~1 hr | ~$5 components | Feasibility study §7.2 |
| 7 | **#3** | ESP32 + Charlieplexed bus + NeoPixels | Full position-tracked light chase with addressable LEDs | ~1.5 hr | ~$11 | Feasibility study §7.3 |
| 8 | **#4** | Tone ramp | Rising pitch from ball acceleration (crossing-interval → frequency) | ~1 hr | ~$4 | Feasibility study §7.4 |

\* assumes NeoPixel strip from the #3 shopping applies; $0 for the sensing portion.

**The gate:** everything through #6 costs nothing — the entire sensing strategy (contact go/no-go, ramp architecture, port sensor standard, position sensing, handoff product) resolves before the ~$95 Amazon order for #2–4. HTPLA confirmed on hand 2026-08-07 (plus CF/stiff/exotic stock and fluorescent HTPLA — see material adjacency note below).

**Material adjacency rule (2026-08-07):** plain unfilled HTPLA is the neighbor for conductive traces — same PLA-family chemical weld, matched print temps. Keep CF-filled and other filled materials ≥2–3mm from any trace (some carbon-filled blends are static-dissipative, and dragged fibers can compromise isolation boundaries), and don't put filled materials over buried capacitive pads. Fluorescent HTPLA is fully compatible next to conductive PLA — and under blacklight the carbon-black traces stay dead matte black against glowing surfaces, so the circuitry reads as visible dark linework (or hides on dark tracks).

---

## #6 Port-Bridge Smart Segment (proposed)

Andy's concept (2026-08-07): modules bolt together with minimal gap; the couple of inches between one module's exit and the next module's inlet is team-provided anyway for presence sensing — so make that bridge the standard smart product. Every transfer in the mesh gets detection + LED animation, and viewers see when a module is receiving a ball and about to act.

Design sketch for the prototype:

- ~60mm V-groove segment matching the port connector interface
- 2 buried capacitive pads (entry side, exit side) → transfer events, occupancy, speed
- Short analog position track for the LED chase. Note the filament flip at this scale: R = ρL/A means a 60mm × 3mm × 1.2mm track is ~2.5kΩ in **ProtoPasta** (ideal divider range) but only ~240Ω in Amolen. Amolen for long ramps, ProtoPasta for short bridges — both spools earn their keep.
- Direction sensing is unnecessary here — a handoff is one-way by definition. The capacitive pair alone sequences the animation; the analog track just makes it smooth.
- LED strip channel along the outside face, animation flows toward the receiving module ("incoming!")

Architectural bonus: bridge events are `ball_transfer(from_node, to_node)` — the edges of the mesh graph. The dashboard's live map can be built *entirely* from bridge telemetry, with zero instrumentation required inside any artist's node.

---

## Dashboard MVP (no purchase required)

The Pi + router (~$93) are for the installation. For bench work: Mosquitto + Node-RED on the laptop, phone hotspot for WiFi, prototypes publish from the bench. The telemetry pipeline gets proven the same week the first ramps print. Buy the Pi when there's a wall to mount it on.

---

## Status

| # | Status |
|---|--------|
| #1 | **COMPLETE — DETECTION PASSES; tape test closed it out 2026-08-09.** Taped-pad rerun: 99.37% closed raw (beats the original criterion unaided), 7.6 dropouts/roll, pinned 9ms max eliminated → pad-hole hypothesis confirmed (Andy). Residual outliers consistent with hand-release transients (operator learning curve visible in data). 40 rolls total on record. Next hardware: start-gate fixture (standard test equipment); firmware v2.1 adds longestAt tagging. Full data: `20260807_prototype_1_test_procedure.md` |
| #1B | **COMPLETE 2026-08-09 — analog position PROVEN.** ProtoPasta: linear ~11.3 counts/mm, ±1mm noise floor, capless through clips. Amolen: monotonic but span-compressed 3× (34k source impedance, no cap — artifact, not material); retest with 10–47nF when components arrive. Hygiene remaining: bolted terminals, per-track 2-point calibration (joins the acceptance test), series resistor at 3V3 end. Full data in test procedure doc |
| #5 | Print alongside #1B (same session, $0) |
| #1A | Parked until banded/discrete features are on the bench (continuous rails already proven by #1) |
| #6 | Approved 2026-08-07 |
| #2, #3, #4 | Blocked on ~$95 shopping list (feasibility §9) |

*Update this table as prints happen.*
