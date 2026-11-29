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
void f_08821330(Cpu *c); void f_088356E8(Cpu *c); void f_0883D80C(Cpu *c); void f_0883DB08(Cpu *c);
void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08877258(Cpu *c);
void f_0887C4CC(Cpu *c); void f_0887DF88(Cpu *c); void f_088D3A30(Cpu *c); void f_0894C1E4(Cpu *c);
void f_0894C218(Cpu *c); void f_0894C268(Cpu *c); void f_0895B9B8(Cpu *c); void f_0898DBF4(Cpu *c);

/* (a): 0x0894C1E4; on the ground 0x08861848; else step +7 by 3 and the pick (+824 on the ground,
 * 0x0894C268 with no 0x08877258 target, else 0x200/0x100/0x80 by the 0x08821330 distance) through
 * 0x0894C218 to the 0x08A79214 row by +194 and its 0/1/2 kind: +96/+104 (negated unless +11),
 * +100, +108, +198 on, +824 cleared and 0x088616EC with the +198 move. */
SFA_FUNC(0894BC80, jump_arc_pick) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x0894BCA0u; f_0894C1E4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0894BCB4u; f_08861848(c);
        goto out;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) += 3;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[18] = 0x08A79214u;
    if (c->r[5] == 0) {
        ARG(0) = *W(c->r[16] + 824) & 0xFFFF;
    } else {
        c->r[5] = 0x08A78EF0u;
        ARG(0) = c->r[16]; c->r[31] = 0x0894BCF0u; f_08877258(c);
        if (c->r[2] == 0) {
            ARG(0) = c->r[16]; c->r[31] = 0x0894BD00u; f_0894C268(c);
            ARG(0) = c->r[2];
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0894BD10u; f_08821330(c);
            c->r[5] = (uint32_t)S16(c->r[17] + 18);
            c->r[6] = (uint32_t)S16(c->r[2] + 18);
            c->r[17] = (uint32_t)(int32_t)(int16_t)(c->r[5] - c->r[6]);
            c->r[5] = (int32_t)c->r[17] < 256;
            ARG(0) = 0x200;
            if (c->r[5] != 0) {
                ARG(0) = 0x80;
                c->r[5] = (int32_t)c->r[17] < 128;
                if (c->r[5] == 0) ARG(0) = 0x100;
            }
        }
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0894BD4Cu; f_0894C218(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = c->r[2];
    ARG(0) = 0;
    c->r[7] = c->r[6] & 0x200;
    c->r[5] <<= 4;
    if (c->r[7] == 0) {
        ARG(0) = 1;
        c->r[6] &= 0x80;
        if (c->r[6] != 0) ARG(0) = 2;
    }
    c->r[6] = ((uint32_t)(int32_t)(int16_t)(c->r[5] + (ARG(0) << 2)) << 2) + c->r[18];
    c->r[8] = *B(c->r[16] + 11);
    c->r[7] = *W(c->r[6]);
    if (c->r[8] == 0) {
        c->r[7] = 0 - c->r[7];
        *W(c->r[16] + 96) = c->r[7];
        c->r[7] = 0 - *W(c->r[6] + 4);
        *W(c->r[16] + 104) = c->r[7];
    } else {
        *W(c->r[16] + 96) = c->r[7];
        c->r[7] = *W(c->r[6] + 4);
        *W(c->r[16] + 104) = c->r[7];
    }
    c->r[7] = *W(c->r[6] + 8);
    c->r[8] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 198);
    *W(c->r[16] + 100) = c->r[7];
    c->r[5] += ARG(0);
    c->r[6] = *W(c->r[6] + 12);
    c->r[5] = (uint32_t)((int32_t)((c->r[5] + 0xC) << 16) >> 16);
    *W(c->r[16] + 108) = c->r[6];
    ARG(0) += 1;
    *B(c->r[16] + 198) = (uint8_t)ARG(0);
    *W(c->r[16] + 824) = 0;
    ARG(0) = (c->r[5] << 2) + c->r[18];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[8]) & 0xFFFF; c->r[31] = 0x0894BE10u; f_088616EC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* One 0895BD3C slot: with its first byte (t0) set it is taken over the best (a3, its byte a2)
 * when there is none or the best's +2 half is below its own. */
