/* Effects' and pieces' steps: effects that count down or follow their fighter, a script that spawns
 * pictures from a list, a hit spark on a fighter, and a piece a fighter holds and then drops.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_0887F348(Cpu *c); void f_089D913C(Cpu *c);
void f_0887DF88(Cpu *c);   /* (object, n): animation n of the effects' table */
void f_0887F2C4(Cpu *c);   /* (object, 1): its timer by kind */
void f_0882B894(Cpu *c);   /* (owner): whether the script is being skipped */
void f_08831FF4(Cpu *c);   /* (owner, script): the script's end */
void f_088D5E44(Cpu *c);   /* (): a network battle */
void f_08822F8C(Cpu *c);   /* (1, 0): a small object made; 0 when there is none */
void f_089CCEC0(Cpu *c);   /* (effect, 0): its linked object */
void f_08821A64(Cpu *c);   /* (object, script): its animation script */
void f_08822EAC(Cpu *c);   /* (kind, n): an object made */
void f_0882196C(Cpu *c);   /* (object, animation) */
void f_088219B0(Cpu *c);   /* (object): animated */
void f_08821424(Cpu *c);   /* (object): drawn when on screen */

#define FIGHTER(n)     (0x092E3EA0u + (uint32_t)(n) * 0x498u)

#define O_STATE        4             /* +4 the state, +5 the step, +7 its own */
#define O_9            9
#define O_FACING       11
#define O_X            16            /* a word, 16.16; the whole pixels at +18 */
#define O_Y            20            /* a word, 16.16; the whole pixels at +22 */
#define O_SIDE         73
#define O_COLOUR       86            /* s16 */
#define O_OWNER        88
#define O_SPEED_X      96            /* a word */
#define O_SPEED_Y      100
#define O_BRAKE_X      104
#define O_BRAKE_Y      108
#define O_FLOOR        132           /* s16 */
#define O_BOUNCED      134
#define O_FOLLOWS      164           /* a word */
#define O_171          171

#define F_MOVING       77            /* s8: the pose the held piece takes, from 13 */
#define F_CHARACTER    338
#define F_ID           337
#define F_DATA         416

/* ---- counting and following -------------------------------------------------------------- */

/* (object): the next state, and the animation its +78 names. */
SFA_FUNC(0887F348, next_state_78) {
    gaddr object = ARG(0);
    *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
    int n = S8(object + 78);
    *B(object + O_9) = 0;
    CALL3(f_0887DF88, object, (uint32_t)n & 0xFFFF, (uint32_t)n);
}

/* (object): its timer while +3 is under 3, else the next state. */
SFA_FUNC(0887F284, count_or_next) {
    gaddr object = ARG(0);
    if (*B(object + 3) < 3) CALL2(f_0887F2C4, object, 1);
    else CALL2(f_0887F348, object, 0);
}

/* (effect): its linked object, unless it has one (+48). */
SFA_FUNC(089D913C, effect_start_once) {
    gaddr effect = ARG(0);
    if (*W(effect + 48) == 0) CALL2(f_089CCEC0, effect, 0);
}

/* (effect, kind): an effect that follows its fighter: fighter 1 or 0, whichever's character is the
   effect's side (+73), lends it its colour and +171 (a fighter of character 0x29 also starts the
   effect's linked object); with neither, fighter 0's colour (fighter 1's when 0 is character 0xA).
   Then the effect follows (+164) and takes its script for the kind. */
SFA_FUNC(089D8C40, effect_follow) {
    gaddr effect = ARG(0);
    uint32_t kind = ARG(1) & 0xFFFF;
    int side = S8(effect + O_SIDE);
    gaddr owner = side == S8(FIGHTER(1) + F_CHARACTER) ? FIGHTER(1)
                : side == S8(FIGHTER(0) + F_CHARACTER) ? FIGHTER(0) : 0;
    if (owner != 0) {
        *H(effect + O_COLOUR) = *H(owner + O_COLOUR);
        *B(effect + O_171) = (uint8_t)S8(owner + O_171);
        if (S8(owner + F_CHARACTER) == 0x29) CALL1(f_089D913C, effect);
    } else {
        *H(effect + O_COLOUR) = S8(FIGHTER(0) + F_CHARACTER) != 0xA ? *H(FIGHTER(0) + O_COLOUR) : *H(FIGHTER(1) + O_COLOUR);
    }
    *W(effect + O_FOLLOWS) = 1;
    gaddr scripts = *W(0x09358BE0u + 272);
    CALL2(f_08821A64, effect, *W(scripts + (kind << 2)));
}

