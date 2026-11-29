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
void f_08821330(Cpu *c); void f_08821424(Cpu *c); void f_0882196C(Cpu *c); void f_088219B0(Cpu *c);
void f_088371F8(Cpu *c); void f_088397B0(Cpu *c); void f_0883B3F4(Cpu *c); void f_0883B448(Cpu *c);
void f_0883B498(Cpu *c); void f_0883B4F0(Cpu *c); void f_0886163C(Cpu *c); void f_08861674(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_088632C4(Cpu *c); void f_08863A9C(Cpu *c);
void f_0886469C(Cpu *c); void f_08864888(Cpu *c); void f_0886AE04(Cpu *c); void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c); void f_0886DC3C(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886E3CC(Cpu *c);
void f_0887684C(Cpu *c); void f_088768F0(Cpu *c); void f_088769D8(Cpu *c); void f_08879C00(Cpu *c);
void f_0887A10C(Cpu *c); void f_0887C4CC(Cpu *c); void f_088D2D94(Cpu *c); void f_088D2E28(Cpu *c);
void f_088D3BEC(Cpu *c); void f_088D3DD8(Cpu *c); void f_088D3EC0(Cpu *c); void f_088FC7C8(Cpu *c);
void f_0893C9A4(Cpu *c); void f_0893CBDC(Cpu *c); void f_089408D0(Cpu *c); void f_08940910(Cpu *c);
void f_08947BD0(Cpu *c); void f_0894CFA0(Cpu *c); void f_0894CFD8(Cpu *c); void f_089524C4(Cpu *c);
void f_08956840(Cpu *c); void f_08956880(Cpu *c); void f_08977BF8(Cpu *c); void f_089AFC08(Cpu *c);
void f_089C5B08(Cpu *c); void f_089E0B64(Cpu *c); void f_089E0CA4(Cpu *c); void f_089E0CAC(Cpu *c);
void f_089E0CC4(Cpu *c); void f_089E0CCC(Cpu *c); void f_089E0CD4(Cpu *c); void f_089E0CDC(Cpu *c);
void f_089E0CE4(Cpu *c); void f_089E0CEC(Cpu *c); void f_089E0CF4(Cpu *c); void f_089E0D4C(Cpu *c);
void f_089E0DBC(Cpu *c);

/* (): the 0x08E75FA8 scene: its camera (0x089E0CCC/0x089E0CD4) and each of its 8 models present
 * drawn (0x089E0CDC, 0x089E0CC4, 0x089E0CA4 0x810, 0x089E0CAC, 0x089E0CE4, position, rotation,
 * scale, 0x089E0CF4, 0x089E0D4C); then 0x089E0DBC (count) and 0x089E0B64 (0x08AD9258 words). */
SFA_FUNC(08805ECC, draw_scene_models) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[17] = 0x08E75FA8u; c->r[31] = 0x08805EF0u; f_089E0CC4(c);
    c->f[12] = *W(c->r[17] + 36);
    c->f[13] = *W(c->r[17] + 40);
    c->f[14] = *W(c->r[17] + 44);
    ARG(0) = 0; c->r[31] = 0x08805F04u; f_089E0CCC(c);
    c->r[5] = *W(c->r[17] + 72);
    c->r[6] = *W(c->r[17] + 76);
    c->r[7] = *W(c->r[17] + 80);
    ARG(0) = 0; c->r[31] = 0x08805F18u; f_089E0CD4(c);
    c->r[19] = 0;
    c->r[18] = 0;
    do {
        c->r[16] = *W(c->r[17] + 96);
        ARG(0) = *W(c->r[16]);
        if (ARG(0) != 0) {
            ARG(0) = 0; c->r[31] = 0x08805F38u; f_089E0CDC(c);
            c->r[31] = 0x08805F40u; f_089E0CC4(c);
            ARG(0) = 0x810; c->r[31] = 0x08805F48u; f_089E0CA4(c);
            c->r[5] = *W(c->r[16] + 4);
            ARG(0) = 0xFFFFFFFFu; c->r[31] = 0x08805F54u; f_089E0CAC(c);
            ARG(0) = c->r[16] + 0x48; c->r[31] = 0x08805F5Cu; f_089E0CE4(c);
            c->f[12] = *W(c->r[16] + 12);
            c->f[13] = *W(c->r[16] + 16);
            c->f[14] = *W(c->r[16] + 20);
            ARG(0) = 0; c->r[31] = 0x08805F70u; f_089E0CCC(c);
            c->r[5] = *W(c->r[16] + 48);
            c->r[6] = *W(c->r[16] + 52);
            c->r[7] = *W(c->r[16] + 56);
            ARG(0) = 0; c->r[31] = 0x08805F84u; f_089E0CD4(c);
            c->f[12] = *W(c->r[16] + 36);
            c->f[13] = *W(c->r[16] + 40);
            c->f[14] = *W(c->r[16] + 44);
            ARG(0) = 0; c->r[31] = 0x08805F98u; f_089E0CEC(c);
            ARG(0) = *W(c->r[16] + 88); c->r[31] = 0x08805FA0u; f_089E0CF4(c);
            ARG(0) = *W(c->r[16] + 92); c->r[31] = 0x08805FA8u; f_089E0D4C(c);
            c->r[19] += 1;
        }
        c->r[18] += 1;
        ARG(0) = (int32_t)c->r[18] < 8;
        c->r[17] += 4;
    } while (ARG(0) != 0);
    ARG(0) = c->r[19]; c->r[31] = 0x08805FC4u; f_089E0DBC(c);
    c->r[5] = 0x08AD9258u;
    ARG(0) = *W(0x08AD9258u);
    c->r[6] = *W(c->r[5] + 8);
    c->r[5] = *W(c->r[5] + 4); c->r[31] = 0x08805FDCu; f_089E0B64(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): its +16 wait; at the end 0x0887C4CC (0, 0x3D, 0xC0) and with 0x08B01F60 set 0x0883B3F4,
 * +16 30 and the step (+8) on; else 0x088397B0 for the side by +53 bit 0 into 0x08B01F61: set
 * 0x0883B448 with +16 30 and step 4, -1 by 0x09517DFC 0x0883B498 or 0x0883B4F0 and step 5. */
SFA_FUNC(0883A8F4, wait_side_b3f4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 16) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 16) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    {
        int wait = ARG(0) != 0;
        ARG(0) = 0;
        if (wait) goto done;
    }
    c->r[5] = 0x3D; c->r[6] = 0xC0; c->r[31] = 0x0883A930u; f_0887C4CC(c);
    c->r[17] = 0x08B00000u;
    ARG(0) = (uint32_t)S8(c->r[17] + 8032);
    if (ARG(0) != 0) {
        c->r[31] = 0x0883A948u; f_0883B3F4(c);
        ARG(0) = *H(c->r[16] + 8);
        c->r[5] = 0x1E;
        *H(c->r[16] + 16) = (uint16_t)c->r[5];
        ARG(0) += 1;
        *H(c->r[16] + 8) = (uint16_t)ARG(0);
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 53) & 1;
    ARG(0) = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
    c->r[31] = 0x0883A984u; f_088397B0(c);
    ARG(0) = c->r[17] + 0x1F60;
    *B(ARG(0) + 1) = (uint8_t)c->r[2];
    ARG(0) = (uint32_t)S8(ARG(0) + 1);
    c->r[5] = 0xFFFFFFFFu;
    {
        int none = ARG(0) == c->r[5];
        ARG(0) = 0x09510000u;
        if (!none) {
            c->r[31] = 0x0883A9A4u; f_0883B448(c);
            ARG(0) = 0x1E;
            c->r[5] = 4;
            *H(c->r[16] + 16) = (uint16_t)ARG(0);
            *H(c->r[16] + 8) = (uint16_t)c->r[5];
            goto done;
        }
    }
    ARG(0) = (uint32_t)S8(0x09517A78u + 900);
    if (ARG(0) == 0) { c->r[31] = 0x0883A9D0u; f_0883B498(c); }
    else { c->r[31] = 0x0883A9E0u; f_0883B4F0(c); }
    ARG(0) = 5;
    *H(c->r[16] + 8) = (uint16_t)ARG(0);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): unless the round is stopped: first (+6 clear) turned round, 0x088769D8, +82 2 and with
 * +344 bit 7 clear 0x0887684C (+344), then 0x088768F0; later the +82 count and at its end reset to
 * state 1/1/0/0/0 with its speeds reversed and +100 from the 0x08A22138 table by +346, then
 * 0x088768F0; always 0x08821424. */
