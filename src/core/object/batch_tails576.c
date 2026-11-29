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
void f_0880A6CC(Cpu *c); void f_0880B6CC(Cpu *c); void f_08819144(Cpu *c); void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c); void f_088A0E18(Cpu *c); void f_088A0E6C(Cpu *c); void f_088A0EA8(Cpu *c);
void f_088A1044(Cpu *c); void f_088A11BC(Cpu *c); void f_088A1248(Cpu *c); void f_088A49F0(Cpu *c);
void f_088D5E44(Cpu *c); void f_088D7DB8(Cpu *c); void f_088E358C(Cpu *c); void f_089E9E08(Cpu *c);

/* (list, base, which): 0x088A0E6C's slot for player `which` in the 0x08A2B594 table, bit 7
 * set: that player has chosen. */
static void mark_chosen(Cpu *c, uint32_t which, uint32_t ra, int last) {
    ARG(0) = which; c->r[31] = ra; f_088A0E6C(c);
    uint32_t a = c->r[2] + c->r[19];
    if (!last) {
        c->r[5] = a;
        c->r[6] = (uint32_t)S8(a) | 0x80;
        *B(a) = (uint8_t)c->r[6];
    } else {
        ARG(0) = a;
        c->r[5] = (uint32_t)S8(a) | 0x80;
        *B(a) = (uint8_t)c->r[5];
    }
}
/* (scene, round): the three-player colour select (s3 the 0x08A2B594 choices, four bytes, -1
 * empty, bit 7 taken). Once 0x088E358C agrees: while 0x088D5E44 holds, the +18 timer runs out
 * and marks every player's slot taken; each player's pad (the 0x08E75BA0 blocks) works its
 * slot through 0x088A1044 (or 0x088A0EA8 when 0x088D7DB8 is off or a 0x08E75910 +41 / +53 /
 * +57 bit 4 is set), then 0x088A11BC / 0x088A1248. When no slot is left, the colours are
 * fixed: +196 0, the scene steps to 2, the side blocks 0x092E47D0 / 0x092E4C68 take +337 2 /
 * 3, 0x088A49F0 (1), the 0x09358410 +80..+87 cleared, and the three side blocks get their
 * places by 0x088A0E18 (0x092E1228 +56 1: 0x092E3EA0 first, else 0x092E4338). Then the free
 * slot's pair (+56 + 1) and the matching pattern of the seven at 0x08A2B598 (+154, its taken
 * bits into +196), the three help texts (0x0880A6CC), 0x08837690, 0x08887AFC; always
 * 0x0880B6CC and 0x08819144. A 0x50 frame keeping s0..s7 and fp; 0x088A5434 enters it at the
 * second order of places. */