/* ---- a script that spawns pictures -------------------------------------------------------- */

#define SCRIPT_ENTRY   65            /* s8: the entry it is on */
#define SCRIPT_LIST    66            /* s8: which list */
#define SCRIPT_LAST    18            /* s16: the entry read last */
#define FRAMES         0x08A05834u   /* +4: a pointer to the frames, 0x80 bytes each */
#define NETWORK_DATA   0x09517A78u   /* +940: the network battle's lists and frames */

/* (owner, script): while the script is not skipped: the owner's +10 counts on, its +22 is 0xE0, and
   the next entry of the script's list (the side's fighter's, or the network battle's) is read. A
   zero entry ends the script. Otherwise a small picture object (kind 0xD) takes the entry's frame,
   placed by the entry's bit 15 (and turned to face the side that bit names), and the script moves
   to its next entry. */
SFA_FUNC(08831CC0, list_spawn) {
    gaddr owner = ARG(0), script = ARG(1);
    if (CALL1(f_0882B894, owner) != 0) { CALL2(f_08831FF4, owner, script); return; }
    *H(owner + 10) = (uint16_t)(*H(owner + 10) + 1);
    uint32_t first_side = (uint32_t)S8(owner + 57) & 1;
    *H(owner + 22) = 0xE0;
    gaddr fighter = first_side ? FIGHTER(0) : FIGHTER(1);
    int network = CALL2(f_088D5E44, first_side, 0xE0) != 0;
    gaddr lists = network ? *W(*W(NETWORK_DATA + 940)) : *W(*W(*W(fighter + F_DATA) + 152));
    gaddr list = *W(lists + ((uint32_t)S8(script + SCRIPT_LIST) << 2));
    int entry = S16(list + (uint32_t)(S8(script + SCRIPT_ENTRY) * 2));
    *H(script + SCRIPT_LAST) = (uint16_t)entry;
    if (entry == 0) { CALL2(f_08831FF4, owner, script); return; }

    gaddr picture = CALL2(f_08822F8C, 1, 0);
    if (picture != 0) {
        *B(picture + 42) = 0xD;
        *B(picture) = 0xD;
        uint32_t frame = (uint32_t)entry & 0x3FF;
        if (CALL1(f_088D5E44, 0xD) == 0) *W(picture + 44) = *W(FRAMES + 4) + (frame << 7) - 0x80;
        else *W(picture + 44) = *W(*W(*W(NETWORK_DATA + 940) + 4) + (frame << 2) - 4);
        *H(picture + 32) = 1;
        *H(picture + 30) = (entry & 0x8000) ? 0x98 : 0x18;
        int other_side = (int16_t)((((uint32_t)entry >> 15) & 1) + (uint32_t)S8(fighter + F_ID)) & 1;
        *H(picture + 26) = other_side == 0 ? 0x60 : 0;
    }
    *B(script + SCRIPT_ENTRY) = (uint8_t)(S8(script + SCRIPT_ENTRY) + 1);
}

/* ---- on a fighter ------------------------------------------------------------------------- */

/* (fighter, kind): a hit spark (object 0x2C) on the fighter: its owner's colour by side, its
   fighter's +12 to +14, +24, +164 and facing, 0x14 in front (0x18 behind for kind 7) and 0x74 up. */
