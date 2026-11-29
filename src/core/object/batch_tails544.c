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
void f_08816FC4(Cpu *c); void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_088219B0(Cpu *c);
void f_08821AA8(Cpu *c); void f_088354A8(Cpu *c); void f_08835BA0(Cpu *c); void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_0886469C(Cpu *c); void f_0886DC78(Cpu *c);
void f_0887E14C(Cpu *c); void f_0895A644(Cpu *c); void f_0895A684(Cpu *c); void f_0895A6D0(Cpu *c);
void f_089A88DC(Cpu *c); void f_089A8918(Cpu *c); void f_089AFAF8(Cpu *c); void f_089B7590(Cpu *c);
void f_089CADD8(Cpu *c); void f_089D28B4(Cpu *c); void f_089D2920(Cpu *c); void f_089D35CC(Cpu *c);
void f_089D3638(Cpu *c); void f_089D6608(Cpu *c); void f_089D6C68(Cpu *c); void f_089D8C40(Cpu *c);
void f_089E0324(Cpu *c); void f_089E3E70(Cpu *c); void f_089EA10C(Cpu *c); void f_089EB2D0(Cpu *c);
void f_089EC9A0(Cpu *c); void f_089ED40C(Cpu *c); void f_089ED424(Cpu *c); void f_089EE1FC(Cpu *c);
void f_089EED98(Cpu *c); void f_089EF1CC(Cpu *c); void f_089F3FF0(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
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
/* (x): the byte timer +83 down; at 0 the landing (+73) and 0x0886DC78, else 0x08861848. */
static void timer83_land(Cpu *c, uint32_t ra_land, uint32_t ra_run) {
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]) - 1;
    *B(c->r[5]) = (uint8_t)c->r[6];
    int done = (int8_t)c->r[6] == 0;
    if (done) {
        c->r[5] = (uint32_t)S8(ARG(0) + 73);
        if (c->r[5] != 0) {
            *B(ARG(0) + 4) = 1;
            *B(ARG(0) + 5) = 0;
            *B(ARG(0) + 6) = 3;
            *B(ARG(0) + 7) = 1;
            c->r[6] = 3;
        }
        c->r[5] = 1;
    }
    ra20_pick(c, done, f_08861848, ra_run, f_0886DC78, ra_land);
}

/* (o): a file object's open: +4 0x10, 0x08816FC4; with a handle the 0x089E3E70 check (0) and
 * then +5 the handle, +11 -1, +2 3 and +4 0x12 (a nonzero result), or +2 0 and +11 1. */
SFA_FUNC(08818290, file_open_state) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t o = c->r[16];
    ARG(0) = 0x10;
    *W(c->r[29] + 24) = c->r[31];
    *B(o + 4) = 0x10;
    c->r[31] = 0x088182ACu; f_08816FC4(c);
    c->r[5] = c->r[2];
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[5] != 0xFFFFFFFFu) {
        *W(c->r[29] + 16) = c->r[5];
        ARG(0) = 0;
        c->r[31] = 0x088182C8u; f_089E3E70(c);
        c->r[5] = *W(c->r[29] + 16);
        ARG(0) = 0xFFFFFFFFu;
        *B(o + 5) = (uint8_t)c->r[5];
        if (c->r[5] != 0) {
            c->r[5] = 3;
            *B(o + 11) = 0xFF;
            ARG(0) = 0x12;
            *B(o + 2) = 3;
            *B(o + 4) = 0x12;
        } else {
            ARG(0) = 1;
            *B(o + 2) = 0;
            *B(o + 11) = 1;
        }
    }
    c->r[16] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a, b, m): a menu's next page: m's +1 on, +4..+6 cleared, +10 3; unless 0x08835BA0 (0) is
 * set, +1 2 and 0x088354A8 (a, b, m). */
