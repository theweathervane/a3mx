/* Two linked objects stepped together (a and b): a's step (+8) picks a handler from a table, unless
 * the link is being reset (a's +38 = 1) or held (+39).
 *
 * What the pair is has not been pinned down yet; offsets stay numbers until something shows what
 * they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"

void rt_call_indirect(Cpu *c, uint32_t addr);

void f_088249A0(Cpu *c);
void f_08821F58(Cpu *c);   /* (a, b, -1): the pair reset */

#define A_STEP        8             /* u16 */
#define A_RESET       38
#define A_HELD        39
#define A_72          72
#define B_14          14
#define B_15          15

/* (a, b): the link reset: a's +38 and +72 and b's +14 to -1, b's +15 cleared, then the pair reset. */
SFA_FUNC(088249A0, link_reset) {
    gaddr a = ARG(0), b = ARG(1);
    *B(a + A_RESET) = 0xFF; *B(b + B_14) = 0xFF; *B(a + A_72) = 0xFF;
    *B(b + B_15) = 0;
    CALL3(f_08821F58, a, b, 0xFFFFFFFFu);
}

/* A link step through a table of handlers. */
static void link_step(Cpu *c, gaddr table) {
    gaddr a = ARG(0), b = ARG(1);
    if (S8(a + A_RESET) == 1) { CALL2(f_088249A0, a, b); return; }
    if (S8(a + A_HELD) != 0) return;
    gaddr handler = *W(table + ((uint32_t)*H(a + A_STEP) << 2));
    ARG(0) = a; ARG(1) = b; ARG(2) = b; ARG(3) = handler;
    rt_call_indirect(c, handler);
}

/* (a, b) */
SFA_FUNC(0882538C, link_step_e218) { link_step(c, 0x08A0E218u); }
SFA_FUNC(08826ADC, link_step_e284) { link_step(c, 0x08A0E284u); }

/* ---- the link play's next course ---- */

#define LINK_PLAY      0x09517A78u   /* +852 the course's stages, +856 its number, +858 a bit for each
                                        course used up, +860 the stage reached, +864 a bit for each way
                                        on from it, +868 a word of open stages by course, +892 the
                                        stage's number */
#define COURSE_TABLES  0x08A11DDCu   /* u32 by course */
#define FIRST_STAGE    0x08A12068u

/* (a, b): the first of the six courses not used up is taken (6 when all are), its stages noted, and
   from the first stage the walk goes down: at each stage (its three ways on at +8, +12, +16, below 0
   for none) the first way whose stage is open in the course's word is followed. A stage whose first two
   ways are both closed off uses the course up, and the pick starts again. Where no way is open the walk
   ends: the stage's number and place are kept, with a bit for each way on from it. Gives the number. */
SFA_FUNC(088386B0, link_course_pick) {
    uint32_t a = ARG(0), b = ARG(1);
    uint32_t used = (uint32_t)S8(LINK_PLAY + 858), n = 0;
    while (n < 6 && (used & (1u << n)) != 0) n++;
    *B(LINK_PLAY + 856) = (uint8_t)n;
    *B(LINK_PLAY + 857) = 0;
    *W(LINK_PLAY + 852) = *W(COURSE_TABLES + 4 * n);
    gaddr table = *W(LINK_PLAY + 852), stage = FIRST_STAGE;
    uint32_t number = 0;
    for (;;) {
        if ((int32_t)*W(stage + 8) < 0 && (int32_t)*W(stage + 12) < 0) {
            *B(LINK_PLAY + 858) = (uint8_t)(used | (1u << (n & 31)));
            ARG(0) = a; ARG(1) = b; f_088386B0(c);
            return;
        }
        int found = 0;
        for (uint32_t k = 0; k < 3 && !found; k++) {
            int32_t next = (int32_t)*W(stage + 8 + 4 * k);
            if (next < 0 || (*W(LINK_PLAY + 4 * n + 868) & (1u << ((uint32_t)next & 31))) == 0) continue;
            stage = *W(table + 4 * (uint32_t)next);
            number = (uint32_t)next;
            found = 1;
        }
        if (!found) break;
    }
    *H(LINK_PLAY + 892) = (uint16_t)number;
    *W(LINK_PLAY + 860) = stage;
    *W(LINK_PLAY + 864) = 0;
    for (uint32_t k = 0; k < 3; k++) {
        int32_t next = (int32_t)*W(stage + 8 + 4 * k);
        if (next >= 0) *W(LINK_PLAY + 864) |= 1u << ((uint32_t)next & 31);
    }
    RETURN(number);
}

