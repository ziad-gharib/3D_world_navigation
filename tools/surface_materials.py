"""Small, repeatable surface images used by the offline asset tools."""
import math
import random
from PIL import Image


def make_surface(color, kind='metal', width=256, height=256):
    image = Image.new('RGB', (width, height))
    pixels = image.load()
    noise = random.Random(24)
    for y in range(height):
        for x in range(width):
            if kind == 'wood':
                grain = math.sin(x * 0.22 + 1.4 * math.sin(y * 0.035))
                detail = 0.06 * grain + 0.025 * math.sin(x * 0.91 + y * 0.015)
            elif kind == 'fiber':
                detail = 0.035 * math.sin(x * 0.75 + y * 0.13)
            else:
                detail = 0.035 * math.sin(y * 1.7) + 0.015 * math.sin(x * 0.045)
            detail += noise.uniform(-0.018, 0.018)
            pixel = []
            for channel in color:
                value = round(channel + max(channel, 25) * detail)
                pixel.append(max(0, min(255, value)))
            pixels[x, y] = tuple(pixel)
    return image
