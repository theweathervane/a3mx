/* A fighter knocked down: the fall's start, each frame of the fall, and the recovery that either hops
 * back (short or long) or stays down, chosen by the player's held direction or, when the game plays
 * the side, by its level, the distance and chance.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_0886D29C(Cpu *c);   /* (fighter) */
void f_08821368(Cpu *c);   /* (): a random number */
void f_0887BC44(Cpu *c);   /* (fighter) */
void f_0887C408(Cpu *c);   /* (fighter, side, n): a voice */
void f_08861724(Cpu *c);   /* (fighter, n): a move */
void f_08866A84(Cpu *c);   /* (fighter): 1 when it may recover */
void f_08862004(Cpu *c);   /* (fighter): 1 when it lands */
void f_0887C614(Cpu *c);   /* (fighter): the landing cue */
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_08863130(Cpu *c);   /* (fighter) */
void f_0885D0F0(Cpu *c);   /* (fighter): its voice, or the knock-out cue */
void f_08866D4C(Cpu *c);

#define GAME           0x08E75910u
#define CPU_LEVEL      0x0950FF68u   /* u8 */
#define F_FACING       11
#define F_AIRBORNE     73
#define F_SPEED_X      96
#define F_SPEED_Y      100
#define F_BRAKE_Y      108
#define F_FLOOR        132           /* s16 */
#define F_ID           337
#define F_CHARACTER    338
#define F_IS_CPU       373
#define F_RECOVERY     573           /* how long the recovery takes */
#define F_TOWARDS      697
#define F_HELD         752           /* u16: bits 0, 1 the directions */

enum { STAY_DOWN, SHORT_HOP, LONG_HOP };

static uint32_t random_with(Cpu *c, uint32_t a0, uint32_t a2) {
    ARG(0) = a0; ARG(1) = 0; ARG(2) = a2; f_08821368(c);
    return c->r[2];
}

/* (fighter): state 1 / 0 / 3 / 8 in the air, +78 = -1, facing the opponent, 0x0886D29C and its fight
   state cleared (+669 = 4, +670 = 7, +689 = 1). Then how it gets up: a person (or the game's side in
   mode 2 with its bit in GAME + 53 clear, by its level, the distance from the floor and chance) picks
   by the direction held (forward a short hop, back a long one, none stays down); the computer by
   0x0887BC44 and chance. A hop goes 1.0 / 4.0 (short) or 3.0 / 6.0 (long) away from where it was
   going, falling by 0.375. +573, +543 and its timer take the recovery's length, then its voice
   (0x230, 0x232 with +414), +656 = 4 for character 9 with +540, and move 0x18. */