/* ---- the link game's screen before a fight ---- */

#define LINK_STATE_L   0x09523980u   /* the network state */

void f_08821F9C(Cpu *c); void f_08813770(Cpu *c); void f_08814ED8(Cpu *c); void f_0887C6E4(Cpu *c);
void f_089E11C8(Cpu *c); void f_088969BC(Cpu *c); void f_08823338(Cpu *c); void f_088D5E7C(Cpu *c);
void f_08822EAC(Cpu *c); void f_088157A0(Cpu *c); void f_088E3604(Cpu *c); void f_0882235C(Cpu *c);
void f_08823304(Cpu *c); void f_08822934(Cpu *c); void f_0880AA74(Cpu *c); void f_088E336C(Cpu *c);
void f_0882DD5C(Cpu *c);

/* (a, b): the screen that shows the two sides before a link fight is made: the screens before
   are put away, the music 0x132 started, a block of 0x200 bytes copied to 0x092DF980, a voice
   asked for, and its objects made: six of kind 6, then, when the routine at 0x088D5E7C says
   so, a wait of 0x1E0 frames (a's +20, with +22 at 2), else two of kind 0x10. Then for the two
   sides' fighters (b's +112 and +116): one object of kind 0x98 by the first's +337 (or the
   fifth kind when neither has +426 set), noting which at +41 of the link's record, and for each
   fighter three objects numbered 0 to 2 and one more, each pointing at the fighter.  */
