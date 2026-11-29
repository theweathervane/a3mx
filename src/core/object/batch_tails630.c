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
void f_08804F50(Cpu *c); void f_088076C4(Cpu *c); void f_088099D4(Cpu *c); void f_0882235C(Cpu *c);
void f_08822AEC(Cpu *c); void f_0882ECD0(Cpu *c); void f_0882F194(Cpu *c); void f_0882F220(Cpu *c);
void f_0882F53C(Cpu *c); void f_0882F630(Cpu *c); void f_0882F794(Cpu *c); void f_0882FC2C(Cpu *c);
void f_0882FEB8(Cpu *c); void f_08831318(Cpu *c); void f_08834318(Cpu *c); void f_0883465C(Cpu *c);
void f_08836EBC(Cpu *c); void f_0887C6E4(Cpu *c); void f_088858D8(Cpu *c); void f_088D5E44(Cpu *c);
void f_088D7F18(Cpu *c); void f_088E3550(Cpu *c);

#define F1 0x092E3EA0u   /* the two fighters */
#define F2 0x092E4338u

/* (game, side, f): a player joins on a select screen: f's select state reset (+340 3, the
 * choices cleared, +336 2, +360 1, its pad's +448..+450 into +338 / +386 / +376, +420 0x90),
 * the side's play count (+352) one more if the other side is a ready machine player below 99,
 * 0x08822AEC, and the player's bit (+337) into the game's present (+53) and joined (+41) sets,
 * +58 1. hooks.c switches a late joiner's cursor on. A 0x30 frame keeping s0..s3 and ra. */
SFA_FUNC_WRAPPED(0883465C, player_joins, hooks_player_joins) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 24) = c->r[18];
    c->r[18] = ARG(0);
    uint32_t f = c->r[6];
    ARG(0) = 3;
    *B(f + 340) = 3;
    *B(f + 432) = 0; *B(f + 413) = 0; *B(f + 431) = 0; *B(f + 428) = 0;
    *B(f + 385) = 0; *B(f + 430) = 0;
    c->r[7] = 0;
    *B(f + 356) = 0;
    *B(f + 451) = 0;
    *H(f + 426) = 0;
    c->r[8] = 0;
    *B(f + 374) = 0; *B(f + 373) = 0;
    *H(f + 350) = 0; *H(f + 348) = 0; *H(f + 346) = 0; *H(f + 344) = 0;
    *B(f + 342) = 0;
    c->r[8] = 2;
    *B(f + 341) = 0;
    *B(f + 336) = 2;
    *W(sp + 28) = c->r[19];
    c->r[19] = 1;
    c->r[7] = (uint32_t)S8(f + 448);
    *B(f + 360) = 1;
    c->r[8] = (uint32_t)S8(f + 450);
    *B(f + 338) = (uint8_t)c->r[7];
    c->r[7] = (uint32_t)S8(f + 449);
    *B(f + 386) = (uint8_t)c->r[8];
    *B(f + 376) = (uint8_t)c->r[7];
    c->r[8] = 0x90;
    c->r[7] = (uint32_t)S8(f + 337);
    *W(sp + 20) = c->r[17];
    *H(f + 420) = 0x90;
    c->r[17] = c->r[5];
    *W(sp + 16) = c->r[16];
    *W(sp + 32) = c->r[31];
    c->r[16] = f;
    c->r[5] = c->r[7] != 0 ? F1 : F2;      /* the other side */
    c->r[6] = (uint32_t)S8(c->r[5] + 336);
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S8(c->r[5] + 340);
        if (c->r[6] == ARG(0)) {
            ARG(0) = (uint32_t)S8(c->r[5] + 361);
            c->r[6] = 0x63;
            if (ARG(0) != c->r[6]) {
                ARG(0) = *W(c->r[5] + 352) + 1;
                *W(c->r[5] + 352) = ARG(0);
            }
        }
    }
    ARG(0) = f; c->r[31] = 0x08834764u; f_08822AEC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = (uint32_t)S8(c->r[18] + 53);
    ARG(0) = c->r[19] << (ARG(0) & 31);
    ARG(0) = c->r[5] | ARG(0);
    *B(c->r[18] + 53) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[5] = (uint32_t)S8(c->r[18] + 41);
    ARG(0) = c->r[19] << (ARG(0) & 31);
    ARG(0) = c->r[5] | ARG(0);
    *B(c->r[18] + 41) = (uint8_t)ARG(0);
    *B(c->r[18] + 58) = (uint8_t)c->r[19];
    *W(c->r[16] + 388) = 0;
    *B(c->r[17] + 67) = 0;
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[31] = *W(sp + 32);
    c->r[29] += 0x30;
}