SFA_FUNC(08876744, turn_then_reset_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 6);
            if (ARG(0) == 0) {
                c->r[5] = *B(c->r[16] + 11);
                ARG(0) += 1;
                *B(c->r[16] + 6) = (uint8_t)ARG(0);
                ARG(0) = c->r[5] ^ 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
                ARG(0) = c->r[16]; c->r[31] = 0x0887679Cu; f_088769D8(c);
                c->r[5] = 2;
                ARG(0) = (uint32_t)S8(c->r[16] + 344);
                *H(c->r[16] + 82) = (uint16_t)c->r[5];
                c->r[5] = ARG(0) & 0x80;
                ARG(0) <<= 24;
                if (c->r[5] == 0) {
                    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 24) & 0xFFFF;
                    ARG(0) = c->r[16]; c->r[31] = 0x088767C4u; f_0887684C(c);
                }
            } else {
                ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
                c->r[5] = ARG(0) << 16;
                *H(c->r[16] + 82) = (uint16_t)ARG(0);
                ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
                int wait = ARG(0) != 0;
                ARG(0) = 1;
                if (!wait) {
                    *B(c->r[16]) = (uint8_t)ARG(0);
                    c->r[5] = *W(c->r[16] + 96);
                    *B(c->r[16] + 4) = (uint8_t)ARG(0);
                    *B(c->r[16] + 5) = 0;
                    *B(c->r[16] + 6) = 0;
                    ARG(0) = *W(c->r[16] + 104);
                    *B(c->r[16] + 7) = 0;
                    c->r[5] = 0 - c->r[5];
                    c->r[6] = (uint32_t)S8(c->r[16] + 346);
                    *W(c->r[16] + 96) = c->r[5];
                    ARG(0) = 0 - ARG(0);
                    *W(c->r[16] + 104) = ARG(0);
                    c->r[5] = 0x08A22138u;
                    ARG(0) = (c->r[6] << 2) + c->r[5];
                    ARG(0) = *W(ARG(0));
                    *W(c->r[16] + 100) = ARG(0);
                }
            }
            ARG(0) = c->r[16]; c->r[31] = 0x08876834u; f_088768F0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0887683Cu; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, script): +490 from the script's half; with the owner's +536 set and its +228 entry in
 * step 1 and +490 below 0x08879C00 (owner's +296) the move is started here (+482 cleared, +483 7,
 * state 1/0/0/0) and the next script address returned; otherwise 0x0887A10C (fighter, script + 2). */
