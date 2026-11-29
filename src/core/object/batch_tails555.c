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
void f_0881CE4C(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_0886469C(Cpu *c); void f_08864740(Cpu *c); void f_0886D678(Cpu *c); void f_0887C6E4(Cpu *c);
void f_0887E14C(Cpu *c); void f_0897EC28(Cpu *c); void f_0897ED90(Cpu *c); void f_0897EDA0(Cpu *c);
void f_0897EDDC(Cpu *c); void f_0897EDEC(Cpu *c); void f_0897EE54(Cpu *c); void f_0897EE64(Cpu *c);
void f_0897EEC0(Cpu *c); void f_0897EED0(Cpu *c); void f_08987440(Cpu *c); void f_089ADAC4(Cpu *c);
void f_089ADB90(Cpu *c); void f_089ADCB8(Cpu *c); void f_089ADD84(Cpu *c); void f_089B9C5C(Cpu *c);
void f_089B9DB8(Cpu *c); void f_089C1170(Cpu *c); void f_089C1284(Cpu *c); void f_089E11C8(Cpu *c);
void f_089E8160(Cpu *c); void f_089E917C(Cpu *c); void f_089EA70C(Cpu *c);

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


/* Tail of a palette set-up (s0 the palette buffer, s1 the first source, a0 the mode): modes 0 / 1
 * copy s1 and the 0x09335A60 / 5A20 / 5A80 / 5B40 rows, mode 2 the 5A60 / 5AC0 / 5A80 / 5AE0 /
 * 5B60 rows (0x089E11C8, 0x10 each, 0x20 for the fourth) to +0x100.. +0x280; then 0x092E0980 1,
 * 0x0881CE4C (0, 1) and the 0x0887C6E4 music 0x107; s0..s2 and ra restored. */
SFA_FUNC(088BC33C, palette_rows_copy) {
    static const uint16_t dst[5] = { 0x100, 0x120, 0x140, 0x160, 0x280 };
    static const uint8_t len[5] = { 0x10, 0x10, 0x10, 0x20, 0x10 };
    static const uint16_t src01[5] = { 0, 0x5A60, 0x5A20, 0x5A80, 0x5B40 };
    static const uint16_t src2[5] = { 0x5A60, 0x5AC0, 0x5A80, 0x5AE0, 0x5B60 };
    int32_t mode = (int32_t)ARG(0);
    c->r[5] = mode < 2;
    if (mode < 3) {
        uint32_t ra = mode < 2 ? 0x088BC368u : 0x088BC3D4u;
        for (int i = 0; i < 5; i++) {
            ARG(0) = c->r[16] + dst[i];
            c->r[5] = mode < 2 && i == 0 ? c->r[17] : 0x09330000u + (mode < 2 ? src01[i] : src2[i]);
            c->r[6] = len[i];
            c->r[31] = ra + 0x14 * i;
            f_089E11C8(c);
        }
    } else c->r[5] = 0x09330000u;
    ARG(0) = 1;
    c->r[5] = 0x092E0000u;
    *W(0x092E0980u) = 1;
    ARG(0) = 0; c->r[5] = 1; c->r[31] = 0x088BC43Cu; f_0881CE4C(c);
    ARG(0) = 0x107; c->r[31] = 0x088BC444u; f_0887C6E4(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (x): +696 0; with any round flag (gathered at 0x08B03FF8) the turn to +697 and 0x0886469C;
 * else the first of 0x0897EE54, 0x0897EDDC, 0x0897ED90, 0x0897EEC0 that holds runs its move,
 * else 0x08861848. */
SFA_FUNC(0897E858, flags_or_chain_eec0) {
    static const struct chk t[] = {
        { f_0897EE54, 0x0897E8E8u, f_0897EE64, 0x0897E8F8u }, { f_0897EDDC, 0x0897E908u, f_0897EDEC, 0x0897E918u },
        { f_0897ED90, 0x0897E928u, f_0897EDA0, 0x0897E938u }, { f_0897EEC0, 0x0897E948u, f_0897EED0, 0x0897E958u },
    };
    *B(ARG(0) + 696) = 0;
    const uint32_t f = 0x08B03FF8u;
    *B(f) = (uint8_t)S8(0x092E1228u + 13);
    *B(f) = (uint8_t)(S8(0x08E75910u + 38) | *B(f));
    *B(f) = (uint8_t)(S8(0x092E1228u + 7) | *B(f));
    *B(f) = (uint8_t)(S8(ARG(0) + 0x334 + 17) | *B(f));
    uint32_t flags = *B(f);
    uint32_t x = frame_x_in(c);
    if (flags != 0) {
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 11) = (uint8_t)c->r[5];
        call_x(c, x, f_0886469C, 0x0897E8D8u);
    } else if (!check_chain(c, x, t, 4)) call_x(c, x, f_08861848, 0x0897E968u);
    frame_x_out(c);
}

/* (x): with any round flag the turn to +697 and 0x0886469C; else the first of 0x0897EE54,
 * 0x0897ED90, 0x0897EDDC (0x0897EC28), 0x0897EEC0 that holds runs its move; else +197 on and
 * action (+77 & 0xFF) + 4. */
SFA_FUNC(0897EB08, flags_or_chain_ec28) {
    static const struct chk t[] = {
        { f_0897EE54, 0x0897EB80u, f_0897EE64, 0x0897EB90u }, { f_0897ED90, 0x0897EBA0u, f_0897EDA0, 0x0897EBB0u },
        { f_0897EDDC, 0x0897EBC0u, f_0897EC28, 0x0897EBD0u }, { f_0897EEC0, 0x0897EBE0u, f_0897EED0, 0x0897EBF0u },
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
        call_x(c, x, f_0886469C, 0x0897EB70u);
    } else if (!check_chain(c, x, t, 4)) {
        int32_t n = S8(x + 197);
        c->r[5] = (uint32_t)S8(x + 77);
        *B(x + 197) = (uint8_t)(n + 1);
        c->r[5] = ((c->r[5] & 0xFF) + 4) & 0xFFFF;
        call_x(c, x, f_0886163C, 0x0897EC18u);
    }
    frame_x_out(c);
}

/* (x): step 0 a hit (+75) launches (step 1, speeds 0xE0000 / 0 / -0x10000 / 0, action 0xA),
 * else the +77 clear and 0x08861848; step 1 a +77 steps on, then 0x0886D678; step 2 0x08987440
 * steps on when the x speed turns, then 0x0886D678; step 3 a hit runs 0x08864740, else
 * 0x08861848. */
SFA_FUNC(089856E4, launch_steps_a) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        c->r[5] = (uint32_t)S8(x + 75);
        if ((int32_t)c->r[5] < 0) {
            *B(x + 7) = 1;
            *W(x + 96) = 0xE0000;
            *W(x + 100) = 0;
            *W(x + 104) = 0xFFFF0000u;
            *W(x + 108) = 0;
            c->r[5] = 0xA;
            call_x(c, x, f_088616EC, 0x08985734u);
        } else {
            if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x08985754u); }
            call_x(c, x, f_08861848, 0x0898575Cu);
        }
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 77);
        if (c->r[5] != 0) *B(x + 7) = 2;
        call_x(c, x, f_0886D678, 0x08985784u);
    } else if (s == 2) {
        c->r[5] = 3;
        call_x(c, x, f_08987440, 0x0898579Cu);
        if ((int32_t)*W(x + 96) < 0) *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        call_x(c, x, f_0886D678, 0x089857BCu);
    } else if (s == 3) {
        if (S8(x + 75) < 0) call_x(c, x, f_08864740, 0x089857E0u);
        else call_x(c, x, f_08861848, 0x089857F0u);
    }
    frame_x_out(c);
}

