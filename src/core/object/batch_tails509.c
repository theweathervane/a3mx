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
void f_088054F0(Cpu *c); void f_088075F8(Cpu *c); void f_0880AEA8(Cpu *c); void f_08821044(Cpu *c);
void f_08821330(Cpu *c); void f_08821368(Cpu *c); void f_08821424(Cpu *c); void f_088215C4(Cpu *c);
void f_08833220(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_0886A66C(Cpu *c); void f_0886B144(Cpu *c); void f_0886B68C(Cpu *c); void f_0886B880(Cpu *c);
void f_0886B954(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887684C(Cpu *c); void f_088768F0(Cpu *c);
void f_08876998(Cpu *c); void f_088769D8(Cpu *c); void f_0887C4CC(Cpu *c); void f_0887DD30(Cpu *c);
void f_088A1030(Cpu *c); void f_088D2E04(Cpu *c); void f_088D2E54(Cpu *c); void f_088D31EC(Cpu *c);
void f_088D38C4(Cpu *c); void f_088D392C(Cpu *c); void f_088D3968(Cpu *c); void f_088D3C80(Cpu *c);
void f_088D3EC0(Cpu *c); void f_088D5A74(Cpu *c); void f_088D7EA0(Cpu *c); void f_088E376C(Cpu *c);
void f_088E516C(Cpu *c); void f_0891C6C4(Cpu *c); void f_0891CCEC(Cpu *c); void f_08923C40(Cpu *c);
void f_08923F3C(Cpu *c); void f_0897F97C(Cpu *c); void f_0897F9A4(Cpu *c); void f_089870B0(Cpu *c);
void f_089870D8(Cpu *c); void f_089B47B4(Cpu *c); void f_089CB50C(Cpu *c); void f_089CB5B4(Cpu *c);
void f_089CEFC8(Cpu *c); void f_089CF024(Cpu *c); void f_089CF0A4(Cpu *c); void f_089E04EC(Cpu *c);

/* (): 0x088D7EA0 (1); the first time (0x08E75B4C clear) three 0x089E04EC buffers (0x4400, 0x2F400,
 * 0x400) hung on 0x08A055EC.. and the three +116 slots, the current 0x08E76088 entry cleared and
 * 0x088075F8 (0x08A03180 word, 0, 0) with 0x088054F0 (1) until 0x08E7606C is set; then 0x0880AEA8
 * (1, 0x092D9E74 word, 0, 0, 0x1D) and 0x088D7EA0 (0). */
SFA_FUNC(08814770, load_buffers_once) {
    c->r[29] -= 0x40;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[19];
    *W(c->r[29] + 48) = c->r[31];
    ARG(0) = 1; c->r[31] = 0x08814790u; f_088D7EA0(c);
    c->r[16] = 0x08E75AD8u;
    ARG(0) = *W(c->r[16] + 116);
    c->r[17] = 0x092D9E00u;
    if (ARG(0) == 0) {
        ARG(0) = 0x4400; c->r[31] = 0x088147B0u; f_089E04EC(c);
        c->r[18] = c->r[2];
        ARG(0) = 0x2F400; c->r[31] = 0x088147C0u; f_089E04EC(c);
        c->r[19] = c->r[2];
        ARG(0) = 0x400; c->r[31] = 0x088147CCu; f_089E04EC(c);
        ARG(0) = 0x08A055DCu;
        *W(ARG(0) + 16) = c->r[18];
        *W(c->r[16] + 116) = c->r[18];
        *W(ARG(0) + 20) = c->r[19];
        c->r[5] = 0x092D9D40u;
        *W(c->r[5] + 116) = c->r[19];
        c->r[5] = *B(0x08E76084u);
        *W(ARG(0) + 24) = c->r[2];
        ARG(0) = c->r[5] << 5;
        c->r[5] = ARG(0) - c->r[5];
        c->r[5] <<= 3;
        ARG(0) = c->r[5] - ARG(0);
        c->r[5] = 0x08E76088u;
        *W(c->r[17] + 116) = c->r[2];
        ARG(0) += c->r[5];
        *B(ARG(0) + 202) = 0;
        *B(ARG(0) + 203) = 0;
        *H(ARG(0) + 208) = 0;
        c->r[5] = 0x08A03140u;
        *B(ARG(0) + 204) = 0;
        ARG(0) = *W(c->r[5] + 64);
        c->r[5] = 0;
        c->r[6] = 0; c->r[31] = 0x08814840u; f_088075F8(c);
        c->r[16] = 0x08E76068u;
        ARG(0) = *B(c->r[16] + 4);
        while (ARG(0) == 0) {
            ARG(0) = 1; c->r[31] = 0x0881485Cu; f_088054F0(c);
            ARG(0) = *B(c->r[16] + 4);
        }
    }
    c->r[5] = *W(c->r[17] + 116);
    ARG(0) = 1;
    c->r[6] = 0;
    c->r[7] = 0;
    c->r[8] = 0x1D; c->r[31] = 0x08814880u; f_0880AEA8(c);
    ARG(0) = 0; c->r[31] = 0x08814888u; f_088D7EA0(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[19] = *W(c->r[29] + 44);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (button, slot): the 0x08A2B594 slot byte (negative = locked): button 2 or 1 picks from the pair
 * at +0/+1 (or +2/+3) the first that is free (-1) or unflagged (bit 7) for 0x088A1030 (entry,
 * slot ptr); 0x80 with 0x088E376C locks the slot and 0x0887C4CC (0, 0x39, 0xC0). */
SFA_FUNC(088A1044, pick_slot_1030) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = c->r[5] << 24;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = (uint32_t)((int32_t)ARG(0) >> 24);
    c->r[5] = 0x08A30000u;
    ARG(0) = 0x08A2B594u;
    c->r[16] += ARG(0);
    c->r[6] = (uint32_t)S8(c->r[16]);
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] &= 0xFFFF;
    if ((int32_t)c->r[6] < 0) goto done;
    c->r[6] = 2;
    uint32_t off = 0;
    uint32_t ra0;
    if (c->r[17] == c->r[6]) { off = 0; ra0 = 0x088A109Cu; }
    else {
        c->r[5] = 1;
        if (c->r[17] != c->r[5]) {
            c->r[31] = 0x088A117Cu; f_088E376C(c);
            int none = c->r[2] == 0;
            ARG(0) = 0x80;
            if (none || c->r[17] != ARG(0)) goto done;
            c->r[5] = (uint32_t)S8(c->r[16]) | 0x80;
            ARG(0) = 0;
            *B(c->r[16]) = (uint8_t)c->r[5];
            c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x088A11A8u; f_0887C4CC(c);
            goto done;
        }
        off = 2; ra0 = 0x088A1118u;
    }
    /* the pair at off/off+1 */
    c->r[6] = (uint32_t)S8(ARG(0) + off);
    c->r[5] = 0xFFFFFFFFu;
    c->r[7] = c->r[5];
    if (c->r[6] == c->r[5]) {
        ARG(0) += off;
        c->r[5] = c->r[16]; c->r[31] = ra0; f_088A1030(c);
        goto done;
    }
    c->r[5] = (uint32_t)S8(ARG(0) + off + 1);
    c->r[6] &= 0x80;
    if (c->r[5] == c->r[7]) {
        ARG(0) += off + 1;
        c->r[5] = c->r[16]; c->r[31] = off ? 0x088A1138u : 0x088A10BCu; f_088A1030(c);
        goto done;
    }
    c->r[5] &= 0x80;
    if (c->r[6] == 0) {
        ARG(0) += off;
        c->r[5] = c->r[16]; c->r[31] = off ? 0x088A1154u : 0x088A10D4u; f_088A1030(c);
        goto done;
    }
    ARG(0) += off + 1;
    if (c->r[5] != 0) goto done;
    c->r[5] = c->r[16]; c->r[31] = off ? 0x088A116Cu : 0x088A10ECu; f_088A1030(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (menu): on the 0x09525DF0 pad (+12|+20): with more than 6 entries (0x09525DCC) up/down steps the
 * cursor (0x09525DCF, 0..count/6) with 0x0887C4CC (0x38) on a change; button 2 (or with up to 6
 * entries) on 0x08833220 +6 cleared and 0x0887C4CC (0x2F), the cursor kept. */
SFA_FUNC(088D48E8, menu_cursor_page) {
    c->r[29] -= 0x20;
    c->r[7] = *W(0x09525DF0u);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[7] + 12);
    c->r[5] = *W(c->r[7] + 20);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x09525DA0u;
    c->r[6] = ARG(0) | c->r[5];
    c->r[5] = (uint32_t)S8(c->r[18] + 47);
    ARG(0) = (uint32_t)S8(c->r[18] + 44);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] &= 0xFFFF;
    c->r[17] = c->r[5];
    ARG(0) -= 1;
    *W(c->r[29] + 28) = c->r[31];
    if ((int32_t)ARG(0) < 0) ARG(0) = 0;
    c->r[8] = 6;
    DIV(c, ARG(0), c->r[8]);
    ARG(0) = c->lo;
    {
        int one = ARG(0) == 0;
        c->r[8] = c->r[6] & 2;
        if (one) {
            ARG(0) = c->r[7]; c->r[31] = 0x088D4A00u; f_08833220(c);
            if (c->r[2] != 0) {
                *H(c->r[16] + 6) = 0;
                ARG(0) = 0;
                c->r[5] = 0x2F; c->r[6] = 0xC0; c->r[31] = 0x088D4A1Cu; f_0887C4CC(c);
            }
            *B(c->r[18] + 47) = (uint8_t)c->r[17];
            goto done;
        }
    }
    {
        int up = c->r[8] != 0;
        c->r[6] &= 1;
        if (up) {
            ARG(0) = c->r[5] - 1;
            *B(c->r[18] + 47) = (uint8_t)ARG(0);
            c->r[5] = (uint32_t)S8(c->r[18] + 47);
            if ((int32_t)c->r[5] < 0) {
                *B(c->r[18] + 47) = 0;
                c->r[5] = (uint32_t)S8(c->r[18] + 47);
            }
            int same = c->r[17] == c->r[5];
            ARG(0) = 0;
            if (!same) { c->r[5] = 0x38; c->r[6] = 0xC0; c->r[31] = 0x088D4984u; f_0887C4CC(c); }
            goto done;
        }
    }
    {
        int down = c->r[6] != 0;
        c->r[5] += 1;
        if (down) {
            *B(c->r[18] + 47) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S8(c->r[18] + 47);
            c->r[6] = (int32_t)ARG(0) < (int32_t)c->r[5];
            if (c->r[6] != 0) {
                *B(c->r[18] + 47) = (uint8_t)ARG(0);
                c->r[5] = (uint32_t)S8(c->r[18] + 47);
            }
            int same = c->r[17] == c->r[5];
            ARG(0) = 0;
            if (!same) { c->r[5] = 0x38; c->r[6] = 0xC0; c->r[31] = 0x088D49C4u; f_0887C4CC(c); }
            goto done;
        }
    }
    ARG(0) = c->r[7]; c->r[31] = 0x088D49D4u; f_08833220(c);
    if (c->r[2] != 0) {
        *H(c->r[16] + 6) = 0;
        ARG(0) = 0;
        c->r[5] = 0x2F; c->r[6] = 0xC0; c->r[31] = 0x088D49F0u; f_0887C4CC(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (): for both sides the 0x088E516C (side) record copied: the side's +2 index, its 0x09517A28 /
 * 0x09517A50 header byte, +438/+441 bytes and the list of 3-byte rows; then 0x088D5A74 for each
 * side. */
SFA_FUNC(088D5D18, copy_side_records) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = 0x092E3EA0u;
    *W(c->r[29] + 20) = 0x092E4338u;
    *W(c->r[29] + 24) = 0x09517A28u;
    ARG(0) = 0x09517A50u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 28) = ARG(0);
    c->r[16] = 0;
    *W(c->r[29] + 36) = c->r[31];
    do {
        ARG(0) = c->r[16]; c->r[31] = 0x088D5D60u; f_088E516C(c);
        c->r[5] = c->r[29] + (c->r[16] << 2);
        ARG(0) = *W(c->r[5] + 16);
        c->r[6] = c->r[2];
        *B(ARG(0) + 2) = (uint8_t)c->r[16];
        ARG(0) = *B(c->r[6] + 1);
        c->r[7] = *W(c->r[5] + 24);
        *B(c->r[7]) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[6]);
        c->r[7] = *W(c->r[5] + 16);
        *B(c->r[7] + 438) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[6] + 23);
        c->r[8] = *W(c->r[5] + 16);
        *B(c->r[8] + 441) = (uint8_t)ARG(0);
        ARG(0) = *W(c->r[5] + 24);
        c->r[8] = (uint32_t)S8(ARG(0));
        c->r[8] = (int32_t)c->r[8] < 0;
        c->r[7] = 0;
        if (c->r[8] == 0) {
            c->r[8] = c->r[6] + c->r[7];
            for (;;) {
                c->r[9] = *B(c->r[8] + 2);
                ARG(0) += c->r[7];
                *B(ARG(0) + 3) = (uint8_t)c->r[9];
                ARG(0) = *W(c->r[5] + 24);
                c->r[9] = *B(c->r[8] + 5);
                ARG(0) += c->r[7];
                *B(ARG(0) + 6) = (uint8_t)c->r[9];
                ARG(0) = *W(c->r[5] + 24);
                c->r[9] = *B(c->r[8] + 8);
                ARG(0) += c->r[7];
                *B(ARG(0) + 9) = (uint8_t)c->r[9];
                ARG(0) = *W(c->r[5] + 24);
                c->r[8] = (uint32_t)S8(c->r[8] + 11);
                ARG(0) += c->r[7];
                *B(ARG(0) + 12) = (uint8_t)c->r[8];
                ARG(0) = *W(c->r[5] + 24);
                c->r[7] = (uint32_t)((int32_t)((c->r[7] + 1) << 24) >> 24);
                c->r[8] = (uint32_t)S8(ARG(0));
                c->r[8] = (int32_t)c->r[8] < (int32_t)c->r[7];
                int stop = c->r[8] != 0;
                c->r[8] = c->r[6] + c->r[7];
                if (stop) break;
            }
        }
        ARG(0) = c->r[16] + 1;
        c->r[16] = (uint32_t)((int32_t)(ARG(0) << 24) >> 24);
        ARG(0) = (int32_t)c->r[16] < 2;
    } while (ARG(0) != 0);
    ARG(0) = *W(c->r[29] + 16); c->r[31] = 0x088D5E2Cu; f_088D5A74(c);
    ARG(0) = *W(c->r[29] + 20); c->r[31] = 0x088D5E34u; f_088D5A74(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): unless the round is stopped: first (+6 clear) turned round, 0x088769D8, +111 on, +82 2 and
 * 0x0891C6C4; in step 1 the +82 count and at its end reset to state 1/1/0/1/0 with x reversed, and
 * on even +111 x 1.5x and (with +347 clear) +348 on (at most 7) and 0x0891CCEC; then 0x088768F0;
 * always 0x08821424. */
SFA_FUNC(0891C9D8, turn_speed_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) goto tail;
    ARG(0) = (uint32_t)S8(ARG(0) + 78);
    if (ARG(0) != 0) goto tail;
    ARG(0) = *B(c->r[16] + 6);
    c->r[5] = 1;
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0891CA30u; f_088769D8(c);
        ARG(0) = c->r[16] + 0x6C;
        c->r[5] = (uint32_t)S8(ARG(0) + 3) + 1;
        c->r[6] = 2;
        *B(ARG(0) + 3) = (uint8_t)c->r[5];
        ARG(0) = c->r[16] + 0x52;
        *B(ARG(0)) = (uint8_t)c->r[6];
        ARG(0) = c->r[16]; c->r[31] = 0x0891CA54u; f_0891C6C4(c);
        goto tail;
    }
    {
        int other = ARG(0) != c->r[5];
        ARG(0) = c->r[16] + 0x52;
        if (other) goto tail;
    }
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    {
        int wait = ARG(0) != 0;
        ARG(0) = 1;
        if (wait) goto fin;
    }
    *B(c->r[16]) = (uint8_t)ARG(0);
    c->r[5] = *W(c->r[16] + 96);
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    *B(c->r[16] + 7) = 0;
    ARG(0) = 0 - c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16] + 0x6C;
    ARG(0) = (uint32_t)S8(ARG(0) + 3) & 1;
    if (ARG(0) != 0) goto fin;
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = (uint32_t)S8(c->r[16] + 347);
    c->r[6] = (uint32_t)((int32_t)ARG(0) >> 1);
    ARG(0) += c->r[6];
    *W(c->r[16] + 96) = ARG(0);
    if (c->r[5] != 0) goto fin;
    ARG(0) = (uint32_t)S8(c->r[16] + 348) + 1;
    c->r[5] = ARG(0) << 24;
    *B(c->r[16] + 348) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
    ARG(0) = (int32_t)ARG(0) < 8;
    {
        int ok = ARG(0) != 0;
        ARG(0) = 7;
        if (!ok) *B(c->r[16] + 348) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0891CAF8u; f_0891CCEC(c);
fin:
    ARG(0) = c->r[16]; c->r[31] = 0x0891CB00u; f_088768F0(c);
tail:
    ARG(0) = c->r[16]; c->r[31] = 0x0891CB08u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the step (+4) on, +9 set, +344 -1, +24 from its parent (+88), the 0x08A652B0 tables into
 * +352/+356/+128/+200, +86/+164 from the parent, +148 4, 0x08876998, 0x08923F3C; placed off the
 * 0x08821330 side (x -32 .. 0x1C0 ahead facing 0, else 32 .. 64 back), +22 0x100, +156 0x08A64C30,
 * 0x0887684C (4) and 0x08923C40. */
SFA_FUNC(08923B1C, child_side_entry) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 9) = (uint8_t)c->r[5];
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] = *W(c->r[16] + 88);
    *B(c->r[16] + 344) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[5] + 24);
    c->r[6] = 0x08A60000u;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *W(c->r[16] + 352) = 0x08A652B0u;
    *W(c->r[16] + 356) = 0x08A652C4u;
    *W(c->r[16] + 128) = 0x08A64BACu;
    *W(c->r[16] + 200) = 0x08A64AB4u;
    ARG(0) = (uint32_t)S8(c->r[5] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[5] + 164);
    c->r[5] = 4;
    *W(c->r[16] + 164) = ARG(0);
    *W(c->r[16] + 148) = c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08923BACu; f_08876998(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08923BB4u; f_08923F3C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08923BBCu; f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[2];
    *B(c->r[16] + 73) = 0;
    if (c->r[5] == 0) {
        c->r[5] = 0xFFE00000u;
        c->r[6] = 0xFFFFF000u;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = c->r[6];
        ARG(0) = (uint32_t)S16(ARG(0) + 18) + 0x1C0;
    } else {
        c->r[5] = 0x200000;
        c->r[6] = 0x1000;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = c->r[6];
        ARG(0) = (uint32_t)S16(ARG(0) + 18) - 0x40;
    }
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = 0x100;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0x08A64C30u;
    *W(c->r[16] + 156) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 4; c->r[31] = 0x08923C28u; f_0887684C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08923C30u; f_08923C40(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0886B880, 0x08861848; with +77 set it is cleared, airborne, and 0x0886B68C (3, or 2 the
 * first time with +822 -1): set gives the knock-away (0x0886E3CC (9, 8) for its owner and itself,
 * state 7, y 4 falling 0x6000, turned round with x 4 away, 0x0886B144 (4), 0x0886163C (0x14)),
 * else +82 on and 0x0886E3CC (9, 8) for both; then with +82 set the knock-away when the owner's +698
 * is clear, or on 0x0886B954 state 3 and move 3. */
SFA_FUNC(089323DC, hit_knock_away) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x089323F8u; f_0886B880(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08932400u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 1;
        if (!clear) {
            *B(c->r[16] + 77) = 0;
            *B(c->r[16] + 73) = (uint8_t)ARG(0);
            ARG(0) = c->r[16] + 0x334;
            c->r[6] = (uint32_t)S8(ARG(0) + 2);
            c->r[5] = 3;
            if (c->r[6] == 0) {
                c->r[5] = 0xFFFFFFFFu;
                *B(ARG(0) + 2) = (uint8_t)c->r[5];
                c->r[5] = 2;
            }
            ARG(0) = c->r[16]; c->r[31] = 0x08932438u; f_0886B68C(c);
            if (c->r[2] != 0) { ARG(0) = *W(c->r[16] + 92); goto away; }
            ARG(0) = (uint32_t)S16(c->r[16] + 82) + 1;
            c->r[5] = *W(c->r[16] + 92);
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = c->r[5];
            c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08932460u; f_0886E3CC(c);
            ARG(0) = c->r[16];
            c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x08932470u; f_0886E3CC(c);
        }
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    if (ARG(0) == 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    if (ARG(0) == 0) { ARG(0) = *W(c->r[16] + 92); goto away; }
    ARG(0) = c->r[16]; c->r[31] = 0x08932490u; f_0886B954(c);
    {
        int no = c->r[2] == 0;
        ARG(0) = 3;
        if (no) goto done;
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 3; c->r[31] = 0x089324A8u; f_088616EC(c);
    goto done;
away:
    c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089324BCu; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 9; c->r[6] = 8; c->r[31] = 0x089324CCu; f_0886E3CC(c);
    ARG(0) = 7;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x40000;
    c->r[5] = *B(c->r[16] + 11);
    c->r[6] = 0xFFFFA000u;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = c->r[6];
    c->r[5] ^= 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] &= 0xFF;
    if (c->r[5] != 0) ARG(0) = 0xFFFC0000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 4; c->r[31] = 0x0893250Cu; f_0886B144(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x14; c->r[31] = 0x08932518u; f_0886163C(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): returns 0 (with +551 cleared) while the round is paused or held, or without a +760
 * direction; else +192/+193 cleared and 0x0897F97C, or with +752 bit 2: unless in step 2 with
 * 0x0886A66C (0x61) 0x0897F9A4, otherwise state 1 with +196..+199/+551 cleared and 0. */
SFA_FUNC(0897F84C, dir_input_pick) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 13) & 0xFFFF;
    c->r[7] = (uint32_t)S8(0x08E75910u + 38);
    c->r[5] = (uint32_t)S8(c->r[5] + 7);
    c->r[6] = (c->r[7] | c->r[6]) & 0xFFFF;
    c->r[5] |= c->r[6];
    c->r[6] = (uint32_t)S8(ARG(0) + 0x334 + 17);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0xFFFF;
    c->r[16] = ARG(0);
    ARG(0) = (c->r[6] | c->r[5]) & 0xFFFF;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { *B(c->r[16] + 551) = 0; c->r[2] = 0; goto done; }
    ARG(0) = *H(c->r[16] + 760) & 0x3F0;
    if (ARG(0) == 0) { *B(c->r[16] + 551) = 0; c->r[2] = 0; goto done; }
    ARG(0) = *H(c->r[16] + 752);
    *B(c->r[16] + 193) = 0;
    ARG(0) &= 4;
    *B(c->r[16] + 192) = 0;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0897F8D8u; f_0897F97C(c); goto done; }
    ARG(0) = *B(c->r[16] + 10);
    c->r[5] = 2;
    {
        int two = ARG(0) == c->r[5];
        ARG(0) = c->r[16];
        if (!two) { ARG(0) = c->r[16]; c->r[31] = 0x0897F928u; f_0897F9A4(c); goto done; }
    }
    c->r[5] = 0x61; c->r[31] = 0x0897F938u; f_0886A66C(c);
    {
        int ok = c->r[2] != 0;
        ARG(0) = 1;
        if (!ok) { ARG(0) = c->r[16]; c->r[31] = 0x0897F948u; f_0897F9A4(c); goto done; }
    }
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 196) = 0;
    *B(c->r[16] + 197) = 0;
    *B(c->r[16] + 198) = 0;
    *B(c->r[16] + 199) = 0;
    *B(c->r[16] + 551) = 0;
    c->r[2] = 0;
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): on 0x089870B0 0x089870D8; else the +82 count and at its end the state (+7) on and a
 * homing step toward a random (0x08821368) 0x08A94738 offset by the 0x08A94718 table from its
 * owner: the distance scaled by 2..8 (at 128 / 64 apart) into x/y speed, +82 the frames. */
SFA_FUNC(08986CE0, home_to_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x08986CF4u; f_089870B0(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08986D04u; f_089870D8(c); goto done; }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) != 0) goto done;
    ARG(0) = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0); c->r[31] = 0x08986D34u; f_08821368(c);
    ARG(0) = (c->r[2] & 0x1F) + 0x08A94718u;
    ARG(0) = *B(ARG(0));
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) <<= 1;
    ARG(0) += ARG(0);
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    c->r[7] = 0x08A94738u;
    c->r[5] = (uint32_t)S16(c->r[5] + 132);
    ARG(0) += c->r[7];
    c->r[7] = (uint32_t)S16(ARG(0));
    ARG(0) = (uint32_t)S16(ARG(0) + 2);
    c->r[7] = c->r[6] + c->r[7];
    c->r[6] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) = c->r[5] + ARG(0);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[7] -= c->r[6];
    c->r[6] = ARG(0) - c->r[5];
    c->r[5] = c->r[7];
    if ((int32_t)c->r[5] < 0) c->r[5] = 0 - c->r[7];
    c->r[8] = 0x80;
    c->r[9] = (int32_t)c->r[5] < 128;
    ARG(0) = 1;
    if (c->r[9] != 0) {
        c->r[8] = 0x40;
        c->r[5] = (int32_t)c->r[5] < 64;
        ARG(0) = 2;
        if (c->r[5] != 0) { c->r[8] = 0x20; ARG(0) = 3; }
    }
    c->r[5] = c->r[7] & 0xFFFF;
    c->r[9] = 0xFFFF0000u;
    c->r[5] <<= (ARG(0) & 31);
    c->r[7] &= c->r[9];
    c->r[10] = c->r[6] & 0xFFFF;
    c->r[5] |= c->r[7];
    ARG(0) = c->r[10] << (ARG(0) & 31);
    c->r[6] &= c->r[9];
    ARG(0) |= c->r[6];
    c->r[5] <<= 8;
    *H(c->r[16] + 82) = (uint16_t)c->r[8];
    ARG(0) <<= 8;
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = 0;
    *W(c->r[16] + 104) = 0;
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +127 wait (else 0x088D3EC0); by step (+3): 0 on once its +296 script has a second
 * byte; 1 on 0x089B47B4 (0) a hop (move 0x2B, x 6 mirrored for +337 clear, y 3.75 falling 0xC000),
 * airborne and on; 2 airborne 0x088D31EC until it lands, grounded with +75 bit 7 the state (+7)
 * on, +828 0x58, step 0 and 0x0886163C (0x23). */