static void best_slot(Cpu *c, uint32_t p) {
    if (c->r[8] == 0) return;
    int none = c->r[6] == 0;
    c->r[8] = c->r[7] + 2;
    if (!none) {
        c->r[9] = p + 2;
        c->r[8] = *H(c->r[8]);
        c->r[9] = *H(c->r[9]);
        c->r[8] = (int32_t)c->r[8] < (int32_t)c->r[9];
        if (c->r[8] == 0) return;
    }
    c->r[7] = p;
    c->r[6] = *B(c->r[7]);
}

/* (a, with owner +88 o): +1 cleared; unless a's +3 is o's +338 (then +4 on), and with 0x092E1228's
 * +36 clear, the best of o's four slots (from 0x378 then 0x3A0/0x3A8/0x3B0, or with +78 from
 * 0x380 then 0x3B8/0x3C0/0x3C8) to 0x0895B9B8 (a, slot). */
SFA_FUNC(0895BD3C, best_slot_pick) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    *B(ARG(0) + 1) = 0;
    c->r[6] = *B(ARG(0) + 3);
    c->r[7] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[31];
    {
        int other = c->r[6] != c->r[7];
        c->r[6] = 0x092E0000u;
        if (other) {
            c->r[5] = *B(ARG(0) + 4) + 1;
            *B(ARG(0) + 4) = (uint8_t)c->r[5];
            goto out;
        }
    }
    c->r[6] = (uint32_t)S8(0x092E1228u + 36);
    if (c->r[6] != 0) goto out;
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    {
        static const uint16_t slots[2][4] = { { 0x378, 0x3A0, 0x3A8, 0x3B0 }, { 0x380, 0x3B8, 0x3C0, 0x3C8 } };
        const uint16_t *s = slots[c->r[6] != 0];
        c->r[7] = c->r[5] + s[0];
        for (int i = 1; i < 4; i++) {
            c->r[8] = *B(c->r[5] + s[i]);
            if (i == 1) c->r[6] = *B(c->r[7]);
            best_slot(c, c->r[5] + s[i]);
        }
    }
    if (c->r[6] == 0) goto out;
    c->r[5] = c->r[7]; c->r[31] = 0x0895BEC8u; f_0895B9B8(c);
out:
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a, with owner +88 o): +4 on, 0x0898DBF4, +12/+13 cleared, the 0x08A95354 speeds by +0x78 bits
 * 4..6 to +96/+104/+100/+108, +22 o's +132 plus the 0x08A953D4 row's +2, +18 o's +18 plus the row
 * (- 0x18 with +11, else 0x18 - it with +96/+104 negated), then 0x0887DF88 with +9 1 (0x16)
 * below o's +132 or 2 (0x15). */