SFA_FUNC(088F5DBC, spark_on_fighter) {
    gaddr fighter = ARG(0);
    int kind = (int8_t)ARG(1);
    gaddr spark = CALL2(f_08822EAC, 0x2C, (uint32_t)kind & 0xFF);
    if (spark == 0) return;
    *B(spark + 14) = *B(fighter + 14);
    *B(spark + O_9) = 1;
    *W(spark + O_OWNER) = fighter;
    *B(spark + 12) = (uint8_t)S8(fighter + 12);
    *B(spark + 13) = *B(fighter + 13);
    *H(spark + 24) = *H(fighter + 24);
    *H(spark + O_COLOUR) = (uint16_t)(int16_t)S8(fighter + F_ID);
    *W(spark + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
    int16_t ahead = kind == 7 ? -0x18 : 0x14;
    uint8_t facing = *B(fighter + O_FACING);
    *B(spark + O_FACING) = facing;
    if (facing != 0) ahead = (int16_t)-ahead;
    *H(spark + O_X + 2) = (uint16_t)(S16(fighter + O_X + 2) + ahead);
    *H(spark + O_Y + 2) = (uint16_t)(S16(fighter + O_Y + 2) + 0x74);
}

#define HELD_PLACES    0x08A5171Cu   /* two s16 by pose (from 13): where the piece is held */
#define HELD_ANIMS     0x08A4C3F8u   /* the piece's animation by pose */

/* (piece): a piece its owner holds and then drops. It is gone once the owner is no longer the
   character it belongs to (its +7). Held: placed by the owner's pose, turning with it, with the
   pose's animation; when the owner lets go (pose 0) it is thrown (4.0 along the facing, up 1.0,
   falling by 0.375) onto the owner's floor. Dropped: it flies, bounces once at half speed, and the
   next landing ends it (and the owner's +656). It is drawn on even frames of +82. */
SFA_FUNC(08905438, held_piece) {
    gaddr piece = ARG(0);
    gaddr owner = *W(piece + O_OWNER);
    if (S8(owner + F_CHARACTER) != (int32_t)*B(piece + 7)) {
        *B(piece + O_STATE) = (uint8_t)(*B(piece + O_STATE) + 1);
        return;
    }
    if (*B(piece + 5) == 0) {
        int pose = S8(owner + F_MOVING);
        if (pose == 0) {
            *B(piece + 5) = 1;
            *B(piece + O_BOUNCED) = 0;
            *W(piece + O_SPEED_X) = *B(piece + O_FACING) != 0 ? 0xFFFC0000u : 0x40000u;
            *W(piece + O_BRAKE_X) = 0;
            *W(piece + O_SPEED_Y) = 0x10000;
            *W(piece + O_BRAKE_Y) = 0xFFFFA000u;
            *H(piece + O_FLOOR) = *H(owner + O_FLOOR);
        } else {
            gaddr place = HELD_PLACES + (uint32_t)((pose - 13) * 4);
            *H(piece + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + S16(place + 2));
            uint8_t facing = *B(owner + O_FACING);
            *B(piece + O_FACING) = facing;
            int x = S16(owner + O_X + 2);
            *H(piece + O_X + 2) = (uint16_t)(facing != 0 ? x - S16(place) : x + S16(place));
            int now = S8(owner + F_MOVING);
            if (now != S8(piece + 78)) {
                *B(piece + 78) = (uint8_t)now;
                CALL2(f_0882196C, piece, *W(HELD_ANIMS + ((uint32_t)S8(piece + 78) << 2)));
            }
        }
    } else {
        uint32_t speed_x = *W(piece + O_SPEED_X), speed_y = *W(piece + O_SPEED_Y);
        *W(piece + O_X) += speed_x;
        *W(piece + O_Y) += speed_y;
        *W(piece + O_SPEED_X) = speed_x + *W(piece + O_BRAKE_X);
        int32_t falling = (int32_t)(speed_y + *W(piece + O_BRAKE_Y));
        *W(piece + O_SPEED_Y) = (uint32_t)falling;
        if (falling < 0 && S16(piece + O_FLOOR) >= S16(piece + O_Y + 2)) {
            *H(piece + O_Y + 2) = *H(piece + O_FLOOR);
            *H(piece + O_Y) = 0;
            if (S8(piece + O_BOUNCED) == 0) {
                *W(piece + O_SPEED_Y) = (uint32_t)((int32_t)(0u - (uint32_t)falling) >> 1);
                *B(piece + O_BOUNCED) = 1;
            } else {
                *B(piece + O_STATE) = (uint8_t)(*B(piece + O_STATE) + 1);
                *B(owner + 656) = 0;
            }
        }
        *H(piece + 82) = (uint16_t)(S16(piece + 82) - 1);
        CALL1(f_088219B0, piece);
    }
    if ((S16(piece + 82) & 1) == 0) CALL1(f_08821424, piece);
}

/* ---- effect scripts ----------------------------------------------------------------------- */

void f_08821AA8(Cpu *c);   /* (object): its script's next frame */
void f_089D7808(Cpu *c);   /* (effect): its speeds scaled */
void f_089CF674(Cpu *c);   /* (effect, script): the script's next step */
void f_08821384(Cpu *c);   /* (object): what it does off screen */
void f_08987D2C(Cpu *c);

#define BATTLE         0x092E1228u
#define B_ROUND_OVER   13
#define B_PAUSED       37

/* (effect, script): runs its script until the script's frame count (+2) reaches the effect's +120;
   then the next step and follow step 2, or at the round's end two steps on, +78 = 2 and follow step 4. */
SFA_FUNC(089D31F0, effect_step_timed) {
    gaddr effect = ARG(0), script = ARG(1);
    int limit = (int16_t)*B(effect + 120);
    if (S16(script + 2) < limit) { CALL2(f_08821AA8, effect, 1); return; }
    *B(effect + 5) = (uint8_t)(*B(effect + 5) + 1);
    if (S8(BATTLE + B_ROUND_OVER) == 0) { CALL2(f_089D8C40, effect, 2); return; }
    *B(effect + 5) = (uint8_t)(*B(effect + 5) + 1);
    *B(effect + 78) = 2;
    CALL2(f_089D8C40, effect, 4);
}

/* (effect): runs its script until the animation ends, then the next step, +78 = 2 and follow step 4. */
SFA_FUNC(089D3284, effect_step_end) {
    gaddr effect = ARG(0);
    int ended = S8(effect + 75);
    if (ended >= 0) { CALL2(f_08821AA8, effect, (uint32_t)ended); return; }
    *B(effect + 5) = (uint8_t)(*B(effect + 5) + 1);
    *B(effect + 78) = 2;
    CALL2(f_089D8C40, effect, 4);
}

/* (effect, script): once the script's frame count reaches the effect's +118: the next state, its
   speeds scaled, the follow step its +116 names, and the script's next step. */
SFA_FUNC(089CF5AC, effect_step_next) {
    gaddr effect = ARG(0), script = ARG(1);
    int limit = (int16_t)*B(effect + 118);
    if (S16(script + 2) < limit) return;
    *H(effect + 38) = 0;
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 14) = 0;
    CALL1(f_089D7808, effect);
    CALL2(f_089D8C40, effect, *B(effect + 116));
    CALL2(f_089CF674, effect, script);
}

