/* SPDX-License-Identifier: GPL-3.0-only */
/* The lofi fork's additions:
 *   tape     the TAPE INSERT moves a steady tone's pitch by about +-0.8 % at WOW 127 (wow), only a little at WOW 0 and
 *            FLUT 127 (flutter), the level stays near the dry one, bounded
 *   fuzzes   OCTFZ, GATE, MUFF: bounded, heard; OCTFZ puts energy an octave up; GATE silences a quiet signal
 *   scenes   GLO > LO-FI: each scene sets DUST, the TEXTURE bed and an INSERT on the tracks whose INSERT was OFF, keeps
 *            an INSERT the user chose, AMT scales; CLEAN takes them out again; a bar of each scene playing is bounded
 *   fade     GLO > PARTS > FADE: a mute fades over a bar of the tempo (FAST: ~8 blocks, as before)
 * Exit status: the number of failed checks. */
#include <stdint.h>
#define main hostsim_main
#include "hostsim.c"
#undef main
static int fails;
static void check(int ok, const char *what)
{
    printf("lofi: %-88s %s\n", what, ok ? "ok" : "FAIL");
    fails += !ok;
}

/* the pitch range of a 1 kHz sine through TAPE: the zero-crossing periods' min and max, samples */
static void tape_periods(int wow, int flut, double *mn, double *mx, double *rms_ratio)
{
    static ins_t st;
    static int16_t p[P_COUNT];
    static int32_t b[CTL];
    double ph = 0, t_last = -1, ein = 0, eout = 0;
    long n = 0;
    int last = 0;
    memset(&st, 0, sizeof st);
    p[P_ITYPE] = IT_TAPE, p[P_IMIX] = 127, p[P_IA] = (int16_t)wow, p[P_IB] = (int16_t)flut, p[P_IC] = 0;
    *mn = 1e9, *mx = 0;
    for (int blk = 0; blk < 44100 * 4 / CTL; blk++) {
        for (int i = 0; i < CTL; i++) {
            b[i] = (int32_t)(16000 * sin(ph));
            ph += 2 * M_PI * 1000.0 / FS;
            if (blk > 400) ein += (double)b[i] * b[i];
        }
        ins_run(&st, p, b, CTL);
        for (int i = 0; i < CTL; i++, n++) {
            int v = b[i];
            if (blk > 400) eout += (double)v * v;
            if (n > 8000 && last < 0 && v >= 0) {
                double t = n - 1 + (double)(-last) / (v - last);
                if (t_last > 0) {
                    double per = t - t_last;
                    *mn = per < *mn ? per : *mn;
                    *mx = per > *mx ? per : *mx;
                }
                t_last = t;
            }
            last = v;
        }
    }
    *rms_ratio = sqrt(eout / ein);
}

static void t_tape(void)
{
    double mn, mx, r;
    tape_periods(127, 0, &mn, &mx, &r);
    printf("  WOW 127: pitch %+.2f %% .. %+.2f %%, level x%.2f\n", (44.1 / mx - 1) * 100, (44.1 / mn - 1) * 100, r);
    check(44.1 / mn - 1 > 0.005 && 44.1 / mn - 1 < 0.012 && 1 - 44.1 / mx > 0.005 && 1 - 44.1 / mx < 0.012,
          "TAPE WOW 127: the pitch drifts +-0.5 .. 1.2 %");
    check(r > 0.7 && r < 1.4, "TAPE: the level near the dry one");
    tape_periods(0, 127, &mn, &mx, &r);
    printf("  FLUT 127: pitch %+.2f %% .. %+.2f %%\n", (44.1 / mx - 1) * 100, (44.1 / mn - 1) * 100);
    check(44.1 / mn - 1 > 0.004 && 44.1 / mn - 1 < 0.02, "TAPE FLUT 127: a fast flutter of about 1 %");
    tape_periods(0, 0, &mn, &mx, &r);
    check(mx - mn < 0.05, "TAPE WOW 0 FLUT 0: a steady pitch (a plain short delay)");
}

static void t_fuzz(void)
{
    static int32_t b[CTL];
    int32_t v, mxo = 0;
    uint32_t ty;
    for (ty = IT_OCTFZ; ty <= IT_MUFF; ty++)
        for (v = -300000; v <= 300000; v += 37) {
            int32_t y = ins_shape(ty, v, 0);
            mxo = abs(y) > mxo ? abs(y) : mxo;
        }
    check(mxo <= 32767, "OCTFZ GATE MUFF: the shape bounded at any drive");
    check(ins_shape(IT_GATEFZ, 1000, 0) == 0 && ins_shape(IT_GATEFZ, -1000, 0) == 0 && ins_shape(IT_GATEFZ, 9000, 0) != 0,
          "GATE: a quiet signal gated, a loud one through");
    {   /* OCTFZ: a sine in, the octave above out (rectified: 2f stronger than f) */
        double e1c = 0, e1s = 0, e2c = 0, e2s = 0;
        for (int i = 0; i < 4410; i++) {
            double ph = 2 * M_PI * 100.0 * i / FS;
            int32_t y = ins_shape(IT_OCTFZ, (int32_t)(20000 * sin(ph)), 0);
            e1c += y * cos(ph), e1s += y * sin(ph), e2c += y * cos(2 * ph), e2s += y * sin(2 * ph);
        }
        check(hypot(e2c, e2s) > 2 * hypot(e1c, e1s), "OCTFZ: the octave up louder than the note");
    }
    (void)b;
}

