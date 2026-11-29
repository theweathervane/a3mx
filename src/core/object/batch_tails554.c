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
void f_0880A68C(Cpu *c); void f_0883CD5C(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_0886469C(Cpu *c); void f_0887C4CC(Cpu *c); void f_0892DADC(Cpu *c);
void f_0892E028(Cpu *c); void f_0892E034(Cpu *c); void f_08959E34(Cpu *c); void f_0895A644(Cpu *c);
void f_0895A6D0(Cpu *c); void f_0897EA98(Cpu *c); void f_0897ED90(Cpu *c); void f_0897EDA0(Cpu *c);
void f_0897EDDC(Cpu *c); void f_0897EE1C(Cpu *c); void f_0897EE44(Cpu *c); void f_0897EE54(Cpu *c);
void f_0897EE64(Cpu *c); void f_0897EF20(Cpu *c); void f_08981764(Cpu *c); void f_0898179C(Cpu *c);
void f_089E0540(Cpu *c); void f_089E0B64(Cpu *c); void f_089E0C24(Cpu *c); void f_089E0C44(Cpu *c);
void f_089E0C4C(Cpu *c); void f_089E80FC(Cpu *c); void f_089E90AC(Cpu *c); void f_089EA70C(Cpu *c);
void f_089F351C(Cpu *c);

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

/* Tail of a mode's end (s0 the mode, s1 the 0x08E70000 state): the four 0x089E0C24 releases,
 * the loaded buffers freed (0x089E0540: the 0x08AD9220 / 0x08AD923C tables' words, 0x08AD9048 /
 * 0x08AD904C), the seven 0x089E0C44 handles at 0x08AD9268..0x08AD9280 released, the mode count
 * +22800 on and +2 cleared, 0x089E0C4C (0) and the 0x089E0B64 fade to black; s0..s5 and ra
 * restored, the 0x30 frame popped. */
SFA_FUNC(08805B1C, mode_end_release) {
    for (uint32_t k = 1; k <= 4; k++) { ARG(0) = k; c->r[31] = 0x08805B24u + 8 * (k - 1); f_089E0C24(c); }
    c->r[18] = 0x08AE0000u;
    c->r[19] = 0x08AD9220u;
    c->r[20] = 0x08AE0000u;
    c->r[21] = 0x08AD923Cu;
    static const struct { uint8_t tab, off; } fr[] = {
        { 0, 24 }, { 1, 24 }, { 0, 20 }, { 1, 20 }, { 0, 16 }, { 0, 12 }, { 1, 12 }, { 0, 8 }, { 0, 4 }, { 1, 4 },
        { 0, 0 }, { 1, 0 },
    };
    for (int i = 0; i < 12; i++) {
        ARG(0) = *W((fr[i].tab ? 0x08AD923Cu : 0x08AD9220u) + fr[i].off);
        c->r[31] = i == 0 ? 0x08805B4Cu : 0x08805B5Cu + 8 * (i - 1);
        f_089E0540(c);
    }
    for (int i = 0; i < 7; i++) {
        ARG(0) = *W(0x08AD9280u - 4 * i);
        c->r[31] = 0x08805BB8u + 0xC * i;
        f_089E0C44(c);
    }
    ARG(0) = *W(0x08AD9048u); c->r[31] = 0x08805C0Cu; f_089E0540(c);
    ARG(0) = *W(0x08AD904Cu); c->r[31] = 0x08805C18u; f_089E0540(c);
    uint32_t n = *H(c->r[17] + 22800);
    *H(c->r[16] + 2) = 0;
    *H(c->r[17] + 22800) = (uint16_t)(n + 1);
    ARG(0) = 0; c->r[31] = 0x08805C30u; f_089E0C4C(c);
    ARG(0) = 0xFF000000u; c->r[5] = 0xFF000000u; c->r[6] = 0xFF000000u;
    c->r[31] = 0x08805C40u; f_089E0B64(c);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (n, v): v in hex, zero-padded to 4 digits for n 2 or 8 for n 4 (2 otherwise), into the buffer
 * at 0x08AD92E4 (digits written lowest first, then turned round by 0x0880A68C); returns the
 * buffer. */
SFA_FUNC(0880A5CC, hex_text) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0) & 0xFF;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08AD92E4u;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    uint32_t width;
    if (c->r[6] == 2) { width = 4; c->r[7] = 2; }
    else { c->r[7] = 4; width = c->r[6] == 4 ? 8 : 2; }
    ARG(0) = width;
    uint32_t buf = c->r[17], n = 0, v = c->r[5];
    do {
        uint32_t d = v & 0xF;
        *B(buf + n) = (uint8_t)(d + ((int32_t)d < 10 ? 0x30 : 0x37));
        n += 1;
        v >>= 4;
    } while (v != 0);
    c->r[5] = v;
    c->r[8] = n;
    c->r[7] = n + buf;
    if ((int32_t)n < (int32_t)width) {
        do {
            *B(c->r[7]) = 0x30;
            c->r[8] += 1;
            c->r[7] = c->r[8] + buf;
        } while ((int32_t)c->r[8] < (int32_t)width);
    }
    *B(c->r[7]) = 0;
    c->r[16] = 0;
    ARG(0) = buf; c->r[31] = 0x0880A67Cu; f_089F351C(c);
    c->r[7] = c->r[2] - 1;
    if ((int32_t)c->r[16] < (int32_t)c->r[7]) { f_0880A68C(c); return; }
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (m, a): a three-row cursor +24 on the side's pad: up / down move it (cue 0x38, kept in
 * 0..2); confirm runs 0x0883CD5C (m, a), cues 0x39 and moves the page +2 on. */