SFA_FUNC(08866D4C, knockdown_recover) {
    gaddr fighter = ARG(0);
    *B(fighter + 4) = 1; *B(fighter + 5) = 0; *B(fighter + 6) = 3; *B(fighter + 7) = 8;
    *B(fighter + F_AIRBORNE) = 1; *B(fighter + 78) = 0xFF; *B(fighter + F_FACING) = *B(fighter + F_TOWARDS);
    ARG(0) = fighter; f_0886D29C(c);
    static const uint16_t cleared[] = { 587, 586, 604, 539, 538, 671, 596, 770, 592, 270, 688, 591, 595, 588,
                                        562, 561, 560, 625, 624, 626, 127, 126, 125, 656, 543 };
    *W(fighter + 104) = 0;
    for (unsigned i = 0; i < sizeof cleared / sizeof cleared[0]; i++) *B(fighter + cleared[i]) = 0;
    *W(fighter + 244) = 0; *H(fighter + 778) = 0;
    *B(fighter + 669) = 4; *B(fighter + 670) = 7; *B(fighter + 689) = 1;
    int32_t side = S8(fighter + F_ID);
    int how;
    uint32_t length;
    if (S8(fighter + F_IS_CPU) == 0) {
        int by_game = S8(GAME + 114) == 2 && (S8(GAME + 53) & (1 << (side & 31))) == 0;
        if (!by_game) {
            uint32_t held = *H(fighter + F_HELD);
            how = (held & 3) == 0 ? STAY_DOWN : (held & 2) ? SHORT_HOP : LONG_HOP;
        } else {
            int32_t level = *B(CPU_LEVEL);
            int by_distance = 0;
            if (level < 2) { how = SHORT_HOP; by_distance = level <= 0; }
            else if (level < 3) how = STAY_DOWN;
            else { how = LONG_HOP; by_distance = level >= 4; }
            if (by_distance) {
                int32_t up = S16(fighter + 22) - S16(fighter + F_FLOOR);
                if (up >= 48) {
                    how = (int)(random_with(c, (uint32_t)side, 0) & 3);
                    if (how != 0) how--;
                } else if (up >= 32) how = (random_with(c, (uint32_t)side, 1) & 1) ? SHORT_HOP : LONG_HOP;
                else how = LONG_HOP;
            }
        }
        length = how == STAY_DOWN ? 0xC : how == SHORT_HOP ? 0xA : 0xE;
    } else {
        ARG(0) = fighter; f_0887BC44(c);
        f_08821368(c);
        uint32_t r = c->r[2] & 3;
        how = (r & 1) == 0 ? STAY_DOWN : (r & 2) ? LONG_HOP : SHORT_HOP;
        length = how == STAY_DOWN ? 8 : 6;
    }
    if (how != STAY_DOWN) {
        uint32_t along = how == SHORT_HOP ? 0x10000u : 0x30000u;
        if ((int32_t)*W(fighter + F_SPEED_X) < 0) along = 0u - along;
        *W(fighter + F_SPEED_X) = along;
        *W(fighter + F_SPEED_Y) = how == SHORT_HOP ? 0x40000u : 0x60000u;
        *W(fighter + F_BRAKE_Y) = 0xFFFFA000u;
    }
    *B(fighter + F_RECOVERY) = (uint8_t)length;
    *B(fighter + 543) = (uint8_t)length; *H(fighter + 82) = (uint16_t)length;
    ARG(0) = fighter; ARG(1) = (uint32_t)S8(fighter + F_ID); ARG(2) = S8(fighter + 414) != 0 ? 0x232 : 0x230;
    f_0887C408(c);
    if (S8(fighter + F_CHARACTER) == 9 && S8(fighter + 540) != 0) *B(fighter + 656) = 4;
    ARG(0) = fighter; ARG(1) = 0x18; f_08861724(c);
}

/* (fighter): rising, the recovery starts once it may; otherwise, falling: landed it lies down (state
   1 / 1 / 2 / 0, +698, +541 and +539 cleared, on its floor, the landing cue), still in the air +270 set,
   +543 = 2, +586 / +587 cleared and ticked. */
SFA_FUNC(0885DA04, fall_or_recover) {
    gaddr fighter = ARG(0);
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) {
        ARG(0) = fighter; f_08866A84(c);
        if (c->r[2] != 0) { ARG(0) = fighter; f_08866D4C(c); return; }
    }
    ARG(0) = fighter; f_08862004(c);
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) return;
    if (c->r[2] != 0) {
        *B(fighter + 4) = 1; *B(fighter + 5) = 1; *B(fighter + 6) = 2; *B(fighter + 7) = 0;
        *B(fighter + 698) = 0; *B(fighter + 541) = 0; *B(fighter + 539) = 0; *B(fighter + F_AIRBORNE) = 0;
        *W(fighter + 20) = (uint32_t)S16(fighter + F_FLOOR) << 16;
        ARG(0) = fighter; f_0887C614(c);
    } else {
        *B(fighter + 270) = 1; *B(fighter + 543) = 2; *B(fighter + 586) = 0; *B(fighter + 587) = 0;
        ARG(0) = fighter; f_08861848(c);
    }
}

/* (fighter): the next step, +235, +696, +541 and +604 cleared, 0x08863130, +73 = -1, +74 = 1, its voice
   and the fall's first frame. */
