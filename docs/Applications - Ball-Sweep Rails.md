# **Applications**

Everything in this document is disclosed deliberately and broadly: each application described here is published prior art, free for anyone to build and impossible for anyone to patent. Deeper treatments of several items live in the lab notebook.

## **Games (working today)**

**Lumen Chase** (`firmware/LumenChase_v6`) — a tilt-track arcade game in the lineage of Taito's *Ice Cold Beer* (1983): a glowing zone appears on the LED strip; tilt the track to roll the ball into it; dwell one second to capture; the zone jumps and shrinks (7 LEDs → 1 over the 120-second game) while points per capture escalate. High scores persist in flash. The ball is also the UI: hold it steady to start — the machine has no buttons.

Researched-and-designed next titles (full concepts in `lab-notebook/20260815_rail_game_concepts.md`): **Tilt Dungeon** (1D dungeon crawler where the physical ball is the avatar — the Line Wobbler/TWANG genre inverted, with inertia as the game feel), **Rail Pong** (the light-ball volleys; the physical ball is a gravity paddle; a U-curved track gives a self-centering spring), **Summit Putt** (precision stop-in-the-window golf scored on settling quality — human ball-and-beam control as sport), **Beat Rail** (stop-the-light timing and on-beat rhythm play), **Tracer** (two player game where a lead player moves their ball however they like and the other player attempts to match the movement with minimal deviation on a second device)..

## **Kinetic art and installations**

The original context: community ball-machine installations where track segments sense, light, and sound as balls transit — transfer ramps that double as telemetry (every handoff between modules is an event with position, speed, and direction), light trails that follow balls, tone ramps whose pitch follows speed around loops and corkscrews. A handheld spin-off, the **Orbit Ring** (`lab-notebook/20260807_spinoff_handheld_orbit_ring.md`): a torus track on a handle — gyrate to orbit the ball; centripetal force *improves* rail contact with speed; light and sound follow. Orbit Ring could be easily gamified as well.

## **Education**

A printed **ball-and-beam apparatus** — the classic control-theory laboratory rig — for the price of filament and an ESP32, using the same resistive-rail sensing principle as commercial lab units costing thousands. Add the games as motivation and the telemetry as the lab data. Instrumented physics demos follow naturally: inclined-plane kinematics with real position/time data, energy-loss measurement from run-out curves, an instrumented Galton board.

## **Industrial directions (disclosed; unproven at industrial duty cycles)**

* **Parts-feeding track tooling with integral sensing.** Vibratory bowl feeder tracks today typically carry a single photoelectric part-presence sensor. Printed track tooling with full-length sensing rails would report queue *length*, localize jams by position, and — because feed tooling is already a consumable — self-report wear via resistance trend and request replacement.  
* **Wear-telemetry components.** Printed parts whose embedded conductive features report their own wear state by resistance trending; the acceptance-fingerprint \+ trend methodology in this repo is directly applicable. (Commercial embedded-wear-sensing components already exist; this is the zero-added-hardware printed variant.)  
* **Self-inspecting tracks / process monitoring.** The RollQA methodology — per-transit closure statistics with defect position tagging, SPC-style limits, and drift trending — generalizes to any system where a conductive rolling element traverses printed conductive features. See `lab-notebook/20260809_track_health_monitoring_fdc_concept.md`.  
* **Float and level readouts.** Any application where a conductive ball or float rides a track/tube and its position means something (level, flow, tilt), read electrically for the cost of two printed traces.

## **Human movement / Physical Therapy (speculative, disclosed)**

The position signal is a motor-control record: settle time, overshoot, dwell stability, and its frequency content (steadiness/tremor). A tilt-track game is therefore also a measurement instrument for balance and fine-motor training — rehabilitation gamification with objective metrics. Published here as a direction for qualified researchers; nothing in this repository is a medical device.

## **The 2D lattice (disclosed)**

Row/column conductive lattices on a plane — matrix-scanned, with printed insulating islands at crossings — localize one or more balls in (x, y); paired-bus variants add per-axis direction (planar quadrature). Applications: multi-ball game boards and art surfaces, position-tracked marble tables, sorting/inspection surfaces for conductive parts, and touch-plus-ball hybrid interfaces (human skin closes the same lattice). Architecture details: `lab-notebook/20260306_planar_encoding_and_capacitive_ports.md`