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
void f_0880AEA8(Cpu *c); void f_08814384(Cpu *c); void f_08814574(Cpu *c); void f_08814670(Cpu *c);
void f_08821F58(Cpu *c); void f_088259E8(Cpu *c); void f_08825C08(Cpu *c); void f_08825C88(Cpu *c);
void f_08826148(Cpu *c); void f_088261E0(Cpu *c); void f_08826424(Cpu *c); void f_08828184(Cpu *c);
void f_08828C30(Cpu *c); void f_0882DB10(Cpu *c); void f_08833068(Cpu *c); void f_08836F24(Cpu *c);
void f_08838264(Cpu *c); void f_08839098(Cpu *c); void f_088391D0(Cpu *c); void f_088393E0(Cpu *c);
void f_08839BE4(Cpu *c); void f_0883B2F0(Cpu *c); void f_0887C6E4(Cpu *c); void f_0887E84C(Cpu *c);

/* (round, fighter): a round's frame. 0x08828C30 and 0x088391D0 run and 0x088261E0 decides the
 * round's end (+12). While it goes on, single play outside the mode 3 and the +36 / +37 holds
 * runs the clock (+10 frames, +9 seconds; at the end +13 -1 and the time-up 0x08828184, or
 * 0x08838264 in the 0x09517A78 +913 mode 6), the +79 effects (0x08825C08 / 0x08825C88), and
 * 0x08833068. At the end: by the round block's +904 mode the result goes in (mode 2 through
 * 0x088259E8 with the 2P side's +366 / +422 or 0x08839098; result 3 the draw, both kept from
 * 0x08826148; else 0x08839BE4 with them), 0x08826424, the +13 time-up banner (+28 0x3C, +29 /
 * +30 3), the next step (+6), +14 / +43 / +7 1, +72 -1, +45 and the four side blocks' +237
 * cleared, and 0x08836F24. A 0x30 frame keeping s0..s3. */
SFA_FUNC(08837FDC, round_frame) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    uint32_t round = ARG(0), f = c->r[5];
    *W(sp + 24) = c->r[16];
    c->r[16] = f;
    *W(sp + 28) = c->r[17];
    *W(sp + 32) = c->r[18];
    *W(sp + 36) = c->r[19];
    *W(sp + 40) = c->r[31];
    c->r[17] = round;
    const uint32_t T = 0x09517A78u;
#define CALL_RF(fn, ra) do { ARG(0) = round; c->r[5] = f; c->r[31] = ra; fn(c); } while (0)
    c->r[31] = 0x08838000u; f_08828C30(c);
    CALL_RF(f_088391D0, 0x0883800Cu);
    CALL_RF(f_088261E0, 0x08838018u);
    ARG(0) = (uint32_t)(int32_t)(int8_t)c->r[2];
    *B(f + 12) = (uint8_t)c->r[2];
    if (ARG(0) == 0) {
        if (S8(round + 89) != 0) { ARG(0) = (uint32_t)S8(f + 12); goto ended; }
        c->r[5] = 3;
        int run = S8(round + 47) != 3;
        if (run) {
            c->r[5] = (uint32_t)S8(f + 36);
            run = (S8(f + 37) | (int32_t)c->r[5]) == 0;
        }
        if (run) {
            int32_t t = S8(f + 10) - 1;
            c->r[5] = (uint32_t)t << 24;
            *B(f + 10) = (uint8_t)t;
            if ((int8_t)t == 0) {
                int32_t sec = S8(f + 9) - 1;
                c->r[5] = 0x3B;
                *B(f + 10) = 0x3B;
                c->r[5] = (uint32_t)sec << 24;
                *B(f + 9) = (uint8_t)sec;
                ARG(0) = 0xFFFFFFFFu;
                if ((int8_t)sec < 0) {
                    *B(f + 9) = 0;
                    *B(f + 13) = 0xFF;
                    c->r[5] = (uint32_t)S8(T + 913);
                    ARG(0) = 6;
                    if (c->r[5] == 6) CALL_RF(f_08838264, 0x088380D8u);
                    else CALL_RF(f_08828184, 0x088380C4u);
                }
            }
        }
        ARG(0) = (uint32_t)S8(f + 79);
        if (ARG(0) != 0) {
            CALL_RF(f_08825C08, 0x088380F0u);
            c->r[31] = 0x088380F8u; f_08825C88(c);
        }
        CALL_RF(f_08833068, 0x08838104u);
        ARG(0) = (uint32_t)S8(f + 12);
    }
