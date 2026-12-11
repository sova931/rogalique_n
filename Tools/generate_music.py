"""Generate the original Night Watch loop without third-party music samples."""
from array import array
from math import cos, exp, pi, sin, tanh
from pathlib import Path
import random
import wave

SAMPLE_RATE = 22050
DURATION = 16
FRAMES = SAMPLE_RATE * DURATION
random.seed(19)

def frequency(semitones):
    return 440.0 * 2.0 ** (semitones / 12.0)

# D minor, Bb major, G minor, A minor; soft pad, bass pulse, bell melody.
chords = [(-19, -7, -2, 5), (-23, -11, -4, 2), (-26, -14, -7, -2), (-24, -12, -5, 0)]
melody = [5, 0, -2, 0, 2, -2, -4, -7, -2, -7, -5, -2, 0, -5, -2, 0]
samples = array("h")
for i in range(FRAMES):
    t = i / SAMPLE_RATE
    chord = chords[int(t // 4)]
    local = t % 4.0
    # Smoothly inhale and exhale over each harmonic phrase.
    pad = 0.0
    for note in chord[1:]:
        f = frequency(note)
        pad += (sin(2*pi*f*t) + 0.15*sin(2*pi*2*f*t)) / 3.0
    pad *= 0.24 * (0.72 + 0.28*cos(2*pi*local/4.0))
    bass_f = frequency(chord[0])
    pulse = t % 1.0
    bass = 0.22 * exp(-pulse * 2.1) * (sin(2*pi*bass_f*t) + 0.20*sin(2*pi*2*bass_f*t))
    bell_f = frequency(melody[int(t)])
    bell = 0.10 * exp(-2.8*(t % 1.0)) * (sin(2*pi*bell_f*t) + 0.30*sin(2*pi*2*bell_f*t))
    # Quiet wind adds texture; no copyrighted audio is sampled.
    wind = 0.007 * (random.random() * 2 - 1)
    edge = min(1.0, t / 0.2, (DURATION - t) / 0.2)
    samples.append(int(18500 * tanh((pad + bass + bell + wind) * max(0.0, edge))))

target = Path(__file__).resolve().parents[1] / "XYZRoguelike" / "Resources" / "Music" / "NightWatch.wav"
target.parent.mkdir(parents=True, exist_ok=True)
with wave.open(str(target), "wb") as out:
    out.setnchannels(1)
    out.setsampwidth(2)
    out.setframerate(SAMPLE_RATE)
    out.writeframes(samples.tobytes())
print(target)
