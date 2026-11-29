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

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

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

void f_08861848(Cpu *c); void f_088616EC(Cpu *c);

/* (sprite): its +140 count against the three 6-byte stages of 0x08A3F5CC (the end at +4): past them
 * +128 moves on; within one the colour (+36 + the stage's +2, kept 0..0xFF) into the three colour sets,
 * the place and size moved by the stage's +0 step (+12 back by 384 / 320 of it, +24 by twice it, +14
 * on by 768 / 320 of it, +26 by 4 times it) and the count on (+93 set). */
SFA_FUNC(088EB4B4, sprite_fade_by_stage) {
    c->r[10] = 0x08A3F5CCu;
    c->r[5] = 0;
    c->r[11] = *B(ARG(0) + 140);
    c->r[6] = 0;
    for (;;) {
        c->r[6] = c->r[5] * 6 + c->r[10];
        c->r[6] = (uint32_t)S16(c->r[6] + 4);
        c->r[6] = (int32_t)c->r[11] < (int32_t)c->r[6];
        if (c->r[6] != 0) { c->r[6] = 3; break; }
        c->r[5] = (uint32_t)(int32_t)(int8_t)(c->r[5] + 1);
        c->r[6] = (int32_t)c->r[5] < 3;
        if (c->r[6] == 0) { c->r[6] = 3; break; }
        c->r[6] = c->r[5] + c->r[5];
    }
    if (c->r[5] == c->r[6]) {
        c->r[5] = *B(ARG(0) + 128) + 1;
        *B(ARG(0) + 128) = (uint8_t)c->r[5];
        return;
    }
    c->r[6] = *B(ARG(0) + 36) & 0xFF;
    c->r[7] = c->r[5] + c->r[5];
    c->r[5] += c->r[7];
    c->r[9] = c->r[5] + c->r[5] + c->r[10];
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[9] + 2);
    c->r[8] = (uint32_t)S16(ARG(0) + 12);
    c->r[5] += c->r[6];
    c->r[10] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[7] = (uint32_t)S16(ARG(0) + 24);
    c->r[6] = (uint32_t)S16(ARG(0) + 14);
    c->r[2] = (int32_t)c->r[10] < 256;
    c->r[5] = (uint32_t)S16(ARG(0) + 26);
    if (c->r[2] == 0) c->r[10] = 0xFF;
    if ((int32_t)c->r[10] < 0) c->r[10] = 0;
    static const uint8_t at[12] = { 51, 50, 49, 48, 45, 44, 43, 42, 39, 38, 37, 36 };
    for (int k = 0; k < 12; k++) *B(ARG(0) + at[k]) = (uint8_t)c->r[10];
    c->r[10] = (uint32_t)S16(c->r[9]) << 7;
    c->r[2] = 0x140;
    c->r[3] = c->r[10] + c->r[10];
    c->r[10] += c->r[3];
    DIV(c, c->r[10], c->r[2]);
    c->r[10] = c->r[11] + 1;
    c->r[11] = 1;
    c->r[3] = c->lo;
    c->r[8] -= c->r[3];
    *H(ARG(0) + 12) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(c->r[9]) * 2;
    c->r[7] -= c->r[8];
    *H(ARG(0) + 24) = (uint16_t)c->r[7];
    c->r[7] = (uint32_t)S16(c->r[9]) << 8;
    c->r[8] = 0 - c->r[7];
    c->r[7] <<= 2;
    c->r[7] = c->r[8] + c->r[7];
    DIV(c, c->r[7], c->r[2]);
    c->r[7] = c->lo;
    c->r[6] += c->r[7];
    *H(ARG(0) + 14) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[9]) << 2;
    *B(ARG(0) + 140) = (uint8_t)c->r[10];
    c->r[5] += c->r[6];
    *H(ARG(0) + 26) = (uint16_t)c->r[5];
    *B(ARG(0) + 93) = 1;
}

/* (fighter): on a +75 bit 7 hit the 0x21 / 0x22 (by +193) move by 0x0886A6D4 (failing: the next step
 * +7 and 0x088616EC (1)); then for a CPU (+373) faced at its rival (0x08821330, +193 clear, turned when
 * more than 0xC0 past it) or for a player by the +362 pad (bits 1 / 2 by +193) the step 3 / 0x1D or
 * 5 / 0x1E; else 0x08861848 (s0 and ra kept at +16). */
SFA_FUNC(0897FE1C, hit_turn_and_step) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0897FE44u; f_08861848(c);
        goto out;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[5] != 0 ? 0x22 : 0x21;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0897FE64u; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1;
        c->r[31] = 0x0897FE84u; f_088616EC(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    uint32_t back;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0897FE9Cu; f_08821330(c);
        *B(c->r[16] + 193) = 0;
        c->r[7] = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        c->r[6] = c->r[2];
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[7] = 1;
        *B(c->r[16] + 11) = 1;
        c->r[6] = (uint32_t)S16(c->r[6] + 18) + 0xC0;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
        back = 0x0897FF20u;
    } else {
        c->r[5] = *H(c->r[16] + 362);
        c->r[6] = c->r[5] & 3;
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (c->r[6] != 0) {
            *B(c->r[16] + 11) = 0;
            c->r[5] = ARG(0) != 0 ? (c->r[5] ^ 3) & 2 : c->r[5] & 2;
            if (c->r[5] != 0) {
                c->r[5] = *B(c->r[16] + 11) ^ 1;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
            }
        }
        back = 0x0897FFA0u;
    }
    if (ARG(0) != 0) { *B(c->r[16] + 7) = 5; ARG(0) = 0x1E; }
    else { *B(c->r[16] + 7) = 3; ARG(0) = 0x1D; }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = back; f_088616EC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (?, record): r2 1 when the record's +237 flag is the only one left: for the record's slot (+337
 * 0..3: 0x092E3EA0, 0x092E4338, 0x092E47D0, 0x092E4C68) its own flag clear while one of the other
 * three or +78 of 0x092E1228 is set, else 0. */
SFA_FUNC(08999D54, only_own_flag_clear) {
    static const uint32_t rec[4] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x092E4C68u };
    ARG(0) = (uint32_t)S8(c->r[5] + 337);
    c->r[2] = 1;
    if (ARG(0) > 3) { c->r[2] = 0; return; }
    uint32_t own = ARG(0);
    uint32_t others = (uint32_t)S8(0x092E1228u + 78);
    for (uint32_t k = 0; k < 4; k++) if (k != own) others |= (uint32_t)S8(rec[k] + 237);
    c->r[4] = others;
    c->r[5] = own + 1;
    if (others == 0) { c->r[2] = 0; return; }
    c->r[4] = (uint32_t)S8(rec[own] + 237);
    c->r[2] = c->r[4] == 0 ? 1 : 0;
}

void f_089ED490(Cpu *c); void f_089EDAC0(Cpu *c); void f_08821424(Cpu *c);

/* The bank entry's set-up after its two words were checked (r5 / r6 its first and second word): the
 * entry at 0x08D52380 + s1 opened by 0x089ED490 (its +0x0C, into +8) and its 128 0x148-byte tracks
 * (from +0x1C) each with a +20 word started by 0x089EDAC0 (into +24); rk keeps the offset, rcur walks
 * the tracks, re is the entry. */
static void bank_entry_open(Cpu *c, int re, int rk, int rcur, uint32_t ra_open, uint32_t ra_track) {
    c->r[rk] = c->r[17];
    ARG(0) = c->r[18] + 0xC + c->r[rk];
    c->r[31] = ra_open; f_089ED490(c);
    uint32_t base = c->r[18], k = c->r[rk];
    ARG(0) = base + 0x1C;
    *W(c->r[re] + 8) = c->r[2];
    c->r[17] = 0;
    c->r[18] = k + base;
    c->r[rcur] = k + base + 0x1C;
    do {
        ARG(0) = *W(c->r[18] + 20);
        c->r[5] = ARG(0);
        if (ARG(0) != 0) {
            c->r[6] = *W(c->r[re] + 8);
            ARG(0) = c->r[rcur];
            c->r[31] = ra_track; f_089EDAC0(c);
            *W(c->r[18] + 24) = c->r[2];
        }
        c->r[17] += 1;
        c->r[18] += 0x148;
        ARG(0) = (int32_t)c->r[17] < 128;
        c->r[rcur] += 0x148;
    } while (ARG(0) != 0);
}

/* (tail, s0 the request, s4 the bank, a0 / r5 the two versions): a bank whose version (+4 word's
 * first) is past r5 and is 'DHPP'-tagged (0x44485050), or not past a0, gets its 0xA414-byte entry
 * opened (bank_entry_open) when both its words are set; then the request's +12 callback (not 0 / -1)
 * runs with its +16; r2 0 (s0..s5 and ra back from +16, 0x30 frame). */
SFA_FUNC(089E2BDC, bank_open_then_callback) {
    c->r[6] = *W(c->r[16] + 4);
    c->r[7] = c->r[5];
    c->r[5] = *W(c->r[6]);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[5];
    int past = c->r[6] != 0;
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    int open_second = 0;
    if (!past) {
        if (ARG(0) == 0) { ARG(0) = 0xA414; open_second = 1; }
        else goto callback;
    } else {
        int tagged = c->r[5] == 0x44485050u;
        ARG(0) = 0xA414;
        if (!tagged) open_second = 1;
        else {
            { int64_t m = (int64_t)(int32_t)c->r[20] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
            c->r[18] = 0x08D52380u;
            c->r[17] = c->lo;
            c->r[20] = c->r[17] + c->r[18];
            ARG(0) = *W(c->r[20]);
            if (ARG(0) == 0) goto callback;
            c->r[5] = *W(c->r[20] + 4);
            c->r[6] = c->r[5];
            if (c->r[5] == 0) goto callback;
            c->r[5] = ARG(0);
            bank_entry_open(c, 20, 19, 19, 0x089E2C58u, 0x089E2C84u);
            goto callback;
        }
    }
    if (open_second) {
        { int64_t m = (int64_t)(int32_t)c->r[20] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
        c->r[18] = 0x08D52380u;
        c->r[17] = c->lo;
        c->r[19] = c->r[17] + c->r[18];
        c->r[20] = *W(c->r[19] + 4);
        if (c->r[20] == 0) goto callback;
        ARG(0) = *W(c->r[19]);
        c->r[5] = ARG(0);
        if (ARG(0) == 0) goto callback;
        c->r[6] = c->r[20];
        bank_entry_open(c, 19, 21, 20, 0x089E2CE8u, 0x089E2D14u);
    }
callback:
    ARG(0) = *W(c->r[16] + 12);
    c->r[5] = 0xFFFFFFFFu;
    if (ARG(0) != 0 && ARG(0) != c->r[5]) {
        c->r[5] = ARG(0);
        uint32_t t = c->r[5];
        ARG(0) = *W(c->r[16] + 16);
        c->r[31] = 0x089E2E00u; rt_call_indirect(c, t);
    }
    c->r[2] = 0;
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (fighter): thrown back on landing (+266 / +696 / +579 / +270 clear, +543 5, +573 0x20, +73 / +591
 * 1): the speeds (+96..+108) for an air (+7) or ground fall, mirrored by +11, its height (+16) from
 * the camera (0x092E88A0, +0x1800000 facing left) less the fall's rise, the fall look of 0x08A18F6C by
 * +338 (0x088616EC), +78 / +1 / +235 set, +6 on, 0x08863114 and +373 clear (s0, s1 and ra kept at
 * +16). */
SFA_FUNC(088613C8, knockback_fall_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 266) = 0;
    ARG(0) = 5;
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 543) = 5;
    *B(c->r[16] + 579) = 0;
    ARG(0) = 0x20;
    *B(c->r[16] + 270) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 573) = 0x20;
    *B(c->r[16] + 73) = 1;
    c->r[7] = *B(c->r[16] + 7);
    *B(c->r[16] + 591) = 1;
    c->r[6] = 0x092E88A0u;
    ARG(0) = 0x500;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[29] + 24) = c->r[31];
    c->r[7] = c->r[7] != 0 ? 1 : 0;
    if (c->r[7] != 0) {
        c->r[7] = ARG(0);
        ARG(0) = 0xFFF70000u;
        *W(c->r[16] + 96) = ARG(0);
        c->r[8] = 0x68000;
        *W(c->r[16] + 100) = c->r[8];
        c->r[8] = 0xFFFFC000u;
        *W(c->r[16] + 104) = c->r[7];
        *W(c->r[16] + 108) = c->r[8];
        *B(c->r[16] + 7) = 0;
        c->r[9] = 0xFFF98000u;
    } else {
        c->r[7] = ARG(0);
        ARG(0) = 0xFFF98000u;
        *W(c->r[16] + 96) = ARG(0);
        c->r[8] = 0x64000;
        *W(c->r[16] + 100) = c->r[8];
        c->r[8] = 0xFFFFB000u;
        *W(c->r[16] + 104) = c->r[7];
        *W(c->r[16] + 108) = c->r[8];
        c->r[9] = 0xFFF9C000u;
    }
    if (c->r[5] != 0) {
        ARG(0) = 0 - ARG(0);
        c->r[7] = 0 - c->r[7];
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[7];
    }
    c->r[6] = *W(c->r[6] + 16);
    if (c->r[5] == 0) {
        c->r[5] = 0x1800000;
        c->r[6] += c->r[5];
    }
    *W(c->r[16] + 16) = c->r[6];
    DIV(c, c->r[9], c->r[8]);
    c->r[5] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 338);
    c->r[8] = 1;
    *B(c->r[16] + 78) = (uint8_t)c->r[17];
    *B(c->r[16] + 1) = 1;
    c->r[8] = ARG(0) + ARG(0) + 0x08A18F6Cu;
    ARG(0) = c->r[16];
    c->r[9] = c->lo;
    { int64_t m = (int64_t)(int32_t)c->r[7] * (int32_t)c->r[9]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[7] = c->lo;
    c->r[5] += c->r[7];
    { int64_t m = (int64_t)(int32_t)c->r[9] * (int32_t)c->r[5]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[5] = c->lo;
    c->r[5] = c->r[6] - c->r[5];
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *H(c->r[8]);
    c->r[31] = 0x08861518u; f_088616EC(c);
    ARG(0) = *B(c->r[16] + 6);
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    ARG(0) += 1;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08861530u; f_08863114(c);
    *B(c->r[16] + 373) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The (row * 6 + col)-th set bit (32 tries at most) of the mask word at maskp picks the half of
 * 0x08A11F80 for +84 of s0, shown by 0x08821424 (rv the index, the registers as the original's copy:
 * idx, count, tries, mask, one, base; r5 / r6 the row * 6 and 6). */
static void nth_bit_look(Cpu *c, gaddr maskp, int rv, int ri, int rc, int rt, int rm, int r1, int rb, uint32_t back) {
    c->r[ri] = 0; c->r[rc] = 0; c->r[rt] = 0;
    c->r[rm] = *W(maskp);
    c->r[r1] = 1;
    c->r[rb] = 0x08A11F80u;
    for (;;) {
        c->r[3] = c->r[r1] << (c->r[ri] & 31);
        c->r[3] = c->r[rm] & c->r[3];
        if (c->r[3] != 0) {
            DIV(c, c->r[5], c->r[6]);
            c->r[3] = c->lo;
            c->r[12] = c->r[3] + c->r[3];
            c->r[3] = (c->r[3] + c->r[12]) * 2 + c->r[rv];
            int hit = c->r[rc] == c->r[3];
            c->r[rc] += 1;
            if (hit) break;
        }
        c->r[rt] += 1;
        c->r[3] = (int32_t)c->r[rt] < 32;
        c->r[ri] += 1;
        if (c->r[3] == 0) break;
    }
    ARG(0) = c->r[ri] + c->r[ri] + c->r[rb];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16];
    *H(c->r[16] + 84) = (uint16_t)c->r[5];
    c->r[31] = back; f_08821424(c);
}

/* (cell, +82 its index): in the six-wide grid of 0x09525DA0 (+47 the row, +44 the count) a cell in a
 * row before the cursor's, or in its row within the count's remainder, gets its look (the +12 mask);
 * all lit 0xFF (s0 and ra kept at +16). */
SFA_FUNC(08884FF4, grid_cell_look_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x09525DA0u;
    c->r[8] = (uint32_t)S8(ARG(0) + 44);
    c->r[6] = 6;
    DIV(c, c->r[8], c->r[6]);
    c->r[5] = (uint32_t)S8(ARG(0) + 47) * 6;
    *W(c->r[29] + 20) = c->r[31];
    c->r[9] = c->lo * 6;
    c->r[9] = (int32_t)c->r[5] < (int32_t)c->r[9];
    c->r[7] = (uint32_t)S16(c->r[16] + 82);
    if (c->r[9] != 0) {
        c->r[10] = ARG(0);
        nth_bit_look(c, c->r[10] + 12, 7, 4, 8, 9, 10, 11, 2, 0x0888514Cu);
    } else {
        DIV(c, c->r[8], c->r[6]);
        c->r[8] = c->hi;
        c->r[8] = (int32_t)c->r[7] < (int32_t)c->r[8];
        if (c->r[8] != 0) nth_bit_look(c, ARG(0) + 12, 7, 2, 11, 10, 9, 8, 4, 0x088850CCu);
    }
    ARG(0) = 0xFF;
    *B(c->r[16] + 163) = 0xFF;
    *B(c->r[16] + 162) = 0xFF;
    *B(c->r[16] + 161) = 0xFF;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

void f_0887E84C(Cpu *c); void f_0886163C(Cpu *c); void f_0882196C(Cpu *c); void f_088219B0(Cpu *c);

/* (tail, a0 the step, s0 the state, s3 the facing): steps 0..3 two 0x92 kind-1 banners (at 0x80 and
 * 0x100 by 0x28, the first faced by s3 and lit -1 / 0, the second -1 / 0x40, each by its side's
 * +171) for 0x092E3EA0 / 0x092E4338; step 4 one banner at 0xC0 for the side by +53 of 0x08E75910 (its
 * +12 / +13 / +171); then +43 clear, +68 from the side's +386 entry of 0x08A3D330 and 0x0887E84C on
 * 0x092E3EA0 (s0..s3 and ra back from +16, 0x30 frame). */
SFA_FUNC(088D2520, round_banners_tail) {
    if ((int32_t)ARG(0) < 4) {
        ARG(0) = 0x92; c->r[5] = 1;
        c->r[31] = 0x088D25C4u; f_08822EAC(c);
        c->r[18] = 0x08A3D330u;
        c->r[17] = 0x092E3EA0u;
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            c->r[5] = 0xFFFFFFFFu;
            *B(ARG(0) + 11) = (uint8_t)c->r[19];
            *B(ARG(0) + 12) = 0xFF;
            *B(ARG(0) + 13) = 0;
            c->r[5] = (uint32_t)S8(c->r[17] + 171);
            c->r[6] = 0x800000;
            *B(ARG(0) + 171) = (uint8_t)c->r[5];
            *W(ARG(0) + 16) = 0x800000;
            c->r[5] = 0x280000;
            *W(ARG(0) + 20) = 0x280000;
            *W(ARG(0) + 88) = c->r[17];
        }
        ARG(0) = 0x92; c->r[5] = 1;
        c->r[31] = 0x088D2614u; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 0xFFFFFFFFu;
        if (ARG(0) != 0) {
            *B(ARG(0) + 12) = 0xFF;
            c->r[6] = 0x40;
            *B(ARG(0) + 13) = 0x40;
            c->r[5] = 0x092E4338u;
            c->r[6] = (uint32_t)S8(c->r[5] + 171);
            c->r[7] = 0x1000000;
            *B(ARG(0) + 171) = (uint8_t)c->r[6];
            *W(ARG(0) + 16) = 0x1000000;
            c->r[6] = 0x280000;
            *W(ARG(0) + 20) = 0x280000;
            *W(ARG(0) + 88) = c->r[5];
        }
        ARG(0) = *W(c->r[16] + 112);
        ARG(0) = (uint32_t)S8(ARG(0) + 386);
        *B(c->r[16] + 43) = 0;
        c->r[5] = (uint32_t)S8(ARG(0) + c->r[18] + 1);
        ARG(0) = c->r[17];
        *B(c->r[16] + 68) = (uint8_t)c->r[5];
        c->r[31] = 0x088D2670u; f_0887E84C(c);
    } else if ((int32_t)ARG(0) < 5) {
        ARG(0) = 0x92; c->r[5] = 1;
        c->r[31] = 0x088D2680u; f_08822EAC(c);
        c->r[18] = 0x08A3D330u;
        c->r[17] = 0x092E3EA0u;
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            c->r[6] = (uint32_t)S8(0x08E75910u + 53);
            c->r[5] = 2;
            c->r[6] = c->r[6] == c->r[5] ? 0x092E4338u : c->r[17];
            c->r[5] = (uint32_t)S8(c->r[6] + 12);
            *B(ARG(0) + 12) = (uint8_t)c->r[5];
            c->r[5] = *B(c->r[6] + 13);
            c->r[7] = 0xC00000;
            *B(ARG(0) + 13) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[6] + 171);
            *W(ARG(0) + 16) = 0xC00000;
            *B(ARG(0) + 171) = (uint8_t)c->r[5];
            c->r[5] = 0x280000;
            *W(ARG(0) + 20) = 0x280000;
            *W(ARG(0) + 88) = c->r[6];
        }
        ARG(0) = (uint32_t)S8(c->r[17] + 386);
        *B(c->r[16] + 43) = 0;
        c->r[5] = (uint32_t)S8(ARG(0) + c->r[18] + 1);
        ARG(0) = c->r[17];
        *B(c->r[16] + 68) = (uint8_t)c->r[5];
        c->r[31] = 0x088D2708u; f_0887E84C(c);
    } else {
        ARG(0) = 0x92;
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter, +92 the rival): +6 on and +82 0x3C; with +692 4 (or 0 and a CPU rival), the round on
 * (+13 / +63 of 0x092E1228), the rival not +338 nor facing the same way and 0x71..0x100 away: the jump
 * at it (+692 7, the speeds cleared, -3 across turned toward it, 0x0886163C 2); otherwise +692 rolled
 * from 0x08A45648 + 1 (unless set) and its action of 0x08A45658 (s0 and ra kept at +16). */
SFA_FUNC(088F5E8C, jump_at_rival_or_roll) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(c->r[16] + 692);
    *H(c->r[16] + 82) = 0x3C;
    c->r[6] = 4;
    *W(c->r[29] + 20) = c->r[31];
    int roll = 0, look = 0;
    if (c->r[5] != c->r[6]) {
        if (c->r[5] != 0) { look = 1; }
        else if (S8(ARG(0) + 373) == 0) roll = 1;
    }
    if (!roll && !look) {
        c->r[5] = 0x092E1228u;
        if (S8(c->r[5] + 13) != 0 || S8(ARG(0) + 338) != 0 || S8(c->r[5] + 63) == 0) roll = 1;
        else {
            c->r[5] = (uint32_t)S8(c->r[5] + 63);
            c->r[5] = *B(c->r[16] + 11);
            c->r[6] = *B(ARG(0) + 11);
            if (c->r[5] == c->r[6]) roll = 1;
        }
        if (!roll) {
            c->r[7] = (uint32_t)S16(ARG(0) + 18);
            c->r[6] = (uint32_t)S16(c->r[16] + 18);
            c->r[5] = c->r[7] - c->r[6];
            if ((int32_t)c->r[5] < 0) c->r[5] = c->r[6] - c->r[7];
            c->r[8] = (int32_t)(c->r[5] + 0x70) < 225;
            if (c->r[8] != 0) roll = 1;
            else {
                c->r[7] = (int32_t)(c->r[5] + 0x100) < 513;
                c->r[5] = 7;
                if (c->r[7] == 0) roll = 1;
            }
        }
        if (!roll) {
            *B(c->r[16] + 692) = 7;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = 0;
            *W(c->r[16] + 100) = 0;
            *B(c->r[16] + 11) = 0;
            c->r[5] = 0xFFFD0000u;
            *W(c->r[16] + 96) = c->r[5];
            ARG(0) = (int32_t)S16(ARG(0) + 18) < (int32_t)c->r[6];
            int toward_left = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!toward_left) {
                ARG(0) = *W(c->r[16] + 96);
                c->r[5] = 1;
                *B(c->r[16] + 11) = 1;
                ARG(0) = 0 - ARG(0);
                *W(c->r[16] + 96) = ARG(0);
                ARG(0) = c->r[16];
            }
            c->r[5] = 2;
            c->r[31] = 0x088F5FB8u; f_0886163C(c);
            goto out;
        }
    }
    if (roll) {
        c->r[31] = 0x088F5FC8u; f_08821368(c);
        ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + 0x08A45648u) + 1;
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 692);
    }
    c->r[5] = (uint32_t)S8(c->r[5] + 0x08A45658u);
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x088F600Cu; f_0886163C(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (effect, +92 its fighter, +88 its owner): step 0 placed on the fighter (facing, place) and, for
 * a +76 fighter, thrown up from the owner (+5 1, +108 -0x8000, 0x10 lower, 0x0882196C 0x08A8E920
 * +236), else its look +228 / +232 by +77; step 1 falls (+20 / +100 by +108) to +132 (then +5 2 and
 * look +240); step 2 waits for its +75 hit (+5 3, the owner's +7 on) with 0x088219B0; later the owner's
 * +76 resets it (+5 0, +4 on); each drawn by 0x08821424 (s0 and ra kept at +16). */
SFA_FUNC(08979B5C, thrown_effect_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *W(c->r[16] + 92);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        c->r[7] = *B(c->r[6] + 11);
        *B(c->r[16] + 11) = (uint8_t)c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6] + 18);
        c->r[8] = 0x08A90000u;
        *H(c->r[16] + 18) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6] + 22);
        *H(c->r[16] + 22) = (uint16_t)c->r[7];
        c->r[9] = (uint32_t)S8(c->r[6] + 76);
        c->r[7] = 0x08A8E920u;
        if (c->r[9] != 0) {
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0xFFFF8000u;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = ARG(0);
            ARG(0) = (uint32_t)S16(c->r[5] + 18);
            c->r[6] = (uint32_t)S16(c->r[16] + 22);
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)(c->r[6] + 0x10);
            c->r[5] = *B(c->r[5] + 11);
            ARG(0) = c->r[16];
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            c->r[5] = *W(c->r[7] + 236);
            c->r[31] = 0x08979BE0u; f_0882196C(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[6] + 77);
            int second = ARG(0) != 0;
            c->r[5] = *W(c->r[7] + (second ? 232 : 228));
            ARG(0) = c->r[16];
            c->r[31] = second ? 0x08979C10u : 0x08979C00u; f_0882196C(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08979C18u; f_08821424(c);
    } else if (ARG(0) == 1) {
        c->r[6] = 2;
        c->r[5] = *W(c->r[16] + 20);
        c->r[6] = *W(c->r[16] + 100);
        c->r[7] = *W(c->r[16] + 108);
        c->r[5] += c->r[6];
        *W(c->r[16] + 20) = c->r[5];
        c->r[6] += c->r[7];
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        c->r[7] = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 100) = c->r[6];
        c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[7];
        ARG(0) += 1;
        if (c->r[6] == 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = *W(0x08A8E920u + 240);
            ARG(0) = c->r[16]; c->r[31] = 0x08979C78u; f_0882196C(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08979C80u; f_08821424(c);
    } else if (ARG(0) == 2) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75) & 0x80;
        ARG(0) += 1;
        if (c->r[6] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[5] + 7) + 1;
            *B(c->r[5] + 7) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08979CB8u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08979CC0u; f_08821424(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[5] + 76);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 4) = (uint8_t)(ARG(0) + 1);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08979CE8u; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08979CF0u; f_08821424(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

void f_0887C4CC(Cpu *c); void f_0887C408(Cpu *c); void f_0886AE04(Cpu *c); void f_0886DDCC(Cpu *c); void f_08862004(Cpu *c);
void f_0886469C(Cpu *c); void f_08978890(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c);
void f_08864740(Cpu *c); void f_0886B144(Cpu *c);

/* (pad, index, last): r2 the index moved by the pad (copied to the frame), wrapping 0..last: a press
 * up (8) / down (4) one back / on (sound 0x38, the repeat timer, the half at timer, 20), a hold (+4
 * word) the same each time the timer runs out (then 6) (s0..s2 and ra kept at +104, 0x80 frame); ra
 * the four sound calls' returns (press back / on, hold back / on). */
static void index_by_pad_repeat_h(Cpu *c, gaddr timer, const uint32_t ra[4]) {
    c->r[29] -= 0x80;
    *W(c->r[29] + 108) = c->r[17];
    c->r[17] = c->r[6] << 24;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 60 + 4 * k) = *W(ARG(0) + 4 * (uint32_t)k);
    ARG(0) = *W(c->r[29] + 72);
    c->r[17] = (uint32_t)((int32_t)c->r[17] >> 24);
    c->r[6] = ARG(0) & 8;
    *W(c->r[29] + 104) = c->r[16];
    *W(c->r[29] + 112) = c->r[18];
    *W(c->r[29] + 116) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] != 0) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = ra[0]; f_0887C4CC(c);
        ARG(0) = 0x14;
        c->r[5] = 0x08B00000u;
        c->r[16] -= 1;
        *H(timer) = 0x14;
        if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
    } else if ((ARG(0) & 4) != 0) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = ra[1]; f_0887C4CC(c);
        ARG(0) = 0x14;
        c->r[5] = 0x08B00000u;
        c->r[16] += 1;
        *H(timer) = 0x14;
        ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
        if (ARG(0) != 0) c->r[16] = 0;
    } else {
        ARG(0) = *W(c->r[29] + 64);
        c->r[5] = ARG(0) & 8;
        int back = c->r[5] != 0;
        ARG(0) &= 4;
        if (back || ARG(0) != 0) {
            c->r[18] = 0x08B00000u;
            ARG(0) = (uint32_t)S16(timer) - 1;
            c->r[5] = ARG(0) << 16;
            *H(timer) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int due = (int32_t)ARG(0) < 0;
            ARG(0) = 0;
            if (due) {
                c->r[5] = 0x38; c->r[6] = 0xC0;
                c->r[31] = back ? ra[2] : ra[3]; f_0887C4CC(c);
                ARG(0) = 6;
                if (back) {
                    c->r[16] -= 1;
                    *H(timer) = 6;
                    if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
                } else {
                    c->r[16] += 1;
                    *H(timer) = 6;
                    ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
                    if (ARG(0) != 0) c->r[16] = 0;
                }
            }
        } else {
            c->r[18] = 0x08B00000u;
        }
    }
    c->r[2] = c->r[16];
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[18] = *W(c->r[29] + 112);
    c->r[31] = *W(c->r[29] + 116);
    c->r[29] += 0x80;
}