/* (object): the next state. */
SFA_FUNC(08987D2C, next_state_4) {
    gaddr object = ARG(0);
    *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
}

/* ---- a sliding piece ---------------------------------------------------------------------- */

#define PIECE_ANIM     0x08A4C1ECu   /* the first animation of an owner's piece */

/* (piece): a piece is held (kind 2), or slides: unless the fight is paused it moves along its speed
   and ends 0x20 past its mark (+112) the way it faces. Animated and drawn. */
SFA_FUNC(0890537C, slide_piece) {
    gaddr piece = ARG(0);
    if (*B(piece + 3) == 2) { CALL1(f_08905438, piece); return; }
    if (S8(BATTLE + B_PAUSED) == 0) {
        *W(piece + O_X) += *W(piece + O_SPEED_X);
        int16_t past = (int16_t)(S16(piece + O_X + 2) - S16(piece + 112));
        if (*B(piece + O_FACING) == 0) past = (int16_t)-past;
        if (past + 0x20 >= 64) *B(piece + O_STATE) = (uint8_t)(*B(piece + O_STATE) + 1);
    }
    CALL1(f_088219B0, piece);
    CALL1(f_08821384, piece);
    CALL1(f_08821424, piece);
}

/* (piece): a piece starts. Kind 2 is held by its owner: it takes the colour, script, character,
   +12 to +14 (+13 two lower) and +24 of the owner, and goes straight into the held step. The others
   slide at 1.0 along their facing from where they are: kind 0 a big one (colour 5, animation 0xF, set
   0x80 in front), the rest the owner's (its colour and script, the piece's first animation). */