SFA_FUNC(088E97A4, link_versus_screen_start) {
    gaddr a = ARG(0), b = ARG(1);
    f_08821F9C(c);
    f_08813770(c);
    f_08814ED8(c);
    ARG(0) = 0x132; f_0887C6E4(c);
    *H(a + 6) = 0;
    *H(b + 102) = 0;
    ARG(0) = 0x092DF980u; ARG(1) = *W(0x092D9E20u); ARG(2) = 0x200; f_089E11C8(c);
    ARG(0) = 0x68D; ARG(1) = 0; ARG(2) = 4; f_088969BC(c);
    static const uint8_t kinds[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    for (uint32_t i = 0; i < 6; i++) { ARG(0) = 6; ARG(1) = kinds[i]; f_08823338(c); }
    f_088D5E7C(c);
    if (RESULT != 0) {
        *H(a + 20) = 0x1E0;
        *H(a + 22) = 2;
    } else {
        ARG(0) = 0x10; ARG(1) = 0; f_08823338(c);
        ARG(0) = 0x10; ARG(1) = 1; f_08823338(c);
    }
    gaddr first = *W(b + 112), second = *W(b + 116);
    if (S16(first + 426) == 0 && S16(second + 426) == 0) {
        ARG(0) = 0x98; ARG(1) = 5; f_08822EAC(c);
        *B(LINK_STATE_L + 41) = 3;
    } else {
        ARG(0) = 0x98; ARG(1) = (uint32_t)S8(first + 337) + 3; f_08822EAC(c);
        *B(LINK_STATE_L + 41) = (uint8_t)(S8(first + 337) + 1);
    }
    for (int side = 0; side < 2; side++) {
        gaddr fighter = side == 0 ? first : second;
        for (uint32_t n = 0; n < 3; n++) {
            ARG(0) = 0x98; ARG(1) = 2; f_08822EAC(c);
            *B(RESULT + 10) = (uint8_t)n;
            *W(RESULT + 92) = fighter;
        }
        ARG(0) = 0x98; ARG(1) = 6; f_08822EAC(c);
        *W(RESULT + 92) = fighter;
    }
    ARG(0) = (uint32_t)S16(LINK_STATE_L + 52);
    *H(b + 56) = (uint16_t)ARG(0);
    f_088157A0(c);
}

/* (a, b): the link game's step before a fight, once the routine at 0x088E3604 says the two
   machines are ready: the screens are cleared and b's +56 set from the link's record. Outside
   kind 6 (a's +114), when the routine at 0x088D5E7C says so, the step goes on two with +22 at
   2. Else a wait of 0x4B0 frames is set (+20, with +22 at 1) and the step goes on one: kind 6
   makes the screen of the two sides, the others make two objects of kind 1 (one from each
   side of the screen). */
SFA_FUNC(088E998C, link_before_fight_step) {
    gaddr a = ARG(0), b = ARG(1);
    f_088E3604(c);
    if (RESULT != 0) {
        f_0882235C(c);
        f_08823304(c);
        *H(b + 56) = (uint16_t)S16(LINK_STATE_L + 52);
        int skip = 0;
        ARG(0) = (uint32_t)S8(a + 114);
        if (S8(a + 114) != 6) {
            f_088D5E7C(c);
            if (RESULT != 0) {
                ARG(0) = a; f_08822934(c);
                f_0880AA74(c);
                *H(a + 22) = 2;
                *H(a + 4) = (uint16_t)(*H(a + 4) + 2);
                skip = 1;
            }
        }
        if (!skip) {
            ARG(0) = a; ARG(1) = 0; f_088E336C(c);
            *H(a + 20) = 0x4B0;
            *H(a + 22) = 1;
            if (S8(a + 114) == 6) {
                ARG(0) = a; ARG(1) = b; f_088E97A4(c);
            } else {
                ARG(0) = 1; ARG(1) = 0; f_08823338(c);
                gaddr made = RESULT;
                if (made != 0) {
                    *W(made + 8) = 0x00F00000u;
                    *W(made + 108) = 0;
                    *W(made + 116) = 0x00F00000u;
                    *H(made + 26) = 0x38;
                }
                ARG(0) = 1; ARG(1) = 0; f_08823338(c);
                made = RESULT;
                if (made != 0) {
                    *W(made + 8) = 0xFFF00000u;
                    *W(made + 108) = 0x30000;
                    *W(made + 116) = 0x180000;
                    *H(made + 26) = 0x30;
                }
                f_0882DD5C(c);
            }
            *H(a + 4) = (uint16_t)(*H(a + 4) + 1);
        }
    }
}


void f_08855BD8(Cpu *c);

/* (obj): its step (+8, a half-word) one up and +20 = 180, then 0x08855BD8 on it (0x10 frame, the
   return address at +0). */
SFA_FUNC(08826B54, obj_next_step_b4_then_55bd8) {
    frame_ra_in_at(c, 0x10, 0);
    ARG(1) = *H(ARG(0) + 8) + 1u;
    ARG(2) = 0xB4;
    *H(ARG(0) + 8) = (uint16_t)ARG(1);
    *H(ARG(0) + 20) = 0xB4;
    call(c, f_08855BD8, 0x08826B74u);
    frame_out_at(c, 0x10, 0);
}



/* (data, fighter, mode): the round side's 0x354-byte block (bit 0 of the byte at 0x08E75945: 0x09358528
 * set, else 0x0935887C) copied to the data (mode 0, the fighter's +352 taken from its +784 entry's +8) or
 * filled from it (mode 1, the fighter's +338, +386 and +376 from data bytes 1..3); other modes copy the
 * data to the mode value as an address, as the original does (leaf). */
SFA_FUNC(088389A0, side_block_copy_by_mode) {
    ARG(3) = 1;
    if (ARG(2) == 0) {
        ARG(2) = ARG(0);
        ARG(0) = (uint32_t)S8(0x08E75945u) & 1;
        ARG(3) = 0x09358410u;
        ARG(0) = ARG(0) != 0 ? ARG(3) + 0x118 : ARG(3) + 0x46C;
        ARG(3) = *W(ARG(1) + 784);
        ARG(3) = *W(ARG(3) + 8);
        *W(ARG(1) + 352) = ARG(3);
        ARG(1) = 0;
    } else if (ARG(2) != ARG(3)) {
        ARG(1) = 0;
    } else {
        ARG(2) = (uint32_t)S8(0x08E75945u) & 1;
        ARG(3) = 0x09358410u;
        ARG(2) = ARG(2) != 0 ? ARG(3) + 0x118 : ARG(3) + 0x46C;
        ARG(3) = (uint32_t)S8(ARG(0) + 1);
        *B(ARG(1) + 338) = (uint8_t)ARG(3);
        ARG(3) = (uint32_t)S8(ARG(0) + 2);
        *B(ARG(1) + 386) = (uint8_t)ARG(3);
        ARG(3) = (uint32_t)S8(ARG(0) + 3);
        *B(ARG(1) + 376) = (uint8_t)ARG(3);
        ARG(1) = 0;
    }
    do {
        ARG(3) = *B(ARG(0));
        ARG(1) += 1;
        *B(ARG(2)) = (uint8_t)ARG(3);
        ARG(0) += 1;
        ARG(3) = ARG(1) < 0x354u;
        ARG(2) += 1;
    } while (ARG(3) != 0);
}



void f_0882B8EC(Cpu *c);

/* The +20 wait of s0 down by one, or, when 0x0882B8EC said go (r2) or the wait ran out, +20 clear and
 * the +8 step on; 1 when it stepped. */
static int wait20_or_step(Cpu *c) {
    if (RESULT != 0) {
        ARG(0) = *H(c->r[16] + 8);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 20) - 1;
        ARG(1) = ARG(0) << 16;
        *H(c->r[16] + 20) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
        if (ARG(0) != 0) return 0;
        ARG(0) = *H(c->r[16] + 8);
    }
    *H(c->r[16] + 20) = 0;
    ARG(0) += 1;
    *H(c->r[16] + 8) = (uint16_t)ARG(0);
    return 1;
}

