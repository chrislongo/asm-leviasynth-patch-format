# ASM Leviasynth hardware readings

Every stored value below was paired with the value an ASM Leviasynth Desktop (firmware 1.2.x) showed on its screen, except where a section says otherwise (recordings for oscillator behaviour, MIDI output for the sequencer, file structure for Multi banks and backups). These are the ground truth for the ✓ marks. If your synth shows something different, please open an issue.

## Envelope times (Speed = Fast)

| Field | Stored | Screen | Hydrasynth table |
|---|---|---|---|
| Attack | 81 | 10 ms | t9 ✓ |
| Attack | 262 | 48 ms | t9 ✓ |
| Attack | 346 | 104 ms | t9 ✓ |
| Attack | 475 | 304 ms | t9 ✓ |
| Attack | 520 | 480 ms | t9 ✓ |
| Attack | 609 | 1.02 s | t9 ✓ |
| Attack | 662 | 1.53 s | t9 ✓ |
| Attack | 800 | 5.12 s | t9 ✓ |
| Attack | 1024 | 36.0 s | t9 ✓ |
| Decay | 353 | 224 ms | t11 ✓ |
| Release | 658 | 3.07 s | t11 ✓ |
| Release | 660 | 3.07 s | t11 ✓ |
| Delay, Hold | 0 | 0 ms | |
| Curves (INIT) | 96 / 96 / 96 | Log 32 / Exp 32 / Exp 32 | t8 / t12 ✓ |

## Oscillator

| Field | Stored | Screen |
|---|---|---|
| Ratio (w3) | 0, 13, 17, 27, 33, 48, 118, 1024 | 0.25, 0.50, 1.00, 1.50, 2.00, 3.00, 7.00, 64.00 |
| Ratio steps between 1.0 and 3.0 | knob | 1.0, 1.5, 2.0, 2.5, 3.0; 0.5 steps continue to 64 |
| Feedback (w7) | 939 | 83.4 % |
| Velocity (w32) | 592 | +10.0 |
| PolyAT (w10) | 752 | +30.0 |
| Pan (w42) | 352 | −20.0 |
| ENV Source (w41) | 2 | Env 2 |
| Frequency (w5, w6) | 2, 73 | 2.73 Hz |
| Cents (w15) | 10 / −10 | +10 / −10 ct |
| Waveform (w1) | 52, 3, 285, 144, 59, 69, 178 | Artrex 3, Square, Orland 8, Horizon 7, Rampadam 1, Rodimi 4, Klangor 4 |
| Attack / Decay / Sustain / Release | 475 / 353 / 772 / 660 | 304 ms / 224 ms / 96.5 / 3.07 s |

## VCA page

| Knob | Stored | Screen |
|---|---|---|
| OSCs Level (0x4EE) | 80 | 10.0 |
| D.Filt Level (0x4DC) | 160 | 20.0 |
| VCA Level (0x4F6) | 240 | 30.0 |
| Patch Level (0x4FA) | 320 | 40.0 |
| LFO 3 Amt (0x4F4) | 912 | 50.0 |
| Velocity > ENV (0x4F0) | 992 | 60.0 |
| PolyAT (0x4F2) | 1024 | 64.0 |
| Initial Level (0x4F8) | 640 | 80.0 |

## Effects

| Field | Stored | Screen |
|---|---|---|
| Delay type | 0 / 2 | Basic Mono / Pan Delay |
| Delay time, feedback, wet tone, feedback tone, dry/wet | 424, 256, 512, 256, 0 | 250 ms, 32.0, 0.0, 32.0, 0 % |
| Delay feedback (0x514), feedback tone (0x516), wet tone (0x518), each distinct (written patch D1) | 96, 160, 600 | 12.0, 20.0, 11.0 |
| Reverb type | 0 / 1 / 3 | Room / Hall / Cloud |
| Reverb time, tone, hi damp, lo damp, pre-delay, dry/wet | 368, 112, 496, 0, 190, 0 | 1.40 s, −50.0, 62.0, 0.0, 46.8 ms, 0 % |
| Chorus rate, depth, offset, feedback, mono/st, dry/wet | 256, 232, 180, 64, 1, 0 | 0.34 Hz, 29.0, 0, 0, Stereo, 0.0 % |
| Chorus preset | 0 | Chorus 1 |
| Phaser rate | (factory patch) | 2.60 Hz, as t28 predicts |

## LFO

| Field | Stored | Screen |
|---|---|---|
| Rate, Slow | 72, 86, 100, 292 | 0.72, 0.86, 1.00, 2.92 Hz |
| Rate, Slow | 400, 423, 550, 699, 849, 1024 | 5.00, 5.46, 8.00, 12.00, 18.00, 25.00 Hz |
| Rate, Fast | 0, 100, 190, 420, 674, 1024 | 5.00, 7.00, 10.00, 30.00, 80.00, 150.00 Hz |
| Speed Mode (w4) | 0 / 1 | Slow / Fast |
| Wave, trig sync, level | 0, 0, 1024 | Sine, Poly, 128.0 |

## Arp

| Field | Stored | Screen |
|---|---|---|
| Division, mode, octaves, gate, swing | 10, 0, 1, 50, 50 | 1/16, Up, 1, 50 %, 50 % |
| Tempo | 1211 | 109.9 shown. The synth was showing its global tempo, not the patch's |

## Voice pages (patch T12)

