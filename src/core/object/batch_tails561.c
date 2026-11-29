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
void f_08814574(Cpu *c); void f_08821F9C(Cpu *c); void f_08822EAC(Cpu *c); void f_08838830(Cpu *c);
void f_0886163C(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c); void f_08863114(Cpu *c);
void f_0886469C(Cpu *c); void f_0886BB1C(Cpu *c); void f_0886CA2C(Cpu *c); void f_0886DEC8(Cpu *c);
void f_088D31AC(Cpu *c); void f_088D33E0(Cpu *c); void f_088D3EC0(Cpu *c); void f_089D8538(Cpu *c);
void f_089DAE38(Cpu *c); void f_089E0B64(Cpu *c);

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

/* (round, fighter): a turn starts: the turn number comes from the 0x09524AE0 table by the
 * stage index 0x09524A90 into the round block's +892, the turn set-up 0x08838830 runs, the
 * round's halfwords +4..+22 are cleared, the screen fades from black (0x089E0B64) and
 * 0x08821F9C / 0x08814574 follow. */
SFA_FUNC(0883C1FC, turn_start) {
    uint32_t x = frame_x_in(c);
    uint32_t idx = *B(0x09524A90u);
    *H(0x09517A78u + 892) = (uint16_t)S16(0x09524AE0u + idx * 2);
    c->r[6] = 0x09517A78u;
    call_x(c, x, f_08838830, 0x0883C23Cu);
    *H(x + 4) = 0;
    *H(x + 22) = 0;
    *H(x + 20) = 0;
    *H(x + 18) = 0;
    *H(x + 16) = 0;
    *H(x + 10) = 0;
    *H(x + 8) = 0;
    *H(x + 6) = 0;
    ARG(0) = 0xFF000000u; c->r[5] = 0xFF000000u; c->r[6] = 0xFF000000u;
    c->r[31] = 0x0883C26Cu; f_089E0B64(c);
    c->r[31] = 0x0883C274u; f_08821F9C(c);
    c->r[31] = 0x0883C27Cu; f_08814574(c);
    frame_x_out(c);
}

/* (x): a throw grab on the 1P side. After 0x088D3EC0, +75 negative ends it (0x0886469C). With
 * +123 set the hold input +760 / +752 decides: the 0x200 hold with no direction grabs (+235 1,
 * facing +697, 0x08863114, 0x0886CA2C (+194), step 2, +193 1, pull 0x80000 toward the facing,
 * 0x088D31AC, action 0x21); the 0x40 hold toward 4 tries 0x088D33E0 (0x28): taken with +123 1
 * it grabs the same way and steps on (action 1, 0x0886DEC8), else step 6 with action 0x2C; +123
 * clears. Anything else asks 0x0886BB1C to restart (step 0, +567 -1). A 0x20 frame keeping s0
 * / s1. */