/* (mode, round): for a round with a fighter (+155, or mode 7 with +79) the fighter (+112) and its rival
 * (0x092E3EA0 / 0x092E4338 by +337): unless the mode's +59 bit 1, each counter (+112 / +114 to the +420
 * end) one on (the rival's for +79 4 or 5); then 0x0882B8EC or the +20 wait steps the mode on (+8), and
 * a step puts the counters back to +420 (the rival's for +79 4 / 5); without a fighter only the step
 * (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(08826B80, round_counters_step) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x30);
    ARG(2) = (uint32_t)S8(ARG(0) + 114);
    frame_keep_s(c, 16, 0);
    ARG(3) = 7;
    s0 = set_s(c, 0, ARG(0));
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    frame_keep_ra(c, 32);
    s1 = set_s(c, 1, ARG(1));
    int fighter = ARG(2) == ARG(3) && S8(s1 + 79) != 0;
    if (!fighter) {
        ARG(0) = (uint32_t)S8(s1 + 155);
        fighter = ARG(0) != 0;
        ARG(0) = s0;
        if (!fighter) {
            ARG(1) = s1;
            call(c, f_0882B8EC, 0x08826CF4u);
            wait20_or_step(c);
            goto out;
        }
    }
    s2 = set_s(c, 2, *W(s1 + 112));
    s3 = set_s(c, 3, S8(s2 + 337) != 0 ? 0x092E3EA0u : 0x092E4338u);
    ARG(0) = s0;
    if ((S8(s0 + 59) & 1) == 0) {
        ARG(1) = (uint32_t)S16(s2 + 112);
        ARG(0) = (uint32_t)S16(s2 + 420);
        ARG(3) = 0xFFFFFFFFu;
        ARG(2) = 4;
        if (ARG(1) != ARG(3) && ARG(1) != ARG(0)) {
            ARG(0) = (uint32_t)S16(s2 + 114);
            ARG(1) += 1;
            *H(s2 + 112) = (uint16_t)ARG(1);
            ARG(0) += 1;
            *H(s2 + 114) = (uint16_t)ARG(0);
        }
        ARG(0) = (uint32_t)S8(s1 + 79);
        ARG(1) = 5;
        if (ARG(0) == ARG(2) || ARG(0) == ARG(1)) {
            ARG(1) = (uint32_t)S16(s3 + 112);
            ARG(0) = (uint32_t)S16(s3 + 420);
            if (ARG(1) != ARG(3) && ARG(1) != ARG(0)) {
                ARG(0) = (uint32_t)S16(s3 + 114);
                ARG(1) += 1;
                *H(s3 + 112) = (uint16_t)ARG(1);
                ARG(0) += 1;
                *H(s3 + 114) = (uint16_t)ARG(0);
            }
        }
        ARG(0) = s0;
    }
    ARG(1) = s1;
    call(c, f_0882B8EC, 0x08826C6Cu);
    if (wait20_or_step(c)) {
        ARG(1) = (uint32_t)S16(s2 + 112);
        s0 = set_s(c, 0, 0xFFFFFFFFu);
        ARG(0) = 4;
        if (ARG(1) != s0) {
            ARG(1) = (uint32_t)S16(s2 + 420);
            *H(s2 + 114) = (uint16_t)ARG(1);
            *H(s2 + 112) = (uint16_t)ARG(1);
        }
        s1 = set_s(c, 1, (uint32_t)S8(s1 + 79));
        int rival = s1 == ARG(0);
        ARG(0) = 5;
        if (rival || s1 == ARG(0)) {
            ARG(0) = (uint32_t)S16(s3 + 112);
            if (ARG(0) != s0) {
                ARG(0) = (uint32_t)S16(s3 + 420);
                *H(s3 + 114) = (uint16_t)ARG(0);
                *H(s3 + 112) = (uint16_t)ARG(0);
            }
        }
    }
out:
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}



void f_088389A0(Cpu *c);
void f_08839014(Cpu *c);
void f_08839E40(Cpu *c);

/* (round, fighter): a fighter's turn set-up in the round block 0x09517A78: the turn's entry
 * (+852 by the turn +892, kept at +860, the turn copied to +894) and the round flag (+868 by
 * +856 against the turn's bit) give +899; +920 / +900 / +898 cleared. With the round's +53 bit
 * the two side blocks 0x092E3EA0 / 0x092E4338 swap. Then 0x088389A0, 0x08839E40 and 0x08839014,
 * the fighter's +17 cleared, and +864 rebuilt from the entry's three slot numbers (+8 / +12 /
 * +16, each set bit when not negative). A 0x40 frame keeping s0..s6. */
