/* The fighter's own frame: the top of a fighter object each frame (0x08859750), its round start
   (0x08865290) with the handicaps of the mode (0x08865540) and the side's numbers (0x0886499C), and the
   running step's bookkeeping: the timers that count down every frame (0x08865DDC) and the dizzy wait
   that ends in the fall (0x0886625C). Offsets stay numbers until something shows what they are.

   Kept close to the PSP code on purpose: some callees read the caller's saved registers (the
   handicaps, 0x08865540, take a pair member's record from s4, which the round start sets to 1), so the
   s-register values set before calls stay as they are. The line-up (BATTLE + 56) is B_LAYOUT, as in
   the 2X DRAMATIC notes (C:\_Notes\2x_layout_sites.md).
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"

#define GAME      0x08E75910u
#define BATTLE    0x092E1228u
#define FIGHTER_1 0x092E3EA0u
#define FIGHTER_2 0x092E4338u
#define FIGHTER_3 0x092E47D0u
#define FIGHTER_4 0x092E4C68u
#define EDIT      0x09517A78u   /* the edited fighter's settings */
#define TOUR      0x09358410u   /* the world tour's record */
#define B_LAYOUT  56            /* BATTLE + 56, s16: the line-up; 0 with no partners */

void f_08859650(Cpu *c); void f_08865290(Cpu *c); void f_08859964(Cpu *c); void f_0886EDA8(Cpu *c);
void f_08863918(Cpu *c); void f_0885DFB0(Cpu *c); void f_0887B7FC(Cpu *c); void f_0887BB6C(Cpu *c);
void f_08865DDC(Cpu *c); void f_08859C10(Cpu *c); void f_0887C408(Cpu *c); void f_0887E884(Cpu *c);
void f_0884A264(Cpu *c); void f_088D5E44(Cpu *c); void f_08865BEC(Cpu *c); void f_08864BBC(Cpu *c);
void f_08864BB0(Cpu *c); void f_088597F0(Cpu *c); void f_08865540(Cpu *c); void f_08862D88(Cpu *c);
void f_0886499C(Cpu *c); void f_08864D70(Cpu *c); void f_08864BC8(Cpu *c); void f_088374EC(Cpu *c);
void f_08864D40(Cpu *c); void f_08864B98(Cpu *c); void f_0886CD5C(Cpu *c); void f_0886469C(Cpu *c);
void f_088597AC(Cpu *c); void f_088644F4(Cpu *c); void f_0886163C(Cpu *c); void f_0885F79C(Cpu *c);
void f_088598F0(Cpu *c); void f_0886625C(Cpu *c); void f_088599EC(Cpu *c); void f_08863D70(Cpu *c);
void f_08859AD8(Cpu *c); void f_0886CA2C(Cpu *c); void f_08859B44(Cpu *c); void f_0885C2B4(Cpu *c);
void f_088261E0(Cpu *c); void f_0887E868(Cpu *c);

/* The change a fighter's choice (+386) makes to its limit +556: 8 more for -1, else 8 less, and 24 less
   for character 27 with a choice above 0. */
static int32_t limit_change(gaddr o) {
    int32_t choice = S8(o + 386);
    if (choice == -1) return 8;
    if (choice != 0 && S8(o + 338) == 0x1B) return -24;
    return -8;
}

/* (fighter, halve): the fighter's limit (+556): the character's (table 0x08A213CA) changed by the
   choice, and halved when asked. No frame. */
SFA_FUNC(0884A264, fighter_limit_set) {
    gaddr o = ARG(0);
    *B(o + 556) = (uint8_t)S8(0x08A213CAu + (uint32_t)(int32_t)S8(o + 338));
    int32_t change = limit_change(o);
    *B(o + 556) = (uint8_t)(S8(o + 556) + change);
    if (ARG(1) != 0) *B(o + 556) = (uint8_t)(S8(o + 556) >> 1);
}

/* (fighter, record): a tenth of the record's +44 (ten more with the fighter's flag 0x8000) as that
   many counts: each one up in the three counters at +804, which one by the table 0x08A190E8. No
   frame. */
SFA_FUNC(088598F0, fighter_counts_add) {
    gaddr o = ARG(0);
    int32_t n = S16(ARG(1) + 44);
    if (n == 0) return;
    if (*W(o + 792) & 0x8000) n += 10;
    n /= 10;
    for (int32_t i = 0; i < n; i++) {
        gaddr at = o + (uint32_t)(S8(0x08A190E8u + (uint32_t)i) * 2) + 804;
        *H(at) = (uint16_t)(S16(at) + 1);
    }
}

/* (fighter): shares a pair member's +252 with its partner: the partner's +366 comes down to it. The
   pair is the third and fourth fighters in line-ups 1 and 2, the first two in line-up 3. No frame. */
SFA_FUNC(088599EC, pair_share_252) {
    gaddr o = ARG(0), to;
    int32_t lineup = S16(BATTLE + B_LAYOUT), side;
    if (lineup == 1 || lineup == 2) {
        side = S8(o + 337);
        if (!(side & 2)) return;
        to = side == 2 ? FIGHTER_4 : FIGHTER_3;
    } else if (lineup == 3) {
        side = S8(o + 337);
        if (side & 2) return;
        to = side != 0 ? FIGHTER_1 : FIGHTER_2;
    } else return;
    int32_t v = S16(o + 252);
    if (v < S16(to + 366)) *H(to + 366) = (uint16_t)v;
}

/* (fighter, other): the dizzy fighter falls: its waits (+628, +629, +639) cleared, state 1 / 1 / 0 /
   0 with +117 = 13, +698 set (and +702 unless +810 is 7), facing as the other faces (+11 into +134),
   the cue 3 (0x0887C408), and for character 38 with +820 and +236 = 4 the cue 0x217. */
SFA_FUNC(08859B44, dizzy_fall) {
    gaddr o = ARG(0), other = ARG(1);
    uint32_t s0 = get_s(c, 0), ra = return_address(c);
    frame_alloc(c, 0x20);
    *B(o + 628) = 0; *B(o + 629) = 0; *B(o + 639) = 0;
    *B(o + 4) = 1; *B(o + 5) = 1; *B(o + 6) = 0; *B(o + 7) = 0; *B(o + 117) = 0xD;
    int32_t kind = S8(o + 810);
    *W(frame_at(c, 16)) = s0;
    *B(o + 698) = 1;
    set_s(c, 0, o);
    *W(frame_at(c, 20)) = ra;
    if (kind != 7) *B(o + 702) = 1;
    *B(o + 699) = 0; *B(o + 700) = 0;
    *B(o + 134) = *B(other + 11);
    *B(o + 119) = 0; *H(o + 38) = 0;
    ARG(2) = 3;
    call2(c, o, (uint32_t)(int32_t)S8(o + 337), f_0887C408, 0x08859BC4u);
    if (S8(o + 338) == 0x26 && *W(o + 820) != 0 && S8(o + 236) == 4) {
        ARG(2) = 0x217;
        call2(c, o, (uint32_t)(int32_t)S8(o + 337), f_0887C408, 0x08859C00u);
    }
    set_s(c, 0, s0); set_return_address(c, ra); frame_free(c, 0x20);
}

/* (...): 0x0887E884 behind a frame of its own. */
SFA_FUNC(0887E868, call_0887E884) {
    uint32_t ra = return_address(c);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 16)) = ra;
    call(c, f_0887E884, 0x0887E878u);
    set_return_address(c, ra); frame_free(c, 0x20);
}

/* (fighter): the side's numbers at a round's start: +121, +122 and +263 by line-up and place (tables
   0x08A195F2, 0x08A19602, 0x08A19612), the character's +701 (0x08A213A0, halved with +308), the limit
   +556 (as 0x0884A264, 8 less with the flag 0x200, halved with +308; 16 for a cpu fighter against an
   edited one of kind 3 while GAME + 137), +232 (0x08A2019C) and the two tables at +704 / +708 by the
   choice (+386); in mode 2, for a side not present when 0x0950FF69 is 2, the limit halved. A frame
   with only the return address. */
/* twox.c: 2X DRAMATIC BATTLE gives the fourth fighter its side */
SFA_FUNC_WRAPPED(0886499C, fighter_side_numbers, twox_side_numbers) {
    gaddr o = ARG(0);
    uint32_t ra = return_address(c);
    frame_alloc(c, 0x20);
    int32_t side = S8(o + 337);
    uint32_t at = (uint32_t)((S16(BATTLE + B_LAYOUT) << 2) + side);
    *B(o + 121) = (uint8_t)S8(0x08A195F2u + at);
    *B(o + 122) = (uint8_t)S8(0x08A19602u + at);
    int32_t who = S8(o + 338);
    *B(o + 263) = (uint8_t)S8(0x08A19612u + at);
    *B(o + 701) = (uint8_t)S8(0x08A213A0u + (uint32_t)who);
    int32_t half = S8(o + 308);
    *B(o + 556) = (uint8_t)S8(0x08A213CAu + (uint32_t)who);
    int32_t choice = S8(o + 386);
    *W(frame_at(c, 16)) = ra;
    if (half != 0) *B(o + 701) = (uint8_t)(*B(o + 701) >> 1);
    int32_t change = limit_change(o);
    if (*W(o + 792) & 0x200) change -= 8;
    *B(o + 556) = (uint8_t)(S8(o + 556) + change);
    if (half != 0) *B(o + 556) = (uint8_t)(S8(o + 556) >> 1);
    if (S8(GAME + 137) != 0 && S8(EDIT + 913) == 3 && S8(o + 373) != 0) *B(o + 556) = 0x10;
    *H(o + 232) = (uint16_t)(int16_t)S8(0x08A2019Cu + (uint32_t)who);
    if (choice == 0) { *W(o + 704) = 0x08A201C6u; *W(o + 708) = 0x08A203BEu; }
    else if (choice == -1) { *W(o + 704) = 0x08A20316u; *W(o + 708) = 0x08A20E3Eu; }
    else { *W(o + 704) = 0x08A2026Eu; *W(o + 708) = 0x08A208FEu; }
    if (S8(GAME + 114) == 2 && !(S8(GAME + 53) & (1 << (side & 31))) && *B(0x0950FF69u) == 2)
        call2(c, o, 1, f_0884A264, 0x08864B8Cu);
    set_return_address(c, ra); frame_free(c, 0x20);
}

/* (fighter): the handicaps of a round's start: the flags (+792), the four rates +796 to +802 (100
   each), the counters +804 to +808 and their kin cleared; then by mode. A player's own record
   (+784, in the tour's record by side) is found for the first two fighters. While GAME + 137 (an
   edited fighter): its side's settings from EDIT, the others only its kind (+790). Modes 13 and 19:
   the rates by the tour record's levels (tables 0x08A197AA / 0x08A197B6). Team modes (8, 15, the 7
   and 16 stages listed) give the pair's two the rate 150 at +800, the solo ones (17 and the others
   listed) give it to the single fighter. Then, for a player's fighter (or modes 1, 2, 6), a record
   in use gives the flags and the rates (half the record's, plus 75; ten more with flag 0x8000), its
   counts (0x088598F0), and with +2 = -1 and flag 0x10000000 the +812 = 3 and +366 = 0x90; over the
   network or with GAME + 186 the session's flags (GAME + 176) and rates (GAME + 180 / 182, percent);
   the record's flags set +327, +320, +325 and +326; in line-ups 1 and 2 the flag 0x2000 (unless
   0x800020, or mode 19) and, in mode 13, 0x800 for the single fighter. A 0x30 frame keeping s0..s6. */
