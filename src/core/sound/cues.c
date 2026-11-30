/* The routines that play the game's cues: fighters' voices (a taunt, a hit, being hit, a state's voice
 * list, a keyed voice, an animation frame's sound), the menus' cursor cues and steps, effects spawned
 * with their sound, and the announcer.
 *
 * Three ways a cue is played: plain (0x0887C4CC: bank 0, the cue, volume 0xC0), from a fighter's side
 * (0x0887C408: object, side, cue) and from a fighter's own bank (0x088D2E04: fighter, cue).
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
#include "../guest_mem.h"

#define GAME           0x08E75910u
#define BATTLE         0x092E1228u
#define HIT_VOICES     0x08A2436Cu   /* s16 cues, four by attack kind (+119), by strength (+139) */
#define KEYED_VOICES   0x08A3E798u   /* 15 (key, cue) pairs */
#define STATE_VOICES   0x08A3E6D8u   /* u32 by state (+338): the state's voice list */
#define EFFECT_OFFSETS 0x08A70B48u   /* 16 (x, y) s16 offsets */
#define LAUNCH_ANIMS   0x08A92E1Cu
#define STAGE_STEP_ANIMS (0x08A299FCu + 36)

void f_0887C4CC(Cpu *c); void f_0887C408(Cpu *c); void f_088D2E04(Cpu *c); void f_08821368(Cpu *c);
void f_0887C5B4(Cpu *c); void f_0889995C(Cpu *c); void f_0889D048(Cpu *c); void f_0889C6A0(Cpu *c);
void f_089F3430(Cpu *c); void f_08822EAC(Cpu *c); void f_088230F4(Cpu *c); void f_0882196C(Cpu *c);
void f_0898820C(Cpu *c); void f_0898825C(Cpu *c); void f_08881D9C(Cpu *c); void f_088215C4(Cpu *c);
void f_088969BC(Cpu *c); void f_0889C9FC(Cpu *c); void f_0889CD8C(Cpu *c); void f_0886ABB4(Cpu *c);
void f_0886E3CC(Cpu *c);

static void cue(Cpu *c, uint32_t n) { ARG(0) = 0; ARG(1) = n; ARG(2) = 0xC0; f_0887C4CC(c); }
static void cue_from(Cpu *c, gaddr o, uint32_t side, uint32_t n) { ARG(0) = o; ARG(1) = side; ARG(2) = n; f_0887C408(c); }
static void cue_from_side(Cpu *c, gaddr o, uint32_t n) { cue_from(c, o, (uint32_t)(int32_t)S8(o + 337), n); }
static void bank_cue(Cpu *c, gaddr o, uint32_t n) { ARG(0) = o; ARG(1) = n; f_088D2E04(c); }

/* ---- fighters' voices ---- */

/* (fighter): its wait (+82) counts down; at 0 (+7 counted on) a voice is picked from its held buttons
   (+362 bits 4 - 9, the first one set; at random 0 - 5 with none or for the CPU, +373): 1, 3 and 5
   play bank voice 0x23 (+828 = 0x4E), the rest 0x22 (+828 = 0x3C). */
SFA_FUNC(089C613C, fighter_taunt_voice) {
    gaddr o = ARG(0);
    int32_t t = S16(o + 82);
    if (t != 0) { *H(o + 82) = (uint16_t)(t - 1); return; }
    *B(o + 7) = (uint8_t)(*B(o + 7) + 1);
    f_08821368(c);
    int32_t k = (int16_t)((int32_t)c->r[2] % 6);
    if (S8(o + 373) == 0) {
        uint32_t held = *H(o + 362) & 0x3F0;
        for (int i = 0; i < 6; i++) if (held & (0x10u << i)) { k = i; break; }
    }
    if (k == 5 || k == 3 || k == 1) { bank_cue(c, o, 0x23); *W(o + 828) = 0x4E; }
    else { bank_cue(c, o, 0x22); *W(o + 828) = 0x3C; }
}

/* (fighter): in state 0 / 7 / 1 (+5 - +7) with +236 = 4 and +820 = 1, bank voice 0x17. */
SFA_FUNC(089B5104, fighter_voice_17) {
    gaddr o = ARG(0);
    if (*B(o + 5) == 0 && *B(o + 6) == 7 && *B(o + 7) == 1 && S8(o + 236) == 4 && *W(o + 820) == 1) bank_cue(c, o, 0x17);
}

/* (attack, fighter): unless the attack's kind (+119) has bit 7, the hit voice from the fighter's side:
   by kind and strength (+139), or for kind 0 cue 0x20 (0x21 for characters 6, 0x14, 0xE, and 0x1C
   with +828 bits 8 - 15). */
