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
void f_08824164(Cpu *c); void f_08824200(Cpu *c); void f_08838D74(Cpu *c); void f_08838E98(Cpu *c);
void f_088483BC(Cpu *c); void f_088483EC(Cpu *c); void f_08848654(Cpu *c); void f_088486CC(Cpu *c);
void f_0884A158(Cpu *c); void f_0887C4CC(Cpu *c);

/* 08839E40: a fighter's start (0x08838D74 with the row's +15..+17 bytes). */
static void row_fighter_start(Cpu *c, uint32_t who, uint32_t a1, uint32_t ra) {
    c->r[5] = a1;
    c->r[6] = (uint32_t)S8(c->r[20] + 16);
    c->r[7] = (uint32_t)S8(c->r[20] + 17);
    ARG(0) = who; c->r[31] = ra; f_08838D74(c);
}

/* 08839E40: the 0x08824200 pairing (a, b, c, 0). */
static void row_pair(Cpu *c, uint32_t a, uint32_t b, uint32_t d, uint32_t ra) {
    ARG(0) = a;
    c->r[5] = b;
    c->r[6] = d;
    c->r[7] = 0; c->r[31] = ra; f_08824200(c);
}

/* 08839E40: one of the three 2-on-1 partner slots (row +15/+18/+21 and the two bytes after),
 * 0x08838E98 (x, the side's 0x09517A28/50 record, slot) unless the slot's byte is negative. */
static void row_partner(Cpu *c, uint32_t off, uint32_t slot, uint32_t ra) {
    ARG(0) = (uint32_t)S8(c->r[20] + off);
    int none = (int32_t)ARG(0) < 0;
    if (slot != 0 || !none) c->r[7] = ARG(0);
    if (none) return;
    c->r[8] = (uint32_t)S8(c->r[20] + off + 1);
    c->r[9] = (uint32_t)S8(c->r[20] + off + 2);
    c->r[18] += 1;
    ARG(0) = c->r[17];
    c->r[5] = c->r[19];
    c->r[6] = slot; c->r[31] = ra; f_08838E98(c);
}

/* (round a, data d, record r, x, y): the round's set-up from the record's +860 mode table: d's
 * +48 x's side, +908 the table's +7, +907 the first stage not yet cleared (+898 bits, of +908 +
 * 1), the 24-byte row, +896 the stage (by +856's 0x08A11DF4 table on mode +114 3), d's +901..
 * +919 from the row, a's +8/+20/+72/+100/+56, a's +76 the row's rounds - 1, the third/fourth
 * fighters' sides 2/3; then by the row's kind (+904): 2 a 2-on-1 against x (partners through
 * 0x08838E98, the record's +0..+9), 1 and 3 both extra fighters (0x08838D74, 0x08824200), 5 and
 * 4 one extra with the player's pair (by +53), else y alone (0x08838D74, 0x08824164, +430 1
 * on stance 0xA). */
