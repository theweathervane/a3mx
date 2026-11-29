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
void f_08821368(Cpu *c); void f_088219B0(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_08864740(Cpu *c); void f_0887C408(Cpu *c); void f_0887CF24(Cpu *c); void f_0887E14C(Cpu *c);
void f_0887E278(Cpu *c); void f_08882E68(Cpu *c); void f_08883968(Cpu *c); void f_088839E8(Cpu *c);
void f_08883A20(Cpu *c); void f_08883A80(Cpu *c); void f_0890CC04(Cpu *c); void f_089376A8(Cpu *c);
void f_08938BB4(Cpu *c); void f_08938C40(Cpu *c); void f_08942340(Cpu *c); void f_089423A0(Cpu *c);
void f_089425C8(Cpu *c); void f_08942614(Cpu *c); void f_0894266C(Cpu *c); void f_089426C0(Cpu *c);
void f_0895915C(Cpu *c); void f_0895A644(Cpu *c); void f_0895A6D0(Cpu *c); void f_08982AB0(Cpu *c);
void f_089A99C4(Cpu *c); void f_089E7A04(Cpu *c); void f_089E9B40(Cpu *c); void f_089EA70C(Cpu *c);
void f_089ED808(Cpu *c); void f_089ED8F4(Cpu *c);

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

/* (e): an effect's sway on the 0x08A25124 table: part 0 runs 0x08883968 and 0x088839E8 and, when
 * the 0x092E1228 +151 flag is set, clears it (-1), moves the part on with +82 0xF and +96 its x;
 * later parts move x by the table at the +82 timer and step +4 on at its end; then 0x08883A80. */
SFA_FUNC(08882C38, effect_sway_b) {
    uint32_t x = frame_x_in(c);
    if (*B(x + 5) == 0) {
        call_x(c, x, f_08883968, 0x08882C58u);
        call_x(c, x, f_088839E8, 0x08882C60u);
        ARG(0) = 0x092E1228u;
        c->r[5] = (uint32_t)S8(ARG(0) + 151);
        int set = c->r[5] != 0;
        c->r[5] = 0xFFFFFFFFu;
        if (set) {
            *B(ARG(0) + 151) = 0xFF;
            *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
            c->r[5] = 0xF;
            ARG(0) = (uint32_t)S16(x + 18);
            *H(x + 82) = 0xF;
            *W(x + 96) = ARG(0);
        }
        call_x(c, x, f_08883A80, 0x08882C9Cu);
    } else {
        int32_t t = S16(x + 82);
        c->r[6] = *W(x + 96);
        c->r[5] = c->r[6] + (uint32_t)S8(0x08A25124u + t);
        *H(x + 18) = (uint16_t)c->r[5];
        *H(x + 82) = (uint16_t)(t - 1);
        if ((int16_t)(t - 1) == 0) *B(x + 4) = (uint8_t)(*B(x + 4) + 1);
        else call_x(c, x, f_08883A80, 0x08882CF4u);
    }
    frame_x_out(c);
}

/* (e): an effect's launch: part 0 unless the 0x092E1228 +151 flag is set (then the flag -1, the
 * part 1, the facing +11 flipped and 0x08883A20 (5)) 0x08883A80; part 1 waits for +74 to reach 112,
 * then the part 2 with the x speed 0x40000 (others 0) and 0x08883A20 (6); later 0x08882E68. */
SFA_FUNC(08882F98, effect_launch_turn) {
    c->r[29] -= 0x20;
    uint32_t e = ARG(0);
    c->r[5] = *B(e + 5);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = 1;
    if (c->r[5] == 0) {
        c->r[6] = 0x092E1228u;
        c->r[7] = (uint32_t)S8(c->r[6] + 151);
        int set = c->r[7] != 0;
        c->r[7] = e;
        if (!set) { c->r[31] = 0x08882FC8u; f_08883A80(c); }
        else {
            *B(e + 5) = (uint8_t)(c->r[5] + 1);
            *B(c->r[6] + 151) = 0xFF;
            *B(e + 11) = (uint8_t)(*B(e + 11) ^ 1);
            ARG(0) = e; c->r[5] = 5;
            c->r[31] = 0x08882FFCu; f_08883A20(c);
        }
    } else if (c->r[5] == 1) {
        c->r[6] = S8(e + 74) < 112;
        c->r[5] = 2;
        if (c->r[6] != 0) { c->r[31] = 0x08883028u; f_08883A80(c); }
        else {
            *B(e + 5) = 2;
            *W(e + 96) = 0x40000;
            *W(e + 108) = 0;
            *W(e + 100) = 0;
            *W(e + 104) = 0;
            c->r[5] = 6;
            c->r[31] = 0x08883054u; f_08883A20(c);
        }
    } else { c->r[31] = 0x08883068u; f_08882E68(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): step 0 waits for a +77 (step on, 0x0887E14C) with 0x08861848; step 1 a hit (+75) steps on
 * with the speeds 0xA0000 / -0xC000 and action 0x1C, else 0x08861848; step 2 a hit runs
 * 0x08864740, else a +77 with the x speed not negative runs 0x0890CC04, then 0x08861848. */
SFA_FUNC(0890BFE0, steps_hit_1c) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        c->r[5] = (uint32_t)S8(x + 77);
        if (c->r[5] != 0) { *B(x + 7) = 1; call_x(c, x, f_0887E14C, 0x0890C014u); }
        call_x(c, x, f_08861848, 0x0890C01Cu);
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 75);
        if ((int32_t)c->r[5] < 0) {
            *B(x + 7) = 2;
            *W(x + 96) = 0xA0000;
            *W(x + 104) = 0xFFFF4000u;
            c->r[5] = 0x1C;
            call_x(c, x, f_088616EC, 0x0890C06Cu);
        } else call_x(c, x, f_08861848, 0x0890C040u);
    } else if (s == 2) {
        c->r[5] = 2;
        if (S8(x + 75) < 0) call_x(c, x, f_08864740, 0x0890C090u);
        else {
            if (S8(x + 77) != 0 && (int32_t)*W(x + 96) >= 0) call_x(c, x, f_0890CC04, 0x0890C0B4u);
            call_x(c, x, f_08861848, 0x0890C0BCu);
        }
    }
    frame_x_out(c);
}

