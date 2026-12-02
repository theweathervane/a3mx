/* A fighter's second set of inputs, kept in a part of its own (+0x3A0): the stick and buttons that
 * part answers to, for the characters whose moves read it.
 *
 * A player's come from the pad (0x08863A9C); the computer's from the part's +30 / +31, when its
 * button table says one is pressed.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"

void rt_call_indirect(Cpu *c, uint32_t addr);

void f_08939A98(Cpu *c); void f_08939A44(Cpu *c);
void f_08863A9C(Cpu *c);   /* (fighter, out): a player's stick and buttons, two bytes into out */

#define PART           0x3A0
#define P_CPU_STICK    30            /* two bytes */
#define P_READ         32

#define F_KICK         193
#define F_STRENGTH     194
#define F_78           78
#define F_CPU_BUTTONS  290           /* u16 */
#define F_IS_CPU       373
#define F_PRESSED      760           /* u16 */

#define CPU_BUTTON_CHECKS 0x08A70A00u /* by the low four bits of the computer's buttons */

/* (fighter): whether the computer presses one of the part's buttons, by its button table. */
SFA_FUNC(08939A98, cpu_buttons_tab) {
    gaddr fighter = ARG(0);
    gaddr check = *W(CPU_BUTTON_CHECKS + ((*H(fighter + F_CPU_BUTTONS) & 0xF) << 2));
    ARG(1) = check; ARG(2) = CPU_BUTTON_CHECKS;
    rt_call_indirect(c, check);
}

/* (fighter): the punch buttons pressed: a player's from the pad, the computer's from its table. */
SFA_FUNC(08938718, buttons_456) {
    gaddr fighter = ARG(0);
    if (S8(fighter + F_IS_CPU) == 0) { RETURN(*H(fighter + F_PRESSED) & 0x70); return; }
    RETURN(CALL1(f_08939A98, fighter) & 0xFFFF);
}

/* (fighter): the part's stick and buttons as two bytes (the low half of the answer), read through
   a buffer on the stack as the PSP code does, so the high half is what the stack held. */
SFA_FUNC(08939A44, part_stick) {
    gaddr fighter = ARG(0), part = fighter + PART;
    c->r[29] -= 0x20;
    gaddr buffer = c->r[29] + 16;
    *B(part + P_READ) = 0xFF;
    if (S8(fighter + F_IS_CPU) == 0) {
        CALL2(f_08863A9C, fighter, buffer);
    } else {
        *B(buffer) = (uint8_t)S8(part + P_CPU_STICK);
        *B(buffer + 1) = (uint8_t)S8(part + P_CPU_STICK + 1);
    }
    uint32_t stick = *W(buffer);
    c->r[29] += 0x20;
    RETURN(stick);
}

/* The part's stick, when there is something to read: the computer's when it presses one of its
   buttons, a player's when one of `buttons` is pressed. 1 with the stick read. */
static int read_part_stick(Cpu *c, gaddr fighter, uint32_t buttons, uint16_t *stick) {
    if (S8(fighter + F_IS_CPU) != 0) {
        if (CALL1(f_08939A98, fighter) == 0) return 0;
    } else if ((*H(fighter + F_PRESSED) & buttons) == 0) return 0;
    *stick = (uint16_t)CALL1(f_08939A44, fighter);
    return 1;
}

/* (fighter): the part's stick into +78 (on any of the six buttons). */
SFA_FUNC(08935F04, part_stick_78) {
    gaddr fighter = ARG(0);
    uint16_t stick;
    if (read_part_stick(c, fighter, 0x3F0, &stick)) *B(fighter + F_78) = (uint8_t)stick;
}

/* (fighter): the part's stick as the attack's strength and its kick flag (on any of the six). */
SFA_FUNC(08936470, part_stick_strength) {
    gaddr fighter = ARG(0);
    uint16_t stick;
    if (!read_part_stick(c, fighter, 0x3F0, &stick)) return;
    *B(fighter + F_STRENGTH) = (uint8_t)stick;
    *B(fighter + F_KICK) = (uint8_t)(stick >> 8);
}

/* (fighter): the part's stick into +78 and the part marked read (on the punches). */
SFA_FUNC(08938D40, part_stick_78p) {
    gaddr fighter = ARG(0);
    uint16_t stick;
    if (!read_part_stick(c, fighter, 0x70, &stick)) return;
    *B(fighter + F_78) = (uint8_t)stick;
    *B(fighter + PART + P_READ) = 1;
}