SFA_FUNC(0898D86C, child_drop_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0898D898u; f_0898DBF4(c);
    *B(c->r[16] + 13) = 0;
    *B(c->r[16] + 12) = 0;
    ARG(0) = c->r[16] + 0x78;
    c->r[6] = 0x08A95354u;
    {
        static const uint8_t to[4] = { 96, 104, 100, 108 };
        for (int i = 0; i < 4; i++) {
            c->r[5] = ((uint32_t)S16(ARG(0)) & 0x70) + c->r[6];
            c->r[5] = *W(c->r[5] + 4 * i);
            *W(c->r[16] + to[i]) = c->r[5];
        }
    }
    c->r[5] = (uint32_t)S16(ARG(0));
    c->r[6] = 0x08A953D4u;
    c->r[5] = (uint32_t)S16(c->r[5] + c->r[5] + c->r[6] + 2);
    c->r[7] = (uint32_t)S16(c->r[17] + 132);
    c->r[8] = *B(c->r[16] + 11);
    c->r[5] += c->r[7];
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0));
    ARG(0) = (uint32_t)S16(ARG(0) + ARG(0) + c->r[6]);
    if (c->r[8] != 0) {
        ARG(0) = (uint32_t)((int32_t)((ARG(0) + 0xFFFFFFE8u) << 16) >> 16);
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        ARG(0) += c->r[5];
    } else {
        c->r[5] = 0x18;
        c->r[6] = *W(c->r[16] + 96);
        ARG(0) = c->r[5] - ARG(0);
        c->r[5] = *W(c->r[16] + 104);
        c->r[6] = 0 - c->r[6];
        *W(c->r[16] + 96) = c->r[6];
        c->r[5] = 0 - c->r[5];
        *W(c->r[16] + 104) = c->r[5];
        ARG(0) = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        ARG(0) += c->r[5];
    }
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = 1;
        *B(c->r[16] + 9) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x16; c->r[31] = 0x0898D9CCu; f_0887DF88(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 9) = 2;
        ARG(0) = c->r[16];
        c->r[5] = 0x15; c->r[31] = 0x0898D9E4u; f_0887DF88(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a): 0x08861848; a +76 cue (1 0x088D3A30 -0x3E/0x50, 2 -0x4E/0x4E) cleared; the +77 drift (bit
 * 7 flips +11 first): 1 the 0x37000/-0x5000 start (+77 2), 2 and 5 a step (+20 by +100, +100 by
 * +108; x 1 or -11), 3 x 1, 4 the 0x70000/-0x10000 start (+77 5), with +18 moved by x (negated
 * unless +11); in the air 0x0886163C (0x30) and +7 on. */
SFA_FUNC(0899DF78, drift_cue_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0; c->r[31] = 0x0899DF94u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 1;
    if (ARG(0) != 0) {
        int one = ARG(0) == c->r[5];
        c->r[5] = 2;
        if (one) {
            ARG(0) = c->r[16];
            c->r[5] = 0xFFFFFFC2u;
            c->r[6] = 0x50; c->r[31] = 0x0899DFB8u; f_088D3A30(c);
        } else {
            int two = ARG(0) == c->r[5];
            ARG(0) = c->r[16];
            if (two) {
                c->r[5] = 0xFFFFFFB2u;
                c->r[6] = 0x4E; c->r[31] = 0x0899DFD8u; f_088D3A30(c);
            }
        }
        *B(c->r[16] + 76) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = ARG(0) & 0x80;
    if (ARG(0) == 0) goto air;
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 11) ^ 1;
        c->r[6] = ARG(0) & 0xF;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 77) = (uint8_t)c->r[6];
        ARG(0) &= 0xF;
    }
    {
        int zero = ARG(0) == 0;
        ARG(0) -= 1;
        if (zero) goto air;
    }
    c->r[5] = ARG(0) < 5u;
    if (c->r[5] != 0) {
        switch (ARG(0)) {
        case 0:
            c->r[1] = 4;
            ARG(0) = 2;
            *B(c->r[16] + 77) = 2;
            ARG(0) = 0x37000;
            c->r[5] = 0xFFFFB000u;
            *W(c->r[16] + 100) = ARG(0);
            *W(c->r[16] + 108) = c->r[5];
            break;
        case 1:
        case 4:
            c->r[1] = ARG(0) == 1 ? 2 : 4;
            c->r[17] = ARG(0) == 1 ? 1 : 0xFFFFFFF5u;
            ARG(0) = *W(c->r[16] + 20);
            c->r[5] = *W(c->r[16] + 100);
            c->r[6] = *W(c->r[16] + 108);
            *W(c->r[16] + 20) = ARG(0) + c->r[5];
            ARG(0) = c->r[5] + c->r[6];
            *W(c->r[16] + 100) = ARG(0);
            break;
        case 2:
            c->r[1] = 3;
            c->r[17] = 1;
            break;
        default:
            c->r[1] = 4;
            ARG(0) = 5;
            *B(c->r[16] + 77) = 5;
            ARG(0) = 0x70000;
            *W(c->r[16] + 100) = ARG(0);
            ARG(0) = 0xFFFF0000u;
            *W(c->r[16] + 108) = ARG(0);
            break;
        }
    }
    ARG(0) = *B(c->r[16] + 11);
    {
        int right = ARG(0) != 0;
        ARG(0) = 0 - c->r[17];
        if (!right) c->r[17] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 18) + c->r[17];
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
air:
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    {
        int ground = (int32_t)ARG(0) >= 0;
        ARG(0) = c->r[16];
        if (ground) goto out;
    }
    c->r[5] = 0x30; c->r[31] = 0x0899E0FCu; f_0886163C(c);
    ARG(0) = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The 0883550C cue: 0x0887C4CC (6, 0x38, 0xC0). */