/* (game, side, f): a player not playing presses Start (side +6 / +70 the continue paths, which
 * 0x08834318 runs). On a select screen (f +341 0) it joins (0x0883465C), or the next waiting one
 * moves on (+69, 0x08836EBC); with a fight's continue (+56) the challenger flow: 0x088858D8
 * says, the 0x092E5100 block, f +341 + 1, game +38..+40 1, +92 / +93 0, then 0x0882235C,
 * 0x088099D4, 0x088076C4 and the music 0x104. In a fight (+341 set), game +39 bit 0x80 lets it
 * join at once with the game's timers cleared. f +412 is cleared after. hooks.c keeps others
 * out of R.DRAMATIC BATTLE. A 0x20 frame keeping s0..s2 and ra. */
SFA_FUNC_WRAPPED(08833DDC, player_presses_start, hooks_player_presses_start) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    c->r[7] = (uint32_t)S8(c->r[5] + 6);
    c->r[8] = (uint32_t)S8(c->r[5] + 70);
    *W(sp + 24) = c->r[18];
    c->r[18] = ARG(0);
    *W(sp + 20) = c->r[17];
    ARG(0) = c->r[7] | c->r[8];
    c->r[17] = c->r[5];
    *W(sp + 16) = c->r[16];
    *W(sp + 28) = c->r[31];
    c->r[16] = c->r[6];
    uint32_t g = c->r[18], f = c->r[16];
    if (ARG(0) != 0) {
        ARG(0) = g; c->r[5] = c->r[17]; c->r[6] = f;
        c->r[31] = 0x08833E1Cu; f_08834318(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(f + 341);
    if (ARG(0) != 0) {
        /* in a fight */
        ARG(0) = (uint32_t)S8(g + 39) & 0x80;
        int now = ARG(0) != 0;
        ARG(0) = g;
        if (now) {
            c->r[5] = c->r[17]; c->r[6] = f;
            c->r[31] = 0x08833F18u; f_0883465C(c);
            ARG(0) = 1;
            c->r[5] = 0;
            *H(g) = 1;
            *B(g + 38) = 0;
            ARG(0) = 0;
            static const uint8_t T[11] = { 22, 10, 20, 8, 18, 6, 16, 4, 14, 2, 12 };
            for (int i = 0; i < 11; i++) *H(g + T[i]) = 0;
        }
        *B(f + 412) = 0;
        goto out;
    }
    ARG(0) = (uint32_t)S8(g + 40) | (uint32_t)S8(g + 43) | (uint32_t)S8(g + 38);
    if (ARG(0) != 0) { *B(f + 412) = 0; goto out; }
    ARG(0) = (uint32_t)S8(g + 69);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(g + 53);
        c->r[5] = 3;
        if (ARG(0) != c->r[5]) { ARG(0) = f; c->r[31] = 0x08833E74u; f_08836EBC(c); }
        ARG(0) = 0xFFFFFFFFu;
        *B(g + 69) = 0xFF;
    } else {
        ARG(0) = (uint32_t)S8(g + 56);
        int cont = ARG(0) != 0;
        ARG(0) = 1;
        if (!cont) {
            /* the challenger */
            c->r[5] = 0; c->r[31] = 0x08833EA8u; f_088858D8(c);
            ARG(0) = 0x092E0000u;
            if (c->r[2] == 0) goto out;
            ARG(0) = 0x092E5100u;
            *B(ARG(0) + 10) = 0;
            ARG(0) = (uint32_t)S8(f + 341) + 1;
            c->r[5] = 1;
            *B(f + 341) = (uint8_t)ARG(0);
            *B(g + 39) = 1; *B(g + 40) = 1; *B(g + 38) = 1;
            *B(g + 93) = 0; *B(g + 92) = 0;
            c->r[31] = 0x08833EE0u; f_0882235C(c);
            c->r[31] = 0x08833EE8u; f_088099D4(c);
            c->r[31] = 0x08833EF0u; f_088076C4(c);
            ARG(0) = 0x104; c->r[31] = 0x08833EF8u; f_0887C6E4(c);
            goto out;
        }
    }
    ARG(0) = g; c->r[5] = c->r[17]; c->r[6] = f;
    c->r[31] = 0x08833E98u; f_0883465C(c);
    *B(f + 412) = 0;
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}

