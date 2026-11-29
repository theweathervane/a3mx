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
void f_08815074(Cpu *c); void f_0881781C(Cpu *c); void f_08821330(Cpu *c); void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c); void f_08821F9C(Cpu *c); void f_0883D44C(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_08864740(Cpu *c); void f_0886DC78(Cpu *c); void f_0886E2C8(Cpu *c);
void f_0886E3CC(Cpu *c); void f_0887E14C(Cpu *c); void f_08882E94(Cpu *c); void f_08883968(Cpu *c);
void f_0892E358(Cpu *c); void f_08937C84(Cpu *c); void f_08937DF0(Cpu *c); void f_08958450(Cpu *c);
void f_0895A644(Cpu *c); void f_0895A684(Cpu *c); void f_0895A6D0(Cpu *c); void f_089823D4(Cpu *c);
void f_089B298C(Cpu *c); void f_089B2A18(Cpu *c); void f_089E0B64(Cpu *c); void f_089EAF18(Cpu *c);
void f_089EB328(Cpu *c); void f_089EB334(Cpu *c); void f_089ED40C(Cpu *c); void f_089EEDEC(Cpu *c);
void f_089EF228(Cpu *c); void f_089EFE9C(Cpu *c); void f_089F0E28(Cpu *c);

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

/* (m): the menu's leave: 0x08821F9C, 0x08815074, 0x0881781C, the 0x089E0B64 fade (0xFF000080,
 * 0xFF000080, 0xFF000010), the 0x08E75910 page +8 on, the 0x092E88A0 window at (0, -0x38),
 * then 0x0883D44C. */
SFA_FUNC(0883D3D0, menu_leave_fade) {
    uint32_t m = frame_x_in(c);
    c->r[31] = 0x0883D3E4u; f_08821F9C(c);
    c->r[31] = 0x0883D3ECu; f_08815074(c);
    c->r[31] = 0x0883D3F4u; f_0881781C(c);
    ARG(0) = 0xFF000080u; c->r[5] = 0xFF000080u; c->r[6] = 0xFF000010u;
    c->r[31] = 0x0883D40Cu; f_089E0B64(c);
    c->r[5] = 0x08E75910u;
    *H(c->r[5] + 8) = (uint16_t)(*H(c->r[5] + 8) + 1);
    ARG(0) = 0x092E88A0u;
    c->r[5] = 0xFFFFFFC8u;
    *H(ARG(0) + 18) = 0;
    *H(ARG(0) + 22) = 0xFFC8;
    call_x(c, m, f_0883D44C, 0x0883D43Cu);
    frame_x_out(c);
}

/* (x): 0x08883968, then 0x08882E94. */
SFA_FUNC(08882E68, effect_then_near_pick) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08883968, 0x08882E7Cu);
    call_x(c, x, f_08882E94, 0x08882E84u);
    frame_x_out(c);
}

/* (x): step 0 steps on (+696 cleared, 0x0887E14C, action 0x1C); step 1 a hit (+75) runs
 * 0x08864740, else 0x08861848. */
SFA_FUNC(0891B544, step01_hit) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        *B(x + 7) = 1;
        *B(x + 696) = 0;
        call_x(c, x, f_0887E14C, 0x0891B574u);
        c->r[5] = 0x1C;
        call_x(c, x, f_088616EC, 0x0891B580u);
    } else if (s == 1) {
        if (S8(x + 75) < 0) call_x(c, x, f_08864740, 0x0891B5B4u);
        else call_x(c, x, f_08861848, 0x0891B5A4u);
    }
    frame_x_out(c);
}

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
SFA_FUNC(089230BC, timer83_land_a) { timer83_land(c, 0x08923110u, 0x08923124u); }
SFA_FUNC(089383E4, timer83_land_b) { timer83_land(c, 0x08938438u, 0x0893844Cu); }
SFA_FUNC(0893E89C, timer83_land_c) { timer83_land(c, 0x0893E8F0u, 0x0893E904u); }

/* (x): the +82 timer down; at 0 the landing (+73) and 0x0886DC78, else 0x08861848. */
SFA_FUNC(08943B88, timer82_land_y) {
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[6];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    int done = c->r[5] == 0;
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
    ra20_pick(c, done, f_08861848, 0x08943BC4u, f_0886DC78, 0x08943BECu);
}

/* (x): with +197 the +622 count down (0x0892E358 past 0, else 0x08861848); without it +197 1,
 * +622 0x3C and action 0x20. */