SFA_FUNC(0887DFB8, hit_voice) {
    gaddr a = ARG(0), f = ARG(1);
    uint32_t kind = *B(a + 119);
    if (kind & 0x80) return;
    uint32_t n;
    if (kind != 0) n = (uint32_t)(int32_t)S16(HIT_VOICES + 2 * ((kind << 2) + (uint32_t)S8(a + 139)));
    else {
        int32_t ch = S8(f + 338);
        n = (ch == 6 || ch == 0x14 || ch == 0xE || (ch == 0x1C && (*W(f + 828) & 0xFF00) != 0)) ? 0x21 : 0x20;
    }
    cue_from_side(c, f, n);
}

/* (fighter, side): bank cue 0x200 from `side`, cue 0x2E, and for character 0x26 with +820 and +236 = 4,
   cue 0x217. */
SFA_FUNC(0887C4F8, fighter_cues_200) {
    gaddr o = ARG(0);
    cue_from(c, o, ARG(1), 0x200);
    cue_from_side(c, o, 0x2E);
    if (S8(o + 338) == 0x26 && *W(o + 820) != 0 && S8(o + 236) == 4) cue_from_side(c, o, 0x217);
}

/* (object): cue `n`, or the next one when 0x0887C5B4 says so, from the object's side. */
static void cue_or_next(Cpu *c, uint32_t n) {
    gaddr o = ARG(0);
    f_0887C5B4(c);
    cue_from_side(c, o, c->r[2] != 0 ? n + 1 : n);
}

/* (object): cue 0x24 or 0x25. */
SFA_FUNC(0887C56C, obj_cue_24) { cue_or_next(c, 0x24); }

/* (object): cue 0x25 or 0x26. */
SFA_FUNC(0887C5CC, obj_cue_25) { cue_or_next(c, 0x25); }

/* (object): cue 0x22 or 0x23. */
SFA_FUNC(0887C614, obj_cue_22) { cue_or_next(c, 0x22); }

/* (object, key): the 15 (key, cue) pairs copied into the frame and searched from the last: the first
   with the key's low byte and a cue other than -1 plays from the object's side. The pairs are copied
   into the frame, so it stays. */
SFA_FUNC(088D2E54, keyed_voice) {
    gaddr o = ARG(0);
    uint32_t key = ARG(1) & 0xFF;
    c->r[29] -= 0xA0;
    gaddr pairs = c->r[29] + 0x10;
    ARG(0) = pairs; ARG(1) = KEYED_VOICES; ARG(2) = 0x78; f_089F3430(c);
    for (int i = 14; i >= 0; i--) {
        gaddr e = pairs + 8 * (uint32_t)i;
        if (*W(e) == key && *W(e + 4) != 0xFFFFFFFFu) { cue_from_side(c, o, *W(e + 4)); break; }
    }
    c->r[29] += 0xA0;
}

/* (fighter, n): entry n of the fighter's state voice list: its bank cue (the low byte; none for -1) and
   its +2 given, else 0. */
SFA_FUNC(088D2C8C, state_voice) {
    gaddr f = ARG(0);
    gaddr e = *W(STATE_VOICES + ((uint32_t)S8(f + 338) << 2)) + (ARG(1) << 2);
    uint32_t h = *H(e);
    if ((int16_t)h == -1 || (int8_t)(h & 0xFF) == -1) { RETURN(0); return; }
    bank_cue(c, f, h & 0xFF);
    RETURN(*H(e + 2));
}

/* (part): the animation step (+28) read: its frame (+356 + 12 x the step's +8) kept at +296, its four
   bytes at +74 - +77, the frame's picture at +256 / +204; a frame sound (+2) that the owner fighter
   (+88) maps (its +300 entry's +2, then its cue list +292) plays from the fighter's side. */
SFA_FUNC(088D3CD8, anim_frame_sound) {
    gaddr o = ARG(0), a = *W(o + 28);
    gaddr fr = *W(o + 356) + (uint32_t)*H(a + 8) * 12;
    *W(o + 296) = fr;
    for (int i = 0; i < 4; i++) *B(o + 74 + i) = *B(a + i);
    gaddr pic = *W(o + 200) + ((uint32_t)*B(fr) << 2);
    *W(o + 256) = pic; *W(o + 204) = pic;
    uint32_t k = *B(fr + 2);
    if (k == 0) return;
    gaddr f = *W(o + 88);
    uint32_t v = *B(*W(f + 300) + (k << 2) + 2);
    if (v == 0 || *W(f + 292) == 0) return;
    int32_t n = S16(*W(f + 292) + v + v);
    if (n != 0) cue_from_side(c, f, (uint32_t)n);
}