/* (obj): the count at +0x3A0 + 28 one down; whether it went below zero. */
SFA_FUNC(08939AD0, count_3bc_down) {
    ARG(0) += 0x3A0;
    ARG(1) = (uint32_t)S16(ARG(0) + 28) - 1u;
    ARG(2) = ARG(1) << 16;
    c->r[2] = (uint32_t)((int32_t)ARG(2) >> 16);
    *H(ARG(0) + 28) = (uint16_t)ARG(1);
    c->r[2] = (int32_t)RESULT < 0;
}



void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0887C614(Cpu *c);

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and `landed`; otherwise 0x08861848
   (0x20 frame). */
static void landed_turn_then(Cpu *c, GuestFn landed, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        c->r[31] = back_land; landed(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
static void by_62004_yes_c614(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (RESULT != 0) {
        c->r[31] = back + 16; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = back + 24; f_0886469C(c);
    } else {
        c->r[31] = back + 40; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08939390, landed_turn_j) { landed_turn_then(c, f_0886469C, 0x089393B4u, 0x089393C8u); }

SFA_FUNC(089398B0, by_62004_yes_c614_a) { by_62004_yes_c614(c, 0x089398C4u); }



void f_088616EC(Cpu *c);
void f_0886DEC8(Cpu *c);

/* (fighter): 0x088616EC (fighter, 0), or (fighter, 1) then 0x0886DEC8 when its +193 is set (0x20 frame). */
SFA_FUNC(089392F8, f16ec_by_193) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 193);
    if (ARG(1) == 0) {
        ARG(0) = o; ARG(1) = 0; call(c, f_088616EC, 0x0893931Cu);
    } else {
        ARG(0) = o; ARG(1) = 1; call(c, f_088616EC, 0x08939330u);
        ARG(0) = o; call(c, f_0886DEC8, 0x08939338u);
    }
    frame_s0_out(c);
}



void f_08869E20(Cpu *c);
void f_0886C2B4(Cpu *c);

/* (fighter): 1 when it is the player's (+373 clear) and both 0x08869E20 and 0x0886C2B4 say so; else 0 (0x20 frame). */
SFA_FUNC(08939984, player_and_two_checks) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 373);
    c->r[2] = 0;
    if (ARG(1) == 0) {
        ARG(0) = o; call(c, f_08869E20, 0x089399A4u);
        if (RESULT != 0) {
            ARG(0) = o; call(c, f_0886C2B4, 0x089399B4u);
            if (RESULT != 0) { c->r[2] = 1; frame_s0_out(c); return; }
        }
    }
    c->r[2] = 0;
    frame_s0_out(c);
}



/* (fighter): its count at +0x3BC one down; once it is below zero and +508 is 88 or more, +0x3BE = 1,
 * 2 or 3 by +508 (below 144, below 192, else) and v0 = 1; else v0 = 0. */
SFA_FUNC(08939B0C, count_3bc_band_by_508) {
    ARG(1) = ARG(0) + 0x3A0;
    ARG(2) = (uint32_t)S16(ARG(1) + 28) - 1;
    ARG(3) = ARG(2) << 16;
    *H(ARG(1) + 28) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 16);
    if ((int32_t)ARG(2) >= 0) { c->r[2] = 0; return; }
    ARG(0) = *H(ARG(0) + 508);
    ARG(2) = (int32_t)ARG(0) < 88;
    ARG(3) = (int32_t)ARG(0) < 144;
    if (ARG(2) != 0) { c->r[2] = 0; return; }
    if (ARG(3) != 0) ARG(2) = 1;
    else {
        ARG(0) = (int32_t)ARG(0) < 192;
        ARG(2) = ARG(0) != 0 ? 2 : 3;
    }
    *B(ARG(1) + 30) = (uint8_t)ARG(2);
    c->r[2] = 1;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (y +22 its floor +132; +20, +73 and +235
 * cleared) and 0x088616EC (fighter, 2); else 0x08861848 (0x20 frame). */
