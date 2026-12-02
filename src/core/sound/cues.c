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


void f_08821368(Cpu *c);
void f_0886B6A8(Cpu *c);
void f_0887335C(Cpu *c);
void f_0887C408(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);

/* Ends of routines with the object in s0 (0x20 frame): 0x088D3A64 (it, a), then, when the low bits
   (mask) of 0x08821368's answer are all clear, 0x088D2E04 (it, b). */
static void tail_3a64_maybe_2e04(Cpu *c, uint32_t a, uint32_t mask, uint32_t b, uint32_t back) {
    ARG(0) = c->r[16]; ARG(1) = a;
    c->r[31] = back; f_088D3A64(c);
    c->r[31] = back + 8; f_08821368(c);
    ARG(0) = c->r[2] & mask;
    int skip = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!skip) { ARG(1) = b; c->r[31] = back + 28; f_088D2E04(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, n): 0x0887C408 on (fighter, its side byte +337, n | 0x200), in a 0x20 frame. */
SFA_FUNC(088D2E28, c408_with_side) {
    c->r[29] -= 0x20;
    ARG(2) = (ARG(1) & 0xFF) | 0x200u;
    ARG(1) = (uint32_t)S8(ARG(0) + 337);
    *W(c->r[29] + 16) = c->r[31];
    f_0887C408(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089C6A04, tail_3a64_c_maybe_2e04) { tail_3a64_maybe_2e04(c, 0xC, 3, 0xA, 0x089C6A10u); }

SFA_FUNC(089C6B10, tail_3a64_f_maybe_2e04) { tail_3a64_maybe_2e04(c, 0xF, 1, 0x18, 0x089C6B1Cu); }

/* (fighter, n): 0x0887335C on its owner (+92), then 0x0886B6A8 (fighter, n) (0x20 frame, s0, s1). */
SFA_FUNC(088D2ED8, owner_7335c_then_b6a8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(1);
    f_0887335C(c);
    ARG(0) = c->r[16]; ARG(1) = c->r[17];
    f_0886B6A8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_0887C408(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (obj): 0x088D31AC, then once its +96 speed is spent, +7 = 1 and +104 cleared; then 0x088D3EC0
   (0x20 frame, s0). */
SFA_FUNC(089C6C24, d31ac_stop_then_d3ec0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D31AC(c);
    ARG(0) = *W(c->r[16] + 96);
    int moving = ARG(0) != 0;
    ARG(0) = 1;
    if (!moving) {
        *B(c->r[16] + 7) = 1;
        *W(c->r[16] + 104) = 0;
    }
    ARG(0) = c->r[16];
    f_088D3EC0(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine (0x20 frame; a0 an object, a1 a fighter, a2 an index): 0x0887C408 on (the
   fighter, its side +337, the half-word the object's +139 and the index pick at 0x08A2436C). */
SFA_FUNC(0887E020, tail_c408_from_436c) {
    ARG(0) = ((ARG(2) << 2) + (uint32_t)S8(ARG(0) + 139)) * 2u;
    ARG(2) = 0x08A2436Cu;
    ARG(0) = (uint32_t)S16(ARG(0) + 0x08A2436Cu);
    ARG(3) = (uint32_t)S8(ARG(1) + 337);
    ARG(2) = ARG(0);
    ARG(0) = ARG(1);
    ARG(1) = ARG(3);
    f_0887C408(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08862004(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; unless its +77 is set, +7 one up, +73 = 1 and 0x08862004 (0x20 frame). */
SFA_FUNC(089C68E0, d3ec0_unless_77_up) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; f_08862004(c);
    }
    frame_s0_out(c);
}



void f_08861674(Cpu *c);
void f_08862004(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails445(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08862004, 0x088D3EC0 and 0x088D35D0; when that answers 1, step 1, 0x088D36D0, +73 and
 * +235 cleared and 0x08861674 (fighter, 0x1F) (0x20 frame). */
SFA_FUNC(089C692C, three_then_36d0_1674) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = c->r[16]; f_088D3EC0(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; f_088D36D0(c);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 235) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x1F; f_08861674(c);
    }
    frame_s0_out_tails445(c);
}



void f_0886163C(Cpu *c);
void f_088D3180(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails446(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; its count at +82 one down, and when it runs out +7 one up and 0x0886163C
 * (fighter, 0x34) (0x20 frame). */
SFA_FUNC(089C66F0, d3ec0_count_82_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x34;
        f_0886163C(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when its +77 is set, +7 one up, pushed (+96 0xD0000, +104 -0xD000) and 0x088D3180; then
 * 0x088D3EC0 (0x20 frame). */
SFA_FUNC(089C6BCC, if_77_push_d0000) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0xD0000;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 96) = 0xD0000;
        ARG(0) = 0xFFFF3000u;
        *W(c->r[16] + 104) = 0xFFFF3000u;
        ARG(0) = c->r[16]; f_088D3180(c);
    }
    ARG(0) = c->r[16]; f_088D3EC0(c);
    frame_s0_out_tails446(c);
}



void f_0886163C(Cpu *c);
void f_088D3EC0(Cpu *c);

static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; once its owner (+92) is at step +7 29 or more, +7 one up, +82 = 0x38 and
 * 0x0886163C (fighter, 0x33) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C6690, d3ec0_when_owner_7_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92);
    f_088D3EC0(c);
    ARG(0) = *B(c->r[17] + 7);
    ARG(0) = (int32_t)ARG(0) < 29;
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x38;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *H(c->r[16] + 82) = 0x38;
        ARG(0) = c->r[16]; c->r[5] = 0x33; f_0886163C(c);
    }
    tail_s0_s1(c);
}



void f_08821368(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_s0_out_tails448(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine with the fighter in s0 (0x20 frame): for a0 below 2, 0x088D3A64 (fighter, 0xD)
 * and, on an even 0x08821368, 0x088D2E04 (fighter, 0x18); for a0 = 2, 0x088D3A64 (fighter, 0xE) and on
 * an even 0x08821368 0x088D2E04 (fighter, 9). */
SFA_FUNC(089C69E8, tail_3a64_random_2e04) {
    c->r[5] = (int32_t)ARG(0) < 2;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (low) {
        ARG(0) = c->r[16];
        c->r[5] = 0xD; f_088D3A64(c);
        f_08821368(c);
        ARG(0) = c->r[2] & 1;
        int odd = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!odd) { c->r[5] = 0x18; f_088D2E04(c); }
    } else {
        int two = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (two) {
            c->r[5] = 0xE; f_088D3A64(c);
            f_08821368(c);
            ARG(0) = c->r[2] & 1;
            int odd = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!odd) { c->r[5] = 9; f_088D2E04(c); }
        }
    }
    frame_s0_out_tails448(c);
}



void f_088616EC(Cpu *c);
void f_08862004(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails450(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; unless its +77 is set, when 0x08862004 says so, +7 one up, 0x088D36D0, +82 =
 * 32, turned round (+11) and 0x088616EC (fighter, 3) (0x20 frame). */
SFA_FUNC(089C6448, d3ec0_f2004_turn_16ec_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08862004(c);
        if (c->r[2] != 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            f_088D36D0(c);
            ARG(0) = *B(c->r[16] + 11);
            c->r[5] = 0x20;
            *H(c->r[16] + 82) = 0x20;
            ARG(0) ^= 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(0);
            ARG(0) = c->r[16]; c->r[5] = 3; f_088616EC(c);
        }
    }
    frame_s0_out_tails450(c);
}

/* (fighter): 0x088D3EC0; its count at +82 one down while above zero (+74 = 1 when it reaches zero);
 * then, when bit 7 of its +75 is set, +7 one up and 0x088616EC (fighter, 4) (0x20 frame). */
SFA_FUNC(089C64BC, d3ec0_count_82_74_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    int left = (int32_t)ARG(0) > 0;
    ARG(0) -= 1;
    if (left) {
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int more = ARG(0) != 0;
        ARG(0) = 1;
        if (!more) *B(c->r[16] + 74) = 1;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 4; f_088616EC(c);
    }
    frame_s0_out_tails450(c);
}



void f_0886163C(Cpu *c);
void f_08862004(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3EC0(Cpu *c);

static void tail_s0_s1_tails456(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0 and 0x08862004; when it says so, +7 one up, its +228's +5 one up, 0x088D2E04
 * (fighter, 0x38), 0x088D36D0, +100 = 0x3C000 and 0x0886163C (fighter, 0x30) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089C63C4, f3ec0_2004_up_2e04_163c_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 228); f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = *B(c->r[17] + 5);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[17] + 5) = (uint8_t)c->r[5];
        c->r[5] = 0x38; f_088D2E04(c);
        ARG(0) = c->r[16]; f_088D36D0(c);
        ARG(0) = 0x3C000;
        *W(c->r[16] + 100) = 0x3C000;
        ARG(0) = c->r[16]; c->r[5] = 0x30; f_0886163C(c);
    }
    tail_s0_s1_tails456(c);
}



void f_08821368(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_s0_out_tails459(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine with s0 kept in a 0x20 frame (s0 a fighter, a0 a kind): kinds 0, 1: with bit 1
 * of its +290, step 2 and 0x088D3A64 (s0, 0x21), else 0x088D3A64 (s0, 0x10) and one time in two
 * 0x088D2E04 (s0, 10); kind 2: 0x088D3A64 (s0, 0x11) and one time in two 0x088D2E04 (s0, 0x1A). */
SFA_FUNC(089C6AF4, tail_3a64_by_kind_290_2e04) {
    c->r[5] = (int32_t)ARG(0) < 2;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 3;
    if (low) {
        ARG(0) = *H(c->r[16] + 290) & 2;
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (set) {
            *B(c->r[16] + 7) = 2;
            ARG(0) = c->r[16];
            c->r[5] = 0x21; f_088D3A64(c);
            frame_s0_out_tails459(c);
            return;
        }
        c->r[5] = 0x10; f_088D3A64(c);
        f_08821368(c);
        ARG(0) = c->r[2] & 1;
        int skip = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!skip) { c->r[5] = 0xA; f_088D2E04(c); }
        frame_s0_out_tails459(c);
        return;
    }
    int two = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (two) {
        c->r[5] = 0x11; f_088D3A64(c);
        f_08821368(c);
        ARG(0) = c->r[2] & 1;
        int skip = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (!skip) { c->r[5] = 0x1A; f_088D2E04(c); }
    }
    frame_s0_out_tails459(c);
}



void f_0886163C(Cpu *c);
void f_088D3EC0(Cpu *c);

static void tail_s0_s1_tails460(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; then once its linked obj (+228) reaches step 4 (+5), +7 up by two when the obj
 * is in the air (+73 is 1), else the obj's step 6, +7 one up and 0x0886163C (fighter, 0x32) (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089C6604, f3ec0_by_link_5_163c_32) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 228); f_088D3EC0(c);
    ARG(0) = *B(c->r[17] + 5);
    ARG(0) = (int32_t)ARG(0) < 4;
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[17] + 73);
        c->r[5] = 1;
        int air = ARG(0) == c->r[5];
        ARG(0) = 6;
        if (air) {
            ARG(0) = *B(c->r[16] + 7) + 2u;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
        } else {
            *B(c->r[17] + 5) = 6;
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x32; f_0886163C(c);
        }
    }
    tail_s0_s1_tails460(c);
}



void f_08861674(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886BB1C(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_s0_out_tails463(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; 0x0886469C when bit 7 of its +75 is set; else (with +373 clear and +77 set)
 * when bit 6 of its +836 (cleared after) or of its +760 is set, step 1, +123 cleared and 0x08861674
 * (fighter, 0x1E); then when 0x0886BB1C says so, +7 cleared and +567 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(089C6838, f3ec0_by_836_760_1674_1e_bb1c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); frame_s0_out_tails463(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 836);
            int none = ARG(0) == 0;
            ARG(0) &= 0xFFFF;
            if (!none) {
                *W(c->r[16] + 836) = 0;
                ARG(0) &= 0x40;
            } else {
                ARG(0) = *H(c->r[16] + 760) & 0x40;
            }
            int set = ARG(0) != 0;
            ARG(0) = 1;
            if (set) {
                *B(c->r[16] + 7) = 1;
                *B(c->r[16] + 123) = 0;
                ARG(0) = c->r[16];
                c->r[5] = 0x1E; f_08861674(c);
            }
        }
    }
    ARG(0) = c->r[16]; f_0886BB1C(c);
    int no = c->r[2] == 0;
    ARG(0) = 0xFFFFFFFFu;
    if (!no) {
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 567) = 0xFF;
    }
    frame_s0_out_tails463(c);
}



void f_08821424(Cpu *c);
void f_088768F0(Cpu *c);

static void frame_s0_out_tails465(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): while the object at its +96 is at step 3 (+5) it sits on that one's spot (+18, +22); then with
 * the bytes +37 and +78 at 0x092E1228 clear, step 2, 2, 0, 0, 0 (+0, +4..+7) once bit 7 of its +75 is
 * set, else 0x088768F0 and 0x08821424; with either set only 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(0893A968, follow_96_at_3_or_end) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 96);
    c->r[6] = *B(ARG(0) + 5);
    c->r[5] = 3;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] != c->r[5]) { frame_s0_out_tails465(c); return; }
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = 0x092E0000u;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    ARG(0) = (uint32_t)S8(ARG(0) + 78);
    ARG(0) = c->r[5] | ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int set = (int32_t)ARG(0) < 0;
        ARG(0) = 2;
        if (set) {
            *B(c->r[16]) = 2;
            *B(c->r[16] + 4) = 2;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 0;
            *B(c->r[16] + 7) = 0;
            frame_s0_out_tails465(c);
            return;
        }
        ARG(0) = c->r[16]; f_088768F0(c);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails465(c);
}