| Field | Stored | Screen |
|---|---|---|
| Polyphony, Density, Unison Detune, Analog Feel | 8, 5, 30, 40 | Unison Poly, 5, 30, 40 |
| Panner, Panner Width | 10, 70 | Sides, 70 |
| Pitch Bend, Bit Depth | 7, 5 | 7, 8 |
| Vibrato Amount, BPM, Rate, Wave | 30, 1, 1, 1 | 3.0, On, 1/8, Triangle |
| Glide, Time, Curve, Legato | 3, 50, 84, 1 | Gliss(Time), 50, Log(20), On |
| Osc Stereo, Osc Pan, Carrier Detune | 1, 1, 73 | On, Mod Only, 9 cent |
| Key Lock, Scale, Sustain Pedal | 3, 7, 1 | D, Lydian, Sostenuto |
| Vintage Digital, Random Phase, Panner Mode, Snap | 0x54, 0x76, 0x74 = 1; 0x70 = 1 | On, On, Reset, On |
| Random Phase alone (T12c-1) | 0x76 0 → 1 | On |
| Panner Mode alone (T12c-2) | 0x74 0 → 1 | Sequential (INIT) → Reset |
| Snap | INIT 1; Snap Off patch 0 | On (default) / Off |
| Polyphony (T12b) | 1, 4, 6 | Poly Reassign, Mono Hi, Unison Lo |
| Voice Limit (T12b-1) | 0x48 = 7 | 7 |

## Combined patch K1 (one patch, distinct values)

Every value set landed on its own word. Highlights, stored → screen:

| Field | Stored | Screen |
|---|---|---|
| Digital filter type, vowel order | 17, 4 | Vowel, IOUAE |
| D. Morph, Cutoff, Resonance (0x4C6, 0x4C8, 0x4CA) | 800, 400, 240 | 100.0, 50.0, 30.0 |
| D. ENV1, Vel>Env, **LFO1 (0x4D0)**, Keytrack, **PolyAT (0x4DA)**, Level | 600, 616, 664, 640, 376, 720 | +11, +13, +19, +50%, −17, 90.0 |
| A. Reso, ENV2, Vel>Env, **LFO2 (0x4E8)**, Keytrack, **PolyAT (0x4EC)** | 184, 744, 760, 840, 512, 216 | 23.0, +29, +31, +41, 0%, −37 |
| Env quantize, loop, stage loop, trig 2/3 | 6, 4 / 50, 2, 4 / 9 | 9, 5 / Inf, Delay>Hold, LFO 3 / SusPed On |
| Env velocity curve, Vel>Env, level, attack curve, release curve | 84, 752, 720, 44, 54 | +20, +30, 90.0, Exp 20, Log 10 |
| LFO trig sync, stagger, steps, smooth, one-shot, wave, quantize, semi lock, phase | 2, 30, 12, 40, 2, 10, 5, 1, 90 | Off, 30°, 12, 40, Step, Step, 17, On, 90° |
| LFO delay / fade-in | 1 / 1 | 2 ms (1 ms not reachable) / 100 ms |
| Osc keyscale break, lower, curves, upper | 52, 614, 44 / 94, 410 | E3, 60%, −20 / +30, 40% |
| Osc Solo (w17), Mute (w18) | 1, 1 | Solo, Mute |
| Morph list, position | 6, 13, 1, 31; 220 | 5, 12, Silence, 30; 2.50 |
| Arp octave mode, octaves, mode, length, phrase, ratchet, chance, on, latch | 3, 3, 8, 12, 7, 20, 70, 1, 1 | Alt, 3, Phrase, 12, 7, 20, 70%, On, On |
| Algorithm mode (0x42E) | 1 | Morph (Osc 8 Mode stayed Phase Mod, which exposed the shifted oscillator blocks) |
| Osc 8 Mode, a user patch (word at 0x3FE) | 2 | PW Mod on Osc 8, confirming the block starts at 0xAE |
| Reverb type, colour (0x41), macro knob / button | 2, 16 → 17, 512 / 912 | Plate, (changed), 64.0 / +100 |
| VoiceMod 1–3 | 138, 108, 158 | +10, −20, +30 |

## Slow-mode envelopes (patch K2)

Osc 1–7 in Slow mode, Osc 8 left in Fast (its values double as a check of the Fast maxima).

| Osc | Attack | Decay | Release | Delay | Hold |
|---|---|---|---|---|---|
| 1 | 12 → 100 ms | 49 → 600 ms | 45 → 500 ms | 33 → 104 ms | 15 → 100 ms |
| 2 | 81 → 1.0 s | 206 → 3.0 s | 205 → 3.0 s | 66 → 1.02 s | 86 → 1.0 s |
| 3 | 281 → 5.0 s | 365 → 10 s | 364 → 10 s | 90 → 5.12 s | 364 → 10 s |
| 4 | 446 → 20 s | 521 → 40 s | 525 → 40 s | 100 → 10.0 s | 580 → 60 s |
| 5 | 580 → 60 s | 627 → 100 s | 627 → 100 s | 108 → 20.0 s | 678 → 120 s |
| 6 | 726 → 150 s | 787 → 300 s | 790 → 300 s | 113 → 30.0 s | 909 → 300 s |
| 7 | 907 → 300 s | 904 → 600 s | 910 → 600 s | 121 → 46.0 s | 968 → 460 s |
| 8 (Fast) | 1024 → 36.0 s | 1024 → 60.0 s | 1024 → 60.0 s | 127 → 32.0 s | 1024 → 36.0 s |

Speed Mode (osc w25) is 1 on Osc 1–7 and 0 on Osc 8.

## BPM sync (patch K3)