SFA_FUNC(08835244, menu_page_next) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[6];
    uint32_t m = c->r[16];
    c->r[6] = *B(m + 1);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = ARG(0);
    *B(m + 1) = (uint8_t)(c->r[6] + 1);
    *B(m + 6) = 0;
    *B(m + 5) = 0;
    *B(m + 4) = 0;
    *W(c->r[29] + 20) = c->r[17];
    *B(m + 10) = 3;
    c->r[17] = c->r[5];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = 0; c->r[31] = 0x0883528Cu; f_08835BA0(c);
    ARG(0) = 2;
    if (c->r[2] == 0) {
        *B(m + 1) = 2;
        ARG(0) = c->r[18]; c->r[5] = c->r[17]; c->r[6] = m;
        c->r[31] = 0x088352A8u; f_088354A8(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (x): with the step set a hit (+75) marks the target (+92)'s +543 5 and runs 0x0886469C, else
 * 0x08861848; without, a +77 sets the step 1 (0x0887E14C), then 0x08861848. */
SFA_FUNC(08943D3C, hit_mark_or_flag) {
    c->r[5] = *B(ARG(0) + 7);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) {
        if (S8(x + 75) < 0) {
            ARG(0) = *W(x + 92);
            c->r[5] = 5;
            *B(ARG(0) + 543) = 5;
            call_x(c, x, f_0886469C, 0x08943D74u);
        } else call_x(c, x, f_08861848, 0x08943D84u);
    } else {
        if (S8(x + 77) != 0) {
            *B(x + 7) = 1;
            *B(x + 77) = 0;
            call_x(c, x, f_0887E14C, 0x08943DA8u);
        }
        call_x(c, x, f_08861848, 0x08943DB0u);
    }
    frame_x_out(c);
}

/* (x): 0x0895A6D0, 0x0895A644; near the mark +108 (x +18 - +108 - 0x30, as 16 bits, under 289)
 * the step on and the fall -0xA000. */
SFA_FUNC(08957DF0, near_mark_fall) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0895A6D0, 0x08957E04u);
    call_x(c, x, f_0895A644, 0x08957E0Cu);
    int32_t d = (int16_t)(S16(x + 18) - *H(x + 108));
    uint32_t u = (uint32_t)(int32_t)(int16_t)(d - 0x30) & 0xFFFF;
    if ((int32_t)u < 289) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = 0xFFFF0000u;
        *W(x + 104) = 0xFFFF6000u;
    }
    frame_x_out(c);
}

/* (x): 0x0895A684; on reaching the floor the part +5 on with +22 kept and the +83 timer 0x10;
 * without a +77 then 0x088219B0; then 0x08821424. */
SFA_FUNC(0895AAE4, land_part_on) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0895A684, 0x0895AAF8u);
    uint32_t y = (uint32_t)S16(x + 132);
    if (!((int32_t)(y & 0xFFFF) < (int32_t)*H(x + 22))) {
        uint32_t p = *B(x + 5);
        *H(x + 22) = (uint16_t)y;
        *B(x + 5) = (uint8_t)(p + 1);
        c->r[5] = 0x10;
        *B(x + 0x53) = 0x10;
    }
    if (S8(x + 77) == 0) call_x(c, x, f_088219B0, 0x0895AB48u);
    call_x(c, x, f_08821424, 0x0895AB50u);
    frame_x_out(c);
}

/* (x): step 0 0x089A88DC; step 1 with the 0x092E1228 flags +36 and +28 clear steps on with action
 * 0x28, else 0x08861848; later steps 0x089A8918. */