void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);

static void frame_s0_out_tails467(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +282 and +591 = 1, placed by its side (+337: at 0x160 moving 0x60000 facing
 * right, else at 0x3A0 moving -0x60000 facing left), +104 0, +100 0x3C000, +108 -0x4000, 0x0886163C
 * (fighter, 0x31) and a new object 0x08822EAC (0x27, 0x10) owned by it (+88) and held at +228 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089C6314, enter_by_side_spawn_27) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *B(ARG(0) + 282) = 1;
    c->r[5] = (uint32_t)S8(ARG(0) + 337);
    *B(ARG(0) + 591) = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 0x3A0;
        *H(c->r[16] + 18) = 0x3A0;
        ARG(0) = 0xFFFA0000u;
        *W(c->r[16] + 96) = 0xFFFA0000u;
        *B(c->r[16] + 11) = 0;
    } else {
        ARG(0) = 0x160;
        *H(c->r[16] + 18) = 0x160;
        ARG(0) = 0x60000;
        c->r[5] = 1;
        *W(c->r[16] + 96) = 0x60000;
        *B(c->r[16] + 11) = 1;
    }
    *W(c->r[16] + 104) = 0;
    ARG(0) = 0x3C000;
    c->r[5] = 0xFFFFC000u;
    *W(c->r[16] + 100) = 0x3C000;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    ARG(0) = c->r[16];
    c->r[5] = 0x31; f_0886163C(c);
    ARG(0) = 0x27;
    c->r[5] = 0x10; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) *W(ARG(0) + 88) = c->r[16];
    *W(c->r[16] + 228) = ARG(0);
    frame_s0_out_tails467(c);
}



