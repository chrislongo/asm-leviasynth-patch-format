# ASM Leviasynth lists

> **Work in progress.** See the [README](README.md).

Every code in the patch file and the name it stands for. Confidence marks as in [FORMAT.md](FORMAT.md). Most of these lists follow the order in the owner's manual. Where the stored order differs from the manual, that's noted.

## Waveforms
Oscillator w1, 0–322 (323 waveforms) ✓

The order is the manual's waveform table read **down the left column, then down the right column**. Checked on the synth across both columns (e.g. 52 = Artrex 3, 285 = Orland 8, 178 = Klangor 4).

| Index | Waveform |
|---|---|
| 0 | Sine |
| 1 | Triangle |
| 2 | TriSaw |
| 3 | Saw |
| 4 | Square |
| 5–8 | Faebear 1–4 |
| 9–19 | RanN 1–11 |
| 20–26 | Salex 1–7 |
| 27–29 | Hunter 1–3 |
| 30–35 | Calishuri 1–6 |
| 36–40 | Squad 1–5 |
| 41–45 | Spotgwen 1–5 |
| 46–49 | PepnoSee 1–4 |
| 50–55 | Artrex 1–6 |
| 56–58 | Olliecut 1–3 |
| 59–65 | Rampadam 1–7 |
| 66–73 | Rodimi 1–8 |
| 74–77 | JenRamp 1–4 |
| 78–80 | Hollow 1–3 |
| 81–91 | Switch 1–11 |
| 92–112 | ModernPW 1–21 |
| 113–131 | Kinetic 1–19 |
| 132–137 | Pulse 1–6 |
| 138–145 | Horizon 1–8 |
| 146–150 | SyncLav 1–5 |
| 151–154 | Esquire 1–4 |
| 155–160 | ChriMey 1–6 |
| 161–167 | Spect A 1–7 |
| 168–174 | Spect X 1–7 |
| 175–179 | Klangor 1–5 |
| 180–182 | Induct 1–3 |
| 183–191 | Scorpio 1–9 |
| 192–196 | Belview 1–5 |
| 197–204 | Chendom 1–8 |
| 205–211 | Glefan 1–7 |
| 212–213 | Sqarbel 1–2 |
| 214–216 | Obob 1–3 |
| 217–219 | Ingvay 1–3 |
| 220–222 | Particl 1–3 |
| 223–228 | Vokz 1–6 |
| 229–233 | Flux 1–5 |
| 234–241 | Alweg 1–8 |
| 242–247 | Tronic 1–6 |
| 248–253 | Duotone 1–6 |
| 254–257 | Bobanab 1–4 |
| 258–264 | Melotic 1–7 |
| 265–272 | Cluster 1–8 |
| 273–277 | Micoten 1–5 |
| 278–285 | Orland 1–8 |
| 286–292 | Neuton 1–7 |
| 293–299 | Xfer 1–7 |
| 300–303 | Resyn 1–4 |
| 304–307 | Sano 1–4 |
| 308–322 | SquRoo 1–15 |

## Algorithm mode
0x42E ✓ · 0 Single · 1 Morph · 2 Custom

## Polyphony
0x46, manual order ✓ (1, 4, 6 and 8 checked) · 0 Poly Rotate · 1 Poly Reassign · 2 Mono · 3 Mono Lo · 4 Mono Hi · 5 Unison · 6 Unison Lo · 7 Unison Hi · 8 Unison Poly

## Panner
0x4E, manual order ✓ (10 checked) · 0 Alter Loop · 1 Alter LoopMir · 2 Alter · 3 Alter Mir · 4 Alter Rev · 5 Alter RevMir · 6 Rotate Loop · 7 Rotate LoopMir · 8 Rotate · 9 Rotate Mir · 10 Sides · 11 Sides Mir · 12 Sides Rev · 13 Sides RevMir · 14 Random · 15 Mod Only

## Scales
0x7A ✓ (1, 7, 38, 39, 40, 45, 50, 55, 60, 65, 70 checked) · 0 Custom · 1 Chromatic · 2 Major · 3 BeBop Maj · 4 BeBop · 5 Mixolydian · 6 Harmonic Major · 7 Lydian · 8 Lydian Aug · 9 Acoustic · 10 Pentatonic Maj · 11 Locrian Maj · 12 Prometheus · 13 Whole Tone · 14 Melodic Minor · 15 Half Diminished · 16 Aeolian · 17 Dorian · 18 Harmonic Minor · 19 Algerian · 20 Gypsy · 21 Hungarian · 22 Ukranian · 23 Dim. Whole Tone · 24 Locrian · 25 Neapolitan Major · 26 Neapolitan Minor · 27 Phrygian · 28 Flamenco · 29 Persian · 30 Phrygian Dominant · 31 Enigmatic · 32 Tritone · 33 In · 34 Insen · 35 Augmented · 36 Blues · 37 Pentatonic Minor · 38 Hirajoshi · 39 Micro #1 … (the microtuning scales follow; 39 checked)