From INIT: ENV 1–5 BPM Sync on with five Attack divisions; LFO 1–3 Slow and LFO 4–5 Fast, BPM Sync on.

| Setting | Stored | Screen |
|---|---|---|
| ENV 1–5 BPM Sync (w4) | 1 | On |
| ENV 1–5 synced Attack (w9) | 8, 11, 14, 17, 20 | 1/16, 1/8, 1/4, 1/2, 1/1 (t10) |
| LFO 1–5 BPM Sync (w2) | 1 | On |
| LFO 1–3 synced rate (w11), Slow | 26, 20, 18 | 1/4, 1/1, 8 (t18 at raw − 13) |
| LFO 4–5 synced rate (w11), Fast | 19, 26 | 1/16, 1/64 T (t18) |

The attack and rate words kept their INIT values.

## BPM sync, continued (patch K4)

| Setting | Stored | Screen |
|---|---|---|
| ENV 1 synced w9–w13 | 11, 17, 20, 8, 14 | Attack 1/8, Decay 1/2, Release 1/1, Delay 1/16, Hold 1/4 |
| Osc 1 synced w27–w31 | 11, 17, 20, 8, 14 | the same |
| LFO Fast, synced delay / fade-in (w12 / w13) | 11 / 14 | 1/8 / 1/4 (t10) |
| LFO Slow, synced delay / fade-in at their lowest non-zero setting | 1 / 1 | 1/4 / 1/4 (t10 at raw + 13) |
| LFO Slow, synced rate, the seven slowest settings | 0 … 6 | 272', 256', 240', 224', 208', 192', 176' |

## Drive, Fast LFO rates and LFO delay (patch K5)

From INIT: digital filter LP Ldr24 with Drive 70 and Drive Position Post; LFO 1–5 in Fast mode at 15, 20, 40, 60, 100 Hz with BPM Sync off and Delay set to 10 ms, 96 ms, 480 ms, 1.02 s, 5.12 s (the nearest values the synth offered).

| Setting | Stored | Screen |
|---|---|---|
| Filter type, Drive, Drive Pos (0x4C4, 0x4D4, 0x4D6) | 8, 560, 1 | LP Ldr24, 70.0, Post |
| LFO 1–5 rate, Fast | 270, 320, 474, 574, 774 | 15, 20, 40, 60, 100 Hz |
| LFO 1–5 delay (w5) | 10, 42, 65, 76, 100 | 10 ms, 96 ms, 480 ms, 1.02 s, 5.12 s (table t13) |

## Chord, arp page 2 and leftovers (patch K6)

From INIT: chord C E G B with Random Velocity 30 and Flam 50 ms, Chord button lit; Arp Entropy Shuffle V2.03, Tap Rhythm On, Clock Lock On, Step Offset +13; Octave up twice; ENV 2 Speed Slow; Macro 2 and 7 buttons lit; Glide set to Glide; Scale Micro #1.

| Setting | Stored |
|---|---|
| Chord count, notes (0x9F6, 0x9F8…) | 4; 0, 4, 7, 11 |
| Random Velocity, Flam (0x9F0, 0x9F2) | 30, 50 |
| Chord button | 0x9F4 = 1 (Clock Lock was already On in INIT, so only the Chord button changed) |
| Entropy Shuffle V2.03, Step Offset +13, Tap Rhythm On | 0x9DE = 23, 0x9DC = 13, 0x9D4 = 1 |
| Octave +2 | 0xCC8 = 2 |
| ENV 2 Speed Slow | ENV 2 w7 = 1 |
| Macro 2 and 7 buttons lit | 0xC6A = 1, 0xC74 = 1 |
| Glide(Time) | 0x66 = 1 |
| Micro #1 | 0x7A = 39 |

## Patch K7 (over NRPN)

From INIT, with values set over NRPN (METHOD.md) and read off the screen, then saved and diffed.

| Setting | Stored | Screen |
|---|---|---|
| ENV Delay, Fast | 0, 1, 4, 12, 16, 24, 32, 40, 48 | 0, 1, 4, 12, 16, 28, 48, 80, 144 ms (= t13) |
| ENV Hold, Fast | 5, 40, 120, 250 | 0, 5, 15, 44 ms (= t9) |
| ENV 1–4 Slow: Attack 280, Delay 33, Attack 576, Hold 80, Decay 200, Release 624 | | 5.0 s, 104 ms, 60 s, 1.0 s, 3.0 s, 100 s (= the oscillator Slow lists) |
| LFO rate, Fast | 50, 125, 150, 170, 230, 250, 295, 370, 440, 450 | 6.00, 7.50, 8.00, 9.00, 12.00, 13.00, 17.50, 25.00, 33.20, 35.20 Hz |
| LFO 1 rate, Slow | 512, 1024 | 7.24, 25.00 Hz |
| Vibrato Rate, BPM off (0x5E) | 0, 10, 20, 30, 50, 63, 70, 75, 80, 90, 100, 102, 127 | 0.10, 0.20, 0.30, 0.50, 0.90, 1.40, 1.75, 2.00, 2.50, 3.50, 4.60, 5.00, 10.00 Hz |

