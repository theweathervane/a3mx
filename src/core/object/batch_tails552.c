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
void f_0880AEA8(Cpu *c); void f_0883C730(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_0886469C(Cpu *c); void f_08864740(Cpu *c); void f_0887C4CC(Cpu *c);
void f_0887C614(Cpu *c); void f_0887E14C(Cpu *c); void f_088C3D9C(Cpu *c); void f_088D56C4(Cpu *c);
void f_088E3ED8(Cpu *c); void f_088E3F44(Cpu *c); void f_088E57F0(Cpu *c); void f_089421C4(Cpu *c);
void f_08942224(Cpu *c); void f_08956840(Cpu *c); void f_08977C34(Cpu *c); void f_089788D8(Cpu *c);
void f_0897EDDC(Cpu *c); void f_0897EDEC(Cpu *c); void f_0897EE54(Cpu *c); void f_0897EE64(Cpu *c);
void f_0897EF20(Cpu *c); void f_0897F3B4(Cpu *c); void f_0897FD50(Cpu *c); void f_089EF5C0(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}
static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (m): a yes / no prompt on the side's pad (0x08E75BA0 +12 or +56 by +53): left / right cue
 * 0x38 and flip +10; confirm cues 0x39 and on yes (+10 0) moves the page +6 on (+8 0, +18 1),
 * on no clears the 0x092E88A0 +123 flag, runs 0x0883C730 (0) and counts +8. */
SFA_FUNC(0883AC90, yes_no_prompt) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 53) & 1;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t m = c->r[16];
    c->r[17] = *W(0x08E75BA0u + (c->r[5] != 0 ? 12 : 56)) & 0xFFFF;
    if (c->r[17] & 0xC) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x0883ACE8u; f_0887C4CC(c);
        *H(m + 10) = (uint16_t)(*H(m + 10) ^ 1);
    }
    ARG(0) = c->r[17] & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x0883AD0Cu; f_0887C4CC(c);
        if (*H(m + 10) == 0) {
            uint32_t pg = *H(m + 6);
            *H(m + 8) = 0;
            c->r[5] = 1;
            *H(m + 6) = (uint16_t)(pg + 1);
            *H(m + 18) = 1;
        } else {
            *B(0x092E88A0u + 123) = 0;
            ARG(0) = 0; c->r[31] = 0x0883AD44u; f_0883C730(c);
            *H(m + 8) = (uint16_t)(*H(m + 8) + 1);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): a title object's start: +4 on, +38 / +15 / +14 / +9 cleared, +12 -1, +13 0x11, +24 7, x
 * +18 0x158 (0xA0 for a kind +3 of 17 or more), 0x088C3D9C, y +22 from the 0x08A3C458 table by
 * +3, +86 0x12, +148 3, +164 0, then 0x0880AEA8 (0, the 0x092D9E00 +72 word + 0x200, 0, 0x11,
 * 0x14). A 0x30 frame. */
SFA_FUNC(088C3C84, title_object_start) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    uint32_t p = *B(x + 4);
    *H(x + 38) = 0;
    *B(x + 4) = (uint8_t)(p + 1);
    *B(x + 15) = 0;
    *B(x + 14) = 0;
    *B(x + 9) = 0;
    *B(x + 12) = 0xFF;
    *B(x + 13) = 0x11;
    *H(x + 24) = 7;
    c->r[5] = 0x158;
    *H(x + 18) = 0x158;
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = x; c->r[31] = 0x088C3CD8u; f_088C3D9C(c);
    uint32_t k = *B(x + 3);
    if (!((int32_t)k < 17)) { c->r[5] = 0xA0; *H(x + 18) = 0xA0; }
    *H(x + 22) = (uint16_t)S16(0x08A3C472u + 2 * k - 26);
    *H(x + 86) = 0x12;
    *W(x + 148) = 3;
    *W(x + 164) = 0;
    ARG(0) = 0;
    c->r[5] = *W(0x092D9E00u + 72) + 0x200;
    c->r[6] = 0; c->r[7] = 0x11; c->r[8] = 0x14;
    c->r[31] = 0x088C3D40u; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (m): an ending scene's steps by +2: 0 sets +36 to +32 + 1 with 0x088E3ED8 (0x10) and a 0x78
 * wait at +4; 1 counts the wait down; 2 waits on 0x088E3F44; 3 resets (+2, +0) and runs
 * 0x088E57F0; 0x64 runs 0x088D56C4. */