SFA_FUNC(088BF988, index_by_pad_repeat_2e2a) {
    static const uint32_t ra[4] = { 0x088BFA1Cu, 0x088BFA50u, 0x088BFAB0u, 0x088BFAF8u };
    index_by_pad_repeat_h(c, 0x08B02E2Au, ra);
}

/* The same with the timer half at 0x08B02E2E. */
SFA_FUNC(088C003C, index_by_pad_repeat_2e2e) {
    static const uint32_t ra[4] = { 0x088C00D0u, 0x088C0108u, 0x088C0170u, 0x088C01BCu };
    index_by_pad_repeat_h(c, 0x08B02E2Eu, ra);
}

/* The same with the timer half at 0x08B02E3E. */
SFA_FUNC(088C1450, index_by_pad_repeat_2e3e) {
    static const uint32_t ra[4] = { 0x088C14E4u, 0x088C151Cu, 0x088C1584u, 0x088C15D0u };
    index_by_pad_repeat_h(c, 0x08B02E3Eu, ra);
}

/* A 0x2B spark of the given kind copying the fighter's look (+24 / +14 / +38 / +11 / +121, +88 it,
 * +86 5) at its place (+18) and floor (+132); 0 when none was made. */
static uint32_t spark_on_floor(Cpu *c, uint32_t kind, uint32_t back) {
    ARG(0) = 0x2B; c->r[5] = kind;
    c->r[31] = back; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) return 0;
    c->r[5] = *H(c->r[16] + 24);
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = *B(c->r[16] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 38);
    *H(ARG(0) + 38) = (uint16_t)c->r[5];
    c->r[5] = *B(c->r[16] + 11);
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 121);
    *W(ARG(0) + 88) = c->r[16];
    *B(ARG(0) + 121) = (uint8_t)c->r[5];
    *H(ARG(0) + 86) = (uint16_t)c->r[17];
    return 1;
}

/* (fighter, dx, dy): a 0x2B kind-2 spark copying the fighter's look at (dx in front, dy) of it and,
 * unless +73, kind-0 and kind-1 sparks at its floor; then 0x0887C408 (+337, 0x34) (s0..s3 and ra kept
 * at +16, 0x30 frame). */
SFA_FUNC(088823E0, landing_sparks) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    c->r[16] = ARG(0);
    c->r[19] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[18] = (uint32_t)(int32_t)(int16_t)c->r[6];
    ARG(0) = 0x2B;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 32) = c->r[31];
    c->r[5] = 2;
    c->r[31] = 0x08882418u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = *H(c->r[16] + 24);
        *H(ARG(0) + 24) = (uint16_t)c->r[5];
        c->r[5] = *B(c->r[16] + 14);
        *B(ARG(0) + 14) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 38);
        *H(ARG(0) + 38) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 121);
        *W(ARG(0) + 88) = c->r[16];
        *B(ARG(0) + 121) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        c->r[17] = 5;
        *B(ARG(0) + 11) = (uint8_t)c->r[5];
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = c->r[6] != 0 ? c->r[5] - c->r[19] : c->r[5] + c->r[19];
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[19] = (uint32_t)S16(c->r[16] + 22) + c->r[18];
        *H(ARG(0) + 22) = (uint16_t)c->r[19];
        *H(ARG(0) + 86) = (uint16_t)c->r[17];
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        int air = ARG(0) != 0;
        ARG(0) = 0x2B;
        if (!air && spark_on_floor(c, 0, 0x088824A0u)) spark_on_floor(c, 1, 0x088824F8u);
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16]; c->r[6] = 0x34;
    c->r[31] = 0x08882554u; f_0887C408(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter, +92 the rival): the 0x2B throw: step 0 starts it by 0x0886AE04 (+7 2, -1 up, -0x8000 fall,
 * turned by the +96 speed, action 0x2B) or misses (step on, 0x2C); step 1 lands by 0x08862004
 * (0x0886469C) or goes on (0x08861848); step 2 on a +75 hit and landing pins both (+22 the floor, +73
 * clear, +35 of 0x092E1228 0x1E, 0x0886E3CC (10, 25) on both, 0x0887DD30 0x5A, action 0x1A), else
 * 0x08978890; later a hit 0x08864740, a +77 0x0886B144 (0x2B) with 0x08861848, else 0x08978890 (s0,
 * s1 and ra kept at +16). */
SFA_FUNC(089786B4, throw_2b_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[5] = 0x2B;
        c->r[31] = 0x089786E0u; f_0886AE04(c);
        ARG(0) = 2;
        if (c->r[2] == 0) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x2C;
            c->r[31] = 0x08978744u; f_088616EC(c);
        } else {
            *B(c->r[16] + 7) = 2;
            c->r[5] = 0xFFFF0000u;
            *W(c->r[16] + 100) = c->r[5];
            ARG(0) = *W(c->r[16] + 96);
            c->r[6] = 0xFFFF8000u;
            c->r[5] = ARG(0) & c->r[5];
            *W(c->r[16] + 108) = c->r[6];
            if (c->r[5] != 0) {
                ARG(0) = (int32_t)ARG(0) < 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
            ARG(0) = c->r[16]; c->r[5] = 0x2B;
            c->r[31] = 0x0897871Cu; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08978724u; f_0886DDCC(c);
        }
    } else if (ARG(0) == 1) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08978760u; f_08862004(c);
        ARG(0) = c->r[16];
        if (c->r[2] == 0) { c->r[31] = 0x08978770u; f_08861848(c); }
        else { c->r[31] = 0x08978780u; f_0886469C(c); }
    } else {
        c->r[5] = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        c->r[6] = 2;
        ARG(0) &= 0x80;
        if (c->r[5] == c->r[6]) {
            int pin = 0;
            if (ARG(0) != 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x089787A8u; f_08862004(c);
                pin = c->r[2] != 0;
            }
            if (!pin) {
                ARG(0) = c->r[16]; c->r[31] = 0x089787B8u; f_08978890(c);
            } else {
                ARG(0) = *B(c->r[16] + 7);
                c->r[5] = (uint32_t)S16(c->r[16] + 132);
                ARG(0) += 1;
                *B(c->r[16] + 7) = (uint8_t)ARG(0);
                *H(c->r[16] + 22) = (uint16_t)c->r[5];
                *H(c->r[16] + 20) = 0;
                c->r[5] = 0x092E1228u;
                *B(c->r[16] + 73) = 0;
                ARG(0) = 0x1E;
                *B(c->r[5] + 35) = 0x1E;
                ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x19;
                c->r[31] = 0x089787F8u; f_0886E3CC(c);
                ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x19;
                c->r[31] = 0x08978808u; f_0886E3CC(c);
                ARG(0) = c->r[16]; c->r[5] = 0x5A;
                c->r[31] = 0x08978814u; f_0887DD30(c);
                ARG(0) = c->r[16]; c->r[5] = 0x1A;
                c->r[31] = 0x08978820u; f_088616EC(c);
                ARG(0) = c->r[16]; c->r[31] = 0x08978828u; f_0886DDCC(c);
            }
        } else if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08978840u; f_08864740(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x08978858u; f_08978890(c);
            } else {
                *B(c->r[16] + 77) = 0;
                ARG(0) = c->r[16]; c->r[5] = 0x2B;
                c->r[31] = 0x0897886Cu; f_0886B144(c);
                ARG(0) = c->r[16]; c->r[31] = 0x08978874u; f_08861848(c);
                ARG(0) = c->r[16]; c->r[31] = 0x0897887Cu; f_0886DDCC(c);
            }
        }
    }
    tail_s0_s1(c);
}

void f_088212F4(Cpu *c); void f_0880AEA8(Cpu *c);

/* (window): the menu window placed by the page (+1 of 0x0950FF60): 0 / 1 / 2 / 6 / 9 shown (+93) at a
 * height from its table by the page's line (+21 / +22 / +3: 0x08A261C4 / 0x08A261D8 / 0x08A26200 /
 * 0x08A261FC / 0x08A261F0) with its width and size, others hidden; without +89 of 0x08E75910 +128 on. */
SFA_FUNC(08888B38, menu_window_by_page) {
    c->r[6] = 0x0950FF60u;
    c->r[7] = *B(c->r[6] + 1);
    c->r[5] = 0x08E75910u;
    static const struct { uint8_t page, line; uint16_t x, w; uint32_t table; } P[5] = {
        { 0, 21, 0x20, 0x124, 0x08A261C4u }, { 1, 22, 0x20, 0x140, 0x08A261D8u },
        { 2, 22, 0x20, 0xD8, 0x08A26200u }, { 6, 3, 0x40, 0x88, 0x08A261FCu },
        { 9, 22, 0x20, 0x120, 0x08A261F0u } };
    int k;
    for (k = 0; k < 5 && P[k].page != c->r[7]; k++) {}
    if (k < 5) {
        c->r[7] = 1;
        c->r[8] = P[k].x;
        *B(ARG(0) + 93) = 1;
        *H(ARG(0) + 6) = P[k].x;
        c->r[6] = *B(c->r[6] + P[k].line);
        c->r[7] = P[k].table;
        c->r[6] = (uint32_t)S16(c->r[6] + c->r[6] + c->r[7]);
        c->r[7] = P[k].w;
        *H(ARG(0) + 10) = (uint16_t)c->r[6];
        *H(ARG(0) + 14) = P[k].w;
    } else {
        c->r[7] = 1;
        c->r[8] = 9;
        *B(ARG(0) + 93) = 0;
    }
    c->r[6] = (uint32_t)S8(c->r[5] + 89);
    if (c->r[6] == 0) {
        c->r[5] = *B(ARG(0) + 128) + 1;
        *B(ARG(0) + 128) = (uint8_t)c->r[5];
    }
}

/* (badge): the side's (by +53 of 0x08E75910) record's three ranks (+5.. + 1, 0x088212F4 each) into
 * 0x08B02E64.., the badge's look 0x1D / 0x1E / 0x1F by which of them is least, then set up (+4 on,
 * layer 7 at (0x200, 0xF8), 8 frames of 0x1D, +84 0xE8) and its text drawn (0x0880AEA8 (1, +116 of
 * 0x092D9E00 + 0x3A0, 0, 0x1D, 3)) (s0..s5 and ra kept at +32, 0x40 frame). */
SFA_FUNC(088CBD20, rank_badge_setup) {
    c->r[29] -= 0x40;
    c->r[5] = (uint32_t)S8(0x08E75910u + 53);
    *W(c->r[29] + 44) = c->r[19];
    c->r[19] = 0x08B00000u;
    *W(c->r[29] + 48) = c->r[20];
    *W(c->r[29] + 52) = c->r[21];
    c->r[21] = 0x1D;
    c->r[5] &= 1;
    c->r[20] = c->r[19] + 0x2E64;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 56) = c->r[31];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[17] = *W(ARG(0) + 784);
    c->r[18] = 0;
    ARG(0) = c->r[17] + c->r[18];
    do {
        ARG(0) = *B(ARG(0) + 5) + 1;
        c->r[31] = 0x088CBD94u; f_088212F4(c);
        ARG(0) = (c->r[18] << 2) + c->r[20];
        c->r[18] += 1;
        *W(ARG(0)) = c->r[2];
        c->r[18] &= 0xFFFF;
        c->r[4] = (int32_t)c->r[18] < 3;
        if (c->r[4] == 0) break;
        ARG(0) = c->r[17] + c->r[18];
    } while (1);
    c->r[19] = *W(c->r[19] + 11876);
    ARG(0) = *W(c->r[20] + 4);
    c->r[5] = *W(c->r[20] + 8);
    c->r[7] = c->r[19] < ARG(0);
    c->r[6] = *B(c->r[16] + 4);
    if (c->r[7] != 0) {
        ARG(0) = ARG(0) < c->r[5];
        ARG(0) = ARG(0) != 0 ? 0x1F : 0x1E;
        *B(c->r[16] + 13) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[19] < c->r[5];
        int least = ARG(0) != 0;
        ARG(0) = 0x1E;
        *B(c->r[16] + 13) = least ? 0x1E : (uint8_t)c->r[21];
    }
    ARG(0) = c->r[6] + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *H(c->r[16] + 38) = 0;
    *B(c->r[16] + 15) = 0;
    *B(c->r[16] + 11) = 0;
    *B(c->r[16] + 9) = 0;
    *H(c->r[16] + 24) = 7;
    *B(c->r[16] + 14) = 0;
    *H(c->r[16] + 18) = 0x200;
    *H(c->r[16] + 22) = 0xF8;
    *B(c->r[16] + 12) = 0xFF;
    *H(c->r[16] + 82) = 8;
    *H(c->r[16] + 86) = (uint16_t)c->r[21];
    *W(c->r[16] + 148) = 3;
    *W(c->r[16] + 164) = 0;
    *H(c->r[16] + 84) = 0xE8;
    c->r[5] = *W(0x092D9E00u + 116) + 0x3A0;
    ARG(0) = 1; c->r[6] = 0; c->r[7] = 0x1D; c->r[8] = 3;
    c->r[31] = 0x088CBE84u; f_0880AEA8(c);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}

/* (aura, +88 its fighter): every fourth frame (+32 of 0x08E75910 with the side) while +77 spins, the
 * +78 angle stepped by 3 (by +77's sign, kept 0..63) and a 0x25 kind-0 spark from the fighter (its
 * look, 0x3A up and 0x28 in front, +86 the side) thrown along the angle's 0x08A71C0C entry (s0, s1
 * and ra kept at +16). */
SFA_FUNC(08941394, aura_spark_by_angle) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = *B(0x08E75910u + 32);
    c->r[6] = (uint32_t)S8(c->r[17] + 337);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (c->r[5] + c->r[6]) & 3;
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        c->r[5] = ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            ARG(0) += (int32_t)c->r[5] >= 0 ? 0xFFFFFFFDu : 3;
            *B(c->r[16] + 78) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 78) & 0x3F;
            *B(c->r[16] + 78) = (uint8_t)ARG(0);
            ARG(0) = 0x25; c->r[5] = 0;
            c->r[31] = 0x08941414u; f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *W(ARG(0) + 88) = c->r[17];
                *B(ARG(0) + 12) = (uint8_t)S8(c->r[17] + 12);
                *B(ARG(0) + 13) = *B(c->r[17] + 13);
                *B(ARG(0) + 14) = *B(c->r[17] + 14);
                *H(ARG(0) + 18) = (uint16_t)S16(c->r[17] + 18);
                c->r[6] = (uint32_t)S16(c->r[17] + 22);
                c->r[5] = (uint32_t)S16(ARG(0) + 18);
                *H(ARG(0) + 22) = (uint16_t)(c->r[6] + 0x3A);
                c->r[6] = *B(c->r[17] + 11);
                c->r[5] += c->r[6] != 0 ? 0x28 : 0xFFFFFFD8u;
                *H(ARG(0) + 18) = (uint16_t)c->r[5];
                c->r[5] = 1;
                *B(ARG(0) + 9) = 1;
                *H(ARG(0) + 24) = *H(c->r[17] + 24);
                *B(ARG(0) + 11) = *B(c->r[17] + 11);
                c->r[5] = (uint32_t)S8(c->r[17] + 337);
                *H(ARG(0) + 86) = (uint16_t)c->r[5];
                c->r[5] = *W(c->r[17] + 164);
                c->r[6] = 0x08A70000u;
                *W(ARG(0) + 164) = c->r[5];
                c->r[5] = ((uint32_t)S8(c->r[16] + 78) & 0x1F) * 4 + 0x08A71C0Cu;
                c->r[16] = (uint32_t)S16(c->r[5]) << 8;
                c->r[5] = (uint32_t)S16(c->r[5] + 2) << 8;
                c->r[8] = *B(c->r[17] + 11);
                c->r[6] = c->r[16] << 3;
                c->r[7] = c->r[5] << 4;
                if (c->r[8] == 0) {
                    c->r[16] = 0 - c->r[16];
                    c->r[6] = 0 - c->r[6];
                }
                c->r[8] = *W(ARG(0) + 16);
                *W(ARG(0) + 96) = c->r[16];
                c->r[9] = *W(ARG(0) + 20);
                *W(ARG(0) + 100) = c->r[5];
                *W(ARG(0) + 16) = c->r[8] + c->r[6];
                *W(ARG(0) + 20) = c->r[9] + c->r[7];
            }
        }
    }
    tail_s0_s1(c);
}

void f_0886B68C(Cpu *c); void f_0894CBCC(Cpu *c);

/* A CPU fighter's intro (+6 the step; s0 and ra kept at +16, 0x20 frame): 0 faces +697 (action 0);
 * 1 waits for the round (+36 / +28 of 0x092E1228); 2 picks its move (+692 - 1, or rolled with 0x3F ->
 * 4, through pick; a +386 side keeps it under 3, else 5) into +0x334 and its action from act; 3 runs the
 * move's function of fn; 4 counts +82 down and then sets its side's bit in +11 of 0x092E1228; the
 * waits with 0x08861848. ra the six call returns. */
static void cpu_intro_steps(Cpu *c, gaddr pick, gaddr act, gaddr fn, const uint32_t ra[6]) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[31] = ra[0]; f_0886163C(c);
    } else if (ARG(0) == 1) {
        c->r[6] = 2;
        c->r[5] = 0x092E1228u;
        c->r[6] = (uint32_t)S8(c->r[5] + 36);
        if (c->r[6] == 0) {
            c->r[5] = (uint32_t)S8(c->r[5] + 28);
            ARG(0) += 1;
            if (c->r[5] == 0) *B(c->r[16] + 6) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = ra[1]; f_08861848(c);
    } else if (ARG(0) == 2) {
        c->r[6] = 3;
        ARG(0) += 1;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        c->r[5] = 0x3C;
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = 0x3C;
        c->r[5] = (uint32_t)S8(c->r[16] + 692);
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] - 1;
        c->r[5] = (pick + 0x8000) & 0xFFFF0000u;
        if ((int32_t)ARG(0) < 0) {
            c->r[31] = ra[2]; f_08821368(c);
            ARG(0) = c->r[2] & 0x3F;
            c->r[5] = (pick + 0x8000) & 0xFFFF0000u;
            if (ARG(0) == 0) ARG(0) = 4;
        }
        ARG(0) = (ARG(0) & 0xF) + pick;
        c->r[5] = (uint32_t)S8(c->r[16] + 386);
        ARG(0) = (uint32_t)S8(ARG(0));
        if ((int32_t)c->r[5] < 0) {
            c->r[5] = (int32_t)ARG(0) < 3;
            if (c->r[5] == 0) ARG(0) = 5;
        }
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
        c->r[5] = c->r[16] + 0x334;
        c->r[6] = ARG(0) + ARG(0);
        *H(c->r[5]) = (uint16_t)ARG(0);
        c->r[5] = (uint32_t)S16(c->r[6] + act) & 0xFFFF;
        ARG(0) = c->r[16];
        c->r[31] = ra[3]; f_0886163C(c);
    } else if (ARG(0) == 3) {
        c->r[6] = 4;
        ARG(0) = (uint32_t)S16(c->r[16] + 0x334);
        c->r[5] = *W((ARG(0) << 2) + fn);
        uint32_t t = c->r[5];
        ARG(0) = c->r[16];
        c->r[31] = ra[4]; rt_call_indirect(c, t);
    } else if (ARG(0) == 4) {
        c->r[6] = 4;
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        int idle = ARG(0) == 0;
        ARG(0) -= 1;
        if (!idle) {
            c->r[6] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
            c->r[6] = 0x092E0000u;
            if (ARG(0) == 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 337);
                c->r[6] = 0x092E1228u;
                c->r[7] = (uint32_t)S8(c->r[6] + 11);
                ARG(0) = c->r[5] << (ARG(0) & 31);
                ARG(0) = c->r[7] | ARG(0);
                *B(c->r[6] + 11) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = ra[5]; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the CPU intro with the 0x08A5847C picks, 0x08A5848C actions and 0x08A58498 moves. */
SFA_FUNC(0890CC64, cpu_intro_a) {
    static const uint32_t ra[6] = { 0x0890CC9Cu, 0x0890CCD8u, 0x0890CD18u, 0x0890CD80u, 0x0890CDB4u, 0x0890CE04u };
    cpu_intro_steps(c, 0x08A5847Cu, 0x08A5848Cu, 0x08A58498u, ra);
}

/* (fighter): the CPU intro with the 0x08A8324C picks, 0x08A8325C actions and 0x08A83268 moves. */
SFA_FUNC(089568A0, cpu_intro_b) {
    static const uint32_t ra[6] = { 0x089568D8u, 0x08956914u, 0x08956954u, 0x089569BCu, 0x089569F0u, 0x08956A40u };
    cpu_intro_steps(c, 0x08A8324Cu, 0x08A8325Cu, 0x08A83268u, ra);
}

/* (fighter, +92 the rival): the 0xB2 grab: step 0 the next step with 0; step 1 on a +75 hit 0x0886A6D4
 * (0xB2) (failing: step on with 1) facing its rival (a CPU turned toward it, a player by +752 bit 1)
 * with 3; step 2 on +76 or a +77 hit (0x0886B68C with +77 + 0xB2, both shaken 9 / 10, unless the
 * rival's +698) the throw (step on, 0x0886B144 0xB2, both 9 / 8), then 0x08861848; step 3 0x0894CBCC on a
 * +75 hit, else 0x08861848; then 0x0886DDCC (s0, s1 and ra kept at +16). */
SFA_FUNC(0894C730, grab_steps_b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    int tail_1848 = 0;
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[31] = 0x0894C764u; f_088616EC(c);
    } else if (ARG(0) == 1) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        ARG(0) += 1;
        if ((int32_t)c->r[5] >= 0) {
            tail_1848 = 1;
        } else {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[5] = 0xB2;
            c->r[31] = 0x0894C794u; f_0886A6D4(c);
            if (c->r[2] == 0) {
                c->r[5] = *B(c->r[16] + 7) + 1;
                ARG(0) = c->r[16];
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                c->r[5] = 1;
                c->r[31] = 0x0894C7B4u; f_088616EC(c);
            } else {
                ARG(0) = (uint32_t)S8(c->r[16] + 373);
                int flip;
                if (ARG(0) != 0) {
                    *B(c->r[16] + 11) = 0;
                    ARG(0) = c->r[16]; c->r[31] = 0x0894C7D0u; f_08821330(c);
                    ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
                    c->r[5] = (uint32_t)S16(c->r[16] + 18);
                    flip = (int32_t)c->r[5] < (int32_t)ARG(0);
                } else {
                    flip = (*H(c->r[16] + 752) & 1) != 0;
                }
                if (flip) {
                    ARG(0) = *B(c->r[16] + 11) ^ 1;
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                }
                ARG(0) = c->r[16]; c->r[5] = 3;
                c->r[31] = 0x0894C818u; f_088616EC(c);
            }
        }
    } else if (ARG(0) == 2) {
        ARG(0) = (uint32_t)S8(c->r[16] + 76);
        int throw_it = ARG(0) != 0;
        if (!throw_it) {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            c->r[5] = ARG(0) + 0xB2;
            if (ARG(0) != 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x0894C848u; f_0886B68C(c);
                *B(c->r[16] + 77) = 0;
                ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 0xA;
                c->r[31] = 0x0894C85Cu; f_0886E3CC(c);
                ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 0xA;
                c->r[31] = 0x0894C86Cu; f_0886E3CC(c);
                ARG(0) = (uint32_t)S8(c->r[17] + 698);
                throw_it = ARG(0) == 0;
            }
        }
        if (throw_it) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0xB2;
            c->r[31] = 0x0894C890u; f_0886B144(c);
            ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 8;
            c->r[31] = 0x0894C8A0u; f_0886E3CC(c);
            ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 8;
            c->r[31] = 0x0894C8B0u; f_0886E3CC(c);
        }
        tail_1848 = 1;
    } else if (ARG(0) == 3) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894C8DCu; f_0894CBCC(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x0894C8ECu; f_08861848(c); }
    } else {
        c->r[5] = 3;
    }
    if (tail_1848) { ARG(0) = c->r[16]; c->r[31] = 0x0894C8B8u; f_08861848(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x0894C8F4u; f_0886DDCC(c);
    tail_s0_s1(c);
}

void f_08877258(Cpu *c); void f_088D3EC0(Cpu *c); void f_088D4144(Cpu *c); void f_0886AAE8(Cpu *c);
void f_088D2DBC(Cpu *c); void f_088D3960(Cpu *c); void f_089C4CFC(Cpu *c);

/* (fighter, +92 the holder): r2 1 when the hold (+240) is over: at once while the round is stopping
 * (+13 of 0x092E1228); otherwise the holder struggles (a CPU by 0x08877258 (0x08A22920), a player by
 * its +760 keys: direction keys 3 off, buttons (0x3F0) 1 more, each marking +670 8 / +669 / +605 2) and
 * the hold counts one down, over below 0 (s0, s1 and ra kept at +16). */
SFA_FUNC(0886B954, hold_struggle) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E0000u;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(0x092E1228u + 13);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    int over = 0;
    if (c->r[5] != 0) {
        *H(c->r[16] + 240) = 0;
        over = 1;
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 373);
    if (ARG(0) == 0) {
        ARG(0) = *H(c->r[17] + 760);
        c->r[5] = 8;
        if (ARG(0) != 0) {
            c->r[6] = 2;
            *B(c->r[17] + 670) = 8;
            *B(c->r[17] + 669) = 2;
            ARG(0) &= 0xF;
            *B(c->r[17] + 605) = 2;
            if (ARG(0) != 0) {
                ARG(0) = (uint32_t)S16(c->r[16] + 240) - 3;
                c->r[5] = ARG(0) << 16;
                *H(c->r[16] + 240) = (uint16_t)ARG(0);
                if ((int32_t)c->r[5] < 0) { *H(c->r[16] + 240) = 0; over = 1; goto out; }
            }
            ARG(0) = *H(c->r[17] + 760) & 0x3F0;
            if (ARG(0) != 0) {
                ARG(0) = (uint32_t)S16(c->r[16] + 240) - 1;
                c->r[5] = ARG(0) << 16;
                *H(c->r[16] + 240) = (uint16_t)ARG(0);
                if ((int32_t)c->r[5] < 0) { *H(c->r[16] + 240) = 0; over = 1; goto out; }
            }
        }
    } else {
        ARG(0) = c->r[16]; c->r[5] = 0x08A22920u;
        c->r[31] = 0x0886BAA8u; f_08877258(c);
        ARG(0) = 8;
        if (c->r[2] != 0) {
            c->r[5] = 2;
            *B(c->r[17] + 670) = 8;
            *B(c->r[17] + 669) = 2;
            *B(c->r[17] + 605) = 2;
            ARG(0) = (uint32_t)S16(c->r[16] + 240) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 240) = (uint16_t)ARG(0);
            if ((int32_t)c->r[5] < 0) { *H(c->r[16] + 240) = 0; over = 1; goto out; }
        }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 240) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 240) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) { *H(c->r[16] + 240) = 0; over = 1; }