SFA_FUNC(08938E78, f2004_up_land_16ec_2) {
    gaddr o = frame_x_in(c);
    call(c, f_08862004, 0x08938E8Cu);
    if (RESULT == 0) {
        ARG(0) = o; call(c, f_08861848, 0x08938ED0u);
    } else {
        ARG(0) = *B(o + 7);
        ARG(1) = (uint32_t)S16(o + 132);
        ARG(0) += 1;
        *B(o + 7) = (uint8_t)ARG(0);
        *H(o + 22) = (uint16_t)ARG(1);
        *H(o + 20) = 0;
        *B(o + 73) = 0;
        *B(o + 235) = 0;
        ARG(0) = o; ARG(1) = 2; call(c, f_088616EC, 0x08938EC0u);
    }
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_0886E17C(Cpu *c);
void f_0887C408(Cpu *c);
void f_089376A8(Cpu *c);

/* (fighter): 0x089376A8 and 0x08861848; when its +77 is set, +7 one up, +77 cleared, and when its owner's
 * (+92) +698 is set +656 = 0x17 and 0x0887C408 (fighter, +337, 0x207); then 0x0886E17C (0x20 frame). */
SFA_FUNC(089395B8, f76a8_61848_if_77_c408_207) {
    gaddr o = frame_x_in(c);
    call(c, f_089376A8, 0x089395CCu);
    ARG(0) = o; call(c, f_08861848, 0x089395D4u);
    ARG(0) = (uint32_t)S8(o + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(o + 7);
        ARG(1) = *W(o + 92);
        ARG(0) += 1;
        *B(o + 7) = (uint8_t)ARG(0);
        *B(o + 77) = 0;
        ARG(0) = (uint32_t)S8(ARG(1) + 698);
        int set = ARG(0) != 0;
        ARG(0) = 0x17;
        if (set) {
            ARG(1) = (uint32_t)S8(o + 337);
            *B(o + 656) = 0x17;
            ARG(0) = o;
            ARG(2) = 0x207; call(c, f_0887C408, 0x08939614u);
        }
    }
    ARG(0) = o; call(c, f_0886E17C, 0x0893961Cu);
    frame_s0_out(c);
}

/* (fighter): +78 = 1 when bit 1 of +752 is set (else -1), +236 = 2, +235 cleared, steps 1, 0, 7, 0,
 * facing (+11) from +697, +196..+199 cleared. */
SFA_FUNC(089399E4, steps_1_0_7_by_752) {
    ARG(1) = *H(ARG(0) + 752) & 2;
    ARG(1) = ARG(1) != 0 ? 1 : 0xFFFFFFFFu;
    *B(ARG(0) + 78) = (uint8_t)ARG(1);
    *B(ARG(0) + 236) = 2;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 6) = 7;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 196) = 0;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 198) = 0;
    *B(ARG(0) + 199) = 0;
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0887C614(Cpu *c);

/* (fighter): 0x08862004; when it says so, +7 one up, it lands (+20 cleared, y +22 its floor +132; +73,
 * +235, +262 cleared), 0x0887C614 and 0x088616EC (fighter, 5); else 0x08861848 (0x20 frame). */