SFA_FUNC(08839E40, round_row_setup) {
    c->r[29] -= 0x40;
    c->r[10] = c->r[6];
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = c->r[7];
    c->r[6] = *W(c->r[10] + 860);
    c->r[7] = (uint32_t)S8(c->r[17] + 337);
    *B(c->r[5] + 48) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(c->r[6] + 7);
    *B(c->r[10] + 908) = (uint8_t)c->r[7];
    c->r[9] = (uint32_t)S8(c->r[10] + 908);
    *W(c->r[29] + 40) = c->r[18];
    c->r[18] = c->r[8];
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 52) = c->r[21];
    *W(c->r[29] + 56) = c->r[22];
    c->r[16] = ARG(0);
    c->r[8] = 0;
    c->r[9] += 1;
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[20];
    ARG(0) = c->r[5];
    c->r[11] = (int32_t)c->r[8] < (int32_t)c->r[9];
    c->r[19] = 1;
    c->r[20] = *W(c->r[6]);
    c->r[7] = 3;
    c->r[21] = 0x092E47D0u;
    c->r[22] = 0x092E4C68u;
    *W(c->r[29] + 60) = c->r[31];
    c->r[5] = c->r[10];
    if (c->r[11] != 0) {
        c->r[10] = (uint32_t)S8(c->r[5] + 898);
        c->r[11] = c->r[19] << (c->r[8] & 31);
        for (;;) {
            c->r[11] = c->r[10] & c->r[11];
            if (c->r[11] == 0) break;
            c->r[8] += 1;
            c->r[11] = (int32_t)c->r[8] < (int32_t)c->r[9];
            int more = c->r[11] != 0;
            c->r[11] = c->r[19] << (c->r[8] & 31);
            if (!more) break;
        }
    }
    c->r[9] = c->r[8] << 3;
    c->r[10] = c->r[9] + c->r[9];
    *B(c->r[5] + 907) = (uint8_t)c->r[8];
    c->r[9] += c->r[10];
    c->r[8] = (uint32_t)S8(c->r[16] + 114);
    c->r[20] += c->r[9];
    {
        int other = c->r[8] != c->r[7];
        c->r[6] = (uint32_t)S8(c->r[6] + 4);
        if (!other) {
            c->r[8] = (uint32_t)S8(c->r[5] + 856);
            c->r[9] = 0x08A11DF4u;
            c->r[8] = *W((c->r[8] << 2) + c->r[9]);
            c->r[6] = (uint32_t)S8(c->r[8] + c->r[6]);
        }
        c->r[6] = (uint32_t)(int32_t)(int8_t)c->r[6];
        *H(c->r[5] + 896) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)S8(c->r[20] + 3);
    }
    {
        static const struct { uint8_t from; uint16_t to; uint8_t sign; } copy[13] = {
            { 3, 906, 1 }, { 0, 904, 1 }, { 2, 905, 1 }, { 4, 909, 1 }, { 1, 913, 1 }, { 14, 902, 1 },
            { 13, 901, 1 }, { 5, 912, 0 }, { 6, 914, 1 }, { 7, 915, 1 }, { 8, 916, 1 }, { 9, 917, 1 },
            { 10, 918, 1 },
        };
        for (int i = 0; i < 13; i++) {
            if (i) c->r[6] = copy[i].sign ? (uint32_t)S8(c->r[20] + copy[i].from) : *B(c->r[20] + copy[i].from);
            if (i == 11) c->r[8] = (uint32_t)S8(c->r[5] + 907);
            *B(c->r[5] + copy[i].to) = (uint8_t)c->r[6];
        }
    }
    c->r[6] = (uint32_t)S8(c->r[20] + 11);
    c->r[8] = (uint32_t)((int32_t)(c->r[8] << 24) >> 24);
    *B(c->r[5] + 919) = (uint8_t)c->r[6];
    *H(ARG(0) + 20) = (uint16_t)c->r[8];
    c->r[6] = (uint32_t)S8(c->r[5] + 905);
    *B(ARG(0) + 8) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 908);
    *H(ARG(0) + 72) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 896);
    c->r[8] = 2;
    *H(ARG(0) + 100) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 905) - 1;
    *B(c->r[16] + 76) = (uint8_t)c->r[6];
    *H(ARG(0) + 56) = 0;
    *B(c->r[21] + 337) = 2;
    *B(c->r[22] + 337) = (uint8_t)c->r[7];
    c->r[6] = (uint32_t)S8(c->r[5] + 904);
    if (c->r[6] == c->r[8]) {
        c->r[5] = (uint32_t)S8(c->r[18] + 337);
        c->r[5] = c->r[19] << (c->r[5] & 31);
        *B(ARG(0) + 156) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 53) & 0x1;
        c->r[19] = c->r[5] != 0 ? 0x09517A50u : 0x09517A28u;
        c->r[18] = 0;
        row_partner(c, 15, 0, 0x0883A064u);
        row_partner(c, 18, 1, 0x0883A08Cu);
        row_partner(c, 21, 2, 0x0883A0B4u);
        ARG(0) = c->r[18] - 1;
        *B(c->r[19]) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 53) & 0x1;
        c->r[16] = (uint32_t)S8(c->r[17] + 338);
        ARG(0) = ARG(0) != 0 ? 0x09517A28u : 0x09517A50u;
        *B(ARG(0) + 3) = (uint8_t)c->r[16];
        c->r[5] = (uint32_t)S8(c->r[17] + 386);
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S8(c->r[17] + 376);
        *B(ARG(0)) = 0;
        *B(ARG(0) + 9) = (uint8_t)c->r[5];
        goto out;
    }
    {
        int other = c->r[6] != c->r[19];
        c->r[8] = 5;
        if (!other) {
            c->r[6] = c->r[19] << ((uint32_t)S8(c->r[21] + 337) & 31);
            c->r[7] = c->r[19] << ((uint32_t)S8(c->r[22] + 337) & 31);
            c->r[6] |= c->r[7];
            *B(ARG(0) + 156) = (uint8_t)c->r[6];
            c->r[6] = (uint32_t)S8(c->r[20] + 12);
            *B(c->r[5] + 910) = (uint8_t)c->r[6];
            row_fighter_start(c, c->r[21], (uint32_t)S8(c->r[20] + 15), 0x0883A138u);
            row_fighter_start(c, c->r[22], (uint32_t)S8(c->r[20] + 18), 0x0883A14Cu);
            row_pair(c, c->r[17], c->r[21], c->r[22], 0x0883A160u);
            goto out;
        }
    }
    if (c->r[6] == c->r[8]) {
        c->r[6] = c->r[19] << ((uint32_t)S8(c->r[21] + 337) & 31);
        *B(ARG(0) + 156) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S8(c->r[20] + 12);
        *B(c->r[5] + 910) = (uint8_t)c->r[6];
        row_fighter_start(c, c->r[21], (uint32_t)S8(c->r[20] + 15), 0x0883A198u);
        c->r[5] = (uint32_t)S8(c->r[16] + 53) & 0x1;
        ARG(0) = (uint32_t)S8(c->r[20] + 18);
        c->r[17] = 0x092E4338u;
        c->r[16] = 0x092E3EA0u;
        if (c->r[5] != 0) {
            c->r[5] = ARG(0);
            c->r[6] = (uint32_t)S8(c->r[16] + 386);
            c->r[7] = (uint32_t)S8(c->r[16] + 376);
            ARG(0) = c->r[17]; c->r[31] = 0x0883A1CCu; f_08838D74(c);
            row_pair(c, c->r[16], c->r[17], c->r[21], 0x0883A1E0u);
        } else {
            c->r[5] = ARG(0);
            c->r[6] = (uint32_t)S8(c->r[17] + 386);
            c->r[7] = (uint32_t)S8(c->r[17] + 376);
            ARG(0) = c->r[16]; c->r[31] = 0x0883A1FCu; f_08838D74(c);
            row_pair(c, c->r[17], c->r[16], c->r[21], 0x0883A210u);
        }
        goto out;
    }
    {
        int other = c->r[6] != c->r[7];
        c->r[5] = 4;
        if (!other) {
            c->r[5] = c->r[19] << ((uint32_t)S8(c->r[21] + 337) & 31);
            c->r[6] = c->r[19] << ((uint32_t)S8(c->r[22] + 337) & 31);
            c->r[5] |= c->r[6];
            *B(ARG(0) + 156) = (uint8_t)c->r[5];
            row_fighter_start(c, c->r[21], (uint32_t)S8(c->r[20] + 15), 0x0883A24Cu);
            row_fighter_start(c, c->r[22], (uint32_t)S8(c->r[20] + 18), 0x0883A260u);
            row_pair(c, c->r[17], c->r[21], c->r[22], 0x0883A274u);
            goto out;
        }
    }
    if (c->r[6] == c->r[5]) {
        c->r[5] = c->r[19] << ((uint32_t)S8(c->r[21] + 337) & 31);
        *B(ARG(0) + 156) = (uint8_t)c->r[5];
        row_fighter_start(c, c->r[21], (uint32_t)S8(c->r[20] + 15), 0x0883A2A4u);
        c->r[5] = (uint32_t)S8(c->r[16] + 53) & 0x1;
        ARG(0) = (uint32_t)S8(c->r[20] + 18);
        c->r[16] = 0x092E4338u;
        c->r[17] = 0x092E3EA0u;
        if (c->r[5] != 0) {
            c->r[5] = ARG(0);
            c->r[6] = (uint32_t)S8(c->r[17] + 386);
            c->r[7] = (uint32_t)S8(c->r[17] + 376);
            ARG(0) = c->r[16]; c->r[31] = 0x0883A2D8u; f_08838D74(c);
            row_pair(c, c->r[17], c->r[16], c->r[21], 0x0883A2ECu);
        } else {
            c->r[5] = ARG(0);
            c->r[6] = (uint32_t)S8(c->r[16] + 386);
            c->r[7] = (uint32_t)S8(c->r[16] + 376);
            ARG(0) = c->r[17]; c->r[31] = 0x0883A308u; f_08838D74(c);
            row_pair(c, c->r[16], c->r[17], c->r[21], 0x0883A31Cu);
        }
        goto out;
    }
    c->r[5] = c->r[19] << ((uint32_t)S8(c->r[18] + 337) & 31);
    *B(ARG(0) + 156) = (uint8_t)c->r[5];
    row_fighter_start(c, c->r[18], (uint32_t)S8(c->r[20] + 15), 0x0883A340u);
    ARG(0) = c->r[17];
    c->r[5] = c->r[18]; c->r[31] = 0x0883A34Cu; f_08824164(c);
    ARG(0) = (uint32_t)S8(c->r[18] + 338);
    c->r[5] = 0xA;
    if (ARG(0) == c->r[5]) *B(c->r[18] + 430) = (uint8_t)c->r[19];
out:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[20] = *W(c->r[29] + 48);
    c->r[21] = *W(c->r[29] + 52);
    c->r[22] = *W(c->r[29] + 56);
    c->r[31] = *W(c->r[29] + 60);
    c->r[29] += 0x40;
}

/* 08848C04: the cursor cue 0x0887C4CC (6, sound, 0xC0). */
static void ts_cue(Cpu *c, uint32_t sound, uint32_t ra) {
    ARG(0) = 6;
    c->r[5] = sound;
    c->r[6] = 0xC0; c->r[31] = ra; f_0887C4CC(c);
}

/* 08848C04: a value byte stepped by s1 within 0..top (wrapping at 0xFF to top, at limit to 0),
 * then the cue. */
static void ts_wrap_step(Cpu *c, uint32_t off, uint32_t top, uint32_t limit_reg, int ff_reg, uint32_t ra) {
    ARG(0) = *B(c->r[16] + off) + c->r[17];
    c->r[ff_reg] = 0xFF;
    *B(c->r[16] + off) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + off);
    int wrap = ARG(0) == c->r[ff_reg];
    ARG(0) = top;
    if (wrap) *B(c->r[16] + off) = (uint8_t)top;
    ARG(0) = *B(c->r[16] + off);
    if (ARG(0) == c->r[limit_reg]) *B(c->r[16] + off) = 0;
    ts_cue(c, 0x38, ra);
}