SFA_FUNC(089A898C, step01_flags_action28) {
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = 1;
    if (c->r[5] == 0) { ra20_pick(c, 0, f_089A88DC, 0x089A89A8u, f_089A88DC, 0x089A89A8u); return; }
    c->r[6] = 0x092E0000u;
    if (c->r[5] != 1) { ra20_pick(c, 0, f_089A8918, 0x089A8A0Cu, f_089A8918, 0x089A8A0Cu); return; }
    c->r[6] = 0x092E1228u;
    c->r[7] = (uint32_t)S8(c->r[6] + 36);
    if (c->r[7] == 0) {
        c->r[6] = (uint32_t)S8(c->r[6] + 28);
        c->r[5] += 1;
        if (c->r[6] == 0) {
            *B(ARG(0) + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x28;
            ra20_pick(c, 0, f_0886163C, 0x089A89F8u, f_0886163C, 0x089A89F8u);
            return;
        }
    }
    ra20_pick(c, 0, f_08861848, 0x089A89E0u, f_08861848, 0x089A89E0u);
}

/* (x, owner): a child's start: +4 1, +86 the owner's side +337, the owner's +164, +24, side +338
 * (into +3), +12, +13, +14 copied, +78 cleared and +82 0x22, then 0x089AFAF8. */
SFA_FUNC(089AFA8C, child_start_side) {
    uint32_t x = ARG(0), o = c->r[5];
    c->r[29] -= 0x20;
    *B(x + 4) = 1;
    *H(x + 86) = (uint16_t)S8(o + 337);
    *W(x + 164) = *W(o + 164);
    *H(x + 24) = *H(o + 24);
    *B(x + 3) = (uint8_t)S8(o + 338);
    *B(x + 12) = (uint8_t)S8(o + 12);
    *B(x + 13) = *B(o + 13);
    c->r[6] = *B(o + 14);
    *B(x + 78) = 0;
    c->r[7] = 0x22;
    *B(x + 14) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *H(x + 82) = 0x22;
    c->r[31] = 0x089AFAECu; f_089AFAF8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089B1D3C, timer83_land_f) { timer83_land(c, 0x089B1D90u, 0x089B1DA4u); }

/* (x): a hit (+75) steps on with +828 1, the x / y speeds 0 and action 0x30; else a +77 is
 * cleared through 0x0887E14C and 0x089B7590, then 0x08861848. */
SFA_FUNC(089B6EA8, hit_action_30) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = 1;
        *W(x + 828) = 1;
        *W(x + 96) = 0;
        *W(x + 104) = 0;
        c->r[5] = 0x30;
        call_x(c, x, f_088616EC, 0x089B6EE8u);
    } else {
        if (S8(x + 77) != 0) {
            *B(x + 77) = 0;
            call_x(c, x, f_0887E14C, 0x089B6F08u);
            call_x(c, x, f_089B7590, 0x089B6F10u);
        }
        call_x(c, x, f_08861848, 0x089B6F18u);
    }
    frame_x_out(c);
}

/* (x): a hit (+75) steps on with +82 3, +824 1 and action 0x37; else the +77 clear and
 * 0x08861848. */
SFA_FUNC(089BCB8C, hit_action_37) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        *H(x + 82) = 3;
        *W(x + 824) = 1;
        c->r[5] = 0x37;
        call_x(c, x, f_088616EC, 0x089BCBCCu);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x089BCBECu); }
        call_x(c, x, f_08861848, 0x089BCBF4u);
    }
    frame_x_out(c);
}

/* (x, n): unless n's low byte is set, the eight 0x089CADD8 (x, 0..0x1C step 4). */
SFA_FUNC(089CACC8, eight_slots_dd8) {
    c->r[5] &= 0xFF;
    uint32_t x = frame_x_in(c);
    if (c->r[5] == 0) {
        for (uint32_t k = 0; k < 8; k++) {
            ARG(0) = x; c->r[5] = 4 * k;
            c->r[31] = 0x089CACECu + 12 * k; f_089CADD8(c);
        }
    }
    frame_x_out(c);
}

/* (x): 0x08821AA8, 0x089D2920, the facing +11 from +76's low bit (flipped); a +77 counts the +82
 * down (cleared), at 0 the part +5 on and 0x089D8C40 (0x1D). */
SFA_FUNC(089D10E4, flag77_count82_part) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08821AA8, 0x089D10F8u);
    call_x(c, x, f_089D2920, 0x089D1100u);
    c->r[5] = (uint32_t)S8(x + 77);
    *B(x + 11) = (uint8_t)((S8(x + 76) & 1) ^ 1);
    if (c->r[5] != 0) {
        int32_t t = S16(x + 82) - 1;
        *B(x + 77) = 0;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t == 0) {
            *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
            c->r[5] = 0x1D;
            call_x(c, x, f_089D8C40, 0x089D1150u);
        }
    }
    frame_x_out(c);
}

