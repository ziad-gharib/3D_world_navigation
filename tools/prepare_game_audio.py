"""Prepare the downloaded CC0 sources listed in assets/audio/README.md.

Preparation only: pip install numpy soundfile
Run from the repository root after placing sources in build/audio-sources.
The game uses the exported WAVs and does not need Python or these source packs.
"""

from pathlib import Path
import hashlib
import json
import shutil

import numpy as np
import soundfile as sf

RATE = 44100
SOURCE = Path("build/audio-sources")
STAGING = SOURCE / "prepared"
DESTINATION = Path("assets/audio")
used_sources = {}


def read(name, speed=1.0):
    matches = list(SOURCE.rglob(name))
    matches = [p for p in matches if STAGING not in p.parents]
    if len(matches) != 1:
        raise RuntimeError("Expected one downloaded source: " + name)
    path = matches[0]
    used_sources[str(path.relative_to(SOURCE))] = hashlib.sha256(path.read_bytes()).hexdigest()
    data, rate = sf.read(path, always_2d=True, dtype="float32")
    if data.shape[1] == 1:
        data = np.repeat(data, 2, axis=1)
    positions = np.arange(0, len(data) - 1, rate * speed / RATE)
    output = np.zeros((len(positions), 2), dtype=np.float32)
    for channel in range(2):
        output[:, channel] = np.interp(positions, np.arange(len(data)), data[:, channel])
    output -= np.mean(output, axis=0)
    peak = np.max(np.abs(output))
    if peak > 0:
        output *= 0.7 / peak
    return output


