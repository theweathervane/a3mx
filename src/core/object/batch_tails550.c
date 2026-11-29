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
void f_08817834(Cpu *c); void f_08818094(Cpu *c); void f_08821330(Cpu *c); void f_08821368(Cpu *c);
void f_088219B0(Cpu *c); void f_0882E208(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_0886AE04(Cpu *c); void f_0886DDCC(Cpu *c); void f_08874894(Cpu *c); void f_0887DD30(Cpu *c);
void f_08882E68(Cpu *c); void f_08883A20(Cpu *c); void f_08883A80(Cpu *c); void f_08908384(Cpu *c);
void f_089083CC(Cpu *c); void f_089083F0(Cpu *c); void f_08912370(Cpu *c); void f_0892D034(Cpu *c);
void f_0893202C(Cpu *c); void f_08942098(Cpu *c); void f_089420BC(Cpu *c); void f_089425C8(Cpu *c);
void f_08942614(Cpu *c); void f_0894266C(Cpu *c); void f_089426C0(Cpu *c); void f_089D8538(Cpu *c);
void f_089D8C40(Cpu *c); void f_089EA2A4(Cpu *c);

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

/* (o): a file object's next state by its +11: 2 or 3 set the 0x08E75910 +10 mode 2 and run
 * 0x08817834 (1, 0); else 0x08818094's result moves +1: -1 to 5, 0 one on, 1 to 2. */
SFA_FUNC(0883E120, file_state_next) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t o = c->r[16];
    ARG(0) = (uint32_t)S8(o + 11);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 2;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 3;
    if (ARG(0) == 2 || (c->r[5] = 0x08E70000u, ARG(0) == 3)) {
        uint32_t ra = ARG(0) == 2 ? 0x0883E160u : 0x0883E188u;
        c->r[5] = 0x08E75910u;
        ARG(0) = 2;
        *H(c->r[5] + 10) = 2;
        ARG(0) = 1; c->r[5] = 0;
        c->r[31] = ra; f_08817834(c);
    } else {
        c->r[31] = 0x0883E198u; f_08818094(c);
        ARG(0) = c->r[2];
        c->r[5] = 0xFFFFFFFFu;
        if (ARG(0) == 0xFFFFFFFFu) { ARG(0) = 5; *B(o + 1) = 5; }
        else {
            c->r[5] = 1;
            if (ARG(0) == 0) { ARG(0) = (uint32_t)S8(o + 1) + 1; *B(o + 1) = (uint8_t)ARG(0); }
            else if (ARG(0) == 1) *B(o + 1) = 2;
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (e): an effect's launch by its part +5: 0 unless the 0x092E1228 +151 flag is set (then the
 * flag -1, the part 1 and 0x08883A20 (5)) 0x08883A80; 1 waits for +74 to reach 112, then the
 * part 2 with the speeds -0x40000 / 0 / 0x78000 / -0x6000 and 0x08883A20 (6); later 0x08882E68. */
SFA_FUNC(08882D94, effect_launch_wait) {
    c->r[29] -= 0x20;
    uint32_t e = ARG(0);
    c->r[5] = *B(e + 5);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    if (c->r[5] == 0) {
        c->r[6] = 0x092E1228u;
        c->r[7] = (uint32_t)S8(c->r[6] + 151);
        c->r[5] = 1;
        if (c->r[7] == 0) { c->r[31] = 0x08882DC4u; f_08883A80(c); }
        else {
            *B(e + 5) = 1;
            c->r[5] = 0xFFFFFFFFu;
            *B(c->r[6] + 151) = 0xFF;
            c->r[5] = 5;
            c->r[31] = 0x08882DE4u; f_08883A20(c);
        }
    } else if (c->r[5] == 1) {
        c->r[6] = S8(e + 74) < 112;
        c->r[5] = 2;
        if (c->r[6] != 0) { c->r[31] = 0x08882E10u; f_08883A80(c); }
        else {
            *B(e + 5) = 2;
            *W(e + 96) = 0xFFFC0000u;
            *W(e + 104) = 0;
            *W(e + 100) = 0x78000;
            c->r[6] = 0xFFFFA000u;
            *W(e + 108) = 0xFFFFA000u;
            c->r[5] = 6;
            c->r[31] = 0x08882E48u; f_08883A20(c);
        }
    } else { c->r[31] = 0x08882E5Cu; f_08882E68(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): 0x0886AE04 (x, 0x62, or 0x60 with +193): none steps on with action 0x21; else on the 2P
 * side +373 the facing +11 cleared and 0x089083CC / 0x089083F0 by x's distance from the
 * 0x08821330 target (+0xC0); else 0x08908384. */
SFA_FUNC(089082B4, ae04_side_pick) {
    uint32_t x = frame_x_in(c);
    c->r[5] = (uint32_t)S8(x + 193);
    c->r[5] = c->r[5] == 0 ? 0x62 : 0x60;
    call_x(c, x, f_0886AE04, 0x089082E0u);
    if (c->r[2] == 0) {
        c->r[5] = *B(x + 7) + 1;
        *B(x + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x21;
        call_x(c, x, f_088616EC, 0x08908310u);
    } else if (S8(x + 373) != 0) {
        call_x(c, x, f_08821330, 0x08908328u);
        *B(x + 11) = 0;
        int32_t tx = (int16_t)(S16(c->r[2] + 18) + 0xC0);
        c->r[5] = (uint32_t)S16(x + 18);
        if (tx < (int32_t)c->r[5]) call_x(c, x, f_089083CC, 0x08908354u);
        else call_x(c, x, f_089083F0, 0x08908364u);
    } else call_x(c, x, f_08908384, 0x08908374u);
    frame_x_out(c);
}

/* (x): 0x08861848; a +77 steps on with +82 0, both fighters' +656 0xC, 0x0882E208 and
 * 0x08912370; else 0x0886DDCC. */
SFA_FUNC(089122D0, flag77_656) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(x + 92);
    c->r[31] = 0x089122ECu; f_08861848(c);
    if (S8(x + 77) != 0) {
        c->r[5] = 0xC;
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        *H(x + 82) = 0;
        *B(x + 656) = 0xC;
        *B(c->r[17] + 656) = 0xC;
        call_x(c, x, f_0882E208, 0x08912328u);
        call_x(c, x, f_08912370, 0x08912330u);
    } else call_x(c, x, f_0886DDCC, 0x08912300u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): 0x08861848, then 0x08912370. */
SFA_FUNC(08912344, run_then_substep) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08861848, 0x08912358u);
    call_x(c, x, f_08912370, 0x08912360u);
    frame_x_out(c);
}

/* (x): +197 on, then 0x0892D034. */
SFA_FUNC(0892D010, count197_then_chain_e) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 197) + 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 197) = (uint8_t)c->r[5];
    c->r[31] = 0x0892D028u; f_0892D034(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): 0x08861848; a +123 hop (step 8, +821 0, the rise 0x58000, x speed +0x20000) or, when the
 * frame's +1 is set and 0x08874894 holds, the 0x0887DD30 (0x6D) hop (step 8, +821 -1, rise
 * 0x48000, x speed +0x20000); then 0x0893202C. */
