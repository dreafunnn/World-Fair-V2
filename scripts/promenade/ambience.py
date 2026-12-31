"""Give the opening passersby, stone arch and water their own positions.

Rebuild locally with Python 3 and FFmpeg. The sound in the rest of the
movie is carried over sample for sample from the extended cut.
"""
from array import array
from math import cos, exp, pi, sin, sqrt, tanh
from pathlib import Path
from random import Random
import subprocess
import sys
import wave

ROOT = Path(__file__).resolve().parents[2]
SOURCE = ROOT / 'assets/generated/audio/extended.wav'
OUT = ROOT / 'assets/scratch/promenade/arrival.wav'
RATE = 48000
SECONDS = 21
N = SECONDS * RATE
rng = Random(1915)
rand = rng.uniform


def floats(raw):
    data = array('f', raw)
    if sys.byteorder == 'big':
        data.byteswap()
    return data


def from_source(filters='anull'):
    return floats(subprocess.check_output([
        'ffmpeg', '-nostdin', '-v', 'error', '-t', str(SECONDS),
        '-i', str(SOURCE), '-af', filters, '-f', 'f32le', '-']))


def frames(points):
    """Smooth gain transitions, including at either side of a cut."""
    gains = array('f')
    for (start, a), (end, b) in zip(points, points[1:]):
        size = round(end * RATE) - round(start * RATE)
        if a == b:
            gains.extend(array('f', [a]) * size)
        else:
            gains.extend(a + (b - a) * (.5 - .5 * cos(pi * i / size)) for i in range(size))
    assert len(gains) == N
    return gains


def steps():
    """A leather heel meets stone, then the sole settles. Each strike has
    slightly different pressure, footwear resonance and a brief shuffle."""
    sounds = array('f', [0.0]) * (2 * N)

    def place(samples, start, gain, pan):
        # The far ear hears the transient slightly later.
        frame = round(start * RATE)
        spread = round(.00059 * RATE * pan)
        for channel, lag, factor in [(0, max(spread, 0), 1-pan), (1, max(-spread, 0), 1+pan)]:
            j = 2 * (frame + lag) + channel
            level = gain * sqrt(factor)
            for value in samples:
                sounds[j] += level * value
                j += 2

    def tap(start, gain, pan, pitch, hard=False, vault=False):
        pitch *= rand(.91, 1.095)
        sample = [0.0] * round(RATE * .18)
        # Pairs of short, inharmonic resonances in the shoe and paving.
        modes = [(151, .018, .55), (311, .012, .41), (746, .008, .39),
                 (1270, .008, .32), (2420, .004, .16)]
        if hard:
            modes = [(473, .014, .42), (920, .010, .37), (1950, .009, .5), (3830, .005, .25)]
        for offset, pressure in [(0, 1), (rand(.056, .089), rand(.32, .62))]:
            at = round(offset * RATE)
            for freq, decay, weight in modes:
                angle = 2*pi * freq * pitch * rand(.93, 1.07) / RATE
                a = 2*cos(angle)*exp(-1/(RATE*decay))
                b = -exp(-2/(RATE*decay))
                prev, now = 0., sin(angle)*weight*pressure
                for k in range(at, len(sample)):
                    sample[k] += now
                    prev, now = now, a*now + b*prev
            lo, hi = 0., 0.
            for k in range(at, len(sample)):
                t = (k - at) / RATE
                hi += .51 * (rand(-1, 1) - hi)
                lo += .045 * (hi - lo)
                sample[k] += (hi-lo) * pressure * (1.05*exp(-160*t) + .21*exp(-31*t))
        norm = gain / max(map(abs, sample))
        place(sample, start, norm, pan)
        if vault:
            # Opposite wall, then the crown of the vault and the distant opening.
            for delay, level, side in [(.033, .30, .60), (.048, .23, -.31), (.082, .15, .24)]:
                place(sample, start + delay + rand(-.002, .002), norm*level, side)
            for _ in range(25):
                delay = rand(.088, .59)
                place(sample, start+delay, norm*.125*exp(-6*delay), rand(-.86, .86))
        else:
            place(sample, start + rand(.019, .033), norm*.09, -pan*.71)

    # Each line follows one visitor, independent of the camera.
    for start, pace, pitch, pans, levels in [
        (.22, .54, .96, [-.33, -.26, -.19, -.07, .12, .72, .86], [.041,.063,.082,.112,.165,.127,.048]),
        (.56, .46, 1.4, [-.14, -.11, .02, .23, .53, .79, .85], [.044,.055,.081,.107,.113,.059,.023]),
        (8.56, .51, 1.1, [-.23, -.32, -.47, -.71, -.79, -.82], [.055,.115,.169,.144,.089,.053]),
        (16.41, .60, .92, [-.22, -.29, -.41, -.58, -.65, -.74], [.052,.068,.092,.088,.06,.037]),
    ]:
        for j, (pan, level) in enumerate(zip(pans, levels)):
            t = start + pace*j + rand(-.026, .026)
            tap(t, level, pan, pitch, vault=8 < start < 11)
            if start > 16 and j % 2 == 0:
                tap(t + rand(.115,.169), level*.82, pan-.08, .99, hard=True)
    return sounds