SFA_FUNC(089366E8, f2004_up_land_c614_16ec_5) {
    gaddr o = frame_x_in(c);
    call(c, f_08862004, 0x089366FCu);
    if (RESULT == 0) { ARG(0) = o; call(c, f_08861848, 0x0893674Cu); frame_s0_out(c); return; }
    ARG(0) = *B(o + 7);
    ARG(1) = (uint32_t)S16(o + 132);
    ARG(0) += 1;
    *B(o + 7) = (uint8_t)ARG(0);
    *H(o + 20) = 0;
    *H(o + 22) = (uint16_t)ARG(1);
    *B(o + 73) = 0;
    *B(o + 235) = 0;
    *B(o + 262) = 0;
    ARG(0) = o; call(c, f_0887C614, 0x08936730u);
    ARG(0) = o; ARG(1) = 5; call(c, f_088616EC, 0x0893673Cu);
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_08862004(Cpu *c);

/* (fighter): 0x08862004; once it is falling (+100 below zero), +262 cleared and steps 1, 0, 3, 1 when
 * its +386 is set, else +7 one up and 0x08861848; while rising, 0x08861848 (0x20 frame). */
SFA_FUNC(08938F88, f2004_falling_by_386) {
    gaddr o = frame_x_in(c);
    call(c, f_08862004, 0x08938F9Cu);
    ARG(0) = *W(o + 100);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S8(o + 386);
        *B(o + 262) = 0;
        if (ARG(0) != 0) {
            ARG(0) = 1;
            *B(o + 4) = 1;
            ARG(1) = 3;
            *B(o + 5) = 0;
            *B(o + 6) = 3;
            *B(o + 7) = 1;
            frame_s0_out(c); return;
        }
        ARG(0) = *B(o + 7) + 1u;
        *B(o + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = o; call(c, f_08861848, 0x08938FC8u);
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886E17C(Cpu *c);
void f_0887C614(Cpu *c);
void f_089376A8(Cpu *c);

/* (fighter): 0x089376A8 and 0x08861848; when its +77 is set, +7 one up, +77 cleared, its owner's (+92)
 * +16 cleared and 0x0886B144 (fighter, k when the owner's +698 is set, else 0x28); else 0x0886E17C
 * (0x20 frame). Two copies. */
static void f76a8_if_77_b144_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b[0]; f_089376A8(c);
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[4]; f_0886E17C(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    ARG(1) = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 77) = 0;
    ARG(0) = (uint32_t)S8(ARG(1) + 698);
    *H(ARG(1) + 16) = 0;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; ARG(1) = k; c->r[31] = b[3]; f_0886B144(c); }
    else { ARG(0) = c->r[16]; ARG(1) = 0x28; c->r[31] = b[2]; f_0886B144(c); }
    frame_s0_out(c);
}

SFA_FUNC(0893962C, f76a8_if_77_b144_27) {
    static const uint32_t b[5] = { 0x08939640u, 0x08939648u, 0x08939680u, 0x08939694u, 0x089396A4u };
    f76a8_if_77_b144_at(c, 0x27, b);
}

SFA_FUNC(089398FC, f76a8_if_77_b144_29) {
    static const uint32_t b[5] = { 0x08939910u, 0x08939918u, 0x08939950u, 0x08939964u, 0x08939974u };
    f76a8_if_77_b144_at(c, 0x29, b);
}

/* (fighter): 0x089376A8; once y (+22) is above its floor (+132), +7 one up, it lands (+73, +20, +16,
 * +656 cleared, y the floor), 0x0887C614, +74 = 1 and 0x08861848; else 0x0886E17C (0x20 frame). */
SFA_FUNC(089396B4, f76a8_land_c614_74) {
    gaddr o = frame_x_in(c);
    call(c, f_089376A8, 0x089396C8u);
    ARG(1) = (uint32_t)S16(o + 22);
    ARG(0) = (uint32_t)S16(o + 132);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(1) == 0) { ARG(0) = o; call(c, f_0886E17C, 0x08939724u); frame_s0_out(c); return; }
    ARG(1) = *B(o + 7);
    *B(o + 73) = 0;
    ARG(1) += 1;
    *B(o + 7) = (uint8_t)ARG(1);
    *H(o + 20) = 0;
    *H(o + 16) = 0;
    *H(o + 22) = (uint16_t)ARG(0);
    *B(o + 656) = 0;
    ARG(0) = o; call(c, f_0887C614, 0x08939704u);
    ARG(0) = 1;
    *B(o + 74) = 1;
    ARG(0) = o; call(c, f_08861848, 0x08939714u);
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_0886E17C(Cpu *c);

/* (fighter): unless the bytes at 0x092E122F or 0x092E1235 are set, once it is more than 0x10 above its
 * floor (+132, as unsigned halves), +78 = 1 (-1 with bit 0 of +752), step 0, facing (+11) from +697,
 * +196..+199 cleared and +235 = 1 (leaf). */
SFA_FUNC(0893909C, high_reset_78_by_752) {
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(1) + 7);
    ARG(1) = (uint32_t)S8(ARG(1) + 13);
    ARG(1) = ARG(2) | ARG(1);
    if (ARG(1) != 0) return;
    ARG(1) = (uint32_t)S16(ARG(0) + 132) + 0x10;
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) &= 0xFFFF;
    ARG(2) &= 0xFFFF;
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) == 0) return;
    ARG(2) = *H(ARG(0) + 752) & 1;
    int set = ARG(2) != 0;
    if (set) {
        ARG(2) = 0xFFFFFFFFu;
        *B(ARG(0) + 78) = 0xFF;
    } else {
        *B(ARG(0) + 78) = 1;
    }
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *B(ARG(0) + 196) = 0;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 198) = 0;
    *B(ARG(0) + 199) = 0;
    *B(ARG(0) + 235) = 1;
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, in the air (+73 = 1), +77 cleared and its
 * speeds set (+100 0x28000, +108 -0x4000, +96 0xA0000 with +104 -0x2000 its way, +11); then 0x0886E17C
 * (s0 kept, 0x20 frame). */