SFA_FUNC(0885D9A0, fall_start) {
    gaddr fighter = ARG(0);
    *B(fighter + 235) = 0;
    *B(fighter + 7) = (uint8_t)(*B(fighter + 7) + 1);
    *B(fighter + 696) = 0; *B(fighter + 541) = 0; *B(fighter + 604) = 0;
    ARG(0) = fighter; f_08863130(c);
    *B(fighter + F_AIRBORNE) = 0xFF; *B(fighter + 74) = 1;
    ARG(0) = fighter; f_0885D0F0(c);
    ARG(0) = fighter; f_0885DA04(c);
}

/* ---- the bounce after a hit, the roll that gets it up -------------------------------------------- */

void f_08861724(Cpu *c);   /* (fighter, n): a move */
void f_08863208(Cpu *c);   /* (fighter): knocked out */

#define F_X            16            /* a word, 16.16 */
#define F_ANIM_ENDED   75            /* s8: below zero, the animation is over */
#define F_TIMER        82            /* s16 */
#define F_LIFE         112           /* s16 */
#define F_SPEED_X_AT   96

/* (fighter): after a hit, once it lands falling it bounces: the next step on the ground, +82 = 4,
   +239 / +270 set, its hit marks cleared, facing and 6.0 along the way it was moving, and move 0x1F;
   still in the air and falling, ticked. */
SFA_FUNC(0885E228, fighter_hit_bounce) {
    gaddr fighter = ARG(0);
    int landed = CALL1(f_08862004, fighter) != 0;
    if ((int32_t)*W(fighter + F_SPEED_Y) >= 0) return;
    if (!landed) { CALL1(f_08861848, fighter); return; }
    *B(fighter + 7) = (uint8_t)(*B(fighter + 7) + 1);
    *B(fighter + F_AIRBORNE) = 0;
    *W(fighter + 20) = (uint32_t)S16(fighter + F_FLOOR) << 16;
    *H(fighter + F_TIMER) = 4; *B(fighter + 239) = 1; *B(fighter + 270) = 1;
    static const uint16_t marks[] = { 560, 561, 562, 586, 587, 656 };
    for (unsigned i = 0; i < sizeof marks / sizeof marks[0]; i++) *B(fighter + marks[i]) = 0;
    if ((int32_t)*W(fighter + F_SPEED_X_AT) < 0) { *B(fighter + F_FACING) = 1; *W(fighter + F_SPEED_X_AT) = 0xFFFA0000u; }
    else { *B(fighter + F_FACING) = 0; *W(fighter + F_SPEED_X_AT) = 0x60000; }
    CALL2(f_08861724, fighter, 0x1F);
}

/* (fighter): rolling along; once the animation ends the wait runs down, and at its end: knocked out
   without life, with +702 move 0x19 (step 5, +239 cleared, +116 = 4), else up crouching facing the
   opponent (state 1 / 1 / 2 / 0, its marks cleared). Ticked otherwise. */
SFA_FUNC(0885E2F0, fighter_roll_getup) {
    gaddr fighter = ARG(0);
    *W(fighter + F_X) = *W(fighter + F_X) + *W(fighter + F_SPEED_X_AT);
    if (S8(fighter + F_ANIM_ENDED) >= 0) { CALL1(f_08861848, fighter); return; }
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left != 0) { CALL1(f_08861848, fighter); return; }
    if (S16(fighter + F_LIFE) < 0) CALL1(f_08863208, fighter);
    else if (S8(fighter + 702) != 0) {
        *B(fighter + 239) = 0; *B(fighter + 116) = 4; *B(fighter + 7) = 5;
        CALL2(f_08861724, fighter, 0x19);
    } else {
        *B(fighter + 4) = 1; *B(fighter + 5) = 1; *B(fighter + 6) = 2; *B(fighter + 7) = 0;
        *B(fighter + 539) = 0; *B(fighter + 239) = 0; *B(fighter + 541) = 0; *B(fighter + 698) = 0;
        *B(fighter + F_FACING) = *B(fighter + F_TOWARDS); *B(fighter + 696) = 1;
    }
}