| Set | Stored |
|---|---|
| Osc 1 Legato Off with Reset and Freerun On; Osc 2 Reset On; Osc 3 Freerun On | Osc 1 w37 0, w38 1, w39 1; Osc 2 w38 1; Osc 3 w39 1 |
| Osc 1 Stage Loop Dly>Atk, from INIT's Dly>Dec | w45 3 → 1 |
| Osc 1 Velocity Curve 77, Vel>ENV 549 (raw), Trigger Sources LFO 3, Ribbon On, Sustain Pedal On, Mod In 2 | w43 77, w44 549, w46–w49 4, 7, 9, 11 |
| Clock Lock Off, saved; INIT then loads On, K7 loads Off | 0x9E4 1 → 0 |
| Chord button lit with C + E (Clock Lock Off) | 0x9F4 0 → 1, chord count 0x9F6 = 2, intervals 0, 4; 0x9E4 stays 0 |

U1, from INIT over NRPN: Pre/Post-FX set to Compressor (type change resets +14 to 0), then 59/115 = 24, 60/115 = 16.

| Setting | Stored | Screen |
|---|---|---|
| Pre-FX +14 (0x50A), Post-FX +14 (0x53A) | 3, 2 | Sidechain Mod In 1, Tap |

## NRPNs linked to the file

### Oscillators

The oscillator pages were swept with Param TX = NRPN (every knob nudged once, in order, for Osc 1, then a few knobs on Osc 2 and Osc 8). Then each number found was sent once with a distinct value into an INIT patch, the patch was saved, and the saved words were diffed. Every value landed in one word ([NRPN.md](NRPN.md)).

| Sent | Stored |
|---|---|
| 100/1 = 5, 101/1 = 9 | Osc 1 w1 5, Osc 2 w1 9 |
| 100/2 = 40, 107/2 = 44 | Osc 1 w4 4, Osc 8 w4 8 (semitone + 36) |
| 100/3 = 7, 100/6 = 43, 100/7 = 5123 | Osc 1 w15 7, w3 43, w14 123 |
| 64/57 = 4808, 64/58 = 4896, 64/7 = 4392, 64/14 = 4456, 64/27 = 4424 | Osc 1 w9 601, Osc 2 w9 612, Osc 1 w8 549, Osc 8 w8 557, Osc 1 w7 553 |
| 100/4 = 313, 100/11 = 531, 100/12 = 537, 100/18 = 2 | Osc 1 w16 313, w32 531, w10 537, w41 2 |
| 81/0 = 88, 81/1 = 216, 81/16 = 104, 81/24 = 8000, 81/32 = 136, 81/8 = 184, 81/40 = 248 | Osc 1 w19 11, Osc 2 w19 27, Osc 1 w20 13, w21 1000, w22 17, w24 23, w13 31 |
| 95/88 = 152, 95/89 = 168, 95/95 = 200 | Osc 1 w23 19, Osc 2 w23 21, Osc 8 w23 25 |
| 83/0 = 40, 83/16 = 56, 83/32 = 72, 95/56 = 96, 83/8 = 80 | Osc 1 w27 5, w28 7, w29 9, w30 12, w31 10 |
| 95/96 = 720, 95/104 = 680, 113/85 = 24, 95/112 = 640 | Osc 1 w33 90, w34 85, w35 3, w36 80 |
| 95/32 = 8, 95/16 = 8, 95/72 = 24 | Osc 1 w38 1, w39 1, w40 3 |
| 58/64–67 = 16, 24, 32, 48; 58/68 = 56; 58/92 = 64 | Osc 1 w46–w49 2, 3, 4, 6; Osc 2 w46 7; Osc 8 w46 8 |
| 113/37 = 576, 113/53 = 4328, 113/69 = 8 | Osc 1 w43 72, w44 541, w45 1 |
| 100/13–17 = 67, 1001, 75, 53, 999 | Osc 1 w51 67, w52 1001, w53 75, w54 53, w55 999 |

### Envelopes

Swept the same way (ENV 1 in full, page 1 of ENV 2 and ENV 5), then sent into INIT and saved. The ENV 5 curve, velocity curve, level and trigger numbers were sent from the pattern alone and landed as predicted.

| Sent | Stored |
|---|---|
| 65/17 = 88, 65/27 = 104, 65/32 = 8000, 65/37 = 136, 65/22 = 184 | ENV 1 w0 11, w1 13, w2 1000, w3 17, w6 23 |
| 63/0 = 1043, 2177, 1537, 3084, 1921, 1665, 771 | ENV 1 w5 19, w7 1, w4 1, w12 12, w19 1, w20 1, w21 3 |
| 67/17 = 40, 67/27 = 56, 67/37 = 72, 67/22 = 80 | ENV 1 w9 5, w10 7, w11 9, w13 10 |
| 63/112 = 90, 63/117 = 85, 63/122 = 80, 113/80 = 24 | ENV 1 w14 90, w15 85, w17 80, w16 3 |
| 113/32 = 576, 113/48 = 4328, 113/64 = 8, 81/77 = 4808 | ENV 1 w22 72, w23 541, w24 1, w8 601 |
| 58/96–99 = 16, 24, 32, 48 | ENV 1 w25–w28 2, 3, 4, 6 |
| 65/18 = 216, 63/1 = 1045 | ENV 2 w0 27, w5 21 |
| 65/21 = 232, 63/10 = 1049, 63/116 = 70, 113/36 = 600, 81/81 = 4896, 58/112 = 56 | ENV 5 w0 29, w5 25, w14 70, w22 75, w8 612, w25 7 |
| 100/9 = 1, 101/10 = 1 | Osc 1 w17 (Solo) 1, Osc 2 w18 (Mute) 1 |
| 63/2 = 1051, 63/3 = 1053 | ENV 3 w5 27, ENV 4 w5 29 |

### LFOs

LFO 1 in full, Rate and Level of LFO 2 and LFO 5, then sent into INIT and saved. LFO 5's Phase (63/52) was sent from the pattern alone.