out:
    c->r[2] = over ? 1 : 0;
    tail_s0_s1(c);
}

/* A 0x16 piece of the three-part shadow: the fighter's look (+338 / +12 / +13 / +14 / +24 / +38 /
 * +15), +72 1, its floor (+132) and its part (+73), linked to the fighter (+88) and next (+92). */
static void shadow_part(Cpu *c, gaddr p, uint32_t part, int part_first, gaddr next, int mark78) {
    if (part_first) {
        ARG(0) = (uint32_t)S8(c->r[16] + 338);
        *B(p + 73) = (uint8_t)part;
        *B(p + 3) = (uint8_t)ARG(0);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 338);
        *B(p + 3) = (uint8_t)ARG(0);
        *B(p + 73) = (uint8_t)part;
    }
    *W(p + 88) = c->r[16];
    *W(p + 92) = next;
    *B(p + 12) = (uint8_t)S8(c->r[16] + 12);
    *B(p + 13) = *B(c->r[16] + 13);
    c->r[5] = 1;
    *B(p + 14) = *B(c->r[16] + 14);
    ARG(0) = *H(c->r[16] + 24);
    *B(p + 72) = 1;
    *H(p + 24) = (uint16_t)ARG(0);
    *H(p + 38) = (uint16_t)S16(c->r[16] + 38);
    *B(p + 15) = *B(c->r[16] + 15);
    *H(p + 22) = (uint16_t)S16(c->r[16] + 132);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if (mark78) { c->r[6] = 2; *B(p + 78) = 2; }
    *H(p + 132) = (uint16_t)ARG(0);
}

/* (fighter): from stage 3 (+0x7AF3 of 0x09510000) its three 0x16 shadow parts (3 with the third
 * linked, 4 and 6 with the second) (s0..s2 and ra kept at +16). */
SFA_FUNC(08979D80, fighter_shadow_parts) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x09510000u + 30451);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < 3;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    int early = ARG(0) != 0;
    ARG(0) = 0x16;
    if (!early) {
        c->r[5] = 0;
        c->r[31] = 0x08979DB4u; f_08822EAC(c);
        c->r[17] = c->r[2];
        ARG(0) = 0x16; c->r[5] = 0;
        c->r[31] = 0x08979DC4u; f_08822EAC(c);
        c->r[18] = c->r[2];
        ARG(0) = 0x16; c->r[5] = 0;
        c->r[31] = 0x08979DD4u; f_08822EAC(c);
        shadow_part(c, c->r[18], 3, 0, c->r[2], 1);
        shadow_part(c, c->r[2], 4, 0, c->r[18], 0);
        c->r[6] = 6;
        shadow_part(c, c->r[17], 6, 1, c->r[18], 0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): a grab try after 0x088D3EC0: +123 negative (or a missed / taken target by 0x088D4144,
 * then +123 -1) falls back (+7 on, -3 back by the facing, 6 up, -0x6000, action 0x21); +123 1 holds the
 * target (+92, +7 6, 0x0886AAE8 with +224 + 0x960, both freed, 0x089C4CFC 1, 0x088D2E04 0xF, action
 * 0x23, +282 set, the speeds cleared); otherwise lands by 0x088D35D0 (+7 5, action 0x22) (s0..s2 and
 * ra kept at +16). */
SFA_FUNC(089C2660, grab_try_or_fall_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C267Cu; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    c->r[17] = 1;
    int back = (int32_t)ARG(0) < 0;
    if (!back && ARG(0) == c->r[17]) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C26F8u; f_088D4144(c);
        c->r[18] = c->r[2];
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[18] == 0 || S8(c->r[18] + 135) != 0) {
            ARG(0) = 0xFFFFFFFFu;
            *B(c->r[16] + 123) = 0xFF;
            back = 1;
        } else {
            *W(c->r[16] + 92) = c->r[18];
            ARG(0) = 6;
            c->r[6] = *W(c->r[16] + 224);
            *B(c->r[16] + 7) = 6;
            c->r[6] += 0x960;
            ARG(0) = c->r[16]; c->r[5] = c->r[18];
            c->r[31] = 0x089C2738u; f_0886AAE8(c);
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x089C2744u; f_088D36D0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089C274Cu; f_088D2DBC(c);
            ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0;
            c->r[31] = 0x089C275Cu; f_088D3960(c);
            *B(c->r[18] + 73) = 0;
            *B(c->r[18] + 698) = 0;
            *B(c->r[18] + 696) = 0;
            ARG(0) = c->r[16]; c->r[5] = 1;
            c->r[31] = 0x089C2774u; f_089C4CFC(c);
            ARG(0) = c->r[16]; c->r[5] = 0xF;
            c->r[31] = 0x089C2780u; f_088D2E04(c);
            ARG(0) = c->r[16]; c->r[5] = 0x23;
            c->r[31] = 0x089C278Cu; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089C2794u; f_0886DDCC(c);
            *B(c->r[16] + 282) = (uint8_t)c->r[17];
            *W(c->r[16] + 108) = 0;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
    } else if (!back) {
        ARG(0) = c->r[16]; c->r[31] = 0x089C27C8u; f_08862004(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089C27D0u; f_088D35D0(c);
        if (c->r[2] == c->r[17]) {
            *B(c->r[16] + 73) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x089C27E4u; f_088D36D0(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089C27ECu; f_088D2DBC(c);
            ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0;
            c->r[31] = 0x089C27FCu; f_088D3960(c);
            ARG(0) = 5;
            *B(c->r[16] + 7) = 5;
            ARG(0) = c->r[16]; c->r[5] = 0x22;
            c->r[31] = 0x089C2810u; f_088616EC(c);
        }
    }
    if (back) {
        ARG(0) = *B(c->r[16] + 7) + 1;
        c->r[5] = 0xFFFD0000u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x60000;
        *W(c->r[16] + 100) = ARG(0);
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = c->r[5];
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[5] = 0x21;
        c->r[31] = 0x089C26D0u; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* The character slot for 0x088C0B70: (the cursor half + look - base) wrapped by 38, its 20-byte row
 * of 0x08A05AA8 at col. */
static uint32_t slot_char(Cpu *c, gaddr cursor, uint32_t base, uint32_t col) {
    c->r[5] = (uint32_t)S16(cursor);
    c->r[7] = 0x08A00000u;
    c->r[5] = (c->r[5] + c->r[6] - base) & 0xFF;
    c->r[8] = (int32_t)c->r[5] < 38;
    c->r[6] = c->r[7] + 0x5AA8;
    if (c->r[8] == 0) c->r[5] = (c->r[5] - 38) & 0xFF;
    c->r[7] = c->r[5] << 4;
    c->r[5] = c->r[7] + (c->r[5] << 2) + c->r[6];
    return (uint32_t)S8(c->r[5] + col) & 0xFF;
}

/* (portrait): looks 13..20 (+3) show the character under the select cursor (0x08B02E2C: +8 the side,
 * +4 / +6 its cursors) through the 0x089FFE18 table (13.. / 17.. bases); its +84 frame (0x08ACCC60 +
 * 0x80) and +11 facing (0x08ACCC8A) by it. */
SFA_FUNC(088C0B70, portrait_by_cursor) {
    c->r[6] = *B(ARG(0) + 3);
    c->r[5] = c->r[6] - 13;
    c->r[7] = c->r[5] < 8u;
    c->r[8] = c->r[5];
    if (c->r[7] != 0) {
        c->r[5] = 0x08B02E2Cu;
        c->r[8] <<= 2;
        c->r[1] = *W(0x08A00000u + c->r[8] - 488);
        uint32_t t = c->r[1];
        c->r[7] = (uint32_t)S16(c->r[5] + 8);
        switch (t) {
        case 0x088C0BA4u:
            if (c->r[7] == 0) c->r[5] = slot_char(c, 0x08B02E30u, 13, 768);
            else if (c->r[7] == 1) c->r[5] = slot_char(c, 0x08B02E32u, 13, 4568);
            else c->r[8] = 1;
            break;
        case 0x088C0C3Cu:
            if (c->r[7] == 0) c->r[5] = slot_char(c, 0x08B02E30u, 17, 8);
            else if (c->r[7] == 1) c->r[5] = slot_char(c, 0x08B02E32u, 17, 1528);
            else c->r[8] = 1;
            break;
        default:
            rt_bad_jump(c, t, 0x088C0B9Cu);
            return;
        }
    }
    c->r[6] = 0x08AD0000u;
    c->r[6] = *B(c->r[5] + 0x08ACCC60u);
    c->r[7] = 0x08AD0000u;
    c->r[6] += 0x80;
    *H(ARG(0) + 84) = (uint16_t)c->r[6];
    c->r[6] = 0x08ACCC8Au;
    c->r[5] = *B(c->r[5] + c->r[6]);
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
}

void f_0887CAD0(Cpu *c); void f_08822D2C(Cpu *c); void f_089CCEC0(Cpu *c);

/* The same with the timer half at 0x08B02E4E. */
SFA_FUNC(088C3224, index_by_pad_repeat_2e4e) {
    static const uint32_t ra[4] = { 0x088C32B8u, 0x088C32F0u, 0x088C3358u, 0x088C33A4u };
    index_by_pad_repeat_h(c, 0x08B02E4Eu, ra);
}

/* (pad, index, last): as index_by_pad_repeat_h with a byte timer at timer (as 0x0883DB08, batch
 * 476). */
static void index_by_pad_repeat_b(Cpu *c, gaddr timer, const uint32_t ra[4]) {
    c->r[29] -= 0x80;
    *W(c->r[29] + 108) = c->r[17];
    c->r[17] = c->r[6] << 24;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 60 + 4 * k) = *W(ARG(0) + 4 * (uint32_t)k);
    ARG(0) = *W(c->r[29] + 72);
    c->r[17] = (uint32_t)((int32_t)c->r[17] >> 24);
    c->r[6] = ARG(0) & 8;
    *W(c->r[29] + 104) = c->r[16];
    *W(c->r[29] + 112) = c->r[18];
    *W(c->r[29] + 116) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] != 0) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = ra[0]; f_0887C4CC(c);
        c->r[5] = timer - 6;
        ARG(0) = 0x14;
        c->r[16] -= 1;
        *B(timer) = 0x14;
        if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
    } else if ((ARG(0) & 4) != 0) {
        ARG(0) = 0; c->r[5] = 0x38; c->r[6] = 0xC0;
        c->r[31] = ra[1]; f_0887C4CC(c);
        c->r[5] = timer - 6;
        ARG(0) = 0x14;
        c->r[16] += 1;
        *B(timer) = 0x14;
        ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
        if (ARG(0) != 0) c->r[16] = 0;
    } else {
        ARG(0) = *W(c->r[29] + 64);
        c->r[5] = ARG(0) & 8;
        int back = c->r[5] != 0;
        ARG(0) &= 4;
        c->r[18] = 0x08B00000u;
        if (back || ARG(0) != 0) {
            c->r[18] = timer - 6;
            ARG(0) = (uint32_t)S8(timer) - 1;
            c->r[5] = ARG(0) << 24;
            *B(timer) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
            int due = (int32_t)ARG(0) < 0;
            ARG(0) = 0;
            if (due) {
                c->r[5] = 0x38; c->r[6] = 0xC0;
                c->r[31] = back ? ra[2] : ra[3]; f_0887C4CC(c);
                ARG(0) = 6;
                if (back) {
                    c->r[16] -= 1;
                    *B(timer) = 6;
                    if ((int32_t)c->r[16] < 0) c->r[16] = c->r[17];
                } else {
                    c->r[16] += 1;
                    *B(timer) = 6;
                    ARG(0) = (int32_t)c->r[17] < (int32_t)c->r[16];
                    if (ARG(0) != 0) c->r[16] = 0;
                }
            }
        }
    }
    c->r[2] = c->r[16];
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[18] = *W(c->r[29] + 112);
    c->r[31] = *W(c->r[29] + 116);
    c->r[29] += 0x80;
}

/* The same with the byte timer at 0x08B02E76. */
SFA_FUNC(088CD2D8, index_by_pad_repeat_2e76) {
    static const uint32_t ra[4] = { 0x088CD36Cu, 0x088CD3A4u, 0x088CD40Cu, 0x088CD458u };
    index_by_pad_repeat_b(c, 0x08B02E76u, ra);
}

/* (fighter): three 0x22 trail images of it (0x08822D2C) behind its +337 colour set (0x0887CAD0, +96),
 * each with its look (+14 / +12 / +13 shaded by +338: 0x14 three on, 0x29 six on, others -2 / four on),
 * its delay (+82: +664 doubled per image, the last +662), +255 5, +347 / +80 1, +122 / +121 / +81 /
 * +86 / +164 from it (+12 1 for +593 4), +608 the newest and 0x089CCEC0 for character 0x29 (s0..s7, fp
 * and ra kept at +16, 0x40 frame). */
SFA_FUNC(0886E9A0, trail_images) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    for (int k = 1; k < 8; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 48) = c->r[30];
    *W(c->r[29] + 52) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[31] = 0x0886E9D8u; f_0887CAD0(c);
    c->r[17] = c->r[2];
    c->r[18] = 0;
    c->r[19] = 2;
    c->r[20] = 0x29;
    c->r[21] = 0xFFFFFFFEu;
    c->r[22] = 5;
    c->r[23] = 1;
    c->r[30] = 4;
    ARG(0) = c->r[16];
    do {
        c->r[5] = 0x22; c->r[6] = 0;
        c->r[31] = 0x0886EA08u; f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 14) = *B(c->r[16] + 14);
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            *W(ARG(0) + 96) = c->r[17];
            *B(ARG(0) + 78) = (uint8_t)c->r[5];
            if (c->r[18] == c->r[19]) c->r[5] = (uint32_t)S16(c->r[16] + 662);
            else c->r[5] = (uint32_t)S16(c->r[16] + 664) << (c->r[18] & 31);
            *H(ARG(0) + 82) = (uint16_t)c->r[5];
            *W(ARG(0) + 88) = c->r[16];
            *B(ARG(0) + 12) = (uint8_t)S8(c->r[16] + 12);
            c->r[5] = (uint32_t)S8(c->r[16] + 338);
            uint32_t up;
            if ((int32_t)c->r[5] < 21 ? (int32_t)c->r[5] >= 20 : c->r[5] == c->r[20]) {
                *B(ARG(0) + 12) = (uint8_t)S8(c->r[16] + 12);
                up = (int32_t)c->r[5] < 21 ? 3 : 6;
            } else {
                *B(ARG(0) + 12) = (uint8_t)c->r[21];
                up = 4;
            }
            c->r[5] = *B(c->r[16] + 13) + up;
            *B(ARG(0) + 13) = (uint8_t)c->r[5];
            *B(ARG(0) + 255) = (uint8_t)c->r[22];
            *B(ARG(0) + 347) = (uint8_t)c->r[23];
            *B(ARG(0) + 122) = (uint8_t)S8(c->r[16] + 122);
            c->r[5] = (uint32_t)S8(c->r[16] + 121);
            *B(ARG(0) + 80) = (uint8_t)c->r[23];
            *B(ARG(0) + 121) = (uint8_t)c->r[5];
            *B(ARG(0) + 81) = (uint8_t)S8(c->r[16] + 81);
            *H(ARG(0) + 86) = *H(c->r[16] + 86);
            *W(ARG(0) + 164) = *W(c->r[16] + 164);
            c->r[5] = (uint32_t)S8(c->r[16] + 593);
            *W(c->r[16] + 608) = ARG(0);
            if (c->r[5] == c->r[30]) *B(ARG(0) + 12) = (uint8_t)c->r[23];
            c->r[5] = (uint32_t)S8(c->r[16] + 338);
            if (c->r[5] == c->r[20]) { c->r[31] = 0x0886EB08u; f_089CCEC0(c); }
        }
        c->r[18] += 1;
        ARG(0) = (int32_t)c->r[18] < 3;
        if (ARG(0) == 0) break;
        ARG(0) = c->r[16];
    } while (1);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[30] = *W(c->r[29] + 48);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

void f_089F33E4(Cpu *c); void f_088B99B0(Cpu *c); void f_0886DEC8(Cpu *c);

/* The four-lines menu's end from its third line (as 0x088B99B0, batch 476, from 0x088B99CC). */
static void four_lines_from_third(Cpu *c) {
    ARG(0) = c->r[21]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xA8;
    if (c->r[17] == 9) { c->r[8] = 0xB; c->r[31] = 0x088B99ECu; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B9A08u; }
    f_0880A6CC(c);
    ARG(0) = c->r[22]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xB8;
    if (c->r[17] == c->r[30]) { c->r[8] = 0xB; c->r[31] = 0x088B9A28u; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B9A48u; }
    f_0880A6CC(c);
    ARG(0) = c->r[23]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xC8;
    if (c->r[17] == 0xB) { c->r[8] = 0xB; c->r[31] = 0x088B9A6Cu; }
    else { c->r[8] = 0xA; c->r[31] = 0x088B9A98u; }
    f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[18] + 4);
    c->r[5] = ARG(0) << 4;
    ARG(0) <<= 2;
    c->r[16] = c->r[20] + c->r[5] + ARG(0);
    c->r[18] = 0x08A37B44u;
    c->r[17] = 0;
    do {
        ARG(0) = *H(c->r[16]);
        c->r[5] = (int32_t)ARG(0) < 15;
        c->r[16] += 2;
        if (c->r[5] == 0) {
            ARG(0) = *W((ARG(0) << 2) + c->r[18]);
            c->r[7] = (c->r[17] << 4) + 0x18;
            c->r[5] = 1; c->r[6] = 0xB0; c->r[8] = 0xB;
            c->r[31] = 0x088B9AECu; f_0880A6CC(c);
        }
        c->r[17] = (c->r[17] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[17] < 7;
    } while (ARG(0) != 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[30] = *W(c->r[29] + 64);
    c->r[31] = *W(c->r[29] + 68);
    c->r[29] += 0x50;
}

/* (tail): the menu's five lines from y 0x88: s0's line dim, then s3's lit for line 8 (else
 * 0x088B99B0 draws it and the rest) and the rest as 0x088B99B0 from its third line. */
SFA_FUNC(088B996C, menu_five_lines_tail) {
    ARG(0) = c->r[16]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0x88; c->r[8] = 0xA;
    c->r[31] = 0x088B9984u; f_0880A6CC(c);
    ARG(0) = 8;
    if (c->r[17] != ARG(0)) {
        ARG(0) = c->r[19];
        f_088B99B0(c);
        return;
    }
    ARG(0) = c->r[19]; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0x98; c->r[8] = 0xB;
    c->r[31] = 0x088B99A8u; f_0880A6CC(c);
    ARG(0) = 9;
    four_lines_from_third(c);
}

/* The slot of the 7-byte rows at 0x08B03F18 for a number by the 8-entry list 0x08B03F50 (the last
 * entry from 7 down that matches it), the first row when none does; i is the register the search
 * counts with, j the one it reads through. */
static uint32_t row_for(Cpu *c, int i, int j, uint32_t want) {
    c->r[i] = 7;
    c->r[j] = c->r[i] + c->r[17];
    for (;;) {
        c->r[j] = (uint32_t)S8(c->r[j]);
        if (c->r[j] == want) {
            c->r[j] = c->r[i] << 3;
            return c->r[j] - c->r[i] + c->r[19];
        }
        c->r[i] -= 1;
        c->r[j] = c->r[i] + c->r[17];
        if ((int32_t)c->r[i] < 0) return c->r[19];
    }
}

/* (entry, +37 its column): for a +43 4 / 5 entry the column of the 7 x 8 table at 0x08B03EE0 cleared
 * (-1) and then, for each row still unmatched (negative), the first later row with a negative cell
 * whose 7-byte name row (0x08B03F18 by the 0x08B03F50 list) equals its own by 0x089F33E4 over the
 * column's length is paired with it (each cell the other's row) (s0..s7, fp and ra kept at +20,
 * 0x40 frame). */
SFA_FUNC(088E5C28, pair_matching_rows) {
    c->r[29] -= 0x40;
    c->r[5] = *B(ARG(0) + 43);
    c->r[6] = 4;
    for (int k = 0; k < 8; k++) *W(c->r[29] + 20 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 52) = c->r[30];
    *W(c->r[29] + 56) = c->r[31];
    int go = c->r[5] == c->r[6];
    c->r[6] = 5;
    if (!go && c->r[5] != c->r[6]) goto out;
    c->r[22] = *B(ARG(0) + 37);
    c->r[7] = 0x08B00000u;
    if (c->r[22] == 0) goto out;
    c->r[5] = c->r[22] + 0x31;
    c->r[7] += 0x3EE0;
    c->r[6] = 7;
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] += c->r[7];
    do {
        *B(c->r[5]) = 0xFF;
        c->r[6] -= 1;
        c->r[5] -= 7;
    } while ((int32_t)c->r[6] >= 0);
    c->r[17] = 0x08B03F50u;
    c->r[19] = 0x08B03F18u;
    *W(c->r[29] + 16) = c->r[7];
    c->r[21] = 0;
    c->r[30] = c->r[22] + c->r[7];
    do {
        ARG(0) = (uint32_t)S8(c->r[30]);
        c->r[23] = c->r[21] + 1;
        if ((int32_t)ARG(0) < 0) {
            c->r[20] = row_for(c, 20, 4, c->r[21]);
            c->r[16] = c->r[23];
            ARG(0) = (int32_t)c->r[16] < 8;
            if (ARG(0) != 0) {
                ARG(0) = c->r[23] << 3;
                c->r[18] = *W(c->r[29] + 16);
                ARG(0) = ARG(0) - c->r[23] + c->r[22];
                c->r[18] = ARG(0) + c->r[18];
                do {
                    ARG(0) = (uint32_t)S8(c->r[18]);
                    if ((int32_t)ARG(0) < 0) {
                        ARG(0) = row_for(c, 4, 5, c->r[16]);
                        c->r[5] = ARG(0);
                        ARG(0) = c->r[20];
                        c->r[6] = c->r[22];
                        c->r[31] = 0x088E5D64u; f_089F33E4(c);
                        if (c->r[2] == 0) {
                            *B(c->r[18]) = (uint8_t)c->r[21];
                            *B(c->r[30]) = (uint8_t)c->r[16];
                            break;
                        }
                    } else {
                        ARG(0) = 7;
                    }
                    c->r[16] += 1;
                    ARG(0) = (int32_t)c->r[16] < 8;
                    c->r[18] += 7;
                } while (ARG(0) != 0);
            }
        }
        c->r[21] = c->r[23];
        ARG(0) = (int32_t)c->r[21] < 7;
        c->r[30] += 7;
    } while (ARG(0) != 0);
out:
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 20 + 4 * k);
    c->r[30] = *W(c->r[29] + 52);
    c->r[31] = *W(c->r[29] + 56);
    c->r[29] += 0x40;
}

/* (fighter, +92 the rival): the 0x2A throw: step 0 starts it by 0x0886AE04 (+7 2, turned by the +96
 * speed, action 0x2D, 0x0886DEC8) or misses (step on, 0x2C); step 1 lands by 0x08862004 (0x0886469C)
 * or goes on; step 2 on +76 drops (+7 3, -0x8000 fall); step 3 lands pinning both (+22 the floor, +35
 * of 0x092E1228 0x1E, 0x0886E3CC (10, 20) on both, 0x0886B68C 0x35), then 0x08861848 unless +77; later
 * a hit 0x08864740, a +77 0x0886B144 (0x2A) with 0x08861848, else 0x08978890 (s0, s1 and ra kept at
 * +16). */