void f_08821368(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_s0_out_tails469(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* One of three: 0x088D3A64 (fighter, n), then 0x088D2E04 (fighter, m) when 0x08821368 has the masked
 * bits clear. */
static void pose_then_maybe_2e04_at(Cpu *c, uint32_t n, uint32_t mask, uint32_t m, const uint32_t *b) {
    ARG(0) = c->r[16];
    c->r[5] = n; c->r[31] = b[0]; f_088D3A64(c);
    c->r[31] = b[1]; f_08821368(c);
    int set = (c->r[2] & mask) != 0;
    ARG(0) = c->r[16];
    if (!set) { c->r[5] = m; c->r[31] = b[2]; f_088D2E04(c); }
}

/* (fighter): +7 one up, +235 = 1, +11 = +697, 0x08863114 and 0x0886CA2C (fighter, +194); then by its
 * side +194 the pose 0xC, 0xD or 0xE and, by chance (one in four for side 0, else one in two), the call
 * 0x088D2E04 with 0xA, 0x18 or 9 (s0 kept, 0x20 frame). */
SFA_FUNC(089C698C, start_pose_by_side_chance) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    int32_t side = (int32_t)ARG(0);
    c->r[5] = side < 2;
    if (side == 0) {
        static const uint32_t b[3] = { 0x089C6A10u, 0x089C6A18u, 0x089C6A2Cu };
        pose_then_maybe_2e04_at(c, 0xC, 3, 0xA, b);
    } else if (side > 0) {
        ARG(0) = side < 3;
        if (side == 1) {
            static const uint32_t b[3] = { 0x089C6A40u, 0x089C6A48u, 0x089C6A5Cu };
            pose_then_maybe_2e04_at(c, 0xD, 1, 0x18, b);
        } else {
            ARG(0) = c->r[16];
            if (side == 2) {
                static const uint32_t b[3] = { 0x089C6A6Cu, 0x089C6A74u, 0x089C6A88u };
                pose_then_maybe_2e04_at(c, 0xE, 1, 9, b);
            }
        }
    }
    frame_s0_out_tails469(c);
}



static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* (fighter): the step +7 handler by its state: on the ground (+192 = 0) from 0x08AB5CFC (0x08AB5D0C
 * with +193 set) with +696 cleared, in the air (+192 = 1) from 0x08AB5D1C (0x08AB5D24) with +696 = 1,
 * else from 0x08AB5D34 (0x20 frame). */
SFA_FUNC(089C6748, step_by_192_193_5cfc) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 192);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) <<= 2;
    uint32_t ra;
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 193);
        *B(ARG(0) + 696) = 0;
        if (ARG(2) == 0) { ARG(2) = 0x08AB5CFCu; ra = 0x089C6784u; }
        else { ARG(2) = 0x08AB5D0Cu; ra = 0x089C67A8u; }
    } else {
        ARG(3) = ARG(2);
        ARG(2) = 1;
        if (ARG(3) == ARG(2)) {
            ARG(3) = (uint32_t)S8(ARG(0) + 193);
            *B(ARG(0) + 696) = 1;
            if (ARG(3) == 0) { ARG(2) = 0x08AB5D1Cu; ra = 0x089C67E8u; }
            else { ARG(2) = 0x08AB5D24u; ra = 0x089C680Cu; }
        } else {
            ARG(2) = 0x08AB5D34u; ra = 0x089C682Cu;
        }
    }
    ARG(1) = *W(ARG(1) + ARG(2));
    c->r[31] = ra; rt_call_indirect(c, ARG(1));
    frame_out(c);
}



