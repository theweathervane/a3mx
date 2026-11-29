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
void f_088219B0(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_0886469C(Cpu *c); void f_0887E14C(Cpu *c); void f_0887F578(Cpu *c); void f_088C3B94(Cpu *c);
void f_088C3D9C(Cpu *c); void f_088D3108(Cpu *c); void f_089083CC(Cpu *c); void f_089083F0(Cpu *c);
void f_089283BC(Cpu *c); void f_0892DF48(Cpu *c); void f_089576E4(Cpu *c); void f_08957780(Cpu *c);
void f_089A0E84(Cpu *c); void f_089AA3A0(Cpu *c); void f_089AA498(Cpu *c);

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
static void step_on(uint32_t x) { *B(x + 7) = (uint8_t)(*B(x + 7) + 1); }

/* (x): the round +5 on, +82 5, 0x088219B0, then 0x0887F578. */
SFA_FUNC(0887F530, round_on_219b0) {
    uint32_t x = frame_x_in(c);
    *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
    c->r[5] = 5;
    *B(x + 0x52) = 5;
    call_x(c, x, f_088219B0, 0x0887F560u);
    call_x(c, x, f_0887F578, 0x0887F568u);
    frame_x_out(c);
}

/* (x): with the pads' 0x100 (0x08E75BA0 +12 | +56) x's +4 is 2, else the next routine. */
static void pad_100_or(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[6] = *W(0x08E75BA0u + 12);
    c->r[5] = (c->r[6] | *W(0x08E75BA0u + 56)) & 0x100;
    int none = c->r[5] == 0;
    c->r[5] = 2;
    if (!none) {
        c->r[29] -= 0x20;
        *W(c->r[29] + 16) = c->r[31];
        *B(ARG(0) + 4) = 2;
        c->r[31] = *W(c->r[29] + 16);
        c->r[29] += 0x20;
        return;
    }
    ra20_pick(c, 0, fn, back, fn, back);
}
SFA_FUNC(088C3B48, pad_100_or_c3b94) { pad_100_or(c, f_088C3B94, 0x088C3B88u); }
SFA_FUNC(088C3D50, pad_100_or_c3d9c) { pad_100_or(c, f_088C3D9C, 0x088C3D90u); }

/* (x): with +77 set the step on and 0x0887E14C; then 0x08861848. */
static void flag77_step_then_61848(Cpu *c, uint32_t ra1, uint32_t ra2) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) { step_on(x); call_x(c, x, f_0887E14C, ra1); }
    call_x(c, x, f_08861848, ra2);
    frame_x_out(c);
}
SFA_FUNC(088FEDF4, flag77_step_a) { flag77_step_then_61848(c, 0x088FEE20u, 0x088FEE28u); }
SFA_FUNC(088FEF84, flag77_step_b) { flag77_step_then_61848(c, 0x088FEFB0u, 0x088FEFB8u); }
SFA_FUNC(0893E944, flag77_step_c) { flag77_step_then_61848(c, 0x0893E970u, 0x0893E978u); }
SFA_FUNC(0899B9D4, flag77_step_d) { flag77_step_then_61848(c, 0x0899BA00u, 0x0899BA08u); }

/* (x): by x's +362 bits: 1 alone clears the facing +11 and runs 0x089083CC, else 0x089083F0. */
SFA_FUNC(08908384, bits362_pick) {
    c->r[5] = *H(ARG(0) + 362);
    c->r[6] = c->r[5] & 3;
    int alone = 0;
    if (c->r[6] != 0) {
        c->r[5] &= 2;
        *B(ARG(0) + 11) = 0;
        alone = c->r[5] == 0;
    } else c->r[5] &= 2;
    ra20_pick(c, !alone, f_089083CC, 0x089083ACu, f_089083F0, 0x089083C0u);
}

/* (x): +696 cleared, the step on, 0x0887E14C, then action 0x17 / 0x2C / 0x2D. */
static void step_on_action(Cpu *c, uint32_t act, uint32_t ra1, uint32_t ra2) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    *B(x + 696) = 0;
    *B(x + 7) = (uint8_t)(s + 1);
    call_x(c, x, f_0887E14C, ra1);
    c->r[5] = act;
    call_x(c, x, f_088616EC, ra2);
    frame_x_out(c);
}
SFA_FUNC(08919EA0, step_on_action_17) { step_on_action(c, 0x17, 0x08919EC8u, 0x08919ED4u); }
SFA_FUNC(089380B8, step_on_action_2c) { step_on_action(c, 0x2C, 0x089380E0u, 0x089380ECu); }
SFA_FUNC(08938178, step_on_action_2d) { step_on_action(c, 0x2D, 0x089381A0u, 0x089381ACu); }