ended:
    c->r[19] = 0x09510000u;
    if (ARG(0) == 0) goto out;
    c->r[19] = T;
    c->r[6] = (uint32_t)S8(T + 904);
    c->r[5] = 2;
    c->r[18] = 1;
    if (c->r[6] == 2) {
        CALL_RF(f_088259E8, 0x08838130u);
        uint32_t p2 = *W(f + 112);
        ARG(0) = p2;
        c->r[5] = (uint32_t)S8(p2 + 373);
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(f + 5);
            if (c->r[5] == 0) {
                c->r[5] = (uint32_t)S16(p2 + 366);
                *H(p2 + 422) = (uint16_t)c->r[5];
            } else {
                ARG(0) = T; c->r[31] = 0x08838154u; f_08839098(c);
            }
        }
    } else {
        uint32_t result = ARG(0);
        c->r[6] = result;
        c->r[7] = 3;
        ARG(0) = f; c->r[5] = sp + 0x10; c->r[6] = sp + 0x14;
        if (result == 3) {
            *B(f + 36) = 0;
            *B(f + 76) = 1;
            c->r[31] = 0x08838190u; f_08826148(c);
            ARG(0) = *W(sp + 16);
            c->r[5] = *W(sp + 20);
            *W(f + 112) = ARG(0);
            *W(f + 116) = c->r[5];
        } else {
            c->r[31] = 0x088381B0u; f_08826148(c);
            c->r[6] = *W(sp + 16);
            c->r[7] = *W(sp + 20);
            CALL_RF(f_08839BE4, 0x088381C4u);
        }
    }
    CALL_RF(f_08826424, 0x088381D0u);
    ARG(0) = 0x3C;
    if (S8(f + 13) == 0) {
        c->r[5] = 3;
        *B(f + 28) = 0x3C;
        *B(f + 29) = 3;
        *B(f + 30) = 3;
    }
    ARG(0) = (uint32_t)*H(round + 6) + 1;
    *H(round + 8) = 0;
    *H(round + 6) = (uint16_t)ARG(0);
    *B(f + 14) = 1;
    *B(round + 43) = 1;
    *B(round + 72) = 0xFF;
    *B(f + 7) = 1;
    *B(f + 45) = 0;
    *B(0x092E3EA0u + 237) = 0;
    *B(0x092E4338u + 237) = 0;
    *B(0x092E47D0u + 237) = 0;
    *B(0x092E4C68u + 237) = 0;
    ARG(0) = 0x092E4C68u;
    c->r[31] = 0x08838248u; f_08836F24(c);
out:
#undef CALL_RF
    c->r[16] = *W(sp + 24);
    c->r[17] = *W(sp + 28);
    c->r[18] = *W(sp + 32);
    c->r[19] = *W(sp + 36);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}

/* (round, fighter): a round's results start. 0x08821F58, +37 1. In the training mode (+114 3)
 * with +150 clear the deciding side's (+53) display block (+784) is copied into 0x08B01F60
 * (its frame halfwords, around the 0x088393E0 pick at +0) and the 16 0xC0-byte slots of
 * 0x09514B70 in state 7 get their +9 flag; else 0x08814574 / 0x08814384 run. Then 0x08814670,
 * sound 0x132, the four result panels (0x0880AEA8), and either 0x0882DB10 (training) or the
 * winner's portrait (+68 from the 0x08A12328 table by the 2P fighter's +386, +43 0,
 * 0x0887E84C); 0x0883B2F0, +16 1 and the next step (+6). A 0x40 frame keeping s0..s6. */