| Sent | Stored |
|---|---|
| 63/4 = 4, 129, 386, 2817, 2195, 2327, 2691 | LFO 1 w0 4, w2 1, w3 2, w4 1, w5 19, w6 23, w7 3 |
| 63/4 = 4231, 2441, 907, 785, 2562 | LFO 1 w12 7, w13 9, w14 11, w15 17, w16 2 |
| 65/5 = 1200, 67/5 = 104, 65/11 = 4808, 63/48 = 31 | LFO 1 w1 150, w11 13, w10 601, w8 31 |
| 58/16–23 = 4136 … 4192 | LFO 1 w18–w25 517 … 524 |
| 65/6 = 1360, 63/5 = 2197, 65/12 = 4896 | LFO 2 w1 170, w5 21, w10 612 |
| 65/9 = 1520, 63/8 = 2201, 63/52 = 37, 65/15 = 4984 | LFO 5 w1 190, w5 25, w8 37, w10 623 |

### Filters and VCA

Every knob of both filter pages, the analog filter and the VCA, swept from INIT (digital type SEM LP-BP-HP, so knob 2 is Morph), then sent into INIT and saved. Each value landed in one word.

| Sent | Stored |
|---|---|
| 63/35 = 5, 64/46 = 616, 64/44 = 728, 64/45 = 264 | 0x4C4 5, 0x4C6 77, 0x4C8 91, 0x4CA 33 |
| 65/99 = 4296, 65/106 = 4328, 113/94 = 4360, 65/103 = 4800 | 0x4CC 537, 0x4CE 541, 0x4DA 545, 0x4D2 600 |
| 63/41 = 1, 63/47 = 3, 65/98 = 4392, 64/39 = 456 | 0x4D6 1, 0x4D8 3, 0x4D0 549, 0x4DC 57 |
| 64/43 = 808, 65/96 = 4424, 64/40 = 888, 64/41 = 352 | 0x4DE 101, 0x4E8 553, 0x4E0 111, 0x4E2 44 |
| 65/97 = 4456, 65/105 = 4488, 113/93 = 4520, 65/102 = 5600 | 0x4E4 557, 0x4E6 561, 0x4EC 565, 0x4EA 700 |
| 64/15 = 568, 65/101 = 648, 95/14 = 696, 65/100 = 4552 | 0x4EE 71, 0x4F6 81, 0x4FA 87, 0x4F4 569 |
| 65/107 = 4584, 65/109 = 4616, 64/79 = 792 | 0x4F0 573, 0x4F2 577, 0x4F8 99 |

## Slow times over NRPN

From INIT, values sent over NRPN with the LFOs or envelopes in Slow mode, read off the screen.

| Setting | Stored | Screen |
|---|---|---|
| LFO rate, Slow | 560, 575, 590, 605, 620, 635, 650, 665, 680, 690 | 8.20, 8.50, 8.80, 9.10, 9.40, 9.70, 10.04, 10.64, 11.24, 11.64 Hz |
| Slow Attack, step (raw >> 3) | 2, 5, 20, 28, 63, 70, 78, 100, 106, 110, 117, 124 | 200 ms, 500 ms, 2.0 s, 3.6 s, 36 s, 50 s, 90 s, 200 s, 230 s, 270 s, 380 s, 520 s |
| Slow Decay, step | 1, 3, 10, 15, 20, 35, 55, 70, 75, 76, 77, 78, 85, 90 | 100 ms, 300 ms, 1.0 s, 1.5 s, 2.0 s, 5.0 s, 20 s, 50 s, 75 s, 80 s, 90 s, 100 s, 170 s, 220 s |
| Slow Hold step 28, Slow Release step 85 | | 3.6 s, 170 s (the Attack and Decay lists) |
| Slow Delay, raw | 1, 10, 25, 50 | 2, 20, 60, 320 ms (2 × t13) |
| Slow Delay, raw (written patches Slow Delay 1–3, ENV 1–5 and Osc 1–8) | 89, 90, 91 … 99 | 4.86, 5.12, 5.63, 6.14, 6.65, 7.16, 7.68, 8.19, 8.70, 9.21, 9.72 s |
| | 100 … 106 | 10.0, 11.0, 12.0, 13.0, 14.0, 15.0, 16.0 s |
| | 107 … 127 | 18.0, 20.0 … 56.0 (every 2 s), 60.0 s |

## Pad page (probe bank)

A bank written from the factory INIT patch with only 0x9E6–0x9EE changed, read on the Pad page.

| Patch | 0x9E6, 0x9E8, 0x9EA, 0x9EC, 0x9EE | Play Mode, Pad Key, Pad Scale, Pad Offset |
|---|---|---|
| INIT | 0, 0, 0, 15, 0 | Chromatic Piano, C, Dorian, 0 |
| Probe A | 3, 5, 7, 11, −9 | Scale Only, G, WholeTn, −9 |
| Probe B | 1, 4, 9, 13, −3 | Scale Only, A, HalfDim, −3 |

The Play Mode list on screen is Chromatic Piano, Chromatic Scale, Scale Only, so Probe B's 0x9E6 = 1 would have shown Chromatic Scale if 0x9E6 were Play Mode; 0x9E8's 4 and 5 are past the end of the list and show its last entry. There is one Pad page. A patch saved with the pads switched to Step Seq Track 1 is identical to INIT apart from the tempo, extension chunk included: the pad mode isn't saved, and 0x9E6 stays 0.

## Arp ranges