/* ---- knocked out ------------------------------------------------------------------------------- */

void f_0886D29C(Cpu *c); void f_08867060(Cpu *c);

#define BATTLE_KO      0x092E1228u
#define F_OPPONENT_KD  92

/* (fighter): knocked out: state 1 / 6 / 0 / 0, its hit marks cleared, +599 set; 0x0886D29C while the
   opponent's +248 is under 8; in a round not yet over +126 / +778 cleared and, on a line-up, +579 /
   +671 set and +591 cleared; move 0x1B and 0x08867060. */
SFA_FUNC(08863208, fighter_ko_start) {
    gaddr fighter = ARG(0), other = *W(fighter + F_OPPONENT_KD);
    *B(fighter + 4) = 1; *B(fighter + 5) = 6; *B(fighter + 6) = 0; *B(fighter + 7) = 0;
    *B(fighter + 561) = 0; *B(fighter + 560) = 0; *B(fighter + 562) = 0; *B(fighter + 599) = 1;
    if (S8(other + 248) < 8) CALL1(f_0886D29C, fighter);
    if (S8(BATTLE_KO + 7) == 0) {
        *B(fighter + 126) = 0; *H(fighter + 778) = 0;
        if (S16(BATTLE_KO + 56) != 0) { *B(fighter + 579) = 1; *B(fighter + 671) = 1; *B(fighter + 591) = 0; }
    }
    CALL2(f_08861724, fighter, 0x1B);
    CALL1(f_08867060, fighter);
}

/* ---- launched into a knock-down, the heavy landing, landings counted once ---------------------- */

void f_0885C454(Cpu *c);   /* (fighter): knocked down */
void f_0885C350(Cpu *c);   /* (fighter): the heavy landing */
void f_0885C374(Cpu *c);   /* (fighter): the landing */
void f_08880C38(Cpu *c); void f_08880C54(Cpu *c); void f_0886314C(Cpu *c);

/* (fighter): +270 set, +586 = 0x7F, +568 set, then knocked down. */
SFA_FUNC(0885C3B8, move_knockdown_launch) {
    gaddr fighter = ARG(0);
    *B(fighter + 270) = 1; *B(fighter + 586) = 0x7F; *B(fighter + 568) = 1;
    f_0885C454(c);
}

/* (fighter): with life and without +698 a heavy landing (+655 = 0x16, +117 = 12); else knocked down. */
SFA_FUNC(0885C590, move_heavy_or_knockdown) {
    gaddr fighter = ARG(0);
    if (S8(fighter + 698) == 0 && S16(fighter + 112) >= 0) {
        *B(fighter + 655) = 0x16; *B(fighter + 117) = 0xC;
        f_0885C350(c);
    } else f_0885C454(c);
}

/* (fighter): landed (+116 = 4, +631 cleared, +656 = `mark`); the first time (`once`) `first`; voice 0x2C
   and the landing. */
static void landed_once(Cpu *c, uint8_t mark, uint32_t once, GuestFunc first) {
    gaddr fighter = ARG(0);
    *B(fighter + 116) = 4; *B(fighter + 631) = 0;
    int32_t seen = S8(fighter + once);
    *B(fighter + 656) = mark;
    if (seen == 0) { *B(fighter + once) = 1; CALL1(first, fighter); }
    CALL3(f_0887C408, fighter, (uint32_t)(int32_t)S8(fighter + F_ID), 0x2C);
    CALL1(f_0885C374, fighter);
}
SFA_FUNC(0885C660, move_land_once_561) { landed_once(c, 1, 561, f_08880C38); }
SFA_FUNC(0885C744, move_land_once_560) { landed_once(c, 2, 560, f_08880C54); }