SFA_FUNC(08838830, turn_setup) {
    gaddr s6 = get_s(c, 6);
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0);
    gaddr sp = frame_alloc(c, 0x40);
    t0 = get_reg(c, R_T0);
    *W(sp + 48) = s4;
    const uint32_t T = 0x09517A78u;
    s4 = set_s(c, 4, T);
    int32_t turn = S16(T + 892);
    t0 = set_reg(c, R_T0, (uint32_t)S8(T + 856));
    *W(sp + 52) = s5;
    uint32_t ent = *W(*W(T + 852) + ((uint32_t)turn << 2));
    t0 = get_reg(c, R_T0);
    s5 = set_s(c, 5, ent);
    *W(T + 860) = ent;
    *W(sp + 32) = s0;
    uint32_t r = ARG(0);
    s0 = set_s(c, 0, r);
    *H(T + 894) = (uint16_t)turn;
    *W(sp + 56) = s6;
    ARG(3) = *W(T + (t0 << 2) + 868);
    s6 = set_s(c, 6, 1);
    *W(sp + 44) = s3;
    ARG(0) = 0x092E3EA0u;
    ARG(2) = ARG(3) & (1u << ((uint32_t)turn & 31));
    *W(sp + 40) = s2;
    s2 = set_s(c, 2, 0x092E3EA0u);
    s3 = set_s(c, 3, 0x092E4338u);
    *W(sp + 36) = s1;
    *W(sp + 60) = return_address(c);
    s1 = set_s(c, 1, ARG(1));
    *B(T + 899) = ARG(2) != 0 ? 1 : 0;
    *W(T + 920) = 0;
    *B(T + 900) = 0;
    *B(T + 898) = 0;
    ARG(1) = (uint32_t)S8(r + 53) & 1;
    if (ARG(1) == 0) { s2 = set_s(c, 2, 0x092E4338u); s3 = set_s(c, 3, 0x092E3EA0u); }
    ARG(0) = T; ARG(1) = s2; ARG(2) = 0;
    call(c, f_088389A0, 0x088388F4u);
    ARG(0) = r; ARG(1) = s1; ARG(2) = T; ARG(3) = s2; t0 = set_reg(c, R_T0, s3);
    call(c, f_08839E40, 0x0883890Cu);
    ARG(0) = r; ARG(1) = s1; ARG(2) = T;
    call(c, f_08839014, 0x0883891Cu);
    *B(s1 + 17) = 0;
    *W(T + 864) = 0;
    s0 = set_s(c, 0, *W(ent + 8));
    if ((int32_t)s0 >= 0) { ARG(1) = 1u << (s0 & 31); *W(T + 864) |= ARG(1); }
    ARG(0) = *W(ent + 12);
    if ((int32_t)ARG(0) >= 0) { ARG(1) = *W(T + 864); ARG(0) = ARG(1) | (1u << (ARG(0) & 31)); *W(T + 864) = ARG(0); }
    s5 = set_s(c, 5, *W(ent + 16));
    if ((int32_t)s5 >= 0) { ARG(1) = 1u << (s5 & 31); ARG(0) = *W(T + 864) | ARG(1); *W(T + 864) = ARG(0); }
    s0 = set_s(c, 0, *W(sp + 32));
    s1 = set_s(c, 1, *W(sp + 36));
    s2 = set_s(c, 2, *W(sp + 40));
    s3 = set_s(c, 3, *W(sp + 44));
    s4 = set_s(c, 4, *W(sp + 48));
    s5 = set_s(c, 5, *W(sp + 52));
    s6 = set_s(c, 6, *W(sp + 56));
    set_return_address(c, *W(sp + 60));
    frame_free(c, 0x40);
}