| Setting | Stored | Screen |
|---|---|---|
| Phrase (Mode = Phrase), Ratchet, Chance at their maximum | 128, 127, 100 | U64, 127, 100 % |

## Macro name presets

| Setting | Stored | Screen |
|---|---|---|
| Macro 1 Name page: preset "Air"; Macro 2: Custom Name "Foo" | 0x53E = 7, 0x540 = 0; names "Air", "Foo" at 0xC78 | Air, Foo |

## Read-off bank (RO)

A bank written from the factory INIT patch, loaded on the synth and read page by page (no settings made by hand).

| Setting | Stored | Screen |
|---|---|---|
| Glide (0x66) | 2, 4 | Glide(Distance), Gliss(Distance) |
| Bit Depth (0x6E) | 6, 7, 8, 9, 10, 11 | 7, 6, 5, 4, 4, 4 |
| Vibrato rate, BPM on (0x60) | 0, 2, 3 … 15 | 1/4, 1/16, 1/32, 1/1T, 1/2T, 1/4T, 1/8T, 1/16T, 1/32T, 1/1D, 1/2D, 1/4D, 1/8D, 1/16D, 1/32D |
| Scale (0x7A) | 38, 40, 45, 50, 55, 60, 65, 70 | Hirajoshi, Micro#2, Micro#7, Micro#12, Diaphonic 12 tone, Hexany 1 3 5 9, Just Major C, W.Carlos Harmonic |
| Mod destinations | 143–145, 227–236, 269–321, CC 322, 323, 385, 449 | VCA Level, VCA Initial Level, LFO 3 Amt; the Voice, Macro, Algorithm, Arp, Seq Track 1/2, Seq Macro Track and CV lists exactly as in ENUMS.md; CC 000, 001, 063, 127 |
| Flanger: Rate, Depth, Offset, Feedback, Mono/Stereo | 200, 400, 90, 40, 0 / 333, 600, 270, 100, 1 | 0.27 Hz, 50.0, −90°, −24, Mono / 0.44 Hz, 75.0, 90°, 36, Stereo |
| Rotary: Woofer Rate, Horn Rate, Woofer Depth, Horn Depth, Low/High | 200, 400, 30, 50, 40 / 700, 900, 90, 110, 100 | 0.27 Hz, 0.62 Hz, 30, 50, −24 / 2.40 Hz, 5.00 Hz, 90, 110, 36 |
| Phaser: Rate, Feedback, Depth, Phase, Offset | 200, 300, 30, 50, 90 / 600, 800, 90, 110, 270 | 0.27 Hz, −26.5, 30, 50, −90° / 1.60 Hz, 36, 90, 110, 90° |
| Lo-Fi: Cutoff, Resonance, Filter Type, Output, Sampling | 300, 200, 2, 70, 4 / 800, 700, 4, 90, 12 | 1450 Hz, 3.2, Radio, 6 dB, 11025 Hz / 8400 Hz, 8.5, Clean, 26 dB, 3675 Hz |
| Tremolo: Rate, Depth, LFO Shape, Phase, Pitch Mod | 200, 400, 0, 90, 30 / 600, 800, 1, 270, 90 | 0.27 Hz, 50.0, Sine, −90°, 30 / 1.60 Hz, 100.0, Square, 90°, 90 |
| EQ: Low Gain, High Gain, Mid Gain, Xover Mid/Low, Xover High/Mid | 300, 400, 200, 100, 200 / 800, 900, 500, 500, 800 | −18.4 dB, −12.5 dB, −16 dB, 200 Hz, 3200 Hz / 11.1 dB, 16.9 dB, 14.0 dB, 1000 Hz, 12800 Hz |
| Compressor: Ratio, Threshold, Attack, Release, Output, Sidechain | 100, 300, 20, 50, 100, 1 / 600, 800, 200, 400, 400, 4 | 2.0:1, −45.2 dB, 20 ms, 50 ms, 100, BPM Duck / 11.8:1, −14.0 dB, 200 ms, 400 ms, 400, Mod In 2 |
| Distort: Drive, Tone, Asym, Curve, Output | 300, 200, 30, 50, 200 / 800, 700, 90, 110, 500 | 37.5, −39.0, 30, 50, −16 dB / 100, 23.5, 90, 110, 14.0 dB |

Pre-FX / Post-FX values are separated by "/". Every FX value matches the VALUES.md formula or hydrasynth-editor table for its knob.

## Algorithm

A patch built with the custom routing 2→1, 4→3, 5→4 and 6→5 and Direct Out on Osc 1 and 3 decodes to exactly that routing using the grid rule in FORMAT.md §4.

## Writing files

A single-patch bank written from scratch to §1 (magic, flag 0, count 1, base 0x29, one index entry), holding a copy of a user patch with its name and two words changed, loads on the synth. Re-encoding banks from the §1 layout reproduces them byte for byte, factory and user banks alike, as long as the byte at 0x14 is kept. No checksum was needed anywhere. A second file, with only the name changed, sounds identical to the original patch.

## Oscillator behaviour

Recorded test tones (CAL 1–4): A3 unless noted, sine carrier (Osc 1, ratio 1) and sine modulator (Osc 2), envelopes open, Vibrato, FX and pre-drive off. Index fitted from harmonic levels.