SFA_FUNC(0892DC84, count622_or_start) {
    c->r[5] = (uint32_t)S8(ARG(0) + 197);
    if (c->r[5] == 0) {
        c->r[5] = 1;
        c->r[6] = 0x3C;
        *B(ARG(0) + 197) = 1;
        *B(ARG(0) + 622) = 0x3C;
        c->r[5] = 0x20;
        ra20_pick(c, 0, f_088616EC, 0x0892DCF0u, f_088616EC, 0x0892DCF0u);
        return;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 622) - 1;
    *B(ARG(0) + 622) = (uint8_t)c->r[5];
    int past = (int8_t)c->r[5] < 0;
    ra20_pick(c, !past, f_0892E358, 0x0892DCBCu, f_08861848, 0x0892DCD0u);
}

/* (x): the byte timer +83 down; past 0 0x08937C84 (2), else 0x08861848 and 0x08937DF0; then
 * 0x0886E3CC (8, 4). */
SFA_FUNC(08937C10, timer83_side2) {
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]);
    uint32_t x = frame_x_in(c);
    ARG(0) = c->r[6] - 1;
    *B(c->r[5]) = (uint8_t)ARG(0);
    if ((int8_t)ARG(0) < 0) {
        ARG(0) = x; c->r[5] = 2;
        c->r[31] = 0x08937C4Cu; f_08937C84(c);
    } else {
        call_x(c, x, f_08861848, 0x08937C5Cu);
        call_x(c, x, f_08937DF0, 0x08937C64u);
    }
    ARG(0) = x; c->r[5] = 8; c->r[6] = 4;
    c->r[31] = 0x08937C74u; f_0886E3CC(c);
    frame_x_out(c);
}

/* (x): on the 1P side (+373 clear) x drifts: +16 by the speed +96 when +752 has 0x2, or by
 * -+96 with 0x1 (each mirrored when the facing +11 is clear); then 0x08958450. */
SFA_FUNC(089583D8, drift_by_752) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    uint32_t x = ARG(0);
    if (S8(x + 373) == 0) {
        uint32_t h = *H(x + 752);
        c->r[5] = h;
        c->r[7] = h & 2;
        c->r[6] = *W(x + 96);
        int move = 1;
        if (c->r[7] == 0) {
            c->r[5] = h & 1;
            if (c->r[5] == 0) move = 0;
            else c->r[6] = 0 - c->r[6];
        }
        if (move) {
            c->r[5] = *B(x + 11);
            if (c->r[5] == 0) c->r[6] = 0 - c->r[6];
            c->r[5] = *W(x + 16) + c->r[6];
            *W(x + 16) = c->r[5];
        } else {
            c->r[31] = 0x08958418u; f_08958450(c);
            c->r[31] = *W(c->r[29] + 16);
            c->r[29] += 0x20;
            return;
        }
    }
    c->r[31] = 0x08958444u; f_08958450(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): 0x0895A684; on reaching the floor (+132 at +22 or below) the step on with +22 kept, +20,
 * +73 and +262 cleared; without a +77 then 0x08861848. */
SFA_FUNC(089592FC, land_on_floor) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0895A684, 0x08959310u);
    uint32_t y = (uint32_t)S16(x + 132);
    if (!((int32_t)(y & 0xFFFF) < (int32_t)(*H(x + 22)))) {
        uint32_t s = *B(x + 7);
        *H(x + 22) = (uint16_t)y;
        *B(x + 7) = (uint8_t)(s + 1);
        *H(x + 20) = 0;
        *B(x + 73) = 0;
        *B(x + 262) = 0;
    }
    if (S8(x + 77) == 0) call_x(c, x, f_08861848, 0x0895935Cu);
    frame_x_out(c);
}

/* (x): 0x0886E2C8 for a +123 count, 0x0895A6D0, 0x0895A644; a turned x speed (+96 negative)
 * steps on with +260 and +262 cleared; without a +77 then 0x08861848. */
SFA_FUNC(08959530, count123_turn_step) {
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] > 0) call_x(c, x, f_0886E2C8, 0x08959550u);
    call_x(c, x, f_0895A6D0, 0x08959558u);
    call_x(c, x, f_0895A644, 0x08959560u);
    if ((int32_t)*W(x + 96) < 0) {
        uint32_t s = *B(x + 7);
        *B(x + 260) = 0;
        *B(x + 7) = (uint8_t)(s + 1);
        *B(x + 262) = 0;
    }
    if (S8(x + 77) == 0) call_x(c, x, f_08861848, 0x08959594u);
    frame_x_out(c);
}

SFA_FUNC(089599E8, timer83_land_d) { timer83_land(c, 0x08959A3Cu, 0x08959A50u); }
SFA_FUNC(0896D124, timer83_land_e) { timer83_land(c, 0x0896D178u, 0x0896D18Cu); }

/* (x): 0x089823D4; out of range of the owner's (+88) 0x08821330 target (+18 apart, +0x50,
 * 544 or more) the part +4 on; then 0x088219B0 and 0x088215C4. */