SFA_FUNC(089784BC, throw_2a_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[5] = 0x2A;
        c->r[31] = 0x089784E8u; f_0886AE04(c);
        c->r[5] = 2;
        if (c->r[2] == 0) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x2C;
            c->r[31] = 0x08978544u; f_088616EC(c);
        } else {
            ARG(0) = *W(c->r[16] + 96);
            *B(c->r[16] + 7) = 2;
            c->r[5] = ARG(0) & 0xFFFF0000u;
            ARG(0) = (int32_t)ARG(0) < 0;
            if (c->r[5] != 0) {
                ARG(0) ^= 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
            ARG(0) = c->r[16]; c->r[5] = 0x2D;
            c->r[31] = 0x0897851Cu; f_088616EC(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08978524u; f_0886DEC8(c);
        }
    } else if (ARG(0) == 1) {
        c->r[5] = 2;
        ARG(0) = c->r[16]; c->r[31] = 0x08978560u; f_08862004(c);
        ARG(0) = c->r[16];
        if (c->r[2] != 0) { c->r[31] = 0x08978580u; f_0886469C(c); }
        else { c->r[31] = 0x08978570u; f_08861848(c); }
    } else if (ARG(0) == 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 76);
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 0xFFFF8000u;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089785B4u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089785BCu; f_0886DDCC(c);
    } else if (ARG(0) == 3) {
        c->r[5] = 3;
        ARG(0) = c->r[16]; c->r[31] = 0x089785D4u; f_08862004(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            *H(c->r[16] + 20) = 0;
            c->r[5] = 0x092E1228u;
            *B(c->r[16] + 73) = 0;
            ARG(0) = 0x1E;
            *B(c->r[5] + 35) = 0x1E;
            ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x14;
            c->r[31] = 0x08978618u; f_0886E3CC(c);
            ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x14;
            c->r[31] = 0x08978628u; f_0886E3CC(c);
            ARG(0) = c->r[16]; c->r[5] = 0x35;
            c->r[31] = 0x08978634u; f_0886B68C(c);
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08978648u; f_08861848(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x08978650u; f_0886DDCC(c);
    } else {
        c->r[5] = 3;
        ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0897866Cu; f_08864740(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x08978684u; f_08978890(c);
            } else {
                *B(c->r[16] + 77) = 0;
                ARG(0) = c->r[16]; c->r[5] = 0x2A;
                c->r[31] = 0x08978698u; f_0886B144(c);
                ARG(0) = c->r[16]; c->r[31] = 0x089786A0u; f_08861848(c);
            }
        }
    }
    tail_s0_s1(c);
}

void f_0890CC44(Cpu *c); void f_08837098(Cpu *c); void f_0890C634(Cpu *c); void f_0886CA2C(Cpu *c);
void f_08861674(Cpu *c); void f_0886D678(Cpu *c); void f_0887E4A0(Cpu *c);

/* (fighter): the drop-in entry: step 0 falls (+16 by +96, +96 by +104, 0x0890CC44) to its floor
 * (+132), then lands (the move state cleared, +35 of 0x092E1228 and +0x336 10, 0x0887C408 (+337,
 * 0x20B)); 1 the pose (look 7, 0x08837098, facing +697, action 0x22); 2 on a +75 hit the taunt (+0x33A
 * 0x1E, +235, action 0x23); 3 slides 8 forward until +0x33A runs out, then action 0x24; 4 0x0890C634
 * (s0 and ra kept at +16). */
SFA_FUNC(0890BD74, drop_in_entry) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0890BD98u; f_0890CC44(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (c->r[5] != 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = *W(c->r[16] + 104);
            *W(c->r[16] + 16) = ARG(0) + c->r[5];
            ARG(0) = c->r[5] + c->r[6];
            *W(c->r[16] + 96) = ARG(0);
        } else {
            c->r[5] = *B(c->r[16] + 7);
            *B(c->r[16] + 270) = 0;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *B(c->r[16] + 562) = 0;
            *B(c->r[16] + 560) = 0;
            c->r[5] = 0;
            *B(c->r[16] + 561) = 0;
            *B(c->r[16] + 73) = 0;
            *H(c->r[16] + 778) = 0;
            *B(c->r[16] + 125) = 0;
            *B(c->r[16] + 126) = 0;
            *B(c->r[16] + 656) = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            c->r[5] = 0x092E1228u;
            ARG(0) = 0xA;
            c->r[6] = c->r[16] + 0x334;
            *B(c->r[5] + 35) = 0xA;
            *B(c->r[6] + 2) = 0xA;
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            ARG(0) = c->r[16]; c->r[6] = 0x20B;
            c->r[31] = 0x0890BE2Cu; f_0887C408(c);
        }
    } else if (ARG(0) == 1) {
        c->r[6] = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 7;
        c->r[31] = 0x0890BE50u; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0890BE58u; f_08837098(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        c->r[5] = 0x22;
        c->r[31] = 0x0890BE6Cu; f_088616EC(c);
    } else if (ARG(0) == 2) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        ARG(0) += 1;
        if ((int32_t)c->r[6] >= 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0890BE90u; f_08861848(c);
        } else {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = 0x1E;
            c->r[6] = c->r[16] + 0x334;
            *B(c->r[6] + 6) = 0x1E;
            *B(c->r[16] + 235) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[5] = 0x23;
            c->r[31] = 0x0890BEB8u; f_088616EC(c);
        }
    } else if (ARG(0) == 3) {
        ARG(0) = c->r[16] + 0x334;
        c->r[5] = (uint32_t)S8(ARG(0) + 6) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if ((int32_t)ARG(0) < 0) {
            c->r[5] = *B(c->r[16] + 7) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x24;
            c->r[31] = 0x0890BF30u; f_088616EC(c);
        } else {
            c->r[6] = *B(c->r[16] + 11);
            c->r[5] = *W(c->r[16] + 16);
            ARG(0) = 0x80000;
            ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = c->r[16]; c->r[31] = 0x0890BF14u; f_08861848(c);
        }
    } else if (ARG(0) == 4) {
        c->r[5] = 4;
        ARG(0) = c->r[16]; c->r[31] = 0x0890BF48u; f_0890C634(c);
    } else {
        c->r[5] = 4;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the lunge: step 0 faces +697 (+235, 0x08863114, look +194) with action 0xC + +194 (no
 * +193), 0xF + +194 (+194 not 1), or for +194 1 with +290 bit 2 the 0x1E dash (+7 2, +502, look 1 unless
 * +540); 1 0x0886D678; 2 on +77 the lunge speed (0xD0000 / -0xD000 by the facing); 3 slides to a stop
 * (+7 4, the place's low half clear) with 0x0887E4A0 (-0x30, 0) every fourth frame; 4 0x08864740 on a
 * +75 hit; the waits with 0x08861848 (s0, s1 and ra kept at +16). */
SFA_FUNC(089188CC, lunge_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 696) = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 235) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0891890Cu; f_08863114(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; c->r[31] = 0x08918918u; f_0886CA2C(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[5] == 0) {
            ARG(0) = (ARG(0) + 0xC) & 0xFFFF;
        } else if (ARG(0) != c->r[17] || (*H(c->r[16] + 290) & 2) == 0) {
            if (ARG(0) == c->r[17]) c->r[5] = 0;
            ARG(0) = (ARG(0) + 0xF) & 0xFFFF;
        } else {
            ARG(0) = 2;
            *B(c->r[16] + 7) = 2;
            ARG(0) = (uint32_t)S8(c->r[16] + 540);
            *B(c->r[16] + 502) = (uint8_t)c->r[17];
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[5] = 1;
                c->r[31] = 0x08918964u; f_0886CA2C(c);
            }
            ARG(0) = 0x1E;
        }
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x08918980u; f_08861674(c);
    } else if (ARG(0) == 1) {
        c->r[5] = 2;
        ARG(0) = c->r[16]; c->r[31] = 0x08918998u; f_0886D678(c);
    } else if (ARG(0) == 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 96) = 0xD0000;
            ARG(0) = 0xFFFF3000u;
            c->r[5] = *B(c->r[16] + 11);
            *W(c->r[16] + 104) = ARG(0);
            if (c->r[5] == 0) {
                ARG(0) = *W(c->r[16] + 96);
                c->r[5] = *W(c->r[16] + 104);
                *W(c->r[16] + 96) = 0 - ARG(0);
                ARG(0) = 0 - c->r[5];
                *W(c->r[16] + 104) = ARG(0);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089189F4u; f_08861848(c);
    } else if (ARG(0) == 3) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        c->r[7] = *W(c->r[16] + 104);
        *W(c->r[16] + 16) = c->r[5] + c->r[6];
        c->r[5] = c->r[6] + c->r[7];
        *W(c->r[16] + 96) = c->r[5];
        if (c->r[5] == 0) {
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *H(c->r[16] + 16) = 0;
        }
        ARG(0) = (uint32_t)S8(0x08E75910u + 59) & 3;
        int quiet = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!quiet) {
            c->r[5] = 0xFFFFFFD0u; c->r[6] = 0;
            c->r[31] = 0x08918A54u; f_0887E4A0(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08918A5Cu; f_08861848(c);
    } else if (ARG(0) == 4) {
        c->r[5] = 4;
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x08918A80u; f_08864740(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x08918A90u; f_08861848(c); }
    } else {
        c->r[5] = 4;
    }
    tail_s0_s1(c);
}

/* One 0x4F kind-0x16 spark of the pair for 0x089DBA94: at x, the parent's y - 0x10, layer 0x89,
 * +13 from +138, +119 / +9 / +86 / +148 from the spawner, -0x8000 up and -0x4800 fall. */
static void pair_spark(Cpu *c, gaddr p, uint32_t x, int second) {
    *H(p + 18) = (uint16_t)x;
    if (!second) c->r[21] -= 0x10;
    *H(p + 22) = (uint16_t)c->r[21];
    if (!second) c->r[20] = 0x89;
    *B(p + 116) = (uint8_t)c->r[20];
    if (!second) c->r[19] = 0xFFFFFFFFu;
    *B(p + 12) = (uint8_t)c->r[19];
    ARG(0) = (uint32_t)S8(c->r[16] + 138);
    if (!second) c->r[18] = 0xFFFF8000u;
    *B(p + 13) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 119);
    if (!second) c->r[17] = 0xFFFFB800u;
    *B(p + 119) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 9);
    if (!second) {
        *B(p + 9) = (uint8_t)ARG(0);
        *W(p + 100) = c->r[18];
    } else {
        *W(p + 100) = c->r[18];
        *B(p + 9) = (uint8_t)ARG(0);
    }
    *W(p + 108) = c->r[17];
    *W(p + 104) = 0;
    *W(p + 96) = 0;
    *H(p + 86) = *H(c->r[16] + 86);
    *W(p + 148) = *W(c->r[16] + 148);
}

/* (spawner, count): until the count's +2 reaches +119 (then the next step) every +82 wait (from +73 -
 * 1) a pair of 0x4F sparks either side (0xC) of a 0x4F step-7 parent (+88), else the next step
 * (s0..s6 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089DBA94, spark_pair_from_parent) {
    c->r[29] -= 0x30;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    for (int k = 0; k < 7; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        goto out;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    if ((int32_t)c->r[5] >= 0) goto out;
    ARG(0) = (uint32_t)S8(c->r[16] + 73) - 1;
    c->r[5] = *W(c->r[16] + 88);
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[5];
    if (*B(ARG(0) + 2) != 0x4F || *B(ARG(0) + 3) != 7) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        goto out;
    }
    c->r[22] = (uint32_t)S16(ARG(0) + 18);
    c->r[21] = (uint32_t)S16(ARG(0) + 22);
    ARG(0) = 0x4F; c->r[5] = 0x16;
    c->r[31] = 0x089DBB4Cu; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[6] = ARG(0);
    if (ARG(0) == 0) goto out;
    pair_spark(c, c->r[6], c->r[22] + 0xC, 0);
    ARG(0) = 0x4F; c->r[5] = 0x16;
    c->r[31] = 0x089DBBC4u; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = c->r[22] - 0xC;
    if (ARG(0) == 0) goto out;
    pair_spark(c, ARG(0), c->r[5], 1);
out:
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

void f_08821A64(Cpu *c);

/* The (row * 6 + col)-th set bit of 0x5FFF9FFF (32 tries) picks the half of 0x08A11F80 for +84 of
 * s0; shown by 0x08821424 when the bit is in the +16 mask of 0x09525DA0 (the registers as the
 * original's two copies: idx, count, tries, bit, mask, base). */
static void grid_look_by_mask(Cpu *c, int ri, int rc, int rt, int rbit, int rm, int rb, uint32_t back) {
    c->r[9] = 1;
    c->r[rm] = 0x5FFF9FFFu;
    c->r[rb] = 0x08A11F80u;
    c->r[ri] = 0; c->r[rc] = 0; c->r[rt] = 0;
    c->r[rbit] = c->r[9];
    for (;;) {
        c->r[3] = c->r[rbit] & c->r[rm];
        if (c->r[3] != 0) {
            DIV(c, c->r[17], c->r[18]);
            c->r[3] = c->lo;
            c->r[12] = c->r[3] + c->r[3];
            c->r[3] = (c->r[3] + c->r[12]) * 2 + c->r[5];
            int hit = c->r[rc] == c->r[3];
            c->r[rc] += 1;
            if (hit) break;
        }
        c->r[ri] += 1;
        c->r[rt] += 1;
        c->r[3] = (int32_t)c->r[rt] < 32;
        c->r[rbit] = c->r[9] << (c->r[ri] & 31);
        if (c->r[3] == 0) break;
    }
    uint32_t h = *H(c->r[ri] + c->r[ri] + c->r[rb]);
    *H(c->r[16] + 84) = (uint16_t)h;
    ARG(0) = *W(0x09525DA0u + 16) & c->r[rbit];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = back; f_08821424(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 82);
    }
}

/* (cell, +82 its index): in the 3-wide grid of 0x09525DA0 (+45 the row, +46 the column) the cursor's
 * index (row * 3 + col): under 24 every cell, else only the first two, gets its look; lit 0xFF where
 * the index's remainder by 6 is the cell, else 0x80 (s0..s2 and ra kept at +16). */
SFA_FUNC(08884E3C, grid_cell_look_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x09525DA0u;
    c->r[5] = (uint32_t)S8(ARG(0) + 45);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)S8(ARG(0) + 46);
    c->r[17] = c->r[5] * 3 + c->r[17];
    c->r[6] = (int32_t)c->r[17] < 24;
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = 6;
    if (c->r[6] != 0) {
        grid_look_by_mask(c, 6, 7, 8, 10, 11, 2, 0x08884FA8u);
    } else {
        c->r[6] = (int32_t)c->r[5] < 2;
        c->r[9] = 1;
        if (c->r[6] != 0) grid_look_by_mask(c, 2, 11, 10, 8, 7, 6, 0x08884F14u);
    }
    DIV(c, c->r[17], c->r[18]);
    ARG(0) = c->hi;
    ARG(0) = ARG(0) != c->r[5] ? 0x80 : 0xFF;
    *B(c->r[16] + 163) = (uint8_t)ARG(0);
    *B(c->r[16] + 162) = (uint8_t)ARG(0);
    *B(c->r[16] + 161) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* Twelve byte pairs (24 bytes) copied from src to dst, pair by pair. */
static void copy_pairs24(Cpu *c, gaddr src, gaddr dst, int ra, int rb, int rc) {
    c->r[ra] = 0;
    c->r[rc] = 0xC;
    do {
        uint32_t a = (uint32_t)S8(src + c->r[ra]);
        uint32_t b = (uint32_t)S8(src + c->r[ra] + 1);
        c->r[rb] = dst + c->r[ra];
        *B(c->r[rb]) = (uint8_t)a;
        *B(c->r[rb] + 1) = (uint8_t)b;
        c->r[rc] -= 1;
        c->r[ra] += 2;
    } while (c->r[rc] != 0);
}

/* (slot, names): with the name entry on (+45 of 0x09523980) and not yet done (+262): for a new slot
 * (+192 of names negative) its 24-byte name into the slot's row (+0x3E + 24 * slot, +254 set) and the
 * matching earlier slot's (by the 0x08B03F50 / 0x08B03EE0 tables) from names + 0x18; otherwise each
 * slot from +192 down not yet set takes its 24 bytes of names, and +262 is set. */
SFA_FUNC(088E52A4, name_rows_fill) {
    c->r[6] = 0x09523980u;
    c->r[7] = *B(c->r[6] + 45);
    if (c->r[7] == 0) return;
    c->r[7] = (uint32_t)S8(c->r[6] + 262);
    if (c->r[7] != 0) return;
    c->r[7] = (uint32_t)S8(c->r[5] + 192);
    c->r[8] = c->r[7];
    if ((int32_t)c->r[7] < 0) {
        c->r[7] = ARG(0) + c->r[6];
        c->r[9] = (uint32_t)S8(c->r[7] + 254);
        c->r[10] = 0x08B00000u;
        if (c->r[9] != 0) return;
        c->r[10] = 0x08B03F50u;
        c->r[8] = (uint32_t)S8(ARG(0) + c->r[10]);
        c->r[11] = *B(c->r[6] + 37);
        c->r[8] = c->r[8] * 7 + c->r[11];
        c->r[11] = (uint32_t)S8(c->r[8] + 0x08B03EE0u - 1);
        c->r[8] = 7;
        c->r[2] = c->r[8] + c->r[10];
        for (;;) {
            c->r[2] = (uint32_t)S8(c->r[2]);
            if (c->r[2] == c->r[11]) break;
            c->r[8] -= 1;
            c->r[2] = c->r[8] + c->r[10];
            if ((int32_t)c->r[8] < 0) { c->r[8] = 0; break; }
        }
        c->r[2] = c->r[8] + c->r[6];
        ARG(0) = ARG(0) * 24 + c->r[6] + 0x3E;
        c->r[9] = c->r[5];
        copy_pairs24(c, c->r[9], ARG(0), 10, 13, 11);
        ARG(0) = 1;
        *B(c->r[7] + 254) = 1;
        ARG(0) = (uint32_t)S8(c->r[2] + 254);
        if (ARG(0) != 0) { ARG(0) = c->r[8] << 3; return; }
        c->r[6] = c->r[6] + c->r[8] * 24 + 0x3E;
        ARG(0) = c->r[5] + 0x18;
        copy_pairs24(c, ARG(0), c->r[6], 5, 10, 7);
        ARG(0) = 1;
        *B(c->r[2] + 254) = 1;
        return;
    }
    ARG(0) = 1;
    c->r[7] *= 24;
    c->r[9] = c->r[6] + c->r[7];
    c->r[7] = c->r[5] + c->r[7];
    c->r[5] = c->r[9] + 0x3E;
    do {
        c->r[9] = c->r[8] + c->r[6];
        c->r[10] = (uint32_t)S8(c->r[9] + 254);
        int set = c->r[10] != 0;
        c->r[10] = 0;
        if (!set) {
            copy_pairs24(c, c->r[7], c->r[5], 10, 12, 11);
            *B(c->r[9] + 254) = (uint8_t)ARG(0);
        }
        c->r[8] -= 1;
        c->r[7] -= 24;
        c->r[5] -= 24;
    } while ((int32_t)c->r[8] >= 0);
    *B(c->r[6] + 262) = (uint8_t)ARG(0);
}

/* (effect, parent): placed on its parent by the parent's frame's offset row (the +8 byte of the
 * +28 frame's entry in +276 of 0x09358BE0, 8 bytes each in 0x08ABB71E for kind 0xA, else 0x08AC032E):
 * x (mirrored by the facing), y, the flip bits (+9 2 for a negative third half, +11 by its low bits)
 * and its look from the fourth half's 10-byte row of the +272 list (+0x4C / +0x7C) by 0x08821A64; its
 * palette (+86) from the record of its side (+73 vs +338 of 0x092E4338 / 0x092E3EA0) (s0..s2 and ra kept
 * at +16). */
SFA_FUNC(089D8D40, effect_on_parent_frame) {
    c->r[29] -= 0x20;
    c->r[6] = *W(c->r[5] + 28);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *H(c->r[6] + 8);
    ARG(0) = 0x09358BE0u;
    c->r[7] = *W(ARG(0) + 276);
    c->r[6] = *B(c->r[7] + c->r[6] * 12 + 8);
    c->r[9] = (uint32_t)S8(c->r[16] + 73);
    c->r[6] <<= 2;
    c->r[7] = *B(c->r[5] + 11);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[17] = 0xA;
    c->r[6] += c->r[6];
    c->r[8] = (uint32_t)S16(c->r[5] + 18);
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = 0x092E4338u;
    if (c->r[9] == c->r[17]) { c->r[6] += 0x08ABB71Eu; c->r[10] = 0x4C; }
    else { c->r[6] += 0x08AC032Eu; c->r[10] = 0x7C; }
    c->r[9] = c->r[6] + 2;
    c->r[7] = c->r[7] != 0 ? c->r[8] - (uint32_t)S16(c->r[6]) : c->r[8] + (uint32_t)S16(c->r[6]);
    c->r[6] = c->r[9];
    *H(c->r[16] + 18) = (uint16_t)c->r[7];
    c->r[9] = c->r[6] + 2;
    c->r[8] = (uint32_t)S16(c->r[5] + 22);
    c->r[7] = (uint32_t)S16(c->r[6]);
    c->r[6] = c->r[9];
    *H(c->r[16] + 22) = (uint16_t)(c->r[8] + c->r[7]);
    c->r[7] = (uint32_t)S16(c->r[6]);
    *B(c->r[16] + 9) = (int32_t)c->r[7] >= 0 ? 0 : 2;
    c->r[7] = (uint32_t)S16(c->r[6]) & 3;
    c->r[5] = *B(c->r[5] + 11) ^ c->r[7];
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 2);
    ARG(0) = *W(*W(ARG(0) + 272) + c->r[10]);
    c->r[6] = c->r[5] * 9;
    c->r[5] = ARG(0) + c->r[5] * 10;
    ARG(0) = c->r[16]; c->r[31] = 0x089D8E80u; f_08821A64(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    c->r[5] = (uint32_t)S8(c->r[18] + 338);
    c->r[6] = ARG(0);
    if (ARG(0) == c->r[5]) {
        *H(c->r[16] + 86) = *H(c->r[18] + 86);
    } else {
        ARG(0) = 0x092E3EA0u;
        c->r[5] = (uint32_t)S8(ARG(0) + 338);
        if (c->r[6] == c->r[5] || c->r[5] != c->r[17]) *H(c->r[16] + 86) = *H(ARG(0) + 86);
        else *H(c->r[16] + 86) = *H(c->r[18] + 86);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

void f_0887D144(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c); void f_0886AC80(Cpu *c);
void f_088D3E9C(Cpu *c); void f_088D3D94(Cpu *c);

/* (fighter, rival): r2 its character; its +386 colour for the round when its side (by +56 of
 * 0x092E1228 in 0x08A2B584) is the one being set up (+105, or the frame parity +32 of 0x08E75910):
 * in mode 8 the rival's colour for the +145 side; with +429 a free random character (0x08A2B8BC,
 * available by +73 of 0x08A058A0, as 0x08A2B8E2); then -1 for +431, or (without +80 / +126 / +429) by
 * the frame and +81 from 0x08A2B8E8 (s0..s3 and ra kept at the 0x20 frame). */
SFA_FUNC(088A2AF4, round_colour_pick) {
    c->r[29] -= 0x20;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[16] + 337);
    c->r[7] = (uint32_t)S16(ARG(0) + 56);
    c->r[8] = 0x08A2B584u;
    c->r[7] = (c->r[7] << 2) + c->r[6];
    c->r[2] = (uint32_t)S8(c->r[16] + 338);
    c->r[7] = (uint32_t)(int32_t)(int8_t)*B(c->r[7] + c->r[8]);
    c->r[8] = (uint32_t)S8(ARG(0) + 105);
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = 0x08E75910u;
    *W(c->r[29] + 8) = c->r[18];
    *W(c->r[29] + 12) = c->r[19];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[8] == 0) {
        c->r[8] = *B(c->r[17] + 32) & 1;
        if (c->r[8] != c->r[7]) goto out;
    }
    c->r[7] = (uint32_t)S8(c->r[17] + 114);
    c->r[8] = 8;
    if (c->r[7] == c->r[8]) {
        ARG(0) = (uint32_t)S8(ARG(0) + 145);
        if (ARG(0) != c->r[6]) {
            ARG(0) = (uint32_t)S8(c->r[5] + 386);
            *B(c->r[16] + 386) = (uint8_t)ARG(0);
            c->r[2] = (uint32_t)S8(c->r[5] + 338);
            goto out;
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 429);
    c->r[18] = 0x08A30000u;
    if (ARG(0) == 0) {
        c->r[19] = 0x08A058A0u;
        c->r[18] = 0x08A2B8BCu;
        for (;;) {
            c->r[31] = 0x088A2BF0u; f_08821368(c);
            c->r[2] &= 0x3F;
            ARG(0) = (int32_t)c->r[2] < 38;
            int ok = ARG(0) != 0;
            ARG(0) = c->r[2] + c->r[18];
            if (!ok) continue;
            c->r[2] = (uint32_t)S8(ARG(0));
            if ((int32_t)c->r[2] >= 0) break;
            c->r[2] &= 0x7F;
            ARG(0) = (uint32_t)S8(c->r[2] + c->r[19] + 73);
            int free = ARG(0) != 0;
            ARG(0) = 0x08A30000u;
            if (!free) continue;
            ARG(0) = *B(c->r[2] + 0x08A2B8E2u);
            c->r[2] = (uint32_t)(int32_t)(int8_t)ARG(0);
            break;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 431);
    ARG(0) = (uint32_t)S8(c->r[16] + 386);
    if (c->r[5] != 0) {
        ARG(0) = 0xFFFFFFFFu;
    } else if (S8(c->r[16] + 80) == 0 && S8(c->r[16] + 126) == 0 && S8(c->r[16] + 429) == 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 429);
        ARG(0) = (uint32_t)(int32_t)(int8_t)*B(c->r[17] + 32);
        c->r[5] = (uint32_t)(int32_t)(int8_t)(((uint32_t)S8(c->r[16] + 81) & 1) << 4);
        ARG(0) = (uint32_t)(int32_t)(int8_t)(c->r[5] + (ARG(0) & 0xF));
        c->r[5] = 0x08A2B8E8u;
        ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
    }
    *B(c->r[16] + 386) = (uint8_t)ARG(0);
out:
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the 0x61 counter stance: step 0 sets it up (+543 8, 0x0887D144, 0x0886D468, 0x088370D8,
 * action 0x37); 1 on +77 its guard sound (0x0887FD2C 12 / 0x41, +237 1 or -1 by +81); 2 once +77
 * clears (+573 5 without +81, +123 clear); 3 a hit (+75) 0x0886469C, a +123 1 catch by 0x0886AC80
 * (0x61) the next step with action 0x38; 4 on +77 0x0886B144 (0x61), else 0x0886DDCC; 5 a hit
 * 0x08864740, a +77 one step 20 forward; the waits with 0x08861848 (s0 and ra kept at +16). */
SFA_FUNC(08986974, counter_stance_61) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[5] = 8;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 543) = 8;
        ARG(0) = c->r[16]; c->r[31] = 0x089869A8u; f_0887D144(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089869B0u; f_0886D468(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089869B8u; f_088370D8(c);
        ARG(0) = c->r[16]; c->r[5] = 0x37;
        c->r[31] = 0x089869C4u; f_088616EC(c);
    } else if (ARG(0) == 1) {
        c->r[6] = 8;
        c->r[7] = (uint32_t)S8(c->r[16] + 77);
        *B(c->r[16] + 543) = 8;
        if (c->r[7] != 0) {
            ARG(0) += 1;
            c->r[6] = (uint32_t)S8(c->r[16] + 81);
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            if (c->r[6] != 0) *B(c->r[16] + 237) = (uint8_t)c->r[5];
            else { ARG(0) = 0xFFFFFFFFu; *B(c->r[16] + 237) = 0xFF; }
            ARG(0) = c->r[16]; c->r[5] = 0xC; c->r[6] = 0x41;
            c->r[31] = 0x08986A14u; f_0887FD2C(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08986A1Cu; f_08861848(c);
    } else if (ARG(0) == 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 77);
        ARG(0) += 1;
        if (c->r[5] == 0) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 81);
            *B(c->r[16] + 237) = 0;
            if (ARG(0) != 0) *B(c->r[16] + 573) = 0;
            else { ARG(0) = 5; *B(c->r[16] + 573) = 5; }
            *B(c->r[16] + 123) = 0;
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08986A64u; f_08861848(c);
    } else if (ARG(0) == 3) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08986A88u; f_0886469C(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 123);
            int catch_it = ARG(0) == c->r[5];
            ARG(0) = c->r[16];
            if (!catch_it) {
                c->r[31] = 0x08986AA0u; f_08861848(c);
            } else {
                c->r[5] = 0x61;
                c->r[31] = 0x08986AB0u; f_0886AC80(c);
                if (c->r[2] == 0) {
                    ARG(0) = c->r[16]; c->r[31] = 0x08986AC0u; f_08861848(c);
                } else {
                    c->r[5] = *B(c->r[16] + 7) + 1;
                    ARG(0) = c->r[16];
                    *B(c->r[16] + 7) = (uint8_t)c->r[5];
                    c->r[5] = 0x38;
                    c->r[31] = 0x08986ADCu; f_088616EC(c);
                }
            }
        }
    } else if (ARG(0) == 4) {
        c->r[5] = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x08986AF4u; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 7);
            *B(c->r[16] + 77) = 0;
            *B(c->r[16] + 7) = (uint8_t)(ARG(0) + 1);
            ARG(0) = c->r[16]; c->r[5] = 0x61;
            c->r[31] = 0x08986B1Cu; f_0886B144(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x08986B2Cu; f_0886DDCC(c);
        }
    } else if (ARG(0) == 5) {
        c->r[5] = 5;
        ARG(0) = c->r[16]; c->r[31] = 0x08986B44u; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08986B58u; f_08864740(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) != 0) {
                c->r[5] = *B(c->r[16] + 11);
                *B(c->r[16] + 77) = 0;
                ARG(0) = (uint32_t)S16(c->r[16] + 18);
                ARG(0) += c->r[5] != 0 ? 0xFFFFFFECu : 0x14;
                *H(c->r[16] + 18) = (uint16_t)ARG(0);
            }
        }
    } else {
        c->r[5] = 5;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (missile, +88 its owner): set up from the owner: the next step, its tables (+356 0x08AB3024, +128
 * 0x08AB3C4C, +200 0x08AB3AC8), +112 0xFF, 0x088D3E9C (0); 2 across (turned by the owner's facing) from
 * 0x10 in front of and 0x50 below it, the 0x08AB2FDC look +194 + 5 (0x088D3D94), +311 2 / +312 8, +260
 * from 0x08AB6018 and +140 0x37 / 0x4B / 0x5F by +194 0..2, the owner's +12 / +13 / facing, shown
 * (s0, s1 and ra kept at +16). */
SFA_FUNC(089CC560, missile_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    c->r[5] = 5;
    *B(c->r[16] + 255) = 5;
    *W(c->r[16] + 356) = 0x08AB3024u;
    *W(c->r[16] + 128) = 0x08AB3C4Cu;
    ARG(0) = 0x08AB3AC8u;
    c->r[5] = 0xFF;
    *W(c->r[16] + 200) = ARG(0);
    *H(c->r[16] + 112) = 0xFF;
    *B(c->r[16] + 142) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0;
    c->r[31] = 0x089CC5C8u; f_088D3E9C(c);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0;
    ARG(0) = *W(c->r[17] + 16);
    *W(c->r[16] + 16) = ARG(0);
    c->r[6] = *W(c->r[17] + 20);
    *W(c->r[16] + 20) = c->r[6];
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) = 0x08AB2FDCu;
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 104);
        *W(c->r[16] + 96) = 0 - c->r[5];
        *W(c->r[16] + 104) = 0 - c->r[6];
        *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) - 0x10);
    } else {
        *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) + 0x10);
    }
    c->r[5] = (uint32_t)S16(c->r[17] + 22) + 0x50;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[6] += 5;
    ARG(0) = c->r[16]; c->r[5] = c->r[7];
    c->r[31] = 0x089CC66Cu; f_088D3D94(c);
    c->r[5] = 2;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = 8;
    *B(c->r[16] + 311) = 2;
    *B(c->r[16] + 312) = 8;
    c->r[6] = 0x08AB6018u;
    c->r[5] = (uint32_t)S8((ARG(0) << 1) + c->r[6]);
    *B(c->r[16] + 260) = (uint8_t)c->r[5];
    if ((int32_t)ARG(0) == 0) *B(c->r[16] + 140) = 0x37;
    else if ((int32_t)ARG(0) == 1) *B(c->r[16] + 140) = 0x4B;
    else if ((int32_t)ARG(0) == 2) *B(c->r[16] + 140) = 0x5F;
    ARG(0) = (uint32_t)S8(c->r[17] + 12);
    c->r[5] = 1;
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 13);
    c->r[6] = 1;
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 11);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 170) = 1;
    *B(c->r[16] + 171) = 1;
    tail_s0_s1(c);
}