| Setting | Measured |
|---|---|
| Modulator ENV Level 16 / 24 / 32 / 48 / 64 / 96 / 128 (keyscale 0 %, see note) | index 0.104 / 0.226 / 0.396 / 0.894 / 1.610 / 3.640 / 6.498 |
| Initial Level 32, ENV Level 0 | index 0.396, the same as ENV Level 32 |
| Modulator ratio 0.5 / 1 / 3 / 4 / 9 at level 64 | index 1.65 / 1.61 / 1.14 / 1.02 / 0.45 |
| Ratio 1 / 4 / 9 at level 64 on A2, keyscale 100 % | index 1.80 / 1.56 / 1.09 |
| Ratio 2.00 with fine +50.00 | 660 Hz on A3 (3×, so fine is a percentage) |
| Carrier ENV Level 128 / 64 / 32 / 16 | 0 / −6.2 / −11.6 / −18.1 dB |
| Sustain 64 / 32 (of 128) | −6.0 / −12.2 dB |
| Feedback 10 / 20 / 40 / 60 / 80 % | β 0.020 / 0.055 / 0.180 / 0.545 / 2.70 |
| Decay curves | the table in VALUES.md |
| Feedback 40 % / 60 % at level 32 / 64 / 128 | β 0.10 / 0.19 / 0.39; 0.28 / 0.58 / 1.19 |
| Level-64 modulator with feedback 60 / 80 %, read in its carrier | effective β ≈ 0.10 / 0.30 |
| Osc Velocity +64 at velocity 20 / 40 / 60 / 80 / 100 | −15.8 / −10.0 / −5.9 / −3.9 / −1.9 dB re 127 |
| Keyscale 0 %, breakpoint C4 | −4.3 dB at C2, −3.7 dB at C6 |
| Vintage Digital + 12-bit, modulator level 16 / 32 / 48 / 64 / 96 / 128 | index 0.37 / 1.50 / 3.32 / 5.94 / 13.3 / 23.7 |
| Vintage, level 64, modulator 55 Hz … 1980 Hz (A2, A3) | index 5.90–5.97 |
| Vintage, modulator feedback 60 / 70 / 80 % (level 64), in the carrier | β 0.25 / 0.50 / 0.80 |

Note: the first rounds had keyscale Lower/Upper at 0 %, which is the strongest scaling (100 % is none). It scales all those readings by the same factor at A3, so the shape of the curves stands, but the absolute constant (7.33) comes from the A2 readings at 100 %. With keyscale at 0 %, ratio 1 at level 64 read 1.01 / 1.63 / 1.18 / 0.54 on A2 / A3 / A4 / A5.

## Sequencer: note tracks

Four test patches, each step-recorded from INIT on firmware 1.2.x, then saved and exported:

| Recorded | Decoded (track.step: note / velocity) |
|---|---|
| One note on step 1, Track 1 | 1.1: 72 / 74 |
| Three notes on steps 1, 5, 9 at different velocities | 1.1: 72 / 60, 1.5: 76 / 49, 1.9: 79 / 85; 9 step blocks stored |
| One note on step 1, Track 2 | 2.1: 72 / 83 (Track 1 unrecorded, +4 = 0) |
| A three-note chord on step 1 | 2.1: 79 / 98, 76 / 100, 72 / 96 |

Track and step settings (SQ5, SQ6), set from INIT and photographed:

| Setting | Stored | Screen |
|---|---|---|
| Track 1 / Track 2: Rate, Length, Transpose, Swing, Step Offset (track header +0, +2, +6, +8, +14) | 9, 12, 5, 60, 3 / 10, 8, −4, 55, 0 | 1/8, 12, +5, 60 %, +3 / 1/16, 8, −4, 55 %, 0 |
| Steps 1–4 Gate (step +4) | 72, 57, 85, 101 | 72 %, 57 %, 85 %, 101 % |
| Steps 1–4 MultiTrig (+6) | 5, 9, 3, 9 | 5, 9, 3, 9 |
| Steps 1–4 Drift (+8) | 30, −45, 27, −40 | 30, −45, 27, −40 |
| Steps 1–4 Probability (+10) | 82, 100, 48, 87 | 82 %, 100 %, 48 %, 87 % |
| Steps 1–4 E. Deviation (+12) | 18, 28, 46, 60 | 18 %, 28 %, 46 %, 60 % |
| Steps 1–4 Mute (+14) | 0, 1, 0, 1 | PLAY, MUTE, PLAY, MUTE |

Track Mode (track header +10): Track 1 set to ZigZag alone stores 4, with the Mode list on screen reading Forward, Backward, FW & BW, FW2 & BW2, ZigZag, Random Once, Random, Random2.

Length is stored as shown. Track 2 was set to 8 because the Length knob wouldn't select 7; step recording can still produce other lengths (SQ3 stored 9).

- With the first patch playing, the synth's MIDI output sent note 72 at velocity 74 on its channel: the stored note and velocity are the MIDI values.
- All 374 tracks in the factory banks and a full backup parse exactly to their ends with the §12.1 layout.

## Sequencer: SEQ Settings (record 0x00)

The written 8-step patch, saved on the synth after changing SEQ Settings page 1 and muting Track 2:

| Setting | Before | After | Word |
|---|---|---|---|
| Time Signature | 4/4 | 7/8 | w1 3 → 22 |
| Overdub | On | Off | w2 1 → 0 |
| Play Reset LFO | On | Off | w3 1 → 0 |
| ChordScale Pos | Pre-SEQ | Post-SEQ | w5 0 → 1 |
| Play Mode | Parallel | Series | w6 0 → 1 |
| Gate Mode | MultiTrig First | Gate First | w7 0 → 1 |
| Track 2 On | on | muted | nothing changed |

## Sequencer: note release velocity

