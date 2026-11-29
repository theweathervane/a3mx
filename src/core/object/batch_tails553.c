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
void f_0880AEA8(Cpu *c); void f_08821330(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_0886469C(Cpu *c); void f_0886A6D4(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887E14C(Cpu *c);
void f_088C3B94(Cpu *c); void f_088D3B88(Cpu *c); void f_0892DBC4(Cpu *c); void f_0892E358(Cpu *c);
void f_0892E3A8(Cpu *c); void f_08937C84(Cpu *c); void f_08937D14(Cpu *c); void f_08937DA4(Cpu *c);
void f_08937DF0(Cpu *c); void f_089499CC(Cpu *c); void f_08974CA0(Cpu *c); void f_08974D18(Cpu *c);
void f_08977C34(Cpu *c); void f_089788D8(Cpu *c); void f_0897ED90(Cpu *c); void f_0897EDA0(Cpu *c);
void f_0897EDDC(Cpu *c); void f_0897EDEC(Cpu *c); void f_0897EE54(Cpu *c); void f_0897EE64(Cpu *c);
void f_0897EF20(Cpu *c); void f_0897F0F0(Cpu *c); void f_0897F148(Cpu *c); void f_089BD928(Cpu *c);
void f_089CB0D0(Cpu *c);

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
/* A move's check chain: the first check (x) that holds runs its action (x); none, `dflt`. */
struct chk { void (*check)(Cpu *); uint32_t ra_check; void (*act)(Cpu *); uint32_t ra_act; };
static int check_chain(Cpu *c, uint32_t x, const struct chk *t, int n) {
    for (int i = 0; i < n; i++) {
        call_x(c, x, t[i].check, t[i].ra_check);
        if (c->r[2] != 0) { call_x(c, x, t[i].act, t[i].ra_act); return 1; }
    }
    return 0;
}


/* (x): a title object's start: +4 on, +38 / +11 / +15 / +14 / +9 cleared, +12 -1, +24 7, x +18
 * 0xC8 and +13 5 (0x10 and 1 for a kind +3 of 9 or more), y +22 from the 0x08A3C458 table by +3
 * (0x088C3B94 with it), +86 0x12, +148 3, +164 0, then 0x0880AEA8 (0, the 0x092D9E00 +72 word,
 * 0, 0, 0x10). A 0x30 frame. */
SFA_FUNC(088C3A74, title_object_start_b) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    uint32_t p = *B(x + 4);
    *H(x + 38) = 0;
    *B(x + 4) = (uint8_t)(p + 1);
    *B(x + 11) = 0;
    *B(x + 15) = 0;
    *B(x + 14) = 0;
    *B(x + 9) = 0;
    *B(x + 12) = 0xFF;
    *H(x + 24) = 7;
    *H(x + 18) = 0xC8;
    uint32_t k = *B(x + 3);
    *B(x + 13) = 5;
    *W(c->r[29] + 36) = c->r[31];
    if (!((int32_t)k < 9)) {
        c->r[6] = 1;
        *H(x + 18) = 0x10;
        *B(x + 13) = 1;
    }
    c->r[5] = (uint32_t)S16(0x08A3C462u + 2 * k - 10);
    *H(x + 22) = (uint16_t)c->r[5];
    ARG(0) = x; c->r[31] = 0x088C3B04u; f_088C3B94(c);
    *H(x + 86) = 0x12;
    *W(x + 148) = 3;
    *W(x + 164) = 0;
    ARG(0) = 0;
    c->r[5] = *W(0x092D9E00u + 72);
    c->r[6] = 0; c->r[7] = 0; c->r[8] = 0x10;
    c->r[31] = 0x088C3B38u; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (x): the +622 count down: past 0 0x0892E3A8 (+192 set) or 0x0892E358; else the special-move
 * pick (+820's byte into +194, the 0x334 record's +1 / +2 into +192 / +193) when no +77 is
 * pending or 0x0892DBC4 holds the same pick; a different one clears +197; then 0x08861848. */
SFA_FUNC(0892DADC, special_pick_622) {
    uint32_t x = frame_x_in(c);
    int32_t t = S8(x + 622) - 1;
    *B(x + 622) = (uint8_t)t;
    if ((int8_t)t < 0) {
        if (S8(x + 192) != 0) call_x(c, x, f_0892E3A8, 0x0892DB1Cu);
        else call_x(c, x, f_0892E358, 0x0892DB2Cu);
        frame_x_out(c);
        return;
    }
    uint32_t rec = x + 0x334;
    int take = 1;
    if (S8(x + 77) != 0) {
        call_x(c, x, f_0892DBC4, 0x0892DB44u);
        if (c->r[2] != 0) {
            uint32_t pick = *W(x + 820) & 0xFF;
            take = pick == (uint32_t)S8(x + 194) && *B(rec + 1) == (uint32_t)S8(x + 192)
                   && *B(rec + 2) == (uint32_t)S8(x + 193);
            if (!take) {
                *B(x + 197) = 0;
                call_x(c, x, f_08861848, 0x0892DBB4u);
                frame_x_out(c);
                return;
            }
        }
    }
    *B(x + 194) = (uint8_t)*W(x + 820);
    *B(x + 192) = *B(rec + 1);
    c->r[5] = *B(rec + 2);
    *B(x + 193) = (uint8_t)c->r[5];
    call_x(c, x, f_08861848, 0x0892DB70u);
    frame_x_out(c);
}

/* (x): the +83 timer: past 0 0x08937C84 (1); else a +76 hit with the +928 flag steps on (+83
 * 0x28, 0x08937DA4, action 0x15, 0x08937DF0); the +82 countdown runs 0x08937D14 while it lasts;
 * then 0x08861848 and 0x08937DF0; finally 0x0886E3CC (8, 4). */
SFA_FUNC(08937B20, timer83_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = x + 0x52;
    uint32_t t83 = c->r[17] + 1;
    int32_t t = S8(t83) - 1;
    *B(t83) = (uint8_t)t;
    *W(c->r[29] + 24) = c->r[31];
    if ((int8_t)t < 0) {
        ARG(0) = x; c->r[5] = 1;
        c->r[31] = 0x08937BECu; f_08937C84(c);
    } else {
        if ((S8(x + 76) & 1) && S8(x + 0x3A0 + 32) != 0) {
            *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
            *B(t83) = 0x28;
            call_x(c, x, f_08937DA4, 0x08937B90u);
            c->r[5] = 0x15;
            call_x(c, x, f_088616EC, 0x08937B9Cu);
            call_x(c, x, f_08937DF0, 0x08937BA4u);
        }
        int32_t u = S8(c->r[17]) - 1;
        *B(c->r[17]) = (uint8_t)u;
        if ((int8_t)u >= 0) call_x(c, x, f_08937D14, 0x08937BC8u);
        call_x(c, x, f_08861848, 0x08937BD0u);
        call_x(c, x, f_08937DF0, 0x08937BD8u);
    }
    ARG(0) = x; c->r[5] = 8; c->r[6] = 4;
    c->r[31] = 0x08937BFCu; f_0886E3CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): without +386 0x089499CC; else a thrown start (steps 1, 0, 7, 0, +236 0xA, facing +697,
 * +235 1, +696 0, +194 2, +127 0, +777 1), 0x0887E14C, then by the thrower's kind +338 (0x11: its
 * +127 0x10, +573 0x14, action 7; else 0x13, 0x17, action 9). */
SFA_FUNC(08949A88, thrown_start_by_kind_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    if (c->r[5] == 0) call_x(c, x, f_089499CC, 0x08949AB0u);
    else {
        *B(x + 4) = 1;
        *B(x + 5) = 0;
        *B(x + 6) = 7;
        *B(x + 7) = 0;
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 236) = 0xA;
        *B(x + 11) = (uint8_t)c->r[5];
        *B(x + 235) = 1;
        c->r[5] = 2;
        *B(x + 696) = 0;
        *B(x + 194) = 2;
        *B(x + 127) = 0;
        *B(x + 777) = 1;
        call_x(c, x, f_0887E14C, 0x08949B04u);
        c->r[5] = 0x11;
        if (S8(x + 338) == 0x11) {
            *B(c->r[17] + 127) = 0x10;
            *B(x + 573) = 0x14;
            c->r[17] = 7;
        } else {
            *B(c->r[17] + 127) = 0x13;
            *B(x + 573) = 0x17;
            c->r[17] = 9;
        }
        c->r[5] = c->r[17];
        call_x(c, x, f_088616EC, 0x08949B48u);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): step 0 starts a braking slide (step 1, speeds 0x60000 / -0x2000, +123 / +88 cleared, +260
 * from the 0x08A900CC table by +194, action 0x23); later 0x08861848, a +123 cleared through
 * 0x089788D8, a hit (+75) runs 0x08977C34, else x slides toward its facing until the speed runs
 * out. */
SFA_FUNC(089749D0, slide_brake_23) {
    uint32_t x = frame_x_in(c);
    if (*B(x + 7) == 0) {
        *B(x + 7) = 1;
        *W(x + 96) = 0x60000;
        *W(x + 104) = 0xFFFFE000u;
        int32_t k = S8(x + 194);
        *B(x + 123) = 0;
        *W(x + 88) = 0;
        c->r[5] = (uint32_t)S8(0x08A900CCu + k);
        *B(x + 260) = (uint8_t)c->r[5];
        c->r[5] = 0x23;
        call_x(c, x, f_088616EC, 0x08974A2Cu);
    } else {
        call_x(c, x, f_08861848, 0x08974A3Cu);
        if (S8(x + 123) != 0) { *B(x + 123) = 0; call_x(c, x, f_089788D8, 0x08974A54u); }
        if (S8(x + 75) & 0x80) call_x(c, x, f_08977C34, 0x08974A6Cu);
        else {
            uint32_t v = *W(x + 96);
            *W(x + 16) = *B(x + 11) != 0 ? *W(x + 16) + v : *W(x + 16) + (0 - v);
            uint32_t nv = v + *W(x + 104);
            *W(x + 96) = nv;
            if ((int32_t)nv < 0) { *W(x + 104) = 0; *W(x + 96) = 0; }
        }
    }
    frame_x_out(c);
}

/* (x): a grab's start: without a +76 0x08974D18; with one the step on, +73 1, the held (+88)
 * +82 0x14, the rise 0x60000 / -0x6000, +104 0, +281 -1, +123 0; unless a +193 throw is pending
 * on the 1P side with no direction (then 0x08974CA0), the x speed toward the target (+92) and
 * +260 from the 0x08A90100 table by +194, then 0x08861848 (x, x). */
SFA_FUNC(08974BB8, grab_start) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0);
    c->r[6] = *W(x + 92);
    c->r[7] = (uint32_t)S8(x + 76);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = *W(x + 88);
    if (c->r[7] == 0) {
        c->r[31] = 0x08974BD8u; f_08974D18(c);
        c->r[31] = *W(c->r[29] + 16);
        c->r[29] += 0x20;
        return;
    }
    *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
    c->r[8] = 1;
    *B(x + 73) = 1;
    *H(c->r[5] + 82) = 0x14;
    *W(x + 100) = 0x60000;
    *W(x + 108) = 0xFFFFA000u;
    *W(x + 104) = 0;
    *B(x + 281) = 0xFF;
    c->r[5] = (uint32_t)S8(x + 373);
    *B(x + 123) = 0;
    if (c->r[5] == 0 && (*H(x + 752) & 3) == 0) {
        c->r[5] = (uint32_t)S8(x + 193);
        if (c->r[5] != 0) {
            c->r[31] = 0x08974C94u; f_08974CA0(c);
            c->r[31] = *W(c->r[29] + 16);
            c->r[29] += 0x20;
            return;
        }
    }
    c->r[5] = x;
    int32_t d = S16(c->r[6] + 18) - S16(x + 18);
    *W(x + 96) = (uint32_t)((int32_t)((uint32_t)d << 16) >> 5);
    c->r[6] = (uint32_t)S8(0x08A90100u + (uint32_t)S8(x + 194));
    *B(x + 260) = (uint8_t)c->r[6];
    ARG(0) = x;
    c->r[31] = 0x08974C80u; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): with any of the round flags (0x092E1228 +13 / +7, 0x08E75910 +38, x's +837) the turn to
 * +697 and 0x0886469C; else the first of 0x0897EE54, 0x0897ED90, 0x0897EDDC, 0x0897F148 (then
 * also 0x08861848) that holds runs its move, else 0x0897EF20. */
SFA_FUNC(0897EFE0, flags_or_chain_ee54) {
    static const struct chk t[] = {
        { f_0897EE54, 0x0897F058u, f_0897EE64, 0x0897F068u }, { f_0897ED90, 0x0897F078u, f_0897EDA0, 0x0897F088u },
        { f_0897EDDC, 0x0897F098u, f_0897EDEC, 0x0897F0A8u },
    };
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
        call_x(c, x, f_0886469C, 0x0897F048u);
    } else if (!check_chain(c, x, t, 3)) {
        call_x(c, x, f_0897F148, 0x0897F0B8u);
        if (c->r[2] != 0) {
            call_x(c, x, f_0897F0F0, 0x0897F0C8u);
            call_x(c, x, f_08861848, 0x0897F0D0u);
        } else call_x(c, x, f_0897EF20, 0x0897F0E0u);
    }
    frame_x_out(c);
}

