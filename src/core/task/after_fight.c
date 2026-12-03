/* What comes after a fight is over, by the kind of game: the fight's record kept for the results, the
 * game sent to its step 1 or step 3, where the game goes next after a fight (which the PSP code also
 * enters part-way, at 0x0882A924, with its registers already set), and the fight's end itself.
 *
 * Kept as the PSP code runs it (moved from object/batch_engine431.c): the mid-function entry point
 * shares the saved registers and frame with the full routine, so its register bookkeeping stays. The four
 * fighters are reached through fighter_at() in select/slot_tables.h.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

#define BATTLE 0x092E1228u
#define F1     fighter_at(0)
#define F2     fighter_at(1)
#define F3     fighter_at(2)
#define F4     fighter_at(3)
#define PAIR   0x095179E0u

void f_08821F58(Cpu *c); void f_08821F9C(Cpu *c); void f_08822AEC(Cpu *c); void f_0881CE4C(Cpu *c);
void f_088261A0(Cpu *c); void f_0887C6E4(Cpu *c); void f_08828890(Cpu *c); void f_0882781C(Cpu *c);
void f_088D5E44(Cpu *c); void f_0882FE94(Cpu *c); void f_08814384(Cpu *c); void f_08839130(Cpu *c);
void f_088279C0(Cpu *c); void f_0882FE50(Cpu *c); void f_0882FD70(Cpu *c); void f_0882744C(Cpu *c);
void f_08827A94(Cpu *c); void f_0882AE20(Cpu *c); void f_088E348C(Cpu *c); void f_088E3630(Cpu *c);
void f_0881F684(Cpu *c); void f_0881DF10(Cpu *c); void f_08822F8C(Cpu *c); void f_0888D5B0(Cpu *c);
void f_08819A20(Cpu *c); void f_0884AE40(Cpu *c); void f_0880B6CC(Cpu *c);

static void call0(Cpu *c, void (*fn)(Cpu *), uint32_t back) { c->r[31] = back; fn(c); }
static void call4(Cpu *c, uint32_t a, uint32_t b, uint32_t p, uint32_t q, void (*fn)(Cpu *), uint32_t back) {
    ARG(2) = p; ARG(3) = q; call2(c, a, b, fn, back);
}

/* (fighter): the fighter's record of the fight just over is kept for the results (unless the
   fighter is the machine's, +373, outside the battle's kind 5): its +352 to +452, the pair's
   three bytes from +12 (the third as five thirds of itself) to +469.., the battle's +70 to
   +472, and at +478 a count of at most 999: the pair's +10 in the battle's kind 7, else the
   fighter's own +426. */
SFA_FUNC(08827AD8, fight_record_keep) {
    gaddr f = ARG(0);
    ARG(2) = (uint32_t)S8(f + 373);
    ARG(1) = BATTLE;
    if (ARG(2) != 0) {
        ARG(2) = (uint32_t)S8(BATTLE + 79);
        ARG(3) = 5;
        if (ARG(2) != 5) return;
    }
    *W(f + 452) = *W(f + 352);
    *B(f + 469) = (uint8_t)S8(PAIR + 12);
    *B(f + 470) = (uint8_t)S8(PAIR + 13);
    ARG(2) = (uint32_t)S8(PAIR + 14);
    c->r[9] = ARG(2) << 2;
    ARG(2) += c->r[9];
    c->r[8] = 3;
    DIV(c, ARG(2), c->r[8]);
    ARG(2) = 7;
    c->r[8] = c->lo;
    *B(f + 471) = (uint8_t)c->r[8];
    c->r[8] = (uint32_t)S8(BATTLE + 70);
    *B(f + 472) = (uint8_t)c->r[8];
    ARG(3) = (uint32_t)S8(BATTLE + 79);
    uint32_t count = ARG(3) == 7 ? *H(PAIR + 10) : *H(f + 426);
    if ((int32_t)count >= 999) count = 999;
    ARG(1) = count;
    *H(f + 478) = (uint16_t)count;
    *B(f + 341) = 0;
    *B(f + 340) = 0;
}