SFA_FUNC(08905234, piece_start) {
    gaddr piece = ARG(0);
    gaddr owner = *W(piece + O_OWNER);
    *B(piece + O_STATE) = (uint8_t)(*B(piece + O_STATE) + 1);
    uint32_t kind = *B(piece + 3);
    if (kind == 2) {
        *H(piece + O_COLOUR) = *H(owner + O_COLOUR);
        *W(piece + O_FOLLOWS) = *W(owner + O_FOLLOWS);
        *B(piece + O_9) = 2;
        *B(piece + 7) = (uint8_t)S8(owner + F_CHARACTER);
        *B(piece + 12) = (uint8_t)S8(owner + 12);
        *B(piece + 13) = *B(owner + 13);
        uint8_t b14 = *B(owner + 14);
        *B(piece + 15) = 0;
        *B(piece + 14) = b14;
        *H(piece + 24) = *H(owner + 24);
        *H(piece + 38) = 0;
        *H(piece + 82) = 0;
        *B(piece + 13) = (uint8_t)(*B(piece + 13) - 2);
        *B(piece + 78) = 0;
        CALL1(f_08905438, piece);
        return;
    }
    *B(piece + O_SIDE) = 0;
    *B(piece + 72) = 1;
    int16_t ahead;
    if (kind == 0) {
        *W(piece + 148) = 0;
        *H(piece + O_COLOUR) = 5;
        ahead = 0x80;
        CALL2(f_0887DF88, piece, 0xF);
    } else {
        *H(piece + O_COLOUR) = *H(owner + O_COLOUR);
        ahead = 0;
        *W(piece + O_FOLLOWS) = *W(owner + O_FOLLOWS);
        CALL2(f_0882196C, piece, *W(PIECE_ANIM));
    }
    uint8_t facing = *B(piece + O_FACING);
    int x = S16(piece + O_X + 2);
    *W(piece + O_SPEED_X) = 0x10000;
    if (facing == 0) {
        ahead = (int16_t)-ahead;
        *W(piece + O_SPEED_X) = 0u - *W(piece + O_SPEED_X);
    }
    *H(piece + O_X + 2) = (uint16_t)(x + ahead);
    *H(piece + 112) = *H(piece + O_X + 2);
}

/* ---- an arm piece ------------------------------------------------------------------------- */

void f_08987BCC(Cpu *c); void f_08987FA4(Cpu *c);   /* (piece, owner): the flash of the arm, two kinds */
void f_08987D68(Cpu *c);   /* (piece, owner): placed at the owner */
void f_08987D8C(Cpu *c); void f_089880E4(Cpu *c);   /* (piece, pose): the pose of the arm set, two sides */
void f_08987AB0(Cpu *c); void f_08987E88(Cpu *c);

#define ARM            0x33C         /* the two arms of the owner: a byte each, out or not */
#define F_FRAME        296           /* the animation frame data: +10 / +11 the pose of the arm */
#define ARM_POSES      0x08A93D8Cu   /* two halfwords by pose: side 1 first */
#define P_POSE         0x64          /* u16: the pose shown */
#define P_FLASH_TIME   0x66          /* s8 */

/* An arm piece's frame, for side 0 or 1. While that arm is out and the owner's timer word is set,
   the word is cleared and the piece's flash comes when its time runs out. The piece goes once the
   owner is no longer its character. With no arm pose in the owner's frame the pose is cleared; else
   the piece is placed at the owner (shown while the arm is out) and takes the pose when it changes. */