SFA_FUNC_WRAPPED(08865540, fighter_handicaps_set, anthology_abilities) {
    gaddr o = ARG(0);
    uint32_t sv[8];
    for (int i = 0; i < 7; i++) sv[i] = c->r[16 + i];
    sv[7] = return_address(c);
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 16) = sv[0];
    *W(o + 792) = 0; *B(o + 789) = 0; *B(o + 790) = 0; *B(o + 810) = 0;
    *W(sp + 28) = sv[3];
    *B(o + 791) = 0;
    *H(o + 796) = 100; *H(o + 798) = 100; *H(o + 800) = 100; *H(o + 802) = 100;
    *H(o + 804) = 0; *H(o + 806) = 0; *H(o + 808) = 0;
    *B(o + 812) = 0; *B(o + 327) = 0; *B(o + 320) = 0;
    int32_t side = S8(o + 337);
    *W(sp + 20) = sv[1]; *W(sp + 24) = sv[2];
    *B(o + 325) = 0;
    *W(sp + 36) = sv[5];
    *B(o + 321) = 0;
    *W(sp + 32) = sv[4]; *W(sp + 40) = sv[6]; *W(sp + 44) = sv[7];
    int pair = side & 2;
    gaddr rec = sv[4];   /* a pair member goes on with whatever s4 held */
    if (!pair) { rec = TOUR + 0x118 + (uint32_t)(side * 0x354); *W(o + 784) = rec; }
    int32_t mode;
    if (S8(GAME + 137) != 0) {
        uint32_t bit = (uint32_t)(int32_t)S8(BATTLE + 156) & (1u << (side & 31));
        if (bit == 0) *B(o + 790) = (uint8_t)S8(EDIT + 913);
        else {
            set_s(c, 0, o); set_s(c, 1, BATTLE); set_s(c, 2, EDIT); set_s(c, 3, 100); set_s(c, 4, rec); set_s(c, 5, GAME);
            set_s(c, 6, 1);
            call2(c, bit, 1u << (side & 31), f_088D5E44, 0x0886562Cu);
            if (RESULT != 0) *W(o + 792) = *W(EDIT + 948);
            *H(o + 796) = (uint16_t)S16(0x08A197A0u + (uint32_t)(S8(EDIT + 914) * 2));
            *H(o + 800) = (uint16_t)S16(0x08A197A0u + (uint32_t)(S8(EDIT + 915) * 2));
            *B(o + 789) = (uint8_t)S8(EDIT + 916);
            if (S8(EDIT + 917) == 1) *W(o + 792) |= 8;
            if (S8(EDIT + 918) == 1) *W(o + 792) |= 0x4000;
            if (S8(EDIT + 919) == 1) *W(o + 792) |= 0x10;
            int32_t kind = S8(EDIT + 902);
            if (kind != 4 || S8(o + 337) == 3) *B(o + 810) = (uint8_t)kind;
        }
        goto players;
    }
    mode = S8(GAME + 114);
    if (mode == 0xD || mode == 0x13) {
        gaddr rates = mode == 0xD ? 0x08A197AAu : 0x08A197B6u;
        int32_t lineup = S16(BATTLE + B_LAYOUT);
        int32_t level = pair ? S16(TOUR + (uint32_t)((lineup & 1) * 2) + 84) : S16(TOUR + (uint32_t)(lineup * 2) + 82);
        int16_t rate = S16(rates + (uint32_t)(level * 2));
        *H(o + 800) = (uint16_t)rate; *H(o + 796) = (uint16_t)rate;
        if (pair) goto out;
        goto players;
    }
    if (mode == 1 || mode == 2 || mode == 6) goto record;
    if (mode == 0x10 && S8(BATTLE + 159) == 2) goto record;
    {
        int32_t stage = S8(BATTLE + 79), rule = S8(BATTLE + 159);
        int team = mode == 8 || mode == 0xF || (mode == 7 && (stage == 4 || stage == 5)) ||
                   (mode == 0x10 && (rule == 4 || rule == 3));
        int solo = !team && (mode == 0x11 || (mode == 7 && (stage == 6 || stage == 7)) || (mode == 0x10 && rule == 5));
        if (team) {
            if (!pair) goto players;
            *H(o + 800) = 0x96;
        } else if (solo) {
            if (!pair) { *H(o + 800) = 0x96; goto players; }
        } else {
            if (pair) goto out;
            goto players;
        }
        if (S8(GAME + 191) != 0) {
            uint32_t flags = *W(o + 792);
            *B(o + 789) = 2;
            *W(o + 792) = flags | 0x1000000u;
        }
        goto out;
    }
players:
    if (S8(o + 373) != 0) goto out;
record:
    if (S8(rec) != 0) {
        *W(o + 792) = *W(rec + 28);
        *H(o + 796) = (uint16_t)((S16(rec + 38) >> 1) + 0x4B);
        *H(o + 798) = (uint16_t)((S16(rec + 40) >> 1) + 0x4B);
        *H(o + 800) = (uint16_t)((S16(rec + 42) >> 1) + 0x4B);
        int16_t last = S16(rec + 46);
        uint32_t flags = *W(o + 792);
        *H(o + 802) = (uint16_t)((last >> 1) + 0x4B);
        if (flags & 0x8000) {
            for (uint32_t i = 0; i < 4; i++) *H(o + 796 + 2 * i) = (uint16_t)(S16(o + 796 + 2 * i) + 10);
        }
        call2(c, o, rec, f_088598F0, 0x08865A14u);
        if (S8(rec + 2) == -1 && (*W(o + 792) & 0x10000000u)) { *B(o + 812) = 3; *H(o + 366) = 0x90; }
    }
    if (S8(GAME + 146) != 0 || S8(GAME + 186) != 0) {
        uint32_t flags = *W(o + 792);
        int32_t a = S16(o + 796);
        *W(o + 792) = flags | *W(GAME + 176);
        int32_t v = (int32_t)((uint32_t)a * (uint32_t)(int32_t)S16(GAME + 180)) / 100;
        int32_t b = S16(o + 798), d = S16(o + 800), e = S16(o + 802);
        *H(o + 796) = (uint16_t)v;
        *H(o + 798) = (uint16_t)((int32_t)((uint32_t)b * (uint32_t)(int32_t)S16(GAME + 180)) / 100);
        *H(o + 800) = (uint16_t)((int32_t)((uint32_t)d * (uint32_t)(int32_t)S16(GAME + 182)) / 100);
        *H(o + 802) = (uint16_t)((int32_t)((uint32_t)e * (uint32_t)(int32_t)S16(GAME + 182)) / 100);
    }
    if (S8(rec) != 0) {
        uint32_t flags = *W(o + 792);
        if (flags & 0x08000000u) *B(o + 327) = 1;
        if (flags & 0x80000000u) { *B(o + 320) = 1; *B(o + 326) = 10; }
        if (flags & 0x20000000u) { *B(o + 320) = 1; *B(o + 325) = 1; *B(o + 326) = 10; }
    }
    {
        int32_t lineup = S16(BATTLE + B_LAYOUT);
        if (lineup == 1 || lineup == 2) {
            int32_t m = S8(GAME + 114);
            if (m != 0x13) {
                uint32_t flags = *W(o + 792);
                if (!(flags & 0x00800020u)) { *W(o + 792) = flags | 0x2000; m = S8(GAME + 114); }
            }
            if (m == 0xD && !(S8(o + 337) & 2)) *W(o + 792) |= 0x800;
        }
    }
out:
    for (int i = 0; i < 7; i++) c->r[16 + i] = sv[i];
    set_return_address(c, sv[7]); frame_free(c, 0x30);
}

/* (fighter): a fighter's round start: its round's fields cleared (+0xC0 to +0x140 and +0x1E0 to
   +0x470; +815 is kept over the network), in use, its place by the side's entry (GAME + 126 into
   0x08A17F98), +589 = 8 and +598 = 30; a player's options copied (+431, +428, +385 into +313, +309,
   +308); then the set-up calls in turn (the handicaps and the side's numbers among them); last the
   entrance: standing (0x0886469C, 0x088597AC) in line-up 3, modes 13 and 17 and the listed stages of
   7 and 16, else 0x088644F4 and, when that gave an entrance (+415), state 1 / 7 with the cue 0x22
   (unless +771) and 0x0885F79C. A 0x30 frame keeping s0..s6. */
SFA_FUNC(08865290, fighter_round_start) {
    gaddr o = ARG(0);
    uint32_t sv[8];
    for (int i = 0; i < 7; i++) sv[i] = get_s(c, i);
    sv[7] = return_address(c);
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 16) = sv[0]; *W(sp + 20) = sv[1];
    set_s(c, 0, o); set_s(c, 1, 0);
    *B(o + 80) = 0; *B(o + 414) = 0; *B(o + 356) = 0; *B(o + 136) = 0; *B(o + 123) = 0; *B(o + 125) = 0;
    *H(o + 778) = 0; *B(o + 126) = 0; *B(o + 135) = 0;
    for (uint32_t i = 2; i < 7; i++) *W(sp + 16 + 4 * i) = sv[i];
    *W(sp + 44) = sv[7];
    *B(o + 73) = 0;
    call1(c, 0, f_088D5E44, 0x088652ECu);
    set_s(c, 2, GAME); set_s(c, 5, BATTLE); set_s(c, 4, 1); set_s(c, 6, 3);
    if (RESULT != 0 && S8(GAME + 146) == 0) set_s(c, 3, (uint32_t)(int32_t)S8(o + 815));
    for (uint32_t i = 0; i < 32; i++) *W(o + 0xC0 + 4 * i) = 0;
    for (uint32_t i = 0; i < 164; i++) *W(o + 0x1E0 + 4 * i) = 0;
    int32_t side = S8(o + 337);
    *B(o + 1) = 1;
    int16_t place = S16(0x08A17F98u + (uint32_t)*B(GAME + (uint32_t)side + 126) * 2);
    *H(o + 114) = (uint16_t)place; *H(o + 112) = (uint16_t)place;
    *B(o + 589) = 8; *B(o + 598) = 0x1E;
    call2(c, 0x1E, 8, f_088D5E44, 0x08865390u);
    int32_t cpu = S8(o + 373);
    if (RESULT != 0 && S8(GAME + 146) == 0) *B(o + 815) = (uint8_t)get_s(c, 3);
    if (cpu == 0) {
        int8_t a = S8(o + 431), b = S8(o + 428);
        *B(o + 313) = (uint8_t)a;
        uint8_t d = *B(o + 385);
        *B(o + 309) = (uint8_t)b; *B(o + 308) = d;
    }
    call1(c, o, f_08865BEC, 0x088653D0u);
    call1(c, o, f_08864BBC, 0x088653D8u);
    call1(c, o, f_08864BB0, 0x088653E0u);
    call1(c, o, f_088597F0, 0x088653E8u);
    call1(c, o, f_08865540, 0x088653F0u);
    call1(c, o, f_08862D88, 0x088653F8u);
    call1(c, o, f_0886499C, 0x08865400u);
    call1(c, o, f_08864D70, 0x08865408u);
    call1(c, o, f_08864BC8, 0x08865410u);
    call(c, f_088374EC, 0x08865418u);
    call1(c, o, f_08864D40, 0x08865420u);
    call1(c, o, f_08864B98, 0x08865428u);
    call1(c, o, f_0886CD5C, 0x08865430u);
    int stand = S16(BATTLE + B_LAYOUT) == 3;
    if (!stand) {
        int32_t mode = S8(GAME + 114), rule = S8(BATTLE + 159);
        set_s(c, 2, (uint32_t)mode);
        stand = mode == 0xD || (mode == 7 && !(S8(BATTLE + 79) < 4)) ||
                (mode == 0x10 && (rule == 4 || rule == 3 || rule == 5)) || mode == 0x11;
    }
    if (!stand) {
        call1(c, o, f_088644F4, 0x088654D8u);
        if (S8(o + 415) == 0) stand = 1;
    }
    if (stand) {
        call1(c, o, f_0886469C, 0x088654C0u);
        call1(c, o, f_088597AC, 0x088654C8u);
    } else {
        *B(o + 4) = 1; *B(o + 5) = 7; *B(o + 6) = 0;
        int32_t quiet = S8(o + 771);
        *B(o + 7) = 0;
        if (quiet == 0) call2(c, o, 0x22, f_0886163C, 0x08865508u);
        call1(c, o, f_088597AC, 0x08865510u);
        call1(c, o, f_0885F79C, 0x08865518u);
    }
    for (int i = 0; i < 7; i++) set_s(c, i, sv[i]);
    set_return_address(c, sv[7]); frame_free(c, 0x30);
}

/* The dizzy wait's last part: the count of tries (+628) down; when it runs out the fall, else the
   wait (+629) starts again from +639. */
static void dizzy_try(Cpu *c, gaddr o, gaddr other, uint32_t back) {
    int32_t left = S8(o + 628) - 1;
    *B(o + 628) = (uint8_t)left;
    if ((int8_t)left >= 0) *B(o + 629) = (uint8_t)S8(o + 639);
    else run_at2(c, o, other, f_08859B44, back);
}

/* (fighter): the dizzy wait (+629), one frame: not while the fight is held (GAME + 38, BATTLE + 13 /
   14), the fighter is not in use, in state 1 / 2 or 3, or +237. While it runs: with no tries left
   (+628) and 24 frames gone, the fall. When it ends: in mode 2 for a side that fights, and against an
   edited kind other than 0 and 4, a try; else the vitality (+112) loses +632, and while some is left a
   try; with none left the knock-out: vitality 0 in mode 2, state 1 / 1 with +117 = 13 and +698,
   0x0885C2B4, the winner's mark (+630, bit 6 for a full bar) into the other side's +248, a fighter
   held (+135) let go into state 1 / 1 / 1, and when 0x088261E0 says the round is over, +630 less 10
   into the other's +552 and BATTLE + 68, with 0x0887E868. A 0x30 frame keeping s0..s5. */