SFA_FUNC(08877928, script_wait_or_a10c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(0) = *W(c->r[17] + 92);
    c->r[6] = (uint32_t)S16(c->r[5]);
    *H(c->r[17] + 490) = (uint16_t)c->r[6];
    c->r[6] = *B(ARG(0) + 536);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5] + 2;
    uint32_t ra = 0x088779F0u;
    if (c->r[6] != 0) {
        c->r[5] = *W(ARG(0) + 228);
        ra = 0x088779D0u;
        if (c->r[5] != 0) {
            c->r[6] = *B(c->r[5] + 4);
            c->r[7] = 1;
            ra = 0x088779B4u;
            if (c->r[6] == c->r[7]) {
                c->r[6] = *W(ARG(0) + 296);
                ARG(0) = c->r[17]; c->r[31] = 0x0887797Cu; f_08879C00(c);
                ARG(0) = (uint32_t)S16(c->r[17] + 490);
                ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[2];
                int start = ARG(0) != 0;
                ARG(0) = 7;
                ra = 0x08877998u;
                if (start) {
                    *B(c->r[17] + 482) = 0;
                    c->r[5] = 1;
                    *B(c->r[17] + 483) = (uint8_t)ARG(0);
                    *B(c->r[17] + 4) = (uint8_t)c->r[5];
                    *B(c->r[17] + 7) = 0;
                    *B(c->r[17] + 6) = 0;
                    *B(c->r[17] + 5) = 0;
                    c->r[2] = c->r[16];
                    goto done;
                }
            }
        }
    }
    ARG(0) = c->r[17];
    c->r[5] = c->r[16]; c->r[31] = ra; f_0887A10C(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): unless the round is stopped or paused: first (+6 set) turned round, +82 2, 0x088769D8 and
 * 0x0887684C with the 0x08A49930 move by +346 (or 0x088768F0 for none); later the +82 count and at
 * its end reset to state 1/1/0/0/0 with x reversed and +100 from the 0x08A4949C table by +346, then
 * 0x088768F0; always 0x08821424. */