/* (x): with +77 2 the step on and 0x089283BC, else 0x08861848. */
SFA_FUNC(08928378, flag77_2_pick) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    int two = c->r[5] == 2;
    if (two) { c->r[6] = *B(ARG(0) + 7) + 1; *B(ARG(0) + 7) = (uint8_t)c->r[6]; }
    ra20_pick(c, two, f_08861848, 0x08928398u, f_089283BC, 0x089283B0u);
}

/* (x): 0x0892DF48 when +752 & +78, then +16 moves by +96. */
SFA_FUNC(0892DFDC, mask_then_move16) {
    c->r[5] = *H(ARG(0) + 752);
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    uint32_t x = frame_x_in(c);
    ARG(0) = c->r[5] & c->r[6];
    if (ARG(0) != 0) call_x(c, x, f_0892DF48, 0x0892E008u);
    *W(x + 16) = *W(x + 16) + *W(x + 96);
    frame_x_out(c);
}

/* (x): with the step +7 set: 0x08861848, then a +75 hit marks the hit target (+92)'s +543 5 and
 * 0x0886469C; else a +77 of 3 clears it and nudges +18 by 0x30 toward the facing +11. Without
 * the step: a +77 sets the step 1, clears it and runs 0x0887E14C; then 0x08861848. */
SFA_FUNC(08943C7C, hit_or_nudge) {
    c->r[5] = *B(ARG(0) + 7);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) {
        call_x(c, x, f_08861848, 0x08943C9Cu);
        if (S8(x + 75) < 0) {
            ARG(0) = *W(x + 92);
            *B(ARG(0) + 543) = 5;
            c->r[5] = 5;
            call_x(c, x, f_0886469C, 0x08943CD4u);
        } else if (S8(x + 77) == 3) {
            c->r[5] = *B(x + 11);
            *B(x + 77) = 0;
            int32_t px = S16(x + 18);
            *H(x + 18) = (uint16_t)(c->r[5] != 0 ? px + 0x30 : px - 0x30);
        }
    } else {
        if (S8(x + 77) != 0) {
            *B(x + 7) = 1;
            *B(x + 77) = 0;
            call_x(c, x, f_0887E14C, 0x08943D24u);
        }
        call_x(c, x, f_08861848, 0x08943D2Cu);
    }
    frame_x_out(c);
}

/* (x): +132 up 0x10, the timer +82 0x18, then 0x08957780 and 0x089576E4. */
SFA_FUNC(089572D0, rise_then_57780) {
    uint32_t x = frame_x_in(c);
    *H(x + 132) = (uint16_t)(S16(x + 132) + 0x10);
    c->r[5] = 0x18;
    *H(x + 82) = 0x18;
    call_x(c, x, f_08957780, 0x089572FCu);
    call_x(c, x, f_089576E4, 0x08957304u);
    frame_x_out(c);
}

/* (x): with +77 set it is cleared and the step on (0x0887E14C), else 0x08861848. */
SFA_FUNC(0898BA34, flag77_clear_step) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    int set = c->r[5] != 0;
    if (set) {
        c->r[5] = *B(ARG(0) + 7);
        *B(ARG(0) + 77) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    ra20_pick(c, set, f_08861848, 0x0898BA50u, f_0887E14C, 0x0898BA6Cu);
}

/* (x): 0x089A0E84, then the counter at +820 past `limit` steps on (cleared), then 0x08861848. */
static void count820_step(Cpu *c, int32_t limit, uint32_t ra1, uint32_t ra2) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_089A0E84, ra1);
    ARG(0) = x + 0x334;
    c->r[5] = (uint32_t)((int32_t)S16(ARG(0)) < limit);
    if (c->r[5] == 0) {
        c->r[5] = *B(x + 7) + 1;
        *B(x + 7) = (uint8_t)c->r[5];
        *H(ARG(0)) = 0;
    }
    call_x(c, x, f_08861848, ra2);
    frame_x_out(c);
}
SFA_FUNC(089A0A40, count820_16_a) { count820_step(c, 16, 0x089A0A54u, 0x089A0A80u); }
SFA_FUNC(089A0B1C, count820_22_a) { count820_step(c, 22, 0x089A0B30u, 0x089A0B5Cu); }
SFA_FUNC(089A0BF8, count820_16_b) { count820_step(c, 16, 0x089A0C0Cu, 0x089A0C38u); }
SFA_FUNC(089A0CD4, count820_22_b) { count820_step(c, 22, 0x089A0CE8u, 0x089A0D14u); }
SFA_FUNC(089A0DB0, count820_22_c) { count820_step(c, 22, 0x089A0DC4u, 0x089A0DF0u); }

/* (x): 0x089AA498 on the 2P side +373 with +491's 0x8, else 0x089AA3A0. */
SFA_FUNC(089AA354, side_flag8_pick) {
    int b = S8(ARG(0) + 373) != 0 && (S8(ARG(0) + 491) & 8) != 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    if (c->r[5] != 0) c->r[5] = (uint32_t)S8(ARG(0) + 491) & 8;
    ra20_pick(c, !b, f_089AA498, 0x089AA380u, f_089AA3A0, 0x089AA394u);
}