SFA_FUNC(0886625C, dizzy_wait) {
    gaddr o = ARG(0);
    uint32_t sv[7];
    for (int i = 0; i < 6; i++) sv[i] = c->r[16 + i];
    sv[6] = return_address(c);
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 20) = sv[1]; *W(sp + 24) = sv[2];
    gaddr other = *W(o + 92);
    set_s(c, 1, other); set_s(c, 2, GAME);
    int held = S8(GAME + 38) | (*B(o + 1) == 0);
    *W(sp + 28) = sv[3];
    set_s(c, 3, BATTLE);
    held |= S8(BATTLE + 14) | S8(BATTLE + 13);
    *W(sp + 16) = sv[0];
    set_s(c, 0, o);
    *W(sp + 32) = sv[4]; *W(sp + 36) = sv[5]; *W(sp + 40) = sv[6];
    if (held != 0) goto out;
    set_s(c, 4, 1);
    if (*B(o + 4) == 1 && (*B(o + 5) == 3 || *B(o + 5) == 2)) goto out;
    int32_t wait = S8(o + 629);
    if (S8(o + 237) != 0 || wait == 0) goto out;
    wait--;
    *B(o + 629) = (uint8_t)wait;
    if ((int8_t)wait != 0) {
        if (S8(o + 628) == 0 && !(S8(o + 639) - S8(o + 629) < 24)) call2(c, o, other, f_08859B44, 0x08866574u);
        goto out;
    }
    if (S8(GAME + 114) == 2 && (S8(GAME + 57) & (1 << (S8(o + 337) & 31)))) {
        dizzy_try(c, o, other, 0x08866364u);
        goto out;
    }
    int32_t kind = S8(other + 790);
    if (kind != 0 && kind != 4) { dizzy_try(c, o, other, 0x088663ACu); goto out; }
    int32_t vital = S16(o + 112) - S16(o + 632);
    *H(o + 112) = (uint16_t)vital;
    if (!((int16_t)vital < 0)) { dizzy_try(c, o, other, 0x08866404u); goto out; }
    set_s(c, 5, 1);
    if (S8(GAME + 114) == 2) *H(o + 112) = 0;
    *B(o + 4) = 1; *B(o + 5) = 1; *B(o + 6) = 0; *B(o + 7) = 0; *B(o + 117) = 0xD; *B(o + 698) = 1;
    call1(c, o, f_0885C2B4, 0x08866448u);
    int32_t mark = S8(o + 630);
    if (S16(other + 112) == 0x90) mark = (int8_t)(mark | 0x40);
    if (S16(BATTLE + B_LAYOUT) == 0) *B(other + 248) = (uint8_t)mark;
    else if (S8(o + 337) & 2) { *B(FIGHTER_1 + 248) = (uint8_t)mark; *B(FIGHTER_2 + 248) = (uint8_t)mark; }
    else { *B(FIGHTER_3 + 248) = (uint8_t)mark; *B(FIGHTER_4 + 248) = (uint8_t)mark; }
    if (S8(o + 135) != 0) {
        *B(other + 4) = 1; *B(other + 5) = 1; *B(other + 6) = 1; *B(other + 7) = 0;
        *B(other + 119) = 0; *B(other + 116) = 2; *B(other + 117) = 0xF;
        *B(o + 135) = 0;
        uint8_t facing = *B(other + 11);
        *B(other + 135) = 0; *B(other + 579) = 0;
        *B(other + 134) = (uint8_t)(facing ^ 1);
        *B(other + 538) = 0;
        *B(o + 698) = 1;
    }
    call2(c, GAME, BATTLE, f_088261E0, 0x08866518u);
    if (RESULT != 0) {
        *B(other + 552) = (uint8_t)(S8(o + 630) - 10);
        int32_t m = S8(o + 630);
        *B(BATTLE + 43) = 0;
        *B(BATTLE + 68) = (uint8_t)(m - 10);
        call1(c, o, f_0887E868, 0x08866544u);
    }
out:
    for (int i = 0; i < 6; i++) c->r[16 + i] = sv[i];
    set_return_address(c, sv[6]); frame_free(c, 0x30);
}

/* (fighter): the running fighter's timers, one frame each: the dizzy wait (unless in step 9); +573;
   +788 dropped on the ground; the block bar (+252) refilling every third frame (+284) while it is
   broken (+810 is not 1, the other's vitality is not negative): when full again +251, +284, +366 and
   +502 are cleared, else +366 is brought down to it and shared (0x088599EC); +634, +566 and +543;
   the store +816 (not while +127 or held): 0x08863D70 takes what it can, with +670 = 8 and +669 /
   +605 = 2; +699 (then +700 cleared); +555 (then 0x08859AD8) while alive; +266; +669 (then +670
   cleared, +657 = -1); +605 flashing +268. Then, while the fight runs (BATTLE + 13 / 14 / 7, GAME +
   38, alive): with the flags 0x1080400 the meter gain (0x0886CA2C) every 15 frames (8 with 0x1000000)
   by +776, unless +136 or +313; kinds 5 and 6 (+810) regain a point of vitality every 45 / 30 frames
   (+811, unless +539), 0x90 at most; flag 0x10000000 keeps +366 at 0x90 for +812 times, then 0; in
   modes 13 and 19 with the tour record's +79 by line-up, a single fighter on the ground (+6 is not 8)
   gains meter on GAME + 32 bit 0. The flag 0x4000000 sets +254 every frame. A 0x30 frame keeping
   s0..s4. */
SFA_FUNC(08865DDC, fighter_timers) {
    gaddr o = ARG(0);
    uint32_t sv[6];
    for (int i = 0; i < 5; i++) sv[i] = c->r[16 + i];
    sv[5] = return_address(c);
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 20) = sv[1];
    gaddr other = *W(o + 92);
    *W(sp + 28) = sv[3]; *W(sp + 32) = sv[4];
    uint8_t step = *B(o + 5);
    *W(sp + 24) = sv[2];
    *B(o + 694) = 0;
    *W(sp + 16) = sv[0]; *W(sp + 36) = sv[5];
    set_s(c, 0, o); set_s(c, 1, other); set_s(c, 2, 1); set_s(c, 3, BATTLE); set_s(c, 4, GAME);
    if (step != 9) call1(c, o, f_0886625C, 0x08865E2Cu);
    int32_t t = S8(o + 573), kind = S8(o + 810);
    if (t != 0) *B(o + 573) = (uint8_t)(t - 1);
    if (*B(o + 788) != 0 && S8(o + 73) == 0) *B(o + 788) = 0;
    if (kind != 1 && S16(o + 252) != 0 && !(S16(other + 112) < 0)) {
        int32_t bar = S16(o + 252);
        int32_t a = S16(o + 286) - 1, b = S16(o + 284) - 1;
        *H(o + 286) = (uint16_t)a; *H(o + 284) = (uint16_t)b;
        int full = 0;
        if ((int16_t)b == 0) {
            *H(o + 284) = 3;
            bar--;
            *H(o + 252) = (uint16_t)bar;
            if ((int16_t)bar == 0) {
                *B(o + 251) = 0; *H(o + 284) = 0; *H(o + 366) = 0; *B(o + 502) = 0;
                full = 1;
            }
        }
        if (!full) {
            bar = S16(o + 252);
            if (bar < S16(o + 366)) {
                *H(o + 366) = (uint16_t)bar;
                call1(c, o, f_088599EC, 0x08865EF4u);
            }
        }
    }
    {
        int32_t a = S8(o + 634), b = S8(o + 566), d = S8(o + 543);
        if (a != 0) *B(o + 634) = (uint8_t)(a - 1);
        if (b != 0) *B(o + 566) = (uint8_t)(b - 1);
        if (d != 0) *B(o + 543) = (uint8_t)(d - 1);
    }
    if (S8(o + 127) == 0 && *W(o + 816) != 0) {
        uint32_t store = *W(o + 816) - 1;
        if (S8(o + 135) == 0) {
            *W(o + 816) = store;
            call1(c, o, f_08863D70, 0x08865F54u);
            uint32_t took = RESULT;
            if ((took & 0xFFFF) != 0) {
                *B(o + 670) = 8;
                uint32_t now = *W(o + 816);
                *B(o + 669) = 2; *B(o + 605) = 2;
                now -= took;
                if ((int32_t)now < 0) now = 0;
                *W(o + 816) = now;
            }
        }
    }
    {
        uint32_t a = *B(o + 699);
        int32_t vital = S16(o + 112);
        if (a != 0) {
            a--;
            *B(o + 699) = (uint8_t)a;
            if ((a & 0xFF) == 0) *B(o + 700) = 0;
        }
        if (!(vital < 0)) {
            int32_t b = S8(o + 555);
            if (b != 0) {
                b--;
                *B(o + 555) = (uint8_t)b;
                if ((int8_t)b == 0) call1(c, o, f_08859AD8, 0x08865FDCu);
            }
        }
    }
    int32_t t266 = S8(o + 266), t669 = S8(o + 669), flash = S8(o + 605);
    uint32_t flags = *W(o + 792);
    if (t266 != 0) *B(o + 266) = (uint8_t)(t266 - 1);
    if (t669 != 0) {
        t669--;
        *B(o + 669) = (uint8_t)t669;
        if ((int8_t)t669 == 0) { *B(o + 670) = 0; *B(o + 657) = 0xFF; }
    }
    *H(o + 268) = 0;
    if (flash != 0) {
        *B(o + 605) = (uint8_t)(flash - 1);
        *H(o + 268) = (S8(o + 605) & 1) ? 1 : 0xFFFF;
    }
    if ((S8(BATTLE + 14) | S8(BATTLE + 13) | S8(GAME + 38)) != 0 || S16(o + 112) < 0 || S8(BATTLE + 7) != 0)
        goto last;
    set_s(c, 1, 5);
    if (S8(o + 251) == 0 && (flags & 0x01080400u)) {
        int32_t g = S8(o + 776) - 1;
        *B(o + 776) = (uint8_t)g;
        if (!((int8_t)g > 0)) {
            *B(o + 776) = (flags & 0x01000000u) ? 8 : 0xF;
            if (S8(o + 136) == 0 && S8(o + 313) == 0) {
                call2(c, o, 1, f_0886CA2C, 0x088660F4u);
                flags = *W(o + 792);
            }
        }
    }
    kind = S8(o + 810);
    if ((kind == 5 || kind == 6) && S8(o + 539) == 0) {
        int32_t g = S8(o + 811) - 1;
        *B(o + 811) = (uint8_t)g;
        if (!((int8_t)g > 0)) {
            int32_t vital = S16(o + 112);
            *B(o + 811) = kind == 5 ? 0x2D : 0x1E;
            vital++;
            *H(o + 112) = (uint16_t)vital;
            if (!((int16_t)vital < 145)) *H(o + 112) = 0x90;
        }
    }
    if (flags & 0x10000000u) {
        int32_t n = S8(o + 812);
        if (n == 0) *H(o + 366) = 0;
        else if (S16(o + 366) != 0x90) { *H(o + 366) = 0x90; *B(o + 812) = (uint8_t)(n - 1); }
    }
    {
        int32_t mode = S8(GAME + 114);
        if ((mode == 0xD || mode == 0x13) && S8(TOUR + (uint32_t)(int32_t)S16(BATTLE + B_LAYOUT) + 79) != 0 &&
            !(S8(o + 337) & 2) && S8(o + 251) == 0 && *B(o + 6) != 8 && (*B(GAME + 32) & 1)) {
            call2(c, o, 1, f_0886CA2C, 0x08866228u);
            flags = *W(o + 792);
        }
    }
last:
    if (flags & 0x04000000u) *B(o + 254) = 1;
    for (int i = 0; i < 5; i++) c->r[16 + i] = sv[i];
    set_return_address(c, sv[5]); frame_free(c, 0x30);
}

/* (fighter): the running fighter's frame: a player's input (0x08863918, 0x0885DFB0) or the cpu's
   (0x0887B7FC, then 0x0887BB6C when it says so), the timers, 0x08859C10, and the step's handler
   (+5 into the table 0x08A17FA0). */
SFA_FUNC(08859964, fighter_running) {
    gaddr o = ARG(0); uint32_t sv[2];
    int32_t cpu = S8(o + 373);
    enter(c, o, sv);
    if (cpu == 0) {
        call1(c, o, f_08863918, 0x08859984u);
        call1(c, o, f_0885DFB0, 0x0885998Cu);
    } else {
        call1(c, o, f_0887B7FC, 0x0885999Cu);
        if (RESULT != 0) call1(c, o, f_0887BB6C, 0x088599ACu);
    }
    call1(c, o, f_08865DDC, 0x088599B4u);
    call1(c, o, f_08859C10, 0x088599BCu);
    gaddr handler = *W(0x08A17FA0u + (uint32_t)*B(o + 5) * 4);
    ARG(1) = handler; ARG(0) = o;
    c->r[31] = 0x088599DCu;
    rt_call_indirect(c, handler);
    leave(c, sv);
}

/* (fighter): a fighter object's frame: a player's pad (0x08859650), then the round start while +4
   is 0, else the running frame; 0x0886EDA8 last. */
