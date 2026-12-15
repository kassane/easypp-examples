#!/usr/bin/env python3
import subprocess
from easypp import generate


@generate("src/firmware/gba/*.ppm", "spritesheet_{stem}.inc")
def spritesheet(source, output):
    subprocess.run(["img2bytes", source, output], check=True)
