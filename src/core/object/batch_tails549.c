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
void f_08821044(Cpu *c); void f_08821368(Cpu *c); void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c);
void f_0883A754(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_08862004(Cpu *c); void f_0886B68C(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c); void f_0887E14C(Cpu *c); void f_088D2B0C(Cpu *c); void f_088D2B3C(Cpu *c);
void f_088D64A4(Cpu *c); void f_088DD08C(Cpu *c); void f_088DD124(Cpu *c); void f_0891244C(Cpu *c);
void f_089125F8(Cpu *c); void f_08926068(Cpu *c); void f_0892CD1C(Cpu *c); void f_0892D110(Cpu *c);
void f_0892DF2C(Cpu *c); void f_0892DF48(Cpu *c); void f_0892DFDC(Cpu *c); void f_0892E028(Cpu *c);
void f_0892E034(Cpu *c); void f_0892E0B4(Cpu *c); void f_0892E170(Cpu *c); void f_0892E17C(Cpu *c);
void f_0892E198(Cpu *c); void f_0892E1E4(Cpu *c); void f_0892E1F0(Cpu *c); void f_0892E254(Cpu *c);
void f_0892E260(Cpu *c); void f_0892E358(Cpu *c); void f_0892E46C(Cpu *c); void f_08942564(Cpu *c);
void f_089425C8(Cpu *c); void f_08942614(Cpu *c); void f_0894266C(Cpu *c); void f_089426C0(Cpu *c);
void f_08958814(Cpu *c); void f_089B0B48(Cpu *c); void f_089D8424(Cpu *c); void f_089D84D8(Cpu *c);
void f_089EAB30(Cpu *c); void f_089F3430(Cpu *c);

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

/* (round, data): mode 3 (+114) of the round runs 0x0883A754; else the data's fighter (+112)
 * side picks 0x088D2B3C or 0x088D2B0C (by +337's 0x2 when the data's +56 is 3, else by +373). */
SFA_FUNC(08838558, round_side_call) {
    c->r[29] -= 0x20;
    uint32_t a = ARG(0), b = c->r[5];
    c->r[7] = b;
    c->r[8] = (uint32_t)S8(a + 114);
    c->r[5] = a;
    c->r[6] = 3;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = b;
    void (*fn)(Cpu *);
    uint32_t ra;
    if (c->r[8] == 3) { fn = f_0883A754; ra = 0x08838588u; }
    else {
        c->r[8] = 3;
        c->r[9] = (uint32_t)S16(b + 56);
        c->r[6] = *W(b + 112);
        int left;
        if (c->r[9] == 3) {
            left = (S8(c->r[6] + 337) & 2) != 0;
            if (left) { fn = f_088D2B3C; ra = 0x088385DCu; } else { fn = f_088D2B0C; ra = 0x088385C4u; }
        } else {
            left = S8(c->r[6] + 373) != 0;
            if (left) { fn = f_088D2B3C; ra = 0x0883861Cu; } else { fn = f_088D2B0C; ra = 0x08838604u; }
        }
    }
    ARG(0) = a; c->r[5] = b; c->r[6] = b;
    c->r[31] = ra; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a, d): unless a or 0x088DD124 is set, the record d's slots (+76 the last, raising the
 * 0x09523980 +54 high mark) handed to 0x088DD08C from the last down, then 0x089F3430
 * (0x09523C00, d, 9) and 0x088D64A4 (0x09523980, 0x08E75910). A 0x30 frame. */
