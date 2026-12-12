/*
 * check.c: runs tests/verification.csv (stored value -> what the synth's screen showed)
 * through the helpers in leviasynth_values.h. Also compiles all three headers together,
 * so their static asserts run. Build: cc -Iinclude tests/check.c -lm && ./a.out tests/verification.csv
 * SPDX-License-Identifier: MIT
 */
#include <math.h>
#include <stdio.h>
#include <stdlib.h>
#include <string.h>
#include "leviasynth_patch.h"
#include "leviasynth_enums.h"
#include "leviasynth_values.h"

static int eval(const char *fn, int16_t raw, double *out)
{
    int v = 0, n = 0;
    if (!strcmp(fn, "level")) *out = levia_level(raw);
    else if (!strcmp(fn, "bipolar64")) *out = levia_bipolar64(raw);
    else if (!strcmp(fn, "bipolar128")) *out = levia_bipolar128(raw);
    else if (!strcmp(fn, "feedback_pct")) *out = levia_feedback_pct(raw);
    else if (!strcmp(fn, "ratio")) *out = levia_ratio(raw);
    else if (!strcmp(fn, "keyscale_pct")) *out = levia_keyscale_pct(raw);
    else if (!strcmp(fn, "curve")) *out = levia_curve(raw);
    else if (!strcmp(fn, "carrier_detune")) *out = levia_carrier_detune(raw);
    else if (!strcmp(fn, "filter_keytrack_pct")) *out = levia_filter_keytrack_pct(raw);
    else if (!strcmp(fn, "tempo")) *out = levia_tempo(raw);
    else if (!strcmp(fn, "morph_position")) *out = levia_morph_position(raw);
    else if (!strcmp(fn, "lfo_sync_slow_bars")) *out = levia_lfo_sync_slow_bars(raw);
    else if (!strcmp(fn, "lfo_rate_slow_hz")) *out = levia_lfo_rate_slow_hz(raw);
    else if (!strcmp(fn, "lfo_rate_fast_hz")) *out = levia_lfo_rate_fast_hz(raw);
    else if (!strcmp(fn, "slow_attack_s")) *out = levia_slow_attack_s(raw);
    else if (!strcmp(fn, "slow_decay_s")) *out = levia_slow_decay_s(raw);
    else if (!strcmp(fn, "slow_delay_high_s")) *out = levia_slow_delay_high_s(raw);
    else if (!strcmp(fn, "vibrato_rate_hz")) *out = levia_vibrato_rate_hz(raw);
    else if (!strcmp(fn, "entropy")) *out = levia_entropy(raw, &v, &n) ? v * 100 + n : 0;
    else return 0;
    return 1;
}

int main(int argc, char **argv)
{
    FILE *f = fopen(argc > 1 ? argv[1] : "tests/verification.csv", "r");
    char line[512], fn[64];
    int raw, total = 0, failed = 0;
    double expected, tol, got;
    if (!f) { perror("verification.csv"); return 2; }
    if (!fgets(line, sizeof line, f)) return 2; /* header */
    while (fgets(line, sizeof line, f)) {
        if (sscanf(line, "%63[^,],%d,%lf,%lf", fn, &raw, &expected, &tol) != 4) continue;
        total++;
        if (!eval(fn, (int16_t)raw, &got)) { printf("unknown function %s\n", fn); failed++; continue; }
        if (fabs(got - expected) > tol + 1e-9) { printf("FAIL %s(%d) = %g, expected %g\n", fn, raw, got, expected); failed++; }
    }
    fclose(f);
    printf("%d vectors, %d failed\n", total, failed);
    return failed != 0;
}