/* (x): the +127 wait; at 0 0x08821AA8 and 0x089D28B4, and without a +77 the part +5 on with the
 * speeds 0x30000 / -0x8000 / 0x90000 / -0x6000. */
SFA_FUNC(089D26F8, wait127_launch) {
    uint32_t x = frame_x_in(c);
    int32_t w = S8(x + 127);
    if (w != 0) *B(x + 127) = (uint8_t)(w - 1);
    else {
        call_x(c, x, f_08821AA8, 0x089D2724u);
        call_x(c, x, f_089D28B4, 0x089D272Cu);
        if (S8(x + 77) == 0) {
            *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
            *W(x + 96) = 0x30000;
            *W(x + 104) = 0xFFFF8000u;
            *W(x + 100) = 0x90000;
            *W(x + 108) = 0xFFFFA000u;
        }
    }
    frame_x_out(c);
}

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it 0x089D3638 (part set) or
 * 0x089D35CC (x, p), then 0x088215C4. */
SFA_FUNC(089D354C, limit119_parts) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = 2; frame_x_out(c); return; }
    c->r[5] = p;
    if (*B(x + 5) != 0) call_x(c, x, f_089D3638, 0x089D35A4u);
    else call_x(c, x, f_089D35CC, 0x089D3594u);
    call_x(c, x, f_088215C4, 0x089D35ACu);
    frame_x_out(c);
}

/* (x, p): p's +2 at x's +119 limit or more ends it (+4 2); under it with the part +5 set
 * 0x089D6608, else the 0x089E0324 sound (0x10), +82 cleared and the part on. */
SFA_FUNC(089D6588, limit119_sound) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 119);
    frame_x_in(c);
    ARG(0) = p;
    if (!under) { *B(x + 4) = 2; frame_x_out(c); return; }
    c->r[5] = p;
    if (*B(x + 5) != 0) call_x(c, x, f_089D6608, 0x089D65E8u);
    else {
        ARG(0) = 0x10; c->r[31] = 0x089D65CCu; f_089E0324(c);
        uint32_t s = *B(x + 5);
        *H(x + 82) = 0;
        *B(x + 5) = (uint8_t)(s + 1);
    }
    frame_x_out(c);
}

/* (x, p): p's +2 under x's +120 runs 0x089D6C68 (x, p); else the part on, the 0x089E0324 sound
 * (0x10), +1 1 and 0x088215C4. */
SFA_FUNC(089D6BF0, limit120_sound) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 120);
    frame_x_in(c);
    ARG(0) = p;
    if (under) { c->r[5] = p; call_x(c, x, f_089D6C68, 0x089D6C58u); frame_x_out(c); return; }
    c->r[5] = *B(x + 5) + 1;
    ARG(0) = 0x10;
    *B(x + 5) = (uint8_t)c->r[5];
    c->r[31] = 0x089D6C34u; f_089E0324(c);
    *B(x + 1) = 1;
    call_x(c, x, f_088215C4, 0x089D6C44u);
    frame_x_out(c);
}