SFA_FUNC(08939528, f1848_if_77_leap_a0000_e17c) {
    gaddr o = frame_x_in(c);
    call(c, f_08861848, 0x0893953Cu);
    ARG(0) = (uint32_t)S8(o + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(o + 7);
        ARG(1) = 1;
        ARG(0) += 1;
        *B(o + 7) = (uint8_t)ARG(0);
        *B(o + 73) = 1;
        *B(o + 77) = 0;
        ARG(0) = 0x28000;
        *W(o + 100) = 0x28000;
        ARG(1) = 0xFFFFC000u;
        ARG(0) = *B(o + 11);
        *W(o + 108) = 0xFFFFC000u;
        if (ARG(0) != 0) {
            ARG(0) = 0xA0000;
            ARG(1) = 0xFFFFE000u;
        } else {
            ARG(0) = 0xFFF60000u;
            ARG(1) = 0x2000;
        }
        *W(o + 96) = ARG(0);
        *W(o + 104) = ARG(1);
    }
    ARG(0) = o; call(c, f_0886E17C, 0x089395A8u);
    frame_s0_out(c);
}



void f_08822EAC(Cpu *c);

/* (owner, kind, vx, vy): a new object 0x08822EAC (0x3B, 5) with +9 = 1, the owner (+88), +78 the kind,
 * +96 vx, +100 vy, +86 the owner's +337 and +164 the owner's (s0..s3 kept, 0x30 frame). */
SFA_FUNC(0893949C, spawn_3b_with_speed) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    c->r[18] = ARG(0);
    c->r[19] = ARG(1) << 24;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(3);
    c->r[17] = ARG(2);
    c->r[19] = (uint32_t)((int32_t)c->r[19] >> 24);
    ARG(0) = 0x3B;
    *W(c->r[29] + 32) = c->r[31];
    ARG(1) = 5; call(c, f_08822EAC, 0x089394D4u);
    ARG(0) = RESULT;
    ARG(1) = 1;
    if (ARG(0) != 0) {
        *B(ARG(0) + 9) = 1;
        *W(ARG(0) + 88) = c->r[18];
        *B(ARG(0) + 78) = (uint8_t)c->r[19];
        *W(ARG(0) + 96) = c->r[17];
        *W(ARG(0) + 100) = c->r[16];
        ARG(1) = (uint32_t)S8(c->r[18] + 337);
        *H(ARG(0) + 86) = (uint16_t)ARG(1);
        ARG(1) = *W(c->r[18] + 164);
        *W(ARG(0) + 164) = ARG(1);
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}


void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);

/* (fighter): 0x08862004; when it says so, +7 one up, it stands on its floor (+132), +73 and +235 cleared
 * and 0x088616EC (fighter, 2); else 0x088616EC (fighter, 7) within 16 of the floor, (fighter, 6) within
 * 32, otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08936594, f2004_land_or_near_floor_16ec) {
    gaddr o = frame_x_in(c);
    call(c, f_08862004, 0x089365A8u);
    ARG(0) = (uint32_t)S16(o + 132);
    if (RESULT != 0) {
        ARG(1) = *B(o + 7);
        *H(o + 20) = 0;
        ARG(1) += 1;
        *B(o + 7) = (uint8_t)ARG(1);
        *H(o + 22) = (uint16_t)ARG(0);
        *B(o + 73) = 0;
        *B(o + 235) = 0;
        ARG(0) = o;
        ARG(1) = 2; call(c, f_088616EC, 0x089365D8u);
        frame_s0_out(c); return;
    }
    ARG(1) = (uint32_t)S16(o + 22);
    ARG(0) = ARG(1) - ARG(0);
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) &= 0xFFFF;
    ARG(1) = (int32_t)ARG(0) < 17;
    int near16 = ARG(1) != 0;
    ARG(0) = (int32_t)ARG(0) < 33;
    if (near16) {
        ARG(0) = o;
        ARG(1) = 7; call(c, f_088616EC, 0x0893660Cu);
        frame_s0_out(c); return;
    }
    int near32 = ARG(0) != 0;
    ARG(0) = o;
    if (near32) { ARG(1) = 6; call(c, f_088616EC, 0x08936624u); }
    else { call(c, f_08861848, 0x08936634u); }
    frame_s0_out(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);

/* (fighter): once bit 7 of its +75 is set, +7 one up, in the air (+73 = 1), +100 = 0x50000, +108 =
 * -0x5000 and with bit 7 of +78 set +96 0x40000 and +104 -0x500 (else -0x38000 and 0x500), turned the
 * other way when it faces right (+11), and 0x088616EC (fighter, 4 or 3); until then 0x08861848 (0x20
 * frame). */