static void t_scenes(void)
{
    static int32_t o[2u * CTL];
    uint32_t sc, i, b;
    host_tracks_init();
    trk[1].p[P_ITYPE] = 7, trk[1].p[P_IA] = 11;          /* the user's own FLANG on track 2 */
    song.g[G_LFAMT] = 96;
    song.g[G_LOFI] = 1;                                 /* DUSTY */
    lofi_apply();
    check(song.g[G_DUST] == 70 && song.g[G_TXSRC] == 1 && song.g[G_TXLVL] == 40, "DUSTY: DUST 70, a VINYL bed at 40");
    check(trk[0].p[P_ITYPE] == IT_TAPE && trk[2].p[P_ITYPE] == IT_TAPE && TDRUM->p[P_ITYPE] == IT_CRUSH,
          "DUSTY: TAPE on the synths whose INSERT was OFF, CRUSH on the drums");
    check(trk[1].p[P_ITYPE] == 7 && trk[1].p[P_IA] == 11, "a scene keeps an INSERT the user chose");
    song.g[G_LFAMT] = 48;
    lofi_apply();
    check(song.g[G_DUST] == 35 && trk[0].p[P_IA] == 15, "AMT 48: half the amounts (DUST, WOW), the scene set again");
    song.g[G_LOFI] = 3;                                 /* TAPE: over the scene's own INSERTs */
    song.g[G_LFAMT] = 96;
    lofi_apply();
    check(song.g[G_TXSRC] == 2 && trk[0].p[P_IA] == 80 && TDRUM->p[P_ITYPE] == 1,
          "another scene replaces the INSERTs a scene set (TAPE: WOW 80, the drums SOFT)");
    for (sc = 1; sc < NELEM(N_LOFI) - 1u; sc++) {       /* each scene playing a bar: bounded, finite */
        int32_t mx = 0;
        host_tracks_init();
        song.g[G_LOFI] = (int16_t)sc, song.g[G_LFAMT] = 127;
        lofi_apply();
        song.playing = 1;
        trk_note_on(&trk[0], 48, 110);
        trk_note_on(&trk[0], 55, 110);
        trk_note_on(&trk[1], 36, 110);
        for (b = 0; b < 2000u; b++) {
            if (b % 344u == 0u)
                drum_on(36, 120);              /* a GM kick */
            mix_block(o, CTL);
            for (i = 0; i < 2u * CTL; i++)
                mx = abs(o[i]) > mx ? abs(o[i]) : mx;
        }
        printf("  %-5s: peak %d\n", N_LOFI[sc], mx);
        check(mx > 300 && mx <= 32767, N_LOFI[sc]);
        song.playing = 0;
    }
    song.g[G_LOFI] = (int16_t)(NELEM(N_LOFI) - 1u);     /* CLEAN */
    trk[1].p[P_ITYPE] = 7;
    lofi_apply();
    check(!song.g[G_DUST] && !song.g[G_TXSRC] && trk[0].p[P_ITYPE] == 0 && TDRUM->p[P_ITYPE] == 0 && trk[1].p[P_ITYPE] == 7,
          "CLEAN: DUST, the bed and the scene's INSERTs out; the user's own kept");
}

static void t_fade(void)
{
    uint32_t n;
    host_tracks_init();
    song.g[G_BPM] = 120;
    song.g[G_MFADE] = 0;
    trk[0].att = 0, trk[0].p[P_MUTE] = 1;
    for (n = 0; n < 100u && trk[0].att < 32767; n++)
        gain_next(&trk[0]);
    check(n == 8u, "FADE FAST: a mute in 8 blocks (~6 ms), as before");
    song.g[G_MFADE] = 2;                                /* BAR: 4 beats at 120 BPM, 2 s, 2756 blocks */
    trk[0].att = 0;
    for (n = 0; n < 10000u && trk[0].att < 32767; n++)
        gain_next(&trk[0]);
    printf("  FADE BAR at 120 BPM: %u blocks (%.2f s)\n", n, n * (double)CTL / FS);
    check(n > 2600u && n < 2900u, "FADE BAR: a mute over a bar of the tempo");
    trk[0].p[P_MUTE] = 0;
    for (n = 0; n < 10000u && trk[0].att > 0; n++)
        gain_next(&trk[0]);
    check(n > 2600u && n < 2900u && mute_gain(trk[0].att) == 32767, "FADE BAR: and back in over a bar");
    song.g[G_MFADE] = 0;
}

int main(void)
{
    t_fade();
    t_tape();
    t_fuzz();
    t_scenes();
    printf("lofi: %s\n", fails ? "FAILED" : "all checks ok");
    return fails;
}
