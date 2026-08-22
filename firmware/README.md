# Firmware

All sketches target ESP32 (Arduino core 3.x) + the Test B analog wiring; see docs/ guide for setup.

- RollQA_v2_1 — track acceptance test: per-roll closure/dropout/defect-position summaries
- PositionChase_v4 — single LED follows the ball (WS2815), with boot self-test + 2-point calibration
- RainbowTheremin_v5 — 5-LED positional-rainbow glow + position-pitch buzzer glissando
- LumenChase_v6 — the arcade game: 120s, shrinking zones, escalating points, NVS high score

Earlier bench sketches (v1 plotter, v3 theremin-only) live embedded in docs/20260808_esp32_mac_setup_and_plotter_guide.md.
