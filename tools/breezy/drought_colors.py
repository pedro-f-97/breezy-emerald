#!/usr/bin/env python3
"""Write the six overworld drought color tables (graphics/weather/drought).

Each table maps a color, 4 bits per channel, to its warm and dry version;
a higher stage is a stronger effect. Run from the repository root.
"""
import struct

STRENGTHS = (0.30, 0.60, 0.82, 0.88, 0.94, 1.00)


def grade(r, g, b, k):
    light = 0.30 * r + 0.59 * g + 0.11 * b
    water = max(0, b - max(r, g))  # keep blue areas blue
    dry = max(0, g - max(r, b))    # turn greens towards straw
    return (r + k * (0.13 * light + 0.10 * r * (1 - r) + 0.24 * dry - 0.12 * water),
            g + k * (0.06 * light - 0.06 * dry + 0.07 * water),
            b * (1 - 0.24 * k) + k * 0.35 * water * b)


for stage, strength in enumerate(STRENGTHS):
    table = []
    for index in range(0x1000):
        channels = [(index >> shift & 0xF) / 15 for shift in (0, 4, 8)]
        r, g, b = (max(0, min(31, round(c * 31))) for c in grade(*channels, strength))
        table.append(r | g << 5 | b << 10)
    with open(f'graphics/weather/drought/colors_{stage}.bin', 'wb') as f:
        f.write(struct.pack('<4096H', *table))