static void cursor_cue(Cpu *c, uint32_t ra) {
    ARG(0) = 6;
    c->r[5] = 0x38;
    c->r[6] = 0xC0; c->r[31] = ra; f_0887C4CC(c);
}

/* The 0883550C held-direction repeat: 0x08B01F4E counted down, at -1 back to 6 and the cue.
 * Returns nonzero when it fired. */
static int cursor_repeat(Cpu *c, uint32_t ra) {
    ARG(0) = 0x08B00000u;
    c->r[5] = (uint32_t)S16(ARG(0) + 8014) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 8014) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    int wait = (int32_t)c->r[5] >= 0;
    c->r[5] = 6;
    if (wait) return 0;
    *H(ARG(0) + 8014) = 6;
    cursor_cue(c, ra);
    return 1;
}

/* (pad, cursor): the pad copied to the stack, the count from the 0x08A0F900 half by 0x088356E8
 * (less 5); a press of up/down (bits 3/2) moves the cursor with wrap (0x08B01F4E 0x14 and the
 * cue), a hold of them repeats through cursor_repeat. Returns the cursor. */
SFA_FUNC(0883550C, cursor_wrap_move) {
    c->r[29] -= 0x80;
    {
        uint32_t w[11];
        for (int i = 0; i < 11; i++) w[i] = *W(ARG(0) + 4 * i);
        *W(c->r[29] + 108) = c->r[17];
        c->r[17] = c->r[5] & 0xFF;
        for (int i = 0; i < 11; i++) *W(c->r[29] + 60 + 4 * i) = w[i];
        c->r[6] = w[9];
        c->r[7] = w[7];
        c->r[5] = w[8];
        ARG(0) = w[10];
    }
    *W(c->r[29] + 104) = c->r[16];
    *W(c->r[29] + 112) = c->r[31];
    c->r[31] = 0x0883557Cu; f_088356E8(c);
    c->r[5] = 0x08A0F900u;
    ARG(0) = c->r[2] + c->r[2] + c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = *W(c->r[29] + 72);
    c->r[5] += 0xFFFFFFFBu;
    c->r[16] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[5] = ARG(0) & 0x8;
    if (c->r[5] != 0) {
        ARG(0) = 0x14;
        c->r[5] = 0x08B00000u;
        *H(c->r[5] + 8014) = 0x14;
        cursor_cue(c, 0x088355C4u);
        c->r[17] = (c->r[17] != 0 ? c->r[17] - 1 : c->r[16] - 1) & 0xFF;
        goto out;
    }
    ARG(0) &= 0x4;
    {
        int none = ARG(0) == 0;
        ARG(0) = 0x14;
        if (!none) {
            c->r[5] = 0x08B00000u;
            *H(c->r[5] + 8014) = 0x14;
            cursor_cue(c, 0x08835608u);
            c->r[17] = (c->r[17] + 1) & 0xFF;
            if (c->r[17] == c->r[16]) c->r[17] = 0;
            goto out;
        }
    }
    ARG(0) = *W(c->r[29] + 64);
    c->r[5] = ARG(0) & 0x8;
    ARG(0) &= 0x4;
    if (c->r[5] != 0) {
        if (cursor_repeat(c, 0x08835664u))
            c->r[17] = (c->r[17] != 0 ? c->r[17] - 1 : c->r[16] - 1) & 0xFF;
        goto out;
    }
    {
        int none = ARG(0) == 0;
        ARG(0) = 0x08B00000u;
        if (none) goto out;
    }
    if (cursor_repeat(c, 0x088356BCu)) {
        c->r[17] = (c->r[17] + 1) & 0xFF;
        if (c->r[17] == c->r[16]) c->r[17] = 0;
    }
out:
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29] + 104);
    c->r[17] = *W(c->r[29] + 108);
    c->r[31] = *W(c->r[29] + 112);
    c->r[29] += 0x80;
}

