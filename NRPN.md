# Leviasynth NRPN map

The MIDI parameter numbers the Leviasynth sends and receives when **Parameter TX / RX** are set to NRPN (System, MIDI Parameters page 2). Each number is tied to the patch word it changes in [FORMAT.md](FORMAT.md). The owner's manual lists only the CC numbers (p. 169).

This map is being built section by section. So far it covers the **oscillators** in full, plus the numbers met along the way for other sections. How the numbers were found is in [METHOD.md](METHOD.md#working-over-midi-nrpn); the readings are in [VERIFICATION.md](VERIFICATION.md#oscillator-nrpns-linked-to-the-file).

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
| 3 | Quantize | 113 / 85 (Osc 1) | w35 | ✓ |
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
| 5 | Velocity Curve | 113 / 37 (Osc 1) | w43 | ✓ |
| 6 | Velocity > ENV | 113 / 53 (Osc 1) | w44 | ✓ |
| 7 | Stage Loop | 113 / 69 (Osc 1) | w45 | ✓ |

All ×8. The 113/*x* numbers were only captured for Osc 1; they sit 16 apart, which leaves room for *x*+(k−1) (~).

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

### Not placed yet

- **100/9 and 100/10** (raw 0/1, Osc 1) were sent twice in the sweep with no knob moving: one goes to 1 while the other goes to 0. They fit Solo and Mute (w17/w18), which exclude each other, but that's a guess (?).
- **108/32 (Mode)** doesn't follow the oscillator order: Osc 2 sent 128 → 129, and another oscillator sent 640 → 641. The value's high bits seem to pick something, and the low bits hold the mode (?).

## Other sections

Found while testing other parts of the patch. Not yet swept in full.

| Setting | NRPN | Value | |
|---|---|---|---|
| ENV *k* Delay (*k* = 1–5) | 63 / (k−1) | 1024 + raw; raw above 63 can't be sent this way | ✓ |
| LFO 1 Rate | 65 / 5 | ×8 | ✓ |
| Arp settings | 57 / 3 | packed: high bits pick the setting (1 Division, 5 Octaves, 6 Mode, 7 Length, 15 Clock Lock) | ~ |
| Arp Swing | 57 / 5 | | ~ |
| Pre-FX / Post-FX type | 59/127, 60/127 | ×8 | ~ |
| Pre-FX / Post-FX preset | 59/0, 60/0 | ×8 | ~ |
| Pre-FX / Post-FX Sidechain | 59/115, 60/115 | ×8 | ✓ |
| Pre-FX knobs | 65/111, 65/112, 59/48, 59/64, 59/80 | ×8 | ~ |
| Post-FX knobs | 65/114, 65/115, 60/48, 60/64, 60/80 | ×8 | ~ |
| Pre-FX / Post-FX Dry/Wet | 65/110, 65/113 | ×8 | ~ |

Not sent at all: the sequencer track and step settings, the aftertouch, MPE and control-input pages, the Chord button, and most of Multi Edit (one setting sent 112/32). Arp Clock Lock is sent, but a received Off didn't change it.
