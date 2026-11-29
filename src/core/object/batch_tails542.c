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
void f_088043D8(Cpu *c); void f_08804420(Cpu *c); void f_08821330(Cpu *c); void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c); void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c); void f_0884F630(Cpu *c);
void f_0884F708(Cpu *c); void f_0884F738(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_08863A50(Cpu *c); void f_0886CA2C(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887E14C(Cpu *c); void f_08883858(Cpu *c); void f_08883910(Cpu *c); void f_08883A20(Cpu *c);
void f_08883A80(Cpu *c); void f_08883B10(Cpu *c); void f_088D3180(Cpu *c); void f_088DD114(Cpu *c);
void f_088DDDA0(Cpu *c); void f_088E4B08(Cpu *c); void f_08912AAC(Cpu *c); void f_08912AF8(Cpu *c);
void f_08913930(Cpu *c); void f_08923E14(Cpu *c); void f_08923E48(Cpu *c); void f_0892D7C4(Cpu *c);
void f_0892E1E4(Cpu *c); void f_0892E2CC(Cpu *c); void f_0893C88C(Cpu *c); void f_0893CACC(Cpu *c);
void f_08947948(Cpu *c); void f_0895A644(Cpu *c); void f_0895A6D0(Cpu *c); void f_0896BE9C(Cpu *c);
void f_0896C17C(Cpu *c); void f_0898D50C(Cpu *c); void f_0898D548(Cpu *c); void f_0898D5D4(Cpu *c);
void f_0898DBB8(Cpu *c); void f_08990690(Cpu *c); void f_089967C8(Cpu *c); void f_089B7590(Cpu *c);
void f_089D3638(Cpu *c); void f_089DB200(Cpu *c); void f_089E7A2C(Cpu *c); void f_089E7A34(Cpu *c);
void f_089E7A40(Cpu *c); void f_089E7F38(Cpu *c); void f_089E7F50(Cpu *c); void f_089E85D8(Cpu *c);
void f_089E9BFC(Cpu *c); void f_089EA278(Cpu *c); void f_089EAF58(Cpu *c); void f_089EB208(Cpu *c);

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

/* (path, flags, ...): the io open's 0x30 frame with a2..t3 kept at +24..+44 and the mode t4 by
 * the flags' low bits (0: 1, 1: 2 through 0x08804420, 2: 3, else 0), then on into 0x088043D8. */
SFA_FUNC(08804390, io_open_args) {
    c->r[29] -= 0x30;
    c->r[13] = c->r[5];
    c->r[3] = c->r[5] & 3;
    c->r[5] = 1;
    *W(c->r[29]) = c->r[31];
    c->r[12] = 0;
    for (int k = 0; k < 6; k++) *W(c->r[29] + 24 + 4 * k) = c->r[6 + k];
    if (c->r[3] == 1) { f_08804420(c); return; }
    if (c->r[3] == 0) c->r[12] = 1;
    else {
        c->r[5] = 2;
        if (c->r[3] == 2) c->r[12] = 3;
    }
    f_088043D8(c);
}

/* (x): a menu cursor's start: +15 / +4 1, the facing +11 into +3 then cleared, +12 cleared, +73
 * 3; 0x0884F708, 0x0884F738, 0x0882196C with the 0x08A15388 +32 word, then 0x0884F630. */
SFA_FUNC(0884F5C0, cursor_start) {
    uint32_t x = frame_x_in(c);
    c->r[5] = *B(x + 11);
    *B(x + 15) = 1;
    *B(x + 4) = 1;
    *B(x + 3) = (uint8_t)c->r[5];
    *B(x + 12) = 0;
    *B(x + 11) = 0;
    *B(x + 73) = 3;
    call_x(c, x, f_0884F708, 0x0884F5FCu);
    call_x(c, x, f_0884F738, 0x0884F604u);
    c->r[5] = *W(0x08A15388u + 32);
    call_x(c, x, f_0882196C, 0x0884F618u);
    call_x(c, x, f_0884F630, 0x0884F620u);
    frame_x_out(c);
}

/* (x): by the distance to 0x08821330's target (+18 apart, +0x50, under 545) the step +3 picks
 * 0x08883A80 (set) or 0x088215C4; out of range the part +4 steps on. */
SFA_FUNC(08882E94, near_target_pick) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08821330, 0x08882EA8u);
    uint32_t d = ((uint32_t)(S16(x + 18) - S16(c->r[2] + 18)) + 0x50) & 0xFFFF;
    if ((int32_t)d < 545) {
        if (*B(x + 3) != 0) call_x(c, x, f_08883A80, 0x08882EE8u);
        else call_x(c, x, f_088215C4, 0x08882EF8u);
    } else *B(x + 4) = (uint8_t)(*B(x + 4) + 1);
    frame_x_out(c);
}

