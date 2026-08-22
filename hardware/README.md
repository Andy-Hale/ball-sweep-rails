# Hardware

- `schematics/` — circuit schematics (PNG + SVG + the schemdraw Python source that generates them):
  - 01_detection_2wire — detection mode (pull-up, rails, ball-as-switch)
  - 02_analog_position_3wire — position mode (rail A as divider, ball as wiper, rail B pickup)
  - 03_strip_power_and_buzzer — WS2815 power/data wiring + buzzer
  - 04_display_audio_expansion — SSD1306 OLED (I2C) + MAX98357 I2S amp pin maps
  - Regenerate after edits: `python3 gen_schematics.py` (needs `pip install schemdraw`)
- `20260810_ws2815_wiring_diagram.png` / `.svg` — pictorial wiring incl. breadboard row map (38-pin DevKitC)
- Track CAD (STL + Fusion .f3d): being added — geometry: 295mm rails, 2x4mm conductive section sunk 1mm into insulating body, 12x12x5mm end pads (keep pads out of the ball path), ball 27mm.