/* (x): 0x089376A8; with +123 0x08938BB4; else the +83 count down (0x08938C40 past 0), and unless
 * +238 already holds the facing side (2, or 1 with +11 clear) the +82 cycle on (0..7,
 * 0x0887E278 at its wrap) and 0x08861848. */
SFA_FUNC(08938ADC, cycle82_step) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_089376A8, 0x08938AF0u);
    c->r[5] = x + 0x52;
    if (S8(x + 123) != 0) { call_x(c, x, f_08938BB4, 0x08938BA4u); frame_x_out(c); return; }
    ARG(0) = c->r[5] + 1;
    c->r[6] = (uint32_t)S8(ARG(0)) - 1;
    *B(ARG(0)) = (uint8_t)c->r[6];
    if ((int8_t)c->r[6] < 0) { call_x(c, x, f_08938C40, 0x08938B8Cu); frame_x_out(c); return; }
    c->r[6] = *B(x + 11);
    uint32_t side = c->r[6] == 0 ? 1 : 2;
    c->r[6] = (uint32_t)S8(x + 238);
    if (c->r[6] == side) { call_x(c, x, f_08938BB4, 0x08938BA4u); frame_x_out(c); return; }
    uint32_t p = c->r[5];
    *B(p) = (uint8_t)(S8(p) + 1);
    *B(p) = (uint8_t)(S8(p) & 7);
    if ((int8_t)*B(p) == 0) call_x(c, x, f_0887E278, 0x08938B6Cu);
    call_x(c, x, f_08861848, 0x08938B74u);
    frame_x_out(c);
}

/* (x): a hit (+75) steps 1, 0, 0, 0 with a 0x08821368 wait (& 0x3C) at +82; else 0x089426C0
 * steps 1, 3, 0, 0; 0x0894266C or 0x089425C8 run 0x088219B0; 0x08942614 steps 1, 2, 0, 0 with the
 * wait; else 0x088219B0. */
SFA_FUNC(08942224, hit_or_move_checks_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 1;
        *B(x + 4) = 1;
        *B(x + 5) = 0;
        *B(x + 6) = 0;
        *B(x + 7) = 0;
        c->r[31] = 0x089422ECu; f_08821368(c);
        ARG(0) = c->r[2] & 0x3C;
        *H(x + 82) = (uint16_t)ARG(0);
        frame_x_out(c);
        return;
    }
    call_x(c, x, f_089426C0, 0x08942244u);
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
    call_x(c, x, f_0894266C, 0x0894226Cu);
    if (c->r[2] == 0) {
        call_x(c, x, f_089425C8, 0x0894227Cu);
        if (c->r[2] == 0) {
            call_x(c, x, f_08942614, 0x0894228Cu);
            ARG(0) = 1;
            if (c->r[2] != 0) {
                c->r[5] = 2;
                *B(x + 4) = 1;
                *B(x + 5) = 2;
                *B(x + 6) = 0;
                *B(x + 7) = 0;
                c->r[31] = 0x089422BCu; f_08821368(c);
                ARG(0) = c->r[2] & 0x3C;
                *H(x + 82) = (uint16_t)ARG(0);
                frame_x_out(c);
                return;
            }
        }
    }
    call_x(c, x, f_088219B0, 0x0894229Cu);
    frame_x_out(c);
}