SFA_FUNC(088FC270, turn_then_reset_d) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 6);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = 1;
            *B(c->r[16] + 6) = (uint8_t)c->r[5];
            ARG(0) ^= 1;
            c->r[5] = 2;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            ARG(0) = c->r[16]; c->r[31] = 0x088FC2CCu; f_088769D8(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 346);
            c->r[5] = 0x08A49930u;
            ARG(0) += c->r[5];
            ARG(0) = (uint32_t)S8(ARG(0));
            c->r[5] = ARG(0) & 0xFFFF;
            if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FC2F0u; f_0887684C(c); }
            else { ARG(0) = c->r[16]; c->r[31] = 0x088FC300u; f_088768F0(c); }
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int wait = ARG(0) != 0;
            ARG(0) = 1;
            if (!wait) {
                *B(c->r[16]) = (uint8_t)ARG(0);
                c->r[5] = *W(c->r[16] + 96);
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                ARG(0) = (uint32_t)S8(c->r[16] + 346);
                *B(c->r[16] + 7) = 0;
                c->r[5] = 0 - c->r[5];
                *W(c->r[16] + 96) = c->r[5];
                c->r[5] = 0x08A4949Cu;
                ARG(0) = (ARG(0) << 2) + c->r[5];
                ARG(0) = *W(ARG(0));
                *W(c->r[16] + 100) = ARG(0);
            }
            ARG(0) = c->r[16]; c->r[31] = 0x088FC364u; f_088768F0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FC36Cu; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, owner): while the owner's +338 matches +3 and the +82 wait lasts: with the owner's +77 clear
 * +78 cleared; positive it follows the owner (24 back when facing), and when +78 changes 0x0882196C
 * with the table entry before +78, else 0x088219B0 and 0x08821424; otherwise 0x088FC7C8 (obj, owner). */
static void follow_owner_frame(Cpu *c, uint32_t base, void (*fn)(Cpu *), uint32_t tab) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 338);
    c->r[7] = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != c->r[7]) {
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = base + 0x100; fn(c);
        goto done;
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[6] = c->r[5] << 16;
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    {
        int out = (int32_t)c->r[5] < 0;
        c->r[5] = ARG(0);
        if (out) { ARG(0) = c->r[16]; c->r[31] = base + 0xEC; fn(c); goto done; }
    }
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[5] == 0) { *B(c->r[16] + 78) = 0; goto done; }
    {
        int pos = (int32_t)c->r[5] >= 0;
        c->r[5] = ARG(0);
        if (!pos) { ARG(0) = c->r[16]; c->r[31] = base + 0x60; fn(c); goto done; }
    }
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22);
    *B(c->r[16] + 11) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = *B(ARG(0) + 11);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 18) - 24;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    if (c->r[6] != c->r[5]) {
        *B(c->r[16] + 78) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        c->r[5] = tab;
        ARG(0) = (ARG(0) << 2) + c->r[5];
        c->r[5] = *W(ARG(0) - 4);
        ARG(0) = c->r[16]; c->r[31] = base + 0xDC; f_0882196C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = base + 0xAC; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = base + 0xB4; f_08821424(c);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088FC6B8, follow_owner_frame_a) { follow_owner_frame(c, 0x088FC6B8u, f_088FC7C8, 0x08A457A4u); }
SFA_FUNC(089AFAF8, follow_owner_frame_b) { follow_owner_frame(c, 0x089AFAF8u, f_089AFC08, 0x08A9EB2Cu); }

/* (fighter): with +373 clear and +386 not -1, 0x08861674 with move 0x40 (0x43 for +78 set) + +194
 * by the +290 bits: bit 3 as is; bit 2 for +194 2 at most 0x30 above the floor a jump (state
 * 1/0/5/0, 0x0886CA2C (2), move 0x30); bit 0 0x24 (0x2A); then 0x0886CA2C (+194); otherwise
 * 0x0893C9A4. */