static void colour_select_run(Cpu *c, int entry) {
    static const int keep[] = { 17, 16, 18, 19, 20, 21, 22, 23, 30, 31 };
    static const int at[] = { 36, 32, 40, 44, 48, 52, 56, 60, 64, 68 };
    const uint32_t choice = 0x08A2B594u;
    if (entry) goto e_088A5434;
    c->r[29] -= 0x50;
    for (int k = 0; k < 10; k++) *W(c->r[29] + at[k]) = c->r[keep[k]];
    c->r[17] = c->r[5];
    c->r[16] = ARG(0);
    c->r[31] = 0x088A51E0u; f_088E358C(c);
    if (c->r[2] == 0) goto tail;
    c->r[31] = 0x088A51F0u; f_088D5E44(c);
    c->r[18] = 0x08A30000u;
    c->r[20] = 0x08E75BA0u;
    c->r[22] = 3;
    c->r[23] = 1;
    c->r[19] = choice;
    c->r[30] = 0xFFFFFFFFu;
    if (c->r[2] != 0) {
        int32_t t = S16(c->r[16] + 18) - 1;
        c->r[5] = (uint32_t)t << 16;
        *H(c->r[16] + 18) = (uint16_t)t;
        ARG(0) = (uint32_t)(int32_t)(int16_t)t;
        if ((int16_t)t == 0) {
            mark_chosen(c, 0, 0x088A5234u, 0);
            mark_chosen(c, 1, 0x088A524Cu, 0);
            mark_chosen(c, 2, 0x088A5264u, 1);
        }
    }
    c->r[31] = 0x088A527Cu; f_088D7DB8(c);
    {
        uint32_t pads = c->r[20];
        c->r[21] = *W(pads + 12) & 0xFFFF;
        int alt = c->r[2] == 0;
        if (!alt) {
            const uint32_t G = 0x08E75910u;
            ARG(0) = G;
            c->r[5] = (uint32_t)(S8(G + 57) | S8(G + 41));
            c->r[6] = (uint32_t)S8(G + 41);
            ARG(0) = (c->r[5] | (uint32_t)S8(G + 53)) & 4;
            alt = ARG(0) != 0;
        }
        void (*work)(Cpu *) = alt ? f_088A0EA8 : f_088A1044;
        static const uint32_t ra[2][6] = {
            { 0x088A52B8u, 0x088A52C4u, 0x088A52D4u, 0x088A52E0u, 0x088A52F0u, 0x088A52FCu },
            { 0x088A531Cu, 0x088A5328u, 0x088A5338u, 0x088A5344u, 0x088A5354u, 0x088A5360u },
        };
        for (uint32_t j = 0; j < 3; j++) {
            ARG(0) = j; c->r[31] = ra[alt][2 * j]; f_088A0E6C(c);
            ARG(0) = j == 0 ? c->r[21] : j == 1 ? c->r[21] : c->r[20];
            c->r[5] = c->r[2];
            c->r[31] = ra[alt][2 * j + 1]; work(c);
            if (j == 0) { c->r[5] = *W(pads + 56); c->r[21] = c->r[5] & 0xFFFF; }
            if (j == 1) { c->r[5] = *W(pads + 100); c->r[20] = c->r[5] & 0xFFFF; }
        }
        if (!alt) {
            c->r[31] = 0x088A5304u; f_088A11BC(c);
            c->r[31] = 0x088A530Cu; f_088A1248(c);
        }
        c->r[18] = (uint32_t)S8(choice);
    }
    ARG(0) = 0;
    if ((int32_t)c->r[18] >= 0) goto search;
    for (uint32_t k = 1; k < 4; k++) {
        ARG(0) = (uint32_t)S8(choice + k);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = 0; goto search; }
    }
    /* every slot taken: the colours are fixed */
    ARG(0) = 2;
    *B(c->r[16] + 196) = 0;
    *H(c->r[16] + 6) = 2;
    *H(c->r[16] + 10) = 0;
    ARG(0) = 1;
    c->r[20] = 0x092E4C68u;
    c->r[18] = 0x092E47D0u;
    *B(0x092E4C68u) = 1;
    *B(0x092E47D0u) = 1;
    c->r[5] = 2;
    *B(c->r[18] + 337) = 2;
    *B(c->r[20] + 337) = (uint8_t)c->r[22];
    ARG(0) = 1; c->r[31] = 0x088A53D0u; f_088A49F0(c);
    {
        const uint32_t tb = 0x09358410u;
        ARG(0) = tb;
        *B(tb + 80) = 0; *B(tb + 81) = 0; *B(tb + 82) = 0; *B(tb + 83) = 0;
        *H(tb + 84) = 0;
        c->r[5] = 0x092E1228u;
        *H(tb + 86) = 0;
        ARG(0) = (uint32_t)S16(0x092E1228u + 56);
        int first = ARG(0) == c->r[23];
        ARG(0) = 0x092E0000u;
        if (first) {
            ARG(0) = 0x092E3EA0u; c->r[5] = 0; c->r[31] = 0x088A5414u; f_088A0E18(c);
            ARG(0) = c->r[18]; c->r[5] = 1; c->r[31] = 0x088A5420u; f_088A0E18(c);
            ARG(0) = c->r[20]; c->r[5] = 2; c->r[31] = 0x088A542Cu; f_088A0E18(c);
            ARG(0) = 0;
            goto search;
        }
    }
e_088A5434:;
    ARG(0) = 0x092E4338u; c->r[5] = 1; c->r[31] = 0x088A5444u; f_088A0E18(c);
    ARG(0) = c->r[18]; c->r[5] = 0; c->r[31] = 0x088A5450u; f_088A0E18(c);
    ARG(0) = c->r[20]; c->r[5] = 2; c->r[31] = 0x088A545Cu; f_088A0E18(c);
    ARG(0) = 0;