/* (x): a hit (+75): without 0x0886A6D4 (0x44) step 5 and action 0x46; with it the step on, the
 * facing toward the 0x08821330 target (2P side +373) or by the pad +362, +240 0xB4, +82 0, action
 * 0x35 and 0x089BD928. No hit: 0x08861848. */
SFA_FUNC(089BD83C, hit_turn_action_35) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] >= 0) { call_x(c, x, f_08861848, 0x089BD85Cu); frame_x_out(c); return; }
    c->r[5] = 0x44;
    call_x(c, x, f_0886A6D4, 0x089BD870u);
    if (c->r[2] == 0) {
        *B(x + 7) = 5;
        c->r[5] = 0x46;
        call_x(c, x, f_088616EC, 0x089BD888u);
        frame_x_out(c);
        return;
    }
    uint32_t s = *B(x + 7);
    c->r[5] = (uint32_t)S8(x + 373);
    *B(x + 7) = (uint8_t)(s + 1);
    if (c->r[5] != 0) {
        call_x(c, x, f_08821330, 0x089BD8ACu);
        c->r[5] = (uint32_t)S16(x + 18);
        *B(x + 11) = (S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5] ? 1 : 0;
    } else {
        uint32_t h = *H(x + 362);
        c->r[5] = h & 3;
        if (c->r[5] != 0) *B(x + 11) = (h & 2) == 0 ? 1 : 0;
    }
    *H(x + 240) = 0xB4;
    *H(x + 82) = 0;
    c->r[5] = 0x35;
    call_x(c, x, f_088616EC, 0x089BD910u);
    call_x(c, x, f_089BD928, 0x089BD918u);
    frame_x_out(c);
}