SFA_FUNC(0893C88C, pick_move_40) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int other = c->r[5] != 0;
    if (!other) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        c->r[5] = 0xFFFFFFFFu;
        other = ARG(0) == c->r[5];
    }
    if (other) { ARG(0) = c->r[16]; c->r[31] = 0x0893C994u; f_0893C9A4(c); goto done; }
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    c->r[7] = *H(c->r[16] + 290);
    c->r[5] = 0x40;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[6] != 0) c->r[5] = 0x43;
    c->r[8] = c->r[7] & 8;
    {
        int b3 = c->r[8] != 0;
        c->r[8] = c->r[7] & 4;
        if (b3) { c->r[5] += ARG(0); goto pick; }
    }
    {
        int b2 = c->r[8] != 0;
        c->r[7] &= 1;
        if (b2) {
            c->r[6] = 2;
            if (ARG(0) != c->r[6]) { c->r[5] += ARG(0); goto pick; }
            c->r[6] = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
            c->r[7] = ((uint32_t)S16(c->r[16] + 132) + 0x30) & 0xFFFF;
            c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
            int below = c->r[6] != 0;
            c->r[5] += ARG(0);
            if (below) goto pick;
            ARG(0) = 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            ARG(0) = 5;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            *B(c->r[16] + 7) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 2; c->r[31] = 0x0893C930u; f_0886CA2C(c);
            ARG(0) = c->r[16];
            c->r[5] = 0x30; c->r[31] = 0x0893C93Cu; f_08861674(c);
            goto done;
        }
    }
    {
        int b0 = c->r[7] != 0;
        c->r[5] += ARG(0);
        if (b0) {
            c->r[5] = c->r[6] != 0 ? 0x2A : 0x24;
            c->r[5] += ARG(0);
        }
    }
pick:
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0893C970u; f_08861674(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0893C97Cu; f_0886CA2C(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): as 0x0893C88C with moves 0xF (0x15 for +78 set), bit 0 + 0x18 and the jump move
 * +194 + 0x31; otherwise 0x0893CBDC. */
SFA_FUNC(0893CACC, pick_move_f) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int other = c->r[5] != 0;
    if (!other) {
        ARG(0) = (uint32_t)S8(c->r[16] + 386);
        c->r[5] = 0xFFFFFFFFu;
        other = ARG(0) == c->r[5];
    }
    if (other) { ARG(0) = c->r[16]; c->r[31] = 0x0893CBCCu; f_0893CBDC(c); goto done; }
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = 0xF;
    ARG(0) = *H(c->r[16] + 290);
    if (c->r[5] != 0) c->r[6] = 0x15;
    c->r[7] = ARG(0) & 8;
    c->r[5] = c->r[6];
    if (c->r[7] == 0) {
        c->r[7] = ARG(0) & 4;
        int b2 = c->r[7] != 0;
        ARG(0) &= 1;
        if (b2) {
            ARG(0) = (uint32_t)S16(c->r[16] + 22) & 0xFFFF;
            c->r[6] = ((uint32_t)S16(c->r[16] + 132) + 0x30) & 0xFFFF;
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
            int below = ARG(0) != 0;
            ARG(0) = 1;
            if (!below) {
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
                ARG(0) = 5;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = (uint8_t)ARG(0);
                *B(c->r[16] + 7) = 0;
                ARG(0) = c->r[16];
                c->r[5] = 2; c->r[31] = 0x0893CB60u; f_0886CA2C(c);
                c->r[5] = (uint32_t)S8(c->r[16] + 194);
                ARG(0) = c->r[16];
                c->r[5] = (c->r[5] + 0x31) & 0xFFFF; c->r[31] = 0x0893CB74u; f_08861674(c);
                goto done;
            }
        } else {
            int b0 = ARG(0) != 0;
            ARG(0) = c->r[6] + 0x18;
            if (b0) c->r[5] = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
        }
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + c->r[6]) & 0xFFFF; c->r[31] = 0x0893CBA8u; f_08861674(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x0893CBB4u; f_0886CA2C(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): unless the round is paused or 0x08E75936 is set, and with 0x088632C4 clear, +123 set
 * and a +760 direction (bits 4..9): 0x089408D0 picks, 0x08863A9C fills a two-byte choice which (when
 * +251 is clear, only if 0x08940910 agrees) becomes +194/+193, +192 from +752 bit 2, then
 * 0x088371F8 and 0x0886DC3C; returns whether it did. */
SFA_FUNC(089407BC, pick_input_move) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E1228u + 13);
    c->r[6] = (uint32_t)S8(0x08E75910u + 38);
    *W(c->r[29] + 20) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] | c->r[6];
    *W(c->r[29] + 24) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    if (ARG(0) != 0) goto no;
    ARG(0) = c->r[16]; c->r[31] = 0x089407FCu; f_088632C4(c);
    if (c->r[2] != 0) goto no;
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    if (ARG(0) == 0) goto no;
    ARG(0) = *H(c->r[16] + 760) & 0x3F0;
    if (ARG(0) == 0) goto no;
    ARG(0) = c->r[16]; c->r[31] = 0x08940828u; f_089408D0(c);
    c->r[17] = c->r[2];
    c->r[5] = c->r[29] + 0x10;
    ARG(0) = c->r[16]; c->r[31] = 0x08940838u; f_08863A9C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 251);
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S16(c->r[29] + 16);
        ARG(0) = c->r[16];
        *H(c->r[29]) = (uint16_t)c->r[5];
        c->r[6] = *W(c->r[29]);
        c->r[5] = c->r[17]; c->r[31] = 0x0894085Cu; f_08940910(c);
        if (c->r[2] == 0) goto no;
    }
    ARG(0) = *B(c->r[29] + 16);
    c->r[5] = *B(c->r[29] + 17);
    *B(c->r[16] + 194) = (uint8_t)ARG(0);
    ARG(0) = *H(c->r[16] + 752);
    *B(c->r[16] + 193) = (uint8_t)c->r[5];
    ARG(0) &= 4;
    *B(c->r[16] + 192) = 0;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 192) + 1;
        *B(c->r[16] + 192) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08940898u; f_088371F8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089408A0u; f_0886DC3C(c);
    c->r[2] = 1;
    goto done;