/* (a): the pad copied to the stack; 0x0883DB08 (pad, +5, 6) moves +5; the four 0x354-byte
 * records picked by the 0x08A12388 row at +5 (from 0x09517E38) copied to 0x09524AF0; a confirm
 * with 0x09524AF0 set and its +58 clear 0x0887C4CC (0x39), 0x0883D80C and +1 6, a cancel
 * 0x0887C4CC (0x2F) and +1 5. */
SFA_FUNC(0883D600, record_pick_copy) {
    c->r[29] -= 0x50;
    *W(c->r[29] + 60) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(0x08E75910u + 53);
    c->r[5] = 0x08E70000u;
    c->r[6] = ARG(0) & 1;
    *W(c->r[29] + 64) = c->r[17];
    c->r[17] = 0x09520000u;
    ARG(0) = c->r[6] != 0 ? 0x08E75BA0u : 0x08E75BCCu;
    *W(c->r[29] + 68) = c->r[18];
    *W(c->r[29] + 72) = c->r[31];
    c->r[18] = 0x09524AF0u;
    {
        uint32_t w[11];
        for (int i = 0; i < 11; i++) w[i] = *W(ARG(0) + 4 * i);
        for (int i = 0; i < 11; i++) *W(c->r[29] + 16 + 4 * i) = w[i];
        c->r[7] = w[8];
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 5);
    ARG(0) = c->r[29] + 0x10;
    c->r[6] = 6; c->r[31] = 0x0883D6ACu; f_0883DB08(c);
    *B(c->r[16] + 5) = (uint8_t)c->r[2];
    c->r[7] = 0x08A12388u;
    c->r[8] = 0x09517E38u;
    c->r[5] = 0;
    ARG(0) = *W(c->r[29] + 28);
    c->r[6] = c->r[18];
    for (;;) {
        c->r[9] = (uint32_t)S8(((uint32_t)S8(c->r[16] + 5) << 2) + c->r[5] + c->r[7]);
        c->r[10] = 0x354;
        {
            int64_t m = (int64_t)(int32_t)c->r[9] * (int32_t)c->r[10];
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        }
        c->r[9] = c->lo + c->r[8];
        for (uint32_t k = 0; k < 0x354; k += 4) *W(c->r[6] + k) = *W(c->r[9] + k);
        c->r[10] = 0x350;
        c->r[11] = 0;
        c->r[12] = c->r[6] + 0x350;
        c->r[2] = c->r[9] + 0x350;
        c->r[3] = *W(c->r[2]);
        c->r[5] += 1;
        c->r[9] = (int32_t)c->r[5] < 4;
        c->r[6] += 0x354;
        if (c->r[9] == 0) break;
    }
    c->r[5] = ARG(0) & 0x80;
    ARG(0) &= 0x100;
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 19184);
        if (ARG(0) == 0) goto out;
        ARG(0) = (uint32_t)S8(c->r[18] + 58);
        {
            int set = ARG(0) != 0;
            ARG(0) = 0;
            if (set) goto out;
        }
        c->r[5] = 0x39;
        c->r[6] = 0xC0; c->r[31] = 0x0883D770u; f_0887C4CC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0883D778u; f_0883D80C(c);
        ARG(0) = 6;
        *B(c->r[16] + 1) = 6;
        goto out;
    }
    {
        int none = ARG(0) == 0;
        ARG(0) = 0;
        if (none) goto out;
    }
    c->r[5] = 0x2F;
    c->r[6] = 0xC0; c->r[31] = 0x0883D798u; f_0887C4CC(c);
    ARG(0) = 5;
    *B(c->r[16] + 1) = 5;
out:
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}