SFA_FUNC(08859750, fighter_frame) {
    gaddr o = ARG(0); int32_t cpu = S8(o + 373);
    
    if (cpu == 0) run_at1(c, o, f_08859650, 0x08859770u);
    if (*B(o + 4) == 0) run_at1(c, o, f_08865290, 0x08859784u);
    else run_at1(c, o, f_08859964, 0x08859794u);
    run_at1(c, o, f_0886EDA8, 0x0885979Cu);
}

/* ---- dizzy: getting up ------------------------------------------------------------------------ */

void f_088632C4(Cpu *c);   /* (fighter): whether it gets up now */
void f_08861848(Cpu *c);   /* (fighter): its animation ticked */
void f_0886E3CC(Cpu *c);   /* (fighter, strength, n): the shake */

/* (fighter): dizzy: it gets up (state 1 / 1 / 2 / 0, +634 = 20, its marks and wait cleared, cue 0x2E and
   the shake (0, 1)) once the match is over (BATTLE + 13), 0x088632C4 says so, or the wait (+82,
   shortened by the mashing 0x08863D70 counts, which also ticks it once or twice and sets +669 / +670)
   runs out; else ticked. */
SFA_FUNC(0885E3D8, fighter_dizzy) {
    gaddr o = ARG(0);
    int up = S8(BATTLE + 13) != 0;
    if (!up) { ARG(0) = o; f_088632C4(c); up = RESULT != 0; }
    if (!up) {
        ARG(0) = o; f_08863D70(c);
        uint32_t mashed = RESULT;
        if ((int32_t)((uint32_t)S16(o + 82) - mashed) < 0) up = 1;
        else {
            if (mashed != 0) {
                if (mashed != 1) { ARG(0) = o; f_08861848(c); }
                ARG(0) = o; f_08861848(c);
                *B(o + 670) = 8; *B(o + 669) = 1;
            }
            uint32_t t = (uint32_t)S16(o + 82) - 1;
            *H(o + 82) = (uint16_t)t;
            if ((int16_t)t == 0) up = 1;
            else { ARG(0) = o; f_08861848(c); }
        }
    }
    if (!up) return;
    *B(o + 4) = 1; *B(o + 5) = 1; *B(o + 6) = 2; *B(o + 7) = 0;
    *B(o + 634) = 0x14; *B(o + 698) = 0; *B(o + 541) = 0;
    int32_t side = S8(o + 337);
    *B(o + 539) = 0; *H(o + 82) = 0;
    ARG(0) = o; ARG(1) = (uint32_t)side; ARG(2) = 0x2E; f_0887C408(c);
    ARG(0) = o; ARG(1) = 0; ARG(2) = 1; f_0886E3CC(c);
}

/* ---- the fighters' frame, and a fight's frame that runs it (moved as they are, 0.211.0) ----------------
   Kept close to the PSP code for the same reason as the rest of this file: the s-registers set before
   the calls (the four fighters in s3 .. s6) stay as they are, in case a callee reads them. */

#define F1       FIGHTER_1
#define F2       FIGHTER_2
#define F3       FIGHTER_3
#define F4       FIGHTER_4
#define FIGHTERS 0x08A17F88u /* the four fighters' addresses */

void f_08858D54(Cpu *c); void f_08864DFC(Cpu *c); void f_0884A4B4(Cpu *c); void f_08859418(Cpu *c);
void f_088592E4(Cpu *c); void f_088590E4(Cpu *c); void f_08859750(Cpu *c); void f_088591F4(Cpu *c);
void f_0885911C(Cpu *c); void f_0885971C(Cpu *c); void f_0886B540(Cpu *c); void f_088368E8(Cpu *c);
void f_08854C10(Cpu *c); void f_0882E28C(Cpu *c); void f_0886D874(Cpu *c); void f_0882D5D8(Cpu *c);
void f_0882D998(Cpu *c); void f_0881DF10(Cpu *c); void f_088377A8(Cpu *c); void f_08873D5C(Cpu *c);
void f_08837690(Cpu *c); void f_0883771C(Cpu *c); void f_08886E18(Cpu *c); void f_088379B8(Cpu *c);
void f_08887AFC(Cpu *c); void f_08870750(Cpu *c); void f_0880B6CC(Cpu *c);

static void call0(Cpu *c, void (*fn)(Cpu *), uint32_t back) { run_at(c, fn, back); }

/* The fighters' frame, unless the game's +39 or the battle's +78 holds it: each fighter in use
   has its first routine run; each one's +73 is copied to its +712; the buttons are read (in the
   practice mode, game mode 2, for the player's fighter only, the other being run by the
   practice mode's frame); three routines for all of them; then the fighters take their turns in
   the order the list at 0x09358410 gives, skipping one that is not in use or has bit 7 of +135,
   and, while any fighter's +237 is set, all but those with it set: a fighter's frame, once more
   when its +135 is 1 (which becomes 2), and its partner's (+92) when +135 is set. Four routines
   for all of them close the frame. A 0x40 frame keeping s0..s8. */
/* twox.c: 2X DRAMATIC BATTLE: the fourth fighter's character, who faces whom */
SFA_FUNC_WRAPPED(08858E80, fighters_frame, twox_fighters_frame) {
    uint32_t sv[10];
    for (int i = 0; i < 8; i++) sv[i] = get_s(c, i);
    sv[8] = get_reg(c, R_S8); sv[9] = return_address(c);
    gaddr sp = frame_alloc(c, 0x40);
    *W(sp + 16) = sv[0];
    set_s(c, 0, GAME);
    for (int i = 1; i < 8; i++) *W(sp + 16 + 4 * i) = sv[i];
    *W(sp + 48) = sv[8]; *W(sp + 52) = sv[9];
    if (S8(GAME + 39) == 0 && S8(BATTLE + 78) == 0) {
        set_s(c, 1, FIGHTERS);
        set_s(c, 7, 1);
        set_s(c, 3, F1); set_s(c, 4, F2); set_s(c, 5, F3); set_s(c, 6, F4);
        set_s(c, 2, FIGHTERS);
        for (set_reg(c, R_S8, 0); (int32_t)get_reg(c, R_S8) < 4; set_reg(c, R_S8, get_reg(c, R_S8) + 1), set_s(c, 2, get_s(c, 2) + (4))) {
            ARG(0) = *W(get_s(c, 2));
            ARG(1) = *B(ARG(0));
            if (ARG(1) != 0) call0(c, f_08858D54, 0x08858F18u);
        }
        set_reg(c, R_S8, F1);
        *B(F1 + 712) = *B(F1 + 73);
        set_s(c, 2, F2);
        *B(F2 + 712) = *B(F2 + 73);
        *B(F3 + 712) = *B(F3 + 73);
        *B(F4 + 712) = *B(F4 + 73);
        if (S8(GAME + 114) == 2) {
            if (S8(GAME + 57) == 1) {
                call1(c, F1, f_08864DFC, 0x08858F74u);
                call2(c, F2, F1, f_0884A4B4, 0x08858F80u);
            } else {
                call1(c, F2, f_08864DFC, 0x08858F90u);
                call2(c, F1, F2, f_0884A4B4, 0x08858F9Cu);
            }
        } else {
            set_s(c, 0, FIGHTERS);
            for (set_s(c, 2, 0); (int32_t)get_s(c, 2) < 4; set_s(c, 2, get_s(c, 2) + 1), set_s(c, 0, get_s(c, 0) + (4))) {
                ARG(0) = *W(get_s(c, 0));
                ARG(1) = *B(ARG(0));
                if (ARG(1) != 0) call0(c, f_08864DFC, 0x08858FC0u);
            }
        }
        call0(c, f_08859418, 0x08858FD8u);
        call0(c, f_088592E4, 0x08858FE0u);
        call0(c, f_088590E4, 0x08858FE8u);
        set_reg(c, R_S8, 0x09360000u);
        for (set_s(c, 0, 0); (int32_t)get_s(c, 0) < 4; set_s(c, 0, get_s(c, 0) + 1)) {
            gaddr f = *W(FIGHTERS + (uint32_t)*B(*W(0x09358410u) + get_s(c, 0)) * 4);
            set_s(c, 2, f);
            if ((S8(f + 135) & 0x80) != 0 || *B(f) == 0) continue;
            if ((S8(F3 + 237) | S8(F4 + 237) | S8(F1 + 237) | S8(F2 + 237)) != 0 && S8(f + 237) == 0) continue;
            call1(c, f, f_08859750, 0x0885905Cu);
            int32_t again = S8(f + 135);
            if (again == 0) continue;
            if (again == 1) {
                *B(f + 135) = 2;
                call1(c, f, f_08859750, 0x0885907Cu);
            }
            call1(c, *W(f + 92), f_08859750, 0x08859084u);
        }
        call0(c, f_088591F4, 0x0885909Cu);
        call0(c, f_0885911C, 0x088590A4u);
        call0(c, f_0885971C, 0x088590ACu);
        call0(c, f_0886B540, 0x088590B4u);
    }
    for (int i = 0; i < 8; i++) set_s(c, i, sv[i]);
    set_reg(c, R_S8, sv[8]); set_return_address(c, sv[9]);
    frame_free(c, 0x40);
}

/* (a, b): a fight's frame, unless b's +15 holds it. While a's +89 is clear the fight itself
   runs: b's slow motion (+28 frames of it left, each lasting the count at +29, begun again from
   +30) says in +78 whether this frame is held; a's count at +59 goes up unless b's +52 is set;
   then the fight's routines, the fighters' frame among them. The drawing's routines run either
   way. A 0x20 frame keeping s0, s1. */
SFA_FUNC(088BE574, fight_frame_b) {
    gaddr a = ARG(0), b = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 20) = s1;
    c->r[17] = a;
    *W(sp + 16) = s0; *W(sp + 24) = ra;
    c->r[16] = b;
    if (S8(b + 15) == 0) {
        if (S8(a + 89) == 0) {
            uint32_t held = 0;
            int32_t slow = S8(b + 28);
            if (slow != 0) {
                int32_t left = S8(b + 29) - 1;
                *B(b + 29) = (uint8_t)left;
                if ((int8_t)left != 0) held = 1;
                else {
                    *B(b + 28) = (uint8_t)(slow - 1);
                    *B(b + 29) = *B(b + 30);
                }
            }
            *B(b + 78) = (uint8_t)held;
            if (S8(b + 52) == 0) *B(a + 59) = (uint8_t)(S8(a + 59) + 1);
            call0(c, f_088368E8, 0x088BE600u);
            call0(c, f_08854C10, 0x088BE608u);
            call2(c, a, b, f_0882E28C, 0x088BE614u);
            call0(c, f_08858E80, 0x088BE61Cu);
            call0(c, f_0886D874, 0x088BE624u);
            call0(c, f_0882D5D8, 0x088BE62Cu);
            call2(c, a, b, f_0882D998, 0x088BE638u);
        }
        call0(c, f_0881DF10, 0x088BE640u);
        call0(c, f_088377A8, 0x088BE648u);
        call0(c, f_08873D5C, 0x088BE650u);
        call0(c, f_08837690, 0x088BE658u);
        call0(c, f_0883771C, 0x088BE660u);
        call0(c, f_08886E18, 0x088BE668u);
        call0(c, f_088379B8, 0x088BE670u);
        call0(c, f_08887AFC, 0x088BE678u);
        call0(c, f_08870750, 0x088BE680u);
        call0(c, f_0880B6CC, 0x088BE688u);
    }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x20);
}

/* ---- two more fight frames (moved as they are, 0.212.0): the usual one, and a wait with a message
   that runs one ------------------------------------------------------------------------------------- */

void f_088368E8(Cpu *c); void f_08854C10(Cpu *c); void f_0882E28C(Cpu *c); void f_08858E80(Cpu *c);
void f_0886D874(Cpu *c); void f_0882D5D8(Cpu *c); void f_0882D998(Cpu *c); void f_0881DF10(Cpu *c);
void f_088377A8(Cpu *c); void f_08873D5C(Cpu *c); void f_08837690(Cpu *c); void f_0883771C(Cpu *c);
void f_08886E18(Cpu *c); void f_0888D64C(Cpu *c); void f_088379B8(Cpu *c); void f_08887AFC(Cpu *c);
void f_08870750(Cpu *c); void f_0880B6CC(Cpu *c); void f_0880A6CC(Cpu *c); void f_088BE574(Cpu *c);


/* (a, b): a fight's frame, unless b's +15 holds it. While a's +145 is clear the fight itself
   runs: b's slow motion (+28 frames of it left, each lasting the count at +29, begun again from
   +30) says in +78 whether this frame is held; a's count at +59 goes up unless b's +52 is set;
   then the fight's routines, the fighters' frame among them. Of the drawing's routines only the
   first and last run while a's +145 is set. A 0x20 frame keeping s0, s1. */