/* 08848C04: a per-character value (0x088483BC / 0x088483EC for the side s3) stepped by s1 over
 * its three choices. */
static void ts_char_step(Cpu *c, uint32_t off, uint32_t ra) {
    ARG(0) = *B(c->r[16] + off);
    c->r[5] = c->r[19]; c->r[31] = ra; f_088483BC(c);
    ARG(0) = (((c->r[2] + c->r[17]) & 0xFF) + 3) & 0xFF;
    DIV(c, ARG(0), c->r[22]);
    c->r[5] = c->r[19];
    ARG(0) = c->hi & 0xFF; c->r[31] = ra + 0x24; f_088483EC(c);
    *B(c->r[16] + off) = (uint8_t)c->r[2];
    ts_cue(c, 0x38, ra + 0x38);
}

/* 08848C04: one value text 0x088486CC (text, the row +22, value). */
static void ts_text(Cpu *c, uint32_t text, uint32_t value, uint32_t ra) {
    c->r[5] = *B(c->r[16] + 22);
    c->r[6] = value;
    ARG(0) = text; c->r[31] = ra; f_088486CC(c);
}

/* 08848C04: one per-character value text (0x088483BC then 0x088486CC). */
static void ts_char_text(Cpu *c, uint32_t text, uint32_t off, uint32_t ra) {
    ARG(0) = *B(c->r[16] + off);
    c->r[17] = text;
    c->r[18] = *B(c->r[16] + 22);
    c->r[5] = c->r[19]; c->r[31] = ra; f_088483BC(c);
    ARG(0) = c->r[17];
    c->r[5] = c->r[18];
    c->r[6] = c->r[2]; c->r[31] = ra + 0x10; f_088486CC(c);
}