/* (a, b): the game goes to its step 3 (a's +2) with its counters cleared; both first fighters
   become the machine's. A 0x20 frame keeping s0..s3. */
SFA_FUNC(08827910, game_to_step3) {
    gaddr a = ARG(0), b = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], s3 = c->r[19], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 4) = s1;
    c->r[17] = a;
    *W(sp + 8) = s2;
    c->r[18] = F1;
    *W(sp) = s0;
    c->r[16] = b;
    *W(sp + 12) = s3; *W(sp + 16) = ra;
    c->r[19] = F2;
    call1(c, 0x092E0000u, f_08821F58, 0x08827944u);
    *H(a + 2) = 3;
    *H(a + 22) = 0; *H(a + 20) = 0; *H(a + 18) = 0; *H(a + 16) = 0;
    *H(a + 10) = 0; *H(a + 8) = 0; *H(a + 6) = 0; *H(a + 4) = 0;
    *B(b + 15) = 1;
    *B(b + 55) = 0;
    *H(b + 56) = 0;
    *B(F1 + 373) = 1;
    *B(F2 + 373) = 1;
    *B(F4 + 1) = 0; *B(F3 + 1) = 0; *B(F2 + 1) = 0; *B(F1 + 1) = 0;
    ARG(0) = F3;
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[19] = s3; c->r[31] = ra; frame_free(c, 0x20);
}

/* (a): the game goes to its step 1 with its counters cleared. In kind 1 (a's +114) its +41
   and +53 become 3 and the two first fighters' +424 are cleared and their routine at
   0x08822AEC run; in kinds 0xD and 0x13 the same is done for all four with +41 taken from
   +53. A 0x20 frame keeping s0, s1. */
SFA_FUNC(08827720, game_to_step1) {
    gaddr a = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 16) = s0; *W(sp + 20) = s1; *W(sp + 24) = ra;
    c->r[16] = a;
    call0(c, f_08821F9C, 0x08827738u);
    *H(a + 2) = 1;
    *H(a + 22) = 0; *H(a + 20) = 0; *H(a + 18) = 0; *H(a + 16) = 0; *H(a + 14) = 0;
    *H(a + 10) = 0; *H(a + 8) = 0; *H(a + 6) = 0; *H(a + 4) = 0;
    int32_t kind = S8(a + 114);
    *B(a + 57) = 0;
    if (kind == 1) {
        *B(a + 41) = 3;
        *B(a + 53) = 3;
        c->r[17] = F2;
        *H(F2 + 424) = 0;
        *H(F1 + 424) = 0;
        call1(c, F1, f_08822AEC, 0x0882779Cu);
        call1(c, F2, f_08822AEC, 0x088277A4u);
        kind = S8(a + 114);
    }
    if (kind == 0xD || kind == 0x13) {
        *B(a + 41) = (uint8_t)S8(a + 53);
        c->r[16] = F4;
        c->r[17] = F3;
        *H(F4 + 424) = 0; *H(F3 + 424) = 0; *H(F2 + 424) = 0; *H(F1 + 424) = 0;
        call1(c, F1, f_08822AEC, 0x088277F8u);
        call1(c, F3, f_08822AEC, 0x08827800u);
        call1(c, F4, f_08822AEC, 0x08827808u);
    }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x20);
}

/* (a, b): after a fight, where the game goes next. First the stage is loaded again and the
   music 0x132 may start (in kind 7 or with b's +105 set; the music unless the first side is
   the machine's, or, in the battle's kinds 4 and 5, when the routine at 0x088261A0 says 1);
   otherwise a's step (+4) just goes on. Then, in order: with a's +50 set, or the link saying
   so, the routine at 0x0882781C; kinds 1, 0xD and 0x13 go to step 1; kind 0x10 (or the link
   again) the routine at 0x0882781C with +69 set; kind 0x12 its own; the link's game step 3 in
   kind 6, else by whether the first side is the machine's. The rest go by b's +56 (3 the
   game over), a's +137 and +146, and kind 0x11; and at the end the second side becomes the
   machine's when the first is not, else step 3 or the routine at 0x0882781C. A 0x30 frame
   keeping s0..s5; a second entry where the step goes on. */