SFA_FUNC(089B4A30, hop_steps_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 127);
    *W(c->r[29] + 20) = c->r[31];
    {
        int wait = ARG(0) != 0;
        ARG(0) -= 1;
        if (wait) *B(c->r[16] + 127) = (uint8_t)ARG(0);
        else { ARG(0) = c->r[16]; c->r[31] = 0x089B4A54u; f_088D3EC0(c); }
    }
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = (int32_t)ARG(0) < 2;
    if ((int32_t)ARG(0) <= 0) {
        if ((int32_t)ARG(0) < 0) goto done;
        c->r[5] = *W(c->r[16] + 296);
        c->r[5] = *B(c->r[5] + 1);
        ARG(0) += 1;
        if (c->r[5] != 0) *B(c->r[16] + 3) = (uint8_t)ARG(0);
        goto done;
    }
    {
        int one = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 3;
        if (!one) {
            if (ARG(0) == 0) goto done;
            ARG(0) = (uint32_t)S8(c->r[16] + 73);
            if (ARG(0) != 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x089B4B2Cu; f_088D31EC(c);
                ARG(0) = (uint32_t)S16(c->r[16] + 132);
                c->r[5] = (uint32_t)S16(c->r[16] + 22);
                ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
                if (ARG(0) == 0) *B(c->r[16] + 73) = 0;
                goto done;
            }
            ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
            if (ARG(0) == 0) goto done;
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 0x58;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 828) = c->r[5];
            *B(c->r[16] + 3) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x23; c->r[31] = 0x089B4B78u; f_0886163C(c);
            goto done;
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x089B4ABCu; f_089B47B4(c);
    {
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (no) goto done;
    }
    c->r[5] = 0x2B; c->r[31] = 0x089B4ACCu; f_088616EC(c);
    ARG(0) = 0x60000;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x3C000;
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = 0xFFFF4000u;
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *W(c->r[16] + 108) = ARG(0);
    ARG(0) = *B(c->r[16] + 3);
    if (c->r[5] == 0) {
        c->r[5] = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = c->r[5];
    }
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 73) = (uint8_t)c->r[5];
    *B(c->r[16] + 3) = (uint8_t)ARG(0);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): with +77 1 the state (+7) on (by 2 with +836 -1 when +193 is clear) and 0x0886B144 (0x34,
 * or 0x35); else 0x088D3EC0 and the +77 command (16..19): 16 0x088D2E54 (0x32), 0x088D392C (-32,
 * 0) and 0x088D3C80 (owner's +337, 3); 17 0x088D2E04 (0x15, 0x1E); 18 0x088D2E54 (6), 0x088D38C4
 * (-32, 16), 0x0886B68C (0x52) and 0x088D3968 (-32, 0); 19 0x0887DD30 (0x67); each cleared. */
SFA_FUNC(089B70E8, command_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        c->r[5] = (uint32_t)S8(c->r[16] + 193);
        ARG(0) = *B(c->r[16] + 7);
        if (c->r[5] == 0) {
            ARG(0) += 2;
            c->r[5] = 0xFFFFFFFFu;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 836) = c->r[5];
            ARG(0) = c->r[16];
            c->r[5] = 0x34; c->r[31] = 0x089B7134u; f_0886B144(c);
        } else {
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x35; c->r[31] = 0x089B7150u; f_0886B144(c);
        }
        goto done;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089B7160u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) & 0x10;
    {
        int none = c->r[5] == 0;
        c->r[5] = (int32_t)ARG(0) < 18;
        if (none) goto done;
    }
    if (c->r[5] != 0) {
        c->r[5] = (int32_t)ARG(0) < 19;
        c->r[5] = (int32_t)ARG(0) < 16;
        int low = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 17;
        if (low) goto clear;
        int sixteen = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!sixteen) {
            c->r[5] = 0x15; c->r[31] = 0x089B71E4u; f_088D2E04(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x1E; c->r[31] = 0x089B71F0u; f_088D2E04(c);
            goto clear;
        }
        ARG(0) = c->r[16];
        c->r[5] = 0x32; c->r[31] = 0x089B7198u; f_088D2E54(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE0u; c->r[6] = 0; c->r[31] = 0x089B71A8u; f_088D392C(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 337);
        c->r[5] = 3; c->r[31] = 0x089B71B4u; f_088D3C80(c);
        goto clear;
    }
    c->r[5] = (int32_t)ARG(0) < 19;
    {
        int eighteen = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 20;
        if (eighteen) {
            ARG(0) = c->r[16];
            c->r[5] = 6; c->r[31] = 0x089B7204u; f_088D2E54(c);
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFE0u; c->r[6] = 0x10; c->r[31] = 0x089B7214u; f_088D38C4(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x52; c->r[31] = 0x089B7220u; f_0886B68C(c);
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFE0u; c->r[6] = 0; c->r[31] = 0x089B7230u; f_088D3968(c);
            goto clear;
        }
        int nineteen = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (nineteen) { c->r[5] = 0x67; c->r[31] = 0x089B7244u; f_0887DD30(c); }
    }
clear:
    *B(c->r[16] + 77) = 0;
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, x, y): an orbit step: the 0x089CB50C/0x089CB5B4 (40 - +78 & 31, 1000) wave values scale the
 * x and y amplitudes (x 256, y 256 units over 100000 / 125000) into its x (mirrored when facing
 * 1) and y positions. */
SFA_FUNC(089CB0D0, orbit_wave_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 28) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    ARG(0) = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->f[12] = c->r[5];
    c->f[13] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 0x43800000u;
    *W(c->r[29] + 16) = c->f[20];
    *W(c->r[29] + 20) = c->f[22];
    FSET(c, 12, (float)(int32_t)c->f[12]);
    FSET(c, 20, (float)(int32_t)c->f[13]);
    c->r[6] = 0x28;
    c->f[22] = ARG(0);
    *W(c->r[29] + 32) = c->r[17];
    ARG(0) = c->r[6] - c->r[5];
    c->r[17] = ARG(0) & 0x1F & 0xFF;
    *W(c->r[29] + 24) = c->f[24];
    FSET(c, 20, FS(c, 20) * FS(c, 22));
    FSET(c, 24, FS(c, 12) * FS(c, 22));
    ARG(0) = c->r[17];
    *W(c->r[29] + 36) = c->r[31];
    c->r[5] = 0x3E8; c->r[31] = 0x089CB140u; f_089CB50C(c);
    c->f[13] = c->r[2];
    FSET(c, 12, (float)(int32_t)c->f[13]);
    ARG(0) = 0x47C35000u;
    c->f[14] = ARG(0);
    FSET(c, 12, FS(c, 24) * FS(c, 12));
    FSET(c, 12, FS(c, 12) / FS(c, 14));
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    FSET(c, 12, FS(c, 12) * FS(c, 22));
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    ARG(0) = c->f[12];
    ARG(0) = c->r[6] != 0 ? c->r[5] - ARG(0) : c->r[5] + ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[17];
    c->r[5] = 0x3E8; c->r[31] = 0x089CB194u; f_089CB5B4(c);
    c->f[12] = c->r[2];
    ARG(0) = 0x47F42400u;
    FSET(c, 12, (float)(int32_t)c->f[12]);
    c->f[13] = ARG(0);
    FSET(c, 12, FS(c, 20) * FS(c, 12));
    FSET(c, 12, FS(c, 12) / FS(c, 13));
    ARG(0) = *W(c->r[16] + 20);
    FSET(c, 12, FS(c, 12) * FS(c, 22));
    c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 12));
    c->r[5] = c->f[12];
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    c->f[20] = *W(c->r[29] + 16);
    c->f[22] = *W(c->r[29] + 20);
    c->f[24] = *W(c->r[29] + 24);
    c->r[16] = *W(c->r[29] + 28);
    c->r[17] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj, ref): step 0 once ref's +2 reaches +120 on with +82 from +138; 1 0x08821044 and the +82
 * wait, then on with +78 3 and its x/y steps reversed; 2 0x08821044, 0x089CF024, 0x089CF0A4 and
 * once +78 runs out on with y 0x4000 .. -0x200 and +88 -0x4000; 3 0x089CEFC8; then 0x088215C4. */