/* (e, p): an effect's set-up (kind 2, 7, size -0x40, 5) with the x speed 0x40000 and the rest
 * still. */
SFA_FUNC(08883664, effect_setup_slide) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = c->r[5];
    c->r[17] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 2; c->r[31] = 0x08883684u; f_08883858(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[6] = 7; c->r[31] = 0x08883694u; f_08883B10(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xFFFFFFC0u; c->r[31] = 0x088836A0u; f_08883910(c);
    ARG(0) = c->r[17];
    c->r[5] = 5; c->r[31] = 0x088836ACu; f_08883A20(c);
    uint32_t e = c->r[17];
    *W(e + 96) = 0x40000;
    *W(e + 108) = 0;
    *W(e + 100) = 0;
    *W(e + 104) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a): from 0x088DD114's count + 1 up to 7, each slot's 0x088E4B08 (a, n) into 0x088DDDA0 (n,
 * it). */
SFA_FUNC(088E4C80, slots_from_count) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088E4C9Cu; f_088DD114(c);
    for (c->r[17] = c->r[2] + 1; (int32_t)c->r[17] < 8; c->r[17]++) {
        c->r[18] = c->r[17] & 0xFF;
        ARG(0) = c->r[16]; c->r[5] = c->r[17];
        c->r[31] = 0x088E4CBCu; f_088E4B08(c);
        ARG(0) = c->r[18]; c->r[5] = c->r[2];
        c->r[31] = 0x088E4CC8u; f_088DDDA0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (x): unless +290 has `bit` the +834 counter on and +842 4 (0x08912AF8); else 0x08912AAC. */
static void count834_unless(Cpu *c, uint32_t bit, uint32_t ra_a, uint32_t ra_b) {
    c->r[5] = *H(ARG(0) + 290) & bit;
    int set = c->r[5] != 0;
    c->r[5] = ARG(0) + 0x334;
    if (!set) {
        c->r[6] = (uint32_t)S16(c->r[5] + 14) + 1;
        c->r[7] = 4;
        *H(c->r[5] + 14) = (uint16_t)c->r[6];
        *H(c->r[5] + 22) = 4;
    }
    ra20_pick(c, set, f_08912AF8, ra_a, f_08912AAC, ra_b);
}
SFA_FUNC(089129C0, count834_unless_8) { count834_unless(c, 8, 0x089129F0u, 0x08912A04u); }
SFA_FUNC(08912A10, count834_unless_1) { count834_unless(c, 1, 0x08912A40u, 0x08912A54u); }
/* (x): +760's 0x60 steps on with action 0; else 0x08912AAC. */
SFA_FUNC(08912A60, flags760_action0) {
    c->r[5] = *H(ARG(0) + 760) & 0x60;
    int set = c->r[5] != 0;
    if (set) {
        c->r[6] = *B(ARG(0) + 7) + 1;
        c->r[5] = 0;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
    }
    ra20_pick(c, !set, f_088616EC, 0x08912A8Cu, f_08912AAC, 0x08912AA0u);
}

/* (x): when x's round +10 matches its owner's (+88), the step on, +74 1, 0x088219B0 and the
 * owner's 0x0886E3CC (6, 4); then 0x08913930. */
SFA_FUNC(089138C4, same_round_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = *B(ARG(0) + 10);
    c->r[6] = *B(c->r[17] + 10);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    if (c->r[6] == c->r[5]) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = 1;
        *B(x + 74) = 1;
        call_x(c, x, f_088219B0, 0x08913904u);
        ARG(0) = c->r[17]; c->r[5] = 6; c->r[6] = 4;
        c->r[31] = 0x08913914u; f_0886E3CC(c);
    }
    call_x(c, x, f_08913930, 0x0891391Cu);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): by the part +5, 0x08923E48 (set) or 0x08923E14. */
SFA_FUNC(08923DD8, pick_5_23e14) {
    c->r[5] = *B(ARG(0) + 5);
    ra20_pick(c, c->r[5] != 0, f_08923E14, 0x08923DF4u, f_08923E48, 0x08923E08u);
}

/* (x): a move's start: +7 0, +196 5, +193 / +194 / +197 cleared, 0x0892E2CC, then +192 and +696
 * from 0x0892E1E4, then 0x0892D7C4. */
SFA_FUNC(0892E260, move_start_196) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *B(x + 7) = 0;
    *B(x + 196) = 5;
    *B(x + 193) = 0;
    *B(x + 194) = 0;
    *B(x + 197) = 0;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    call_x(c, x, f_0892E2CC, 0x0892E294u);
    c->r[17] = 0;
    call_x(c, x, f_0892E1E4, 0x0892E2A0u);
    if (c->r[2] != 0) c->r[17] = 1;
    *B(x + 192) = (uint8_t)c->r[17];
    *B(x + 696) = (uint8_t)c->r[17];
    call_x(c, x, f_0892D7C4, 0x0892E2B8u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): +7 3, +235 1, +192 2, 0x08863A50, 0x0886CA2C (+194), then 0x0893CACC (+193 set) or
 * 0x0893C88C. */
SFA_FUNC(0893C81C, move_start_235) {
    uint32_t x = frame_x_in(c);
    c->r[5] = 1;
    *B(x + 7) = 3;
    *B(x + 235) = 1;
    *B(x + 192) = 2;
    call_x(c, x, f_08863A50, 0x0893C84Cu);
    c->r[5] = (uint32_t)S8(x + 194);
    call_x(c, x, f_0886CA2C, 0x0893C858u);
    if (S8(x + 193) != 0) call_x(c, x, f_0893CACC, 0x0893C87Cu);
    else call_x(c, x, f_0893C88C, 0x0893C86Cu);
    frame_x_out(c);
}

/* (x): the step on, +591 1, speeds 0x18000 / 0, +82 0x16, +824 cleared, 0x088D3180, action
 * 0x31, then 0x08947948. */
SFA_FUNC(089478DC, step_on_action_31) {
    uint32_t x = frame_x_in(c);
    *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
    c->r[5] = 1;
    *B(x + 591) = 1;
    *W(x + 96) = 0x18000;
    *W(x + 104) = 0;
    *H(x + 82) = 0x16;
    *W(x + 824) = 0;
    call_x(c, x, f_088D3180, 0x08947924u);
    c->r[5] = 0x31;
    call_x(c, x, f_0886163C, 0x08947930u);
    call_x(c, x, f_08947948, 0x08947938u);
    frame_x_out(c);
}

/* (x): 0x0895A6D0, 0x0895A644; a turned x speed (+96 negative) or a +77 steps on; then
 * 0x08861848. */
SFA_FUNC(08959DC8, turn_or_flag_step) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0895A6D0, 0x08959DDCu);
    call_x(c, x, f_0895A644, 0x08959DE4u);
    if ((int32_t)*W(x + 96) < 0 || S8(x + 77) != 0) {
        c->r[5] = *B(x + 7) + 1;
        *B(x + 7) = (uint8_t)c->r[5];
        call_x(c, x, f_08861848, 0x08959E24u);
    } else call_x(c, x, f_08861848, 0x08959E04u);
    frame_x_out(c);
}

