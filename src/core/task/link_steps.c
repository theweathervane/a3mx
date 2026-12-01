/* Two linked objects stepped together (a and b): a's step (+8) picks a handler from a table, unless
 * the link is being reset (a's +38 = 1) or held (+39).
 *
 * What the pair is has not been pinned down yet; offsets stay numbers until something shows what
 * they are.
 */
#include "../decomp.h"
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
    if (c->r[2] != 0) {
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
            *B(c->r[2] + 10) = (uint8_t)n;
            *W(c->r[2] + 92) = fighter;
        }
        ARG(0) = 0x98; ARG(1) = 6; f_08822EAC(c);
        *W(c->r[2] + 92) = fighter;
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
    if (c->r[2] != 0) {
        f_0882235C(c);
        f_08823304(c);
        *H(b + 56) = (uint16_t)S16(LINK_STATE_L + 52);
        int skip = 0;
        ARG(0) = (uint32_t)S8(a + 114);
        if (S8(a + 114) != 6) {
            f_088D5E7C(c);
            if (c->r[2] != 0) {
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
                gaddr made = c->r[2];
                if (made != 0) {
                    *W(made + 8) = 0x00F00000u;
                    *W(made + 108) = 0;
                    *W(made + 116) = 0x00F00000u;
                    *H(made + 26) = 0x38;
                }
                ARG(0) = 1; ARG(1) = 0; f_08823338(c);
                made = c->r[2];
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
    c->r[29] -= 0x10;
    c->r[5] = *H(ARG(0) + 8) + 1u;
    c->r[6] = 0xB4;
    *H(ARG(0) + 8) = (uint16_t)c->r[5];
    *W(c->r[29]) = c->r[31];
    *H(ARG(0) + 20) = 0xB4;
    f_08855BD8(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