no:
    c->r[2] = 0;
done:
    c->r[16] = *W(c->r[29] + 20);
    c->r[17] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): with +77 1 state 3, airborne, the 0x08A762E4 speed set by +194 (16 bytes) and by the
 * 0x08821330 side (+0xC0 below +18) mirrored when facing, else the x speeds stopped when facing;
 * then 0x0886DDCC; otherwise 0x08947BD0. */
SFA_FUNC(0894451C, launch_speed_set) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = 1;
    *W(c->r[29] + 20) = c->r[31];
    {
        int no = c->r[5] != ARG(0);
        c->r[5] = 3;
        if (no) { ARG(0) = c->r[16]; c->r[31] = 0x089445B8u; f_08947BD0(c); goto done; }
    }
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 73) = (uint8_t)ARG(0);
    ARG(0) = c->r[6] << 4;
    c->r[5] = 0x08A762E4u;
    *B(c->r[16] + 77) = 0;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) += 4;
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) += 4;
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) += 4;
    *W(c->r[16] + 104) = c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    *W(c->r[16] + 108) = c->r[5]; c->r[31] = 0x08944590u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[2] + 18) + 0xC0;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    ARG(0) = *B(c->r[16] + 11);
    if (c->r[5] != 0) {
        if (ARG(0) == 0) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        } else {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
    } else if (ARG(0) != 0) {
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894460Cu; f_0886DDCC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): step 0 copies its parent's (+88) settings (facing from the parent's owner, +14/+15/+24,
 * +86/+164 from the grandparent), 0x0894CFA0 and 0x0882196C with the 0x08A768CC entry by +3; step
 * 1 0x0894CFA0, the step on once +75 is negative, and 0x088219B0; later 0x0894CFD8. */
