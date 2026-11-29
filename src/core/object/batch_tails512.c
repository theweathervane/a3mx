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
void f_0880B6CC(Cpu *c); void f_08824AA0(Cpu *c); void f_088331E4(Cpu *c); void f_08833220(Cpu *c);
void f_08837690(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_08863114(Cpu *c); void f_0886469C(Cpu *c); void f_08867708(Cpu *c); void f_08868A34(Cpu *c);
void f_0886A1E4(Cpu *c); void f_0886A264(Cpu *c); void f_0886A2D8(Cpu *c); void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c); void f_0886D678(Cpu *c); void f_0886E294(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c); void f_0887C4CC(Cpu *c); void f_0887C6E4(Cpu *c); void f_0887E3E0(Cpu *c);
void f_0887FD2C(Cpu *c); void f_08887AFC(Cpu *c); void f_088D4CC8(Cpu *c); void f_088F26B4(Cpu *c);
void f_088FCD78(Cpu *c); void f_088FCDD8(Cpu *c); void f_088FCF7C(Cpu *c); void f_0890CC04(Cpu *c);
void f_0890CC44(Cpu *c); void f_0892DC70(Cpu *c); void f_0894C1E4(Cpu *c); void f_0894C268(Cpu *c);
void f_08953460(Cpu *c); void f_089534C8(Cpu *c); void f_08953564(Cpu *c); void f_089535D8(Cpu *c);
void f_08953660(Cpu *c); void f_089537A8(Cpu *c); void f_0895381C(Cpu *c); void f_08953890(Cpu *c);
void f_089538FC(Cpu *c); void f_08953968(Cpu *c); void f_08953A14(Cpu *c); void f_08953AEC(Cpu *c);
void f_08954750(Cpu *c); void f_08956840(Cpu *c); void f_089F31AC(Cpu *c); void f_089F3430(Cpu *c);
void f_089F3470(Cpu *c); void hle_sceIoClose(Cpu *c); void hle_sceIoOpen(Cpu *c); void hle_sceIoWrite(Cpu *c);

/* (a, b): b's +79 locks the two partner slots (+413) and clears the 0x095179F0 pair; with the
 * 0x09517E24 list and the side (by a's +57 bit 0) not yet flagged (+411 bit 5) it is flagged and
 * the +415 slots cleared by b's +56 (0 both sides, 1..2 all three, 3 partner and both sides), a's
 * +8 step on, flags cleared and 0x0887C6E4 (0x10A, or 0x10B without its +8 word); else 0x08824AA0. */
SFA_FUNC(08825224, side_flag_slots) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 57);
    c->r[10] = 0x09517A78u;
    c->r[9] = 0x092E47D0u;
    c->r[6] &= 1;
    *W(c->r[29] + 16) = c->r[31];
    c->r[8] = 0x092E4C68u;
    c->r[7] = c->r[6] != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[6] = (uint32_t)S8(c->r[5] + 79);
    {
        int set = c->r[6] != 0;
        c->r[6] = 1;
        if (set) {
            *B(c->r[9] + 413) = (uint8_t)c->r[6];
            *B(c->r[8] + 413) = (uint8_t)c->r[6];
            c->r[6] = 0x095179E0u;
            *B(c->r[5] + 107) = 0;
            *H(c->r[6] + 18) = 0;
            *H(c->r[6] + 16) = 0;
        }
    }
    c->r[6] = *W(c->r[10] + 940);
    if (c->r[6] == 0) goto other;
    c->r[6] = (uint32_t)S8(c->r[7] + 411);
    c->r[11] = c->r[6] & 0x20;
    c->r[6] |= 0x20;
    if (c->r[11] != 0) goto other;
    *B(c->r[7] + 411) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 56);
    c->r[11] = (int32_t)c->r[6] < 3;
    if ((int32_t)c->r[6] > 0) {
        int low = c->r[11] != 0;
        c->r[6] = (int32_t)c->r[6] < 4;
        if (low) {
            c->r[6] = 0xFFFFFFFFu;
            *B(c->r[8] + 415) = (uint8_t)c->r[6];
            *B(c->r[9] + 415) = (uint8_t)c->r[6];
            *B(c->r[7] + 415) = (uint8_t)c->r[6];
        } else {
            int three = c->r[6] != 0;
            c->r[6] = 0xFFFFFFFFu;
            if (!three) { c->r[6] = *H(ARG(0) + 8); goto step; }
            *B(c->r[9] + 415) = (uint8_t)c->r[6];
            c->r[7] = 0x092E4338u;
            *B(c->r[7] + 415) = (uint8_t)c->r[6];
            c->r[7] = 0x092E3EA0u;
            *B(c->r[7] + 415) = (uint8_t)c->r[6];
        }
    } else {
        int neg = (int32_t)c->r[6] < 0;
        c->r[7] = 0x092E0000u;
        if (!neg) {
            c->r[6] = 0xFFFFFFFFu;
            c->r[7] = 0x092E4338u;
            *B(c->r[7] + 415) = (uint8_t)c->r[6];
            c->r[7] = 0x092E3EA0u;
            *B(c->r[7] + 415) = (uint8_t)c->r[6];
        }
    }
    c->r[6] = *H(ARG(0) + 8);
