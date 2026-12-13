# Method: decoding the ASM Leviasynth patch format

How this documentation was made, and how to extend it the same way.

## Clean room

Everything here comes from the synth itself and from public sources:

- patch files saved on the synth and exported the normal way, and the differences between them;
- values read off the synth's screen;
- the synth's MIDI parameter messages (NRPN), sent and received over its MIDI port;
- recordings of its audio output;
- the owner's manual, for parameter names, ranges and list orders;
- the openly licensed Hydrasynth projects (Edisyn, hydrasynth-editor), which share many tables;
- ASM's Leviasynth SysEx Specification, as a cross-check (below).

ASM's own software and firmware weren't examined, and factory banks aren't published here. A field that can't be settled this way stays open.

## ASM's SysEx specification

ASM's *Leviasynth SysEx Specification* (revision 1.2, 2 December 2026) describes the synth's USB and SysEx transfer protocols and gives the patch and Multi structures as C declarations. It came out after the patch body had been mapped here, and it agrees with every offset in FORMAT.md, including the reserved word at 0x9E6 (its former use was the pad mode) and the order of the ribbon words.

It names fields but mostly doesn't give ranges or list values, and it treats the sequencer data as opaque. So it's used for two things here: confirming the layout, and naming words that never change in a saved patch (favourite flag, patch tempo, scale key and edit notes, tap trigger, the bias words). Those are marked "(spec)" in FORMAT.md. Where a screen reading and the spec's name differ (oscillator w32), the screen reading is kept. The transfer protocols are outside the scope of these file-format notes, but they make testing easier: test patches and Multis can be written straight into spare slots and read back over USB, with no bank export or import in between (MT1–MT3 were made this way).

## The loop

1. **Start from INIT.** Initialize a patch on the synth, so every field has its default.
2. **Change one thing, or one thing per module.** Use the synth's repeated modules to collect many data points from one patch: 8 oscillators, 5 envelopes, 5 LFOs. Give each one a different value of the same parameter.
3. **Save it** into a bank and export the bank. Name patches after the test (T01, L1…).
4. **Photograph or write down the screen**, the values the synth shows.
5. **Diff the patch against INIT.** Each changed word belongs to the knob you turned. The value you wrote down gives the scaling.
6. **Check it against the corpus.** A new reading should agree with the factory banks. For example, a decoded field's value distribution across about a thousand patches should cluster where the manual says its defaults are.

Three more techniques did a lot of the work:

- **Macro names as labels.** Factory macros are named after what they control ("Reverb", "Delay", "Waveform", "Detune"). Tallying macro name against destination code across the corpus decoded the whole mod-destination list without any hardware test; a written test bank later confirmed it on screen.
- **Distinct values.** Set every knob on a page to a different, recognisable number (10, 20, 30 …). One diff then maps every field on the page.
- **Combined patches.** Take that further: change dozens of settings across the whole patch in one go (filters, envelopes, LFOs, arp, macros), each to a value nothing else uses. Test patch K1 mapped about 60 settings at once. It also caught a layout mistake: an unexpected change pointed at the real location of the oscillator Mode words.

## Working over MIDI (NRPN)

With **Param TX** and **Param RX** set to NRPN, the synth sends a 14-bit NRPN message (CC 99, 98, 6, 38) whenever a knob moves, and applies the ones it receives. That turns the loop into a conversation, with one save to tie it to the file:

1. **Discover:** listen while the controls under test are nudged once each, in a set order. Each control shows up as its own NRPN number.
2. **Link to the file:** send a distinctive value to every control found, save once from INIT, and diff. Each changed word belongs to one NRPN.
3. **Read tables:** send values one by one (or one per envelope or LFO at a time) and read the screen. No saving or exporting in between.

The numbers found so far are collected in [NRPN.md](NRPN.md). What the messages look like:

- Most controls send the stored value × 8 (0–8192 for 0–1024; 8 = On for switches).
- Some NRPNs (63/*x*) carry several settings: the value is 64 × a selector plus a value of 0–63, so larger values can't be sent that way. ENV 1's Delay, Speed Mode, BPM Sync, Legato, Reset, Freerun and Env Loop all share 63/0 ([NRPN.md](NRPN.md#envelopes-15)).
- Per-instance controls step through consecutive numbers: Osc *n* envelope Legato, Reset and Freerun are 95/(79+*n*), 95/(31+*n*), 95/(15+*n*).
- A received switch doesn't redraw on the open page; leave the page and come back.
- Not everything is received: Arp Clock Lock is sent (57/3) but a received Off didn't change it. The Chord button sends nothing.
- Arp settings share 57/3 (the high bits pick the setting, e.g. 1 Division, 5 Octaves, 6 Mode, 7 Length, 15 Clock Lock); Swing has its own number, 57/5. Pre/Post-FX: type 59/127 and 60/127, preset 59/0 and 60/0, Sidechain 59/115 and 60/115, knobs 65/111–112 and 59/48, 59/64, 59/80 (Post: 65/114–115, 60/48, 60/64, 60/80), Dry/Wet 65/110 and 65/113.
- Not sent at all: the sequencer track settings and step edits, the aftertouch, MPE and control-input pages (machine-wide), and most of Multi Edit (one setting sent 112/32).
- An unconnected input may send noise (here 63/56 and 63/87 every few seconds); filter it out.

## Calibrating from recordings

The file says what a knob is set to; recordings say what it does. To measure how the synth responds (FM depth, loudness, envelope shapes), make test patches that hold one steady, simple tone, and record them.

1. **Keep each tone simple.** One sine carrier and at most one sine modulator, envelopes held open (sustain full, attack 0), and everything else neutral: Vibrato 0, FX off, pre-drive 0, Carrier Detune 64, keyscale 100 %. Change one value from patch to patch.
2. **Record dry**, one WAV with the patches in order, each held about 2 s with a second of silence between them. Play the same note throughout (A3 here).
3. **Measure.** Split the recording at the silences, take a spectrum from the middle of each note, and read the harmonic levels.
   - For FM depth, fit the modulation index with Bessel functions. With carrier and modulator at ratio 1, harmonic *h* has amplitude |J<sub>h−1</sub>(β) + (−1)<sup>h</sup> J<sub>h+1</sub>(β)|. Other ratios fold the same way.
   - For envelope shapes, time the level's fall to −6, −12, −20, −30 and −40 dB.
4. **Check the neutral settings first.** An early round here had keyscale at 0 % (believed to be "off"), which bent every reading by note. A value that changes with the note you play, when nothing in the patch should, points at keyscale.

## Test patches used so far

| Patch | Setup | Settled |
|---|---|---|
| T01 | Osc 1–8 Attack at 0, 10 ms, 50 ms, 100 ms, 500 ms, 1 s, 5 s, max | attack word, time table |
| T07 | Osc 1–8 Ratio at 0.25, 0.5, 1, 1.5, 2, 3, 7, 64 | pitch mode word, ratio rule |
| T09 | Osc 1: Velocity +10, PolyAT +30, Pan −20 (Osc Stereo on). Osc 2: ENV Source Env 2 | page-5 words, Osc Stereo |
| T10 | VCA page: all 8 knobs at distinct values | VCA block |
| T12 | Voice pages 1–4: every knob at a distinct non-default value | Voice block 0x46–0x7C |
| T12b | Polyphony Poly Reassign (Voice Limit 7), Mono Hi, Unison Lo | Polyphony list, Voice Limit |
| T12c | Random Phase alone, Panner Mode alone, Snap Off | the Voice switches |
| K1 | One patch, ~60 settings at distinct values across filters, envelopes, LFOs, keyscale, algorithm, arp, macros | filter order, envelope/LFO options, arp, morph, macro values |
| K2 | Osc 1–7 in Slow mode with distinct Attack, Decay, Release, Delay and Hold (5 group-page photos) | Slow time lists, Speed Mode word |
| K3 | ENV 1–5 BPM on at 1/16 … 1/1; LFO 1–3 Slow and 4–5 Fast, BPM on, at distinct divisions | synced words for envelopes and LFOs, both LFO division lists |
| K4 | ENV 1 and Osc 1 with five distinct synced segments; LFO synced delay and fade-in (Fast and Slow); slowest Slow synced rates | synced segment order, LFO synced delay/fade-in, long Slow divisions |
| K5 | Digital filter LP Ldr24, Drive 70, Post; LFO 1–5 Fast at 15–100 Hz with delays 10 ms … 5.12 s | drive words, Fast rate curve, LFO delay table |
| K6 | Chord, arp page 2, octave shift, ENV Speed, macro buttons, glide, scale | chord block, Entropy/Step Offset/Tap Rhythm, octave word, macro button states |
| L1 | LFO 1–5 Slow at 5, 8, 12, 18, 25 Hz | Slow rate curve |
| L2 | LFO 1–5 Fast at 5, 10, 30, 80, 150 Hz | Speed Mode word, Fast rate points |
| CAL 1–4 | Recorded two-oscillator tones: modulator level, Initial vs ENV level, feedback, ratio fine, loudness, sustain, decay curves, modulator ratio and note | the oscillator-behaviour section of VALUES.md |
| CAL 5–7 | Feedback at levels 32/64/128, velocity series, keyscale at C2–C6, feedback modulators in a chain | feedback vs level, velocity and keyscale response, modulator feedback |
| Vintage sets | CAL-style tones with Vintage Digital on + 12-bit | the Vintage Digital depth law and feedback |
| K7 | Over NRPN from INIT: osc envelope switches, curves and trigger sources, ENV delay/hold, ENV Slow times, Fast LFO rates, Clock Lock, Chord button | osc envelope w37–w49, ENV w5/w6 tables, Slow lists shared, the Fast LFO curve, 0x9E4, 0x9F4 |
| U1 | From INIT over NRPN: Pre/Post-FX Sidechain, unused arp settings | FX +14 = Compressor Sidechain |
| NRPN steps | Over NRPN from INIT: LFO 1–5 Slow rates stepped through raw 560–690; ENV 1–4 Slow Attack, Decay, Hold, Release and Delay at unread steps | the Slow LFO curve, both Slow time lists, Slow Delay = 2 × t13 |
| RO | A written read-off bank: 26 patches from INIT with unread codes, 70 mod destinations and every FX type at two values each, read off the screen | Glide, Bit Depth and synced vibrato lists, scales 38–70, mod destinations 143–145 and 227–449, all FX knob meanings |
| Probe 9E6 | Two INIT patches written with only 0x9E6–0x9EE changed, read on the Pad page | Pad Play Mode, Key, Scale and Offset at 0x9E8–0x9EE |
| Macro1 | Macro 1 named from the preset list (Air), Macro 2 typed (Foo) | 0x53E macro name presets |
| Arp1 | Phrase (in Phrase mode), Ratchet and Chance at their maximum | the three arp ranges |
| Slow Delay 1–3 | Three patches written over USB, all 13 envelopes in Slow mode with Delay at raw 89–127 | the Slow Delay curve above raw 90 |
| MT1–MT3 | Multis written over USB with every Multi Edit setting at a distinct value: KeySplit, Dual with Velocity Split, then a crossfade and routing probe | every Multi Edit field (§13) |
| SQ1–SQ4 | Step-recorded single note, three steps, Track 2 note, chord | the sequencer track layout (§12.1) |
| SQ5, SQ6 | Track settings on both tracks; four steps with every step setting changed, photographed | the track header and the step block |
| Mode1 | Track 1 Mode set to ZigZag alone | track Mode at header +10 |
| Seq+10 | A written 8-step sequence with note +10 at 0, 16 … 108, its MIDI output captured | note +10 = release velocity |
| Seq+19, Seq+20 | The same sequence with track header +19 at 2 and 3, +20 at 8 and 4, played and captured | no effect on playback; both copied as read |
| SEQ Settings | The written 8-step patch with every SEQ Settings page 1 setting changed (Time Signature 7/8, Overdub, Play Reset LFO, ChordScale Pos, Play Mode, Gate Mode) and Track 2 muted, saved on the synth | record 0x00; mutes aren't saved |
| Seq controllers | Four held notes recorded in real time from a computer over USB MIDI, each with one controller swept 0 → 127 → 0 in steps of 16: channel aftertouch, pitch bend, mod wheel, poly aftertouch | only poly aftertouch stored, in the note element |
| Seq macros | Macro 1 turned up, then Macro 2 turned down, recorded in real time on the Macro track | record 0x1E lane layout and samples |
| Seq macro settings | The same patch with every Macro track setting changed on the synth | record 0x1E header words |
| (existing patches) | Envelope, FX, reverb, delay and LFO pages read off the screen | delay/reverb order and types, FX tables, curves, feedback, waveform names |

## Open items

The README's [Help wanted](README.md#help-wanted) section lists these for contributors, including what needs a keyboard Leviasynth.

| Open | Test patch that would settle it |
|---|---|
| 0x9E6, now marked reserved | Always 0; a written probe at 1 and 3 showed nothing, and the pad Play / Step Seq button isn't saved. Only a patch where it isn't 0 would reopen it |
| Sequencer leftovers (§12): note element +12…+15 and +20, Macro track w1, the three words at the start of each Macro step block | No test planned yet |
| Note-track lane samples (§12.1), filled in three factory patches | A keyboard Leviasynth sequence recorded while moving the pitch and mod wheels and the ribbon |
| Velocity curves and keyscale curves other than Linear | Recorded test tones as for CAL 5 with the curve set |
| Ribbon value meanings at 0x54E–0x56C (layout confirmed by the SysEx spec; keyboard model only, the Desktop has no ribbon) | A keyboard Leviasynth patch from INIT with every ribbon setting at a distinct value |
| Microtuning tables, arp phrases (§14) | A backup after making one custom tuning and one user phrase |

## Lessons

- **Check what a default means before calibrating.** Keyscale at 100 % is *no* scaling and 0 % is the most. Getting this backwards scaled the first rounds' readings; they still showed the right shapes, but the absolute constant had to be redone at 100 %.
- **Measure a setting in context.** Feedback measured on an oscillator playing alone was 5–10× stronger than the same feedback heard through a carrier.
- **Check the fit range before calling something a limit.** The apparent Vintage depth "saturation" at high levels was the fit's index range, not the synth.
- **Identify test patches by content, not name.** One set of test patches came back with names and contents shuffled; decoding the contents and matching them to the recipes sorted it out.
- **Mode switches can change whole laws**, not just add colour: Vintage Digital triples FM depth and removes the frequency roll-off.

Please report results with the test setup, the stored values (or the exported bank) and what the screen showed.