static void after_fight_run(Cpu *c, int at_step) {
    gaddr sp;
    if (at_step) { sp = c->r[29]; goto step_on; }
    gaddr a = ARG(0), b = ARG(1);
    uint32_t sv[6], ra = c->r[31];
    for (int i = 0; i < 6; i++) sv[i] = c->r[16 + i];
    c->r[29] -= 0x30;
    sp = c->r[29];
    *W(sp + 36) = sv[5];
    gaddr first = *W(b + 112);
    c->r[21] = first;
    *W(sp + 32) = sv[4];
    gaddr second = *W(b + 116);
    c->r[20] = second;
    *W(sp + 20) = sv[1]; *W(sp + 24) = sv[2]; *W(sp + 28) = sv[3];
    c->r[19] = 7;
    c->r[18] = 1;
    c->r[17] = a;
    *W(sp + 16) = sv[0]; *W(sp + 40) = ra;
    c->r[16] = b;
    if (S8(a + 114) == 7 || S8(b + 105) != 0) {
        *H(a + 4) = 0;
        call2(c, (uint32_t)S16(b + 102), 0, f_0881CE4C, 0x0882A8D0u);
        int32_t bk = S8(b + 79);
        if (bk == 4 || bk == 5) {
            call1(c, b, f_088261A0, 0x0882A90Cu);
            if (RESULT == 1) call1(c, 0x132, f_0887C6E4, 0x0882A91Cu);
        } else if (S8(first + 373) == 0) {
            call1(c, 0x132, f_0887C6E4, 0x0882A8FCu);
        }
        *B(b + 15) = 1;
        goto picked;
    }
step_on:
    /* a's step just goes on (where the original also branches in) */
    *H(c->r[17] + 4) = (uint16_t)(*H(c->r[17] + 4) + 1);
    ARG(0) = *H(c->r[17] + 4);
    *B(c->r[16] + 15) = (uint8_t)c->r[18];
picked:
    /* From here the original's registers: s1 a, s0 b, s5 the first side, s4 the second, s2 1
       and s3 7. */
    {
        gaddr A = c->r[17], Bb = c->r[16], first = c->r[21], second = c->r[20];
        uint32_t one = c->r[18], seven = c->r[19];
        ARG(2) = first;
        call2(c, A, Bb, f_08828890, 0x0882A944u);
        if (S8(A + 50) != 0) { call2(c, A, Bb, f_0882781C, 0x0882A958u); goto done; }
        call1(c, A, f_088D5E44, 0x0882A968u);
        if (RESULT != 0) {
            *B(A + 69) = (uint8_t)one;
            call2(c, A, Bb, f_0882781C, 0x0882A980u);
            goto done;
        }
        ARG(1) = (uint32_t)S8(A + 114);
        if (ARG(1) == one || ARG(1) == 0xD || ARG(1) == 0x13) {
            call2(c, A, Bb, f_08827720, 0x0882A9B4u);
            goto done;
        }
        ARG(0) = 0x10;
        if (ARG(1) == 0x10) {
            *B(A + 69) = (uint8_t)one;
            call2(c, A, Bb, f_0882781C, 0x0882A9E4u);
            goto done;
        }
        call(c, f_088D5E44, 0x0882A9CCu);
        if (RESULT != 0) {
            *B(A + 69) = (uint8_t)one;
            call2(c, A, Bb, f_0882781C, 0x0882A9E4u);
            goto done;
        }
        ARG(1) = (uint32_t)S8(A + 114);
        if (ARG(1) == 0x12) {
            *B(A + 69) = 0;
            call4(c, A, Bb, first, second, f_0882FE94, 0x0882AA10u);
            call0(c, f_08814384, 0x0882AA18u);
            goto done;
        }
        ARG(0) = (uint32_t)S8(Bb + 155);
        if (ARG(0) != 0) {
            if (ARG(1) == 6) call2(c, A, Bb, f_08827910, 0x0882AA38u);
            else if (S8(first + 373) == 0) call4(c, A, Bb, first, second, f_08839130, 0x0882AA60u);
            else call2(c, A, Bb, f_0882781C, 0x0882AA70u);
            goto done;
        }
        ARG(2) = (uint32_t)S16(Bb + 56);
        ARG(3) = 3;
        ARG(0) = (uint32_t)S8(A + 137);
        if (ARG(2) == 3) {
            /* the game over */
            if (ARG(0) != 0) {
                if ((S8(first + 337) & 2) != 0) call2(c, A, Bb, f_0882781C, 0x0882AAA8u);
                else if ((S8(A + 53) & 1) != 0) call4(c, A, Bb, F1, second, f_08839130, 0x0882AAD8u);
                else call4(c, A, Bb, F2, second, f_08839130, 0x0882AAF4u);
            } else {
                call2(c, A, Bb, f_088279C0, 0x0882AB04u);
                ARG(0) = (uint32_t)S8(A + 114);
                if (ARG(0) != seven) call0(c, f_08814384, 0x0882AB18u);
            }
            goto done;
        }
        if (ARG(0) != 0) {
            ARG(0) = A; ARG(1) = Bb; ARG(2) = first; ARG(3) = second;
            call(c, f_08839130, 0x0882AB38u);
            ARG(0) = (uint32_t)S8(first + 373);
        } else {
            if (S8(A + 146) != 0) {
                *H(A + 4) = 4;
                *H(A + 22) = 0; *H(A + 20) = 0; *H(A + 18) = 0;
                *H(A + 10) = 0; *H(A + 8) = 0; *H(A + 6) = 0;
                ARG(0) = 4;
                goto done;
            }
            if (ARG(1) == 0x11) {
                ARG(0) = A; ARG(1) = Bb; ARG(2) = first;
                call(c, f_0882FE50, 0x0882AB68u);
            } else {
                call4(c, A, Bb, first, second, f_0882FD70, 0x0882ABC0u);
            }
            ARG(1) = (uint32_t)S8(A + 114);
            if (ARG(1) != seven) call0(c, f_08814384, 0x0882ABD4u);
            ARG(0) = (uint32_t)S8(first + 373);
        }
        if (ARG(0) == 0) *B(second + 373) = (uint8_t)one;
        else if (S8(Bb + 105) != 0 || S8(Bb + 79) != 0) call2(c, A, Bb, f_08827910, 0x0882AC14u);
        else call2(c, A, Bb, f_0882781C, 0x0882AC04u);
    }
done:
    c->r[16] = *W(sp + 16); c->r[17] = *W(sp + 20); c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28); c->r[20] = *W(sp + 32); c->r[21] = *W(sp + 36);
    c->r[31] = *W(sp + 40); c->r[29] += 0x30;
}
SFA_FUNC(0882A874, after_fight_next) { after_fight_run(c, 0); }
/* Where the original branches in for a fight whose step just goes on (s0..s5 as above). */
SFA_FUNC(0882A924, after_fight_step_on) { after_fight_run(c, 1); }