step:
    *B(ARG(0) + 72) = 0;
    c->r[6] += 1;
    *H(ARG(0) + 8) = (uint16_t)c->r[6];
    *B(ARG(0) + 43) = 0;
    *B(c->r[5] + 15) = 0;
    *B(c->r[5] + 66) = 0;
    ARG(0) = *W(c->r[10] + 940);
    ARG(0) = *W(ARG(0) + 8);
    if (ARG(0) != 0) { ARG(0) = 0x10A; c->r[31] = 0x08825380u; f_0887C6E4(c); }
    else { ARG(0) = 0x10B; c->r[31] = 0x0882536Cu; f_0887C6E4(c); }
    goto done;
other:
    c->r[31] = 0x088252B0u; f_08824AA0(c);
done:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (list, name): a debug dump: the 0x208-byte header (sizes and offsets) and the 0x092F1E00 data
 * block are built from the list of {address, size, tag} entries (sizes rounded up to 4), the file
 * name formatted from 0x089FEE30 and both written with sceIoOpen/Write/Close. */
SFA_FUNC(0886E4CC, dump_blocks_file) {
    c->r[29] -= 0x250;
    *W(c->r[29] + 552) = c->r[16];
    *W(c->r[29] + 556) = c->r[17];
    *W(c->r[29] + 572) = c->r[21];
    c->r[16] = c->r[5];
    c->r[21] = ARG(0);
    c->r[17] = c->r[29] + 0x20;
    ARG(0) = c->r[17];
    c->r[5] = 0;
    *W(c->r[29] + 560) = c->r[18];
    *W(c->r[29] + 564) = c->r[19];
    *W(c->r[29] + 568) = c->r[20];
    *W(c->r[29] + 576) = c->r[31];
    c->r[6] = 0x208; c->r[31] = 0x0886E508u; f_089F3470(c);
    c->r[18] = 0x092F1E00u;
    c->r[6] = 0xC400;
    ARG(0) = c->r[18];
    c->r[5] = 0; c->r[31] = 0x0886E524u; f_089F3470(c);
    c->r[19] = c->r[18];
    c->r[20] = c->r[29];
    ARG(0) = *W(c->r[21]);
    do {
        c->r[5] = ARG(0);
        ARG(0) = *W(c->r[29] + 36);
        c->r[6] = *W(c->r[21] + 8);
        *W(c->r[20] + 40) = ARG(0);
        c->r[7] = *W(c->r[21] + 4);
        *W(c->r[20] + 296) = c->r[6];
        ARG(0) = c->r[19];
        c->r[6] = c->r[7]; c->r[31] = 0x0886E554u; f_089F3430(c);
        ARG(0) = *W(c->r[21] + 4);
        if ((int32_t)ARG(0) >= 0) c->r[5] = ARG(0) & 3;
        else c->r[5] = 0 - ((0 - ARG(0)) & 3);
        int odd = c->r[5] != 0;
        c->r[5] = ARG(0);
        if (odd) {
            if ((int32_t)c->r[5] >= 0) c->r[5] &= 3;
            else c->r[5] = 0 - ((0 - c->r[5]) & 3);
            ARG(0) = ARG(0) - c->r[5] + 4;
        }
        c->r[5] = *W(c->r[29] + 36);
        c->r[19] += ARG(0);
        ARG(0) = c->r[5] + ARG(0);
        *W(c->r[29] + 36) = ARG(0);
        c->r[21] += 0xC;
        ARG(0) = *W(c->r[21]);
        c->r[20] += 4;
    } while (ARG(0) != 0);
    c->r[19] = c->r[29] + 0x10;
    ARG(0) = c->r[19];
    c->r[6] = c->r[16];
    c->r[5] = 0x089FEE30u; c->r[31] = 0x0886E5D8u; f_089F31AC(c);
    ARG(0) = c->r[19];
    c->r[5] = 0x202;
    c->r[6] = 0; c->r[31] = 0x0886E5E8u; hle_sceIoOpen(c);
    c->r[16] = c->r[2];
    ARG(0) = c->r[16];
    c->r[5] = c->r[17];
    c->r[6] = 0x208; c->r[31] = 0x0886E5FCu; hle_sceIoWrite(c);
    c->r[6] = *W(c->r[29] + 36);
    ARG(0) = c->r[16];
    c->r[5] = c->r[18]; c->r[31] = 0x0886E60Cu; hle_sceIoWrite(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0886E614u; hle_sceIoClose(c);
    c->r[16] = *W(c->r[29] + 552);
    c->r[17] = *W(c->r[29] + 556);
    c->r[18] = *W(c->r[29] + 560);
    c->r[19] = *W(c->r[29] + 564);
    c->r[20] = *W(c->r[29] + 568);
    c->r[21] = *W(c->r[29] + 572);
    c->r[31] = *W(c->r[29] + 576);
    c->r[29] += 0x250;
}

/* (screen, b): step 0 waits for 0x0950FF4A 2 (then on, 0x088D4CC8); step 1 on the 0x09525DF0 pad:
 * cancel (0x08833220) back with 0x0887C4CC (0x2F); confirm (0x088331E4) 0x0887C4CC (0x39) and by
 * 0x0950FF48 step 6 or back; up/down 0x0887C4CC (0x38) flips 0x0950FF48; then 0x088D4CC8; always
 * 0x08837690, 0x08887AFC and 0x0880B6CC. */
SFA_FUNC(088D4B3C, yes_no_screen) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *H(c->r[17] + 6);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = c->r[5];
    if ((int32_t)ARG(0) > 0) {
        ARG(0) = (int32_t)ARG(0) < 2;
        c->r[19] = 0x09520000u;
        if (ARG(0) == 0) goto tail;
        ARG(0) = *W(c->r[19] + 24048); c->r[31] = 0x088D4BC4u; f_08833220(c);
        c->r[18] = 0x0950FF40u;
        if (c->r[2] != 0) {
            ARG(0) = 1;
            *H(c->r[17] + 4) = (uint16_t)ARG(0);
            *H(c->r[17] + 6) = 0;
            *B(c->r[18] + 10) = 0;
            ARG(0) = 0;
            c->r[5] = 0x2F; c->r[6] = 0xC0; c->r[31] = 0x088D4BF0u; f_0887C4CC(c);
            ARG(0) = c->r[17];
            goto draw;
        }
        ARG(0) = *W(c->r[19] + 24048);
        c->r[5] = 0; c->r[31] = 0x088D4C04u; f_088331E4(c);
        {
            int ok = c->r[2] != 0;
            ARG(0) = 0;
            if (ok) {
                c->r[5] = 0x39; c->r[6] = 0xC0; c->r[31] = 0x088D4C18u; f_0887C4CC(c);
                ARG(0) = *B(c->r[18] + 8);
                int no = ARG(0) != 0;
                ARG(0) = 1;
                if (!no) {
                    ARG(0) = 6;
                    *H(c->r[17] + 2) = (uint16_t)ARG(0);
                    *H(c->r[17] + 12) = 0;
                    *H(c->r[17] + 10) = 0;
                    *H(c->r[17] + 8) = 0;
                    *H(c->r[17] + 6) = 0;
                    *H(c->r[17] + 4) = 0;
                } else {
                    *H(c->r[17] + 4) = (uint16_t)ARG(0);
                    *H(c->r[17] + 6) = 0;
                    *B(c->r[18] + 10) = 0;
                }
                ARG(0) = c->r[17];
                goto draw;
            }
        }
        ARG(0) = *W(c->r[19] + 24048);
        ARG(0) = *W(ARG(0) + 12) & 0xC;
        {
            int none = ARG(0) == 0;
            ARG(0) = c->r[17];
            if (none) goto draw;
        }
        ARG(0) = 0;
        c->r[5] = 0x38; c->r[6] = 0xC0; c->r[31] = 0x088D4C78u; f_0887C4CC(c);
        ARG(0) = *B(c->r[18] + 8) ^ 1;
        *B(c->r[18] + 8) = (uint8_t)ARG(0);
        ARG(0) = c->r[17];
draw:
        c->r[5] = c->r[16];
        c->r[6] = c->r[18]; c->r[31] = 0x088D4C94u; f_088D4CC8(c);
        goto tail;
    }
    if ((int32_t)ARG(0) < 0) goto tail;
    c->r[18] = 0x0950FF40u;
    c->r[6] = *B(c->r[18] + 10);
    c->r[5] = 2;
    {
        int wait = c->r[6] != c->r[5];
        ARG(0) += 1;
        if (wait) goto tail;
    }
    *H(c->r[17] + 6) = (uint16_t)ARG(0);
    ARG(0) = c->r[17];
    c->r[5] = c->r[16];
    c->r[6] = c->r[18]; c->r[31] = 0x088D4BB4u; f_088D4CC8(c);
tail:
    c->r[31] = 0x088D4C9Cu; f_08837690(c);
    c->r[31] = 0x088D4CA4u; f_08887AFC(c);
    c->r[31] = 0x088D4CACu; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): by +192: 0 with +193 0x088F26B4, else +696 cleared and a jump-in (on, facing from
 * +697, +235 set, 0x08863114, 0x0886CA2C (+194), move +194 * 2 (+1 as in 0x0893C3B0)) or later
 * 0x0886D678; 1 +696 set and the special entry (move +194 + 0xC, +3 more with +193) or later
 * 0x0886D678. */