void f_08838D48(Cpu *c);
void f_08839014(Cpu *c);
void f_08839E40(Cpu *c);

/* (round, fighter): the turn set-up of a team or tag round (0x09517A78). The four side blocks'
 * +815 flags clear; the round's entry is the fixed 0x08A1207C one (+936 and the +944 slot);
 * 0x08839E40 (the two front sides swapped by the round's +53 bit) and 0x08839014 run, and the
 * fighter's +17 clears. Then by the mode +904 the waiting partners (+924, +928) are brought in
 * through 0x08838D48 into the panels 0x0951CE68 / 0x0951D910 (front, by the +53 side) or
 * 0x0951E3B8 / 0x0951EE60 (back), each marking its side block's +815. A 0x40 frame keeping
 * s0..s6. */
SFA_FUNC(08838A54, team_turn_setup) {
    gaddr s6 = get_s(c, 6);
    gaddr s5 = get_s(c, 5);
    gaddr s4 = get_s(c, 4);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    gaddr sp = frame_alloc(c, 0x40);
    static const uint32_t side[4] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x092E4C68u };
    *W(sp + 44) = s3;
    *W(sp + 48) = s4;
    *W(sp + 52) = s5;
    *W(sp + 56) = s6;
    for (int k = 0; k < 4; k++) { c->r[19 + k] = side[k]; *B(side[k] + 815) = 0; }
    uint32_t round = ARG(0), fighter = ARG(1);
    ARG(2) = (uint32_t)S8(round + 53);
    *W(sp + 32) = s0;
    *W(sp + 40) = s2;
    s0 = set_s(c, 0, round);
    const uint32_t T = 0x09517A78u;
    s2 = set_s(c, 2, T);
    int p2 = (ARG(2) & 1) != 0;
    *W(sp + 36) = s1;
    *W(sp + 60) = return_address(c);
    s1 = set_s(c, 1, fighter);
    ARG(3) = p2 ? side[0] : side[1];
    c->r[8] = p2 ? side[1] : side[0];
    const uint32_t ent = 0x08A1207Cu;
    *W(ent) = *W(T + 936);
    ARG(0) = (uint32_t)S16(T + 944);
    ARG(1) = ent;
    *B(ent + 4) = (uint8_t)ARG(0);
    *W(T + 860) = ent;
    *W(T + 920) = 0;
    *B(T + 900) = 0;
    *B(T + 898) = 0;
    ARG(0) = round; ARG(1) = fighter; ARG(2) = T;
    call(c, f_08839E40, 0x08838B18u);
    ARG(0) = round; ARG(1) = fighter; ARG(2) = T;
    call(c, f_08839014, 0x08838B28u);
    *B(fighter + 17) = 0;
    int32_t mode = S8(T + 904);
    ARG(0) = (uint32_t)mode;
    *W(T + 864) = 0;
    const uint32_t front1 = 0x0951CE68u, front2 = 0x0951D910u, back1 = 0x0951E3B8u, back2 = 0x0951EE60u;
    if (mode == 0) {
        if (*W(T + 924) == 0) goto out;
        s0 = set_s(c, 0, 1);
        int f2 = S8(round + 53) & 1;
        *B(side[f2 ? 1 : 0] + 815) = 1;
        ARG(0) = f2 ? front2 : front1; ARG(1) = *W(T + 924);
        call(c, f_08838D48, f2 ? 0x08838B68u : 0x08838B84u);
        goto out;
    }
    s1 = set_s(c, 1, 1);
    ARG(1) = 3;
    int pair = mode == 1 || mode == 3;
    if (mode != 1) ARG(1) = 4;
    if (!pair) {
        ARG(1) = 5;
        if (mode != 4 && mode != 5) goto out;
    }
    if (*W(T + 924) != 0) {
        *B(side[2] + 815) = 1;
        ARG(0) = back1; ARG(1) = *W(T + 924);
        call(c, f_08838D48, pair ? 0x08838BC0u : 0x08838C18u);
    }
    ARG(0) = *W(T + 928);
    if (ARG(0) == 0) goto out;
    if (pair) {
        *B(side[3] + 815) = 1;
        ARG(0) = back2; ARG(1) = *W(T + 928);
        f_08838D48(c);
    } else {
        int f2 = S8(round + 53) & 1;
        *B(side[f2 ? 1 : 0] + 815) = 1;
        ARG(0) = f2 ? front2 : front1; ARG(1) = *W(T + 928);
        call(c, f_08838D48, f2 ? 0x08838C48u : 0x08838C60u);
    }