SFA_FUNC(089B8B34, throw_grab_1p) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    uint32_t x = ARG(0);
    c->r[16] = x;
    c->r[31] = 0x089B8B4Cu; f_088D3EC0(c);
    if (S8(x + 75) < 0) { call_x(c, x, f_0886469C, 0x089B8B60u); goto out; }
    if (S8(x + 373) == 0 && S8(x + 123) != 0) {
        uint32_t hold = *H(x + 760);
        c->r[5] = 0x200;
        c->r[6] = hold & 0x380;
        ARG(0) = hold & 0x70;
        int grab = 0;
        if (c->r[6] == 0x200) {
            c->r[5] = *H(x + 752) & 0xF;
            grab = c->r[5] == 0;
        }
        if (grab) {
            c->r[17] = 1;
            *B(x + 235) = 1;
            *B(x + 11) = (uint8_t)S8(x + 697);
            call_x(c, x, f_08863114, 0x089B8BB8u);
            c->r[5] = (uint32_t)S8(x + 194);
            call_x(c, x, f_0886CA2C, 0x089B8BC4u);
            *B(x + 7) = 2;
            *B(x + 123) = 0;
            *B(x + 193) = 1;
            *W(x + 96) = 0x80000;
            ARG(0) = *B(x + 11);
            *W(x + 104) = 0;
            if (ARG(0) == 0) *W(x + 96) = 0 - *W(x + 96);
            call_x(c, x, f_088D31AC, 0x089B8BFCu);
            c->r[5] = 0x21;
            call_x(c, x, f_08861674, 0x089B8C08u);
            goto out;
        }
        c->r[5] = 0x40;
        if (ARG(0) == 0x40) {
            c->r[5] = 4;
            ARG(0) = x;
            if ((*H(x + 752) & 0xF) == 4) {
                c->r[5] = 0x28;
                c->r[31] = 0x089B8C44u; f_088D33E0(c);
                ARG(0) = 1;
                if (c->r[2] == 1 && (c->r[5] = (uint32_t)S8(x + 123)) == 1) {
                    c->r[5] = (uint32_t)S8(x + 697);
                    *B(x + 235) = 1;
                    *B(x + 11) = (uint8_t)c->r[5];
                    call_x(c, x, f_08863114, 0x089B8C70u);
                    c->r[5] = (uint32_t)S8(x + 194);
                    call_x(c, x, f_0886CA2C, 0x089B8C7Cu);
                    c->r[5] = (uint32_t)*B(x + 7) + 1;
                    *B(x + 7) = (uint8_t)c->r[5];
                    c->r[5] = 1;
                    call_x(c, x, f_088616EC, 0x089B8C94u);
                    call_x(c, x, f_0886DEC8, 0x089B8C9Cu);
                } else {
                    *B(x + 7) = 6;
                    c->r[5] = 0x2C;
                    call_x(c, x, f_0886163C, 0x089B8CB4u);
                }
                *B(x + 123) = 0;
                goto out;
            }
        }
    }
    call_x(c, x, f_0886BB1C, 0x089B8CD4u);
    ARG(0) = 0xFFFFFFFFu;
    if (c->r[2] != 0) { *B(x + 7) = 0; *B(x + 567) = 0xFF; }
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

/* (x): after 0x089D8538, the +77 event 1..5 (cleared once taken): 1 a push back (+96 -0x30000
 * against the facing), 2 stops (+96 0), 3 a hop (+96 0x80000 by the facing, +100 0x30000,
 * +108 -0x2400), 4 drops a 0x50 effect (+116 from +137, its frame and position set, +118 /
 * +119 copied), 5 steps on (+5, +139 1, +82 0). The compare register (at) keeps the last case
 * tested. */
SFA_FUNC(089D930C, event_moves_77) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_089D8538, 0x089D9320u);
    uint32_t k = (uint32_t)S8(x + 77) - 1;
    ARG(0) = k;
    c->r[5] = k < 5;
    if (c->r[5] == 0) goto out;
    c->r[1] = k == 1 ? 2 : k == 2 ? 3 : 4;
    switch (k) {
    case 0:
        ARG(0) = 0xFFFD0000u;
        c->r[5] = *B(x + 11);
        *W(x + 96) = 0xFFFD0000u;
        if (c->r[5] == 0) { ARG(0) = 0 - *W(x + 96); *W(x + 96) = ARG(0); }
        *B(x + 77) = 0;
        break;
    case 1:
        *W(x + 96) = 0;
        *B(x + 77) = 0;
        break;
    case 2:
        *W(x + 96) = 0x80000;
        *W(x + 104) = 0;
        *W(x + 100) = 0x30000;
        c->r[5] = 0xFFFFDC00u;
        ARG(0) = *B(x + 11);
        *W(x + 108) = 0xFFFFDC00u;
        if (ARG(0) == 0) { ARG(0) = 0 - *W(x + 96); *W(x + 96) = ARG(0); }
        *B(x + 77) = 0;
        break;
    case 3: {
        ARG(0) = 0x50; c->r[5] = 2;
        c->r[31] = 0x089D93CCu; f_08822EAC(c);
        uint32_t e = c->r[2];
        *B(e + 11) = 0;
        *B(e + 116) = (uint8_t)S8(x + 137);
        *H(e + 24) = 7;
        *B(e + 9) = 0;
        *B(e + 13) = 6;
        *B(e + 117) = 0;
        *H(e + 18) = 0xC0;
        *H(e + 22) = 0xC0;
        *H(e + 112) = 0x100;
        *H(e + 114) = 0x80;
        *W(e + 96) = 0;
        *W(e + 100) = 0;
        *W(e + 104) = 0;
        *W(e + 108) = 0;
        *B(e + 118) = *B(x + 118);
        *B(e + 120) = 0;
        *B(e + 119) = *B(x + 119);
        *B(e + 80) = 0;
        *B(e + 136) = 0;
        *B(e + 137) = 0;
        *B(e + 138) = 0;
        *B(e + 73) = 0;
        *B(e + 12) = 0xFF;
        *H(e + 86) = 0x19;
        *W(e + 148) = 0;
        *W(e + 88) = 0;
        ARG(0) = 0xFFFFFFFFu;
        c->r[5] = 0x19;
        *B(x + 77) = 0;
        break;
    }
    case 4:
        ARG(0) = (uint32_t)*B(x + 5) + 1;
        c->r[5] = 1;
        *B(x + 5) = (uint8_t)ARG(0);
        *B(x + 139) = 1;
        *H(x + 82) = 0;
        break;
    }