static void arm_piece(Cpu *c, int side, uint32_t timer, GuestFunc flash, GuestFunc set_pose) {
    gaddr piece = ARG(0);
    gaddr owner = *W(piece + O_OWNER);
    *B(piece + 1) = 0;
    gaddr arm = owner + ARM;
    if (S8(arm + (uint32_t)side) != 0 && *W(owner + timer) != 0) {
        *W(owner + timer) = 0;
        int left = S8(piece + P_FLASH_TIME);
        if (left == 0) CALL2(flash, piece, owner);
        else *B(piece + P_FLASH_TIME) = (uint8_t)(left - 1);
    }
    if ((int32_t)*B(piece + 3) != S8(owner + F_CHARACTER)) { CALL1(f_08987D2C, piece); return; }
    gaddr frame = *W(owner + F_FRAME);
    uint32_t pose = ((uint32_t)*B(frame + 10) << 8) | *B(frame + 11);
    if (pose == 0) { *H(piece + P_POSE) = 0; return; }
    uint32_t want = *H(ARM_POSES + pose * 4 + (side ? 0 : 2));
    CALL2(f_08987D68, piece, owner);
    if (S8(arm + (uint32_t)side) != 0) *B(piece + 1) = 1;
    if (*H(piece + P_POSE) != want) CALL2(set_pose, piece, want);
}
SFA_FUNC(08987AB0, arm_piece_1) { arm_piece(c, 1, 820, f_08987BCC, f_08987D8C); }
SFA_FUNC(08987E88, arm_piece_0) { arm_piece(c, 0, 824, f_08987FA4, f_089880E4); }

/* An arm piece starts: its flash time, the owner's +24, character and +12 to +14, no pose, then the
   pose cleared and its first frame. */
static void arm_start(Cpu *c, uint32_t time, GuestFunc set_pose, GuestFunc frame) {
    gaddr piece = ARG(0);
    gaddr owner = *W(piece + O_OWNER);
    *B(piece + O_STATE) = (uint8_t)(*B(piece + O_STATE) + 1);
    *B(piece + P_FLASH_TIME) = (uint8_t)time;
    *H(piece + 24) = *H(owner + 24);
    *B(piece + 3) = (uint8_t)S8(owner + F_CHARACTER);
    *B(piece + 12) = (uint8_t)S8(owner + 12);
    *B(piece + 13) = *B(owner + 13);
    *B(piece + 14) = *B(owner + 14);
    *H(piece + P_POSE) = 0;
    *W(piece + 0x60) = 0;
    CALL2(set_pose, piece, 0);
    CALL1(frame, piece);
}
SFA_FUNC(08987A30, arm_start_1) { arm_start(c, 8, f_08987D8C, f_08987AB0); }
SFA_FUNC(08987E08, arm_start_0) { arm_start(c, 0x20, f_089880E4, f_08987E88); }

void rt_call_indirect(Cpu *c, uint32_t addr);

#define STEPS_1A  0x08A3D2C8u   /* the steps of the objects of kind 0x1A, by their +128 */

/* (object): an object of kind 0x1A takes its step from STEPS_1A by its +128. The step and the table
   are left in a1 and a2, as the PSP code leaves them. */
SFA_FUNC(088D1564, object_1a_step) {
    uint32_t step = *W(STEPS_1A + ((uint32_t)*B(ARG(0) + 128) << 2));
    ARG(1) = step; ARG(2) = STEPS_1A;
    rt_call_indirect(c, step);
}

/* ---- sparks, levels and flashes set up from an owner --------------------------------------- */

void f_088D3724(Cpu *c);   /* (object, x, y, kind, 0xFF; t1 = absolute): a spark */
void f_089B3AF8(Cpu *c); void f_08905070(Cpu *c); void f_089A20D8(Cpu *c);
void f_0887CB3C(Cpu *c);   /* (1) */
void f_0887D348(Cpu *c);   /* (object, fighter, 0x01030000): the gauge's pieces set */

#define BACKGROUND_X  (0x092E88A0u + 18)   /* s16: the background's x */

/* (object, x, y, kind, absolute): a spark of that kind. */
static void spark(Cpu *c, gaddr object, int32_t x, int32_t y, uint32_t kind, uint32_t absolute) {
    c->r[9] = absolute;
    CALL5(f_088D3724, object, (uint32_t)x, (uint32_t)y, kind, 0xFF);
}

/* (object, x, y): a kind-0xB spark at that offset from it. */
SFA_FUNC(088D3968, spark_b_at) { spark(c, ARG(0), (int16_t)ARG(1), (int16_t)ARG(2), 0xB, 0); }

/* (object, -, dy): a kind-6 spark at the background's x (0x180 on for the object's +11) and its own y
   + dy. */