SFA_FUNC(0882485C, fight_frame_a) {
    gaddr a = ARG(0), b = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 20) = s1;
    c->r[17] = a;
    *W(sp + 16) = s0; *W(sp + 24) = ra;
    c->r[16] = b;
    if (S8(b + 15) == 0) {
        if (S8(a + 145) == 0) {
            uint32_t held = 0;
            int32_t slow = S8(b + 28);
            if (slow != 0) {
                int32_t left = S8(b + 29) - 1;
                *B(b + 29) = (uint8_t)left;
                if ((int8_t)left != 0) held = 1;
                else {
                    *B(b + 28) = (uint8_t)(slow - 1);
                    *B(b + 29) = *B(b + 30);
                }
            }
            *B(b + 78) = (uint8_t)held;
            if (S8(b + 52) == 0) *B(a + 59) = (uint8_t)(S8(a + 59) + 1);
            call0(c, f_088368E8, 0x088248E8u);
            call0(c, f_08854C10, 0x088248F0u);
            call2(c, a, b, f_0882E28C, 0x088248FCu);
            call0(c, f_08858E80, 0x08824904u);
            call0(c, f_0886D874, 0x0882490Cu);
            call0(c, f_0882D5D8, 0x08824914u);
            call2(c, a, b, f_0882D998, 0x08824920u);
        }
        call0(c, f_0881DF10, 0x08824928u);
        if (S8(a + 145) == 0) {
            call0(c, f_088377A8, 0x0882493Cu);
            call0(c, f_08873D5C, 0x08824944u);
            call0(c, f_08837690, 0x0882494Cu);
            call0(c, f_0883771C, 0x08824954u);
            call0(c, f_08886E18, 0x0882495Cu);
            call0(c, f_0888D64C, 0x08824964u);
            call0(c, f_088379B8, 0x0882496Cu);
            call0(c, f_08887AFC, 0x08824974u);
            call0(c, f_08870750, 0x0882497Cu);
            call0(c, f_0888D64C, 0x08824984u);
        }
        call0(c, f_0880B6CC, 0x0882498Cu);
    }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x20);
}

/* (a, b): a wait of a's +16 frames: while it lasts both first fighters' +112 and +114 are held
   at 0x90, the message at 0x089FFDA0 is drawn and the fight's frame runs; when it is over a's
   step (+4) goes on, both fighters' +1 are cleared and b's +14 set. A 0x30 frame keeping s0,
   s1. */
SFA_FUNC(088BE018, fight_wait_with_message) {
    gaddr a = ARG(0), b = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 36) = s1;
    c->r[17] = a;
    *W(sp + 32) = s0;
    c->r[16] = b;
    int32_t left = S16(a + 16) - 1;
    *H(a + 16) = (uint16_t)left;
    *W(sp + 40) = ra;
    if ((int16_t)left < 0) {
        ARG(3) = 1;
        *H(a + 4) = (uint16_t)(*H(a + 4) + 1);
        *B(F2 + 1) = 0;
        *B(F1 + 1) = 0;
        *B(b + 14) = 1;
    } else {
        *H(F2 + 114) = 0x90;
        *H(F1 + 114) = 0x90;
        *H(F2 + 112) = 0x90;
        *H(F1 + 112) = 0x90;
        ARG(0) = 0x089FFDA0u; ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xC8; ARG(4) = 4;
        call(c, f_0880A6CC, 0x088BE088u);
        call2(c, a, b, f_088BE574, 0x088BE094u);
    }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x30);
}

/* ---- a fighter's frame record set ---- */

#define F_FRAME_RECORD 28
#define F_FRAME_LIST   352           /* its frame records, a word each */
#define F_FRAME_SET    152

void f_08876894(Cpu *c);   /* (fighter, record): the frame record read */

/* (fighter, n): entry n of its frame list becomes its frame record and is read; +152 set. */
SFA_FUNC(0887684C, fighter_set_frame) {
    gaddr fighter = ARG(0);
    uint32_t record = *W(*W(fighter + F_FRAME_LIST) + (ARG(1) & 0xFFFF) * 4);
    *W(fighter + F_FRAME_RECORD) = record;
    ARG(0) = fighter; ARG(1) = record; f_08876894(c);
    *W(fighter + F_FRAME_SET) = 1;
}

/* ---- a fighter's life at the start, by mode ---- */

#define G_MODE_FF      114           /* s8 */
#define G_137_FF       137
#define B_KIND_FF      79
#define B_FREE_TEAM    159           /* s8: 2 Free Battle's TEAM */
#define B_2_FF         2             /* s16 */
#define B_CPU_SIDES    156           /* s8: a bit for each side the edit's life applies to */
#define E_KIND         904           /* EDIT +904: 2 the edited fighter plays */
#define E_LIFE         912           /* u8 */
#define F_LIFE         112           /* s16 */
#define F_LIFE_MAX     114           /* s16 */
#define F_GAUGE_FF     366           /* s16 */
#define F_ID_FF        337           /* s8: bit 1 the second side */
#define F_CPU_FF       373
#define F_PARTY_413    413           /* s8: copied to +1 for the second side's computer */
#define F_START_LIFE   420           /* s16 */
#define F_START_GAUGE  422           /* s16 */
#define F_KEEPS_GAUGE  441
#define MODE_SURVIVAL  7

static void life_set(gaddr fighter, int16_t life) { *H(fighter + F_LIFE_MAX) = (uint16_t)life; *H(fighter + F_LIFE) = (uint16_t)life; }
static void second_side_party(gaddr fighter) {
    if (S8(fighter + F_ID_FF) & 2) *B(fighter + 1) = (uint8_t)S8(fighter + F_PARTY_413);
}

/* (fighter): its life (and the gauge it starts with) by mode. Survival's kinds 7, 8 and 10: its start
   life (a person also its start gauge); kinds 4 and 5 the first side's both; other kinds the life
   only. Mode 6 and Free Battle's TEAM: the life and, unless kept, the gauge (a person only with +413).
   Otherwise, with GAME + 137: the edited fighter's life (0x90 when BATTLE + 2 is 0) and gauge for a
   person, and the edit's life for a computer on a side BATTLE + 156 marks. The second side's computer
   copies +413 into +1. */
SFA_FUNC(08865BEC, fighter_life_by_mode) {
    gaddr fighter = ARG(0);
    int8_t mode = S8(GAME + G_MODE_FF);
    int cpu = S8(fighter + F_CPU_FF) != 0;
    if (mode == MODE_SURVIVAL) {
        int8_t kind = S8(BATTLE + B_KIND_FF);
        if (kind == 7 || kind == 10 || kind == 8) {
            life_set(fighter, S16(fighter + F_START_LIFE));
            if (!cpu) *H(fighter + F_GAUGE_FF) = (uint16_t)S16(fighter + F_START_GAUGE);
            else second_side_party(fighter);
            return;
        }
        if (kind == 4 || kind == 5) {
            if (S8(fighter + F_ID_FF) & 2) return;
            *H(fighter + F_GAUGE_FF) = (uint16_t)S16(fighter + F_START_GAUGE);
        }
        life_set(fighter, S16(fighter + F_START_LIFE));
        return;
    }
    if (mode == 6 || (mode == 0x10 && S8(BATTLE + B_FREE_TEAM) == 2)) {
        if (!cpu && S8(fighter + F_PARTY_413) == 0) return;
        life_set(fighter, S16(fighter + F_START_LIFE));
        if (cpu) second_side_party(fighter);
        if (S8(fighter + F_KEEPS_GAUGE) != 0) return;
        *H(fighter + F_GAUGE_FF) = (uint16_t)S16(fighter + F_START_GAUGE);
        return;
    }
    if (S8(GAME + G_137_FF) == 0) return;
    if (S8(EDIT + E_KIND) == 2 && !cpu) {
        if (S16(BATTLE + B_2_FF) == 0) *H(fighter + F_START_LIFE) = 0x90;
        life_set(fighter, S16(fighter + F_START_LIFE));
        *H(fighter + F_GAUGE_FF) = (uint16_t)S16(fighter + F_START_GAUGE);
    }
    if (!cpu) return;
    int8_t side = S8(fighter + F_ID_FF);
    if ((S8(BATTLE + B_CPU_SIDES) & (1 << (side & 31))) == 0) return;
    life_set(fighter, (int16_t)*B(EDIT + E_LIFE));
    if (S8(fighter + F_PARTY_413) != 0) second_side_party(fighter);
}

#include "../select/slot_tables.h"

/* ---- the fighters' drawing order by line-up ---- */

void f_0886D764(Cpu *c);   /* (): two fighters */
void f_0886D944(Cpu *c);   /* (a, b, d): three fighters */

/* (): the fighters' drawing order by the line-up: 0 the two fighters; 1 player 1 and the partners;
   2 player 2 and the partners; 3 the partners, then players 1 and 2. */
SFA_FUNC(0886D874, fighters_draw_order_by_lineup) {
    static const uint8_t ORDER[4][3] = { { 0 }, { 0, 2, 3 }, { 1, 2, 3 }, { 2, 0, 1 } };
    int32_t lineup = S16(0x092E1228u + 56);
    if (lineup == 0) { f_0886D764(c); return; }
    if (lineup < 1 || lineup > 3) return;
    ARG(0) = fighter_at(ORDER[lineup][0]); ARG(1) = fighter_at(ORDER[lineup][1]); ARG(2) = fighter_at(ORDER[lineup][2]);
    f_0886D944(c);
}

/* ---- three fighters in drawing order ---- */

#define DRAW_ORDER     0x092E22E8u   /* three words */

void f_0886D860(Cpu *c);   /* (a, b): two words swapped */

/* The height of a fighter's current frame row (its +7 byte). */
static int32_t frame_row_height(gaddr f) {
    return *B(*W(*W(f + 416) + 16) + 12u * *H(*W(f + 28) + 8) + 7);
}

/* (a, b, d): three fighters put in drawing order: by +135 (one ahead, one behind) and +261 when a has
   +135 set, else by their frame rows' heights, smallest first. The three live on the stack, where the
   swap works on them. */
SFA_FUNC(0886D944, fighters_draw_order) {
    gaddr sp = frame_alloc(c, 0x40);
    gaddr order = sp + 16;
    *W(order) = ARG(0); *W(order + 4) = ARG(1); *W(order + 8) = ARG(2);
#define SWAP(x, y) do { ARG(0) = order + (x); ARG(1) = order + (y); f_0886D860(c); } while (0)
    gaddr a = *W(order), b = *W(order + 4), d = *W(order + 8);
    int32_t k = S8(a + 135);
    if (k > 0) {
        if (S8(b + 135) == 0) SWAP(4, 8);
        if (S8(*W(order + 4) + 261) == 0) SWAP(0, 4);
    } else if (k < 0) {
        if (S8(b + 135) == 0) SWAP(4, 8);
        if (S8(*W(order) + 261) != 0) SWAP(0, 4);
    } else {
        int32_t ha = frame_row_height(a), hb = frame_row_height(b), hd = frame_row_height(d);
        if (hb >= ha) {
            SWAP(0, 4);
            if (hd >= ha) { SWAP(4, 8); if (hd >= hb) SWAP(0, 4); }
        } else if (hd >= hb) { SWAP(4, 8); if (hd >= ha) SWAP(0, 4); }
    }
#undef SWAP
    *W(DRAW_ORDER) = *W(order);
    *W(DRAW_ORDER + 4) = *W(order + 4);
    *W(DRAW_ORDER + 8) = *W(order + 8);
    frame_free(c, 0x40);
}

/* ---- the two fighters' drawing order ---- */

/* (): which of fighters 1 and 2 is drawn in front: by +135 (set: by the other's or its own +261), else
   by their frame rows' heights (the larger behind). The two live on the stack, where the swap works
   on them. */
SFA_FUNC(0886D764, fighters_order) {
    frame_alloc(c, 0x20);
    gaddr order = frame_at(c, 16);
    *W(order) = fighter_at(0);
    *W(order + 4) = fighter_at(1);
    gaddr f1 = *W(order);
    int8_t v = S8(f1 + 135);
    int swap;
    if (v == 0) swap = frame_row_height(f1) < frame_row_height(*W(order + 4));
    else if (v < 0) swap = S8(f1 + 261) != 0;
    else swap = S8(*W(order + 4) + 261) == 0;
    if (swap) { ARG(0) = order; ARG(1) = order + 4; f_0886D860(c); }
    *W(DRAW_ORDER) = *W(order);
    *W(DRAW_ORDER + 4) = *W(order + 4);
    ARG(0) = DRAW_ORDER;
    frame_free(c, 0x20);
}


void f_0886D944(Cpu *c);

/* The end of a routine (0x20 frame): 0x0886D944 on the three records at 0x092E3EA0, 0x092E47D0
   and 0x092E4C68. */