SFA_FUNC(08931DF0, hop_step_8) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08861848, 0x08931E04u);
    if (S8(x + 123) != 0) {
        ARG(0) = 8;
        *B(x + 7) = 8;
        *B(x + 0x334 + 1) = 0;
        *W(x + 100) = 0x58000;
        *W(x + 96) = *W(x + 96) + 0x20000;
        call_x(c, x, f_0893202C, 0x08931EA8u);
    } else {
        if (*B(*W(x + 296) + 1) != 0) {
            call_x(c, x, f_08874894, 0x08931E28u);
            if (c->r[2] != 0) {
                c->r[5] = 0x6D;
                call_x(c, x, f_0887DD30, 0x08931E38u);
                *B(x + 7) = 8;
                *B(x + 0x334 + 1) = 0xFF;
                *W(x + 100) = 0x48000;
                c->r[5] = 0x20000;
                *W(x + 96) = *W(x + 96) + 0x20000;
            }
        }
        call_x(c, x, f_0893202C, 0x08931E70u);
    }
    frame_x_out(c);
}

/* (x): by +6, 0x089420BC (set) or 0x08942098. */
SFA_FUNC(0894205C, pick_6_42098) {
    c->r[5] = *B(ARG(0) + 6);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x0894208Cu; f_089420BC(c); }
    else { c->r[31] = 0x08942078u; f_08942098(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): a hit (+75) steps 1, 0, 0, 0 with a 0x08821368 wait (& 0x3C) at +82; else 0x089426C0
 * steps 1, 3, 0, 0; 0x08942614 or 0x0894266C run 0x088219B0; 0x089425C8 steps 1, 1, 0, 0 with the
 * wait; else 0x088219B0. */
SFA_FUNC(089423A0, hit_or_move_checks) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 1;
        *B(x + 4) = 1;
        *B(x + 5) = 0;
        *B(x + 6) = 0;
        *B(x + 7) = 0;
        c->r[31] = 0x08942464u; f_08821368(c);
        ARG(0) = c->r[2] & 0x3C;
        *H(x + 82) = (uint16_t)ARG(0);
        frame_x_out(c);
        return;
    }
    call_x(c, x, f_089426C0, 0x089423C0u);
    ARG(0) = 1;
    if (c->r[2] != 0) {
        c->r[5] = 3;
        *B(x + 4) = 1;
        *B(x + 5) = 3;
        *B(x + 6) = 0;
        *B(x + 7) = 0;
        frame_x_out(c);
        return;
    }
    call_x(c, x, f_08942614, 0x089423E8u);
    if (c->r[2] == 0) {
        call_x(c, x, f_0894266C, 0x089423F8u);
        if (c->r[2] == 0) {
            call_x(c, x, f_089425C8, 0x08942408u);
            ARG(0) = 1;
            if (c->r[2] != 0) {
                *B(x + 4) = 1;
                *B(x + 5) = 1;
                *B(x + 6) = 0;
                *B(x + 7) = 0;
                c->r[31] = 0x08942434u; f_08821368(c);
                ARG(0) = c->r[2] & 0x3C;
                *H(x + 82) = (uint16_t)ARG(0);
                frame_x_out(c);
                return;
            }
        }
    }
    call_x(c, x, f_088219B0, 0x08942418u);
    frame_x_out(c);
}