/* (x): by +6, 0x089423A0 (set) or 0x08942340. */
SFA_FUNC(08942304, pick_6_42340) {
    c->r[5] = *B(ARG(0) + 6);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x08942334u; f_089423A0(c); }
    else { c->r[31] = 0x08942320u; f_08942340(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): a thrown start (steps 1, 0, 7, 0, +236 0xB, facing +697, +235 1, +696 0, +194 2, +127 0,
 * +777 1), 0x0887E14C, then by the thrower's kind +338 (0x11: the thrower's +127 0x13, +573 0x17,
 * action 8; else 0x18, 0x1C, action 0xA). */
SFA_FUNC(089499CC, thrown_start_by_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(x + 92);
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    c->r[5] = (uint32_t)S8(x + 697);
    *B(x + 236) = 0xB;
    *B(x + 11) = (uint8_t)c->r[5];
    *B(x + 235) = 1;
    c->r[5] = 2;
    *B(x + 696) = 0;
    *B(x + 194) = 2;
    *B(x + 127) = 0;
    *B(x + 777) = 1;
    *W(c->r[29] + 24) = c->r[31];
    call_x(c, x, f_0887E14C, 0x08949A30u);
    c->r[5] = 0x11;
    if (S8(x + 338) == 0x11) {
        *B(c->r[17] + 127) = 0x13;
        *B(x + 573) = 0x17;
        c->r[17] = 8;
    } else {
        *B(c->r[17] + 127) = 0x18;
        *B(x + 573) = 0x1C;
        c->r[17] = 0xA;
    }
    c->r[5] = c->r[17];
    call_x(c, x, f_088616EC, 0x08949A74u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): the rise speed +100 eased by +98; once it turns, with +648, with 0x0895915C or with the
 * +238 bit of the facing +11 the step on with +74 1 and the fall -0xA000; else 0x0895A6D0 and
 * 0x0895A644 (0x08861848 without a +77). Then 0x08861848 after a step. */
SFA_FUNC(08958FDC, rise_ease_step) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0);
    *H(x + 100) = (uint16_t)(*H(x + 100) - S16(x + 98));
    int32_t v = S16(x + 100);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = x;
    int step = v < 0 || S8(x + 648) != 0;
    if (!step) {
        call_x(c, x, f_0895915C, 0x08959030u);
        step = c->r[2] != 0;
    }
    if (!step) step = (S8(x + 238) & (1u << (*B(x + 11) & 31))) != 0;
    if (step) {
        uint32_t s = *B(x + 7);
        *B(x + 74) = 1;
        *B(x + 7) = (uint8_t)(s + 1);
        *W(x + 104) = 0xFFFF6000u;
        call_x(c, x, f_08861848, 0x089590A0u);
    } else {
        call_x(c, x, f_0895A6D0, 0x08959058u);
        call_x(c, x, f_0895A644, 0x08959060u);
        if (S8(x + 77) == 0) call_x(c, x, f_08861848, 0x08959074u);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): a child following its owner's (+88) frame +8 offset (- 3, & 3 at 0x08B04004): the
 * 0x08A92B90 / 0x08A92B98 x / y offsets (x mirrored for the 1P side +337) kept at 0x08B04006 /
 * 0x08B04008 and added to the owner's position; then 0x08982AB0. */
SFA_FUNC(089829F0, child_frame_offset) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0);
    c->r[6] = *W(x + 88);
    uint32_t o = c->r[6];
    c->r[5] = *B(*W(o + 296) + 8);
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] -= 3;
    if (set) {
        c->r[5] &= 3;
        *H(0x08B04004u) = (uint16_t)c->r[5];
        c->r[5] = *H(0x08B04004u) * 2;
        *H(0x08B04006u) = (uint16_t)S16(0x08A92B90u + c->r[5]);
        *H(0x08B04008u) = (uint16_t)S16(0x08A92B98u + c->r[5]);
        c->r[7] = *H(0x08B04006u);
        if (S8(o + 337) == 0) {
            *H(0x08B04006u) = (uint16_t)~c->r[7];
            c->r[7] = *H(0x08B04006u);
        }
        *H(x + 18) = (uint16_t)(S16(o + 18) + c->r[7]);
        c->r[5] = (uint32_t)S16(o + 22) + *H(0x08B04008u);
        *H(x + 22) = (uint16_t)c->r[5];
    }
    ARG(0) = x;
    c->r[31] = set ? 0x08982AA4u : 0x08982A14u; f_08982AB0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x, y): +1 1; on the same side as y step 7 and 0x089A99C4; else step 1, +104 its +16, facing
 * the 2P side +337, the x speed +-0x70000 and x placed off the 0x092E88A0 window (-0x30 or
 * +0x1B0), +10 cleared, 0x0887CF24 (x, x + 10), the 0x0887C408 hit (0x221) and action 0x29. */