/* The frame's input records (0x08E75C28, 8 bytes each: slot, present, buttons) for the three
 * player slots, each handed to the input processor 0x08804F50 (the state 0x08E75BA0 + 0x2C
 * slot): the local pad 0x08AD8FE0 to the slot 0x08AD8FE4 names, nothing to the others; skipped
 * offline (0x088D7F18 0) while 0x088E3550 says the frame is not to run. hooks.c feeds pads 2 and
 * 3 into the other slots. A 0x30 frame keeping s0..s3 and ra. */
SFA_FUNC_WRAPPED(0880509C, input_records, hooks_input_records) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[19];
    *W(sp + 32) = c->r[31];
    c->r[31] = 0x088050BCu; f_088D7F18(c);
    c->r[19] = 0x08E70000u;
    if (c->r[2] == 0) {
        c->r[31] = 0x088050CCu; f_088E3550(c);
        if (c->r[2] != 0) goto out;
        c->r[19] = 0x08E70000u;
    }
    c->r[19] = 0x08E75C28u;
    c->r[5] = c->r[19];
    c->r[18] = 1;
    *H(c->r[5]) = 0;
    *H(c->r[5] + 2) = 1;
    c->r[17] = 0x08AE0000u;
    c->r[6] = *B(0x08AD8FE4u);
    ARG(0) = 0;
    c->r[16] = 0x08E75BA0u;
    if (c->r[6] == 0) ARG(0) = *W(0x08AD8FE0u);
    *W(c->r[5] + 4) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08805118u; f_08804F50(c);
    c->r[5] = c->r[19] + 8;
    *H(c->r[5]) = 1;
    *H(c->r[5] + 2) = 1;
    c->r[6] = *B(0x08AD8FE4u);
    c->r[7] = 1;
    ARG(0) = 0;
    if (c->r[6] == c->r[7]) ARG(0) = *W(0x08AD8FE0u);
    *W(c->r[5] + 4) = ARG(0);
    ARG(0) = c->r[16] + 0x2C; c->r[31] = 0x08805148u; f_08804F50(c);
    c->r[5] = c->r[19] + 0x10;
    ARG(0) = 2;
    *H(c->r[5]) = 2;
    *H(c->r[5] + 2) = 1;
    *W(c->r[5] + 4) = 0;
    ARG(0) = c->r[16] + 0x58; c->r[31] = 0x08805164u; f_08804F50(c);
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[31] = *W(sp + 32);
    c->r[29] += 0x30;
}

/* (game, battle): the next battle set up. A battle with its own set-up (+90) runs 0x08831318;
 * else by the game's kind (+114): 0x11 (0x0882F53C / 0x0882F630), 0x12 (0x0882F794), 9
 * (0x0882F220); 0 the Arcade ladder (0x0882ECD0, 0x0882FEB8; the second fighter first when
 * the 2P side, +53 2, plays); others, unless the link (0x088D5E44) says, either the
 * challenger's fighter number into the battle's +48 (two sides, +57 3 or the 0x08E75982 kind
 * 2 / 0x10, picked by +41 / +49) or the opponent picked (0x0882F194, 0x0882FEB8, by +53 bit
 * 1). Last the stage (0x0882FC2C: kinds 1 / 0xD / 0x13 by the battle's +0, else by the second
 * fighter's +338). hooks.c keeps both humans' choices in Arcade. A 0x30 frame keeping s0..s4
 * and ra. */