/* (fighter): the wait runs down; at its end the next step, +73 = -1, 0x0886314C and move 0x15. */
SFA_FUNC(0885DCE4, move_timer_then_15) {
    gaddr fighter = ARG(0);
    int16_t left = (int16_t)(S16(fighter + F_TIMER) - 1);
    *H(fighter + F_TIMER) = (uint16_t)left;
    if (left != 0) return;
    *B(fighter + 7) = (uint8_t)(*B(fighter + 7) + 1); *B(fighter + F_AIRBORNE) = 0xFF;
    CALL1(f_0886314C, fighter);
    CALL2(f_08861724, fighter, 0x15);
}

/* ---- whether a fighter gets up early ---- */

#define G_HOLD_38      38
#define G_SIDES_53     53
#define B_HOLD_13      13            /* two bytes */
#define F_LIFE_GU      112           /* s16 */
#define F_Y_GU         22            /* s16 */
#define F_NO_EARLY     313
#define F_EARLY_ASKED  604           /* s8: the buttons have asked for it */
#define F_PRESSED_GU   760           /* u16 */
#define F_PRESSED_LAST 762           /* u16 */
#define F_HOLD_586     586
#define F_HOLD_587     587
#define F_HOLD_702     702
#define F_STATE_592GU  592
#define F_773_GU       773
#define CPU_CHANCES    0x08A22AA0u

void f_08877258(Cpu *c);   /* (fighter, chances): whether it happens, by the CPU's level */

/* Something holds the fighter down (the game, the battle, its own flags). */
static int held_down(gaddr fighter) {
    return (S8(GAME + G_HOLD_38) | S8(fighter + F_HOLD_702) | S8(fighter + F_HOLD_587) | S8(BATTLE_KO + B_HOLD_13 + 1)
            | S8(BATTLE_KO + B_HOLD_13) | S8(fighter + F_HOLD_586)) != 0;
}

/* (fighter): 1 when it gets up early. A person (not +313) once its buttons asked (two or three punches
   or kicks together; in mode 2 a side the game plays by needs no buttons unless its setting is 0 or 4)
   and nothing holds it: when it is higher above the floor than 0x10 / 0x20 / 0x30 by the direction held
   (in mode 2 by the setting: 1 0x20, 2 0x30, 3 0x10, 5 a random 0 - 0x30). The computer: nothing
   holding it, by its level's chance, and 48 higher. */
SFA_FUNC(08866A84, fighter_gets_up_early) {
    gaddr fighter = ARG(0);
    RETURN(0);
    if (S16(fighter + F_LIFE_GU) < 0) return;
    if (S8(fighter + F_IS_CPU) != 0) {
        if (held_down(fighter) || S8(fighter + F_773_GU) != 0) { RETURN(0); return; }
        if (S8(fighter + F_STATE_592GU) != 0) { RETURN(0); return; }
        ARG(0) = fighter; ARG(1) = CPU_CHANCES; f_08877258(c);
        if (c->r[2] == 0) { RETURN(0); return; }
        RETURN(S16(fighter + F_Y_GU) - S16(fighter + F_FLOOR) >= 48);
        return;
    }
    if (S8(fighter + F_NO_EARLY) != 0) return;
    int by_game = S8(GAME + 114) == 2 && (S8(GAME + G_SIDES_53) & (1 << (S8(fighter + F_ID) & 31))) == 0;
    if (S8(fighter + F_EARLY_ASKED) == 0) {
        uint32_t setting = *B(CPU_LEVEL);
        if (!by_game || setting == 0 || setting == 4) {
            uint32_t pressed = (uint32_t)(*H(fighter + F_PRESSED_GU) | *H(fighter + F_PRESSED_LAST)) & 0x70;
            if (pressed != 0x70 && pressed != 0x30 && pressed != 0x50 && pressed != 0x60) return;
        }
        *B(fighter + F_EARLY_ASKED) = 1;
    }
    if (held_down(fighter)) return;
    if (S8(fighter + F_STATE_592GU) != 0 && S8(fighter + F_773_GU) != 0) return;
    uint32_t need;
    if (by_game) {
        switch (*B(CPU_LEVEL)) {
        case 5:
            ARG(0) = 1; ARG(1) = 2; ARG(2) = 5; ARG(3) = 3; f_08821368(c);
            need = ((uint32_t)(((int32_t)c->r[2] % 4) << 4)) & 0xFFFF;
            if (need == 0) { RETURN(0); return; }
            break;
        case 2: need = 0x30; break;
        case 1: need = 0x20; break;
        default: need = 0x10; break;
        }
    } else {
        uint32_t held = *H(fighter + F_HELD) & 3;
        need = held == 0 ? 0x30 : (held & 2) ? 0x20 : 0x10;
    }
    RETURN((int32_t)need < (int32_t)((uint32_t)(S16(fighter + F_Y_GU) - S16(fighter + F_FLOOR)) & 0xFFFF));
}