/* (mode): 0x089EA10C (the list context, mode). */
SFA_FUNC(089E8478, list_cmd_37_call) {
    c->r[3] = 0x08E70000u;
    c->r[5] = ARG(0);
    ARG(0) = *W(0x08E69348u);
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x089E8494u; f_089EA10C(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (ch, a, b): a channel take: ch under 8, a and b up to 0x1000 (0x80440005 / 0x8044000A); a
 * channel already open (+0) or stopped (+24's 0x400) is taken through 0x089EB2D0, else
 * 0x80440006. */
SFA_FUNC(089EB264, channel_take_checked) {
    c->r[2] = 0x80440000u;
    c->r[8] = ARG(0) < 8;
    c->r[3] = c->r[5] < 0x1001;
    c->r[7] = 0x80440005u;
    if (c->r[8] == 0) { c->r[2] = c->r[7]; return; }
    c->r[9] = 0x80440000u;
    c->r[8] = c->r[6] < 0x1001;
    c->r[7] = 0x8044000Au;
    if (c->r[3] == 0) { c->r[2] = c->r[7]; return; }
    c->r[3] = 0x80440000u;
    c->r[2] = 0x08E72AE4u;
    if (c->r[8] == 0) { c->r[2] = c->r[7]; return; }
    c->r[8] = 0x4C;
    int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[12] = 0x80440000u;
    c->r[8] = c->r[2];
    c->r[11] = c->lo;
    c->r[3] = c->r[11] + c->r[2];
    c->r[10] = *W(c->r[3]);
    c->r[7] = 0x80440006u;
    if (c->r[10] != 0) { f_089EB2D0(c); return; }
    c->r[14] = *W(c->r[3] + 24);
    c->r[13] = c->r[14] & 0x400;
    if (c->r[13] == 0) { c->r[2] = c->r[7]; return; }
    f_089EB2D0(c);
}

/* (s0 data, s1 data): the voice start: 0x089EC9A0 (s1), on into the table reset 0x089ED424
 * when it succeeds, else the end 0x089ED40C with its error. A 0x10 frame keeping s0, s1. */
SFA_FUNC(089ED3E4, voice_start) {
    c->r[29] -= 0x10;
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[5];
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 8) = c->r[31];
    c->r[16] = c->r[5];
    c->r[31] = 0x089ED404u; f_089EC9A0(c);
    c->r[3] = c->r[2];
    if (c->r[2] == 0) { f_089ED424(c); return; }
    f_089ED40C(c);
}

/* A checked sequence call: 0x089EF1CC, its end 0x089EE1FC; 0x80450001 before the voice library
 * starts. */
SFA_FUNC(089EE1D4, checked_seq_track_word) {
    c->r[3] = 0x08AE0000u;
    uint32_t st = *W(0x08AD80D0u);
    c->r[29] -= 0x10;
    c->r[2] = 0x80450000u;
    *W(c->r[29]) = c->r[31];
    c->r[7] = 0x80450001u;
    if (st == 0xFFFFFFFFu) {
        c->r[31] = *W(c->r[29]);
        c->r[2] = c->r[7];
        c->r[29] += 0x10;
        return;
    }
    c->r[31] = 0x089EE1FCu; f_089EF1CC(c);
    f_089EE1FC(c);
}

/* The pitch to note with the note t2 from a3's low half (0x089EED98). */
SFA_FUNC(089EEE3C, pitch_note_from_a3) {
    c->r[10] = c->r[7] & 0xFFFF;
    f_089EED98(c);
}

/* (reent, buf, fmt, ...): sprintf: a string FILE (+20 / +36 the buffer, flags 0x208, size
 * 0x7FFFFFFF) at sp + 20 for 0x089F3FF0 (reent, the FILE, fmt, the varargs at sp + 124), then
 * the end 0 written. A 0x90 frame. */
SFA_FUNC(089F313C, sprintf_r) {
    c->r[29] -= 0x90;
    uint32_t sp = c->r[29];
    *W(sp + 124) = c->r[7];
    *W(sp + 128) = c->r[8];
    *W(sp + 132) = c->r[9];
    *W(sp + 136) = c->r[10];
    *W(sp + 140) = c->r[11];
    *W(sp + 20) = c->r[5];
    *W(sp + 36) = c->r[5];
    c->r[7] = 0x208;
    c->r[5] = 0x7FFFFFFFu;
    *H(sp + 32) = 0x208;
    *W(sp + 28) = 0x7FFFFFFFu;
    c->r[7] = 0x70;
    *W(sp + 104) = ARG(0);
    *W(sp + 40) = 0x7FFFFFFFu;
    ARG(0) = sp + 0x70;
    c->r[5] = c->r[6];
    c->r[6] = ARG(0) + 0xC;
    *W(sp + 108) = c->r[31];
    ARG(0) = sp + 0x14;
    c->r[31] = 0x089F3198u; f_089F3FF0(c);
    ARG(0) = *W(c->r[29] + 20);
    *B(ARG(0)) = 0;
    c->r[31] = *W(c->r[29] + 108);
    c->r[29] += 0x90;
}