SFA_FUNC(0886D8D0, tail_d944_three) {
    ARG(0) = 0x092E3EA0u; ARG(1) = 0x092E47D0u; ARG(2) = 0x092E4C68u;
    call(c, f_0886D944, 0x0886D8ECu);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



/* (fighter): for the second side (+337 bit 1), its +252 lowers the third (+337 2: 0x092E4C68) or the
 * second fighter's (0x092E47D0) +366 when it is below it. */
SFA_FUNC(08859A28, lower_partner_366) {
    ARG(1) = (uint32_t)S8(ARG(0) + 337);
    ARG(2) = ARG(1) & 2;
    int first = ARG(2) == 0;
    ARG(2) = 2;
    if (first) return;
    int other = ARG(1) != ARG(2);
    ARG(0) = (uint32_t)S16(ARG(0) + 252);
    ARG(1) = other ? 0x092E47D0u : 0x092E4C68u;
    ARG(2) = (uint32_t)S16(ARG(1) + 366);
    ARG(2) = (int32_t)ARG(0) < (int32_t)ARG(2);
    if (ARG(2) == 0) return;
    *H(ARG(1) + 366) = (uint16_t)ARG(0);
}



/* The end of a check (fighter in a0, n in a1): for n below 4 and bit 1 of its +337 clear, the
 * least +252 kept at +366 of the record at 0x092E3EA0 (0x092E4338 when +337 is clear). */
SFA_FUNC(08859A14, tail_least_252_366) {
    ARG(1) = (int32_t)ARG(1) < 4;
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 337);
    ARG(2) = ARG(1) & 2;
    if (ARG(2) != 0) return;
    int set = ARG(1) != 0;
    ARG(0) = (uint32_t)S16(ARG(0) + 252);
    ARG(1) = set ? 0x092E3EA0u : 0x092E4338u;
    ARG(2) = (uint32_t)S16(ARG(1) + 366);
    ARG(2) = (int32_t)ARG(0) < (int32_t)ARG(2);
    if (ARG(2) != 0) *H(ARG(1) + 366) = (uint16_t)ARG(0);
}



void f_088487E8(Cpu *c);
void f_08849E54(Cpu *c);
void f_08849E9C(Cpu *c);
void f_08849F44(Cpu *c);
void f_0884AB58(Cpu *c);

/* The end of a routine with s0..s4 kept in a 0x40 frame (s0, s1 the two players, s2 the menu): s2's
 * +17 and +11 cleared, 0x0884AB58 (s2, s0, s1, 1), 0x08849E54 (s2, s0), 0x08849E9C (s2, s1) and (s2,
 * s0), s0's +764 and +752 its +362 & 0x83FF, then 0x08849F44 (s2, s0, s1) and 0x088487E8 (s2, s0,
 * s1). */
SFA_FUNC(0884A5F8, tail_menu_players_calls) {
    *B(c->r[18] + 17) = 0;
    *B(c->r[18] + 11) = 0;
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17];
    ARG(3) = 1; call(c, f_0884AB58, 0x0884A614u);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; call(c, f_08849E54, 0x0884A620u);
    ARG(0) = c->r[18]; ARG(1) = c->r[17]; call(c, f_08849E9C, 0x0884A62Cu);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; call(c, f_08849E9C, 0x0884A638u);
    ARG(0) = *H(c->r[16] + 362) & 0x83FF;
    *H(c->r[16] + 764) = (uint16_t)ARG(0);
    *H(c->r[16] + 752) = (uint16_t)ARG(0);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17]; call(c, f_08849F44, 0x0884AB28u);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17]; call(c, f_088487E8, 0x0884AB38u);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}



void f_088487E8(Cpu *c);
void f_08849E9C(Cpu *c);
void f_08849F44(Cpu *c);
void f_0884AB58(Cpu *c);

/* The end of a routine with s0..s4 kept in a 0x40 frame (s0, s1 the two players, s2 the menu): s2's
 * count at +42 one down (below zero: +42 cleared and +40 = 1), s0's +362 cleared, then 0x0884AB58 (s2,
 * s0, s1, 1), 0x08849E9C (s2, s1) and (s2, s0), 0x08849F44 (s2, s0, s1) and 0x088487E8 (s2, s0, s1). */
SFA_FUNC(0884AAC4, tail_menu_count_42_calls) {
    ARG(0) = (uint32_t)S16(c->r[18] + 42) - 1;
    ARG(1) = ARG(0) << 16;
    *H(c->r[18] + 42) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
    int left = (int32_t)ARG(0) >= 0;
    ARG(0) = 1;
    if (!left) {
        *H(c->r[18] + 42) = 0;
        *B(c->r[18] + 40) = 1;
    }
    *H(c->r[16] + 362) = 0;
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17];
    ARG(3) = 1; call(c, f_0884AB58, 0x0884AB00u);
    ARG(0) = c->r[18]; ARG(1) = c->r[17]; call(c, f_08849E9C, 0x0884AB0Cu);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; call(c, f_08849E9C, 0x0884AB18u);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17]; call(c, f_08849F44, 0x0884AB28u);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17]; call(c, f_088487E8, 0x0884AB38u);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}



void f_0880A6CC(Cpu *c);
void f_08828C04(Cpu *c);
void f_088487E8(Cpu *c);
void f_08849F44(Cpu *c);

/* The end of a routine with s0..s4 kept in a 0x40 frame (s0, s1 the two players, s2 the menu): both
 * players' +362, +752, +764 cleared, 0x0880A6CC (0x089FEDF8, 0, 0x78, 0x5A, 9) with bit 3 of the word at
 * 0x08E75C58, 0x08828C04 (s1) while the menu's +40 is below 2, then 0x08849F44 (s2, s0, s1) and
 * 0x088487E8 (s2, s0, s1). */
SFA_FUNC(0884A908, tail_menu_clear_players_calls) {
    *H(c->r[17] + 362) = 0;
    *H(c->r[17] + 752) = 0;
    *H(c->r[17] + 764) = 0;
    *H(c->r[16] + 362) = 0;
    *H(c->r[16] + 752) = 0;
    *H(c->r[16] + 764) = 0;
    ARG(0) = 0x08E70000u;
    ARG(0) = *W(ARG(0) + 23640);
    ARG(0) &= 8;
    int set = ARG(0) != 0;
    ARG(0) = 0x08A00000u;
    if (set) {
        ARG(1) = 0;
        ARG(2) = 0x78;
        ARG(3) = 0x5A;
        ARG(4) = 9;
        ARG(0) -= 0x1208; call(c, f_0880A6CC, 0x0884A94Cu);
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 40);
    ARG(0) = (int32_t)ARG(0) < 2;
    int low = ARG(0) != 0;
    ARG(0) = c->r[18];
    if (low) {
        ARG(0) = c->r[17]; call(c, f_08828C04, 0x0884A964u);
        ARG(0) = c->r[18];
    }
    ARG(1) = c->r[16];
    ARG(2) = c->r[17]; call(c, f_08849F44, 0x0884AB28u);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17]; call(c, f_088487E8, 0x0884AB38u);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}



void f_088487E8(Cpu *c);
void f_08849E9C(Cpu *c);
void f_08849F44(Cpu *c);
void f_0884AB58(Cpu *c);

/* (the tail of a menu step; s0 and s1 two pads, s2 the menu): with the round's byte at 0x092E1254 at 6,
 * the menu's +40 one up, its pending half (+46) written as 0x2000 at 0x09525888 + its +44 * 2 and
 * cleared, +42 and +44 cleared; then 0x0884AB58 (menu, s0, s1, 1), 0x08849E9C (menu, s1) and (menu,
 * s0), 0x08849F44 (menu, s0, s1) and 0x088487E8 (menu, s0, s1); then the caller's s0..s4 and ra back and
 * its 0x40 frame gone. */
SFA_FUNC(0884A9A4, menu_tail_ab58_9e9c_9f44_87e8) {
    ARG(1) = (uint32_t)S8(0x092E1254u);
    ARG(0) = 6;
    int six = ARG(1) == ARG(0);
    ARG(0) = c->r[18];
    if (six) {
        ARG(0) = (uint32_t)S8(c->r[18] + 40) + 1;
        ARG(1) = (uint32_t)S16(c->r[18] + 46);
        *B(c->r[18] + 40) = (uint8_t)ARG(0);
        if (ARG(1) != 0) {
            ARG(0) = (uint32_t)S16(c->r[18] + 44);
            ARG(2) = 0x09525888u;
            ARG(0) = ARG(0) + ARG(0) + ARG(2);
            ARG(1) = 0x2000;
            *H(ARG(0)) = 0x2000;
            *H(c->r[18] + 46) = 0;
        }
        *H(c->r[18] + 42) = 0;
        *H(c->r[18] + 44) = 0;
        ARG(0) = c->r[18];
    }
    ARG(1) = c->r[16];
    ARG(2) = c->r[17];
    ARG(3) = 1; call(c, f_0884AB58, 0x0884AB00u);
    ARG(0) = c->r[18];
    ARG(1) = c->r[17]; call(c, f_08849E9C, 0x0884AB0Cu);
    ARG(0) = c->r[18];
    ARG(1) = c->r[16]; call(c, f_08849E9C, 0x0884AB18u);
    ARG(0) = c->r[18];
    ARG(1) = c->r[16];
    ARG(2) = c->r[17]; call(c, f_08849F44, 0x0884AB28u);
    ARG(0) = c->r[18];
    ARG(1) = c->r[16];
    ARG(2) = c->r[17]; call(c, f_088487E8, 0x0884AB38u);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}



void f_08828C04(Cpu *c);
void f_088487E8(Cpu *c);
void f_08849F44(Cpu *c);

/* (tail, s0 a, s1 the fighter, s2 the state): at round step +44 = 6 the fighter's inputs (+362, +752,
 * +764) cleared, the state's +40 one up with +42 = 0x258, +44 = 0 and +46 = 1, and the three bytes of
 * the side (bit 0 of +53 of 0x08E75910: +16, else +36 of 0x08A058A0) into 0x09525D98; with +40 below 2
 * 0x08828C04 (fighter); then 0x08849F44 and 0x088487E8 (state, s0, fighter) and the caller's s0..s4 and
 * ra back and its 0x40 frame gone. */
SFA_FUNC(0884A690, state_44_6_tail) {
    ARG(1) = (uint32_t)S8(0x092E1228u + 44);
    ARG(0) = 6;
    if (ARG(1) == ARG(0)) {
        *H(c->r[17] + 362) = 0;
        *H(c->r[17] + 752) = 0;
        *H(c->r[17] + 764) = 0;
        ARG(0) = (uint32_t)S8(c->r[18] + 40) + 1;
        ARG(1) = 0x258;
        *B(c->r[18] + 40) = (uint8_t)ARG(0);
        *H(c->r[18] + 42) = 0x258;
        ARG(0) = 1;
        *H(c->r[18] + 44) = 0;
        *H(c->r[18] + 46) = 1;
        ARG(4) = (uint32_t)S8(0x08E75910u + 53) & 1;
        ARG(0) = 0x08A058A0u;
        ARG(1) = 0x09520000u;
        ARG(2) = 0x09520000u;
        ARG(3) = 0x09520000u;
        uint32_t off = ARG(4) != 0 ? 16 : 36;
        ARG(4) = (uint32_t)S8(ARG(0) + off);
        ARG(5) = (uint32_t)S8(ARG(0) + off + 1);
        *B(ARG(1) + 23960) = (uint8_t)ARG(4);
        ARG(0) = (uint32_t)S8(ARG(0) + off + 2);
        *B(ARG(2) + 23961) = (uint8_t)ARG(5);
        *B(ARG(3) + 23962) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[18] + 40);
    ARG(0) = (int32_t)ARG(0) < 2;
    int few = ARG(0) != 0;
    ARG(0) = c->r[18];
    if (few) {
        ARG(0) = c->r[17]; call(c, f_08828C04, 0x0884A964u);
        ARG(0) = c->r[18];
    }
    ARG(1) = c->r[16];
    ARG(2) = c->r[17]; call(c, f_08849F44, 0x0884AB28u);
    ARG(0) = c->r[18];
    ARG(1) = c->r[16];
    ARG(2) = c->r[17]; call(c, f_088487E8, 0x0884AB38u);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}



void f_0880A6CC(Cpu *c);
void f_08828C04(Cpu *c);
void f_088487E8(Cpu *c);
void f_08849F44(Cpu *c);

/* (tail, a0 the phase, s0 and s1 the players, s2 the state): phases 0..3 clear both players' pads (+362,
 * +752, +764), phases 0..2 also running the state's +52 count down (its end moving +40 on); both show 0x089FEDF8 with bit 8 of 0x08E75C58; then 0x08828C04 (s1) while +40 is under 2,
 * 0x08849F44 and 0x088487E8 (state, s0, s1); then s0..s4 and ra back from +32 and the 0x40 frame gone. */