void f_0885C350(Cpu *c);
void f_0885C374(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): +586 = 0x7F, +568 = 1, +116 = 8; when its +112 is not below zero, +538 set and +698 clear,
 * +655 = 0x16, +117 = 0xC and 0x0885C350; else +631 cleared and 0x0885C374 (0x20 frame). */
SFA_FUNC(0885C3E4, set_586_c350_or_c374) {
    c->r[29] -= 0x20;
    ARG(1) = 0x7F;
    ARG(2) = 1;
    *B(ARG(0) + 586) = 0x7F;
    *B(ARG(0) + 568) = 1;
    ARG(2) = (uint32_t)S16(ARG(0) + 112);
    ARG(1) = 8;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 116) = 8;
    if ((int32_t)ARG(2) >= 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 538);
        if (ARG(1) != 0) {
            ARG(1) = (uint32_t)S8(ARG(0) + 698);
            int set = ARG(1) != 0;
            ARG(1) = 0x16;
            if (!set) {
                ARG(2) = 0xC;
                *B(ARG(0) + 655) = 0x16;
                *B(ARG(0) + 117) = 0xC;
                f_0885C350(c);
                frame_out(c);
                return;
            }
        }
    }
    *B(ARG(0) + 631) = 0;
    f_0885C374(c);
    frame_out(c);
}



void f_08877258(Cpu *c);

/* A throw check's last part in its parent's 0x20 frame (s0 the fighter, a0 the partner): no
 * throw while any hold is up (+586, +773, the partner's +38, the round's 0x092E1228 +13 / +14,
 * +702, +587, +592), unless 0x08877258 finds the 0x08A22AA0 range, or within 48 of the floor;
 * else 1. */