SFA_FUNC(0883CABC, three_row_cursor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t m = c->r[16];
    uint32_t a = c->r[5];
    c->r[7] = (uint32_t)S8(0x08E75910u + 53) & 1;
    *W(c->r[29] + 20) = c->r[31];
    uint32_t pads = *W(0x08E75BA0u + (c->r[7] != 0 ? 12 : 56)) & 0xFFFF;
    if (pads & 8) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x0883CB1Cu; f_0887C4CC(c);
        int32_t r = S8(m + 24) - 1;
        *B(m + 24) = (uint8_t)r;
        if ((int8_t)r < 0) *B(m + 24) = 0;
    } else if (pads & 4) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = 0x0883CB58u; f_0887C4CC(c);
        int32_t r = S8(m + 24) + 1;
        *B(m + 24) = (uint8_t)r;
        if (!((int8_t)r < 3)) *B(m + 24) = 2;
    } else if (pads & 0x8080) {
        ARG(0) = m; c->r[5] = a;
        c->r[31] = 0x0883CB90u; f_0883CD5C(c);
        ARG(0) = 0; c->r[5] = 0x39; c->r[6] = 0xC0;
        c->r[31] = 0x0883CBA0u; f_0887C4CC(c);
        *H(m + 2) = (uint16_t)(*H(m + 2) + 1);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (x): 0x0892E028's 0x0892E034, else 0x0892DADC. */
SFA_FUNC(0892DA98, e028_or_special_pick) {
    uint32_t x = frame_x_in(c);
    call_x(c, x, f_0892E028, 0x0892DAACu);
    if (c->r[2] != 0) call_x(c, x, f_0892E034, 0x0892DABCu);
    else call_x(c, x, f_0892DADC, 0x0892DACCu);
    frame_x_out(c);
}

/* (x): without a +77, an air step (0x0895A6D0, 0x0895A644 with the x speed kept up while +98
 * is set) and on a hit (+75) the bounce (speeds 0x80000 / -0xA000, +83 0xC) taking action 0x2B
 * (0x28 unless 0x08959E34) + +194, or 0x2E + +194 and the step on once the +100 rise runs out;
 * else 0x08861848. */
SFA_FUNC(08959C88, air_hit_bounce) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    int hit = 0;
    if (c->r[5] == 0) {
        if (S16(x + 98) != 0) {
            call_x(c, x, f_0895A6D0, 0x08959CBCu);
            call_x(c, x, f_0895A644, 0x08959CC4u);
            if ((int32_t)*W(x + 96) < 0) *W(x + 96) = 0;
        }
        hit = S8(x + 75) < 0;
    }
    if (!hit) {
        call_x(c, x, f_08861848, 0x08959D78u);
    } else {
        *W(x + 96) = 0x80000;
        *W(x + 104) = 0xFFFF6000u;
        c->r[5] = 0xC;
        *B(x + 0x53) = 0xC;
        c->r[17] = 0x2B;
        call_x(c, x, f_08959E34, 0x08959D0Cu);
        if (c->r[2] == 0) c->r[17] = 0x28;
        uint32_t r = x + 0x64;
        *H(r) = (uint16_t)(*H(r) - 0x100);
        if ((int16_t)*H(r) < 0) {
            *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
            c->r[17] = 0x2E;
        }
        c->r[5] = (c->r[17] + (uint32_t)S8(x + 194)) & 0xFFFF;
        call_x(c, x, f_088616EC, 0x08959D5Cu);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
/* A move's check chain: the first check (x) that holds runs its action (x); none, `dflt`. */
struct chk { void (*check)(Cpu *); uint32_t ra_check; void (*act)(Cpu *); uint32_t ra_act; };
static int check_chain(Cpu *c, uint32_t x, const struct chk *t, int n) {
    for (int i = 0; i < n; i++) {
        call_x(c, x, t[i].check, t[i].ra_check);
        if (c->r[2] != 0) { call_x(c, x, t[i].act, t[i].ra_act); return 1; }
    }
    return 0;
}


/* The round flags gathered in the byte at 0x08B03FF9 (0x092E1228 +13, 0x08E75910 +38,
 * 0x092E1228 +7, x's +837). */
static uint32_t round_flags_byte(uint32_t x) {
    const uint32_t f = 0x08B03FF9u;
    *B(f) = (uint8_t)S8(0x092E1228u + 13);
    *B(f) = (uint8_t)(S8(0x08E75910u + 38) | *B(f));
    *B(f) = (uint8_t)(S8(0x092E1228u + 7) | *B(f));
    *B(f) = (uint8_t)(S8(x + 0x334 + 17) | *B(f));
    return *B(f);
}

/* (x): +696 1; with any round flag the turn to +697 and 0x0886469C; else the first of 0x0897EE1C,
 * 0x0897EE54 that holds runs its move, else 0x08861848 with 0x0897EDDC, or 0x0897EA98. */
SFA_FUNC(0897E978, flags_or_chain_ee1c) {
    static const struct chk t[] = {
        { f_0897EE1C, 0x0897EA0Cu, f_0897EE44, 0x0897EA1Cu }, { f_0897EE54, 0x0897EA2Cu, f_0897EE64, 0x0897EA3Cu },
    };
    c->r[5] = 1;
    *B(ARG(0) + 696) = 1;
    uint32_t flags = round_flags_byte(ARG(0));
    uint32_t x = frame_x_in(c);
    if (flags != 0) {
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 11) = (uint8_t)c->r[5];
        call_x(c, x, f_0886469C, 0x0897E9FCu);
    } else if (!check_chain(c, x, t, 2)) {
        call_x(c, x, f_0897EDDC, 0x0897EA4Cu);
        if (c->r[2] != 0) call_x(c, x, f_08861848, 0x0897EA5Cu);
        else call_x(c, x, f_0897EA98, 0x0897EA6Cu);
    }
    frame_x_out(c);
}

/* (x): with any round flag the turn to +697 and 0x0886469C; else the first of 0x0897EE54,
 * 0x0897ED90 that holds runs its move; 0x0897EDDC clears +197 and takes action (+77 & 0xFF) + 4;
 * else a hit (+75) 0x08861848, otherwise 0x0897EF20. */
SFA_FUNC(0897EC78, flags_or_chain_ed90) {
    static const struct chk t[] = {
        { f_0897EE54, 0x0897ECF0u, f_0897EE64, 0x0897ED00u }, { f_0897ED90, 0x0897ED10u, f_0897EDA0, 0x0897ED20u },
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
        call_x(c, x, f_0886469C, 0x0897ECE0u);
    } else if (!check_chain(c, x, t, 2)) {
        call_x(c, x, f_0897EDDC, 0x0897ED30u);
        if (c->r[2] != 0) {
            uint32_t f = (uint32_t)S8(x + 77);
            *B(x + 197) = 0;
            c->r[5] = ((f & 0xFF) + 4) & 0xFFFF;
            call_x(c, x, f_0886163C, 0x0897ED54u);
        } else if (S8(x + 75) & 0x80) call_x(c, x, f_08861848, 0x0897ED70u);
        else call_x(c, x, f_0897EF20, 0x0897ED80u);
    }
    frame_x_out(c);
}

/* (x): following the held one (+92): its +824 1 sets x's part 3; with its frame's +5 clear and in
 * its throw (+4 1, +5 0) at sub-step 7 or 8 the 0x0898179C hand-offs by its +236 (8, 0xA; 0xC,
 * 0xF); out of the throw 0x08981764. */
SFA_FUNC(08981668, throw_handoffs) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(x + 92);
    uint32_t y = c->r[17];
    c->r[5] = (uint32_t)S8(y + 0x334 + 4);
    ARG(0) = 1;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    if (c->r[5] == 1) { ARG(0) = 3; *B(x + 5) = 3; }
    else if (*B(*W(y + 296) + 5) == 0) {
        if (!(*B(y + 4) == 1 && *B(y + 5) == 0)) call_x(c, x, f_08981764, 0x089816D0u);
        else {
            uint32_t sub = *B(y + 6);
            c->r[5] = 7;
            c->r[18] = 8;
            if (sub == 7) {
                int32_t k = S8(y + 236);
                c->r[5] = 0xA;
                if (k == 8) { call_x(c, x, f_0898179C, 0x089816F8u); k = S8(y + 236); c->r[5] = 0xA; }
                if (k == 0xA) call_x(c, x, f_0898179C, 0x08981710u);
                sub = *B(y + 6);
            }
            if (sub == 8) {
                int32_t k = S8(y + 236);
                c->r[5] = 0xF;
                if (k == 0xC) { c->r[5] = 0xF; call_x(c, x, f_0898179C, 0x08981734u); k = S8(y + 236); c->r[5] = 0xF; }
                if (k == 0xF) call_x(c, x, f_0898179C, 0x0898174Cu);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (type, u, v, indices, vertices): the bezier patch 0x089E90AC on the list context, then
 * 0x089EA70C, in a 0x10 frame popped by 0x089E80FC. */
SFA_FUNC(089E80B8, list_bezier_call) {
    c->r[3] = 0x08E70000u;
    c->r[10] = *W(0x08E69348u);
    c->r[11] = c->r[5];
    c->r[12] = c->r[6];
    c->r[13] = c->r[7];
    c->r[2] = ARG(0);
    c->r[29] -= 0x10;
    c->r[9] = c->r[8];
    ARG(0) = c->r[10];
    c->r[5] = c->r[2];
    c->r[6] = c->r[11];
    c->r[7] = c->r[12];
    *W(c->r[29]) = c->r[31];
    c->r[8] = c->r[13];
    c->r[31] = 0x089E80F4u; f_089E90AC(c);
    c->r[31] = 0x089E80FCu; f_089EA70C(c);
    f_089E80FC(c);
}

/* (ctx, type, u, v, uedge, vedge, indices, vertices): a spline surface: the vertex type 0x12
 * (when set), the index (0x10 base, 0x02) and vertex (0x10 base, 0x01) addresses when set, then
 * 0x06 (vedge << 18 | uedge << 16 | v << 8 | u). */
SFA_FUNC(089E917C, list_spline) {
    uint32_t ctx = ARG(0);
    c->r[12] = 0xFF0000u;
    c->r[24] = 0xFFFFFFu;
    c->r[13] = c->r[10] >> 24;
    c->r[14] = c->r[13] & 0xF;
    c->r[2] = c->r[5] & 0xFFFFFF;
    c->r[15] = 0x12000000u;
    c->r[12] = 0xFFFFFFu;
    c->r[25] = 0xFFFFFFu;
    c->r[13] = 0x10000000u;
    c->r[24] = c->r[2] | 0x12000000u;
    c->r[15] = c->r[14] << 16;
    c->r[14] = c->r[15] | 0x10000000u;
    c->r[3] = 0x2000000u;
    c->r[15] = c->r[10] & 0xFFFFFF;
    c->r[12] = c->r[15] | 0x2000000u;
    c->r[3] = c->r[11] >> 24;
    c->r[15] = c->r[3] & 0xF;
    c->r[3] = c->r[15] << 16;
    c->r[2] = c->r[9] << 18;
    c->r[15] = c->r[3] | 0x10000000u;
    c->r[8] <<= 16;
    c->r[3] = c->r[11] & 0xFFFFFF;
    c->r[25] = 0x1000000u;
    c->r[13] = c->r[3] | 0x1000000u;
    c->r[3] = c->r[2] | c->r[8];
    c->r[25] = c->r[7] << 8;
    c->r[2] = c->r[3] | c->r[25];
    c->r[3] = c->r[2] | c->r[6];
    c->r[6] = 0x6000000u;
    c->r[9] = c->r[3] | 0x6000000u;
    if (c->r[5] != 0) {
        c->r[7] = *W(ctx + 8);
        c->r[5] = c->r[7] + 4;
        *W(c->r[7]) = c->r[24];
        *W(ctx + 8) = c->r[5];
    }
    if (c->r[10] != 0) {
        c->r[6] = *W(ctx + 8);
        c->r[8] = c->r[6] + 4;
        c->r[10] = c->r[8] + 4;
        *W(c->r[6]) = c->r[14];
        *W(ctx + 8) = c->r[10];
        *W(c->r[8]) = c->r[12];
    }
    if (c->r[11] != 0) {
        c->r[3] = *W(ctx + 8);
        c->r[11] = c->r[3] + 4;
        c->r[25] = c->r[11] + 4;
        *W(c->r[3]) = c->r[15];
        *W(ctx + 8) = c->r[25];
        *W(c->r[11]) = c->r[13];
    }
    c->r[14] = *W(ctx + 8);
    *W(c->r[14]) = c->r[9];
    c->r[9] = c->r[14] + 4;
    *W(ctx + 8) = c->r[9];
}