/* (x): a hit (+75) steps on with action `act`; else the +77 clear and 0x08861848. */
static void hit_action(Cpu *c, uint32_t act, uint32_t ra_act, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if (c->r[5] & 0x80) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = act;
        call_x(c, x, f_088616EC, ra_act);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, ra_flag); }
        call_x(c, x, f_08861848, ra_run);
    }
    frame_x_out(c);
}
SFA_FUNC(089649F4, hit_action_18_b) { hit_action(c, 0x18, 0x08964A2Cu, 0x08964A48u, 0x08964A50u); }
SFA_FUNC(089B6C30, hit_action_29) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        c->r[5] = 0x29;
        call_x(c, x, f_088616EC, 0x089B6C60u);
    } else {
        if (S8(x + 77) != 0) {
            *B(x + 77) = 0;
            call_x(c, x, f_0887E14C, 0x089B6C80u);
            call_x(c, x, f_089B7590, 0x089B6C88u);
        }
        call_x(c, x, f_08861848, 0x089B6C90u);
    }
    frame_x_out(c);
}

/* (x): a hit (+75) sets the step 1, clears +123 and takes action 2; else the +77 clear and
 * 0x08861848. */
static void hit_action_2_at(Cpu *c, uint32_t ra_act, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if (c->r[5] & 0x80) {
        *B(x + 7) = 1;
        *B(x + 123) = 0;
        c->r[5] = 2;
        call_x(c, x, f_088616EC, ra_act);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, ra_flag); }
        call_x(c, x, f_08861848, ra_run);
    }
    frame_x_out(c);
}
SFA_FUNC(0898F970, hit_action_2_b) { hit_action_2_at(c, 0x0898F9A4u, 0x0898F9C4u, 0x0898F9CCu); }
SFA_FUNC(089950C8, hit_action_2_c) { hit_action_2_at(c, 0x089950FCu, 0x0899511Cu, 0x08995124u); }