SFA_FUNC(088F2530, entry_by_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 192);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 1;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        *B(c->r[16] + 696) = 0;
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088F2620u; f_088F26B4(c); goto done; }
        c->r[17] = *B(c->r[16] + 7);
        ARG(0) = c->r[17] + 1;
        if (c->r[17] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088F2610u; f_0886D678(c); goto done; }
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[17] = 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 235) = (uint8_t)c->r[17];
        ARG(0) = c->r[16]; c->r[31] = 0x088F2584u; f_08863114(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) = c->r[16]; c->r[31] = 0x088F2590u; f_0886CA2C(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        c->r[6] = (uint32_t)S8(c->r[16] + 373);
        ARG(0) = (c->r[5] << 1) & 0xFFFF;
        int bits = 0;
        if (c->r[6] == 0) {
            c->r[6] = (uint32_t)S8(c->r[16] + 386);
            if (c->r[6] == c->r[17]) { c->r[5] = *H(c->r[16] + 290); bits = 1; }
        }
        if (bits) {
            c->r[5] &= 1;
            int b0 = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (!b0) { ARG(0) = (ARG(0) + 1) & 0xFFFF; c->r[5] = ARG(0); }
        } else {
            c->r[6] = 0x08A453ECu;
            c->r[5] = c->r[5] + c->r[5] + c->r[6];
            c->r[5] = (uint32_t)S16(c->r[5]);
            c->r[6] = (uint32_t)S16(c->r[16] + 508);
            c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
            int more = c->r[5] != 0;
            c->r[5] = ARG(0);
            if (more) { ARG(0) = (ARG(0) + 1) & 0xFFFF; c->r[5] = ARG(0); }
        }
        ARG(0) = c->r[16]; c->r[31] = 0x088F2600u; f_08861674(c);
        goto done;
    }
    if (ARG(0) != c->r[17]) goto done;
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 696) = (uint8_t)c->r[17];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088F26A0u; f_0886D678(c); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    *B(c->r[16] + 7) = (uint8_t)c->r[17];
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088F2654u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x088F2660u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) &= 0xFFFF;
    if (c->r[5] != 0) ARG(0) = (ARG(0) + 3) & 0xFFFF;
    c->r[5] = (ARG(0) + 0xC) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x088F2690u; f_08861674(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, facing from +697, +235 set, 0x08863114, 0x0886CA2C (+194); with
 * +290 bits 0..1: level 0 and +386 negative 0x088FCF7C, level 1 0x088FCD78, level 2 0x088FCDD8;
 * else move +194 * 2 + 6 (+1 when, with +373 or +386 not 1, the 0x08A4B964 entry is below +508)
 * by 0x08861674. */
SFA_FUNC(088FCBF0, pick_by_level_bits) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088FCC28u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x088FCC34u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 386);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    if ((int32_t)ARG(0) < 0 && c->r[5] == 0) {
        c->r[6] = *H(c->r[16] + 290) & 3;
        if (c->r[6] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FCC60u; f_088FCF7C(c); goto done; }
    }
    c->r[6] = 2;
    if (c->r[5] == c->r[17]) {
        c->r[6] = *H(c->r[16] + 290) & 3;
        if (c->r[6] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FCCA8u; f_088FCD78(c); goto done; }
        c->r[6] = 2;
    }
    if (c->r[5] == c->r[6]) {
        c->r[6] = *H(c->r[16] + 290) & 3;
        if (c->r[6] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FCCECu; f_088FCDD8(c); goto done; }
    }
    c->r[6] = c->r[5] << 1;
    c->r[6] += 6;
    c->r[7] = (uint32_t)S8(c->r[16] + 373);
    c->r[6] &= 0xFFFF;
    if (c->r[7] == 0) {
        int one = ARG(0) == c->r[17];
        ARG(0) = c->r[16];
        if (one) { c->r[5] = c->r[6]; c->r[31] = 0x088FCD40u; f_08861674(c); goto done; }
    }
    ARG(0) = c->r[5] + c->r[5];
    c->r[5] = 0x08A4B964u;
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0));
    c->r[5] = (uint32_t)S16(c->r[16] + 508);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) c->r[6] = (c->r[6] + 1) & 0xFFFF;
    ARG(0) = c->r[16];
    c->r[5] = c->r[6]; c->r[31] = 0x088FCD64u; f_08861674(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x0890CC44; above its floor 0x0890CC04; landing the state (+7) on, three 0x0887E3E0
 * dusts, 0x0886E3CC (.., 16) for itself and its owner from the 0x08A58184 pair, grounded,
 * 0x092E124B / +822 0x1C (12 for +194 2), 0x0886B68C (the 0x08A583F8 entry by +194; set gives the
 * big shake 0x30/0x20 unless +194 2) and move 12. */
SFA_FUNC(0890B204, land_dust_shake) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0890B224u; f_0890CC44(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0890B240u; f_0890CC04(c); goto done; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x60; c->r[6] = 0x24; c->r[31] = 0x0890B260u; f_0887E3E0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x80; c->r[6] = 0x10; c->r[31] = 0x0890B270u; f_0887E3E0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x40; c->r[6] = 0x10; c->r[31] = 0x0890B280u; f_0887E3E0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[17] = 0x08A58184u;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 0x10; c->r[31] = 0x0890B2A0u; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 0x10; c->r[31] = 0x0890B2C0u; f_0886E3CC(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    c->r[19] = 0x092E1228u;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = 0x1C;
    *B(c->r[19] + 35) = (uint8_t)c->r[5];
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[18] = 2;
    c->r[17] = c->r[16] + 0x334;
    ARG(0) = 0x08A583F8u;
    if (c->r[6] == c->r[18]) c->r[5] = 0xC;
    *B(c->r[17] + 2) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[5] += c->r[5];
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = *H(ARG(0));
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0890B330u; f_0886B68C(c);
    {
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            int two = ARG(0) == c->r[18];
            ARG(0) = c->r[16];
            if (!two) {
                ARG(0) = 0x30;
                *B(c->r[17] + 2) = (uint8_t)ARG(0);
                ARG(0) = 0x20;
                *B(c->r[19] + 35) = (uint8_t)ARG(0);
                ARG(0) = c->r[16];
            }
        }
    }
    c->r[5] = 0xC; c->r[31] = 0x0890B360u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): +197 2, +235 set, 0x0892DC70 and its +820..+822 from +194/+192/+193; by +752 bits 1/0
 * a dash (airborne, +197 1, x 2 forward with move 0x12 or back with 0x13); else the special move
 * +622 (+192 + +194 * 2, +6 with +193) with 0x0887C408 (+2, the 0x08A6AAC8 entry by the 0x08A6BB74
 * table), move +622 + 0x2A (+622 then 60) and 0x0886E3CC (6, 0x2C). */
SFA_FUNC(0892D84C, special_or_dash) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 197) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892D878u; f_0892DC70(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 192);
    *B(c->r[5] + 1) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    *B(c->r[5] + 2) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 192);
    if (ARG(0) != 0) {
        c->r[5] = *H(c->r[16] + 752);
        c->r[6] = c->r[5] & 2;
        c->r[5] &= 1;
        if (c->r[6] != 0) {
            *B(c->r[16] + 73) = (uint8_t)c->r[17];
            *B(c->r[16] + 197) = (uint8_t)c->r[17];
            ARG(0) = 0x20000;
            *W(c->r[16] + 96) = ARG(0);
            *W(c->r[16] + 104) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x12; c->r[31] = 0x0892D96Cu; f_088616EC(c);
            goto done;
        }
        if (c->r[5] != 0) {
            *B(c->r[16] + 73) = (uint8_t)c->r[17];
            *B(c->r[16] + 197) = (uint8_t)c->r[17];
            ARG(0) = 0xFFFE0000u;
            *W(c->r[16] + 96) = ARG(0);
            *W(c->r[16] + 104) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x13; c->r[31] = 0x0892D99Cu; f_088616EC(c);
            goto done;
        }
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 193);
    c->r[5] <<= 1;
    c->r[5] = ARG(0) + c->r[5];
    ARG(0) = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    *B(c->r[16] + 622) = (uint8_t)c->r[5];
    if (c->r[6] != 0) ARG(0) = (uint32_t)((int32_t)((ARG(0) + 6) << 24) >> 24);
    c->r[5] = 0x08A6BB74u;
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[6] = 0x08A6AAC8u;
    ARG(0) += ARG(0);
    c->r[5] = *B(c->r[16] + 2);
    ARG(0) += c->r[6];
    c->r[6] = *H(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x0892D8FCu; f_0887C408(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 622);
    c->r[5] = 0x3C;
    ARG(0) = (uint32_t)((int32_t)((ARG(0) + 0x2A) << 24) >> 24);
    ARG(0) <<= 24;
    *B(c->r[16] + 622) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0892D928u; f_088616EC(c);
    ARG(0) = c->r[16];
    c->r[5] = 6; c->r[6] = 0x2C; c->r[31] = 0x0892D938u; f_0886E3CC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x0894C1E4; with +75 negative airborne and turned round, then by its input (+824, or
 * 0x0894C268 with +373 set): bit 9 clear a homing leap to its owner (state + 3, x (owner - x) / 26,
 * facing by its sign, y 10 falling 0x6000, move 0x62); else (none or bit 7 facing 1, bit 9 facing
 * 0) the state on, x 9 by facing, y 10 falling 0x6000 and move 0x60; else 0x08861848. */
SFA_FUNC(0894BA34, leap_to_owner) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[19] = *W(c->r[16] + 92); c->r[31] = 0x0894BA58u; f_0894C1E4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x0894BA6Cu; f_08861848(c); goto done; }
    ARG(0) = *B(c->r[16] + 11);
    c->r[5] = 1;
    *B(c->r[16] + 73) = (uint8_t)c->r[5];
    ARG(0) ^= 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    c->r[17] = 0xFFFFA000u;
    c->r[18] = 0xA0000;
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 824) & 0xFFFF;
        ARG(0) = *B(c->r[16] + 7);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0894BAACu; f_0894C268(c);
        c->r[5] = c->r[2];
        ARG(0) = *B(c->r[16] + 7);
    }
    c->r[6] = c->r[5] & 0x80;
    if (c->r[5] != 0) {
        c->r[5] &= 0x200;
        if (c->r[6] != 0) {
            c->r[5] = 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        } else if (c->r[5] != 0) {
            *B(c->r[16] + 11) = 0;
        } else {
            ARG(0) += 3;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 824) = 0;
            ARG(0) = *W(c->r[19] + 16);
            c->r[5] = *W(c->r[16] + 16);
            c->r[6] = 0x1A;
            ARG(0) -= c->r[5];
            DIV(c, ARG(0), c->r[6]);
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 100) = c->r[18];
            *W(c->r[16] + 108) = c->r[17];
            ARG(0) = c->lo;
            *W(c->r[16] + 96) = ARG(0);
            if ((int32_t)ARG(0) >= 0) { ARG(0) = 1; *B(c->r[16] + 11) = (uint8_t)ARG(0); }
            else *B(c->r[16] + 11) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x62; c->r[31] = 0x0894BB30u; f_088616EC(c);
            goto done;
        }
    }
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 824) = 0;
    ARG(0) = ARG(0) != 0 ? 0xFFF70000u : 0x90000;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = c->r[18];
    *W(c->r[16] + 108) = c->r[17];
    ARG(0) = c->r[16];
    c->r[5] = 0x60; c->r[31] = 0x0894BB8Cu; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): the command checks in order, each handler ending the frame when it takes it:
 * 0x0886A1E4 / 0x08953A14, then the input slots (+848..+912) with 0x08868A34 / 0x08867708 and their
 * handlers, then 0x0886A264 / 0x08953660 and 0x0886A2D8 / 0x08953968. */