/* (attacker, fighter, hit): the cues of being hit: 0x2B unless the hit's +15 has bit 7; 0x2E (and
   0x0886E3CC (fighter, 0, 1)) with the fighter's +703; 0x217 for character 0x26 with +820 and +236 = 4;
   then 0x0886ABB4 and 0x0886E3CC (attacker, 9, 8). */
SFA_FUNC(0886AAE8, hit_cues) {
    gaddr a = ARG(0), f = ARG(1), hit = ARG(2);
    uint32_t h15 = *B(hit + 15);
    if ((h15 & 0x80) == 0) cue_from_side(c, f, 0x2B);
    if (S8(f + 703) != 0) { cue_from_side(c, f, 0x2E); ARG(0) = f; ARG(1) = 0; ARG(2) = 1; f_0886E3CC(c); }
    if (S8(f + 338) == 0x26 && *W(f + 820) != 0 && S8(f + 236) == 4) cue_from_side(c, f, 0x217);
    ARG(0) = a; ARG(1) = f; f_0886ABB4(c);
    ARG(0) = a; ARG(1) = 9; ARG(2) = 8; f_0886E3CC(c);
}

/* ---- the menus ---- */

/* (menu, item): the item drawn (0x0889995C), first playing the cursor cue (when the item's +78 bit 0
   is clear): for a live (+81) plain (+429 clear) item on the frames where GAME +32's bits 0 - 1 are
   clear, for any other item when the cursor (+139 / +140) is not on it (+22 / +18). */
SFA_FUNC(08899880, menu_item_cue) {
    gaddr m = ARG(0), it = ARG(1);
    int check;
    if (S8(it + 81) != 0 && S8(it + 429) == 0) check = (*B(GAME + 32) & 3) == 0;
    else check = !(S8(m + 139) == S16(it + 22) && S8(m + 140) == S16(it + 18));
    if (check && (S8(it + 78) & 1) == 0) { ARG(0) = m; f_0889D048(c); }
    ARG(0) = m; ARG(1) = it; f_0889995C(c);
}

/* (menu, item): when the item's choice (+386) is not the menu's (+80), the cursor cue and 0x0889C6A0
   (menu, item, choice). */
SFA_FUNC(0889C640, menu_choice_change) {
    gaddr m = ARG(0), it = ARG(1);
    int32_t n = S8(it + 386);
    if (n == S8(m + 80)) return;
    ARG(0) = m; f_0889D048(c);
    ARG(0) = m; ARG(1) = it; ARG(2) = (uint32_t)n & 0xFFFF; f_0889C6A0(c);
}

/* (item, keys): cue 0x38, and the item's three-way choice (+386: -1, 0, 1) stepped left (bit 3) or
   right, wrapping. */
SFA_FUNC(088A3AE0, menu_toggle3) {
    gaddr o = ARG(0);
    uint32_t keys = ARG(1) & 0xFFFF;
    cue(c, 0x38);
    int32_t v = S8(o + 386);
    if (keys & 8) { v = (int16_t)(v - 1); if (v < -1) v = 1; }
    else { v = (int16_t)(v + 1); if (v >= 2) v = -1; }
    *B(o + 386) = (uint8_t)v;
}

/* The menu's cursor blink (+82: the low byte the frame 0 - 3, the high byte the wait): every 6 ticks
   the next frame (sprite palette 0x138 + frame into slot 0x14 + the side of `side_of`). */
static void cursor_blink(Cpu *c, gaddr m, gaddr side_of) {
    uint8_t frame = *B(m + 82), wait = (uint8_t)(*B(m + 83) - 1);
    if (wait == 0) {
        frame = (uint8_t)((frame + 1) & 3);
        wait = 6;
        ARG(0) = frame + 0x138u; ARG(1) = (uint32_t)(S8(side_of + 337) + 0x14); ARG(2) = 1; f_088969BC(c);
    }
    *B(m + 82) = frame;
    *B(m + 83) = wait;
}

/* (menu, item): the cursor blinks; when the item's choice (+438) is not the menu's (+79) the cursor cue
   plays and 0x0889C9FC takes it; then drawn. */
SFA_FUNC(0889C954, menu_cursor_item) {
    gaddr m = ARG(0), it = ARG(1);
    cursor_blink(c, m, it);
    int32_t n = S8(it + 438);
    if ((uint32_t)n != *B(m + 79)) {
        ARG(0) = m; f_0889D048(c);
        ARG(0) = m; ARG(1) = (uint32_t)n; f_0889C9FC(c);
    }
    ARG(0) = m; f_088215C4(c);
}