SFA_FUNC(08936644, by_75_leap_by_78_16ec) {
    frame_ra_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) >= 0) { call(c, f_08861848, 0x089366DCu); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 73) = 1;
    *W(ARG(0) + 100) = 0x50000;
    ARG(2) = 0xFFFFB000u;
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    *W(ARG(0) + 108) = 0xFFFFB000u;
    if ((int32_t)ARG(1) < 0) {
        ARG(3) = 4;
        ARG(1) = 0xFFFFFB00u;
        ARG(2) = 0x40000;
    } else {
        ARG(3) = 3;
        ARG(1) = 0x500;
        ARG(2) = 0xFFFC8000u;
    }
    c->r[8] = *B(ARG(0) + 11);
    if (c->r[8] != 0) {
        ARG(2) = 0 - ARG(2);
        ARG(1) = 0 - ARG(1);
    }
    *W(ARG(0) + 96) = ARG(2);
    *W(ARG(0) + 104) = ARG(1);
    ARG(1) = ARG(3); call(c, f_088616EC, 0x089366C8u);
    frame_out(c);
}

/* The same as 0x08936644 with +696 also cleared (0x20 frame). */
SFA_FUNC(08938EE0, by_75_leap_by_78_16ec_696) {
    frame_ra_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    if ((int32_t)ARG(1) >= 0) { call(c, f_08861848, 0x08938F7Cu); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 73) = 1;
    *B(ARG(0) + 696) = 0;
    *W(ARG(0) + 100) = 0x50000;
    ARG(2) = 0xFFFFB000u;
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    *W(ARG(0) + 108) = 0xFFFFB000u;
    if ((int32_t)ARG(1) < 0) {
        ARG(3) = 4;
        ARG(1) = 0xFFFFFB00u;
        ARG(2) = 0x40000;
    } else {
        ARG(3) = 3;
        ARG(1) = 0x500;
        ARG(2) = 0xFFFC8000u;
    }
    c->r[8] = *B(ARG(0) + 11);
    if (c->r[8] != 0) {
        ARG(2) = 0 - ARG(2);
        ARG(1) = 0 - ARG(1);
    }
    *W(ARG(0) + 96) = ARG(2);
    *W(ARG(0) + 104) = ARG(1);
    ARG(1) = ARG(3); call(c, f_088616EC, 0x08938F68u);
    frame_out(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886DEC8(Cpu *c);

/* (fighter): 0x0886469C when 0x08862004 holds; until bit 7 of +75 is set 0x08861848; then the special
 * 0x0886AE04 (fighter, 0x29), failing with +7 one up and the move 0x3D; else +7 = 3, it faces right unless
 * beyond the 0x08821330 object's x + 0xC0 (as halves, with +373 set) or by bits 0..1 of +362 (bit 1 set
 * faces left), the move 0x40 and 0x0886DEC8 (s0 kept, 0x20 frame). */
SFA_FUNC(08939790, special_29_face_40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); call(c, f_08862004, 0x089397A4u);
    if (RESULT != 0) {
        ARG(0) = c->r[16]; call(c, f_0886469C, 0x089398A0u);
        frame_s0_out(c); return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { call(c, f_08861848, 0x08939890u); frame_s0_out(c); return; }
    ARG(1) = 0x29; call(c, f_0886AE04, 0x089397C0u);
    if (RESULT == 0) {
        ARG(1) = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(1) = 0x3D; call(c, f_088616EC, 0x08939880u);
        frame_s0_out(c); return;
    }
    ARG(1) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    uint32_t b1, b2;
    if (ARG(1) != 0) {
        ARG(0) = c->r[16]; call(c, f_08821330, 0x089397DCu);
        *B(c->r[16] + 11) = 0;
        ARG(1) = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
        ARG(0) = ((uint32_t)S16(RESULT + 18) + 0xC0) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
        if (ARG(0) != 0) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
        b1 = 0x08939818u; b2 = 0x08939820u;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        ARG(1) = ARG(0) & 3;
        ARG(0) &= 2;
        if (ARG(1) != 0) {
            *B(c->r[16] + 11) = 0;
            if (ARG(0) != 0) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) + 1);
        }
        b1 = 0x08939858u; b2 = 0x08939860u;
    }
    ARG(0) = c->r[16];
    ARG(1) = 0x40; c->r[31] = b1; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886DEC8(c);
    frame_s0_out(c);
}



void f_0893917C(Cpu *c);
void f_089393D4(Cpu *c);
void f_08939734(Cpu *c);

/* (fighter): 0x08939734 at +192 2; else 0x089393D4 with +193, 0x0893917C without. */
SFA_FUNC(08939120, by_192_193_9734) {
    frame_ra_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 192);
    ARG(2) = 2;
    if (ARG(1) == ARG(2)) { call(c, f_08939734, 0x08939140u); }
    else {
        ARG(1) = (uint32_t)S8(ARG(0) + 193);
        if (ARG(1) != 0) { call(c, f_089393D4, 0x0893915Cu); }
        else { call(c, f_0893917C, 0x08939170u); }
    }
    frame_out(c);
}