search:
    /* the free slot's pair */
    for (ARG(0) = 0; (int32_t)ARG(0) < 4; ) {
        c->r[6] = (uint32_t)S8(ARG(0) + c->r[19]);
        if (c->r[6] == c->r[30]) c->r[5] = (uint32_t)((int32_t)ARG(0) >> 1) & 0xFFFF;
        ARG(0) = (ARG(0) + 1) & 0xFFFF;
        c->r[6] = (int32_t)ARG(0) < 4;
        c->r[6] = ARG(0) + c->r[19];
    }
    /* the pattern of the seven at 0x08A2B598 that the taken slots match (bit 7 the taken) */
    c->r[8] = 0x08A2B598u;
    ARG(0) = 0;
    c->r[9] = 0;
    do {
        c->r[6] = 0;
        c->r[7] = 0;
        c->r[9] += c->r[8];
        c->r[10] = c->r[19];
        for (c->r[11] = 0; (int32_t)c->r[11] < 3; ) {
            c->r[2] = c->r[10];
            c->r[10] = (uint32_t)S8(c->r[2]);
            c->r[2]++;
            if (c->r[10] == c->r[30]) { c->r[10] = (uint32_t)S8(c->r[2]); c->r[2]++; }
            c->r[3] = c->r[23] << (c->r[11] & 31);
            if (c->r[10] & 0x80) c->r[7] = (uint32_t)(int32_t)(int8_t)(c->r[7] | c->r[3]);
            c->r[3] = (uint32_t)S8(c->r[9]);
            c->r[10] &= 0x7F;
            if (c->r[3] == c->r[10]) c->r[6] = (uint32_t)(int32_t)(int8_t)(c->r[6] + 1);
            c->r[11] = (c->r[11] + 1) & 0xFFFF;
            c->r[10] = c->r[2];
            c->r[2] = (int32_t)c->r[11] < 3;
            c->r[9]++;
        }
        if (c->r[6] != c->r[22]) ARG(0) = (ARG(0) + 1) & 0xFFFF;
        c->r[9] = (int32_t)ARG(0) < 7;
        if (c->r[9] == 0) ARG(0) = 0;
        c->r[9] = ARG(0) << 2;
    } while (c->r[6] != c->r[22]);
    c->r[5] += 1;
    *H(c->r[17] + 56) = (uint16_t)c->r[5];
    *B(c->r[17] + 154) = (uint8_t)ARG(0);
    *B(c->r[16] + 196) = (uint8_t)(S8(c->r[16] + 196) & 0x80);
    c->r[5] = 3;
    *B(c->r[16] + 196) = (uint8_t)((uint32_t)S8(c->r[16] + 196) | c->r[7]);
    ARG(0) = 0x089FF4E4u; c->r[5] = 3; c->r[6] = 0x60; c->r[7] = 6; c->r[8] = 3;
    c->r[31] = 0x088A5578u; f_0880A6CC(c);
    ARG(0) = 0x089FF4F8u; c->r[5] = 3; c->r[6] = 0x10; c->r[7] = 0x1C; c->r[8] = 6;
    c->r[31] = 0x088A5594u; f_0880A6CC(c);
    ARG(0) = 0x089FF500u; c->r[5] = 3; c->r[6] = 0x120; c->r[7] = 0x1C; c->r[8] = 1;
    c->r[31] = 0x088A55B0u; f_0880A6CC(c);
    c->r[31] = 0x088A55B8u; f_08837690(c);
    c->r[31] = 0x088A55C0u; f_08887AFC(c);
tail:
    c->r[31] = 0x088A55C8u; f_0880B6CC(c);
    c->r[31] = 0x088A55D0u; f_08819144(c);
    for (int k = 0; k < 10; k++) c->r[keep[k]] = *W(c->r[29] + at[k]);
    c->r[29] += 0x50;
}
SFA_FUNC(088A51A8, colour_select_three) { colour_select_run(c, 0); }
SFA_FUNC(088A5434, colour_select_places_b) { colour_select_run(c, 1); }

/* (kind, m): a matrix upload (0x089E9E08) on the list context 0x08E69348. */
SFA_FUNC(089E7FA4, list_matrix_call) {
    c->r[2] = 0x08E70000u;
    c->r[7] = ARG(0);
    ARG(0) = *W(0x08E69348u);
    c->r[29] -= 0x10;
    c->r[6] = c->r[5];
    *W(c->r[29]) = c->r[31];
    c->r[5] = c->r[7];
    c->r[31] = 0x089E7FC4u; f_089E9E08(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}