void f_08979D40(Cpu *c); void f_088D5E44(Cpu *c);

/* (window, +92 its kind): the next step (+128), shown (layer 7, frame 1 - kind, +136 0xA0) with its
 * place and size from the kind's 12-byte row of 0x08A269D8 (kinds 4.. from 0x08A269CC with frame 0;
 * kinds 1..3 the 6th row, or the 30th in mode 6 with 0x088D5E44) and its three colours from the kind's
 * 3 bytes of 0x08A26A38 (s0..s4 and ra kept at the 0x20 frame). */
SFA_FUNC(0888A3CC, menu_window_by_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 128) = (uint8_t)(*B(c->r[16] + 128) + 1);
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = 1;
    ARG(0) = *B(c->r[16] + 92);
    *B(c->r[16] + 93) = 1;
    c->r[6] = 1;
    *B(c->r[16] + 55) = 7;
    c->r[5] = c->r[6] - ARG(0);
    *B(c->r[16] + 56) = (uint8_t)c->r[5];
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    c->r[5] = 0xA0;
    *B(c->r[16] + 3) = 0;
    *W(c->r[29] + 8) = c->r[18];
    *B(c->r[16] + 136) = 0xA0;
    *W(c->r[29] + 12) = c->r[19];
    c->r[5] = (int32_t)ARG(0) < 4;
    c->r[18] = 0x08A269D8u;
    *W(c->r[29] + 16) = c->r[20];
    *W(c->r[29] + 20) = c->r[31];
    c->r[19] = 0x08A26A38u;
    if (c->r[5] == 0) {
        c->r[18] = ARG(0) * 12 + 0x08A269CCu;
        ARG(0) = ARG(0) * 3 + c->r[19] - 3;
        *B(c->r[16] + 56) = 0;
    } else if ((int32_t)ARG(0) > 0) {
        c->r[6] = (uint32_t)S8(0x08E75910u + 114);
        c->r[5] = 6;
        c->r[20] = 6;
        if (c->r[6] == c->r[5]) {
            c->r[31] = 0x0888A49Cu; f_088D5E44(c);
            int alt = c->r[2] != 0;
            ARG(0) = *B(c->r[16] + 92);
            if (alt) c->r[20] = 0x1E;
        }
        c->r[18] = c->r[20] * 2 + c->r[18];
        ARG(0) = ARG(0) * 3 + c->r[19];
    } else {
        c->r[18] = ARG(0) * 12 + c->r[18];
        ARG(0) = ARG(0) * 3 + c->r[19];
    }
    c->r[5] = c->r[18] + 2;
    c->r[6] = ARG(0) + 1;
    c->r[7] = (uint32_t)S16(c->r[18]);
    c->r[8] = c->r[5];
    *H(c->r[16] + 6) = (uint16_t)c->r[7];
    c->r[5] = (uint32_t)S16(c->r[5]);
    c->r[7] = c->r[8] + 2;
    *H(c->r[16] + 10) = (uint16_t)c->r[5];
    static const uint8_t at[4] = { 12, 14, 24, 26 };
    for (int k = 0; k < 4; k++) {
        c->r[5] = (uint32_t)S16(c->r[7]);
        if (k < 3) c->r[7] += 2;
        if (k == 3) *B(c->r[16] + 131) = 0;
        *H(c->r[16] + at[k]) = (uint16_t)c->r[5];
    }
    ARG(0) = *B(ARG(0));
    for (int k = 3; k >= 0; k--) *B(c->r[16] + 36 + (uint32_t)k) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[6]);
    c->r[5] = c->r[6] + 1;
    for (int k = 3; k >= 0; k--) *B(c->r[16] + 42 + (uint32_t)k) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[5]);
    *B(c->r[16] + 93) = (uint8_t)c->r[17];
    for (int k = 3; k >= 0; k--) *B(c->r[16] + 48 + (uint32_t)k) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[20] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): for a +337 bit-1-clear side, the round's HUD labels at the places of 0x08A2B51C (round
 * 1) / 0x08A2B534: 0x089FF484, the +80 entry of 0x08A2B800 (the round's record at 0x09357C10), in mode
 * 0xD 0x089FF48C and its +82 entry (+8), 0x089FF494 and the 4 - +84 entry of 0x08A2B5B0 (s0..s4 and ra
 * kept at +32, 0x40 frame). */
SFA_FUNC(088A22AC, round_hud_labels) {
    c->r[29] -= 0x40;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    *W(c->r[29] + 32) = c->r[16];
    ARG(0) &= 2;
    for (int k = 1; k < 5; k++) *W(c->r[29] + 32 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 52) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S16(0x092E1228u + 56) - 1;
        c->r[18] = 0x09357C10u;
        c->r[20] = (uint32_t)(int32_t)(int16_t)ARG(0);
        c->r[19] = 0x08A2B4C4u;
        c->r[16] = 0x08A2B800u;
        c->r[17] = c->r[20] + c->r[18];
        c->r[19] += c->r[20] != 0 ? 0x70 : 0x58;
        ARG(0) = c->r[19] + 2;
        c->r[6] = (uint32_t)S16(c->r[19]);
        c->r[7] = (uint32_t)S16(ARG(0));
        c->r[19] = ARG(0) + 2;
        ARG(0) = 0x089FF484u; c->r[5] = 3; c->r[8] = 5;
        c->r[31] = 0x088A2340u; f_0880A6CC(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 80) << 2;
        c->r[5] = c->r[19] + 2;
        c->r[6] = (uint32_t)S16(c->r[19]);
        c->r[7] = (uint32_t)S16(c->r[5]);
        c->r[19] = c->r[5] + 2;
        ARG(0) = *W(ARG(0) + c->r[16]);
        c->r[5] = 3; c->r[8] = 5;
        c->r[31] = 0x088A2374u; f_0880A6CC(c);
        c->r[6] = (uint32_t)S8(0x08E75910u + 114);
        c->r[5] = 0xD;
        ARG(0) = c->r[19] + 2;
        if (c->r[6] == c->r[5]) {
            c->r[6] = (uint32_t)S16(c->r[19]);
            c->r[7] = (uint32_t)S16(ARG(0));
            c->r[19] = ARG(0) + 2;
            ARG(0) = 0x089FF48Cu; c->r[5] = 3; c->r[8] = 5;
            c->r[31] = 0x088A23ACu; f_0880A6CC(c);
            ARG(0) = (uint32_t)S8(c->r[17] + 82) << 2;
            c->r[5] = c->r[19] + 2;
            c->r[6] = (uint32_t)S16(c->r[19]);
            c->r[7] = (uint32_t)S16(c->r[5]);
            c->r[19] = c->r[5] + 2;
            ARG(0) = *W(ARG(0) + c->r[16] + 8);
            c->r[5] = 3; c->r[8] = 5;
            c->r[31] = 0x088A23E0u; f_0880A6CC(c);
            ARG(0) = c->r[19] + 2;
        } else {
            ARG(0) += 2;
            c->r[19] = ARG(0) + 4;
            ARG(0) = c->r[19] + 2;
        }
        c->r[6] = (uint32_t)S16(c->r[19]);
        c->r[7] = (uint32_t)S16(ARG(0));
        c->r[16] = ARG(0) + 2;
        ARG(0) = 0x089FF494u; c->r[5] = 0; c->r[8] = 5;
        c->r[31] = 0x088A2418u; f_0880A6CC(c);
        ARG(0) = (uint32_t)S16(c->r[20] + c->r[20] + c->r[18] + 84);
        ARG(0) = (uint32_t)(int32_t)(int16_t)(4 - ARG(0));
        c->r[6] = c->r[16] + 2;
        c->r[7] = (uint32_t)S16(c->r[6]);
        c->r[6] = (uint32_t)S16(c->r[16]);
        ARG(0) = *W((ARG(0) << 2) + 0x08A2B5B0u);
        c->r[5] = 3; c->r[8] = 5;
        c->r[31] = 0x088A2460u; f_0880A6CC(c);
    } else {
        ARG(0) = 0x092E0000u;
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}

/* (bird, +88 its owner, the owner's +92 the rival): step 0 set up from the owner (+86 / +164 / +148,
 * 0x10 up, 0x08821330's place) entering 0x1E0 behind or 0x60 ahead by how far the rival is (under 192:
 * facing right), 8 across, +82 11, look +76 of 0x08A8E920; step 1 (until the owner's +539: step 2):
 * flies across until +82 runs out, waits 0x10, then flies off (step 2 at the next run-out); drawn by
 * 0x08821424; later steps 0x08979D40 (s0, s1 and ra kept at +16). */
SFA_FUNC(08978F94, bird_fly_across) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(ARG(0) + 92);
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)(c->r[5] + 1);
        *H(c->r[16] + 86) = *H(ARG(0) + 86);
        c->r[5] = *W(ARG(0) + 164);
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 164) = c->r[5];
        ARG(0) = *W(ARG(0) + 148);
        c->r[5] = 2;
        *W(c->r[16] + 148) = ARG(0);
        *B(c->r[16] + 9) = 2;
        *H(c->r[16] + 22) = (uint16_t)(c->r[6] - 0x10);
        ARG(0) = c->r[16]; c->r[31] = 0x08978FF4u; f_08821330(c);
        *H(c->r[16] + 18) = *H(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        c->r[6] = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (c->r[5] - c->r[6]) & 0xFFFF;
        c->r[5] = (int32_t)c->r[5] < 192;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] != 0) {
            ARG(0) += 0x1E0;
            *B(c->r[16] + 11) = 0;
        } else {
            c->r[5] = 1;
            ARG(0) -= 0x60;
            *B(c->r[16] + 11) = 1;
        }
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *W(c->r[16] + 96) = 0x80000;
        c->r[5] = 0xB;
        *H(c->r[16] + 82) = 0xB;
        c->r[5] = *W(0x08A8E920u + 76);
        ARG(0) = c->r[16]; c->r[31] = 0x0897905Cu; f_0882196C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08979064u; f_08821424(c);
    } else if (c->r[5] == 1) {
        c->r[6] = 1;
        ARG(0) = (uint32_t)S8(ARG(0) + 539);
        if (ARG(0) != 0) {
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            *B(c->r[16] + 5) = 0;
            goto out;
        }
        c->r[7] = (uint32_t)S16(c->r[16] + 82);
        ARG(0) = *B(c->r[16] + 5);
        c->r[7] -= 1;
        if (ARG(0) == 0) {
            *H(c->r[16] + 82) = (uint16_t)c->r[7];
            c->r[5] = c->r[7] << 16;
            c->r[6] = *B(c->r[16] + 11);
            c->r[8] = (uint32_t)((int32_t)c->r[5] >> 16);
            c->r[7] = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 16);
            if (c->r[8] == 0) {
                ARG(0) += 1;
                c->r[8] = 0x78;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                *H(c->r[16] + 82) = 0x78;
            }
            if (c->r[6] == 0) c->r[7] = 0 - c->r[7];
            c->r[7] = c->r[5] + c->r[7];
            *W(c->r[16] + 16) = c->r[7];
        } else if (ARG(0) == c->r[6]) {
            c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[7];
            *H(c->r[16] + 82) = (uint16_t)c->r[7];
            if (c->r[5] == 0) {
                ARG(0) += 1;
                c->r[5] = 0x10;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                *H(c->r[16] + 82) = 0x10;
            }
        } else {
            *H(c->r[16] + 82) = (uint16_t)c->r[7];
            ARG(0) = c->r[7] << 16;
            c->r[6] = (uint32_t)((int32_t)ARG(0) >> 16);
            c->r[7] = *B(c->r[16] + 11);
            ARG(0) = *W(c->r[16] + 16);
            if (c->r[6] == 0) {
                c->r[5] += 1;
                *B(c->r[16] + 4) = (uint8_t)c->r[5];
                *B(c->r[16] + 5) = 0;
            }
            c->r[5] = c->r[7] != 0 ? 0xFFF80000u : 0x80000;
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08979144u; f_08821424(c);
    } else {
        c->r[6] = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x08979160u; f_08979D40(c);
    }
out:
    tail_s0_s1(c);
}

void f_089E40C0(Cpu *c); void f_089E44EC(Cpu *c);

/* (fighter, +92 the rival): on a +75 hit either the jump back (a CPU by 0x08877258 (0x08A78E70), a
 * player by +752 bit 4: +7 7, a quarter of +96 back, 1 up, -0x6000, action 0x43) or the next step's
 * dodge: by the pad (+752's low bits) or, for a CPU, toward / away from the rival (within 0x10 none):
 * none the 0x3E + 2 * +194 action standing (+78 1), else a 0x28000 hop (by facing and bit 1 / 2,
 * turned for bit 1) with action 0x3E + 2 * +194; otherwise 0x08861848 (s0, s1 and ra kept at +16). */
SFA_FUNC(0894A830, dodge_or_jump_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894A9FCu; f_08861848(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = 0x08A80000u;
    int back;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[5] = 0x08A78E70u;
        c->r[31] = 0x0894A868u; f_08877258(c);
        back = c->r[2] == 0;
    } else {
        back = (*H(c->r[16] + 752) & 8) != 0;
    }
    if (back) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = 7;
        *B(c->r[16] + 7) = 7;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 2);
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x10000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x43;
        c->r[31] = 0x0894A8D8u; f_088616EC(c);
        goto out;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] << 1;
    if (c->r[6] != 0) {
        c->r[17] = (uint32_t)S16(c->r[17] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = 1;
        c->r[17] -= c->r[5];
        c->r[5] = *B(c->r[16] + 11);
        if ((int32_t)c->r[17] < 0) c->r[6] = 2;
        c->r[7] = c->r[5];
        c->r[5] = c->r[7] != 0 ? c->r[6] ^ 3 : c->r[6];
        c->r[6] = (int32_t)((c->r[17] + 0x10) & 0xFFFF) < 33;
        if (c->r[6] != 0) c->r[5] = 0;
    } else {
        c->r[5] = *H(c->r[16] + 752) & 3;
    }
    c->r[6] = c->r[5] & 3;
    c->r[2] = ARG(0);
    if (c->r[6] == 0) {
        c->r[5] = ARG(0);
        c->r[9] = 0xFFFF8000u;
        c->r[2] = c->r[5] + 1 + 0x3D;
        ARG(0) = 1;
        c->r[7] = 0;
        c->r[8] = 0;
        c->r[10] = c->r[9];
    } else {
        c->r[9] = 0xFFFF8000u;
        c->r[6] = *B(c->r[16] + 11);
        c->r[7] = 0x28000;
        ARG(0) = 0;
        c->r[8] = 0;
        c->r[10] = c->r[9];
        c->r[11] = c->r[5] & 1;
        c->r[2] += 0x3D;
        int away = c->r[6] != 0 ? (c->r[5] & 2) == 0 : c->r[11] == 0;
        if (away) { c->r[7] = 0xFFFD8000u; c->r[8] = 0; }
        c->r[5] = c->r[6] ^ 1;
        if (c->r[11] != 0) *B(c->r[16] + 11) = (uint8_t)c->r[5];
    }
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = c->r[7];
    *W(c->r[16] + 104) = c->r[8];
    *W(c->r[16] + 100) = c->r[9];
    *W(c->r[16] + 108) = c->r[10];
    c->r[5] = c->r[2] & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0894A9ECu; f_088616EC(c);
out:
    tail_s0_s1(c);
}

/* (piece, +88 its owner): while the owner's +338 is its +7 kind: at rest it follows the owner's +77
 * frame (offsets from 0x08A7E9A8, its look from 0x08A7983C on a change) or, when +77 clears, is thrown
 * (+5 1, 4 across by the facing, 1 up, -0x6000, +132 the owner's floor); thrown it flies, bouncing once
 * at the floor (half back up, +134), then lands (+4 on, the owner's +656 clear), +82 down with
 * 0x088219B0; drawn by 0x08821424 on even +82; another kind moves +4 on (s0 and ra kept at +16). */
SFA_FUNC(089529CC, owner_piece_throw) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 338);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] != c->r[5]) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        goto out;
    }
    c->r[6] = *B(c->r[16] + 5);
    if (c->r[6] != 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 96);
        c->r[7] = *W(c->r[16] + 20);
        c->r[5] += c->r[6];
        c->r[8] = *W(c->r[16] + 100);
        *W(c->r[16] + 16) = c->r[5];
        c->r[5] = *W(c->r[16] + 104);
        c->r[7] += c->r[8];
        c->r[9] = *W(c->r[16] + 108);
        *W(c->r[16] + 20) = c->r[7];
        c->r[5] = c->r[6] + c->r[5];
        *W(c->r[16] + 96) = c->r[5];
        c->r[6] = c->r[8] + c->r[9];
        *W(c->r[16] + 100) = c->r[6];
        if ((int32_t)c->r[6] < 0) {
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            c->r[7] = (uint32_t)S16(c->r[16] + 22);
            c->r[7] = (int32_t)c->r[5] < (int32_t)c->r[7];
            if (c->r[7] == 0) {
                *H(c->r[16] + 22) = (uint16_t)c->r[5];
                c->r[5] = (uint32_t)S8(c->r[16] + 134);
                *H(c->r[16] + 20) = 0;
                if (c->r[5] == 0) {
                    ARG(0) = (uint32_t)((int32_t)(0 - c->r[6]) >> 1);
                    c->r[5] += 1;
                    *W(c->r[16] + 100) = ARG(0);
                    *B(c->r[16] + 134) = (uint8_t)c->r[5];
                } else {
                    c->r[5] = *B(c->r[16] + 4) + 1;
                    *B(c->r[16] + 4) = (uint8_t)c->r[5];
                    *B(ARG(0) + 656) = 0;
                }
            }
        }
        c->r[5] = (uint32_t)S16(c->r[16] + 82) - 1;
        ARG(0) = c->r[16];
        *H(c->r[16] + 82) = (uint16_t)c->r[5];
        c->r[31] = 0x08952B70u; f_088219B0(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
    } else {
        c->r[5] = (uint32_t)S8(ARG(0) + 77);
        if (c->r[5] == 0) {
            c->r[5] = c->r[6] + 1;
            *B(c->r[16] + 5) = (uint8_t)c->r[5];
            *B(c->r[16] + 134) = 0;
            c->r[5] = *B(c->r[16] + 11);
            c->r[6] = c->r[5] != 0 ? 0xFFFC0000u : 0x40000;
            *W(c->r[16] + 96) = c->r[6];
            *W(c->r[16] + 104) = 0;
            c->r[5] = 0x10000;
            c->r[6] = 0xFFFFA000u;
            *W(c->r[16] + 100) = c->r[5];
            *W(c->r[16] + 108) = c->r[6];
            ARG(0) = (uint32_t)S16(ARG(0) + 132);
            *H(c->r[16] + 132) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[16] + 82);
        } else {
            c->r[5] = (c->r[5] - 13) << 2;
            c->r[6] = c->r[5] + 0x08A7E9A8u;
            c->r[7] = (uint32_t)S16(ARG(0) + 22);
            c->r[5] = (uint32_t)S16(c->r[6] + 2);
            *H(c->r[16] + 22) = (uint16_t)(c->r[7] + c->r[5]);
            c->r[7] = *B(ARG(0) + 11);
            *B(c->r[16] + 11) = (uint8_t)c->r[7];
            c->r[5] = (uint32_t)S16(ARG(0) + 18);
            c->r[6] = (uint32_t)S16(c->r[6]);
            c->r[5] = c->r[7] != 0 ? c->r[5] - c->r[6] : c->r[5] + c->r[6];
            *H(c->r[16] + 18) = (uint16_t)c->r[5];
            ARG(0) = (uint32_t)S8(ARG(0) + 77);
            c->r[5] = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) != c->r[5]) {
                *B(c->r[16] + 78) = (uint8_t)ARG(0);
                ARG(0) = (uint32_t)S8(c->r[16] + 78);
                c->r[5] = *W((ARG(0) << 2) + 0x08A7983Cu);
                ARG(0) = c->r[16]; c->r[31] = 0x08952ACCu; f_0882196C(c);
            }
            ARG(0) = (uint32_t)S16(c->r[16] + 82);
        }
    }
    ARG(0) &= 1;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08952B88u; f_08821424(c); }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (poly, colour index, f12 the depth): the polygon's +12 points (+0 halves, +4 colour words) closed on
 * the first, copied to the frame; a 0x1C draw command and its (points + 1) 16-byte vertices
 * (0x089E40C0 each) with the points moved (+0x30, -8) and the colours' red and blue swapped, then
 * queued by 0x089E44EC (the depth's low byte, 2) (f20, s0..s2 and ra kept at +80, 0x70 frame). */
SFA_FUNC(089E0F0C, polygon_queue) {
    c->r[29] -= 0x70;
    *W(c->r[29] + 84) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 92) = c->r[18];
    c->r[18] = *W(c->r[16] + 12);
    c->r[5] = 0;
    *W(c->r[29] + 80) = c->f[20];
    c->f[20] = c->f[12];
    c->r[7] = c->r[5] < c->r[18];
    ARG(0) = *W(c->r[16]);
    *W(c->r[29] + 88) = c->r[17];
    *W(c->r[29] + 96) = c->r[31];
    c->r[17] = c->r[6];
    if (c->r[7] != 0) {
        c->r[6] = 0;
        c->r[7] = c->r[29] + 0x10;
        c->r[8] = c->r[29] + 0x30;
        do {
            ARG(0) += c->r[6];
            c->r[9] = (uint32_t)S16(ARG(0));
            ARG(0) = (uint32_t)S16(ARG(0) + 2);
            *H(c->r[7]) = (uint16_t)c->r[9];
            *H(c->r[7] + 2) = (uint16_t)ARG(0);
            ARG(0) = *W(*W(c->r[16] + 4) + c->r[6]);
            c->r[5] += 1;
            c->r[6] += 4;
            *W(c->r[8]) = ARG(0);
            c->r[18] = *W(c->r[16] + 12);
            c->r[7] += 4;
            c->r[8] += 4;
            c->r[9] = c->r[5] < c->r[18];
            ARG(0) = *W(c->r[16]);
        } while (c->r[9] != 0);
    }
    c->r[5] = c->r[29] + (c->r[18] << 2) + 0x10;
    c->r[6] = (uint32_t)S16(ARG(0));
    ARG(0) = (uint32_t)S16(ARG(0) + 2);
    *H(c->r[5]) = (uint16_t)c->r[6];
    *H(c->r[5] + 2) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[16] + 12) << 2;
    c->r[5] = *W(*W(c->r[16] + 4));
    c->r[6] = c->r[29] + ARG(0) + 0x30;
    ARG(0) = 0x1C;
    *W(c->r[6]) = c->r[5];
    c->r[31] = 0x089E0FD4u; f_089E40C0(c);
    ARG(0) = (*W(c->r[16] + 12) << 4) + 0x10;
    c->r[18] = c->r[2];
    c->r[31] = 0x089E0FE8u; f_089E40C0(c);
    *W(c->r[18]) = c->r[2];
    c->r[6] = *W(c->r[16] + 12) + 1;
    ARG(0) = 0;
    c->r[6] = ARG(0) < c->r[6];
    c->r[5] = c->r[2];
    if (c->r[6] != 0) {
        c->r[6] = c->r[29];
        c->r[7] = 0xFF0000;
        c->r[8] = 0xFF000000u;
        do {
            *H(c->r[5] + 8) = (uint16_t)((uint32_t)S16(c->r[6] + 16) + 0x30);
            *H(c->r[5] + 10) = (uint16_t)((uint32_t)S16(c->r[6] + 18) - 8);
            c->r[9] = *W(c->r[6] + 48);
            c->r[10] = (c->r[9] & 0xFF) << 16;
            c->r[11] = c->r[9] & 0xFF00;
            c->r[2] = c->r[9] & c->r[7];
            c->r[10] |= c->r[11];
            c->r[11] = c->r[2] >> 16;
            c->r[9] &= c->r[8];
            c->r[9] = c->r[10] | c->r[11] | c->r[9];
            *W(c->r[5] + 4) = c->r[9];
            *H(c->r[5]) = 0;
            *H(c->r[5] + 2) = 0;
            c->r[9] = *W(c->r[16] + 12) + 1;
            ARG(0) += 1;
            c->r[5] += 0x10;
            c->r[9] = ARG(0) < c->r[9];
            c->r[6] += 4;
        } while (c->r[9] != 0);
    }
    *W(c->r[18] + 4) = 0;
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 20));
    *W(c->r[18] + 8) = 0;
    *W(c->r[18] + 12) = c->r[17];
    ARG(0) = *W(c->r[16] + 12);
    *H(c->r[18] + 20) = 0;
    c->r[5] = c->f[12];
    *W(c->r[18] + 16) = ARG(0) + 1;
    *H(c->r[18] + 22) = 0;
    *B(c->r[18] + 24) = 0;
    *B(c->r[18] + 25) = 0;
    ARG(0) = c->r[5] & 0xFF;
    *B(c->r[18] + 26) = 0;
    c->r[5] = c->r[18]; c->r[6] = 2;
    c->r[31] = 0x089E10BCu; f_089E44EC(c);
    c->f[20] = *W(c->r[29] + 80);
    c->r[16] = *W(c->r[29] + 84);
    c->r[17] = *W(c->r[29] + 88);
    c->r[18] = *W(c->r[29] + 92);
    c->r[31] = *W(c->r[29] + 96);
    c->r[29] += 0x70;
}