/* (a, b): a fight is over: a's counters are cleared, the four fighters' +1 cleared, and the
   time for the next fight set from the table at 0x08A0E098 (by a's +47). The fight is noted:
   by the link's own routine in a link game; in kind 7 the pair's count (+10) goes up (by one
   in the battle's kind 8, else by b's +108) and both fighters' records are kept; otherwise by
   the routine at 0x08827A94 for both. Then: with b's +70 set the routine at 0x0882AE20; with
   b's +5 set, or b's +63 set in the kinds that go on (a's +146, or kinds 1, 0xD, 0x10 and
   0x13), where the game goes next; with b's +79 or +63 set, step 3; else the next round is
   made: b's round (+2) goes up and the screen is set up again. A 0x30 frame keeping s0..s3. */
SFA_FUNC(088271DC, fight_over) {
    gaddr a = ARG(0), b = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], s3 = c->r[19], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 16) = s0;
    c->r[16] = a;
    *H(a + 22) = 0; *H(a + 20) = 0; *H(a + 18) = 0; *H(a + 10) = 0; *H(a + 8) = 0;
    *W(sp + 24) = s2;
    *H(a + 6) = 0;
    c->r[18] = 1;
    *B(b + 15) = 1;
    *B(a + 125) = 1;
    *B(a + 43) = 1;
    *B(b + 14) = 0;
    *B(b + 11) = 0;
    *W(sp + 28) = s3;
    *B(b + 78) = 0;
    *B(F1 + 1) = 0;
    c->r[19] = F2;
    *B(F2 + 1) = 0; *B(F3 + 1) = 0; *B(F4 + 1) = 0;
    *B(b + 9) = (uint8_t)S8(0x08A0E098u + (uint32_t)S8(a + 47));
    *B(b + 10) = 0x3B;
    *W(sp + 20) = s1; *W(sp + 32) = ra;
    c->r[17] = b;
    if (S8(b + 155) != 0) {
        call2(c, a, b, f_0882744C, 0x08827294u);
    } else if (S8(a + 114) == 7) {
        int32_t count = S16(PAIR + 10);
        if (S8(b + 79) == 8) count += 1;
        else count += S8(b + 108);
        *H(PAIR + 10) = (uint16_t)count;
        *B(b + 108) = 0;
        call2(c, F1, PAIR, f_08827AD8, 0x088272E4u);
        call1(c, F2, f_08827AD8, 0x088272ECu);
    } else {
        ARG(2) = F1;
        call2(c, a, b, f_08827A94, 0x08827300u);
        ARG(2) = F2;
        call2(c, a, b, f_08827A94, 0x08827310u);
    }
    if (S8(b + 70) != 0) {
        call2(c, a, b, f_0882AE20, 0x08827324u);
    } else {
        int go_on = S8(b + 5) != 0;
        int32_t more = 0;
        if (!go_on) {
            more = S8(b + 63);
            int32_t kind = S8(a + 114);
            int kinds = S8(a + 146) != 0 || kind == 1 || kind == 0x13 || kind == 0x10 || kind == 0xD;
            go_on = kinds && more != 0;
        }
        if (go_on) {
            call2(c, a, 1, f_088E348C, 0x0882737Cu);
            call2(c, a, b, f_0882A874, 0x08827388u);
        } else if ((S8(b + 79) | more) != 0) {
            call2(c, a, b, f_08827910, 0x088273A4u);
        } else {
            call1(c, a, f_088E3630, 0x088273B4u);
            call0(c, f_08821F9C, 0x088273BCu);
            *H(b + 2) = (uint16_t)(S16(b + 2) + 1);
            call0(c, f_0881F684, 0x088273CCu);
            *B(b + 15) = 0;
            call0(c, f_0881DF10, 0x088273D4u);
            *B(b + 15) = 1;
            if (S8(a + 114) != 2) {
                if (S8(b + 79) != 0) call2(c, 3, 0, f_08822F8C, 0x08827410u);
                else call2(c, 2, 0, f_08822F8C, 0x08827400u);
            }
            call0(c, f_0888D5B0, 0x08827418u);
            call0(c, f_08819A20, 0x08827420u);
            call0(c, f_0884AE40, 0x08827428u);
            call0(c, f_0880B6CC, 0x08827430u);
        }
    }
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[19] = s3; c->r[31] = ra; frame_free(c, 0x30);
}


