#!/usr/bin/env python3
"""Generate the ball-sweep-rails schematics (SVG + PNG).
Ball-Sweep Rails - MIT License. Requires: pip install schemdraw matplotlib
Run from this directory: python3 gen_schematics.py
"""
import schemdraw
import schemdraw.elements as elm

DPI = 200


def save(d, name):
    # transparent=False -> opaque white background (readable in dark-mode viewers)
    d.save(f"{name}.svg", transparent=False)
    d.save(f"{name}.png", dpi=DPI, transparent=False)
    print("wrote", name)


# ---------------------------------------------------------------- 1: detection
with schemdraw.Drawing(show=False) as d:
    d.config(fontsize=11)
    d += elm.Vdd().label('3V3')
    d += elm.Resistor().down().label('100kΩ\npull-up')
    d += (node := elm.Dot())
    d += elm.Line().right(1.6).at(node.center)
    d += elm.Tag().label('GPIO 34', 'right')
    d += elm.Line().down(0.6).at(node.center)
    d += elm.Resistor().down().label('rail A\n(printed,\n~2–7kΩ)', loc='bottom')
    d += elm.Switch().down().label('ball\n(+~3–8kΩ\ncontact)', loc='bottom')
    d += elm.Resistor().down().label('rail B\n(printed)', loc='bottom')
    d += elm.Ground()
    d += elm.Annotate().at(node.center).delta(-2.6, -0.4).label(
        'no ball: reads ~4095\nball on rails: reads low\n(20–30ms debounce ⇒ 100%)')
    save(d, '01_detection_2wire')

# ------------------------------------------------------- 2: analog position
with schemdraw.Drawing(show=False) as d:
    d.config(fontsize=11)
    d += elm.Vdd().label('3V3')
    d += elm.Line().down(0.5)
    d += (pot := elm.Potentiometer().down().label('rail A = divider\n(drive both\nend pads)', loc='top'))
    d += elm.Line().down(0.4).at(pot.end)
    d += elm.Ground()
    d += elm.Line().right(0.8).at(pot.tap)
    d += elm.Resistor().right().label('rail B (pickup)\ni ≈ 0 → contact R\ndrops out', loc='top')
    d += (adc := elm.Dot())
    d += elm.Line().right(1.4)
    d += elm.Tag().label('ADC\nGPIO 34', 'right')
    d += elm.Capacitor().down().at(adc.center).label('10–47nF\n(only if divider\n> ~30kΩ)', loc='bottom')
    d += elm.Ground()
    d += elm.Annotate().at(pot.tap).delta(1.2, 2.2).label('the ball IS the wiper')
    save(d, '02_analog_position_3wire')

# ------------------------- 3: LED strip power & data + buzzer (tag-and-fragment)
with schemdraw.Drawing(show=False) as d:
    d.config(fontsize=11)

    # ---- fragment 1: data path ----
    d += elm.Tag().at((0, 0)).left().label('GPIO 16')
    d += elm.Line().right(0.8).at((0, 0))
    d += elm.Resistor().right().label('330Ω', loc='top')
    d += elm.Line().right(0.8)
    d += (di := elm.Dot(open=True))
    d += elm.Label().at((di.center.x + 0.4, di.center.y)).label('DI (strip data in)', halign='left')

    # ---- fragment 2: strip power ----
    d += (psu := elm.SourceV().at((0.5, -6.0)).up().label('12V PSU', loc='left'))
    d += elm.Line().right(2.2).at(psu.end)                  # 12V lane
    d += (c_top := elm.Dot())
    d += elm.Line().right(1.6)
    d += (v12 := elm.Dot(open=True))
    d += elm.Label().at((v12.center.x + 0.4, v12.center.y)).label('12V (strip)', halign='left')
    d += elm.Line().right(2.2).at(psu.start)                # ground lane
    d += (gdot := elm.Dot())
    d += elm.Line().right(1.6)
    d += (sg := elm.Dot(open=True))
    d += elm.Label().at((sg.center.x + 0.4, sg.center.y)).label('GND (strip)', halign='left')
    d += elm.Capacitor().at(c_top.center).toy(psu.start).label('1000µF\nat strip', loc='bottom')
    d += elm.Dot().at((c_top.center.x, gdot.center.y))
    d += elm.Line().down(0.7).at(gdot.center)
    d += elm.Ground()
    d += elm.Line().down(1.4).at(sg.center)
    d += (bi := elm.Dot(open=True))
    d += elm.Label().at((bi.center.x + 0.4, bi.center.y)).label('BI (backup data) → GND', halign='left')
    d += elm.Line().left(1.6).at(bi.center)
    d += elm.Wire('-|').to(gdot.center)

    # ---- fragment 3: buzzer ----
    d += elm.Tag().at((0, -11.0)).left().label('GPIO 25')
    d += elm.Line().right(1.2).at((0, -11.0))
    d += (spk := elm.Speaker().right())
    d += elm.Line().down(0.8).at(spk.in2)
    d += elm.Ground()
    d += elm.Label().at((2.4, -9.6)).label('piezo / passive buzzer', halign='left')

    d += elm.Label().at((0.2, -13.6)).label(
        'Sensing rails: schematic 02.  Common ground: PSU−, strip GND, ESP32 GND all joined.\n'
        'The strip’s 12V never touches the ESP32.', halign='left')
    save(d, '03_strip_power_and_buzzer')

# ------------------- 4: display + audio expansion (tag-and-fragment)
with schemdraw.Drawing(show=False) as d:
    d.config(fontsize=11)

    # ---- OLED (I2C) ----
    d += elm.Label().at((3.2, 1.2)).label('SSD1306 OLED 128×64 (I2C addr 0x3C, 3.3V native)', halign='left')
    for i, (sig, tag) in enumerate([('VCC', '3V3'), ('GND', 'GND'),
                                    ('SCL', 'GPIO 22'), ('SDA', 'GPIO 21')]):
        y = -i * 1.1
        d += elm.Tag().at((0, y)).left().label(tag)
        d += elm.Line().right(2.4).at((0, y))
        d += (p := elm.Dot(open=True))
        d += elm.Label().at((p.center.x + 0.4, p.center.y)).label(sig, halign='left')

    # ---- MAX98357 I2S amp + speaker ----
    d += elm.Label().at((3.2, -5.2)).label('MAX98357 I2S amplifier (3.2W @ 4Ω)', halign='left')
    for i, (sig, tag) in enumerate([('VIN', '5V'), ('GND', 'GND'),
                                    ('BCLK', 'GPIO 27'), ('LRC', 'GPIO 14'), ('DIN', 'GPIO 26')]):
        y = -6.4 - i * 1.1
        d += elm.Tag().at((0, y)).left().label(tag)
        d += elm.Line().right(2.4).at((0, y))
        d += (p := elm.Dot(open=True))
        d += elm.Label().at((p.center.x + 0.4, p.center.y)).label(sig, halign='left')

    # speaker on amp output
    d += elm.Line().right(1.0).at((6.4, -7.5))
    d += (spk := elm.Speaker().right())
    d += elm.Label().at((6.2, -9.4)).label('OUT+ / OUT−  →  4Ω 3W speaker', halign='left')
    d += (o1 := elm.Dot(open=True).at((6.4, -7.5)))

    d += elm.Label().at((0.2, -13.0)).label(
        'Amp at modest volume runs from USB 5V; full loudness (~600mA peaks) wants 5V from a 12V→5V buck.\n'
        'All grounds common. OLED shares the I2C bus; no pull-ups needed (modules include them).', halign='left')
    save(d, '04_display_audio_expansion')

print('done')