/* (x): a hit (+75) sets the step 1, +262 1, clears +696 and runs the next routine; else the
 * +77 clear and 0x08861848. */
static void hit_262_then(Cpu *c, void (*then)(Cpu *), uint32_t ra_hit, uint32_t ra_flag, uint32_t ra_run) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = 1;
        *B(x + 7) = 1;
        *B(x + 262) = 1;
        *B(x + 696) = 0;
        call_x(c, x, then, ra_hit);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, ra_flag); }
        call_x(c, x, f_08861848, ra_run);
    }
    frame_x_out(c);
}
SFA_FUNC(08990810, hit_262_90690) { hit_262_then(c, f_08990690, 0x08990844u, 0x08990864u, 0x0899086Cu); }
SFA_FUNC(08996948, hit_262_967c8) { hit_262_then(c, f_089967C8, 0x0899697Cu, 0x0899699Cu, 0x089969A4u); }

/* (x): by +192, 0x0896C17C (set) or 0x0896BE9C. */
SFA_FUNC(0896BE60, pick_192_6be9c) {
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    ra20_pick(c, c->r[5] != 0, f_0896BE9C, 0x0896BE7Cu, f_0896C17C, 0x0896BE90u);
}

/* (x): 0x0898DBB8, 0x0898D548, 0x0898D50C, 0x0898D5D4, 0x088219B0; with a +77 the part +5 on
 * and the owner's (+88) +10 1. */
SFA_FUNC(0898D360, child_parts_run) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(x + 88);
    c->r[31] = 0x0898D37Cu; f_0898DBB8(c);
    call_x(c, x, f_0898D548, 0x0898D384u);
    call_x(c, x, f_0898D50C, 0x0898D38Cu);
    call_x(c, x, f_0898D5D4, 0x0898D394u);
    call_x(c, x, f_088219B0, 0x0898D39Cu);
    if (S8(x + 77) != 0) {
        *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
        c->r[5] = 1;
        *B(c->r[17] + 10) = 1;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x, p): p's +2 under x's +120 limit runs 0x08821AA8 (x); else the part +5 on and the next
 * routine (x, p). */
static void limit120_next(Cpu *c, void (*next)(Cpu *), uint32_t ra_next, uint32_t ra_wait) {
    uint32_t x = ARG(0), p = c->r[5];
    int under = S16(p + 2) < (int32_t)*B(x + 120);
    ARG(0) = p; c->r[5] = x;
    if (under) { ARG(0) = x; ra20_pick(c, 0, f_08821AA8, ra_wait, f_08821AA8, ra_wait); return; }
    *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
    ARG(0) = x; c->r[5] = p; c->r[6] = p;
    ra20_pick(c, 0, next, ra_next, next, ra_next);
}
SFA_FUNC(089D35CC, limit120_d3638) { limit120_next(c, f_089D3638, 0x089D3618u, 0x089D362Cu); }
SFA_FUNC(089DB194, limit120_db200) { limit120_next(c, f_089DB200, 0x089DB1E0u, 0x089DB1F4u); }

/* (which, v): the word swap by which: 1 the 0x08E692D0 one, 4 the one at 0x08E692D0 + 4, else
 * none (a2 returned through 0x089E7A2C). */