/* (a, pad): the training menu's main page (twelve rows at +22). Up/down move the row with wrap;
 * cancel leaves (+1..+3 cleared, +23 1, 0x2F); a confirm on row 11 leaves (0x39), on row 10
 * resets (+5 1, +7 0, 0x0884A158 1, the values cleared, +48 1); left/right change the row's
 * value: 0 the mode +5 (1..6, which bends +7), 1 +7 (0..5, skipping the value +5 rules out),
 * 2 +13 (to the 0x08A137C8 limit of the side's +386), 3/7 +9/+10 (0..2), 4 +48 (0..2), 5/8/9 the
 * per-character +14/+15/+16, 6 +8 (0..5); then the 0x08848654 title and the eleven value texts
 * at 0x08A13630. */
static void training_main_run(Cpu *c, int entry) {
    int ci = 0;
    switch (entry) {
    case 0: break;
    case 1: goto e_8CE4;
    case 2: ARG(0) = c->r[17] & 0x3; goto e_8DF0;
    case 3: goto e_8E88;
    case 4: c->r[6] = 1; goto e_8EF4;
    case 5: goto e_8F50;
    case 6: c->r[22] = 3; goto e_900C;
    case 7: c->r[5] = 7; goto e_905C;
    case 8: c->r[5] = 2; goto e_90AC;
    case 9: c->r[5] = 4; goto e_9110;
    default: c->r[5] = entry == 10 ? 5 : entry == 11 ? 8 : 9; ci = entry - 10; goto e_chars;
    }
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5] & 0xFFFF;
    c->r[5] = (uint32_t)S8(0x08E75910u + 53);
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = 0x08A13630u;
    *W(c->r[29] + 36) = c->r[21];
    c->r[5] &= 0x1;
    c->r[21] = c->r[20] + 0x10;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 40) = c->r[22];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] != 0 ? 0x092E4338u : 0x092E3EA0u;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    c->r[19] = (uint32_t)S8(ARG(0) + 337);
    c->r[18] = (c->r[5] + 1) & 0xFF;
    ARG(0) = c->r[18] << 3;
    c->r[19] &= 0xFF;
    c->r[21] = ARG(0) + c->r[21];
    ARG(0) = c->r[17] & 0x8;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 22);
        c->r[5] = 0xFF;
        ARG(0) -= 1;
        *B(c->r[16] + 22) = (uint8_t)ARG(0);
        ARG(0) &= 0xFF;
        int wrap = ARG(0) == c->r[5];
        ARG(0) = 6;
        if (wrap) { *B(c->r[16] + 22) = 0xB; ARG(0) = 6; }
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x08848CDCu; f_0887C4CC(c);
        ARG(0) = c->r[17] & 0x100;
    } else {
    e_8CE4:
        ARG(0) = c->r[17] & 0x4;
        int down = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x100;
        if (down) {
            ARG(0) = *B(c->r[16] + 22);
            c->r[5] = 0xC;
            ARG(0) += 1;
            *B(c->r[16] + 22) = (uint8_t)ARG(0);
            ARG(0) &= 0xFF;
            if (ARG(0) == c->r[5]) *B(c->r[16] + 22) = 0;
            ts_cue(c, 0x38, 0x08848D1Cu);
            ARG(0) = c->r[17] & 0x100;
        }
    }
    {
        int cancel = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x80;
        if (cancel) {
            *B(c->r[16] + 1) = 0;
            *B(c->r[16] + 2) = 0;
            *B(c->r[16] + 3) = 0;
            ts_cue(c, 0x2F, 0x08848D44u);
            ARG(0) = 1;
            *B(c->r[16] + 23) = 1;
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
    {
        int confirm = ARG(0) != 0;
        ARG(0) = c->r[17] & 0x8000;
        if (!confirm) {
            int other = ARG(0) != 0;
            ARG(0) = c->r[17] & 0x3;
            confirm = other;
        }
        if (confirm) {
            ARG(0) = *B(c->r[16] + 22);
            c->r[5] = 0xB;
            int eleven = ARG(0) == c->r[5];
            c->r[5] = 0xA;
            if (eleven) {
                *B(c->r[16] + 1) = 0;
                *B(c->r[16] + 2) = 0;
                ARG(0) = 1;
                *B(c->r[16] + 3) = 0;
                *B(c->r[16] + 23) = 1;
                ts_cue(c, 0x39, 0x08848D94u);
                ARG(0) = *B(c->r[16] + 22);
                c->r[5] = 0xA;
            }
            int ten = ARG(0) == c->r[5];
            ARG(0) = 0x08A10000u;
            if (!ten) goto texts;
            ARG(0) = 1;
            *B(c->r[16] + 5) = 1;
            *B(c->r[16] + 7) = 0;
            c->r[17] = 1;
            ARG(0) = 1; c->r[31] = 0x08848DBCu; f_0884A158(c);
            *B(c->r[16] + 8) = 0;
            *B(c->r[16] + 9) = 0;
            *B(c->r[16] + 48) = (uint8_t)c->r[17];
            *B(c->r[16] + 16) = 0;
            *B(c->r[16] + 15) = 0;
            *B(c->r[16] + 14) = 0;
            *B(c->r[16] + 10) = 0;
            ts_cue(c, 0x39, 0x08848DE8u);
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
e_8DF0:
    {
        int none = ARG(0) == 0;
        ARG(0) = 0x08A10000u;
        if (none) goto texts;
    }
    ARG(0) = c->r[17];
    c->r[6] = ARG(0) & 0x2;
    c->r[17] = 1;
    ARG(0) = *B(c->r[16] + 22);
    c->r[5] = 6;
    if (c->r[6] != 0) c->r[17] = 0xFFFFFFFFu;
    c->r[6] = 1;
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] += c->r[17];
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[5] = *B(c->r[16] + 5);
        {
            int set = c->r[5] != 0;
            c->r[17] = 3;
            if (!set) {
                c->r[5] = 6;
                *B(c->r[16] + 5) = 6;
                c->r[5] = *B(c->r[16] + 5);
            }
        }
        c->r[6] = 7;
        {
            int seven = c->r[5] == c->r[6];
            c->r[5] = 2;
            if (seven) { *B(c->r[16] + 5) = 1; c->r[5] = 2; }
        }
        if (ARG(0) == c->r[5]) {
            c->r[5] = *B(c->r[16] + 5);
            c->r[6] = (int32_t)c->r[5] < 2;
            if (c->r[6] == 0) {
            e_8E88:
                ARG(0) = (int32_t)c->r[5] < 3;
                int lt3 = ARG(0) != 0;
                ARG(0) = 3;
                if (lt3) {
                    *B(c->r[16] + 7) = 3;
                    ARG(0) = *B(c->r[16] + 7);
                } else {
                    *B(c->r[16] + 7) = 0;
                    ARG(0) = *B(c->r[16] + 7);
                }
            } else if ((int32_t)c->r[5] <= 0) {
                *B(c->r[16] + 7) = 0;
                ARG(0) = *B(c->r[16] + 7);
            }
        }
        {
            int three = ARG(0) == c->r[17];
            ARG(0) = 6;
            if (three) {
                ARG(0) = *B(c->r[16] + 5);
                c->r[5] = (int32_t)ARG(0) < 2;
                if (c->r[5] == 0) {
                    ARG(0) = (int32_t)ARG(0) < 3;
                    int lt3 = ARG(0) != 0;
                    ARG(0) = 6;
                    if (!lt3) { *B(c->r[16] + 7) = 0; ARG(0) = 6; }
                } else {
                    int le0 = (int32_t)ARG(0) <= 0;
                    ARG(0) = 2;
                    *B(c->r[16] + 7) = le0 ? 0 : 2;
                    ARG(0) = 6;
                }
            }
        }
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x08848EECu; f_0887C4CC(c);
        ARG(0) = 0x08A10000u;
        goto texts;
    }
e_8EF4:
    if (ARG(0) == c->r[6]) {
        ARG(0) = *B(c->r[16] + 7) + c->r[17];
        c->r[7] = 0xFF;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[6] = *B(c->r[16] + 7);
        {
            int wrap = c->r[6] == c->r[7];
            ARG(0) = *B(c->r[16] + 5);
            if (wrap) {
                c->r[6] = 5;
                *B(c->r[16] + 7) = 5;
                c->r[6] = *B(c->r[16] + 7);
            }
        }
        {
            int six = c->r[6] == c->r[5];
            c->r[5] = (int32_t)ARG(0) < 2;
            if (six) {
                *B(c->r[16] + 7) = 0;
                c->r[6] = *B(c->r[16] + 7);
            }
        }
        if (c->r[5] == 0) {
        e_8F50:
            ARG(0) = (int32_t)ARG(0) < 3;
            int z = ARG(0) == 0;
            ARG(0) = 3;
            if (z) goto r1_skip;
            ARG(0) = 2;
            int ne = c->r[6] != ARG(0);
            ARG(0) = 6;
            if (ne) goto r1_sound;
            ARG(0) = c->r[6] + c->r[17];
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            goto r1_cue;
        }
        {
            int le0 = (int32_t)ARG(0) <= 0;
            ARG(0) = 3;
            if (le0) goto r1_skip;
            ARG(0) = 3;
            int ne = c->r[6] != ARG(0);
            ARG(0) = 6;
            if (ne) goto r1_sound;
            ARG(0) = c->r[6] + c->r[17];
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            goto r1_cue;
        }
    r1_skip:
        {
            int eq = c->r[6] == ARG(0);
            ARG(0) = c->r[17] + c->r[17];
            if (!eq) {
                ARG(0) = 2;
                int ne = c->r[6] != ARG(0);
                ARG(0) = 6;
                if (ne) goto r1_sound;
                ARG(0) = c->r[17] + c->r[17];
            }
        }
        ARG(0) = c->r[6] + ARG(0);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    r1_cue:
        ARG(0) = 6;
    r1_sound:
        c->r[5] = 0x38;
        c->r[6] = 0xC0; c->r[31] = 0x08848FB8u; f_0887C4CC(c);
        ARG(0) = 0x08A10000u;
        goto texts;
    }
    {
        int other = ARG(0) != c->r[5];
        c->r[22] = 3;
        if (!other) { ts_wrap_step(c, 8, 5, 5, 6, 0x08849004u); ARG(0) = 0x08A10000u; goto texts; }
    }
e_900C:
    {
        int other = ARG(0) != c->r[22];
        c->r[5] = 7;
        if (!other) { ts_wrap_step(c, 9, 2, 22, 5, 0x08849054u); ARG(0) = 0x08A10000u; goto texts; }
    }
e_905C:
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 2;
        if (!other) { ts_wrap_step(c, 10, 2, 22, 5, 0x088490A4u); ARG(0) = 0x08A10000u; goto texts; }
    }
e_90AC:
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 4;
        if (!other) {
            ARG(0) = *B(c->r[16] + 13) + c->r[17];
            c->r[5] = 0x08A10000u;
            *B(c->r[16] + 13) = (uint8_t)ARG(0);
            ARG(0) = 0x08A137C8u;
            c->r[6] = *B(c->r[16] + 13);
            c->r[18] += ARG(0);
            c->r[5] = 0xFF;
            ARG(0) = *B(c->r[18]);
            if (c->r[6] == c->r[5]) {
                *B(c->r[16] + 13) = (uint8_t)ARG(0);
                ARG(0) = *B(c->r[18]);
            }
            c->r[5] = *B(c->r[16] + 13);
            ARG(0) += 1;
            if (c->r[5] == ARG(0)) *B(c->r[16] + 13) = 0;
            ts_cue(c, 0x38, 0x08849108u);
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
e_9110:
    {
        int other = ARG(0) != c->r[5];
        c->r[5] = 5;
        if (!other) {
            ARG(0) = (uint32_t)S8(c->r[16] + 48) & 0xFF;
            ARG(0) = (((ARG(0) + c->r[17]) & 0xFF) + 3) & 0xFF;
            DIV(c, ARG(0), c->r[22]);
            ARG(0) = 6;
            c->r[5] = 0x38;
            c->r[6] = 0xC0;
            c->r[7] = c->hi;
            *B(c->r[16] + 48) = (uint8_t)c->r[7]; c->r[31] = 0x08849150u; f_0887C4CC(c);
            ARG(0) = 0x08A10000u;
            goto texts;
        }
    }
    {
        static const struct { uint8_t row, off; uint32_t ra; } chars[3] = {
            { 5, 14, 0x08849170u }, { 8, 15, 0x088491C8u }, { 9, 16, 0x08849220u },
        };
    e_chars:
        for (int i = ci; i < 3; i++) {
            int other = ARG(0) != c->r[5];
            if (i < 2) c->r[5] = chars[i + 1].row;
            else if (other) ARG(0) = 0x08A10000u;
            if (!other) { ts_char_step(c, chars[i].off, chars[i].ra); ARG(0) = 0x08A10000u; goto texts; }
        }
        goto texts;
    }
texts:
    c->r[5] = 0xD;
    ARG(0) += 0x3594; c->r[31] = 0x08849268u; f_08848654(c);
    ts_text(c, c->r[20], *B(c->r[16] + 5), 0x08849278u);
    ts_text(c, c->r[20] + 8, *B(c->r[16] + 7), 0x08849288u);
    ts_text(c, c->r[21], *B(c->r[16] + 13), 0x08849298u);
    ts_text(c, c->r[20] + 0x28, *B(c->r[16] + 9), 0x088492A8u);
    ts_text(c, c->r[20] + 0x30, (uint32_t)S8(c->r[16] + 48) & 0xFF, 0x088492BCu);
    ts_char_text(c, c->r[20] + 0x38, 14, 0x088492D0u);
    ts_text(c, c->r[20] + 0x40, *B(c->r[16] + 8), 0x088492F0u);
    ts_text(c, c->r[20] + 0x48, *B(c->r[16] + 10), 0x08849300u);
    ts_char_text(c, c->r[20] + 0x50, 15, 0x08849314u);
    ARG(0) = *B(c->r[16] + 16);
    c->r[17] = c->r[20] + 0x58;
    c->r[16] = *B(c->r[16] + 22);
    c->r[5] = c->r[19]; c->r[31] = 0x08849338u; f_088483BC(c);
    ARG(0) = c->r[17];
    c->r[5] = c->r[16];
    c->r[6] = c->r[2]; c->r[31] = 0x08849348u; f_088486CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[21] = *W(c->r[29] + 36);
    c->r[22] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

SFA_FUNC(08848C04, training_main_page) { training_main_run(c, 0); }

/* Tails of 08848C04's training main page, entered at its checks in its 0x30 frame. */
SFA_FUNC(08848CE4, training_main_tail_down) { training_main_run(c, 1); }
SFA_FUNC(08848DF0, training_main_tail_lr) { training_main_run(c, 2); }
SFA_FUNC(08848E88, training_main_tail_mode) { training_main_run(c, 3); }
SFA_FUNC(08848EF4, training_main_tail_row1) { training_main_run(c, 4); }
SFA_FUNC(08848F50, training_main_tail_row1b) { training_main_run(c, 5); }
SFA_FUNC(0884900C, training_main_tail_row3) { training_main_run(c, 6); }
SFA_FUNC(0884905C, training_main_tail_row7) { training_main_run(c, 7); }
SFA_FUNC(088490AC, training_main_tail_row2) { training_main_run(c, 8); }
SFA_FUNC(08849110, training_main_tail_row4) { training_main_run(c, 9); }
SFA_FUNC(08849158, training_main_tail_row5) { training_main_run(c, 10); }
SFA_FUNC(088491B0, training_main_tail_row8) { training_main_run(c, 11); }
SFA_FUNC(08849208, training_main_tail_row9) { training_main_run(c, 12); }