SFA_FUNC(089CDE20, rise_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = (int32_t)ARG(0) < 2;
    if (c->r[6] == 0) {
        c->r[5] = (int32_t)ARG(0) < 3;
        int two = c->r[5] != 0;
        ARG(0) = (int32_t)ARG(0) < 4;
        if (two) {
            ARG(0) = c->r[16]; c->r[31] = 0x089CDF08u; f_08821044(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089CDF10u; f_089CF024(c);
            ARG(0) = c->r[16]; c->r[31] = 0x089CDF18u; f_089CF0A4(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            if (ARG(0) == 0) {
                ARG(0) = *B(c->r[16] + 5) + 1;
                c->r[5] = 0x4000;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                ARG(0) = 0xFFFFFE00u;
                *W(c->r[16] + 100) = c->r[5];
                *W(c->r[16] + 108) = ARG(0);
                ARG(0) = 0xFFFFC000u;
                c->r[5] = c->r[16] + 0x58;
                *W(c->r[5]) = ARG(0);
            }
        } else if (ARG(0) != 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x089CDF58u; f_089CEFC8(c);
        }
        goto tail;
    }
    if ((int32_t)ARG(0) < 0) goto tail;
    if ((int32_t)ARG(0) <= 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[5] = (uint32_t)S16(c->r[5] + 2);
        c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        if (c->r[5] != 0) goto tail;
        c->r[5] = (uint32_t)S8(c->r[16] + 138);
        ARG(0) += 1;
        c->r[5] <<= 24;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        goto tail;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CDEB4u; f_08821044(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[6] = 3;
        ARG(0) = *W(c->r[16] + 108);
        *B(c->r[16] + 78) = (uint8_t)c->r[6];
        c->r[5] = 0 - c->r[5];
        *W(c->r[16] + 104) = c->r[5];
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 108) = ARG(0);
    }
tail:
    ARG(0) = c->r[16]; c->r[31] = 0x089CDF60u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