SFA_FUNC(0894CE9C, child_copy_cfa0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[7] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 4);
    c->r[6] = *W(c->r[7] + 88);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[7] + 92);
    if (ARG(0) == 0) {
        ARG(0) += 1;
        c->r[8] = 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = (uint8_t)c->r[8];
        *B(c->r[16] + 9) = 0;
        ARG(0) = *B(c->r[5] + 11);
        *B(c->r[16] + 12) = 0;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        *B(c->r[16] + 13) = 0;
        ARG(0) = *B(c->r[7] + 14);
        *B(c->r[16] + 14) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[7] + 15);
        *B(c->r[16] + 15) = (uint8_t)ARG(0);
        ARG(0) = *H(c->r[7] + 24);
        *H(c->r[16] + 24) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[6] + 337);
        *H(c->r[16] + 86) = (uint16_t)ARG(0);
        c->r[5] = *W(c->r[6] + 164);
        ARG(0) = c->r[16];
        *W(c->r[16] + 164) = c->r[5];
        c->r[5] = c->r[7]; c->r[31] = 0x0894CF20u; f_0894CFA0(c);
        ARG(0) = *B(c->r[16] + 3);
        c->r[5] = 0x08A768A8u;
        ARG(0) = (ARG(0) << 2) + c->r[5];
        c->r[5] = *W(ARG(0) + 36);
        ARG(0) = c->r[16]; c->r[31] = 0x0894CF40u; f_0882196C(c);
        goto done;
    }
    c->r[5] = 1;
    {
        int later = ARG(0) != c->r[5];
        ARG(0) = c->r[16];
        if (later) { c->r[5] = c->r[7]; c->r[31] = 0x0894CF90u; f_0894CFD8(c); goto done; }
    }
    ARG(0) = c->r[16];
    c->r[5] = c->r[7]; c->r[31] = 0x0894CF60u; f_0894CFA0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0894CF80u; f_088219B0(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 1; on 0x0886AE04 (0x92) +82 12 and move 4 (facing flipped toward 0x092E88B2
 * with +373 set, or by +754 bit 0); else on 0x089524C4 (or once below its floor) the state up 2 and
 * move 2, otherwise 0x08864888. */
SFA_FUNC(08952224, catch_or_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x92; c->r[31] = 0x08952248u; f_0886AE04(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08952258u; f_089524C4(c);
        if ((int32_t)c->r[2] < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895229Cu; f_08864888(c); goto done; }
        }
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 2;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 2; c->r[31] = 0x0895228Cu; f_088616EC(c);
        goto done;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    ARG(0) = 0xC;
    if (c->r[5] != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
    } else {
        c->r[5] = *H(c->r[16] + 754) & 1;
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
    }
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 4; c->r[31] = 0x08952318u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08956880; above its floor 0x08956840 and 0x08861848; landing the state (+7) on,
 * 0x0886B68C (0x08A8312C entry by +194), grounded, +822 16, 0x092E124B from the 0x08A83128 table,
 * 0x0886E3CC (.., 4) for itself and its owner from the 0x08A82F54 pair and move 8. */
SFA_FUNC(08954198, land_b68c_8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089541B0u; f_08956880(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089541CCu; f_08956840(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089541D4u; f_08861848(c);
        goto done;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] + c->r[5];
    c->r[5] = 0x08A8312Cu;
    ARG(0) += c->r[5];
    c->r[5] = *H(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x08954204u; f_0886B68C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0x10;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 2) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A83128u;
    ARG(0) += c->r[5];
    ARG(0) = *B(ARG(0));
    c->r[5] = 0x092E1228u;
    *B(c->r[5] + 35) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[17] = 0x08A82F54u;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 4; c->r[31] = 0x0895425Cu; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 4; c->r[31] = 0x0895427Cu; f_0886E3CC(c);
    ARG(0) = c->r[16];
    c->r[5] = 8; c->r[31] = 0x08954288u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): without a partner (+88) 0x08977BF8; with the owner's +112 negative or the round paused
 * 0x0886469C; else +236 8, a jump toward the 0x08821330 side (+0x154, or +0x2C for a partner facing
 * 1; x step (target - x) / 32), +82 32, y 4 falling 0x4000, airborne, facing opposite the partner
 * and move 0x13. */
SFA_FUNC(08977C34, jump_to_partner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[17] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08977C5Cu; f_08977BF8(c); goto done; }
    ARG(0) = (uint32_t)S16(ARG(0) + 112);
    {
        int neg = (int32_t)ARG(0) < 0;
        ARG(0) = 0x092E0000u;
        int stop = neg;
        if (!neg) {
            ARG(0) = (uint32_t)S8(0x092E1228u + 13);
            stop = ARG(0) != 0;
            ARG(0) = 8;
        }
        if (stop) { ARG(0) = c->r[16]; c->r[31] = 0x08977C88u; f_0886469C(c); goto done; }
    }
    *B(c->r[16] + 236) = (uint8_t)ARG(0);
    *B(c->r[16] + 193) = 0;
    *B(c->r[16] + 7) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x08977CA4u; f_08821330(c);
    c->r[6] = *B(c->r[17] + 11);
    c->r[5] = c->r[2];
    ARG(0) = 0x154;
    if (c->r[6] != 0) ARG(0) = 0x2C;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] = *W(c->r[16] + 16);
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 16) >> 16);
    ARG(0) <<= 16;
    ARG(0) -= c->r[6];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 5);
    c->r[5] = 0x20;
    *W(c->r[16] + 96) = ARG(0);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    ARG(0) = 0x40000;
    c->r[5] = 0xFFFFC000u;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = c->r[5];
    ARG(0) = 1;
    *W(c->r[16] + 104) = 0;
    *B(c->r[16] + 73) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 11);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[16];
    c->r[5] ^= 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = 0x13; c->r[31] = 0x08977D20u; f_088616EC(c);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0; with +77 clear the state (+7) on, stopped, y step -0x6000; then with +193
 * clear and +76 set a throw (airborne, +832 0, +78 set, x -7.5 and the +708 table row by +338
 * (y/2, x step, y step, mirrored when facing 1)), 0x0886163C (0x13), 0x088D2D94 and state 9. */