SFA_FUNC_WRAPPED(0882E380, battle_setup, hooks_battle_setup) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 24) = c->r[18];
    c->r[18] = F1;
    *W(sp + 32) = c->r[20];
    c->r[6] = (uint32_t)S8(c->r[5] + 90);
    *W(sp + 16) = c->r[16];
    *W(sp + 28) = c->r[19];
    c->r[19] = c->r[18];
    c->r[16] = ARG(0);
    c->r[20] = F2;
    *W(sp + 20) = c->r[17];
    *W(sp + 36) = c->r[31];
    c->r[17] = c->r[5];
    uint32_t g = c->r[16], b = c->r[17];
    if (c->r[6] != 0) {
        ARG(0) = g; c->r[5] = b; c->r[31] = 0x0882E3CCu; f_08831318(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(g + 114);
    c->r[5] = 0x11;
    {
        int k11 = ARG(0) == c->r[5];
        c->r[5] = 0x12;
        if (k11) {
            ARG(0) = g; c->r[5] = b; c->r[31] = 0x0882E3F0u; f_0882F53C(c);
            ARG(0) = g; c->r[5] = b; c->r[31] = 0x0882E3FCu; f_0882F630(c);
            goto out;
        }
    }
    {
        int k12 = ARG(0) == c->r[5];
        c->r[5] = 9;
        if (k12) { ARG(0) = g; c->r[5] = b; c->r[31] = 0x0882E418u; f_0882F794(c); goto out; }
    }
    if (ARG(0) == c->r[5]) { ARG(0) = g; c->r[5] = b; c->r[31] = 0x0882E434u; f_0882F220(c); goto out; }
    if (ARG(0) == 0) {
        /* Arcade: the ladder's opponent */
        ARG(0) = (uint32_t)S8(g + 53);
        c->r[5] = 2;
        int second = ARG(0) == c->r[5];
        ARG(0) = g;
        if (second) { c->r[19] = c->r[20]; c->r[20] = c->r[18]; }
        c->r[5] = b; c->r[6] = c->r[19];
        c->r[31] = 0x0882E468u; f_0882ECD0(c);
        ARG(0) = g; c->r[5] = b; c->r[6] = c->r[19]; c->r[7] = c->r[20];
        c->r[31] = 0x0882E47Cu; f_0882FEB8(c);
        goto out;
    }
    c->r[31] = 0x0882E48Cu; f_088D5E44(c);
    if (c->r[2] == 0) {
        ARG(0) = (uint32_t)S8(g + 57);
        c->r[5] = 3;
        int two = ARG(0) == c->r[5];
        c->r[6] = 0x08E70000u;
        if (!two) {
            c->r[6] = (uint32_t)S8(0x08E75982u);
            c->r[7] = 2;
            two = c->r[6] == c->r[7];
            c->r[7] = 0x10;
            if (!two) {
                two = c->r[6] == c->r[7];
                ARG(0) &= 1;
                if (!two) {
                    /* the opponent picked */
                    int swap = ARG(0) == 0;
                    ARG(0) = g;
                    if (swap) { c->r[19] = c->r[20]; c->r[20] = c->r[18]; }
                    c->r[5] = b; c->r[6] = c->r[19]; c->r[7] = c->r[20];
                    c->r[31] = 0x0882E520u; f_0882F194(c);
                    ARG(0) = g; c->r[5] = b; c->r[6] = c->r[19]; c->r[7] = c->r[20];
                    c->r[31] = 0x0882E534u; f_0882FEB8(c);
                    ARG(0) = (uint32_t)S8(g + 114);
                    goto stage;
                }
            }
        }
        /* two sides: the challenger's fighter number */
        ARG(0) = (uint32_t)S8(g + 41);
        if (ARG(0) == c->r[5]) {
            ARG(0) = (uint32_t)S8(b + 49);
            if (ARG(0) == 0) { c->r[19] = c->r[20]; c->r[20] = c->r[18]; ARG(0) = (uint32_t)S8(c->r[19] + 337); }
            else ARG(0) = (uint32_t)S8(c->r[19] + 337);
        } else {
            ARG(0) &= 1;
            if (ARG(0) == 0) ARG(0) = (uint32_t)S8(c->r[19] + 337);
            else { c->r[19] = c->r[20]; c->r[20] = c->r[18]; ARG(0) = (uint32_t)S8(c->r[19] + 337); }
        }
        *B(b + 48) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(g + 114);
    } else ARG(0) = (uint32_t)S8(g + 114);
stage:
    c->r[5] = 1;
    if (ARG(0) == c->r[5] || (c->r[5] = 0xD, ARG(0) == c->r[5]) || (c->r[5] = 0x13, ARG(0) == c->r[5])) {
        c->r[7] = (uint32_t)S16(b);
        ARG(0) = g; c->r[5] = b; c->r[6] = c->r[19];
        c->r[31] = 0x0882E568u; f_0882FC2C(c);
    } else {
        c->r[7] = (uint32_t)S8(c->r[20] + 338);
        ARG(0) = g; c->r[5] = b; c->r[6] = c->r[19];
        c->r[31] = 0x0882E580u; f_0882FC2C(c);
    }
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[20] = *W(sp + 32);
    c->r[31] = *W(sp + 36);
    c->r[29] += 0x30;
}
#undef F1
#undef F2