/* (x): 0x08861848 and a fall (x by +96 toward the facing +11, +20 by +100, the speeds by
 * +104 / +108); above the floor +132 the 1P side runs 0x089ADB90 and 0x089ADD84, the 2P side
 * 0x089ADAC4 and 0x089ADCB8; landing sets the step 4 on the floor (+73 0, +696 / +235 1, +104
 * from the 0x08AA2C48 table by +194) with action +194 + 0x32. */
SFA_FUNC(089AD9C0, fall_land_32) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08861848, 0x089AD9D4u);
    uint32_t vx = *W(x + 96), px = *W(x + 16);
    int32_t floor = S16(x + 132);
    px = *B(x + 11) != 0 ? px + vx : px + (0 - vx);
    uint32_t y = *W(x + 20), vy = *W(x + 100), ax = *W(x + 104);
    *W(x + 16) = px;
    *W(x + 20) = y + vy;
    *W(x + 96) = vx + ax;
    uint32_t ay = *W(x + 108);
    int32_t y16 = S16(x + 22);
    *W(x + 100) = vy + ay;
    if (floor < y16) {
        if (S8(x + 373) == 0) {
            call_x(c, x, f_089ADB90, 0x089ADA94u);
            call_x(c, x, f_089ADD84, 0x089ADA9Cu);
        } else {
            call_x(c, x, f_089ADAC4, 0x089ADAACu);
            call_x(c, x, f_089ADCB8, 0x089ADAB4u);
        }
    } else {
        *B(x + 7) = 4;
        int32_t k = S8(x + 194);
        *B(x + 73) = 0;
        *H(x + 22) = (uint16_t)floor;
        *B(x + 696) = 1;
        *W(x + 104) = *W(0x08AA2C48u + ((uint32_t)k << 2));
        *B(x + 235) = 1;
        c->r[5] = ((uint32_t)k + 0x32) & 0xFFFF;
        call_x(c, x, f_088616EC, 0x089ADA78u);
    }
    frame_x_out(c);
}

