/* mus_enc.c - the encoder of the sound core's music (fpga/doomsfx): 16-bit mono samples on stdin -> codes on stdout.

     mus_enc 4|8 [-l<depth>] [-f] [-d]

   4: IMA ADPCM, 4 bits a sample, two a byte (the first in the high half) - kit 3 to kit 7
   8: the core's 8-bit codes, a byte a sample (model/doomsfx.h SFX_MUSIC_8BIT) - kit 7
   -l<n>  look n samples ahead (1: none; the default 4): for each sample the nearest code and its two neighbours are
          tried, with what each leads to over the next n - 1 samples, and the one with the least error in all is taken
   -f     flat noise (no shaping).  Without it the noise that is left is moved in frequency by what the music is at
          that moment: under a bass-heavy passage up to the top of the band, where the ear is weakest, and the other
          way under a bright one
   -d     write what the core will play (16-bit samples) in place of the codes: to listen, to measure

   The decoders are the core's own (model/doomsfx.c), so the codes play as this program heard them.
   The two ideas - the look ahead and the noise shaped by the source - are those of David Bryant's adpcm-xq
   (https://github.com/dbry/adpcm-xq, BSD-3-Clause); the code here is this project's, for its own two formats, which
   are one stream with no blocks.  MIT licence. */
#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <string.h>

static const int16_t step_t[89] = {7, 8, 9, 10, 11, 12, 13, 14, 16, 17, 19, 21, 23, 25, 28, 31, 34, 37, 41, 45, 50, 55, 60,
    66, 73, 80, 88, 97, 107, 118, 130, 143, 157, 173, 190, 209, 230, 253, 279, 307, 337, 371, 408, 449, 494, 544, 598, 658,
    724, 796, 876, 963, 1060, 1166, 1282, 1411, 1552, 1707, 1878, 2066, 2272, 2499, 2749, 3024, 3327, 3660, 4026, 4428,
    4871, 5358, 5894, 6484, 7132, 7845, 8630, 9493, 10442, 11487, 12635, 13899, 15289, 16818, 18500, 20350, 22385, 24623,
    27086, 29794, 32767};
static const int8_t idx4_t[8] = {-1, -1, -1, -1, 2, 4, 6, 8};
static const int8_t idx8_t[8] = {-1, 0, 1, 3, 6, 9, 11, 12};
static int32_t mul8[128];               /* 2 val + 1 */

typedef struct { int32_t pred, idx; } dec_t;
static int bits = 4, nmag = 8;

static inline void dec(dec_t *s, int c)
{
    int32_t st = step_t[s->idx], d;
    if (bits == 4) {
        d = st >> 3;
        if (c & 4) d += st;
        if (c & 2) d += st >> 1;
        if (c & 1) d += st >> 2;
        s->pred = c & 8 ? s->pred - d : s->pred + d;
        s->idx += idx4_t[c & 7];
    } else {
        uint32_t q = ((uint32_t)mul8[c & 127] * (uint32_t)st) >> 4;
        if (q > 65535) q = 65535;
        s->pred = c & 128 ? s->pred - (int32_t)q : s->pred + (int32_t)q;
        s->idx += idx8_t[(c & 127) >> 4];
    }
    if (s->pred > 32767) s->pred = 32767;
    if (s->pred < -32768) s->pred = -32768;
    if (s->idx < 0) s->idx = 0;
    if (s->idx > 88) s->idx = 88;
}

/* the size (without the sign) whose step is nearest under the difference d >= 0 */
static inline int near_mag(const dec_t *s, int32_t d)
{
    int32_t st = step_t[s->idx];
    if (bits == 4) {
        int m = 0;
        if (d >= st) { m |= 4; d -= st; }
        if (d >= st >> 1) { m |= 2; d -= st >> 1; }
        if (d >= st >> 2) m |= 1;
        return m;
    } else {
        int64_t tgt = ((int64_t)d << 4) / st;
        int lo = 0, hi = 127;
        while (lo < hi) { int mid = (lo + hi + 1) / 2; if (mul8[mid] <= tgt) lo = mid; else hi = mid - 1; }
        return lo;
    }
}

static const int16_t *X;
static const int16_t *W;                /* the shaping, x 1024, a sample */
static long N;

/* the least cost (the squared errors against the shaped targets) from sample n on, depth samples deep; the code for
   sample n in *code.  e1: the error at sample n - 1, x 16 */