/* The stats page from its second label (0x088B8C08 after its first). */
static void stats_page_from_second(Cpu *c) {
    ARG(0) = 0xB;
    int lit = c->r[18] == ARG(0);
    ARG(0) = *W(c->r[29] + 48); c->r[5] = 1; c->r[6] = 0x30; c->r[7] = 0xC6; c->r[8] = lit ? 0xB : 0xA;
    c->r[31] = lit ? 0x088B8C44u : 0x088B8C60u; f_0880A6CC(c);
    ARG(0) = (uint32_t)S8(c->r[21] + 47);
    c->r[5] = 0x08A30000u;
    if (ARG(0) != c->r[16]) {
        ARG(0) = *W((ARG(0) << 2) + 0x08A379C0u);
        c->r[5] = 1; c->r[6] = 0xA0; c->r[7] = 0x2F; c->r[8] = 0xB;
        c->r[31] = 0x088B8C90u; f_0880A6CC(c);
    }
    static const struct { uint32_t table; uint8_t y; uint32_t back; } T[4] = {
        { 0x08A379D0u, 0x3E, 0x088B8CBCu }, { 0x08A379DCu, 0x5C, 0x088B8CF0u },
        { 0x08A37AE4u, 0x6B, 0x088B8D1Cu }, { 0x08A37AECu, 0x7A, 0x088B8D50u } };
    for (int k = 0; k < 4; k++) {
        if (k == 0) ARG(0) = (uint32_t)S8(c->r[21] + 76);
        else if (k == 1) ARG(0) = (uint32_t)S8(0x08B02E0Cu + 1);
        else if (k == 2) ARG(0) = (uint32_t)S8(c->r[21] + 119);
        else { c->r[16] = 0x08A058A0u; ARG(0) = (uint32_t)S8(c->r[16] + 516); }
        ARG(0) = *W((ARG(0) << 2) + T[k].table);
        c->r[5] = 1; c->r[6] = 0xA0; c->r[7] = T[k].y; c->r[8] = 0xB;
        c->r[31] = T[k].back; f_0880A6CC(c);
    }
    ARG(0) = *W(((uint32_t)*B(c->r[16] + 511) << 2) + 0x08A37B34u);
    c->r[5] = 1; c->r[6] = 0xA0; c->r[7] = 0x8A; c->r[8] = 0xB;
    c->r[31] = 0x088B8D7Cu; f_0880A6CC(c);
    c->r[16] = 0x08A37AF4u;
    ARG(0) = *W(((uint32_t)S8(c->r[21] + 187) << 2) + c->r[16]);
    c->r[5] = 1; c->r[6] = 0xA0; c->r[7] = 0x99; c->r[8] = 0xB;
    c->r[31] = 0x088B8DA8u; f_0880A6CC(c);
    ARG(0) = *W(((uint32_t)S8(c->r[21] + 188) << 2) + c->r[16]);
    c->r[5] = 1; c->r[6] = 0xA0; c->r[7] = 0xA8; c->r[8] = 0xB;
    c->r[31] = 0x088B8DCCu; f_0880A6CC(c);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 52 + 4 * k);
    c->r[30] = *W(c->r[29] + 84);
    c->r[31] = *W(c->r[29] + 88);
    c->r[29] += 0x60;
}

/* (tail, s5 the fighter, s2 the line, s0 the 'none' look, the two texts at +44 / +48 of the frame):
 * the stats page: its two labels (the second lit on line 0xB) and the fighter's values (+47 unless
 * none, +76, +1 of 0x08B02E0C, +119, +516 / +511 of 0x08A058A0, +187, +188) from their text tables
 * (0x08A379C0..0x08A37B34) at x 0xA0; then s0..s7, fp and ra back from +52 and the 0x60 frame gone. */
SFA_FUNC(088B8C08, stats_page_tail) {
    ARG(0) = *W(c->r[29] + 44); c->r[5] = 1; c->r[6] = 0x30; c->r[7] = 0xB7; c->r[8] = 0xA;
    c->r[31] = 0x088B8C20u; f_0880A6CC(c);
    stats_page_from_second(c);
}

/* (vertices, count, slot, colour, r8 the layer, r9 the texture row): a textured polygon: the blend
 * mode by the slot's (0x08B0C334, 24 bytes) +20 texture's +24 word (top byte 5..6: 0, 7..8: 1, others
 * 2, or 3 with bit 0 of the next byte), a 0x1C draw command with its vertices
 * (moved +0x30 / -8, red and blue swapped, the +6 / +8 texture places), the texture's size (+36 /
 * +40), its row (0x09525E08 + 32 * row), and queued by 0x089E44EC (the first vertex's +4 low byte, 1)
 * (s0..s7, fp and ra kept at +24, 0x40 frame). */
SFA_FUNC(089E1B34, textured_polygon_queue) {
    c->r[29] -= 0x40;
    c->r[6] <<= 3;
    c->r[10] = c->r[6] + c->r[6];
    *W(c->r[29] + 48) = c->r[22];
    c->r[22] = c->r[6] + c->r[10] + 0x08B0C334u;
    *W(c->r[29] + 44) = c->r[21];
    c->r[21] = *W(c->r[22] + 20);
    *W(c->r[29] + 36) = c->r[19];
    c->r[19] = c->r[5];
    c->r[5] = *W(c->r[21] + 24);
    *W(c->r[29] + 32) = c->r[18];
    *W(c->r[29] + 52) = c->r[23];
    c->r[23] = ARG(0);
    c->r[18] = 0xFF000000u;
    *W(c->r[29] + 28) = c->r[17];
    ARG(0) = (c->r[5] & c->r[18]) >> 24;
    c->r[17] = 0xFF0000;
    c->r[5] &= c->r[17];
    *W(c->r[29] + 56) = c->r[30];
    c->r[30] = (c->r[9] << 4) & 0xFFFF;
    ARG(0) &= 0xFF;
    c->r[5] = (c->r[5] >> 16) & 0xFF;
    *W(c->r[29] + 16) = c->r[8];
    c->r[6] = (int32_t)ARG(0) < 7;
    *W(c->r[29] + 24) = c->r[16];
    *W(c->r[29] + 40) = c->r[20];
    *W(c->r[29] + 60) = c->r[31];
    *W(c->r[29] + 20) = c->r[7];
    int check = 0;
    if (c->r[6] != 0) {
        ARG(0) = (int32_t)ARG(0) < 5;
        c->r[20] = 2;
        if (ARG(0) != 0) check = 1; else c->r[20] = 0;
    } else {
        ARG(0) = (int32_t)ARG(0) < 9;
        c->r[20] = 2;
        if (ARG(0) == 0) check = 1; else c->r[20] = 1;
    }
    if (check) {
        ARG(0) = c->r[5] & 1;
        if (ARG(0) != 0) c->r[20] = 3;
    }
    ARG(0) = 0x1C;
    c->r[31] = 0x089E1BFCu; f_089E40C0(c);
    c->r[16] = c->r[2];
    ARG(0) = c->r[19] << 4;
    c->r[31] = 0x089E1C08u; f_089E40C0(c);
    c->r[5] = 0;
    *W(c->r[16]) = c->r[2];
    c->r[6] = c->r[5] < c->r[19];
    ARG(0) = c->r[2];
    if (c->r[6] != 0) {
        c->r[6] = c->r[23];
        do {
            *H(ARG(0) + 8) = (uint16_t)((uint32_t)S16(c->r[6]) + 0x30);
            *H(ARG(0) + 10) = (uint16_t)((uint32_t)S16(c->r[6] + 2) - 8);
            c->r[7] = *W(c->r[6] + 12);
            c->r[8] = (c->r[7] & 0xFF) << 16;
            c->r[9] = c->r[7] & 0xFF00;
            c->r[10] = c->r[7] & c->r[17];
            c->r[8] |= c->r[9];
            c->r[9] = c->r[10] >> 16;
            c->r[7] &= c->r[18];
            c->r[7] = c->r[8] | c->r[9] | c->r[7];
            *W(ARG(0) + 4) = c->r[7];
            c->r[7] = *H(c->r[6] + 6);
            c->r[5] += 1;
            *H(ARG(0)) = (uint16_t)c->r[7];
            c->r[7] = *H(c->r[6] + 8);
            c->r[6] += 0x10;
            *H(ARG(0) + 2) = (uint16_t)c->r[7];
            c->r[7] = c->r[5] < c->r[19];
            ARG(0) += 0x10;
        } while (c->r[7] != 0);
    }
    ARG(0) = *W(c->r[21] + 36);
    c->r[5] = c->r[30] + c->r[30];
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[21] + 40);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = *W(0x09520000u + 24072) + c->r[5];
    *W(c->r[16] + 4) = ARG(0);
    ARG(0) = *W(c->r[29] + 20);
    c->r[5] = *W(c->r[22]);
    *W(c->r[16] + 12) = ARG(0);
    *W(c->r[16] + 8) = c->r[5];
    *W(c->r[16] + 16) = c->r[19];
    ARG(0) = *W(c->r[29] + 16);
    *B(c->r[16] + 24) = (uint8_t)c->r[20];
    *B(c->r[16] + 25) = 0;
    *B(c->r[16] + 26) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[23] + 4) & 0xFF;
    c->r[5] = c->r[16]; c->r[6] = 1;
    c->r[31] = 0x089E1CE4u; f_089E44EC(c);
    c->r[16] = *W(c->r[29] + 24);
    c->r[17] = *W(c->r[29] + 28);
    for (int k = 2; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 24 + 4 * k);
    c->r[30] = *W(c->r[29] + 56);
    c->r[31] = *W(c->r[29] + 60);
    c->r[29] += 0x40;
}

void f_08821384(Cpu *c); void f_0894CC44(Cpu *c);

/* (prop, +88 its fighter): step 0 held in its hand (6 in front, look +76 of 0x08A679B8); 1 on the
 * fighter's +77 bit 1 raised (0x19 in front, 3 up, look +84, a 0x18 kind-2 flash on the fighter); 2
 * when it clears thrown (8 across by the facing from 0x44 in front, 0x38 below, 2 up, -0x4000, look
 * +80); 3.. flies (+4 on at the fighter's floor) with 0x08821384, drawn on alternate frames; drawn by
 * 0x08821424 (s0, s1 and ra kept at +16). */
SFA_FUNC(08929688, held_prop_throw) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    int draw = 1;
    if (ARG(0) == 0) {
        *B(c->r[16] + 5) = 1;
        c->r[7] = *B(c->r[16] + 11);
        ARG(0) = 0x08A679B8u;
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        c->r[6] = c->r[7] != 0 ? 6 : 0xFFFFFFFAu;
        c->r[7] = ARG(0);
        *H(c->r[16] + 18) = (uint16_t)(c->r[5] + c->r[6]);
        c->r[5] = (uint32_t)S16(c->r[17] + 22);
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[7] + 76);
        ARG(0) = c->r[16]; c->r[31] = 0x089296ECu; f_0882196C(c);
    } else if (ARG(0) == 1) {
        c->r[5] = 2;
        ARG(0) = (uint32_t)S8(c->r[17] + 77) & 1;
        if (ARG(0) == 0) {
            ARG(0) = 2;
        } else {
            ARG(0) = 2;
            *B(c->r[16] + 5) = 2;
            c->r[7] = *B(c->r[16] + 11);
            ARG(0) = 0x08A679B8u;
            c->r[5] = (uint32_t)S16(c->r[17] + 18);
            c->r[6] = c->r[7] != 0 ? 0x19 : 0xFFFFFFE7u;
            *H(c->r[16] + 18) = (uint16_t)(c->r[5] + c->r[6]);
            c->r[5] = (uint32_t)S16(c->r[17] + 22) - 3;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = *W(ARG(0) + 84);
            ARG(0) = c->r[16]; c->r[31] = 0x08929750u; f_0882196C(c);
            ARG(0) = 0x18; c->r[5] = 2;
            c->r[31] = 0x0892975Cu; f_08822EAC(c);
            c->r[5] = c->r[2];
            if (c->r[5] != 0) *W(c->r[5] + 88) = c->r[17];
        }
    } else if (ARG(0) == 2) {
        ARG(0) = (uint32_t)S8(c->r[17] + 77) & 1;
        if (ARG(0) != 0) {
            ARG(0) = 3;
        } else {
            ARG(0) = 3;
            c->r[5] = *B(c->r[16] + 11);
            *B(c->r[16] + 5) = 3;
            ARG(0) = 0x08A679B8u;
            if (c->r[5] == 0) { *W(c->r[16] + 96) = 0x80000; c->r[5] = 0x44; }
            else { *W(c->r[16] + 96) = 0xFFF80000u; c->r[5] = 0xFFFFFFBCu; }
            *W(c->r[16] + 104) = 0;
            c->r[6] = 0x20000;
            c->r[7] = 0xFFFFC000u;
            *W(c->r[16] + 100) = c->r[6];
            *W(c->r[16] + 108) = c->r[7];
            c->r[6] = (uint32_t)S16(c->r[17] + 18);
            *H(c->r[16] + 18) = (uint16_t)(c->r[6] + c->r[5]);
            c->r[5] = (uint32_t)S16(c->r[17] + 22) + 0x38;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = *W(ARG(0) + 80);
            ARG(0) = c->r[16]; c->r[31] = 0x089297F0u; f_0882196C(c);
        }
    } else {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 20);
        ARG(0) += c->r[5];
        c->r[7] = *W(c->r[16] + 100);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = *W(c->r[16] + 104);
        c->r[6] += c->r[7];
        c->r[8] = *W(c->r[16] + 108);
        *W(c->r[16] + 20) = c->r[6];
        *W(c->r[16] + 96) = c->r[5] + ARG(0);
        ARG(0) = c->r[7] + c->r[8];
        *W(c->r[16] + 100) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (int32_t)S16(c->r[17] + 132) < (int32_t)S16(c->r[16] + 22);
            if (ARG(0) == 0) *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08929858u; f_08821384(c);
        c->r[5] = (uint32_t)S8(0x08E75910u + 66);
        ARG(0) = (uint32_t)S8(0x08E75910u + 59);
        ARG(0) = (c->r[5] + ARG(0)) & 1;
        draw = ARG(0) != 0;
    }
    if (draw) { ARG(0) = c->r[16]; c->r[31] = 0x08929880u; f_08821424(c); }
    tail_s0_s1(c);
}

/* (fighter): r2 1 when its special move (+236) may start: first, under 8 with a colour (+386 not -1),
 * the move's character (0x13 for +491 bit 5, else 0x11) is set by 0x0894CC44 unless it is already
 * +338; then by the move and that character: 0 and 1 for 0x11 (0 picking +193 by +290 bits 5 / 6 / 7),
 * 2 colour 0 or 0x13, 3 a colour for 0x13, 4 / 5 / 6 colour 0 / not 1 / not 1 with 0x11 / 0x11 / 0x13
 * and +366 48 on, 7 colour 0 with 0x13 and +366 5 on, 8 a colour, 9 with +254, 0xA..0xC always
 * (s0..s2 and ra kept at +16). */
SFA_FUNC(08949C44, special_move_allowed) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 386);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0;
    c->r[6] = 0xFFFFFFFFu;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 236);
    if (c->r[5] != c->r[6] && (int32_t)ARG(0) < 8) {
        c->r[6] = (uint32_t)S8(c->r[16] + 491) & 0x10;
        c->r[5] = c->r[6] != 0 ? 0x13 : 0x11;
        c->r[6] = (uint32_t)S8(c->r[16] + 338);
        c->r[17] = c->r[5];
        c->r[5] &= 0xFF;
        if (c->r[6] != c->r[17]) {
            ARG(0) = c->r[16]; c->r[31] = 0x08949CA8u; f_0894CC44(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 236);
        }
    }
    c->r[5] = 1;
    uint32_t col = 0;
    switch (ARG(0)) {
    case 0:
        if (c->r[17] == 0x11) {
            ARG(0) = *H(c->r[16] + 290);
            if (ARG(0) & 0x10) *B(c->r[16] + 193) = 0;
            else if (ARG(0) & 0x20) *B(c->r[16] + 193) = 1;
            else if (ARG(0) & 0x40) *B(c->r[16] + 193) = 2;
            c->r[18] = 1;
        }
        break;
    case 1:
        if (c->r[17] == 0x11) c->r[18] = 1;
        break;
    case 2:
        col = (uint32_t)S8(c->r[16] + 386);
        if (col == 0 || c->r[17] == 0x13) c->r[18] = 1;
        break;
    case 3:
        col = (uint32_t)S8(c->r[16] + 386);
        if ((int32_t)col >= 0 && c->r[17] == 0x13) c->r[18] = 1;
        break;
    case 4:
        col = (uint32_t)S8(c->r[16] + 386);
        if (col == 0 && c->r[17] == 0x11 && !(S16(c->r[16] + 366) < 48)) c->r[18] = 1;
        break;
    case 5:
        col = (uint32_t)S8(c->r[16] + 386);
        if (col != 1 && c->r[17] == 0x11 && !(S16(c->r[16] + 366) < 48)) c->r[18] = 1;
        break;
    case 6:
        col = (uint32_t)S8(c->r[16] + 386);
        if (col != 1 && c->r[17] == 0x13 && !(S16(c->r[16] + 366) < 48)) c->r[18] = 1;
        break;
    case 7:
        col = (uint32_t)S8(c->r[16] + 386);
        if (col == 0 && c->r[17] == 0x13 && !(S16(c->r[16] + 366) < 5)) c->r[18] = 1;
        break;
    case 8:
        col = (uint32_t)S8(c->r[16] + 386);
        if ((int32_t)col >= 0) c->r[18] = 1;
        break;
    case 9:
        if (S8(c->r[16] + 254) != 0) c->r[18] = 1;
        break;
    case 0xA: case 0xB: case 0xC:
        c->r[18] = 1;
        break;
    default:
        break;
    }
    (void)col;
    c->r[2] = c->r[18];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

void f_08999370(Cpu *c);

/* (fighter, +92 the rival): the 0x4E slam (+196 the step): 0 waits (0x08861848) for +77 (negative:
 * 0x0886DEC8; else on, look 7); 1 on +77 the leap (1 across, 4 up, -0x7000); 2 lands (0x08999370 at
 * its floor: +73 clear, +74 set, both shaken 9 / 5); 3 the throw (the rival's +698, 0x13000 across, 8
 * up, -0xB000, +73, 0x0887DD30 0x50, 0x0886B144 0x4E); 4 lands again (+74); 5 0x08864740 on a +75 hit;
 * the waits with 0x08861848 / 0x0886DDCC (s0, s1 and ra kept at +16). */
SFA_FUNC(08995918, slam_4e_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08995940u; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08995954u; f_0886DEC8(c);
        } else {
            c->r[5] = (uint32_t)S8(c->r[16] + 196) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 196) = (uint8_t)c->r[5];
            c->r[5] = 7;
            c->r[31] = 0x08995970u; f_0886CA2C(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08995978u; f_0886DDCC(c);
        }
        goto out;
    }
    c->r[17] = 1;
    if (ARG(0) == c->r[17]) {
        c->r[6] = 2;
        ARG(0) = c->r[16]; c->r[31] = 0x08995994u; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 196);
            c->r[5] = 0x10000;
            ARG(0) += 1;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *W(c->r[16] + 96) = c->r[5];
            *W(c->r[16] + 100) = 0x40000;
            ARG(0) = 0xFFFF9000u;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = ARG(0);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x089959D0u; f_0886DDCC(c);
    } else if (ARG(0) == 2) {
        c->r[6] = 2;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != c->r[6]) { ARG(0) = c->r[16]; c->r[31] = 0x089959F4u; f_08861848(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x089959FCu; f_08999370(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
            if (c->r[5] == 0) {
                c->r[5] = (uint32_t)S8(c->r[16] + 196);
                ARG(0) <<= 16;
                c->r[5] += 1;
                *B(c->r[16] + 196) = (uint8_t)c->r[5];
                *W(c->r[16] + 20) = ARG(0);
                *B(c->r[16] + 73) = 0;
                *B(c->r[16] + 74) = (uint8_t)c->r[17];
                ARG(0) = c->r[16]; c->r[31] = 0x08995A3Cu; f_08861848(c);
                ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 5;
                c->r[31] = 0x08995A4Cu; f_0886E3CC(c);
                ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 5;
                c->r[31] = 0x08995A5Cu; f_0886E3CC(c);
            }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08995A64u; f_0886DDCC(c);
    } else if (ARG(0) == 3) {
        c->r[6] = 3;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        ARG(0) = 0x10000;
        *B(c->r[5] + 698) = (uint8_t)c->r[17];
        ARG(0) += 0x3000;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 100) = 0x80000;
        ARG(0) = 0xFFFF0000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) += 0x5000;
        *W(c->r[16] + 108) = ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        ARG(0) = c->r[16]; c->r[5] = 0x50;
        c->r[31] = 0x08995AB4u; f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 0x4E;
        c->r[31] = 0x08995AC0u; f_0886B144(c);
    } else if (ARG(0) == 4) {
        c->r[5] = 5;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) {
            *B(c->r[16] + 74) = (uint8_t)c->r[17];
            ARG(0) = c->r[16]; c->r[31] = 0x08995AE8u; f_08861848(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08995AF0u; f_08999370(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            if (ARG(0) == 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 196);
                *B(c->r[16] + 74) = (uint8_t)c->r[17];
                *B(c->r[16] + 196) = (uint8_t)(ARG(0) + 1);
                ARG(0) = c->r[16]; c->r[31] = 0x08995B24u; f_08861848(c);
            }
        }
    } else if (ARG(0) == 5) {
        c->r[5] = 5;
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x08995B48u; f_08864740(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x08995B58u; f_08861848(c); }
    } else {
        c->r[5] = 5;
        c->r[6] = 3;
    }
out:
    tail_s0_s1(c);
}

/* (fighter, +92 the rival): the 0x4F hop throw (+196 the step): 0 waits for +77 (set: 0x0886DEC8)
 * then hops (+73, 4 across, 0x48000 up, -0x800 / -0x3800, look 7); 1 lands at its floor (+74), else
 * 0x08999370; 2 the grab (+35 of 0x092E1228 0x16, +82 0x10, +698, 0x0886B68C 0x50, both shaken 9 / 5);
 * 3 after +82 the throw (the rival's +698, 0x0886B144 0x4F, -2 back, 5 up, -0x3C00); 4 lands
 * (0x08999370 at the floor: 0x08864740; +74 on +77) (s0 and ra kept at +16). */
SFA_FUNC(08995B6C, hop_throw_4f_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08995B90u; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08995BA4u; f_08861848(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08995BACu; f_0886DEC8(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 196);
            c->r[5] = 1;
            ARG(0) += 1;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *B(c->r[16] + 73) = 1;
            *W(c->r[16] + 96) = 0x40000;
            ARG(0) = 0x48000;
            c->r[5] = 0xFFFFF800u;
            *W(c->r[16] + 100) = ARG(0);
            ARG(0) = 0xFFFFC800u;
            *W(c->r[16] + 104) = c->r[5];
            *W(c->r[16] + 108) = ARG(0);
            ARG(0) = c->r[16]; c->r[5] = 7;
            c->r[31] = 0x08995BF4u; f_0886CA2C(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08995BFCu; f_0886DDCC(c);
        }
        goto out;
    }
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        c->r[7] = 2;
        c->r[6] = *W(c->r[16] + 100);
        int landed = 0;
        if ((int32_t)c->r[6] < 0) {
            c->r[6] = (uint32_t)S16(c->r[16] + 132);
            c->r[7] = (uint32_t)S16(c->r[16] + 22);
            c->r[7] = (int32_t)c->r[6] < (int32_t)c->r[7];
            ARG(0) += 1;
            landed = c->r[7] == 0;
        }
        if (landed) {
            c->r[6] <<= 16;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *W(c->r[16] + 20) = c->r[6];
            *B(c->r[16] + 74) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = 0x08995C48u; f_08861848(c);
            ARG(0) = c->r[16]; c->r[31] = 0x08995C50u; f_0886DDCC(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x08995C60u; f_08999370(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08995C74u; f_08861848(c); }
            ARG(0) = c->r[16]; c->r[31] = 0x08995C7Cu; f_0886DDCC(c);
        }
    } else if (ARG(0) == 2) {
        c->r[7] = 3;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        c->r[6] = 0x092E1228u;
        ARG(0) = 0x16;
        *B(c->r[6] + 35) = 0x16;
        ARG(0) = 0x10;
        *H(c->r[16] + 82) = 0x10;
        *B(c->r[16] + 698) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x50;
        c->r[31] = 0x08995CBCu; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08995CC4u; f_0886DDCC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 5;
        c->r[31] = 0x08995CD4u; f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 5;
        c->r[31] = 0x08995CE4u; f_0886E3CC(c);
    } else if (ARG(0) == 3) {
        c->r[7] = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[8] = c->r[7] << 16;
        *H(c->r[16] + 82) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)((int32_t)c->r[8] >> 16);
        ARG(0) += 1;
        if (c->r[7] != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x08995D18u; f_0886DDCC(c);
        } else {
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *B(c->r[6] + 698) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[5] = 0x4F;
            c->r[31] = 0x08995D34u; f_0886B144(c);
            *W(c->r[16] + 96) = 0xFFFE0000u;
            *W(c->r[16] + 100) = 0x50000;
            ARG(0) = 0xFFFFC400u;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = ARG(0);
        }
    } else if (ARG(0) == 4) {
        c->r[6] = 4;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            *B(c->r[16] + 74) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = 0x08995D74u; f_08861848(c);
        }
        ARG(0) = c->r[16]; c->r[31] = 0x08995D7Cu; f_08999370(c);
        int down = 0;
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            down = ARG(0) == 0;
        }
        ARG(0) = c->r[16];
        if (down) { c->r[31] = 0x08995DB0u; f_08864740(c); }
        else { c->r[31] = 0x08995DA0u; f_08861848(c); }
    } else {
        c->r[6] = 4;
    }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

