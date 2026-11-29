/* Still longer character and object steps no scenario reaches, each written by hand from its translation,
 * the registers each leaves set kept as the PSP code leaves them. Checked with the snapshot test
 * (snaptest.c) where it can run them.
 */
#include "step.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861674(Cpu *c);
void f_0886469C(Cpu *c); void f_0886DB2C(Cpu *c); void f_0886A530(Cpu *c); void f_08862004(Cpu *c);
void f_0886B144(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c); void f_08821424(Cpu *c); void f_0887C614(Cpu *c); void f_08864740(Cpu *c);
void f_088D3EC0(Cpu *c); void f_0886CA2C(Cpu *c);

void f_08863114(Cpu *c); void f_088D3A64(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c);
void f_088D31AC(Cpu *c); void f_08821368(Cpu *c); void f_088D2E04(Cpu *c); void f_089D8C40(Cpu *c);
void f_08821AA8(Cpu *c); void f_08821044(Cpu *c);

void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c); void f_0887C408(Cpu *c);
void f_0882196C(Cpu *c); void f_08822EAC(Cpu *c); void f_0886E294(Cpu *c); void f_0886AE04(Cpu *c);
void f_0886C6EC(Cpu *c); void f_0886D2EC(Cpu *c); void f_08837098(Cpu *c); void f_08863A50(Cpu *c);
void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_08821330(Cpu *c); void f_0886BB1C(Cpu *c);
void f_088768F0(Cpu *c); void f_0887684C(Cpu *c); void f_0887DF88(Cpu *c); void f_088231C8(Cpu *c);
void f_08821A64(Cpu *c); void f_08863114(Cpu *c); void f_0886A6D4(Cpu *c); void f_0887FD2C(Cpu *c);
void f_0880A6CC(Cpu *c); void f_0880AEA8(Cpu *c); void f_08822D2C(Cpu *c); void f_089426E4(Cpu *c);
void f_088D3A64(Cpu *c); void f_088D2E04(Cpu *c); void f_088D31AC(Cpu *c); void f_08821AA8(Cpu *c);
void f_088054F0(Cpu *c); void f_0880A52C(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c);
void f_08816AC8(Cpu *c); void f_08816FC4(Cpu *c); void f_08821F9C(Cpu *c); void f_08823BEC(Cpu *c);
void f_0882E380(Cpu *c); void f_0882EACC(Cpu *c); void f_088A2134(Cpu *c); void f_088E492C(Cpu *c);
void f_088E5B30(Cpu *c); void f_089ED9B0(Cpu *c); void f_089EE850(Cpu *c); void f_089EE8B4(Cpu *c);
void f_089EE8E4(Cpu *c); void f_089F1C68(Cpu *c); void f_089F2188(Cpu *c);

/* (x, y, text): a message put on the 80x32 cell screen at 0x092DCA40 (4 bytes a cell): the
 * cell loop 0x0880A52C with colour 8, the 0x08A03B40 glyphs and the codes 0x20 / 0xA / 0x23;
 * off-screen or empty text does nothing. */
SFA_FUNC(0880A4C8, text_cells_put) {
    c->r[6] = c->r[5];
    uint32_t x = ARG(0) & 0xFFFF, y = c->r[6] & 0xFFFF;
    c->r[5] = x;
    ARG(0) = y;
    c->r[6] = (int32_t)x < 81;
    int fits = c->r[6] != 0;
    c->r[6] = (int32_t)y < 33;
    if (!fits) return;
    fits = c->r[6] != 0;
    c->r[6] = y << 6;
    if (!fits) return;
    ARG(0) = c->r[6] + (y << 4) + x;            /* y * 80 + x */
    c->r[2] = (ARG(0) << 2) + 0x092DCA40u;
    ARG(0) = 0x092DCA40u;
    c->r[10] = 0x23;
    c->r[9] = 0xA;
    c->r[8] = 0x20;
    c->r[6] = 8;
    ARG(0) = 0xFFFFFFFFu;
    c->r[11] = *B(c->r[7]);
    c->r[5] = 0x08A03B40u;
    if (c->r[11] == 0) return;
    f_0880A52C(c);
}