void f_0886163C(Cpu *c);
void f_088D3EC0(Cpu *c);

static void tail_s0_s1_tails471(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; at +77 (cleared) its held object (+228) goes one step on and is thrown (0x28000
 * forward with -0x2000 pull, up 0x40000) from 0x28 ahead (by +337) and 0x70 below; once bit 7 of +75 is
 * set +7 one up and 0x0886163C (fighter, 0) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C6528, throw_held_228) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 228); f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[17] + 5) = (uint8_t)(*B(c->r[17] + 5) + 1);
        c->r[5] = 0x30000;
        *W(c->r[17] + 96) = 0x28000;
        *W(c->r[17] + 100) = 0x40000;
        *W(c->r[17] + 104) = 0;
        *W(c->r[17] + 108) = 0xFFFFE000u;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) {
            *H(c->r[17] + 18) = (uint16_t)(ARG(0) + 0x28);
        } else {
            c->r[5] = *W(c->r[17] + 96);
            c->r[6] = *W(c->r[17] + 104);
            *H(c->r[17] + 18) = (uint16_t)(ARG(0) - 0x28);
            *W(c->r[17] + 96) = 0 - c->r[5];
            *W(c->r[17] + 104) = 0 - c->r[6];
        }
        ARG(0) = (uint32_t)S16(c->r[16] + 22) + 0x70;
        *H(c->r[17] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 77) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0; f_0886163C(c);
    }
    tail_s0_s1_tails471(c);
}