/* (x): the +820 countdown: 0x088D3108 at 0; reaching 0 action 0x25. */
SFA_FUNC(089BEF20, count820_action_25) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 820);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = 0xFFFFFFFFu;
        c->r[31] = 0x089BEF58u; f_088D3108(c);
    } else {
        c->r[5] -= 1;
        *W(ARG(0) + 820) = c->r[5];
        if (c->r[5] == 0) { c->r[5] = 0x25; c->r[31] = 0x089BEF44u; f_0886163C(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (ch): channel ch (under 8) of the 0x08E72AE4 table taken (+28 1) when free: 0, else
 * 0x80440005. */
SFA_FUNC(089EB7C0, channel_take) {
    c->r[2] = 0x80440000u;
    c->r[3] = ARG(0) < 8;
    c->r[5] = 0x80440005u;
    if (c->r[3] != 0) {
        c->r[3] = 0x4C;
        int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        c->r[8] = 0x08E70000u;
        ARG(0) = 0x08E72AE4u;
        c->r[7] = c->lo;
        c->r[3] = c->r[7] + ARG(0);
        c->r[6] = *W(c->r[3] + 28);
        if (c->r[6] == 0) {
            c->r[5] = 0;
            c->r[9] = 1;
            *W(c->r[3] + 28) = 1;
        }
    }
    c->r[2] = c->r[5];
}

/* (n, pa, pb): voice n's pair of words (+0/+4 or +8/+12 of the 0x08E74104 table, 16 each) into
 * *pa and *pb: 0, or 0x80450001 while the voice state at 0x08AD80D0 is -1. */
static void voice_pair(Cpu *c, uint32_t off) {
    c->r[11] = 0x08AE0000u;
    c->r[10] = 0x08E70000u;
    c->r[9] = *W(0x08AD80D0u);
    c->r[7] = ARG(0) << 4;
    c->r[8] = 0x08E74104u;
    ARG(0) = c->r[7] + c->r[8];
    c->r[3] = 0x80450000u;
    c->r[8] = 0xFFFFFFFFu;
    c->r[7] = 0x80450001u;
    if (c->r[9] != 0xFFFFFFFFu) {
        c->r[2] = *W(ARG(0) + off);
        c->r[7] = 0;
        *W(c->r[5]) = c->r[2];
        c->r[5] = *W(ARG(0) + off + 4);
        *W(c->r[6]) = c->r[5];
    }
    c->r[2] = c->r[7];
}
SFA_FUNC(089EDB7C, voice_pair_0) { voice_pair(c, 0); }
SFA_FUNC(089EDBC0, voice_pair_8) { voice_pair(c, 8); }

/* The sequence slots at 0x08E74308 (129): slot n's entry, or 0 (v0 0x80540007). */
static uint32_t seq_slot(Cpu *c, uint32_t n) {
    c->r[3] = 0x08E74308u + (n << 2);
    c->r[6] = 0x80540000u;
    c->r[2] = 0x80540007u;
    if (!(n < 0x81)) return 0;
    c->r[3] = *W(c->r[3]);
    ARG(0) = 0x80540000u;
    return c->r[3];
}
/* (n): slot n's +16 + +20, at least 0. */
SFA_FUNC(089EFF40, seq_slot_sum) {
    uint32_t s = seq_slot(c, ARG(0));
    if (s) {
        c->r[11] = *W(s + 20);
        c->r[10] = *W(s + 16);
        c->r[8] = 0;
        c->r[9] = c->r[10] + c->r[11];
        c->r[2] = (uint32_t)((int32_t)c->r[9] > 0 ? (int32_t)c->r[9] : 0);
    }
}
/* (n): slot n's +44 set to -1; 0. */
SFA_FUNC(089F007C, seq_slot_44_reset) {
    uint32_t s = seq_slot(c, ARG(0));
    if (s) { c->r[8] = 0xFFFFFFFFu; *W(s + 44) = 0xFFFFFFFFu; c->r[2] = 0; }
}
/* (n, p): slot n's half +44 into *p; 0 or 0x80540007. */
SFA_FUNC(089F00C0, seq_slot_44_get) {
    uint32_t n = ARG(0);
    c->r[3] = 0x08E74308u + (n << 2);
    c->r[7] = 0x80540000u;
    c->r[2] = n < 0x81;
    c->r[6] = 0x80540007u;
    if (c->r[2] != 0) {
        c->r[3] = *W(c->r[3]);
        c->r[2] = 0x80540000u;
        if (c->r[3] != 0) {
            ARG(0) = *H(c->r[3] + 44);
            c->r[6] = 0;
            *W(c->r[5]) = ARG(0);
        }
    }
    c->r[2] = c->r[6];
}