/* (x): the held pair's step 0x089D8538; on reaching the floor +132 x stops there (speeds
 * cleared) and runs 0x089D8C40 (x, +116). */
SFA_FUNC(089D884C, held_pair_land) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_089D8538, 0x089D8860u);
    int32_t floor = S16(x + 132);
    if (S16(x + 22) < floor) {
        *H(x + 22) = (uint16_t)floor;
        *W(x + 108) = 0;
        *W(x + 100) = 0;
        c->r[5] = *B(x + 116);
        *W(x + 104) = 0;
        *W(x + 96) = 0;
        call_x(c, x, f_089D8C40, 0x089D8894u);
    }
    frame_x_out(c);
}

/* (n, kind, type, pos): the light 0x089EA2A4 (the list context, n, kind, type, pos). */
SFA_FUNC(089E860C, list_light_call) {
    c->r[8] = 0x08E70000u;
    c->r[3] = ARG(0);
    ARG(0) = *W(0x08E69348u);
    c->r[2] = c->r[5];
    c->r[10] = c->r[6];
    c->r[29] -= 0x10;
    c->r[8] = c->r[7];
    c->r[5] = c->r[3];
    c->r[6] = c->r[2];
    *W(c->r[29]) = c->r[31];
    c->r[7] = c->r[10];
    c->r[31] = 0x089E863Cu; f_089EA2A4(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (ctx, mode, v): the 0x0E command for mode 1 (0x0E01 v, 0x0C), 2 (0x0E02 v, 0x0C) or 3 (0x0E03 v,
 * 0x0C, 0x0F, 0x0C) at the context's position. */
SFA_FUNC(089E9B40, list_cmd_0e) {
    uint32_t ctx = ARG(0), m = c->r[5], v = c->r[6] & 0xFFFF;
    c->r[8] = ctx;
    c->r[6] = v;
    c->r[2] = 0x0E020000u;
    ARG(0) = 2;
    c->r[7] = (int32_t)m < 3;
    c->r[3] = v | 0x0E020000u;
    if (m == 2) {
        uint32_t p = *W(ctx + 8);
        *W(ctx + 8) = p + 8;
        *W(p) = c->r[3];
        *W(p + 4) = 0x0C000000u;
    } else if ((int32_t)m >= 3) {
        ARG(0) = 3;
        c->r[7] = 0x0C000000u;
        if (m == 3) {
            uint32_t p = *W(ctx + 8);
            *W(p) = v | 0x0E030000u;
            *W(ctx + 8) = p + 16;
            *W(p + 8) = 0x0F000000u;
            *W(p + 12) = 0x0C000000u;
            *W(p + 4) = 0x0C000000u;
        }
    } else {
        c->r[3] = 1;
        if (m == 1) {
            uint32_t p = *W(ctx + 8);
            *W(p) = v | 0x0E010000u;
            *W(ctx + 8) = p + 8;
            *W(p + 4) = 0x0C000000u;
        }
    }
}