out:
    frame_x_out(c);
}

/* An effect 0x4D of x's: x's +118 / +119 / facing +11, +12 -1, +116 0x50, +13 0, tied by +88,
 * at (dx, -22) with x's +86 / +148. */
static void spark_setup(uint32_t e, uint32_t x, uint32_t dx) {
    *B(e + 118) = *B(x + 118);
    *B(e + 12) = 0xFF;
    *B(e + 119) = *B(x + 119);
    *B(e + 116) = 0x50;
    *B(e + 13) = 0;
    *B(e + 11) = *B(x + 11);
    *W(e + 88) = x;
    *H(e + 18) = (uint16_t)dx;
    *H(e + 22) = (uint16_t)0xFFEAu;
    *H(e + 86) = *H(x + 86);
    *W(e + 148) = *W(x + 148);
}
/* (x, arg): the +82 timer; at -1 it restarts at 4 and counts +83 down: at -1 step on (+5) and
 * 0x089DAE38, else a pair of sparks (0x4D, at -21 and 21). Then 0x089DAE38 (x, arg). A 0x30
 * frame keeping s0..s4. */
SFA_FUNC(089DACA4, spark_pair_timer) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[17];
    uint32_t x = ARG(0);
    c->r[17] = x;
    uint32_t t82 = x + 0x52;
    int32_t t = S8(t82) - 1;
    *W(sp + 16) = c->r[16];
    c->r[16] = c->r[5];
    *B(t82) = (uint8_t)t;
    c->r[6] = (uint32_t)t << 24;
    c->r[5] = (uint32_t)(int32_t)(int8_t)t;
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[19];
    *W(sp + 32) = c->r[20];
    *W(sp + 36) = c->r[31];
    if ((int8_t)t < 0) {
        int32_t u = S8(t82 + 1) - 1;
        *B(t82) = 4;
        c->r[5] = (uint32_t)u;
        c->r[6] = (uint32_t)u << 24;
        *B(t82 + 1) = (uint8_t)u;
        if ((int8_t)u < 0) {
            ARG(0) = x;
            c->r[5] = (uint32_t)*B(x + 5) + 1;
            *B(x + 5) = (uint8_t)c->r[5];
            c->r[5] = c->r[16];
            c->r[31] = 0x089DAD40u; f_089DAE38(c);
            goto out;
        }
        ARG(0) = 0x4D; c->r[5] = 2;
        c->r[31] = 0x089DAD14u; f_08822EAC(c);
        uint32_t e = c->r[2];
        c->r[6] = e;
        if (e != 0) {
            c->r[20] = 0xFFFFFFFFu;
            c->r[19] = 0x50;
            c->r[18] = 0xFFFFFFEAu;
            spark_setup(e, x, 0xFFFFFFEBu);
            c->r[7] = *W(x + 148);
            ARG(0) = 0x4D; c->r[5] = 2;
            c->r[31] = 0x089DADBCu; f_08822EAC(c);
            uint32_t e2 = c->r[2];
            if (e2 != 0) {
                spark_setup(e2, x, 0x15);
                c->r[6] = 0x15;
                c->r[5] = *W(x + 148);
            }
        }
    }
    ARG(0) = x; c->r[5] = c->r[16];
    c->r[31] = 0x089DAE18u; f_089DAE38(c);
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[20] = *W(sp + 32);
    c->r[31] = *W(sp + 36);
    c->r[29] += 0x30;
}