SFA_FUNC(08866CBC, throw_check_last) {
    uint32_t x = c->r[16];
    const uint32_t R = 0x092E1228u;
    c->r[5] = (uint32_t)S8(x + 586);
    c->r[6] = (uint32_t)S8(x + 773);
    ARG(0) = (uint32_t)S8(ARG(0) + 38);
    c->r[5] |= c->r[6];
    c->r[7] = (uint32_t)S8(R + 14);
    c->r[6] = (uint32_t)S8(R + 13);
    c->r[8] = (uint32_t)S8(x + 702);
    c->r[6] |= c->r[7];
    c->r[5] |= c->r[6];
    c->r[6] = (uint32_t)S8(x + 587);
    ARG(0) |= c->r[8];
    ARG(0) |= c->r[6];
    ARG(0) |= c->r[5];
    int ok = ARG(0) == 0;
    if (ok) {
        ARG(0) = (uint32_t)S8(x + 592);
        c->r[5] = 0x08A20000u;
        ok = ARG(0) == 0;
    }
    if (ok) {
        ARG(0) = x; c->r[5] = 0x08A22AA0u;
        f_08877258(c);
        ok = c->r[2] != 0;
    }
    if (ok) {
        c->r[5] = (uint32_t)S16(x + 132);
        ARG(0) = (S16(x + 22) - (int32_t)c->r[5]) < 48;
        ok = ARG(0) == 0;
    }
    c->r[2] = ok ? 1 : 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


#include "../object/step.h"

void f_0885C350(Cpu *c);
void f_0885C374(Cpu *c);

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves148(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): knocked down with kind `k` (+116): alive (+112) with +538 and no +698, a heavy landing
   (+655 = 0x16, +117 = 12, 0x0885C350); else +631 cleared and the landing (0x0885C374). */
static void knockdown(Cpu *c, uint8_t k, uint32_t b_heavy, uint32_t b_land) {
    gaddr o = ARG(0);
    uint32_t ra;
    int32_t hp = S16(o + 112);
    frame_in(c, &ra);
    *B(o + 116) = k;
    if (hp >= 0 && S8(o + 538) != 0 && S8(o + 698) == 0) {
        *B(o + 655) = 0x16; *B(o + 117) = 0xC;
        call1(c, o, f_0885C350, b_heavy);
    } else { *B(o + 631) = 0; call1(c, o, f_0885C374, b_land); }
    frame_out_moves148(c, ra);
}

SFA_FUNC(0885C454, move_knockdown_4) { knockdown(c, 4, 0x0885C494u, 0x0885C4A8u); }

SFA_FUNC(0885C4B4, move_knockdown_8) { knockdown(c, 8, 0x0885C4F4u, 0x0885C508u); }


void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863748(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C56C(Cpu *c);

static void bump(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1_moves180(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void enter(Cpu *c, gaddr o, uint32_t sv[2]) {
    sv[0] = c->r[16]; sv[1] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1];
    c->r[16] = o;
}

static void leave(Cpu *c, const uint32_t sv[2]) { c->r[16] = sv[0]; c->r[31] = sv[1]; c->r[29] += 0x20; }

/* (fighter): after a hit, when 0x08862004 lands it falling: +7 on, 0x08863748, +73 cleared, +283 by 8,
   at the floor, move 0x16 of list 2, the landing cue (0x0887C56C) and (without +702) 0x0886E3CC (9, 8);
   else ticked. */
SFA_FUNC(0885DD48, fighter_hit_land) {
    gaddr o = ARG(0); uint32_t sv[2];
    enter(c, o, sv);
    call1_moves180(c, o, f_08862004, 0x0885DD5Cu);
    if (c->r[2] != 0 && (int32_t)*W(o + 100) < 0) {
        bump(o + 7);
        call1_moves180(c, o, f_08863748, 0x0885DD84u);
        int32_t k = S8(o + 283), floor = S16(o + 132);
        *B(o + 73) = 0;
        *B(o + 283) = (uint8_t)(k + 8);
        *W(o + 20) = (uint32_t)floor << 16;
        call2(c, o, 0x16, f_08861724, 0x0885DDACu);
        call1_moves180(c, o, f_0887C56C, 0x0885DDB4u);
        if (S8(o + 702) == 0) { ARG(0) = o; ARG(1) = 9; ARG(2) = 8; c->r[31] = 0x0885DDCCu; f_0886E3CC(c); }
    } else call1_moves180(c, o, f_08861848, 0x0885DDDCu);
    leave(c, sv);
}


void f_08861724(Cpu *c);
void f_08861848(Cpu *c);
void f_08863208(Cpu *c);

static void call1_moves186(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2_moves186(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in_moves186(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_moves186(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (fighter): down: the +283 wait runs down (ticked); out, knocked out without life, else +599 cleared,
   +7 steps on and move 0x19 of list 2. */
SFA_FUNC(0885DDEC, fighter_down_wait) {
    gaddr o = ARG(0); uint32_t ra;
    int8_t t = (int8_t)(S8(o + 283) - 1);
    frame_in_moves186(c, &ra);
    *B(o + 283) = (uint8_t)t;
    if (t != 0) call1_moves186(c, o, f_08861848, 0x0885DE14u);
    else if (S16(o + 112) < 0) call1_moves186(c, o, f_08863208, 0x0885DE34u);
    else {
        uint32_t st = *B(o + 7);
        *B(o + 599) = 0; *B(o + 7) = (uint8_t)(st + 1);
        call2_moves186(c, o, 0x19, f_08861724, 0x0885DE54u);
    }
    frame_out_moves186(c, ra);
}