def mix():
    base = from_source()
    # Ease the two bass-heavy gusts and the high hiss of the passing spray.
    wind = from_source('bass=g=-9:f=185:w=0.72:t=q,highpass=f=65')
    spray = from_source('highpass=f=1600,lowpass=f=8400')
    # A filtered stretch of the opening plaza comes in from the opposite
    # side of the vault. Existing reflected voices remain audible behind it.
    crowd = from_source('highpass=f=152,lowpass=f=2700')
    arch = frames([(0,0), (8.27,0), (8.92,.70), (10.64,.93), (11.56,0), (21,0)])
    shoe = steps()
    shelter = frames([(0,0), (1.93,0), (3.38,1), (4.1,1), (4.84,.2), (7.8,0),
                      (11.05,0), (12.93,1), (13.78,1), (14.77,0), (21,0)])
    level = frames([(0,.97), (2,.97), (3.65,.73), (4.64,.97), (5.6,.93), (6.8,.78),
                    (8.21,.945), (9.3,.66), (10.8,.48), (11.9,.89), (13.28,.62),
                    (14.55,.92), (16.2,.96), (20,.96), (20.85,1), (21,1)])
    position = frames([(0,0), (4.27,0), (5.26,.20), (6.38,.42), (7.52,.28),
                       (8.62,0), (11.52,0), (12.68,-.36), (13.73,-.28),
                       (14.54,-.19), (15.30,.09), (15.79,.30), (16.08,0), (21,0)])
    for i in range(N):
        p = position[i]
        gain = level[i]
        w = shelter[i]
        for ch, side in ((0, -1), (1, 1)):
            j = 2*i + ch
            bed = base[j] + w*(wind[j] - base[j])
            v = gain * (bed * (1 + .52*p*side) + .58*p*side*spray[j]) + shoe[j]
            if arch[i]:
                # Reflect the crowd from each side at 42 and 84 ms.
                frame = int(.085*RATE + (i - 8.27*RATE)*.897)
                direct = crowd[2*frame + 1-ch]
                sidewall = crowd[2*(frame - round(.042*RATE)) + ch]
                farwall = crowd[2*(frame - round(.084*RATE)) + 1-ch]
                v += arch[i] * (.80*direct + .26*sidewall + .18*farwall)
            if abs(v) > .68:
                v = (.68 + .11*tanh((abs(v) - .68)/.11)) * (1 if v > 0 else -1)
            base[j] = v
    if sys.byteorder == 'big':
        base.byteswap()
    return subprocess.check_output([
        'ffmpeg', '-nostdin', '-v', 'error', '-f', 'f32le', '-ar', str(RATE),
        '-ac', '2', '-i', '-', '-f', 's24le', '-'], input=base.tobytes())


if __name__ == '__main__':
    OUT.parent.mkdir(exist_ok=True, parents=True)
    with wave.open(str(SOURCE), 'rb') as original, wave.open(str(OUT), 'wb') as result:
        assert original.getparams()[:4] == (2, 3, RATE, 83*RATE)
        result.setparams(original.getparams())
        opening = mix()
        assert len(opening) == 6*N
        result.writeframesraw(opening)
        original.setpos(N)
        result.writeframesraw(original.readframes(original.getnframes()-N))