## Bit depth
0x6E ✓ (5–11 read) · 0 Off · 1 16 · 2 12 · 3 10 · 4 9 · 5 8 · 6 7 · 7 6 · 8 5 · 9 4. 4 bits is the lowest: 10 and 11 also show 4, and no patch stores more than 9

## Vibrato sync
0x60 ✓ (all 16 read) · 0 1/4 · 1 1/8 · 2 1/16 (INIT) · 3 1/32 · 4 1/1 T · 5 1/2 T · 6 1/4 T · 7 1/8 T · 8 1/16 T · 9 1/32 T · 10 1/1 D · 11 1/2 D · 12 1/4 D · 13 1/8 D · 14 1/16 D · 15 1/32 D

## Glide
0x66 ✓ (all five read) · 0 Off · 1 Glide (Time) · 2 Glide (Distance) · 3 Gliss (Time) · 4 Gliss (Distance)

## Oscillator modes
Oscillator w0 ✓ · 0 Phase Mod · 1 Freq Mod · 2 PW Mod · 3 HTE Sync · 4 PD Square · 5 PD Saw · 6 PD Saw Pulse

## Pitch modes
Oscillator w11 ✓ · 0 Semitone · 1 Ratio · 2 Frequency

## ENV source
Oscillator w41 ✓ · 0 Self · 1 Env 1 · 2 Env 2 · 3 Env 3

## Envelope trigger sources
✓ (4 = LFO 3 and 9 = SusPed On checked) · 0 Off · 1 Note On · 2–6 LFO 1–5 · 7 Ribbon On · 8 Ribbon Release · 9 Sustain Pedal On · 10 Mod In 1 · 11 Mod In 2

## Stage loop
✓ · 1 Delay>Attack · 2 Delay>Hold · 3 Delay>Decay

## Envelope / LFO quantize
✓ (6 = 9 and 5 = 17 checked) · 0 Off · 1 257 · 2 129 · 3 65 · 4 33 · 5 17 · 6 9 · 7 5 · 8 3 (Hydrasynth list; the range matches)

## Digital filter types
0x4C4, manual order ✓ · 0 SEM LP-BP-HP · 1 SEM LP-NO-HP · 2 HP MS20 · 3 HP 3-Ler · 4 HP Stn12 · 5 BP 3-Ler · 6 BP Stn12 · 7 LP Ldr12 · 8 LP Ldr24 · 9 LP Fat12 · 10 LP Fat24 · 11 LP Gate · 12 LP MS20 · 13 LP 3-Ler · 14 LP Stn12 · 15 LP 1Pole · 16 LP 8Pole · 17 Vowel

## Vowel orders
0x4D8 ✓ (4 = IOUAE checked) · 0 AEIOU · 1 AIUEO · 2 AUIOE · 3 AOUIE · 4 IOUAE · 5 UEOAI · 6 IOEAU · 7 UIEAO

## FX types
Pre/Post-FX ✓ · 0 Bypass · 1 Chorus · 2 Flanger · 3 Rotary · 4 Phaser · 5 Lo-Fi · 6 Tremolo · 7 EQ · 8 Compressor · 9 Distort

## FX sidechain
Pre/Post-FX +14 (Compressor only) ✓ (all but 0 checked) · 0 Off · 1 BPM Duck · 2 Tap · 3 Mod In 1 · 4 Mod In 2 (Hydrasynth list)

## Pad play mode
0x9E8 ✓ (all three read) · 0 Chromatic Piano · 1 Chromatic Scale · 2 Scale Only. Higher codes show Scale Only