SFA_FUNC(08953284, command_checks) {
    static void (*const chk[10])(Cpu *) = {
        f_0886A1E4, f_08868A34, f_08867708, f_08868A34, f_08868A34,
        f_08867708, f_08867708, f_08867708, f_08867708, f_08867708 };
    static void (*const hdl[10])(Cpu *) = {
        f_08953A14, f_089535D8, f_089534C8, f_08953460, f_089537A8,
        f_08953564, f_08953AEC, f_08953890, f_0895381C, f_089538FC };
    static const uint16_t arg6[10] = { 0, 0x27, 0x1C, 0x26, 0x28, 1, 6, 0xB, 0xB, 8 };
    static const uint16_t next[10] = { 0x360, 0x368, 0x350, 0x370, 0x358, 0x380, 0x388, 0x378, 0x390, 0 };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    for (uint32_t i = 0; i < 10; i++) {
        uint32_t ra = 0x08953298u + 0x28 * i;
        if (i) { ARG(0) = c->r[16]; c->r[6] = arg6[i]; }
        c->r[31] = ra; chk[i](c);
        int hit = c->r[2] != 0;
        if (next[i]) c->r[5] = c->r[16] + next[i];
        if (hit) {
            ARG(0) = c->r[16]; c->r[31] = ra + 0x10; hdl[i](c);
            if (c->r[2] != 0) goto done;
            if (next[i]) c->r[5] = c->r[16] + next[i];
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08953420u; f_0886A264(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08953430u; f_08953660(c);
        if (c->r[2] != 0) goto done;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08953440u; f_0886A2D8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08953450u; f_08953968(c); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): at +823 0x2F +237 from +81 (1, or -1 clear) and 0x0887FD2C (-2, 0x5C); the +823 count
 * and at its end +237 cleared and +573 from the 0x08A83148 table (by +194, or 3 with +81 set after
 * 0x0886E294); then with +75 negative: +194 2 a hop (state on, airborne, y 11 falling 0xE000, x 4
 * back by facing stepping 0x500, move 0x2C), else 0x0886469C; with +75 not negative 0x08954750 on
 * +77, 0x08956840 unless rising, and 0x08861848. */
SFA_FUNC(08954488, recover_or_hop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[16] + 0x334;
    ARG(0) = (uint32_t)S8(c->r[17] + 3);
    c->r[5] = 0x2F;
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        int clear = ARG(0) == 0;
        ARG(0) = 0xFFFFFFFFu;
        if (clear) *B(c->r[16] + 237) = (uint8_t)ARG(0);
        else { ARG(0) = 1; *B(c->r[16] + 237) = (uint8_t)ARG(0); }
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFFEu; c->r[6] = 0x5C; c->r[31] = 0x089544DCu; f_0887FD2C(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 3);
    }
    {
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (!zero) {
            c->r[5] = ARG(0) << 24;
            *B(c->r[17] + 3) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 24);
            if (ARG(0) != 0) goto done;
            *B(c->r[16] + 237) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x08954508u; f_0886E294(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 81);
            ARG(0) = 3;
            if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A83148u;
            ARG(0) += c->r[5];
            ARG(0) = *B(ARG(0));
            *B(c->r[16] + 573) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x08954550u; f_08954750(c);
        }
        ARG(0) = *W(c->r[16] + 96);
        if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; c->r[31] = 0x08954564u; f_08956840(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x0895456Cu; f_08861848(c);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 2;
    if (ARG(0) != c->r[5]) { ARG(0) = c->r[16]; c->r[31] = 0x08954588u; f_0886469C(c); goto done; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 1;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = (uint8_t)c->r[5];
    ARG(0) = 0xB0000;
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = 0xFFFF2000u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = ARG(0);
    if (c->r[5] != 0) { ARG(0) = 0x40000; c->r[5] = 0xFFFFFB00u; }
    else { ARG(0) = 0xFFFC0000u; c->r[5] = 0x500; }
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 104) = c->r[5];
    *H(c->r[16] + 82) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x2C; c->r[31] = 0x089545F0u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
