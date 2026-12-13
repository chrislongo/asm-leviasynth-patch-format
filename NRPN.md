# Leviasynth NRPN map

The MIDI parameter numbers the Leviasynth sends and receives when **Parameter TX / RX** are set to NRPN (System, MIDI Parameters page 2). Each number is tied to the patch word it changes in [FORMAT.md](FORMAT.md). The owner's manual lists only the CC numbers (p. 169).

This map is being built section by section. So far it covers the **oscillators**, **envelopes 1–5**, **LFOs 1–5**, the **filters** and the **VCA** in full, plus the numbers met along the way for other sections. How the numbers were found is in [METHOD.md](METHOD.md#working-over-midi-nrpn); the readings are in [VERIFICATION.md](VERIFICATION.md#nrpns-linked-to-the-file).

Marks: ✓ the number was sent and the saved patch changed the word shown; ~ the number was captured from the synth and the word follows from the pattern, but it wasn't sent; ? captured, word unknown.

## Messages

- 14-bit NRPN on the Param channel: CC 99 (number MSB), CC 98 (number LSB), CC 6 (value MSB), CC 38 (value LSB). Numbers are written here as **MSB/LSB**, e.g. 81/0.
- The synth sends the whole message for every step of a knob, so a fast turn sends many.
- Two kinds of value:
  - **×8:** the value is the stored word × 8 (0–8192 for a 0–1024 word; 8 = On for a switch). Bipolar words keep their stored offset, so 512 = 0 is sent as 4096.
  - **Raw:** the value is the stored word itself, sometimes plus a fixed offset (noted below).
- A received switch doesn't redraw on the open page; leave the page and come back.
- An unconnected control input may send noise (63/56 and 63/87 every few seconds were seen); filter it out.

## Oscillators

*k* is the oscillator, 1–8. The word column is the oscillator word *w* from [FORMAT §3](FORMAT.md#3-oscillators-8--112-bytes-at-0x0ae--layout), at `0x0AE + 112·(k−1) + 2·w`.

Numbers come in three families:
- **100+(k−1) / *n*, raw:** the MSB picks the oscillator (100 = Osc 1 … 107 = Osc 8), the LSB the setting.
- **MSB / base+(k−1), ×8:** the LSB counts up by one per oscillator, e.g. Attack is 81/0 for Osc 1 and 81/7 for Osc 8.
- **58/(64 + 4·(k−1) + s−1), ×8:** the four trigger sources *s* = 1–4.

### Page 1

| Knob | Setting | NRPN | Value | Word | |
|---|---|---|---|---|---|
| 1 | Mode (hidden on Osc 1 unless Custom) | 108/32 | packed: Osc 2 sent 128/129 | w0 | ? |
| 2 | Waveform | 100+(k−1) / 1 | raw 0–322 | w1 | ✓ |
| 2 | (sent with every waveform step, always 0; probably Invert) | 100+(k−1) / 22 | raw | w2? | ? |
| 3 | Semitone (Pitch mode Semitone) | 100+(k−1) / 2 | raw, semitone + 36 (0–72) | w4 | ✓ |
| 3 | Ratio (Pitch mode Ratio) | 100+(k−1) / 6 | raw knob position | w3 | ✓ |
| 4 | Cent (Semitone) | 100+(k−1) / 3 | raw; only 0–7 tried, how −50…−1 are sent is untested | w15 | ✓ |
| 4 | Fine (Ratio) | 100+(k−1) / 7 | raw, fine + 5000 (5000 = 0.00) | w14 | ✓ |
| 5 | Initial Level | 64 / 57+(k−1) | ×8 | w9 | ✓ |
| 6 | ENV Level | 64 / 7+(k−1) | ×8 (4096 = 0) | w8 | ✓ |
| 7 | Feedback | 64 / 27+(k−1) | ×8 (4096 = 0%) | w7 | ✓ |
| 8 | Keytrack | 100+(k−1) / 4 | raw (300 = 100%) | w16 | ✓ |

Frequency mode wasn't swept, so its two numbers (w5, w6) are still unknown.

### Page 2: envelope times

| Knob | Setting | NRPN | BPM Sync on | Word (synced) | |
|---|---|---|---|---|---|
| 1 | Attack | 81 / 0+(k−1) | 83 / 0+(k−1) | w19 (w27) | ✓ |
| 2 | Decay | 81 / 16+(k−1) | 83 / 16+(k−1) | w20 (w28) | ✓ |
| 3 | Sustain | 81 / 24+(k−1) | same | w21 | ✓ |
| 4 | Release | 81 / 32+(k−1) | 83 / 32+(k−1) | w22 (w29) | ✓ |
| 5 | Delay | 95 / 88+(k−1) | 95 / 56+(k−1) | w23 (w30) | ✓ |
| 6 | Hold | 81 / 8+(k−1) | 83 / 8+(k−1) | w24 (w31) | ✓ |
| 7 | Speed Mode | 95 / 48+(k−1) | | w25 | ~ |
| 8 | BPM Sync | 95 / 120+(k−1) | | w26 | ~ |

All ×8. The synced numbers can be sent with BPM Sync off; the synth stores them anyway.

### Page 3: curves and switches

| Knob | Setting | NRPN | Word | |
|---|---|---|---|---|
| 1 | Attack curve | 95 / 96+(k−1) | w33 | ✓ |
| 2 | Decay curve | 95 / 104+(k−1) | w34 | ✓ |
| 3 | Quantize | 113 / 85+(k−1) | w35 | ✓ |
| 4 | Release curve | 95 / 112+(k−1) | w36 | ✓ |
| 5 | Legato | 95 / 80+(k−1) | w37 | ✓ |
| 6 | Reset | 95 / 32+(k−1) | w38 | ✓ |
| 7 | Freerun | 95 / 16+(k−1) | w39 | ✓ |
| 8 | Env Loop | 95 / 72+(k−1) | w40 | ✓ |

All ×8.

### Page 4: triggers and velocity

| Knob | Setting | NRPN | Word | |
|---|---|---|---|---|
| 1–4 | Trigger Source 1–4 | 58 / 64 + 4·(k−1) + (s−1) | w46–w49 | ✓ |
| 5 | Velocity Curve | 113 / 37+(k−1) | w43 | ✓ |
| 6 | Velocity > ENV | 113 / 53+(k−1) | w44 | ✓ |
| 7 | Stage Loop | 113 / 69+(k−1) | w45 | ✓ |

All ×8. In each 113/*x* group of 16, the five envelopes come first and the eight oscillators follow (113/32–36 ENV 1–5, 113/37–44 Osc 1–8); only Osc 1 and ENV 1 and 5 were sent, the rest follow from that.

### Page 5 and Keyscale Edit

| Knob | Setting | NRPN | Value | Word | |
|---|---|---|---|---|---|
| 1 | Pitch mode | 100+(k−1) / 8 | raw: 0 Semitone, 1 Ratio | w11 | ~ |
| 3 | Phase | 81 / 40+(k−1) | ×8 | w13 | ✓ |
| 5 | ENV Source | 100+(k−1) / 18 | raw | w41 | ✓ |
| 7 | Velocity | 100+(k−1) / 11 | raw (512 = 0) | w32 | ✓ |
| 8 | PolyAT | 100+(k−1) / 12 | raw (512 = 0) | w10 | ✓ |
| KS | Breakpoint | 100+(k−1) / 13 | raw MIDI note | w51 | ✓ |
| KS | Lower Scale | 100+(k−1) / 14 | raw 0–1024 | w52 | ✓ |
| KS | Lower curve | 100+(k−1) / 15 | raw (64 = Linear) | w53 | ✓ |
| KS | Upper curve | 100+(k−1) / 16 | raw | w54 | ✓ |
| KS | Upper Scale | 100+(k−1) / 17 | raw 0–1024 | w55 | ✓ |

Direct Out (knob 2, Custom algorithm only) and Pan (knob 6, Osc Stereo only) were hidden during the sweep.

### Buttons

| Button | NRPN | Value | Word | |
|---|---|---|---|---|
| Solo | 100+(k−1) / 9 | raw 0/1 | w17 | ✓ |
| Mute | 100+(k−1) / 10 | raw 0/1 | w18 | ✓ |

Solo and Mute exclude each other: pressing one sends the other as 0 too.

### Not placed yet

- **108/32 (Mode)** doesn't follow the oscillator order: Osc 2 sent 128 → 129, and another oscillator sent 640 → 641. The value's high bits seem to pick something, and the low bits hold the mode (?).

## Envelopes 1–5

*k* is the envelope, 1–5. The word column is the envelope word *w* from [FORMAT §7](FORMAT.md#7-envelopes-15-5--58-bytes-at-0x56e--layout), at `0x56E + 58·(k−1) + 2·w`.

Several settings share one number, **63/*e***: *e* is 0–3 for ENV 1–4 and 10 for ENV 5 (the LFOs take 4–8 in between). The value is 64·*sel* + *v*: *sel* picks the setting and *v* (0–63) is its value. Settings that need more than 63 can't be reached this way.

| *sel* | Setting | Word | |
|---|---|---|---|
| 12 | Env Loop | w21 | ✓ |
| 14 | Legato | w18 | ~ |
| 16 | Delay | w5 | ✓ |
| 24 | BPM Sync | w4 | ✓ |
| 26 | Freerun | w20 | ✓ |
| 30 | Reset | w19 | ✓ |
| 34 | Speed Mode | w7 | ✓ |
| 48 | synced Delay | w12 | ✓ |

### Page 1: times

| Knob | Setting | NRPN | BPM Sync on | Word (synced) | |
|---|---|---|---|---|---|
| 1 | Attack | 65 / 17+(k−1) | 67 / 17+(k−1) | w0 (w9) | ✓ |
| 2 | Decay | 65 / 27+(k−1) | 67 / 27+(k−1) | w1 (w10) | ✓ |
| 3 | Sustain | 65 / 32+(k−1) | same | w2 | ✓ |
| 4 | Release | 65 / 37+(k−1) | 67 / 37+(k−1) | w3 (w11) | ✓ |
| 5 | Delay | 63/*e*, *sel* 16 | 63/*e*, *sel* 48 | w5 (w12) | ✓ |
| 6 | Hold | 65 / 22+(k−1) | 67 / 22+(k−1) | w6 (w13) | ✓ |
| 7 | Speed Mode | 63/*e*, *sel* 34 | | w7 | ✓ |
| 8 | BPM Sync | 63/*e*, *sel* 24 | | w4 | ✓ |

65/*x* and 67/*x* are ×8.

### Page 2: curves and switches

| Knob | Setting | NRPN | Value | Word | |
|---|---|---|---|---|---|
| 1 | Attack curve | 63 / 112+(k−1) | raw | w14 | ✓ |
| 2 | Decay curve | 63 / 117+(k−1) | raw | w15 | ✓ |
| 3 | Quantize | 113 / 80+(k−1) | ×8 | w16 | ✓ |
| 4 | Release curve | 63 / 122+(k−1) | raw | w17 | ✓ |
| 5–8 | Legato, Reset, Freerun, Env Loop | 63/*e* (table above) | | w18–w21 | ✓ |

### Page 3: velocity and level

| Knob | Setting | NRPN | Word | |
|---|---|---|---|---|
| 5 | Velocity Curve | 113 / 32+(k−1) | w22 | ✓ |
| 6 | Velocity > ENV | 113 / 48+(k−1) | w23 | ✓ |
| 7 | Stage Loop | 113 / 64+(k−1) | w24 | ✓ |
| 8 | Level | 81 / 77+(k−1) | w8 | ✓ |

All ×8. Knobs 1–4 are unused on this page.

### Page 4: triggers

| Knob | Setting | NRPN | Word | |
|---|---|---|---|---|
| 1–4 | Trigger Source 1–4 | 58 / 96 + 4·(k−1) + (s−1) | w25–w28 | ✓ |

×8. These continue the oscillators' trigger numbers (58/64–95).

## LFOs 1–5

*k* is the LFO, 1–5. The word column is the LFO word *w* from [FORMAT §8](FORMAT.md#8-lfos-15-5--164-bytes-at-0x690-), at `0x690 + 164·(k−1) + 2·w`.

As with the envelopes, most settings share **63/(3+k)** (63/4 for LFO 1 … 63/8 for LFO 5), with the value 64·*sel* + *v*:

| *sel* | Setting | Word | |
|---|---|---|---|
| 0 | Waveform | w0 | ✓ |
| 2 | BPM Sync | w2 | ✓ |
| 6 | Trig Sync | w3 | ✓ |
| 12 | Smooth | w15 | ✓ |
| 14 | Steps | w14 | ✓ |
| 34 | Delay | w5 | ✓ |
| 36 | Fade In | w6 | ✓ |
| 38 | synced Fade In | w13 | ✓ |
| 40 | One-Shot | w16 | ✓ |
| 42 | Quantize | w7 | ✓ |
| 44 | Speed Mode | w4 | ✓ |
| 66 | synced Delay | w12 | ✓ |

### Page 1

| Knob | Setting | NRPN | BPM Sync on | Word (synced) | |
|---|---|---|---|---|---|
| 1 | Waveform | 63/(3+k), *sel* 0 | | w0 | ✓ |
| 2 | Rate | 65 / 5+(k−1), ×8 | 67 / 5+(k−1), ×8 | w1 (w11) | ✓ |
| 3 | Speed Mode | 63/(3+k), *sel* 44 | | w4 | ✓ |
| 4 | Trig Sync | 63/(3+k), *sel* 6 | | w3 | ✓ |
| 5 | Delay | 63/(3+k), *sel* 34 | 63/(3+k), *sel* 66 | w5 (w12) | ✓ |
| 6 | Fade In | 63/(3+k), *sel* 36 | 63/(3+k), *sel* 38 | w6 (w13) | ✓ |
| 7 | Quantize | 63/(3+k), *sel* 42 | | w7 | ✓ |
| 8 | Level | 65 / 11+(k−1), ×8 | | w10 | ✓ |

Rate goes above 63, so it has its own number; Delay and Fade In stop at 63 when sent this way (they reach 127 on the synth).

### Page 2 and Step Edit

| Knob | Setting | NRPN | Word | |
|---|---|---|---|---|
| 1 | Steps (Step wave, or One-Shot = Step) | 63/(3+k), *sel* 14 | w14 | ✓ |
| 2 | Smooth | 63/(3+k), *sel* 12 | w15 | ✓ |
| 3 | BPM Sync | 63/(3+k), *sel* 2 | w2 | ✓ |
| 4 | One-Shot | 63/(3+k), *sel* 40 | w16 | ✓ |
| 5 | Phase | 63 / 48+(k−1), raw | w8 | ✓ |
| Step Edit 1–8 | step values 1–8 (LFO 1) | 58 / 16–23, ×8 (4096 = 0) | w18–w25 | ✓ |

Phase Stagger (Trig Sync Off only) and Semi Lock (Step wave only) didn't show up in the sweep. Only the first eight steps of LFO 1 were captured; the numbers for steps 9–64 and for the other LFOs' steps are still unknown.

## Filters and VCA

One of each, so no instance numbering. Offsets are from [FORMAT §5](FORMAT.md#5-filters-and-vca-0x4c40x4fb). 63/*x* numbers here use selector 0, so their value is the stored value itself; the rest are ×8.

### Digital filter

| Page | Knob | Setting | NRPN | Offset | |
|---|---|---|---|---|---|
| 1 | 1 | Type | 63/35 | 0x4C4 | ✓ |
| 1 | 2 | Morph (SEM and Vowel types) | 64/46 | 0x4C6 | ✓ |
| 1 | 2 | Drive (other types) | not captured | 0x4D4 | |
| 1 | 3 | Cutoff | 64/44 | 0x4C8 | ✓ |
| 1 | 4 | Resonance | 64/45 | 0x4CA | ✓ |
| 1 | 5 | ENV 1 Amt | 65/99 | 0x4CC | ✓ |
| 1 | 6 | Velocity > Env | 65/106 | 0x4CE | ✓ |
| 1 | 7 | PolyAT | 113/94 | 0x4DA | ✓ |
| 1 | 8 | Keytrack | 65/103 | 0x4D2 | ✓ |
| 2 | 2 | Drive Pos | 63/41 | 0x4D6 | ✓ |
| 2 | 5 | Vowel Order (Vowel type) | 63/47 | 0x4D8 | ✓ |
| 2 | 7 | LFO 1 Amt | 65/98 | 0x4D0 | ✓ |
| 2 | 8 | D. Filt Level (also VCA knob 2) | 64/39 | 0x4DC | ✓ |

### Analog filter

| Knob | Setting | NRPN | Offset | |
|---|---|---|---|---|
| 1 | Pre-Drive | 64/43 | 0x4DE | ✓ |
| 2 | LFO 2 Amt | 65/96 | 0x4E8 | ✓ |
| 3 | Cutoff | 64/40 | 0x4E0 | ✓ |
| 4 | Resonance | 64/41 | 0x4E2 | ✓ |
| 5 | ENV 2 Amt | 65/97 | 0x4E4 | ✓ |
| 6 | Velocity > Env | 65/105 | 0x4E6 | ✓ |
| 7 | PolyAT | 113/93 | 0x4EC | ✓ |
| 8 | Keytrack | 65/102 | 0x4EA | ✓ |

### VCA

| Knob | Setting | NRPN | Offset | |
|---|---|---|---|---|
| 1 | OSCs Level | 64/15 | 0x4EE | ✓ |
| 2 | D.Filt Level | 64/39 | 0x4DC | ✓ |
| 3 | VCA Level | 65/101 | 0x4F6 | ✓ |
| 4 | Patch Level | 95/14 | 0x4FA | ✓ |
| 5 | LFO 3 Amt | 65/100 | 0x4F4 | ✓ |
| 6 | Velocity > ENV | 65/107 | 0x4F0 | ✓ |
| 7 | PolyAT | 65/109 | 0x4F2 | ✓ |
| 8 | Initial Level | 64/79 | 0x4F8 | ✓ |

## Other sections

Found while testing other parts of the patch. Not yet swept in full.

| Setting | NRPN | Value | |
|---|---|---|---|
| Arp settings | 57 / 3 | packed: high bits pick the setting (1 Division, 5 Octaves, 6 Mode, 7 Length, 15 Clock Lock) | ~ |
| Arp Swing | 57 / 5 | | ~ |
| Pre-FX / Post-FX type | 59/127, 60/127 | ×8 | ~ |
| Pre-FX / Post-FX preset | 59/0, 60/0 | ×8 | ~ |
| Pre-FX / Post-FX Sidechain | 59/115, 60/115 | ×8 | ✓ |
| Pre-FX knobs | 65/111, 65/112, 59/48, 59/64, 59/80 | ×8 | ~ |
| Post-FX knobs | 65/114, 65/115, 60/48, 60/64, 60/80 | ×8 | ~ |
| Pre-FX / Post-FX Dry/Wet | 65/110, 65/113 | ×8 | ~ |

Not sent at all: the sequencer track and step settings, the aftertouch, MPE and control-input pages, the Chord button, and most of Multi Edit (one setting sent 112/32). Arp Clock Lock is sent, but a received Off didn't change it.