SFA_FUNC(089BB1C4, release_throw_row) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089BB1D8u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 96) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) != 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    {
        int clear = ARG(0) == 0;
        ARG(0) = 1;
        if (clear) goto done;
    }
    *B(c->r[16] + 73) = (uint8_t)ARG(0);
    *W(c->r[16] + 832) = 0;
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 338);
    ARG(0) = 0xFFF88000u;
    c->r[6] = *W(c->r[16] + 708);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = c->r[6] + (c->r[5] << 5);
    c->r[5] = (uint32_t)((int32_t)((uint32_t)S16(ARG(0) + 18) << 8) >> 1);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 20) << 8;
    *W(c->r[16] + 104) = c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) <<= 8;
    *W(c->r[16] + 108) = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x13; c->r[31] = 0x089BB298u; f_0886163C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BB2A0u; f_088D2D94(c);
    ARG(0) = 9;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3DD8; with +76 set it is live and drifts half its x speed, and when +123 was set it
 * is cleared with 0x088D2E28 (0x15) every other time (+142); with +77 2 (and +123 not 1) state 1
 * and 0x089C5B08 (2); with +77 set state 2, y reversed, +141 30 and on 0x088D3BEC 0x088D2E28
 * (0x12). */
SFA_FUNC(089C50DC, drift_bounce) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089C50F4u; f_088D3DD8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[17] = 2;
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = 1;
        c->r[6] = (uint32_t)((int32_t)ARG(0) >> 1);
        c->r[7] = *W(c->r[16] + 16);
        c->r[6] >>= 31;
        *B(c->r[16]) = (uint8_t)c->r[5];
        ARG(0) += c->r[6];
        *B(c->r[16] + 234) = 0;
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
        ARG(0) = c->r[7] + ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 123);
        *W(c->r[16] + 16) = ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 142);
            *B(c->r[16] + 123) = 0;
            if (ARG(0) == 0) {
                ARG(0) = c->r[16];
                c->r[5] = 0x15; c->r[31] = 0x089C514Cu; f_088D2E28(c);
            }
            ARG(0) = (uint32_t)S8(c->r[16] + 142) ^ 1;
            *B(c->r[16] + 142) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == c->r[17]) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        c->r[5] = 1;
        int one = ARG(0) == c->r[5];
        *B(c->r[16] + 77) = 0;
        if (!one) {
            ARG(0) = 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 2; c->r[31] = 0x089C5188u; f_089C5B08(c);
        }
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 100);
        c->r[5] = 2;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = 0 - ARG(0);
        c->r[5] = 0x1E;
        *W(c->r[16] + 100) = ARG(0);
        *B(c->r[16] + 141) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x089C51B8u; f_088D3BEC(c);
        int no = c->r[2] == 0;
        ARG(0) = c->r[16];
        if (!no) { c->r[5] = 0x12; c->r[31] = 0x089C51C8u; f_088D2E28(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
