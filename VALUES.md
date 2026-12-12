# ASM Leviasynth values: from stored numbers to what the screen shows

> **Work in progress.** See the [README](README.md).

## Common scalings ✓

| Shown on screen | Stored | Convert |
|---|---|---|
| 0.0 … 128.0 (levels, cutoff, sustain…) | 0–1024 | `raw / 8` |
| −64.0 … +64.0 (amounts, velocity, PolyAT, pan) | 0–1024, 512 = 0 | `(raw − 512) / 8` |
| −128.0 … +128.0 (osc ENV Level, mod-matrix and macro depth) | 0–1024, 512 = 0 | `(raw − 512) / 4` |
| Osc keytrack −200 … +200 % | 0–400 | `raw − 200` |
| Filter keytrack −200 … +200 % | 0–1024, 512 = 0 % | `(raw − 512) · 200 / 512` (768 = 100 %) |
| Osc feedback % | 512 = 0 % | `(raw − 512) / 512 · 100` (939 = 83.4 %) |
| Keyscale depth 0–100 % | 0–1024 | `raw / 10.24` |
| Keyscale / velocity curves | 0–128, 64 = Linear | `raw − 64` |
| Tempo 30.0–240.0 | 300–2400 | `raw / 10` |
| FX Dry/Wet 0–100 % | 0–1024 | `raw / 10.24` (or display table t7) |

## Display tables shared with the Hydrasynth ✓

The ASM Leviasynth uses the **same raw-value-to-display tables as the ASM Hydrasynth** for times and FX values. Every time and FX value read off a Leviasynth screen so far matched them exactly (see [VERIFICATION.md](VERIFICATION.md)). The tables are public in two places:

- **hydrasynth-editor** ([privatepublic-de/hydrasynth-editor](https://github.com/privatepublic-de/hydrasynth-editor), MIT): `src/params/generated.ts`, array `DISPLAY_TABLES`, indexed by raw value. The `t`*n* numbers below are its indices (checked at commit `7b8df27`).
- **Edisyn** ([eclab/edisyn](https://github.com/eclab/edisyn), Apache-2.0): `edisyn/synth/asmhydrasynth/ASMHydrasynth.java`, the same data as Java arrays.

| Leviasynth field | Table | Raw range | Shown |
|---|---|---|---|
| Envelope Attack, Hold (Speed = Fast) | t9 | 0–1024 | 0 ms … 36 s |
| Envelope Decay, Release (Speed = Fast) | t11 | 0–1024 | 0 ms … 60 s |
| Envelope Delay (Speed = Fast) | t13 | 0–127 | 0 ms … 32 s |
| LFO Delay | t13 (five readings in Fast mode). One reading of raw 1 showed 2 ms, which fits 2 × t13 if that LFO was in Slow mode, as Slow envelope Delay is (not checked) | 0–127 | 0 ms … 32 s |
| BPM-synced envelope segment (separate words: env w9–w13, osc w27–w31) | t10 | 0–27 | 0, 1/64 T … 64 |
| BPM-synced LFO rate, Fast | t18 | 0–26 | 64, 32, 24, 16, 12, 8, 1/1 D … 1/64 T |
| BPM-synced LFO rate, Slow | 0–12: `272 − 16·raw` bars; 13–26: t18[raw − 13] | 0–26 | 272', 256' … 80', 64' … 1/4 |
| BPM-synced LFO delay and fade-in | t10; Slow: t10[raw + 13] | 0–27 | Fast 1/64 T …; Slow starts at 1/4 |
| Attack curve | t8 | 0–128 | Exp −64 … Linear … Log 64 |
| Decay / Release curve | t12 | 0–128 | Log −64 … Linear … Exp 64 |
| LFO Fade-in | **not t16**: 100 ms per step (1 = 100 ms) | 0–127 | 0 ms … 12.7 s |
| Delay time | t5 | 0–1024 | 1.0 ms … 3.00 s |
| Delay synced division | t10[raw + 1] | 0–20 | 1/64 T, 1/64, 1/32 T, 1/64 D, 1/32, 1/16 T, 1/32 D, 1/16, 1/8 T, 1/16 D, 1/8, 1/4 T, 1/8 D, 1/4, 1/2 T, 1/4 D, 1/2, 1/1 T, 1/2 D, 1/1, 1/1 D |
| Reverb time | t40 | 0–1024 | 120 ms … 90 s, Freeze |
| Reverb pre-delay | t39 | 0–1024 | 0.5 … 250 ms |
| FX Dry/Wet | t7 | 0–1024 | 0.0 … 100.0 % |

The INIT patch stores 96 in every curve, which the screen shows as **Log 32** (attack) and **Exp 32** (decay, release). Nothing is linear by default.

**Not shared:** the LFO rates (the Leviasynth has Slow and Fast ranges; the Hydrasynth has one), the unsynced vibrato rate, and the Slow-mode envelope times below.

## Envelope times, Speed = Slow ✓

Slow mode has its own lists with round values, indexed by step = raw >> 3. ENV 1–5 in Slow mode (their Speed Mode word, w7) use the same lists as the oscillator envelopes. Attack and Hold share one list, and Decay and Release another, like Fast mode. Both lists are straight stretches with round step sizes, exact at every point read (K2 on the screen, K7 and later rounds over NRPN):

| Step | 0–20 | 20–35 | 35–45 | 45–55 | 55–70 | 70–76 | 76–98 | 98–106 | 106–113 | 113–128 |
|---|---|---|---|---|---|---|---|---|---|---|
| Attack / Hold, s per step | 0.1 | 0.2 | 0.5 | 1 | 2 | 5 | 5 | 5 | 10 | 20 |
| Decay / Release, s per step | 0.1 | 0.2 | 0.5 | 1 | 2 | 5 | 10 | 20 | 20 | 20 |

So both start at 0 and reach 2 s at step 20, 5 s at 35, 10 s at 45, 20 s at 55 and 50 s at 70. Attack/Hold then reaches 230 s at 106, 300 s at 113 and 600 s at 128; Decay/Release reaches 80 s at 76, 300 s at 98 and 900 s at 128.

Points read — Attack/Hold steps 1, 2, 5, 10, 20, 28, 35, 45, 55, 63, 70, 72, 78, 84, 90, 100, 106, 110, 113, 117, 121, 124, 128 (and Hold 28); Decay/Release steps 1, 3, 5, 6, 10, 15, 20, 25, 35, 45, 55, 65, 70, 75, 76, 77, 78, 85, 90, 98, 113, 128 (and Release 85).

**Delay (0–127, not stepped)** is twice the Fast table up to raw 90: `2 × t13[raw]` (raw 1, 10, 25, 33, 50, 66, 90 → 2 ms, 20 ms, 60 ms, 104 ms, 320 ms, 1.02 s, 5.12 s). Above 90 it runs in straight steps, read at every raw from 89 to 127 (test patches Slow Delay 1–3):

| Raw | Delay | Step |
|---|---|---|
| 91–99 | 5.12 s + 0.512 s × (raw − 90): 5.63 … 9.72 s | 0.512 s |
| 100–106 | 10 s + (raw − 100): 10 … 16 s | 1 s |
| 107–126 | 18 s + 2 s × (raw − 107): 18 … 56 s | 2 s |
| 127 | 60 s | |

The screen cuts the 91–99 values to two decimals (9.728 shows as 9.72).

Fast-mode maxima, also checked in K2: Attack 36.0 s, Decay and Release 60.0 s, Delay 32.0 s, Hold 36.0 s, matching the Hydrasynth tables.

## Vibrato rate, unsynced ✓

0x5E, 0–127. Not the Hydrasynth's vibrato table (t44): five straight stretches, exact at all 13 points read (0, 10, 20, 30, 50, 63, 70, 75, 80, 90, 100, 102, 127). INIT's 102 is 5.00 Hz.

| raw | Hz |
|---|---|
| 0–20 | 0.10 + 0.01 · raw |
| 20–55 | 0.30 + 0.02 · (raw − 20) |
| 55–75 | 1.00 + 0.05 · (raw − 55) |
| 75–99 | 2.00 + 0.1 · (raw − 75) |
| 99–127 | 4.40 + 0.2 · (raw − 99) |

## Algorithm morph position ✓

0x432 runs 0–1024 for 1.00–8.00: `shown = 1 + raw / 1024 · 7` (2.50 = 220).

## Oscillator ratio ✓

Oscillator w3 is a knob position in sixteenths, rounded **down** to the steps the synth allows: 0.25, then every 0.5 up to 64.

```
r = raw / 16
shown = 0.25            if r < 0.5
        floor(2r) / 2   otherwise (max 64)
```

| raw | 0 | 13 | 17 | 27 | 33 | 48 | 118 | 1024 |
|---|---|---|---|---|---|---|---|---|
| shown | 0.25 | 0.50 | 1.00 | 1.50 | 2.00 | 3.00 | 7.00 | 64.00 |

Ratio fine (shown after the colon, `1.00:0.00`) is w14 / 100.

## LFO rate ✓

**Slow mode** (Speed Mode = 0): three straight stretches.

| raw | 0–300 | 300–648 | 648–1024 |
|---|---|---|---|
| Hz | `raw / 100` | `3 + (raw − 300) · 0.02` | `9.96 + (raw − 648) · 0.04` |

Exact at all 21 points read (72, 86, 100, 292, 400, 423, 512, 550, 560, 575, 590, 605, 620, 635, 650, 665, 680, 690, 699, 849, 1024).

**Fast mode** (Speed Mode = 1): four straight stretches, exact at all 21 points read (0, 50, 100, 125, 150, 170, 190, 230, 250, 270, 295, 320, 370, 420, 440, 450, 474, 574, 674, 774, 1024):

| raw | Hz |
|---|---|
| 0–150 | 5 + 0.02 · raw |
| 150–250 | 8 + 0.05 · (raw − 150) |
| 250–428 | 13 + 0.1 · (raw − 250) |
| 428–1024 | 30.8 + 0.2 · (raw − 428) |

**BPM-synced rates** live in their own word (LFO w11), not in the rate word. Both speeds use hydrasynth-editor table t18 (64, 32, 24, 16, 12, 8, 1/1 D, 1/1, 1/2 D, 1/1 T, 1/2 … 1/64, 1/64 T):

- **Fast**: `t18[raw]`, raw 0–26.
- **Slow**: raw 13–26 is `t18[raw − 13]` (64 … 1/4). Below that, the list goes on in 16-bar steps: raw 0 = 272', 1 = 256', 2 = 240' … 12 = 80' (`272 − 16·raw` bars; 0–6 read off the synth, 7–12 follow the pattern and land on 64 at 13).

The synth shows whole-bar values with a ' (8', 64', 272'). INIT's 20 is 1/1 in Slow mode.

**Synced delay and fade-in** (LFO w12, w13) use table t10, like the envelopes. In Slow mode the list starts 13 places on: raw 1 = 1/4.

## Oscillator behaviour (measured from recordings)

How the stored values *sound*, which matters for converters and for editors that draw envelopes or meter depth. Measured on recordings of steady test notes: two sine oscillators at A3 (220 Hz) or A2, envelopes held open, vibrato, FX and pre-drive off, velocity 127 unless noted, Vintage Digital off unless noted. (Early rounds had keyscale at 0 % by mistake; the constant below comes from readings at 100 %.) Modulation depth was fitted from the harmonic levels (Bessel functions, under 0.6 dB rms). See [VERIFICATION.md](VERIFICATION.md#oscillator-behaviour) for the readings and [METHOD.md](METHOD.md#calibrating-from-recordings) for how.

**Loudness is linear in level.** Halving ENV Level (or sustain) drops the output by 6 dB: 128 / 64 / 32 / 16 → 0 / −6.2 / −11.6 / −18.1 dB.

**Initial Level and ENV Level add.** Initial Level 32 with ENV Level 0 gives exactly the same modulation as the reverse.

**Phase-modulation depth goes with level squared, and rolls off with the modulator's frequency.** In Phase Mod mode with Vintage Digital off (see [Vintage Digital](#vintage-digital) for on), with the modulator's frequency `f` in Hz:

```
index (radians) ≈ 7.33 · (level / 128)² / √(1 + (f / 625)²)
```

The fit is within about 7 % from level 16 to 128 and from 110 Hz to 2 kHz. At full level that's about 7.2 rad with the modulator at 110 Hz, 6.9 at 220 Hz and 3.9 at 1 kHz. The roll-off follows frequency in Hz, not ratio: the same patch is brighter on low notes than on high ones. Because depth is squared, a modulator's envelope changes its depth twice as fast in dB as it changes its level.

**Feedback.** Feedback % against the index of a self-modulating sine, `y = sin(φ + β · avg(last two outputs))`, at level 64:

| Feedback | 10 % | 20 % | 40 % | 60 % | 80 % | 100 % |
|---|---|---|---|---|---|---|
| β (rad) | 0.020 | 0.055 | 0.180 | 0.545 | 2.70 | noisy, doesn't fit the model |

**Feedback scales with level.** Below about 80 %, β grows in proportion to the oscillator's own level: at 40 % it is 0.10 / 0.19 / 0.39 at level 32 / 64 / 128; at 60 %, 0.28 / 0.58 / 1.19.

**A modulator's feedback barely reaches its carrier.** With a feedback oscillator modulating another, the carrier's spectrum shows a much smaller effective β than the oscillator has alone: at level 64, 60 % / 80 % give ≈ 0.10 / 0.30 in the chain against 0.58 / 2.9 alone.

**Decay curve shapes.** Time to fall by each amount, for a 4.09 s decay to zero (raw 688):

| Curve | −6 dB | −12 dB | −20 dB | −30 dB | −40 dB |
|---|---|---|---|---|---|
| Linear (64) | 2.08 s | 3.10 | 3.70 | 3.98 | – |
| Exp 16 (80) | 1.60 | 2.62 | 3.42 | 3.86 | – |
| Exp 32 (96, INIT) | 1.22 | 2.07 | 2.82 | 3.38 | 3.69 |
| Exp 48 (112) | 0.49 | 1.32 | 2.34 | 3.12 | 3.56 |
| Exp 64 (128) | 0.22 | 0.40 | 0.64 | 1.02 | 1.76 |

Exp 48 is closest to a straight line in dB (a constant fall in dB per second). Exp 32, the INIT default, holds the level up for the first second or so; Exp 64 drops fast and then trails off.

**Velocity.** An oscillator's Velocity +64 (the maximum) gives, relative to velocity 127:

| Velocity | 20 | 40 | 60 | 80 | 100 |
|---|---|---|---|---|---|
| Level change | −15.8 dB | −10.0 | −5.9 | −3.9 | −1.9 |

+32 gives about a quarter of those dB figures ((32/64)²). The stored levels are therefore the velocity-127 levels.

**Keyscale.** At 0 % (the strongest; 100 % is none) level falls about 2 dB per octave on each side of the breakpoint (−4.3 dB at C2 and −3.7 dB at C6 with the breakpoint at C4). 50 % gives about half that.

### Vintage Digital

With Vintage Digital on (measured with Bit Depth 12) the FM engine behaves differently:

- **Depth is about three times greater and doesn't roll off with frequency:**

  ```
  index (radians) ≈ 23.7 · (level / 128)²
  ```

  Level 16 / 32 / 48 / 64 / 96 / 128 → 0.37 / 1.50 / 3.32 / 5.94 / 13.3 / 23.7 rad. At level 64 the index was 5.90–5.97 for modulators from 55 Hz to 1980 Hz.
- **Carrier feedback is unchanged** (60 % → 0.575, 80 % → 2.89 at level 64).
- **Modulator feedback** in a chain, level 64: 60 / 70 / 80 % → effective β 0.25 / 0.50 / 0.80 at unchanged depth. 90 % and 100 % turn noisy and change the depth.

## FX parameters

The five parameter words (Pre-FX at 0x500, Post-FX at 0x530) depend on the FX type. Each knob below names its display table or its formula. "raw−180" means show `raw − 180`.

| Type | Knob 3 | Knob 4 | Knob 5 | Knob 6 | Knob 7 |
|---|---|---|---|---|---|
| 1 Chorus, 2 Flanger | Rate t28 (Hz) | Depth `raw/8` | Offset `raw−180` ° | Feedback `raw−64` | 0 Mono / 1 Stereo |
| 3 Rotary | Woofer rate t28 | Horn rate t28 | Lo-depth raw | Hi-depth raw | Low/High `raw−64` |
| 4 Phaser | Rate t28 | Feedback ±64 | Depth raw | Phase raw | Offset `raw−180` ° |
| 5 Lo-Fi | Cutoff t29 (Hz) | Resonance t30 | Filter type (Thru, PWBass, Radio, Tele, Clean, Low) | Output t31[raw−58] dB | Sampling t32[raw−1] Hz |
| 6 Tremolo | Rate t28 | Depth `raw/8` | Shape 0 Sine / 1 Square | Phase `raw−180` ° | Pitch mod raw |
| 7 EQ | Low gain t33 dB | High gain t33 dB | Mid gain t34 dB | Xover lo t35[raw−16] Hz | Xover hi t36[raw−32] Hz |
| 8 Compressor | Ratio t37[raw−51] | Threshold t38 dB | Attack raw ms | Release raw ms | Output raw |
| 9 Distort | Drive `raw/8` | Tone ±64 | Asym raw | Curve raw | Output t34 dB |

Verified on hardware: every type and knob, at two values each (Chorus from screen readings; the others from a written test bank, RO FX). Every table lookup and formula above matched exactly.