SFA_FUNC(0883B584, round_results_start) {
    c->r[29] -= 0x40;
    uint32_t sp = c->r[29];
    uint32_t round = ARG(0), f = c->r[5];
    for (int k = 0; k < 7; k++) *W(sp + 32 + 4 * k) = c->r[16 + k];
    *W(sp + 60) = c->r[31];
    c->r[16] = f;
    c->r[17] = round;
    c->r[31] = 0x0883B5B4u; f_08821F58(c);
    c->r[19] = 1;
    *B(f + 37) = 1;
    ARG(0) = (uint32_t)S8(round + 114);
    c->r[18] = 3;
    if (ARG(0) != 3) {
        c->r[31] = 0x0883B6E4u; f_08814574(c);
        c->r[31] = 0x0883B6ECu; f_08814384(c);
    } else if ((ARG(0) = (uint32_t)S8(f + 150)) == 0) {
        ARG(0) = (uint32_t)S8(round + 53) & 1;
        uint32_t side = ARG(0) != 0 ? 0x092E3EA0u : 0x092E4338u;
        c->r[7] = side;
        uint32_t d = *W(side + 784);
        c->r[20] = d;
        c->r[21] = 0x08B00000u;
        const uint32_t out = 0x08B01F60u;
        c->r[22] = out;
        for (int k = 0; k < 3; k++) *H(out + 2 + 2 * k) = (uint16_t)S16(d + 38 + 2 * k);
        c->r[5] = (uint32_t)S16(d + 44);
        ARG(0) = side;
        *H(out + 8) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(d + 46);
        *H(out + 10) = (uint16_t)c->r[5];
        c->r[31] = 0x0883B634u; f_088393E0(c);
        *B(out) = (uint8_t)c->r[2];
        for (int k = 0; k < 10; k++) {
            ARG(0) = (uint32_t)S16(d + 38 + 2 * k);
            *H(out + 12 + 2 * k) = (uint16_t)ARG(0);
        }
        c->r[7] = 0x09514B70u;
        c->r[5] = 7;
        ARG(0) = 1;
        for (c->r[6] = 0; (int32_t)c->r[6] < 16; c->r[7] += 0xC0) {
            uint32_t e = c->r[7];
            if ((c->r[8] = *B(e)) != 0 && (c->r[8] = *H(e + 24)) == 7 && (c->r[8] = *B(e + 9)) == 0)
                *B(e + 9) = 1;
            c->r[6]++;
            c->r[8] = (int32_t)c->r[6] < 16;
        }
    }
    c->r[31] = 0x0883B6F4u; f_08814670(c);
    ARG(0) = 0x132; c->r[31] = 0x0883B6FCu; f_0887C6E4(c);
    static const struct { uint32_t text, w, h, ra; } panel[4] = {
        { 0, 8, 6, 0x0883B71Cu }, { 0x08A12268u, 0xE, 1, 0x0883B738u },
        { 0x08A12288u, 8, 1, 0x0883B754u }, { 0x08A122A8u, 0x1E, 1, 0x0883B770u },
    };
    for (int k = 0; k < 4; k++) {
        c->r[5] = k == 0 ? *W(0x092D9E00u + 116) : panel[k].text;
        ARG(0) = 0; c->r[6] = 0; c->r[7] = panel[k].w; c->r[8] = panel[k].h;
        c->r[31] = panel[k].ra; f_0880AEA8(c);
    }
    if (S8(round + 114) == 3 && (ARG(0) = (uint32_t)S8(f + 150)) == 0) {
        c->r[31] = 0x0883B790u; f_0882DB10(c);
    } else {
        uint32_t p2 = *W(f + 112);
        *B(f + 43) = 0;
        c->r[5] = 0x08A12328u;
        ARG(0) = (uint32_t)S8((uint32_t)S8(p2 + 386) + 0x08A12328u + 1);
        c->r[5] = 0x092E0000u;
        *B(f + 68) = (uint8_t)ARG(0);
        ARG(0) = 0x092E3EA0u; c->r[31] = 0x0883B7C0u; f_0887E84C(c);
    }
    ARG(0) = f; c->r[31] = 0x0883B7C8u; f_0883B2F0(c);
    ARG(0) = *H(round + 6);
    *H(round + 16) = 1;
    ARG(0) += 1;
    *H(round + 6) = (uint16_t)ARG(0);
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(sp + 32 + 4 * k);
    c->r[31] = *W(sp + 60);
    c->r[29] += 0x40;
}