void f_08831924(Cpu *c);

/* (pick, -, fighter, list): the list's index (+1) one up and the fighter's +338, +386, +376 and +439
 * from the entry bytes 3, 6, 9 and 12 past it, +420, +114 and +112 = 0x90; with +441 clear +422 its
 * +366, else +366 and +422 = 0x90 when the pick's +119 or +137 is set (+366 cleared alone with +313 set,
 * both cleared otherwise); then +357 cleared and 0x08831924 (0x20 frame). */
SFA_FUNC(08827668, next_pick_setup_1924) {
    frame_ra_in(c);
    ARG(1) = ARG(3);
    ARG(3) = (uint32_t)S8(ARG(1) + 1) + 1;
    c->r[8] = (uint32_t)((int32_t)(ARG(3) << 24) >> 24);
    *B(ARG(1) + 1) = (uint8_t)ARG(3);
    c->r[8] += ARG(1);
    ARG(3) = (uint32_t)S8(c->r[8] + 3);
    *B(ARG(2) + 338) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)S8(c->r[8] + 6);
    *B(ARG(2) + 386) = (uint8_t)ARG(3);
    c->r[9] = (uint32_t)S8(c->r[8] + 9);
    *B(ARG(2) + 376) = (uint8_t)c->r[9];
    ARG(3) = 0x90;
    c->r[8] = (uint32_t)S8(c->r[8] + 12);
    *H(ARG(2) + 420) = 0x90;
    *B(ARG(2) + 439) = (uint8_t)c->r[8];
    *H(ARG(2) + 114) = 0x90;
    c->r[8] = (uint32_t)S8(ARG(2) + 441);
    *H(ARG(2) + 112) = 0x90;
    if (c->r[8] == 0) {
        ARG(0) = (uint32_t)S16(ARG(2) + 366);
        *H(ARG(2) + 422) = (uint16_t)ARG(0);
    } else {
        c->r[8] = (uint32_t)S8(ARG(2) + 313);
        if (c->r[8] != 0) {
            *H(ARG(2) + 366) = 0;
        } else {
            c->r[8] = (uint32_t)S8(ARG(0) + 119);
            int on = c->r[8] != 0;
            if (!on) {
                ARG(0) = (uint32_t)S8(ARG(0) + 137);
                on = ARG(0) != 0;
            }
            *H(ARG(2) + 366) = on ? 0x90 : 0;
            *H(ARG(2) + 422) = on ? 0x90 : 0;
        }
    }
    *B(ARG(2) + 357) = 0;
    ARG(0) = ARG(2); call(c, f_08831924, 0x08827714u);
    frame_out(c);
}