SFA_FUNC(0898231C, owner_range_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(x + 88);
    c->r[31] = 0x08982338u; f_089823D4(c);
    call_x(c, c->r[17], f_08821330, 0x08982340u);
    uint32_t d = ((((uint32_t)(S16(x + 18) - S16(c->r[2] + 18))) & 0xFFFF) + 0x50) & 0xFFFF;
    if (!((int32_t)d < 544)) *B(x + 4) = (uint8_t)(*B(x + 4) + 1);
    call_x(c, x, f_088219B0, 0x08982378u);
    call_x(c, x, f_088215C4, 0x08982380u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): 0x0886E2C8 for a +123 count, 0x089B2A18, 0x089B298C; a turned x speed (+96 negative)
 * steps on with +260 and +262 cleared; without a +77 then 0x08861848. */
SFA_FUNC(089B1884, count123_turn_step_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 123);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] > 0) call_x(c, x, f_0886E2C8, 0x089B18A4u);
    call_x(c, x, f_089B2A18, 0x089B18ACu);
    call_x(c, x, f_089B298C, 0x089B18B4u);
    if ((int32_t)*W(x + 96) < 0) {
        uint32_t s = *B(x + 7);
        *B(x + 260) = 0;
        *B(x + 7) = (uint8_t)(s + 1);
        *B(x + 262) = 0;
    }
    if (S8(x + 77) == 0) call_x(c, x, f_08861848, 0x089B18E8u);
    frame_x_out(c);
}

/* (ctx, mode): the 0x37 command at the context's position: 0x37000002 for mode 0, 0x37000001
 * for 2, 0x37000000 for 4, none otherwise. */
SFA_FUNC(089EA10C, list_cmd_37) {
    c->r[2] = 0x37000000u;
    uint32_t m = c->r[5], word;
    if (m == 2) word = 0x37000001u;
    else if ((int32_t)m >= 3) { if (m != 4) return; word = 0x37000000u; }
    else { if (m != 0) return; word = 0x37000002u; }
    uint32_t p = *W(ARG(0) + 8);
    *W(p) = word;
    *W(ARG(0) + 8) = p + 4;
}

/* Tails of the channel steps: (v1 + (t3 >> 27)) >> 5, or 0, into *a1; on through 0x089EAF18. */
SFA_FUNC(089EAF80, channel_steps_store) {
    c->r[10] = c->r[11] >> 27;
    c->r[9] = c->r[3] + c->r[10];
    c->r[8] = (uint32_t)((int32_t)c->r[9] >> 5);
    *W(c->r[5]) = c->r[8];
    f_089EAF18(c);
}
SFA_FUNC(089EAF94, channel_steps_zero) {
    *W(c->r[5]) = 0;
    f_089EAF18(c);
}

/* (ch, p): channel ch's played length (+4 less +32; 0 when free or stopped by +24's 0x400) into
 * *p: 0, 0x80440005 or 0x8044000C. */
SFA_FUNC(089EB058, channel_played_get) {
    uint32_t r = 0x80440005u;
    if (ARG(0) < 8) {
        r = 0x8044000Cu;
        if (c->r[5] != 0) {
            int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            uint32_t e = c->lo + 0x08E72AE4u;
            if (*W(e + 28) == 0 || (*W(e + 24) & 0x400)) *W(c->r[5]) = 0;
            else *W(c->r[5]) = *W(e + 4) - *W(e + 32);
            r = 0;
        }
    }
    c->r[3] = r;
    c->r[2] = r;
}

/* Tail of the channel take (a0 the channel, t0 the table): a free channel is taken through
 * 0x089EB334; a taken one sets its 0x08E72D44 twin (+8 a1, +12 a2, taken, the rest cleared) and
 * its own +24's 0x110000; then 0 (0x089EB328). */
SFA_FUNC(089EB2D0, channel_take_twin) {
    c->r[9] = 0x4C;
    int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[25] = 0x08E70000u;
    ARG(0) = 0x08E72D44u;
    c->r[24] = c->lo;
    c->r[7] = c->r[24] + c->r[8];
    c->r[15] = *W(c->r[7] + 28);
    c->r[8] = c->r[24] + ARG(0);
    if (c->r[15] == 0) { f_089EB334(c); return; }
    uint32_t t = c->r[8], e = c->r[7];
    c->r[10] = *W(e + 24);
    c->r[2] = 0x110000;
    c->r[11] = 1;
    *W(t + 8) = c->r[5];
    c->r[5] = c->r[10] | 0x110000;
    *W(t + 28) = 1;
    *W(t + 12) = c->r[6];
    *W(t + 44) = 0;
    *W(e + 24) = c->r[5];
    *W(t + 32) = 0;
    *W(t + 48) = 0;
    *W(t + 52) = 0;
    *W(t + 40) = 0;
    f_089EB328(c);
}