static int64_t search(dec_t s, int32_t e1, long n, int depth, int *code, int64_t limit)
{
    int32_t v16 = ((int32_t)X[n] << 4) - (int32_t)(((int64_t)W[n] * e1) >> 10);    /* the target, x 16 */
    int32_t v = v16 >> 4, d = v - s.pred;
    int sg = 0, m0, cand[3], nc = 0;
    int64_t best = INT64_MAX;
    const int sign = bits == 4 ? 8 : 128;
    if (d < 0) { sg = sign; d = -d; }
    m0 = near_mag(&s, d);
    cand[nc++] = sg | m0;
    cand[nc++] = m0 + 1 < nmag ? (sg | (m0 + 1)) : -1;
    cand[nc++] = m0 > 0 ? (sg | (m0 - 1)) : ((sg ^ sign) | 0);     /* (under the smallest: the smallest the other way) */
    for (int k = 0; k < 3; k++) {
        dec_t t = s;
        int32_t e;
        int64_t c;
        if (cand[k] < 0) continue;
        dec(&t, cand[k]);
        e = (t.pred << 4) - v16;
        c = (int64_t)e * e;
        if (c >= best || c >= limit) continue;
        if (depth > 1 && n + 1 < N) {
            int64_t r = search(t, e, n + 1, depth - 1, NULL, (best < limit ? best : limit) - c);
            if (r == INT64_MAX) continue;                   /* (every way on costs more than the best so far) */
            c += r;
        }
        if (c < best) { best = c; if (code) *code = cand[k]; }
    }
    return best;
}

int main(int argc, char **argv)
{
    int depth = 4, flat = 0, pcm = 0;
    long cap = 1 << 20;
    int16_t *x = malloc(cap * 2), *w;
    int c0, c1;
    dec_t s = {0, 0};
    int32_t e1 = 0;
    if (argc < 2 || (argv[1][0] != '4' && argv[1][0] != '8')) { fprintf(stderr, "mus_enc 4|8 [-l<depth>] [-f] [-d]\n"); return 1; }
    bits = argv[1][0] - '0'; nmag = bits == 4 ? 8 : 128;
    for (int i = 2; i < argc; i++) {
        if (!strncmp(argv[i], "-l", 2)) depth = atoi(argv[i] + 2);
        else if (!strcmp(argv[i], "-f")) flat = 1;
        else if (!strcmp(argv[i], "-d")) pcm = 1;
    }
    if (depth < 1) depth = 1;
    if (depth > 8) depth = 8;
    for (int m = 0; m < 128; m++) mul8[m] = 2 * (m < 64 ? m : (8 + (m & 7)) << (((m - 64) >> 3) + 3)) + 1;
    while ((c0 = getchar()) != EOF && (c1 = getchar()) != EOF) {
        if (N == cap) { cap *= 2; x = realloc(x, cap * 2); }
        x[N++] = (int16_t)(c0 | c1 << 8);
    }
    w = calloc(N + 1, 2);
    if (!flat) {
        /* the shaping by the source: how much lower in frequency than higher the music is around each sample (the
           sums and differences of neighbours, each averaged over 46 ms) - bass-heavy: the noise up (to +0.9); bright:
           down (to -0.5) */
        int64_t lf = 0, hf = 0;
        for (long n = 0; n < N; n++) {
            int32_t a = x[n], b = n ? x[n - 1] : 0, l = a + b, h = a - b;
            lf += ((int64_t)(l < 0 ? -l : l) * 256 - lf) >> 11;
            hf += ((int64_t)(h < 0 ? -h : h) * 256 - hf) >> 11;
            {   /* (lf - hf) / (lf + hf): +1 all low, -1 all high */
                int64_t sum = lf + hf + 256;
                int32_t r = (int32_t)(((lf - hf) * 1024) / sum);
                int32_t k = (r * 5) / 4;                    /* a little more than the balance */
                if (k > 922) k = 922;
                if (k < -512) k = -512;
                w[n] = (int16_t)k;
            }
        }
        /* (the average runs 46 ms behind: take it from 23 ms ahead) */
        for (long n = 0; n + 1024 < N; n++) w[n] = w[n + 1024];
    }
    X = x; W = w;
    {
        int have = 0, prev = 0;
        for (long n = 0; n < N; n++) {
            int code = 0;
            int32_t v16;
            search(s, e1, n, depth, &code, INT64_MAX);
            v16 = ((int32_t)x[n] << 4) - (int32_t)(((int64_t)w[n] * e1) >> 10);
            dec(&s, code);
            e1 = (s.pred << 4) - v16;
            if (e1 > 1 << 22) e1 = 1 << 22;                 /* (an overload: the feedback held) */
            if (e1 < -(1 << 22)) e1 = -(1 << 22);
            if (pcm) { putchar(s.pred & 255); putchar((s.pred >> 8) & 255); }
            else if (bits == 8) putchar(code);
            else if (have) { putchar(prev << 4 | code); have = 0; }
            else { prev = code; have = 1; }
        }
        if (!pcm && bits == 4 && have) putchar(prev << 4);
    }
    return 0;
}