A written patch (Seq+10) with eight notes, note +10 set to 0, 16, 32, 48, 64, 80, 96, 108, played with Arp Seq TX on. The MIDI output, beside the same sequence with every +10 at 64:

| Note +10 | 0 | 16 | 32 | 48 | 64 | 80 | 96 | 108 |
|---|---|---|---|---|---|---|---|---|
| note-off velocity sent | 0 | 16 | 32 | 48 | 64 | 80 | 96 | 108 |

Note-on times (150 ms apart at 100 BPM, 1/16) and lengths (75 ms, gate 50 %) were the same in both.

The same sequence written with track header +19 at 2 and 3, and +20 at 8 and 4, played identically (MIDI output captured) and showed the same step settings.

## Sequencer: recorded poly aftertouch

A held C5 recorded in real time while poly aftertouch was sent over USB MIDI as 0, 16, 32 … 127 … 16, 0. The note's copy in each step carries the samples that fell in that step:

| Step | +16 mask | Set slices | *n* | Values |
|---|---|---|---|---|
| 37 | 0x00004020 | 5, 14 | 2 | 16, 32 |
| 38 | 0x00001088 | 3, 7, 12 | 3 | 32, 48, 64 |
| 41 | 0x00001088 | 3, 7, 12 | 3 | 112, 127, 112 |
| 44 | 0x00002090 | 4, 7, 13 | 3 | 64, 48, 32 |

In all 34 curves seen (factory and recorded) the mask's bit count equals *n*. The channel aftertouch, pitch bend and mod wheel notes recorded in the same pass stored no data.

## Sequencer: recorded Macro moves

Macro 1 turned slowly up, then Macro 2 down, recorded in real time on the Macro track alone (Track 1 not armed):

| Steps | Lane 1 (Macro 1) | Lane 2 (Macro 2) |
|---|---|---|
| 1–8 | 100 → 198, 5–19 samples per step | empty |
| 9–10 | 198, one sample | empty |
| 11–18 | 198, one sample | 100 → 0, 1–22 samples per step |
| 19–32 | 198, one sample | empty |

All 54 lanes with samples have a mask whose bit count equals the sample count, and every mask bit is below 48. Lanes 3–16 stayed empty in every step.

## Sequencer: Macro track settings

Read on the synth and compared with the 0x1E header:

| Setting | Shown | Word |
|---|---|---|
| Rate | 1/1 | w0 6 |
| Length | 26 | w2, w7 26 |
| Mode | Backward | w6 1 |
| Swing | 55 % | w9 55 |
| Step Offset | 7 | w8 7 |
| Scale | 90 % | w10 90 |
| S&H | 25 | w4 8 |
| Bit Redux | 24 | w5 1 |
| MIDI RX / TX | 2 / 1 | w11 0x0102 |
| Local | Upper | w12 2 (default Global = 1) |

## Multi Edit settings

Three test Multis written to the synth over USB (the Manager protocol in ASM's SysEx specification), loaded and read off Multi Edit pages 1–3 and the macro page. MT1 is KeySplit, MT2 Dual with Velocity Split, MT3 is MT1 with a new crossfade and routing.

| Setting | Stored (MT1 / MT2 / MT3) | Shown |
|---|---|---|
| Multi mode (0x44) | 1 / 0 | Key Split / Dual |
| Velocity Split, Lower Max, Upper Min (0x46–0x4A) | MT2: 1, 40, 90 | On, 40, 90 |
| Lower / Upper Level (0x4C, 0x4E) | 300, 390 / 250, 410 | −6.0, +3.0 / −11.0, +5.0 dB |
| Lower / Upper Fade (0x50, 0x52) | MT2: 22, 44 | 22, 44 |
| Key Split (0x54) | 52 | E3 |
| Crossfade (0x56) | 20 / – / 7 | 40 / – / 14 |
| Lower / Upper Octave (0x58, 0x5A) | 2, 5 / 6, 1 | −2, +1 / +2, −3 |
| Balance (0x5C) | 592 / 432 | +10.0 / −10.0 |
| Arp Assign (0x5E) | 2 / 0 / 1 | Lower / Upper / Upper |
| Sustain Pedal (0x60) | 1 / 2 / 1 | Upper / Lower / Upper |
| Ribbon (0x62) | 2 / 1 / 0 | Lower / Upper / Both |
| Pitch Bend (0x64) | 0 / 2 / 0 | Both / Lower / Both |
| Mod Wheel (0x66) | 1 / 0 / 0 | Upper / Both / Both |
| Macro 1–8 parts (0x68–0x76), MT3 | 0, 1, 1, 2, 0, 2, 1, 2 | Both, Upper, Upper, Lower, Both, Lower, Upper, Lower |
| Lower / Upper Pan (0x78, 0x7A) | 352, 752 / 272, 672 | −20, +30 / −30, +20 |

## Multi banks and backups

The container evidence is structural:

- ASM's three factory `.Leviasynthmulti` files re-encode byte for byte from the §13 layout.
- In every one of their 128 Multis, the second piece equals the patch at the same slot in the `-U` part bank and the third the one in the `-L` bank (all 128 Upper and 128 Lower patches, in each of the three files).
- A backup made on the synth (firmware 1.2.x) unpacks to banks A–H and M1–M5; each Multi bank in it re-encodes byte for byte, and each single bank parses as §1.
- Across the backup's 640 Multis, the header words placed from the manual sit at the manual's defaults in most Multis (Lower Max 63 / Upper Min 64 in 632, levels 360 = 0 dB in about 390, octaves 4 = 0 in about 580, split 60 = C4 in 594).