/* The special-move code +490 split into +236 (strength), +193 and +194 as the input reader
 * packs it (the byte stores in the original's order). */
static void special_code_split(uint32_t x) {
    int32_t r4 = S16(x + 490) >> 3;
    int32_t r5 = (int16_t)r4;
    *B(x + 236) = (uint8_t)r4;
    r4 = r5 >> 6;
    r5 = S8(x + 236) & 0x7E;
    int32_t r6 = (int32_t)((uint32_t)r4 << 16);
    *B(x + 236) = (uint8_t)r5;
    *B(x + 193) = (uint8_t)r4;
    r4 = S8(x + 236);
    r6 >>= 16;
    r5 = S8(x + 193);
    r4 >>= 1;
    r6 >>= 3;
    *B(x + 236) = (uint8_t)r4;
    r5 &= 2;
    *B(x + 194) = (uint8_t)r6;
    *B(x + 193) = (uint8_t)r5;
    r4 = S8(x + 194) & 0xE;
    r5 = S8(x + 193) >> 1;
    *B(x + 194) = (uint8_t)r4;
    *B(x + 193) = (uint8_t)r5;
    *B(x + 194) = (uint8_t)(S8(x + 194) >> 1);
}
/* (x): with +73 the special-move code split; when `check` takes it the move starts (steps 1, 0,
 * 8 for strength `strong` else 7, 0; +235 1) and `start` runs. */
static void special_start(Cpu *c, void (*check)(Cpu *), uint32_t ra_check, int32_t strong,
                          void (*start)(Cpu *), uint32_t ra_start) {
    uint32_t x = frame_x_in(c);
    if (S8(x + 73) != 0) {
        special_code_split(x);
        c->r[5] = (uint32_t)S8(x + 194);
        call_x(c, x, check, ra_check);
        if (c->r[2] != 0) {
            c->r[5] = (uint32_t)S8(x + 236);
            c->r[6] = (uint32_t)strong;
            *B(x + 4) = 1;
            *B(x + 5) = 0;
            *B(x + 6) = S8(x + 236) == strong ? 8 : 7;
            *B(x + 7) = 0;
            *B(x + 235) = 1;
            call_x(c, x, start, ra_start);
        }
    }
    frame_x_out(c);
}
SFA_FUNC(089B9114, special_start_6) { special_start(c, f_089B9C5C, 0x089B91A8u, 6, f_089B9DB8, 0x089B91FCu); }
SFA_FUNC(089C07BC, special_start_9) { special_start(c, f_089C1170, 0x089C0850u, 9, f_089C1284, 0x089C08A4u); }

/* (type, u, v, uedge, vedge, indices, vertices): the spline surface 0x089E917C on the list
 * context, then 0x089EA70C, in a 0x10 frame (s0, ra) popped by 0x089E8160. */
SFA_FUNC(089E8108, list_spline_call) {
    c->r[3] = 0x08E70000u;
    c->r[12] = *W(0x08E69348u);
    c->r[29] -= 0x10;
    c->r[13] = c->r[5];
    c->r[14] = c->r[6];
    c->r[15] = c->r[7];
    c->r[24] = c->r[9];
    c->r[2] = ARG(0);
    *W(c->r[29]) = c->r[16];
    c->r[16] = c->r[8];
    c->r[11] = c->r[10];
    c->r[9] = c->r[16];
    ARG(0) = c->r[12];
    c->r[5] = c->r[2];
    c->r[6] = c->r[13];
    c->r[7] = c->r[14];
    c->r[8] = c->r[15];
    *W(c->r[29] + 4) = c->r[31];
    c->r[10] = c->r[24];
    c->r[31] = 0x089E8158u; f_089E917C(c);
    c->r[31] = 0x089E8160u; f_089EA70C(c);
    f_089E8160(c);
}