SFA_FUNC(088E6754, ending_scene_steps) {
    uint32_t m = frame_x_in(c);
    uint32_t s = *H(m + 2);
    ARG(0) = s;
    c->r[5] = 0x64;
    if (s == 0x64) { c->r[5] = 3; call_x(c, m, f_088D56C4, 0x088E682Cu); frame_x_out(c); return; }
    if (s == 3) {
        c->r[5] = 2;
        *H(m + 2) = 0;
        *H(m) = 0;
        call_x(c, m, f_088E57F0, 0x088E681Cu);
        frame_x_out(c);
        return;
    }
    if (s == 2) {
        c->r[5] = 1;
        c->r[31] = 0x088E67F0u; f_088E3F44(c);
        if (c->r[2] != 0) *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
        frame_x_out(c);
        return;
    }
    c->r[5] = 1;
    if (s != 1 && s != 0) { frame_x_out(c); return; }
    if (s == 0) {
        c->r[5] = *B(m + 32) + 1;
        ARG(0) = 0x10;
        *B(m + 36) = (uint8_t)c->r[5];
        c->r[31] = 0x088E67A8u; f_088E3ED8(c);
        ARG(0) = *H(m + 2);
        c->r[5] = 0x78;
        *H(m + 4) = 0x78;
        *H(m + 2) = (uint16_t)(ARG(0) + 1);
    }
    int32_t t = S16(m + 4) - 1;
    *H(m + 4) = (uint16_t)t;
    if ((int16_t)t == 0) *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
    frame_x_out(c);
}

/* (x): by +6, 0x08942224 (set) or 0x089421C4. */
SFA_FUNC(08942188, pick_6_421c4) {
    c->r[5] = *B(ARG(0) + 6);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089421B8u; f_08942224(c); }
    else { c->r[31] = 0x089421A4u; f_089421C4(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): step 0 waits for a +77 (step on, 0x0887E14C) with 0x08861848; step 1 a hit (+75) steps on
 * with the speeds 0xA0000 / -0xC000 and action 0x1C, else 0x08861848; step 2 a hit runs
 * 0x08864740, else a +77 with the x speed not negative runs 0x08956840, then 0x08861848. */
SFA_FUNC(08955C1C, steps_hit_1c_b) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        c->r[5] = (uint32_t)S8(x + 77);
        if (c->r[5] != 0) { *B(x + 7) = 1; call_x(c, x, f_0887E14C, 0x08955C50u); }
        call_x(c, x, f_08861848, 0x08955C58u);
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 75);
        if ((int32_t)c->r[5] < 0) {
            *B(x + 7) = 2;
            *W(x + 96) = 0xA0000;
            *W(x + 104) = 0xFFFF4000u;
            c->r[5] = 0x1C;
            call_x(c, x, f_088616EC, 0x08955CA8u);
        } else call_x(c, x, f_08861848, 0x08955C7Cu);
    } else if (s == 2) {
        c->r[5] = 2;
        if (S8(x + 75) < 0) call_x(c, x, f_08864740, 0x08955CCCu);
        else {
            if (S8(x + 77) != 0 && (int32_t)*W(x + 96) >= 0) call_x(c, x, f_08956840, 0x08955CF0u);
            call_x(c, x, f_08861848, 0x08955CF8u);
        }
    }
    frame_x_out(c);
}

/* (x): step 0 starts a slide (step 1, x speed `vx`, +123 / +88 cleared, +260 from the
 * 0x08A90000 + `tab` table by +194, action `act`); later 0x08861848, a +123 is cleared (with +260
 * when `clear260`) through 0x089788D8, a hit (+75) runs 0x08977C34, else without a +77 x slides
 * by +96 toward its facing +11. */
static void slide_step(Cpu *c, uint32_t vx, uint32_t tab, uint32_t act, int clear260, uint32_t base) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    if (s == 0) {
        *B(x + 7) = 1;
        *W(x + 96) = vx;
        int32_t k = S8(x + 194);
        *B(x + 123) = 0;
        *W(x + 88) = 0;
        c->r[5] = (uint32_t)S8(0x08A90000u + tab + k);
        *B(x + 260) = (uint8_t)c->r[5];
        c->r[5] = act;
        call_x(c, x, f_088616EC, base + 0x54);
    } else {
        call_x(c, x, f_08861848, base + 0x64);
        if (S8(x + 123) != 0) {
            if (clear260) *B(x + 260) = 0;
            *B(x + 123) = 0;
            call_x(c, x, f_089788D8, base + (clear260 ? 0x80 : 0x7C));
        }
        uint32_t o = clear260 ? 0 : 4;
        if (S8(x + 75) & 0x80) call_x(c, x, f_08977C34, base + 0x98 - o);
        else if (S8(x + 77) == 0) {
            uint32_t v = *W(x + 96);
            *W(x + 16) = *B(x + 11) != 0 ? *W(x + 16) + v : *W(x + 16) + (0 - v);
        }
    }
    frame_x_out(c);
}
SFA_FUNC(0897481C, slide_step_21) { slide_step(c, 0x30000, 0xC6, 0x21, 1, 0x0897481Cu); }
SFA_FUNC(089748F8, slide_step_22) { slide_step(c, 0x40000, 0xC9, 0x22, 0, 0x089748F8u); }