SFA_FUNC(088E4160, record_slots_store) {
    c->r[29] -= 0x30;
    for (int k = 0; k < 4; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) == 0) {
        c->r[31] = 0x088E4188u; f_088DD124(c);
        c->r[19] = 0x09520000u;
        if (c->r[2] == 0) {
            uint32_t d = c->r[16];
            c->r[18] = *B(d + 76);
            c->r[19] = 0x09523980u;
            if ((int32_t)*B(c->r[19] + 54) < (int32_t)c->r[18]) *B(c->r[19] + 54) = (uint8_t)c->r[18];
            if ((int32_t)c->r[18] >= 0) {
                c->r[17] = d + (c->r[18] << 3) + 0xC;
                do {
                    ARG(0) = c->r[17]; c->r[5] = c->r[18];
                    c->r[31] = 0x088E41C8u; f_088DD08C(c);
                    c->r[18] -= 1;
                    c->r[17] -= 8;
                } while ((int32_t)c->r[18] >= 0);
            }
            ARG(0) = 0x09523C00u; c->r[5] = d; c->r[6] = 9;
            c->r[31] = 0x088E41E8u; f_089F3430(c);
            ARG(0) = c->r[19]; c->r[5] = 0x08E75910u;
            c->r[31] = 0x088E41F8u; f_088D64A4(c);
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (x): a negative +77 runs 0x0891244C; else the +1 sub-step from +77 (0x089125F8, 0x0886DDCC),
 * a +76 first running 0x0886B68C (x, +76), both fighters' 0x0886E3CC (9, 0xA), +76 0 and +82 5. */
SFA_FUNC(08912370, flag77_substep) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    int32_t f = S8(x + 77);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(x + 92);
    if (f & 0x80) call_x(c, x, f_0891244C, 0x0891239Cu);
    else if (f == 0 || S8(x + 76) == 0) {
        *B(x + 1) = (uint8_t)f;
        uint32_t base = f == 0 ? 0x089123B8u : 0x089123DCu;
        call_x(c, x, f_089125F8, base);
        call_x(c, x, f_0886DDCC, base + 8);
    } else {
        c->r[5] = (uint32_t)S8(x + 76);
        call_x(c, x, f_0886B68C, 0x089123F4u);
        c->r[5] = 9; c->r[6] = 0xA;
        call_x(c, x, f_0886E3CC, 0x08912404u);
        c->r[5] = 9; c->r[6] = 0xA;
        call_x(c, c->r[17], f_0886E3CC, 0x08912414u);
        *B(x + 76) = 0;
        c->r[5] = (uint32_t)S8(x + 77);
        *H(x + 82) = 5;
        *B(x + 1) = (uint8_t)c->r[5];
        call_x(c, x, f_089125F8, 0x08912430u);
        call_x(c, x, f_0886DDCC, 0x08912438u);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): without +386 0x08926068; with it a thrown start (steps 1, 0, 7, 0, +236 8, facing +697,
 * +235 1, +194 2, +262 1, +696 0, +127 0, +573 0x11, the thrower's +127 0xD), 0x0887E14C, +777 1
 * and action 0x1A. */
SFA_FUNC(08925FB8, thrown_start_1a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    c->r[5] = (uint32_t)S8(x + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    uint32_t t = *W(x + 92);
    if (c->r[5] == 0) call_x(c, x, f_08926068, 0x08925FE0u);
    else {
        *B(x + 4) = 1;
        *B(x + 5) = 0;
        *B(x + 6) = 7;
        *B(x + 7) = 0;
        c->r[6] = (uint32_t)S8(x + 697);
        *B(x + 236) = 8;
        c->r[17] = 1;
        *B(x + 11) = (uint8_t)c->r[6];
        *B(x + 235) = 1;
        *B(x + 194) = 2;
        *B(x + 262) = 1;
        *B(x + 696) = 0;
        *B(x + 127) = 0;
        *B(x + 573) = 0x11;
        *B(t + 127) = 0xD;
        call_x(c, x, f_0887E14C, 0x08926044u);
        *B(x + 777) = 1;
        c->r[5] = 0x1A;
        call_x(c, x, f_088616EC, 0x08926054u);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): +696 cleared; the first of 0x0892CD1C, 0x0892E17C, 0x0892E254, 0x0892E1E4, 0x0892E028,
 * 0x0892DF2C that holds runs its move, else 0x08861848. */
SFA_FUNC(0892CE28, checks_chain_d) {
    static const struct chk t[] = {
        { f_0892CD1C, 0x0892CE40u, f_0892E46C, 0x0892CE50u }, { f_0892E17C, 0x0892CE60u, f_0892E198, 0x0892CE70u },
        { f_0892E254, 0x0892CE80u, f_0892E260, 0x0892CE90u }, { f_0892E1E4, 0x0892CEA0u, f_0892E1F0, 0x0892CEB0u },
        { f_0892E028, 0x0892CEC0u, f_0892E034, 0x0892CED0u }, { f_0892DF2C, 0x0892CEE0u, f_0892DF48, 0x0892CEF0u },
    };
    uint32_t x = frame_x_in(c);
    *B(x + 696) = 0;
    if (!check_chain(c, x, t, 6)) call_x(c, x, f_08861848, 0x0892CF00u);
    frame_x_out(c);
}

/* (x): the first of 0x0892CD1C, 0x0892E254, 0x0892E028, 0x0892E1E4, 0x0892DF2C that holds runs
 * its move; else +197 on and action (+77 & 0xFF) + 4. */
SFA_FUNC(0892D034, checks_chain_e) {
    static const struct chk t[] = {
        { f_0892CD1C, 0x0892D048u, f_0892E46C, 0x0892D058u }, { f_0892E254, 0x0892D068u, f_0892E260, 0x0892D078u },
        { f_0892E028, 0x0892D088u, f_0892E034, 0x0892D098u }, { f_0892E1E4, 0x0892D0A8u, f_0892D110, 0x0892D0B8u },
        { f_0892DF2C, 0x0892D0C8u, f_0892DF48, 0x0892D0D8u },
    };
    uint32_t x = frame_x_in(c);
    if (!check_chain(c, x, t, 5)) {
        int32_t n = S8(x + 197);
        c->r[5] = (uint32_t)S8(x + 77);
        *B(x + 197) = (uint8_t)(n + 1);
        c->r[5] = ((c->r[5] & 0xFF) + 4) & 0xFFFF;
        call_x(c, x, f_0886163C, 0x0892D100u);
    }
    frame_x_out(c);
}

/* (x): the first of 0x0892CD1C, 0x0892E254, 0x0892E028, 0x0892E1E4 that holds runs its move;
 * else 0x0892E358 unless 0x0892E170; then 0x0892E17C's 0x0892E198, or 0x0892DFDC and
 * 0x08861848. */
SFA_FUNC(0892D2A0, checks_chain_f) {
    static const struct chk t[] = {
        { f_0892CD1C, 0x0892D2B4u, f_0892E46C, 0x0892D2C4u }, { f_0892E254, 0x0892D2D4u, f_0892E260, 0x0892D2E4u },
        { f_0892E028, 0x0892D2F4u, f_0892E034, 0x0892D304u }, { f_0892E1E4, 0x0892D314u, f_0892E1F0, 0x0892D324u },
    };
    uint32_t x = frame_x_in(c);
    if (!check_chain(c, x, t, 4)) {
        call_x(c, x, f_0892E170, 0x0892D334u);
        if (c->r[2] == 0) call_x(c, x, f_0892E358, 0x0892D344u);
        else {
            call_x(c, x, f_0892E17C, 0x0892D354u);
            if (c->r[2] != 0) call_x(c, x, f_0892E198, 0x0892D364u);
            else {
                call_x(c, x, f_0892DFDC, 0x0892D374u);
                call_x(c, x, f_08861848, 0x0892D37Cu);
            }
        }
    }
    frame_x_out(c);
}

/* (x): a rise (0x08862004 with +100 negative) lands: +235 / +73 cleared, +20 the floor +132,
 * 0x0887C614, then 0x0892E254's 0x0892E260, 0x0892E17C's 0x0892E198, or +197 on with action 0x11;
 * otherwise 0x0892E254's 0x0892E0B4, else 0x08861848. */
SFA_FUNC(0892D43C, rise_land_checks) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_08862004, 0x0892D450u);
    if (c->r[2] != 0 && (int32_t)*W(x + 100) < 0) {
        int32_t floor = S16(x + 132);
        *B(x + 235) = 0;
        *W(x + 20) = (uint32_t)floor << 16;
        *B(x + 73) = 0;
        call_x(c, x, f_0887C614, 0x0892D4ACu);
        call_x(c, x, f_0892E254, 0x0892D4B4u);
        if (c->r[2] != 0) call_x(c, x, f_0892E260, 0x0892D4C4u);
        else {
            call_x(c, x, f_0892E17C, 0x0892D4D4u);
            if (c->r[2] != 0) call_x(c, x, f_0892E198, 0x0892D4E4u);
            else {
                c->r[5] = (uint32_t)S8(x + 197) + 1;
                *B(x + 197) = (uint8_t)c->r[5];
                c->r[5] = 0x11;
                call_x(c, x, f_0886163C, 0x0892D500u);
            }
        }
    } else {
        call_x(c, x, f_0892E254, 0x0892D46Cu);
        if (c->r[2] != 0) call_x(c, x, f_0892E0B4, 0x0892D47Cu);
        else call_x(c, x, f_08861848, 0x0892D48Cu);
    }
    frame_x_out(c);
}

/* (x): the next move by checks: 0x089426C0 steps 1, 3, 0, 0; 0x0894266C or 0x089425C8 steps 1,
 * 1, 0, 0 with a 0x08821368 wait (& 0x3C) at +82; 0x08942614 steps 1, 2, 0, 0 with the same wait;
 * else 0x08942564 and 0x088219B0. */
SFA_FUNC(089420BC, next_move_checks) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_089426C0, 0x089420D0u);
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
    call_x(c, x, f_0894266C, 0x089420F8u);
    int pick = c->r[2] != 0;
    if (!pick) { call_x(c, x, f_089425C8, 0x08942108u); pick = c->r[2] != 0; }
    if (pick) {
        *B(x + 4) = 1;
        *B(x + 5) = 1;
        *B(x + 6) = 0;
        *B(x + 7) = 0;
        c->r[31] = 0x08942128u; f_08821368(c);
        ARG(0) = c->r[2] & 0x3C;
        *H(x + 82) = (uint16_t)ARG(0);
        frame_x_out(c);
        return;
    }
    call_x(c, x, f_08942614, 0x0894213Cu);
    ARG(0) = 1;
    if (c->r[2] != 0) {
        c->r[5] = 2;
        *B(x + 4) = 1;
        *B(x + 5) = 2;
        *B(x + 6) = 0;
        *B(x + 7) = 0;
        c->r[31] = 0x0894215Cu; f_08821368(c);
        ARG(0) = c->r[2] & 0x3C;
        *H(x + 82) = (uint16_t)ARG(0);
    } else {
        call_x(c, x, f_08942564, 0x08942170u);
        call_x(c, x, f_088219B0, 0x08942178u);
    }
    frame_x_out(c);
}

/* (x): with +386 the next routine; else a thrown start (steps 1, 0, 7, 5, +236 4, +696 0, +235
 * 1, +194 2, +127 0, facing +697, the thrower's +127 0x15, +573 0x19), 0x0887E14C, action 3,
 * +777 1. */
static void thrown_start_3(Cpu *c, void (*alt)(Cpu *), uint32_t ra_alt, uint32_t ra) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    if (c->r[5] != 0) call_x(c, x, alt, ra_alt);
    else {
        *B(x + 4) = 1;
        *B(x + 5) = 0;
        *B(x + 6) = 7;
        *B(x + 7) = 5;
        *B(x + 236) = 4;
        c->r[17] = 1;
        *B(x + 696) = 0;
        *B(x + 235) = 1;
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 194) = 2;
        *B(x + 127) = 0;
        uint32_t t = *W(x + 92);
        *B(x + 11) = (uint8_t)c->r[5];
        *B(t + 127) = 0x15;
        *B(x + 573) = 0x19;
        call_x(c, x, f_0887E14C, ra);
        c->r[5] = 3;
        call_x(c, x, f_088616EC, ra + 0xC);
        *B(x + 777) = 1;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
SFA_FUNC(08958768, thrown_start_3a) { thrown_start_3(c, f_08958814, 0x08958800u, 0x089587E4u); }
SFA_FUNC(089B0A9C, thrown_start_3b) { thrown_start_3(c, f_089B0B48, 0x089B0B34u, 0x089B0B18u); }

/* (x): a held pair's step: with +139 0x089D84D8 (x, +82) decides, else 0x08821044; when it
 * holds both run 0x08821AA8; both 0x089D8424 (the owner (+88) turned and back to x's facing);
 * the owner placed mirrored about x's +112 mark and at x's height +20. */
SFA_FUNC(089D8538, held_pair_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 139);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16], o = c->r[18];
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S16(x + 82) & 0xFFFF;
        call_x(c, x, f_089D84D8, 0x089D8570u);
        c->r[17] = c->r[2] & 0xFF;
    } else call_x(c, x, f_08821044, 0x089D8580u);
    if (c->r[17] != 0) {
        call_x(c, x, f_08821AA8, 0x089D8590u);
        call_x(c, o, f_08821AA8, 0x089D8598u);
    }
    call_x(c, x, f_089D8424, 0x089D85A0u);
    *B(o + 11) = (uint8_t)(*B(o + 11) ^ 1);
    call_x(c, o, f_089D8424, 0x089D85B4u);
    *B(o + 11) = *B(x + 11);
    int32_t mark = S16(x + 112);
    *H(o + 18) = (uint16_t)(mark + (mark - S16(x + 18)));
    *W(o + 20) = *W(x + 20);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (format, address, width): 0x089EAB30, then the draw buffer kept in the display context at
 * 0x08E69300 +72 (+24 the format, +28 / +32 from the context's +60 / +64) and its 0xD2 / 0x9C /
 * 0x9D commands appended. A 0x10 frame keeping s0..s2. */
SFA_FUNC(089E7CD0, draw_buffer_keep) {
    c->r[29] -= 0x10;
    *W(c->r[29] + 12) = c->r[31];
    *W(c->r[29] + 8) = c->r[18];
    c->r[18] = c->r[6];
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29]) = c->r[16];
    c->r[16] = c->r[5];
    c->r[31] = 0x089E7CF4u; f_089EAB30(c);
    ARG(0) = 0x08E69300u;
    c->r[10] = *W(ARG(0) + 72);
    c->r[6] = c->r[16] >> 24;
    c->r[8] = c->r[6] & 0xF;
    c->r[7] = *W(c->r[10] + 8);
    c->r[25] = 0xFF0000u;
    c->r[15] = c->r[8] << 16;
    c->r[9] = 0xD2000000u;
    c->r[14] = 0xFFFFFFu;
    c->r[13] = *W(ARG(0) + 64);
    c->r[24] = *W(ARG(0) + 60);
    c->r[5] = c->r[17] | 0xD2000000u;
    *W(c->r[10] + 24) = c->r[17];
    c->r[3] = c->r[16] & 0xFFFFFF;
    c->r[11] = c->r[15] | c->r[18];
    c->r[12] = 0x9C000000u;
    c->r[31] = *W(c->r[29] + 12);
    c->r[18] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[9] = c->r[3] | 0x9C000000u;
    c->r[2] = 0x9D000000u;
    c->r[3] = c->r[7] + 4;
    c->r[8] = c->r[11] | 0x9D000000u;
    c->r[6] = c->r[3] + 8;
    *W(c->r[10] + 28) = c->r[24];
    *W(c->r[10] + 32) = c->r[13];
    *W(c->r[10] + 8) = c->r[6];
    *W(c->r[7]) = c->r[5];
    *W(c->r[3]) = c->r[9];
    *W(c->r[3] + 4) = c->r[8];
    c->r[29] += 0x10;
}