void f_08837098(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08936594(Cpu *c);

/* (fighter): the state (+7) on, +262 set, 0x0886CA2C (fighter, 2), its pull (+108) down by 0x6000,
 * 0x08837098 and 0x08936594. */
SFA_FUNC(08936538, step7_jump_6594) {
    gaddr o = frame_x_in(c);
    ARG(0) = *B(o + 7) + 1;
    ARG(1) = 1;
    *B(o + 7) = (uint8_t)ARG(0);
    *B(o + 262) = (uint8_t)ARG(1);
    ARG(0) = o;
    ARG(1) = 2; call(c, f_0886CA2C, 0x08936568u);
    ARG(1) = *W(o + 108);
    ARG(0) = o;
    ARG(1) += 0xFFFFA000u;
    *W(o + 108) = ARG(1);
    call(c, f_08837098, 0x0893657Cu);
    ARG(0) = o; call(c, f_08936594, 0x08936584u);
    frame_s0_out(c);
}



void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_08938E78(Cpu *c);

/* (fighter): the state (+7) on, +262 set, 0x08837098, x speed (+96) halved, 0x0886CA2C (fighter,
 * 1), move 0x39 and 0x08938E78. */
SFA_FUNC(08938E10, step7_half_move39) {
    gaddr o = frame_x_in(c);
    ARG(0) = *B(o + 7) + 1;
    ARG(1) = 1;
    *B(o + 7) = (uint8_t)ARG(0);
    *B(o + 262) = (uint8_t)ARG(1);
    ARG(0) = o; call(c, f_08837098, 0x08938E3Cu);
    ARG(1) = *W(o + 96);
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 1);
    ARG(0) = o;
    *W(o + 96) = ARG(1);
    ARG(1) = 1; call(c, f_0886CA2C, 0x08938E54u);
    ARG(0) = o;
    ARG(1) = 0x39; call(c, f_088616EC, 0x08938E60u);
    ARG(0) = o; call(c, f_08938E78, 0x08938E68u);
    frame_s0_out(c);
}



void f_08939CD4(Cpu *c);

/* (fighter): 1 while +960 is set; else its +956 timer down and, when it wraps, +958 down: 1 with
 * 0x08939CD4 while that lasts, else 0. */
SFA_FUNC(08939B6C, timer_3bc_3be) {
    frame_ra_in(c);
    ARG(1) = ARG(0) + 0x3A0;
    ARG(2) = (uint32_t)S8(ARG(1) + 32);
    if (ARG(2) != 0) c->r[2] = 1;
    else {
        ARG(2) = (uint32_t)S16(ARG(1) + 28) - 1;
        ARG(3) = ARG(2) << 16;
        *H(ARG(1) + 28) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)((int32_t)ARG(3) >> 16);
        c->r[2] = 0;
        if ((int32_t)ARG(2) < 0) {
            ARG(2) = (uint32_t)S8(ARG(1) + 30) - 1;
            ARG(3) = ARG(2) << 24;
            *B(ARG(1) + 30) = (uint8_t)ARG(2);
            ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
            if ((int32_t)ARG(1) >= 0) { call(c, f_08939CD4, 0x08939BC4u); c->r[2] = 1; }
            else c->r[2] = 0;
        }
    }
    frame_out(c);
}



void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08864740(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0887C614(Cpu *c);
void f_089351BC(Cpu *c);
void f_0893909C(Cpu *c);
void f_0893949C(Cpu *c);

/* (fighter): 0x08862004; unless +373 is set, 0x089351BC set goes to 0x0893909C; landing (y below the
 * floor) grounds it at the floor with 0x0887C614 and 0x08864740; else 0x08861848. */
SFA_FUNC(08939000, land_4740) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    call(c, f_08862004, 0x08939014u);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; call(c, f_089351BC, 0x08939028u);
        if (RESULT != 0) { ARG(0) = c->r[16]; call(c, f_0893909C, 0x08939074u); goto done; }
    }
    ARG(1) = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(1) != 0) {
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 16) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; call(c, f_0887C614, 0x0893905Cu);
        ARG(0) = c->r[16]; call(c, f_08864740, 0x08939064u);
    } else { ARG(0) = c->r[16]; call(c, f_08861848, 0x0893908Cu); }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 clear the state (+7) on, the owner's +579 cleared and the three
 * 0x0893949C pieces (0x53..0x55); else 0x0886DEC8. */