/* (menu, owner): as above, the choice being GAME +20's low byte, taken by 0x0889CD8C. */
SFA_FUNC(0889CCD4, menu_cursor_game) {
    gaddr m = ARG(0), owner = ARG(1);
    cursor_blink(c, m, owner);
    uint32_t n = (uint32_t)S16(GAME + 20) & 0xFF;
    if (n != *B(m + 79)) {
        ARG(0) = m; f_0889D048(c);
        ARG(0) = m; ARG(1) = n; f_0889CD8C(c);
    }
    ARG(0) = m; f_088215C4(c);
}

/* (task): on a substep, +15 / +18 set, cue 0x3D. */
SFA_FUNC(088860D4, task_step_cue_3d) {
    gaddr o = ARG(0);
    *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    *B(o + 15) = 1; *B(o + 18) = 1;
    cue(c, 0x3D);
}

/* (task): the timer (+16) counts down; when it runs out the step (+4) moves on, the timer restarts at
   0x1F and cue 0x3D plays. */
static void timer_cue(Cpu *c) {
    gaddr o = ARG(0);
    int16_t t = (int16_t)(S16(o + 16) - 1);
    *H(o + 16) = (uint16_t)t;
    if (t >= 0) return;
    *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
    *H(o + 16) = 0x1F;
    cue(c, 0x3D);
}

/* (task): a timer and its cue. */
SFA_FUNC(0882B6C8, timer_cue_3d) { timer_cue(c); }

/* (task): the same, elsewhere. */
SFA_FUNC(089DF008, timer_cue_3d_b) { timer_cue(c); }

/* (task, item): as above, with the item's +81 set to -1 and cue 0x131. */
static void timer_cue_item(Cpu *c) {
    gaddr o = ARG(0), it = ARG(1);
    int16_t t = (int16_t)(S16(o + 16) - 1);
    *H(o + 16) = (uint16_t)t;
    if (t >= 0) return;
    *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
    *B(it + 81) = 0xFF;
    *H(o + 16) = 0x1F;
    cue(c, 0x131);
}

/* (task, item): a timer and its cue, the item marked. */
SFA_FUNC(0882B718, timer_cue_131) { timer_cue_item(c); }

/* (task, item): the same, elsewhere. */
SFA_FUNC(089DF058, timer_cue_131_b) { timer_cue_item(c); }

/* (task): unless GAME +93 is set, cue 0x121, +12 = 0x1B0 and on a step (+3). */
static void step_cue_121(Cpu *c) {
    gaddr o = ARG(0);
    if (S8(GAME + 93) != 0) return;
    cue(c, 0x121);
    *W(o + 12) = 0x1B0;
    *B(o + 3) = (uint8_t)(*B(o + 3) + 1);
}

/* (task): cue 0x121 and on. */
SFA_FUNC(088B35D4, cue_121_step) { step_cue_121(c); }

/* (task): the same, elsewhere. */
SFA_FUNC(088B3B70, cue_121_step_b) { step_cue_121(c); }

/* (task): its count (+12) runs down; at 0, cue 0x121, +84 = 0x100 and on a step (+9). */
SFA_FUNC(088AC298, count_cue_121) {
    gaddr o = ARG(0);
    *B(o + 12) = (uint8_t)(*B(o + 12) - 1);
    if (*B(o + 12) != 0) return;
    cue(c, 0x121);
    *W(o + 84) = 0x100;
    *B(o + 9) = (uint8_t)(*B(o + 9) + 1);
}

/* (task, item): on a step with +18 cleared and +8 = 3 (cue 0x10F in mode 0x12, +114), the timer +20 =
   180, +10 / +22 cleared and the item's +44 = 7. */
SFA_FUNC(08826A64, task_step_cue_10f) {
    gaddr o = ARG(0), it = ARG(1);
    *H(o + 6) = (uint16_t)(*H(o + 6) + 1);
    *H(o + 18) = 0;
    int32_t mode = S8(o + 114);
    *H(o + 8) = 3;
    if (mode == 0x12) cue(c, 0x10F);
    *H(o + 20) = 0xB4; *H(o + 10) = 0; *H(o + 22) = 0;
    *B(it + 44) = 7;
}

/* (task): 0x08881D9C (-, 0, 0xE0, 0x80), on a step, +82 = 16, the stage step (BATTLE +92's +348) kept
   at +78 picks the animation, and step 9 plays cue 0x12F. */