/* (ctx, n, kind, type, pos): light n: its type command 0x5F + n (kind << 8 | 2 for type 8, 1 for
 * 6, else 0) after the three position words 0x63 + 3n .. 0x65 + 3n (the vector's floats >> 8). */
SFA_FUNC(089EA2A4, list_light) {
    c->r[3] = c->r[5] << 1;
    c->r[12] = c->r[5] + 0x5F;
    c->r[14] = c->r[3] + c->r[5];
    c->r[2] = c->r[6] << 8;
    c->r[9] = ARG(0);
    ARG(0) = c->r[12] << 24;
    c->r[10] = c->r[14] + 0x63;
    c->r[15] = c->r[14] + 0x64;
    c->r[13] = c->r[14] + 0x65;
    c->r[5] = ARG(0) | c->r[2];
    ARG(0) = 8;
    c->r[3] = c->r[10] << 24;
    c->r[11] = c->r[7] ^ 6;
    c->r[10] = c->r[15] << 24;
    c->r[12] = c->r[13] << 24;
    c->r[6] = 2;
    if (c->r[7] != 8) c->r[6] = c->r[11] < 1;
    c->r[25] = *W(c->r[8]);
    c->r[24] = *W(c->r[9] + 8);
    c->r[11] = c->r[5] | c->r[6];
    c->r[7] = c->r[25] >> 8;
    ARG(0) = c->r[3] | c->r[7];
    c->r[7] = c->r[24] + 4;
    *W(c->r[24]) = ARG(0);
    c->r[2] = c->r[7] + 4;
    c->r[25] = c->r[7] + 0xC;
    *W(c->r[9] + 8) = c->r[7];
    c->r[15] = *W(c->r[8] + 4);
    *W(c->r[9] + 8) = c->r[2];
    c->r[14] = c->r[15] >> 8;
    c->r[13] = c->r[10] | c->r[14];
    *W(c->r[7]) = c->r[13];
    c->r[24] = *W(c->r[8] + 8);
    *W(c->r[9] + 8) = c->r[25];
    c->r[8] = c->r[24] >> 8;
    c->r[5] = c->r[12] | c->r[8];
    *W(c->r[7] + 4) = c->r[5];
    *W(c->r[7] + 8) = c->r[11];
}