SFA_FUNC(08939408, pieces_949c) {
    gaddr o = frame_x_in(c);
    call(c, f_08861848, 0x0893941Cu);
    ARG(0) = (uint32_t)S8(o + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(o + 7);
        ARG(1) = *W(o + 92);
        ARG(0) += 1;
        *B(o + 7) = (uint8_t)ARG(0);
        *B(o + 77) = 0;
        *B(ARG(1) + 579) = 0;
        ARG(0) = o; ARG(1) = 0x53; ARG(2) = 0; ARG(3) = 0;
        call(c, f_0893949C, 0x08939454u);
        ARG(0) = o; ARG(1) = 0x54; ARG(2) = 0xFFF90000u; ARG(3) = 0xFFFE0000u;
        call(c, f_0893949C, 0x08939468u);
        ARG(0) = o; ARG(1) = 0x55; ARG(2) = 0xFFEF0000u; ARG(3) = 0xFFFD0000u;
        call(c, f_0893949C, 0x0893947Cu);
    } else { ARG(0) = o; call(c, f_0886DEC8, 0x0893948Cu); }
    frame_s0_out(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_089392F8(Cpu *c);

/* (fighter): with +75 negative 0x0886A6D4 (0x26, or 0x27 with +193 set): set gives state 3 and
 * facing from the 0x08821330 side (+0xC0 below +18) with +373 set, else from the +362 bits 0..1;
 * then 0x089392F8; clear the state (+7) on and move 0x3B; with +75 not negative 0x08861848. */
SFA_FUNC(089391EC, face_then_92f8) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)ARG(1) >= 0) { ARG(0) = c->r[16]; call(c, f_08861848, 0x089392E8u); goto done; }
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    {
        int b = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!b) { ARG(1) = 0x26; call(c, f_0886A6D4, 0x0893921Cu); }
        else { ARG(1) = 0x27; call(c, f_0886A6D4, 0x0893922Cu); }
    }
    ARG(0) = RESULT;
    {
        int none = ARG(0) == 0;
        ARG(0) = 3;
        if (none) {
            ARG(1) = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            ARG(1) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(1);
            ARG(1) = 0x3B; call(c, f_088616EC, 0x089392D8u);
            goto done;
        }
    }
    ARG(1) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    if (ARG(1) != 0) {
        ARG(0) = c->r[16]; call(c, f_08821330, 0x0893924Cu);
        *B(c->r[16] + 11) = 0;
        ARG(0) = ((uint32_t)S16(RESULT + 18) + 0xC0) & 0xFFFF;
        ARG(1) = (uint32_t)S16(c->r[16] + 18) & 0xFFFF;
        ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 11) + 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; call(c, f_089392F8, 0x08939284u);
    } else {
        ARG(0) = *H(c->r[16] + 362);
        ARG(1) = ARG(0) & 3;
        ARG(0) &= 2;
        if (ARG(1) != 0) {
            *B(c->r[16] + 11) = 0;
            if (ARG(0) != 0) {
                ARG(0) = *B(c->r[16] + 11) + 1;
                *B(c->r[16] + 11) = (uint8_t)ARG(0);
            }
        }
        ARG(0) = c->r[16]; call(c, f_089392F8, 0x089392B8u);
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


#include "../object/step.h"

void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);

/* (obj): when its +o is set, its +fld one up and f1 (obj, k). Then f2 (obj). */
static void if_flag_up_call_then(Cpu *c, int o, int fld, uint32_t k, GuestFn f1, uint32_t b1, GuestFn f2, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) != 0) {
        ARG(1) = *B(c->r[16] + fld);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + fld) = (uint8_t)ARG(1);
        ARG(1) = k;
        c->r[31] = b1; f1(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = b2; f2(c);
    frame_s0_out(c);
}

SFA_FUNC(08939348, flag_up_08939348) { if_flag_up_call_then(c, 77, 7, 0x26u, f_0886B144, 0x08939378u, f_08861848, 0x08939380u); }



SFA_FUNC(08936504, step_08936504) { run_step(c, *B(ARG(0) + 7), 0x08A707FCu, 5, 0x0893652Cu); }

SFA_FUNC(08938DDC, step_08938DDC) { run_step(c, *B(ARG(0) + 7), 0x08A70990u, 5, 0x08938E04u); }

SFA_FUNC(089393D4, step_089393D4) { run_step(c, *B(ARG(0) + 7), 0x08A709B8u, 5, 0x089393FCu); }

SFA_FUNC(08939734, step_08939734) { run_step(c, *B(ARG(0) + 7), 0x08A709DCu, 5, 0x0893975Cu); }