SFA_FUNC(089E7A10, word_swap_by) {
    c->r[7] = 1;
    c->r[3] = 0x08E70000u;
    c->r[6] = 0;
    if (ARG(0) == 1) { f_089E7A40(c); return; }
    c->r[7] = 4;
    c->r[3] = 0x08E692D0u;
    if (ARG(0) == 4) { f_089E7A34(c); return; }
    f_089E7A2C(c);
}

/* (state, on): a draw state set: on, 0x089E9BFC (the context's +72, state, 1) and bit state of
 * +68 set (the end 0x089E7F38); off through 0x089E7F50. A 0x10 frame keeping s0..s2. */
SFA_FUNC(089E7EE8, draw_state_set) {
    c->r[29] -= 0x10;
    c->r[3] = 0x08E70000u;
    *W(c->r[29] + 8) = c->r[18];
    c->r[18] = 0x08E69300u;
    c->r[3] = c->r[5];
    *W(c->r[29]) = c->r[16];
    c->r[6] = 0;
    c->r[16] = ARG(0);
    *W(c->r[29] + 12) = c->r[31];
    c->r[5] = ARG(0);
    *W(c->r[29] + 4) = c->r[17];
    if (c->r[3] == 0) { f_089E7F50(c); return; }
    ARG(0) = *W(c->r[18] + 72);
    c->r[6] = 1;
    c->r[31] = 0x089E7F24u; f_089E9BFC(c);
    c->r[5] = *W(c->r[18] + 68);
    c->r[7] = 1;
    c->r[6] = 1u << (c->r[16] & 31);
    ARG(0) = c->r[5] | c->r[6];
    *W(c->r[18] + 68) = ARG(0);
    f_089E7F38(c);
}

/* (on): 0x089EA278 (the list context, on) in a 0x10 frame, popped by 0x089E85D8. */
SFA_FUNC(089E85BC, list_cmd_9b_call) {
    c->r[3] = 0x08E70000u;
    c->r[5] = ARG(0);
    ARG(0) = *W(0x08E69348u);
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x089E85D8u; f_089EA278(c);
    f_089E85D8(c);
}

/* Tail of the channel release (a0 the channel, t3 the table base): the channel's +12 in
 * 32-step units (rounded toward 0, 0 for none) into *a2, then 0 (0x089EAF58). */
SFA_FUNC(089EAF18, channel_steps_get) {
    c->r[3] = 0x4C;
    int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[2] = c->r[7] + 0x2AE4;
    c->r[5] = c->lo;
    ARG(0) = c->r[5] + c->r[2];
    int32_t v = (int32_t)*W(ARG(0) + 12);
    c->r[3] = (uint32_t)v;
    c->r[7] = v < 128;
    if (v <= 0) *W(c->r[6]) = 0;
    else if (v < 128) *W(c->r[6]) = (uint32_t)((v + (int32_t)((uint32_t)(v >> 31) >> 27)) >> 5);
    else {
        int32_t w = v - 1;
        *W(c->r[6]) = (uint32_t)((w + (int32_t)((uint32_t)(w >> 31) >> 27)) >> 5);
    }
    f_089EAF58(c);
}

/* Tail of the channel take (t0 the channel): +8 / +12 from the scaled t3 / t2 ((t * t5)'s high
 * word + t, >> 6, less a1 / t8), the rest cleared, taken (+28 1); then 0 (0x089EB208). */
SFA_FUNC(089EB214, channel_take_scaled) {
    int64_t m = (int64_t)(int32_t)c->r[10] * (int32_t)c->r[13];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[2] = 1;
    *W(c->r[8] + 28) = 1;
    c->r[25] = c->hi;
    m = (int64_t)(int32_t)c->r[11] * (int32_t)c->r[13];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[13] = c->r[25] + c->r[10];
    c->r[15] = (uint32_t)((int32_t)c->r[13] >> 6);
    c->r[14] = c->r[15] - c->r[24];
    *W(c->r[8] + 44) = 0;
    c->r[12] = c->hi;
    c->r[9] = c->r[12] + c->r[11];
    c->r[6] = (uint32_t)((int32_t)c->r[9] >> 6);
    c->r[7] = c->r[6] - c->r[5];
    *W(c->r[8] + 32) = 0;
    *W(c->r[8] + 48) = 0;
    *W(c->r[8] + 52) = 0;
    *W(c->r[8] + 40) = 0;
    *W(c->r[8] + 8) = c->r[7];
    *W(c->r[8] + 12) = c->r[14];
    f_089EB208(c);
}