SFA_FUNC(0884A674, round_intro_tail) {
    ARG(1) = (int32_t)ARG(0) < 3;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (ARG(1) != 0 || ARG(0) != 0) {
        *H(c->r[17] + 362) = 0;
        *H(c->r[17] + 752) = 0;
        *H(c->r[17] + 764) = 0;
        *H(c->r[16] + 362) = 0;
        *H(c->r[16] + 752) = 0;
        *H(c->r[16] + 764) = 0;
        uint32_t ra = 0x0884A94Cu;
        if (ARG(1) != 0) {
            ra = 0x0884A900u;
            ARG(0) = *W(c->r[18] + 52) - 1;
            *W(c->r[18] + 52) = ARG(0);
            if ((int32_t)ARG(0) < 0) {
                *W(c->r[18] + 52) = 0;
                *B(c->r[18] + 40) = (uint8_t)((uint32_t)S8(c->r[18] + 40) + 1);
            }
        }
        if (*W(0x08E75C58u) & 8) {
            ARG(0) = 0x089FEDF8u; ARG(1) = 0; ARG(2) = 0x78; ARG(3) = 0x5A; ARG(4) = 9;
            call(c, f_0880A6CC, ra);
        }
    }
    if (S8(c->r[18] + 40) < 2) {
        ARG(0) = c->r[17]; call(c, f_08828C04, 0x0884A964u);
    }
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17];
    call(c, f_08849F44, 0x0884AB28u);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17];
    call(c, f_088487E8, 0x0884AB38u);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}



void f_088487E8(Cpu *c);
void f_08849E9C(Cpu *c);
void f_08849F44(Cpu *c);
void f_0884A2D0(Cpu *c);
void f_0884AB58(Cpu *c);

/* (tail, a0 the phase, s0 and s1 the players, s2 the state): phases 0 and 1 play the demo pad: s0's
 * +362 from the next half of 0x09525888 (+44 the index; bit 0x2000 ends it: +42 10 and phase 2 at
 * +40), its left/right swapped when the facing and side agree, and 0x0884A2D0 with it; phase 2 runs the
 * +42 count (its end: phase 1) with the pad clear; then 0x0884AB58 (1), 0x08849E9C for both,
 * 0x08849F44 and 0x088487E8; then s0..s4 and ra back from +32 and the 0x40 frame gone. */
SFA_FUNC(0884A988, demo_pad_tail) {
    ARG(1) = (int32_t)ARG(0) < 2;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (ARG(1) != 0) {
        *H(c->r[16] + 362) = 0;
        ARG(0) = c->r[18] + 0x2C;
        ARG(1) = (uint32_t)S16(ARG(0));
        ARG(2) = 0x09520000u;
        ARG(3) = ARG(1) + ARG(1);
        *H(ARG(0)) = (uint16_t)(ARG(1) + 1);
        *H(c->r[16] + 362) = *H(ARG(3) + 0x09525888u);
        ARG(0) = *H(c->r[16] + 362) & 0x2000;
        if (ARG(0) != 0) {
            *H(c->r[16] + 362) = 0;
            *H(c->r[18] + 44) = 0;
            *H(c->r[18] + 42) = 0xA;
            *B(c->r[18] + 40) = 2;
            ARG(1) = *H(c->r[16] + 362);
        } else {
            int facing = *B(c->r[16] + 11) != 0;
            int side = S8(c->r[16] + 337) != 0;
            if (facing == side) {
                ARG(0) = *H(c->r[16] + 362);
                *H(c->r[16] + 362) = (uint16_t)(ARG(0) & 0xFFFFFFFCu);
                ARG(1) = (uint32_t)((int32_t)(ARG(0) & 2) >> 1);
                ARG(0) = (ARG(0) & 1) << 1;
                ARG(2) = *H(c->r[16] + 362);
                *H(c->r[16] + 362) = (uint16_t)(ARG(1) | ARG(0) | ARG(2));
            }
            ARG(1) = *H(c->r[16] + 362);
        }
        ARG(0) = c->r[16]; call(c, f_0884A2D0, 0x0884AABCu);
    } else if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S16(c->r[18] + 42) - 1;
        *H(c->r[18] + 42) = (uint16_t)ARG(0);
        if ((int16_t)ARG(0) < 0) {
            *H(c->r[18] + 42) = 0;
            *B(c->r[18] + 40) = 1;
        }
        *H(c->r[16] + 362) = 0;
    }
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17]; ARG(3) = 1;
    call(c, f_0884AB58, 0x0884AB00u);
    ARG(0) = c->r[18]; ARG(1) = c->r[17];
    call(c, f_08849E9C, 0x0884AB0Cu);
    ARG(0) = c->r[18]; ARG(1) = c->r[16];
    call(c, f_08849E9C, 0x0884AB18u);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17];
    call(c, f_08849F44, 0x0884AB28u);
    ARG(0) = c->r[18]; ARG(1) = c->r[16]; ARG(2) = c->r[17];
    call(c, f_088487E8, 0x0884AB38u);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 52);
    c->r[29] += 0x40;
}



void f_08876894(Cpu *c);

/* (fighter): +74 counts the frame down; at 0 the next record (+28) is +6 records on (ten bytes each),
   or with flag 0x40 +75 = 0xFF and it stays. */
SFA_FUNC(088768F0, fighter_next_frame) {
    gaddr f = ARG(0), s16 = get_s(c, 0);
    c->r[29] -= 0x20;
    set_s(c, 0, f);
    int32_t n = S8(f + 74) - 1;
    *B(f + 74) = (uint8_t)n;
    if ((int8_t)n == 0) {
        gaddr r = *W(f + 28);
        int32_t fl = S8(r + 1);
        if (fl & 0x40) {
            *B(f + 75) = 0xFF;
        } else {
            int32_t s = S16(r + 6);
            *W(f + 28) = r + (uint32_t)(s * 10);
            ARG(0) = f; ARG(1) = (uint32_t)(fl & 0x80); ARG(2) = (uint32_t)(s * 10); ARG(3) = (uint32_t)(s * 9);
            f_08876894(c);
            *W(f + 152) = 1;
        }
    }
    c->r[29] += 0x20;
    set_s(c, 0, s16);
}



/* (fighter): its frame's record (+28): +296 = +356 + 12 * the record's +8; +74 - +77 its first four
   bytes; +256 / +204 = +200 + 4 * the first byte at +296. */
SFA_FUNC(08876894, fighter_frame_record) {
    gaddr f = ARG(0);
    gaddr r = *W(f + 28);
    gaddr e = *W(f + 356) + (uint32_t)*H(r + 8) * 12;
    *W(f + 296) = e;
    *B(f + 74) = *B(r);
    *B(f + 75) = *B(r + 1);
    *B(f + 76) = *B(r + 2);
    *B(f + 77) = *B(r + 3);
    gaddr q = *W(f + 200) + (uint32_t)*B(e) * 4;
    *W(f + 256) = q;
    *W(f + 204) = q;
}


SFA_FUNC(08864BB0, set_14_2) { *B(ARG(0) + 14) = 2; }

SFA_FUNC(08864BBC, set_24_7) { *H(ARG(0) + 24) = 7; }

/* (a, b): the words at a and b swapped. */
SFA_FUNC(0886D860, swap_words) { gaddr a = ARG(0), b = ARG(1); uint32_t x = *W(a), y = *W(b); *W(b) = x; *W(a) = y; }

/* (fighter): +580 / +292 from its routine table (+416)'s +32 / +144. */
SFA_FUNC(08864B98, table_32_144) {
    gaddr f = ARG(0), t = *W(f + 416);
    *W(f + 580) = *W(t + 32);
    *W(f + 292) = *W(t + 144);
}



void f_089F3430(Cpu *c);

/* (f, buttons): the buttons a fighter is given this frame, with the eight shortcut buttons (bits
   4 to 9, 14 and 15) each replaced by what the player has set for it (the eight halfwords at
   0x09525D88): below 15 a fixed set of buttons (the table at 0x08A13870, copied into the frame),
   from 15 one of the character's 24 or fewer moves (8 bytes each in the list at 0x08A1B3F8 for
   the character, as many as 0x08A1B4A0 says), from 39 one of its second list (0x08A1B4F4,
   0x08A1B59C). What each shortcut is set to is kept in the fighter from +1150. The result, with
   the four directions as given, goes to the fighter's +752 and +764. A 0x40 frame keeping s0,
   s1. */
SFA_FUNC(0884A2D0, shortcut_buttons) {
    gaddr f = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x40);
    *W(sp + 48) = s0; *W(sp + 52) = s1;
    uint32_t buttons = ARG(1) & 0xFFFF;
    c->r[17] = buttons;
    c->r[16] = f;
    *W(sp + 56) = ra;
    ARG(0) = sp + 0x10; ARG(1) = 0x08A13870u; ARG(2) = 0x1E;
    call(c, f_089F3430, 0x0884A2FCu);
    uint32_t ch = (uint32_t)S8(f + 338);
    gaddr moves = *W(0x08A1B3F8u + ch * 4);
    int32_t n_moves = *H(0x08A1B4A0u + ch * 2);
    gaddr moves2 = *W(0x08A1B4F4u + ch * 4);
    int32_t n_moves2 = *H(0x08A1B59Cu + ch * 2);
    ARG(0) = moves; ARG(1) = (uint32_t)n_moves; ARG(2) = moves2; ARG(3) = (uint32_t)n_moves2;
    static const uint16_t from[8] = { 0x10, 0x20, 0x40, 0x80, 0x100, 0x200, 0x4000, 0x8000 };
    uint32_t pressed = 0;
    for (int i = 0; i < 8; i++) if (buttons & from[i]) pressed |= 1u << i;
    ARG(5) = pressed;
    uint32_t out = 0;
    for (uint32_t i = 0; i < 8; i++) {
        if ((pressed & (1u << i)) == 0) continue;
        uint32_t set = *H(0x09525D88u + 2 * i);
        if ((int32_t)set < 15) {
            out |= *H(sp + 16 + 2 * set);
        } else {
            uint32_t m = (set - 15) & 0xFFFF;
            if ((int32_t)m < 24) {
                if ((int32_t)m < n_moves) out |= *H(moves + m * 8);
            } else {
                m = (m - 24) & 0xFFFF;
                if ((int32_t)m < n_moves2) out |= *H(moves2 + m * 8);
            }
        }
        out &= 0xFFFF;
        *H(f + 2 * i + 1150) = (uint16_t)set;
    }
    ARG(4) = out;
    ARG(0) = (buttons & 0xF) | out;
    *H(f + 752) = (uint16_t)ARG(0);
    *H(f + 764) = *H(f + 752);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x40);
}


void f_08821368(Cpu *c);
void f_08849DF8(Cpu *c);
void f_088625C0(Cpu *c);

/* The mark (1, 2 or 7) goes into the fighter's four bits of a's +17. With `ask`, only when the
   routine at 0x088625C0 says so for the fighter, or the check of the other one does. */
static void mark(Cpu *c, uint32_t value, int ask, uint32_t back) {
    gaddr a = c->r[16], f = c->r[17];
    if (ask) {
        ARG(0) = f; c->r[31] = back; f_088625C0(c);
        ARG(0) = a;
        if (RESULT == 0) {
            ARG(1) = f; ARG(2) = c->r[18];
            c->r[31] = back + 0x14; f_08849DF8(c);
            if (RESULT == 0) return;
        }
    }
    ARG(0) = (uint32_t)S8(f + 337) << 2;
    ARG(1) = *B(a + 17);
    ARG(2) = value;
    ARG(0) = ARG(1) | (value << (ARG(0) & 31));
    *B(a + 17) = (uint8_t)ARG(0);
}

/* (a, f, g, side): by the side's setting in a (+4, and +6 when that is not 6):
     setting 6: a's +17 is cleared, and only with the fighter holding away (bit 0 of its
       buttons, turned when its +11 is set) mark 1 or, with its +696 set, mark 2, at once when
       its +127 is set.
     kind 0: after the fighter's +272 was set once, a count of 0x3C frames (a's +18 and +19) that
       starts again while +272 is set; while it runs mark 7; it ends when it runs out with the
       fighter not in step 1 with +6 other than 2.
     kind 2: mark 1; kind 3: mark 2 (each at once when the fighter's +127 is set).
     kind 4: a fighter in step 1 with +6 other than 2 and +117 at 0xFF, with +272 clear, picks
       mark 1 or 2 by a random bit (kept in its +696); any other fighter gets mark 7 on a
       random bit.
     kind 5: mark 7.
   A 0x30 frame keeping s0..s3. */