void f_08821368(Cpu *c);
void f_08863114(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3A64(Cpu *c);

static void frame_s0_out_tails472(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* One of three: 0x088D3A64 (fighter s0, n), then 0x088D2E04 (fighter, m) when 0x08821368 comes out
 * even. */
static void pose_maybe_2e04_at(Cpu *c, uint32_t n, uint32_t m, const uint32_t *b) {
    ARG(0) = c->r[16];
    c->r[5] = n; c->r[31] = b[0]; f_088D3A64(c);
    c->r[31] = b[1]; f_08821368(c);
    int odd = (c->r[2] & 1) != 0;
    ARG(0) = c->r[16];
    if (!odd) { c->r[5] = m; c->r[31] = b[2]; f_088D2E04(c); }
}

/* (fighter): +7 one up, +235 = 1, +11 = +697, 0x08863114 and 0x0886CA2C (fighter, +194); then by its
 * side +194 the pose 0xF, 0x10 or 0x11 and, half the time, 0x088D2E04 with 0x18, 0xA or 0x1A; side 1 with
 * bit 1 of +290 instead +7 = 2 and the pose 0x21 (s0 kept, 0x20 frame). */
SFA_FUNC(089C6A98, start_pose_by_side_f_10_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    int32_t side = (int32_t)ARG(0);
    c->r[5] = side < 2;
    if (side == 0) {
        static const uint32_t b[3] = { 0x089C6B1Cu, 0x089C6B24u, 0x089C6B38u };
        pose_maybe_2e04_at(c, 0xF, 0x18, b);
    } else if (side > 0) {
        ARG(0) = side < 3;
        if (side == 1) {
            ARG(0) = *H(c->r[16] + 290) & 2;
            int dash = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (dash) {
                *B(c->r[16] + 7) = 2;
                ARG(0) = c->r[16];
                c->r[5] = 0x21; f_088D3A64(c);
            } else {
                static const uint32_t b[3] = { 0x089C6B74u, 0x089C6B7Cu, 0x089C6B90u };
                pose_maybe_2e04_at(c, 0x10, 0xA, b);
            }
        } else {
            ARG(0) = c->r[16];
            if (side == 2) {
                static const uint32_t b[3] = { 0x089C6BA0u, 0x089C6BA8u, 0x089C6BBCu };
                pose_maybe_2e04_at(c, 0x11, 0x1A, b);
            }
        }
    }
    frame_s0_out_tails472(c);
}



void f_088D2DBC(Cpu *c);
void f_088D31EC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3ABC(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (obj): 0x088D31EC and 0x088D3EC0; when 0x088D35D0 gives 1, 0x088D3ABC, 0x088D2DBC and
 * 0x088D3960 (obj, 0, 0). */
SFA_FUNC(089C6C64, steps_then_3960) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D31EC(c);
    ARG(0) = c->r[16]; f_088D3EC0(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        ARG(0) = c->r[16]; f_088D3ABC(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0;
        c->r[6] = 0; f_088D3960(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0887684C(Cpu *c);
void f_08876998(Cpu *c);
void f_0893A968(Cpu *c);

/* (obj): the state (+4) on, +344 -1, look from its parent, its handlers (0x08A6E404 / 0x08A6E478 /
 * 0x08A6E088 / 0x08A6E030), 0x08876998, grounded on layer 0, +112 0xFFF, 0x0887684C (0x10) and
 * 0x0893A968. */
SFA_FUNC(0893A8CC, setup_handlers) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = *W(c->r[16] + 88);
    *B(c->r[16] + 344) = (uint8_t)c->r[5];
    ARG(0) = *H(ARG(0) + 24);
    c->r[5] = 0x08A70000u;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    ARG(0) = 0x08A6E404u; *W(c->r[16] + 352) = ARG(0);
    ARG(0) = 0x08A6E478u; *W(c->r[16] + 356) = ARG(0);
    ARG(0) = 0x08A6E088u; *W(c->r[16] + 128) = ARG(0);
    ARG(0) = 0x08A6E030u; *W(c->r[16] + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_08876998(c);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0xFFF;
    *B(c->r[16] + 9) = 0;
    *H(c->r[16] + 112) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x10; f_0887684C(c);
    ARG(0) = c->r[16]; f_0893A968(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_0882B824(Cpu *c);
void f_0882BB10(Cpu *c);

static void enter2(Cpu *c, gaddr o, gaddr a1, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = a1; c->r[17] = o;
}

static void leave2(Cpu *c, const uint32_t sv[3]) { c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20; }

/* the screen's timer at `off` counts down: 1 once it runs out */
static int timer_out(gaddr o, uint32_t off) {
    int32_t t = S16(o + off) - 1;
    *H(o + off) = (uint16_t)t;
    return (int16_t)t < 0;
}

static void call_oa(Cpu *c, gaddr o, gaddr a1, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = a1; c->r[31] = back; fn(c);
}

/* (screen, a1): on a menu press or when +16 runs out +4 on and 0x0882B824. */
SFA_FUNC(0882B7B8, screen_next_b824) {
    gaddr o = ARG(0), a1 = ARG(1); uint32_t sv[3]; enter2(c, o, a1, sv);
    call_oa(c, o, a1, f_0882BB10, 0x0882B7D4u);
    if (c->r[2] != 0 || timer_out(o, 16)) {
        *H(o + 4) = (uint16_t)(*H(o + 4) + 1);
        call_oa(c, o, a1, f_0882B824, 0x0882B810u);
    }
    leave2(c, sv);
}



void f_088D3CD8(Cpu *c);

/* The next step: +1 bit 6 ends the animation (+75 = -1); else it jumps +6 steps (10 bytes each). */
static int next_step(gaddr o, gaddr st, gaddr *to, int *back_hi) {
    int32_t f = S8(st + 1);
    if (f & 0x40) { *B(o + 75) = 0xFF; return 0; }
    *to = st + (uint32_t)(S16(st + 6) * 10);
    *back_hi = (f & 0x80) != 0;
    return 1;
}

/* (part): an ended step (+1 bit 6) ends the animation; else its frame count (+74) runs down and at 0
   the next step is applied (0x088D3CD8) with +152 = 1. */
SFA_FUNC(088D3DD8, part_anim_tick) {
    gaddr o = ARG(0);
    uint32_t ra = c->r[31], s0 = c->r[16];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0;
    c->r[16] = o;
    gaddr st = *W(o + 28);
    *W(c->r[29] + 20) = ra;
    if (S8(st + 1) & 0x40) *B(o + 75) = 0xFF;
    else {
        int8_t t = (int8_t)(S8(o + 74) - 1);
        *B(o + 74) = (uint8_t)t;
        gaddr to; int hi;
        if (t == 0 && next_step(o, st, &to, &hi)) {
            *W(o + 28) = to;
            ARG(0) = o; c->r[31] = hi ? 0x088D3E50u : 0x088D3E7Cu; f_088D3CD8(c);
            *W(o + 152) = 1;
        }
    }
    c->r[16] = s0; c->r[31] = ra;
    c->r[29] += 0x20;
}



void f_088D3CD8(Cpu *c);

/* (part, list, n): the part's animation list (+352) set, step n made current (+28) and applied, +152 = 1. */
SFA_FUNC(088D3D94, part_anim_set) {
    gaddr o = ARG(0), list = ARG(1);
    uint32_t ra = c->r[31], s0 = c->r[16];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = s0;
    c->r[16] = o;
    *W(o + 352) = list;
    *W(c->r[29] + 20) = ra;
    *W(o + 28) = *W(list + (ARG(2) << 2));
    ARG(0) = o; f_088D3CD8(c);
    *W(o + 152) = 1;
    c->r[16] = s0; c->r[31] = ra;
    c->r[29] += 0x20;
}



void f_0886163C(Cpu *c);
void f_088D3EC0(Cpu *c);

static void bump(gaddr a) { *B(a) = (uint8_t)(*B(a) + 1); }

static void call1(Cpu *c, gaddr o, void (*fn)(Cpu *), uint32_t back) { ARG(0) = o; c->r[31] = back; fn(c); }

static void call2(Cpu *c, gaddr o, uint32_t n, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = n; c->r[31] = back; fn(c);
}

static void frame_in(Cpu *c, uint32_t *ra) { *ra = c->r[31]; c->r[29] -= 0x20; *W(c->r[29] + 16) = *ra; }

static void frame_out_parts150(Cpu *c, uint32_t ra) { c->r[31] = ra; c->r[29] += 0x20; }

/* (character): when the animation ends back to standing (step 1 / 0 / 0 / 0, +372 cleared, move 0, and
   with `all` also +3 / +820 / +824 cleared); else the part ticked. */
static void end_or_ptick(Cpu *c, int all, uint32_t back_stand, uint32_t back_tick) {
    gaddr o = ARG(0);
    uint32_t ra;
    frame_in(c, &ra);
    if (S8(o + 75) < 0) {
        *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0; *B(o + 372) = 0;
        if (all) { *B(o + 3) = 0; *W(o + 820) = 0; *W(o + 824) = 0; }
        call2(c, o, 0, f_0886163C, back_stand);
    } else call1(c, o, f_088D3EC0, back_tick);
    frame_out_parts150(c, ra);
}

SFA_FUNC(089C62C4, part_end_or_tick_c) { end_or_ptick(c, 0, 0x089C62F4u, 0x089C6308u); }

/* (character): +828 counts down; without a frame flag the part ticks, with one, once the count is out,
   +7 steps on and +74 = 1. */
SFA_FUNC(089C6268, part_count_828) {
    gaddr o = ARG(0);
    uint32_t ra;
    uint32_t v = *W(o + 828) - 1;
    int32_t k = S8(o + 77);
    frame_in(c, &ra);
    *W(o + 828) = v;
    if (k == 0) call1(c, o, f_088D3EC0, 0x089C62B8u);
    else if ((int32_t)*W(o + 828) < 0) { bump(o + 7); *B(o + 74) = 1; }
    frame_out_parts150(c, ra);
}


void f_0887C408(Cpu *c);

/* (object, cue): the cue from the object's side (+337). */
static void obj_cue(Cpu *c, gaddr o, uint32_t cue, uint32_t back) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = ra;
    ARG(0) = o; ARG(1) = (uint32_t)(int32_t)S8(o + 337); ARG(2) = cue;
    c->r[31] = back; f_0887C408(c);
    c->r[31] = ra;
    c->r[29] += 0x20;
}

SFA_FUNC(088D2D14, obj_cue_30) { obj_cue(c, ARG(0), 0x30, 0x088D2D28u); }

SFA_FUNC(088D2D54, obj_cue_27) { obj_cue(c, ARG(0), 0x27, 0x088D2D68u); }

SFA_FUNC(088D2D74, obj_cue_06) { obj_cue(c, ARG(0), 0x06, 0x088D2D88u); }

SFA_FUNC(088D2DBC, obj_cue_22_2dbc) { obj_cue(c, ARG(0), 0x22, 0x088D2DD0u); }

/* (object): cue 0x33 + its +386. */
SFA_FUNC(0887C65C, obj_cue_386) { obj_cue(c, ARG(0), (uint32_t)(S8(ARG(0) + 386) + 0x33), 0x0887C674u); }

/* (object, n): cue 0x200 | n's low byte (group 2: from the side's bank). */
SFA_FUNC(088D2E04, obj_cue_bank) { obj_cue(c, ARG(0), (ARG(1) & 0xFF) | 0x200, 0x088D2E1Cu); }



SFA_FUNC(0893A898, step_0893A898) { run_step(c, *B(ARG(0) + 4), 0x08A70B88u, 5, 0x0893A8C0u); }



SFA_FUNC(088D2DB4, nothing_088D2DB4) { (void)c; }

SFA_FUNC(088D2DDC, nothing_088D2DDC) { (void)c; }

SFA_FUNC(088D3EB8, answer_0_088D3EB8) { RETURN(0); }

/* (fighter): the s8 at 0x08A22D30 by its character (+338). */
SFA_FUNC(0887C5B4, by_character_08A22D30) { RETURN((int32_t)S8(0x08A22D30u + (int32_t)S8(ARG(0) + 338))); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_088231C8(Cpu *c);
void f_08876998(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot` (+16 in a 0x20
   frame, +0 in a 0x10 one), as the original wrappers do; the callee gets every argument register as
   it came in, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

SFA_FUNC(0889CDAC, call_088231C8_c) { WRAP20(0x0889CDBCu, f_088231C8); }

SFA_FUNC(088D3E9C, call_08876998) { WRAP20(0x088D3EACu, f_08876998); }

/* (object, n): +79 = n, +22 = the s16 at 0x08A2AB84 + 2 n. */
SFA_FUNC(0889CD8C, set_79_y_from_table) {
    gaddr o = ARG(0); uint32_t n = ARG(1);
    *B(o + 79) = (uint8_t)n;
    *H(o + 22) = (uint16_t)S16(0x08A2AB84u + n * 2);
}