void f_0881CE4C(Cpu *c);
void f_0882781C(Cpu *c);
void f_08827910(Cpu *c);
void f_088300B0(Cpu *c);
void f_0887C6E4(Cpu *c);

/* (game, side): for the second character (bit 1 of its +112's +337) 0x0882781C, or 0x08827910 with
 * +79 set; else unless the game's +137 is set: with +146 or 0x08E759CA the page (+4) cleared,
 * 0x0881CE4C (+102, 0) and sound 0x132; then 0x088300B0 (game, side, +112, +116). */
SFA_FUNC(088279C0, side_char_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 28) = c->r[19];
    c->r[19] = *W(ARG(1) + 112);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(ARG(1) + 116);
    ARG(2) = (uint32_t)S8(c->r[19] + 337);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    ARG(2) &= 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(1);
    if (ARG(2) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 79);
        int set = ARG(0) != 0;
        ARG(0) = c->r[17];
        if (set) { ARG(1) = c->r[16]; call(c, f_08827910, 0x08827A1Cu); }
        else { ARG(1) = c->r[16]; call(c, f_0882781C, 0x08827A0Cu); }
        goto done;
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 137);
    if (ARG(0) != 0) goto done;
    ARG(0) = (uint32_t)S8(c->r[17] + 146);
    {
        int show = ARG(0) != 0;
        ARG(0) = 0x08E70000u;
        if (!show) {
            ARG(0) = (uint32_t)S8(ARG(0) + 0x5910 + 186);
            show = ARG(0) != 0;
            ARG(0) = c->r[17];
        }
        if (show) {
            *H(c->r[17] + 4) = 0;
            ARG(0) = (uint32_t)S16(c->r[16] + 102);
            ARG(1) = 0; call(c, f_0881CE4C, 0x08827A5Cu);
            ARG(0) = 0x132; call(c, f_0887C6E4, 0x08827A64u);
            ARG(0) = c->r[17];
        }
    }
    ARG(1) = c->r[16];
    ARG(2) = c->r[19];
    ARG(3) = c->r[18]; call(c, f_088300B0, 0x08827A78u);
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_0881DF10(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08824164(Cpu *c);
void f_08827668(Cpu *c);
void f_088288F0(Cpu *c);
void f_088303B8(Cpu *c);
void f_088E3630(Cpu *c);

/* (a, b): the round result. With b's +5 or a's +63 set: +15/b's +125 1 and the winner by the
 * 0x09517A28/0x09517A50 round counts into +112/+116 (a draw clears both streaks, else the
 * winner's +426 streak and +437 wins count up to 99, +451 the streak, the loser's cleared), +55
 * and +56 cleared. Else 0x08827668 for the pair (by a's +12 3 both ways and 0x08824164 with
 * +48 -1, else once with the +337 side and 0x08824164 after +48 and +357), then +15/+125 1,
 * 0x088303B8, 0x088288F0, 0x088E3630, 0x08821F9C and 0x0881DF10. */
SFA_FUNC(0882744C, round_result_set) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    frame_alloc(c, 0x30);
    t3 = set_reg(c, R_T3, ARG(1));
    RETURN((uint32_t)S8(t3 + 5));
    t2 = set_reg(c, R_T2, 0x092E3EA0u);
    t1 = set_reg(c, R_T1, 0x092E4338u);
    t0 = set_reg(c, R_T0, 0x09517A28u);
    ARG(3) = 0x09517A50u;
    ARG(1) = ARG(0);
    ARG(2) = 1;
    frame_keep_ra(c, 44);
    ARG(0) = t3;
    if (RESULT == 0) {
        t3 = set_reg(c, R_T3, (uint32_t)S8(ARG(0) + 63));
        if (t3 == 0) { t3 = set_reg(c, R_T3, (uint32_t)S8(ARG(0) + 12)); goto matches; }
    }
    *B(ARG(0) + 15) = 1;
    *B(ARG(1) + 125) = 1;
    t3 = set_reg(c, R_T3, (uint32_t)S8(t0));
    RETURN((uint32_t)S8(ARG(3) + 2));
    v1 = set_reg(c, R_V1, (uint32_t)S8(ARG(3)));
    t0 = set_reg(c, R_T0, (uint32_t)S8(t0 + 2));
    ARG(3) = t3 - RESULT + 1;
    t0 = set_reg(c, R_T0, v1 - t0 + 1);
    {
        int draw = ARG(3) == t0;
        ARG(3) = (int32_t)t0 < (int32_t)ARG(3);
        if (draw) {
            *H(t1 + 426) = 0;
            *H(t2 + 426) = 0;
            *W(ARG(0) + 112) = t2;
            *W(ARG(0) + 116) = t1;
            goto done;
        }
    }
    {
        int first = ARG(3) != 0;
        ARG(3) = t2;
        if (first) {
            *W(ARG(0) + 112) = t2;
            *W(ARG(0) + 116) = t1;
        } else {
            *W(ARG(0) + 112) = t1;
            t2 = set_reg(c, R_T2, t1);
            *W(ARG(0) + 116) = ARG(3);
            t1 = set_reg(c, R_T1, ARG(3));
        }
    }
    ARG(3) = (uint32_t)S16(t2 + 426);
    t0 = set_reg(c, R_T0, (int32_t)ARG(3) < 99);
    ARG(3) += 1;
    if (t0 != 0) *H(t2 + 426) = (uint16_t)ARG(3);
    ARG(3) = (uint32_t)S8(t2 + 437);
    t0 = set_reg(c, R_T0, (int32_t)ARG(3) < 99);
    ARG(3) += 1;
    if (t0 != 0) *B(t2 + 437) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)S16(t2 + 426);
    *B(t2 + 451) = (uint8_t)ARG(3);
    *H(t1 + 426) = 0;