SFA_FUNC(089A9610, side_enter) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    ARG(0) = 1;
    *B(x + 1) = 1;
    c->r[6] = (uint32_t)S8(x + 373) ^ (uint32_t)S8(c->r[5] + 373);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] == 0) {
        *B(x + 7) = 7;
        call_x(c, x, f_089A99C4, 0x089A964Cu);
    } else {
        c->r[5] = *W(x + 16);
        *B(x + 7) = 1;
        ARG(0) = (uint32_t)S8(x + 337);
        *W(x + 104) = c->r[5];
        *B(x + 11) = (uint8_t)ARG(0);
        int32_t wx = S16(0x092E88A0u + 18);
        if ((ARG(0) & 0xFF) != 0) { *W(x + 96) = 0x70000; *H(x + 18) = (uint16_t)(wx - 0x30); }
        else { *W(x + 96) = 0xFFF90000u; *H(x + 18) = (uint16_t)(wx + 0x1B0); }
        *B(x + 10) = 0;
        c->r[5] = x + 0xA;
        call_x(c, x, f_0887CF24, 0x089A96ACu);
        c->r[5] = (uint32_t)S8(x + 337);
        c->r[6] = 0x221;
        call_x(c, x, f_0887C408, 0x089A96BCu);
        c->r[5] = 0x29;
        call_x(c, x, f_088616EC, 0x089A96C8u);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (mode, v): the 0x0E command 0x089E9B40 (the list context, mode, v) and 0x089EA70C in a 0x10
 * frame, popped by 0x089E7A04. */
SFA_FUNC(089E79D8, list_cmd_0e_call) {
    c->r[3] = c->r[5];
    c->r[5] = 0x08E70000u;
    c->r[7] = ARG(0);
    ARG(0) = *W(0x08E69348u);
    c->r[29] -= 0x10;
    c->r[6] = c->r[3] & 0xFFFF;
    *W(c->r[29]) = c->r[31];
    c->r[5] = c->r[7];
    c->r[31] = 0x089E79FCu; f_089E9B40(c);
    c->r[31] = 0x089E7A04u; f_089EA70C(c);
    f_089E7A04(c);
}

/* (n): sequence slot n in state 1 has its 16 tracks' voices (+72) released (0x089ED808 (k, 0,
 * voice), 0x089ED8F4 (voice)) and moves to state 2: 0, 0x80540007 or 0x8054000B. A 0x10 frame
 * keeping s0..s2. */
SFA_FUNC(089EF5C0, seq_slot_release) {
    c->r[29] -= 0x10;
    c->r[2] = 0x80540000u;
    c->r[3] = ARG(0) < 0x81;
    *W(c->r[29] + 12) = c->r[31];
    c->r[5] = 0x80540007u;
    *W(c->r[29] + 8) = c->r[18];
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29]) = c->r[16];
    if (c->r[3] != 0) {
        uint32_t ent = 0x08E74308u + (ARG(0) << 2);
        c->r[2] = *W(ent);
        if (c->r[2] != 0) {
            c->r[5] = 0x8054000Bu;
            if (*B(c->r[2]) == 1) {
                c->r[18] = ent;
                c->r[17] = 0;
                c->r[14] = *W(c->r[18]);
                for (;;) {
                    c->r[16] = c->r[17] << 4;
                    ARG(0) = c->r[17];
                    c->r[13] = c->r[16] + c->r[14];
                    c->r[6] = *W(c->r[13] + 72);
                    c->r[5] = 0;
                    c->r[17] += 1;
                    c->r[31] = 0x089EF640u; f_089ED808(c);
                    c->r[12] = *W(c->r[18]);
                    c->r[11] = c->r[16] + c->r[12];
                    ARG(0) = *W(c->r[11] + 72);
                    c->r[31] = 0x089EF650u; f_089ED8F4(c);
                    c->r[10] = c->r[17] < 16;
                    if (c->r[10] == 0) break;
                    c->r[14] = *W(c->r[18]);
                }
                c->r[15] = *W(c->r[18]);
                c->r[16] = 2;
                c->r[5] = 0;
                *B(c->r[15]) = 2;
            }
        }
    }
    c->r[31] = *W(c->r[29] + 12);
    c->r[18] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[2] = c->r[5];
    c->r[29] += 0x10;
}