void f_088B8C08(Cpu *c); void f_089FB928(Cpu *c); void f_089FB6A8(Cpu *c); void f_089FBA04(Cpu *c);

/* (tail): the stats page from its first label (+40 of the frame) dim, the second (+44) lit for line
 * 0xA (else 0x088B8C08 draws it and the rest), then the rest as 0x088B8C08. */
SFA_FUNC(088B8BC4, stats_page_tail_a) {
    ARG(0) = *W(c->r[29] + 40); c->r[5] = 1; c->r[6] = 0x30; c->r[7] = 0xA8; c->r[8] = 0xA;
    c->r[31] = 0x088B8BDCu; f_0880A6CC(c);
    ARG(0) = 0xA;
    if (c->r[18] != ARG(0)) {
        ARG(0) = *W(c->r[29] + 44);
        f_088B8C08(c);
        return;
    }
    ARG(0) = *W(c->r[29] + 44); c->r[5] = 1; c->r[6] = 0x30; c->r[7] = 0xB7; c->r[8] = 0xB;
    c->r[31] = 0x088B8C00u; f_0880A6CC(c);
    stats_page_from_second(c);
}

/* One radar point (as 0x08842A1C, batch 476): the stat (at least 8) as a float in f. */
static void radar_point_stat(Cpu *c, int f, gaddr at) {
    c->r[19] = (uint32_t)S16(at);
    if ((int32_t)c->r[19] < 8) c->r[19] = 8;
    c->f[f] = c->r[19];
    FSET(c, f, (float)(int32_t)c->f[f]);
}

/* (chart): the five-point stat chart (as 0x08842A1C, batch 476) of the stats at +20..+28 of 0x09525DA0
 * with the double pair at 0x08A3F378 (s0..s3 and ra kept at the 0x20 frame). */
SFA_FUNC(088EA498, stat_chart_points_b) {
    c->r[29] -= 0x20;
    c->r[6] = 0xBE1D036Au;
    c->r[5] = 0x09525DA0u;
    c->f[13] = c->r[6];
    *W(c->r[29] + 12) = c->r[19];
    c->r[6] = 0x3ECCCCCDu;
    c->f[12] = c->r[6];
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29] + 8) = c->r[18];
    *W(c->r[29] + 16) = c->r[31];
    radar_point_stat(c, 14, c->r[5] + 20);
    c->r[6] = 0xBF000000u;
    c->f[15] = c->r[6];
    *H(ARG(0) + 12) = 0;
    FSET(c, 14, FS(c, 14) * FS(c, 15));
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    c->r[6] = c->f[14];
    *H(ARG(0) + 24) = (uint16_t)c->r[6];
    static const uint32_t kx[3] = { 0x3EF258BFu, 0x3E962FC9u, 0xBE962FC9u };
    static const int fy[3] = { 13, 12, 12 };
    for (int k = 0; k < 3; k++) {
        radar_point_stat(c, 14, c->r[5] + 22 + 2 * (uint32_t)k);
        c->r[6] = kx[k];
        c->f[15] = c->r[6];
        FSET(c, 15, FS(c, 14) * FS(c, 15));
        int out = k == 2 ? 12 : 14;
        FSET(c, out, FS(c, 14) * FS(c, fy[k]));
        c->f[15] = (uint32_t)CVT_TRUNC(c, FS(c, 15));
        c->f[out] = (uint32_t)CVT_TRUNC(c, FS(c, out));
        c->r[6] = c->f[15];
        *H(ARG(0) + 14 + 2 * (uint32_t)k) = (uint16_t)c->r[6];
        c->r[6] = c->f[out];
        *H(ARG(0) + 26 + 2 * (uint32_t)k) = (uint16_t)c->r[6];
    }
    radar_point_stat(c, 12, c->r[5] + 28);
    c->r[5] = 0xBEF258BFu;
    c->f[14] = c->r[5];
    c->r[6] = 1;
    FSET(c, 14, FS(c, 12) * FS(c, 14));
    *B(ARG(0) + 93) = 1;
    c->r[17] = *W(0x08A3F37Cu);
    c->r[16] = *W(0x08A3F378u);
    FSET(c, 12, FS(c, 12) * FS(c, 13));
    c->f[14] = (uint32_t)CVT_TRUNC(c, FS(c, 14));
    c->r[19] = 0;
    c->r[18] = ARG(0);
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    c->r[5] = c->f[14];
    *H(ARG(0) + 20) = (uint16_t)c->r[5];
    c->r[5] = c->f[12];
    *H(ARG(0) + 32) = (uint16_t)c->r[5];
    do {
        ARG(0) = (uint32_t)S16(c->r[18] + 12);
        c->r[31] = 0x088EA638u; f_089FB928(c);
        c->r[5] = c->r[3]; c->r[7] = c->r[17]; ARG(0) = c->r[2]; c->r[6] = c->r[16];
        c->r[31] = 0x088EA64Cu; f_089FB6A8(c);
        c->r[5] = c->r[3]; ARG(0) = c->r[2];
        c->r[31] = 0x088EA658u; f_089FBA04(c);
        *H(c->r[18] + 12) = (uint16_t)c->r[2];
        c->r[19] += 1;
        ARG(0) = (int32_t)c->r[19] < 5;
        c->r[18] += 2;
    } while (ARG(0) != 0);
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[19] = *W(c->r[29] + 12);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

void f_089CA2D4(Cpu *c); void f_089CA568(Cpu *c);

/* Whether the fighter s0 chooses by its +290 bit 1 (no +373 and +386 the side s1) rather than by its
 * +508 distance (as in batch 476). */
static int by_flag_not_distance(Cpu *c) {
    return S8(c->r[16] + 373) == 0 && (uint32_t)S8(c->r[16] + 386) == c->r[17];
}

/* The start shared by 0x089CA274 / 0x089CA508: +7 on, facing +697 (+235), 0x08863114 and the look
 * +194 (0x0886CA2C); r4 its +194 again (s0, s1 and ra kept at +16). */
static void pick_move_start(Cpu *c, uint32_t ra_a, uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = ra_a; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = ra_b; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
}

/* (fighter): the move pick: +7 on facing +697 with its +194 look; +194 0 the move 0 / 1 by the flag
 * or +508 under 32 (an even-fourth roll's 0xA), 1.. as 0x089CA2D4 (s0, s1 and ra kept at +16). */
SFA_FUNC(089CA274, pick_move_a) {
    pick_move_start(c, 0x089CA2ACu, 0x089CA2B8u);
    if ((int32_t)ARG(0) > 0) { f_089CA2D4(c); return; }
    if ((int32_t)ARG(0) == 0) {
        int near = by_flag_not_distance(c) ? (*H(c->r[16] + 290) & 1) != 0 : S16(c->r[16] + 508) < 32;
        c->r[17] = near ? 0 : 1;
        c->r[31] = 0x089CA33Cu; f_08821368(c);
        ARG(0) = c->r[2] & 3;
        int skip = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!skip) { c->r[5] = 0xA; c->r[31] = 0x089CA354u; f_088D2E04(c); ARG(0) = c->r[16]; }
        c->r[5] = c->r[17];
        c->r[31] = 0x089CA360u; f_088D3A64(c);
    }
    tail_s0_s1(c);
}

/* (fighter): the move pick: +7 on facing +697 with its +194 look; +194 0 the move 6 / 7 by the flag
 * or +508 under 48 (+310 set, an even-fourth roll's 0x18), 1.. as 0x089CA568 (s0, s1 and ra kept at
 * +16). */
SFA_FUNC(089CA508, pick_move_b) {
    pick_move_start(c, 0x089CA540u, 0x089CA54Cu);
    if ((int32_t)ARG(0) > 0) { f_089CA568(c); return; }
    if ((int32_t)ARG(0) == 0) {
        int near = by_flag_not_distance(c) ? (*H(c->r[16] + 290) & 1) != 0 : S16(c->r[16] + 508) < 48;
        c->r[5] = near ? 6 : 7;
        ARG(0) = c->r[16]; c->r[31] = 0x089CA5D8u; f_088D3A64(c);
        *B(c->r[16] + 310) = (uint8_t)c->r[17];
        c->r[31] = 0x089CA5E0u; f_08821368(c);
        ARG(0) = c->r[2] & 3;
        int skip = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!skip) { c->r[5] = 0x18; c->r[31] = 0x089CA5F4u; f_088D2E04(c); }
    }
    tail_s0_s1(c);
}

void f_088A1AB8(Cpu *c); void f_088A1D30(Cpu *c); void f_088A225C(Cpu *c); void f_088A60F8(Cpu *c);
void f_088A167C(Cpu *c); void f_088D6378(Cpu *c); void f_088E348C(Cpu *c); void f_088A1F38(Cpu *c);
void f_088A1BA4(Cpu *c); void f_088A1CE8(Cpu *c); void f_088A1D08(Cpu *c);

/* (counter): the side's (by +53 of 0x08E75910) win counter (+478 of 0x092E3EA0 / 0x092E4338) and its
 * 100 - wins as up to three digit glyphs (0x232 + digit, the leading ones left out; the second
 * number's last marked 0x8000) into the frame list 0x08B026EC (x from 0x10 by 0x40, the numbers' widths
 * at +112 / +114, +116 / +117 for 2 or more), the score (+352) as seven characters (spaces for the
 * leading zeros) into 0x08A251AB, then 0x0882196C (0x08A25198) (s0 and ra kept at +16). */
SFA_FUNC(088845A8, win_counter_digits) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4) + 1;
    c->r[3] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    *B(ARG(0) + 9) = 1;
    c->r[6] = 6;
    *H(ARG(0) + 86) = 8;
    *W(ARG(0) + 148) = 6;
    *B(ARG(0) + 14) = 0;
    c->r[8] = 1;
    *B(ARG(0) + 13) = 3;
    *B(ARG(0) + 12) = 1;
    c->r[7] = 0x20;
    *H(ARG(0) + 24) = 7;
    *H(ARG(0) + 18) = 0x20;
    *H(ARG(0) + 22) = 0xC8;
    *H(ARG(0) + 20) = 0;
    c->r[10] = 0x08B026ECu;
    *H(ARG(0) + 16) = 0;
    *W(ARG(0) + 156) = c->r[10];
    c->r[9] = (uint32_t)S8(0x08E75910u + 53) & 1;
    c->r[11] = 0x64;
    c->r[6] = 0xA;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x08A251ABu;
    c->r[9] = c->r[9] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[2] = *H(c->r[9] + 478);
    c->r[9] = *W(c->r[9] + 352);
    c->r[11] -= c->r[2];
    c->r[13] = (int32_t)c->r[2] < 2;
    c->r[12] = (int32_t)c->r[11] < 2;
    *B(ARG(0) + 116) = c->r[13] == 0 ? (uint8_t)c->r[3] : 0;
    *B(ARG(0) + 117) = c->r[12] == 0 ? (uint8_t)c->r[3] : 0;
    c->r[24] = 0x10;
    c->r[15] = c->r[7];
    c->r[3] = 0;
    c->r[13] = 2;
    c->r[12] = 0x8000;
    do {
        c->r[14] = 0x64;
        c->r[31] = c->r[3] != 0 ? c->r[11] : c->r[2];
        c->r[25] = 0;
        do {
            int show = c->r[14] == c->r[8];
            if (!show) {
                DIV(c, c->r[31], c->r[14]);
                c->r[16] = c->lo;
                show = c->r[16] != 0;
            }
            if (show) {
                DIV(c, c->r[31], c->r[14]);
                *H(c->r[10]) = (uint16_t)c->r[24];
                *H(c->r[10] + 2) = (uint16_t)c->r[15];
                c->r[16] = c->lo;
                DIV(c, c->r[16], c->r[6]);
                c->r[16] = c->hi + 0x232;
                *H(c->r[10] + 4) = (uint16_t)c->r[16];
                if (c->r[3] == c->r[8] && c->r[25] == c->r[13]) {
                    c->r[16] = *H(c->r[10] + 4) + c->r[12];
                    *H(c->r[10] + 4) = (uint16_t)c->r[16];
                }
                c->r[10] += 6;
                c->r[24] += 0x40;
            }
            DIV(c, c->r[14], c->r[6]);
            c->r[25] += 1;
            c->r[16] = (int32_t)c->r[25] < 3;
            c->r[14] = c->lo;
        } while (c->r[16] != 0);
        c->r[14] = c->r[24] + 8;
        if (c->r[3] != 0) {
            *H(ARG(0) + 114) = (uint16_t)c->r[14];
        } else {
            *H(ARG(0) + 112) = (uint16_t)c->r[14];
            if (c->r[2] != 0) c->r[24] = c->r[14];
        }
        c->r[3] += 1;
        c->r[14] = (int32_t)c->r[3] < 2;
        c->r[24] += 0x28;
    } while (c->r[14] != 0);
    c->r[14] = 1000000;
    c->r[3] = 0;
    do {
        c->r[10] = c->r[3] + c->r[5];
        int show = c->r[14] == c->r[8];
        if (!show) {
            DIV(c, c->r[9], c->r[14]);
            c->r[11] = c->lo;
            show = c->r[11] != 0;
        }
        if (show) {
            DIV(c, c->r[9], c->r[14]);
            c->r[11] = c->lo;
            DIV(c, c->r[11], c->r[6]);
            c->r[11] = c->hi + 0x30;
            *B(c->r[10]) = (uint8_t)c->r[11];
        } else {
            *B(c->r[10]) = (uint8_t)c->r[7];
        }
        DIV(c, c->r[14], c->r[6]);
        c->r[3] += 1;
        c->r[10] = (int32_t)c->r[3] < 7;
        c->r[14] = c->lo;
    } while (c->r[10] != 0);
    c->r[5] = 0x08A25198u;
    c->r[31] = 0x088847D0u; f_0882196C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail of the team-battle round set-up, s0 / s4 / s6 the fighters, s5 the round, the frame's words at
 * +16..+36): the pairings set (0x088A1AB8, 0x088A1D30 into +28, three 0x088A225C, 0x088A60F8 0 and 1
 * unless mode 7 with a +79 6 record), the round started by 0x088A167C; when its +10 matches, the three
 * on stage by the round number (+56 0..3), +4 on (0x088D6378, 0x088E348C 1, +43 1, +72 -1, +22 bit 8),
 * each by 0x088A1F38, and 0x088A1BA4 for modes 0xD / 0x13 / 0x10 with +159 3..5, else 0x088A1CE8 and
 * 0x088A1D08; then s0..s7, fp and ra back from +40 and the 0x50 frame gone. */
SFA_FUNC(088A5DC8, team_round_setup_tail) {
    c->r[20] = *W(c->r[29] + 24);
    c->r[22] = 0x092E4C68u;
    ARG(0) = c->r[20]; c->r[5] = c->r[16]; c->r[6] = c->r[22];
    c->r[31] = 0x088A5DE4u; f_088A1AB8(c);
    c->r[5] = *W(c->r[29] + 32);
    ARG(0) = c->r[21]; c->r[31] = 0x088A5DF0u; f_088A1D30(c);
    c->r[5] = *W(c->r[29] + 20);
    *H(c->r[29] + 28) = (uint16_t)c->r[2];
    ARG(0) = c->r[20]; c->r[6] = c->r[19]; c->r[7] = 0;
    c->r[31] = 0x088A5E08u; f_088A225C(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[22]; c->r[6] = c->r[17]; c->r[7] = 0;
    c->r[31] = 0x088A5E1Cu; f_088A225C(c);
    ARG(0) = c->r[22]; c->r[5] = c->r[16]; c->r[6] = c->r[17]; c->r[7] = 0;
    c->r[31] = 0x088A5E30u; f_088A225C(c);
    ARG(0) = c->r[20]; c->r[5] = 0;
    c->r[31] = 0x088A5E3Cu; f_088A60F8(c);
    ARG(0) = (uint32_t)S8(c->r[18] + 114);
    c->r[5] = 7;
    int skip = 0;
    if (ARG(0) == c->r[5]) {
        ARG(0) = *W(c->r[29] + 16);
        c->r[5] = 6;
        ARG(0) = (uint32_t)S8(ARG(0) + 79);
        skip = ARG(0) == c->r[5];
    }
    if (!skip) {
        ARG(0) = c->r[16]; c->r[5] = 1;
        c->r[31] = 0x088A5E6Cu; f_088A60F8(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    ARG(0) = c->r[21]; c->r[5] = c->r[16];
    c->r[31] = 0x088A5F3Cu; f_088A167C(c);
    ARG(0) = *H(c->r[21] + 10);
    c->r[18] = *W(c->r[29] + 20);
    c->r[7] = *W(c->r[29] + 24);
    c->r[5] = *H(c->r[29] + 28);
    c->r[17] = *W(c->r[29] + 36);
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 56);
        int32_t n = (int32_t)ARG(0);
        if (n == 0) { c->r[23] = 0x092E47D0u; c->r[17] = c->r[23]; c->r[30] = c->r[7]; c->r[23] = c->r[18]; }
        else if (n == 1) { c->r[23] = 0x092E47D0u; c->r[17] = 0x092E4C68u; c->r[30] = c->r[7]; }
        else if (n == 2) { c->r[23] = 0x092E47D0u; c->r[17] = 0x092E4C68u; c->r[30] = c->r[18]; }
        else if (n == 3) { c->r[30] = c->r[7]; c->r[23] = c->r[18]; c->r[17] = 0x092E47D0u; }
        ARG(0) = *H(c->r[21] + 4);
        *H(c->r[21] + 6) = 0;
        ARG(0) += 1;
        *H(c->r[21] + 4) = (uint16_t)ARG(0);
        c->r[31] = 0x088A5FE8u; f_088D6378(c);
        ARG(0) = c->r[21]; c->r[5] = 1;
        c->r[31] = 0x088A5FF4u; f_088E348C(c);
        ARG(0) = 1;
        c->r[5] = (uint32_t)S16(c->r[21] + 22);
        c->r[6] = 0xFFFFFFFFu;
        *B(c->r[21] + 43) = 1;
        *B(c->r[21] + 72) = 0xFF;
        *H(c->r[21] + 22) = (uint16_t)(c->r[5] | 0x100);
        ARG(0) = c->r[30]; c->r[31] = 0x088A6018u; f_088A1F38(c);
        ARG(0) = c->r[23]; c->r[31] = 0x088A6020u; f_088A1F38(c);
        ARG(0) = c->r[17]; c->r[31] = 0x088A6028u; f_088A1F38(c);
        c->r[5] = (uint32_t)S8(c->r[21] + 114);
        int both = c->r[5] == 0xD || c->r[5] == 0x13;
        if (!both && c->r[5] == 0x10) {
            c->r[6] = (uint32_t)S8(c->r[16] + 159);
            both = c->r[6] == 4 || c->r[6] == 3 || c->r[6] == 5;
        }
        if (both) {
            ARG(0) = c->r[30]; c->r[5] = c->r[23]; c->r[6] = c->r[17];
            c->r[31] = 0x088A60A0u; f_088A1BA4(c);
        } else {
            ARG(0) = c->r[21]; c->r[5] = c->r[16]; c->r[6] = c->r[30]; c->r[7] = c->r[23];
            c->r[31] = 0x088A60B8u; f_088A1CE8(c);
            ARG(0) = c->r[16]; c->r[5] = c->r[30]; c->r[6] = c->r[23];
            c->r[31] = 0x088A60C8u; f_088A1D08(c);
        }
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 40 + 4 * k);
    c->r[30] = *W(c->r[29] + 72);
    c->r[31] = *W(c->r[29] + 76);
    c->r[29] += 0x50;
}

/* The stats page's labels from line k (the label at +32 + 4 * line of the frame, at y 0x8A + 15 *
 * line, lit for menu line 7 + line), then the rest from the fifth (as 0x088B8C08). */
static void stats_labels_from(Cpu *c, int k) {
    static const uint32_t lit_ra[4] = { 0x088B8B34u, 0x088B8B78u, 0x088B8BBCu, 0x088B8C00u };
    static const uint32_t dim_ra[4] = { 0x088B8B54u, 0x088B8B98u, 0x088B8BDCu, 0x088B8C20u };
    for (int j = k; j < 4; j++) {
        ARG(0) = 7 + (uint32_t)j;
        int lit = c->r[18] == ARG(0);
        ARG(0) = *W(c->r[29] + 32 + 4 * (uint32_t)j);
        c->r[5] = 1; c->r[6] = 0x30; c->r[7] = 0x8A + 15 * (uint32_t)j; c->r[8] = lit ? 0xB : 0xA;
        c->r[31] = lit ? lit_ra[j] : dim_ra[j]; f_0880A6CC(c);
    }
    stats_page_from_second(c);
}

/* (tail): the stats page from its first label (+32 of the frame, line 7 never lit). */
SFA_FUNC(088B8B3C, stats_page_tail_c) {
    ARG(0) = *W(c->r[29] + 32); c->r[5] = 1; c->r[6] = 0x30; c->r[7] = 0x8A; c->r[8] = 0xA;
    c->r[31] = 0x088B8B54u; f_0880A6CC(c);
    stats_labels_from(c, 1);
}

/* (tail): the stats page from its second label (+36 of the frame) dim. */
SFA_FUNC(088B8B80, stats_page_tail_b) {
    ARG(0) = *W(c->r[29] + 36); c->r[5] = 1; c->r[6] = 0x30; c->r[7] = 0x99; c->r[8] = 0xA;
    c->r[31] = 0x088B8B98u; f_0880A6CC(c);
    stats_labels_from(c, 2);
}

/* (fighter): from stage 2 (+0x7AF3 of 0x09510000) two 0x14 after-images (kinds 0 / 1, +82 its +664
 * doubled per image) and a 0x22 trail image (0x08822D2C, +82 +662, +608 the newest), each with its
 * +337 colour set (0x0887CAD0, +96), look and shade (by +338: 0x14 lit 1 / +337 + 0x1B for the images,
 * 0x29 its own +12 and four / six on, others -2 and three / four on), +72 / +86 / +164 (and the trail's
 * +255 5, +347 / +80 1, +122 / +121 / +81), +12 1 for +593 4, and 0x089CCEC0 for character 0x29 (s0..s6
 * and ra kept at +16, 0x30 frame). */
SFA_FUNC(0886E758, after_images) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    for (int k = 1; k < 7; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 44) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[31] = 0x0886E788u; f_0887CAD0(c);
    ARG(0) = (uint32_t)S8(0x09510000u + 30451);
    ARG(0) = (int32_t)ARG(0) < 2;
    c->r[17] = c->r[2];
    if (ARG(0) != 0) goto out;
    c->r[18] = 0;
    c->r[20] = 1;
    c->r[19] = 0x29;
    c->r[21] = 0xFFFFFFFEu;
    c->r[22] = 4;
    c->r[5] = c->r[18] & 0xFF;
    do {
        ARG(0) = 0x14;
        c->r[31] = 0x0886E7BCu; f_08822EAC(c);
        c->r[5] = *B(c->r[16] + 14);
        ARG(0) = c->r[2];
        *B(ARG(0) + 14) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *W(ARG(0) + 96) = c->r[17];
        *B(ARG(0) + 78) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 664);
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] <<= (c->r[18] & 31);
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 338);
        if ((int32_t)c->r[5] < 21 && !((int32_t)c->r[5] < 20)) {
            *B(ARG(0) + 12) = (uint8_t)c->r[20];
            c->r[5] = (uint32_t)S8(c->r[16] + 337) + 0x1B;
            *B(ARG(0) + 13) = (uint8_t)c->r[5];
        } else if (!((int32_t)c->r[5] < 21) && c->r[5] == c->r[19]) {
            *B(ARG(0) + 12) = (uint8_t)S8(c->r[16] + 12);
            c->r[5] = *B(c->r[16] + 13) + 4;
            *B(ARG(0) + 13) = (uint8_t)c->r[5];
        } else {
            *B(ARG(0) + 12) = (uint8_t)c->r[21];
            c->r[5] = *B(c->r[16] + 13) + 3;
            *B(ARG(0) + 13) = (uint8_t)c->r[5];
        }
        *B(ARG(0) + 72) = (uint8_t)c->r[20];
        *H(ARG(0) + 86) = *H(c->r[16] + 86);
        *W(ARG(0) + 164) = *W(c->r[16] + 164);
        c->r[5] = (uint32_t)S8(c->r[16] + 593);
        if (c->r[5] == c->r[22]) *B(ARG(0) + 12) = (uint8_t)c->r[20];
        c->r[5] = (uint32_t)S8(c->r[16] + 338);
        if (c->r[5] == c->r[19]) { c->r[31] = 0x0886E874u; f_089CCEC0(c); }
        c->r[18] += 1;
        ARG(0) = (int32_t)c->r[18] < 2;
        c->r[5] = c->r[18] & 0xFF;
    } while (ARG(0) != 0);
    ARG(0) = c->r[16]; c->r[5] = 0x22; c->r[6] = 0;
    c->r[31] = 0x0886E894u; f_08822D2C(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) goto out;
    *B(ARG(0) + 14) = *B(c->r[16] + 14);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *W(ARG(0) + 96) = c->r[17];
    *B(ARG(0) + 78) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 662);
    *W(ARG(0) + 88) = c->r[16];
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[17] = (uint32_t)S8(c->r[16] + 338);
    uint32_t up;
    if ((int32_t)c->r[17] < 21 ? !((int32_t)c->r[17] < 20) : c->r[17] == c->r[19]) {
        *B(ARG(0) + 12) = (uint8_t)S8(c->r[16] + 12);
        up = (int32_t)c->r[17] < 21 ? 3 : 6;
    } else {
        *B(ARG(0) + 12) = (uint8_t)c->r[21];
        up = 4;
    }
    *B(ARG(0) + 13) = (uint8_t)(*B(c->r[16] + 13) + up);
    c->r[5] = 5;
    *B(ARG(0) + 255) = 5;
    *B(ARG(0) + 347) = (uint8_t)c->r[20];
    *B(ARG(0) + 122) = (uint8_t)S8(c->r[16] + 122);
    c->r[5] = (uint32_t)S8(c->r[16] + 121);
    *B(ARG(0) + 80) = (uint8_t)c->r[20];
    *B(ARG(0) + 121) = (uint8_t)c->r[5];
    *B(ARG(0) + 81) = (uint8_t)S8(c->r[16] + 81);
    *H(ARG(0) + 86) = *H(c->r[16] + 86);
    *W(ARG(0) + 164) = *W(c->r[16] + 164);
    c->r[5] = (uint32_t)S8(c->r[16] + 593);
    *W(c->r[16] + 608) = ARG(0);
    if (c->r[5] == c->r[22]) *B(ARG(0) + 12) = (uint8_t)c->r[20];
    c->r[5] = (uint32_t)S8(c->r[16] + 338);
    if (c->r[5] == c->r[19]) { c->r[31] = 0x0886E978u; f_089CCEC0(c); }