## Sequencer track mode
Note track header +10 and Macro track w6 ✓ (0, 1 and 4 read; the order is the screen's) · 0 Forward · 1 Backward · 2 FW & BW · 3 FW2 & BW2 · 4 ZigZag · 5 Random Once · 6 Random · 7 Random2

## SEQ Settings
Record 0x00 ✓ · Time Signature (w1): 0–15 = 1/4 … 16/4, 16–31 = 1/8 … 16/8, 32–47 = 1/16 … 16/16 · Overdub, Play Reset LFO (w2, w3): 0 Off · 1 On · ChordScale Pos (w5): 0 Pre-SEQ · 1 Post-SEQ · Play Mode (w6): 0 Parallel · 1 Series · Gate Mode (w7): 0 MultiTrig First · 1 Gate First

## Macro track
Record 0x1E header ✓ · S&H (w4): 0 Off, then 1–32 = 32 … 1 · Bit Redux (w5): 0 Off · 1 24 · 2 16 · 3 8 · 4 4 · 5 2 · MIDI (w11): low byte RX, high byte TX, 0 Default or the channel · Local (w12): 0 Off · 1 Global · 2 Upper · 3 Lower

## Ribbon mode
0x54E ~ (Hydrasynth list; keyboard model only) · 0 Pitch Bend · 1 Theremin · 2 Mod Only

## Macro name presets
0x53E + 2·*m* ✓ (0 = Custom Name and 7 = Air read on the synth) · 0 = Custom Name (typed); otherwise the preset name picked on the macro's Name page, numbered from 1 in the synth's list, which runs alphabetically: 1 2nd · 2 3rd · 3 4th · 4 5th · 5 6th · 6 7th · 7 Air …. Other pairs seen in patches (the stored name can be edited after picking, so a few values carry two names): 3 4th · 10 Attack · 19 Brighten · 21 Chance · 23 Chorus · 24 Compress · 26 Crystal · 27 Cutoff · 30 Darken · 31 Decay · 32 Delay · 34 Distort · 35 Drive · 36 Dry/Wet · 37 ENV Amt · 40 EQ - Mid · 42 Feedback · 43 Filter · 44 Flanger · 48 GateTime · 49 Glide · 58 LFO Amt · 70 Noise · 75 Overdriv · 76 Pan · 77 Phase · 81 Pitch · 89 Ratchet · 91 Release · 93 Reso · 94 Reverb · 95 Rotary · 108 Sub · 111 Thicken · 113 Time · 124 Wow

## Delay types
✓ **Hydrasynth order, not the manual's** · 0 Basic Mono · 1 Basic Stereo · 2 Pan Delay · 3 LRC Delay · 4 Reverse

## Reverb types
✓ **Neither the manual's order nor the Hydrasynth's** · 0 Room · 1 Hall · 2 Plate · 3 Cloud

## LFO waves
✓ · 0 Sine · 1 Triangle · 2 Saw Up · 3 Saw Down · 4 Square · 5 Pulse 27% · 6 Pulse 13% · 7 S&H · 8 Noise · 9 Random · 10 Step

## Arp divisions
0x9C6, the note tracks' Rate (track header +0) and the Macro track's Rate (w0), manual order ✓ (6 = 1/1, 9 = 1/8, 10 = 1/16 checked) · 0 64' · 1 32' · 2 24' · 3 16' · 4 12' · 5 8' · 6 1/1 · 7 1/2 · 8 1/4 · 9 1/8 · 10 1/16 · 11 1/32 · 12 1/1T · 13 1/2T · 14 1/4T · 15 1/8T · 16 1/16T · 17 1/32T

## Arp modes
0x9D0, manual order (0 Up and 8 Phrase checked) ✓ · 0 Up · 1 Down · 2 Up/Dn · 3 Up&Dn · 4 Order · 5 RandOnce · 6 Random · 7 Chord · 8 Phrase

## Arp octave modes
✓ (3 = Alt checked) · 0 Up · 1 Dn · 2 UpDn · 3 Alt · 4 Alt2 · 5 Random

## Mod sources
Mod matrix sources, 0xA58 ✓ (the manual's order; it makes sense of every route in the corpus, e.g. Osc *n* Env → Osc *n* Feedback, Velocity Off → Env Release)

| Code | Source |
|---|---|
| 0 | (none) |
| 1 | Env 1 |
| 2 | Env 2 |
| 3 | Env 3 |
| 4 | Env 4 |
| 5 | Env 5 |
| 6 | LFO 1 |
| 7 | LFO 2 |
| 8 | LFO 3 |
| 9 | LFO 4 |
| 10 | LFO 5 |
| 11 | LFO 1+ (unipolar) |
| 12 | LFO 2+ (unipolar) |
| 13 | LFO 3+ (unipolar) |
| 14 | LFO 4+ (unipolar) |
| 15 | LFO 5+ (unipolar) |
| 16 | Osc 1 Env |
| 17 | Osc 2 Env |
| 18 | Osc 3 Env |
| 19 | Osc 4 Env |
| 20 | Osc 5 Env |
| 21 | Osc 6 Env |
| 22 | Osc 7 Env |
| 23 | Osc 8 Env |
| 24 | Keytrack |
| 25 | PolyAT |
| 26 | MonoAT |
| 27 | Velocity On |
| 28 | Velocity Off |
| 29 | Voice Mod |
| 30 | Voice Mod+ |
| 31 | Mod Wheel |
| 32 | Pitch Bend |
| 33 | Ribbon Abs |
| 34 | Ribbon Abs+ |
| 35 | Ribbon Rel |
| 36 | MPE-X |
| 37 | MPE-Y Rel |
| 38 | MPE-Y Abs |
| 39 | Expression pedal |
| 40 | Sustain pedal |
| 41 | CV Mod In 1 |
| 42 | CV Mod In 2 |
| 43–170 | MIDI CC 0–127 (code − 43) |

## Mod destinations
Mod matrix (0xA98) and macro (0xB58) destinations. 0 = none.

This list is the manual's destination table, flattened in order. It was worked out from macro names across about a thousand patches: every macro named "Reverb" points at 158, "Delay" at 153, "Waveform" at 9 / 23 / 37 / … (Osc *n* Wave), and so on. Codes 143–145 and 227–449 were then read off the Mod Matrix page from a written test bank (RO DEST).

| Codes | Destinations, in order | Formula | |
|---|---|---|---|
| 1–112 | Osc 1–8 × 14 params | 1 + 14·(osc−1) + param, params below | ✓ |
| 113–126 | All Osc × 14 params | 113 + param | ✓ |
| 127–130 | Carriers Init / ENV Level, Modulators Init / ENV Level |  | ✓ |
| 131–137 | Digital filter: Cutoff, Resonance, Morph, Drive, ENV 1 Amt, LFO 1 Amt, Level |  | ✓ |
| 138–142 | Analog filter: Cutoff, Resonance, Pre-drive, ENV 2 Amt, LFO 2 Amt |  | ✓ |
| 143–145 | VCA: Level, Initial Level, LFO 3 Amt |  | ✓ |
| 146–148 | Pre-FX: Param 1, Param 2, Dry/Wet |  | ✓ |
| 149–153 | Delay: Time, Feedback, Wet Tone, Feedback Tone, Dry/Wet |  | ✓ |
| 154–158 | Reverb: Time, Tone, High Damp, Low Damp, Dry/Wet |  | ✓ |
| 159–161 | Post-FX: Param 1, Param 2, Dry/Wet |  | ✓ |
| 162–206 | Env 1–5 × 9: Attack, Hold, Decay, Sustain, Release, Level, Attack/Decay/Release Curve | 162 + 9·(env−1) + param | ✓ |
| 207–226 | LFO 1–5 × 4: Rate, Level, Smooth, Steps | 207 + 4·(lfo−1) + param | ✓ |
| 227–236 | Voice: Unison Detune, Pan, Analog Feel, Pitch Bend, Vibrato Amt, Vibrato Rate, Glide Toggle, Glide Time, Glide Curve, Panner Width |  | ✓ |
| 237–268 | Mod matrix route depth 1–32 | 237 + route − 1 | ✓ |
| 269–276 | Macro 1–8 |  | ✓ |
| 277–278 | Algorithm, Algorithm Morph |  | ✓ |
| 279–289 | Arp: Mode, Division, Swing, Gate, Octave, Octave Mode, Length, Phrase, Entropy Shuffle, Ratchet, Chance |  | ✓ |
| 290–300 | Seq Track 1: Gate, MultiTrig, Drift, Probability, Deviation (shown "E. Deviation"), Rate, Length, Mode, Swing, Step Offset, Transpose |  | ✓ |
| 301–311 | Seq Track 2: same 11 |  | ✓ |
| 312–319 | Seq Macro Track: Rate, Length, Mode, Swing, Step Offset, Scale, S&H, Bit Redux |  | ✓ |
| 320–321 | CV Mod Out 1, 2 |  | ✓ |
| 322–449 | MIDI CC 0–127 | CC 0, 1, 63, 127 read | ✓ |

Oscillator parameter index (0–13): 0 Initial Level, 1 ENV Level, 2 Pitch, 3 Ratio, 4 Fine, 5 Feedback, 6 Phase, 7 Pan, 8 Wave, 9 Attack, 10 Hold, 11 Decay, 12 Sustain, 13 Release.

## Multi mode
Multi header 0x44 ✓ · 0 Dual · 1 KeySplit

## Multi controller routing
Multi header ✓ · Sustain Pedal 0x60, Ribbon 0x62, Pitch Bend 0x64, Mod Wheel 0x66 and the macro parts 0x68–0x76: 0 Both · 1 Upper · 2 Lower · Arp Assign 0x5E: 1 Upper · 2 Lower (0 also shows Upper)