SFA_FUNC(088D39D0, spark_6_at_edge) {
    gaddr object = ARG(0);
    int32_t dy = (int16_t)ARG(2);
    int32_t x = S16(BACKGROUND_X);
    if (*B(object + O_FACING) != 0) x = (int16_t)(x + 0x180);
    spark(c, object, x, (int16_t)(dy + S16(object + O_Y + 2)), 6, 1);
}

/* (effect): when its owner's +76 is set, the next step, on for 0x78 frames (+82), and 0x089B3AF8. */
SFA_FUNC(089B3AB8, effect_on_owner_start) {
    gaddr effect = ARG(0);
    if (S8(*W(effect + O_OWNER) + 76) == 0) return;
    *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
    *B(effect + 82) = 0x78;
    f_089B3AF8(c);
}

/* (effect, owner): state 1, the owner's +12 .. +14, +24 and character (as +7), +78 cleared, then its
   level step (0x08905070). */
SFA_FUNC(08905024, effect_level_start_6) {
    gaddr effect = ARG(0), owner = ARG(1);
    *B(effect + O_STATE) = 1;
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 7) = (uint8_t)S8(owner + F_CHARACTER);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + 78) = 0;
    *B(effect + 14) = *B(owner + 14);
    f_08905070(c);
}

/* (effect, owner): the next state, the owner's +12 .. +14, +24, character (as +3), id (as the colour)
   and what it follows, +78 cleared, then its level step (0x089A20D8). */
SFA_FUNC(089A2070, effect_level_start_4) {
    gaddr effect = ARG(0), owner = ARG(1);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 3) = (uint8_t)S8(owner + F_CHARACTER);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + 78) = 0;
    *B(effect + 14) = *B(owner + 14);
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    f_089A20D8(c);
}

/* (object): its fighter (+92) flashes (+572 = 1); when 0x0887CB3C (1) agrees, +656 = 4 and the gauge's
   pieces are set. */
SFA_FUNC(0887CD7C, gauge_flash) {
    gaddr object = ARG(0), fighter = *W(object + 92);
    *B(fighter + 572) = 1;
    if (CALL1(f_0887CB3C, 1) != 0) {
        *B(fighter + 656) = 4;
        CALL3(f_0887D348, object, fighter, 0x01030000u);
    } else ARG(0) = 4;
}

/* ---- pieces that step by their kind, and one that wanders ------------------------------------ */

void f_088D04EC(Cpu *c); void f_088D067C(Cpu *c); void f_088D07AC(Cpu *c);
void f_0880AEA8(Cpu *c);   /* (2, list, 0, 3, 1): the palettes */
void f_08821368(Cpu *c);   /* (): a random number */
void f_0884FB5C(Cpu *c);   /* (object): turned round */
void f_0884FBB0(Cpu *c);   /* (object): a new wait */
void f_0884FACC(Cpu *c);   /* (object, n) */

#define O_KIND         3
#define O_PLACE        120           /* a word, 16.16 */
#define O_WAIT         130           /* s16 */

/* A random number, the other argument registers left as they are. */
static uint32_t random_number(Cpu *c) { f_08821368(c); return c->r[2]; }

/* (object): its kind's step (+3: 0x088D04EC, 0x088D067C, 0x088D07AC), then the palettes
   (0x0880AEA8: 2, 0x08ACCCB4, 0, 3, 1). */
SFA_FUNC(088D0474, kind_step_then_draw) {
    uint32_t kind = *B(ARG(0) + O_KIND);
    ARG(1) = 2; ARG(2) = 1; ARG(3) = kind;
    if (kind == 0) f_088D04EC(c);
    else if (kind == 1) f_088D067C(c);
    else if (kind == 2) f_088D07AC(c);
    CALL5(f_0880AEA8, 2, 0x08ACCCB4u, 0, 3, 1);
}

/* (object): wanders across: while its wait runs it only counts down; else its place moves by its speed:
   at 0xD0, one time in eight, it takes a new wait; past 480 it turns round and takes a new wait. Then
   0x0884FACC (13). */