/* Starts the loader (0x08816AC8) and waits a frame at a time until 0x08816FC4 answers. */
SFA_FUNC(08818B5C, load_start_wait) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = 0x08818B70u; f_08816AC8(c);
    c->r[16] = 0xFFFFFFFFu;
    for (;;) {
        c->r[31] = 0x08818B7Cu; f_08816FC4(c);
        if (c->r[2] != c->r[16]) break;
        ARG(0) = 1; c->r[31] = 0x08818B8Cu; f_088054F0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* A round's end in its parent's 0x20 frame (s0 the round, s1 the fighter, s2 the mode): mode
 * 0xE runs 0x088A2134 (+4 0); a fighter with +79 runs 0x0882EACC, else 0x0882E380 (the
 * battle block 0x092E1228); +41 clears, then 0x08823BEC and 0x08821F9C. */
SFA_FUNC(088A20B8, round_end_mode) {
    uint32_t r = c->r[16], f = c->r[17];
    ARG(0) = 0xE;
    int m14 = c->r[18] == ARG(0);
    ARG(0) = r;
    if (m14) {
        c->r[5] = f; c->r[31] = 0x088A20CCu; f_088A2134(c);
        *H(r + 4) = 0;
        *B(r + 41) = 0;
    } else {
        ARG(0) = (uint32_t)S8(f + 79);
        int alt = ARG(0) != 0;
        ARG(0) = r;
        if (alt) {
            c->r[5] = f; c->r[31] = 0x088A2104u; f_0882EACC(c);
            *B(r + 41) = 0;
        } else {
            c->r[5] = 0x092E1228u;
            c->r[31] = 0x088A20F0u; f_0882E380(c);
            *B(r + 41) = 0;
        }
    }
    ARG(0) = r; c->r[5] = f; c->r[31] = 0x088A2114u; f_08823BEC(c);
    c->r[31] = 0x088A211Cu; f_08821F9C(c);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}

/* An ending scene's step on in its parent's 0x30 frame (s0 the scene, s1 the help text): +0
 * on, +2 / +40 0; the help text (0x0880A6CC) and, while +4 is under 480, its prompt
 * (0x0880A7B0), then 0x088E5B30 and 0x088E492C. */
SFA_FUNC(088E8E3C, ending_scene_next) {
    uint32_t s = c->r[16];
    ARG(0) = (uint32_t)*H(s) + 1;
    *B(s + 40) = 0;
    *H(s) = (uint16_t)ARG(0);
    *H(s + 2) = 0;
    ARG(0) = c->r[17]; c->r[5] = 1; c->r[6] = 0x24; c->r[7] = 0xC8; c->r[8] = 0xB;
    c->r[31] = 0x088E8E74u; f_0880A6CC(c);
    ARG(0) = S16(s + 4) < 480;
    int show = ARG(0) != 0;
    ARG(0) = 3;
    if (show) { c->r[5] = 0xE8; c->r[6] = 0xC9; c->r[31] = 0x088E8E90u; f_0880A7B0(c); }
    ARG(0) = s; c->r[31] = 0x088E8E98u; f_088E5B30(c);
    ARG(0) = s; c->r[31] = 0x088E8EA0u; f_088E492C(c);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[31] = *W(sp + 44);
    c->r[29] += 0x30;
}

/* (a0, voice, ...): a voice's sound start: 0x80540011 past the voice count 0x08E74080; else
 * 0x089EE8E4 sets it up (its error returned; the stack block at +16); when it asks for a stop
 * group (+84), 0x089F2188 gives the voices to stop, the stop loop 0x089EE8B4 runs from voice 0;
 * the end goes on at 0x089EE850. A 0x80 frame keeping s0..s2. */
SFA_FUNC(089EE7E0, voice_sound_start) {
    c->r[29] -= 0x80;
    uint32_t sp = c->r[29];
    *W(sp + 116) = c->r[17];
    c->r[17] = 0x08E70000u;
    c->r[13] = 0x80540000u;
    c->r[12] = *W(0x08E74080u);
    *W(sp + 112) = c->r[16];
    c->r[16] = c->r[5];
    c->r[3] = c->r[5] < c->r[12];
    *W(sp + 124) = c->r[31];
    c->r[5] = c->r[6];
    c->r[12] = 0x80540011u;
    c->r[6] = c->r[7];
    *W(sp + 120) = c->r[18];
    c->r[7] = c->r[8];
    c->r[8] = c->r[9];
    c->r[9] = c->r[10];
    c->r[10] = c->r[11];
    if (c->r[3] == 0) goto fail;
    c->r[11] = *W(sp + 128);
    c->r[3] = sp + 0x10;
    *W(sp) = c->r[3];
    c->r[31] = 0x089EE838u; f_089EE8E4(c);
    c->r[12] = c->r[2];
    if (c->r[2] != 0) goto fail;
    ARG(0) = *W(sp + 84);
    if (ARG(0) != 0) {
        c->r[5] = *W(sp + 88);
        c->r[31] = 0x089EE888u; f_089F2188(c);
        c->r[18] = c->r[2];
        if (c->r[2] != 0) {
            c->r[5] = *W(0x08E74080u);
            c->r[16] = 0;
            if (c->r[5] != 0) {
                c->r[7] = c->r[18];
                c->r[6] = c->r[7] & 1;
                ARG(0) = 0;
                c->r[5] = 0;
                if (c->r[6] != 0) {
                    c->r[31] = 0x089EE8D4u; f_089ED9B0(c);
                    ARG(0) = c->r[16];
                    c->r[31] = 0x089EE8DCu; f_089F1C68(c);
                }
                c->r[9] = *W(0x08E74080u);
                f_089EE8B4(c);
                return;
            }
        }
    }
    ARG(0) = c->r[16];
    f_089EE850(c);
    return;
fail:
    c->r[31] = *W(sp + 124);
    c->r[18] = *W(sp + 120);
    c->r[17] = *W(sp + 116);
    c->r[16] = *W(sp + 112);
    c->r[2] = c->r[12];
    c->r[29] += 0x80;
}