out:
    s0 = set_s(c, 0, *W(sp + 32));
    s1 = set_s(c, 1, *W(sp + 36));
    s2 = set_s(c, 2, *W(sp + 40));
    s3 = set_s(c, 3, *W(sp + 44));
    s4 = set_s(c, 4, *W(sp + 48));
    s5 = set_s(c, 5, *W(sp + 52));
    s6 = set_s(c, 6, *W(sp + 56));
    set_return_address(c, *W(sp + 60));
    frame_free(c, 0x40);
}



void f_0882B8EC(Cpu *c);

/* (screen, item): at item step 7 the screen moves on (+6 on, +22 / +20 / +18 / +10 / +8 cleared); before,
   a menu press takes the item to step 5. */
SFA_FUNC(08826D6C, item_skip) {
    gaddr o = ARG(0), it = ARG(1);
    uint32_t s0 = get_s(c, 0), ra = return_address(c);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 16)) = s0; *W(frame_at(c, 20)) = ra;
    set_s(c, 0, it);
    if (S8(it + 44) == 7) {
        *H(o + 6) = (uint16_t)(*H(o + 6) + 1);
        *H(o + 22) = 0; *H(o + 20) = 0; *H(o + 18) = 0; *H(o + 10) = 0; *H(o + 8) = 0;
    } else {
        f_0882B8EC(c);
        if (RESULT != 0 && S8(it + 44) < 5) *B(it + 44) = 5;
    }
    set_s(c, 0, s0); set_return_address(c, ra); frame_free(c, 0x20);
}