SFA_FUNC(08880ED4, stage_step_voice) {
    gaddr o = ARG(0), sd = *W(BATTLE + 92);
    ARG(1) = 0; ARG(2) = 0xE0; ARG(3) = 0x80; f_08881D9C(c);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *H(o + 82) = 0x10;
    *B(o + 78) = (uint8_t)*H(sd + 348);
    ARG(0) = o; ARG(1) = *W(STAGE_STEP_ANIMS) + ((uint32_t)(int32_t)S8(o + 78) << 3); f_0882196C(c);
    if (*H(sd + 348) == 9) cue(c, 0x12F);
}

/* ---- effects with their sound ---- */

/* An effect 0x3B (type 1) set up from its owner: tied to it, drawn as the owner is, +9 = 3, +72 = 1,
   +78 its look; the sound 0x220 from the owner's fighter's side. */
static void effect_3b(Cpu *c, gaddr e, gaddr o, uint8_t look, int16_t dx, int16_t dy) {
    *H(e + 18) = (uint16_t)(S16(o + 18) + dx);
    *H(e + 22) = (uint16_t)(S16(o + 22) + dy);
    *B(e + 78) = look;
    *W(e + 88) = o;
    *H(e + 86) = *H(o + 86);
    *W(e + 164) = *W(o + 164);
    cue_from(c, e, (uint32_t)(int32_t)S8(*W(o + 88) + 337), 0x220);
}

/* (owner): effect 0x3B at the owner (16 lower), look 0x51, with its sound. */
SFA_FUNC(0893A760, effect_3b_cue) {
    gaddr o = ARG(0);
    ARG(0) = 0x3B; ARG(1) = 1; f_08822EAC(c);
    gaddr e = c->r[2];
    if (e == 0) return;
    *B(e + 9) = 3;
    *B(e + 72) = 1;
    effect_3b(c, e, o, 0x51, 0, 0x10);
}

/* (owner): effect 0x3B at one of 16 offsets at random from the owner, look 0x52, with its sound. */
SFA_FUNC(0893A7E4, effect_3b_random_cue) {
    gaddr o = ARG(0);
    ARG(0) = 0x3B; ARG(1) = 1; f_08822EAC(c);
    gaddr e = c->r[2];
    if (e == 0) return;
    *B(e + 9) = 3; *B(e + 72) = 1;
    f_08821368(c);
    gaddr off = EFFECT_OFFSETS + ((c->r[2] & 0xF) << 2);
    effect_3b(c, e, o, 0x52, S16(off), S16(off + 2));
}

/* (effect): with +3 set, its fighter's (+88) mark (+0x334) placed at the effect and cue 0x225; the
   fighter's +536 count runs down (at 0: its +228 and the effect's +260 cleared); then 0x088230F4. */
SFA_FUNC(08980C24, effect_mark_cue) {
    gaddr o = ARG(0), f = *W(o + 88);
    if (*B(o + 3) != 0) {
        gaddr m = f + 0x334;
        *B(m + 4) = 0;
        *H(m) = (uint16_t)S16(o + 18);
        *H(m + 2) = (uint16_t)S16(o + 22);
        cue_from_side(c, f, 0x225);
    }
    *B(f + 536) = (uint8_t)(*B(f + 536) - 1);
    if (*B(f + 536) == 0) { *W(f + 228) = 0; *B(o + 260) = 0; }
    ARG(0) = o; f_088230F4(c);
}

/* (effect): launched: on a step, speeds +100 = 4.0 up, +108 = -1/8, +96 = -1.0 or +1.0 by 0x0898820C;
   cue 0x225 from its fighter's (+88) side, its animation and 0x0898825C. */
SFA_FUNC(08988178, effect_launch_cue) {
    gaddr o = ARG(0), f = *W(o + 88);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *W(o + 100) = 0x40000; *W(o + 108) = 0xFFFFE000u;
    ARG(0) = o; f_0898820C(c);
    *W(o + 96) = c->r[2] != 0 ? 0xFFFF0000u : 0x10000u;
    cue_from_side(c, f, 0x225);
    ARG(0) = o; ARG(1) = *W(LAUNCH_ANIMS + 8); f_0882196C(c);
    ARG(0) = o; f_0898825C(c);
}

/* ---- the announcer ---- */

/* With nothing pending (GAME +130), a random announcer cue 0x140 - 0x14F that is not the last one
   (+132). */
SFA_FUNC(0887C680, announcer_cue_random) {
    if (S16(GAME + 130) != 0) return;
    uint32_t n;
    do {
        f_08821368(c);
        n = (c->r[2] & 0xF) + 0x140;
        *H(GAME + 130) = 0;
    } while (*H(GAME + 132) == (n & 0xFFFF));
    *H(GAME + 132) = (uint16_t)n;
    cue(c, n & 0xFFFF);
}