/* Tail of the voice start (s0, s1 the voice data): 0x089EFE9C (s0), 0x089F0E28 (s1); with that
 * done the voice tables cleared (0x08E73E80, 128 words; 0x08E74084, 32 words of 0x7F), s1 kept at
 * 0x08E74080 and the voice state 0x08AD80D0 0; the end 0x089ED40C returns 0 or the error. */
SFA_FUNC(089ED424, voice_tables_reset) {
    ARG(0) = c->r[16]; c->r[31] = 0x089ED42Cu; f_089EFE9C(c);
    ARG(0) = c->r[17]; c->r[31] = 0x089ED434u; f_089F0E28(c);
    c->r[3] = c->r[2];
    if (c->r[2] != 0) { f_089ED40C(c); return; }
    c->r[2] = 0x08E73E80u;
    for (c->r[3] = 0x7F; ; ) {
        c->r[3] -= 1;
        *W(c->r[2]) = 0;
        c->r[2] += 4;
        if ((int32_t)c->r[3] < 0) break;
    }
    c->r[2] = 0x08E74084u;
    ARG(0) = 0x7F;
    for (c->r[3] = 0x1F; ; ) {
        c->r[3] -= 1;
        *W(c->r[2]) = 0x7F;
        c->r[2] += 4;
        if ((int32_t)c->r[3] < 0) break;
    }
    c->r[5] = 0x08E70000u;
    ARG(0) = 0x08AE0000u;
    *W(0x08E74080u) = c->r[17];
    c->r[3] = 0;
    *W(0x08AD80D0u) = 0;
    f_089ED40C(c);
}

/* Tail of the pitch to note (a0 the bank, t2 the note, a2 the pitch): the ratio a2 << 15 /
 * (a0 - 0x7F2C)[t2] searched down the 128-entry 0x08AD80EC table; on into 0x089EEDEC with the step
 * a1 where it fits. */
SFA_FUNC(089EED98, pitch_note_search) {
    c->r[14] = ARG(0) - 0x7F2C;
    c->r[13] = c->r[10] << 1;
    c->r[7] = c->r[13] + c->r[14];
    c->r[8] = *H(c->r[7]);
    c->r[2] = c->r[6] << 15;
    ARG(0) = 0x08AE0000u;
    DIVU(c, c->r[2], c->r[8]);
    c->r[3] = 0x08AD80ECu;
    if (c->r[8] == 0) rt_break(c, 0x089EEDBCu);
    c->r[7] = 0x7F;
    c->r[8] = c->r[3] + 0xFE;
    c->r[6] = c->lo;
    c->r[3] = c->r[6] & 0xFFFF;
    c->r[24] = *H(c->r[8]);
    for (;;) {
        c->r[15] = c->r[3] < c->r[24];
        c->r[8] -= 2;
        if (c->r[15] == 0) { c->r[5] = c->r[7] & 0xFFFF; break; }
        c->r[7] -= 1;
        if ((int32_t)c->r[7] < 0) break;
        c->r[24] = *H(c->r[8]);
    }
    f_089EEDEC(c);
}

/* (n, k, p): sequence slot n's track k (under 16) +72 word into *p (0 for a bad slot): 0,
 * 0x80450001 (no sequence state at 0x08E74304), 0x80540007 or 0x8054000A; on through
 * 0x089EF228. */
SFA_FUNC(089EF1CC, seq_track_word72) {
    c->r[7] = 0x08E70000u;
    c->r[8] = *W(0x08E74304u);
    c->r[3] = 0x80450000u;
    c->r[2] = ARG(0) < 0x80;
    c->r[7] = 0x80450001u;
    if (c->r[8] != 0) {
        c->r[8] = 0x80540000u;
        c->r[7] = 0x80540007u;
        int bad = c->r[2] == 0;
        c->r[8] = c->r[5] < 16;
        if (bad) { *W(c->r[6]) = 0; f_089EF228(c); return; }
        c->r[11] = 0x08E70000u;
        c->r[10] = ARG(0) << 2;
        c->r[9] = 0x08E74308u;
        ARG(0) = 0x80540000u;
        c->r[2] = c->r[10] + c->r[9];
        c->r[5] <<= 4;
        c->r[7] = 0x8054000Au;
        if (c->r[8] != 0) {
            c->r[13] = *W(c->r[2]);
            c->r[7] = 0;
            c->r[12] = c->r[5] + c->r[13];
            c->r[5] = *W(c->r[12] + 72);
            *W(c->r[6]) = c->r[5];
        }
    }
    f_089EF228(c);
}