/* (x): 0x0897FD50; landing (+22 above the floor +132): +20 the floor, +73 / +235 cleared,
 * 0x0887C614, then 0x0897EE54's 0x0897EE64, or 0x08861848 with +197 on and action 0x11; in the
 * air 0x0897EE54's 0x0897F3B4, else 0x08861848. */
SFA_FUNC(0897F2B8, land_checks_ee54) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0897FD50, 0x0897F2CCu);
    c->r[5] = (uint32_t)S16(x + 22);
    int32_t floor = S16(x + 132);
    if (S16(x + 22) < floor) {
        *W(x + 20) = (uint32_t)floor << 16;
        *B(x + 73) = 0;
        *B(x + 235) = 0;
        call_x(c, x, f_0887C614, 0x0897F334u);
        call_x(c, x, f_0897EE54, 0x0897F33Cu);
        if (c->r[2] != 0) call_x(c, x, f_0897EE64, 0x0897F34Cu);
        else {
            call_x(c, x, f_08861848, 0x0897F35Cu);
            c->r[5] = (uint32_t)S8(x + 197) + 1;
            *B(x + 197) = (uint8_t)c->r[5];
            c->r[5] = 0x11;
            call_x(c, x, f_0886163C, 0x0897F374u);
        }
    } else {
        call_x(c, x, f_0897EE54, 0x0897F384u);
        if (c->r[2] != 0) call_x(c, x, f_0897F3B4, 0x0897F394u);
        else call_x(c, x, f_08861848, 0x0897F3A4u);
    }
    frame_x_out(c);
}

/* (x): with any of the round flags (0x092E1228 +13 / +7, 0x08E75910 +38, x's +837) the turn to
 * +697 and 0x0886469C; else 0x0897EE54's 0x0897EE64, a hit (+75) clearing +123 and picking
 * 0x0897EDEC (0x0897EDDC set) or 0x0897EF20, or 0x08861848. */
SFA_FUNC(0897F414, flags_or_checks) {
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 13) & 0xFF;
    c->r[7] = (uint32_t)S8(0x08E75910u + 38);
    c->r[5] = (uint32_t)S8(c->r[5] + 7);
    c->r[6] = (c->r[7] | c->r[6]) & 0xFF;
    c->r[8] = ARG(0) + 0x334;
    c->r[5] = (c->r[5] | c->r[6]) & 0xFF;
    c->r[6] = (uint32_t)S8(c->r[8] + 17);
    uint32_t flags = (c->r[6] | c->r[5]) & 0xFF;
    uint32_t x = frame_x_in(c);
    if (flags != 0) {
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 11) = (uint8_t)c->r[5];
        call_x(c, x, f_0886469C, 0x0897F47Cu);
    } else {
        call_x(c, x, f_0897EE54, 0x0897F48Cu);
        if (c->r[2] != 0) call_x(c, x, f_0897EE64, 0x0897F49Cu);
        else if (S8(x + 75) & 0x80) {
            *B(x + 123) = 0;
            call_x(c, x, f_0897EDDC, 0x0897F4BCu);
            if (c->r[2] != 0) call_x(c, x, f_0897EDEC, 0x0897F4CCu);
            else call_x(c, x, f_0897EF20, 0x0897F4DCu);
        } else call_x(c, x, f_08861848, 0x0897F4ECu);
    }
    frame_x_out(c);
}

/* (n): a checked sequence slot release (0x089EF5C0): 0x80450001 before the voice library
 * starts. */
SFA_FUNC(089EE288, checked_seq_release) {
    c->r[3] = 0x08AE0000u;
    uint32_t st = *W(0x08AD80D0u);
    c->r[29] -= 0x10;
    c->r[2] = 0x80450000u;
    *W(c->r[29]) = c->r[31];
    c->r[5] = 0x80450001u;
    if (st != 0xFFFFFFFFu) { c->r[31] = 0x089EE2B0u; f_089EF5C0(c); c->r[5] = c->r[2]; }
    c->r[31] = *W(c->r[29]);
    c->r[2] = c->r[5];
    c->r[29] += 0x10;
}