out:
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (window, +92 its slot): the current slot's (+1 of 0x09524A28) window glows: its three colours step
 * 4 down to 0x80 or up to 0xC0 (+131 the way, the first colour's step from +48), +136 0x80 and +56 1;
 * the others sit dim (0x40, +136 0xA0, +56 9). */
SFA_FUNC(0888B170, slot_window_glow) {
    static const uint8_t at[12] = { 39, 38, 37, 36, 45, 44, 43, 42, 51, 50, 49, 48 };
    c->r[6] = 0x09524A28u;
    c->r[5] = *B(ARG(0) + 92);
    c->r[6] = *B(c->r[6] + 1);
    if (c->r[6] != c->r[5]) {
        c->r[5] = 0x40;
        for (int k = 0; k < 12; k++) *B(ARG(0) + at[k]) = 0x40;
        c->r[6] = 0xA0;
        c->r[5] = 9;
        *B(ARG(0) + 136) = 0xA0;
        *B(ARG(0) + 56) = 9;
        return;
    }
    c->r[7] = *B(ARG(0) + 48);
    c->r[8] = *B(ARG(0) + 131);
    c->r[6] = c->r[7] - 4;
    c->r[5] = 0x80;
    static const uint8_t ord[12] = { 36, 37, 38, 39, 42, 43, 44, 45, 48, 49, 50, 51 };
    if (c->r[8] == 0) {
        c->r[7] = (int32_t)c->r[6] < 128;
        if (c->r[7] != 0) {
            c->r[6] = c->r[8] ^ 1;
            *B(ARG(0) + 131) = (uint8_t)c->r[6];
            for (int k = 0; k < 12; k++) *B(ARG(0) + at[k]) = 0x80;
        } else {
            for (int k = 0; k < 12; k++) {
                if (ord[k] == 48) { *B(ARG(0) + 48) = (uint8_t)c->r[6]; continue; }
                *B(ARG(0) + ord[k]) = (uint8_t)(*B(ARG(0) + ord[k]) - 4);
            }
        }
    } else {
        c->r[6] = (int32_t)c->r[6] < 193;
        int up = c->r[6] != 0;
        c->r[6] = c->r[8] ^ 1;
        if (!up) {
            c->r[7] = 0xC0;
            *B(ARG(0) + 131) = (uint8_t)c->r[6];
            for (int k = 0; k < 12; k++) *B(ARG(0) + at[k]) = 0xC0;
        } else {
            for (int k = 0; k < 12; k++) {
                if (ord[k] == 48) { *B(ARG(0) + 48) = (uint8_t)(c->r[7] + 4); continue; }
                *B(ARG(0) + ord[k]) = (uint8_t)(*B(ARG(0) + ord[k]) + 4);
            }
        }
    }
    c->r[6] = 1;
    *B(ARG(0) + 136) = (uint8_t)c->r[5];
    *B(ARG(0) + 56) = 1;
}

void f_088D2520(Cpu *c); void f_0880AA74(Cpu *c);

/* (banner state, round): +6 1 and +18 0x168; by the round's +69: 2 one 0x92 banner at 0xC0 with the
 * round's +112 fighter's look, then +43 / +68 and 0x0887E84C on 0x092E3EA0; 3.. as 0x088D2520; under 2
 * nothing (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(088D24D0, round_banners) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = 1;
    c->r[6] = 0x168;
    *H(ARG(0) + 6) = 1;
    *H(ARG(0) + 18) = 0x168;
    ARG(0) = (uint32_t)S8(c->r[5] + 69);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = (int32_t)ARG(0) < 3;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 32) = c->r[31];
    if (c->r[5] == 0) { f_088D2520(c); return; }
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) == 0) {
        ARG(0) = 0x92; c->r[5] = 1;
        c->r[31] = 0x088D2548u; f_08822EAC(c);
        c->r[18] = 0x08A3D330u;
        c->r[17] = 0x092E3EA0u;
        ARG(0) = c->r[2];
        c->r[5] = *W(c->r[16] + 112);
        if (ARG(0) != 0) {
            *B(ARG(0) + 12) = (uint8_t)S8(c->r[5] + 12);
            *B(ARG(0) + 13) = *B(c->r[5] + 13);
            c->r[6] = (uint32_t)S8(c->r[5] + 171);
            c->r[7] = 0xC00000;
            *W(ARG(0) + 16) = 0xC00000;
            *B(ARG(0) + 171) = (uint8_t)c->r[6];
            c->r[6] = 0x280000;
            *W(ARG(0) + 20) = 0x280000;
            *W(ARG(0) + 88) = c->r[5];
            c->r[5] = *W(c->r[16] + 112);
        }
        ARG(0) = (uint32_t)S8(c->r[5] + 386);
        *B(c->r[16] + 43) = 0;
        c->r[5] = (uint32_t)S8(ARG(0) + c->r[18] + 1);
        ARG(0) = c->r[17];
        *B(c->r[16] + 68) = (uint8_t)c->r[5];
        c->r[31] = 0x088D25B0u; f_0887E84C(c);
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (screen, round): the mode's caption (0x08A00118 at (0x40, 0x30)) with its two lines (mode 9:
 * 0x08A0012C / 0x08A0013C; 0xF: 0x08A00144; 0x11: 0x08A00160; 0x12: 0x08A00174; others 0x08A00184
 * or, for the round's +79, 0x08A00194; the second 0x08A00154) and its +18 count down: when it runs out
 * +6 on, 30 again, the round's +36 clear and 0x0880AA74 (s0..s2 and ra kept at +32, 0x30 frame). */
SFA_FUNC(088D16EC, mode_caption_countdown) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = (uint32_t)S8(0x08E75910u + 114);
    c->r[6] = 9;
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    ARG(0) = 0x08A00118u;
    uint32_t a1, a2, x1, x2, r1, r2, r0;
    if (c->r[5] == c->r[6]) {
        a1 = 0x08A0012Cu; x1 = 0x50; r1 = 0x088D1754u; a2 = 0x08A0013Cu; x2 = 0x80; r2 = 0x088D1770u; r0 = 0x088D1738u;
    } else {
        c->r[18] = 0x08A00154u;
        a2 = c->r[18];
        if (c->r[5] == 0xF) { a1 = 0x08A00144u; x1 = 0x50; r1 = 0x088D17BCu; x2 = 0x88; r2 = 0x088D17D4u; r0 = 0x088D17A0u; }
        else if (c->r[5] == 0x11) { a1 = 0x08A00160u; x1 = 0x40; r1 = 0x088D181Cu; x2 = 0x88; r2 = 0x088D1834u; r0 = 0x088D1800u; }
        else if (c->r[5] == 0x12) { a1 = 0x08A00174u; x1 = 0x50; r1 = 0x088D1878u; x2 = 0x90; r2 = 0x088D1890u; r0 = 0x088D185Cu; }
        else { a1 = 0; x1 = 0; r1 = 0; x2 = 0x88; r2 = 0x088D1910u; r0 = 0x088D18ACu; }
    }
    c->r[5] = 2; c->r[6] = 0x40; c->r[7] = 0x30; c->r[8] = 3;
    c->r[31] = r0; f_0880A6CC(c);
    if (r1 == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 79);
        int alt = ARG(0) != 0;
        ARG(0) = alt ? 0x08A00194u : 0x08A00184u;
        c->r[5] = 2; c->r[6] = alt ? 0x60 : 0x50; c->r[7] = 0xA0; c->r[8] = 3;
        c->r[31] = alt ? 0x088D18F8u : 0x088D18D4u; f_0880A6CC(c);
    } else {
        ARG(0) = a1; c->r[5] = 2; c->r[6] = x1; c->r[7] = 0xA0; c->r[8] = 3;
        c->r[31] = r1; f_0880A6CC(c);
    }
    ARG(0) = a2; c->r[5] = 2; c->r[6] = x2; c->r[7] = 0xB0; c->r[8] = 3;
    c->r[31] = r2; f_0880A6CC(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 18) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *H(c->r[17] + 6) + 1;
        c->r[5] = 0x1E;
        *H(c->r[17] + 6) = (uint16_t)ARG(0);
        *H(c->r[17] + 18) = 0x1E;
        *B(c->r[16] + 36) = 0;
        c->r[31] = 0x088D1948u; f_0880AA74(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (tail): the stats page from its heading (fp) dim and the first label (+32 of the frame, lit for
 * line 7). */
SFA_FUNC(088B8AF8, stats_page_tail_d) {
    ARG(0) = c->r[30]; c->r[5] = 1; c->r[6] = 0x30; c->r[7] = 0x7A; c->r[8] = 0xA;
    c->r[31] = 0x088B8B10u; f_0880A6CC(c);
    stats_labels_from(c, 0);
}

/* The time m'ss"ff (minutes / seconds / frames * 5 / 3 of the three bytes at t) into the text at
 * 0x08A251A0. */
static void time_text(Cpu *c, gaddr t) {
    c->r[8] = 0x08A251A0u;
    c->r[11] = (uint32_t)S8(t);
    DIV(c, c->r[11], ARG(0));
    c->r[2] = c->lo + 0x30;
    *B(c->r[8]) = (uint8_t)c->r[2];
    c->r[10] = (uint32_t)S8(t);
    DIV(c, c->r[10], ARG(0));
    *B(c->r[8] + 2) = (uint8_t)c->r[7];
    c->r[7] = c->hi + 0x30;
    *B(c->r[8] + 1) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(t + 1);
    DIV(c, c->r[7], ARG(0));
    c->r[7] = c->lo + 0x30;
    *B(c->r[8] + 3) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(t + 1);
    DIV(c, c->r[7], ARG(0));
    *B(c->r[8] + 5) = (uint8_t)c->r[6];
    c->r[6] = c->hi + 0x30;
    *B(c->r[8] + 4) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(t + 2) * 5;
    DIV(c, c->r[6], c->r[5]);
    *B(c->r[8] + 8) = 0;
    c->r[5] = c->lo & 0xFFFF;
    DIV(c, c->r[5], ARG(0));
    c->r[6] = c->lo;
    c->r[5] = c->r[6] + 0x30;
    *B(c->r[8] + 6) = (uint8_t)c->r[5];
    c->r[5] = c->hi + 0x30;
    *B(c->r[8] + 7) = (uint8_t)c->r[5];
}

/* (counter): +4 on; the time text (the clear time 0x09517A20 in mode 0x12, else the round's
 * 0x095179EC), and the side's (by +53 of 0x08E75910) score (+352) as seven characters into 0x08A251AB
 * with the leading zeros spaces (a lone 0 kept). */
SFA_FUNC(0888435C, time_and_score_text) {
    c->r[5] = *B(ARG(0) + 4) + 1;
    c->r[9] = 0x08E75910u;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[10] = (uint32_t)S8(c->r[9] + 114);
    c->r[11] = 0x12;
    ARG(0) = 0xA;
    c->r[7] = 0x27;
    c->r[6] = 0x22;
    c->r[5] = 3;
    if (c->r[10] == c->r[11]) {
        c->r[10] = 0x09510000u;
        time_text(c, 0x09517A20u);
        c->r[11] = 0x09517A20u;
    } else {
        c->r[10] = 0x095179E0u;
        time_text(c, 0x095179ECu);
    }
    c->r[9] = (uint32_t)S8(c->r[9] + 53) & 1;
    c->r[5] = c->r[9] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[9] = *W(c->r[5] + 352);
    c->r[10] = 0x08A251ABu;
    c->r[7] = 1000000;
    c->r[8] = 0;
    c->r[6] = 0;
    c->r[5] = 0x20;
    do {
        DIV(c, c->r[9], c->r[7]);
        c->r[2] = c->lo | c->r[8];
        c->r[11] = c->r[10] + 1;
        if (c->r[2] != 0) {
            DIV(c, c->r[9], c->r[7]);
            c->r[8] = 1;
            c->r[2] = c->lo + 0x30;
            *B(c->r[10]) = (uint8_t)c->r[2];
        } else {
            *B(c->r[10]) = (uint8_t)c->r[5];
        }
        c->r[10] = c->r[11];
        DIV(c, c->r[9], c->r[7]);
        c->r[6] += 1;
        c->r[11] = (int32_t)c->r[6] < 7;
        c->r[9] = c->hi;
        DIV(c, c->r[7], ARG(0));
        c->r[7] = c->lo;
    } while (c->r[11] != 0);
    int any = c->r[8] != 0;
    ARG(0) = 0x30;
    if (!any) *B(c->r[10] - 1) = 0x30;
}

/* (fighter): +7 3 with 0x08863A50, +235 and its +194 look; the move 0x12 + 3 * group + +194 (0..2;
 * the group by +78 and +193 set) by 0x088D3A64, and on an even roll (one in four for look 0) its
 * animation 0x088D2E04 (s0 and ra kept at +16). */
SFA_FUNC(089CA79C, pick_move_by_group) {
    static const uint8_t anim[4][3] = { { 0xA, 8, 9 }, { 0x18, 0xA, 0x1B }, { 8, 0xA, 9 }, { 0x18, 0xA, 0x1B } };
    static const uint32_t base[4] = { 0x089CA82Cu, 0x089CA8ECu, 0x089CA9B4u, 0x089CAA74u };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    *B(c->r[16] + 7) = 3;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089CA7BCu; f_08863A50(c);
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x089CA7D0u; f_0886CA2C(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int g = (c->r[6] != 0 ? 2 : 0) + (ARG(0) != 0 ? 1 : 0);
    int32_t k = (int32_t)c->r[5];
    if (k >= 0 && k <= 2) {
        uint32_t ra = base[g] + 0x2C * (uint32_t)k;
        ARG(0) = c->r[16]; c->r[5] = 0x12 + 3 * (uint32_t)g + (uint32_t)k;
        c->r[31] = ra; f_088D3A64(c);
        c->r[31] = ra + 8; f_08821368(c);
        ARG(0) = c->r[2] & (k == 0 ? 3 : 1);
        int skip = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!skip) { c->r[5] = anim[g][k]; c->r[31] = ra + 0x1C; f_088D2E04(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (record): the record's time (+451 by 0x088212F4) entered into its course's ranking (38 20-byte
 * entries from 0x08A06688 + 760 * +450, or 0x08A06F70 with the +784 record's first byte): its own
 * character's entry (the shadow pairs 4 / 0x12 and 6 / 0x14 count as one) is replaced when beaten,
 * the entries below shifted down while slower, and the new entry ('CAP', the +452 name by 0x088212F4,
 * the character / colour / course, the time) written; +461 the place (+2), and the rival's place one
 * lower (0x27 for the same character) when it was behind on the same course (s0..s6 and ra kept at +16,
 * 0x30 frame). */
SFA_FUNC(08893004, ranking_insert) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 450) << 3;
    c->r[6] = 0 - c->r[5];
    c->r[5] <<= 5;
    c->r[6] += c->r[5];
    c->r[5] <<= 1;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = c->r[6] + c->r[5];
    c->r[5] = 0x08A05AA8u;
    ARG(0) = (uint32_t)S8(c->r[16] + 448);
    *W(c->r[29] + 20) = c->r[17];
    c->r[7] = c->r[5] + 0xBE0;
    c->r[6] = *W(c->r[16] + 784);
    c->r[17] = 0x092E3EA0u;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 36) = c->r[21];
    c->r[18] = 0x25;
    c->r[19] += c->r[7];
    c->r[21] = (uint32_t)S8(c->r[16] + 451);
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 40) = c->r[22];
    *W(c->r[29] + 44) = c->r[31];
    c->r[22] = 0x25;
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S8(c->r[6]);
        if (c->r[6] != 0) c->r[19] = c->r[5] + 0x14C8;
    }
    c->r[20] = 0x2E4;
    c->r[20] = c->r[19] + c->r[20];
    c->r[6] = 4; c->r[7] = 0x12; c->r[8] = 6; c->r[9] = 0x14;
    for (;;) {
        c->r[5] = (uint32_t)S8(c->r[20] + 8);
        if (ARG(0) == c->r[5]) break;
        if (ARG(0) == c->r[6] && c->r[5] == c->r[7]) break;
        if (ARG(0) == c->r[7] && c->r[5] == c->r[6]) break;
        if (ARG(0) == c->r[8] && c->r[5] == c->r[9]) break;
        if (ARG(0) == c->r[9] && c->r[5] == c->r[8]) break;
        c->r[5] = c->r[18] - 1;
        c->r[10] = c->r[18];
        c->r[18] = (uint32_t)(int32_t)(int16_t)c->r[5];
        c->r[20] -= 20;
        if (c->r[10] == 0) { c->r[18] = 0x26; break; }
    }
    ARG(0) = c->r[21];
    c->r[31] = 0x08893110u; f_088212F4(c);
    ARG(0) = (uint32_t)S16(c->r[20] + 12);
    c->r[21] = c->r[2];
    ARG(0) = (int32_t)c->r[21] < (int32_t)ARG(0);
    if (ARG(0) != 0) {
        c->r[18] = 0x26;
        c->r[20] = c->r[19] + 0x2F8;
    }
    ARG(0) = c->r[18] - 1;
    c->r[18] = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) = c->r[18] + 2;
    if (c->r[18] != c->r[22]) {
        ARG(0) = c->r[20] - 20;
        if ((int32_t)c->r[18] >= 0) {
            for (;;) {
                c->r[5] = (uint32_t)S16(ARG(0) + 12);
                c->r[5] = (int32_t)c->r[21] < (int32_t)c->r[5];
                if (c->r[5] != 0) break;
                *W(c->r[20]) = *W(ARG(0));
                *B(c->r[20] + 4) = *B(ARG(0) + 4);
                *B(c->r[20] + 5) = *B(ARG(0) + 5);
                *B(c->r[20] + 6) = *B(ARG(0) + 6);
                *B(c->r[20] + 7) = *B(ARG(0) + 7);
                *B(c->r[20] + 8) = (uint8_t)S8(ARG(0) + 8);
                *B(c->r[20] + 15) = (uint8_t)S8(ARG(0) + 15);
                *B(c->r[20] + 9) = (uint8_t)S8(ARG(0) + 9);
                c->r[5] = (uint32_t)S8(ARG(0) + 10);
                c->r[6] = c->r[18] - 1;
                *B(c->r[20] + 10) = (uint8_t)c->r[5];
                *H(c->r[20] + 12) = (uint16_t)S16(ARG(0) + 12);
                c->r[5] = c->r[18];
                c->r[20] = ARG(0);
                c->r[18] = (uint32_t)(int32_t)(int16_t)c->r[6];
                ARG(0) = c->r[20] - 20;
                if (c->r[5] == 0) break;
            }
        }
        ARG(0) = *W(c->r[16] + 452);
        c->r[31] = 0x088931CCu; f_088212F4(c);
        *W(c->r[20]) = c->r[2];
        *B(c->r[20] + 4) = 0x43;
        c->r[5] = 0x41;
        *B(c->r[20] + 5) = 0x41;
        *B(c->r[20] + 6) = 0x50;
        *B(c->r[20] + 8) = (uint8_t)S8(c->r[16] + 448);
        c->r[5] = (uint32_t)(int32_t)(int8_t)c->r[21];
        *B(c->r[20] + 9) = (uint8_t)S8(c->r[16] + 449);
        *B(c->r[20] + 10) = (uint8_t)S8(c->r[16] + 450);
        *H(c->r[20] + 12) = (uint16_t)c->r[5];
        ARG(0) = c->r[18] + 2;
    }
    *B(c->r[16] + 461) = (uint8_t)ARG(0);
    if (c->r[18] != c->r[22]) {
        *B(c->r[20] + 15) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        if (c->r[5] == 0) c->r[17] = 0x092E4338u;
        c->r[5] = (uint32_t)S8(c->r[17] + 461);
        ARG(0) <<= 16;
        if (c->r[5] != 0) {
            ARG(0) = (uint32_t)((int32_t)ARG(0) >> 16);
            ARG(0) = (int32_t)c->r[5] < (int32_t)ARG(0);
            if (ARG(0) == 0 && S8(c->r[16] + 450) == S8(c->r[17] + 450)) {
                c->r[6] = (uint32_t)S8(c->r[17] + 450);
                ARG(0) = (uint32_t)S8(c->r[16] + 448);
                c->r[6] = (uint32_t)S8(c->r[17] + 448);
                if (ARG(0) != c->r[6]) *B(c->r[17] + 461) = (uint8_t)(c->r[5] + 1);
                else *B(c->r[17] + 461) = 0x27;
            }
        }
    }
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* The four select-cursor panels (looks 5..12, +3): by the look's entry of the jump table at
 * 0x08A00000 - back (cases at case0, 0x4C apart) the cursor half (+cur of 0x08B02E4C) through the
 * case's row table (0x08A3C0FC / 0x08A3C118 / 0x08A3C132 / 0x08A3C14A, by case % 4) picks the 16-byte
 * character entry of ents (0x08A07268, or 0x08A07628 for the third panel), whose byte at +off (off_lo for cases 0..3, off_hi for 4..7) indexes
 * the halves of 0x08A3C4A2 (+2) for +13; +84 the frame byte of the case's table (0x08A3C0D4 /
 * 0x08A3C0DE / 0x08A3C0E8 / 0x08A3C0F2) by the cursor. */
static void cursor_panel_look(Cpu *c, uint32_t cur, uint32_t back, uint32_t ents, uint32_t off_lo, uint32_t off_hi,
                              uint32_t case0, uint32_t jr_pc) {
    static const uint32_t rows[4] = { 0x08A3C0FCu, 0x08A3C118u, 0x08A3C132u, 0x08A3C14Au };
    static const uint32_t frames[4] = { 0x08A3C0D4u, 0x08A3C0DEu, 0x08A3C0E8u, 0x08A3C0F2u };
    c->r[5] = *B(ARG(0) + 3) - 5;
    c->r[6] = c->r[5] < 8u;
    c->r[8] = 0x08B00000u;
    if (c->r[6] == 0) return;
    c->r[8] = 0x08B02E4Cu;
    c->r[9] = c->r[5];
    c->r[7] = (uint32_t)S16(c->r[8] + cur);
    c->r[6] = ents;
    c->r[7] += c->r[7];
    c->r[9] <<= 2;
    c->r[1] = *W(0x08A00000u + c->r[9] - back);
    uint32_t t = c->r[1];
    c->r[5] = 0x08A3C4A2u;
    uint32_t d = t - case0;
    if (d % 0x4C != 0 || d / 0x4C >= 8) { rt_bad_jump(c, t, jr_pc); return; }
    uint32_t k = d / 0x4C;
    c->r[9] = rows[k & 3];
    c->r[7] = (uint32_t)S16(c->r[7] + c->r[9]) << 4;
    c->r[6] = c->r[7] + c->r[6];
    c->r[6] = (uint32_t)S8(c->r[6] + (k < 4 ? off_lo : off_hi));
    c->r[5] = c->r[6] + c->r[6] + c->r[5];
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = 0x08A40000u;
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[8] + cur);
    c->r[6] = frames[k & 3];
    c->r[5] = *B(c->r[5] + c->r[6]) & 0xFF;
    *H(ARG(0) + 84) = (uint16_t)c->r[5];
}

/* The first panel (cursor +4). */
SFA_FUNC(088C9F94, cursor_panel_look_a) { cursor_panel_look(c, 4, 160, 0x08A07268u, 169, 9, 0x088C9FDCu, 0x088C9FD4u); }

/* The second panel (cursor +6). */
SFA_FUNC(088CA240, cursor_panel_look_b) { cursor_panel_look(c, 6, 128, 0x08A07268u, 649, 329, 0x088CA288u, 0x088CA280u); }

/* The third panel (cursor +8). */
SFA_FUNC(088CA4EC, cursor_panel_look_c) { cursor_panel_look(c, 8, 96, 0x08A07628u, 10, 170, 0x088CA534u, 0x088CA52Cu); }

/* The fourth panel (cursor +10). */
SFA_FUNC(088CA798, cursor_panel_look_d) { cursor_panel_look(c, 10, 64, 0x08A07268u, 489, 809, 0x088CA7E0u, 0x088CA7D8u); }

/* (portrait, looks 21..30): cancel (0x100 of either pad at 0x08E75BA0) ends it (+4 2); on the select
 * page (+20 of 0x08B02E4C 2) placed by its half (looks 21..26 at 0x140, 27.. at 0x88) and, for rows
 * 0..3, its frame (+84, 0x08ACCC60 + 0x80) and facing (+11, 0x08ACCC8A) by the character under the
 * cursor (+8) in that row (0x08A3C0FC / 0x08A3C118 / 0x08A3C132 / 0x08A3C14A, the 16-byte entries of
 * 0x08A07628 + 160 * half); drawn by 0x08821424 (ra kept at +16). */
SFA_FUNC(088CB694, select_portrait_by_cursor) {
    static const uint32_t rows[4] = { 0x08A3C0FCu, 0x08A3C118u, 0x08A3C132u, 0x08A3C14Au };
    c->r[29] -= 0x20;
    c->r[5] = 0x08E75BA0u;
    c->r[6] = *W(c->r[5] + 12);
    c->r[5] = *W(c->r[5] + 56);
    c->r[5] = (c->r[6] | c->r[5]) & 0x100;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = 2;
        *B(ARG(0) + 4) = 2;
        c->r[31] = *W(c->r[29] + 16);
        c->r[29] += 0x20;
        return;
    }
    c->r[5] = 0x08B02E4Cu;
    c->r[7] = (uint32_t)S16(c->r[5] + 20);
    c->r[6] = 2;
    if (c->r[7] == c->r[6]) {
        c->r[7] = *B(ARG(0) + 3);
        if ((int32_t)c->r[7] < 27) {
            c->r[7] = (uint32_t)(int32_t)(int16_t)(c->r[7] - 21);
            *H(ARG(0) + 18) = 0x140;
            c->r[6] = 0;
        } else {
            c->r[7] = (uint32_t)(int32_t)(int16_t)(c->r[7] - 27);
            *H(ARG(0) + 18) = 0x88;
            c->r[6] = 1;
        }
        c->r[5] = (uint32_t)S16(c->r[5] + 8);
        int32_t k = (int32_t)c->r[7];
        if (k >= 0 && k <= 3) {
            uint32_t half = c->r[6] * 160;
            c->r[8] = c->r[5] + c->r[5] + rows[k];
            c->r[10] = ((uint32_t)S16(c->r[8]) << 4) + half + 0x08A07628u;
            c->r[10] = (uint32_t)S8(c->r[10] + 8);
            c->r[5] = *B(c->r[10] + 0x08ACCC60u) + 0x80;
            *H(ARG(0) + 84) = (uint16_t)c->r[5];
            c->r[5] = ((uint32_t)S16(c->r[8]) << 4) + half + 0x08A07628u;
            c->r[5] = (uint32_t)S8(c->r[5] + 8);
            c->r[5] = *B(c->r[5] + 0x08ACCC8Au);
            *B(ARG(0) + 11) = (uint8_t)c->r[5];
        }
        c->r[31] = 0x088CB924u; f_08821424(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