done:
    *B(ARG(0) + 15) = (uint8_t)ARG(2);
    *B(ARG(1) + 125) = (uint8_t)ARG(2);
    *B(ARG(0) + 55) = 0;
    *H(ARG(0) + 56) = 0;
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
    return;
matches:
    RETURN(3);
    *W(frame_at(c, 40)) = ARG(1);
    if (t3 != RESULT) {
        t1 = set_reg(c, R_T1, *W(ARG(0) + 116));
        t2 = set_reg(c, R_T2, *W(ARG(0) + 112));
        t3 = set_reg(c, R_T3, (uint32_t)S8(t1 + 337));
        if (t3 != 0) t0 = set_reg(c, R_T0, ARG(3));
        ARG(2) = ARG(1);
        ARG(1) = ARG(0);
        *W(frame_at(c, 36)) = ARG(0);
        *W(frame_at(c, 20)) = t2;
        ARG(0) = ARG(2);
        *W(frame_at(c, 16)) = t1;
        ARG(2) = t1;
        ARG(3) = t0; call(c, f_08827668, 0x08827598u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = *W(frame_at(c, 20));
        ARG(2) = *W(frame_at(c, 36));
        ARG(3) = (uint32_t)S8(ARG(0) + 337);
        ARG(1) = *W(frame_at(c, 16));
        *B(ARG(2) + 48) = (uint8_t)ARG(3);
        *B(ARG(0) + 357) = 0; call(c, f_08824164, 0x088275B4u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    } else {
        *W(frame_at(c, 36)) = ARG(0);
        ARG(2) = ARG(1);
        *W(frame_at(c, 32)) = t2;
        ARG(1) = ARG(0);
        *W(frame_at(c, 28)) = t1;
        *W(frame_at(c, 24)) = ARG(3);
        ARG(0) = ARG(2);
        ARG(2) = t2;
        ARG(3) = t0; call(c, f_08827668, 0x088275ECu);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = *W(frame_at(c, 40));
        ARG(1) = *W(frame_at(c, 36));
        ARG(2) = *W(frame_at(c, 28));
        ARG(3) = *W(frame_at(c, 24)); call(c, f_08827668, 0x08827600u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
        ARG(0) = *W(frame_at(c, 36));
        ARG(1) = 0xFFFFFFFFu;
        *B(ARG(0) + 48) = 0xFF;
        ARG(0) = *W(frame_at(c, 32));
        ARG(1) = *W(frame_at(c, 28)); call(c, f_08824164, 0x08827618u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    }
    ARG(0) = *W(frame_at(c, 36));
    ARG(2) = 1;
    ARG(1) = *W(frame_at(c, 40));
    ARG(3) = ARG(0);
    *B(ARG(3) + 15) = (uint8_t)ARG(2);
    *B(ARG(1) + 125) = (uint8_t)ARG(2);
    ARG(0) = ARG(1);
    ARG(1) = ARG(3); call(c, f_088303B8, 0x0882763Cu);
    v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    call(c, f_088288F0, 0x08827644u);
    v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    call(c, f_088E3630, 0x0882764Cu);
    v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    call(c, f_08821F9C, 0x08827654u);
    v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    call(c, f_0881DF10, 0x0882765Cu);
    v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    frame_take_ra(c, 44);
    frame_free(c, 0x30);
}