/* (x): the +140 timer: past 0 +1 0 and the part +4 on; else 0x088D3B88, the 16-bit count at
 * +142 / +143 through 0x089CB0D0 (x, it, it) and cut to 3/4; under 100 the part ends the same
 * way. */
SFA_FUNC(089CAFA8, count142_shrink) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    int32_t t = S8(x + 140) - 1;
    *B(x + 140) = (uint8_t)t;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if ((int8_t)t < 0) {
        uint32_t p = *B(x + 4);
        *B(x + 1) = 0;
        *B(x + 4) = (uint8_t)(p + 1);
    } else {
        call_x(c, x, f_088D3B88, 0x089CAFF4u);
        uint32_t v = ((uint32_t)S8(x + 142) & 0xFF) | (((uint32_t)S8(x + 143) & 0xFF) << 8);
        c->r[17] = v & 0xFFFF;
        c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[17];
        c->r[6] = c->r[5];
        call_x(c, x, f_089CB0D0, 0x089CB024u);
        uint32_t q = ((uint32_t)((int32_t)c->r[17] >> 2)) >> 30;
        q = (uint32_t)((int32_t)(c->r[17] + q) >> 2);
        q = (q + q + q) & 0xFFFF;
        *B(x + 142) = (uint8_t)(q & 0xFF);
        *B(x + 143) = (uint8_t)(((int32_t)q >> 8) & 0xFF);
        if ((int32_t)q < 100) {
            uint32_t p = *B(x + 4);
            *B(x + 1) = 0;
            *B(x + 4) = (uint8_t)(p + 1);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (ctx, type, u, v, indices, vertices): a bezier patch: the vertex type 0x12 (when set), the
 * index (0x10 base, 0x02) and vertex (0x10 base, 0x01) addresses when set, then 0x05 (v << 8 |
 * u). */
SFA_FUNC(089E90AC, list_bezier) {
    uint32_t ctx = ARG(0);
    c->r[24] = 0xFF0000u;
    c->r[14] = 0xFFFFFFu;
    c->r[11] = c->r[8] >> 24;
    c->r[13] = 0xFFFFFFu;
    c->r[12] = c->r[11] & 0xF;
    c->r[2] = c->r[5] & 0xFFFFFF;
    c->r[15] = 0x12000000u;
    c->r[3] = c->r[9] >> 24;
    c->r[11] = 0x10000000u;
    c->r[24] = 0xFFFFFFu;
    c->r[10] = c->r[12] << 16;
    c->r[14] = c->r[2] | 0x12000000u;
    c->r[25] = 0x2000000u;
    c->r[15] = c->r[8] & 0xFFFFFF;
    c->r[13] = c->r[3] & 0xF;
    c->r[12] = c->r[10] | 0x10000000u;
    c->r[3] = c->r[9] & 0xFFFFFF;
    c->r[10] = c->r[15] | 0x2000000u;
    c->r[2] = c->r[7] << 8;
    c->r[25] = c->r[13] << 16;
    c->r[15] = 0x1000000u;
    c->r[13] = c->r[25] | 0x10000000u;
    c->r[11] = c->r[3] | 0x1000000u;
    c->r[3] = c->r[2] | c->r[6];
    c->r[6] = 0x5000000u;
    c->r[7] = c->r[3] | 0x5000000u;
    if (c->r[5] != 0) {
        c->r[6] = *W(ctx + 8);
        c->r[5] = c->r[6] + 4;
        *W(c->r[6]) = c->r[14];
        *W(ctx + 8) = c->r[5];
    }
    if (c->r[8] != 0) {
        c->r[3] = *W(ctx + 8);
        c->r[8] = c->r[3] + 4;
        c->r[25] = c->r[8] + 4;
        *W(c->r[3]) = c->r[12];
        *W(ctx + 8) = c->r[25];
        *W(c->r[8]) = c->r[10];
    }
    if (c->r[9] != 0) {
        c->r[10] = *W(ctx + 8);
        c->r[9] = c->r[10] + 4;
        *W(c->r[10]) = c->r[13];
        c->r[13] = c->r[9] + 4;
        *W(ctx + 8) = c->r[13];
        *W(c->r[9]) = c->r[11];
    }
    c->r[12] = *W(ctx + 8);
    *W(c->r[12]) = c->r[7];
    c->r[7] = c->r[12] + 4;
    *W(ctx + 8) = c->r[7];
}