def fade(data, seconds=0.02):
    data = data.copy()
    length = min(int(seconds * RATE), len(data) // 2)
    if length:
        ramp = np.linspace(0, 1, length)[:, None]
        data[:length] *= ramp
        data[-length:] *= ramp[::-1]
    return data


def empty(seconds):
    return np.zeros((round(seconds * RATE), 2), dtype=np.float32)


def add(output, source, start, gain=1.0):
    first = round(start * RATE)
    length = min(len(source), len(output) - first)
    if length > 0:
        output[first:first + length] += source[:length] * gain


def motor(output, source, start, end, gain=0.35):
    length = round((end - start) * RATE)
    repeated = np.tile(source, (length // len(source) + 1, 1))[:length]
    add(output, fade(repeated, 0.14), start, gain)


def export(name, data, loop=False):
    if loop:
        # Blend the tail into the beginning so a repeated background has no click.
        length = round(0.04 * RATE)
        blend = np.linspace(0, 1, length)[:, None]
        data[:length] = data[-length:] * (1 - blend) + data[:length] * blend
        data = data[:-length]
    else:
        data = fade(data)
    rms = np.sqrt(np.mean(data * data))
    peak = np.max(np.abs(data))
    gain = min(0.16 / max(rms, 0.0001), 0.72 / max(peak, 0.0001))
    sf.write(STAGING / name, data * gain, RATE, subtype="PCM_16")


def prepare():
    STAGING.mkdir(parents=True, exist_ok=True)
    export("hall_carnival_loop.wav", read("carnivalrides.ogg"), True)
    export("arcade_music_loop.wav", read("menu.wav"), True)
    export("horror_room_loop.wav", read("horror_source.wav"), True)
    export("tile_step.wav", read("footstep_concrete_001.ogg"))
    export("soft_bump.wav", read("impactSoft_medium_000.ogg"))
    export("ui_click.wav", read("click_001.ogg"))
    export("scene_chime.wav", read("confirmation_002.ogg"))

    # Low electric motors, small mechanisms and game-like electronic cues.
    slow_motor = read("engineCircular_000.ogg", 0.7)
    spinner = read("engineCircular_002.ogg", 1.1)
    car_motor = read("spaceEngineSmall_002.ogg", 0.9)
    latch = read("metalLatch.ogg")
    metal = read("impactMetal_light_001.ogg")
    open_shutter = read("doorOpen_001.ogg", 0.7)
    close_shutter = read("doorClose_001.ogg", 0.7)
    chime = read("powerUp3.ogg")

    output = empty(10)
    motor(output, slow_motor, 0.1, 9.8)
    add(output, latch, 0.02, 0.2)
    add(output, latch, 9.65, 0.15)
    export("ferris_motor.wav", output)

    output = empty(6)
    motor(output, slow_motor, 0.1, 3.6)
    add(output, latch, 3.55, 0.25)
    motor(output, read("spaceEngine_000.ogg", 1.25), 4.8, 5.85, 0.3)
    add(output, read("impactSoft_heavy_000.ogg"), 5.7, 0.35)
    export("drop_tower.wav", output)

    output = empty(8)
    motor(output, spinner, 0.1, 7.8, 0.3)
    for time in [1.5, 3.5, 5.5, 7.2]:
        add(output, metal, time, 0.1)
    export("swings_motor.wav", output)

    output = empty(8)
    motor(output, car_motor, 0.9, 7.1, 0.4)
    add(output, read("pepSound1.ogg"), 0.05, 0.15)
    export("bumper_car.wav", output)

    output = empty(4.5)
    add(output, read("metalPot1.ogg"), 0.05, 0.2)
    # Edited dry impacts act as stylized individual kernel pops, not a recording.
    times = [0.4, 0.72, 1.08, 1.23, 1.6, 1.72, 2.0, 2.12, 2.33, 2.55, 2.8, 3.03]
    for i in range(len(times)):
        pop = read("impactGeneric_light_00" + str(i % 5) + ".ogg", 1.2 + (i % 3) * 0.1)
        add(output, pop, times[i], 0.3 + (i % 3) * 0.06)
    add(output, read("metalPot2.ogg"), 3.95, 0.2)
    export("popcorn_machine.wav", output)

    output = empty(6)
    motor(output, spinner, 0.15, 5.6, 0.3)
    add(output, read("confirmation_001.ogg"), 5.45, 0.18)
    export("candy_spinner.wav", output)

    output = empty(4.5)
    motor(output, slow_motor, 0.05, 1.8, 0.18)
    add(output, open_shutter, 0.05, 0.4)
    add(output, latch, 1.65, 0.18)
    motor(output, slow_motor, 3.24, 4.45, 0.18)
    add(output, close_shutter, 3.3, 0.4)
    add(output, latch, 4.25, 0.18)
    export("ticket_shutter.wav", output)

    output = empty(3)
    for name, time in [("threeTone1.ogg",0.05),("pepSound2.ogg",0.9),("pepSound3.ogg",1.5),("highUp.ogg",2.2)]:
        add(output, read(name), time, 0.35)
    export("arcade_play.wav", output)

    output = empty(3)
    motor(output, spinner, 0.05, 1.2, 0.25)
    add(output, latch, 1.1, 0.25)
    motor(output, spinner, 2.16, 2.9, 0.25)
    add(output, latch, 2.75, 0.2)
    export("claw_lift.wav", output)

    output = empty(3)
    add(output, chime, 0.05, 0.45)
    add(output, read("glass_003.ogg", 0.85), 1.3, 0.3)
    add(output, read("confirmation_002.ogg"), 2.35, 0.2)
    export("prize_spin.wav", output)

    output = empty(3)
    add(output, read("powerUp10.ogg", 0.8), 0.05, 0.4)
    add(output, read("glass_004.ogg", 0.7), 1.3, 0.25)
    add(output, read("lowDown.ogg"), 2.15, 0.25)
    export("statue_magic.wav", output)

    output = empty(1.2)
    add(output, read("glitch_003.ogg", 0.55), 0.02, 0.4)
    add(output, read("impactBell_heavy_002.ogg", 0.5), 0.1, 0.4)
    export("horror_transition.wav", output)

    files = list(STAGING.glob("*.wav"))
    if len(files) != 19:
        raise RuntimeError("Expected all 19 replacement WAVs before replacing old audio")
    for path in files:
        data, rate = sf.read(path)
        if rate != RATE or not np.isfinite(data).all() or np.max(np.abs(data)) > 0.73:
            raise RuntimeError("Invalid prepared audio: " + str(path))
    # Replace audio only after every new file was successfully prepared and checked.
    for path in DESTINATION.glob("*.wav"):
        path.unlink()
    for path in files:
        shutil.copy2(path, DESTINATION / path.name)
    (DESTINATION / "sources.json").write_text(json.dumps(used_sources, indent=2) + "\n")
    print("Replaced old audio with", len(files), "downloaded/edited CC0 WAVs")


if __name__ == "__main__":
    prepare()