SFA_FUNC(0884FA10, wander_across) {
    gaddr object = ARG(0);
    int32_t wait = S16(object + O_WAIT);
    if (wait != 0) *H(object + O_WAIT) = (uint16_t)(wait - 1);
    else {
        uint32_t at = *W(object + O_PLACE) + *W(object + O_SPEED_X);
        *W(object + O_PLACE) = at;
        uint32_t x = (at >> 16) & 0xFFFF;
        int rest = x == 0xD0 && (random_number(c) & 7) == 0;
        if (!rest && (int32_t)x >= 481) {
            uint32_t v = *W(object + O_SPEED_X);
            ARG(1) = 0 - v;
            *W(object + O_SPEED_X) = 0 - v;
            ARG(0) = object; f_0884FB5C(c);
            rest = 1;
        }
        if (rest) { ARG(0) = object; f_0884FBB0(c); }
    }
    ARG(0) = object; ARG(1) = 0xD; f_0884FACC(c);
}

/* ---- effects that play, step and copy their owner -------------------------------------------- */

void f_08876998(Cpu *c);   /* (object) */
void f_0887684C(Cpu *c);   /* (effect, 3): its first frame */
void f_088768F0(Cpu *c);   /* (effect): its animation on */
void f_08821384(Cpu *c);   /* (effect) */

#define BATTLE         0x092E1228u
#define B_HALTED       37            /* s8 */
#define B_HALTED_2     78            /* s8 */
#define O_PICTURES     128           /* a word: its picture list */
#define PICTURES_A     0x08A6455Cu   /* by +348 */
#define PICTURES_B     0x08A6457Cu   /* by 4 x +346 + +112, with +347 set */
#define EFFECT_STEPS   0x08A70B3Cu   /* 0x0893A514's steps by +6 */
#define EFFECT_SETUPS  0x08A70BA8u   /* 0x0893AA44's set-ups by kind */

static int fight_halted(void) { return (S8(BATTLE + B_HALTED) | S8(BATTLE + B_HALTED_2)) != 0; }

/* (object): its picture list from PICTURES_A by +348, or with +347 set from PICTURES_B by
   4 x +346 + +112; then 0x08876998. */
SFA_FUNC(0891CCEC, object_pictures_by) {
    gaddr object = ARG(0);
    if (S8(object + 347) == 0) *W(object + O_PICTURES) = *W(PICTURES_A + ((uint32_t)(int32_t)S8(object + 348) << 2));
    else *W(object + O_PICTURES) = *W(PICTURES_B + ((((uint32_t)(int32_t)S8(object + 346) << 2) + (uint32_t)(int32_t)S16(object + 112)) << 2));
    f_08876998(c);
}

/* (effect): the first frame (0x0887684C, 3); later the next state once the animation ends, its
   animation on; drawn. */
SFA_FUNC(08923A44, effect_play_once) {
    gaddr effect = ARG(0);
    if (*B(effect + O_STATE + 3) == 0) {
        *B(effect + O_STATE + 3) = 1;
        ARG(1) = 3; f_0887684C(c);
    } else {
        if (S8(effect + 75) < 0) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
        f_088768F0(c);
    }
    ARG(0) = effect; f_08821424(c);
}

/* (effect): unless the fight is halted its step by +6 (EFFECT_STEPS) and 0x08821384; then drawn. */
SFA_FUNC(0893A514, effect_step_b3c) {
    gaddr effect = ARG(0);
    if (!fight_halted()) {
        gaddr step = *W(EFFECT_STEPS + ((uint32_t)*B(effect + O_STATE + 2) << 2));
        ARG(1) = step;
        rt_call_indirect(c, step);
        ARG(0) = effect; f_08821384(c);
    }
    ARG(0) = effect; f_08821424(c);
}

/* (effect): the next state, its owner's +24, +12, +13, facing and +121 copied, then its set-up by kind
   (EFFECT_SETUPS). */
SFA_FUNC(0893AA44, effect_copy_owner) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    uint32_t kind = *B(effect + O_KIND);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *B(effect + 121) = (uint8_t)S8(owner + 121);
    gaddr setup = *W(EFFECT_SETUPS + (kind << 2));
    ARG(1) = setup; ARG(2) = kind << 2; ARG(3) = kind;
    rt_call_indirect(c, setup);
}