SFA_FUNC(0884AB58, self_acting_marks) {
    gaddr a = ARG(0), f = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], s3 = c->r[19], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 16) = s0;
    c->r[16] = a;
    gaddr side = a + (ARG(3) & 0xFF);
    ARG(3) = *B(side + 4);
    *W(sp + 20) = s1;
    ARG(4) = 6;
    c->r[17] = f;
    *W(sp + 24) = s2; *W(sp + 28) = s3; *W(sp + 32) = ra;
    c->r[18] = ARG(2);
    int which = 0; /* 1 or 2: the mark to give, at once when the fighter's +127 is set */
    if (ARG(3) == 6) {
        *B(a + 17) = 0;
        uint32_t held = *H(f + 752);
        if (*B(f + 11) != 0) held = ~held;
        if ((held & 3 & 1) != 0) which = S8(f + 696) != 0 ? 2 : 1;
    } else {
        uint32_t kind = *B(side + 6);
        if (kind == 0) {
            uint32_t on = *B(a + 18);
            if (on == 0) {
                if (*W(f + 272) != 0) {
                    *B(a + 18) = 1;
                    *B(a + 19) = 0x3C;
                }
            } else {
                uint32_t left = *B(a + 19);
                if (left != 0) {
                    *B(a + 19) = (uint8_t)(left - 1);
                    left = *B(a + 19);
                }
                if (left == 0 && (*B(f + 5) != 1 || *B(f + 6) == 2)) {
                    *B(a + 18) = 0;
                } else {
                    if (*W(f + 272) != 0) *B(a + 19) = 0x3C;
                    mark(c, 7, 1, 0x0884ACD4u);
                }
            }
        } else if (kind == 2) {
            which = 1;
        } else if (kind == 3) {
            which = 2;
        } else if (kind == 4) {
            c->r[19] = 1;
            if (*B(f + 5) == 1 && *B(f + 6) != 2 && *B(f + 117) == 0xFF) {
                if (*W(f + 272) == 0) {
                    call(c, f_08821368, 0x0884ADF4u);
                    if ((RESULT & 1) == 0) { *B(f + 696) = 1; which = 2; }
                    else { *B(f + 696) = 0; which = 1; }
                }
            } else {
                call(c, f_08821368, 0x0884AE18u);
                if ((RESULT & 1) != 0) mark(c, 7, 1, 0x0884AC18u);
            }
        } else if (kind == 5) {
            mark(c, 7, 1, 0x0884AC18u);
        }
    }
    if (which == 1) mark(c, 1, S8(f + 127) == 0, 0x0884AD24u);
    else if (which == 2) mark(c, 2, S8(f + 127) == 0, 0x0884AD74u);
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[19] = s3; c->r[31] = ra; frame_free(c, 0x30);
}


#define PRACTICE 0x0950FF60u /* the practice mode's state: +5 what the fighter does, +7 a second
                                choice, +40 the recording's step, +42 its frames left, +44 its
                                place, +46 whether one is kept, +48 a choice kept in the
                                fighter's +810, +52 a wait */
#define TAPE     0x09525888u /* the recorded buttons, a halfword a frame; 0x2000 ends them */
#define SHOWN    0x08E75C58u /* bit 3: the blinking text is on this frame */

void f_0880A6CC(Cpu *c);
void f_08828C04(Cpu *c);
void f_08848728(Cpu *c);
void f_088487E8(Cpu *c);
void f_08849DB4(Cpu *c);
void f_08849E54(Cpu *c);
void f_08849E9C(Cpu *c);
void f_08849F44(Cpu *c);
void f_0884A2D0(Cpu *c);
void f_0884AB58(Cpu *c);
void f_08864DFC(Cpu *c);

static void call4(Cpu *c, uint32_t a, uint32_t b, uint32_t d, uint32_t e, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; ARG(1) = b; ARG(2) = d; ARG(3) = e; run_at(c, fn, back);
}

static void buttons_clear(gaddr f) { *H(f + 362) = 0; *H(f + 752) = 0; *H(f + 764) = 0; }

static void text(Cpu *c, gaddr s, uint32_t x, uint32_t back) {
    ARG(4) = 9;
    call4(c, s, 0, x, 0x5A, f_0880A6CC, back);
}

/* (f, g): the practice mode's frame for the fighter f, with the other fighter g.
     0: nothing.  4: f's +373 is set and both gauges are held at their level.
     1 to 3: f's buttons come from the menu's choice alone, with its marks and gauges kept up
       (not at all while the second choice is 5 and f's +127 is set).
     5, recording: once the fight is under way (the battle's +44 at 6) 0x258 frames are taken:
       g stands still while f is driven by g's buttons, which go on the tape with the shortcut
       buttons' settings; the seconds left are shown; then a wait of 0x3C frames, and the end.
     6, playing back: the tape drives f (left and right turned when f faces the other way from
       when it was recorded), with ten frames between one run and the next.
   Last, the record of f's numbers is kept up and shown. A 0x40 frame keeping s0..s4. */
SFA_FUNC(0884A4B4, practice_fighter_frame) {
    gaddr f = ARG(0), g = ARG(1);
    uint32_t sv[5], ra = return_address(c);
    for (int i = 0; i < 5; i++) sv[i] = get_s(c, i);
    gaddr sp = frame_alloc(c, 0x40);
    *W(sp + 32) = sv[0]; *W(sp + 40) = sv[2];
    set_s(c, 0, f);
    set_s(c, 2, PRACTICE);
    *B(f + 373) = 0;
    int32_t choice = S8(PRACTICE + 48);
    *W(sp + 36) = sv[1]; *W(sp + 44) = sv[3]; *W(sp + 48) = sv[4]; *W(sp + 52) = ra;
    set_s(c, 1, g);
    if (choice == 0) *B(f + 810) = 7;
    else if (choice == 1) *B(f + 810) = 0;
    else if (choice == 2) *B(f + 810) = 8;
    uint32_t mode = *B(PRACTICE + 5);
    if (mode == 4) {
        *B(f + 373) = 1;
        call2(c, PRACTICE, g, f_08849E9C, 0x0884A568u);
        call2(c, PRACTICE, f, f_08849E9C, 0x0884A574u);
    } else if (mode >= 1 && mode <= 3) {
        *H(f + 362) = 0;
        call4(c, PRACTICE, f, g, 1, f_08849DB4, 0x0884A594u);
        int held = *B(PRACTICE + 7) == 5;
        if (!(held && S8(f + 127) != 0)) {
            uint32_t back = held ? 0x0884A5CCu : 0x0884A614u;
            *B(PRACTICE + 17) = 0;
            *B(PRACTICE + 11) = 0;
            call4(c, PRACTICE, f, g, 1, f_0884AB58, back);
            call2(c, PRACTICE, f, f_08849E54, back + 0xC);
            call2(c, PRACTICE, g, f_08849E9C, back + 0x18);
            call2(c, PRACTICE, f, f_08849E9C, back + 0x24);
        }
        ARG(0) = *H(f + 362) & 0x83FFu;
        *H(f + 764) = (uint16_t)ARG(0);
        *H(f + 752) = (uint16_t)ARG(0);
    } else if (mode == 5) {
        int32_t step = S8(PRACTICE + 40);
        if (step == 0) {
            if (S8(BATTLE + 44) == 6) {
                buttons_clear(g);
                *B(PRACTICE + 40) = (uint8_t)(S8(PRACTICE + 40) + 1);
                *H(PRACTICE + 42) = 0x258;
                *H(PRACTICE + 44) = 0;
                *H(PRACTICE + 46) = 1;
                gaddr from = 0x08A058A0u + ((S8(GAME + 53) & 1) != 0 ? 16 : 36);
                *B(0x09525D98u) = *B(from);
                *B(0x09525D99u) = *B(from + 1);
                *B(0x09525D9Au) = *B(from + 2);
            }
        } else if (step == 1) {
            *H(f + 362) = *H(g + 362);
            buttons_clear(g);
            set_s(c, 3, *B(f + 2));
            *B(f + 2) = *B(g + 2);
            ARG(0) = f; call(c, f_08864DFC, 0x0884A758u);
            *B(f + 2) = (uint8_t)get_s(c, 3);
            uint32_t at = (uint32_t)S16(PRACTICE + 44);
            *H(PRACTICE + 44) = (uint16_t)(at + 1);
            *H(TAPE + at * 2) = *H(f + 362);
            set_s(c, 4, 0x08A1388Eu);
            set_s(c, 3, 0x3C);
            for (uint32_t i = 0; i < 8; i++) *H(0x09525D88u + 2 * i) = *H(f + 2 * i + 1150);
            *H(PRACTICE + 42) = (uint16_t)(S16(PRACTICE + 42) - 1);
            if (S16(PRACTICE + 42) <= 0) {
                *H(TAPE + (uint32_t)S16(PRACTICE + 44) * 2) = 0x2000;
                *H(PRACTICE + 46) = 0;
                *B(PRACTICE + 40) = (uint8_t)(S8(PRACTICE + 40) + 1);
                *W(PRACTICE + 52) = 0x3C;
            }
            call4(c, PRACTICE, g, f, 0, f_08849DB4, 0x0884A818u);
            ARG(0) = *H(g + 362) & 0x83FFu;
            *H(g + 764) = (uint16_t)ARG(0);
            *H(g + 752) = (uint16_t)ARG(0);
            *B(PRACTICE + 17) = 0;
            call4(c, PRACTICE, g, f, 0, f_0884AB58, 0x0884A840u);
            call2(c, PRACTICE, g, f_08849E9C, 0x0884A84Cu);
            call2(c, PRACTICE, f, f_08849E9C, 0x0884A858u);
            DIV(c, (uint32_t)S16(PRACTICE + 42), get_s(c, 3));
            call2(c, get_s(c, 4) + 0xF, c->lo, f_08848728, 0x0884A86Cu);
            if ((*W(SHOWN) & 8) != 0) text(c, get_s(c, 4), 0x74, 0x0884A894u);
        } else if (step == 2) {
            buttons_clear(g);
            buttons_clear(f);
            int32_t wait = (int32_t)*W(PRACTICE + 52) - 1;
            *W(PRACTICE + 52) = (uint32_t)wait;
            if (wait < 0) {
                *W(PRACTICE + 52) = 0;
                *B(PRACTICE + 40) = (uint8_t)(S8(PRACTICE + 40) + 1);
            }
            if ((*W(SHOWN) & 8) != 0) text(c, 0x089FEDF8u, 0x78, 0x0884A900u);
        } else if (step == 3) {
            buttons_clear(g);
            buttons_clear(f);
            if ((*W(SHOWN) & 8) != 0) text(c, 0x089FEDF8u, 0x78, 0x0884A94Cu);
        }
        if (S8(PRACTICE + 40) < 2) {
            ARG(0) = g; call(c, f_08828C04, 0x0884A964u);
        }
    } else if (mode == 6) {
        int32_t step = S8(PRACTICE + 40);
        if (step == 0) {
            if (S8(BATTLE + 44) == 6) {
                *B(PRACTICE + 40) = (uint8_t)(step + 1);
                if (S16(PRACTICE + 46) != 0) {
                    *H(TAPE + (uint32_t)S16(PRACTICE + 44) * 2) = 0x2000;
                    *H(PRACTICE + 46) = 0;
                }
                *H(PRACTICE + 42) = 0;
                *H(PRACTICE + 44) = 0;
            }
        } else if (step == 1) {
            *H(f + 362) = 0;
            uint32_t at = (uint32_t)S16(PRACTICE + 44);
            *H(PRACTICE + 44) = (uint16_t)(at + 1);
            *H(f + 362) = *H(TAPE + at * 2);
            if ((*H(f + 362) & 0x2000) != 0) {
                *H(f + 362) = 0;
                *H(PRACTICE + 44) = 0;
                *H(PRACTICE + 42) = 0xA;
                *B(PRACTICE + 40) = 2;
            } else if ((*B(f + 11) != 0) == (S8(f + 337) != 0)) {
                uint32_t v = *H(f + 362);
                *H(f + 362) = (uint16_t)(v & 0xFFFFFFFCu);
                uint32_t turned = ((v & 2) >> 1) | ((v & 1) << 1);
                *H(f + 362) = (uint16_t)(turned | *H(f + 362));
            }
            call2(c, f, *H(f + 362), f_0884A2D0, 0x0884AABCu);
        } else if (step == 2) {
            int32_t left = S16(PRACTICE + 42) - 1;
            *H(PRACTICE + 42) = (uint16_t)left;
            if ((int16_t)left < 0) {
                *H(PRACTICE + 42) = 0;
                *B(PRACTICE + 40) = 1;
            }
            *H(f + 362) = 0;
        }
        call4(c, PRACTICE, f, g, 1, f_0884AB58, 0x0884AB00u);
        call2(c, PRACTICE, g, f_08849E9C, 0x0884AB0Cu);
        call2(c, PRACTICE, f, f_08849E9C, 0x0884AB18u);
    }
    ARG(2) = g;
    call2(c, PRACTICE, f, f_08849F44, 0x0884AB28u);
    ARG(2) = g;
    call2(c, PRACTICE, f, f_088487E8, 0x0884AB38u);
    for (int i = 0; i < 5; i++) set_s(c, i, sv[i]);
    set_return_address(c, ra); frame_free(c, 0x40);
}
