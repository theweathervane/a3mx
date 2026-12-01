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
/* The same, with a0 as the PSP code leaves it. */
static uint32_t random_with_a0(Cpu *c, uint32_t a0) { ARG(0) = a0; return random_number(c); }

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

/* ---- effects placed by their timer or at their owner ------------------------------------------ */

void f_0887E664(Cpu *c);   /* (owner, 0, n, kind): an effect of list 5 */
void f_0887FBE8(Cpu *c);   /* (effect): placed by its timer */
void f_088804E0(Cpu *c);   /* (effect, owner): placed at its owner */
void f_0888038C(Cpu *c);   /* (effect) */
void f_0882324C(Cpu *c);   /* (effect): gone */

#define O_TIMER        82
#define O_PICTURE_NO   84            /* u16 */

/* (owner): two effects of list 5 (kinds 0x1E and 0x1F). */
SFA_FUNC(0887E560, effects_make_two_5) {
    gaddr owner = ARG(0);
    ARG(0) = owner; ARG(1) = 0; ARG(2) = 1; ARG(3) = 0x1E; f_0887E664(c);
    ARG(0) = owner; ARG(1) = 0; ARG(2) = 2; ARG(3) = 0x1F; f_0887E664(c);
}

/* (effect): the next step, its timer at 5, placed by the timer and animated. */
SFA_FUNC(0887F75C, effect_timer_start) {
    gaddr effect = ARG(0);
    *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
    *B(effect + O_TIMER) = 5;
    f_0887FBE8(c);
    ARG(0) = effect; f_088219B0(c);
}

/* (effect): the next state (step cleared) once its animation ends; until then placed by its timer and
   animated. */
SFA_FUNC(0887F894, effect_timer_run) {
    gaddr effect = ARG(0);
    if (S8(effect + 75) < 0) {
        *B(effect + O_STATE + 1) = 0;
        *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
        return;
    }
    f_0887FBE8(c);
    ARG(0) = effect; f_088219B0(c);
}

/* (effect): state 1, +24 = 7, colour 5, placed at its owner, then 0x0888038C. */
SFA_FUNC(08880340, effect_place_start) {
    gaddr effect = ARG(0);
    *B(effect + O_STATE) = 1; *H(effect + 24) = 7; *H(effect + O_COLOUR) = 5;
    ARG(1) = *W(effect + O_OWNER); f_088804E0(c);
    ARG(0) = effect; f_0888038C(c);
}

/* (effect): gone once its owner is; else shown at the owner's place and facing, with its picture
   number the owner's (its +28's +4) less 0x2B3. */
SFA_FUNC(089CCF94, effect_on_owner_place) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    if (*B(owner) == 0) { f_0882324C(c); return; }
    *B(effect + 1) = 1;
    *H(effect + 24) = *H(owner + 24);
    *W(effect + O_X) = *W(owner + O_X);
    *W(effect + O_Y) = *W(owner + O_Y);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    gaddr picture = *W(owner + 28);
    if (picture != 0) *H(effect + O_PICTURE_NO) = (uint16_t)(*H(picture + 4) - 0x2B3);
}

/* ---- effects that play once, mark a fighter, flicker and throw sparks ------------------------- */

void f_089BE714(Cpu *c);   /* (marker) */
void f_088585B0(Cpu *c);   /* (light) */
void f_088215C4(Cpu *c);   /* (light): drawn */

#define BATTLE_OVER    7             /* BATTLE + 7, s8: the fight is over */

/* (effect): the first frame (0x0887684C: 7 with +347 set, else 6) and drawn; later, unless the fight is
   halted, the next state once its animation ends and its animation on; drawn. */
SFA_FUNC(0899D590, effect_play_6_7) {
    gaddr effect = ARG(0);
    if (*B(effect + O_STATE + 2) == 0) {
        *B(effect + O_STATE + 2) = 1;
        ARG(1) = S8(effect + 347) != 0 ? 7 : 6; f_0887684C(c);
    } else if (!fight_halted()) {
        if (S8(effect + 75) < 0) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
        f_088768F0(c);
    }
    ARG(0) = effect; f_08821424(c);
}

/* (marker): the next state, +78 cleared, 0x089BE714, then its fighter's place, +24, +12, +13, id (as
   the colour) and what it follows; facing cleared, +140 = -1, +170 / +171 = 1. */
SFA_FUNC(089BE41C, marker_start_10) {
    gaddr marker = ARG(0), fighter = *W(marker + O_OWNER);
    *B(marker + O_STATE) = (uint8_t)(*B(marker + O_STATE) + 1);
    *B(marker + 78) = 0;
    f_089BE714(c);
    *W(marker + O_X) = *W(fighter + O_X);
    *W(marker + O_Y) = *W(fighter + O_Y);
    *B(marker + 140) = 0xFF;
    *H(marker + 24) = *H(fighter + 24);
    *B(marker + 12) = (uint8_t)S8(fighter + 12);
    *B(marker + O_FACING) = 0;
    *B(marker + 13) = *B(fighter + 13);
    *H(marker + O_COLOUR) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(marker + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
    *B(marker + 170) = 1; *B(marker + O_171) = 1;
}

/* (light, fighter): every 4 frames (+140) its shade (+127) flips between two. With the fight over it
   settles at 0x15 and goes to step 3; with the fighter's +769 clear it settles, 0x088585B0, the next
   step and +139 = 0x3C. Drawn. */
SFA_FUNC(08858158, light_flicker) {
    gaddr light = ARG(0), fighter = ARG(1);
    int8_t t = (int8_t)(S8(light + 140) - 1);
    *B(light + 140) = (uint8_t)t;
    if (t < 0) {
        *B(light + 140) = 3;
        *B(light + 127) = (uint8_t)(S8(light + 127) ^ 3);
    }
    if (S8(BATTLE + BATTLE_OVER) != 0) {
        *B(light + O_STATE + 3) = 3; *B(light + 127) = 0x15; *B(light + 119) = 0x15;
    } else if (S8(fighter + 769) == 0) {
        *B(light + 127) = 0x15; *B(light + 119) = 0x15;
        ARG(0) = light; f_088585B0(c);
        *B(light + O_STATE + 3) = (uint8_t)(*B(light + O_STATE + 3) + 1);
        *B(light + 139) = 0x3C;
    }
    ARG(0) = light; f_088215C4(c);
}

/* (effect): a spark of list 0x1D at it with its +9, facing, +14 and +24: 0x5C - 0x6B ahead and 0 - 15
   lower at random, colour 5. */
SFA_FUNC(0890D498, effect_spark_1d) {
    gaddr effect = ARG(0);
    ARG(0) = 0x1D; ARG(1) = 0; f_08822EAC(c);
    gaddr spark = c->r[2];
    if (spark == 0) return;
    *B(spark + 1) = 0;
    *B(spark + 14) = *B(effect + 14);
    *H(spark + 24) = *H(effect + 24);
    *B(spark + O_9) = *B(effect + O_9);
    *H(spark + O_X + 2) = (uint16_t)S16(effect + O_X + 2);
    *H(spark + O_Y + 2) = (uint16_t)S16(effect + O_Y + 2);
    uint32_t ahead = (random_number(c) & 0xF) + 0x5C;
    uint32_t facing = *B(effect + O_FACING);
    *B(spark + O_FACING) = (uint8_t)facing;
    int32_t d = facing == 0 ? -(int32_t)ahead : (int32_t)ahead;
    int32_t y = S16(spark + O_Y + 2);
    *H(spark + O_X + 2) = (uint16_t)(S16(spark + O_X + 2) + d);
    *H(spark + O_Y + 2) = (uint16_t)(y + (int32_t)(random_number(c) & 0xF));
    *H(spark + O_COLOUR) = 5;
}

/* ---- effects that bounce, are made at a fighter, or end on a timer --------------------------- */

void f_08981AE4(Cpu *c); void f_08924498(Cpu *c);
void f_08971D6C(Cpu *c);   /* (effect): moved */

#define GAME           0x08E75910u
#define G_FRAME        59            /* s8: bit 0 flips each frame */
#define O_FIGHTER      92
#define O_LEVEL        73
#define O_38           38            /* s16 */
#define EFFECT_SETUPS_2 0x08A66F0Cu  /* 0x089242F4's set-ups by kind */

/* (effect): 0x08981AE4; below its fighter's floor it bounces there (the next step, 2.0 up slowing by
   0x4000); animated, and on alternate frames once more and drawn. */
SFA_FUNC(089811B4, effect_bounce_on_floor) {
    gaddr effect = ARG(0), fighter = *W(effect + O_FIGHTER);
    f_08981AE4(c);
    if (S16(effect + O_Y + 2) < S16(fighter + O_FLOOR)) {
        *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
        *W(effect + O_Y) = (uint32_t)(int32_t)S16(fighter + O_FLOOR) << 16;
        *W(effect + O_SPEED_Y) = 0x20000;
        *W(effect + O_BRAKE_Y) = 0xFFFFC000u;
    }
    ARG(0) = effect; f_088219B0(c);
    if (S8(GAME + G_FRAME) & 1) {
        ARG(0) = effect; f_088219B0(c);
        ARG(0) = effect; f_088215C4(c);
    }
}

/* (fighter, level): an effect of list 0x83 for its character, at that level, shown, with the fighter's
   +12 .. +15, +24, colour, what it follows and +38, its owner the fighter. */
SFA_FUNC(089A8A18, effect_make_83) {
    gaddr fighter = ARG(0);
    uint32_t level = (uint32_t)(int32_t)(int8_t)ARG(1);
    ARG(0) = 0x83; ARG(1) = (uint32_t)S8(fighter + F_CHARACTER) & 0xFF; f_08822EAC(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *B(effect + O_LEVEL) = (uint8_t)level;
    *W(effect + O_OWNER) = fighter;
    *B(effect + 12) = (uint8_t)S8(fighter + 12);
    *B(effect + 13) = *B(fighter + 13);
    *B(effect + 14) = *B(fighter + 14);
    *B(effect + 72) = 1;
    *H(effect + 24) = *H(fighter + 24);
    *H(effect + O_COLOUR) = *H(fighter + O_COLOUR);
    *W(effect + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
    *H(effect + O_38) = (uint16_t)S16(fighter + O_38);
    *B(effect + 15) = *B(fighter + 15);
}

/* (effect): unless the fight is halted: the first frame its timer at 2 and its animation on; later the
   timer counts down and at 0 it starts again (+0 = 1, state 1 / 0 / 0 / 0). Drawn. */
SFA_FUNC(08876520, effect_timed_restart) {
    gaddr effect = ARG(0);
    if (!fight_halted()) {
        if (*B(effect + O_STATE + 2) == 0) {
            *B(effect + O_STATE + 2) = 1;
            *H(effect + O_TIMER) = 2;
            f_088768F0(c);
        } else {
            int16_t t = (int16_t)(S16(effect + O_TIMER) - 1);
            *H(effect + O_TIMER) = (uint16_t)t;
            if (t == 0) {
                *B(effect) = 1;
                *B(effect + O_STATE) = 1; *B(effect + O_STATE + 1) = 0;
                *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
            }
        }
    }
    ARG(0) = effect; f_08821424(c);
}

/* (effect): the next state, its owner's character (as its level), +24, +12 .. +14, facing, +38, x and
   floor (as y) taken, its set-up by kind (EFFECT_SETUPS_2), then 0x08924498. */
SFA_FUNC(089242F4, effect_from_owner_6f0c) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + O_LEVEL) = (uint8_t)S8(owner + F_CHARACTER);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + 14) = *B(owner + 14);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_38) = (uint16_t)S16(owner + O_38);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_FLOOR);
    gaddr setup = *W(EFFECT_SETUPS_2 + ((uint32_t)*B(effect + O_KIND) << 2));
    ARG(1) = setup;
    rt_call_indirect(c, setup);
    ARG(0) = effect; f_08924498(c);
}

/* (effect): its life counts down (state 2 when it runs out); else moved, and on reaching its floor it
   bounces (the next step, on the floor, its rise halved and turned); animated and drawn. */
SFA_FUNC(08970B68, effect_bounce_life) {
    gaddr effect = ARG(0);
    int8_t life = (int8_t)(S8(effect + O_TIMER) - 1);
    *B(effect + O_TIMER) = (uint8_t)life;
    if (life < 0) { *B(effect + O_STATE) = 2; return; }
    f_08971D6C(c);
    if ((int32_t)*H(effect + O_FLOOR) >= (int32_t)*H(effect + O_Y + 2)) {
        *H(effect + O_Y + 2) = *H(effect + O_FLOOR);
        *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
        *W(effect + O_SPEED_Y) = 0u - (uint32_t)((int32_t)*W(effect + O_SPEED_Y) >> 1);
    }
    ARG(0) = effect; f_088219B0(c);
    ARG(0) = effect; f_088215C4(c);
}

/* (fighter): an effect of list 0x43, type 3 (kind 4 with a choice made), 0x58 above it (0x10 less at
   strength 1; its level the strength less 1), facing its way, its owner the fighter. */
SFA_FUNC(089A26D8, effect_make_43_3) {
    gaddr fighter = ARG(0);
    ARG(0) = 0x43; ARG(1) = 3; f_08822EAC(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *B(effect + O_FACING) = *B(fighter + O_FACING);
    *H(effect + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
    *W(effect + O_OWNER) = fighter;
    *H(effect + O_Y + 2) = (uint16_t)S16(fighter + O_Y + 2);
    if (S8(fighter + 386) != 0) *B(effect + O_KIND) = 4;
    *H(effect + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)(S16(fighter + O_Y + 2) + 0x58);
    int8_t level = (int8_t)(S8(fighter + 194) - 1);
    *B(effect + O_LEVEL) = (uint8_t)level;
    if (level == 0) *H(effect + O_Y + 2) = (uint16_t)(S16(effect + O_Y + 2) - 0x10);
}

/* ---- effects that step by a table, chosen by their fighter or owner -------------------------- */

void f_0896F97C(Cpu *c); void f_0896F9BC(Cpu *c); void f_089885CC(Cpu *c);
void f_08822F54(Cpu *c);   /* (list, 0): an object made */

/* (object, table, by): its step from the table by its byte at +by; the step left in a1. */
static void step_from(Cpu *c, gaddr object, gaddr table, uint32_t by) {
    gaddr step = *W(table + ((uint32_t)*B(object + by) << 2));
    ARG(0) = object; ARG(1) = step;
    rt_call_indirect(c, step);
}
static int32_t fighter_character(gaddr object) { return S8(*W(object + O_FIGHTER) + F_CHARACTER); }

/* (effect): 0x0896F97C while +6 is clear, else 0x0896F9BC. */
SFA_FUNC(0896F940, effect_by_flag) {
    if (*B(ARG(0) + O_STATE + 2) == 0) f_0896F97C(c);
    else f_0896F9BC(c);
}

/* (effect): its step by +6, from 0x08A70640 when its fighter is character 0x27, else 0x08A70630. */
SFA_FUNC(089338D0, effect_step_char27) {
    gaddr effect = ARG(0);
    step_from(c, effect, fighter_character(effect) == 0x27 ? 0x08A70640u : 0x08A70630u, O_STATE + 2);
}

/* (effect): its step by +7, from 0x08AAA000 when its fighter is character 0xE, else 0x08AA9FF4. */
SFA_FUNC(089B8454, effect_step_char0e) {
    gaddr effect = ARG(0);
    step_from(c, effect, fighter_character(effect) == 0xE ? 0x08AAA000u : 0x08AA9FF4u, O_STATE + 3);
}

/* (effect): 0x089885CC unless its kind is its owner's character; then its step by +4 (0x08A94840) and
   drawn. */
SFA_FUNC(08988934, effect_step_owner) {
    gaddr effect = ARG(0);
    if ((uint32_t)*B(effect + O_KIND) != (uint32_t)(int32_t)S8(*W(effect + O_OWNER) + F_CHARACTER)) {
        f_089885CC(c);
        return;
    }
    step_from(c, effect, 0x08A94840u, O_STATE);
    ARG(0) = effect; f_08821424(c);
}

/* (owner, kind): an object of list 0x2F of this kind for the owner, with the owner's +139 and +14, the
   owner's +44 pointing at it, and in use (+0 = 1). */
SFA_FUNC(089BE80C, effect_make_2f) {
    gaddr owner = ARG(0);
    uint32_t kind = (uint32_t)(int32_t)(int8_t)ARG(1);
    ARG(0) = 0x2F; ARG(1) = 0; f_08822F54(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *B(effect + O_KIND) = (uint8_t)kind;
    *W(effect + O_OWNER) = owner;
    *B(effect + 139) = (uint8_t)S8(owner + 139);
    *B(effect + 14) = *B(owner + 14);
    *W(owner + 44) = effect;
    *B(effect) = 1;
}

/* (effect): its step by +7 from 0x08AA7000 for a fighter of character 0x10, 0x08AA7014 for 0xB, else
   0x08AA6FF4. */
SFA_FUNC(089B43C4, effect_step_char10_0b) {
    gaddr effect = ARG(0);
    int32_t who = fighter_character(effect);
    step_from(c, effect, who == 0x10 ? 0x08AA7000u : who == 0xB ? 0x08AA7014u : 0x08AA6FF4u, O_STATE + 3);
}

void f_0891E914(Cpu *c);   /* (effect, 2) */

#define LAUNCH_ROWS    0x08A648E4u   /* 16 bytes by kind: x and y steps, x and y slowing */

/* (effect): launched: +9 = 2, +92 / +93 = 2 / 0, its steps from LAUNCH_ROWS by kind (x turned when it
   faces left), then 0x0891E914 (2). */
SFA_FUNC(0891DFE0, effect_launch_row) {
    gaddr effect = ARG(0);
    *B(effect + O_9) = 2;
    *B(effect + 0x5C) = 2; *B(effect + 0x5D) = 0;
    gaddr row = LAUNCH_ROWS + ((uint32_t)*B(effect + O_KIND) << 4);
    *W(effect + O_SPEED_X) = *W(row);
    *W(effect + O_SPEED_Y) = *W(row + 4);
    *W(effect + O_BRAKE_X) = *W(row + 8);
    *W(effect + O_BRAKE_Y) = *W(row + 12);
    if (*B(effect + O_FACING) == 0) {
        *W(effect + O_SPEED_X) = 0u - *W(effect + O_SPEED_X);
        *W(effect + O_BRAKE_X) = 0u - *W(effect + O_BRAKE_X);
    }
    ARG(1) = 2; f_0891E914(c);
}

/* (effect): flies by its steps (falling by its y slowing) for its timer's frames, then the next state;
   in its last 17 frames drawn on even ones only. */
SFA_FUNC(08941BF0, effect_flight) {
    gaddr effect = ARG(0);
    *W(effect + O_X) = *W(effect + O_X) + *W(effect + O_SPEED_X);
    uint32_t dy = *W(effect + O_SPEED_Y);
    *W(effect + O_Y) = *W(effect + O_Y) + dy;
    *W(effect + O_SPEED_Y) = dy + *W(effect + O_BRAKE_Y);
    int16_t t = (int16_t)(S16(effect + O_TIMER) - 1);
    *H(effect + O_TIMER) = (uint16_t)t;
    if (t == 0) { *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); return; }
    uint32_t left = (uint32_t)t & 0xFFFF;
    if (left >= 18 || (left & 1) == 0) f_08821424(c);
}

/* ---- effects set up from their owner and their tables ----------------------------------------- */

void f_0882196C(Cpu *c);   /* (object, animation) */
void f_0894113C(Cpu *c); void f_08940FA8(Cpu *c);

#define O_TABLES_128   128
#define O_TABLES_200   200
#define O_TABLES_352   352
#define O_TABLES_356   356
#define O_LIST_346     346           /* s8: its first frame's list */
#define ANIMS_B458     0x08A5B458u   /* +32: the animations by kind */
#define BLINK_STEPS    0x08A64530u   /* 0x0891C6F4's steps by +5 */
#define SETUPS_28B4    0x08A928B4u   /* 0x08980CDC's set-ups by kind */

/* (effect): state 1, +9 = 3, +78 and the timer cleared, its owner's +11 .. +14, +24, colour and what it
   follows taken, its animation by kind and drawn. */
SFA_FUNC(08917B44, effect_from_owner_b458) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = 1; *B(effect + O_9) = 3;
    *B(effect + 14) = *B(owner + 14);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_TIMER) = 0;
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 78) = 0;
    *H(effect + O_COLOUR) = *H(owner + O_COLOUR);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    ARG(1) = *W(ANIMS_B458 + ((uint32_t)*B(effect + O_KIND) << 2) + 32); f_0882196C(c);
    ARG(0) = effect; f_088215C4(c);
}

/* (effect): every 6 frames (+0x6C) its owner's +12 / +13 again, and on alternate times (+0x6D) one
   palette on with +12 = -1; then its step by +5 (BLINK_STEPS). */
SFA_FUNC(0891C6F4, effect_blink_owner) {
    gaddr effect = ARG(0), timer = effect + 0x6C, owner = *W(effect + O_OWNER);
    int8_t t = (int8_t)(S8(timer) - 1);
    *B(timer) = (uint8_t)t;
    if (t < 0) {
        *B(timer) = 5;
        *B(effect + 12) = (uint8_t)S8(owner + 12);
        *B(effect + 13) = *B(owner + 13);
        *B(timer + 1) = (uint8_t)(*B(timer + 1) ^ 1);
        if (*B(timer + 1) & 1) {
            *B(effect + 12) = 0xFF;
            *B(effect + 13) = (uint8_t)(*B(effect + 13) + 1);
        }
    }
    gaddr step = *W(BLINK_STEPS + ((uint32_t)*B(effect + O_STATE + 1) << 2));
    ARG(1) = step;
    rt_call_indirect(c, step);
}

/* (effect): the next state, +9 cleared, its four tables set, 0x08876998, +73 cleared, 0x0894113C,
   +344 = -1, its first frame (0x0887684C by +346) and 0x08940FA8. */
SFA_FUNC(08940F0C, effect_tables_set_2) {
    gaddr effect = ARG(0);
    *B(effect + O_9) = 0;
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *W(effect + O_TABLES_352) = 0x08A734E4u;
    *W(effect + O_TABLES_356) = 0x08A73564u;
    *W(effect + O_TABLES_128) = 0x08A71128u;
    *W(effect + O_TABLES_200) = 0x08A70F4Cu;
    f_08876998(c);
    *B(effect + O_LEVEL) = 0;
    ARG(0) = effect; f_0894113C(c);
    *B(effect + 344) = 0xFF;
    ARG(0) = effect; ARG(1) = (uint32_t)(int32_t)S8(effect + O_LIST_346) & 0xFFFF; f_0887684C(c);
    ARG(0) = effect; f_08940FA8(c);
}

/* (effect): state 1, +9 and the colour cleared, +344 = -1, +24 its owner's, its four tables set,
   0x08876998, +73 and +112 cleared and its first frame (0x0887684C by +346). */
SFA_FUNC(08947DB0, effect_tables_set_3) {
    gaddr effect = ARG(0);
    *B(effect + O_STATE) = 1; *B(effect + O_9) = 0;
    *B(effect + 344) = 0xFF;
    *H(effect + O_COLOUR) = 0;
    *H(effect + 24) = *H(*W(effect + O_OWNER) + 24);
    *W(effect + O_TABLES_352) = 0x08A749CCu;
    *W(effect + O_TABLES_356) = 0x08A749D8u;
    *W(effect + O_TABLES_128) = 0x08A74A60u;
    *W(effect + O_TABLES_200) = 0x08A74A10u;
    f_08876998(c);
    *B(effect + O_LEVEL) = 0;
    *H(effect + 112) = 0;
    ARG(0) = effect; ARG(1) = (uint32_t)(int32_t)S8(effect + O_LIST_346) & 0xFFFF; f_0887684C(c);
}

/* (effect): the next state, +9 = +72 = 1, its owner's character (as +127), +24, +12 .. +14, facing,
   +38, x and y taken, then its set-up by kind (SETUPS_28B4). */
SFA_FUNC(08980CDC, effect_from_owner_28b4) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 72) = 1; *B(effect + O_9) = 1;
    *B(effect + 127) = (uint8_t)S8(owner + F_CHARACTER);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + 14) = *B(owner + 14);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    uint32_t kind = *B(effect + O_KIND);
    *H(effect + O_38) = (uint16_t)S16(owner + O_38);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    gaddr setup = *W(SETUPS_28B4 + (kind << 2));
    ARG(1) = setup; ARG(2) = kind << 2; ARG(3) = kind;
    rt_call_indirect(c, setup);
}

void f_089C47B0(Cpu *c);   /* (effect, 8) */

/* (effect): the next state, +9 and +12 and the timer cleared, its owner's +14, +24, facing, x and y
   taken (x also at +0x62), colour 5, then animation 0xF of the effects' table. */
SFA_FUNC(089B387C, effect_from_owner_df88) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + O_9) = 0;
    *B(effect + 14) = *B(owner + 14);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 12) = 0;
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *H(effect + 0x62) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_TIMER) = 0;
    *H(effect + O_COLOUR) = 5;
    ARG(1) = 0xF; ARG(2) = 5; ARG(3) = effect + 0x60; f_0887DF88(c);
}

/* (effect): the next state, +1 and the step cleared, 0x089C47B0 (8), +140 = 1, colour 5, +12 / +13
   cleared and its owner's +24 and facing taken. */
SFA_FUNC(089C4398, effect_from_owner_47b0) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + O_STATE + 1) = 0; *B(effect + 1) = 0;
    ARG(1) = 8; f_089C47B0(c);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 140) = 1;
    *B(effect + 12) = 0; *B(effect + 13) = 0;
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_COLOUR) = 5;
}

/* (effect): the first frame lets its owner's +228 go and plays 0x0887684C (3); later state 3 once its
   animation ends, its animation on; drawn. */
SFA_FUNC(088F5A68, effect_play_then_3) {
    gaddr effect = ARG(0);
    if (*B(effect + O_STATE + 1) == 0) {
        *B(effect + O_STATE + 1) = 1;
        *W(*W(effect + O_OWNER) + 228) = 0;
        ARG(1) = 3; f_0887684C(c);
    } else {
        if (S8(effect + 75) < 0) {
            *B(effect + O_STATE) = 3; *B(effect + O_STATE + 1) = 0;
            *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
        }
        f_088768F0(c);
    }
    ARG(0) = effect; f_08821424(c);
}

/* (object): launched: +9 = 1, its timer at 0x10, 12.0 back slowing by 0xC000 and 0x60 up by 0x60 (x
   turned with its facing), 0x60 moved its way, then 0x0891E914 (0xD). */
SFA_FUNC(0891E1D0, object_launch) {
    gaddr object = ARG(0);
    *B(object + O_9) = 1;
    *H(object + O_TIMER) = 0x10;
    *W(object + O_SPEED_X) = 0xFFF40000u;
    *W(object + O_BRAKE_X) = 0xC000;
    *W(object + O_BRAKE_Y) = 0x60;
    *W(object + O_SPEED_Y) = 0x60;
    int32_t dx = 0x60;
    if (*B(object + O_FACING) != 0) {
        *W(object + O_SPEED_X) = 0u - *W(object + O_SPEED_X);
        *W(object + O_BRAKE_X) = 0u - *W(object + O_BRAKE_X);
        dx = -0x60;
    }
    *H(object + O_X + 2) = (uint16_t)(S16(object + O_X + 2) + dx);
    ARG(1) = 0xD; f_0891E914(c);
}

/* ---- an object facing against its owner, and one that attaches to a fighter ------------------- */

void f_0888077C(Cpu *c);   /* (object): its step by +78 */
void f_0898155C(Cpu *c);   /* (object, fighter): whether it picks this fighter */
void f_0898147C(Cpu *c);   /* (object, fighter): attached to it */
void f_089814CC(Cpu *c);   /* (object): none picked */

#define B_LAYOUT       56            /* BATTLE + 56, s16: the line-up; 0 with no partners */
#define FIGHTERS_4     ((const gaddr[4]){ 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x092E4C68u })

/* (object): shown in state 1 (+72, +9), colour 5, +12 cleared, facing against its owner, and straight
   into its step by +78. */
SFA_FUNC(08880738, object_880738_start) {
    gaddr object = ARG(0);
    *B(object + 72) = 1; *B(object + O_9) = 1; *B(object + O_STATE) = 1;
    *H(object + O_COLOUR) = 5;
    gaddr owner = *W(object + O_OWNER);
    *B(object + 12) = 0;
    uint8_t facing = *B(owner + O_FACING) ^ 1;
    ARG(1) = facing; ARG(2) = 5;
    *B(object + O_FACING) = facing;
    f_0888077C(c);
}

/* (object): attached to the first fighter it picks: fighters 1 and 2, and with partners 3 and 4; with
   none, 0x089814CC. */
SFA_FUNC(08981368, attach_first_match) {
    gaddr object = ARG(0);
    for (int i = 0; i < 4; i++) {
        if (i == 2 && S16(BATTLE + B_LAYOUT) == 0) break;
        ARG(0) = object; ARG(1) = FIGHTERS_4[i]; f_0898155C(c);
        if (c->r[2] != 0) { ARG(0) = object; ARG(1) = FIGHTERS_4[i]; f_0898147C(c); return; }
    }
    ARG(0) = object; f_089814CC(c);
}

void f_0890DAF4(Cpu *c);
void f_0887CA88(Cpu *c);   /* (effect) */
void f_0887CAF4(Cpu *c);   /* (effect, what 0x0887CA88 gave) */

#define SETUPS_84D0    0x08A584D0u   /* 0x0890D57C's set-ups by kind */
#define FRAME_ANIMS    0x08A6569Cu   /* 0x08924210's animations, by a frame's +10 */
#define STEPS_5FD4     0x08AB5FD4u   /* 0x089CB28C's steps by +4 */

/* (effect): the next state, its owner's +12, +13, x, y, +9 = 3, +14, +24, facing, floor, colour and
   what it follows taken, 0x0890DAF4, then its set-up by kind (SETUPS_84D0). */
SFA_FUNC(0890D57C, effect_from_owner_84d0) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(effect + O_9) = 3;
    *B(effect + 14) = *B(owner + 14);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_FLOOR) = (uint16_t)S16(owner + O_FLOOR);
    *H(effect + O_COLOUR) = *H(owner + O_COLOUR);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    f_0890DAF4(c);
    step_from(c, effect, SETUPS_84D0, O_KIND);
}

/* (effect): its palette for the frame: 0x0887CA88 / 0x0887CAF4, +12 / +13 from +0x71 / +0x70, then by
   its owner's current frame's +10 byte: with bit 7 an animation (FRAME_ANIMS by the low 7 bits), else
   +13 moved on by its kind. */
SFA_FUNC(08924210, effect_frame_palette) {
    gaddr effect = ARG(0);
    f_0887CA88(c);
    ARG(0) = effect; ARG(1) = c->r[2]; f_0887CAF4(c);
    *B(effect + 12) = *B(effect + 0x71);
    *B(effect + 13) = *B(effect + 0x70);
    gaddr owner = *W(effect + O_OWNER);
    uint32_t v = *B(*W(*W(owner + F_DATA) + 16) + 12u * *H(*W(effect + 28) + 8) + 10);
    if ((int8_t)v < 0) { ARG(0) = effect; ARG(1) = *W(FRAME_ANIMS + ((v & 0x7F) << 2)); f_0882196C(c); }
    else *B(effect + 13) = (uint8_t)(*B(effect + 13) + *B(effect + O_KIND));
}

/* (effect): gone once its +139 no longer matches its owner's; else +24 (the owner's, or with a kind
   the owner's opponent's), its colour the owner's side, what it follows the owner's, and unless the
   fight is halted its step by +4 (STEPS_5FD4). */
SFA_FUNC(089CB28C, effect_step_5fd4) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER), other = *W(owner + O_FIGHTER);
    if (S8(effect + 139) != S8(owner + 139)) { f_0882324C(c); return; }
    *H(effect + 24) = *B(effect + O_KIND) != 0 ? *H(other + 24) : *H(owner + 24);
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    if (S8(BATTLE + B_HALTED) != 0) return;
    gaddr step = *W(STEPS_5FD4 + ((uint32_t)*B(effect + O_STATE) << 2));
    ARG(1) = step;
    rt_call_indirect(c, step);
}

void f_08924210(Cpu *c);   /* (effect): its palette for the frame */
void f_08881F94(Cpu *c);   /* (object) */

#define O_DRIFT        0x334         /* s16: how far it has drifted, then (+2) how far it may */

/* (effect): the next state, +9 = 2, shown, its owner's +24, side (as the colour) and what it follows,
   then its palette for the frame. */
SFA_FUNC(089240F4, effect_from_owner_4210) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + O_9) = 2; *B(effect + 72) = 1;
    *H(effect + 24) = *H(owner + 24);
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    f_08924210(c);
}

/* (effect): the next state, its owner's character (as its kind), +24, +12 .. +14, place and facing,
   0x90 higher and 8 back, falling by 1.0, its colour and what it follows, and the animation
   0x08A92D68 names. */
SFA_FUNC(0898899C, effect_above_owner_2) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + O_KIND) = (uint8_t)S8(owner + F_CHARACTER);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + 14) = *B(owner + 14);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_Y + 2) = (uint16_t)(S16(effect + O_Y + 2) + 0x90);
    *H(effect + O_X + 2) = (uint16_t)(S16(effect + O_X + 2) + (*B(effect + O_FACING) != 0 ? -8 : 8));
    *W(effect + O_SPEED_Y) = 0xFFFF0000u;
    *H(effect + O_COLOUR) = *H(owner + O_COLOUR);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    ARG(1) = *W(0x08A92D68u); f_0882196C(c);
}

/* (object): while it has drifted less than it may, it drifts by its x step (itself slowed), the
   distance counted its way, and every 4th frame 0x08881F94; after that both steps are cleared. */
SFA_FUNC(089A04D8, object_drift) {
    gaddr object = ARG(0), drift = object + O_DRIFT;
    if (S16(drift) >= S16(drift + 2)) { *W(object + O_SPEED_X) = 0; *W(object + O_BRAKE_X) = 0; return; }
    uint32_t step = *W(object + O_SPEED_X);
    int32_t x0 = S16(object + O_X + 2);
    *W(object + O_X) = *W(object + O_X) + step;
    *W(object + O_SPEED_X) = step + *W(object + O_BRAKE_X);
    int32_t dx = (int16_t)(S16(object + O_X + 2) - x0);
    *H(drift) = (uint16_t)(*B(object + O_FACING) != 0 ? S16(drift) + dx : S16(drift) - dx);
    if ((S8(GAME + G_FRAME) & 3) == 0) f_08881F94(c);
}

void f_089CD05C(Cpu *c); void f_089CD120(Cpu *c);

/* (effect): its start (0x089B3AB8) while its step is 0, then its frame (0x089B3AF8). */
SFA_FUNC(089B3A7C, effect_on_owner_step) {
    if (*B(ARG(0) + O_STATE + 1) == 0) f_089B3AB8(c);
    else f_089B3AF8(c);
}

#define PALETTE_TIMER  0x09358BE0u

/* (animation): with the palette timer, its start (0x089CD05C) while its state is 0, then its step
   (0x089CD120). */
SFA_FUNC(089CD01C, palette_anim_frame) {
    gaddr anim = ARG(0);
    ARG(1) = PALETTE_TIMER;
    if (*B(anim + O_STATE) == 0) f_089CD05C(c);
    else f_089CD120(c);
}

void f_089CC74C(Cpu *c); void f_089CC7A4(Cpu *c); void f_089CC810(Cpu *c);

#define F_SHOTS_OUT    536
#define F_SHOT         228           /* the shot it has out */

/* (owner): 0x089CC810, 0x089CC74C and an effect of list 0x37 (0x089CC7A4). */
SFA_FUNC(089CC718, effects_make_three) {
    gaddr owner = ARG(0);
    f_089CC810(c);
    ARG(0) = owner; f_089CC74C(c);
    ARG(0) = owner; f_089CC7A4(c);
}

/* (owner, kind): an effect of list 0x35 of this kind for the owner, with its +139 and +14, +24 = 2, in
   use, and the owner's +44 pointing at it. */
SFA_FUNC(089CB1E8, effect_make_35) {
    gaddr owner = ARG(0);
    uint32_t kind = ARG(1) & 0xFF;
    ARG(0) = 0x35; ARG(1) = 0; f_08822F54(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *W(effect + O_OWNER) = owner;
    *B(effect + 139) = (uint8_t)S8(owner + 139);
    *H(effect + 24) = 2;
    *B(effect + O_KIND) = (uint8_t)kind;
    *B(effect) = 1;
    *W(owner + 44) = effect;
    *B(effect + 14) = *B(owner + 14);
}

/* (shot): it ends (the next state; its owner has one shot fewer out and lets it go) unless the owner is
   still in its move (special 9, state 1 / 0 / 8). */
SFA_FUNC(089CC4D4, effect_end_with_owner) {
    gaddr shot = ARG(0), owner = *W(shot + O_OWNER);
    if (S8(owner + 236) == 9 && *B(owner + 4) == 1 && *B(owner + 5) == 0 && *B(owner + 6) == 8) return;
    *B(shot + O_STATE + 1) = 0;
    *B(shot + O_STATE) = (uint8_t)(*B(shot + O_STATE) + 1);
    *B(owner + F_SHOTS_OUT) = (uint8_t)(*B(owner + F_SHOTS_OUT) - 1);
    if (*W(owner + F_SHOT) == shot) *W(owner + F_SHOT) = 0;
}

void f_089BE790(Cpu *c);   /* (marker) */
void f_088D31EC(Cpu *c);   /* (effect): moved */
void f_088D3B88(Cpu *c);   /* (effect) */
void f_088D3BEC(Cpu *c);   /* (effect): the other fighter in range */

/* (effect, owner): the next state, +9 = 1, at the owner's place, facing and +12 / +13, 0x8D higher and
   0x30 ahead, the animation 0x08A9D998 names, drawn. */
SFA_FUNC(089A8C38, effect_above_owner) {
    gaddr effect = ARG(0), owner = ARG(1);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + O_9) = 1;
    *B(effect + 13) = *B(owner + 13);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *W(effect + O_X) = *W(owner + O_X);
    *W(effect + O_Y) = *W(owner + O_Y);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_Y + 2) = (uint16_t)(S16(effect + O_Y + 2) + 0x8D);
    *H(effect + O_X + 2) = (uint16_t)(S16(effect + O_X + 2) + (*B(effect + O_FACING) != 0 ? 0x30 : -0x30));
    ARG(0) = effect; ARG(1) = *W(0x08A9D998u); f_0882196C(c);
    ARG(0) = effect; f_08821424(c);
}

/* (marker): the next state, +78 cleared, 0x089BE790, then its fighter's place, +24, +12, +13, id (as
   the colour) and what it follows; facing cleared, +140 / +170 / +171 = 1. */
SFA_FUNC(089BE4C8, marker_start_11) {
    gaddr marker = ARG(0), fighter = *W(marker + O_OWNER);
    *B(marker + O_STATE) = (uint8_t)(*B(marker + O_STATE) + 1);
    *B(marker + 78) = 0;
    f_089BE790(c);
    *W(marker + O_X) = *W(fighter + O_X);
    *W(marker + O_Y) = *W(fighter + O_Y);
    *B(marker + 140) = 1;
    *H(marker + 24) = *H(fighter + 24);
    *B(marker + 12) = (uint8_t)S8(fighter + 12);
    *B(marker + O_FACING) = 0;
    *B(marker + 13) = *B(fighter + 13);
    *H(marker + O_COLOUR) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *B(marker + 170) = 1;
    *W(marker + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
    *B(marker + O_171) = 1;
}

/* (effect): falling, it lands on its owner's floor (the next step, +74 = 1); then it slides by its x
   step until the other fighter is out of range (the next state). Then 0x088D3B88. */
SFA_FUNC(089C42BC, effect_land_slide) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    if (*B(effect + O_STATE + 1) == 0) {
        f_088D31EC(c);
        int32_t floor = S16(owner + O_FLOOR);
        if (floor >= S16(effect + O_Y + 2)) {
            *H(effect + O_Y + 2) = (uint16_t)floor;
            *H(effect + O_Y) = 0;
            *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
            *B(effect + 74) = 1;
        }
    } else {
        *W(effect + O_X) = *W(effect + O_X) + *W(effect + O_SPEED_X);
        ARG(0) = effect; f_088D3BEC(c);
        if (c->r[2] == 0) { *B(effect + O_STATE + 1) = 0; *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); }
    }
    ARG(0) = effect; f_088D3B88(c);
}

/* (effect): while its owner is in state 1 / 0 / 8 (its move): its palette (0x0887CA88 / 0x0887CAF4),
   its box (+296) the current frame's 12-byte row of +356, drawn; otherwise it ends (state 3). */
SFA_FUNC(0891D2A0, effect_follow_owner_move) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    int in_move = *B(owner + 4) == 1 && *B(owner + 5) == 0 && *B(owner + 6) == 8;
    if (!in_move) {
        *B(effect + O_STATE) = 3; *B(effect + O_STATE + 1) = 0;
        *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
        return;
    }
    f_0887CA88(c);
    ARG(0) = effect; ARG(1) = c->r[2]; f_0887CAF4(c);
    *W(effect + 296) = *W(effect + 356) + 12u * *H(*W(effect + 28) + 8);
    ARG(0) = effect; f_088215C4(c);
}

void f_088D3B64(Cpu *c);   /* (object, table, level) */

#define OFFSETS_C19C   0x08A9C19Cu   /* s16 x 16: random offsets */

/* (effect): once its animation ends: the first time (+7 = 1) with a level, 0x10 lower and the
   animation 0x08A9B2C8 names; else, and the second time, the next state. Until then animated and
   drawn. */
SFA_FUNC(089A2434, effect_two_stage_end_2) {
    gaddr effect = ARG(0);
    uint32_t again = *B(effect + O_STATE + 3);
    if (S8(effect + 75) >= 0) {
        f_088219B0(c);
        ARG(0) = effect; f_08821424(c);
    } else if (again != 0) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    else {
        *B(effect + O_STATE + 3) = 1;
        if (S8(effect + O_LEVEL) != 0) {
            *H(effect + O_Y + 2) = (uint16_t)(S16(effect + O_Y + 2) - 0x10);
            ARG(1) = *W(0x08A9B2B0u + 24); f_0882196C(c);
        } else *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    }
}

/* (owner): an effect of list 0x43, type 2, at its place and facing with it as owner, moved by two
   random offsets (OFFSETS_C19C), 0x48 higher. */
SFA_FUNC(089A2620, effect_scattered_43) {
    gaddr owner = ARG(0);
    ARG(0) = 0x43; ARG(1) = 2; f_08822EAC(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *W(effect + O_OWNER) = owner;
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    uint32_t x0 = (uint32_t)S16(owner + O_X + 2);
    uint32_t x = x0 + (uint32_t)S16(OFFSETS_C19C + 2 * (random_with_a0(c, (uint32_t)S16(owner + O_Y + 2)) & 15));
    *H(effect + O_X + 2) = (uint16_t)x;
    uint32_t y0 = (uint32_t)S16(owner + O_Y + 2);
    *H(effect + O_Y + 2) = (uint16_t)(y0 + (uint32_t)S16(OFFSETS_C19C + 2 * (random_with_a0(c, x) & 15)) + 0x48);
}

/* (object): follows its owner's level (its +296's +10): with none it is hidden (+78 cleared, the
   owner's opponent's +56 cleared); with one shown, and a new level is taken and set up (0x088D3B64 with
   0x08AA4010), +170 set under 7; an unchanged one 0x088D3B88 unless the owner's +141. */
SFA_FUNC(089B7B14, object_follow_level) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    uint32_t level = *B(*W(owner + 296) + 10);
    if (level == 0) {
        *B(object + 1) = 0; *B(object + 78) = 0;
        *W(*W(owner + O_FIGHTER) + 56) = 0;
        return;
    }
    *B(object + 1) = 1;
    level = *B(*W(owner + 296) + 10);
    if ((uint32_t)S8(object + 78) != level) {
        *B(object + 78) = (uint8_t)level;
        ARG(3) = 0x08AA4010u;
        ARG(0) = object; ARG(1) = 0x08AA4010u; ARG(2) = *B(*W(owner + 296) + 10); f_088D3B64(c);
        *B(object + 170) = S8(object + 78) < 7 ? 1 : 0;
    } else if (S8(owner + 141) == 0) { ARG(0) = object; f_088D3B88(c); }
}

/* (light, fighter): as 0x08858158, with both shades (+119 and +127) flipping. */
SFA_FUNC(0885835C, object_blink_countdown) {
    gaddr light = ARG(0), fighter = ARG(1);
    int8_t t = (int8_t)(S8(light + 140) - 1);
    *B(light + 140) = (uint8_t)t;
    if (t < 0) {
        *B(light + 140) = 3;
        *B(light + 119) = (uint8_t)(*B(light + 119) ^ 3);
        *B(light + 127) = (uint8_t)(S8(light + 127) ^ 3);
    }
    if (S8(BATTLE + BATTLE_OVER) != 0) {
        *B(light + O_STATE + 3) = 3; *B(light + 127) = 0x15; *B(light + 119) = 0x15;
    } else if (S8(fighter + 769) == 0) {
        *B(light + 127) = 0x15; *B(light + 119) = 0x15;
        ARG(0) = light; f_088585B0(c);
        *B(light + O_STATE + 3) = (uint8_t)(*B(light + O_STATE + 3) + 1);
        *B(light + 139) = 0x3C;
    }
    ARG(0) = light; f_088215C4(c);
}

/* (owner, a, b): a helper of list 7 with its +13, +14, +24 and facing, +9 = 1, colour 5, a and b at
   +112 / +114, its owner the owner; 1 with one made, else 0. */
SFA_FUNC(0887FC70, helper_make_7) {
    gaddr owner = ARG(0);
    uint32_t a = (uint32_t)(int32_t)(int16_t)ARG(1), b = (uint32_t)(int32_t)(int16_t)ARG(2);
    ARG(0) = 7; ARG(1) = 0; f_08822EAC(c);
    gaddr helper = c->r[2];
    ARG(0) = helper;
    if (helper == 0) { ARG(1) = 1; RETURN(0); return; }
    *B(helper + O_9) = 1; *B(helper + 12) = 0; *B(helper + O_LEVEL) = 0;
    *B(helper + 13) = *B(owner + 13);
    *B(helper + 78) = 0;
    *B(helper + 14) = *B(owner + 14);
    *H(helper + O_COLOUR) = 5;
    *H(helper + 24) = *H(owner + 24);
    *W(helper + O_OWNER) = owner;
    *H(helper + 112) = (uint16_t)a;
    *H(helper + 114) = (uint16_t)b;
    *B(helper + O_FACING) = *B(owner + O_FACING);
    RETURN(1);
}

void f_0893A724(Cpu *c); void f_08971DA8(Cpu *c);
void f_088828CC(Cpu *c);   /* (effect, n) */

#define B_42           42            /* BATTLE + 42, s8 */
#define STEPS_BC8      0x08A70BC8u   /* 0x0893AC34's steps by kind */

/* (effect): 0x0893A724; below y 40 it lands there (the next part, its fall stopped) and plays
   0x0887684C (5), else 0x088768F0. */
SFA_FUNC(0893A580, effect_land_40) {
    gaddr effect = ARG(0);
    f_0893A724(c);
    ARG(0) = effect;
    if (S16(effect + O_Y + 2) >= 40) { f_088768F0(c); return; }
    *B(effect + O_STATE + 2) = (uint8_t)(*B(effect + O_STATE + 2) + 1);
    *H(effect + O_Y + 2) = 0x28; *H(effect + O_Y) = 0;
    *W(effect + O_BRAKE_Y) = 0; *W(effect + O_SPEED_Y) = 0;
    ARG(1) = 5; f_0887684C(c);
}

/* (effect): with BATTLE + 42 set only the next state; else its step by kind (STEPS_BC8) unless the
   fight is halted, then drawn. */
SFA_FUNC(0893AC34, effect_step_bc8) {
    gaddr effect = ARG(0);
    if (S8(BATTLE + B_42) != 0) { *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); return; }
    if (S8(BATTLE + B_HALTED) == 0) step_from(c, effect, STEPS_BC8, O_KIND);
    ARG(0) = effect; f_088215C4(c);
}

/* (effect): its step by +4, with its owner in a1 and the step in a3: from 0x08A8AAB4 while +2 is 0,
   from 0x08A8AAC4 at +2 = 0x1F, none otherwise. */
SFA_FUNC(08965F9C, effect_step_by_2) {
    gaddr effect = ARG(0);
    uint32_t k = *B(effect + 2);
    gaddr table = k == 0 ? 0x08A8AAB4u : k == 0x1F ? 0x08A8AAC4u : 0;
    if (table == 0) return;
    gaddr step = *W(table + ((uint32_t)*B(effect + O_STATE) << 2));
    ARG(1) = *W(effect + O_OWNER); ARG(3) = step;
    rt_call_indirect(c, step);
}

/* (effect): the next state, 0x08971DA8, +12 / +13 cleared, +9 = 3, on its owner's owner's floor,
   colour 5, its shade +160 = 0xC0 (+161 .. +163 cleared), then 0x088828CC (0x16). */
SFA_FUNC(089718C4, effect_on_floor) {
    gaddr effect = ARG(0);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    f_08971DA8(c);
    *B(effect + 12) = 0; *B(effect + 13) = 0;
    *B(effect + O_9) = 3;
    *H(effect + O_Y + 2) = (uint16_t)S16(*W(*W(effect + O_OWNER) + O_OWNER) + O_FLOOR);
    *H(effect + O_COLOUR) = 5;
    *B(effect + 160) = 0xC0; *B(effect + 163) = 0; *B(effect + 162) = 0; *B(effect + 161) = 0;
    ARG(0) = effect; ARG(1) = 0x16; f_088828CC(c);
}

/* (effect): thrown up and back: 4.0 back slowing by 0x500, 9.0 up falling by 0x18000, +112 = -10 (all
   turned when it faces left), +114 = 3; the animation 0x08A90F90 names. */
SFA_FUNC(08980D9C, effect_thrown) {
    gaddr effect = ARG(0);
    *W(effect + O_SPEED_X) = 0xFFFC0000u;
    *W(effect + O_BRAKE_X) = 0x500;
    *W(effect + O_SPEED_Y) = 0x90000;
    *W(effect + O_BRAKE_Y) = 0xFFFE8000u;
    *H(effect + 112) = 0xFFF6;
    *H(effect + 114) = 3;
    if (*B(effect + O_FACING) == 0) {
        *W(effect + O_SPEED_X) = 0x40000;
        *W(effect + O_BRAKE_X) = 0xFFFFFB00u;
        *H(effect + 112) = 0xA;
    }
    ARG(1) = *W(0x08A90CF0u + 672); f_0882196C(c);
}

/* (effect): the next state, +12 cleared, its owner's +14, +24, facing, place, side (as the colour) and
   what it follows taken; the animation is the owner's +0x3DC list's +16. */
SFA_FUNC(089B3A04, effect_from_owner_3dc) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 14) = *B(owner + 14);
    *B(effect + 12) = 0;
    *H(effect + 24) = *H(owner + 24);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    ARG(2) = owner + 0x3D8;
    ARG(1) = *W(*W(owner + 0x3D8 + 4) + 16); f_0882196C(c);
}

void f_089879C4(Cpu *c);   /* (effect): its end */

#define B_58           58            /* BATTLE + 58, s8: effects of this kind out */
#define STEPS_28FC     0x08A928FCu   /* 0x089812DC's steps by +5 */

/* (owner): an effect of list 0x29, type 8, copying the owner's place and looks, its owner the owner. */
SFA_FUNC(0891EE94, effect_make_29_copy) {
    gaddr owner = ARG(0);
    ARG(0) = 0x29; ARG(1) = 8; f_08822EAC(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *B(effect + 14) = *B(owner + 14);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *H(effect + O_38) = (uint16_t)S16(owner + O_38);
    *W(effect + O_OWNER) = owner;
    *H(effect + 24) = *H(owner + 24);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_COLOUR) = *H(owner + O_COLOUR);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
}

/* (effect): 0x08981AE4; below its fighter's floor it lands there (state 3); animated, and on alternate
   frames once more and drawn. */
SFA_FUNC(08981250, effect_land_on_floor) {
    gaddr effect = ARG(0), fighter = *W(effect + O_FIGHTER);
    f_08981AE4(c);
    if (S16(effect + O_Y + 2) < S16(fighter + O_FLOOR)) {
        *W(effect + O_Y) = (uint32_t)(int32_t)S16(fighter + O_FLOOR) << 16;
        *B(effect + O_STATE) = 3; *B(effect + O_STATE + 1) = 0;
        *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
    }
    ARG(0) = effect; f_088219B0(c);
    if (S8(GAME + G_FRAME) & 1) {
        ARG(0) = effect; f_088219B0(c);
        ARG(0) = effect; f_088215C4(c);
    }
}

/* (effect): its step by +5 (STEPS_28FC) while its +127 is its fighter's character; otherwise one
   fewer out (BATTLE + 58) and the next state. */
SFA_FUNC(089812DC, effect_step_28fc) {
    gaddr effect = ARG(0);
    if (S8(effect + 127) == fighter_character(effect)) {
        gaddr step = *W(STEPS_28FC + ((uint32_t)*B(effect + O_STATE + 1) << 2));
        ARG(1) = step;
        rt_call_indirect(c, step);
        return;
    }
    *B(BATTLE + B_58) = (uint8_t)(S8(BATTLE + B_58) - 1);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
}

/* (effect): animated while its kind is its fighter's character, the fight is not over and its +0x60
   object is clear; else its end. */
SFA_FUNC(08987938, effect_while_owner) {
    gaddr effect = ARG(0);
    if ((uint32_t)fighter_character(effect) != *B(effect + O_KIND) || S8(BATTLE + BATTLE_OVER) != 0
        || S8(*W(effect + 0x60)) != 0) f_089879C4(c);
    else f_088219B0(c);
}

void f_08940DF0(Cpu *c);   /* (effect) */
void f_08822D2C(Cpu *c);   /* (fighter, list, 0): a helper made for it */
void f_0897CAD4(Cpu *c);   /* (fighter, helper): set up */

/* (object): follows its owner's level (its +296's +10): with none it is hidden (+78 cleared); with one
   shown, a new level taken and set up (0x088D3B64 with 0x08AB26B8), an unchanged one 0x088D3B88; +170
   set outside levels 1 - 5. */
SFA_FUNC(089CCD1C, object_follow_level_2) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    uint32_t level = *B(*W(owner + 296) + 10);
    if (level == 0) { *B(object + 1) = 0; *B(object + 78) = 0; return; }
    *B(object + 1) = 1;
    level = *B(*W(owner + 296) + 10);
    if ((uint32_t)S8(object + 78) == level) { ARG(0) = object; f_088D3B88(c); }
    else {
        *B(object + 78) = (uint8_t)level;
        ARG(3) = 0x08AB26B8u;
        ARG(0) = object; ARG(1) = 0x08AB26B8u; ARG(2) = *B(*W(owner + 296) + 10); f_088D3B64(c);
    }
    int32_t v = S8(object + 78);
    *B(object + 170) = (v >= 1 && v <= 5) ? 0 : 1;
}

/* (effect): unless the fight is halted: its animation on, its steps halved once (+77), and it slides by
   them until its animation ends: then state 2 and 0x08940DF0, not drawn. Drawn otherwise. */
SFA_FUNC(08940AC8, effect_slide_halve) {
    gaddr effect = ARG(0);
    if (!fight_halted()) {
        f_088768F0(c);
        if (S8(effect + 77) != 0) {
            *B(effect + 77) = 0;
            *W(effect + O_SPEED_X) = (uint32_t)((int32_t)*W(effect + O_SPEED_X) >> 1);
            *W(effect + O_SPEED_Y) = (uint32_t)((int32_t)*W(effect + O_SPEED_Y) >> 1);
        }
        if (S8(effect + 75) < 0) {
            *B(effect + O_STATE) = 2; *B(effect + O_STATE + 1) = 0;
            *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
            ARG(0) = effect; f_08940DF0(c);
            return;
        }
        *W(effect + O_X) += *W(effect + O_SPEED_X);
        *W(effect + O_Y) += *W(effect + O_SPEED_Y);
        ARG(0) = effect; f_08821384(c);
    }
    ARG(0) = effect; f_08821424(c);
}

/* (fighter): for a fighter with +251 set and +662 under +286, a helper of list 0x21 set up by
   0x0897CAD4 and given its +80, strength, floor, timer (as +10) and +662 (as +280), +255 = 5,
   +260 = 0xD, +311 = 2, +312 = 8; one more of its shots out. */
SFA_FUNC(0897D3E8, fighter_cpu_helper_21) {
    gaddr fighter = ARG(0);
    if (S8(fighter + 251) == 0 || S16(fighter + 662) >= S16(fighter + 286)) return;
    ARG(0) = fighter; ARG(1) = 0x21; ARG(2) = 0; f_08822D2C(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *B(helper) = 1; *B(helper + 1) = 0; *B(helper + O_KIND) = 0;
    ARG(0) = fighter; ARG(1) = helper; f_0897CAD4(c);
    *B(helper + 80) = (uint8_t)S8(fighter + 80);
    *B(helper + 255) = 5;
    *B(helper + 346) = (uint8_t)S8(fighter + 194);
    *B(helper + 347) = 0;
    *H(helper + 112) = 0;
    *H(helper + O_FLOOR) = (uint16_t)S16(fighter + O_FLOOR);
    *B(helper + 10) = (uint8_t)S16(fighter + O_TIMER);
    *B(fighter + F_SHOTS_OUT) = (uint8_t)(*B(fighter + F_SHOTS_OUT) + 1);
    *B(helper + 280) = (uint8_t)S16(fighter + 662);
    *B(helper + 260) = 0xD; *B(helper + 311) = 2; *B(helper + 312) = 8;
}

/* (effect): its state on, shown, +78 cleared, its animation set (0x088D3B64: 0x08AA75E8, 0x1C), then
   its owner's place with y its floor + 0x58, +24, +12, +13, facing, side (as the colour) and what it
   follows; +140 = -1, +170 / +171 = 1. */
SFA_FUNC(089BE8F4, effect_from_owner_1c) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 1) = 1; *B(effect + 78) = 0;
    ARG(0) = effect; ARG(1) = 0x08AA75E8u; ARG(2) = 0x1C; f_088D3B64(c);
    *W(effect + O_X) = *W(owner + O_X);
    *W(effect + O_Y) = *W(owner + O_Y);
    *H(effect + O_Y + 2) = (uint16_t)(S16(owner + O_FLOOR) + 0x58);
    *B(effect + 140) = 0xFF;
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *B(effect + 170) = 1; *B(effect + O_171) = 1;
}

/* (effect): unless the fight is halted, while its fighter still does what made it (its +10: bit 0x80
   always; else 0 and the fighter alive, with +702 set or in state 1 / 1 with +116 = 6), +78 counts
   round 0 - 63, 0x088804E0 and 0x0888038C; otherwise state 2, not drawn. Drawn. */
SFA_FUNC(088803DC, effect_fighter_step_tied) {
    gaddr effect = ARG(0);
    if (S8(BATTLE + B_HALTED) == 0) {
        uint32_t why = *B(effect + 10);
        gaddr fighter = *W(effect + O_OWNER);
        int go;
        if (why & 0x80) go = 1;
        else if (why != 0 || S16(fighter + 112) < 0) go = 0;
        else if (S8(fighter + 702) != 0) go = 1;
        else go = *B(fighter + 4) == 1 && *B(fighter + 5) == 1 && *B(fighter + 116) == 6;
        if (!go) { *B(effect + O_STATE) = 2; return; }
        *B(effect + 78) = (uint8_t)(S8(effect + 78) + 1);
        uint32_t k = (uint32_t)S8(effect + 78) & 0x3F;
        *B(effect + 78) = (uint8_t)k;
        ARG(0) = effect; ARG(1) = fighter; ARG(2) = k; f_088804E0(c);
        ARG(0) = effect; f_0888038C(c);
    }
    ARG(0) = effect; f_088215C4(c);
}

/* (effect): its step by +7, from 0x08AB14B4 for a fighter of character 0x21, else 0x08AB14A8. */
SFA_FUNC(089BEF64, effect_step_char21) {
    gaddr effect = ARG(0);
    step_from(c, effect, fighter_character(effect) == 0x21 ? 0x08AB14B4u : 0x08AB14A8u, O_STATE + 3);
}

/* (effect): its step by +7, from 0x08AB5CD4 for a fighter of character 0x19, else 0x08AB5CC4. */
SFA_FUNC(089C6084, effect_step_char19) {
    gaddr effect = ARG(0);
    step_from(c, effect, fighter_character(effect) == 0x19 ? 0x08AB5CD4u : 0x08AB5CC4u, O_STATE + 3);
}

/* (effect): its step by +5 from `table` unless the fight is halted, then drawn. */
static void step_unless_halted(Cpu *c, gaddr table) {
    gaddr effect = ARG(0);
    if (!fight_halted()) step_from(c, effect, table, O_STATE + 1);
    ARG(0) = effect; f_08821424(c);
}
SFA_FUNC(089CBCD8, effect_step_6070) { step_unless_halted(c, 0x08AB6070u); }
SFA_FUNC(089CC254, effect_step_6078) { step_unless_halted(c, 0x08AB6078u); }

void f_088231C8(Cpu *c);   /* (object): freed */

/* (animation, timer): once the timer's +2 reaches its +118 it starts (the next state): with a list
   (the timer's +292) its rows (+88) and steps (the timer's +296, by +116: +121, +73, then the frames
   from +92 with the first count at +82) and its first step; without one it is freed. */
SFA_FUNC(089CD05C, palette_anim_start) {
    gaddr anim = ARG(0), timer = ARG(1);
    if (S16(timer + 2) < (int16_t)*B(anim + 118)) return;
    *B(anim + O_STATE) = (uint8_t)(*B(anim + O_STATE) + 1);
    gaddr list = *W(timer + 292);
    if (*W(list) == 0) { ARG(0) = anim; f_088231C8(c); return; }
    uint32_t at = (uint32_t)*B(anim + 116) << 2;
    *W(anim + 88) = *W(list + at);
    gaddr steps = *W(*W(timer + 296) + at);
    *B(anim + 121) = (uint8_t)S8(steps);
    *B(anim + 73) = (uint8_t)S8(steps + 1);
    *W(anim + 92) = steps + 2;
    *H(anim + 82) = (uint16_t)(int32_t)S8(steps + 2);
    ARG(0) = anim; ARG(1) = timer; f_089CD120(c);
}

void f_08924734(Cpu *c); void f_08924784(Cpu *c);   /* (effect, owner, level) */
void f_089410B0(Cpu *c);

/* (effect): with a kind it runs until its animation ends (then the next state); else it keeps its
   owner's x and goes on (the next state) unless the owner is in part 7 (not step 4) with no special;
   animated, and drawn unless its timer is at 1. */
SFA_FUNC(08917BE0, effect_owner_x) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    if (*B(effect + O_KIND) != 0) {
        if (S8(effect + 75) < 0) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
        f_088219B0(c);
        ARG(0) = effect; f_088215C4(c);
        return;
    }
    if (!(S8(owner + 236) == 0 && *B(owner + 6) == 7 && *B(owner + 7) != 4)) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    int32_t x = S16(owner + O_X + 2);
    ARG(1) = (uint32_t)x;
    *H(effect + O_X + 2) = (uint16_t)x;
    f_088219B0(c);
    if (S16(effect + O_TIMER) != 1) { ARG(0) = effect; f_088215C4(c); }
}

/* (effect): hidden, and gone (the next state) once its owner is no longer its character; with a level
   (above 0) at the owner's place and facing and shown: a new one (+78) set up (0x08924734), else
   0x08924784, or with +77 the owner's +13 and animated. No level clears +78. */
SFA_FUNC(08924624, effect_owner_level_2) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + 1) = 0;
    if ((uint32_t)S8(owner + F_CHARACTER) != *B(effect + O_KIND)) { *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); return; }
    uint32_t level = *B(*W(owner + 296) + 10);
    if ((int8_t)level <= 0) { *B(effect + 78) = 0; return; }
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    uint32_t shown = (uint32_t)S8(effect + 78) & 0xFF;
    ARG(3) = shown; ARG(4) = 1;
    *B(effect + 1) = 1;
    ARG(0) = effect; ARG(1) = owner; ARG(2) = level;
    if (level != shown) { *B(effect + 78) = (uint8_t)level; f_08924734(c); return; }
    ARG(2) = (uint32_t)S8(effect + 77);
    if (S8(effect + 77) == 0) { f_08924784(c); return; }
    ARG(1) = *B(owner + 13);
    *B(effect + 13) = (uint8_t)ARG(1);
    f_088219B0(c);
}

/* (effect): unless the fight is halted, while its owner is in state 1 / 0 / 7 it runs (its animation
   on, 0x0894113C) and moves, drawn, until its animation ends; then (or with the owner gone on) state 2
   and 0x089410B0. Halted it is only drawn. */
SFA_FUNC(08940FDC, effect_during_owner_step) {
    gaddr effect = ARG(0);
    if (fight_halted()) { f_08821424(c); return; }
    gaddr owner = *W(effect + O_OWNER);
    if (*B(owner + 4) == 1 && *B(owner + 5) == 0 && *B(owner + 6) == 7) {
        f_088768F0(c);
        ARG(0) = effect; f_0894113C(c);
        if (S8(effect + 75) >= 0) {
            ARG(0) = effect; f_08821384(c);
            ARG(0) = effect; f_08821424(c);
            return;
        }
    }
    *B(effect + O_STATE) = 2; *B(effect + O_STATE + 1) = 0;
    *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
    ARG(0) = effect; f_089410B0(c);
}

/* (effect, owner): hidden, and gone once the owner is no longer its character; with a level at the
   owner's place and facing and shown: a new one (+78) takes its animation from 0x08A861B0, else
   animated. No level clears +78. */
SFA_FUNC(089660FC, effect_owner_level_3) {
    gaddr effect = ARG(0), owner = ARG(1);
    *B(effect + 1) = 0;
    if (*B(effect + O_KIND) != (uint32_t)S8(owner + F_CHARACTER)) { *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); return; }
    uint32_t level = *B(*W(owner + 296) + 10);
    if (level == 0) { *B(effect + 78) = 0; return; }
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(effect + 1) = 1;
    *B(effect + O_FACING) = *B(owner + O_FACING);
    level = *B(*W(owner + 296) + 10);
    if ((uint32_t)S8(effect + 78) == level) { ARG(0) = effect; f_088219B0(c); return; }
    *B(effect + 78) = (uint8_t)level;
    ARG(2) = *W(0x08A861B0u + 4 * *B(*W(owner + 296) + 10));
    ARG(0) = effect; ARG(1) = ARG(2); f_0882196C(c);
}

/* (effect, owner): as 0x089660FC with its animations from 0x08A9B060. */
SFA_FUNC(089A20D8, effect_owner_level_4) {
    gaddr effect = ARG(0), owner = ARG(1);
    *B(effect + 1) = 0;
    if (*B(effect + O_KIND) != (uint32_t)S8(owner + F_CHARACTER)) { *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); return; }
    uint32_t level = *B(*W(owner + 296) + 10);
    if (level == 0) { *B(effect + 78) = 0; return; }
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(effect + 1) = 1;
    *B(effect + O_FACING) = *B(owner + O_FACING);
    level = *B(*W(owner + 296) + 10);
    if ((uint32_t)S8(effect + 78) == level) { ARG(0) = effect; f_088219B0(c); return; }
    *B(effect + 78) = (uint8_t)level;
    ARG(2) = *W(0x08A9B060u + 4 * *B(*W(owner + 296) + 10));
    ARG(0) = effect; ARG(1) = ARG(2); f_0882196C(c);
}

/* (effect): halted it is only drawn; while its owner is in state 1 / 0 / 7 with a cue it takes the cue
   as its +0 and the owner's place, drawn; otherwise gone (the next state, hidden, +0 = 2). */
SFA_FUNC(089C59D8, effect_owner_step_place) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    if (!fight_halted()) {
        if (*B(owner + 4) == 1 && *B(owner + 5) == 0 && *B(owner + 6) == 7 && S8(owner + 77) != 0) {
            *B(effect) = (uint8_t)S8(owner + 77);
            *W(effect + O_X) = *W(owner + O_X);
            *W(effect + O_Y) = *W(owner + O_Y);
        } else {
            *B(effect + 1) = 0;
            *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
            *B(effect) = 2;
            return;
        }
    }
    f_08821424(c);
}

/* (object): follows its owner's +296's +11: with none it is hidden (+78 cleared); with one shown, and a
   new one is set up (0x088D3B64 with 0x08AB26B8) and hands the owner's +48 object's +48 over: 13 and
   18 take it (the owner's +40 object's +48 = this), the others give it back; an unchanged one
   0x088D3B88. */
SFA_FUNC(089CCDE8, object_follow_level_hand) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    if (*B(*W(owner + 296) + 11) == 0) { *B(object + 1) = 0; *B(object + 78) = 0; return; }
    *B(object + 1) = 1;
    uint32_t level = *B(*W(owner + 296) + 11);
    if ((uint32_t)S8(object + 78) == level) { ARG(0) = object; f_088D3B88(c); return; }
    *B(object + 78) = (uint8_t)level;
    ARG(0) = object; ARG(1) = 0x08AB26B8u; ARG(2) = *B(*W(owner + 296) + 11); f_088D3B64(c);
    gaddr holder = *W(owner + 48);
    int32_t v = S8(object + 78);
    gaddr held = *W(holder + 48);
    if (v == 13 || v == 18) {
        if (held != 0) { *W(holder + 48) = 0; *W(*W(owner + 40) + 48) = object; }
    } else if (held == 0) { *W(holder + 48) = object; *W(*W(owner + 40) + 48) = 0; }
}

#define JITTER         0x08A64914u   /* 8 pairs of s8 offsets */

/* (owner): an effect of list 0x29, type 4, with its looks and its owner the owner, placed by the next
   of the JITTER offsets (its owner's owner's +0x339 steps by 2; x turned when it faces left). */
SFA_FUNC(0891ED28, effect_jitter_29) {
    gaddr owner = ARG(0);
    ARG(0) = 0x29; ARG(1) = 4; f_08822EAC(c);
    gaddr effect = c->r[2];
    ARG(0) = effect;
    if (effect == 0) return;
    *B(effect + 14) = *B(owner + 14);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *H(effect + O_38) = (uint16_t)S16(owner + O_38);
    *H(effect + 24) = *H(owner + 24);
    *W(effect + O_OWNER) = owner;
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_COLOUR) = *H(owner + O_COLOUR);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    gaddr counter = *W(owner + O_OWNER) + 0x334 + 5;
    uint32_t k = (uint32_t)(*B(counter) + 2) & 0xE;
    *B(counter) = (uint8_t)k;
    *H(effect + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + S8(JITTER + k + 1));
    int32_t dx = S8(JITTER + k);
    if (*B(effect + O_FACING) != 0) dx = (int16_t)-dx;
    *H(effect + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + dx);
}

void f_089CCDE8(Cpu *c); void f_089B7B14(Cpu *c);   /* (object): following its owner's level */
void f_08981C50(Cpu *c);   /* (effect, fighter) */

/* (effect): the next state, +78 cleared, its level step, then its owner's place, +12, +13, facing,
   side (as the colour) and what it follows. */
static gaddr level_start(Cpu *c, GuestFunc step) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 78) = 0;
    ARG(0) = effect; step(c);
    *W(effect + O_X) = *W(owner + O_X);
    *W(effect + O_Y) = *W(owner + O_Y);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    return effect;
}

/* ... with +170 / +171 = 1. */
SFA_FUNC(089CCA20, effect_level_start_3) {
    gaddr effect = level_start(c, f_089CCDE8);
    *B(effect + 170) = 1; *B(effect + O_171) = 1;
}

/* ... with +170 = 1 for a level under 7, and +171 = 1. */
SFA_FUNC(089B7980, effect_level_start_1) {
    gaddr effect = level_start(c, f_089B7B14);
    if (S8(effect + 78) < 7) *B(effect + 170) = 1;
    *B(effect + O_171) = 1;
}

/* (effect, fighter): hidden, and gone once the fighter is no longer its character; its level: none
   clears +127, 160 or more (or less with +0x338's bit 0x80) runs 0x08981C50, else +127 cleared. */
SFA_FUNC(08981B98, effect_on_fighter_level_gate) {
    gaddr effect = ARG(0), fighter = ARG(1);
    *B(effect + 1) = 0;
    if ((uint32_t)S8(fighter + F_CHARACTER) != *B(effect + O_KIND)) { *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); return; }
    uint32_t level = *B(*W(fighter + 296) + 10);
    if (level == 0) { *B(effect + 127) = 0; return; }
    if ((int32_t)level >= 160 || (S8(fighter + 0x338) & 0x80)) { ARG(0) = effect; ARG(1) = fighter; f_08981C50(c); }
    else *B(effect + 127) = 0;
}

/* (fighter): two effects of list 0x27, type 0xE, at its x on its floor (+9 = 1 / 2, +78 = 0 / 1), the
   fighter their owner; the second only when the first is made. */
SFA_FUNC(0896F568, effects_make_two_27) {
    gaddr fighter = ARG(0);
    for (uint32_t i = 0; i < 2; i++) {
        ARG(0) = 0x27; ARG(1) = 0xE; f_08822EAC(c);
        gaddr effect = c->r[2];
        if (effect == 0) return;
        *B(effect + O_9) = (uint8_t)(i + 1); *B(effect + 78) = (uint8_t)i;
        *H(effect + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
        *W(effect + O_OWNER) = fighter;
        *H(effect + O_Y + 2) = (uint16_t)S16(fighter + O_FLOOR);
    }
}

/* (fighter): an effect of list 0x16 of its character (+73 = 2, shown with +72) with its +12 .. +15,
   +24 and +38, on its floor, linked both ways (+88). */
SFA_FUNC(089789AC, effect_make_16) {
    gaddr fighter = ARG(0);
    ARG(0) = 0x16; ARG(1) = 0; f_08822EAC(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *B(effect + O_KIND) = (uint8_t)S8(fighter + F_CHARACTER);
    *B(effect + O_LEVEL) = 2;
    *W(effect + O_OWNER) = fighter;
    *B(effect + 12) = (uint8_t)S8(fighter + 12);
    *B(effect + 13) = *B(fighter + 13);
    *B(effect + 14) = *B(fighter + 14);
    *B(effect + 72) = 1;
    *H(effect + 24) = *H(fighter + 24);
    *H(effect + O_38) = (uint16_t)S16(fighter + O_38);
    *B(effect + 15) = *B(fighter + 15);
    *H(effect + O_Y + 2) = (uint16_t)S16(fighter + O_FLOOR);
    *W(fighter + O_OWNER) = effect;
}

/* (effect): on GAME + 59's frame 0 an effect of list 0x1C, type 5, in use, following it (+92) with its
   owner and the owner's colour and what it follows; then drawn. */
SFA_FUNC(089814CC, effect_make_1c) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    if (S8(GAME + G_FRAME) == 0) {
        ARG(0) = 0x1C; ARG(1) = 5; f_08822EAC(c);
        gaddr made = c->r[2];
        if (made != 0) {
            *B(made) = 1; *B(made + 1) = 0; *B(made + 2) = 0x1C; *B(made + O_KIND) = 5;
            *W(made + O_FIGHTER) = effect;
            *W(made + O_OWNER) = *W(effect + O_OWNER);
            *H(made + O_COLOUR) = *H(owner + O_COLOUR);
            *W(made + O_FOLLOWS) = *W(owner + O_FOLLOWS);
        }
    }
    ARG(0) = effect; f_08821424(c);
}

void f_0893A4E0(Cpu *c);

/* (effect): step 0 rises by its y step until it is 0x80 above its floor, then step 1 with the
   animation 0x08A92D6C names; step 1 waits for its owner to be back in state 1 / 0 / 0 / 0, then
   the next state through 0x089885CC. Animated while it waits. */
SFA_FUNC(08988A50, effect_rise_wait_owner) {
    gaddr effect = ARG(0);
    uint32_t step = *B(effect + O_STATE + 1);
    ARG(2) = 1;
    if (step == 0) {
        *W(effect + O_Y) += *W(effect + O_SPEED_Y);
        if (S16(effect + O_FLOOR) + 0x80 < S16(effect + O_Y + 2)) { ARG(1) = 1; f_088219B0(c); }
        else { *B(effect + O_STATE + 1) = 1; ARG(1) = *W(0x08A92D68u + 4); f_0882196C(c); }
    } else if (step == 1) {
        gaddr owner = *W(effect + O_OWNER);
        uint32_t state = ((uint32_t)*B(owner + 4) << 24) | ((uint32_t)*B(owner + 5) << 16) | ((uint32_t)*B(owner + 6) << 8) | *B(owner + 7);
        ARG(1) = state;
        if (state == 0x01000000u) {
            ARG(2) = (uint32_t)*B(effect + O_STATE) + 1;
            *B(effect + O_STATE) = (uint8_t)ARG(2);
            f_089885CC(c);
        } else f_088219B0(c);
    }
}

/* (effect): halted it is only drawn; while its owner is in state 1 / 0 / 8 and not moving back, 0x50
   ahead of it, animated and drawn every other frame; otherwise gone (the next state). */
SFA_FUNC(089B38F0, effect_ahead_of_owner) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    if (fight_halted()) { f_088215C4(c); return; }
    if ((int32_t)*W(owner + O_SPEED_X) < 0 || *B(owner + 4) != 1 || *B(owner + 5) != 0 || *B(owner + 6) != 8) {
        *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
        return;
    }
    *H(effect + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + (*B(owner + O_FACING) != 0 ? -0x50 : 0x50));
    f_088219B0(c);
    if ((S8(GAME + G_FRAME) + S8(GAME + 66)) & 1) { ARG(0) = effect; f_088215C4(c); }
}

/* (fighter, kind, b): a helper of list 0x32 in use, its kind and b (+141), its owner the fighter, with
   the fighter's +139, +14, +13, +12, +24 and place, +140 one below the fighter's; kept as the
   fighter's +40 (kind 3), else +48, or +52 when +48 is taken. */
SFA_FUNC(089C3B0C, fighter_helper_32) {
    gaddr fighter = ARG(0);
    int32_t kind = (int8_t)ARG(1), b = (int8_t)ARG(2);
    ARG(0) = 0x32; ARG(1) = 0; f_08822F54(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *B(helper) = 1;
    *B(helper + O_KIND) = (uint8_t)kind;
    *B(helper + 141) = (uint8_t)b;
    *W(helper + O_OWNER) = fighter;
    *B(helper + 139) = (uint8_t)S8(fighter + 139);
    *B(helper + 14) = *B(fighter + 14);
    if (kind == 3) *W(fighter + 40) = helper;
    else if (*W(fighter + 48) != 0) *W(fighter + 52) = helper;
    else *W(fighter + 48) = helper;
    *B(helper + 13) = *B(fighter + 13);
    *B(helper + 12) = (uint8_t)S8(fighter + 12);
    *H(helper + 24) = *H(fighter + 24);
    *B(helper + 140) = (uint8_t)(S8(fighter + 140) - 1);
    *W(helper + O_X) = *W(fighter + O_X);
    *W(helper + O_Y) = *W(fighter + O_Y);
}

/* (effect): the next state, +344 = -1, its owner's +24, its four tables, 0x08876998; thrown (0x12000
   along its facing, 16.0 up falling by 0x18000), +112 = 0xFFF, a pixel lower, its first frame
   (0x0887684C, 4) and 0x0893A4E0. */
SFA_FUNC(0893A3FC, effect_thrown_start) {
    gaddr effect = ARG(0);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 344) = 0xFF;
    *H(effect + 24) = *H(*W(effect + O_OWNER) + 24);
    *W(effect + O_TABLES_352) = 0x08A6E404u;
    *W(effect + O_TABLES_356) = 0x08A6E478u;
    *W(effect + O_TABLES_128) = 0x08A6E01Cu;
    *W(effect + O_TABLES_200) = 0x08A6DF84u;
    ARG(1) = 0x08A70000u;
    ARG(0) = effect; f_08876998(c);
    *B(effect + O_LEVEL) = 0; *B(effect + O_9) = 0;
    *H(effect + 112) = 0xFFF;
    *W(effect + O_SPEED_Y) = 0x100000u;
    *W(effect + O_BRAKE_Y) = 0xFFFE8000u;
    *W(effect + O_BRAKE_X) = 0;
    *W(effect + O_SPEED_X) = *B(effect + O_FACING) != 0 ? 0x12000u : 0xFFFEE000u;
    *H(effect + O_Y + 2) = (uint16_t)(S16(effect + O_Y + 2) + 1);
    ARG(0) = effect; ARG(1) = 4; f_0887684C(c);
    ARG(0) = effect; f_0893A4E0(c);
}

/* (effect): for its timer's frames it moves (0x08971D6C) and, on reaching its floor, bounces back up at
   half speed until its bounces (+83) are used (then state 2); animated and drawn every other frame.
   Out of frames, state 2. */
SFA_FUNC(08970C08, effect_bounce) {
    gaddr effect = ARG(0), timer = effect + O_TIMER;
    int8_t left = (int8_t)(S8(timer) - 1);
    *B(timer) = (uint8_t)left;
    if (left < 0) { *B(effect + O_STATE) = 2; return; }
    f_08971D6C(c);
    uint16_t floor = *H(effect + O_FLOOR);
    if (floor >= *H(effect + O_Y + 2)) {
        *H(effect + O_Y + 2) = floor;
        int8_t bounces = (int8_t)(S8(timer + 1) - 1);
        *B(timer + 1) = (uint8_t)bounces;
        if (bounces < 0) *B(effect + O_STATE) = 2;
        else *W(effect + O_SPEED_Y) = (uint32_t)-((int32_t)*W(effect + O_SPEED_Y) >> 1);
    }
    ARG(0) = effect; f_088219B0(c);
    if ((S8(GAME + G_FRAME) + S8(GAME + 66)) & 1) { ARG(0) = effect; f_088215C4(c); }
}

/* (effect): the next state, 0x08971DA8, +9 = 1, a random 0 - 31 frames and a random offset from its
   owner's x, on the owner's floor and 0xE8 above it, 2 bounces, the owner's side (as the colour) and
   what it follows, and the animation 0x08A8C90C names by its +139. */
SFA_FUNC(08971638, effect_bounce_start) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    f_08971DA8(c);
    *B(effect + O_9) = 1;
    uint32_t frames = random_with_a0(c, 1) & 0x1F;
    *B(effect + O_TIMER) = (uint8_t)frames;
    uint32_t x = (uint32_t)S16(owner + O_X + 2);
    *H(effect + O_X + 2) = (uint16_t)(x + (uint32_t)(int32_t)(int8_t)random_with_a0(c, frames));
    *H(effect + O_FLOOR) = (uint16_t)S16(owner + O_FLOOR);
    *H(effect + O_Y + 2) = (uint16_t)(S16(effect + O_FLOOR) + 0xE8);
    *B(effect + O_TIMER + 1) = 2;
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    uint32_t k = (uint32_t)S8(effect + 139) & 0xFFFF;
    ARG(0) = effect; ARG(1) = *W(0x08A8C90Cu + (k << 2)); f_0882196C(c);
}

void f_0886E3CC(Cpu *c);   /* (object, 7, 4): the shake */
void f_08881F70(Cpu *c);   /* (object): an after-image */
void f_089CB86C(Cpu *c); void f_088F5A34(Cpu *c); void f_0891CEF0(Cpu *c);

#define AFTER_X        0x08A49880u   /* s16 x 3: the after-images' x offsets; +4 those with a cue */
#define KIND_STARTS    0x08A64884u
#define KIND_FRAMES    0x08A648B4u

/* (object): every 4th frame the shake (7, 4) and two after-images (three with a cue) spread behind it
   by the AFTER_X offsets (turned when it faces left). */
SFA_FUNC(088FABB8, object_after_images) {
    gaddr object = ARG(0);
    if ((*B(GAME + 32) & 3) != 0) return;
    ARG(0) = object; ARG(1) = 7; ARG(2) = 4; f_0886E3CC(c);
    for (int32_t k = S8(object + 77) != 0 ? 2 : 1; k >= 0; k--) {
        ARG(0) = object; f_08881F70(c);
        gaddr image = c->r[2];
        if (image == 0) return;
        int32_t dx = S8(object + 77) != 0 ? S16(AFTER_X + 4 + 2 * (uint32_t)k) : S16(AFTER_X + 2 * (uint32_t)k);
        if (*B(object + O_FACING) != 0) dx = (int16_t)-dx;
        *H(image + O_X + 2) = (uint16_t)(S16(image + O_X + 2) + dx);
    }
}

/* (object, -, column): its speeds and slowing (x and y, << 8) from its character's row of the table at
   +708, the column by +78 (0 -> 0, 1 -> 8, -1 -> 0xC, else the one passed); characters 0x11 and 0x13
   with no choice made (-1) keep the x slowing unscaled. Turned when it faces left. */
SFA_FUNC(089BD068, object_launch_from_table) {
    gaddr object = ARG(0);
    int32_t v = S8(object + 78);
    uint32_t who = (uint32_t)S8(object + F_CHARACTER);
    ARG(3) = who;
    uint32_t column = ARG(2);
    if (v == 0) column = 0;
    else if (v == 1) column = 8;
    else if (v == -1) column = 0xC;
    gaddr row = *W(object + 708) + 2 * ((who << 4) + column);
    *W(object + O_SPEED_X) = (uint32_t)S16(row) << 8;
    *W(object + O_SPEED_Y) = (uint32_t)S16(row + 2) << 8;
    if (S8(object + 386) == -1 && (who == 0x11 || who == 0x13)) *W(object + O_BRAKE_X) = (uint32_t)S16(row + 4);
    else *W(object + O_BRAKE_X) = (uint32_t)S16(row + 4) << 8;
    ARG(2) = (uint32_t)S16(row + 6) << 8;
    *W(object + O_BRAKE_Y) = ARG(2);
    if (*B(object + O_FACING) != 0) {
        *W(object + O_SPEED_X) = (uint32_t)-(int32_t)*W(object + O_SPEED_X);
        *W(object + O_BRAKE_X) = (uint32_t)-(int32_t)*W(object + O_BRAKE_X);
    }
}

/* (effect): state 0 runs its kind's start (KIND_STARTS) with +123 cleared; state 1 its kind's frame
   (KIND_FRAMES) unless the fight is halted, drawn unless +123, or with BATTLE + 42 state 2; state 2
   goes to 3; state 3 frees it. */
SFA_FUNC(0891DEF0, effect_kind_handlers) {
    gaddr effect = ARG(0);
    uint32_t state = *B(effect + O_STATE);
    if (state == 0) {
        *B(effect + O_STATE) = 1;
        *B(effect + 123) = 0;
        uint32_t start = *W(KIND_STARTS + 4 * *B(effect + O_KIND));
        ARG(1) = start; ARG(0) = effect;
        rt_call_indirect(c, start);
    } else if (state == 1) {
        if (S8(BATTLE + B_42) != 0) { *B(effect + O_STATE) = 2; return; }
        if (S8(BATTLE + B_HALTED) == 0) {
            uint32_t frame = *W(KIND_FRAMES + 4 * *B(effect + O_KIND));
            ARG(1) = frame; ARG(0) = effect;
            rt_call_indirect(c, frame);
        }
        if (S8(effect + 123) == 0) { ARG(0) = effect; f_088215C4(c); }
    } else if (state == 2) *B(effect + O_STATE) = 3;
    else if (state == 3) { ARG(0) = effect; f_088231C8(c); }
}

/* (fighter, flag): with no flag, +251 set and +662 under +286, a helper of list 0x2D kept at +228, in
   use, its owner the fighter, with the fighter's +80, +121, +122, +139, strength, +251, +14, +24, side
   (as the colour), what it follows and +662 (as +280), kind and +112 cleared; one more shot out and
   0x089CB86C (helper, shots). */
SFA_FUNC(089CB748, fighter_cpu_helper_2d) {
    gaddr fighter = ARG(0);
    if ((ARG(1) & 0xFF) != 0 || S8(fighter + 251) == 0 || S16(fighter + 662) >= S16(fighter + 286)) return;
    ARG(0) = fighter; ARG(1) = 0x2D; ARG(2) = 0; f_08822D2C(c);
    gaddr helper = c->r[2];
    if (helper == 0) return;
    *W(helper + O_OWNER) = fighter;
    *B(helper + O_KIND) = 0;
    *B(helper + 139) = (uint8_t)S8(fighter + 139);
    *B(helper + 194) = (uint8_t)S8(fighter + 194);
    *B(helper + 121) = (uint8_t)S8(fighter + 121);
    *B(helper) = 1;
    *B(helper + 251) = (uint8_t)S8(fighter + 251);
    *H(helper + 24) = *H(fighter + 24);
    *B(helper + 14) = *B(fighter + 14);
    *H(helper + O_COLOUR) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(helper + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
    *B(helper + 122) = (uint8_t)S8(fighter + 122);
    *H(helper + 112) = 0;
    *B(helper + 121) = (uint8_t)S8(fighter + 121);
    *B(helper + 80) = (uint8_t)S8(fighter + 80);
    *B(helper + 280) = (uint8_t)S16(fighter + 662);
    *W(fighter + F_SHOT) = helper;
    uint32_t shots = (uint32_t)*B(fighter + F_SHOTS_OUT) + 1;
    *B(fighter + F_SHOTS_OUT) = (uint8_t)shots;
    ARG(0) = helper; ARG(1) = shots; f_089CB86C(c);
}

/* (shot): state 1, +9 / +73 / its rise cleared, its owner's +24, colour and what it follows, its
   pictures (0x08876998), its strength's speed (0x08A45608) along its facing, 0x59 ahead and 0x36 up,
   its tables at +352 / +356, +344 = strength + 4, its first frame (0x0887684C, strength) and
   0x088F5A34. */
SFA_FUNC(088F5940, projectile_start) {
    gaddr shot = ARG(0), owner = *W(shot + O_OWNER);
    *B(shot + O_STATE) = 1;
    *B(shot + O_9) = 0;
    *H(shot + 24) = *H(owner + 24);
    *H(shot + O_COLOUR) = *H(owner + O_COLOUR);
    *W(shot + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *W(shot + O_TABLES_128) = 0x08A440DCu;
    *W(shot + O_TABLES_200) = 0x08A43FE2u;
    ARG(1) = 0x08A440DCu; ARG(2) = 0x08A40000u;
    ARG(0) = shot; f_08876998(c);
    int32_t strength = S8(shot + O_LIST_346);
    *W(shot + O_SPEED_Y) = 0;
    *B(shot + O_LEVEL) = 0;
    uint32_t speed = *W(0x08A45608u + ((uint32_t)strength << 2));
    int32_t dx = 0x59;
    if (*B(shot + O_FACING) == 0) { dx = -0x59; speed = (uint32_t)-(int32_t)speed; }
    *W(shot + O_SPEED_X) = speed;
    *H(shot + O_X + 2) = (uint16_t)(S16(shot + O_X + 2) + dx);
    *H(shot + O_Y + 2) = (uint16_t)(S16(shot + O_Y + 2) + 0x36);
    *W(shot + O_TABLES_352) = 0x08A43E9Cu;
    *W(shot + O_TABLES_356) = 0x08A43EB8u;
    *B(shot + 344) = (uint8_t)(strength + 4);
    ARG(0) = shot; ARG(1) = (uint32_t)strength & 0xFFFF; f_0887684C(c);
    ARG(0) = shot; f_088F5A34(c);
}

/* (fighter): a shot of list 9 kept at +228, its owner the fighter, with the fighter's +11 .. +14, +38,
   +80, +81, +121, +122 and strength (as +346), +112 = 2, +255 = 3, +336 .. +339 = 1 / 0 / 8 / 0, +347 =
   1, +348 cleared; one more shot out, 0x0891CEF0 (fighter, shot), then its colour and what it
   follows. */
SFA_FUNC(0891CDFC, fighter_helper_9) {
    gaddr fighter = ARG(0);
    ARG(1) = 9; ARG(2) = 0; f_08822D2C(c);
    gaddr shot = c->r[2];
    if (shot == 0) return;
    *B(shot + 122) = (uint8_t)S8(fighter + 122);
    *B(shot + 121) = (uint8_t)S8(fighter + 121);
    *B(shot + 80) = (uint8_t)S8(fighter + 80);
    *B(shot + 348) = 0;
    *B(shot + 346) = (uint8_t)S8(fighter + 194);
    *B(shot + 255) = 3;
    *B(shot + 347) = 1;
    *B(shot + 81) = (uint8_t)S8(fighter + 81);
    *B(shot + 14) = *B(fighter + 14);
    *B(shot + O_FACING) = *B(fighter + O_FACING);
    *B(shot + 12) = (uint8_t)S8(fighter + 12);
    *B(shot + 13) = *B(fighter + 13);
    *H(shot + O_38) = (uint16_t)S16(fighter + O_38);
    *H(shot + 112) = 2;
    *B(shot + 336) = 1; *B(shot + 337) = 0; *B(shot + 338) = 8; *B(shot + 339) = 0;
    *W(shot + O_OWNER) = fighter;
    *W(fighter + F_SHOT) = shot;
    *B(fighter + F_SHOTS_OUT) = (uint8_t)(*B(fighter + F_SHOTS_OUT) + 1);
    ARG(0) = fighter; ARG(1) = shot; f_0891CEF0(c);
    *H(shot + O_COLOUR) = *H(fighter + O_COLOUR);
    *W(shot + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
}

void f_088764A8(Cpu *c); void f_08904DFC(Cpu *c); void f_0896F62C(Cpu *c);

/* (effect): unless the fight is halted its +139 counts down, and at 0 state 2 and 0x08904DFC;
   otherwise 0x088764A8. */
SFA_FUNC(08904D14, effect_countdown_139) {
    gaddr effect = ARG(0);
    if (fight_halted()) { f_088764A8(c); return; }
    int8_t t = (int8_t)(S8(effect + 139) - 1);
    *B(effect + 139) = (uint8_t)t;
    if (t != 0) { f_088764A8(c); return; }
    *B(effect + O_STATE) = 2; *B(effect + O_STATE + 1) = 0;
    *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
    f_08904DFC(c);
}

/* (effect, out): one of 16 animations at random (0x08A64842 into 0x08A6129C), then its +28 and +74 ..
   +77 copied to out. */
SFA_FUNC(0891DB50, effect_random_anim) {
    gaddr effect = ARG(0), out = ARG(1);
    uint32_t k = *B(0x08A64842u + (random_number(c) & 0xF));
    ARG(0) = effect; ARG(1) = *W(0x08A6129Cu + (k << 2)); f_0882196C(c);
    *W(out) = *W(effect + 28);
    *B(out + 4) = (uint8_t)S8(effect + 74); *B(out + 5) = (uint8_t)S8(effect + 75);
    *B(out + 6) = (uint8_t)S8(effect + 76); *B(out + 7) = (uint8_t)S8(effect + 77);
}

/* (effect): 0x0896F62C; falling onto its floor it goes on (the next state); then its animation on and
   drawn on alternate frames. */
SFA_FUNC(08970374, effect_fall_blink) {
    gaddr effect = ARG(0);
    f_0896F62C(c);
    if ((int32_t)*W(effect + O_SPEED_Y) < 0 && (int32_t)*H(effect + O_FLOOR) >= (int32_t)*H(effect + O_Y + 2))
        *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    ARG(0) = effect; f_088768F0(c);
    if (((S8(GAME + G_FRAME) + S8(GAME + 66)) & 1) != 0) { ARG(0) = effect; f_08821424(c); }
}

/* (effect): with a kind it ends (state 3, +0 = 2) and is drawn; else its step by +5 (0x08A92898) and
   drawn on alternate frames. */
SFA_FUNC(08980AA4, effect_step_2898) {
    gaddr effect = ARG(0);
    if (*B(effect + O_KIND) != 0) {
        *B(effect + O_STATE) = 3; *B(effect) = 2;
        f_08821424(c);
        return;
    }
    step_from(c, effect, 0x08A92898u, O_STATE + 1);
    if (S8(GAME + G_FRAME) & 1) { ARG(0) = effect; f_08821424(c); }
}

/* (fighter): its two chained effects (0x08881F94 each) moved by 0x08A9E918 / 0x08A9E916 its way. */
SFA_FUNC(089A8524, fighter_effects_shift) {
    gaddr fighter = ARG(0);
    for (int32_t k = 2; ; ) {
        ARG(0) = fighter; f_08881F94(c);
        gaddr effect = c->r[2];
        if (effect == 0) return;
        int32_t dx = S16(0x08A9E914u + 2u * (uint32_t)k);
        int32_t x = S16(effect + O_X + 2) + (*B(fighter + O_FACING) != 0 ? -dx : dx);
        k = (int16_t)(k - 1);
        *H(effect + O_X + 2) = (uint16_t)x;
        if (k <= 0) return;
    }
}

/* (effect): the next state, +9 = 1, +12 cleared, its owner's +14 and +24, 0x30 ahead of it on its
   floor, rising from rest by 0x3000 a frame, colour 5, then animation 0x15 of the effects' table. */
SFA_FUNC(089B34CC, effect_from_owner_rise) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + O_9) = 1;
    *B(effect + 14) = *B(owner + 14);
    *B(effect + 12) = 0;
    *H(effect + 24) = *H(owner + 24);
    int32_t x = S16(owner + O_X + 2);
    *H(effect + O_X + 2) = (uint16_t)(*B(owner + O_FACING) != 0 ? x - 0x30 : x + 0x30);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_FLOOR);
    *W(effect + O_SPEED_Y) = 0;
    *W(effect + O_BRAKE_Y) = 0x3000;
    *H(effect + O_COLOUR) = 5;
    ARG(1) = 0x15; f_0887DF88(c);
}

void f_08876520(Cpu *c);   /* (effect): its timed restart */
void f_08933350(Cpu *c); void f_08987938(Cpu *c);

/* (effect): state 0 rises (4.0 up, shown with +72, +12 / +13 cleared) and plays animation 0x23 of the
   effects' table; state 1 moves by its rise and goes to state 2 at the animation's end, animated and
   drawn; after that it is freed. */
SFA_FUNC(0890D3F4, effect_rise_steps) {
    gaddr effect = ARG(0);
    uint32_t state = *B(effect + O_STATE);
    if (state == 0) {
        *B(effect + O_STATE) = 1;
        *B(effect + 13) = 0; *B(effect + 12) = 0; *B(effect + 72) = 1;
        *W(effect + O_SPEED_Y) = 0x40000;
        ARG(1) = 0x23; f_0887DF88(c);
    } else if (state == 1) {
        *W(effect + O_Y) = *W(effect + O_Y) + *W(effect + O_SPEED_Y);
        if (S8(effect + 75) < 0) *B(effect + O_STATE) = 2;
        f_088219B0(c);
        ARG(0) = effect; f_08821424(c);
    } else f_088231C8(c);
}

/* (effect): unless the fight is halted: the first frame 0x08933350, its timer at 2 and its animation
   on; later the timer counts down and at 0 it starts again (+0 = 1, state 1 / 0 / 0 / 0). Then its
   timed restart. */
SFA_FUNC(08933184, effect_restart_3350) {
    gaddr effect = ARG(0);
    if (!fight_halted()) {
        if (*B(effect + O_STATE + 2) == 0) {
            *B(effect + O_STATE + 2) = 1;
            f_08933350(c);
            *H(effect + O_TIMER) = 2;
            ARG(0) = effect; f_088768F0(c);
        } else {
            int16_t t = (int16_t)(S16(effect + O_TIMER) - 1);
            *H(effect + O_TIMER) = (uint16_t)t;
            if (t == 0) {
                *B(effect) = 1;
                *B(effect + O_STATE) = 1; *B(effect + O_STATE + 1) = 0;
                *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
            }
        }
    }
    ARG(0) = effect; f_08876520(c);
}

/* (effect): the next state, shown, facing and +12 / +13 cleared, its fighter's +24, +14 and character
   (as its kind), at its owner's place, its animation by the fighter's side (0x08A92D7C / 0x08A92D80),
   then 0x08987938. */
SFA_FUNC(08987894, effect_at_fighter_side) {
    gaddr effect = ARG(0), fighter = *W(effect + O_FIGHTER), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 1) = 1;
    *B(effect + 13) = 0; *B(effect + 12) = 0; *B(effect + O_FACING) = 0;
    *H(effect + 24) = *H(fighter + 24);
    *B(effect + O_KIND) = (uint8_t)S8(fighter + F_CHARACTER);
    *B(effect + 14) = *B(fighter + 14);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    uint32_t k = S8(fighter + F_ID) != 0 ? 6 : 5;
    ARG(0) = effect; ARG(1) = *W(0x08A92D68u + (k << 2)); f_0882196C(c);
    ARG(0) = effect; f_08987938(c);
}

/* (effect): flies by its speeds, falling; on reaching its owner's floor it bounces (the next step, on
   the floor, its rise halved and turned, the fall doubled); animated and drawn. */
SFA_FUNC(089882C0, effect_bounce_owner_floor) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *W(effect + O_X) = *W(effect + O_X) + *W(effect + O_SPEED_X);
    uint32_t dy = *W(effect + O_SPEED_Y), fall = *W(effect + O_BRAKE_Y);
    *W(effect + O_Y) = *W(effect + O_Y) + dy;
    *W(effect + O_SPEED_Y) = dy + fall;
    if (S16(owner + O_FLOOR) >= S16(effect + O_Y + 2)) {
        *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
        uint32_t v = *W(effect + O_SPEED_Y);
        *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_FLOOR);
        *H(effect + O_Y) = 0;
        *W(effect + O_SPEED_Y) = (uint32_t)((int32_t)(0u - v) >> 1);
        *W(effect + O_BRAKE_Y) = fall << 1;
    }
    f_088219B0(c);
    ARG(0) = effect; f_08821424(c);
}

/* (effect): its owner's +502 = 1; with +347 set and the fight not halted, its x step slowed, and it ends
   (state 3) once the owner leaves state 1 / 0 / 8 or its +73 counts down to 0; then 0x088764A8. */
SFA_FUNC(0899D47C, effect_held_by_owner) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(owner + 502) = 1;
    if (S8(effect + 347) != 0 && !fight_halted()) {
        *W(effect + O_SPEED_X) = *W(effect + O_SPEED_X) + *W(effect + O_BRAKE_X);
        if (*B(owner + 4) != 1 || *B(owner + 5) != 0 || *B(owner + 6) != 8) *B(effect + O_STATE) = 3;
        else {
            *B(effect + O_LEVEL) = (uint8_t)(S8(effect + O_LEVEL) - 1);
            if (S8(effect + O_LEVEL) == 0) *B(effect + O_STATE) = 3;
        }
    }
    f_088764A8(c);
}

void f_0890D2E0(Cpu *c); void f_0891F2B0(Cpu *c);
void f_088A0594(Cpu *c); void f_088A0588(Cpu *c); void f_088A0104(Cpu *c); void f_0889FFF4(Cpu *c);

/* (piece): a following piece's start: the next state, its owner's +24, character (as its kind) and
   +12 .. +14, +78 cleared, and its first frame (0x0890D2E0, with the owner in a2). */
SFA_FUNC(0890D28C, piece_start_53df0) {
    gaddr piece = ARG(0), owner = *W(piece + O_OWNER);
    *B(piece + O_STATE) = (uint8_t)(*B(piece + O_STATE) + 1);
    *H(piece + 24) = *H(owner + 24);
    *B(piece + O_KIND) = (uint8_t)S8(owner + F_CHARACTER);
    *B(piece + 12) = (uint8_t)S8(owner + 12);
    *B(piece + 13) = *B(owner + 13);
    uint8_t b14 = *B(owner + 14);
    *B(piece + 78) = 0;
    *B(piece + 14) = b14;
    ARG(2) = owner;
    f_0890D2E0(c);
}

/* (object): a move's object's start: the next state, its owner's +24, its four tables and 0x08876998;
   no vitality, on the ground at the owner's place, facing and +292; its first frame (0x0887684C, its
   kind + 8) and 0x0891F2B0. */
SFA_FUNC(0891CF54, move_object_start) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
    *B(object + O_9) = 0;
    *H(object + 24) = *H(owner + 24);
    *W(object + O_TABLES_128) = 0x08A619B4u; *W(object + O_TABLES_200) = 0x08A61964u;
    *W(object + O_TABLES_352) = 0x08A60564u; *W(object + O_TABLES_356) = 0x08A60594u;
    ARG(0) = object; f_08876998(c);
    *H(object + 112) = 0; *B(object + O_LEVEL) = 0;
    *H(object + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    int16_t y = S16(owner + O_Y + 2);
    int32_t kind = S8(object + O_LIST_346);
    *H(object + O_Y + 2) = (uint16_t)y;
    *B(object + O_FACING) = *B(owner + O_FACING);
    *W(object + 292) = *W(owner + 292);
    ARG(0) = object; ARG(1) = (uint32_t)(kind + 8) & 0xFFFF; f_0887684C(c);
    ARG(0) = object; f_0891F2B0(c);
}

/* (mark, fighter): the side mark's start: the next state, the fighter's facing, +14, +15, +24 and +38,
   the timer and +148 cleared, colour 8; kind 3 takes the opponent's side into +13 and -1 or 0 by it
   into +12; 0x088A0594, then hidden while the fighter's +76 / +77 pair is 0, else started (0x088A0104)
   and placed (0x0889FFF4). */
SFA_FUNC(0889FF0C, side_mark_start) {
    gaddr mark = ARG(0), fighter = ARG(1);
    *B(mark + O_STATE) = (uint8_t)(*B(mark + O_STATE) + 1);
    *B(mark + O_FACING) = *B(fighter + O_FACING);
    *B(mark + 14) = *B(fighter + 14);
    *B(mark + 15) = *B(fighter + 15);
    *H(mark + 24) = *H(fighter + 24);
    int16_t h38 = S16(fighter + O_38);
    *H(mark + O_TIMER) = 0;
    *H(mark + O_38) = (uint16_t)h38;
    *W(mark + 148) = 0;
    uint32_t kind = *B(mark + O_KIND);
    *H(mark + O_COLOUR) = 8;
    if (kind == 3) {
        int32_t side = S8(*W(fighter + O_FIGHTER) + F_ID);
        *B(mark + 13) = (uint8_t)side;
        *B(mark + 12) = ((uint32_t)side & 0xFF) != 0 ? 0xFF : 0;
    }
    ARG(0) = mark; f_088A0594(c);
    uint32_t pair = (uint32_t)((S8(fighter + 76) << 8) + S8(fighter + 77)) & 0xFFFF;
    if (pair == 0) { ARG(0) = mark; f_088A0588(c); return; }
    ARG(2) = pair;
    ARG(0) = mark; ARG(1) = fighter; f_088A0104(c);
    ARG(0) = mark; ARG(1) = fighter; f_0889FFF4(c);
}

#define STEPS_FFA0     0x08A0F9A8u   /* by the byte at 0x0950FFA0 */
#define OBJECTS_2B88   0x092E2B88u   /* 32 objects of 0x94 bytes: +90 in use, +91 the kind */

/* The step the byte at 0x0950FFA0 names (STEPS_FFA0), then the step of each object of kind 0x1A in
   use among the 32 at OBJECTS_2B88. */
SFA_FUNC(0883584C, step_then_objects_1a) {
    uint32_t step = *W(STEPS_FFA0 + ((uint32_t)*B(0x0950FFA0u) << 2));
    ARG(2) = 0x0950FFA0u; ARG(3) = step; ARG(4) = STEPS_FFA0;
    rt_call_indirect(c, step);
    gaddr object = OBJECTS_2B88;
    for (uint32_t i = 0; i < 32; i++, object += 0x94)
        if (*B(object + 90) != 0 && *B(object + 91) == 0x1A) { ARG(0) = object; f_088D1564(c); }
}

void f_089CCF94(Cpu *c); void f_089CCC28(Cpu *c);

/* (effect): the next state, its owner's +12, +13, what it follows and +171, its colour (the owner's,
   or with `side` the owner's side), +148 = 3, then `then`. */
static void from_owner(Cpu *c, int side, GuestFunc then) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *H(effect + O_COLOUR) = side ? (uint16_t)(int32_t)S8(owner + F_ID) : *H(owner + O_COLOUR);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *W(effect + 148) = 3;
    *B(effect + O_171) = (uint8_t)S8(owner + O_171);
    then(c);
}
SFA_FUNC(089CCF3C, effect_from_owner_cf94) { from_owner(c, 0, f_089CCF94); }
SFA_FUNC(089CCAC0, effect_from_owner_cc28) { from_owner(c, 1, f_089CCC28); }

/* (fighter): every 8th frame a trail effect of list 0x3B, type 1 (+9 = 3, +78 = 0x4E), at its x plus
   its +0x3B8 offset on its floor, with its side (as the colour) and what it follows, its owner the
   fighter. */
SFA_FUNC(08937790, fighter_trail_3b) {
    gaddr fighter = ARG(0);
    if ((S8(GAME + G_FRAME) & 7) != 0) return;
    ARG(0) = 0x3B; ARG(1) = 1; f_08822EAC(c);
    gaddr trail = c->r[2];
    if (trail == 0) return;
    *B(trail + O_9) = 3;
    *W(trail + O_X) = *W(fighter + O_X) + *W(fighter + 0x3A0 + 24);
    *B(trail + 78) = 0x4E;
    *H(trail + O_Y + 2) = (uint16_t)S16(fighter + O_FLOOR);
    *W(trail + O_OWNER) = fighter;
    *H(trail + O_COLOUR) = (uint16_t)(int32_t)S8(fighter + F_ID);
    *W(trail + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
}

/* (effect): the next state (step cleared), shown, +78 cleared, its animation set (0x088D3B64: 0x08AA75E8,
   0x1D), then its owner's place, +24, +12, +13, facing, side (as the colour) and what it follows; +140
   = -1, +170 / +171 = 1. */
SFA_FUNC(089BEA34, effect_from_owner_1d) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + O_STATE + 1) = 0; *B(effect + 1) = 1; *B(effect + 78) = 0;
    ARG(0) = effect; ARG(1) = 0x08AA75E8u; ARG(2) = 0x1D; f_088D3B64(c);
    *W(effect + O_X) = *W(owner + O_X);
    *W(effect + O_Y) = *W(owner + O_Y);
    *B(effect + 140) = 0xFF;
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *B(effect + 170) = 1; *B(effect + O_171) = 1;
}

/* (fighter, k): a shot of list 0x2C kept at +228 (none: 0), its kind k, the fighter's +80, +121, +122,
   +139, strength, +251, +14, +24, side (as the colour) and what it follows, +346 = strength + 3k, in
   use, its owner the fighter; one more shot out. */
SFA_FUNC(089C4CFC, fighter_helper_2c) {
    gaddr fighter = ARG(0);
    uint32_t k = ARG(1) & 0xFF;
    ARG(1) = 0x2C; ARG(2) = 0; f_08822D2C(c);
    gaddr shot = c->r[2];
    if (shot != 0) {
        *W(shot + O_OWNER) = fighter;
        *B(shot + O_KIND) = (uint8_t)k;
        *B(shot + 139) = (uint8_t)S8(fighter + 139);
        *B(shot + 194) = (uint8_t)S8(fighter + 194);
        *B(shot + 121) = (uint8_t)S8(fighter + 121);
        *B(shot) = 1;
        *B(shot + 251) = (uint8_t)S8(fighter + 251);
        *H(shot + 24) = *H(fighter + 24);
        *B(fighter + F_SHOTS_OUT) = (uint8_t)(*B(fighter + F_SHOTS_OUT) + 1);
        *B(shot + 14) = *B(fighter + 14);
        *H(shot + O_COLOUR) = (uint16_t)(int32_t)S8(fighter + F_ID);
        *W(shot + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
        *B(shot + 122) = (uint8_t)S8(fighter + 122);
        *B(shot + 80) = (uint8_t)S8(fighter + 80);
        *B(shot + 346) = (uint8_t)(S8(fighter + 194) + 3 * k);
    }
    *W(fighter + F_SHOT) = shot;
}

/* ... with +171 = 1 only. */
SFA_FUNC(089CC984, effect_level_start_2) {
    gaddr effect = level_start(c, f_089CCD1C);
    *B(effect + O_171) = 1;
}

/* (object): while it matches its owner's +139 it runs its step and keeps the owner's facing and place;
   otherwise it is freed. */
static void tied_to_owner(Cpu *c, GuestFunc step) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    if (S8(object + 139) != S8(owner + 139)) { f_0882324C(c); return; }
    step(c);
    *B(object + O_FACING) = *B(owner + O_FACING);
    *W(object + O_X) = *W(owner + O_X);
    *W(object + O_Y) = *W(owner + O_Y);
}
SFA_FUNC(089B7A2C, object_tied_level_1) { tied_to_owner(c, f_089B7B14); }
SFA_FUNC(089CCB20, object_tied_level_2) { tied_to_owner(c, f_089CCD1C); }
SFA_FUNC(089CCBA4, object_tied_level_3) { tied_to_owner(c, f_089CCDE8); }

void f_0896A34C(Cpu *c);   /* (fighter): moved up or down, then along its facing */

/* (owner, shot): the shot takes the owner's +121, +122, +80, +14, facing, +12, +13, +38, place and
   strength (as +346), +255 / +347 / +112 cleared, its owner the owner; the owner's +228 = it and one
   more shot out. */
static void take_owner_xy(Cpu *c, gaddr owner, gaddr shot) {
    *B(shot + 122) = (uint8_t)S8(owner + 122);
    *B(shot + 121) = (uint8_t)S8(owner + 121);
    *B(shot + 346) = (uint8_t)S8(owner + 194);
    *B(shot + 347) = 0;
    *B(shot + 80) = (uint8_t)S8(owner + 80);
    *B(shot + 255) = 0;
    *B(shot + 14) = *B(owner + 14);
    *B(shot + O_FACING) = *B(owner + O_FACING);
    *B(shot + 12) = (uint8_t)S8(owner + 12);
    *B(shot + 13) = *B(owner + 13);
    *H(shot + O_38) = (uint16_t)S16(owner + O_38);
    *W(shot + O_X) = *W(owner + O_X);
    *H(shot + 112) = 0;
    *W(shot + O_Y) = *W(owner + O_Y);
    *W(shot + O_OWNER) = owner;
    uint32_t shots = *B(owner + F_SHOTS_OUT);
    *W(owner + F_SHOT) = shot;
    *B(owner + F_SHOTS_OUT) = (uint8_t)(shots + 1);
    ARG(1) = shots + 1; ARG(2) = shots;
}
SFA_FUNC(088F38E4, effect_take_owner_xy)   { take_owner_xy(c, ARG(0), ARG(1)); }
SFA_FUNC(08930930, effect_take_owner_xy_2) { take_owner_xy(c, ARG(0), ARG(1)); }

/* (effect): the first frame lets its owner's shot go and plays animation `anim`; later state 3 once its
   animation ends, its animation on; drawn. */
static void play_then_3(Cpu *c, uint32_t anim) {
    gaddr effect = ARG(0);
    if (*B(effect + O_STATE + 1) == 0) {
        *B(effect + O_STATE + 1) = 1;
        *W(*W(effect + O_OWNER) + F_SHOT) = 0;
        ARG(1) = anim; f_0887684C(c);
    } else {
        if (S8(effect + 75) & 0x80) {
            *B(effect + O_STATE) = 3; *B(effect + O_STATE + 1) = 0;
            *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
        }
        f_088768F0(c);
    }
    ARG(0) = effect; f_08821424(c);
}
SFA_FUNC(0892897C, effect_play_9) { play_then_3(c, 9); }
SFA_FUNC(08965EA4, effect_play_6) { play_then_3(c, 6); }

/* (fighter): the next step at once with +123 set, else when +83 counts down to 0 (then +83 again from
   0x08A8B8C8 by its strength and +123 cleared); then 0x0896A34C. */
SFA_FUNC(08968850, object_countdown_step) {
    gaddr object = ARG(0);
    if (S8(object + 123) != 0) *B(object + O_STATE + 3) = (uint8_t)(*B(object + O_STATE + 3) + 1);
    else {
        int8_t t = (int8_t)(S8(object + 83) - 1);
        *B(object + 83) = (uint8_t)t;
        if (t == 0) {
            *B(object + O_STATE + 3) = (uint8_t)(*B(object + O_STATE + 3) + 1);
            *B(object + 83) = *B(0x08A8B8C8u + (uint32_t)(int32_t)S8(object + 194));
            *B(object + 123) = 0;
        }
    }
    f_0896A34C(c);
}

/* (owner): six effects of list 0x27, type 0xD, for the owner, all with one +139 picked at random from
   0x08A8E014's eight. */
SFA_FUNC(0896F498, effects_make_six) {
    gaddr owner = ARG(0);
    int32_t pick = S8(0x08A8E014u + (random_number(c) & 7));
    for (int i = 0; i < 6; i++) {
        ARG(0) = 0x27; ARG(1) = 0xD; f_08822EAC(c);
        gaddr effect = c->r[2];
        if (effect != 0) { *W(effect + O_OWNER) = owner; *B(effect + 139) = (uint8_t)pick; }
    }
}

/* (piece, n): a piece flies off by its kind (nothing below 19): 19 and 20 up and to one side (20 faces
   right), 21 and 22 straight up or down, the others across; the speeds doubled by its +73, mirrored by
   its +78, its place shaken by a random amount. It gets 0x30 frames. Returns n plus its +73 (n for the
   kinds below 19). */
SFA_FUNC(0887EC58, piece_fly_off) {
    gaddr piece = ARG(0);
    uint32_t n = ARG(1);
    uint32_t kind = *B(piece + O_KIND);
    if (kind < 19) { RETURN(n); return; }
    uint32_t shift = (uint32_t)S8(piece + O_LEVEL) & 31;
    if (kind == 0x13 || kind == 0x14) {
        int32_t x = S16(piece + O_X + 2);
        uint32_t vy;
        int32_t shake;
        if (kind == 0x13) { vy = 0x48000u << shift; shake = -0x80; }
        else { *B(piece + O_FACING) = 1; vy = 0xFFFB8000u << shift; shake = 0x80; }
        uint32_t vx = 0x90000u << shift;
        int32_t dx = -0x100;
        if (S8(piece + 78) != 0) { vx = 0 - vx; vy = 0 - vy; dx = 0x100; shake = -shake; }
        *W(piece + O_SPEED_X) = vx;
        *W(piece + O_SPEED_Y) = vy;
        *H(piece + O_X + 2) = (uint16_t)(x + dx);
        *H(piece + O_Y + 2) = (uint16_t)(((uint32_t)shake + random_with_a0(c, vy)) & 0xFF);
    } else if (kind == 0x15 || kind == 0x16) {
        int32_t x = S16(piece + O_X + 2);
        uint32_t vy = (kind == 0x15 ? 0xFFFA0000u : 0x60000u) << shift;
        *W(piece + O_SPEED_X) = 0;
        *W(piece + O_SPEED_Y) = vy;
        *H(piece + O_X + 2) = (uint16_t)((uint32_t)x + (random_with_a0(c, vy) & 0xFF));
    } else {
        *W(piece + O_SPEED_Y) = 0;
        uint32_t vx = 0x90000u << shift;
        int32_t x = -0x100;
        if (S8(piece + 78) != 0) { vx = 0 - vx; x = 0x100; }
        *W(piece + O_SPEED_X) = vx;
        *H(piece + O_X + 2) = (uint16_t)x;
        int32_t y = S16(piece + O_Y + 2);
        *H(piece + O_Y + 2) = (uint16_t)((uint32_t)y + (random_with_a0(c, vx) & 0x7F));
    }
    n += (uint32_t)(int32_t)S8(piece + O_LEVEL);
    *H(piece + O_TIMER) = 0x30;
    RETURN(n);
}

void f_0891D014(Cpu *c);   /* (fighter, n): the meter */
void f_0887C408(Cpu *c);   /* (fighter, side, n): a cue */

/* (object): follows its owner's move, unless the fight is halted: once the owner's state no longer
   matches what it kept (+336 .. +339) it goes on to its next state. Else it stays on the owner and by
   its step: waits for the owner's cue to end; the meter by 5; the owner's +0x338 up to 7, the meter by
   0x12, an object of list 0x29, type 3, at the place of +340 with the owner's looks, and the cue 0x222;
   the meter by 5 and the cue 0x223 (steps 3 and 4). Drawn last. */
SFA_FUNC(0891F2B0, object_follow_move) {
    gaddr object = ARG(0);
    if (!fight_halted()) {
        gaddr owner = *W(object + O_OWNER);
        uint32_t now = ((uint32_t)*B(owner + 4) << 24) | ((uint32_t)*B(owner + 5) << 16) | ((uint32_t)*B(owner + 6) << 8);
        uint32_t kept = ((uint32_t)*B(object + 336) << 24) | ((uint32_t)*B(object + 337) << 16) |
                        ((uint32_t)*B(object + 338) << 8) | *B(object + 339);
        if (now != kept) { *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1); return; }
        *H(object + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
        int16_t y = S16(owner + O_Y + 2);
        uint32_t step = *B(object + O_STATE + 1);
        *H(object + O_Y + 2) = (uint16_t)y;
        *B(object + O_FACING) = *B(owner + O_FACING);
        if (step == 0) {
            if (S8(owner + 77) >= 0) *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
        } else if (step == 1) {
            *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
            ARG(0) = owner; ARG(1) = 5; f_0891D014(c);
        } else if (step == 2) {
            uint32_t v = *B(owner + 0x334 + 4);
            if (v != 7) *B(owner + 0x334 + 4) = (uint8_t)(v + 1);
            *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
            ARG(0) = owner; ARG(1) = 0x12; f_0891D014(c);
            gaddr at = *W(object + 340);
            ARG(0) = 0x29; ARG(1) = 3; f_08822EAC(c);
            gaddr made = c->r[2];
            if (made != 0) {
                *W(made + O_X) = *W(at + O_X); *W(made + O_Y) = *W(at + O_Y);
                *B(made + O_FACING) = *B(owner + O_FACING); *B(made + 14) = *B(owner + 14);
                *H(made + 24) = *H(owner + 24);
                *B(made + 12) = (uint8_t)S8(owner + 12); *B(made + 13) = *B(owner + 13);
                *H(made + O_COLOUR) = *H(owner + O_COLOUR);
                *W(made + O_FOLLOWS) = *W(owner + O_FOLLOWS);
            }
            ARG(2) = 0x222; ARG(0) = owner; ARG(1) = (uint32_t)(int32_t)S8(owner + F_ID); f_0887C408(c);
        } else if (step == 3 || step == 4) {
            *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
            ARG(0) = owner; ARG(1) = 5; f_0891D014(c);
            ARG(2) = 0x223; ARG(0) = owner; ARG(1) = (uint32_t)(int32_t)S8(owner + F_ID); f_0887C408(c);
        }
    }
    ARG(0) = object; f_08821424(c);
}

void f_0891C6C4(Cpu *c);   /* (effect, timer) */
void f_0891E940(Cpu *c);

/* (effect): unless the fight is halted: its first frame sets a 2-frame count and 0x0891C6C4; then when
   the count runs out it starts again (+0 = 1, state 1 / 0 / 1 / 0, its pictures 0x0891CCEC), and its
   animation on each frame. Always drawn. */
SFA_FUNC(0891C918, effect_countdown_restart) {
    gaddr effect = ARG(0);
    if (!fight_halted()) {
        uint32_t part = *B(effect + O_STATE + 2);
        if (part == 0) {
            *B(effect + O_STATE + 2) = 1;
            *B(effect + O_TIMER) = 2;
            ARG(1) = effect + O_TIMER; f_0891C6C4(c);
        } else if (part == 1) {
            uint32_t v = (uint32_t)(S8(effect + O_TIMER) - 1);
            *B(effect + O_TIMER) = (uint8_t)v;
            ARG(1) = v;
            if ((int8_t)v == 0) {
                *B(effect) = 1;
                *B(effect + O_STATE) = 1; *B(effect + O_STATE + 1) = 0;
                *B(effect + O_STATE + 2) = 1; *B(effect + O_STATE + 3) = 0;
                ARG(0) = effect; f_0891CCEC(c);
            }
            ARG(0) = effect; f_088768F0(c);
        }
    }
    ARG(0) = effect; f_08821424(c);
}

/* (effect): part 0 counts its timer down to part 1 (timer 8) with 0x0891E940 each frame; part 1 counts it
   down to the next state, flickering (+123 ^ 1) on odd counts; animated in both. */
SFA_FUNC(0891E71C, effect_count_flicker) {
    gaddr effect = ARG(0);
    uint32_t part = *B(effect + O_STATE + 2);
    if (part == 0) {
        int16_t t = (int16_t)(S16(effect + O_TIMER) - 1);
        *H(effect + O_TIMER) = (uint16_t)t;
        if (t < 0) { *B(effect + O_STATE + 2) = 1; *H(effect + O_TIMER) = 8; }
        f_0891E940(c);
        ARG(0) = effect; f_088219B0(c);
    } else if (part == 1) {
        int16_t t = (int16_t)(S16(effect + O_TIMER) - 1);
        *H(effect + O_TIMER) = (uint16_t)t;
        if (t < 0) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
        if (S16(effect + O_TIMER) & 1) *B(effect + 123) = (uint8_t)(S8(effect + 123) ^ 1);
        f_088219B0(c);
    }
}

/* (effect): hidden unless its owner is its character with a level: then at the owner's place, facing,
   +12 and +13, shown; a new level (+78) takes its animation from 0x08A6F05C, else animated. No level
   clears +78. */
SFA_FUNC(0893B508, effect_owner_level) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + 1) = 0;
    if ((uint32_t)S8(owner + F_CHARACTER) != *B(effect + O_KIND)) return;
    uint32_t level = *B(*W(owner + 296) + 10);
    if (level == 0) { *B(effect + 78) = 0; return; }
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 1) = 1;
    *B(effect + 13) = *B(owner + 13);
    level = *B(*W(owner + 296) + 10);
    if ((uint32_t)S8(effect + 78) == level) { ARG(0) = effect; f_088219B0(c); return; }
    *B(effect + 78) = (uint8_t)level;
    ARG(0) = effect; ARG(1) = *W(0x08A6F05Cu + 4 * level); f_0882196C(c);
}

void f_088D3B50(Cpu *c);   /* (effect): whether to skip its step */

#define STEPS_7250     0x08AA7250u   /* 0x089B78FC's steps by its state */
#define PLACE_ROWS     0x08A24698u   /* 8 bytes by the timer: x and y */
#define ROWS_TIMER     0x08A24840u   /* 4 bytes by the timer: x and y */
#define ROWS_78        0x08A248E8u   /* 4 bytes by +78: x and y */

/* (effect): follows its fighter: state 3 with it, its step on while the fighter is in state 2, at the
   fighter's place plus its own +112 / +114; animated and drawn. */
SFA_FUNC(08981120, effect_follow_owner_92) {
    gaddr effect = ARG(0), fighter = *W(effect + O_FIGHTER);
    if (*B(fighter + 4) == 3) *B(effect + O_STATE) = 3;
    if (*B(fighter + 4) == 2) *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
    *H(effect + O_X + 2) = (uint16_t)(S16(effect + 112) + S16(fighter + O_X + 2));
    *H(effect + O_Y + 2) = (uint16_t)(S16(effect + 114) + S16(fighter + O_Y + 2));
    f_088219B0(c);
    ARG(0) = effect; f_088215C4(c);
}

/* (effect, owner): the next state, the owner's +12, +13, +14, +24 and character (as its level); with a
   kind, +78 = kind + 0x12, shown, and the animation 0x08A98E78 names by +78. */
SFA_FUNC(0899CFD0, effect_take_owner_char) {
    gaddr effect = ARG(0), owner = ARG(1);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + O_LEVEL) = (uint8_t)S8(owner + F_CHARACTER);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    uint32_t kind = *B(effect + O_KIND);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + 78) = 0;
    *B(effect + 14) = *B(owner + 14);
    if (kind == 0) return;
    *B(effect + 78) = (uint8_t)(kind + 0x12);
    *B(effect + 1) = 1;
    ARG(0) = effect; ARG(1) = *W(0x08A98E78u + ((uint32_t)(int32_t)S8(effect + 78) << 2)); f_0882196C(c);
}

/* (marker): the next state once its fighter has left part 8; while in it, at the fighter's place, in
   use as 1 (2 with no box level) and the first frame by the box's +10. */
SFA_FUNC(089B2C10, marker_box_flag) {
    gaddr marker = ARG(0), fighter = *W(marker + O_OWNER);
    if (*B(fighter + 6) != 8) { *B(marker + O_STATE) = (uint8_t)(*B(marker + O_STATE) + 1); return; }
    *H(marker + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
    *H(marker + O_Y + 2) = (uint16_t)S16(fighter + O_Y + 2);
    *B(marker) = *B(*W(fighter + 296) + 10) != 0 ? 1 : 2;
    ARG(0) = marker; ARG(1) = *B(*W(fighter + 296) + 10); f_0887684C(c);
}

/* (effect): +24 and +140 (one less) from its owner; unless 0x088D3B50 says so its step by its state
   (STEPS_7250); from +78 = 7 it becomes the owner's opponent's +56. */
SFA_FUNC(089B78FC, effect_step_7250) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 140) = (uint8_t)(S8(owner + 140) - 1);
    f_088D3B50(c);
    if (c->r[2] == 0) step_from(c, effect, STEPS_7250, O_STATE);
    if (S8(effect + 78) >= 7) *W(*W(owner + O_FIGHTER) + 56) = effect;
}

/* (owner, type, a, b): an effect of list 5 of the type at the owner's fighter (its x, floor, facing bit
   0 and +14), +9 = a, +78 = b, +12 cleared and +24 the owner's. */
SFA_FUNC(0887E664, effect_make_5) {
    gaddr owner = ARG(0);
    uint32_t type = ARG(1) & 0xFF, a = ARG(2) & 0xFF, b = ARG(3) & 0xFF;
    ARG(0) = 5; ARG(1) = type; f_08822EAC(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    gaddr fighter = *W(owner + O_FIGHTER);
    *B(effect + O_9) = (uint8_t)a;
    *B(effect + 14) = *B(fighter + 14);
    *B(effect + 78) = (uint8_t)b;
    *H(effect + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(fighter + O_FLOOR);
    *B(effect + O_FACING) = (uint8_t)(*B(fighter + O_FACING) & 1);
    *B(effect + 12) = 0;
    *H(effect + 24) = *H(owner + 24);
}

/* (effect): its timer (+83) counted down to 0; placed at its owner's whole x / y plus its own +112
   (turned with the owner's facing, which it takes) / +114 and the PLACE_ROWS row by the timer. */
SFA_FUNC(0887FBE8, effect_place_by_timer) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    int32_t t = S8(effect + 83);
    if (t != 0) { t -= 1; *B(effect + 83) = (uint8_t)t; }
    gaddr row = PLACE_ROWS + ((uint32_t)t << 3);
    uint32_t facing = *B(owner + O_FACING);
    *B(effect + O_FACING) = (uint8_t)facing;
    uint32_t dx = (uint32_t)(int32_t)S16(effect + 112);
    if (facing != 0) dx = 0u - dx;
    *W(effect + O_X) = (*W(owner + O_X) & 0xFFFF0000u) + (dx << 16) + *W(row);
    *W(effect + O_Y) = (*W(owner + O_Y) & 0xFFFF0000u) + ((uint32_t)(int32_t)S16(effect + 114) << 16) + *W(row + 4);
    ARG(1) = *W(effect + O_Y);
}

/* (effect, owner): placed at the owner's place plus the ROWS_TIMER row by its timer (x turned with the
   owner's facing) and the ROWS_78 row by its +78. */
SFA_FUNC(088804E0, effect_place_two_rows) {
    gaddr effect = ARG(0), owner = ARG(1);
    gaddr r1 = ROWS_TIMER + ((uint32_t)(int32_t)S16(effect + O_TIMER) << 2);
    int32_t y = (int16_t)(S16(owner + O_Y + 2) + S16(r1 + 2));
    int32_t dx = S16(r1);
    if (*B(owner + O_FACING) != 0) dx = (int16_t)-dx;
    gaddr r2 = ROWS_78 + ((uint32_t)(int32_t)S8(effect + 78) << 2);
    *H(effect + O_X + 2) = (uint16_t)((int16_t)(dx + S16(owner + O_X + 2)) + S16(r2));
    *H(effect + O_Y + 2) = (uint16_t)(y + S16(r2 + 2));
}

void f_0891CCEC(Cpu *c);   /* (object): object_pictures_by */
void f_0891CD58(Cpu *c);
void f_0891D41C(Cpu *c);   /* (copy, +24) */

#define SHOT_SPEEDS_3  0x08A64520u   /* a word by strength; the fourth for +347 */

/* (shot): the next state, +9, kind, rise and +83 cleared, its owner's +24, its pictures (+200) and
   tables (+352 / +356), +0x6C .. +0x6F = 5 / 0 / 0xB / 0; its speed by strength (+347 set: the fourth,
   +344 = 1; else +344 = 3) along its facing; its first frame (0x0887684C, 2), its pictures and
   0x0891CD58. */
SFA_FUNC(0891C5CC, projectile_start_3) {
    gaddr shot = ARG(0), owner = *W(shot + O_OWNER);
    *B(shot + O_STATE) = (uint8_t)(*B(shot + O_STATE) + 1);
    *B(shot + O_9) = 0;
    *H(shot + 24) = *H(owner + 24);
    *W(shot + O_TABLES_200) = 0x08A612E0u;
    *W(shot + O_TABLES_352) = 0x08A60564u;
    *W(shot + O_TABLES_356) = 0x08A60594u;
    *W(shot + O_SPEED_Y) = 0;
    *B(shot + 0x53) = 0;
    *B(shot + O_KIND) = 0;
    *B(shot + 0x6C) = 5; *B(shot + 0x6E) = 0xB; *B(shot + 0x6D) = 0; *B(shot + 0x6F) = 0;
    uint32_t speed;
    if (S8(shot + 347) != 0) { *B(shot + 344) = 1; speed = *W(SHOT_SPEEDS_3 + 0xC); }
    else { *B(shot + 344) = 3; speed = *W(SHOT_SPEEDS_3 + ((uint32_t)S8(shot + O_LIST_346) << 2)); }
    *W(shot + O_SPEED_X) = *B(shot + O_FACING) != 0 ? speed : (uint32_t)-(int32_t)speed;
    ARG(0) = shot; ARG(1) = 2; f_0887684C(c);
    ARG(0) = shot; f_0891CCEC(c);
    ARG(0) = shot; f_0891CD58(c);
}

/* (effect): hidden, and gone once its owner is no longer its character; with a level (the owner's
   +296's +10, or +11 with +83 set) at the owner's place and facing and shown, a new one (+78) taking
   its animation from 0x08A8C90C, then animated. No level clears +78. */
SFA_FUNC(08971E7C, effect_owner_level_5) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + 1) = 0;
    if ((uint32_t)S8(owner + F_CHARACTER) != *B(effect + O_KIND)) { *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); return; }
    uint32_t level = S8(effect + 0x53) != 0 ? *B(*W(owner + 296) + 11) : *B(*W(owner + 296) + 10);
    if (level == 0) { *B(effect + 78) = 0; return; }
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(effect + 1) = 1;
    if ((uint32_t)S8(effect + 78) != level) {
        *B(effect + 78) = (uint8_t)level;
        ARG(0) = effect; ARG(1) = *W(0x08A8C90Cu + (level << 2)); f_0882196C(c);
    }
    ARG(0) = effect; f_088219B0(c);
}

/* (copy): the next state, +9 = 1, +112 = 0xFFF, +116 / +123 / +127 / +0x153 cleared, +0x152 = 0x20,
   +348 its +13, +20 = 0xFF, +344 = -1, its owner's +24 (0x0891D41C), the owner's picture table's first
   and fifth words as its tables, its own pictures, its palette for the frame and its box (+296) the
   +356 entry for its frame. */
SFA_FUNC(0891D080, fighter_copy_start) {
    gaddr copy = ARG(0), owner = *W(copy + O_OWNER);
    *B(copy + O_STATE) = (uint8_t)(*B(copy + O_STATE) + 1);
    *B(copy + O_9) = 1;
    *H(copy + 112) = 0xFFF;
    *B(copy + 123) = 0; *B(copy + 116) = 0;
    *B(copy + 0x153) = 0; *B(copy + 127) = 0;
    *B(copy + 0x152) = 0x20;
    *B(copy + 348) = *B(copy + 13);
    *H(copy + 20) = 0xFF;
    *B(copy + 344) = 0xFF;
    uint32_t h24 = *H(owner + 24);
    *H(copy + 24) = (uint16_t)h24;
    ARG(0) = copy; ARG(1) = h24; f_0891D41C(c);
    *W(copy + O_TABLES_352) = *W(*W(owner + F_DATA));
    *W(copy + O_TABLES_356) = *W(*W(owner + F_DATA) + 16);
    *W(copy + O_TABLES_128) = 0x08A6256Cu;
    *W(copy + O_TABLES_200) = 0x08A619C8u;
    ARG(0) = copy; f_08876998(c);
    ARG(0) = copy; f_0887CA88(c);
    ARG(0) = copy; ARG(1) = c->r[2]; f_0887CAF4(c);
    *W(copy + 296) = *W(copy + O_TABLES_356) + 12u * *H(*W(copy + 28) + 8);
}

/* (effect): halted it is only drawn (+9 its +77 halved); while its owner
   is in state 1 / 0 / 8 (its +76 not negative) for its timer's frames it sits on the owner, animated,
   +9 = +77 / 2, drawn; otherwise gone (the next state). */
SFA_FUNC(089B3AF8, effect_on_owner_timed) {
    gaddr effect = ARG(0);
    if (fight_halted()) {
        *B(effect + O_9) = (uint8_t)(S8(effect + 77) >> 1);
        f_088215C4(c);
        return;
    }
    gaddr owner = *W(effect + O_OWNER);
    int on = 0;
    if (S8(owner + 76) >= 0 && *B(owner + 4) == 1 && *B(owner + 5) == 0 && *B(owner + 6) == 8) {
        int8_t t = (int8_t)(S8(effect + O_TIMER) - 1);
        *B(effect + O_TIMER) = (uint8_t)t;
        on = t >= 0;
    }
    if (!on) { *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); return; }
    f_088219B0(c);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(effect + O_9) = (uint8_t)(S8(effect + 77) >> 1);
    ARG(0) = effect; f_088215C4(c);
}

/* (effect): gone once its +139 no longer matches its owner's; else shown at the owner's x plus its
   +268 and its y, facing and +24, with its picture number the owner's less 0x2B3. */
SFA_FUNC(089CCC28, effect_on_owner_268) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    if (S8(effect + 139) != S8(owner + 139)) { f_0882324C(c); return; }
    *B(effect + 1) = 1;
    *H(effect + 24) = *H(owner + 24);
    *H(effect + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + S16(owner + 268));
    *W(effect + O_Y) = *W(owner + O_Y);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    gaddr picture = *W(owner + 28);
    if (picture != 0) *H(effect + O_PICTURE_NO) = (uint16_t)(*H(picture + 4) - 0x2B3);
}

/* (effect): the first frame plays 0x0887684C (6) and is drawn; later, unless the fight is halted, the
   next state while its animation runs (+75 not negative) and its animation on; drawn. */
SFA_FUNC(08900B2C, effect_play_6_on) {
    gaddr effect = ARG(0);
    if (*B(effect + O_STATE + 2) == 0) {
        *B(effect + O_STATE + 2) = 1;
        ARG(1) = 6; f_0887684C(c);
        ARG(0) = effect; f_08821424(c);
        return;
    }
    if (!fight_halted()) {
        if (S8(effect + 75) >= 0) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
        f_088768F0(c);
    }
    ARG(0) = effect; f_08821424(c);
}

/* (owner, shot): as 0x088F38E4, and +260 = 0xA, +311 / +312 = 2. */
SFA_FUNC(08903620, effect_take_owner_xy_3) {
    gaddr owner = ARG(0), shot = ARG(1);
    take_owner_xy(c, owner, shot);
    ARG(1) = shot;   /* left as the PSP code leaves it */
    *B(shot + 260) = 0xA;
    *B(shot + 311) = 2; *B(shot + 312) = 2;
    ARG(0) = 0xA; ARG(2) = 2;
}

/* (effect): the first frame lets its owner's shot go and plays 0x0887684C (6 plus +346, or plus +77
   with a kind); later state 3 once its animation ends, its animation on; drawn. */
SFA_FUNC(08933288, effect_play_by_level) {
    gaddr effect = ARG(0);
    if (*B(effect + O_STATE + 1) == 0) {
        *B(effect + O_STATE + 1) = 1;
        *W(*W(effect + O_OWNER) + F_SHOT) = 0;
        int32_t k = *B(effect + O_KIND) == 0 ? S8(effect + O_LIST_346) : S8(effect + 77);
        ARG(1) = (uint32_t)(k + 6) & 0xFFFF; f_0887684C(c);
    } else {
        if (S8(effect + 75) < 0) {
            *B(effect + O_STATE) = 3; *B(effect + O_STATE + 1) = 0;
            *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
        }
        f_088768F0(c);
    }
    ARG(0) = effect; f_08821424(c);
}

/* (effect): while its owner is in state 1 / 0 / 8 (and the fight is not halted), animated and 0x20 to
   the owner's side (+78 picks which); once the owner leaves it, the next state and not drawn; else
   drawn. */
SFA_FUNC(088F1C48, effect_beside_owner) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    if (S8(BATTLE + B_HALTED) == 0) {
        if (*B(owner + 4) == 1 && *B(owner + 5) == 0 && *B(owner + 6) == 8) {
            f_088219B0(c);
            int32_t x = S16(owner + O_X + 2);
            *H(effect + O_X + 2) = (uint16_t)(S8(effect + 78) != 0 ? x - 0x20 : x + 0x20);
        } else {
            *B(effect + O_STATE + 1) = 0;
            *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
            return;
        }
    }
    ARG(0) = effect; f_08821424(c);
}

/* (owner): two effects of list 8, 0x20 either side of it (facing and +78 = 0 / 1), +12 / +13 cleared,
   its +14 and y, its owner the owner; the second only when the first is made. */
SFA_FUNC(088F1DBC, effects_make_two_8) {
    gaddr owner = ARG(0);
    for (uint32_t side = 0; side < 2; side++) {
        ARG(0) = 8; ARG(1) = 0; f_08822EAC(c);
        gaddr effect = c->r[2];
        if (effect == 0) return;
        *B(effect + 12) = 0; *B(effect + 13) = 0;
        *B(effect + 14) = *B(owner + 14);
        *B(effect + O_FACING) = (uint8_t)side;
        *H(effect + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + (side ? -0x20 : 0x20));
        *B(effect + 78) = (uint8_t)side;
        *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
        *W(effect + O_OWNER) = owner;
    }
}

#define LAUNCH_PICK    0x08B03F9Cu   /* s16: the launch picked */
#define LAUNCH_ROWS_8  0x08A5AFC8u   /* 16 bytes each: x speed, x slowing, y speed, y slowing */

/* (object): one of 8 launches at random (its number kept at LAUNCH_PICK), the x ones turned (~) when
   it faces left. */
SFA_FUNC(089133E8, object_random_launch) {
    gaddr object = ARG(0);
    *H(LAUNCH_PICK) = (uint16_t)(random_number(c) & 7);
    gaddr row = LAUNCH_ROWS_8 + ((uint32_t)(int32_t)S16(LAUNCH_PICK) << 4);
    *W(object + O_SPEED_X) = *W(row);
    *W(object + O_BRAKE_X) = *W(row + 4);
    *W(object + O_SPEED_Y) = *W(row + 8);
    *W(object + O_BRAKE_Y) = *W(row + 12);
    if (*B(object + O_FACING) != 0) {
        *W(object + O_SPEED_X) = ~*W(object + O_SPEED_X);
        *W(object + O_BRAKE_X) = ~*W(object + O_BRAKE_X);
    }
}

/* (effect): as 0x089A2434 with the animation 0x08A9B2BC names. */
SFA_FUNC(089A2338, effect_two_stage_end) {
    gaddr effect = ARG(0);
    uint32_t again = *B(effect + O_STATE + 3);
    if (S8(effect + 75) >= 0) {
        f_088219B0(c);
        ARG(0) = effect; f_08821424(c);
    } else if (again != 0) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    else {
        *B(effect + O_STATE + 3) = 1;
        if (S8(effect + O_LEVEL) != 0) {
            *H(effect + O_Y + 2) = (uint16_t)(S16(effect + O_Y + 2) - 0x10);
            ARG(1) = *W(0x08A9B2B0u + 12); f_0882196C(c);
        } else *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    }
}

#define STEPS_E078     0x08A8E078u   /* 0x0896FBE8's steps by +5 */
#define ROWS_D684      0x08A9D684u   /* 16 bytes by the timer: x speed, x slowing, y speed, y slowing */

/* (effect): its step by +5 (STEPS_E078) unless the fight is halted; halted it is only drawn (when in
   use). */
SFA_FUNC(0896FBE8, effect_step_e078) {
    gaddr effect = ARG(0);
    if (!fight_halted()) {
        gaddr step = *W(STEPS_E078 + ((uint32_t)*B(effect + O_STATE + 1) << 2));
        ARG(1) = step;
        rt_call_indirect(c, step);
    } else if (*B(effect) != 0) f_08821424(c);
}

/* (effect): 0x0896F62C; falling onto its floor it lands (state 2); its animation on and drawn. */
SFA_FUNC(0896FF9C, effect_fall_land) {
    gaddr effect = ARG(0);
    f_0896F62C(c);
    if ((int32_t)*W(effect + O_SPEED_Y) < 0 && (int32_t)*H(effect + O_FLOOR) >= (int32_t)*H(effect + O_Y + 2)) {
        *B(effect + O_STATE) = 2; *B(effect + O_STATE + 1) = 0;
        *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
    }
    ARG(0) = effect; f_088768F0(c);
    ARG(0) = effect; f_08821424(c);
}

/* (effect): +83 counts down (the next state when it goes negative); drawn on alternate frames. */
SFA_FUNC(0897041C, effect_countdown_blink) {
    gaddr effect = ARG(0);
    int8_t v = (int8_t)(S8(effect + 83) - 1);
    *B(effect + 83) = (uint8_t)v;
    if (v < 0) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    if (((S8(GAME + G_FRAME) + S8(GAME + 66)) & 1) != 0) f_08821424(c);
}

/* (effect): it moves by its rise (itself slowed); below y 40 the next step from y 40 at 2.0 up slowing by
   0x4000. Then its animation on. */
SFA_FUNC(08980B5C, effect_rise) {
    gaddr effect = ARG(0);
    uint32_t step = *W(effect + O_SPEED_Y);
    *W(effect + O_Y) = *W(effect + O_Y) + step;
    *W(effect + O_SPEED_Y) = step + *W(effect + O_BRAKE_Y);
    if (S16(effect + O_Y + 2) < 40) {
        *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
        *W(effect + O_Y) = 0x280000;
        *W(effect + O_SPEED_Y) = 0x20000;
        *W(effect + O_BRAKE_Y) = 0xFFFFC000u;
    }
    f_088768F0(c);
}

/* (effect): its speeds and slowing from the ROWS_D684 row by its timer, x turned when it faces left. */
SFA_FUNC(089A45C8, effect_steps_from_row) {
    gaddr effect = ARG(0);
    gaddr row = ROWS_D684 + ((uint32_t)(int32_t)S16(effect + O_TIMER) << 4);
    uint32_t facing = *B(effect + O_FACING);
    if (facing == 0) {
        *W(effect + O_SPEED_X) = 0u - *W(row);
        *W(effect + O_BRAKE_X) = 0u - *W(row + 4);
    } else {
        *W(effect + O_SPEED_X) = *W(row);
        *W(effect + O_BRAKE_X) = *W(row + 4);
    }
    *W(effect + O_SPEED_Y) = *W(row + 8);
    *W(effect + O_BRAKE_Y) = *W(row + 12);
    ARG(1) = *W(row + 12); ARG(2) = row; ARG(3) = facing;
}

void f_089B29F8(Cpu *c);

#define STEPS_E054     0x08A8E054u   /* 0x0896F8C4's steps by +5 */

/* (effect): its step by +5 (STEPS_E054) and drawn; while the fight is halted only drawn (when in use). */
SFA_FUNC(0896F8C4, effect_step_e054) {
    gaddr effect = ARG(0);
    if (fight_halted()) { if (*B(effect) != 0) f_08821424(c); return; }
    step_from(c, effect, STEPS_E054, O_STATE + 1);
    ARG(0) = effect; f_08821424(c);
}

/* (effect): thrown: 2.5 back slowing by 0x500, 6.0 up falling by 0xE000, +112 = 6 (all turned when it
   faces left), +114 = 6; the animation 0x08A90F94 names. */
SFA_FUNC(08980E14, effect_thrown_2) {
    gaddr effect = ARG(0);
    *W(effect + O_SPEED_X) = 0xFFFD8000u;
    *W(effect + O_BRAKE_X) = 0x500;
    *W(effect + O_SPEED_Y) = 0x60000;
    *W(effect + O_BRAKE_Y) = 0xFFFF2000u;
    *H(effect + 112) = 6;
    *H(effect + 114) = 6;
    if (*B(effect + O_FACING) == 0) {
        *W(effect + O_SPEED_X) = 0x28000;
        *W(effect + O_BRAKE_X) = 0xFFFFFB00u;
        *H(effect + 112) = 0xFFFA;
    }
    ARG(1) = *W(0x08A90CF0u + 676); f_0882196C(c);
}

/* (effect): unless the fight is halted 0x089B29F8, then the next state once its animation ends, else
   animated and drawn; halted only drawn. */
SFA_FUNC(089B3554, effect_step_29f8) {
    gaddr effect = ARG(0);
    if (fight_halted()) { f_088215C4(c); return; }
    f_089B29F8(c);
    if (S8(effect + 75) < 0) { *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); return; }
    ARG(0) = effect; f_088219B0(c);
    ARG(0) = effect; f_088215C4(c);
}

/* (marker): follows its fighter's box level at `at` (its +296's +10 or +11): hidden with none; shown
   with one, and a new one taken (+78) and set up (0x088D3B64 with 0x08AA75E8), an unchanged one
   0x088D3B88. */
static void marker_follow(Cpu *c, uint32_t at) {
    gaddr marker = ARG(0), fighter = *W(marker + O_OWNER);
    uint32_t v = *B(*W(fighter + 296) + at);
    ARG(1) = 0x08AA75E8u;
    if (v == 0) { *B(marker + 1) = 0; *B(marker + 78) = 0; return; }
    *B(marker + 1) = 1;
    v = *B(*W(fighter + 296) + at);
    if ((uint32_t)(int32_t)S8(marker + 78) != v) { *B(marker + 78) = (uint8_t)v; ARG(2) = v; f_088D3B64(c); }
    else { ARG(2) = fighter; f_088D3B88(c); }
}
SFA_FUNC(089BE714, marker_follow_10) { marker_follow(c, 10); }
SFA_FUNC(089BE790, marker_follow_11) { marker_follow(c, 11); }

void f_08904F84(Cpu *c); void f_08933288(Cpu *c); void f_08965F58(Cpu *c);

/* (effect): state 1, +9 cleared, +344 = -1, its owner's +24, colour and what it follows, its four
   tables, 0x08876998, +73 cleared, +112 = 0xFF, its first frame (0x0887684C, 0) and 0x08904F84. */
SFA_FUNC(08904EDC, effect_tables_set_4) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = 1; *B(effect + O_9) = 0;
    *B(effect + 344) = 0xFF;
    *H(effect + 24) = *H(owner + 24);
    *H(effect + O_COLOUR) = *H(owner + O_COLOUR);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *W(effect + O_TABLES_128) = 0x08A4C6E8u;
    *W(effect + O_TABLES_200) = 0x08A4C6B0u;
    ARG(0) = effect; f_08876998(c);
    *B(effect + O_LEVEL) = 0;
    *H(effect + 112) = 0xFF;
    *W(effect + O_TABLES_352) = 0x08A4C0B4u;
    *W(effect + O_TABLES_356) = 0x08A4C0B8u;
    ARG(0) = effect; ARG(1) = 0; f_0887684C(c);
    ARG(0) = effect; f_08904F84(c);
}

/* (effect): unless the fight is halted it ends (state 2, then 0x08933288) once its animation ends (with
   a kind) or its +139 counts down to 0 (without one); otherwise 0x088764A8. */
SFA_FUNC(089330DC, effect_end_by_kind) {
    gaddr effect = ARG(0);
    int end = 0;
    if (!fight_halted()) {
        if (*B(effect + O_KIND) != 0) end = S8(effect + 75) < 0;
        else {
            int8_t t = (int8_t)(S8(effect + 139) - 1);
            *B(effect + 139) = (uint8_t)t;
            end = t == 0;
        }
    }
    if (!end) { f_088764A8(c); return; }
    *B(effect + O_STATE) = 2; *B(effect + O_STATE + 1) = 0;
    *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
    f_08933288(c);
}

/* (effect): as 0x08933184 with 0x08965F58 as its first frame, then drawn. */
SFA_FUNC(08965DA8, effect_restart_5f58) {
    gaddr effect = ARG(0);
    if (!fight_halted()) {
        if (*B(effect + O_STATE + 2) == 0) {
            *B(effect + O_STATE + 2) = 1;
            f_08965F58(c);
            *H(effect + O_TIMER) = 2;
            ARG(0) = effect; f_088768F0(c);
        } else {
            int16_t t = (int16_t)(S16(effect + O_TIMER) - 1);
            *H(effect + O_TIMER) = (uint16_t)t;
            if (t == 0) {
                *B(effect) = 1;
                *B(effect + O_STATE) = 1; *B(effect + O_STATE + 1) = 0;
                *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0;
            }
        }
    }
    ARG(0) = effect; f_08821424(c);
}

void f_08981D94(Cpu *c);   /* (effect, fighter) */

/* (effect, fighter): shown, on the fighter (its x plus its +268) and facing its way; a new level (its
   +296's +10, kept at +127) takes its animation from 0x08A90CF0, else animated (not while halted
   unless the fighter's +237); then 0x08981D94. */
SFA_FUNC(08981C50, effect_on_fighter_level) {
    gaddr effect = ARG(0), fighter = ARG(1);
    *B(effect + 1) = 1;
    *B(effect + O_FACING) = *B(fighter + O_FACING);
    *H(effect + O_X + 2) = (uint16_t)(S16(fighter + O_X + 2) + S16(fighter + 268));
    *H(effect + O_Y + 2) = (uint16_t)S16(fighter + O_Y + 2);
    uint32_t level = *B(*W(fighter + 296) + 10);
    if (level != *B(effect + 127)) {
        *B(effect + 127) = (uint8_t)level;
        ARG(0) = effect; ARG(1) = *W(0x08A90CF0u + 4 * *B(*W(fighter + 296) + 10)); f_0882196C(c);
    } else if (S8(fighter + 237) != 0 || S8(BATTLE + B_HALTED) == 0) { ARG(0) = effect; f_088219B0(c); }
    ARG(0) = effect; ARG(1) = fighter; f_08981D94(c);
}

/* (effect): the next state (step and +78 cleared), shown, 0x089C47B0 (4), then its owner's +11 .. +13,
   +24, place and speeds, 0x28 ahead and 0x27 down, side (as the colour) and what it follows; +140 =
   -1, +171 = 1. */
SFA_FUNC(089C41B8, effect_owner_motion) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + O_STATE + 1) = 0; *B(effect + 1) = 1; *B(effect + 78) = 0;
    ARG(0) = effect; ARG(1) = 4; f_089C47B0(c);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 140) = 0xFF;
    *B(effect + 13) = *B(owner + 13);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *W(effect + O_SPEED_X) = *W(owner + O_SPEED_X);
    *W(effect + O_BRAKE_X) = *W(owner + O_BRAKE_X);
    *W(effect + O_SPEED_Y) = *W(owner + O_SPEED_Y);
    *W(effect + O_BRAKE_Y) = *W(owner + O_BRAKE_Y);
    *W(effect + O_X) = *W(owner + O_X);
    *W(effect + O_Y) = *W(owner + O_Y);
    *H(effect + O_X + 2) = (uint16_t)(S16(effect + O_X + 2) + (*B(effect + O_FACING) != 0 ? 0x28 : -0x28));
    *H(effect + O_Y + 2) = (uint16_t)(S16(effect + O_Y + 2) - 0x27);
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *B(effect + O_171) = 1;
}

void f_0896FF9C(Cpu *c);   /* (object): its frame */
void f_08970008(Cpu *c);   /* (object): the fighter that hits it, 0 for none */
void f_0887DD30(Cpu *c);   /* (object, 4) */
void f_08821330(Cpu *c);   /* (object): the screen's edges */

#define KNOCK_ROWS     0x08A8E0A0u   /* 12 bytes by strength: x speed, y speed, y slowing */
#define KNOCK_ROWS_2   0x08A8E0D0u   /* the same, then the air rows and the falling ones */
#define SHOT_SPEEDS_4  0x08A66E98u

/* (object, row): knocked by the row (its x slowing cleared), with 0x0887DD30 (4). */
static void knocked_by(Cpu *c, gaddr object, gaddr row) {
    *W(object + O_BRAKE_X) = 0;
    *W(object + O_SPEED_X) = *W(row);
    *W(object + O_SPEED_Y) = *W(row + 4);
    *W(object + O_BRAKE_Y) = *W(row + 8);
    ARG(0) = object; ARG(1) = 4; f_0887DD30(c);
}

/* (object): hit by a fighter it is taken (+0 = 1, the next part, its owner and +121 the hitter's, in
   the air, facing away from it, a pause of 0x10) and knocked by the hitter's strength (KNOCK_ROWS); its
   life (+0x53) runs out to state 2 / 2; drawn. */
SFA_FUNC(0896FD94, object_knocked) {
    gaddr object = ARG(0);
    f_08970008(c);
    gaddr hitter = c->r[2];
    if (hitter != 0) {
        *B(object + O_STATE + 2) = (uint8_t)(*B(object + O_STATE + 2) + 1);
        *B(object) = 1;
        *B(object + 121) = (uint8_t)S8(hitter + 121);
        *W(object + O_OWNER) = hitter;
        *B(object + O_LEVEL) = 1;
        *B(object + O_FACING) = (S16(object + O_X + 2) - S16(hitter + O_X + 2) >= 0) ? 1 : 0;
        *B(object + O_TIMER) = 0x10;
        knocked_by(c, object, KNOCK_ROWS + 12u * (uint32_t)S8(hitter + 194));
    }
    int8_t life = (int8_t)(S8(object + 0x53) - 1);
    *B(object + 0x53) = (uint8_t)life;
    if (life == 0) {
        *B(object + O_STATE) = 2; *B(object + O_STATE + 1) = 2;
        *B(object + O_STATE + 2) = 0; *B(object + O_STATE + 3) = 0;
    }
    ARG(0) = object; f_08821424(c);
}

/* (object): once its pause (+0x52) is over, a fighter's hit takes it (+0 = 1, the next part, its owner
   and +121 the hitter's) and knocks it by the hitter's strength (KNOCK_ROWS_2; the air rows for a hitter
   in the air, further on when it falls); then its frame (0x0896FF9C). */
SFA_FUNC(0896FE94, object_knocked_2) {
    gaddr object = ARG(0), pause = object + O_TIMER;
    if (S8(pause) != 0) {
        int8_t v = (int8_t)(S8(pause) - 1);
        *B(pause) = (uint8_t)v;
        if (v != 0) { f_0896FF9C(c); return; }
    }
    f_08970008(c);
    gaddr hitter = c->r[2];
    if (hitter != 0) {
        *B(object + O_STATE + 2) = (uint8_t)(*B(object + O_STATE + 2) + 1);
        *B(object) = 1;
        *W(object + O_OWNER) = hitter;
        *B(object + 121) = (uint8_t)S8(hitter + 121);
        uint32_t k = 3u * (uint32_t)S8(hitter + 194);
        if (S8(hitter + O_LEVEL) != 0) { k += 0xC; if ((int32_t)*W(hitter + O_SPEED_Y) < 0) k += 0xC; }
        knocked_by(c, object, KNOCK_ROWS_2 + (k << 2));
    }
    ARG(0) = object; f_0896FF9C(c);
}

/* (owner): an effect of list 0x3B 0x40 ahead of it, but not past the screen's edge (0x08821330: its +68
   + 0x20 / +70 + 0x3000), at its floor + 0xD8, +78 = 0x56, +9 cleared, its side (as the colour) and
   what it follows, its owner the owner and kept at the owner's +0x3A4. */
SFA_FUNC(08937820, effect_ahead_clamped_3b) {
    gaddr owner = ARG(0);
    ARG(0) = 0x3B; ARG(1) = 0; f_08822EAC(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *B(effect + O_9) = 0;
    ARG(0) = owner; f_08821330(c);
    gaddr edges = c->r[2];
    *B(effect + O_FACING) = *B(owner + O_FACING);
    int16_t x;
    if (*B(owner + O_FACING) == 0) {
        x = (int16_t)(S16(owner + O_X + 2) - 0x40);
        int16_t limit = (int16_t)(S16(edges + 68) + 0x20);
        if ((uint16_t)limit >= (uint16_t)x) x = limit;
    } else {
        x = (int16_t)(S16(owner + O_X + 2) + 0x40);
        int16_t limit = (int16_t)(S16(edges + 70) + 0x3000);
        if ((uint16_t)x >= (uint16_t)limit) x = limit;
    }
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *H(effect + O_X + 2) = (uint16_t)x;
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *H(effect + O_Y + 2) = (uint16_t)(S16(owner + O_FLOOR) + 0xD8);
    *B(effect + 78) = 0x56;
    *W(effect + O_OWNER) = owner;
    *W(owner + 0x3A4) = effect;
}

/* (shot): the next state, +344 = -1, its tables and pictures (0x08876998), +9, +73 and its speeds
   cleared, its owner's +24, side (as the colour) and what it follows, 0x30 ahead along the owner's
   facing and 0x46 up, its strength's speed (SHOT_SPEEDS_4) along its own facing and its first frame
   (0x0887684C, strength). */
SFA_FUNC(08923900, projectile_start_4) {
    gaddr shot = ARG(0);
    *B(shot + O_STATE) = (uint8_t)(*B(shot + O_STATE) + 1);
    *B(shot + 344) = 0xFF;
    *W(shot + O_TABLES_352) = 0x08A652B0u;
    *W(shot + O_TABLES_356) = 0x08A652C4u;
    *W(shot + O_TABLES_128) = 0x08A64AA0u;
    *W(shot + O_TABLES_200) = 0x08A649A8u;
    ARG(0) = shot; f_08876998(c);
    *B(shot + O_9) = 0; *B(shot + O_LEVEL) = 0;
    *W(shot + O_SPEED_X) = 0;
    gaddr owner = *W(shot + O_OWNER);
    *W(shot + O_SPEED_Y) = 0;
    *H(shot + 24) = *H(owner + 24);
    *H(shot + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(shot + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    int32_t k = S8(shot + O_LIST_346);
    *H(shot + O_X + 2) = (uint16_t)(S16(shot + O_X + 2) + (*B(owner + O_FACING) != 0 ? 0x30 : -0x30));
    *H(shot + O_Y + 2) = (uint16_t)(S16(shot + O_Y + 2) + 0x46);
    uint32_t speed = *W(SHOT_SPEEDS_4 + ((uint32_t)k << 2));
    *W(shot + O_SPEED_X) = *B(shot + O_FACING) != 0 ? speed : (uint32_t)-(int32_t)speed;
    ARG(0) = shot; ARG(1) = (uint32_t)k & 0xFFFF; f_0887684C(c);
}

/* ---- owners' links, objects made on an owner, small movers ---------------------------------------- */

void f_088D3C88(Cpu *c);   /* (object): its owner's +228 counted down */
void f_089DA93C(Cpu *c);   /* (object, record, record) */
void f_089E00B0(Cpu *c);   /* (1) */

#define O_OWNER_139    139
#define CAMERA_Y       (0x092E88A0u + 22)    /* s16: the camera's y */
#define ROUTINES_840   0x08A956E8u           /* the routines picked by +840 */

/* (object): 0x088D3C88, from three places. */
SFA_FUNC(089C5AEC, owner_count_down_a) { f_088D3C88(c); }
SFA_FUNC(089CBDCC, owner_count_down_b) { f_088D3C88(c); }
SFA_FUNC(089CC544, owner_count_down_c) { f_088D3C88(c); }

/* (object): the first of its owner's three links (at `at`) that is this object cleared, then freed. */
static void unlink_then_free(Cpu *c, const unsigned at[3]) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    for (int k = 0; k < 3; k++)
        if (*W(owner + at[k]) == object) { *W(owner + at[k]) = 0; break; }
    ARG(0) = object; f_0882324C(c);
}
SFA_FUNC(089BE6C4, unlink_40_44_48_free) { static const unsigned at[3] = { 40, 44, 48 }; unlink_then_free(c, at); }
SFA_FUNC(089C4760, unlink_40_48_52_free) { static const unsigned at[3] = { 40, 48, 52 }; unlink_then_free(c, at); }

/* (owner): an object of `list` made with the owner at +88, its +139 and +14 the owner's and +0 = 1,
   kept at the owner's `link`. */
static void new_linked(Cpu *c, uint32_t list, unsigned link) {
    gaddr owner = ARG(0);
    ARG(0) = list; ARG(1) = 0; f_08822F54(c);
    gaddr made = c->r[2];
    if (made == 0) return;
    *W(made + O_OWNER) = owner;
    *B(made + O_OWNER_139) = (uint8_t)S8(owner + O_OWNER_139);
    *B(made + 14) = *B(owner + 14);
    *W(owner + link) = made;
    *B(made) = 1;
}
SFA_FUNC(089BE2DC, new_object_30_linked) { new_linked(c, 0x30, 40); }
SFA_FUNC(089BE330, new_object_31_linked) { new_linked(c, 0x31, 48); }

/* (object): its owner's +12, +13 (also as +139), +24, side (as the colour) and what it follows; the
   next state, +78 and +140 cleared. */
SFA_FUNC(089245D0, setup_from_owner_139) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    *B(object + 12) = (uint8_t)S8(owner + 12);
    *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
    *B(object + 13) = *B(owner + 13);
    *H(object + 24) = *H(owner + 24);
    *B(object + 78) = 0;
    *B(object + O_OWNER_139) = *B(object + 13);
    *B(object + 140) = 0;
    *H(object + O_COLOUR) = (uint16_t)(int16_t)S8(owner + F_ID);
    *W(object + O_FOLLOWS) = *W(owner + O_FOLLOWS);
}

/* (object): x moved by its speed the way it faces, the speed slowing until it would go below 0 (then
   both cleared); while it rises its y slowing is -0.5. */
SFA_FUNC(088FE670, move_x_facing_stop_fall) {
    gaddr object = ARG(0);
    uint32_t speed = *W(object + O_SPEED_X);
    if ((int32_t)*W(object + O_SPEED_Y) < 0) *W(object + O_BRAKE_Y) = 0xFFFF8000u;
    *W(object + O_X) += *B(object + O_FACING) == 0 ? 0u - speed : speed;
    speed += *W(object + O_BRAKE_X);
    *W(object + O_SPEED_X) = speed;
    if ((int32_t)speed < 0) { *W(object + O_BRAKE_X) = 0; *W(object + O_SPEED_X) = 0; }
}

/* (object): 1 while its fighter (+92) is less than +0x6C ahead of it, the way it faces. */
SFA_FUNC(089B14B0, within_6C_of_fighter) {
    gaddr object = ARG(0), fighter = *W(object + O_FIGHTER);
    int16_t x = S16(object + O_X + 2), fx = S16(fighter + O_X + 2);
    int16_t ahead = (int16_t)(*B(object + O_FACING) != 0 ? fx - x : x - fx);
    RETURN((int32_t)(ahead & 0xFFFF) < (int32_t)*H(object + 0x6C));
}

/* (object, record): once the record's +2 reaches the object's +80, the next step and 0x089DA93C. */
SFA_FUNC(089DA8E8, step_on_5_by_80) {
    gaddr object = ARG(0), record = ARG(1);
    if (S16(record + 2) < S8(object + 80)) return;
    *B(object + O_STATE + 1) = (uint8_t)(*B(object + O_STATE + 1) + 1);
    ARG(0) = object; ARG(1) = record; ARG(2) = record; f_089DA93C(c);
}

/* (object): when its +37 is 1, 0x089E00B0 (1) and the camera's y moved by its +160. */
SFA_FUNC(089DE700, camera_y_by_160) {
    gaddr object = ARG(0);
    if (S8(object + 37) != 1) return;
    ARG(0) = 1; f_089E00B0(c);
    *H(CAMERA_Y) = (uint16_t)(S16(CAMERA_Y) + S16(object + 160));
}

/* (object): the routine its +840 picks (ROUTINES_840; +840 cleared), unless +824 is 0 while +77 is
   negative. */
SFA_FUNC(0898AE0C, routine_by_840) {
    gaddr object = ARG(0);
    if (*W(object + 824) == 0 && (S8(object + 77) & 0x80)) return;
    uint32_t n = *W(object + 840);
    *W(object + 840) = 0;
    gaddr routine = *W(ROUTINES_840 + n * 4);
    ARG(1) = routine; ARG(2) = ROUTINES_840;
    rt_call_indirect(c, routine);
}

/* (-, reader): the reader's entry (+0, 8 bytes each) moved on by its +6 entries and its first four
   bytes copied to the reader's +4 .. +7; an entry with bit 6 of +1 is the last (+5 = -1 instead). */
SFA_FUNC(0891DD1C, script_next) {
    gaddr reader = ARG(1), entry = *W(reader);
    if (S8(entry + 1) & 0x40) { *B(reader + 5) = 0xFF; return; }
    entry += (uint32_t)(int32_t)S16(entry + 6) << 3;
    *W(reader) = entry;
    for (int i = 0; i < 4; i++) *B(reader + 4 + i) = *B(entry + i);
}

/* ---- a falling effect that lands with a helper ------------------------------------------------------ */

#define LANDINGS       0x08A92E1Cu   /* +12 / +16: the two landing animations */
#define G_MODE_114     114           /* GAME + 114, s8 */

/* (effect): falls (y speed +100, slowing +108); on reaching its owner's floor it lands (the next step)
   with one of two animations at random and, unless +139 or in modes 0xD / 0x13, a helper of list 0x12
   kept at its +40, pointing at it, its owner and the owner's +0x33D, with its colour and what it
   follows; then animated and drawn. */
SFA_FUNC(08988364, effect_fall_land_helper) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    uint32_t vy = *W(effect + O_SPEED_Y);
    *W(effect + O_Y) += vy;
    *W(effect + O_SPEED_Y) = vy + *W(effect + O_BRAKE_Y);
    if (S16(owner + O_FLOOR) >= S16(effect + O_Y + 2)) {
        *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
        int32_t floor = S16(owner + O_FLOOR);
        *H(effect + O_Y) = 0;
        *H(effect + O_Y + 2) = (uint16_t)floor;
        uint32_t pick = random_with_a0(c, (uint32_t)floor) & 1;
        ARG(0) = effect; ARG(1) = *W(LANDINGS + 12 + 4 * pick); f_0882196C(c);
        int32_t mode = S8(GAME + G_MODE_114);
        if (S8(effect + 139) == 0 && mode != 0xD && mode != 0x13) {
            ARG(0) = 0x12; ARG(1) = 0; f_08822F54(c);
            gaddr helper = c->r[2];
            if (helper != 0) {
                *B(helper + 1) = 0;
                *W(helper + O_OWNER) = effect;
                *W(helper + O_FIGHTER) = *W(effect + O_OWNER);
                *W(helper + 96) = owner + 0x33D;
                *W(effect + 40) = helper;
                *H(helper + O_COLOUR) = *H(effect + O_COLOUR);
                *W(helper + O_FOLLOWS) = *W(effect + O_FOLLOWS);
            }
        }
    }
    ARG(0) = effect; f_088219B0(c);
    ARG(0) = effect; f_08821424(c);
}

/* ---- effects that follow their owner's level, a fighter's copy ------------------------------------- */

void f_088215C4(Cpu *c);   /* (object): drawn with its owner */
void f_0887CA88(Cpu *c);   /* (copy): its owner's next picture */
void f_0887CAF4(Cpu *c);   /* (copy, picture) */
void f_0891D374(Cpu *c);   /* (copy) */
void f_0891D3D8(Cpu *c);   /* (copy) */
void f_08979D40(Cpu *c);   /* (effect): its later steps */

#define O_SHOWN        1
#define O_SEEN_LEVEL   78            /* s8: the level it shows */
#define F_FRAME_AT     296           /* the animation frame: +10 / +11 the levels */
#define BATTLE_ROUND_OFF  (BATTLE + 7)
#define BATTLE_HELD       (BATTLE + 13)

/* (effect, owner): hidden, and gone (the next state) once the owner is no longer its character (+7);
   with a level (+10 of the owner's frame, +11 for an effect with +3) it sits on the owner with its
   facing, shown: a new level takes its animation (0x08A4C3F8 for +3, 0x08A4C4EC with the owner's
   +386 negative, else 0x08A4C1EC), else animated. No level clears what it shows. */
SFA_FUNC(08905070, effect_owner_level_6) {
    gaddr effect = ARG(0), owner = ARG(1);
    *B(effect + O_SHOWN) = 0;
    if ((uint32_t)S8(owner + F_CHARACTER) != *B(effect + 7)) {
        *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
        return;
    }
    int second = *B(effect + 3) != 0;
    int32_t level = (int8_t)*B(*W(owner + F_FRAME_AT) + (second ? 11 : 10));
    if (level == 0) { *B(effect + O_SEEN_LEVEL) = 0; return; }
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *B(effect + O_SHOWN) = 1;
    if (level == S8(effect + O_SEEN_LEVEL)) { ARG(0) = effect; f_088219B0(c); return; }
    *B(effect + O_SEEN_LEVEL) = (uint8_t)level;
    gaddr table = second ? 0x08A4C3F8u : S8(owner + 386) < 0 ? 0x08A4C4ECu : 0x08A4C1ECu;
    ARG(0) = effect; ARG(1) = *W(table + ((uint32_t)level << 2)); f_0882196C(c);
}

/* (copy): 0x0891D374; while the round runs for a player owner and its +0x150 frames last, every +82
   frames (not while the owner's +572) it takes the owner's next picture (its frame from +356 by the
   picture's +8), 0x0891D3D8 and is drawn with a shown owner; otherwise it is put away (+0 and the
   state 2, +13 = +348, +136 cleared). */
SFA_FUNC(0891D17C, fighter_copy_count) {
    gaddr copy = ARG(0), owner = *W(copy + O_OWNER);
    f_0891D374(c);
    int off = S8(BATTLE_HELD) != 0 || S8(BATTLE_ROUND_OFF) != 0 || S8(owner + 251) != 0;
    if (!off) {
        int16_t left = (int16_t)(S16(copy + 0x150) - 1);
        *H(copy + 0x150) = (uint16_t)left;
        if (left < 0) off = 1;
        else if (S8(owner + 572) == 0) {
            int8_t wait = (int8_t)(S8(copy + O_TIMER) - 1);
            *B(copy + O_TIMER) = (uint8_t)wait;
            if (wait < 0) {
                *B(copy + O_TIMER) = 0;
                ARG(0) = copy; f_0887CA88(c);
                ARG(0) = copy; ARG(1) = c->r[2]; f_0887CAF4(c);
                *W(copy + F_FRAME_AT) = *W(copy + 356) + 12u * *H(*W(copy + 28) + 8);
                ARG(0) = copy; f_0891D3D8(c);
                if (*B(owner + O_SHOWN) != 0) { ARG(0) = copy; f_088215C4(c); }
            }
        }
    }
    if (off) {
        *B(copy) = 2;
        *B(copy + O_STATE) = 2; *B(copy + O_STATE + 1) = 0;
        *B(copy + O_STATE + 2) = 0; *B(copy + O_STATE + 3) = 0;
        *B(copy + 13) = (uint8_t)S8(copy + 348);
        *B(copy + 136) = 0;
    }
}

/* (effect): state 0 takes its owner's character (as +3), +12 .. +15, +24, +38, colour, +148 and what
   it follows (+72 = 1, +9 = 2, +0x71 = -1); state 1 sits on the owner with its facing and follows the
   +11 level of its frame (a new one's animation from 0x08A8E920, else animated), drawn with it; later
   states 0x08979D40. */
SFA_FUNC(08978E70, effect_owner_level_7) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    uint32_t state = *B(effect + O_STATE);
    if (state == 0) {
        *B(effect + O_STATE) = 1;
        *B(effect + 3) = (uint8_t)S8(owner + F_CHARACTER);
        *B(effect + 12) = (uint8_t)S8(owner + 12);
        *B(effect + 13) = *B(owner + 13);
        *B(effect + 14) = *B(owner + 14);
        *B(effect + 72) = 1;
        *H(effect + 24) = *H(owner + 24);
        *H(effect + 38) = (uint16_t)S16(owner + 38);
        *B(effect + 15) = *B(owner + 15);
        *H(effect + O_COLOUR) = *H(owner + O_COLOUR);
        *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
        *W(effect + 148) = *W(owner + 148);
        *B(effect + 0x71) = 0xFF;
        *B(effect + O_9) = 2;
    } else if (state == 1) {
        *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
        *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
        *B(effect + O_FACING) = *B(owner + O_FACING);
        uint32_t level = *B(*W(owner + F_FRAME_AT) + 11);
        ARG(0) = effect;
        if (*B(effect + 0x71) != level) {
            *B(effect + 0x71) = (uint8_t)level;
            ARG(1) = *W(0x08A8E920u + (level << 2)); f_0882196C(c);
        } else f_088219B0(c);
        ARG(0) = effect; f_088215C4(c);
    } else f_08979D40(c);
}

/* ---- a second helper fighter's start; the piece that follows characters 17 and 19 ------------------ */

void f_0892926C(Cpu *c);   /* (helper): its script */
void f_089287C8(Cpu *c);   /* (helper) */
void f_0894CFD8(Cpu *c);   /* (piece): freed from its owner */

#define HELPER_VITALITY  0x08A6A594u  /* s8 by the owner's strength */
#define HELPER_SPEEDS    0x08A6A598u  /* by kind */
#define HELPER_OFFSETS   0x08A6A5BCu  /* (x, y) s16 pairs by +139 */
#define F_STRENGTH_194   194

/* (helper): state 1, its owner's +24 and its own tables and pictures (0x08876998); kinds 6 and up
   (+346) take their vitality (+112) by the owner's strength and their script; at rest on the ground,
   moving its facing's way at its kind's speed, moved by the offsets its +139 picks; then its first
   frame (0x0887684C, kind) and 0x089287C8. */
SFA_FUNC(08928668, helper_start_2) {
    gaddr helper = ARG(0), owner = *W(helper + O_OWNER);
    uint32_t kind = (uint32_t)(int32_t)S8(helper + O_LIST_346) & 0xFFFF;
    *B(helper + O_STATE) = 1;
    *B(helper + O_9) = 0;
    *H(helper + 24) = *H(owner + 24);
    *W(helper + O_TABLES_352) = 0x08A67694u; *W(helper + O_TABLES_356) = 0x08A676BCu;
    *W(helper + O_TABLES_128) = 0x08A67C1Cu; *W(helper + O_TABLES_200) = 0x08A67A4Au;
    ARG(0) = helper; f_08876998(c);
    if ((int32_t)kind >= 6) {
        *H(helper + 112) = (uint16_t)(int16_t)S8(HELPER_VITALITY + (uint32_t)(int32_t)S8(owner + F_STRENGTH_194));
        ARG(0) = helper; f_0892926C(c);
    }
    *W(helper + O_SPEED_Y) = 0; *B(helper + O_LEVEL) = 0;
    uint32_t speed = *W(HELPER_SPEEDS + (kind << 2));
    gaddr offset = HELPER_OFFSETS + (uint32_t)(2 * (int32_t)S8(helper + 139));
    int32_t x = S16(helper + O_X + 2), y = S16(helper + O_Y + 2);
    if (*B(helper + O_FACING) != 0) { *W(helper + O_SPEED_X) = speed; *H(helper + O_X + 2) = (uint16_t)(x + S16(offset)); }
    else { *W(helper + O_SPEED_X) = 0 - speed; *H(helper + O_X + 2) = (uint16_t)(x - S16(offset)); }
    *H(helper + O_Y + 2) = (uint16_t)(y + S16(offset + 2));
    ARG(0) = helper; ARG(1) = kind; f_0887684C(c);
    ARG(0) = helper; f_089287C8(c);
}

#define PIECE_LEVELS_17  0x08A768A8u  /* the animations by level */

/* (piece): by its state: 0 takes its owner's +12 .. +14, +24, side (as the colour) and what it follows
   (+78 cleared); 1 follows the owner (characters 0x11 and 0x13 only, else on to 2): with a level (+10
   of its frame) it sits on the owner with its facing, shown, a new level taking its animation, else
   animated; no level clears +78; 2 goes on to 3; 3 is freed from the owner. */
SFA_FUNC(0894CD38, piece_follow_768a8) {
    gaddr piece = ARG(0), owner = *W(piece + O_OWNER);
    uint32_t state = *B(piece + O_STATE);
    if (state == 0) {
        *B(piece + O_STATE) = 1;
        *H(piece + 24) = *H(owner + 24);
        *B(piece + 12) = (uint8_t)S8(owner + 12);
        *B(piece + 13) = *B(owner + 13);
        *B(piece + O_SEEN_LEVEL) = 0;
        *B(piece + 14) = *B(owner + 14);
        *H(piece + O_COLOUR) = (uint16_t)(int16_t)S8(owner + F_ID);
        *W(piece + O_FOLLOWS) = *W(owner + O_FOLLOWS);
        state = 1;
    }
    if (state == 1) {
        *B(piece + O_SHOWN) = 0;
        int32_t who = S8(owner + F_CHARACTER);
        if (who != 0x11 && who != 0x13) { *B(piece + O_STATE) = 2; return; }
        uint32_t level = *B(*W(owner + F_FRAME_AT) + 10);
        if (level == 0) { *B(piece + O_SEEN_LEVEL) = 0; return; }
        *H(piece + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
        *H(piece + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
        *B(piece + O_SHOWN) = 1; *B(piece + O_FACING) = *B(owner + O_FACING);
        ARG(0) = piece;
        if ((uint32_t)S8(piece + O_SEEN_LEVEL) == level) { f_088219B0(c); return; }
        *B(piece + O_SEEN_LEVEL) = (uint8_t)level;
        ARG(1) = *W(PIECE_LEVELS_17 + (level << 2)); f_0882196C(c);
    } else if (state == 2) *B(piece + O_STATE) = 3;
    else if (state == 3) f_0894CFD8(c);
}

/* ---- timed restarts, an effect's timer, a piece that follows its fighter ---------------------------- */

void f_08876520(Cpu *c);   /* (effect): its timed restart */
void f_088FC444(Cpu *c);   /* (effect) */
void f_0887DF88(Cpu *c);   /* (effect, n) */
void f_0887FBE8(Cpu *c);   /* (effect): placed by its timer */
void f_08928BBC(Cpu *c);   /* (piece, fighter): done following */

#define PIECE_LEVELS_679B8  0x08A679B8u

/* (effect): its timed restart. */
SFA_FUNC(0899D520, effect_timed_restart_call) { f_08876520(c); }

/* (effect): 0x088FC444 for kinds after 0 (+3), then its timed restart. */
SFA_FUNC(088FC120, effect_timed_restart_kind) {
    gaddr effect = ARG(0);
    if (*B(effect + 3) != 0) f_088FC444(c);
    ARG(0) = effect; f_08876520(c);
}

/* (effect): its pause (+0x52) counted down; once it goes negative, the next state (step cleared) when
   +73 is set, else the next step and 0x0887DF88 (0x14); while it lasts placed by its timer when +0x53
   or +78 is set, else animated. */
SFA_FUNC(0887F7F0, effect_timer_steps) {
    gaddr effect = ARG(0);
    int8_t left = (int8_t)(S8(effect + O_TIMER) - 1);
    *B(effect + O_TIMER) = (uint8_t)left;
    if (left < 0) {
        if (S8(effect + O_LEVEL) != 0) {
            *B(effect + O_STATE + 1) = 0;
            *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
        } else {
            *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
            ARG(0) = effect; ARG(1) = 0x14; f_0887DF88(c);
        }
    } else if (S8(effect + 0x53) != 0 || S8(effect + O_SEEN_LEVEL) != 0) f_0887FBE8(c);
    else f_088219B0(c);
}

/* (piece, fighter): while the fighter is still its character (+3), with a level (+10 of its frame) it
   sits on the fighter with its facing, shown (0x30 in front for level 0x10), a new level taking its
   animation, else animated; no level clears +78. Another character ends it (0x08928BBC). */
SFA_FUNC(08928AB0, piece_follow_679b8) {
    gaddr piece = ARG(0), fighter = ARG(1);
    *B(piece + O_SHOWN) = 0;
    if ((uint32_t)S8(fighter + F_CHARACTER) != *B(piece + 3)) { ARG(2) = fighter; f_08928BBC(c); return; }
    uint32_t level = *B(*W(fighter + F_FRAME_AT) + 10);
    if (level == 0) { *B(piece + O_SEEN_LEVEL) = 0; return; }
    *H(piece + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
    *H(piece + O_Y + 2) = (uint16_t)S16(fighter + O_Y + 2);
    if (level == 0x10)
        *H(piece + O_X + 2) = (uint16_t)(S16(piece + O_X + 2) + (*B(fighter + O_FACING) == 0 ? 0x30 : -0x30));
    *B(piece + O_FACING) = *B(fighter + O_FACING); *B(piece + O_SHOWN) = 1;
    ARG(0) = piece;
    if ((uint32_t)S8(piece + O_SEEN_LEVEL) == level) { f_088219B0(c); return; }
    *B(piece + O_SEEN_LEVEL) = (uint8_t)level;
    ARG(1) = *W(PIECE_LEVELS_679B8 + (level << 2)); f_0882196C(c);
}

/* ---- marks by kind, objects by +78 ----------------------------------------------------------------- */

void f_08847E80(Cpu *c); void f_08847F2C(Cpu *c); void f_08847F90(Cpu *c); void f_08847FE4(Cpu *c);
void f_08848050(Cpu *c); void f_08880938(Cpu *c); void f_08880898(Cpu *c); void f_088807D8(Cpu *c);

/* (object): one of five marks by its +3, then drawn with its owner while it is shown. */
SFA_FUNC(08847DC8, mark_by_kind) {
    static GuestFunc const kind[5] = { f_08847E80, f_08847F2C, f_08847F90, f_08847FE4, f_08848050 };
    gaddr object = ARG(0);
    uint32_t k = *B(object + 3);
    if (k < 5) CALL1(kind[k], object);
    if (*B(object + O_SHOWN) != 0) CALL1(f_088215C4, object);
}

/* (object): by its +78: 6 0x08880938, 4 0x08880898, the others 0x088807D8. */
SFA_FUNC(0888077C, object_by_78) {
    int32_t k = S8(ARG(0) + O_SEEN_LEVEL);
    ARG(1) = (uint32_t)k;
    if (k == 6) f_08880938(c);
    else if (k == 4) f_08880898(c);
    else f_088807D8(c);
}

void f_0892EF20(Cpu *c);   /* (helper): its script by vitality */

#define HELPER_344_BY_KIND  0x08A6BC28u   /* by +346 */
#define HELPER_139_BY_KIND  0x08A6BC2Eu

/* (helper): state 1, its owner's +24, colour and what it follows, its own tables and pictures
   (0x08876998), at rest on the ground; kind 2 (+3) takes its script by vitality; 0x5A ahead of where it
   is and 0x44 up, moving 3.0 its facing's way; +344 and +139 by its +346, then its first frame
   (0x0887684C) with that. */
SFA_FUNC(0892EBA0, helper_start) {
    gaddr helper = ARG(0), owner = *W(helper + O_OWNER);
    *B(helper + O_STATE) = 1;
    *B(helper + O_9) = 0;
    *H(helper + 24) = *H(owner + 24);
    *H(helper + O_COLOUR) = *H(owner + O_COLOUR);
    *W(helper + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *W(helper + O_TABLES_352) = 0x08A6AA48u; *W(helper + O_TABLES_356) = 0x08A6AA74u;
    *W(helper + O_TABLES_128) = 0x08A6ABF8u; *W(helper + O_TABLES_200) = 0x08A6AB00u;
    ARG(0) = helper; f_08876998(c);
    *W(helper + O_SPEED_Y) = 0;
    *B(helper + O_LEVEL) = 0;
    if (*B(helper + 3) == 2) { ARG(0) = helper; f_0892EF20(c); }
    int ahead = *B(helper + O_FACING) != 0;
    *W(helper + O_SPEED_X) = ahead ? 0x30000u : 0xFFFD0000u;
    *H(helper + O_X + 2) = (uint16_t)(S16(helper + O_X + 2) + (ahead ? 0x5A : -0x5A));
    *H(helper + O_Y + 2) = (uint16_t)(S16(helper + O_Y + 2) + 0x44);
    int32_t kind = S8(helper + O_LIST_346);
    *B(helper + 344) = *B(HELPER_344_BY_KIND + (uint32_t)kind);
    *B(helper + 139) = *B(HELPER_139_BY_KIND + (uint32_t)kind);
    ARG(0) = helper; ARG(1) = (uint32_t)kind & 0xFFFF; f_0887684C(c);
}

void f_08900A64(Cpu *c);   /* (shot) */

#define SHOT_SPEEDS_6  0x08A4BC60u   /* by strength */
#define SHOT_OFFSETS_6 0x08A4BC6Cu   /* s16 by its +132 */

/* (shot): the next state, +344 = -1, its owner's +24, its pictures (0x08876998), at rest on the
   ground; its strength's speed (0x50000 for kind +3) along its facing, moved by the offset its +132
   picks and 0x44 up, its tables and first frame (strength, + 3 for kind +3), then 0x08900A64. */
SFA_FUNC(0890093C, projectile_start_6) {
    gaddr shot = ARG(0);
    *B(shot + O_STATE) = (uint8_t)(*B(shot + O_STATE) + 1);
    *B(shot + O_9) = 0;
    *B(shot + 344) = 0xFF;
    *H(shot + 24) = *H(*W(shot + O_OWNER) + 24);
    *W(shot + O_TABLES_128) = 0x08A4A064u;
    *W(shot + O_TABLES_200) = 0x08A49E4Cu;
    ARG(0) = shot; f_08876998(c);
    *W(shot + O_SPEED_Y) = 0;
    *B(shot + O_LEVEL) = 0;
    int kind = *B(shot + 3) != 0;
    int32_t strength = S8(shot + O_LIST_346);
    uint32_t speed = kind ? 0x50000u : *W(SHOT_SPEEDS_6 + ((uint32_t)strength << 2));
    int32_t dx = S16(SHOT_OFFSETS_6 + 2 * (uint32_t)S16(shot + O_FLOOR));
    if (*B(shot + O_FACING) == 0) { dx = (int16_t)-dx; speed = (uint32_t)-(int32_t)speed; }
    *W(shot + O_SPEED_X) = speed;
    *H(shot + O_X + 2) = (uint16_t)(S16(shot + O_X + 2) + dx);
    *H(shot + O_Y + 2) = (uint16_t)(S16(shot + O_Y + 2) + 0x44);
    *W(shot + O_TABLES_352) = 0x08A49C84u;
    *W(shot + O_TABLES_356) = 0x08A49CA0u;
    ARG(0) = shot; ARG(1) = (uint32_t)(strength + (kind ? 3 : 0)) & 0xFFFF; f_0887684C(c);
    ARG(0) = shot; f_08900A64(c);
}

/* ---- an effect maker's timer, a bounce off, a set-up by +78 ---------------------------------------- */

void f_089CAC7C(Cpu *c);   /* (owner, kind): a list-0x35 effect */
void f_08971DA8(Cpu *c);   /* (effect) */

#define EFFECT_TIMER_820  820         /* a word */
#define ANIMS_CBAC     0x08A8CBACu   /* by +78 */

/* (owner): its +820 counted down; at 0 back to 9 and a kind-0 list-0x35 effect. */
SFA_FUNC(089CA064, effect_timer_35) {
    gaddr owner = ARG(0);
    int32_t left = (int32_t)*W(owner + EFFECT_TIMER_820) - 1;
    *W(owner + EFFECT_TIMER_820) = (uint32_t)left;
    if (left > 0) return;
    *W(owner + EFFECT_TIMER_820) = 9;
    ARG(0) = owner; ARG(1) = 0; f_089CAC7C(c);
}

/* (effect): animated; when the animation is over its next step (a pause of 0x1A) bouncing off: 0.5
   back from its facing, no y speed, falling by 1/16; drawn. */
SFA_FUNC(08941B7C, effect_bounce_off) {
    gaddr effect = ARG(0);
    f_088219B0(c);
    if (S8(effect + 75) < 0) {
        *B(effect + O_STATE + 1) = (uint8_t)(*B(effect + O_STATE + 1) + 1);
        *H(effect + O_TIMER) = 0x1A;
        *W(effect + O_SPEED_X) = *B(effect + O_FACING) != 0 ? 0xFFFF8000u : 0x8000u;
        *W(effect + O_SPEED_Y) = 0;
        *W(effect + O_BRAKE_Y) = 0xFFFFF000u;
    }
    ARG(0) = effect; f_08821424(c);
}

/* (effect): the next state, 0x08971DA8, +12 and +13 cleared, its owner's side (as the colour) and what
   it follows, and the animation its +78 picks. */
SFA_FUNC(089717D4, effect_setup_owner_anim) {
    gaddr effect = ARG(0);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    f_08971DA8(c);
    gaddr owner = *W(effect + O_OWNER);
    *B(effect + 12) = 0; *B(effect + 13) = 0;
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    ARG(0) = effect; ARG(1) = *W(ANIMS_CBAC + ((uint32_t)(int32_t)S8(effect + O_SEEN_LEVEL) << 2)); f_0882196C(c);
}

void f_088D3E9C(Cpu *c);   /* (part, 0) */
void f_088D3D94(Cpu *c);   /* (part, pictures, n) */
void f_089C59A4(Cpu *c);   /* (part) */

/* (part shot): the next state, its life and +123 cleared, +255 = 5, its tables, 0x088D3E9C (0), +0 = 2,
   +78 and +142 cleared, pictures 0x08AAE05C from 0xB, and its owner's place, +24, +12, +13 and facing,
   shown (+140 set); then 0x089C59A4. */
SFA_FUNC(089C58A4, part_shot_start) {
    gaddr shot = ARG(0), owner = *W(shot + O_OWNER);
    *H(shot + 112) = 0;
    *B(shot + O_STATE) = (uint8_t)(*B(shot + O_STATE) + 1);
    *B(shot + 123) = 0; *H(shot + 114) = 0;
    *B(shot + 255) = 5;
    *W(shot + O_TABLES_356) = 0x08AAE4ACu; *W(shot + O_TABLES_128) = 0x08AAF22Cu; *W(shot + O_TABLES_200) = 0x08AAEFA6u;
    CALL2(f_088D3E9C, shot, 0);
    *B(shot) = 2; *B(shot + O_SEEN_LEVEL) = 0; *B(shot + 142) = 0;
    CALL3(f_088D3D94, shot, 0x08AAE05Cu, 0xB);
    *W(shot + O_X) = *W(owner + O_X); *W(shot + O_Y) = *W(owner + O_Y);
    *B(shot + 140) = 1; *H(shot + 24) = *H(owner + 24);
    *B(shot + 12) = *B(owner + 12); *B(shot + 13) = *B(owner + 13);
    *B(shot + O_SHOWN) = 1; *B(shot + O_FACING) = *B(owner + O_FACING);
    CALL1(f_089C59A4, shot);
}

/* ---- list-0x35 effect makers, an effect played once, one that follows a row ------------------------ */

void f_089CC718(Cpu *c);   /* (owner): its three effects made */
void f_089CB1E8(Cpu *c);   /* (owner, kind) */
void f_088768F0(Cpu *c);   /* (effect) */

#define FOLLOW_ROWS_645A8  0x08A645A8u   /* (x, y) s16 pairs by +83 */

/* (owner): +820 and +824 cleared and its three effects made. */
SFA_FUNC(089C5DD8, effects_reset_make) {
    gaddr owner = ARG(0);
    *W(owner + EFFECT_TIMER_820) = 0;
    *W(owner + 824) = 0;
    f_089CC718(c);
}

/* (owner, kind): a list-0x35 effect of kind 0 or 1; other kinds none. */
SFA_FUNC(089CAC7C, effect_make_35_kind) {
    uint32_t kind = ARG(1) & 0xFF;
    if (kind > 1) return;
    ARG(1) = kind; f_089CB1E8(c);
}

/* (effect): its first frame lets go of its owner's shot (+228) and starts frame 3; later the next state
   once the animation is over, 0x088768F0; drawn. */
SFA_FUNC(08904DFC, effect_play_once_owner) {
    gaddr effect = ARG(0);
    if (*B(effect + O_STATE + 1) == 0) {
        *B(effect + O_STATE + 1) = 1;
        *W(*W(effect + O_OWNER) + 228) = 0;
        ARG(0) = effect; ARG(1) = 3; f_0887684C(c);
    } else {
        if (S8(effect + 75) < 0) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
        ARG(0) = effect; f_088768F0(c);
    }
    ARG(0) = effect; f_08821424(c);
}

/* (effect): at its owner's place (or, with +126, the owner's +608's) plus the row its +83 picks, the x
   turned by its facing. */
SFA_FUNC(0891CD58, effect_follow_row) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    if (S8(effect + 126) != 0) owner = *W(owner + 608);
    gaddr row = FOLLOW_ROWS_645A8 + ((uint32_t)*B(effect + 83) << 2);
    int32_t dx = S16(row);
    *H(effect + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + (*B(effect + O_FACING) == 0 ? -dx : dx));
    *H(effect + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + S16(row + 2));
}

void f_089CB748(Cpu *c);   /* (fighter, k) */

/* (fighter, k): a helper of list 0x2D (k = 0) or 0x2E kept at its +228 (0 for none): pointing back,
   with +3 = k, the fighter's +80, +121, +122, +139, +194, +251, +14, +24, side (as the colour) and
   what it follows, +112 cleared, +346 the strength + 3k; then 0x089CB748 (fighter, k). The helper. */
SFA_FUNC(089CB650, fighter_helper_2d_2e) {
    gaddr fighter = ARG(0);
    uint32_t k = ARG(1) & 0xFF;
    ARG(0) = fighter; ARG(1) = k != 0 ? 0x2E : 0x2D; ARG(2) = 0; f_08822D2C(c);
    gaddr helper = c->r[2];
    *W(fighter + 228) = helper;
    if (helper != 0) {
        *W(helper + O_OWNER) = fighter;
        *B(helper + 3) = (uint8_t)k;
        *B(helper) = 1;
        static const unsigned copied[] = { 80, 121, 122, 139, 194, 251 };
        for (unsigned i = 0; i < sizeof copied / sizeof copied[0]; i++) *B(helper + copied[i]) = (uint8_t)S8(fighter + copied[i]);
        *H(helper + 24) = *H(fighter + 24);
        *B(helper + 14) = *B(fighter + 14);
        *H(helper + O_COLOUR) = (uint16_t)(int32_t)S8(fighter + F_ID);
        *W(helper + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
        *H(helper + 112) = 0;
        *B(helper + 346) = (uint8_t)(S8(fighter + 194) + 3 * k);
    }
    ARG(0) = fighter; ARG(1) = k; f_089CB748(c);
    RETURN(helper);
}

/* ---- an effect riding its owner's move, a random launch, a sparkle off a fighter ------------------- */

void f_088D3B64(Cpu *c);   /* (effect, animation, n) */
void f_088D3B88(Cpu *c);   /* (effect) */
void f_089133E8(Cpu *c);   /* (object): a random launch */

#define RIDE_ANIM      0x08AA75E8u
#define LAUNCH_ANIMS   0x08A58688u   /* +20, +24 by +3 */
#define SPARKLE_OFFSETS 0x08A947D4u  /* (x, y) s16 pairs by the fighter's cue */

/* (effect): while its owner is in state 1/0/7 it takes the owner's place: first its animation (0x1E
   frames of RIDE_ANIM) unless the owner's level is 21 - 26 (then 0x088D3B88), later 0x088D3B88 until
   the animation ends; when the owner moves on (or the animation ends) the next state, step cleared. */
SFA_FUNC(089BEAFC, effect_ride_owner_move) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    int ends = *B(owner + O_STATE) != 1 || *B(owner + O_STATE + 1) != 0 || *B(owner + O_STATE + 2) != 7;
    if (!ends) {
        *W(effect + O_X) = *W(owner + O_X);
        *W(effect + O_Y) = *W(owner + O_Y);
        if (*B(effect + O_STATE + 1) == 0) {
            uint32_t level = *B(*W(owner + F_FRAME_AT) + 10);
            if (level >= 21 && level < 27) f_088D3B88(c);
            else { *B(effect + O_STATE + 1) = 1; CALL3(f_088D3B64, effect, RIDE_ANIM, 0x1E); }
            return;
        }
        f_088D3B88(c);
        ends = S8(effect + 75) < 0;
    }
    if (ends) { *B(effect + O_STATE + 1) = 0; *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); }
}

/* (object): the next state, +9 = 2, at rest; its owner's side as its facing, +12 .. +14, +24, +38; at a
   random spot by the screen's edge (0x30 before it, or 0x1B0 past it when facing; +/- 0x10) and 0x48 -
   0x87 up, a random launch, and its animation (LAUNCH_ANIMS +20, +24 with +3). */
SFA_FUNC(0891324C, object_random_start) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
    *B(object + O_9) = 2;
    *B(object + O_FACING) = (uint8_t)S8(owner + F_ID);
    *B(object + 14) = *B(owner + 14);
    *H(object + 38) = (uint16_t)S16(owner + 38);
    *B(object + 12) = (uint8_t)S8(owner + 12);
    *B(object + O_LEVEL) = 0;
    *B(object + 13) = *B(owner + 13);
    *H(object + 24) = *H(owner + 24);
    ARG(0) = owner; f_08821330(c);
    gaddr edges = c->r[2];
    int16_t jitter = (int16_t)((random_number(c) & 0x1F) - 0x10);
    int32_t from = *B(object + O_FACING) != 0 ? 0x1B0 : -0x30;
    uint32_t x = (uint32_t)((int32_t)(int16_t)(S16(edges + 18) + from) + jitter) << 16;
    *W(object + O_X) = x;
    *W(object + O_Y) = ((random_with_a0(c, x) & 0x3F) + 0x48) << 16;
    ARG(0) = object; f_089133E8(c);
    ARG(0) = object; ARG(1) = *W(LAUNCH_ANIMS + (*B(object + 3) != 0 ? 24 : 20)); f_0882196C(c);
}

/* (owner, fighter): one time in 16, unless the fighter's +0x343 is set, a sparkle (list 1, 0x1C) with
   the owner's owner, +11 .. +14, +24, place, colour and what it follows, kept at the owner's +96, moved
   by the offsets the fighter's cue picks (x turned by its facing), +139 = whether the computer plays
   the fighter; the fighter's +0x33C cleared and the owner's +0x66 = 0x20. */
SFA_FUNC(08987FA4, fighter_sparkle) {
    gaddr owner = ARG(0), fighter = ARG(1);
    if ((random_number(c) & 0xF) != 0 || S8(fighter + 0x343) != 0) return;
    ARG(0) = 1; ARG(1) = 0x1C; f_08822EAC(c);
    gaddr sparkle = c->r[2];
    if (sparkle == 0) return;
    *W(sparkle + O_OWNER) = *W(owner + O_OWNER);
    *B(sparkle + 12) = (uint8_t)S8(owner + 12);
    *B(sparkle + 13) = *B(owner + 13);
    *B(sparkle + 14) = *B(owner + 14);
    *B(sparkle + O_FACING) = *B(owner + O_FACING);
    *H(sparkle + 24) = *H(owner + 24);
    *W(sparkle + O_X) = *W(owner + O_X);
    *W(sparkle + O_Y) = *W(owner + O_Y);
    *H(sparkle + O_COLOUR) = *H(owner + O_COLOUR);
    *W(sparkle + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *W(owner + 0x60) = sparkle;
    gaddr offset = SPARKLE_OFFSETS + 4 * (uint32_t)S8(fighter + 77);
    int32_t dx = S16(offset), dy = S16(offset + 2);
    if (*B(fighter + O_FACING) != 0) dx = -dx;
    *H(sparkle + O_X + 2) = (uint16_t)(S16(sparkle + O_X + 2) + dx);
    *H(sparkle + O_Y + 2) = (uint16_t)(S16(sparkle + O_Y + 2) + dy);
    *B(sparkle + 139) = (uint8_t)S8(fighter + 373);
    *B(fighter + 0x33C) = 0;
    *B(owner + 0x66) = 0x20;
}

/* (object, x, y, kind, n, at): a spark of list 4 (kind) for its owner (+88, or +92 without +8): +119 =
   n, its +121, +135 = -1, +82 cleared, +139 = 2 for an owner whose +112 is negative; at (x, y) itself,
   or (at = 0) that far from the object (x turned by its facing, which it takes); colour 5. */
SFA_FUNC(088D3724, spark_make_4) {
    gaddr object = ARG(0);
    int32_t x = (int16_t)ARG(1), y = (int16_t)ARG(2);
    uint32_t kind = ARG(3), n = ARG(4) & 0xFF;
    int32_t at = (int16_t)ARG(5);
    gaddr owner = *B(object + 8) != 0 ? *W(object + O_OWNER) : *W(object + O_FIGHTER);
    ARG(0) = 4; ARG(1) = kind; f_08822EAC(c);
    gaddr spark = c->r[2];
    if (spark == 0) return;
    *W(spark + O_OWNER) = owner;
    *B(spark + 119) = (uint8_t)n;
    *B(spark + 121) = (uint8_t)S8(object + 121);
    *B(spark + 135) = 0xFF;
    *H(spark + O_TIMER) = 0;
    *B(spark + 139) = S16(owner + 112) < 0 ? 2 : 0;
    if (at != 0) {
        *H(spark + O_X + 2) = (uint16_t)x;
        *H(spark + O_Y + 2) = (uint16_t)y;
    } else {
        uint32_t facing = *B(object + O_FACING) & 1;
        *B(spark + O_FACING) = (uint8_t)facing;
        *H(spark + O_X + 2) = (uint16_t)(S16(object + O_X + 2) + (facing ? (int16_t)-x : x));
        *H(spark + O_Y + 2) = (uint16_t)(S16(object + O_Y + 2) + y);
    }
    *H(spark + O_COLOUR) = 5;
}

void f_08904C94(Cpu *c);   /* (shot, owner) */
void f_08904CCC(Cpu *c);   /* (shot) */

#define SHOT_SPEEDS_5  0x08A516C4u   /* by strength */
#define SHOT_344_5     0x08A516C0u   /* s8 by strength */

/* (shot): state 1, its owner's +24, colour and what it follows, its pictures (0x08876998), at rest on
   the ground, its strength's speed along its facing, 0x58 ahead and 0x38 up, 0x08904C94 (shot, owner),
   +344 by its strength, its tables and first frame (strength), then 0x08904CCC. */
SFA_FUNC(08904B78, projectile_start_5) {
    gaddr shot = ARG(0), owner = *W(shot + O_OWNER);
    int32_t strength = S8(shot + O_LIST_346);
    *B(shot + O_STATE) = 1;
    *B(shot + O_9) = 0;
    *H(shot + 24) = *H(owner + 24);
    *H(shot + O_COLOUR) = *H(owner + O_COLOUR);
    *W(shot + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *W(shot + O_TABLES_128) = 0x08A4C69Cu;
    *W(shot + O_TABLES_200) = 0x08A4C5A4u;
    ARG(0) = shot; f_08876998(c);
    *W(shot + O_SPEED_Y) = 0;
    *B(shot + O_LEVEL) = 0;
    uint32_t speed = *W(SHOT_SPEEDS_5 + ((uint32_t)strength << 2));
    int ahead = *B(shot + O_FACING) != 0;
    *W(shot + O_SPEED_X) = ahead ? speed : (uint32_t)-(int32_t)speed;
    *H(shot + O_X + 2) = (uint16_t)(S16(shot + O_X + 2) + (ahead ? 0x58 : -0x58));
    *H(shot + O_Y + 2) = (uint16_t)(S16(shot + O_Y + 2) + 0x38);
    ARG(0) = shot; ARG(1) = owner; f_08904C94(c);
    *B(shot + 344) = (uint8_t)S8(SHOT_344_5 + (uint32_t)strength);
    *W(shot + O_TABLES_352) = 0x08A4C034u;
    *W(shot + O_TABLES_356) = 0x08A4C054u;
    ARG(0) = shot; ARG(1) = (uint32_t)strength & 0xFFFF; f_0887684C(c);
    ARG(0) = shot; f_08904CCC(c);
}

/* ---- effects made from their owner ----------------------------------------------------------------- */

void f_0893B604(Cpu *c);   /* (effect, owner): it copies the owner */

/* (owner): an effect of list 0x18 (numbered by the owner's +0x52) copying the owner, with its +81, its
   strength as +346, +255 = 5 and +347 = 1; the owner's +0x52 counted on. */
SFA_FUNC(08936DD8, effect_make_copy) {
    gaddr owner = ARG(0);
    ARG(0) = owner; ARG(1) = 0x18; ARG(2) = *B(owner + 0x52); f_08822D2C(c);
    gaddr effect = c->r[2];
    ARG(0) = effect;
    if (effect == 0) return;
    ARG(1) = owner; f_0893B604(c);
    *B(effect + 81) = (uint8_t)S8(owner + 81);
    *B(effect + 346) = (uint8_t)S8(owner + 194);
    *B(effect + 255) = 5;
    *B(effect + 347) = 1;
    *B(owner + 0x52) = (uint8_t)(S8(owner + 0x52) + 1);
}

/* (effect, owner): the owner's strength (as +346), +121, +122, +80, +11 .. +14, +24, +38, place, side
   (as the colour) and what it follows; it points back at the owner. a1 and a2 are left as the PSP code
   leaves them. */
SFA_FUNC(089426E4, effect_take_owner_3) {
    gaddr effect = ARG(0), owner = ARG(1);
    *B(effect + 346) = (uint8_t)S8(owner + 194);
    *B(effect + 122) = (uint8_t)S8(owner + 122);
    *B(effect + 121) = (uint8_t)S8(owner + 121);
    *B(effect + 80) = (uint8_t)S8(owner + 80);
    *H(effect + 24) = *H(owner + 24);
    *B(effect + 14) = *B(owner + 14);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *H(effect + 38) = (uint16_t)S16(owner + 38);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *W(effect + O_OWNER) = owner;
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    uint32_t side = (uint32_t)(int32_t)S8(owner + F_ID);
    *H(effect + O_COLOUR) = (uint16_t)side;
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    ARG(2) = side; ARG(1) = *W(owner + O_FOLLOWS);
}

/* (owner): an effect of list 0x43 (1) over the owner (0x58 down, 0x10 less for strength 1; +73 the
   strength less one), facing its way and pointing back at it. */
SFA_FUNC(089A25A0, effect_make_43) {
    gaddr owner = ARG(0);
    ARG(0) = 0x43; ARG(1) = 1; f_08822EAC(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *W(effect + O_OWNER) = owner;
    int8_t k = (int8_t)(S8(owner + 194) - 1);
    *B(effect + O_LEVEL) = (uint8_t)k;
    *H(effect + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + 0x58 - (k == 0 ? 0x10 : 0));
}

/* ---- an effect set up by kind, markers that follow their fighter ----------------------------------- */

void f_089BE714(Cpu *c); void f_089BE790(Cpu *c);

#define KIND_ANIMS_C178  0x08A9C178u  /* a byte by +3: the animation's number */
#define ANIMS_B2B0     0x08A9B2B0u

/* (effect, owner): +9 cleared, the next state, the owner's +12 .. +15, +24, +38, side (as the colour)
   and what it follows; its animation by its kind (+3). */
SFA_FUNC(089A2220, effect_from_owner_kind) {
    gaddr effect = ARG(0), owner = ARG(1);
    *B(effect + O_9) = 0;
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + 14) = *B(owner + 14);
    *B(effect + 15) = *B(owner + 15);
    *H(effect + 24) = *H(owner + 24);
    *H(effect + 38) = (uint16_t)S16(owner + 38);
    *H(effect + O_COLOUR) = (uint16_t)(int32_t)S8(owner + F_ID);
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    ARG(0) = effect; ARG(1) = *W(ANIMS_B2B0 + ((uint32_t)*B(KIND_ANIMS_C178 + *B(effect + 3)) << 2)); f_0882196C(c);
}

/* (marker): gone once its +139 no longer matches its fighter's; else `follow`, then the fighter's
   facing, place and +24, and +140 the fighter's + d. */
static void marker_with(Cpu *c, GuestFunc follow, int d) {
    gaddr marker = ARG(0), fighter = *W(marker + O_OWNER);
    if (S8(marker + 139) != S8(fighter + 139)) { f_0882324C(c); return; }
    ARG(0) = marker; follow(c);
    *B(marker + O_FACING) = *B(fighter + O_FACING);
    *W(marker + O_X) = *W(fighter + O_X);
    *W(marker + O_Y) = *W(fighter + O_Y);
    *H(marker + 24) = *H(fighter + 24);
    *B(marker + 140) = (uint8_t)(S8(fighter + 140) + d);
}
SFA_FUNC(089BE570, marker_with_10) { marker_with(c, f_089BE714, -1); }
SFA_FUNC(089BE608, marker_with_11) { marker_with(c, f_089BE790, 1); }

/* ---- trails made every few frames ------------------------------------------------------------------ */

#define G_FRAME_59     59            /* GAME + 59, s8: a frame counter */

/* (owner): on frames where the counter's low bits (`mask`) are 0, a trail of list 0x28 (`type`) at the
   owner with its +14, facing, colour and what it follows, pointing back at it. */
static void trail(Cpu *c, uint32_t mask, uint32_t type) {
    gaddr owner = ARG(0);
    if ((S8(GAME + G_FRAME_59) & (int32_t)mask) != 0) return;
    ARG(0) = 0x28; ARG(1) = type; f_08822EAC(c);
    gaddr t = c->r[2];
    if (t == 0) return;
    *W(t + O_OWNER) = owner;
    *B(t + 14) = *B(owner + 14);
    *B(t + O_FACING) = *B(owner + O_FACING);
    *H(t + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(t + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *H(t + O_COLOUR) = *H(owner + O_COLOUR);
    *W(t + O_FOLLOWS) = *W(owner + O_FOLLOWS);
}
SFA_FUNC(0891DD70, trail_0_every4) { trail(c, 3, 0); }
SFA_FUNC(0891DDF0, trail_1_every8) { trail(c, 7, 1); }
SFA_FUNC(0891DE70, trail_2_every4) { trail(c, 3, 2); }

/* ---- a marker set up by kind ----------------------------------------------------------------------- */

void f_088EAF40(Cpu *c);   /* (marker): set up by its kind */
void f_088EACC8(Cpu *c);   /* (marker, count) */
void f_088EAD20(Cpu *c);   /* (marker) */
void f_089FB928(Cpu *c);   /* soft float: int to double (v0, v1) */
void f_089FB6A8(Cpu *c);   /* soft float: double (a0, a1) by double (a2, a3) */
void f_089FBA04(Cpu *c);   /* soft float: double to int */

#define MARKER_SCALE   0x08A3F4B8u   /* a double */

/* An s16 through the soft-float routines: to a double, by the double at `k`, back to a whole number. */
static uint32_t scaled_by(Cpu *c, int16_t v, gaddr k) {
    ARG(0) = (uint32_t)(int32_t)v; f_089FB928(c);
    ARG(0) = c->r[2]; ARG(1) = c->r[3]; ARG(2) = *W(k); ARG(3) = *W(k + 4); f_089FB6A8(c);
    ARG(0) = c->r[2]; ARG(1) = c->r[3]; f_089FBA04(c);
    return c->r[2];
}

/* (marker): set up by its kind, and +93 set. */
SFA_FUNC(088EAEB4, kind_marker_begin) {
    gaddr marker = ARG(0);
    f_088EAF40(c);
    ARG(0) = 1;
    *B(marker + 93) = 1;
}

/* (marker): its count (+128) on, its two routines, and +12, +14 and +6 scaled by MARKER_SCALE. */
SFA_FUNC(088EADDC, kind_marker_step) {
    gaddr marker = ARG(0);
    uint32_t count = *B(marker + 128) + 1u;
    *B(marker + 128) = (uint8_t)count;
    ARG(1) = count; f_088EACC8(c);
    ARG(0) = marker; f_088EAD20(c);
    static const uint8_t scaled[3] = { 12, 14, 6 };
    for (int i = 0; i < 3; i++)
        *H(marker + scaled[i]) = (uint16_t)scaled_by(c, S16(marker + scaled[i]), MARKER_SCALE);
}

/* (effect): in step 0, unless its owner's +539, it waits for a level (+10 or +11 of the owner's frame)
   and then shows on the owner, facing its way, 0x20 ahead (0x38 for +11 level 1), with 0x0887DF88
   (0x47); later it runs (0x088D3B88) while the animation goes on, and once it is over and the level is
   gone it is hidden in step 0. */
SFA_FUNC(089C440C, effect_owner_level_show) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    if (*B(effect + O_STATE + 1) == 0) {
        if (S8(owner + 539) != 0) { *B(effect + O_STATE + 1) = 0; return; }
        gaddr frame = *W(owner + F_FRAME_AT);
        if (*B(frame + 10) == 0 && *B(frame + 11) == 0) return;
        *B(effect + O_STATE + 1) = 1;
        *B(effect + O_SHOWN) = 1;
        *W(effect + O_X) = *W(owner + O_X);
        *W(effect + O_Y) = *W(owner + O_Y);
        *B(effect + O_FACING) = *B(owner + O_FACING);
        int32_t ahead = *B(*W(owner + F_FRAME_AT) + 11) == 1 ? 0x38 : 0x20;
        *H(effect + O_X + 2) = (uint16_t)(S16(effect + O_X + 2) + (*B(effect + O_FACING) != 0 ? ahead : -ahead));
        ARG(0) = effect; ARG(1) = 0x47; f_0887DF88(c);
        return;
    }
    if (S8(effect + 75) >= 0) { ARG(0) = effect; f_088D3B88(c); }
    if (S8(effect + 75) < 0) {
        gaddr frame = *W(owner + F_FRAME_AT);
        if (*B(frame + 10) == 0 && *B(frame + 11) == 0) { *B(effect + O_STATE + 1) = 0; *B(effect + O_SHOWN) = 0; }
    }
}

/* ---- pieces that follow their fighter's frame ------------------------------------------------------ */

void f_0892F0DC(Cpu *c); void f_08900590(Cpu *c); void f_0890D3B8(Cpu *c); void f_08947D44(Cpu *c);
void f_08917AC4(Cpu *c);   /* (piece, fighter): done following */

enum { FOLLOW_WHOLE = 1, FOLLOW_KEEP_78 = 2, FOLLOW_SIGNED = 4 };

/* (piece, fighter): hidden; 0 once the fighter is no longer its character (+3). While the fighter's frame
   names no picture (+10 = 0) its +78 is cleared; else it takes the fighter's place (whole, or by
   pixel) and facing, shown, and a new picture number starts its animation from `table` (kept as +78
   with FOLLOW_KEEP_78; read back as a signed byte with FOLLOW_SIGNED), else it animates. 1. */
static int follow_frame(Cpu *c, gaddr piece, gaddr fighter, unsigned how, gaddr table) {
    *B(piece + O_SHOWN) = 0;
    if ((uint32_t)S8(fighter + F_CHARACTER) != *B(piece + 3)) return 0;
    uint32_t level = *B(*W(fighter + F_FRAME_AT) + 10);
    if (level == 0) { *B(piece + O_SEEN_LEVEL) = 0; return 1; }
    if (how & FOLLOW_WHOLE) { *W(piece + O_X) = *W(fighter + O_X); *W(piece + O_Y) = *W(fighter + O_Y); }
    else {
        *H(piece + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
        *H(piece + O_Y + 2) = (uint16_t)S16(fighter + O_Y + 2);
    }
    *B(piece + O_FACING) = *B(fighter + O_FACING); *B(piece + O_SHOWN) = 1;
    ARG(0) = piece;
    if ((uint32_t)S8(piece + O_SEEN_LEVEL) == level) { f_088219B0(c); return 1; }
    if (how & FOLLOW_KEEP_78) *B(piece + O_SEEN_LEVEL) = (uint8_t)level;
    uint32_t at = (how & FOLLOW_SIGNED) ? (uint32_t)((int32_t)S8(piece + O_SEEN_LEVEL) << 2) : level << 2;
    ARG(1) = *W(table + at); f_0882196C(c);
    return 1;
}
/* Done following: `end` (piece, fighter, fighter). */
static void follow_end(Cpu *c, gaddr piece, gaddr fighter, GuestFunc end) {
    ARG(0) = piece; ARG(1) = fighter; ARG(2) = fighter; end(c);
}

/* (piece, fighter): its whole place, +78 not kept, from 0x08A6A780. */
SFA_FUNC(0892F008, piece_follow_6a780) {
    gaddr piece = ARG(0), fighter = ARG(1);
    if (!follow_frame(c, piece, fighter, FOLLOW_WHOLE, 0x08A6A780u)) follow_end(c, piece, fighter, f_0892F0DC);
}

/* (piece, fighter): by pixel, from 0x08A49DD8. */
SFA_FUNC(089004B8, piece_follow_49dd8) {
    gaddr piece = ARG(0), fighter = ARG(1);
    if (!follow_frame(c, piece, fighter, FOLLOW_KEEP_78 | FOLLOW_SIGNED, 0x08A49DD8u)) follow_end(c, piece, fighter, f_08900590);
}

/* (piece): its owner's frame by pixel, from 0x08A53DF0 (0x08A53FFC with no choice made). */
SFA_FUNC(0890D2E0, piece_follow_53df0) {
    gaddr piece = ARG(0), fighter = *W(piece + O_OWNER);
    gaddr table = S8(fighter + 386) < 0 ? 0x08A53FFCu : 0x08A53DF0u;
    ARG(1) = fighter;
    if (!follow_frame(c, piece, fighter, FOLLOW_KEEP_78, table)) { ARG(0) = piece; ARG(1) = fighter; f_0890D3B8(c); }
}

/* (piece, fighter): its whole place, from 0x08A74988. */
SFA_FUNC(08947C6C, piece_follow_74988) {
    gaddr piece = ARG(0), fighter = ARG(1);
    if (!follow_frame(c, piece, fighter, FOLLOW_WHOLE | FOLLOW_KEEP_78, 0x08A74988u)) follow_end(c, piece, fighter, f_08947D44);
}

/* (piece, fighter): by pixel, from 0x08A5B458; done following, its state moves on before 0x08917AC4. */
SFA_FUNC(089179DC, piece_follow_5b458) {
    gaddr piece = ARG(0), fighter = ARG(1);
    if (follow_frame(c, piece, fighter, FOLLOW_KEEP_78, 0x08A5B458u)) return;
    *B(piece + O_STATE) = (uint8_t)(*B(piece + O_STATE) + 1);
    follow_end(c, piece, fighter, f_08917AC4);
}

#define BOX_ANIMS      0x08A9D968u   /* by the +11 flag of the fighter's frame */

/* (effect, fighter): at the fighter's place and facing; a new +11 flag of the fighter's frame (kept at
   +114) starts its animation, else it animates; drawn. */
SFA_FUNC(089A8B74, effect_box_flag_anim) {
    gaddr effect = ARG(0), fighter = ARG(1);
    *W(effect + O_X) = *W(fighter + O_X);
    *W(effect + O_Y) = *W(fighter + O_Y);
    *B(effect + O_FACING) = *B(fighter + O_FACING);
    int32_t flag = S8(*W(fighter + F_FRAME_AT) + 11);
    ARG(0) = effect;
    if (flag == S16(effect + 114)) f_088219B0(c);
    else { *H(effect + 114) = (uint16_t)flag; ARG(1) = *W(BOX_ANIMS + ((uint32_t)flag << 2)); f_0882196C(c); }
    ARG(0) = effect; f_088215C4(c);
}

/* (effect): the next state, +9 cleared, +344 = -1, its owner's +24, its tables and pictures, +73 and
   +112 cleared, its first frame (0). */
SFA_FUNC(089B2B38, effect_tables_set) {
    gaddr effect = ARG(0);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + O_9) = 0;
    *B(effect + 344) = 0xFF;
    *H(effect + 24) = *H(*W(effect + O_OWNER) + 24);
    *W(effect + O_TABLES_352) = 0x08AA2DF4u; *W(effect + O_TABLES_356) = 0x08AA2E00u;
    *W(effect + O_TABLES_128) = 0x08AA2D94u; *W(effect + O_TABLES_200) = 0x08AA2D50u;
    ARG(0) = effect; f_08876998(c);
    *B(effect + O_LEVEL) = 0;
    *H(effect + 112) = 0;
    ARG(0) = effect; ARG(1) = 0; f_0887684C(c);
}

/* ---- small object steps ---------------------------------------------------------------------------- */

void f_0890DB44(Cpu *c); void f_0890DAA8(Cpu *c);   /* (object): its speeds, its animation */
void f_0896F658(Cpu *c);   /* (object): moved */
void f_0884FED0(Cpu *c);
void f_089CCEC0(Cpu *c);   /* (object): character 0x29's linked object */

#define STEPS_481C     0x08A9481Cu   /* by +5 */
#define STEPS_6F18     0x08A66F18u   /* by +3 */
#define STEPS_133E0    0x08A133E0u   /* by +4 */
#define B_HELD_42      42            /* BATTLE + 42, s8 */

/* (object): animated (0x088D3B88), then the next state once the animation is over. */
static void animate_then_step(Cpu *c) {
    gaddr object = ARG(0);
    f_088D3B88(c);
    if (S8(object + 75) < 0) *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
}
SFA_FUNC(089BE9C4, animate_then_step_a) { animate_then_step(c); }
SFA_FUNC(089CB480, animate_then_step_b) { animate_then_step(c); }

/* (object): its floor 16 lower, a timer of 0x18, then its speeds and animation. */
SFA_FUNC(0890D694, start_speeds_animation) {
    gaddr object = ARG(0);
    *H(object + O_FLOOR) = (uint16_t)(S16(object + O_FLOOR) + 0x10);
    *H(object + O_TIMER) = 0x18;
    ARG(1) = 0x18; f_0890DB44(c);
    ARG(0) = object; f_0890DAA8(c);
}

/* (object): +0 = 2, +136 = 1; with its frame's +1 clear, +136 = -1 and +116 cleared; otherwise when its
   +116 is no longer its list's (+224) +14: +0 = 1, and after a hit (+123, cleared) +0 = 2 and +116 the
   list's. */
SFA_FUNC(0891D374, follow_list_14) {
    gaddr object = ARG(0);
    *B(object) = 2;
    *B(object + 136) = 1;
    if (*B(*W(object + F_FRAME_AT) + 1) == 0) { *B(object + 136) = 0xFF; *B(object + 116) = 0; return; }
    gaddr list = *W(object + 224);
    if (*B(list + 14) == *B(object + 116)) return;
    *B(object) = 1;
    if (S8(object + 123) == 0) return;
    *B(object) = 2;
    *B(object + 123) = 0;
    *B(object + 116) = *B(list + 14);
}

/* (object): its counts +0x5E and +0x5F down; each going below 0 restarts at 0x1F and turns its x or y
   slowing round (a wobble). */
SFA_FUNC(0891E97C, wobble) {
    gaddr object = ARG(0);
    static const struct { uint16_t count, slowing; } axis[2] = { { 0x5E, O_BRAKE_X }, { 0x5F, O_BRAKE_Y } };
    for (int i = 0; i < 2; i++) {
        int8_t left = (int8_t)(S8(object + axis[i].count) - 1);
        *B(object + axis[i].count) = (uint8_t)left;
        if (left < 0) { *B(object + axis[i].count) = 0x1F; *W(object + axis[i].slowing) = 0u - *W(object + axis[i].slowing); }
    }
}

/* (object): moved; on its floor state 2 there, +127 = 2; then 0x088768F0. */
SFA_FUNC(0896F9BC, move_land_step_2) {
    gaddr object = ARG(0);
    f_0896F658(c);
    int16_t floor = S16(object + O_FLOOR);
    ARG(1) = 2;
    if ((uint16_t)floor >= (uint16_t)S16(object + O_Y + 2)) {
        *B(object + O_STATE) = 2; *B(object + O_STATE + 1) = 0; *B(object + O_STATE + 2) = 0; *B(object + O_STATE + 3) = 0;
        *H(object + O_Y + 2) = (uint16_t)floor;
        *B(object + 127) = 2;
    }
    ARG(0) = object; f_088768F0(c);
}

/* (object): state 2 while the battle holds (+42); else its step by +5. */
SFA_FUNC(0898825C, step_by_5_unless_battle_42) {
    gaddr object = ARG(0);
    if (S8(BATTLE + B_HELD_42) != 0) {
        ARG(1) = 2;
        *B(object + O_STATE) = 2; *B(object + O_STATE + 1) = 0; *B(object + O_STATE + 2) = 0; *B(object + O_STATE + 3) = 0;
        return;
    }
    gaddr step = *W(STEPS_481C + ((uint32_t)*B(object + O_STATE + 1) << 2));
    ARG(1) = step; ARG(2) = STEPS_481C;
    rt_call_indirect(c, step);
}

/* (object): while its +73 is its owner's character, its step by +3 and drawn; else state 2. */
SFA_FUNC(08924498, step_by_3_while_73) {
    gaddr object = ARG(0);
    if (S8(*W(object + O_OWNER) + F_CHARACTER) != S8(object + O_LEVEL)) { *B(object + O_STATE) = 2; return; }
    step_from(c, object, STEPS_6F18, 3);
    ARG(0) = object; f_08821424(c);
}

/* (object): kind 2 first sets palette 0x08ACCD34 into line 0xF; then its step by its state. */
SFA_FUNC(08847C90, palette_then_step) {
    gaddr object = ARG(0);
    if (*B(object + 3) == 2) CALL5(f_0880AEA8, 2, 0x08ACCD34u, 0, 0xF, 1);
    step_from(c, object, STEPS_133E0, O_STATE);
}

/* (object): step 1 at (0x300, 0xF0) moving (-0.625, -0.0703125); 0x0884FED0, then its animation
   (0x08A15388 + 36). */
SFA_FUNC(0884FD5C, setup_at_300_F0) {
    gaddr object = ARG(0);
    *B(object + O_STATE + 1) = 1;
    *W(object + O_X) = 0x3000000u; *W(object + O_Y) = 0xF00000u;
    *W(object + O_SPEED_X) = 0xFFFF6000u; *W(object + O_SPEED_Y) = 0xFFFFEE00u;
    ARG(1) = 0xFFFFEE00u; f_0884FED0(c);
    ARG(0) = object; ARG(1) = *W(0x08A15388u + 36); f_0882196C(c);
}

/* (fighter, object, kind): the object set up from the fighter: +0 = 1, kind +3, owner, the fighter's side
   (as +78), +12, +13, colour, what it follows, +148 cleared; for character 0x29 its linked object too. */
SFA_FUNC(0887CC00, setup_from_fighter_kind) {
    gaddr fighter = ARG(0), object = ARG(1);
    *B(object) = 1;
    *B(object + 3) = (uint8_t)ARG(2);
    *W(object + O_OWNER) = fighter;
    *B(object + O_SEEN_LEVEL) = (uint8_t)S8(fighter + F_ID);
    *B(object + 12) = (uint8_t)S8(fighter + 12);
    *B(object + 13) = *B(fighter + 13);
    *H(object + O_COLOUR) = *H(fighter + O_COLOUR);
    *W(object + 148) = 0;
    *W(object + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
    int32_t who = S8(fighter + F_CHARACTER);
    ARG(2) = (uint32_t)who; ARG(3) = 0x29; ARG(0) = object;
    if (who == 0x29) f_089CCEC0(c);
}

/* (object): with +5 set, state 1, +0 = 1, +112 = 0xFF; else the next state once its owner's frame's
   +10 is clear; then drawn. a1 and a2 are left as the PSP code leaves them. */
SFA_FUNC(08904F84, restart_or_step_on) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    ARG(1) = owner;
    if (*B(object + O_STATE + 1) != 0) {
        *B(object + O_STATE) = 1; *B(object + O_STATE + 1) = 0; *B(object + O_STATE + 2) = 0; *B(object + O_STATE + 3) = 0;
        *B(object) = 1;
        *H(object + 112) = 0xFF;
        ARG(1) = 1; ARG(2) = 0xFF;
    } else {
        ARG(1) = *B(*W(owner + F_FRAME_AT) + 10);
        if (ARG(1) == 0) {
            *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
            ARG(1) = *B(object + O_STATE);
        }
    }
    f_08821424(c);
}

/* (object): moved on both axes; 1 when falling (its new y speed negative) below its floor. */
SFA_FUNC(08921850, move_xy_fell_below_132) {
    gaddr object = ARG(0);
    uint32_t vx = *W(object + O_SPEED_X), vy = *W(object + O_SPEED_Y);
    *W(object + O_X) += vx;
    *W(object + O_SPEED_X) = vx + *W(object + O_BRAKE_X);
    *W(object + O_Y) += vy;
    uint32_t fall = vy + *W(object + O_BRAKE_Y);
    *W(object + O_SPEED_Y) = fall;
    if ((int32_t)fall >= 0) { RETURN(0); return; }
    RETURN((uint16_t)S16(object + O_Y + 2) < (uint16_t)S16(object + O_FLOOR));
}

void f_0891E914(Cpu *c);   /* (marker, n): its end */
void f_0891E940(Cpu *c);   /* (marker) */

#define MARK_BLINK     0x5C          /* s8: frames to the next blink; +1 lit; +2 / +3 the wobble's counts */

/* (marker): while its owner is shown: every 3 frames it takes the owner's +12 / +13 and blinks (lit:
   +12 = -1, +13 one on); part 0 starts (the wobble's counts at 0x1F); part 1 runs (0x0891E940, the
   wobble, a trail) until the battle's +14 clears or the owner has a cue (part 2, 0x0891E914 (8)); part
   2 waits for the animation to end (the next state). Animated in each part. */
SFA_FUNC(0891E380, marker_blink) {
    gaddr marker = ARG(0), owner = *W(marker + O_OWNER), blink = marker + MARK_BLINK;
    if (*B(owner + O_SHOWN) == 0) return;
    int8_t left = (int8_t)(S8(blink) - 1);
    *B(blink) = (uint8_t)left;
    if (left < 0) {
        *B(blink) = 2;
        *B(marker + 12) = (uint8_t)S8(owner + 12);
        *B(marker + 13) = *B(owner + 13);
        *B(blink + 1) = (uint8_t)(S8(blink + 1) ^ 1);
        if (S8(blink + 1) != 0) { *B(marker + 12) = 0xFF; *B(marker + 13) = (uint8_t)(*B(marker + 13) + 1); }
    }
    switch (*B(marker + O_STATE + 2)) {
    case 0:
        *B(marker + O_STATE + 2) = 1;
        *B(blink + 2) = 0x1F; *B(blink + 3) = 0x1F;
        ARG(0) = marker; f_088219B0(c);
        break;
    case 1:
        if (S8(BATTLE + 14) == 0 || S8(owner + 77) != 0) {
            *B(marker + O_STATE + 2) = 2;
            ARG(0) = marker; ARG(1) = 8; f_0891E914(c);
        } else {
            static const GuestFunc each[4] = { f_0891E940, f_0891E97C, f_0891DDF0, f_088219B0 };
            for (int i = 0; i < 4; i++) { ARG(0) = marker; each[i](c); }
        }
        break;
    case 2:
        if (S8(marker + 75) < 0) *B(marker + O_STATE) = (uint8_t)(*B(marker + O_STATE) + 1);
        ARG(0) = marker; f_088219B0(c);
        break;
    }
}

void f_08924210(Cpu *c);   /* (effect): its frame's palette */

/* (effect): moved; on reaching its floor it lands there: the next part, at rest on the ground, +0 = 2,
   +127 = 2, its pictures (0x08A8BC14 / 0x08A8BA68), +0x53 = -1 and 0x0887DD30 (5). Then 0x088768F0 and
   drawn. */
SFA_FUNC(0896FCD4, effect_fall_land_5) {
    gaddr effect = ARG(0);
    f_0896F658(c);
    uint16_t floor = *H(effect + O_FLOOR);
    if (floor >= *H(effect + O_Y + 2)) {
        *H(effect + O_Y + 2) = floor;
        *B(effect + O_STATE + 2) = (uint8_t)(*B(effect + O_STATE + 2) + 1);
        *W(effect + O_BRAKE_Y) = 0; *W(effect + O_SPEED_Y) = 0; *W(effect + O_BRAKE_X) = 0; *W(effect + O_SPEED_X) = 0;
        *B(effect + O_LEVEL) = 0;
        *B(effect) = 2;
        *B(effect + 127) = 2;
        *W(effect + O_TABLES_128) = 0x08A8BC14u;
        *W(effect + O_TABLES_200) = 0x08A8BA68u;
        ARG(0) = effect; f_08876998(c);
        *B(effect + 0x53) = 0xFF;
        ARG(0) = effect; ARG(1) = 5; f_0887DD30(c);
    }
    ARG(0) = effect; f_088768F0(c);
    ARG(0) = effect; f_08821424(c);
}

/* (effect): every +82 frames (+32 counting up between) +32 goes back to +34 and, while its owner is still
   in the state it was made for (+139 .. +141, +142 clear), its frame's palette and, with the owner
   shown, drawn; otherwise state 2. */
SFA_FUNC(0892414C, effect_follow_owner_step) {
    gaddr effect = ARG(0);
    int16_t left = (int16_t)(S16(effect + O_TIMER) - 1);
    *H(effect + O_TIMER) = (uint16_t)left;
    if (left >= 0) { *H(effect + 32) = (uint16_t)(S16(effect + 32) + 1); return; }
    *H(effect + O_TIMER) = 0;
    gaddr owner = *W(effect + O_OWNER);
    *H(effect + 32) = (uint16_t)S16(effect + 34);
    if ((uint32_t)S8(effect + 139) != *B(owner + 4) || (uint32_t)S8(effect + 140) != *B(owner + 5)
        || (uint32_t)S8(effect + 141) != *B(owner + 6) || S8(effect + 142) != 0) {
        *B(effect + O_STATE) = 2;
        return;
    }
    ARG(0) = effect; f_08924210(c);
    if (*B(owner + O_SHOWN) != 0) { ARG(0) = effect; f_088215C4(c); }
}

/* ---- the hit spark --------------------------------------------------------------------------------- */

void f_088801F8(Cpu *c);   /* (spark): 1 when it counts for the combo voice */
void f_088231C8(Cpu *c);   /* (object): freed */

#define SPARK_STEPS    0x08A245A0u   /* by +3 */

/* (spark): freed when the combo voice check says it counts. */
SFA_FUNC(0887FAE8, hit_spark_count) {
    gaddr spark = ARG(0);
    f_088801F8(c);
    ARG(0) = spark;
    if (c->r[2] != 0) f_088231C8(c);
}

/* (spark): its step by +3, then the combo voice check. */
SFA_FUNC(0887F380, hit_spark_step) {
    gaddr spark = ARG(0);
    step_from(c, spark, SPARK_STEPS, 3);
    ARG(0) = spark; f_088801F8(c);
}

/* ---- a pickup its owner catches, a part shot beside its owner -------------------------------------- */

void f_08862D88(Cpu *c);   /* (fighter) */
void f_0886E638(Cpu *c);   /* (set, a, b, n): an animation set swapped */
void f_0887C408(Cpu *c);   /* (fighter, side, n): a voice */
void f_089885CC(Cpu *c);   /* (pickup) */

/* The owner's animation set at its data + `at` swapped to entry n. */
static void swap_set(Cpu *c, gaddr owner, uint32_t at, uint32_t n) {
    gaddr data = *W(owner + F_DATA);
    CALL4(f_0886E638, data + at, *W(data + 196), *W(data + 192), n);
}

/* (pickup): when its owner stands within 24 of it, not crouching or in the air, in state 1 / 0 with
   part 0 or 2: the next state, the owner's +0x33D set, its sets 0x9D4 / 0x9D8 / 0x9E4 swapped to 6 / 7
   / 10, 0x08862D88, +292 = 0x08A93396, voice 0x226 and 0x089885CC. Animated and drawn. */
SFA_FUNC(0898847C, pickup_catch) {
    gaddr pickup = ARG(0), owner = *W(pickup + O_OWNER);
    if ((uint32_t)(S16(owner + O_X + 2) - S16(pickup + O_X + 2) + 0x18) < 0x31u && S8(owner + 696) == 0
        && S8(owner + 73) == 0 && *B(owner + 4) == 1 && *B(owner + 5) == 0
        && (*B(owner + 6) == 0 || *B(owner + 6) == 2)) {
        *B(pickup + O_STATE) = (uint8_t)(*B(pickup + O_STATE) + 1);
        *B(owner + 0x33D) = 1;
        swap_set(c, owner, 0x9D4, 6);
        swap_set(c, owner, 0x9D8, 7);
        swap_set(c, owner, 0x9E4, 0xA);
        CALL1(f_08862D88, owner);
        *W(owner + 292) = 0x08A93396u;
        CALL3(f_0887C408, owner, (uint32_t)(int32_t)S8(owner + F_ID), 0x226);
        CALL1(f_089885CC, pickup);
    }
    ARG(0) = pickup; f_088219B0(c);
    ARG(0) = pickup; f_08821424(c);
}

/* (part shot): the next state, +123 cleared, +255 = 5, its tables, 0x088D3E9C (0), at rest at its
   owner's place 0x58 / 0xA8 / 0xF8 ahead by strength, pictures 0x08AB2FDC from 0xE, +140 = 0x4B, +141
   cleared, the owner's +12, +13 and facing, shown with +170 and +171 set; drawn. */
SFA_FUNC(089CC02C, part_shot_start_b) {
    gaddr shot = ARG(0), owner = *W(shot + O_OWNER);
    *B(shot + O_STATE) = (uint8_t)(*B(shot + O_STATE) + 1);
    *B(shot + 123) = 0; *B(shot + 255) = 5;
    *W(shot + O_TABLES_356) = 0x08AB3024u; *W(shot + O_TABLES_128) = 0x08AB3C4Cu; *W(shot + O_TABLES_200) = 0x08AB3AC8u;
    CALL2(f_088D3E9C, shot, 0);
    *W(shot + O_SPEED_X) = 0; *W(shot + O_SPEED_Y) = 0; *W(shot + O_BRAKE_X) = 0; *W(shot + O_BRAKE_Y) = 0;
    *W(shot + O_X) = *W(owner + O_X); *W(shot + O_Y) = *W(owner + O_Y);
    int32_t s = S8(shot + 194);
    int32_t ahead = s == 0 ? 0x58 : s == 1 ? 0xA8 : 0xF8;
    if (*B(owner + O_FACING) == 0) ahead = (int16_t)(-ahead);
    *H(shot + O_X + 2) = (uint16_t)(S16(shot + O_X + 2) + ahead);
    CALL3(f_088D3D94, shot, 0x08AB2FDCu, 0xE);
    *B(shot + 140) = 0x4B; *B(shot + 141) = 0;
    *B(shot + 12) = *B(owner + 12); *B(shot + 13) = *B(owner + 13); *B(shot + O_FACING) = *B(owner + O_FACING);
    *B(shot + O_SHOWN) = 1; *B(shot + 170) = 1; *B(shot + O_171) = 1;
    CALL1(f_08821424, shot);
}

/* ---- a fighter's four helpers, a random spot by kind, a scattered level effect --------------------- */

#define SPOT_STEPS     0x08A64854u   /* (x, y) s16 pairs */
#define SPOT_STEPS_X   0x08A64874u   /* s16 */
#define SCATTER_ANIMS  0x08AB26B8u

/* (fighter): four helpers of list 0x15 (kinds 0, 1, 0, 1), each shown with +2 = 0x15 and +3 its kind,
   pointing back at the fighter with its side (as the colour) and what it follows. */
SFA_FUNC(0890E6C0, fighter_helpers_15) {
    gaddr fighter = ARG(0);
    for (uint32_t k = 0; k < 4; k++) {
        uint32_t kind = k & 1;
        ARG(0) = 0x15; ARG(1) = kind; f_08822EAC(c);
        gaddr helper = c->r[2];
        if (helper == 0) continue;
        *B(helper) = 1; *B(helper + 1) = 0; *B(helper + 2) = 0x15; *B(helper + 3) = (uint8_t)kind;
        *W(helper + O_OWNER) = fighter;
        *H(helper + O_COLOUR) = (uint16_t)(int32_t)S8(fighter + F_ID);
        *W(helper + O_FOLLOWS) = *W(fighter + O_FOLLOWS);
    }
}

/* (object, out): a random spot by its kind into out +8 .. +14 (a step x / y, then a place): kind 0 a
   step pair (x turned by its facing) at its x + 0 - 15 and 0x30 down; kind 1 the pair's y only at its x
   + 0 - 7; kind 2 an x step (turned) at its x and 0x40 - 0x4F down. */
SFA_FUNC(0891DBD8, object_random_spot) {
    gaddr object = ARG(0), out = ARG(1);
    uint32_t kind = *B(object + 3);
    if (kind > 2) return;
    uint32_t r = random_number(c);
    int turned = *B(object + O_FACING) != 0;
    if (kind == 0) {
        gaddr step = SPOT_STEPS + 2 * (r & 0xE);
        *H(out + 8) = (uint16_t)(turned ? -S16(step) : S16(step));
        *H(out + 10) = (uint16_t)S16(step + 2);
        *H(out + 12) = (uint16_t)((r & 0xF) + S16(object + O_X + 2));
        *H(out + 14) = (uint16_t)(S16(object + O_Y + 2) + 0x30);
    } else if (kind == 1) {
        *H(out + 8) = 0;
        *H(out + 10) = (uint16_t)S16(SPOT_STEPS + 2 * (r & 0xE) + 2);
        *H(out + 12) = (uint16_t)((r & 7) + S16(object + O_X + 2));
        *H(out + 14) = (uint16_t)S16(object + O_Y + 2);
    } else {
        int16_t step = S16(SPOT_STEPS_X + 2 * (r & 7));
        *H(out + 8) = (uint16_t)(turned ? -step : step);
        *H(out + 10) = 0;
        *H(out + 12) = (uint16_t)S16(object + O_X + 2);
        *H(out + 14) = (uint16_t)((r & 0xF) + S16(object + O_Y + 2) + 0x40);
    }
}

/* (effect): the next state (+78 cleared), one of four animations at random (0x1A - 0x1D of
   SCATTER_ANIMS), at its owner's place (or the owner's +92 object's, with +3), scattered from 0x20
   ahead to 0x1F back and 0x40 - 0x5F down, the owner's +11 .. +13, shown with +170 set. */
SFA_FUNC(089CB33C, effect_level_scatter) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER), other = *W(owner + O_FIGHTER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + O_SEEN_LEVEL) = 0;
    int32_t r = (int32_t)random_with_a0(c, *B(effect + O_STATE));
    int32_t pick = r >= 0 ? (r & 3) + 0x1A : -((-r) & 3) + 0x1A;
    ARG(0) = effect; ARG(1) = SCATTER_ANIMS; ARG(2) = (uint32_t)pick; f_088D3B64(c);
    gaddr at = *B(effect + 3) != 0 ? other : owner;
    *W(effect + O_X) = *W(at + O_X);
    *W(effect + O_Y) = *W(at + O_Y);
    int32_t x = S16(effect + O_X + 2);
    uint32_t nx = (uint32_t)x - (random_number(c) & 0x3F) + 0x20;
    *H(effect + O_X + 2) = (uint16_t)nx;
    *H(effect + O_Y + 2) = (uint16_t)((random_with_a0(c, nx) & 0x1F) + S16(effect + O_Y + 2) + 0x40);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *B(effect + O_SHOWN) = 1;
    *B(effect + 170) = 1;
}

/* ---- a part effect on a timer ---------------------------------------------------------------------- */

void f_088D3EB8(Cpu *c);   /* (effect): 1 when it is held */
void f_088D4110(Cpu *c);   /* (effect): 0 when it ends */
void f_088D3DD8(Cpu *c);   /* (effect): its timer */

/* The next state, hidden. */
static void next_state_hidden(gaddr object) {
    *B(object + O_SHOWN) = 0;
    *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
    *B(object + O_STATE + 1) = 0; *B(object + O_STATE + 2) = 0; *B(object + O_STATE + 3) = 0;
}

/* (effect): while the match runs (BATTLE + 37 and + 78 clear) and nothing holds it: when 0x088D4110
   ends it, the next state; else its +143 runs down and past 0 it stops (once: pictures 0x08AB2FDC from
   strength + 0xB, at rest) and goes on once its picture ends; then its timer, and it moves by its
   speeds and slowings. Drawn. */
SFA_FUNC(089CBB1C, part_effect_timed) {
    gaddr effect = ARG(0);
    if (S8(BATTLE + 37) == 0 && S8(BATTLE + 78) == 0) {
        ARG(0) = effect; f_088D3EB8(c);
        if (c->r[2] != 0) return;
        ARG(0) = effect; f_088D4110(c);
        if (c->r[2] == 0) next_state_hidden(effect);
        else {
            int8_t left = (int8_t)(S8(effect + 143) - 1);
            *B(effect + 143) = (uint8_t)left;
            if (left < 0) {
                if (S8(effect + 141) == 0) {
                    *B(effect + 141) = 1;
                    ARG(0) = effect; ARG(1) = 0x08AB2FDCu; ARG(2) = (uint32_t)(S8(effect + 194) + 0xB); f_088D3D94(c);
                    *W(effect + O_SPEED_X) = 0; *W(effect + O_BRAKE_X) = 0; *W(effect + O_SPEED_Y) = 0; *W(effect + O_BRAKE_Y) = 0;
                }
                if (S8(effect + 75) < 0) next_state_hidden(effect);
            }
        }
        ARG(0) = effect; f_088D3DD8(c);
        uint32_t vx = *W(effect + O_SPEED_X), vy = *W(effect + O_SPEED_Y);
        *W(effect + O_X) += vx;
        *W(effect + O_Y) += vy;
        *W(effect + O_SPEED_X) = vx + *W(effect + O_BRAKE_X);
        *W(effect + O_SPEED_Y) = vy + *W(effect + O_BRAKE_Y);
    }
    ARG(0) = effect; f_08821424(c);
}

void f_08933350(Cpu *c); void f_089330A8(Cpu *c);

#define SHOT_SPEEDS_7  0x08A6DCFCu   /* by strength */
#define SHOT_139_7     0x08A6D974u   /* s8 by strength */
#define SHOT_344_7     0x08A6DCF4u   /* s8 by strength */

/* (shot): state 1, its owner's +24, colour and what it follows, its pictures (0x08876998; 0x08933350
   for kind +3), at rest on the ground; its strength's speed along its facing, 0x59 ahead and 0x36 up,
   +139 and +344 by strength, its tables and first frame (strength), then 0x089330A8. */
SFA_FUNC(08932F78, projectile_start_7) {
    gaddr shot = ARG(0), owner = *W(shot + O_OWNER);
    *B(shot + O_STATE) = 1;
    *B(shot + O_9) = 0;
    *H(shot + 24) = *H(owner + 24);
    *H(shot + O_COLOUR) = *H(owner + O_COLOUR);
    *W(shot + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    *W(shot + O_TABLES_128) = 0x08A6D0DCu;
    *W(shot + O_TABLES_200) = 0x08A6C81Cu;
    ARG(0) = shot; ARG(1) = 0x08A6D0DCu; ARG(2) = 0x08A70000u; f_08876998(c);
    if (*B(shot + 3) != 0) { ARG(0) = shot; f_08933350(c); }
    int32_t strength = S8(shot + O_LIST_346);
    *W(shot + O_SPEED_Y) = 0;
    *B(shot + O_LEVEL) = 0;
    uint32_t speed = *W(SHOT_SPEEDS_7 + ((uint32_t)strength << 2));
    int ahead = *B(shot + O_FACING) != 0;
    *W(shot + O_SPEED_X) = ahead ? speed : (uint32_t)-(int32_t)speed;
    *H(shot + O_X + 2) = (uint16_t)(S16(shot + O_X + 2) + (ahead ? 0x59 : -0x59));
    *H(shot + O_Y + 2) = (uint16_t)(S16(shot + O_Y + 2) + 0x36);
    *B(shot + 139) = (uint8_t)S8(SHOT_139_7 + (uint32_t)strength);
    *B(shot + 344) = (uint8_t)S8(SHOT_344_7 + (uint32_t)strength);
    *W(shot + O_TABLES_352) = 0x08A6C720u;
    *W(shot + O_TABLES_356) = 0x08A6C75Cu;
    ARG(0) = shot; ARG(1) = (uint32_t)strength & 0xFFFF; f_0887684C(c);
    ARG(0) = shot; f_089330A8(c);
}

void f_0890DA50(Cpu *c);   /* (effect): 1 when it moves on */

/* (effect): the next state when 0x0890DA50 says so; its timer runs down, drawn while it lasts and then
   every other frame. */
SFA_FUNC(0890D8C8, effect_fade_timer) {
    gaddr effect = ARG(0);
    f_0890DA50(c);
    if (c->r[2] != 0) *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    int16_t left = (int16_t)(S16(effect + O_TIMER) - 1);
    *H(effect + O_TIMER) = (uint16_t)left;
    if (left < 0) {
        *H(effect + O_TIMER) = 0;
        if (!(S8(GAME + G_FRAME_59) & 1)) return;
    }
    ARG(0) = effect; f_08821424(c);
}

/* (effect, owner): in step 0, once the owner's cue is clear, it is thrown up off the owner (0x9E down,
   0x3C ahead, 1.0 along and 0.5 up, growing by 1/16 and 1/128) for 0x64 frames with its animation
   (BOX_ANIMS + 44); animated and drawn. Then it flies until the frames run out (the next state). */
SFA_FUNC(089A8CE0, effect_thrown_off_owner) {
    gaddr effect = ARG(0), owner = ARG(1);
    if (*B(effect + O_STATE + 1) == 0) {
        if (S8(owner + 77) == 0) {
            *B(effect + O_STATE + 1) = 1;
            *H(effect + O_TIMER) = 0x64;
            *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
            *H(effect + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + 0x9E);
            *W(effect + O_SPEED_Y) = 0x8000;
            *W(effect + O_BRAKE_Y) = 0x200;
            int ahead = *B(effect + O_FACING) != 0;
            *H(effect + O_X + 2) = (uint16_t)(S16(effect + O_X + 2) + (ahead ? 0x3C : -0x3C));
            *W(effect + O_SPEED_X) = ahead ? 0x10000u : 0xFFFF0000u;
            *W(effect + O_BRAKE_X) = ahead ? 0x1000u : 0xFFFFF000u;
            CALL2(f_0882196C, effect, *W(BOX_ANIMS + 44));
        }
        ARG(0) = effect; f_088219B0(c);
        ARG(0) = effect; f_08821424(c);
        return;
    }
    uint32_t vx = *W(effect + O_SPEED_X), vy = *W(effect + O_SPEED_Y);
    *W(effect + O_X) += vx;
    *W(effect + O_SPEED_X) = vx + *W(effect + O_BRAKE_X);
    *W(effect + O_Y) += vy;
    *W(effect + O_SPEED_Y) = vy + *W(effect + O_BRAKE_Y);
    int16_t left = (int16_t)(S16(effect + O_TIMER) - 1);
    *H(effect + O_TIMER) = (uint16_t)left;
    if (left == 0) { *B(effect + O_STATE + 1) = 0; *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1); return; }
    ARG(0) = effect; f_088219B0(c);
    ARG(0) = effect; f_08821424(c);
}

#define LAUNCH_SPEEDS  0x08AB5FE8u   /* four words by strength: x, x slowing, y, y slowing */

/* (part shot): the next state, +255 cleared, its tables, 0x088D3E9C (its kind), pictures 0x08AB2FDC
   from strength + 1, its strength's speeds (along its owner's facing) from 0x21 ahead and 0x41 down of
   its owner, the owner's +12, +13 (moved on by its kind) and facing, +344 = -1, +140 = 0xB4, shown,
   +260 = 0xA, +311 = 2, +312 = 8, +170 / +171 set, and its life (+143) the frames to the top of its
   flight. */
SFA_FUNC(089CB974, part_shot_launch) {
    gaddr shot = ARG(0), owner = *W(shot + O_OWNER);
    *B(shot + O_STATE) = (uint8_t)(*B(shot + O_STATE) + 1);
    *B(shot + 255) = 0;
    *W(shot + O_TABLES_356) = 0x08AB3024u; *W(shot + O_TABLES_128) = 0x08AB3C4Cu; *W(shot + O_TABLES_200) = 0x08AB3AC8u;
    CALL2(f_088D3E9C, shot, *B(shot + 3));
    CALL3(f_088D3D94, shot, 0x08AB2FDCu, (uint32_t)(S8(shot + 194) + 1));
    gaddr speeds = LAUNCH_SPEEDS + ((uint32_t)S8(shot + 194) << 4);
    *W(shot + O_SPEED_X) = *W(speeds); *W(shot + O_BRAKE_X) = *W(speeds + 4);
    *W(shot + O_SPEED_Y) = *W(speeds + 8); *W(shot + O_BRAKE_Y) = *W(speeds + 12);
    if (*B(owner + O_FACING) == 0) {
        *W(shot + O_SPEED_X) = 0u - *W(shot + O_SPEED_X);
        *H(shot + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) - 0x21);
    } else *H(shot + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + 0x21);
    *H(shot + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + 0x41);
    DIV(c, *W(shot + O_SPEED_Y), 0u - *W(shot + O_BRAKE_Y));
    *B(shot + 12) = *B(owner + 12);
    *B(shot + 13) = (uint8_t)(*B(owner + 13) + *B(shot + 3));
    *B(shot + 141) = 0; *B(shot + O_FACING) = *B(owner + O_FACING);
    *B(shot + 344) = 0xFF; *B(shot + 140) = 0xB4; *B(shot + O_SHOWN) = 1;
    *B(shot + 260) = 0xA; *B(shot + 311) = 2; *B(shot + 312) = 8;
    *B(shot + 170) = 1; *B(shot + O_171) = 1;
    *B(shot + 143) = (uint8_t)c->lo;
}

void f_08940A94(Cpu *c);   /* (shot) */

#define SHOT_SPEEDS_2  0x08A7460Cu   /* by strength */
#define SHOT_344_2     0x08A74618u   /* s8 by strength */

/* (shot): +9 cleared, the next state, its tables and pictures (0x08876998), at rest on the ground, its
   strength's speed along its facing, 0x53 ahead and 0x39 up, +344 by strength, its first frame (+344),
   then 0x08940A94. */
SFA_FUNC(089409A0, projectile_start_2) {
    gaddr shot = ARG(0);
    *B(shot + O_9) = 0;
    *B(shot + O_STATE) = (uint8_t)(*B(shot + O_STATE) + 1);
    *W(shot + O_TABLES_352) = 0x08A734E4u; *W(shot + O_TABLES_356) = 0x08A73564u;
    *W(shot + O_TABLES_128) = 0x08A70F38u; *W(shot + O_TABLES_200) = 0x08A70D80u;
    ARG(0) = shot; f_08876998(c);
    int32_t strength = S8(shot + O_LIST_346);
    *B(shot + O_LEVEL) = 0;
    *W(shot + O_SPEED_Y) = 0;
    uint32_t speed = *W(SHOT_SPEEDS_2 + ((uint32_t)strength << 2));
    int ahead = *B(shot + O_FACING) != 0;
    *W(shot + O_SPEED_X) = ahead ? speed : (uint32_t)-(int32_t)speed;
    *H(shot + O_X + 2) = (uint16_t)(S16(shot + O_X + 2) + (ahead ? 0x53 : -0x53));
    *H(shot + O_Y + 2) = (uint16_t)(S16(shot + O_Y + 2) + 0x39);
    *B(shot + 344) = (uint8_t)S8(SHOT_344_2 + (uint32_t)strength);
    ARG(2) = (uint32_t)strength;
    ARG(0) = shot; ARG(1) = (uint32_t)S8(shot + 344) & 0xFFFF; f_0887684C(c);
    ARG(0) = shot; f_08940A94(c);
}

/* ---- small object steps: steps from two tables, speeds, placing ------------------------------------ */

void f_0896A34C(Cpu *c);   /* (object): moved */

#define SPEEDS_8553C   0x08A5853Cu   /* 16 bytes by kind: speeds and slowings */

/* (object): its step by +5 from 0x08A43CA8 for a kind (+3), else 0x08A43CA0. */
SFA_FUNC(088F1BB0, step_5_by_3) {
    gaddr object = ARG(0);
    gaddr table = *B(object + 3) != 0 ? 0x08A43CA8u : 0x08A43CA0u;
    uint32_t handler = *W(table + ((uint32_t)*B(object + O_STATE + 1) << 2));
    ARG(1) = handler; ARG(2) = table;
    rt_call_indirect(c, handler);
}

/* (owner): an object of list 0x37 with the owner as +88, its +139 and +14, +0 = 1, kind 2; kept at the
   owner's +48. */
SFA_FUNC(089CC810, new_object_37_kind_2) {
    gaddr owner = ARG(0);
    ARG(0) = 0x37; ARG(1) = 0; f_08822F54(c);
    gaddr made = c->r[2];
    if (made == 0) return;
    *W(made + O_OWNER) = owner;
    *B(made + 139) = (uint8_t)S8(owner + 139);
    *B(made) = 1; *B(made + 3) = 2;
    *W(owner + 48) = made;
    *B(made + 14) = *B(owner + 14);
    ARG(0) = *B(owner + 14); ARG(1) = 1;
}

/* (object): moving along, its speed slows; once it would go below 0 it stops, else it moves
   (0x0896A34C). */
SFA_FUNC(08969098, slow_then_move) {
    gaddr object = ARG(0);
    uint32_t speed = *W(object + O_SPEED_X);
    if (speed == 0) return;
    speed += *W(object + O_BRAKE_X);
    *W(object + O_SPEED_X) = speed;
    if ((int32_t)speed < 0) { *W(object + O_SPEED_X) = 0; *W(object + O_BRAKE_X) = 0; return; }
    ARG(1) = speed; f_0896A34C(c);
}

/* (object): its speeds and slowings from the row its kind picks, along x turned when it faces right. */
SFA_FUNC(0890DB44, speeds_by_3) {
    gaddr object = ARG(0), row = SPEEDS_8553C + (uint32_t)*B(object + 3) * 16;
    *W(object + O_SPEED_X) = *W(row); *W(object + O_BRAKE_X) = *W(row + 4);
    *W(object + O_SPEED_Y) = *W(row + 8); *W(object + O_BRAKE_Y) = *W(row + 12);
    if (*B(object + O_FACING) != 0) {
        *W(object + O_SPEED_X) = 0u - *W(object + O_SPEED_X);
        *W(object + O_BRAKE_X) = 0u - *W(object + O_BRAKE_X);
    }
}

/* (object): moving along, x its facing's way (the speed stopping at 0); then y. */
SFA_FUNC(089376E4, move_x_if_speed_then_y) {
    gaddr object = ARG(0);
    uint32_t speed = *W(object + O_SPEED_X);
    if (speed != 0) {
        *W(object + O_X) += *B(object + O_FACING) != 0 ? speed : 0u - speed;
        speed += *W(object + O_BRAKE_X);
        *W(object + O_SPEED_X) = (int32_t)speed < 0 ? 0 : speed;
    }
    uint32_t vy = *W(object + O_SPEED_Y);
    *W(object + O_Y) += vy;
    *W(object + O_SPEED_Y) = vy + *W(object + O_BRAKE_Y);
}

/* (object): x its facing's way (stopped once the speed would go below 0), then y; 1 while falling. */
SFA_FUNC(0894CAF4, move_x_stop_y_rising) {
    gaddr object = ARG(0);
    uint32_t speed = *W(object + O_SPEED_X);
    *W(object + O_X) += *B(object + O_FACING) != 0 ? speed : 0u - speed;
    speed += *W(object + O_BRAKE_X);
    *W(object + O_SPEED_X) = speed;
    if ((int32_t)speed < 0) { *W(object + O_BRAKE_X) = 0; *W(object + O_SPEED_X) = 0; }
    uint32_t vy = *W(object + O_SPEED_Y);
    *W(object + O_Y) += vy;
    vy += *W(object + O_BRAKE_Y);
    *W(object + O_SPEED_Y) = vy;
    RETURN((int32_t)vy < 0);
}

/* (object): at its owner's place, 0x40 down and 0x6C back from its facing (0x80 and 0x4B for a kind). */
SFA_FUNC(0894113C, at_owner_raised) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    *W(object + O_X) = *W(owner + O_X);
    *W(object + O_Y) = *W(owner + O_Y);
    int kind = *B(object + 3) != 0;
    int32_t back = kind ? -0x4B : -0x6C;
    if (*B(object + O_FACING) != 0) back = (int16_t)-back;
    *H(object + O_Y + 2) = (uint16_t)(S16(object + O_Y + 2) + (kind ? 0x80 : 0x40));
    *H(object + O_X + 2) = (uint16_t)(S16(object + O_X + 2) + back);
}

/* (object): the next state, set up from its owner: +24, its character (as +3), +11 .. +14, side (as
   the colour) and what it follows; +78 cleared. */
SFA_FUNC(08971E1C, step_on_4_from_owner_all) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
    *H(object + 24) = *H(owner + 24);
    *B(object + 3) = (uint8_t)S8(owner + F_CHARACTER);
    *B(object + 12) = (uint8_t)S8(owner + 12);
    *B(object + 13) = *B(owner + 13);
    *B(object + O_SEEN_LEVEL) = 0;
    *B(object + 14) = *B(owner + 14);
    *B(object + O_FACING) = *B(owner + O_FACING);
    *H(object + O_COLOUR) = (uint16_t)(int16_t)S8(owner + F_ID);
    *W(object + O_FOLLOWS) = *W(owner + O_FOLLOWS);
}

/* (object): the next state once its +127 is its owner's character and the animation has ended; else
   animated and drawn. */
SFA_FUNC(089819FC, step_on_or_animate_run) {
    gaddr object = ARG(0);
    int8_t who = S8(*W(object + O_OWNER) + F_CHARACTER);
    if (S8(object + 127) == who && (S8(object + 75) & 0x80)) { *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1); return; }
    ARG(0) = object; f_088219B0(c);
    ARG(0) = object; f_08821424(c);
}

/* (object): step 3 at (0x40, 0xA1) moving (0.625, 0.0703125); 0x0884FED0, then its animation (0x08A15388
   + 40). */
SFA_FUNC(0884FE08, setup_at_40_A1) {
    gaddr object = ARG(0);
    *B(object + O_STATE + 1) = 3;
    *W(object + O_X) = 0x400000u; *W(object + O_Y) = 0xA10000u;
    *W(object + O_SPEED_X) = 0xA000u; *W(object + O_SPEED_Y) = 0x1200u;
    ARG(1) = 0xA000u; f_0884FED0(c);
    ARG(0) = object; ARG(1) = *W(0x08A15388u + 40); f_0882196C(c);
}

/* (object): animated unless its frame holds (+1 bit 6: then its animation counts as ended); -128 when
   it has ended, else 0. */
SFA_FUNC(088D3B88, animate_or_hold) {
    gaddr object = ARG(0);
    if (S8(*W(object + 28) + 1) & 0x40) *B(object + 75) = 0xFF;
    else { ARG(0) = object; f_088219B0(c); }
    RETURN((uint32_t)(int32_t)(int8_t)(S8(object + 75) & 0x80));
}

/* ---- a follower piece's start ---------------------------------------------------------------------- */

void f_088F1860(Cpu *c); void f_088F1938(Cpu *c); void f_089660FC(Cpu *c); void f_089661D4(Cpu *c);

/* (piece, owner): the next state, the owner's +24, +12 .. +14, +78 cleared (with `early` its side and
   what it follows too). By +2: 0, a piece of the fighter itself: the owner's side, what it follows and
   character (as +3), then `first`; 0x1F, a piece of another piece: that one's owner's side and what it
   follows and that one's +3, then `step`. */
static void follower_start(Cpu *c, int early, GuestFunc first, GuestFunc step) {
    gaddr piece = ARG(0), owner = ARG(1);
    *B(piece + O_STATE) = (uint8_t)(*B(piece + O_STATE) + 1);
    *H(piece + 24) = *H(owner + 24);
    *B(piece + 12) = (uint8_t)S8(owner + 12);
    *B(piece + 13) = *B(owner + 13);
    *B(piece + O_SEEN_LEVEL) = 0;
    *B(piece + 14) = *B(owner + 14);
    if (early) { *H(piece + O_COLOUR) = (uint16_t)S8(owner + F_ID); *W(piece + O_FOLLOWS) = *W(owner + O_FOLLOWS); }
    uint32_t kind = *B(piece + 2);
    if (kind == 0) {
        *H(piece + O_COLOUR) = (uint16_t)S8(owner + F_ID);
        *W(piece + O_FOLLOWS) = *W(owner + O_FOLLOWS);
        int32_t who = S8(owner + F_CHARACTER);
        *B(piece + 3) = (uint8_t)who;
        ARG(0) = piece; ARG(1) = owner; ARG(2) = piece; ARG(3) = (uint32_t)who; first(c);
    } else if (kind == 0x1F) {
        gaddr top = *W(owner + O_OWNER);
        *H(piece + O_COLOUR) = (uint16_t)S8(top + F_ID);
        *W(piece + O_FOLLOWS) = *W(top + O_FOLLOWS);
        uint8_t sub = *B(owner + 3);
        *B(piece + 3) = sub;
        ARG(0) = piece; ARG(1) = owner; ARG(2) = piece; ARG(3) = sub; step(c);
    }
}
SFA_FUNC(088F1790, follower_start_f1790) { follower_start(c, 0, f_088F1860, f_088F1938); }
SFA_FUNC(08966014, follower_start_66014) { follower_start(c, 1, f_089660FC, f_089661D4); }

/* ---- effects on a fighter by level or during its move, owner copies, a list-0x37 chain ------------- */

void f_0899D25C(Cpu *c);   /* (effect, fighter): it ends */

#define LEVEL_ANIMS_8E78 0x08A98E78u
#define STEPS_1778     0x08AB1778u   /* by +3 */
#define ROW_STEPS_463E 0x08A6463Eu   /* (x, y) s16 pairs */

/* (effect, fighter): it ends once the fighter is no longer its character (+73). Kind 0 follows the
   fighter's level (+10 of its frame): none clears +78; else it sits on the fighter with its facing,
   shown, a new level taking its animation, else animated unless the fight halts or the fighter holds
   (+127 without a cue). Other kinds sit 0x3F down and 0x15 ahead of the fighter while it is in state 1
   (else, or once the animation ends, it ends), animated; while the fight halts they only animate. */
SFA_FUNC(0899D054, effect_on_fighter_kind) {
    gaddr effect = ARG(0), fighter = ARG(1);
    int halted = S8(BATTLE + 37) != 0 || S8(BATTLE + 78) != 0;
    int gone = S8(fighter + F_CHARACTER) != S8(effect + O_LEVEL);
    if (*B(effect + 3) == 0) {
        *B(effect + O_SHOWN) = 0;
        if (gone) { CALL2(f_0899D25C, effect, fighter); return; }
        uint32_t level = *B(*W(fighter + F_FRAME_AT) + 10);
        if (level == 0) { *B(effect + O_SEEN_LEVEL) = 0; return; }
        *H(effect + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
        *H(effect + O_Y + 2) = (uint16_t)S16(fighter + O_Y + 2);
        *B(effect + O_SHOWN) = 1;
        *B(effect + O_FACING) = *B(fighter + O_FACING);
        if ((uint32_t)S8(effect + O_SEEN_LEVEL) != level) {
            *B(effect + O_SEEN_LEVEL) = (uint8_t)level;
            CALL2(f_0882196C, effect, *W(LEVEL_ANIMS_8E78 + ((uint32_t)S8(effect + O_SEEN_LEVEL) << 2)));
        } else if (!halted && !(S8(fighter + 127) != 0 && S8(effect + 77) == 0)) CALL1(f_088219B0, effect);
        return;
    }
    if (halted) { CALL1(f_088219B0, effect); return; }
    if (gone || *B(fighter + O_STATE) != 1 || S8(effect + 75) < 0) { CALL2(f_0899D25C, effect, fighter); return; }
    *B(effect + O_FACING) = *B(fighter + O_FACING);
    *H(effect + O_Y + 2) = (uint16_t)(S16(fighter + O_Y + 2) + 0x3F);
    *H(effect + O_X + 2) = (uint16_t)(S16(fighter + O_X + 2) + (*B(effect + O_FACING) != 0 ? 0x15 : -0x15));
    CALL1(f_088219B0, effect);
}

/* (effect): gone once its +139 no longer matches its owner's; else, unless the fight halts, its step
   by kind. */
SFA_FUNC(089C3BEC, effect_step_owner_139) {
    gaddr effect = ARG(0);
    if (S8(effect + 139) != S8(*W(effect + O_OWNER) + 139)) { f_0882324C(c); return; }
    if (S8(BATTLE + 37) != 0) return;
    uint32_t step = *W(STEPS_1778 + ((uint32_t)*B(effect + 3) << 2));
    ARG(1) = step;
    rt_call_indirect(c, step);
}

/* (owner): an effect of list 0x37 for the owner (its +139 and +14, shown, kind 1), chained at the
   owner's +48 (or the first one's +48). */
SFA_FUNC(089CC7A4, effect_make_37) {
    gaddr owner = ARG(0);
    ARG(0) = 0x37; ARG(1) = 0; f_08822F54(c);
    gaddr effect = c->r[2];
    if (effect == 0) return;
    *W(effect + O_OWNER) = owner;
    *B(effect + 139) = (uint8_t)S8(owner + 139);
    *B(effect) = 1; *B(effect + 3) = 1;
    gaddr first = *W(owner + 48);
    *W((first == 0 ? owner : first) + 48) = effect;
    *B(effect + 14) = *B(owner + 14);
}

/* (effect, owner, n): at the owner's place plus row n (x turned by the owner's facing, which it takes)
   and the owner's +268. */
SFA_FUNC(0891D610, effect_place_by_row) {
    gaddr effect = ARG(0), owner = ARG(1);
    uint32_t n = ARG(2);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    gaddr row = ROW_STEPS_463E + (n << 2);
    int32_t dx = S16(row), dy = S16(row + 2);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    if (*B(effect + O_FACING) == 0) dx = (int16_t)-dx;
    *H(effect + O_X + 2) = (uint16_t)(dx + S16(owner + 268) + S16(effect + O_X + 2));
    *H(effect + O_Y + 2) = (uint16_t)(S16(effect + O_Y + 2) + dy);
}

/* (owner, effect): the effect takes the owner's +121, +122, +80, +11 .. +14, +38, place and strength
   (as +346) and points back at it; kept at the owner's +228 and counted. a1 / a2 are left as the PSP
   code leaves them. */
SFA_FUNC(089247DC, effect_take_owner) {
    gaddr owner = ARG(0), effect = ARG(1);
    *B(effect + 122) = (uint8_t)S8(owner + 122);
    *B(effect + 121) = (uint8_t)S8(owner + 121);
    *B(effect + 346) = (uint8_t)S8(owner + 194);
    *B(effect + 80) = (uint8_t)S8(owner + 80);
    *B(effect + 14) = *B(owner + 14);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *H(effect + 38) = (uint16_t)S16(owner + 38);
    *H(effect + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *W(effect + O_OWNER) = owner;
    *H(effect + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    uint32_t n = *B(owner + 536);
    *W(owner + 228) = effect;
    *B(owner + 536) = (uint8_t)(n + 1);
    ARG(1) = n + 1; ARG(2) = n;
}

/* (effect, owner): the effect takes the owner's +121, +122, +80, +11 .. +14, +38, place, what it
   follows and side (as the colour), and points back at it. a1 / a2 are left as the PSP code leaves
   them. */
SFA_FUNC(0893B604, effect_take_owner_2) {
    gaddr effect = ARG(0), owner = ARG(1);
    *B(effect + 122) = (uint8_t)S8(owner + 122);
    *B(effect + 121) = (uint8_t)S8(owner + 121);
    *B(effect + 80) = (uint8_t)S8(owner + 80);
    *B(effect + 14) = *B(owner + 14);
    *B(effect + O_FACING) = *B(owner + O_FACING);
    *B(effect + 12) = (uint8_t)S8(owner + 12);
    *B(effect + 13) = *B(owner + 13);
    *H(effect + 38) = (uint16_t)S16(owner + 38);
    *W(effect + O_X) = *W(owner + O_X);
    *W(effect + O_OWNER) = owner;
    *W(effect + O_Y) = *W(owner + O_Y);
    uint32_t side = (uint32_t)(int32_t)S8(owner + F_ID);
    *H(effect + O_COLOUR) = (uint16_t)side;
    *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    ARG(2) = side; ARG(1) = *W(owner + O_FOLLOWS);
}

/* ---- a level effect blinking on its owner, an object waiting for its level, a timer by kind -------- */

void f_0891D5FC(Cpu *c);   /* (effect) */
void f_089DB8E8(Cpu *c);   /* (object, record) */

#define BLINK_ANIMS_0C70 0x08A60C70u
#define TIMERS_4598    0x08A24598u   /* s8: two by kind, by +78 */

/* (effect): state 0 takes its owner's +12 .. +14 and +24 (+78 and +82 cleared); state 1 lasts while the
   owner is its character (+3): with a level (+10 of its frame) it is placed by the row (0x0891D610),
   takes the owner's +12 / +13, shown, a new level taking its animation, the same one blinking every
   other frame (+0x52 / +0x53: lit +12 = -1, +13 one on) and animated; 0x0891D5FC either way; no level
   clears +78. States 2 and 3 end it (the owner's +44 let go, freed). */
SFA_FUNC(0891D448, effect_level_blink) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER), blink = effect + 0x52;
    switch (*B(effect + O_STATE)) {
    case 0:
        *B(effect + O_STATE) = 1;
        *H(effect + 24) = *H(owner + 24);
        *B(effect + 12) = (uint8_t)S8(owner + 12);
        *B(effect + 13) = *B(owner + 13);
        *H(effect + O_TIMER) = 0;
        *B(effect + 14) = *B(owner + 14);
        *B(effect + O_SEEN_LEVEL) = 0;
        break;
    case 1: {
        *B(effect + O_SHOWN) = 0;
        if ((uint32_t)S8(owner + F_CHARACTER) != *B(effect + 3)) { *B(effect + O_STATE) = 2; break; }
        uint32_t level = *B(*W(owner + F_FRAME_AT) + 10);
        if (level == 0) { *B(effect + O_SEEN_LEVEL) = 0; break; }
        CALL3(f_0891D610, effect, owner, level);
        *B(effect + 12) = (uint8_t)S8(owner + 12);
        *B(effect + 13) = *B(owner + 13);
        *B(effect + O_SHOWN) = 1;
        if ((uint32_t)S8(effect + O_SEEN_LEVEL) != level) {
            *B(effect + O_SEEN_LEVEL) = (uint8_t)level;
            CALL2(f_0882196C, effect, *W(BLINK_ANIMS_0C70 + (level << 2)));
        } else {
            int8_t left = (int8_t)(S8(blink) - 1);
            *B(blink) = (uint8_t)left;
            if (left < 0) {
                *B(blink) = 0;
                *B(effect + 12) = (uint8_t)S8(owner + 12);
                *B(effect + 13) = *B(owner + 13);
                *B(blink + 1) = (uint8_t)(*B(blink + 1) ^ 1);
                if (*B(blink + 1) != 0) { *B(effect + 12) = 0xFF; *B(effect + 13) = (uint8_t)(*B(effect + 13) + 1); }
            }
            CALL1(f_088219B0, effect);
        }
        CALL1(f_0891D5FC, effect);
        break;
    }
    case 2: *B(effect + O_STATE) = 3; break;
    case 3:
        if (*W(owner + 44) == effect) *W(owner + 44) = 0;
        CALL1(f_0882324C, effect);
        break;
    }
}

/* (object, record): the next step (then 0x089DB8E8) once the record's +2 reaches its level (+80);
   until then +82 blinks and it is drawn every other frame. */
SFA_FUNC(089DB868, object_wait_level) {
    gaddr object = ARG(0), record = ARG(1);
    if (S16(record + 2) >= S8(object + 80)) {
        *B(object + O_STATE + 1) = (uint8_t)(*B(object + O_STATE + 1) + 1);
        CALL2(f_089DB8E8, object, record);
        return;
    }
    *H(object + O_TIMER) = (uint16_t)(S16(object + O_TIMER) ^ 1);
    if (S16(object + O_TIMER) == 0) { ARG(0) = object; f_08821424(c); }
}

/* (effect): the next state, its pause (+0x53) by its kind and +78, 0x0887DF88 (0x13), then +139 = -1, or
   0 while its owner's +237 is set. */
SFA_FUNC(0887F2C4, effect_timer_by_kind) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    *B(effect + O_STATE) = (uint8_t)(*B(effect + O_STATE) + 1);
    *B(effect + 0x53) = (uint8_t)S8(TIMERS_4598 + ((uint32_t)*B(effect + 3) << 1) + (uint32_t)(int32_t)S8(effect + O_SEEN_LEVEL));
    CALL2(f_0887DF88, effect, 0x13);
    *B(effect + 139) = S8(owner + 237) != 0 ? 0 : 0xFF;
}

/* ---- objects waiting on a record, an effect played once, a three-part effect ----------------------- */

void f_0891DB50(Cpu *c);   /* (effect, part) */

/* (object, record): the next step (then 0x089DB868) once the record's +2 reaches its +120; until then
   drawn. */
SFA_FUNC(089DB7FC, object_wait_120) {
    gaddr object = ARG(0), record = ARG(1);
    if (S16(record + 2) < (int32_t)(int16_t)*B(object + 120)) { ARG(0) = object; f_08821424(c); return; }
    *B(object + O_STATE + 1) = (uint8_t)(*B(object + O_STATE + 1) + 1);
    CALL2(f_089DB868, object, record);
}

/* (effect): its first frame +0 = 2 and frame 0xB; in step 1 state 3 once the animation ends,
   0x088768F0; drawn. */
SFA_FUNC(0891CC30, effect_play_b) {
    gaddr effect = ARG(0);
    uint32_t step = *B(effect + O_STATE + 1);
    if (step == 0) { *B(effect + O_STATE + 1) = 1; *B(effect) = 2; CALL2(f_0887684C, effect, 0xB); }
    else if (step == 1) {
        if (S8(effect + 75) < 0) { *B(effect + O_STATE) = 3; *B(effect + O_STATE + 1) = 0; *B(effect + O_STATE + 2) = 0; *B(effect + O_STATE + 3) = 0; }
        CALL1(f_088768F0, effect);
    }
    CALL1(f_08821424, effect);
}

/* (effect): state 0 sets up its three 16-byte parts (+0x60, +0x70, +0x80: 0x0891DB50 then a random spot)
   (+12 = -1, +13 = 2, +9 and +72 set, +82 = 3); state 1 takes the next part in turn (+82 round 0 - 2),
   reads its next entry and, while its +5 is not negative, moves it by its steps (+8 / +10 into +12 /
   +14) and shows the effect there with the part's picture; a part done ends it (state 2); states 2 and
   3 free it. */
SFA_FUNC(0891D99C, effect_three_parts) {
    gaddr effect = ARG(0);
    uint32_t state = *B(effect + O_STATE);
    if (state == 0) {
        *B(effect + O_STATE) = 1;
        *B(effect + 12) = 0xFF; *B(effect + 13) = 2; *B(effect + O_9) = 1; *B(effect + 72) = 1;
        *H(effect + O_TIMER) = 3;
        for (uint32_t k = 0; k < 3; k++) {
            gaddr part = effect + 0x60 + 0x10 * k;
            CALL2(f_0891DB50, effect, part);
            CALL2(f_0891DBD8, effect, part);
        }
        return;
    }
    if (state == 2 || state == 3) { CALL1(f_088231C8, effect); return; }
    if (state != 1) return;
    int16_t at = (int16_t)(S16(effect + O_TIMER) + 1);
    *H(effect + O_TIMER) = (uint16_t)(at >= 3 ? 0 : at);
    gaddr part = effect + 0x60 + 0x10 * (uint32_t)S16(effect + O_TIMER);
    CALL2(f_0891DD1C, effect, part);
    if (S8(part + 5) < 0) { *B(effect + O_STATE) = 2; return; }
    *H(part + 12) = (uint16_t)(S16(part + 12) + S16(part + 8));
    *H(part + 14) = (uint16_t)(S16(part + 14) + S16(part + 10));
    *H(effect + O_X + 2) = (uint16_t)S16(part + 12);
    *H(effect + O_Y + 2) = (uint16_t)S16(part + 14);
    *W(effect + 28) = *W(part);
    CALL1(f_088215C4, effect);
}

/* ---- a shot's start by its strength's tables, a copy stepping pictures, an effect pushing its owner - */

void f_0899D448(Cpu *c); void f_0887CA88(Cpu *c); void f_0887CAF4(Cpu *c);

#define SHOT8_DX       0x08A9AF6Cu   /* s16 by strength (+6 for a kind) */
#define SHOT8_DY       0x08A9AF78u
#define SHOT8_SPEED    0x08A9AF48u   /* by strength */
#define SHOT8_SPEEDS_K 0x08A9AF54u   /* (speed, slowing) by strength, for a kind */
#define SLIDE_ANIMS    0x08A8E920u

/* (shot): the next state, +9 cleared, +344 = -1, its owner's +24, its pictures, +73 = 0x3C, no y speed;
   by its strength its offset and speed (for a kind (+3) their own and a slowing), along its facing;
   its tables and first frame (strength, + 3 for a kind), then 0x0899D448. */
SFA_FUNC(0899D2E0, projectile_start_8) {
    gaddr shot = ARG(0);
    *B(shot + O_STATE) = (uint8_t)(*B(shot + O_STATE) + 1);
    *B(shot + O_9) = 0;
    *B(shot + 344) = 0xFF;
    *H(shot + 24) = *H(*W(shot + O_OWNER) + 24);
    *W(shot + O_TABLES_128) = 0x08A99430u; *W(shot + O_TABLES_200) = 0x08A99278u;
    ARG(0) = shot; f_08876998(c);
    int32_t strength = S8(shot + O_LIST_346);
    *B(shot + O_LEVEL) = 0x3C;
    *W(shot + O_BRAKE_Y) = 0; *W(shot + O_SPEED_Y) = 0;
    int kind = *B(shot + 3) != 0;
    int32_t dx = S16(SHOT8_DX + 2 * (uint32_t)strength + (kind ? 6 : 0));
    int32_t dy = S16(SHOT8_DY + 2 * (uint32_t)strength + (kind ? 6 : 0));
    uint32_t speed = kind ? *W(SHOT8_SPEEDS_K + 8 * (uint32_t)strength) : *W(SHOT8_SPEED + 4 * (uint32_t)strength);
    uint32_t slowing = kind ? *W(SHOT8_SPEEDS_K + 8 * (uint32_t)strength + 4) : 0;
    if (*B(shot + O_FACING) == 0) { dx = (int16_t)-dx; speed = (uint32_t)-(int32_t)speed; slowing = (uint32_t)-(int32_t)slowing; }
    *H(shot + O_Y + 2) = (uint16_t)(S16(shot + O_Y + 2) + dy);
    *H(shot + O_X + 2) = (uint16_t)(S16(shot + O_X + 2) + dx);
    *W(shot + O_SPEED_X) = speed; *W(shot + O_BRAKE_X) = slowing;
    *W(shot + O_TABLES_352) = 0x08A991B0u; *W(shot + O_TABLES_356) = 0x08A991D0u;
    CALL2(f_0887684C, shot, (uint32_t)(strength + (kind ? 3 : 0)) & 0xFFFF);
    CALL1(f_0899D448, shot);
}

/* (copy): state 0 starts it (state 1, +9 = 2, +12 = -1, its owner's +24, the owner's picture); state 1
   every +34 frames (+32 counting up between; not while the fight halts) takes the owner's next picture
   while the owner's move lasts (kind 2: its +100's frame without bit 7; else the owner's +4 word
   0x010007xx / 0x0107xxxx), else state 2; drawn with a shown owner. Later states free it. */
SFA_FUNC(08966710, fighter_copy_pictures) {
    gaddr copy = ARG(0), owner = *W(copy + O_OWNER);
    uint32_t state = *B(copy + O_STATE);
    if (state == 0) {
        *B(copy + O_STATE) = 1; *B(copy + O_9) = 2; *B(copy + 12) = 0xFF;
        *H(copy + 24) = *H(owner + 24);
        uint32_t picture = CALL1(f_0887CA88, copy);
        CALL2(f_0887CAF4, copy, picture);
        return;
    }
    if (state != 1) { CALL1(f_088231C8, copy); return; }
    int next = 0;
    if (S8(BATTLE + 37) != 0) *H(copy + 32) = (uint16_t)(S16(copy + 32) + 1);
    else {
        int16_t left = (int16_t)(S16(copy + O_TIMER) - 1);
        *H(copy + O_TIMER) = (uint16_t)left;
        if (left >= 0) *H(copy + 32) = (uint16_t)(S16(copy + 32) + 1);
        else {
            *H(copy + O_TIMER) = 0;
            *H(copy + 32) = (uint16_t)S16(copy + 34);
            int lasts;
            if (*B(copy + 3) == 2) lasts = !(*B(*W(copy + 100)) & 0x80);
            else {
                uint32_t word = *W(owner + 4);
                lasts = (word & 0xFFFFFF00u) == 0x01000700u || (word & 0xFFFF0000u) == 0x01070000u;
            }
            if (!lasts) { *B(copy + O_STATE) = 2; return; }
            next = 1;
        }
    }
    if (next) { uint32_t picture = CALL1(f_0887CA88, copy); CALL2(f_0887CAF4, copy, picture); }
    if (*B(owner + O_SHOWN) != 0) CALL1(f_088215C4, copy);
}

/* (effect): state 0 sets it up from its owner (colour, +148, what it follows), +9 = 1, 0x10 higher, at
   the screen's edge 0x1E0 in facing left (sliding -10 a frame, +0x62) or 0x60 out facing right (+10) by
   the owner's side, its animation (SLIDE_ANIMS + 76) and drawn; state 1 slides 0x10 frames pushing its
   owner too, waits 0x3C, then slides back twice as fast for 4 frames and goes on (state 2); drawn.
   Later states 0x08979D40. */
SFA_FUNC(08979F0C, effect_slide_push_owner) {
    gaddr effect = ARG(0), owner = *W(effect + O_OWNER);
    uint32_t state = *B(effect + O_STATE);
    if (state == 0) {
        *B(effect + O_STATE) = 1;
        *H(effect + O_COLOUR) = *H(owner + O_COLOUR);
        *W(effect + O_FOLLOWS) = *W(owner + O_FOLLOWS);
        *W(effect + 148) = *W(owner + 148);
        *B(effect + O_9) = 1;
        *H(effect + O_Y + 2) = (uint16_t)(S16(effect + O_Y + 2) - 0x10);
        *H(effect + O_TIMER) = 0x10;
        *H(effect + O_X + 2) = (uint16_t)S16(CALL1(f_08821330, effect) + 18);
        if (S8(owner + F_ID) != 0) { *B(effect + O_FACING) = 0; *H(effect + O_X + 2) = (uint16_t)(S16(effect + O_X + 2) + 0x1E0); *H(effect + 0x62) = (uint16_t)-10; }
        else { *B(effect + O_FACING) = 1; *H(effect + O_X + 2) = (uint16_t)(S16(effect + O_X + 2) - 0x60); *H(effect + 0x62) = 10; }
        CALL2(f_0882196C, effect, *W(SLIDE_ANIMS + 76));
        CALL1(f_08821424, effect);
        return;
    }
    if (state != 1) { CALL1(f_08979D40, effect); return; }
    int16_t left = (int16_t)(S16(effect + O_TIMER) - 1);
    uint32_t step = *B(effect + O_STATE + 1);
    *H(effect + O_TIMER) = (uint16_t)left;
    if (step == 0) {
        if (left == 0) { *B(effect + O_STATE + 1) = 1; *H(effect + O_TIMER) = 0x3C; }
        *H(effect + O_X + 2) = (uint16_t)(S16(effect + O_X + 2) + S16(effect + 0x62));
        *H(owner + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + S16(effect + 0x62));
    } else if (step == 1) {
        if (left == 0) { *B(effect + O_STATE + 1) = 2; *H(effect + O_TIMER) = 4; *H(effect + 0x62) = (uint16_t)-(S16(effect + 0x62) << 1); }
    } else {
        if (left == 0) { *B(effect + O_STATE) = 2; *B(effect + O_STATE + 1) = 0; }
        *H(effect + O_X + 2) = (uint16_t)(S16(effect + O_X + 2) + S16(effect + 0x62));
    }
    CALL1(f_08821424, effect);
}

/* ---- steps that run only while something holds, small wrappers, blinking, following its owner ---- */

#include "step.h"

void f_089BE6C4(Cpu *c); void f_089C4760(Cpu *c); void f_089DA8E8(Cpu *c); void f_089BE2DC(Cpu *c);
void f_089BE330(Cpu *c); void f_0889DB2C(Cpu *c); void f_089885CC(Cpu *c); void f_088D3C88(Cpu *c);

#define GAME_FLAG_40   (0x08E75910u + 40)   /* s8 */
#define BATTLE_FLAG_42 (0x092E1228u + 42)   /* s8 */
#define BATTLE_HALT_36 (0x092E1228u + 36)   /* s8 */

/* The object's step, in a frame of its own (so the handler sees the stack the PSP code gives it). */
static void framed(Cpu *c, GuestFunc f) { c->r[29] -= 0x20; f(c); c->r[29] += 0x20; }
static uint8_t count_on(gaddr at) { uint8_t v = (uint8_t)(*B(at) + 1); *B(at) = v; return v; }

/* (object): while GAME + 40 is clear its step (+4) from the table; else 0x0889DB2C with that flag. */
static void step_unless_game_40(Cpu *c, gaddr table, uint32_t back) {
    int8_t flag = S8(GAME_FLAG_40);
    if (flag != 0) { ARG(1) = (uint32_t)(int32_t)flag; framed(c, f_0889DB2C); return; }
    run_step(c, *B(ARG(0) + 4), table, 5, back);
}
SFA_FUNC(0889D3D8, step_unless_game_40_a) { step_unless_game_40(c, 0x08A2ABF4u, 0x0889D424u); }
SFA_FUNC(0889D63C, step_unless_game_40_b) { step_unless_game_40(c, 0x08A2AC4Cu, 0x0889D688u); }
SFA_FUNC(0889D760, step_unless_game_40_c) { step_unless_game_40(c, 0x08A2AC5Cu, 0x0889D7ACu); }
SFA_FUNC(0889D96C, step_unless_game_40_d) { step_unless_game_40(c, 0x08A2ACD0u, 0x0889D9B8u); }

/* (object): step 2 while BATTLE + 42 is set; else its step by +3 (0x08A584F4). */
SFA_FUNC(0890D718, step_by_3_unless_battle_42) {
    if (S8(BATTLE_FLAG_42) != 0) { ARG(1) = 2; *B(ARG(0) + 4) = 2; return; }
    run_step(c, *B(ARG(0) + 3), 0x08A584F4u, 5, 0x0890D764u);
}

/* (object): its step (+4, 0x08A9480C) while its +3 is its owner's character; else 0x089885CC. */
SFA_FUNC(08988120, step_while_owner_character) {
    gaddr object = ARG(0);
    int8_t character = S8(*W(object + 88) + 338);
    uint8_t mine = *B(object + 3);
    if ((int32_t)mine == character) { run_step(c, *B(object + 4), 0x08A9480Cu, 5, 0x0898816Cu); return; }
    ARG(1) = (uint32_t)(int32_t)character; ARG(2) = mine;
    framed(c, f_089885CC);
}

/* (object): its step (+4) while its +139 is its owner's; else 0x088D3C88. */
static void step_while_owner_139(Cpu *c, gaddr table, uint32_t back) {
    gaddr object = ARG(0);
    int8_t theirs = S8(*W(object + 88) + 139), mine = S8(object + 139);
    if (theirs == mine) { run_step(c, *B(object + 4), table, 5, back); return; }
    ARG(1) = (uint32_t)(int32_t)theirs; ARG(2) = (uint32_t)(int32_t)mine;
    framed(c, f_088D3C88);
}
SFA_FUNC(089C584C, step_while_owner_139_a) { step_while_owner_139(c, 0x08AB1888u, 0x089C5898u); }
SFA_FUNC(089CB86C, step_while_owner_139_b) { step_while_owner_139(c, 0x08AB602Cu, 0x089CB8B8u); }

/* (object): +4 / +5 on, then its next routine (the count passed on too). */
SFA_FUNC(089BE6A0, step_on_4_unlink_a) { ARG(1) = count_on(ARG(0) + 4); framed(c, f_089BE6C4); }
SFA_FUNC(089C473C, step_on_4_unlink_b) { ARG(1) = count_on(ARG(0) + 4); framed(c, f_089C4760); }
SFA_FUNC(089DA8C4, step_on_5_call_089DA8E8) { ARG(2) = count_on(ARG(0) + 5); framed(c, f_089DA8E8); }

/* (owner): its two linked objects made (0x089BE2DC, 0x089BE330). */
SFA_FUNC(089BE2B0, new_objects_30_31) {
    gaddr owner = ARG(0);
    f_089BE2DC(c);
    ARG(0) = owner; f_089BE330(c);
}

/* (object): its +0x52 wait runs down; past it the next part (+5) and animation 0x14; else animated. */
SFA_FUNC(0887F448, count_52_then_0887DF88) {
    gaddr object = ARG(0);
    int32_t left = S8(object + 0x52) - 1;
    *B(object + 0x52) = (uint8_t)left;
    ARG(1) = (uint32_t)left & 0x80;
    if (left & 0x80) { ARG(2) = count_on(object + 5); ARG(1) = 0x14; framed(c, f_0887DF88); return; }
    framed(c, f_088219B0);
}

/* (object): every 3 frames it blinks (+140 flips, +13 = +139 + +140); animated. */
SFA_FUNC(08924784, blink_13_then_animate) {
    gaddr object = ARG(0);
    int16_t left = (int16_t)(S16(object + 82) - 1);
    *H(object + 82) = (uint16_t)left;
    if (left == 0) {
        *B(object + 140) = (uint8_t)(S8(object + 140) ^ 1);
        *H(object + 82) = 3;
        *B(object + 13) = (uint8_t)(S8(object + 139) + S8(object + 140));
    }
    framed(c, f_088219B0);
}

/* (object): at its owner's x; step 2 once the owner is gone (+0 clear), else drawn unless the fight
   halts. */
SFA_FUNC(0897193C, follow_owner_x_draw) {
    gaddr object = ARG(0), owner = *W(object + 88);
    *H(object + 18) = (uint16_t)S16(owner + 18);
    if (*B(owner) == 0) { ARG(1) = 2; *B(object + 4) = 2; return; }
    if (S8(BATTLE_HALT_36) != 0) return;
    framed(c, f_088215C4);
}

/* ---- a fighter's flash, two effects either side ------------------------------------------------- */

void f_08862D88(Cpu *c); void f_0886E638(Cpu *c);

#define FLASH_PLACES   0x08A9478Cu   /* (dx, dy) s16 pairs by the fighter's cue */
#define FLASH_PARTS    { 0x9D4, 0x9D8, 0x9E4 }   /* in the fighter's data: three picture parts */
#define FLASH_DONE     0x08A933D8u

/* (owner, fighter): one time in four an effect (list 0, 0x1C) copied from the owner and kept as its
   +0x60, placed by the fighter's cue (toward its facing), +139 the fighter's +373; then the fighter's
   +0x33D cleared, the owner's +0x66 = 8, its three picture parts reset (0x0886E638, 0xB - 0xD),
   0x08862D88 and its +292 = FLASH_DONE. */
SFA_FUNC(08987BCC, fighter_flash) {
    gaddr owner = ARG(0), fighter = ARG(1);
    f_08821368(c);
    if ((c->r[2] & 3) != 0) return;
    ARG(0) = 0; ARG(1) = 0x1C; f_08822EAC(c);
    gaddr flash = c->r[2];
    if (flash == 0) return;
    *W(flash + 88) = *W(owner + 88);
    *B(flash + 12) = (uint8_t)S8(owner + 12); *B(flash + 13) = *B(owner + 13);
    *B(flash + 14) = *B(owner + 14); *B(flash + O_FACING) = *B(owner + O_FACING);
    *H(flash + 24) = *H(owner + 24);
    *W(flash + O_X) = *W(owner + O_X); *W(flash + O_Y) = *W(owner + O_Y);
    *H(flash + O_COLOUR) = *H(owner + O_COLOUR); *W(flash + 164) = *W(owner + 164);
    *W(owner + 0x60) = flash;
    gaddr place = FLASH_PLACES + 4 * (uint32_t)S8(fighter + 77);
    int32_t dx = S16(place), dy = S16(place + 2);
    if (*B(fighter + O_FACING) != 0) dx = -dx;
    *H(flash + O_X + 2) = (uint16_t)(S16(flash + O_X + 2) + dx);
    *H(flash + O_Y + 2) = (uint16_t)(S16(flash + O_Y + 2) + dy);
    *B(flash + 139) = (uint8_t)S8(fighter + 373);
    *B(fighter + 0x33D) = 0;
    *B(owner + 0x66) = 8;
    static const uint32_t parts[3] = FLASH_PARTS;
    for (uint32_t i = 0; i < 3; i++) {
        gaddr data = *W(fighter + 416);
        ARG(0) = data + parts[i]; ARG(1) = *W(data + 196); ARG(2) = *W(data + 192); ARG(3) = 0xB + i;
        f_0886E638(c);
    }
    ARG(0) = fighter; f_08862D88(c);
    *W(fighter + 292) = FLASH_DONE;
}

/* (object): two effects of list 0x29 (0 and 1) tied to it with its looks, 0x54 up and 0x32 behind and
   ahead of it (stopping if one can't be made). */
SFA_FUNC(0891EA80, effects_two_29) {
    gaddr object = ARG(0);
    for (uint32_t k = 0; k < 2; k++) {
        ARG(0) = 0x29; ARG(1) = k; f_08822EAC(c);
        gaddr effect = c->r[2];
        if (effect == 0) return;
        *B(effect + 14) = *B(object + 14); *B(effect + 12) = (uint8_t)S8(object + 12); *B(effect + 13) = *B(object + 13);
        *H(effect + 38) = (uint16_t)S16(object + 38);
        *W(effect + 88) = object;
        *H(effect + 24) = *H(object + 24);
        *B(effect + O_FACING) = *B(object + O_FACING);
        int ahead = (*B(effect + O_FACING) != 0) == (k == 1);
        *H(effect + O_X + 2) = (uint16_t)(S16(object + O_X + 2) + (ahead ? 0x32 : -0x32));
        *H(effect + O_Y + 2) = (uint16_t)(S16(object + O_Y + 2) + 0x54);
        *H(effect + O_COLOUR) = *H(object + O_COLOUR);
        *W(effect + 164) = *W(object + 164);
    }
}

/* ---- falling objects, a projectile through a speed block, a fighter's picture parts reset --------- */

void f_0887684C(Cpu *c); void f_08876998(Cpu *c);

#define FALL_TABLES_352 0x08A8C208u
#define FALL_TABLES_356 0x08A8C250u
#define FALL_PICTURES   0x08A8BC00u
#define FALL_PICTURES_B 0x08A8BA68u
#define FALL_OFFSETS    0x08A8E03Cu   /* s16 by +73 */
#define FALL_FRAMES     0x08A8E02Cu   /* s8, sixteen to pick from */
#define SPEED_BLOCK     0x08B0400Cu   /* x speed, x slowing, x offset: a block of three words the start goes through */
#define SHOT9_SPEEDS    0x08A92BA0u   /* 16 bytes by strength + kind: x, x slowing, y, fall */
#define SHOT9_FRAMES    0x08A92C00u   /* u8 by strength + kind */

/* The start the falling objects share: on, +9 cleared, +344 = -1, its owner's +24, its tables and
   pictures. */
static void falling_start(Cpu *c, gaddr object, gaddr owner) {
    *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
    *B(object + O_9) = 0;
    *B(object + 344) = 0xFF;
    *H(object + 24) = *H(owner + 24);
    *W(object + O_TABLES_352) = FALL_TABLES_352; *W(object + O_TABLES_356) = FALL_TABLES_356;
    *W(object + O_TABLES_128) = FALL_PICTURES; *W(object + O_TABLES_200) = FALL_PICTURES_B;
    c->r[5] = 0x08A90000u;
    ARG(0) = object; f_08876998(c);
}

/* (object): falls from 192 above 16 below its owner's floor at a random place 64 - 319 in from the
   screen's edge (falling -0.28, 60 frames), in the air, +112 = 3, aimed at itself, with its owner's
   looks; a shadow (list 0x27, 0xF) tied to it; frame strength + 3. */
SFA_FUNC(0896FA6C, falling_object_start) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    falling_start(c, object, owner);
    *B(object + 122) = (uint8_t)S8(owner + 122); *B(object + 347) = 0; *B(object + 121) = (uint8_t)S8(owner + 121);
    *B(object + 14) = *B(owner + 14); *B(object + 12) = (uint8_t)S8(owner + 12); *B(object + 13) = *B(owner + 13);
    *H(object + 38) = (uint16_t)S16(owner + 38);
    *B(object + O_LEVEL) = 1; *H(object + 112) = 3; *W(object + 92) = object;
    ARG(0) = owner; f_08821330(c);
    int32_t edge = S16(c->r[2] + O_X + 2);
    f_08821368(c);
    *H(object + O_X + 2) = (uint16_t)(edge + (int32_t)(c->r[2] & 0xFF) + 0x40);
    *H(object + 132) = (uint16_t)(S16(owner + 132) + 0x10);
    *H(object + O_Y + 2) = (uint16_t)(S16(object + 132) + 0xC0);
    *H(object + O_COLOUR) = (uint16_t)(int32_t)S8(owner + 337);
    *W(object + O_BRAKE_X) = 0; *W(object + 164) = *W(owner + 164);
    *W(object + O_SPEED_Y) = 0; *W(object + O_SPEED_X) = 0; *W(object + O_BRAKE_Y) = 0xFFFFB800u;
    *B(object + 0x53) = 0x3C;
    *B(object) = 1;
    ARG(0) = 0x27; ARG(1) = 0xF; f_08822EAC(c);
    if (c->r[2] != 0) *W(c->r[2] + O_OWNER) = object;
    ARG(0) = object; ARG(1) = ((uint32_t)S8(object + O_LIST_346) + 3) & 0xFFFF; f_0887684C(c);
}

/* (object): falls from 200 above its owner's floor over the owner, with its owner's looks, moved along
   by its +73's offset, +82 = 6 for odd +73s; frame strength + one of sixteen at random. */
SFA_FUNC(0896F73C, falling_object_start_2) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    falling_start(c, object, owner);
    *B(object + 122) = (uint8_t)S8(owner + 122); *B(object + 121) = (uint8_t)S8(owner + 121);
    *B(object + 14) = *B(owner + 14); *B(object + O_FACING) = *B(owner + O_FACING);
    *B(object + 12) = (uint8_t)S8(owner + 12); *B(object + 13) = *B(owner + 13);
    *H(object + 112) = 0; *H(object + 38) = (uint16_t)S16(owner + 38);
    *H(object + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(object + 132) = (uint16_t)S16(owner + 132);
    *W(object + O_BRAKE_X) = 0;
    *H(object + O_Y + 2) = (uint16_t)(S16(owner + 132) + 0xC8);
    *W(object + O_SPEED_Y) = 0; *W(object + O_SPEED_X) = 0; *W(object + O_BRAKE_Y) = 0xFFFFB800u;
    *H(object + O_COLOUR) = (uint16_t)(int32_t)S8(owner + 337);
    *W(object + 164) = *W(owner + 164);
    int32_t which = S8(object + O_LEVEL);
    int32_t dx = S16(FALL_OFFSETS + 2 * (uint32_t)which);
    *H(object + O_X + 2) = (uint16_t)(*B(object + O_FACING) != 0 ? S16(object + O_X + 2) + dx : S16(object + O_X + 2) - dx);
    *H(object + O_TIMER) = (which & 1) ? 6 : 0;
    ARG(0) = (which & 1) ? 6u : 0u;
    f_08821368(c);
    ARG(0) = object;
    ARG(1) = ((uint32_t)(S8(FALL_FRAMES + (c->r[2] & 0xF)) + S8(object + O_LIST_346))) & 0xFFFF;
    f_0887684C(c);
}

/* (projectile): on, with its owner's picture, colour, floor and +164, its tables and pictures, +260 =
   (0x15 - 2 x +10) & 0x1F, on the ground with no y speed; its speeds by strength + kind (+3), the x ones
   and an x offset of 0x4D going through SPEED_BLOCK and turned for its facing, 0x5B up, +344 and its
   frame by strength + kind. */
SFA_FUNC(08982D04, projectile_start_9) {
    gaddr shot = ARG(0), owner = *W(shot + O_OWNER);
    *B(shot + O_STATE) = (uint8_t)(*B(shot + O_STATE) + 1);
    *B(shot + O_9) = 0;
    *H(shot + 24) = *H(owner + 24); *H(shot + 132) = (uint16_t)S16(owner + 132);
    *H(shot + O_COLOUR) = *H(owner + O_COLOUR); *W(shot + 164) = *W(owner + 164);
    *W(shot + O_TABLES_352) = 0x08A910E0u; *W(shot + O_TABLES_356) = 0x08A91100u;
    *W(shot + O_TABLES_128) = 0x08A91788u; *W(shot + O_TABLES_200) = 0x08A91690u;
    c->r[5] = 0x08A910E0u; c->r[6] = 0x08A90000u;
    ARG(0) = shot; f_08876998(c);
    *B(shot + 260) = (uint8_t)((uint32_t)(int8_t)(0x15 - 2u * *B(shot + 10)) & 0x1F);
    *B(shot + 123) = 0; *B(shot + O_LEVEL) = 0; *W(shot + O_SPEED_Y) = 0;
    gaddr speeds = SHOT9_SPEEDS + 16u * ((uint32_t)S8(shot + O_LIST_346) + *B(shot + 3));
    *W(SPEED_BLOCK + 8) = 0x4D;
    *W(SPEED_BLOCK) = *W(speeds); *W(SPEED_BLOCK + 4) = *W(speeds + 4);
    *W(shot + O_SPEED_Y) = *W(speeds + 8); *W(shot + O_BRAKE_Y) = *W(speeds + 12);
    if (*B(shot + O_FACING) == 0)
        for (int i = 0; i < 3; i++) *W(SPEED_BLOCK + 4 * i) = (uint32_t)-(int32_t)*W(SPEED_BLOCK + 4 * i);
    *W(shot + O_SPEED_X) = *W(SPEED_BLOCK); *W(shot + O_BRAKE_X) = *W(SPEED_BLOCK + 4);
    *H(shot + O_X + 2) = (uint16_t)(S16(shot + O_X + 2) + (int32_t)*W(SPEED_BLOCK + 8));
    *H(shot + O_Y + 2) = (uint16_t)(S16(shot + O_Y + 2) + 0x5B);
    *B(shot + 344) = *B(SHOT9_FRAMES + (uint32_t)S8(shot + O_LIST_346) + *B(shot + 3));
    ARG(0) = shot; ARG(1) = (uint32_t)S8(shot + 344) & 0xFFFF; f_0887684C(c);
}

/* (fighter): every picture part in its data reset (0x0886E638 with the data's +196 / +192): +0x9D4 ..
   +0x9EC as 1 - 7, +0x9F0 as 9, +0x9FC as 0x10, +0x10 / +0x18 / +0x20 / +0x28 / +0x2C as 0 / 8 / 0xC /
   0xD / 0xE, +0x80 and +0x84 (twice) as 0xF; then the parts in use: three of +0x9D4, +0x9C8, +0x9F0 and
   +0x9FC. */
SFA_FUNC(089C393C, fighter_parts_reset) {
    gaddr data = *W(ARG(0) + 416);
    static const uint16_t parts[17] = { 0x9D4, 0x9D8, 0x9DC, 0x9E0, 0x9E4, 0x9E8, 0x9EC, 0x9F0, 0x9FC,
        0x10, 0x18, 0x20, 0x28, 0x2C, 0x80, 0x84, 0x84 };
    static const uint8_t ids[17] = { 1, 2, 3, 4, 5, 6, 7, 9, 0x10, 0, 8, 0xC, 0xD, 0xE, 0xF, 0xF, 0xF };
    for (int i = 0; i < 17; i++) {
        ARG(0) = data + parts[i]; ARG(1) = *W(data + 196); ARG(2) = *W(data + 192); ARG(3) = ids[i];
        f_0886E638(c);
    }
    for (uint32_t i = 0; i < 3; i++) *W(data + 2504 + 4 * i) = data + 0x9D4;
    *W(data + 20) = data + 0x9C8; *W(data + 28) = data + 0x9F0; *W(data + 36) = data + 0x9FC;
}

/* ---- moving by speeds, small set-ups from an owner, counts that step on -------------------------- */


void f_0896F5F8(Cpu *c); void f_0896F658(Cpu *c); void f_08912FBC(Cpu *c); void f_0887E7AC(Cpu *c);
void f_0882324C(Cpu *c); void f_088230F4(Cpu *c);

#define SPARK_RECORD_A 0x08B026ACu
#define SPARK_RECORD_B 0x08B026BCu
#define CYCLE_COLOURS  0x08A64630u   /* u8, eight */
#define HEALTH_VALUES  0x08A8AAA8u   /* a table by character (+346), less 3: a word by health */

/* x by its speed along its facing, the speed changed by its slowing; the new speed. */
static uint32_t move_along(gaddr object) {
    uint32_t speed = *W(object + O_SPEED_X);
    *W(object + O_X) += *B(object + O_FACING) != 0 ? speed : 0u - speed;
    uint32_t next = speed + *W(object + O_BRAKE_X);
    *W(object + O_SPEED_X) = next;
    return next;
}
SFA_FUNC(088D3140, move_x_facing_c) { move_along(ARG(0)); }
SFA_FUNC(089B298C, move_x_facing_d) { move_along(ARG(0)); }
SFA_FUNC(089613E8, move_x_facing_answer_a) { RETURN(move_along(ARG(0))); }
SFA_FUNC(0899CF0C, move_x_facing_answer_b) { RETURN(move_along(ARG(0))); }
/* The same, stopped once the speed would turn round. */
SFA_FUNC(089452F8, move_x_facing_stop) {
    gaddr object = ARG(0);
    if ((int32_t)move_along(object) < 0) { *W(object + O_BRAKE_X) = 0; *W(object + O_SPEED_X) = 0; }
}

/* Moved on both axes, only the y speed changing. */
static void move_both(gaddr object) {
    uint32_t vy = *W(object + O_SPEED_Y), vx = *W(object + O_SPEED_X);
    *W(object + O_Y) += vy;
    *W(object + O_X) += vx;
    *W(object + O_SPEED_Y) = vy + *W(object + O_BRAKE_Y);
}
/* (object): moved; 1 once it is at or below its floor. */
SFA_FUNC(08963F34, move_not_below_132) {
    gaddr object = ARG(0);
    move_both(object);
    RETURN(!(S16(object + 132) < S16(object + O_Y + 2)));
}
/* (object): moved; how far its floor is below it (s16). */
SFA_FUNC(088FF65C, move_132_less_22) {
    gaddr object = ARG(0);
    move_both(object);
    RETURN((uint32_t)(int32_t)(int16_t)(S16(object + 132) - S16(object + O_Y + 2)));
}

/* (object): 0x0896F5F8 then 0x0896F658 (x, then y). */
SFA_FUNC(0896F62C, move_x_facing_then_y) {
    gaddr object = ARG(0);
    f_0896F5F8(c);
    ARG(0) = object; f_0896F658(c);
}

/* (object): 0x08912FBC, then stopped if going back. */
SFA_FUNC(08911550, call_08912FBC_stop_back) {
    gaddr object = ARG(0);
    f_08912FBC(c);
    if (*W(object + O_SPEED_X) & 0x80000000u) { *W(object + O_SPEED_X) = 0; *W(object + O_BRAKE_X) = 0; }
}

/* (object): on a step while its animation is over, then animated and drawn. */
SFA_FUNC(089A23F0, step_if_75_animate_run) {
    gaddr object = ARG(0);
    if (S8(object + 75) < 0) *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
    f_088219B0(c);
    ARG(0) = object; f_08821424(c);
}

/* (-, a, b): a spark record (+0 = 0, +1 = 1, +2 its kind, +4 = a, +6 = b) handed to 0x0887E7AC. */
static void spark_record(Cpu *c, gaddr record, uint32_t kind) {
    *B(record) = 0; *B(record + 1) = 1;
    *H(record + 4) = (uint16_t)ARG(1);
    *B(record + 2) = (uint8_t)kind;
    *H(record + 6) = (uint16_t)ARG(2);
    ARG(1) = record; ARG(3) = kind; c->r[8] = record; c->r[9] = 1;
    f_0887E7AC(c);
}
SFA_FUNC(0887E460, record_08B026AC) { spark_record(c, SPARK_RECORD_A, 0x30); }
SFA_FUNC(0887E4E0, record_08B026BC) { spark_record(c, SPARK_RECORD_B, 0x16); }

/* (object): step 2 once its +78 is its owner's, else animated. */
SFA_FUNC(08924500, step_2_or_animate) {
    gaddr object = ARG(0);
    ARG(1) = 2;
    if (S8(object + 78) == S8(*W(object + O_OWNER) + 78)) { *B(object + O_STATE) = 2; return; }
    f_088219B0(c);
}

/* (object): its wait runs down; past it the next part and +0x53 = 2. */
SFA_FUNC(0896F97C, count_82_then_step_6) {
    gaddr object = ARG(0);
    int16_t left = (int16_t)(S16(object + O_TIMER) - 1);
    *H(object + O_TIMER) = (uint16_t)left;
    if (left >= 0) return;
    *B(object + 6) = (uint8_t)(*B(object + 6) + 1);
    *B(object + 0x53) = 2;
}

/* (object): set up from its owner: +72 set, its facing, picture, +12 .. +14 and +38. */
SFA_FUNC(08971DA8, object_from_owner) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    *B(object + 72) = 1;
    *B(object + O_FACING) = *B(owner + O_FACING);
    *H(object + 24) = *H(owner + 24);
    *B(object + 12) = (uint8_t)S8(owner + 12); *B(object + 13) = *B(owner + 13); *B(object + 14) = *B(owner + 14);
    *H(object + 38) = (uint16_t)S16(owner + 38);
}

/* The next state, set up from a fighter: its picture, character (+3), +12 .. +14, `cleared` cleared,
   no wait. */
static void step_from_fighter(gaddr object, gaddr fighter, unsigned cleared) {
    *B(object + O_STATE) = (uint8_t)(*B(object + O_STATE) + 1);
    *H(object + 24) = *H(fighter + 24);
    *B(object + 3) = (uint8_t)S8(fighter + 338);
    *B(object + 12) = (uint8_t)S8(fighter + 12); *B(object + 13) = *B(fighter + 13);
    *B(object + cleared) = 0;
    *B(object + 14) = *B(fighter + 14);
    *H(object + O_TIMER) = 0;
}
SFA_FUNC(08981B58, step_on_4_from_fighter_127) { step_from_fighter(ARG(0), ARG(1), 127); }
SFA_FUNC(0893B4C4, step_on_4_from_owner) { step_from_fighter(ARG(0), *W(ARG(0) + O_OWNER), 78); }

/* (object, owner): the owner's +40 / +44 / +48 that point at it cleared, then it is freed. */
SFA_FUNC(0899D26C, unlink_40_48_then_free) {
    gaddr object = ARG(0), owner = ARG(1);
    uint32_t last = 0;
    for (unsigned at = 40; at <= 48; at += 4) { last = *W(owner + at); if (last == object) *W(owner + at) = 0; }
    ARG(2) = last;
    f_0882324C(c);
}

/* (object): its owner's shot count down (its shot cleared at 0), +502 cleared for kind 0, then
   0x088230F4 (object, owner, kind). */
static void shot_gone(Cpu *c) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    *B(owner + 536) = (uint8_t)(*B(owner + 536) - 1);
    if (*B(owner + 536) == 0) *W(owner + 228) = 0;
    uint8_t kind = *B(object + 3);
    if (kind == 0) *B(owner + 502) = 0;
    ARG(1) = owner; ARG(2) = kind;
    f_088230F4(c);
}
SFA_FUNC(08900BBC, owner_536_502_a) { shot_gone(c); }
SFA_FUNC(0899D63C, owner_536_502_b) { shot_gone(c); }

/* (object): its colour cycles through eight (+0x153), on its owner's row. */
SFA_FUNC(0891D3D8, cycle_colour_13) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    *B(object + 0x153) = (uint8_t)((S8(object + 0x153) + 1) & 7);
    *B(object + 13) = (uint8_t)(*B(CYCLE_COLOURS + (uint32_t)(int32_t)S8(object + 0x153)) + *B(owner + 13));
}

/* (object): the next part (+5), then its frame 7 for kind 1, else 6. */
SFA_FUNC(089410F8, step_on_5_0887684C_by_3) {
    gaddr object = ARG(0);
    uint8_t kind = *B(object + 3);
    *B(object + 5) = (uint8_t)(*B(object + 5) + 1);
    ARG(2) = kind; ARG(1) = kind != 0 ? 7 : 6;
    f_0887684C(c);
}

/* (object): its pictures (+128) by its health from its character's table, then 0x08876998. */
SFA_FUNC(08965F58, value_by_health) {
    gaddr object = ARG(0);
    gaddr table = *W(HEALTH_VALUES + (uint32_t)(int32_t)S8(object + 346) * 4 - 12);
    uint32_t at = (uint32_t)(int32_t)S16(object + 112) << 2;
    uint32_t pictures = *W(table + at);
    ARG(2) = at; ARG(1) = pictures;
    *W(object + 128) = pictures;
    f_08876998(c);
}

/* ---- a projectile's frame ------------------------------------------------------------------------ */

void f_08821384(Cpu *c); void f_08874934(Cpu *c); void f_088768F0(Cpu *c); void f_0891C6C4(Cpu *c);
void f_0891CCEC(Cpu *c); void f_0891CD58(Cpu *c); void f_0891ED28(Cpu *c);

#define BUILD_UP_FRAMES 0x08A64544u  /* u8 by strength (+3 for the second kind) */

/* (projectile): unless the fight halts (BATTLE + 37 / + 78), part 0 builds up (0x0891CD58) for its
   strength's frames and then flies (part 1, 0x0891C6C4, 0x0891CCEC); while building, its owner's +539
   ends it, the round's end dims it, every other frame a trail spark (0x0891ED28), 0x088768F0 and
   without +126 its push boxes (0x08874934). Part 1 flies (0x0891CCEC, moved, 0x088768F0, 0x08821384).
   Drawn. */
SFA_FUNC(0891C790, projectile_frame) {
    gaddr shot = ARG(0);
    if (S8(BATTLE + 37) == 0 && S8(BATTLE + 78) == 0) {
        uint32_t part = *B(shot + 6);
        if (part == 0) {
            CALL1(f_0891CD58, shot);
            int32_t which = (S8(shot + 347) != 0 ? 3 : 0) + S8(shot + 346);
            *B(shot + 0x53) = (uint8_t)(*B(shot + 0x53) + 1);
            if ((int32_t)*B(shot + 0x53) >= (int32_t)*B(BUILD_UP_FRAMES + (uint32_t)which)) {
                *B(shot + 6) = (uint8_t)(*B(shot + 6) + 1);
                CALL1(f_0891C6C4, shot);
                CALL1(f_0891CCEC, shot);
            } else {
                if (S8(*W(shot + O_OWNER) + 539) != 0) { *B(shot + 4) = 3; *B(shot + 5) = 0; *B(shot + 6) = 0; *B(shot + 7) = 0; }
                if (S8(BATTLE + 7) != 0) *B(shot) = 2;
                int8_t left = (int8_t)(S8(shot + 0x6E) - 1);
                *B(shot + 0x6E) = (uint8_t)left;
                if (left < 0) { *B(shot + 0x6E) = 1; CALL1(f_0891ED28, shot); }
                CALL1(f_088768F0, shot);
                if (S8(shot + 126) == 0) CALL1(f_08874934, shot);
            }
        } else if (part == 1) {
            CALL1(f_0891CCEC, shot);
            *W(shot + O_X) += *W(shot + O_SPEED_X);
            *W(shot + O_Y) += *W(shot + O_SPEED_Y);
            CALL1(f_088768F0, shot);
            CALL1(f_08821384, shot);
        }
    }
    CALL1(f_08821424, shot);
}

/* ---- small set-ups, counts and moves for objects ------------------------------------------------ */

void f_0893AAD0(Cpu *c); void f_0896F708(Cpu *c); void f_0896FA38(Cpu *c);

#define AT_FIGHTER_ANIMS 0x08A90CF0u   /* +680 the animation */
#define SHOT_139_BY_KIND 0x08A516D0u   /* s16 by +346 */

/* (object): +72 set, then 0x0893AAD0. */
SFA_FUNC(0893AAB0, set_72_then_0893AAD0) { ARG(1) = 1; *B(ARG(0) + 72) = 1; f_0893AAD0(c); }

/* (object): on a step while its animation is over (the new step passed on), then animated. */
static void step_while_ended(Cpu *c) {
    gaddr object = ARG(0);
    int8_t ended = S8(object + 75);
    ARG(1) = (uint32_t)(int32_t)ended;
    if (ended < 0) ARG(1) = count_on(object + O_STATE);
    f_088219B0(c);
}
SFA_FUNC(0891E634, step_if_75_animate_a) { step_while_ended(c); }
SFA_FUNC(0893AD20, step_if_75_animate_b) { step_while_ended(c); }

/* (object): on its owner's cue the next part (+5) and drawn. */
SFA_FUNC(08941B48, owner_77_step_on_5) {
    gaddr object = ARG(0);
    int8_t cue = S8(*W(object + O_OWNER) + 77);
    ARG(1) = (uint32_t)(int32_t)cue;
    if (cue != 0) { ARG(2) = count_on(object + 5); f_08821424(c); }
}

/* (object): with its owner in the air the next part (+5) and animation 0xF. */
SFA_FUNC(088F1C10, owner_73_step_on_5) {
    gaddr object = ARG(0);
    int8_t airborne = S8(*W(object + O_OWNER) + 73);
    ARG(1) = (uint32_t)(int32_t)airborne;
    if (airborne != 0) { ARG(2) = count_on(object + 5); ARG(1) = 0xF; f_0887DF88(c); }
}

/* (object): state 3 once its animation is over, then 0x088768F0 (object, 3). */
SFA_FUNC(08940E68, step_3_if_75) {
    gaddr object = ARG(0);
    if (S8(object + 75) < 0) { *B(object + 4) = 3; *B(object + 5) = 0; *B(object + 6) = 0; *B(object + 7) = 0; }
    ARG(1) = 3;
    f_088768F0(c);
}

/* (owner, kind): an object of list 0x24 tied to the owner; the object (or 0). */
SFA_FUNC(089B2A64, new_object_24_owned) {
    gaddr owner = ARG(0);
    ARG(1) &= 0xFF; ARG(0) = 0x24;
    f_08822EAC(c);
    gaddr object = c->r[2];
    ARG(0) = object;
    if (object != 0) *W(object + O_OWNER) = owner;
}

/* (object): drawn on frames where GAME + 32 plus GAME + 66 is odd. */
SFA_FUNC(089134DC, every_other_frame_08821424) {
    uint32_t odd = (uint32_t)(*B(GAME + 32) + S8(GAME + 66)) & 1;
    ARG(1) = odd;
    if (odd) f_08821424(c);
}

/* (object): 0x0896FA38 for kind 1, else 0x0896F708. */
SFA_FUNC(0896F6CC, by_3) {
    ARG(1) = *B(ARG(0) + 3);
    if (ARG(1) != 0) f_0896FA38(c); else f_0896F708(c);
}

/* (object): at its fighter's (+92) place, +72 cleared, then its animation. */
SFA_FUNC(08980F28, at_fighter_animation) {
    gaddr object = ARG(0), fighter = *W(object + 92);
    *B(object + 72) = 0;
    *H(object + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
    *H(object + O_Y + 2) = (uint16_t)S16(fighter + O_Y + 2);
    ARG(2) = 0x08A90000u;
    ARG(1) = *W(AT_FIGHTER_ANIMS + 680);
    f_0882196C(c);
}

/* Steps run from a table after a field is set first. */
SFA_FUNC(0890017C, step_1_then_0890017C) { *B(ARG(0) + 1) = 1; run_step(c, *B(ARG(0) + 6), 0x08A4BC0Cu, 5, 0x089001ACu); }
SFA_FUNC(089C8858, step_6_8_then_089C8858) { *B(ARG(0) + 6) = 8; run_step(c, *B(ARG(0) + 7), 0x08AB5DE8u, 5, 0x089C8888u); }
SFA_FUNC(089C8CB0, step_6_8_then_089C8CB0) { *B(ARG(0) + 6) = 8; run_step(c, *B(ARG(0) + 7), 0x08AB5E10u, 5, 0x089C8CE0u); }

/* (object): along its facing by its speed, the speed changed by its slowing. */
SFA_FUNC(0896F5F8, move_x_facing_b) { move_along(ARG(0)); }

/* (object): the same, only while the speed is not negative. */
SFA_FUNC(08931A94, move_x_facing_forward) {
    gaddr object = ARG(0);
    if ((int32_t)*W(object + O_SPEED_X) >= 0) move_along(object);
}

/* (object): 1 while falling more than 16 above its floor. */
SFA_FUNC(089958E4, falling_above_132) {
    gaddr object = ARG(0);
    if ((int32_t)*W(object + O_SPEED_Y) >= 0) { RETURN(0); return; }
    RETURN(S16(object + 132) + 16 < S16(object + O_Y + 2));
}

/* (object): the next state, shown, +72 / +15 set, its owner's picture, colour 5. */
SFA_FUNC(088F1B78, start_from_owner_24) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    count_on(object + O_STATE);
    *B(object + O_9) = 1; *B(object + 72) = 1; *B(object + 15) = 1;
    *H(object + 24) = *H(owner + 24);
    *H(object + O_COLOUR) = 5;
}

/* (object, fighter): +139 = -1, or by its kind (+346) unless the fighter's choice is negative. */
SFA_FUNC(08904C94, set_139_by_346) {
    gaddr object = ARG(0), fighter = ARG(1);
    *B(object + 139) = 0xFF;
    if (S8(fighter + 386) < 0) return;
    *B(object + 139) = (uint8_t)S16(SHOT_139_BY_KIND + (uint32_t)(int32_t)S8(object + O_LIST_346) * 2);
}

/* (object, fighter): set up from its fighter: picture, character (+3), +12 .. +14; +78 cleared. */
static void set_from_fighter(gaddr object, gaddr fighter) {
    *H(object + 24) = *H(fighter + 24);
    *B(object + 3) = (uint8_t)S8(fighter + 338);
    *B(object + 12) = (uint8_t)S8(fighter + 12); *B(object + 13) = *B(fighter + 13);
    *B(object + 78) = 0;
    *B(object + 14) = *B(fighter + 14);
}
SFA_FUNC(08947C34, start_1_from_fighter) { *B(ARG(0) + O_STATE) = 1; set_from_fighter(ARG(0), ARG(1)); }
SFA_FUNC(0890047C, step_on_4_from_fighter) { count_on(ARG(0) + O_STATE); set_from_fighter(ARG(0), ARG(1)); }

/* (object): moved (only y's speed changing); how high it is above its floor. */
SFA_FUNC(088F3FA4, move_height_a) { gaddr object = ARG(0); move_both(object); RETURN((uint32_t)(S16(object + O_Y + 2) - S16(object + 132))); }
SFA_FUNC(088F8AF8, move_height_b) { gaddr object = ARG(0); move_both(object); RETURN((uint32_t)(S16(object + O_Y + 2) - S16(object + 132))); }
/* (object): moved; 1 while above its floor. */
SFA_FUNC(08929118, move_below_132) { gaddr object = ARG(0); move_both(object); RETURN(S16(object + 132) < S16(object + O_Y + 2)); }

/* ---- objects moving, counting, following their owner, made beside or linked ------------------------ */

void f_08993090(Cpu *c); void f_089930D8(Cpu *c); void f_089BB148(Cpu *c); void f_08832024(Cpu *c);
void f_0887E278(Cpu *c); void f_0891B9E0(Cpu *c); void f_089B2A64(Cpu *c); void f_08822F54(Cpu *c);
void f_088D3B50(Cpu *c); void f_0887FB14(Cpu *c); void f_089134A0(Cpu *c); void f_089134DC(Cpu *c);
void f_0896F62C(Cpu *c);

#define SPEEDS_824     0x08A76354u   /* 12 bytes by +824: y speed, fall, +0x334 */
#define CAMERA_AT      0x092E88A0u   /* +10 / +16 its x */
#define STEPS_37_A     0x08AAA320u
#define STEPS_37_B     0x08AAA330u
#define STEPS_37_C     0x08AAA340u
#define SPEEDS_5808    0x08A95808u   /* (x, slowing) by strength */
#define SPEEDS_C034    0x08A9C034u
#define NUDGES_8518    0x08A58518u   /* (dx, dy) s16 by kind */
#define NUDGES_62C4    0x08A762C4u   /* s16 by 3 x cue + strength */
#define SIDE_ANIMS     0x08A6569Cu   /* animations by +78; +84 the side's */
#define CAMERA_ANIMS   0x08A90CF0u   /* +636 the camera's */

/* (object): 0x08993090 then 0x089930D8 (x along its facing, then y). */
SFA_FUNC(08993064, move_x_then_y_c) {
    gaddr object = ARG(0);
    f_08993090(c);
    ARG(0) = object; f_089930D8(c);
}

/* (object): y by its speed (and its fall), then x along its facing as it slows. */
SFA_FUNC(088F504C, move_y_then_x_facing) {
    gaddr object = ARG(0);
    uint32_t fall = *W(object + O_SPEED_Y);
    *W(object + O_Y) += fall;
    *W(object + O_SPEED_Y) = fall + *W(object + O_BRAKE_Y);
    move_along(object);
}

/* (object): x by its speed (the one's complement of it without +78), stopped once it would turn round. */
SFA_FUNC(089120F0, move_x_by_78_stop) {
    gaddr object = ARG(0);
    uint32_t speed = *W(object + O_SPEED_X);
    *W(object + O_X) += S8(object + 78) == 0 ? ~speed : speed;
    uint32_t next = speed + *W(object + O_BRAKE_X);
    *W(object + O_SPEED_X) = next;
    if (next & 0x80000000u) { *W(object + O_SPEED_X) = 0; *W(object + O_BRAKE_X) = 0; }
}

/* (object): its x speed stopped when it points back from its facing, then 0x0891B9E0. */
SFA_FUNC(0891B994, stop_backwards_then_move) {
    gaddr object = ARG(0);
    int32_t speed = (int32_t)*W(object + O_SPEED_X);
    uint8_t facing = *B(object + O_FACING);
    ARG(1) = facing;
    if ((speed < 0) == (facing != 0)) { *W(object + O_BRAKE_X) = 0; *W(object + O_SPEED_X) = 0; }
    f_0891B9E0(c);
}

/* (fighter): its opponent moved by +0x3A8 / +0x3AC, which change by +0x3B0 / +0x3B4. */
SFA_FUNC(08937744, move_partner) {
    gaddr fighter = ARG(0), other = *W(fighter + 92);
    *W(other + O_X) += *W(fighter + 0x3A8);
    uint32_t fall = *W(fighter + 0x3AC);
    *W(fighter + 0x3A8) += *W(fighter + 0x3B0);
    *W(other + O_Y) += fall;
    *W(fighter + 0x3AC) += *W(fighter + 0x3B4);
}

/* (object): y speed, fall and +0x334 from the row of +824; no x speed. */
SFA_FUNC(08946074, speeds_by_824) {
    gaddr object = ARG(0), row = SPEEDS_824 + *W(object + 824) * 12;
    *W(object + O_SPEED_Y) = *W(row); *W(object + O_BRAKE_Y) = *W(row + 4); *W(object + 0x334) = *W(row + 8);
    *W(object + O_BRAKE_X) = 0; *W(object + O_SPEED_X) = 0;
}

/* (object): thrown toward the camera's x + 640 (0x089BB148). */
SFA_FUNC(089BB11C, throw_towards_camera) {
    ARG(2) = 0x2800000u;
    ARG(1) = *W(CAMERA_AT + 16) + 0x2800000u;
    f_089BB148(c);
}

/* (record, object): +22 counts down; below 0 0x08832024 (the reset and its palettes). */
SFA_FUNC(08831FBC, count_22_then_reset) {
    gaddr record = ARG(0);
    int16_t left = (int16_t)(S16(record + 22) - 1);
    *H(record + 22) = (uint16_t)left;
    ARG(2) = (uint32_t)(int32_t)left;
    if (left < 0) f_08832024(c);
}

/* (object): at its owner's place moved by +112 / +114 (x mirrored by the owner's facing). */
SFA_FUNC(0887FB14, at_owner_offset) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    uint8_t facing = *B(owner + O_FACING);
    int16_t dx = S16(object + 112), dy = S16(object + 114);
    *B(object + O_FACING) = facing;
    int16_t x = S16(owner + O_X + 2);
    *H(object + O_X + 2) = (uint16_t)(facing != 0 ? x - dx : x + dx);
    *H(object + O_Y + 2) = (uint16_t)(S16(owner + O_Y + 2) + dy);
}

/* (object): its +0x52 wait runs down; past it the next part and a wait of 0x17; animated. */
SFA_FUNC(0887F7A4, count_52_then_animate) {
    gaddr object = ARG(0);
    int32_t left = S8(object + 0x52) - 1;
    *B(object + 0x52) = (uint8_t)left;
    ARG(1) = object + 0x52;
    if (left & 0x80) { count_on(object + 5); *B(object + 0x52) = 0x17; }
    f_088219B0(c);
}

/* (object): its +0x53 wait runs down; past it the next part (+6); drawn. */
SFA_FUNC(0896FC88, count_53_then_run) {
    gaddr object = ARG(0);
    int8_t left = (int8_t)(S8(object + 0x53) - 1);
    *B(object + 0x53) = (uint8_t)left;
    ARG(1) = (uint32_t)(int32_t)left;
    if (left < 0) ARG(1) = count_on(object + 6);
    f_08821424(c);
}

/* (object): while +0x53 lasts it counts down, every fourth a new object of kind 4 of its own. */
SFA_FUNC(089B2A18, count_53_spawn_4) {
    gaddr object = ARG(0);
    ARG(1) = object + 0x53;
    if (S8(object + 0x53) == 0) return;
    int32_t left = S8(object + 0x53) - 1;
    *B(object + 0x53) = (uint8_t)left;
    ARG(1) = (uint32_t)left & 3;
    if ((left & 3) == 0) { ARG(1) = 4; f_089B2A64(c); }
}

/* (object): a new object (0x0887E278), 32 behind its facing. */
SFA_FUNC(08917870, new_object_beside) {
    gaddr object = ARG(0);
    f_0887E278(c);
    gaddr made = c->r[2];
    ARG(0) = made;
    if (made != 0) *H(made + O_X + 2) = (uint16_t)(S16(made + O_X + 2) + (*B(object + O_FACING) == 0 ? 0x20 : -0x20));
}

/* (owner): an object of list 0x33 tied to it with its +139 and +14, kept at its +40. */
SFA_FUNC(089B78B0, new_object_33_linked) {
    gaddr owner = ARG(0);
    ARG(0) = 0x33; f_08822F54(c);
    gaddr made = c->r[2];
    ARG(0) = 1;
    if (made == 0) return;
    *B(made) = 1; *W(made + O_OWNER) = owner;
    *B(made + 139) = (uint8_t)S8(owner + 139);
    ARG(0) = *B(owner + 14);
    *B(made + 14) = (uint8_t)ARG(0);
    *W(owner + 40) = made;
}

/* (object): its step from `table` by +4 / +3, unless the fight halts (0x088D3B50). */
/* The steps may read the object from s0 and the caller's frame, so both are kept as the PSP code has
   them. */
static void step_by_unless_halted(Cpu *c, uint32_t by, gaddr table) {
    gaddr object = ARG(0);
    uint32_t back = c->r[31], s0 = c->r[16];
    c->r[29] -= 0x20; *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = back; c->r[16] = object;
    f_088D3B50(c);
    if (c->r[2] == 0) {
        gaddr step = *W(table + (uint32_t)*B(object + by) * 4);
        ARG(0) = object; ARG(1) = step;
        rt_call_indirect(c, step);
    }
    c->r[16] = s0; c->r[31] = back; c->r[29] += 0x20;
}
SFA_FUNC(089BE384, step_unless_37_a) { step_by_unless_halted(c, 4, STEPS_37_A); }
SFA_FUNC(089BE3D0, step_unless_37_b) { step_by_unless_halted(c, 4, STEPS_37_B); }
SFA_FUNC(089BE874, step_unless_37_c) { step_by_unless_halted(c, 3, STEPS_37_C); }

/* (object): x speed and slowing by strength, turned round when facing left. */
static void speeds_by_strength(gaddr object, gaddr table) {
    gaddr row = table + (uint32_t)(int32_t)S8(object + 194) * 8;
    int facing = *B(object + O_FACING) != 0;
    *W(object + O_SPEED_X) = facing ? *W(row) : 0u - *W(row);
    *W(object + O_BRAKE_X) = facing ? *W(row + 4) : 0u - *W(row + 4);
}
SFA_FUNC(0898C640, speeds_by_194_a) { speeds_by_strength(ARG(0), SPEEDS_5808); }
SFA_FUNC(089A0454, speeds_by_194_b) { speeds_by_strength(ARG(0), SPEEDS_C034); }

/* (object): its frame's step by +5 (0x08A245B4), then at its owner's offset (0x0887FB14) and drawn. */
SFA_FUNC(0887F3C8, step_0887F3C8) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A245B4u, 0x0887F3F8u, f_0887FB14, f_088215C4); }

/* (object): +9 / +11 set, animation 0x18 + 2 x kind; from +78 32 on, +9 = 2, +11 cleared and the one
   after. */
SFA_FUNC(0888038C, set_9_11_call_0887DF88) {
    gaddr object = ARG(0);
    *B(object + O_9) = 1; *B(object + O_FACING) = 1;
    uint32_t n = (uint32_t)*B(object + 3) * 2 + 0x18;
    ARG(2) = S8(object + 78) < 32;
    if (!ARG(2)) { ARG(2) = 2; *B(object + O_9) = 2; *B(object + O_FACING) = 0; n++; }
    ARG(1) = n;
    f_0887DF88(c);
}

/* (object): if it is its owner's shot, the owner's shot count down (its shot cleared at 0); then
   0x088230F4. */
SFA_FUNC(088D3C88, owner_228_count_down) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    uint32_t shot = *W(owner + 228);
    ARG(1) = shot; ARG(2) = owner;
    if (shot != 0 && shot == object) {
        uint8_t left = (uint8_t)(*B(owner + 536) - 1);
        *B(owner + 536) = left;
        ARG(1) = left;
        if (left == 0) *W(owner + 228) = 0;
    }
    f_088230F4(c);
}

/* (object): x along its facing, then y, each speed changing. */
SFA_FUNC(088F3720, move_x_facing_then_y_b) {
    gaddr object = ARG(0);
    move_along(object);
    uint32_t fall = *W(object + O_SPEED_Y);
    *W(object + O_Y) += fall;
    *W(object + O_SPEED_Y) = fall + *W(object + O_BRAKE_Y);
}

/* (object): nudged by its kind's (dx, dy) (x mirrored facing right). */
SFA_FUNC(0890DAF4, nudge_by_3) {
    gaddr object = ARG(0), nudge = NUDGES_8518 + (uint32_t)*B(object + 3) * 4;
    int16_t dx = S16(nudge), dy = S16(nudge + 2);
    if (*B(object + O_FACING) != 0) dx = (int16_t)-dx;
    *H(object + O_X + 2) = (uint16_t)(S16(object + O_X + 2) + dx);
    *H(object + O_Y + 2) = (uint16_t)(S16(object + O_Y + 2) + dy);
}

/* (object): x nudged by its cue and strength (mirrored facing left); the cue taken. */
SFA_FUNC(08944300, nudge_by_77_194) {
    gaddr object = ARG(0);
    int32_t i = S8(object + 77) * 3 + S8(object + 194);
    int16_t by = S16(NUDGES_62C4 + (uint32_t)i * 2);
    if (*B(object + O_FACING) == 0) by = (int16_t)-by;
    *B(object + 77) = 0;
    *H(object + O_X + 2) = (uint16_t)(S16(object + O_X + 2) + by);
}

/* (object): moved (0x089134A0); under y 4 it is kept at 4 and the next state; then 0x089134DC. */
SFA_FUNC(08913360, move_land_at_4) {
    gaddr object = ARG(0);
    f_089134A0(c);
    if (S16(object + O_Y + 2) < 4) { *H(object + O_Y + 2) = 4; count_on(object + O_STATE); }
    ARG(0) = object; f_089134DC(c);
}

/* (object): moved (0x0896F62C); below its floor + 0x80 kept there with the next step. */
SFA_FUNC(0896E63C, move_land_at_132) {
    gaddr object = ARG(0);
    f_0896F62C(c);
    int16_t ground = (int16_t)(S16(object + 132) + 0x80);
    if (ground < S16(object + O_Y + 2)) { *H(object + O_Y + 2) = (uint16_t)ground; count_on(object + 7); *H(object + O_Y) = 0; }
}

/* (object): its +0x52 wait runs down; past it the next part, a wait of 120, no speeds, falling
   0.34375. */
SFA_FUNC(08971750, count_52_then_fall) {
    gaddr object = ARG(0);
    int8_t left = (int8_t)(S8(object + 0x52) - 1);
    *B(object + 0x52) = (uint8_t)left;
    if (left >= 0) return;
    count_on(object + 5);
    *B(object + 0x52) = 0x78;
    *W(object + O_SPEED_Y) = 0; *W(object + O_BRAKE_X) = 0; *W(object + O_SPEED_X) = 0;
    *W(object + O_BRAKE_Y) = 0xFFFFA800u;
}

/* (owner, object): the object set up from the owner (its looks, facing, place), tied to it. */
SFA_FUNC(0897CAD4, setup_from_owner) {
    gaddr owner = ARG(0), object = ARG(1);
    *B(object + 122) = (uint8_t)S8(owner + 122); *B(object + 121) = (uint8_t)S8(owner + 121);
    *B(object + 14) = *B(owner + 14); *B(object + O_FACING) = *B(owner + O_FACING);
    *B(object + 12) = (uint8_t)S8(owner + 12); *B(object + 13) = *B(owner + 13);
    *H(object + 38) = (uint16_t)S16(owner + 38);
    *H(object + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *W(object + O_OWNER) = owner;
    *H(object + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
}

/* (object): shown, +78 = 2, its owner's side as colour and +164; then the side's animation. */
SFA_FUNC(08924394, setup_side_animation) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    *B(object + O_9) = 1; *B(object + 78) = 2;
    *H(object + O_COLOUR) = (uint16_t)(int16_t)S8(owner + 337);
    *W(object + 164) = *W(owner + 164);
    ARG(2) = 0x08A60000u;
    ARG(1) = *W(SIDE_ANIMS + 84);
    f_0882196C(c);
}

/* (object): a wait of 3, +13 = +139, +140 cleared; then its animation by +78. */
SFA_FUNC(08924734, setup_animation_by_78) {
    gaddr object = ARG(0);
    uint32_t which = (uint32_t)(int32_t)S8(object + 78) & 0xFFFF;
    int8_t row = S8(object + 139);
    *H(object + O_TIMER) = 3;
    *B(object + 13) = (uint8_t)row;
    *B(object + 140) = 0;
    ARG(3) = (uint32_t)(int32_t)row; ARG(2) = SIDE_ANIMS;
    ARG(1) = *W(SIDE_ANIMS + which * 4);
    f_0882196C(c);
}

/* (object): facing right, +72 cleared, its owner also its target (+92); at the camera's x + 0xC0 on the
   owner's floor; then its animation. */
SFA_FUNC(08980E90, setup_at_camera) {
    gaddr object = ARG(0), owner = *W(object + O_OWNER);
    *B(object + O_FACING) = 0; *B(object + 72) = 0;
    *W(object + 92) = owner;
    *H(object + O_X + 2) = (uint16_t)(S16(CAMERA_AT + 10) + 0xC0);
    *H(object + O_Y + 2) = (uint16_t)S16(owner + 132);
    ARG(2) = 0x08A90000u;
    ARG(1) = *W(CAMERA_ANIMS + 636);
    f_0882196C(c);
}

/* (object): facing right; 1 once it is more than 0xC0 right of the screen's object. */
SFA_FUNC(0898820C, right_of_by_C0) {
    gaddr object = ARG(0);
    f_08821330(c);
    gaddr screen = c->r[2];
    *B(object + O_FACING) = 0;
    RETURN(S16(screen + O_X + 2) + 0xC0 < S16(object + O_X + 2));
}

/* (object): 1 when its target (+600) is a character `who` with life, not +251, and its +296 record's
   +11 set. */
static int target_is(gaddr object, int who) {
    gaddr target = *W(object + 600);
    if (!target || S8(target + 338) != who || S16(target + 112) < 0 || S8(target + 251) != 0) return 0;
    return *B(*W(target + 296) + 11) != 0;
}
SFA_FUNC(0899311C, target_is_1F) { RETURN(target_is(ARG(0), 0x1F)); }
SFA_FUNC(08999428, target_is_1E) { RETURN(target_is(ARG(0), 0x1E)); }

/* ---- an effect made beside a fighter ---- */

#define D_OFFSET       0             /* s16 x, s16 y */
#define D_SPREAD       4             /* s16 x, s16 y: a mask for the random spread */
#define D_TURNED       11            /* flips the made effect's facing */
#define D_AT_OWNER     14            /* placed by the owner, not the fighter */
#define D_119          15
#define D_TYPE         20

/* A random spread `mask` wide around `offset`. */
static int16_t spread(Cpu *c, int32_t mask, int32_t offset) {
    return (int16_t)((int32_t)(random_number(c) & (uint32_t)mask) - (mask >> 1) + offset);
}

/* (fighter, owner, description): a kind-4 effect of the description's type, beside the fighter (or
   the owner): its owner, +119 from the description, +121 the fighter's, +135 = 0xFF, +139 = 2 when the
   owner's health is gone; placed a random spread around the offset (x mirrored by the facing), facing
   that way turned by the description, colour 5. */
SFA_FUNC(0887DD64, make_effect_beside) {
    gaddr fighter = ARG(0), owner = ARG(1), description = ARG(2);
    ARG(0) = 4; ARG(1) = *B(description + D_TYPE);
    f_08822EAC(c);
    gaddr made = c->r[2];
    if (made == 0) return;
    *W(made + O_OWNER) = owner;
    *B(made + 119) = *B(description + D_119);
    *B(made + 135) = 0xFF;
    *B(made + 121) = (uint8_t)S8(fighter + 121);
    *H(made + 82) = 0;
    *B(made + 139) = S16(owner + 112) < 0 ? 2 : 0;
    int16_t dy = spread(c, S16(description + D_SPREAD + 2), S16(description + D_OFFSET + 2));
    int16_t dx = spread(c, S16(description + D_SPREAD), S16(description + D_OFFSET));
    gaddr at = *B(description + D_AT_OWNER) == 0 ? fighter : owner;
    uint8_t facing = (uint8_t)(*B(at + O_FACING) & 1);
    if (facing) dx = (int16_t)-dx;
    *H(made + O_X + 2) = (uint16_t)(S16(at + O_X + 2) + dx);
    *H(made + O_Y + 2) = (uint16_t)(S16(at + O_Y + 2) + dy);
    *B(made + O_FACING) = (uint8_t)(facing ^ *B(description + D_TURNED));
    *H(made + O_COLOUR) = 5;
}

/* ---- a shot's owner counted down, and an effect from a fixed description ---- */

#define O_SHOTS_LEFT   536
#define O_SHOT         228
#define FIXED_DESCRIPTION 0x08B026A4u

void f_0887E7AC(Cpu *c);   /* (object, description): an effect made from it */

/* (object): its owner's shot count down, at 0 the owner's shot cleared; the object is freed. */
SFA_FUNC(0892EEE8, owner_count_then_free) {
    gaddr owner = *W(ARG(0) + O_OWNER);
    uint32_t left = ((uint32_t)*B(owner + O_SHOTS_LEFT) - 1) & 0xFF;
    *B(owner + O_SHOTS_LEFT) = (uint8_t)left;
    if (left == 0) *W(owner + O_SHOT) = 0;
    ARG(1) = owner; ARG(2) = left;
    f_088230F4(c);
}

/* (object, x, y): the fixed description (+0 = 0, +1 = 1, +2 = 0xF, +4 x, +6 y) made into an effect. */
SFA_FUNC(0887E420, make_from_26a4) {
    gaddr d = FIXED_DESCRIPTION;
    *B(d) = 0; *B(d + 1) = 1;
    *H(d + 4) = (uint16_t)ARG(1);
    *B(d + 2) = 0xF;
    *H(d + 6) = (uint16_t)ARG(2);
    ARG(1) = d; ARG(3) = 0xF; c->r[8] = d; c->r[9] = 1;
    f_0887E7AC(c);
}

/* ---- an effect jittered by its fighter's count, and a fighter-like effect's frames ---- */

#define O_IS_SIDE      121           /* s8 */
#define F_COUNT_LIMIT_E 556          /* s8 */
#define F_COUNTED_E    557           /* s8 */

void f_0887D9D0(Cpu *c);   /* (object): jittered once */
void f_0887D990(Cpu *c);   /* (object): its animation by type */
void f_0887684C(Cpu *c);   /* (fighter, n): frame n */
void f_088768F0(Cpu *c);   /* (fighter): its next frame */
void f_08821424(Cpu *c);   /* (object): drawn if on the screen */

/* (object): jittered; picture 2 with no side, picture 1 while its fighter is within 17 of its count's
   limit; then its animation by type. */
SFA_FUNC(0887D7F8, jitter_picture_by_556) {
    gaddr o = ARG(0), fighter = *W(o + O_OWNER);
    *B(o + O_9) = 0;
    f_0887D9D0(c);
    if (S8(o + O_IS_SIDE) == 0) { *B(o + 12) = 0xFF; *B(o + 13) = 2; }
    if (S8(fighter + F_COUNT_LIMIT_E) - S8(fighter + F_COUNTED_E) < 17) { *B(o + 12) = 0xFF; *B(o + 13) = 1; }
    ARG(0) = o; f_0887D990(c);
}

/* (object): the first time frame 6 and its owner's shot cleared; after, its next frame, going to step
   3 once the animation is over. Drawn if on the screen. */
SFA_FUNC(0892EE70, frame_6_then_next) {
    gaddr o = ARG(0);
    if (*B(o + 5) == 0) {
        *B(o + 5) = 1;
        *W(*W(o + O_OWNER) + O_SHOT) = 0;
        ARG(0) = o; ARG(1) = 6; f_0887684C(c);
    } else {
        if (S8(o + 75) < 0) { *B(o + 4) = 3; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0; }
        ARG(0) = o; f_088768F0(c);
    }
    ARG(0) = o; f_08821424(c);
}

/* ---- effects made beside or under an object ---- */

#define BESIDE_XS_A    0x08A195C0u   /* four s16 */
#define BESIDE_XS_B    0x08A195C8u
#define O_FLOOR_E      132

void f_08881F70(Cpu *c);   /* (object): a kind-15 effect beside it */

/* (object): four effects beside it, each moved along x by the table (last first; mirrored facing
   right), stopping when none is made. */
static void four_beside(Cpu *c, gaddr xs) {
    gaddr o = ARG(0);
    for (int32_t n = 3; n >= 0; n--) {
        ARG(0) = o; f_08881F70(c);
        gaddr made = c->r[2];
        if (made == 0) return;
        int32_t x = S16(made + O_X + 2), dx = S16(xs + (uint32_t)n * 2);
        *H(made + O_X + 2) = (uint16_t)(*B(o + O_FACING) != 0 ? x - dx : x + dx);
    }
}
SFA_FUNC(08863748, four_beside_95c0) { four_beside(c, BESIDE_XS_A); }
SFA_FUNC(088637CC, four_beside_95c8) { four_beside(c, BESIDE_XS_B); }

/* (object): on its owner's floor, and a shadow (kind 4, type 0x14) made under it pointing back; then
   its animation by type. */
SFA_FUNC(0887D738, make_shadow_on_owner) {
    gaddr o = ARG(0);
    *B(o + O_9) = 0;
    *H(o + O_Y + 2) = (uint16_t)S16(*W(o + O_OWNER) + O_FLOOR_E);
    ARG(0) = 4; ARG(1) = 0x14; f_08822EAC(c);
    gaddr shadow = c->r[2];
    if (shadow != 0) {
        *H(shadow + O_X + 2) = (uint16_t)S16(o + O_X + 2);
        *H(shadow + O_Y + 2) = (uint16_t)S16(o + O_Y + 2);
        *B(shadow + 121) = (uint8_t)S8(o + 121);
        *B(shadow + 135) = 0xFF;
        *W(shadow + O_OWNER) = *W(o + O_OWNER);
        *H(shadow + 82) = 0;
        *W(shadow + 92) = o;
        *B(shadow + 119) = 0xFF;
        ARG(1) = 0xFF; ARG(2) = 0xFFFFFFFFu;
    }
    ARG(0) = o; f_0887D990(c);
}

/* (fighter, effect): the effect takes the fighter's side, strength, colours, picture and place and is
   its shot (+228, its shot count on); +260 = 10, +311 = 2, +312 = 8. */
SFA_FUNC(0892B31C, effect_from_fighter) {
    gaddr fighter = ARG(0), effect = ARG(1);
    *B(effect + 122) = (uint8_t)S8(fighter + 122);
    *B(effect + 121) = (uint8_t)S8(fighter + 121);
    *B(effect + 346) = (uint8_t)S8(fighter + 194);
    *B(effect + 347) = 0;
    *B(effect + 80) = (uint8_t)S8(fighter + 80);
    *B(effect + 255) = 0;
    *B(effect + 14) = *B(fighter + 14);
    *B(effect + O_FACING) = *B(fighter + O_FACING);
    *B(effect + 12) = *B(fighter + 12);
    *B(effect + 13) = *B(fighter + 13);
    *H(effect + 38) = *H(fighter + 38);
    *H(effect + O_X + 2) = *H(fighter + O_X + 2);
    *H(effect + 112) = 0;
    *H(effect + O_Y + 2) = *H(fighter + O_Y + 2);
    *W(effect + O_OWNER) = fighter;
    *W(fighter + O_SHOT) = effect;
    *B(fighter + O_SHOTS_LEFT) = (uint8_t)(*B(fighter + O_SHOTS_LEFT) + 1);
    *B(effect + 260) = 10; *B(effect + 311) = 2; *B(effect + 312) = 8;
    ARG(0) = 8; ARG(2) = 2;
}

/* ---- an object off the screen, and one made from a description ---- */

void f_08821330(Cpu *c);   /* (object): its routine's entry */

/* (object): routine 3 once it is more than 0x40 left or 0x1C0 right of its routine entry's x (on
   layer 2 less the depth: (x - +10) * +38 / 128). */
SFA_FUNC(08821384, off_screen_routine_3) {
    gaddr o = ARG(0);
    f_08821330(c);
    gaddr entry = c->r[2];
    int32_t ex = S16(entry + O_X + 2);
    int32_t d = (int16_t)(S16(o + O_X + 2) - ex + 0x40);
    if (*B(o + 14) == 2) {
        int32_t depth = S16(o + 38);
        if (depth != 0) {
            int64_t m = (int64_t)(int32_t)(ex - S16(entry + 10)) * depth;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            int32_t q = (int32_t)(((uint32_t)m + ((uint32_t)((int32_t)(uint32_t)m >> 7) >> 25))) >> 7;
            d = (int16_t)(d - q);
        }
    }
    if (d >= 512 || d < 0) *B(o + O_STATE) = 3;
}

/* (object, description): a kind-5 effect (type the description's +0) owned by it: its +9 and number
   from +1 / +2, drawn as the object, at its place + (+4 mirrored by the facing, +6). */
SFA_FUNC(0887E7AC, make_from_description) {
    gaddr o = ARG(0), d = ARG(1);
    ARG(0) = 5; ARG(1) = *B(d); f_08822EAC(c);
    gaddr made = c->r[2];
    if (made == 0) return;
    *W(made + O_OWNER) = o;
    *B(made + O_9) = *B(d + 1);
    *B(made + 78) = *B(d + 2);
    *B(made + 14) = *B(o + 14);
    *B(made + 12) = 0;
    *H(made + 24) = *H(o + 24);
    int32_t dx = S16(d + 4);
    *B(made + O_FACING) = *B(o + O_FACING);
    if (*B(o + O_FACING) == 0) dx = (int16_t)(-dx);
    *H(made + O_X + 2) = (uint16_t)(S16(o + O_X + 2) + dx);
    *H(made + O_Y + 2) = (uint16_t)(S16(o + O_Y + 2) + S16(d + 6));
    ARG(0) = (uint32_t)(S16(o + O_Y + 2) + S16(d + 6)); ARG(1) = (uint32_t)(int32_t)S16(d + 6);
}

/* (object): the next step; a copy of its owner's look and place with its animation, drawn if on the
   screen. */
#define COPY_LOOK_ANIM 0x08A8ABFCu
SFA_FUNC(0896A424, copy_parent_look) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    *B(o + O_9) = 1;
    *B(o + O_FACING) = *B(owner + O_FACING);
    *B(o + 12) = (uint8_t)S8(owner + 12);
    *B(o + 13) = *B(owner + 13); *B(o + 14) = *B(owner + 14);
    *H(o + O_X + 2) = *H(owner + O_X + 2); *H(o + O_Y + 2) = *H(owner + O_Y + 2);
    *H(o + 24) = *H(owner + 24); *H(o + 38) = *H(owner + 38);
    *H(o + O_FLOOR) = *H(owner + O_FLOOR); *H(o + O_COLOUR) = *H(owner + O_COLOUR);
    *W(o + O_FOLLOWS) = *W(owner + O_FOLLOWS); *W(o + 148) = *W(owner + 148);
    ARG(0) = o; ARG(1) = *W(COPY_LOOK_ANIM); f_0882196C(c);
    ARG(0) = o; f_08821424(c);
}

/* ---- an effect moved unless the fight is paused ---- */

#define BATTLE_E       0x092E1228u
#define B_HALT_37      37
#define B_HALT_78      78

void f_08821384(Cpu *c);   /* off_screen_routine_3 */

/* (object): unless the fight is paused, moved by its speeds, its next frame and routine 3 off the
   screen; drawn if on the screen. */
SFA_FUNC(088764A8, move_frame_unless_paused) {
    gaddr o = ARG(0);
    if (S8(BATTLE_E + B_HALT_37) == 0 && S8(BATTLE_E + B_HALT_78) == 0) {
        *W(o + O_X) += *W(o + O_SPEED_X);
        *W(o + O_Y) += *W(o + O_SPEED_Y);
        ARG(0) = o; f_088768F0(c);
        ARG(0) = o; f_08821384(c);
    }
    ARG(0) = o; f_08821424(c);
}

/* ---- an effect that waits, and one that follows its fighter's frame ---- */

#define O_WAIT_139     139
#define FOLLOW_ANIMS   0x08A58688u   /* by the frame's +10 */

void f_088764A8(Cpu *c);   /* move_frame_unless_paused */
void f_0892EE70(Cpu *c);   /* frame_6_then_next */
void f_088219B0(Cpu *c);   /* (object): animated */

/* (object): moved with its frames until +139 runs out while the fight runs; then step 2 and frame 6. */
SFA_FUNC(0892ED04, count_139_then_frame_6) {
    gaddr o = ARG(0);
    int restart = 0;
    if ((S8(BATTLE_E + B_HALT_37) | S8(BATTLE_E + B_HALT_78)) == 0) {
        int8_t left = (int8_t)(S8(o + O_WAIT_139) - 1);
        *B(o + O_WAIT_139) = (uint8_t)left;
        ARG(1) = 2;
        restart = left == 0;
    }
    if (!restart) { f_088764A8(c); return; }
    *B(o + 4) = 2; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0;
    f_0892EE70(c);
}

/* (effect, fighter): at the fighter's place while it is the fighter's character and its frame has a
   +10, animated by that +10 (started again when it changes); otherwise +127 cleared, or the next step
   for another character. */
SFA_FUNC(089130D4, effect_follow_frame) {
    gaddr o = ARG(0), fighter = ARG(1);
    *B(o + 1) = 0;
    if ((uint32_t)(int32_t)S8(fighter + 338) != *B(o + 3)) { *B(o + 4) = (uint8_t)(*B(o + 4) + 1); return; }
    uint32_t n = *B(*W(fighter + 296) + 10);
    if (n == 0) { *B(o + 127) = 0; return; }
    *H(o + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
    *H(o + O_Y + 2) = (uint16_t)S16(fighter + O_Y + 2);
    *B(o + 1) = 1;
    *B(o + O_FACING) = *B(fighter + O_FACING);
    n = *B(*W(fighter + 296) + 10);
    if (n == ((uint32_t)(int32_t)S8(o + 127) & 0xFF)) { ARG(0) = o; f_088219B0(c); return; }
    *B(o + 127) = (uint8_t)n;
    ARG(0) = o; ARG(1) = *W(FOLLOW_ANIMS + n * 4); f_0882196C(c);
}

/* ---- a fighter's value by its health (lost in 0.220.0, back in 0.224.0) ---- */

#define F_HEALTH_V     112           /* s16 */
#define F_HEALTH_ROW   346           /* s8: where its character's values start */
#define F_VALUE        128

void f_08876998(Cpu *c);   /* (fighter, value, table): the value used */

/* (fighter): its value for its health, from its character's start in `starts` into `values`; then the
   value used (0x08876998), with the caller's return address and frame kept as the PSP code has them. */
static void value_for_health(Cpu *c, gaddr starts, gaddr values) {
    gaddr fighter = ARG(0);
    uint32_t i = *B(starts + (uint32_t)(int32_t)S8(fighter + F_HEALTH_ROW)) + (uint32_t)(int32_t)S16(fighter + F_HEALTH_V);
    uint32_t value = *W(values + i * 4);
    ARG(2) = values; ARG(1) = value;
    *W(fighter + F_VALUE) = value;
    uint32_t back = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = back;
    f_08876998(c);
    c->r[29] += 0x20;
    c->r[31] = back;
}
SFA_FUNC(088FC444, value_by_health_a) { value_for_health(c, 0x08A4993Cu, 0x08A4732Cu); }
SFA_FUNC(08933350, value_by_health_b) { value_for_health(c, 0x08A6DD25u, 0x08A6D0ACu); }

/* ---- a piece that follows its owner ---- */

typedef struct { gaddr offsets, picks, anims; } Follower;

/* (piece, owner): without a live owner the next step; while the owner's frame has no +3, +78 cleared
   and hidden. Else shown at the owner's height facing the same way, the offset by its +10 in front; a
   new +3 is kept at +78 and starts its animation (by twice the +3 plus +10); the same one is ticked. */
static void follower_piece(Cpu *c, const Follower *t) {
    gaddr o = ARG(0), owner = ARG(1);
    *B(o + 1) = 0;
    if (*B(owner) == 0) { *B(o + 4) = (uint8_t)(*B(o + 4) + 1); return; }
    if (S8(*W(owner + 28) + 3) == 0) { *B(o + 78) = 0; return; }
    uint8_t facing = *B(owner + O_FACING);
    uint32_t k = *B(o + 10);
    *B(o + O_FACING) = facing;
    int32_t dx = S16(t->offsets + k * 2);
    if (facing != 0) dx = (int16_t)-dx;
    *H(o + O_X + 2) = (uint16_t)(S16(owner + O_X + 2) + dx);
    *B(o + 1) = 1;
    *H(o + O_Y + 2) = (uint16_t)(int16_t)S16(owner + O_Y + 2);
    int32_t v = S8(*W(owner + 28) + 3);
    ARG(2) = (uint32_t)v;
    if (v == S8(o + 78)) { ARG(0) = o; f_088219B0(c); return; }
    *B(o + 78) = (uint8_t)v;
    int32_t pick = S8(t->picks + (uint32_t)(S8(*W(owner + 28) + 3) << 1) + k);
    uint32_t animation = *W(t->anims + (uint32_t)(pick << 2));
    ARG(2) = animation;
    ARG(0) = o; ARG(1) = animation; f_0882196C(c);
}
SFA_FUNC(088F1938, follower_piece_f1938) {
    static const Follower t = { 0x08A43C70u, 0x08A43C74u, 0x08A3F9E0u };
    follower_piece(c, &t);
}
SFA_FUNC(089661D4, follower_piece_661d4) {
    static const Follower t = { 0x08A8AAD4u, 0x08A8AAD8u, 0x08A861B0u };
    follower_piece(c, &t);
}

/* ---- effects that follow a fighter, are thrown, or come in threes ---- */

#define POOL_32_FREE_E 0x095176F3u
#define THREE_MADE     0x08B02690u   /* three addresses, lowest first */
#define TYPE_MOTIONS   0x08A15458u   /* two words by type */
#define SPAWN_73_PICKS 0x08A244FEu   /* u8 [16] */
#define CAMERA_0_X     (0x092E8800u + 18)
#define CAMERA_ANIM    0x08A15F18u

void f_088F16D4(Cpu *c);   /* (fighter): its script by health */
void f_0884F8AC(Cpu *c);   /* (object): its step by type, drawn */
void f_0884FB5C(Cpu *c);   /* (object): its animation by type and way */
void f_0884FC04(Cpu *c);   /* (object): +82 at random by type */
void f_08880A04(Cpu *c);   /* (object): freed by its owner */
void f_08880A30(Cpu *c);   /* (object): at its owner's point */
void f_08880B1C(Cpu *c);   /* (object, n): a random animation */
void f_0887DF88(Cpu *c);   /* (object, n): animation n */
void f_0889DB8C(Cpu *c);   /* (object, kind, x, y): placed */
void f_08821368(Cpu *c);   /* (): a random number */

/* (fighter): unless the fight is paused, the first time its script by health and its next frame with a
   wait of 2; after, the wait counts down and at 0 routine 1. Drawn if on the screen. */
SFA_FUNC(088F1528, script_then_countdown) {
    gaddr o = ARG(0);
    if (S8(BATTLE_E + B_HALT_37) == 0 && S8(BATTLE_E + B_HALT_78) == 0) {
        if (*B(o + 6) == 0) {
            *B(o + 6) = 1;
            ARG(0) = o; f_088F16D4(c);
            *H(o + 82) = 2;
            ARG(0) = o; f_088768F0(c);
        } else {
            int16_t left = (int16_t)(S16(o + 82) - 1);
            *H(o + 82) = (uint16_t)left;
            if (left == 0) { *B(o) = 1; *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0; }
        }
    }
    ARG(0) = o; f_08821424(c);
}

/* (): 1 when three effects (kind 3) can be made, kept lowest address first; else 0. */
SFA_FUNC(0887CB3C, make_three_sorted) {
    if (S8(POOL_32_FREE_E) < 3) { RETURN(0); return; }
    for (int i = 0; i < 3; i++) { ARG(0) = 3; ARG(1) = 0; f_08822EAC(c); *W(THREE_MADE + 4 * i) = c->r[2]; }
    uint32_t a = *W(THREE_MADE), b = *W(THREE_MADE + 4), n = c->r[2];
    if (b < a) { *W(THREE_MADE) = b; *W(THREE_MADE + 4) = a; uint32_t t = a; a = b; b = t; }
    if (n < a) { *W(THREE_MADE) = n; *W(THREE_MADE + 8) = a; n = a; }
    if (n < b) { *W(THREE_MADE + 4) = n; *W(THREE_MADE + 8) = b; }
    RETURN(1);
}

/* (object): +15 and its state 1, its place copied to +0x70, +0x80 = number x 16, its motion by type
   into +0x78 and its speed, +0x7C at random 0 or 1.0; then its wait, animation and step by type. */
SFA_FUNC(0884F7FC, start_by_type_table) {
    gaddr o = ARG(0);
    *B(o + 15) = 1; *B(o + O_STATE) = 1;
    *W(o + 0x70) = *W(o + O_X); *W(o + 0x74) = *W(o + O_Y);
    *H(o + 0x82) = 0;
    *H(o + 0x80) = (uint16_t)(S8(o + 78) << 4);
    *B(o + 12) = 0;
    gaddr motion = TYPE_MOTIONS + *B(o + O_KIND) * 8;
    *W(o + 0x78) = *W(motion);
    *W(o + O_SPEED_X) = *W(motion + 4);
    *W(o + 0x7C) = (random_number(c) & 1) << 16;
    ARG(0) = o; f_0884FC04(c);
    ARG(0) = o; f_0884FB5C(c);
    ARG(0) = o; f_0884F8AC(c);
}

/* (object): while +73 is set, every 16th frame (8th unless +73 is 1) an effect (kind 6, type +3 + 0x12)
   with its number, its +73 at random from the picks (the second eight unless +73 is 1). */
SFA_FUNC(0887EBA4, spawn_by_73) {
    gaddr o = ARG(0);
    int32_t k = S8(o + O_SIDE);
    if (k == 0) return;
    if ((*B(0x08E75910u + 32) & (k == 1 ? 0xF : 7)) != 0) return;
    ARG(0) = 6; ARG(1) = (*B(o + O_KIND) + 0x12) & 0xFF; f_08822EAC(c);
    gaddr made = c->r[2];
    if (made == 0) return;
    *B(made + 78) = (uint8_t)S8(o + 78);
    uint32_t i = random_number(c) & 7;
    if (k != 1) i += 8;
    *B(made + O_SIDE) = *B(SPAWN_73_PICKS + i);
}

/* (fighter, kind): two effects (three for kind 4), types 0, 2, 4, at the fighter's side: drawn as it,
   number the kind, +82 its character, owned by it. */
SFA_FUNC(08880B84, make_side_effects) {
    gaddr fighter = ARG(0);
    uint32_t kind = ARG(1);
    int count = kind == 4 ? 3 : 2;
    for (int i = 0; i < count; i++) {
        ARG(0) = 0xA; ARG(1) = ((uint32_t)i * 2) & 0xFF; f_08822EAC(c);
        gaddr made = c->r[2];
        if (made == 0) continue;
        *B(made + 14) = *B(fighter + 14);
        *H(made + 24) = *H(fighter + 24);
        *B(made + 78) = (uint8_t)kind;
        *H(made + 82) = (uint16_t)(int16_t)S8(fighter + 338);
        *W(made + O_OWNER) = fighter;
    }
}

/* (object): its animation started once the first camera layer scrolls into 1281 - 1535 (state 0, then
   1), and again at 14337 - 14591 (back to 0); drawn if on the screen when it starts. */
SFA_FUNC(08853070, animate_at_camera_x) {
    gaddr o = ARG(0);
    uint32_t state = *B(o + 7);
    int32_t x = S16(CAMERA_0_X);
    if (state == 0 && x >= 1281 && x < 1536) { *B(o + 5) = 1; *B(o + 7) = 1; }
    else if (state == 1 && x >= 14337 && x < 14592) { *B(o + 5) = 1; *B(o + 7) = 0; }
    else return;
    ARG(0) = o; ARG(1) = *W(CAMERA_ANIM); f_0882196C(c);
    ARG(0) = o; f_08821424(c);
}

/* An effect following a fighter's picture: while the fighter is its character, the picture by the
   fighter's frame from `pictures` (started when it changes) at its place and facing (`nudged`: 5 left
   when facing right, its own facing 0); else the next step. */
static void follow_picture(Cpu *c, gaddr o, gaddr fighter, gaddr pictures, int nudged) {
    *B(o + 1) = 0;
    if ((uint32_t)(int32_t)S8(fighter + 338) != *B(o + O_KIND)) { *B(o + O_STATE) = (uint8_t)(*B(o + O_STATE) + 1); return; }
    uint8_t picture = *B(*W(fighter + 296) + 10);
    int8_t n = (int8_t)picture;
    if (n == 0) { *B(o + 78) = 0; return; }
    *H(o + O_X + 2) = (uint16_t)S16(fighter + O_X + 2);
    *H(o + O_Y + 2) = (uint16_t)S16(fighter + O_Y + 2);
    if (nudged) {
        *B(o + O_FACING) = 0;
        ARG(1) = *B(fighter + O_FACING);
        if (ARG(1) != 0) *H(o + O_X + 2) = (uint16_t)(S16(o + O_X + 2) - 5);
        ARG(1) = 1;
    } else {
        ARG(1) = *B(fighter + O_FACING);
        *B(o + O_FACING) = (uint8_t)ARG(1);
    }
    *B(o + 1) = 1;
    ARG(0) = o;
    if (n == S8(o + 78)) { f_088219B0(c); return; }
    *B(o + 78) = picture;
    ARG(1) = *W(pictures + (uint32_t)(int32_t)n * 4); f_0882196C(c);
}
SFA_FUNC(08908CD0, follow_picture_51888) { follow_picture(c, ARG(0), ARG(1), 0x08A51888u, 0); }
SFA_FUNC(088F5B9C, follow_picture_43f8c) { follow_picture(c, ARG(0), ARG(1), 0x08A43F8Cu, 0); }
SFA_FUNC(08933420, follow_picture_6c0f8) { follow_picture(c, ARG(0), ARG(1), 0x08A6C0F8u, 0); }
SFA_FUNC(088FC514, follow_picture_45700) { follow_picture(c, ARG(0), ARG(1), 0x08A45700u, 1); }

/* (effect): on its owner: first a random animation at the owner's point; then there and animated until
   the owner frees it (animation 0x33 + 2 x number next); then animated until its animation ends (step
   2). Drawn each frame. */
SFA_FUNC(088807D8, effect_on_owner) {
    gaddr o = ARG(0);
    uint32_t substep = *B(o + 5);
    if (substep == 0) {
        *B(o + 5) = 1;
        ARG(0) = o; ARG(1) = (uint32_t)(int32_t)S8(o + 78); f_08880B1C(c);
        ARG(0) = o; f_08880A30(c);
    } else if (substep == 1) {
        ARG(0) = o; f_08880A04(c);
        if (c->r[2] != 0) {
            *B(o + 5) = 2;
            ARG(0) = o; ARG(1) = (uint32_t)(S8(o + 78) * 2 + 0x33) & 0xFFFF; f_0887DF88(c);
        }
        ARG(0) = o; f_08880A30(c);
        ARG(0) = o; f_088219B0(c);
    } else if (S8(o + 75) >= 0) { ARG(0) = o; f_088219B0(c); }
    else *B(o + O_STATE) = 2;
    ARG(0) = o; f_088215C4(c);
}

/* (object): thrown from its owner: placed (kind 1, -408, 120), colour 13, drawn, the owner's size,
   speeds 50.0 / -2.0, its animation; for some characters 0x4B0 further right and both speeds turned. */
#define THROWN_ANIM    0x08A2AB88u
#define THROWN_TURNED  0x08A2ABC8u   /* by character */
SFA_FUNC(0889D2AC, thrown_from_owner) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    *B(o + O_STATE) = (uint8_t)(*B(o + O_STATE) + 1);
    ARG(0) = o; ARG(1) = 1; ARG(2) = 0xFFFFFE68u; ARG(3) = 0x78; f_0889DB8C(c);
    *W(o + 148) = 0; *H(o + O_COLOUR) = 0xD; *W(o + O_FOLLOWS) = 1;
    *H(o + 24) = *H(owner + 24);
    *W(o + O_SPEED_X) = 0x320000u; *W(o + O_SPEED_Y) = 0xFFFE0000u;
    ARG(0) = o; ARG(1) = THROWN_ANIM; f_0882196C(c);
    if (*B(THROWN_TURNED + (uint32_t)(int32_t)S8(owner + 338)) == 0) return;
    *H(o + O_X + 2) = (uint16_t)(S16(o + O_X + 2) + 0x4B0);
    *W(o + O_SPEED_X) = 0u - *W(o + O_SPEED_X);
    *W(o + O_SPEED_Y) = 0u - *W(o + O_SPEED_Y);
}

/* ---- effects started from a fighter or placed on their owner ---- */

#include "../select/slot_tables.h"

#define OFFSET_KEPT    0x08B03F94u   /* s16 */
#define OWNER_ANIM_A   0x08A518E8u
#define OWNER_ANIM_B   0x08A84534u
#define OWNER_ANIM_C   0x08A84538u
#define START_SPEEDS   0x08A9D770u   /* by +346 */

void f_088F5B9C(Cpu *c); void f_088FC514(Cpu *c); void f_08933420(Cpu *c);   /* follow_picture_* */
void f_0887CA88(Cpu *c);   /* (object): its layout record */
void f_0887CAF4(Cpu *c);   /* (object, record): the record stepped */
void f_088231C8(Cpu *c);   /* (object): freed */
void f_08876998(Cpu *c);   /* (object): five copied from +128 */
void f_089A5490(Cpu *c);   /* (object): its step */

/* (effect, fighter): running, drawn as the fighter with its character, picture 0; then it follows. */
static void start_following(Cpu *c, GuestFunc follow) {
    gaddr o = ARG(0), fighter = ARG(1);
    *B(o + O_STATE) = 1;
    *H(o + 24) = *H(fighter + 24);
    *B(o + O_KIND) = (uint8_t)S8(fighter + 338);
    *B(o + 12) = (uint8_t)S8(fighter + 12);
    *B(o + 13) = *B(fighter + 13);
    *B(o + 78) = 0;
    *B(o + 14) = *B(fighter + 14);
    ARG(2) = *B(fighter + 14);
    follow(c);
}
SFA_FUNC(088F5B50, start_following_43f8c) { start_following(c, f_088F5B9C); }
SFA_FUNC(088FC4C8, start_following_45700) { start_following(c, f_088FC514); }
SFA_FUNC(089333D4, start_following_6c0f8) { start_following(c, f_08933420); }

/* (effect): placed on its owner: the next step, layer 1, +72 set, its number the owner's character,
   drawn as the owner at its place, picture 0x19 (+12 = 1), moved by its speed (turned round facing
   right) and +108, its colour and drawing the owner's; its animation. */
SFA_FUNC(08908DF4, placed_on_owner_offset) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    *B(o + O_STATE) = (uint8_t)(*B(o + O_STATE) + 1);
    *B(o + 72) = 1; *B(o + 9) = 1;
    *B(o + 78) = (uint8_t)S8(owner + 338);
    *H(o + 24) = *H(owner + 24);
    *B(o + 13) = *B(owner + 13); *B(o + 14) = *B(owner + 14); *B(o + O_FACING) = *B(owner + O_FACING);
    *H(o + 38) = (uint16_t)S16(owner + 38);
    *H(o + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *B(o + 12) = 1;
    *H(o + O_Y + 2) = (uint16_t)S16(owner + O_Y + 2);
    *B(o + 13) = 0x19;
    *H(OFFSET_KEPT) = (uint16_t)*W(o + O_SPEED_Y);
    int32_t d = S16(OFFSET_KEPT);
    if (*B(o + O_FACING) != 0) { *H(OFFSET_KEPT) = (uint16_t)(0 - d); d = S16(OFFSET_KEPT); }
    *H(o + O_X + 2) = (uint16_t)(S16(o + O_X + 2) + d);
    *H(o + O_Y + 2) = (uint16_t)(S16(o + O_Y + 2) + *W(o + O_BRAKE_Y));
    *H(o + O_COLOUR) = *H(owner + O_COLOUR);
    *W(o + O_FOLLOWS) = *W(owner + O_FOLLOWS);
    ARG(0) = o; ARG(1) = *W(OWNER_ANIM_A); f_0882196C(c);
}

/* (effect): placed on its owner at the owner's floor: the next step, layer 1, +72 set, drawn as it;
   type 0 its first animation; else turned round, 0x80 on the side it now faces, 0x20 lower, picture
   + 4 and the second animation. */
SFA_FUNC(0896162C, placed_on_owner_height) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    *B(o + O_STATE) = (uint8_t)(*B(o + O_STATE) + 1);
    *B(o + 72) = 1;
    *H(o + 24) = *H(owner + 24);
    *B(o + 12) = (uint8_t)S8(owner + 12); *B(o + 13) = *B(owner + 13);
    *B(o + O_FACING) = *B(owner + O_FACING); *B(o + 14) = *B(owner + 14);
    *H(o + 38) = (uint16_t)S16(owner + 38);
    *H(o + O_X + 2) = (uint16_t)S16(owner + O_X + 2);
    *H(o + O_Y + 2) = (uint16_t)S16(owner + O_FLOOR);
    *B(o + 9) = 1;
    ARG(2) = 1;
    gaddr animation = OWNER_ANIM_B;
    if (*B(o + O_KIND) != 0) {
        *B(o + 13) = (uint8_t)(*B(o + 13) + 4);
        uint8_t facing = (uint8_t)(*B(o + O_FACING) ^ 1);
        *B(o + O_FACING) = facing;
        *H(o + O_X + 2) = (uint16_t)(S16(o + O_X + 2) + (facing != 0 ? -0x80 : 0x80));
        *H(o + O_Y + 2) = (uint16_t)(S16(o + O_Y + 2) + 0x20);
        animation = OWNER_ANIM_C;
    }
    ARG(0) = o; ARG(1) = *W(animation); f_0882196C(c);
}

/* (effect): first its layout record taken and stepped (layer 2, +12 -1, the owner's size); then,
   unless the fight is halted, +32 counts up while its wait runs; at the end +32 back to +34 and the
   next record, unless type 2 with the record's bit 7 or another type whose owner isn't in 0x010007xx /
   0x0107xxxx (then step 2). Drawn while the owner is shown; freed from step 2. */
SFA_FUNC(088FC7F4, follower_records) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    uint32_t state = *B(o + O_STATE);
    if (state == 0) {
        *B(o + O_STATE) = 1; *B(o + 9) = 2; *B(o + 12) = 0xFF;
        *H(o + 24) = *H(owner + 24);
        ARG(0) = o; f_0887CA88(c);
        ARG(0) = o; ARG(1) = c->r[2]; f_0887CAF4(c);
        return;
    }
    if (state != 1) { ARG(0) = o; f_088231C8(c); return; }
    if (S8(BATTLE_E + B_HALT_37) == 0) {
        int16_t left = (int16_t)(S16(o + 82) - 1);
        *H(o + 82) = (uint16_t)left;
        if (left >= 0) *H(o + 32) = (uint16_t)(S16(o + 32) + 1);
        else {
            *H(o + 32) = (uint16_t)S16(o + 34);
            *H(o + 82) = 0;
            int next;
            if (*B(o + O_KIND) == 2) next = (*B(*W(o + O_SPEED_Y)) & 0x80) == 0;
            else {
                uint32_t w = *W(owner + 4);
                next = (w & 0xFFFFFF00u) == 0x01000700u || (w & 0xFFFF0000u) == 0x01070000u;
            }
            if (!next) { *B(o + O_STATE) = 2; return; }
            ARG(0) = o; f_0887CA88(c);
            ARG(0) = o; ARG(1) = c->r[2]; f_0887CAF4(c);
        }
    }
    if (*B(owner + 1) != 0) { ARG(0) = o; f_088215C4(c); }
}

/* (effect): unless the fight is paused, types 1 and 4 fall by their speeds until 16 above their floor,
   then stand there (state 2, frame 0x10); others move by their speeds. Then the next frame and the
   off-screen check; drawn if on the screen. */
SFA_FUNC(088FC034, fall_to_height) {
    gaddr o = ARG(0);
    if ((S8(BATTLE_E + B_HALT_37) | S8(BATTLE_E + B_HALT_78)) == 0) {
        uint32_t type = *B(o + O_KIND);
        int moves = 1;
        if (type == 4 || type == 1) {
            int16_t floor = S16(o + O_FLOOR);
            if (floor + 16 >= S16(o + O_Y + 2)) {
                moves = 0;
                *B(o + 4) = 2; *B(o + 5) = 0; *B(o + 6) = 0; *B(o + 7) = 0;
                *H(o + O_Y + 2) = (uint16_t)floor;
                ARG(0) = o; ARG(1) = 0x10; f_0887684C(c);
            }
        }
        if (moves) { *W(o + O_X) += *W(o + O_SPEED_X); *W(o + O_Y) += *W(o + O_SPEED_Y); }
        ARG(0) = o; f_088768F0(c);
        ARG(0) = o; f_08821384(c);
    }
    ARG(0) = o; f_08821424(c);
}

/* (object): one step (+78 by 8) toward the nearer of fighters 0 and 1 (0 / 8 / 16 / 24 as it is past
   -128 / 0 / 128 of it); 0 when already facing that way, else 1. */
SFA_FUNC(0884E5A0, turn_toward_nearest) {
    gaddr o = ARG(0);
    int16_t x = S16(o + O_X + 2);
    int16_t d0 = (int16_t)(S16(fighter_at(0) + 18) - x), d1 = (int16_t)(S16(fighter_at(1) + 18) - x);
    if (d0 < 0) d0 = (int16_t)-d0;
    if (d1 < 0) d1 = (int16_t)-d1;
    gaddr near = d0 < d1 ? fighter_at(0) : fighter_at(1);
    int16_t diff = (int16_t)(S16(near + 18) - x);
    int32_t want = 0, at = -128;
    for (int i = 0; i < 3 && diff >= at; i++) { want += 8; at += 0x80; }
    int32_t now = S8(o + 78);
    if (now == want) { RETURN(0); return; }
    *B(o + 78) = (uint8_t)(now + (now < want ? 8 : 0));
    RETURN(1);
}

/* (object): a fighter-like object's start: the next step, layer 0, +344 = -1, its owner's size, its
   lists, five copied from +128; speed by +346 (turned round facing left), 0x60 to the side it faces,
   0x44 lower; frame +346, then its step. */
SFA_FUNC(089A53A8, start_from_owner_346) {
    gaddr o = ARG(0), owner = *W(o + O_OWNER);
    *B(o + O_STATE) = (uint8_t)(*B(o + O_STATE) + 1);
    *B(o + 9) = 0; *B(o + 344) = 0xFF;
    *H(o + 24) = *H(owner + 24);
    *W(o + 352) = 0x08A9C3C8u; *W(o + 356) = 0x08A9C3D8u; *W(o + 128) = 0x08A9C524u; *W(o + 200) = 0x08A9C42Cu;
    ARG(0) = o; f_08876998(c);
    int32_t k = S8(o + 346);
    *B(o + O_SIDE) = 0;
    *W(o + O_SPEED_Y) = 0;
    uint32_t speed = *W(START_SPEEDS + (uint32_t)k * 4);
    if (*B(o + O_FACING) != 0) { *W(o + O_SPEED_X) = speed; *H(o + O_X + 2) = (uint16_t)(S16(o + O_X + 2) + 0x60); }
    else { *W(o + O_SPEED_X) = 0u - speed; *H(o + O_X + 2) = (uint16_t)(S16(o + O_X + 2) - 0x60); }
    *H(o + O_Y + 2) = (uint16_t)(S16(o + O_Y + 2) + 0x44);
    ARG(0) = o; ARG(1) = (uint32_t)k & 0xFFFF; f_0887684C(c);
    ARG(0) = o; f_089A5490(c);
}

/* ---- a watcher that turns, and objects that drift ---- */

#define WATCH_ANIMS    0x08A150CCu   /* by type */
#define DRIFT_ANIMS    0x08A15F24u   /* by type */
#define B_HALT_52      52
#define B_HALT_15      15

void f_0884E518(Cpu *c);   /* (object): its frame by +78 */
void f_0884E570(Cpu *c);   /* (object): +82 at random */
void f_088214E8(Cpu *c);   /* (object, margin): drawn if on the screen */
void f_08823220(Cpu *c);   /* (object): freed */
void f_0889D830(Cpu *c);   /* rows_by_character */

/* (object): unless the fight is halted: while its wait runs, at its end the animation by type, before
   that every +74 frames one step toward the nearer fighter (and its frame); with no wait, animated
   until its animation ends, then +78 = 8, its frame and a new wait. Drawn with a margin of 0x20. */
SFA_FUNC(0884E420, turning_watcher) {
    gaddr o = ARG(0);
    if ((S8(BATTLE_E + B_HALT_37) | S8(BATTLE_E + B_HALT_52)) == 0) {
        int16_t left = S16(o + 82);
        if (left != 0) {
            left = (int16_t)(left - 1);
            *H(o + 82) = (uint16_t)left;
            if (left == 0) { ARG(0) = o; ARG(1) = *W(WATCH_ANIMS + *B(o + O_KIND) * 4); f_0882196C(c); }
            else if (S8(o + 74) != 0) *B(o + 74) = (uint8_t)(S8(o + 74) - 1);
            else {
                ARG(0) = o; f_0884E5A0(c);
                if (c->r[2] != 0) { ARG(0) = o; f_0884E518(c); }
            }
        } else if (S8(o + 75) >= 0) { ARG(0) = o; f_088219B0(c); }
        else {
            *B(o + 78) = 8;
            ARG(0) = o; f_0884E518(c);
            ARG(0) = o; f_0884E570(c);
        }
    }
    ARG(0) = o; ARG(1) = 0x20; f_088214E8(c);
}

/* (object): placed (kind 0 at 0x164, 0), the next step, its animation, its rows by the owner's
   character, rising at 1.0. */
SFA_FUNC(0889D7B8, rows_object_start) {
    gaddr o = ARG(0);
    ARG(1) = 0; ARG(2) = 0x164; ARG(3) = 0; f_0889DB8C(c);
    *B(o + O_STATE) = (uint8_t)(*B(o + O_STATE) + 1);
    *W(o + 148) = 1;
    gaddr owner = *W(o + O_OWNER);
    ARG(0) = o; ARG(1) = *W(0x08A29880u); f_0882196C(c);
    ARG(0) = o; ARG(1) = owner; f_0889D830(c);
    *W(o + O_SPEED_Y) = 0xFFFF0000u;
}

/* (object): state 0 starts it (shown, picture 0x29, colour 15, its animation by type); 1 drifts it by
   its speed (unless the fight is halted) until left of -192, then 2; 2 frees it. Drawn in 0 and 1. */
SFA_FUNC(08852A7C, drift_left_object) {
    gaddr o = ARG(0);
    uint32_t state = *B(o + O_STATE);
    if (state == 0) {
        *B(o + 15) = 1; *B(o + O_STATE) = 1; *B(o + 12) = 0xFF; *B(o + 13) = 0x29;
        *H(o + O_COLOUR) = 0xF;
        ARG(0) = o; ARG(1) = *W(DRIFT_ANIMS + *B(o + O_KIND) * 4); f_0882196C(c);
        ARG(0) = o; f_08821424(c);
    } else if (state == 1) {
        if (S16(o + O_X + 2) < -192) { *B(o + O_STATE) = 2; return; }
        if ((S8(BATTLE_E + B_HALT_37) | S8(BATTLE_E + B_HALT_52) | S8(BATTLE_E + B_HALT_15)) == 0) *W(o + O_X) += *W(o + O_SPEED_X);
        ARG(0) = o; f_08821424(c);
    } else if (state == 2) { ARG(0) = o; f_08823220(c); }
}

/* ---- followers of an owner's routine, objects moving to a target, a row's shades ---- */

#define FOLLOW_WAIT    82            /* s16: frames to the next record */
#define FOLLOW_ROUTINE 100           /* u32: the owner's routine (+4 / +5 / +6 as the top three bytes) */
#define TARGET_START   120           /* u8: the timer's +2 it waits for */
#define TARGET_X       112           /* s16 */
#define TARGET_Y       114           /* s16 */

void f_0887CA88(Cpu *c);   /* (object): its layout record */
void f_0887CAF4(Cpu *c);   /* (object, record): the next of 128 */
void f_088231C8(Cpu *c);   /* (object): freed (pool of 32) */
void f_08821044(Cpu *c);   /* (object): moved by its speeds */

static void follower_next_record(Cpu *c, gaddr o) {
    ARG(0) = o; f_0887CA88(c);
    ARG(0) = o; ARG(1) = c->r[2]; f_0887CAF4(c);
}

/* (object): a follower: first its owner's +24 and +171 taken (layer 2) and a layout record stepped;
   then each time its wait runs out the next one, ending once the owner's routine is no longer the one
   it kept; drawn while the owner's +1 is set. Freed from step 2. */
SFA_FUNC(0887C978, follower_by_owner_routine) {
    gaddr o = ARG(0);
    switch (*B(o + O_STATE)) {
    case 0: {
        gaddr own = *W(o + O_OWNER);
        *B(o + O_STATE) = 1;
        *B(o + O_9) = 2;
        *H(o + 24) = *H(own + 24);
        *B(o + O_171) = *B(own + O_171);
        follower_next_record(c, o);
        break;
    }
    case 1: {
        int16_t wait = (int16_t)(S16(o + FOLLOW_WAIT) - 1);
        *H(o + FOLLOW_WAIT) = (uint16_t)wait;
        if (wait >= 0) break;
        gaddr own = *W(o + O_OWNER);
        *H(o + FOLLOW_WAIT) = 0;
        uint32_t routine = (uint32_t)*B(own + 4) << 24 | (uint32_t)*B(own + 5) << 16 | (uint32_t)*B(own + 6) << 8;
        if (routine != *W(o + FOLLOW_ROUTINE)) *B(o + O_STATE) = 2;
        follower_next_record(c, o);
        if (*B(own + 1) != 0) { ARG(0) = o; f_088215C4(c); }
        break;
    }
    case 2:
        ARG(0) = o; f_088231C8(c);
        break;
    }
}

/* One axis of move_to_target_after: when it moves (speed + brake not 0), stopped at the target once
   reached or passed. Gives whether it moved. */
static int axis_to_target(gaddr o, uint32_t speed, uint32_t brake, uint32_t at, uint32_t target) {
    if (*W(o + speed) + *W(o + brake) == 0) return 0;
    int16_t now = S16(o + at), to = S16(o + target);
    int short_of = (int32_t)*W(o + speed) >= 0 ? now < to : to < now;
    if (!short_of) { *H(o + at) = (uint16_t)to; *W(o + brake) = 0; *W(o + speed) = 0; }
    return 1;
}

/* (object, timer): waits until the timer's +2 reaches +120; then moves, each axis stopping at its
   target (+112 / +114); once neither moves, the next step. Drawn. */
SFA_FUNC(089CD800, move_to_target_after) {
    gaddr o = ARG(0);
    uint32_t step = *B(o + 5);
    if (step == 0) {
        if (S16(ARG(1) + 2) >= (int16_t)*B(o + TARGET_START)) *B(o + 5) = 1;
    } else if (step == 1) {
        ARG(0) = o; f_08821044(c);
        int moving = axis_to_target(o, O_SPEED_X, O_BRAKE_X, O_X + 2, TARGET_X);
        moving |= axis_to_target(o, O_SPEED_Y, O_BRAKE_Y, O_Y + 2, TARGET_Y);
        if (!moving) *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
    }
    ARG(0) = o; f_088215C4(c);
}

/* (object): a row object's look by +102 (0 - 2): colour 7 / 0xA, size 0xB0 x 0x10, its three shade sets
   green, cyan or yellow. */
SFA_FUNC(08888F00, shade_by_102) {
    static const uint8_t SHADES[3][3] = { { 0, 0xFF, 0 }, { 0, 0xFF, 0xFF }, { 0xFF, 0xFF, 0 } };
    gaddr o = ARG(0);
    *B(o + 55) = 7; *B(o + 1) = 8; *B(o + 56) = 0xA; *B(o + 3) = 0; *B(o + 136) = 0xFF;
    *H(o + 12) = 0; *H(o + 24) = 0; *H(o + 98) = 0xFF; *H(o + 94) = 0;
    int16_t kind = S16(o + 102);
    if (kind < 0 || kind > 2) return;
    for (int set = 0; set < 3; set++)
        for (int i = 0; i < 4; i++) *B(o + 36 + set * 6 + i) = SHADES[kind][set];
    *H(o + 14) = 0xB0; *H(o + 26) = 0x10;
}

/* ---- a fighter's three effect objects ---- */

#define EFFECT_LISTS   0x08A22DE0u   /* u32 by n: the list whose first object is effect n */
#define EFFECT_KINDS   0x08A22DF8u   /* s8 by n */
#define EFFECT_COUNTERS 0x08A22DECu  /* s16 by n */
#define EFFECT_LOOKS   0x08A22DF2u   /* s16 by n: added to +13 */

void f_0887CAD0(Cpu *c);   /* (side): its value */
void f_0887CB3C(Cpu *c);   /* (): allowed */

/* (fighter): unless +80 is set, and when 0x0887CB3C allows it, its three effect objects set up from it
   (0x0887CC00 with their kinds) with +2 = 0xB, +96 its side's value, +14 its own, +82 and +13 from the
   tables. */
SFA_FUNC(0887CE20, effect_objects) {
    gaddr f = ARG(0);
    if (S8(f + 80) != 0) return;
    ARG(0) = (uint32_t)(int32_t)S8(f + 337); f_0887CAD0(c);
    uint32_t side_value = c->r[2];
    f_0887CB3C(c);
    if (c->r[2] == 0) return;
    for (uint32_t n = 0; n < 3; n++) {
        gaddr obj = *W(*W(EFFECT_LISTS + 4 * n));
        ARG(0) = f; ARG(1) = obj; ARG(2) = (uint32_t)S8(EFFECT_KINDS + n) & 0xFF; f_0887CC00(c);
        *B(obj + 2) = 0xB;
        *W(obj + 96) = side_value;
        *B(obj + 14) = *B(f + 14);
        *H(obj + 82) = (uint16_t)S16(EFFECT_COUNTERS + 2 * n);
        *B(obj + 13) = (uint8_t)(*B(obj + 13) + S16(EFFECT_LOOKS + 2 * n));
    }
}


void f_08821368(Cpu *c);
void f_08821424(Cpu *c);
void f_088214E8(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08821AA8(Cpu *c);
void f_088230F4(Cpu *c);
void f_0882324C(Cpu *c);
void f_08848050(Cpu *c);
void f_0884FACC(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0887684C(Cpu *c);
void f_08876998(Cpu *c);
void f_0887D990(Cpu *c);
void f_0887D9D0(Cpu *c);
void f_0887DF88(Cpu *c);
void f_088D3724(Cpu *c);
void f_088D3D94(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0891E914(Cpu *c);
void f_0893B460(Cpu *c);
void f_089A04D8(Cpu *c);
void f_089CAC7C(Cpu *c);
void f_089CF674(Cpu *c);
void f_089D8C40(Cpu *c);
void f_089DBEC0(Cpu *c);

/* (obj): moved by its speed and the speed by its acceleration: +pos += +speed, +speed += +accel
   (the fields at +20/+100/+108, or +16/+96/+104). */
static void move_by(Cpu *c, uint32_t pos, uint32_t speed, uint32_t accel) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + speed); ARG(3) = *W(o + accel);
    ARG(1) = *W(o + pos) + ARG(2);
    *W(o + pos) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    *W(o + speed) = ARG(1);
}

/* (a0, rec): the rec's +40 cleared when it holds a0, then 0x0882324C (0x20 frame). Seven copies. */
static void forget_40_then_2324c(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(1) + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == ARG(0)) *W(ARG(1) + 40) = 0;
    c->r[31] = back; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +7 one up (left in a2), then 0x088616EC on (obj, 0) (0x20 frame). */
static void up_7_then_616ec(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    c->r[31] = back; f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): the byte at +step becomes 1 and +11 takes +697, then f on (fighter, 0) (0x20 frame). */
static void step_1_then(Cpu *c, uint32_t step, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 697);
    *B(ARG(0) + step) = 1;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +off cleared when it holds the object, then 0x0882324C (0x20 frame). */
static void owner_forget(Cpu *c, uint32_t off, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *W(ARG(1) + off);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(0) == ARG(2)) *W(ARG(1) + off) = 0;
    c->r[31] = back; f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): when its +75 has bit 7, +11 takes +697 and 0x0886469C runs on it (0x20 frame). Two
   copies. */
static void turn_back_if_75(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) != 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        c->r[31] = back; f_0886469C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): steps +4..+7 set to (1, 0, 7, 0), +236 = n, +235 = 1. Four copies with their own n. */
static void obj_steps_with(Cpu *c, uint32_t n) {
    gaddr o = ARG(0);
    *B(o + 4) = 1; *B(o + 5) = 0; *B(o + 6) = 7; *B(o + 7) = 0;
    *B(o + 236) = (uint8_t)n;
    *B(o + 235) = 1;
}

/* (obj): +9 = n, +12 cleared, then 0x0882196C on (obj, the word at 0x08A95D58 + off) (0x20 frame). */
static void set_9_then_1196c_from_5d58(Cpu *c, uint32_t n, uint32_t off, uint32_t back) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 9) = (uint8_t)n;
    *B(ARG(0) + 12) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A95D58u + off);
    c->r[31] = back; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a0, x, y): 0x088D3724 on (a0, x and y as signed half-words, kind, alpha, 0) (0x30 frame). */
static void d3724_with(Cpu *c, uint32_t kind, uint32_t alpha, uint32_t back) {
    c->r[29] -= 0x30;
    ARG(1) = (uint32_t)(int16_t)ARG(1);
    ARG(2) = (uint32_t)(int16_t)ARG(2);
    ARG(3) = kind; c->r[8] = alpha;
    *W(c->r[29] + 32) = c->r[31];
    c->r[9] = 0;
    c->r[31] = back; f_088D3724(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): by its +75: below zero (landed), the bytes at `a` and `b` (when given) cleared and
   0x0886469C; otherwise 0x08861848 (0x20 frame). */
static void land_or_go(Cpu *c, uint32_t a, uint32_t b, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        if (a) *B(ARG(0) + a) = 0;
        if (b) *B(ARG(0) + b) = 0;
        c->r[31] = back_land; f_0886469C(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886DEC8 when its +76 is set, else 0x0886DDCC (0x20 frame). Two copies. */
static void by_76(Cpu *c, uint32_t back_set, uint32_t back_clear) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { c->r[31] = back_set; f_0886DEC8(c); }
    else { c->r[31] = back_clear; f_0886DDCC(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +9 = 1, +82 = 0x40, then 0x0882196C on (obj, the word at `word`) (0x20 frame). */
static void set_9_82_then_1196c(Cpu *c, gaddr word, uint32_t back) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 9) = 1;
    ARG(2) = 0x40;
    *H(ARG(0) + 82) = 0x40;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(word);
    c->r[31] = back; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, then 0x0886469C once landed (+75 below zero) (0x20 frame, s0 the object). */
static void d3ec0_then_if_landed(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = back + 20; f_0886469C(c); }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, n): 0x0882196C on (obj, word n of the table the word at 0x09358CF8 points to) (0x20
   frame). Two copies. */
static void call_1196c_from_8cf8(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) &= 0xFFFF;
    ARG(2) = *W(0x09358BE0u + 280);
    ARG(1) = ARG(2) + (ARG(1) << 2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1));
    c->r[31] = back; f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the handler its byte at `at` picks from `table`, called with (obj, its owner +88) (0x20
   frame; a2 the owner, a3 the handler). Two kinds. */
static void step_with_owner(Cpu *c, uint32_t at, gaddr table, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 88);
    ARG(3) = *W((*B(ARG(0) + at) << 2) + table);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = ARG(2);
    c->r[31] = back; rt_call_indirect(c, ARG(3));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its byte at `step` one up; its owner's (+88) +536 one down, and the owner's +228 cleared
   when it holds the object. Three copies. */
static void obj_done_with_owner(Cpu *c, uint32_t step) {
    gaddr o = ARG(0);
    ARG(0) = *W(o + 88);
    ARG(2) = *B(o + step) + 1u;
    *B(o + step) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(0) + 536);
    ARG(3) = *W(ARG(0) + 228);
    ARG(2) -= 1;
    *B(ARG(0) + 536) = (uint8_t)ARG(2);
    if (ARG(3) == o) *W(ARG(0) + 228) = 0;
}

/* (fighter): landed (+75 below zero), it turns round (+11 flips) and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
static void landed_turn(Cpu *c, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 11) ^ 1u;
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        c->r[31] = back_land; f_0886469C(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
static void by_62004(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = back + 16; f_0886469C(c); }
    else { c->r[31] = back + 32; f_08861848(c); }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +82 count one down; at zero its +7 becomes 4; then 0x08861848 (0x20 frame). Two
   copies. */
static void count_82_then_step_4(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) { ARG(1) = 4; *B(ARG(0) + 7) = 4; }
    c->r[31] = back; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its +7 one up and 0x088616EC (fighter, n); otherwise
   0x08861848 (0x20 frame). Two copies. */
static void landed_step_up_then_616ec(Cpu *c, uint32_t n, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        ARG(1) = n;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        c->r[31] = back_land; f_088616EC(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08982400, obj_move_y_c) { move_by(c, 20, 100, 108); }

SFA_FUNC(089930FC, obj_move_x) { move_by(c, 16, 96, 104); }

/* (obj): 0x0882196C on (obj, the word at 0x08A90F9C), in a 0x20 frame. */
SFA_FUNC(08980D78, call_1196c_with_word) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A90CF0u + 684);
    f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): +74 takes a0 - 1, then 0x088214E8 on
   (the object, 0x20). */
SFA_FUNC(0884E4C0, tail_74_down_then_214e8) {
    *B(c->r[16] + 74) = (uint8_t)(ARG(0) - 1u);
    ARG(0) = c->r[16]; ARG(1) = 0x20;
    f_088214E8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089C465C, tail_next_step_clear_1) {
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 1) = 0;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the half-word at 0x0951F9F2 becomes 0x200 and the object's step one up. */
SFA_FUNC(089DBE48, obj_next_step_f9f2) {
    *H(0x0951F950u + 162) = 0x200;
    ARG(1) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
}

/* The end of a routine with s0, s1 kept (0x20 frame): s1's +34 takes a0 - 1, then 0x0884FACC on
   (s0, 13). */
SFA_FUNC(0884FAA4, tail_count_down_34_d) {
    ARG(0) -= 1;
    *H(c->r[17] + 34) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; ARG(1) = 13;
    f_0884FACC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

SFA_FUNC(088F1A64, forget_40_a) { forget_40_then_2324c(c, 0x088F1A80u); }

SFA_FUNC(088F5C68, forget_40_b) { forget_40_then_2324c(c, 0x088F5C84u); }

SFA_FUNC(088FC5F4, forget_40_c) { forget_40_then_2324c(c, 0x088FC610u); }

SFA_FUNC(08908D98, forget_40_e) { forget_40_then_2324c(c, 0x08908DB4u); }

SFA_FUNC(089131BC, forget_40_f) { forget_40_then_2324c(c, 0x089131D8u); }

/* The end of a routine with the object in s0 (0x20 frame): its +7 one up, then 0x088616EC on
   (it, 0x28). */
SFA_FUNC(088FF78C, tail_7_up_then_616ec_28) {
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    ARG(1) = 0x28;
    f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The end of a routine with s0..s2 kept (0x20 frame): s0's step one up. */
SFA_FUNC(0891F364, tail_next_step_s0_s2) {
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): moved as move_by (+20 by +100, +100 by +108); whether the new speed is below zero. */
SFA_FUNC(0892919C, obj_move_y_falling) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 100); ARG(3) = *W(o + 108);
    ARG(1) = *W(o + 20) + ARG(2);
    *W(o + 20) = ARG(1);
    c->r[2] = ARG(2) + ARG(3);
    *W(o + 100) = c->r[2];
    c->r[2] = (int32_t)c->r[2] < 0;
}

SFA_FUNC(089334EC, forget_40_i) { forget_40_then_2324c(c, 0x08933508u); }

SFA_FUNC(08966300, forget_40_k) { forget_40_then_2324c(c, 0x0896631Cu); }

/* (obj): its +9 cleared, then 0x0882196C on (obj, the word at 0x08A749A4) (0x20 frame). */
SFA_FUNC(08948278, clear_9_then_1196c) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 9) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A74988u + 28);
    f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089A21C0, forget_40_l) { forget_40_then_2324c(c, 0x089A21DCu); }

SFA_FUNC(0897FDF4, up_7_then_616ec_f) { up_7_then_616ec(c, 0x0897FE10u); }

/* (obj): the 16 words from +0x350 cleared (left: a0 = 16, a1 past them, a2 = 0). */
SFA_FUNC(0896F6A8, clear_16_words_350) {
    gaddr p = ARG(0) + 0x350;
    for (int i = 0; i < 16; i++, p += 4) *W(p) = 0;
    ARG(0) = 16; ARG(1) = p; ARG(2) = 0;
}

/* (obj): its +5 one up when its owner's (+88) +77 is set. */
SFA_FUNC(08971428, obj_5_up_with_owner_77) {
    ARG(1) = (uint32_t)S8(*W(ARG(0) + 88) + 77);
    if (ARG(1) == 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
}

/* (obj): when its owner's (+92) +592 is set, that becomes 2; otherwise the object's +551 becomes
   1. 1 is returned either way. */
SFA_FUNC(0897F97C, obj_owner_592_or_551) {
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = (uint32_t)S8(ARG(1) + 592);
    c->r[2] = 1;
    if (ARG(2) != 0) { ARG(0) = 2; *B(ARG(1) + 592) = 2; return; }
    *B(ARG(0) + 551) = 1;
}

SFA_FUNC(089B2AE0, clear_34_words_350_b) {
    gaddr p = ARG(0) + 0x350;
    for (int i = 0; i < 34; i++, p += 4) *W(p) = 0;
    ARG(0) = 34; ARG(1) = p; ARG(2) = 0;
}

/* (a0, a1): 0x088D3D94 on (a0, the table at 0x08AAE05C, a1) (0x20 frame). */
SFA_FUNC(089C5B08, d3d94_with_e05c) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(1);
    ARG(1) = 0x08AAE05Cu;
    *W(c->r[29] + 16) = c->r[31];
    f_088D3D94(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +16 moved by +96, then 0x08821AA8 on it (0x20 frame). */
SFA_FUNC(089DB2CC, move_x_then_21aa8) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 96);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 16) + ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +9 cleared, then 0x0887D9D0 and 0x0887D990 on it (0x20 frame, s0 the object). */
SFA_FUNC(0887D870, clear_9_then_d9d0_d990) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 9) = 0;
    f_0887D9D0(c);
    ARG(0) = c->r[16];
    f_0887D990(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088FB6CC, step_7_is_1_then_616ec) { step_1_then(c, 7, f_088616EC, 0x088FB6ECu); }

/* (obj): +9 = 2, then 0x0882196C on (obj, the word at 0x08A60574) (0x20 frame). */
SFA_FUNC(0891E094, set_9_then_1196c) {
    c->r[29] -= 0x20;
    ARG(1) = 2;
    *B(ARG(0) + 9) = 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A60564u + 16);
    f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): when its owner's (+88) +40 is the object, the object's own +40 is cleared (as the original
   has it), then 0x0882324C (0x20 frame). */
SFA_FUNC(08924708, owner_40_clears_own) {
    c->r[29] -= 0x20;
    ARG(1) = *W(*W(ARG(0) + 88) + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == ARG(0)) *W(ARG(0) + 40) = 0;
    f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +44 cleared when it holds the object, then 0x0882324C (0x20 frame). */
SFA_FUNC(0893B5D8, owner_forget_44) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *W(ARG(1) + 44);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(0) == ARG(2)) *W(ARG(1) + 44) = 0;
    f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08987D3C, owner_forget_40_c) { owner_forget(c, 40, 0x08987D5Cu); }

SFA_FUNC(089880B8, owner_forget_44_b) { owner_forget(c, 44, 0x089880D8u); }

/* (fighter): +7 and +696 cleared, +196 = 1, then 0x0886163C on (fighter, 4) (0x20 frame). */
SFA_FUNC(0897EA98, restart_then_6163c_4) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 1;
    *B(ARG(0) + 696) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 4;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): whether its +362 has any bit of the mask its +11 picks from the half-words at
   0x08A9276C. */
SFA_FUNC(0897EE1C, fighter_362_has_mask) {
    ARG(1) = *B(ARG(0) + 11) * 2u + 0x08A9276Cu;
    ARG(0) = *H(ARG(0) + 362);
    ARG(1) = *H(ARG(1));
    c->r[2] = (ARG(0) & ARG(1)) != 0;
}

/* (obj): +192 = 1; then as 0x0897F97C (owner's +592 to 2, or the object's +551 to 1); 1 returned. */
SFA_FUNC(0897F9A4, obj_192_owner_592_or_551) {
    ARG(1) = *W(ARG(0) + 92);
    c->r[2] = 1;
    *B(ARG(0) + 192) = 1;
    ARG(2) = (uint32_t)S8(ARG(1) + 592);
    if (ARG(2) != 0) { ARG(0) = 2; *B(ARG(1) + 592) = 2; return; }
    *B(ARG(0) + 551) = 1;
}

/* (obj): its +18 moved by its +76: down when its +11 is clear, up otherwise. */
SFA_FUNC(089A1658, obj_18_by_76) {
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    ARG(1) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
}

/* The end of a routine with the object in s0 (0x20 frame): +4 = 1, +5 = 0, +6 = 3, +7 = 1. */
SFA_FUNC(089BB698, tail_steps_1_0_3_1) {
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(1) = 3;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 3;
    *B(c->r[16] + 7) = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089CB0A4, owner_forget_40_d) { owner_forget(c, 40, 0x089CB0C4u); }

/* The end of a routine with s0, s1 kept (0x20 frame): 0x089D8C40 on (s1, a0), then 0x089CF674 on
   (s1, s0). */
SFA_FUNC(089CF634, tail_d8c40_then_cf674) {
    ARG(1) = ARG(0); ARG(0) = c->r[17];
    f_089D8C40(c);
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    f_089CF674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its +7 one up and +82 = 12, then 0x088616EC on (obj, 1) (0x20 frame). */
SFA_FUNC(088FFD00, step_7_up_82_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 12;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 12;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 1;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0897E108, turn_back_if_75_a) { turn_back_if_75(c, 0x0897E12Cu); }

SFA_FUNC(0897E354, turn_back_if_75_b) { turn_back_if_75(c, 0x0897E378u); }

SFA_FUNC(0897EDEC, restart_then_6163c_7_b) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 1;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 696) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 7;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +5 one up and its owner's (+88) +228 cleared, then 0x0887684C on (obj, 7) (0x20 frame). */
SFA_FUNC(08980814, obj_5_up_owner_228_then_684c) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = *W(ARG(0) + 88);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *W(ARG(2) + 228) = 0;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 7;
    f_0887684C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +4 cleared, +10 takes the signed byte its +3 (low five bits) picks at 0x08A929AC, +3 = 11. */
SFA_FUNC(08982494, obj_10_from_29ac) {
    ARG(1) = *B(ARG(0) + 3) & 0x1Fu;
    *B(ARG(0) + 4) = 0;
    ARG(1) = (uint32_t)S8(ARG(1) + 0x08A929ACu);
    *B(ARG(0) + 10) = (uint8_t)ARG(1);
    *B(ARG(0) + 3) = 11;
}

SFA_FUNC(0898AEEC, obj_steps_with_4) { obj_steps_with(c, 4); }

SFA_FUNC(0898AF70, obj_steps_with_a) { obj_steps_with(c, 0xA); }

SFA_FUNC(0898AF9C, obj_steps_with_2) { obj_steps_with(c, 2); }

SFA_FUNC(0898AFC8, obj_steps_with_b) { obj_steps_with(c, 0xB); }

SFA_FUNC(089932E0, set_9_1_then_1196c) { set_9_then_1196c_from_5d58(c, 1, 64, 0x08993304u); }

SFA_FUNC(08993310, set_9_2_then_1196c) { set_9_then_1196c_from_5d58(c, 2, 68, 0x08993334u); }

/* The end of a routine with the object in s0 (0x20 frame): when a0 is 4, 0x08848050 on it; then
   0x088215C4 on it when its +1 is set. */
SFA_FUNC(08847E48, tail_8050_then_end) {
    c->r[5] = 4;
    if (ARG(0) == 4) {
        ARG(0) = c->r[16];
        f_08848050(c);
    }
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16];
        f_088215C4(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +9 cleared, 0x0887D9D0, its +96 takes +16, then 0x0887D990 (0x20 frame, s0 the object). */
SFA_FUNC(0887D7C0, clear_9_d9d0_keep_16_d990) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 9) = 0;
    f_0887D9D0(c);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = c->r[16];
    *W(c->r[16] + 96) = c->r[5];
    f_0887D990(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088D38C4, d3724_2_ff) { d3724_with(c, 2, 0xFF, 0x088D38ECu); }

SFA_FUNC(088D38F8, d3724_6_ff) { d3724_with(c, 6, 0xFF, 0x088D3920u); }

SFA_FUNC(088D392C, d3724_b_ff) { d3724_with(c, 0xB, 0xFF, 0x088D3954u); }

SFA_FUNC(088D399C, d3724_6_0) { d3724_with(c, 6, 0, 0x088D39C4u); }

SFA_FUNC(088D3A30, d3724_e_0) { d3724_with(c, 0xE, 0, 0x088D3A58u); }

/* (fighter): unless its +77 is set, +7 = 3 and +73 = 1; then 0x08861848 (0x20 frame). */
SFA_FUNC(088F525C, step_3_unless_77_then_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int held = ARG(1) != 0;
    ARG(1) = 3;
    if (!held) {
        ARG(2) = 1;
        *B(ARG(0) + 7) = 3;
        *B(ARG(0) + 73) = 1;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved on both axes, x by +96 and y by +100, which then grows by +108 (the new +100 left in
   v0). */
SFA_FUNC(088F58B4, obj_move_xy_fall) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 96);
    ARG(3) = *W(o + 20);
    ARG(1) = *W(o + 16) + ARG(2);
    c->r[2] = *W(o + 100);
    *W(o + 16) = ARG(1);
    ARG(1) = *W(o + 108);
    ARG(2) = ARG(3) + c->r[2];
    *W(o + 20) = ARG(2);
    c->r[2] += ARG(1);
    *W(o + 100) = c->r[2];
}

SFA_FUNC(08938040, land_or_go_262) { land_or_go(c, 262, 0, 0x0893805Cu, 0x08938070u); }

/* (obj): its step one up when its +75 is below zero, then 0x08821AA8 (0x20 frame). */
SFA_FUNC(0891E600, next_step_if_75_then_21aa8) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
    }
    f_08821AA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +128 takes the word its +346 picks from the table at 0x08A66EE0, then 0x08876998
   (0x20 frame). */
SFA_FUNC(08923F3C, fighter_128_from_6ee0) {
    c->r[29] -= 0x20;
    ARG(2) = 0x08A66EE0u;
    ARG(1) = *W(((uint32_t)S8(ARG(0) + 346) << 2) + 0x08A66EE0u);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 128) = ARG(1);
    f_08876998(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +14 from its owner's (+88) +14, +83 = 0x28, then 0x0893B460 (0x20 frame; a2 left at
   obj + 0x52). */
SFA_FUNC(0893AB54, obj_14_from_owner_then_b460) {
    c->r[29] -= 0x20;
    ARG(1) = *B(*W(ARG(0) + 88) + 14);
    ARG(2) = ARG(0) + 0x52;
    *B(ARG(0) + 14) = (uint8_t)ARG(1);
    ARG(3) = 0x28;
    ARG(1) = ARG(2) + 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(1)) = 0x28;
    f_0893B460(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +13 and +12 cleared, +9 = 1, +86 = 5, then 0x0887DF88 on (obj, 0x15) (0x20 frame). */
SFA_FUNC(089482F4, obj_reset_then_df88_15) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 13) = 0;
    ARG(1) = 1;
    *B(ARG(0) + 12) = 0;
    ARG(2) = 5;
    *B(ARG(0) + 9) = 1;
    *H(ARG(0) + 86) = 5;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x15;
    f_0887DF88(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, n): its +78 = n, then 0x0882196C on (obj, word n of the table at 0x08A74988) (0x20 frame). */
SFA_FUNC(08948690, obj_78_then_1196c) {
    c->r[29] -= 0x20;
    ARG(2) = (ARG(1) & 0xFF) << 2;
    *B(ARG(0) + 78) = (uint8_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(2) + 0x08A74988u);
    f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +16 moved by +96 the way its +11 faces (by ~+96, that is -1 - +96, when clear), then +96
   grows by +104. */
SFA_FUNC(0897FD20, obj_move_x_facing) {
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = ARG(3) == 0 ? ~ARG(2) : ARG(2);
    ARG(3) = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 104);
    ARG(1) = ARG(3) + ARG(1);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(2) + c->r[8];
    *W(ARG(0) + 96) = ARG(1);
}

/* (a0, rec): the rec's +44 and +48 cleared where they hold a0, then 0x0882324C (0x20 frame). */
SFA_FUNC(08981D60, forget_44_48) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(1) + 44);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == ARG(0)) *W(ARG(1) + 44) = 0;
    ARG(2) = *W(ARG(1) + 48);
    if (ARG(2) == ARG(0)) *W(ARG(1) + 48) = 0;
    f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0898C690, by_76_b) { by_76(c, 0x0898C6ACu, 0x0898C6C0u); }

SFA_FUNC(089933D4, set_9_82_then_1196c_a) { set_9_82_then_1196c(c, 0x08A95D60u, 0x089933FCu); }

SFA_FUNC(08999698, set_9_82_then_1196c_b) { set_9_82_then_1196c(c, 0x08A96FA0u, 0x089996C0u); }

/* The end of a routine (0x20 frame): a1's +78 = a2, then 0x0882196C on (a1, the word its +78 picks
   at 0x08A98E78). */
SFA_FUNC(0899D104, tail_78_then_1196c) {
    *B(ARG(1) + 78) = (uint8_t)ARG(2);
    ARG(0) = ((uint32_t)S8(ARG(1) + 78) << 2) + 0x08A98E78u;
    ARG(2) = *W(ARG(0));
    ARG(0) = ARG(1); ARG(1) = ARG(2);
    f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089BB334, d3ec0_then_469c_a) { d3ec0_then_if_landed(c, 0x089BB348u); }

/* (obj): its +824 count one down; when it runs out, it starts again at 6 and 0x089CAC7C runs on
   (obj, 1) (0x20 frame). */
SFA_FUNC(089CA098, count_824_then_cac7c) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 824) - 1u;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 824) = ARG(2);
    if ((int32_t)ARG(2) <= 0) {
        ARG(1) = 6;
        *W(ARG(0) + 824) = 6;
        ARG(1) = 1;
        f_089CAC7C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089D978C, call_1196c_from_8cf8_a) { call_1196c_from_8cf8(c, 0x089D97B4u); }

SFA_FUNC(088FC61C, step_4_with_owner_995c) { step_with_owner(c, 4, 0x08A4995Cu, 0x088FC648u); }

/* (obj): +9 = 1, then 0x0891E914 on (obj, 4 + the low two bits of 0x08821368's answer) (0x20 frame,
   s0 the object). */
SFA_FUNC(0891E194, set_9_then_e914_random) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 9) = 1;
    f_08821368(c);
    ARG(1) = (c->r[2] & 3) + 4;
    ARG(0) = c->r[16];
    f_0891E914(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +536 one down, and at zero the owner's +228 cleared; then 0x088230F4
   (0x20 frame). */
SFA_FUNC(08923EA8, owner_536_down_then_230f4) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *B(ARG(1) + 536) - 1u;
    *B(ARG(1) + 536) = (uint8_t)ARG(2);
    ARG(2) &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) *W(ARG(1) + 228) = 0;
    f_088230F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(08933514, step_4_with_owner_dd3c) { step_with_owner(c, 4, 0x08A6DD3Cu, 0x08933540u); }

SFA_FUNC(08948180, step_4_with_owner_6718) { step_with_owner(c, 4, 0x08A76718u, 0x089481ACu); }

/* (obj): landed (+75 below zero), its step one up; otherwise 0x088219B0 (0x20 frame). */
SFA_FUNC(0893B104, landed_next_step_or_219b0) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
    } else {
        f_088219B0(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +196 one up, then 0x088616EC (fighter, 0x1D) and 0x0886DDCC (0x20 frame, s0). */
SFA_FUNC(0897FA34, up_196_616ec_then_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 196) + 1u;
    *B(c->r[16] + 196) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x1D;
    f_088616EC(c);
    ARG(0) = c->r[16];
    f_0886DDCC(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +536 one down, and while it is not yet zero the owner's +228 cleared
   (as the original has it); then 0x088230F4 (0x20 frame). */
SFA_FUNC(08980880, owner_536_down_then_230f4_c) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *B(ARG(1) + 536) - 1u;
    *B(ARG(1) + 536) = (uint8_t)ARG(2);
    ARG(2) &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) *W(ARG(1) + 228) = 0;
    f_088230F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0899316C, step_4_with_owner_6928) { step_with_owner(c, 4, 0x08A96928u, 0x08993198u); }

SFA_FUNC(08999478, step_4_with_owner_8b28) { step_with_owner(c, 4, 0x08A98B28u, 0x089994A4u); }

SFA_FUNC(0899A2EC, owner_536_down_then_230f4_d) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *B(ARG(1) + 536) - 1u;
    *B(ARG(1) + 536) = (uint8_t)ARG(2);
    ARG(2) &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) *W(ARG(1) + 228) = 0;
    f_088230F4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 4, then 0x089A04D8, 0x08861848 and 0x089A04D8 again (0x20 frame, s0). */
SFA_FUNC(089A080C, step_4_a04d8_twice) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 4;
    *B(c->r[16] + 7) = 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_089A04D8(c);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_089A04D8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, then 0x088616EC (fighter, 0x30) and 0x0886DEC8 (0x20 frame, s0). */
SFA_FUNC(089A1A24, step_up_616ec_30_then_dec8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x30;
    f_088616EC(c);
    ARG(0) = c->r[16];
    f_0886DEC8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089CBFDC, obj_done_with_owner_c) { obj_done_with_owner(c, 4); }

/* (obj): +20 moved by +100, then 0x089DBEC0 and 0x08821AA8 (0x20 frame, s0). */
SFA_FUNC(089DBE0C, move_y_dbec0_then_21aa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *W(c->r[16] + 100);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 20) + c->r[6];
    *W(c->r[16] + 20) = c->r[5];
    f_089DBEC0(c);
    ARG(0) = c->r[16];
    f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088219B0, its step becomes 2 when bit 7 of its +75 is set, then 0x088215C4 (0x20 frame,
   s0). */
SFA_FUNC(0887FA0C, b0_step_2_if_75_then_215c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80u;
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (set) *B(c->r[16] + 4) = 2;
    ARG(0) = c->r[16];
    f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(088F531C, landed_turn_c) { landed_turn(c, 0x088F5340u, 0x088F5354u); }

SFA_FUNC(088F5870, landed_turn_d) { landed_turn(c, 0x088F5894u, 0x088F58A8u); }

SFA_FUNC(088FB864, landed_turn_e) { landed_turn(c, 0x088FB888u, 0x088FB89Cu); }

SFA_FUNC(088FBAE8, landed_turn_f) { landed_turn(c, 0x088FBB0Cu, 0x088FBB20u); }

SFA_FUNC(088F56F0, by_62004_a) { by_62004(c, 0x088F5704u); }

SFA_FUNC(088FB940, by_62004_b) { by_62004(c, 0x088FB954u); }

SFA_FUNC(088FFCBC, by_62004_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { f_08861848(c); }
    else { f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7 = 3, +82 = 10, it faces the way its +96 runs (when it runs), then 0x088616EC
   (fighter, 2) (0x20 frame). */
SFA_FUNC(088F5734, step_3_face_speed_then_616ec) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 3;
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = 10;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 10;
    if (ARG(1) != 0) {
        ARG(1) = (int32_t)ARG(1) < 0;
        *B(ARG(0) + 11) = (uint8_t)ARG(1);
    }
    ARG(1) = 2;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(088F5770, count_82_then_step_4_a) { count_82_then_step_4(c, 0x088F57A0u); }

SFA_FUNC(088FB9C4, count_82_then_step_4_b) { count_82_then_step_4(c, 0x088FB9F4u); }

SFA_FUNC(088FBD04, up_6_unless_round_28_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x092E1228u + 28);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 6) + 1u;
        *B(ARG(0) + 6) = (uint8_t)ARG(1);
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(088FEE38, landed_step_up_616ec_6) { landed_step_up_then_616ec(c, 6, 0x088FEE70u, 0x088FEE54u); }

SFA_FUNC(088FEFC8, landed_step_up_616ec_7) { landed_step_up_then_616ec(c, 7, 0x088FF000u, 0x088FEFE4u); }

/* (obj): 0x08821424 when the bytes at 0x08E75930 and 0x08E75952 add up odd (0x20 frame). */
SFA_FUNC(08913C50, end_if_5930_odd) {
    c->r[29] -= 0x20;
    ARG(2) = *B(0x08E75910u + 32);
    ARG(1) = (ARG(2) + (uint32_t)S8(0x08E75910u + 66)) & 1;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821424(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), +135 cleared and it turns round, then 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(0891BFA0, landed_turn_clear_135) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 11);
        *B(ARG(0) + 135) = 0;
        ARG(1) ^= 1;
        *B(ARG(0) + 11) = (uint8_t)ARG(1);
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, its owner's (+92) +656 cleared, +82 = 4, then 0x088616EC (fighter, 0x2A)
   (0x20 frame; a2 left at fighter + 0x52). */
SFA_FUNC(0891C350, step_up_owner_656_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = *W(ARG(0) + 92);
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(2) + 656) = 0;
    ARG(1) = 4;
    ARG(2) = ARG(0) + 0x52;
    *B(ARG(2)) = 4;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x2A;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_08821368(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_0882324C(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0887684C(Cpu *c);
void f_088768F0(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887E7AC(Cpu *c);
void f_088D3EC0(Cpu *c);

/* (fighter): with bit 7 of its +75 (landed), +11 takes +697 and `landed`; otherwise 0x08861848 (0x20
   frame). */
static void landed7_face(Cpu *c, GuestFn landed, uint32_t back_land, uint32_t back_go) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        c->r[31] = back_land; landed(c);
    } else {
        c->r[31] = back_go; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): `yes` when 0x08862004 answers yes, else 0x08861848 (0x20 frame, s0). */
static void by_62004_then(Cpu *c, GuestFn yes, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = back + 16; f_08861848(c); }
    else { c->r[31] = back + 32; yes(c); }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +692 becomes the signed byte the low four bits of 0x08821368's answer pick in
   `table` (0x10 frame, s0 at +0). Several tables. */
static void fighter_692_from_s8(Cpu *c, gaddr table, uint32_t back) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[31] = back; f_08821368(c);
    ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + table);
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (a0, x, y): the request at `rec` filled in (+0 cleared, +1 = 1, +2 = kind, +4 = x, +6 = y), then
   0x0887E7AC (a0, rec) (0x20 frame). Two requests. */
static void request_e7ac(Cpu *c, gaddr rec, uint32_t kind, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(3) = 0x08B00000u;
    c->r[8] = rec;
    c->r[9] = 1;
    *B(rec) = 0;
    *B(rec + 1) = 1;
    ARG(3) = kind;
    *H(rec + 4) = (uint16_t)ARG(1);
    *B(rec + 2) = (uint8_t)kind;
    *H(rec + 6) = (uint16_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = rec;
    c->r[31] = back; f_0887E7AC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), 0x08864740; otherwise 0x0886DB2C and 0x08861848 (0x20 frame,
   s0). Two copies. */
static void landed_4740_or_db2c_go(Cpu *c, uint32_t back_land, uint32_t back_air) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) < 0) { c->r[31] = back_land; f_08864740(c); }
    else {
        c->r[31] = back_air; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = back_air + 8; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0887C614 and 0x0886469C when 0x08862004 answers yes, else 0x08861848 (0x20 frame,
   s0). Three copies. */
static void by_62004_c614(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = back; f_08862004(c);
    ARG(0) = c->r[16];
    if (c->r[2] == 0) { c->r[31] = back + 16; f_08861848(c); }
    else {
        c->r[31] = back + 32; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = back + 40; f_0886469C(c);
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): moved on both axes, then each speed grows by its acceleration (as 0x08913C14). */
static void move_xy_then_accel(Cpu *c) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 96);
    ARG(3) = *W(o + 20);
    ARG(1) = *W(o + 16) + ARG(2);
    c->r[8] = *W(o + 100);
    *W(o + 16) = ARG(1);
    ARG(1) = *W(o + 104);
    ARG(3) += c->r[8];
    c->r[9] = *W(o + 108);
    *W(o + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    *W(o + 96) = ARG(1);
    ARG(1) = c->r[8] + c->r[9];
    *W(o + 100) = ARG(1);
}

/* (obj): moved on both axes, each speed growing by its acceleration (as 0x08900408). */
static void move_xy_accel_each(Cpu *c) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 96); ARG(3) = *W(o + 104);
    ARG(1) = *W(o + 16) + ARG(2);
    c->r[8] = *W(o + 20);
    *W(o + 16) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    ARG(2) = *W(o + 100);
    *W(o + 96) = ARG(1);
    ARG(1) = *W(o + 108);
    ARG(3) = c->r[8] + ARG(2);
    *W(o + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    *W(o + 100) = ARG(1);
}

/* (obj, other): unless the other's +2 is below the object's +120, its +5 one up and +78 = mark. */
static void up_5_mark_78_unless_below_120(Cpu *c, uint32_t mark) {
    ARG(2) = *B(ARG(0) + 120);
    ARG(1) = (int32_t)S16(ARG(1) + 2) < (int32_t)ARG(2);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *B(ARG(0) + 78) = (uint8_t)mark;
}

/* (obj): its +82 count one down; at zero its +0 and step are 1 and +5..+7 cleared (a1 left 1). */
SFA_FUNC(0894192C, count_82_then_restart) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    int left = ARG(1) != 0;
    if (left) return;
    *B(ARG(0)) = 1;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
}

/* (obj): its +5 one up, then 0x0887684C (obj, 0x1F, or 0x18 when its +3 is clear) (0x20 frame). */
SFA_FUNC(089419AC, up_5_then_7684c_by_3) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    if (ARG(2) != 0) { ARG(1) = 0x1F; f_0887684C(c); }
    else { ARG(1) = 0x18; f_0887684C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x0886469C; otherwise
   0x08861848 (0x20 frame). */
SFA_FUNC(08945680, landed_owner_543_469c_d) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *W(ARG(0) + 92);
        ARG(2) = 5;
        *B(ARG(1) + 543) = 5;
        f_0886469C(c);
    } else {
        f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, other): placed at the other's (+18, +22); with its +3 set, 12 back and 6 down from there. */
SFA_FUNC(0894CFA0, obj_at_other) {
    ARG(2) = (uint32_t)S16(ARG(1) + 18);
    ARG(3) = *B(ARG(0) + 3);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 22);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    if (ARG(3) == 0) return;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) -= 12;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 6;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

/* (obj): its +82 count one down; at zero its +5 goes one up and the count restarts at 16. */
SFA_FUNC(08979A50, count_82_then_up_5) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 0x10;
}

SFA_FUNC(0897CD74, landed7_face_4740_c) { landed7_face(c, f_08864740, 0x0897CD98u, 0x0897CDACu); }

SFA_FUNC(0897D54C, landed7_face_469c_d) { landed7_face(c, f_0886469C, 0x0897D570u, 0x0897D584u); }

SFA_FUNC(0897D960, landed7_face_469c_e) { landed7_face(c, f_0886469C, 0x0897D984u, 0x0897D998u); }

SFA_FUNC(0897DDA4, landed7_face_469c_f) { landed7_face(c, f_0886469C, 0x0897DDC8u, 0x0897DDDCu); }

SFA_FUNC(0897FFB0, landed7_face_469c_g) { landed7_face(c, f_0886469C, 0x0897FFD4u, 0x0897FFE8u); }

/* (fighter): its +7 one up, then 0x088616EC (fighter, 0x1B), 0x0886DB2C and 0x08861848 (0x20 frame,
   s0). */
SFA_FUNC(0897CBBC, step_up_616ec_db2c_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x1B;
    f_088616EC(c);
    ARG(0) = c->r[16]; f_0886DB2C(c);
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +7, +197, +696 and +573 cleared, +196 = 3, +543 = 5, then 0x0886163C (fighter, 16)
   (0x20 frame). */
SFA_FUNC(0897EDA0, restart_3_then_6163c_10) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 3;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 696) = 0;
    ARG(1) = 5;
    *B(ARG(0) + 573) = 0;
    *B(ARG(0) + 543) = 5;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x10;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +82 count one down; at zero its +0 and step are 1 and +5..+7 cleared (a1 left 1). */
SFA_FUNC(08980794, count_82_then_restart_b) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    int left = ARG(1) != 0;
    if (left) return;
    *B(ARG(0)) = 1;
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
}

/* (obj): with bit 7 of its +75 (landed), its steps become (3, 0, 0, 0); then 0x088768F0 (0x20
   frame). */
SFA_FUNC(08980844, landed7_steps_3_then_768f0) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80u;
    *W(c->r[29] + 16) = c->r[31];
    int landed = ARG(1) != 0;
    ARG(1) = 3;
    if (landed) {
        *B(ARG(0) + 4) = 3;
        *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    }
    f_088768F0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08821424 when the bytes at 0x08E75930 and 0x08E75952 add up odd (0x20 frame). */
SFA_FUNC(089826D0, end_if_5930_odd_b) {
    c->r[29] -= 0x20;
    ARG(2) = *B(0x08E75910u + 32);
    ARG(1) = (ARG(2) + (uint32_t)S8(0x08E75910u + 66)) & 1;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_08821424(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0898CF04, by_62004_i) { by_62004_then(c, f_0886469C, 0x0898CF18u); }

/* (obj): its +83 count one down; at zero its +108 turns round and the count restarts at 0x20 (a1
   left at obj + 0x52). */
SFA_FUNC(0898D548, obj_bob_83) {
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = *B(ARG(1) + 1) - 1u;
    *B(ARG(1) + 1) = (uint8_t)ARG(2);
    ARG(2) &= 0xFF;
    if (ARG(2) != 0) return;
    ARG(2) = 0u - *W(ARG(0) + 108);
    *W(ARG(0) + 108) = ARG(2);
    *B(ARG(1) + 1) = 0x20;
}

SFA_FUNC(089A8684, fighter_692_from_e93c) { fighter_692_from_s8(c, 0x08A9E93Cu, 0x089A8698u); }

/* (fighter): with its +77 set, it and +123 are cleared and +7 goes one up; then 0x08861848 (0x20
   frame). */
SFA_FUNC(089A13A4, done_77_step_up_clear_123) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 7);
        *B(ARG(0) + 77) = 0;
        ARG(1) += 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 123) = 0;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +573 = 2, then the handler its +692 picks from the table at 0x08A9E920 (0x20 frame). */
SFA_FUNC(089A8648, mark_573_then_step_e920) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 692);
    *B(ARG(0) + 573) = 2;
    ARG(2) = 0x08A9E920u;
    ARG(1) = *W((ARG(1) << 2) + 0x08A9E920u);
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): its +7 one up, +820 and +82 = 60, +11 takes +697, then 0x0886163C (fighter, 0) (0x20
   frame). */
SFA_FUNC(089A88DC, step_up_820_60_then_6163c) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 0x3C;
    ARG(1) = (uint32_t)S8(ARG(0) + 697);
    *W(ARG(0) + 820) = 0x3C;
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0;
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 twice when its +373 is clear and its +760 has any bit (0x20 frame, s0). */
SFA_FUNC(089B2A9C, go_twice_on_760_b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *H(c->r[16] + 760);
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; f_08861848(c);
            ARG(0) = c->r[16]; f_08861848(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +40, or else +44, cleared where it holds the object, then 0x0882324C
   (0x20 frame). */
SFA_FUNC(089B7AD4, owner_forget_40_or_44) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *W(ARG(1) + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == ARG(0)) *W(ARG(1) + 40) = 0;
    else {
        ARG(2) = *W(ARG(1) + 44);
        if (ARG(2) == ARG(0)) *W(ARG(1) + 44) = 0;
    }
    f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +44, or else +48, cleared where it holds the object, then 0x0882324C
   (0x20 frame). */
SFA_FUNC(089C4BC4, owner_forget_44_or_48) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *W(ARG(1) + 44);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == ARG(0)) *W(ARG(1) + 44) = 0;
    else {
        ARG(2) = *W(ARG(1) + 48);
        if (ARG(2) == ARG(0)) *W(ARG(1) + 48) = 0;
    }
    f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its owner's (+88) +40 cleared where it holds the object; otherwise the owner's +48 when it
   does, and when it does not, the +48 of whatever the owner's +48 points at (as the original has
   it); then 0x0882324C (0x20 frame). */
SFA_FUNC(089CCCD8, owner_forget_40_or_48) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *W(ARG(1) + 40);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == ARG(0)) *W(ARG(1) + 40) = 0;
    else {
        ARG(2) = *W(ARG(1) + 48);
        if (ARG(2) != ARG(0)) *W(ARG(2) + 48) = 0;
        else *W(ARG(1) + 48) = 0;
    }
    f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0887E520, request_e7ac_26c4) { request_e7ac(c, 0x08B026C4u, 13, 0x0887E554u); }

/* (obj, rec): the rec's +44 (when the object's +10 is set) or +48 cleared where it holds the
   object, then 0x0882324C (0x20 frame). */
SFA_FUNC(088F1A8C, forget_44_or_48_by_10) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 10);
    *W(c->r[29] + 16) = c->r[31];
    uint32_t at = ARG(2) != 0 ? 44 : 48;
    ARG(2) = *W(ARG(1) + at);
    if (ARG(2) == ARG(0)) *W(ARG(1) + at) = 0;
    f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): step 1, +72 = 1, then 0x0882196C on (obj, the word its +3 picks at 0x08A43F8C) (0x20
   frame). */
SFA_FUNC(088F5CC4, step_1_then_1196c_3f8c) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 3);
    *B(ARG(0) + 4) = 1;
    ARG(1) = ARG(2) << 2;
    ARG(2) = 0x08A43F8Cu;
    ARG(3) = 1;
    *B(ARG(0) + 72) = 1;
    ARG(1) = ARG(1) + 0x08A43F8Cu;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1));
    f_0882196C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(088FAE60, landed_4740_or_db2c_go_a) { landed_4740_or_db2c_go(c, 0x088FAE80u, 0x088FAE90u); }

SFA_FUNC(088FB458, landed_4740_or_db2c_go_b) { landed_4740_or_db2c_go(c, 0x088FB478u, 0x088FB488u); }

/* (fighter): its +7 one up, +82 = 10, it faces the way its +96 runs (when it runs), then
   0x088616EC (fighter, 6) (0x20 frame). */
SFA_FUNC(088FB984, step_up_face_speed_then_616ec) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = 10;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 10;
    if (ARG(1) != 0) {
        ARG(1) = (int32_t)ARG(1) < 0;
        *B(ARG(0) + 11) = (uint8_t)ARG(1);
    }
    ARG(1) = 6;
    f_088616EC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(0891C120, by_62004_c614_c) { by_62004_c614(c, 0x0891C134u); }

/* (obj): moved on both axes, then each speed grows by its acceleration (+96 by +104, +100 by +108). */
SFA_FUNC(08913C14, obj_move_xy_accel_b) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 96);
    ARG(3) = *W(o + 20);
    ARG(1) = *W(o + 16) + ARG(2);
    c->r[8] = *W(o + 100);
    *W(o + 16) = ARG(1);
    ARG(1) = *W(o + 104);
    ARG(3) += c->r[8];
    c->r[9] = *W(o + 108);
    *W(o + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    *W(o + 96) = ARG(1);
    ARG(1) = c->r[8] + c->r[9];
    *W(o + 100) = ARG(1);
}

/* (fighter): landed (+75 below zero), its owner's (+92) +543 = 5 and 0x0886469C; then 0x08861848
   either way (0x20 frame, s0). */
SFA_FUNC(089457C0, landed_owner_543_469c_then_go) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *W(c->r[16] + 92);
        ARG(1) = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = c->r[16]; f_0886469C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): landed (+75 below zero), its step becomes 2; otherwise 0x088219B0 and 0x088215C4 (0x20
   frame, s0). */
SFA_FUNC(089484E0, landed_step_2_or_b0_c4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; }
    else {
        f_088219B0(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08966328, forget_44_or_48_by_10_b) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 10);
    *W(c->r[29] + 16) = c->r[31];
    uint32_t at = ARG(2) != 0 ? 44 : 48;
    ARG(2) = *W(ARG(1) + at);
    if (ARG(2) == ARG(0)) *W(ARG(1) + at) = 0;
    f_0882324C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848, then the handler its +194 picks from the table at 0x08A926D0 (0x20 frame,
   s0). */
SFA_FUNC(0897DF64, go_then_step_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 2) + 0x08A926D0u;
    ARG(1) = *W(ARG(0));
    ARG(0) = c->r[16];
    rt_call_indirect(c, ARG(1));
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +197 one up, then 0x0886163C (fighter, 0); or, with its +696 set, +197 = 2 and
   0x0886163C (fighter, 1) (0x20 frame). */
SFA_FUNC(0897E818, up_197_then_6163c_by_696_b) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 197) + 1u;
    ARG(3) = (uint32_t)S8(ARG(0) + 696);
    ARG(1) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 197) = (uint8_t)ARG(2);
    if (ARG(3) != 0) {
        *B(ARG(0) + 197) = 2;
        ARG(1) = 1;
    }
    f_0886163C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): when 0x08862004 answers yes, +11 takes +697 and 0x0886469C; otherwise 0x08861848 (0x20
   frame, s0). */
SFA_FUNC(08980454, by_62004_face_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088219B0, its +5 one up when its +77 is set, then 0x088215C4 (0x20 frame, s0). */
SFA_FUNC(08981FE8, b0_up_5_if_77_then_215c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08982694, obj_move_xy_accel_d) { move_xy_then_accel(c); }

SFA_FUNC(08999D18, obj_move_xy_accel_f) { move_xy_accel_each(c); }

/* (obj): when its +10 matches its owner's (+88), its +5 one up, +74 = 1 and 0x088219B0 (0x20 frame). */
SFA_FUNC(0898294C, up_5_if_10_matches_owner) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *B(ARG(0) + 10);
    ARG(1) = *B(ARG(1) + 10);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == ARG(1)) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *B(ARG(0) + 74) = 1;
        f_088219B0(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its two followers (+0x70, +0x74) put at its +18 (the second at its +22 too), where they
   exist. */
SFA_FUNC(0898D50C, followers_to_obj) {
    gaddr o = ARG(0);
    ARG(2) = *W(o + 0x70);
    ARG(1) = *W(o + 0x74);
    if (ARG(2) != 0) {
        ARG(3) = (uint32_t)S16(o + 18);
        *H(ARG(2) + 18) = (uint16_t)ARG(3);
    }
    if (ARG(1) == 0) return;
    ARG(2) = (uint32_t)S16(o + 18);
    *H(ARG(1) + 18) = (uint16_t)ARG(2);
    ARG(0) = (uint32_t)S16(o + 22);
    *H(ARG(1) + 22) = (uint16_t)ARG(0);
}

/* (fighter): unless its +77 is set, its +7 one up, +237 cleared and +573 = 4; then 0x08861848 (0x20
   frame). */
SFA_FUNC(089A1364, step_up_573_unless_77) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 4;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 237) = 0;
        *B(ARG(0) + 573) = 4;
    }
    f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

SFA_FUNC(089A1FD4, obj_move_xy_accel_g) { move_xy_accel_each(c); }

/* (obj): its step one up when landed (+75 below zero), then 0x088219B0 and 0x08821424 (0x20 frame,
   s0). */
SFA_FUNC(089A24EC, landed_next_step_b0_end) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3EC0, then with its +77 set, +828 takes it and +7 goes one up (0x20 frame, s0). */
SFA_FUNC(089B4348, d3ec0_then_note_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *W(c->r[16] + 828) = ARG(0);
        ARG(0) = c->r[5] + 1u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(089DBD5C, up_5_mark_78_2_c) { up_5_mark_78_unless_below_120(c, 2); }



void f_0880ABD4(Cpu *c);
void f_08821424(Cpu *c);
void f_088214E8(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08821F9C(Cpu *c);
void f_0882324C(Cpu *c);
void f_08847FE4(Cpu *c);
void f_08848050(Cpu *c);
void f_0884E518(Cpu *c);
void f_0884E5A0(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_08876998(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D31AC(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +20 moved by +100, +100 sped by +108; step 5 when that is below zero; then 0x08861848 (0x20 frame). */
static void fall_then_5(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    *W(ARG(0) + 20) = ARG(1) + ARG(2);
    ARG(1) = ARG(2) + ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = ARG(1);
    if ((int32_t)ARG(1) < 0) { ARG(1) = 5; *B(ARG(0) + 7) = 5; }
    c->r[31] = back; f_08861848(c);
    frame_out(c);
}

/* (obj, owner): +9 = 1, placed at its owner's (+92) x and 0x40 below its y, then 0x0882196C (obj,
 * the word at `pic`) (0x20 frame). */
static void place_on_owner(Cpu *c, uint32_t pic, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(1) + 92);
    ARG(2) = 1;
    *B(ARG(0) + 9) = 1;
    ARG(2) = (uint32_t)S16(ARG(1) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 22) + 0x40;
    ARG(2) = 0x08A90000u;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(pic);
    c->r[31] = back; f_0882196C(c);
    frame_out(c);
}

/* (obj): when +75 is below zero, its step one up; else 0x088219B0 and 0x088215C4 (0x20 frame). */
static void step_by_75_or_two(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; c->r[31] = back; f_088219B0(c);
        ARG(0) = c->r[16]; c->r[31] = back + 8; f_088215C4(c);
    }
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; when below zero, step 2 with +5..+7 cleared; then 0x088215C4 (0x20 frame). */
static void count_82_then_step_2_c4(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = 2;
        *B(ARG(0) + 4) = 2;
        *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    }
    c->r[31] = back; f_088215C4(c);
    frame_out(c);
}

/* As 0x088F124C (landing when 0x08862004 says so). */
static void land_if_62004_at(Cpu *c, uint32_t b0, uint32_t b_else, uint32_t b_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b0; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16];
        c->r[31] = b_land; f_0886469C(c);
    } else {
        ARG(0) = c->r[16];
        c->r[31] = b_else; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): when bit 7 of its +75 is set, 0x0886A530 then 0x0886469C; else 0x08861848 (0x20 frame). */
static void a530_469c_by_75_high(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = ARG(1) & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b1; f_0886A530(c);
        ARG(0) = c->r[16]; c->r[31] = b1 + 8; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (fighter): its count at +82, if running, one down; when it runs out, its bit (1 << +337) set in the
 * round's byte at 0x092E1233. Two more copies of 0x08932ED4. */
static void count_82_mark(Cpu *c) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    int idle = ARG(1) == 0;
    ARG(1) -= 1;
    if (idle) return;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(1) != 0) return;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    ARG(0) = 1u << (ARG(0) & 31);
    ARG(2) = (uint32_t)S8(0x092E1228u + 11);
    ARG(0) |= ARG(2);
    *B(0x092E1228u + 11) = (uint8_t)ARG(0);
}

/* The end of a routine with the object in s0 (0x20 frame): by a0, 3 runs 0x08847FE4 and 4 runs
 * 0x08848050 on it; then 0x088215C4 on it when its +1 is set. */
SFA_FUNC(08847E2C, tail_by_3_or_4) {
    c->r[5] = 3;
    if (ARG(0) == c->r[5]) {
        c->r[5] = 4;
        ARG(0) = c->r[16]; f_08847FE4(c);
        ARG(0) = *B(c->r[16] + 1);
    } else {
        c->r[5] = 4;
        if (ARG(0) != c->r[5]) ARG(0) = *B(c->r[16] + 1);
        else {
            ARG(0) = c->r[16]; f_08848050(c);
            ARG(0) = *B(c->r[16] + 1);
        }
    }
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088215C4(c); }
    frame_s0_out(c);
}

/* The end of a routine with the object in s0 (0x20 frame): its count at +74 one down, or when it is
 * out, 0x0884E518 when 0x0884E5A0 says so; then 0x088214E8 (s0, 0x20). */
SFA_FUNC(0884E494, tail_count_74) {
    ARG(0) = (uint32_t)S8(c->r[16] + 74);
    int running = ARG(0) != 0;
    ARG(0) -= 1;
    if (running) *B(c->r[16] + 74) = (uint8_t)ARG(0);
    else {
        ARG(0) = c->r[16]; f_0884E5A0(c);
        ARG(0) = c->r[16];
        if (c->r[2] != 0) { f_0884E518(c); }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0x20;
    f_088214E8(c);
    frame_s0_out(c);
}

SFA_FUNC(088F462C, fall_then_5_a) { fall_then_5(c, 0x088F4664u); }

/* (fighter): its count at +82 one down; when out, +7 one up (and nothing called), else 0x08861848 (0x20 frame). */
SFA_FUNC(088FFD30, count_82_or_61848) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        frame_out(c);
        return;
    }
    f_08861848(c);
    frame_out(c);
}

/* (fighter): when its +77 is below zero, +7 one up and 0x0886B144 (fighter, 0x58); then 0x08861848 (0x20 frame). */
SFA_FUNC(088FFB58, if_77_negative_up_58) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x58;
        f_0886B144(c);
    }
    ARG(0) = c->r[16];
    f_08861848(c);
    frame_s0_out(c);
}

/* (obj): its count at +82 one down; while it is not below zero, 0x08821424; else step 2 (0x20 frame). */
SFA_FUNC(08913648, count_82_or_step_2) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { f_08821424(c); frame_out(c); return; }
    ARG(1) = 2;
    *B(ARG(0) + 4) = 2;
    frame_out(c);
}

/* (obj): its count at +82 one down; when it runs out, +5 one up and the speeds set (+100 0x10000,
 * +108 -0x2000). */
SFA_FUNC(089336B0, count_82_then_rise) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(1) != 0) return;
    ARG(1) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    *W(ARG(0) + 100) = 0x10000;
    *W(ARG(0) + 108) = 0xFFFFE000u;
}

/* (obj): moved: x (+18) by the low half of +96 (the other way when facing, +11) and y (+22) by +100. */
SFA_FUNC(08948328, obj_move_halves) {
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1);
    if (ARG(2) != 0) ARG(1) = (uint32_t)(int32_t)(int16_t)(0 - ARG(1));
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) += ARG(2);
    ARG(2) = *W(ARG(0) + 100);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

/* (fighter): 0x08861848, then when its +75 is set: step 2 at +7, +77 cleared and turned round (+11) (0x20 frame). */
SFA_FUNC(08980050, f61848_then_turn_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int clear = ARG(0) == 0;
    ARG(0) = 2;
    if (!clear) {
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 7) = 2;
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): its +128 = the word for its +112 in the list for its +346 (table at 0x08A92868), then
 * 0x08876998 (0x20 frame). */
SFA_FUNC(089808B8, fighter_128_from_lists) {
    c->r[29] -= 0x20;
    ARG(3) = 0x08A92868u;
    ARG(2) = (uint32_t)S16(ARG(0) + 112) << 2;
    ARG(1) = *W(((uint32_t)S8(ARG(0) + 346) << 2) + ARG(3));
    ARG(1) = *W(ARG(1) + ARG(2));
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 128) = ARG(1);
    f_08876998(c);
    frame_out(c);
}

/* (obj): when its +77 is set, +77 cleared and 0x0887C408 (its owner (+88), the owner's +337, 0x222);
 * then 0x088219B0 and 0x088215C4 (0x20 frame). */
SFA_FUNC(08982098, if_77_c408_222) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[5] != 0) {
        *B(c->r[16] + 77) = 0;
        c->r[5] = (uint32_t)S8(ARG(0) + 337);
        c->r[6] = 0x222;
        f_0887C408(c);
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj): x (+16) moved by +96 (by its complement when not facing, +11; the amount kept in the word at
 * 0x08B04000), and +96 sped by +104. */
SFA_FUNC(08982394, obj_move_x_by_facing) {
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = 0x08B00000u;
    *W(0x08B04000u) = ARG(1);
    ARG(3) = *B(ARG(0) + 11);
    if (ARG(3) == 0) {
        ARG(1) = ~ARG(1);
        *W(0x08B04000u) = ARG(1);
    }
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    ARG(1) = ARG(2) + ARG(1);
    ARG(2) = *W(ARG(0) + 104);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    *W(ARG(0) + 96) = ARG(1);
}

SFA_FUNC(08993408, place_on_owner_a) { place_on_owner(c, 0x08A95D64u, 0x08993440u); }

SFA_FUNC(0899344C, place_on_owner_b) { place_on_owner(c, 0x08A95D68u, 0x08993484u); }

SFA_FUNC(089996CC, place_on_owner_c) { place_on_owner(c, 0x08A96FA4u, 0x08999704u); }

SFA_FUNC(08999710, place_on_owner_d) { place_on_owner(c, 0x08A96FA8u, 0x08999748u); }

SFA_FUNC(089937D0, step_by_75_or_two_a) { step_by_75_or_two(c, 0x08993800u); }

SFA_FUNC(08999AEC, step_by_75_or_two_b) { step_by_75_or_two(c, 0x08999B1Cu); }

/* (fighter): as 0x089808B8, with the table at 0x08A98C54. */
SFA_FUNC(0899A324, fighter_128_from_lists_b) {
    c->r[29] -= 0x20;
    ARG(3) = 0x08A98C54u;
    ARG(2) = (uint32_t)S16(ARG(0) + 112) << 2;
    ARG(1) = *W(((uint32_t)S8(ARG(0) + 346) << 2) + ARG(3));
    ARG(1) = *W(ARG(1) + ARG(2));
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 128) = ARG(1);
    f_08876998(c);
    frame_out(c);
}

/* (fighter): as 0x088F6568 (the steps restarted at 1 by +75). */
SFA_FUNC(089A9978, restart_by_75_e) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)ARG(1) >= 0;
    ARG(1) = 1;
    if (ahead) { f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out(c);
}

/* As 0x08959254: 0x08861848, then unless +77 is set, +7 one up and +73 = 1. */
SFA_FUNC(089B15A8, f61848_then_unless_77_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
    }
    frame_s0_out(c);
}

/* As 0x0895B96C. */
SFA_FUNC(089B3CB0, rec_slot_let_go_b) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 88);
    uint32_t slot = ARG(2) != 0 ? 44 : 40;
    ARG(2) = *W(ARG(1) + slot);
    if (ARG(2) == ARG(1)) *W(ARG(1) + slot) = 0;
    f_0882324C(c);
    frame_out(c);
}

/* (fighter): 0x088D3EC0; 0x088D31AC when its +77 is set; then 0x0886469C when +75 is below zero (0x20 frame). */
SFA_FUNC(089BB608, d3ec0_31ac_then_469c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088D31AC(c); }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    frame_s0_out(c);
}

/* (obj): its count at +18 one down; when below zero, step 7 when +146 is set, else the next step (+6 cleared). */
SFA_FUNC(088D1960, count_18_then_step) {
    ARG(1) = (uint32_t)S16(ARG(0) + 18) - 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 146);
    int set = ARG(1) != 0;
    ARG(1) = 7;
    if (set) { *H(ARG(0) + 4) = 7; return; }
    ARG(1) = *H(ARG(0) + 4) + 1u;
    *H(ARG(0) + 6) = 0;
    *H(ARG(0) + 4) = (uint16_t)ARG(1);
}

/* (obj, rec): unless the obj's +93 is set, the rec's +84 cleared, the obj's next step with +18 = 0xB4,
 * then 0x08821F9C (step, obj) and 0x0880ABD4 (0x10 frame). */
SFA_FUNC(088D1C6C, next_b4_then_1f9c_abd4) {
    c->r[29] -= 0x10;
    c->r[6] = ARG(1);
    c->r[7] = (uint32_t)S8(ARG(0) + 93);
    c->r[5] = ARG(0);
    *W(c->r[29]) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        *B(ARG(0) + 84) = 0;
        ARG(0) = *H(c->r[5] + 4) + 1u;
        c->r[6] = 0xB4;
        *H(c->r[5] + 4) = (uint16_t)ARG(0);
        *H(c->r[5] + 18) = 0xB4;
        f_08821F9C(c);
        f_0880ABD4(c);
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (fighter): when +75 is below zero, +696 and +73 cleared and 0x0886469C; else 0x0886DB2C then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(088FB010, land_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        *B(c->r[16] + 696) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out(c);
}

SFA_FUNC(08913F50, count_82_step_2_c4_a) { count_82_then_step_2_c4(c, 0x08913F8Cu); }

SFA_FUNC(0891405C, count_82_step_2_c4_b) { count_82_then_step_2_c4(c, 0x08914098u); }

/* (obj): x (+16) moved by +96 its way (+11), +96 sped by +104; whether that is now below zero. */
SFA_FUNC(08929154, obj_move_x_way) {
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = *W(ARG(0) + 16);
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 104);
    c->r[2] = ARG(1) + ARG(2);
    *W(ARG(0) + 96) = c->r[2];
    c->r[2] = (int32_t)c->r[2] < 0;
}

/* (fighter): +7 one up, +696 cleared, +262 = 1, its count at +254 one down unless +80 is set, then
 * 0x088616EC (fighter, 0x2E) (0x20 frame). */
SFA_FUNC(08937EDC, up_count_254_then_16ec) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 696) = 0;
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    ARG(2) = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    ARG(1) = 0x2E;
    f_088616EC(c);
    frame_out(c);
}

/* (obj): whether its owner's (+88) owner (+92) is at step 1 with +5 1 or 3. */
SFA_FUNC(089425C8, owner_step_1_1_or_3) {
    ARG(0) = *W(ARG(0) + 88);
    c->r[2] = 1;
    ARG(1) = *W(ARG(0) + 92);
    ARG(0) = *B(ARG(1) + 4);
    if (ARG(0) == c->r[2]) {
        ARG(2) = *B(ARG(1) + 5);
        if (ARG(2) == c->r[2]) return;
    }
    if (ARG(0) != c->r[2]) { c->r[2] = 0; return; }
    ARG(0) = *B(ARG(1) + 5);
    ARG(1) = 3;
    if (ARG(0) == ARG(1)) return;
    c->r[2] = 0;
}

SFA_FUNC(089642AC, a530_469c_by_75_a) { a530_469c_by_75_high(c, 0x089642D4u, 0x089642ECu); }

/* (fighter): when bit 7 of its +75 is set, +7 one up and +82 = 0x1F (nothing called); else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0897D590, up_82_1f_by_75_high) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { f_08861848(c); frame_out(c); return; }
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = 0x1F;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 0x1F;
    frame_out(c);
}

/* (fighter): on its floor (y +20 from +132, x +16 to a whole pixel), +73 cleared and still (speeds
 * cleared), then 0x0887C614 (0x20 frame). */
SFA_FUNC(0897E384, land_still_then_c614) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 132) << 16;
    ARG(2) = *W(ARG(0) + 16);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = 0xFFFF0000u;
    *B(ARG(0) + 73) = 0;
    ARG(1) = ARG(2) & 0xFFFF0000u;
    *W(ARG(0) + 16) = ARG(1);
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 108) = 0;
    f_0887C614(c);
    frame_out(c);
}

/* (obj): +72 cleared, moved (x +18 by +96, y +22 by +100), then 0x0882196C (obj, the word at 0x08A90F98) (0x20 frame). */
SFA_FUNC(08980EE0, move_then_picture_0f98) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = *W(ARG(0) + 96);
    *B(ARG(0) + 72) = 0;
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) += ARG(2);
    ARG(2) = *W(ARG(0) + 100);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A90F98u);
    f_0882196C(c);
    frame_out(c);
}

/* (fighter): its x speed and acceleration (+96, +104) set by facing (+11): 0x38000 / -0x1800, or
 * -0x38000 / 0x1800; +0x334 cleared. */
SFA_FUNC(089A0E3C, fighter_push_by_facing) {
    ARG(1) = *B(ARG(0) + 11);
    if (ARG(1) != 0) { ARG(1) = 0x38000; ARG(2) = 0xFFFFE800u; }
    else { ARG(1) = 0xFFFC8000u; ARG(2) = 0x1800; }
    *W(ARG(0) + 96) = ARG(1);
    *W(ARG(0) + 104) = ARG(2);
    ARG(0) += 0x334;
    *H(ARG(0)) = 0;
}

SFA_FUNC(089A1D2C, land_if_62004_f) { land_if_62004_at(c, 0x089A1D40u, 0x089A1D50u, 0x089A1D6Cu); }

SFA_FUNC(089A8944, count_82_mark_d) { count_82_mark(c); }



void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822F54(Cpu *c);
void f_0882324C(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887CB3C(Cpu *c);
void f_0887D348(Cpu *c);
void f_0893B460(Cpu *c);

static void frame_out_tails444(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails444(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): its count at +82 one down; when below zero, +6 = 3, +10 = 0xFF, +82 = 14, +0x339 = 2 and +78 cleared. */
static void count_82_then_6_3_leaf(Cpu *c) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    int running = (int32_t)ARG(1) >= 0;
    if (running) return;
    ARG(2) = 0xFF;
    *B(ARG(0) + 6) = 3;
    *B(ARG(0) + 10) = 0xFF;
    *H(ARG(0) + 82) = 0xE;
    ARG(2) = ARG(0) + 0x334;
    *B(ARG(2) + 5) = 2;
    *B(ARG(0) + 78) = 0;
}

/* (fighter): +262 = 1, step 1, 0x0886CA2C (fighter, 3), 0x08837098, +644 = 2, then 0x088616EC
 * (fighter, 0x1C) (0x20 frame). */
static void step_1_ca2c_3_644_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 3;
    c->r[31] = b; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = b + 8; f_08837098(c);
    ARG(0) = 2;
    *B(c->r[16] + 644) = 2;
    ARG(0) = c->r[16]; ARG(1) = 0x1C; c->r[31] = b + 0x1C; f_088616EC(c);
    frame_s0_out_tails444(c);
}

/* (fighter): step 2 when 0x0886AE04 (fighter, 0x5C) says so, else step 1 and 0x088616EC (fighter, 3) (0x20 frame). */
static void ae04_step_2_or_1_at(Cpu *c, uint32_t b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0x5C;
    c->r[31] = b; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) *B(c->r[16] + 7) = 2;
    else {
        ARG(0) = 1;
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; ARG(1) = 3; c->r[31] = b + 0x1C; f_088616EC(c);
    }
    frame_s0_out_tails444(c);
}

/* (obj, rec): unless the rec's +2 is below the obj's +120, 0x088219B0 and 0x088215C4 (0x20 frame). */
SFA_FUNC(089CD914, unless_below_120_two) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    frame_s0_out_tails444(c);
}

/* (obj): y (+20) moved by +100; the two scroll records' x (0x092E8814, 0x0951F95C) moved by +96. */
SFA_FUNC(089DB9D8, scroll_with_obj) {
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 96);
    *W(ARG(0) + 20) = ARG(1) + ARG(2);
    ARG(2) = *W(0x092E8814u) + ARG(3);
    *W(0x092E8814u) = ARG(2);
    ARG(2) = *W(0x0951F95Cu);
    ARG(0) = *W(ARG(0) + 96);
    ARG(0) = ARG(2) + ARG(0);
    *W(0x0951F95Cu) = ARG(0);
}

/* (fighter): when 0x0887CB3C says so, its partner's (+600) +656 = 4 and 0x0887D348 (fighter, partner,
 * 0x01000800) (0x20 frame). */
SFA_FUNC(0887CDD0, cb3c_then_d348) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 600);
    f_0887CB3C(c);
    int no = c->r[2] == 0;
    ARG(0) = 4;
    if (!no) {
        *B(c->r[17] + 656) = 4;
        c->r[6] = 0x01000800u;
        ARG(0) = c->r[16];
        c->r[5] = c->r[17];
        f_0887D348(c);
    }
    tail_s0_s1(c);
}

/* (obj): its count at +0x52 (a byte) one down; when below zero, +5 one up and the count back to 7;
 * then 0x088219B0 (0x20 frame). */
SFA_FUNC(0887F5E8, count_52_up_7) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(2) &= 0x80;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(2) = *B(ARG(0) + 5) + 1u;
        ARG(3) = 7;
        *B(ARG(0) + 5) = (uint8_t)ARG(2);
        *B(ARG(1)) = 7;
    }
    f_088219B0(c);
    frame_out_tails444(c);
}

/* (fighter): +262 = 1, step 1, +644 = 2, +20 cleared, +73 = 1, x speed (+96) 0x40000 its way (+11),
 * then 0x088616EC (fighter, 0x2D) (0x20 frame). */
SFA_FUNC(088F4AF4, dash_40000) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 262) = 1;
    ARG(2) = 2;
    *B(ARG(0) + 7) = 1;
    *B(ARG(0) + 644) = 2;
    *H(ARG(0) + 20) = 0;
    *B(ARG(0) + 73) = 1;
    ARG(2) = *B(ARG(0) + 11);
    ARG(1) = 0xFFFC0000u;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) ARG(1) = 0x40000;
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = 0x2D;
    f_088616EC(c);
    frame_out_tails444(c);
}

SFA_FUNC(088F8B68, step_1_ca2c_3_644) { step_1_ca2c_3_644_at(c, 0x088F8B90u); }

SFA_FUNC(088FB8F0, ae04_step_2_or_1) { ae04_step_2_or_1_at(c, 0x088FB908u); }

/* (obj, rec): the obj let go of in the rec's four slots (+40..+52), then 0x0882324C (0x20 frame). */
SFA_FUNC(089051A4, let_go_of_four_slots) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    for (int o = 40; o <= 52; o += 4) {
        ARG(2) = *W(ARG(1) + o);
        if (ARG(2) == ARG(0)) *W(ARG(1) + o) = 0;
    }
    f_0882324C(c);
    frame_out_tails444(c);
}

/* (obj): placed on its owner (+88: x +18, y +22); its step one up when +75 is below zero; then 0x088219B0 (0x20 frame). */
SFA_FUNC(0891E6D0, on_owner_step_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0);
    ARG(0) = *W(ARG(1) + 88);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(3) = (uint32_t)S8(ARG(1) + 75);
    *H(ARG(1) + 18) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(0) = ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(1) + 22) = (uint16_t)ARG(2);
    if ((int32_t)ARG(3) < 0) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
    }
    f_088219B0(c);
    frame_out_tails444(c);
}

/* (a, b, c, d): 1 when the +237 of a, b and c and the round's +78 add up to something (as a byte) and
 * d's +237 is clear; else 0. */
SFA_FUNC(08924070, four_237_check) {
    ARG(0) = (uint32_t)S8(ARG(0) + 237);
    ARG(1) = (uint32_t)S8(ARG(1) + 237);
    ARG(2) = (uint32_t)S8(ARG(2) + 237);
    ARG(0) += ARG(1);
    ARG(1) = (uint32_t)S8(0x092E1228u + 78);
    ARG(0) = ARG(0) + ARG(2) + ARG(1);
    ARG(0) = (uint32_t)(int32_t)(int8_t)ARG(0);
    if (ARG(0) == 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S8(ARG(3) + 237);
    c->r[2] = ARG(0) != 0 ? 0 : 1;
}

/* (obj): +14 from its owner (+88), thrown up (speeds 0, 0x60000, 0, -0xA000), then 0x0882196C (obj,
 * the word at 0x08A6F198) (0x20 frame). */
SFA_FUNC(0893ABE8, thrown_up_picture) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(1) = *B(ARG(1) + 14);
    *W(ARG(0) + 104) = 0;
    *B(ARG(0) + 14) = (uint8_t)ARG(1);
    ARG(2) = 0x60000;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 100) = 0x60000;
    ARG(1) = 0xFFFF6000u;
    *W(ARG(0) + 108) = 0xFFFF6000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A6F198u);
    f_0882196C(c);
    frame_out_tails444(c);
}

/* (obj): when its owner's (+88) +75 is below zero, +5 one up, +78 two up and 0x0893B460; else
 * 0x088219B0 (0x20 frame). */
SFA_FUNC(0893AF50, by_owner_75_b460) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(1) = (uint32_t)S8(ARG(1) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) >= 0) { f_088219B0(c); frame_out_tails444(c); return; }
    ARG(1) = *B(ARG(0) + 5) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    *B(ARG(0) + 5) = (uint8_t)ARG(1);
    ARG(1) = ARG(2) + 2;
    *B(ARG(0) + 78) = (uint8_t)ARG(1);
    f_0893B460(c);
    frame_out_tails444(c);
}

/* (fighter): when +75 is below zero, its owner's (+92) +543 = 5, it turns round (+11) and 0x08864740;
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(08945A1C, turn_4740_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int ahead = (int32_t)ARG(1) >= 0;
    ARG(1) = ARG(0);
    if (ahead) { f_08861848(c); frame_out_tails444(c); return; }
    ARG(0) = *W(ARG(1) + 92);
    ARG(2) = 5;
    *B(ARG(0) + 543) = 5;
    ARG(2) = *B(ARG(1) + 11) ^ 1u;
    ARG(0) = ARG(1);
    *B(ARG(1) + 11) = (uint8_t)ARG(2);
    f_08864740(c);
    frame_out_tails444(c);
}

/* (obj): when +75 is below zero, its count at +82 one down and +5 = 4 when that is below zero; then
 * 0x088219B0 and 0x088215C4 (0x20 frame). */
SFA_FUNC(08948620, count_82_by_75_then_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        int running = (int32_t)ARG(0) >= 0;
        ARG(0) = 4;
        if (!running) *B(c->r[16] + 5) = 4;
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails444(c);
}

/* (fighter): 0x08861848, then when +77 is set, +196 one up, +77 cleared and turned round (+11) (0x20 frame). */
SFA_FUNC(0897FACC, f61848_if_77_196_turn) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails444(c);
}

/* (obj): when bit 7 of its +75 is set, 0x088219B0 and 0x08821424; else its step one up (0x20 frame). */
SFA_FUNC(08981A5C, two_or_step_by_75_high) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_08821424(c);
    }
    frame_s0_out_tails444(c);
}

/* (fighter): when bit 7 of its +75 is set, turned round (+11) when its word/byte at +o is set, then
 * 0x0886469C; else 0x08861848 (0x20 frame). Two kinds. */
SFA_FUNC(0898CAC0, turn_by_820_then_469c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { f_08861848(c); frame_out_tails444(c); return; }
    ARG(1) = *W(ARG(0) + 820);
    if (ARG(1) != 0) { ARG(1) = *B(ARG(0) + 11) ^ 1u; *B(ARG(0) + 11) = (uint8_t)ARG(1); }
    f_0886469C(c);
    frame_out_tails444(c);
}

SFA_FUNC(0898D144, turn_by_193_then_469c) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { f_08861848(c); frame_out_tails444(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 193);
    if (ARG(1) != 0) { ARG(1) = *B(ARG(0) + 11) ^ 1u; *B(ARG(0) + 11) = (uint8_t)ARG(1); }
    f_0886469C(c);
    frame_out_tails444(c);
}

SFA_FUNC(089A9B24, count_82_then_6_3_b) { count_82_then_6_3_leaf(c); }

/* (obj): a new object of kind 0x34 (0x08822F54): in use, owned by it (+88), its +139 and +14, kept at
 * the obj's +44 (0x20 frame). */
SFA_FUNC(089B7BCC, spawn_34) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x34;
    f_08822F54(c);
    int none = c->r[2] == 0;
    ARG(0) = 1;
    if (!none) {
        *B(c->r[2]) = 1;
        *W(c->r[2] + 88) = c->r[16];
        ARG(0) = (uint32_t)S8(c->r[16] + 139);
        *B(c->r[2] + 139) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 14);
        *B(c->r[2] + 14) = (uint8_t)ARG(0);
        *W(c->r[16] + 44) = c->r[2];
    }
    frame_s0_out_tails444(c);
}



void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08847F90(Cpu *c);
void f_08847FE4(Cpu *c);
void f_08848050(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_088768F0(Cpu *c);
void f_0889DB2C(Cpu *c);
void f_088D3C88(Cpu *c);
void f_0891B994(Cpu *c);
void f_089885CC(Cpu *c);
void f_089A04D8(Cpu *c);

static void frame_out_tails445(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails445(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): x (+16) moved by +96; when its +77 is set, step 6 and 0x0886B144 (fighter, k); then
 * 0x08861848 (0x20 frame). Two copies. */
static void move_x_if_77_step_6(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = (uint32_t)S8(ARG(0) + 77);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(3) != 0) {
        ARG(0) = 6;
        *B(c->r[16] + 7) = 6;
        ARG(0) = c->r[16]; ARG(1) = k; c->r[31] = b1; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails445(c);
}

/* (fighter): when bit 7 of its +75 is set, facing (+11) from +697 and 0x0886469C; else 0x0886DB2C then
 * 0x08861848 (0x20 frame). Two copies. */
static void face_469c_by_75_high(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = ARG(1) & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(1) = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
        c->r[31] = b1; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b2; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = b2 + 8; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (obj): when its kind (+139) is its owner's (+88), the routine for its step (+4) from the table; else
 * 0x088D3C88 (0x20 frame). Three copies. */
static void steps_if_owner_kind(Cpu *c, uint32_t table, uint32_t b_steps, uint32_t b_else) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = (uint32_t)S8(ARG(0) + 139);
    ARG(1) = (uint32_t)S8(ARG(1) + 139);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != ARG(2)) { c->r[31] = b_else; f_088D3C88(c); frame_out_tails445(c); return; }
    ARG(2) = table;
    ARG(1) = *W(((uint32_t)*B(ARG(0) + 4) << 2) + table);
    c->r[31] = b_steps; rt_call_indirect(c, ARG(1));
    frame_out_tails445(c);
}

/* (obj): 0x0889DB2C when the game's +40 (0x08E75938) is set, else the routine for its step (+4) from
 * the table at 0x08A2AC04 (0x20 frame). */
SFA_FUNC(0889D448, db2c_or_steps_ac04) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x08E75938u);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { f_0889DB2C(c); frame_out_tails445(c); return; }
    ARG(2) = 0x08A2AC04u;
    ARG(1) = *W(((uint32_t)*B(ARG(0) + 4) << 2) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails445(c);
}

/* (fighter): step 2 with +82 = 12 when 0x0886AE04 (fighter, 0x6C) says so; else step 1 and 0x088616EC
 * (fighter, 0x2C) (0x20 frame). */
SFA_FUNC(088F569C, ae04_6c_step_2_or_1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x6C;
    f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (!no) {
        ARG(0) = 2; c->r[5] = 0xC;
        *B(c->r[16] + 7) = 2;
        *H(c->r[16] + 82) = 0xC;
    } else {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16]; c->r[5] = 0x2C; f_088616EC(c);
    }
    frame_s0_out_tails445(c);
}

SFA_FUNC(088F581C, move_x_if_77_step_6_6c) { move_x_if_77_step_6(c, 0x6C, 0x088F5858u, 0x088F5860u); }

SFA_FUNC(088FBA94, move_x_if_77_step_6_5c) { move_x_if_77_step_6(c, 0x5C, 0x088FBAD0u, 0x088FBAD8u); }

/* (fighter): x speed and acceleration (+96, +104) for its kind (+194) from the pairs at 0x08A708EC,
 * turned the other way when not facing (+11). */
SFA_FUNC(08937DA4, fighter_speed_by_kind) {
    ARG(2) = 0x08A708ECu;
    ARG(1) = ((uint32_t)S8(ARG(0) + 194) << 3) + ARG(2);
    ARG(2) = *W(ARG(1));
    ARG(3) = *B(ARG(0) + 11);
    *W(ARG(0) + 96) = ARG(2);
    ARG(1) = *W(ARG(1) + 4);
    *W(ARG(0) + 104) = ARG(1);
    if (ARG(3) != 0) return;
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = *W(ARG(0) + 104);
    *W(ARG(0) + 96) = 0 - ARG(1);
    ARG(1) = 0 - ARG(2);
    *W(ARG(0) + 104) = ARG(1);
}

/* (fighter): when 0x08862004 says so, step 8 on its floor (y +20 from +132) and 0x088616EC (fighter, 0x1B);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(08945BEC, land_step_8_if_62004) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 8;
        *B(c->r[16] + 7) = 8;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x1B; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (obj): its count at +82 one down (the next step, +5 cleared, when it runs out); x (+16) one pixel
 * its way (back when facing, +11). */
SFA_FUNC(08979A88, count_82_and_creep) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
    }
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = ARG(3) != 0 ? 0xFFFF0000u : 0x10000;
    *W(ARG(0) + 16) = ARG(2) + ARG(1);
}

SFA_FUNC(0897CC00, face_469c_by_75_a) { face_469c_by_75_high(c, 0x0897CC30u, 0x0897CC40u); }

SFA_FUNC(0897E6D0, face_469c_by_75_b) { face_469c_by_75_high(c, 0x0897E700u, 0x0897E710u); }

/* (fighter): 0x08861848; its count at +82 one down, and when it runs out, cleared, facing (+11) from
 * +697 and 0x0886469C (0x20 frame). */
SFA_FUNC(0897D5DC, f61848_count_82_face) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 697);
        *H(c->r[16] + 82) = 0;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0886469C(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): +196 = 2, facing (+11) 0 when bit 1 of +362 is set (else 1), x speed (+96) 0x2C000 and
 * +104 cleared, then 0x0886163C (fighter, 2) (0x20 frame). */
SFA_FUNC(0897EED0, face_by_362_dash) {
    c->r[29] -= 0x20;
    ARG(1) = 2;
    ARG(2) = *H(ARG(0) + 362);
    *B(ARG(0) + 196) = 2;
    ARG(1) = ARG(2) & 2;
    *W(c->r[29] + 16) = c->r[31];
    int clear = ARG(1) == 0;
    ARG(1) = 1;
    *B(ARG(0) + 11) = clear ? 1 : 0;
    ARG(1) = 0x2C000;
    *W(ARG(0) + 96) = 0x2C000;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 2;
    f_0886163C(c);
    frame_out_tails445(c);
}

/* (obj): when its kind (+3) is its owner's (+88) move (+338), the routine for its step (+4) from the
 * table at 0x08A94828; else 0x089885CC (0x20 frame). */
SFA_FUNC(089885F0, steps_4828_if_move) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *B(ARG(0) + 3);
    ARG(1) = (uint32_t)S8(ARG(1) + 338);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != ARG(1)) { f_089885CC(c); frame_out_tails445(c); return; }
    ARG(2) = 0x08A94828u;
    ARG(1) = *W(((uint32_t)*B(ARG(0) + 4) << 2) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails445(c);
}

/* (fighter): when +75 is below zero 0x0886469C; else +262 cleared when +77 is below zero, then
 * 0x0886DB2C, 0x08861848 and 0x089A04D8 (0x20 frame). */
SFA_FUNC(089A084C, three_or_469c_by_75) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if ((int32_t)ARG(0) < 0) *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_089A04D8(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): when its +77 is below zero, +7 one up and 0x0886B144 (fighter, 2); else 0x08861848 and
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(089A1BF0, if_77_negative_up_2_or_two) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 2;
        f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails445(c);
}

/* (obj): when its kind (+139) is its owner's (+88), the routine for its step (+4) from the table at
 * 0x08AA7288; else 0x088D3C88 (0x20 frame). */
SFA_FUNC(089B7ED8, steps_7288_if_owner_kind) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = (uint32_t)S8(ARG(0) + 139);
    ARG(1) = (uint32_t)S8(ARG(1) + 139);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != ARG(2)) { f_088D3C88(c); frame_out_tails445(c); return; }
    ARG(2) = 0x08AA7288u;
    ARG(1) = *W(((uint32_t)*B(ARG(0) + 4) << 2) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails445(c);
}

SFA_FUNC(089CB8C4, steps_603c_if_owner_kind) { steps_if_owner_kind(c, 0x08AB603Cu, 0x089CB910u, 0x089CB8E8u); }

/* (rec, fighter): 1 when the fighter's player bit (1 << +337) is in the rec's +57 and the half-word for
 * its +775 (44 bytes each from 0x08E75BA0) is clear; else 0. */
SFA_FUNC(08835AD8, player_bit_and_slot_free) {
    ARG(2) = (uint32_t)S8(ARG(1) + 337);
    ARG(0) = (uint32_t)S8(ARG(0) + 57);
    c->r[2] = 1;
    ARG(2) = 1u << (ARG(2) & 31);
    ARG(0) &= ARG(2);
    if (ARG(0) == 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S8(ARG(1) + 775);
    ARG(1) = ARG(0) << 4;
    ARG(0) = ARG(1) - ARG(0);
    ARG(0) <<= 2;
    ARG(0) -= ARG(1);
    ARG(1) = 0x08E75BA0u;
    ARG(0) = *H(ARG(0) + ARG(1));
    if (ARG(0) != 0) c->r[2] = 0;
}

/* The end of a routine with the object in s0 (0x20 frame): by a0, 2 runs 0x08847F90, 3 0x08847FE4 and
 * 4 0x08848050 on it; then 0x088215C4 on it when its +1 is set. */
SFA_FUNC(08847E10, tail_by_2_3_or_4) {
    c->r[5] = 2;
    int two = ARG(0) == c->r[5];
    c->r[5] = 3;
    if (two) { ARG(0) = c->r[16]; f_08847F90(c); }
    else {
        int three = ARG(0) == c->r[5];
        c->r[5] = 4;
        if (three) { ARG(0) = c->r[16]; f_08847FE4(c); }
        else if (ARG(0) == c->r[5]) { ARG(0) = c->r[16]; f_08848050(c); }
    }
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088215C4(c); }
    frame_s0_out_tails445(c);
}

/* (fighter): +6 one up, facing (+11) from its owner (+92), +82 = 120, then 0x0886163C (fighter, 0x29
 * when the round's +76 is set, else 0x28) (0x20 frame). */
SFA_FUNC(088FBD40, face_owner_163c_by_76) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 6) + 1u;
    ARG(2) = *W(ARG(0) + 92);
    *B(ARG(0) + 6) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(2) + 11);
    ARG(2) = 0x78;
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    *H(ARG(0) + 82) = 0x78;
    ARG(2) = (uint32_t)S8(0x092E1228u + 76);
    ARG(1) = 0x28;
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) ARG(1) = 0x29;
    ARG(1) &= 0xFFFF;
    f_0886163C(c);
    frame_out_tails445(c);
}

/* (obj): its count at +82 one down; when below zero, +5 one up, the count back to 16 and it placed on
 * its owner (+88: x +18, y +22, +28). */
SFA_FUNC(089135F8, count_82_then_on_owner) {
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    ARG(3) = ARG(1) - 1;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = (uint32_t)((int32_t)(ARG(3) << 16) >> 16);
    *H(ARG(0) + 82) = (uint16_t)ARG(3);
    if ((int32_t)ARG(2) >= 0) return;
    ARG(2) = *B(ARG(0) + 5) + 1u;
    *B(ARG(0) + 5) = (uint8_t)ARG(2);
    *H(ARG(0) + 82) = 0x10;
    ARG(2) = (uint32_t)S16(ARG(1) + 18); *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 22); *H(ARG(0) + 22) = (uint16_t)ARG(2);
    ARG(1) = *W(ARG(1) + 28);           *W(ARG(0) + 28) = ARG(1);
}

/* (fighter): 0x0891B994; when its +100 or +75 is below zero, +7 one up and 0x088616EC (fighter, 10);
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(0891C400, b994_up_a_or_61848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0891B994(c);
    ARG(0) = *W(c->r[16] + 100);
    int go = (int32_t)ARG(0) < 0;
    if (!go) { ARG(0) = (uint32_t)S8(c->r[16] + 75); go = (int32_t)ARG(0) < 0; }
    if (go) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0xA;
        f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails445(c);
}

/* (obj): its count at +0x53 (a byte) one down; when out, +0 = 1 and steps 1, 0, 0, 0; then 0x088768F0 (0x20 frame). */
SFA_FUNC(08923D84, count_53_then_restart) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52 + 1;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    int running = ARG(1) != 0;
    ARG(1) = 1;
    if (!running) {
        *B(ARG(0)) = 1;
        *B(ARG(0) + 4) = 1;
        *B(ARG(0) + 5) = 0; *B(ARG(0) + 6) = 0; *B(ARG(0) + 7) = 0;
    }
    f_088768F0(c);
    frame_out_tails445(c);
}

/* (obj): its speeds (+96, +104, +100, +108) from the four-word set for the game's +66 (low two bits) at
 * 0x08A70C0C. */
SFA_FUNC(0893B23C, obj_speeds_by_game_66) {
    ARG(1) = (uint32_t)S8(0x08E75952u);
    ARG(2) = 0x08A70000u;
    ARG(1) = (ARG(1) & 3) << 2;
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 24) >> 24) << 2;
    ARG(2) = 0x08A70C0Cu;
    ARG(1) += ARG(2);
    ARG(2) = *W(ARG(1));      *W(ARG(0) + 96) = ARG(2);
    ARG(2) = *W(ARG(1) + 4);  *W(ARG(0) + 104) = ARG(2);
    ARG(2) = *W(ARG(1) + 8);  *W(ARG(0) + 100) = ARG(2);
    ARG(1) = *W(ARG(1) + 12); *W(ARG(0) + 108) = ARG(1);
}

/* (obj): by its owner's (+88) steps: 1, 1 -> whether its +117 is not 0xFF; 1, 3 -> 1; otherwise 0. */
SFA_FUNC(08942614, owner_steps_check) {
    ARG(0) = *W(ARG(0) + 88);
    ARG(1) = 1;
    ARG(2) = *B(ARG(0) + 4);
    ARG(3) = 1;
    if (ARG(2) == ARG(1)) {
        ARG(3) = *B(ARG(0) + 5);
        int other = ARG(3) != ARG(1);
        ARG(3) = 1;
        if (!other) {
            ARG(0) = *B(ARG(0) + 117);
            c->r[2] = 0 < (ARG(0) ^ 0xFF);
            return;
        }
    }
    ARG(1) = 0;
    if (ARG(2) != ARG(3)) { c->r[2] = 0; return; }
    ARG(0) = *B(ARG(0) + 5);
    ARG(2) = 3;
    c->r[2] = ARG(1);
    if (ARG(0) != ARG(2)) return;
    c->r[2] = 1;
}

/* (obj, fighter): with the obj's +5 clear, it becomes 1 when the fighter's +77 is set; else step 2 when
 * +77 is clear, or 0x088219B0 and 0x088215C4 when it is set (0x20 frame). */
SFA_FUNC(089483E0, by_5_and_fighter_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S8(ARG(1) + 77);
    if (c->r[6] == 0) {
        int clear = ARG(0) == 0;
        ARG(0) = 1;
        if (!clear) *B(c->r[16] + 5) = 1;
    } else {
        int clear = ARG(0) == 0;
        ARG(0) = 2;
        if (clear) *B(c->r[16] + 4) = 2;
        else {
            ARG(0) = c->r[16]; f_088219B0(c);
            ARG(0) = c->r[16]; f_088215C4(c);
        }
    }
    frame_s0_out_tails445(c);
}

/* (obj): the next step, +86, +164 and +148 from its owner (+88), +9 = 2, then 0x0882196C (obj, the
 * word at 0x08A8EA08) (0x20 frame). */
SFA_FUNC(08979B08, next_from_owner_picture) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4) + 1u;
    ARG(2) = *W(ARG(0) + 88);
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = *H(ARG(2) + 86);  *H(ARG(0) + 86) = (uint16_t)ARG(1);
    ARG(1) = *W(ARG(2) + 164); *W(ARG(0) + 164) = ARG(1);
    ARG(3) = 2;
    ARG(1) = *W(ARG(2) + 148);
    *B(ARG(0) + 9) = 2;
    *W(ARG(0) + 148) = ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A8EA08u);
    f_0882196C(c);
    frame_out_tails445(c);
}

/* (fighter): when its +0x345 is set, facing (+11) from +697 and 0x0886469C; else step 0 with +196,
 * +197, +696, +235, +551, +567 cleared and 0x0886163C (fighter, 0) (0x20 frame). */
SFA_FUNC(0897EF20, face_or_restart_by_345) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x334;
    ARG(1) = (uint32_t)S8(ARG(1) + 17);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        f_0886469C(c);
        frame_out_tails445(c);
        return;
    }
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 0;
    *B(ARG(0) + 197) = 0;
    *B(ARG(0) + 696) = 0;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 551) = 0;
    *B(ARG(0) + 567) = 0;
    ARG(1) = 0;
    f_0886163C(c);
    frame_out_tails445(c);
}

/* (fighter): when its +77 is set, it is cleared, +196 one up and 0x0886B144 (fighter, 0x61); else
 * 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0897FA70, if_77_196_b144_61) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x61; f_0886B144(c);
    }
    frame_s0_out_tails445(c);
}

/* (fighter): when its +77 is set, it is cleared, +7 one up and 0x0886B144 (fighter, 0x21); else
 * 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0897FFF4, if_77_up_b144_21) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x21; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails445(c);
}



void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08821A64(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08822F54(Cpu *c);
void f_0882324C(Cpu *c);
void f_08837098(Cpu *c);
void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0887DF88(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_0891B994(Cpu *c);
void f_0898C640(Cpu *c);

static void frame_out_tails446(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails446(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails446(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): when bit 7 of its +75 is set, +7 one up and 0x088616EC (fighter, kB when its flag is set,
 * else kA); else 0x08861848 (0x20 frame). The flag is the byte +193 or the word +820. */
static void up_16ec_by_flag(Cpu *c, int word_820, uint32_t kA, uint32_t kB, uint32_t b_else, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    if (ARG(1) == 0) { c->r[31] = b_else; f_08861848(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = word_820 ? *W(ARG(0) + 820) : (uint32_t)S8(ARG(0) + 193);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    if (ARG(2) != 0) { ARG(1) = kB; c->r[31] = bB; }
    else { ARG(1) = kA; c->r[31] = bA; }
    f_088616EC(c);
    frame_out_tails446(c);
}

/* (obj): a new object of kind k (0x08822F54 (k, 0)), in use, owned by it (+88), its +139 and +14, kept
 * at the obj's +o (0x20 frame). Two copies. */
static void spawn_kept(Cpu *c, uint32_t k, int o, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = k;
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0;
    c->r[31] = back; f_08822F54(c);
    if (c->r[2] != 0) {
        *W(c->r[2] + 88) = c->r[16];
        ARG(0) = (uint32_t)S8(c->r[16] + 139);
        ARG(1) = 1;
        *B(c->r[2] + 139) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 14);
        *W(c->r[16] + o) = c->r[2];
        *B(c->r[2] + 14) = (uint8_t)ARG(0);
        *B(c->r[2]) = 1;
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when 0x0886AE04 (fighter, k) says so, +7 = 2 and 0x088616EC (fighter, kB); else +7 one
 * up and 0x088616EC (fighter, kA) (0x20 frame). */
static void ae04_step_2_or_up_at(Cpu *c, uint32_t k, uint32_t kA, uint32_t kB, uint32_t b1, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = k; c->r[31] = b1; f_0886AE04(c);
    int yes = c->r[2] != 0;
    ARG(0) = 2;
    if (yes) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; ARG(1) = kB; c->r[31] = bB; f_088616EC(c);
    } else {
        ARG(1) = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(1) = kA; c->r[31] = bA; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when its flag byte is set, +7 = 2, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, a, b); then 0x08861848 (0x20 frame). */
static void flag_fd2c_by_81_at(Cpu *c, int flag, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + flag);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(1) = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = ARG(1) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        ARG(1) = a;
        ARG(2) = b;
        c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails446(c);
}

/* (obj): its count at +82 one down; once it is below zero, +11 cleared, +6 one up and 0x0882196C (obj,
 * the word at 0x08A739BC + o); else 0x088219B0 (0x20 frame). Two copies. */
static void count_82_picture_at(Cpu *c, int o, uint32_t b_pic, uint32_t b_else) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { c->r[31] = b_else; f_088219B0(c); frame_out_tails446(c); return; }
    ARG(1) = *B(ARG(0) + 6);
    *B(ARG(0) + 11) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 6) = (uint8_t)ARG(1);
    ARG(1) = *W(0x08A739BCu + o);
    c->r[31] = b_pic; f_0882196C(c);
    frame_out_tails446(c);
}

/* (fighter): 0x08862004; when it says so, step s, it lands (y +20 its floor +132, +73 cleared),
 * 0x0887C614 and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Four copies. */
static void land_step_16ec_at(Cpu *c, uint32_t s, uint32_t k, uint32_t b1, uint32_t b_else, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        ARG(1) = s;
        *B(c->r[16] + 7) = (uint8_t)s;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887C614(c);
        ARG(0) = c->r[16]; ARG(1) = k; c->r[31] = b3; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): when its +77 is set, +7 one up and 0x0886B144 (fighter, kB when +193 is set, else kA);
 * then 0x08861848 (0x20 frame). Two copies. */
static void if_77_b144_by_193_at(Cpu *c, uint32_t kA, uint32_t kB, uint32_t bA, uint32_t bB, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S8(c->r[16] + 193);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (ARG(1) != 0) { ARG(0) = c->r[16]; ARG(1) = kB; c->r[31] = bB; }
        else { ARG(0) = c->r[16]; ARG(1) = kA; c->r[31] = bA; }
        f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails446(c);
}

/* (fighter): +7 one up, +78 its facing (from +697, or +11), +123 cleared, 0x0887D144, 0x0886D468,
 * 0x088370D8, then 0x088616EC (fighter, k + +194) (0x20 frame). Two copies. */
static void up_78_face_four_calls_at(Cpu *c, int from_697, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *B(c->r[16] + 7);
    ARG(1) = from_697 ? (uint32_t)S8(c->r[16] + 697) : *B(c->r[16] + 11);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 78) = (uint8_t)ARG(1);
    *B(c->r[16] + 123) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0887D144(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886D468(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088370D8(c);
    ARG(1) = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    ARG(1) = (ARG(1) + k) & 0xFFFF;
    c->r[31] = b4; f_088616EC(c);
    frame_s0_out_tails446(c);
}

/* (obj): step (+4) one up while the round's +42 is set; else the handler the table given holds for its
 * +5, called (0x20 frame). Two copies. */
static void by_round_42_step_5_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        frame_out_tails446(c);
        return;
    }
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = table;
    ARG(1) = *W((ARG(1) << 2) + ARG(2));
    c->r[31] = back; rt_call_indirect(c, ARG(1));
    frame_out_tails446(c);
}

/* The end of a set-up with the obj in s0 and an index in s1 (s0, s1 kept, 0x20 frame): +86 from a0's
 * +86 when a1 is 0xA, else from a2's; +164 = 1; then 0x08821A64 (obj, entry s1 of the list the word at
 * 0x09358CF0 points to). Two copies. */
static void tail_86_164_1a64_at(Cpu *c, uint32_t back) {
    ARG(3) = 0xA;
    ARG(0) = ARG(1) != 0xA ? *H(ARG(2) + 86) : *H(ARG(0) + 86);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = 1;
    *W(c->r[16] + 164) = 1;
    ARG(0) = 0x09358BE0u;
    ARG(2) = *W(ARG(0) + 272);
    ARG(1) = c->r[17] << 2;
    ARG(1) = ARG(2) + ARG(1);
    ARG(0) = c->r[16];
    ARG(1) = *W(ARG(1));
    c->r[31] = back; f_08821A64(c);
    tail_s0_s1_tails446(c);
}

SFA_FUNC(0898C924, up_16ec_5_8_by_820) { up_16ec_by_flag(c, 1, 5, 8, 0x0898C944u, 0x0898C968u, 0x0898C97Cu); }

SFA_FUNC(0898CF48, up_16ec_5_8) { up_16ec_by_flag(c, 0, 5, 8, 0x0898CF68u, 0x0898CF8Cu, 0x0898CFA0u); }

SFA_FUNC(0898CFAC, up_16ec_6_9) { up_16ec_by_flag(c, 0, 6, 9, 0x0898CFCCu, 0x0898CFF0u, 0x0898D004u); }

/* (obj, src): +9 = 2, +13 four up, y (+22), +86 and +164 from src, +100 cleared, then 0x0882196C (obj,
 * the word at 0x08A96FD4) (0x20 frame). */
SFA_FUNC(089997F8, from_src_picture_6fd4) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 13);
    ARG(3) = 2;
    *B(ARG(0) + 9) = 2;
    ARG(2) += 4;
    *B(ARG(0) + 13) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 22); *H(ARG(0) + 22) = (uint16_t)ARG(2);
    ARG(2) = *H(ARG(1) + 86);            *H(ARG(0) + 86) = (uint16_t)ARG(2);
    ARG(1) = *W(ARG(1) + 164);
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 164) = ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A96FD4u);
    f_0882196C(c);
    frame_out_tails446(c);
}

/* (obj): a new object 0x08822EAC (0x43, 0) placed on it (facing +11, x +18, y +22) and owned by it (+88) (0x20 frame). */
SFA_FUNC(089A254C, spawn_43_on_it) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x43;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0;
    f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 11);             *B(ARG(0) + 11) = (uint8_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 18); *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
    }
    frame_s0_out_tails446(c);
}

/* (fighter): as 0x089594DC (unless +77 is set, +7 one up and pushed), then 0x08861848. */
SFA_FUNC(089B1830, unless_77_push_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = (uint32_t)S8(ARG(0) + 194) << 16;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = ARG(2) + 0x70000;
        ARG(2) = 0xFFFFA000u;
        *W(ARG(0) + 96) = ARG(1);
        *W(ARG(0) + 104) = 0xFFFFA000u;
    }
    f_08861848(c);
    frame_out_tails446(c);
}

SFA_FUNC(089C4800, spawn_38_at_44) { spawn_kept(c, 0x38, 44, 0x089C481Cu); }

SFA_FUNC(089C4854, spawn_39_at_48) { spawn_kept(c, 0x39, 48, 0x089C4870u); }

/* (obj): +9 and +14 cleared, step (+4) one up, +38 = 0, +24 = 7, then the handler the table at
 * 0x08AB69E0 holds for its +3, called (0x20 frame). */
SFA_FUNC(089D95C8, next_step_by_3_69e0) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4);
    *B(ARG(0) + 9) = 0;
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(0) + 3);
    *H(ARG(0) + 38) = 0;
    ARG(2) = 7;
    *B(ARG(0) + 14) = 0;
    *H(ARG(0) + 24) = 7;
    ARG(2) = 0x08AB69E0u;
    ARG(1) = *W((ARG(1) << 2) + ARG(2));
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(1));
    frame_out_tails446(c);
}

/* (obj, rec): step 2 once the rec's +2 has reached the obj's +119, else 0x088219B0 and 0x08821424
 * (0x20 frame). */
SFA_FUNC(089DBE68, reached_119_or_19b0_1424) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[5] = (uint32_t)S16(ARG(1) + 2);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = 2; *B(c->r[16] + 4) = 2; }
    else {
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_08821424(c);
    }
    frame_s0_out_tails446(c);
}

/* (obj): 0x088219B0; when bit 7 of its +75 is set, +5 one up and 0x0887DF88 (obj, +78); then
 * 0x088215C4 (0x20 frame). */
SFA_FUNC(0887FA88, f19b0_by_75_df88_end) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = (uint32_t)S8(c->r[16] + 78) << 24;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        ARG(0) = c->r[16]; f_0887DF88(c);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails446(c);
}

/* (fighter): +7 = 1, pushed (+96 0x80000, +104 -0x8000), 0x0887D144, 0x0886D468, 0x088370D8, then
 * 0x088616EC (fighter, 0x10 + +194) (0x20 frame). */
SFA_FUNC(088F43B0, push_80000_four_calls_10) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    ARG(0) = 0x80000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 96) = 0x80000;
    *W(c->r[16] + 104) = 0xFFFF8000u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x10) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails446(c);
}

/* (fighter): 0x0886E3CC (owner +92, 9, 8) and (fighter, 9, 0xC), +7 one up, 0x0886B144 (fighter, 0x6D)
 * and 0x088616EC (fighter, 0x17) (0x20 frame). */
SFA_FUNC(088F55B4, two_e3cc_up_b144_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[5] = 9;
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 8; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 0xC; f_0886E3CC(c);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x6D; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[5] = 0x17; f_088616EC(c);
    frame_s0_out_tails446(c);
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, 0x0887DD30 (fighter,
 * 0x5B), +77 cleared and 0x0886B144 (fighter, 0x59), then 0x08861848 (0x20 frame). */
SFA_FUNC(088FFA7C, by_75_469c_or_dd30_b144) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        int set = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (set) {
            c->r[5] = 0x5B; f_0887DD30(c);
            *B(c->r[16] + 77) = 0;
            ARG(0) = c->r[16]; c->r[5] = 0x59; f_0886B144(c);
        }
        ARG(0) = c->r[16]; f_08861848(c);
    }
    frame_s0_out_tails446(c);
}

/* (fighter): 0x0891B994; once its +100 is below zero, +7 one up, turned round (+11) and 0x088616EC
 * (fighter, 0xB); else 0x08861848 (0x20 frame). */
SFA_FUNC(0891C510, b994_turn_when_falling) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0891B994(c);
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0xB; f_088616EC(c);
    }
    frame_s0_out_tails446(c);
}

/* (obj): +9 = 2, +78 = 1, +12 and +13 cleared, +86 and +164 from its owner (+88: its +337, +164), then
 * 0x0882196C (obj, the word at 0x08A657C0) (0x20 frame). */
SFA_FUNC(089243E4, from_owner_picture_57c0) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = 2;
    ARG(3) = 1;
    *B(ARG(0) + 9) = 2;
    *B(ARG(0) + 78) = 1;
    *B(ARG(0) + 12) = 0;
    *B(ARG(0) + 13) = 0;
    ARG(2) = (uint32_t)S8(ARG(1) + 337);
    *H(ARG(0) + 86) = (uint16_t)ARG(2);
    ARG(1) = *W(ARG(1) + 164);
    ARG(2) = 0x08A60000u;
    *W(ARG(0) + 164) = ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A657C0u);
    f_0882196C(c);
    frame_out_tails446(c);
}

/* (obj): step 2 when bit 7 of its +75 is set; else +13 = +78 + 1, +123 = 1 and 0x088219B0 (0x20 frame). */
SFA_FUNC(08924540, by_75_end_or_13_19b0) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)ARG(1) < 0;
    ARG(1) = 2;
    if (high) { *B(ARG(0) + 4) = 2; frame_out_tails446(c); return; }
    ARG(1) = ARG(0);
    ARG(0) = (uint32_t)S8(ARG(1) + 78);
    ARG(2) = 1;
    *B(ARG(1) + 13) = (uint8_t)ARG(0);
    *B(ARG(1) + 123) = 1;
    ARG(2) = *B(ARG(1) + 13);
    ARG(3) = (uint32_t)S8(ARG(1) + 123);
    ARG(0) = ARG(1);
    ARG(2) += ARG(3);
    *B(ARG(1) + 13) = (uint8_t)ARG(2);
    f_088219B0(c);
    frame_out_tails446(c);
}

SFA_FUNC(088F4414, if_77_fd2c_by_81) { flag_fd2c_by_81_at(c, 77, 0xFFFFFFE8u, 0x1C, 0x088F4458u, 0x088F4460u); }

SFA_FUNC(089421C4, count_82_picture_39c4) { count_82_picture_at(c, 8, 0x08942204u, 0x08942218u); }

SFA_FUNC(08942340, count_82_picture_39c8) { count_82_picture_at(c, 12, 0x08942380u, 0x08942394u); }

SFA_FUNC(08945868, land_step_b_16ec_1d) { land_step_16ec_at(c, 0xB, 0x1D, 0x0894587Cu, 0x0894588Cu, 0x089458B0u, 0x089458BCu); }

SFA_FUNC(089459B8, land_step_d_16ec_1e) { land_step_16ec_at(c, 0xD, 0x1E, 0x089459CCu, 0x089459DCu, 0x08945A00u, 0x08945A0Cu); }

/* (obj): at its owner (+88: facing +11, x +18, y +22); step 2 when the owner's +77 is below zero, else
 * 0x088215C4 (0x20 frame). */
SFA_FUNC(0897144C, on_owner_until_77_neg) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0);
    ARG(2) = *W(ARG(1) + 88);
    ARG(0) = *B(ARG(2) + 11);             *B(ARG(1) + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(ARG(2) + 18); *H(ARG(1) + 18) = (uint16_t)ARG(0);
    ARG(3) = (uint32_t)S16(ARG(2) + 22);
    ARG(0) = ARG(1);
    *H(ARG(1) + 22) = (uint16_t)ARG(3);
    ARG(1) = (uint32_t)S8(ARG(2) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int neg = (int32_t)ARG(1) < 0;
    ARG(1) = 2;
    if (neg) *B(ARG(0) + 4) = 2;
    else { f_088215C4(c); }
    frame_out_tails446(c);
}

/* (obj): its owner's (+88) +40 (or +44 when its +83 is set) cleared when it is this obj, then
 * 0x0882324C (0x20 frame). */
SFA_FUNC(08971F84, unlink_from_owner_324c) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(3) = *B(ARG(1) + 1);
    ARG(2) = (uint32_t)((int32_t)(ARG(3) << 24) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 88);
    int o = ARG(2) != 0 ? 44 : 40;
    ARG(2) = *W(ARG(1) + o);
    if (ARG(0) == ARG(2)) *W(ARG(1) + o) = 0;
    c->r[31] = o == 44 ? 0x08971FD8u : 0x08971FB8u; f_0882324C(c);
    frame_out_tails446(c);
}

/* (fighter): +7 one up, +262 = 1, 0x0886CA2C (fighter, 4 + +194), 0x08837098, then 0x088616EC (fighter,
 * 0xE + +194) (0x20 frame). */
SFA_FUNC(0897CD14, up_262_ca2c_7098_16ec_e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *B(c->r[16] + 262) = 1;
    c->r[5] = ARG(0) + 4;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0xE) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails446(c);
}

SFA_FUNC(0897DA70, up_78_from_697_16ec_1f) { up_78_face_four_calls_at(c, 1, 0x1F, 0x0897DAA0u, 0x0897DAA8u, 0x0897DAB0u, 0x0897DAC4u); }

SFA_FUNC(0897DE1C, up_78_from_11_16ec_28) { up_78_face_four_calls_at(c, 0, 0x28, 0x0897DE4Cu, 0x0897DE54u, 0x0897DE5Cu, 0x0897DE70u); }

/* (fighter): its count at +82 one down, and when it runs out the byte at +0x345 = -1; then the handler
 * the table at 0x08A927C8 holds for its +196, called (0x20 frame). */
SFA_FUNC(0897F9DC, count_82_345_step_by_196) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = 0xFFFFFFFFu;
        ARG(2) = ARG(0) + 0x334;
        *B(ARG(2) + 17) = 0xFF;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 196);
    ARG(2) = 0x08A927C8u;
    ARG(1) = *W((ARG(1) << 2) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails446(c);
}

SFA_FUNC(08981EDC, by_round_42_step_5_2934) { by_round_42_step_5_at(c, 0x08A92934u, 0x08981F18u); }

SFA_FUNC(08982214, by_round_42_step_5_2954) { by_round_42_step_5_at(c, 0x08A92954u, 0x08982250u); }

SFA_FUNC(0898D0E0, if_77_b144_1d_1f_61848) { if_77_b144_by_193_at(c, 0x1D, 0x1F, 0x0898D118u, 0x0898D12Cu, 0x0898D134u); }

/* (fighter): +836 = 1, 0x0898C640, steps 1, 0, 7, 0, +236 = 3 and +235 = 1 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898AF18, c640_steps_1_0_7_0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 1;
    *W(c->r[29] + 24) = c->r[31];
    *W(c->r[16] + 836) = 1;
    f_0898C640(c);
    ARG(0) = 1;
    *B(c->r[16] + 4) = 1;
    ARG(0) = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 7;
    ARG(0) = 3;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 3;
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    tail_s0_s1_tails446(c);
}

SFA_FUNC(089A1CCC, ae04_3_step_2_or_up) { ae04_step_2_or_up_at(c, 3, 0x32, 0x35, 0x089A1CE4u, 0x089A1D1Cu, 0x089A1CFCu); }

SFA_FUNC(089D8CE8, tail_86_164_1a64) { tail_86_164_1a64_at(c, 0x089D8D2Cu); }



void f_08821330(Cpu *c);
void f_0882196C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_08869FEC(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_out_tails447(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails447(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails447(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x0886469C when bit 7 of its +75 is set; else, when its +77 is set, x (+16) 0x20000 its
 * way (+11), then 0x08861848 (0x20 frame). Two copies. */
static void by_75_469c_or_step_x_at(Cpu *c, uint32_t b_469c, uint32_t b_61848) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) { c->r[31] = b_469c; f_0886469C(c); frame_out_tails447(c); return; }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 0) {
        ARG(2) = *B(ARG(0) + 11);
        ARG(1) = ARG(2) == 0 ? 0xFFFE0000u : 0x20000u;
        ARG(2) = *W(ARG(0) + 16);
        ARG(1) = ARG(2) + ARG(1);
        *W(ARG(0) + 16) = ARG(1);
    }
    c->r[31] = b_61848; f_08861848(c);
    frame_out_tails447(c);
}

/* (fighter): 0x08862004; when it says so, step s, it lands (y +20 its floor +132, +235 and +73
 * cleared), 0x0887C614 and 0x088616EC (fighter, 0x1B); else 0x08861848 (0x20 frame). Two copies. */
static void land_step_235_16ec_1b_at(Cpu *c, uint32_t s, uint32_t b1, uint32_t b_else, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_08862004(c);
    if (c->r[2] == 0) {
        ARG(0) = c->r[16]; c->r[31] = b_else; f_08861848(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        ARG(1) = s;
        *B(c->r[16] + 7) = (uint8_t)s;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 235) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887C614(c);
        ARG(0) = c->r[16]; ARG(1) = 0x1B; c->r[31] = b3; f_088616EC(c);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): the handler for its +7 from table A (table B when its +192 is 2), called (0x20 frame).
 * Three copies. */
static void step_7_by_192_at(Cpu *c, uint32_t tA, uint32_t tB, uint32_t bA, uint32_t bB) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 192);
    ARG(1) = *B(ARG(0) + 7);
    ARG(3) = 2;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) <<= 2;
    if (ARG(2) == 2) { ARG(2) = tB; c->r[31] = bB; }
    else { ARG(2) = tA; c->r[31] = bA; }
    ARG(1) = *W(ARG(1) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails447(c);
}

/* (fighter): when bit 7 of its +75 is set, +7 = 1, its speeds set (+96 0xA8000, +100 0xC0000, +104 0,
 * +108 -0x12000) and 0x088616EC (fighter, k); else 0x08861848 (0x20 frame). Two copies. */
static void by_75_jump_a8000_at(Cpu *c, uint32_t k, uint32_t b_16ec, uint32_t b_else) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)ARG(1) < 0;
    ARG(1) = 1;
    if (!high) { c->r[31] = b_else; f_08861848(c); frame_out_tails447(c); return; }
    *B(ARG(0) + 7) = 1;
    ARG(1) = 0xA8000;
    *W(ARG(0) + 96) = 0xA8000;
    ARG(1) = 0xC0000;
    *W(ARG(0) + 100) = 0xC0000;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 0xFFFEE000u;
    *W(ARG(0) + 108) = 0xFFFEE000u;
    ARG(1) = k;
    c->r[31] = b_16ec; f_088616EC(c);
    frame_out_tails447(c);
}

/* (fighter): the high byte of its +82 one down while set; when it reaches zero, the round's +11 gets
 * the fighter's bit (1 << +337); then 0x08861848 (0x20 frame). */
SFA_FUNC(0890011C, count_82_high_mark_round_11) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = ARG(1) & 0xFF00;
    ARG(1) -= 0x100;
    if (ARG(2) != 0) {
        *H(ARG(0) + 82) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(0) + 82) & 0xFF00;
        if (ARG(1) == 0) {
            ARG(1) = (uint32_t)S8(ARG(0) + 337);
            ARG(2) = 1;
            ARG(1) = ARG(2) << (ARG(1) & 31);
            ARG(2) = 0x092E1228u;
            ARG(3) = (uint32_t)S8(ARG(2) + 11);
            ARG(1) = ARG(3) | ARG(1);
            *B(ARG(2) + 11) = (uint8_t)ARG(1);
        }
    }
    f_08861848(c);
    frame_out_tails447(c);
}

/* (fighter): steps 3, 0, 0, 0 once its x is more than 0x840 below, or more than 0x9C0 above, the x of
 * what 0x08821330 answers (0x20 frame). */
SFA_FUNC(08923EE0, steps_3_when_far_from_1330) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ARG(0) - c->r[5] + 0x840;
    ARG(0) = (uint32_t)((int32_t)(ARG(0) << 16) >> 16) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 4609;
    int near = ARG(0) != 0;
    ARG(0) = 3;
    if (!near) {
        *B(c->r[16] + 4) = 3;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
    }
    frame_s0_out_tails447(c);
}

/* (obj): +9 = 1, y (+22) from its owner (+88), +78 from +13, +123 cleared, +86 and +164 from the
 * owner's +337 and +164, then 0x0882196C (obj, the word at 0x08A657A8) (0x20 frame). */
SFA_FUNC(0892443C, from_owner_picture_57a8) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = 1;
    *B(ARG(0) + 9) = 1;
    ARG(2) = (uint32_t)S16(ARG(1) + 22);
    ARG(3) = *B(ARG(0) + 13);
    *H(ARG(0) + 22) = (uint16_t)ARG(2);
    *B(ARG(0) + 78) = (uint8_t)ARG(3);
    *B(ARG(0) + 123) = 0;
    ARG(2) = (uint32_t)S8(ARG(1) + 337);
    *H(ARG(0) + 86) = (uint16_t)ARG(2);
    ARG(1) = *W(ARG(1) + 164);
    ARG(2) = 0x08A60000u;
    *W(ARG(0) + 164) = ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A657A8u);
    f_0882196C(c);
    frame_out_tails447(c);
}

SFA_FUNC(08945618, land_step_5_16ec_1b) { land_step_235_16ec_1b_at(c, 5, 0x0894562Cu, 0x0894563Cu, 0x08945664u, 0x08945670u); }

SFA_FUNC(08945758, land_step_8_16ec_1b) { land_step_235_16ec_1b_at(c, 8, 0x0894576Cu, 0x0894577Cu, 0x089457A4u, 0x089457B0u); }

SFA_FUNC(0897FD90, step_7_by_192_27f4) { step_7_by_192_at(c, 0x08A927F4u, 0x08A92818u, 0x0897FDC4u, 0x0897FDE8u); }

/* (obj): step (+4) one up, +86, +164 and +148 from its owner (+88), +9 = 3, +82 = 600, then 0x0882196C
 * (obj, the word at 0x08A8E9E0) (0x20 frame). */
SFA_FUNC(089791A8, from_owner_600_picture_e9e0) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = *H(ARG(2) + 86);  *H(ARG(0) + 86) = (uint16_t)ARG(1);
    ARG(1) = *W(ARG(2) + 164); *W(ARG(0) + 164) = ARG(1);
    ARG(1) = *W(ARG(2) + 148);
    ARG(3) = 3;
    *W(ARG(0) + 148) = ARG(1);
    ARG(2) = 0x258;
    *B(ARG(0) + 9) = 3;
    *H(ARG(0) + 82) = 0x258;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A8E9E0u);
    f_0882196C(c);
    frame_out_tails447(c);
}

/* (fighter): when its +0x345 is set, facing (+11) from +697 and 0x0886469C; else steps reset (+7, +196
 * cleared, +197 = 2, +696 = 1, +235, +551, +567 cleared) and 0x0886163C (fighter, 1) (0x20 frame). */
SFA_FUNC(0897EF7C, by_345_469c_or_reset_163c) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x334;
    ARG(1) = (uint32_t)S8(ARG(1) + 17);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        f_0886469C(c);
        frame_out_tails447(c);
        return;
    }
    *B(ARG(0) + 7) = 0;
    ARG(1) = 2;
    *B(ARG(0) + 196) = 0;
    ARG(2) = 1;
    *B(ARG(0) + 197) = 2;
    *B(ARG(0) + 696) = 1;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 551) = 0;
    *B(ARG(0) + 567) = 0;
    ARG(1) = 1; f_0886163C(c);
    frame_out_tails447(c);
}

/* (fighter): when bit 7 of its +75 is set: facing (+11) from +697 and 0x0886469C when its +0x345 is
 * set, else +7, +196, +123 and +235 cleared and 0x08861848; otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(0897FB18, by_75_345_469c_or_reset) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0x80;
    int high = ARG(1) != 0;
    ARG(1) = ARG(0) + 0x334;
    if (!high) { f_08861848(c); frame_out_tails447(c); return; }
    ARG(1) = (uint32_t)S8(ARG(1) + 17);
    if (ARG(1) != 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        f_0886469C(c);
        frame_out_tails447(c);
        return;
    }
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = 0;
    *B(ARG(0) + 123) = 0;
    *B(ARG(0) + 235) = 0;
    f_08861848(c);
    frame_out_tails447(c);
}

/* (fighter, n): a new object 0x08822EAC (0x22, 3) owned by it (+88), +86 = 5, +148 = 0, +120 = n
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898D634, spawn_22_with_n) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    ARG(0) = 0x22;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 3; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 5;
    if (ARG(0) != 0) {
        *H(ARG(0) + 86) = 5;
        *W(ARG(0) + 148) = 0;
        *W(ARG(0) + 88) = c->r[16];
        ARG(0) += 0x78;
        *H(ARG(0)) = (uint16_t)c->r[17];
    }
    tail_s0_s1_tails447(c);
}

SFA_FUNC(089A9FF8, by_75_469c_or_step_x_20000_d) { by_75_469c_or_step_x_at(c, 0x089AA050u, 0x089AA03Cu); }

/* (obj, src): placed at src (x +18, y +22) moved by the pair for src's +77 in the table at 0x08A9E9C0,
 * its x mirrored when the obj faces left (+11 clear). */
SFA_FUNC(089A9144, place_by_src_77_e9c0) {
    ARG(2) = (uint32_t)S8(ARG(1) + 77) << 1;
    ARG(3) = 0x08AA0000u;
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    ARG(2) += ARG(2);
    ARG(3) = 0x08A9E9C0u;
    ARG(2) += ARG(3);
    ARG(3) = (uint32_t)S16(ARG(2));
    c->r[8] = *B(ARG(0) + 11);
    ARG(2) = (uint32_t)S16(ARG(2) + 2);
    if (c->r[8] == 0) ARG(3) = (uint32_t)((int32_t)((0 - ARG(3)) << 16) >> 16);
    c->r[8] = (uint32_t)S16(ARG(1) + 18);
    ARG(3) = c->r[8] + ARG(3);
    *H(ARG(0) + 18) = (uint16_t)ARG(3);
    ARG(1) = (uint32_t)S16(ARG(1) + 22) + ARG(2);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

/* (fighter): +193 and +194 cleared; unless all three punches are held (+760 | +762 & 0x70), +193 one up
 * when 0x08869FEC answers no (0x20 frame). */
SFA_FUNC(089AAD28, count_193_by_punches) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 760);
    c->r[6] = *H(ARG(0) + 762);
    c->r[5] |= c->r[6];
    *B(ARG(0) + 193) = 0;
    c->r[5] &= 0xFFFF;
    *B(ARG(0) + 194) = 0;
    c->r[5] &= 0x70;
    c->r[6] = 0x70;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0x70) {
        ARG(0) = c->r[16]; f_08869FEC(c);
        if (c->r[2] == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 193) + 1;
            *B(c->r[16] + 193) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out_tails447(c);
}

SFA_FUNC(089B16FC, by_75_jump_a8000_16ec_6) { by_75_jump_a8000_at(c, 6, 0x089B1740u, 0x089B1754u); }

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, step 3, +73 cleared,
 * 0x088616EC (fighter, 0x1A), 0x088D2DBC, 0x088D36D0 and 0x088D3960 (fighter, 0, 0) (0x20 frame). */
SFA_FUNC(089BB404, d35d0_1_step_3_landing) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    int one = c->r[2] == 1;
    ARG(0) = 3;
    if (one) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x1A; f_088616EC(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): 0x08861848; when its +77 is set, step 3 and its speeds set (+100 0x30000, +108 -0x6000,
 * +96 0x38000 or -0x38000 facing right) (0x20 frame). */
SFA_FUNC(088F4BB0, f61848_if_77_jump_back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = 3;
    if (set) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = 0x30000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x30000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] == 0 ? 0x38000u : 0xFFFC8000u;
        *W(c->r[16] + 96) = ARG(0);
    }
    frame_s0_out_tails447(c);
}

/* (fighter): +7 one up, landed (y +22 its floor +132, +235 and +73 cleared), 0x0887C614, then
 * 0x088616EC (fighter, 0x1D when +11 is 1, else 0x1E) (0x20 frame). */
SFA_FUNC(088F8D84, up_land_c614_16ec_by_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887C614(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = 0x1D;
    c->r[6] = 1;
    if (c->r[5] != 1) ARG(0) = 0x1E;
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails447(c);
}



void f_08821044(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D3B50(Cpu *c);
void f_088D3D94(Cpu *c);
void f_0891B9E0(Cpu *c);
void f_08971D6C(Cpu *c);
void f_089885CC(Cpu *c);

static void frame_out_tails448(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails448(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails448(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): +14 from its owner (+88), thrown toward the owner's partner (+96 = the x gap (+16) >> sh,
 * +104 0, +100 0x30000, +108 -0xA000), then 0x0882196C (obj, the word at 0x08A6F198) (0x20 frame).
 * Two copies. */
static void throw_to_partner_at(Cpu *c, int sh, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *B(ARG(1) + 14);
    ARG(3) = *W(ARG(1) + 92);
    *B(ARG(0) + 14) = (uint8_t)ARG(2);
    ARG(2) = *W(ARG(3) + 16);
    ARG(1) = *W(ARG(1) + 16);
    ARG(1) = ARG(2) - ARG(1);
    *W(ARG(0) + 104) = 0;
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> sh);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = 0x30000;
    *W(ARG(0) + 100) = 0x30000;
    ARG(1) = 0xFFFF6000u;
    *W(ARG(0) + 108) = 0xFFFF6000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(0x08A6F198u);
    c->r[31] = back; f_0882196C(c);
    frame_out_tails448(c);
}

/* (fighter): +7 one up, +262 = 1, its count at +254 one down unless +80 is set, +235 and +696
 * cleared, then 0x088616EC (fighter, kA, or kB when bit 1 of +290 is set) (0x20 frame). Two copies. */
static void up_count_254_16ec_by_290_at(Cpu *c, uint32_t kA, uint32_t kB, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 7) + 1u;
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    ARG(3) = 1;
    ARG(1) = kA;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 262) = 1;
    if (ARG(2) == 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(2);
    }
    ARG(2) = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 696) = 0;
    ARG(2) &= 2;
    if (ARG(2) != 0) ARG(1) = kB;
    c->r[31] = back; f_088616EC(c);
    frame_out_tails448(c);
}

/* (obj): unless the round's +37 or +78 is set, the handler the table given holds for its byte +o,
 * called; then 0x08821424 (0x20 frame). Two copies. */
static void step_unless_round_at(Cpu *c, int o, uint32_t table, uint32_t b_call, uint32_t b_1424) {
    c->r[29] -= 0x20;
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(1) + 37);
    ARG(1) = (uint32_t)S8(ARG(1) + 78);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = ARG(2) | ARG(1);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + o);
        ARG(1) = table;
        ARG(1) = *W((ARG(0) << 2) + ARG(1));
        ARG(0) = c->r[16]; c->r[31] = b_call; rt_call_indirect(c, ARG(1));
    }
    ARG(0) = c->r[16]; c->r[31] = b_1424; f_08821424(c);
    frame_s0_out_tails448(c);
}

/* (fighter): x (+16) by +96; once it reaches the target x (the word at +t), it is set there, the step
 * byte +s = 2, +82 = 15 and 0x088616EC (fighter, 0x2A) (0x20 frame). Two copies. */
static void slide_to_target_at(Cpu *c, int t, int s, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    ARG(1) += ARG(3);
    *W(ARG(0) + 16) = ARG(1);
    ARG(2) = 0;
    ARG(1) = *W(ARG(0) + t);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(3) < 0) ARG(2) = 0xFFFFFFFFu;
    ARG(3) = *W(ARG(0) + 16);
    ARG(3) = ARG(1) - ARG(3);
    ARG(2) ^= ARG(3);
    int before = (int32_t)ARG(2) >= 0;
    ARG(2) = 2;
    if (!before) {
        *B(ARG(0) + s) = 2;
        ARG(2) = 0xF;
        *W(ARG(0) + 16) = ARG(1);
        *H(ARG(0) + 82) = 0xF;
        ARG(1) = 0x2A; c->r[31] = back; f_088616EC(c);
    }
    frame_out_tails448(c);
}

/* (obj): +24 from its owner (+88), +140 = the owner's +140 plus d; 0x088D3B50 (that) and, when it
 * answers no, the handler the table given holds for its step (+4), called (0x20 frame). Three copies. */
static void from_owner_3b50_step_at(Cpu *c, uint32_t d, uint32_t table, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *W(c->r[16] + 88);
    ARG(1) = *H(ARG(0) + 24);
    *H(c->r[16] + 24) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)S8(ARG(0) + 140);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) += d;
    *B(c->r[16] + 140) = (uint8_t)ARG(0);
    c->r[31] = b1; f_088D3B50(c);
    if (c->r[2] == 0) {
        ARG(0) = *B(c->r[16] + 4);
        ARG(1) = table;
        ARG(1) = *W((ARG(0) << 2) + ARG(1));
        ARG(0) = c->r[16]; c->r[31] = b2; rt_call_indirect(c, ARG(1));
    }
    frame_s0_out_tails448(c);
}

/* (fighter): 0x0891B9E0; once y (+22) is above its floor (+132), +73 cleared, +7 one up, y the floor and
 * 0x088616EC (fighter, 3); else 0x08861848 (0x20 frame). */
SFA_FUNC(0891BF38, b9e0_land_16ec_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_0891B9E0(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 3; f_088616EC(c);
    }
    frame_s0_out_tails448(c);
}

SFA_FUNC(0893AAF4, throw_to_partner_6) { throw_to_partner_at(c, 6, 0x0893AB48u); }

SFA_FUNC(0893AB88, throw_to_partner_7) { throw_to_partner_at(c, 7, 0x0893ABDCu); }

/* (obj): its count at +83 one down; once it is below zero its step (+4) one up, else 0x08821044 and
 * 0x088219B0 (0x20 frame). */
SFA_FUNC(0893B140, count_83_or_1044_19b0) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x53;
    c->r[6] = (uint32_t)S8(c->r[5]);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] - 1;
    c->r[6] = ARG(0) << 24;
    *B(c->r[5]) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    } else {
        ARG(0) = c->r[16]; f_08821044(c);
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    frame_s0_out_tails448(c);
}

/* (obj): at its owner's (+88) place (+16, +20), then moved by (-0x4B, 0) when its +3 is set, else
 * (-0x6C, 0x40); the x mirrored when it faces right (+11 set). */
SFA_FUNC(089419F0, on_owner_moved_by_3) {
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *W(ARG(1) + 16);
    ARG(3) = *B(ARG(0) + 3);
    *W(ARG(0) + 16) = ARG(2);
    ARG(1) = *W(ARG(1) + 20);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 22);
    if (ARG(3) != 0) ARG(2) = 0xFFFFFFB5u;
    else { ARG(2) = 0xFFFFFF94u; ARG(1) += 0x40; }
    ARG(3) = *B(ARG(0) + 11);
    if (ARG(3) != 0) ARG(2) = (uint32_t)((int32_t)((0 - ARG(2)) << 16) >> 16);
    ARG(3) = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
}

/* (fighter): when its +76 is set, +7 = 2, +237 = 1 when +81 is set (else -1) and 0x0887FD2C (fighter,
 * -36, 0x2B); then 0x08861848 (0x20 frame). */
SFA_FUNC(08945404, if_76_fd2c_2b) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2;
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFDCu;
        c->r[6] = 0x2B; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails448(c);
}

/* (fighter): 0x08861848; unless its +76 is set, step 3, +237 cleared, and +573 = 4 (0 when its +194, or
 * 0x0886E294's answer when its +81 is set, is 3) (0x20 frame). */
SFA_FUNC(08945468, f61848_step_3_573_by_kind) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    int set = ARG(0) != 0;
    ARG(0) = 3;
    if (!set) {
        *B(c->r[16] + 7) = 3;
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 4;
        *B(c->r[16] + 573) = 4;
        c->r[5] = 3;
        if (ARG(0) == 3) *B(c->r[16] + 573) = 0;
    }
    frame_s0_out_tails448(c);
}

/* (obj): one step of its flight: y (+20) by +100 sped by +108; x (+16) by +96 its way (+11), +96 slowed
 * by +104 and both cleared below zero. */
SFA_FUNC(089455BC, fly_step_slowing_b) {
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    ARG(2) = *W(ARG(0) + 96);
    *W(ARG(0) + 100) = ARG(1);
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = ARG(3) == 0 ? 0 - ARG(2) : ARG(2);
    ARG(3) = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 104);
    ARG(1) = ARG(3) + ARG(1);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(2) + c->r[8];
    *W(ARG(0) + 96) = ARG(1);
    if ((int32_t)ARG(1) < 0) { *W(ARG(0) + 104) = 0; *W(ARG(0) + 96) = 0; }
}

SFA_FUNC(0897D4EC, up_count_254_16ec_1a_1b) { up_count_254_16ec_by_290_at(c, 0x1A, 0x1B, 0x0897D540u); }

SFA_FUNC(08941270, step_5_467c_unless_round) { step_unless_round_at(c, 5, 0x08A7467Cu, 0x089412BCu, 0x089412C4u); }

SFA_FUNC(089806F0, step_6_2858_unless_round) { step_unless_round_at(c, 6, 0x08A92858u, 0x0898073Cu, 0x08980744u); }

/* (obj): 0x08971D6C; step 2 when bit 7 of its +75 is set; else 0x088219B0 and 0x088215C4 when bit 0 of
 * the sum of the bytes at 0x08E7594B and 0x08E75952 is set (0x20 frame). */
SFA_FUNC(08971598, d6c_by_75_end_or_19b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08971D6C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    int high = (int32_t)ARG(0) < 0;
    ARG(0) = 2;
    if (high) *B(c->r[16] + 4) = 2;
    else {
        ARG(0) = 0x08E75910u;
        c->r[5] = (uint32_t)S8(ARG(0) + 59);
        ARG(0) = (uint32_t)S8(ARG(0) + 66);
        ARG(0) = (c->r[5] + ARG(0)) & 1;
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; f_088219B0(c);
            ARG(0) = c->r[16]; f_088215C4(c);
        }
    }
    frame_s0_out_tails448(c);
}

/* (obj): steps 2, 0, 0, 0 while the round's +42 is set; else the handler the table at 0x08A94838 holds
 * for its +5, called (0x20 frame). */
SFA_FUNC(089886D8, by_round_42_end_or_step_5) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[31];
    int set = ARG(1) != 0;
    ARG(1) = 2;
    if (set) {
        *B(ARG(0) + 4) = 2;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        frame_out_tails448(c);
        return;
    }
    ARG(1) = *B(ARG(0) + 5);
    ARG(2) = 0x08A94838u;
    ARG(1) = *W((ARG(1) << 2) + ARG(2));
    rt_call_indirect(c, ARG(1));
    frame_out_tails448(c);
}

/* (obj): while its +3 is its owner's (+88) +338, the handler the table at 0x08A94850 holds for its
 * step (+4), called, then 0x08821424; else 0x089885CC (0x20 frame). */
SFA_FUNC(08988B30, step_4850_if_owner_338) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = *B(ARG(0) + 3);
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        ARG(0) = c->r[16]; f_089885CC(c);
    } else {
        ARG(0) = *B(c->r[16] + 4);
        c->r[5] = 0x08A94850u;
        c->r[5] = *W((ARG(0) << 2) + c->r[5]);
        ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; f_08821424(c);
    }
    frame_s0_out_tails448(c);
}

SFA_FUNC(089A96D8, slide_to_104_step_7_b) { slide_to_target_at(c, 104, 7, 0x089A972Cu); }

SFA_FUNC(089A9AC4, slide_to_108_step_6_b) { slide_to_target_at(c, 108, 6, 0x089A9B18u); }

/* (fighter): when its +77 is set, +77 cleared, +7 one up, 0x0886B68C (fighter, 0x54) and 0x0886E3CC
 * (its owner +92, 9, 4) and (fighter, 9, 4); then 0x08861848 (0x20 frame). */
SFA_FUNC(089A18FC, if_77_b68c_54_two_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x54; f_0886B68C(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails448(c);
}

/* (fighter): when bit 7 of its +75 is set, steps 1, 0, 0, 0 and 0x0886163C (fighter, 0); else the
 * round's +35 = 24 once its +77 is set (+77 cleared), then 0x08861848 (0x20 frame). */
SFA_FUNC(089A9574, by_75_steps_1_or_round_35) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int high = (int32_t)ARG(1) < 0;
    ARG(1) = 1;
    if (high) {
        *B(ARG(0) + 4) = 1;
        *B(ARG(0) + 5) = 0;
        *B(ARG(0) + 6) = 0;
        *B(ARG(0) + 7) = 0;
        ARG(1) = 0; f_0886163C(c);
        frame_out_tails448(c);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    ARG(2) = 0x092E0000u;
    if (ARG(1) != 0) {
        *B(ARG(0) + 77) = 0;
        ARG(1) = 0x18;
        ARG(2) = 0x092E1228u;
        *B(ARG(2) + 35) = 0x18;
    }
    f_08861848(c);
    frame_out_tails448(c);
}

SFA_FUNC(089B7C18, from_owner_3b50_step_7260) { from_owner_3b50_step_at(c, 0xFFFFFFFFu, 0x08AA7260u, 0x089B7C44u, 0x089B7C6Cu); }

SFA_FUNC(089C48A8, from_owner_3b50_step_1808) { from_owner_3b50_step_at(c, 0xFFFFFFFFu, 0x08AB1808u, 0x089C48D4u, 0x089C48FCu); }

SFA_FUNC(089C490C, from_owner_3b50_step_1818) { from_owner_3b50_step_at(c, 1, 0x08AB1818u, 0x089C4938u, 0x089C4960u); }

/* (obj): its +78 follows its owner's (+88) +76: cleared while that is clear, else 0x088D3D94 (obj,
 * 0x08AAE05C, the owner's +76) whenever it changes (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C5B90, follow_owner_76_3d94) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = 0x08AB0000u;
    c->r[5] = 0x08AADFA8u;
    ARG(0) = (uint32_t)S8(c->r[17] + 76);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] += 0xB4;
    if (ARG(0) == 0) { *B(c->r[16] + 78) = 0; tail_s0_s1_tails448(c); return; }
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    int same = c->r[6] == ARG(0);
    c->r[6] = ARG(0);
    if (!same) {
        ARG(0) = c->r[16]; f_088D3D94(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 76);
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
    }
    tail_s0_s1_tails448(c);
}



void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088370D8(Cpu *c);
void f_08847F2C(Cpu *c);
void f_08847F90(Cpu *c);
void f_08847FE4(Cpu *c);
void f_08848050(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886D468(Cpu *c);
void f_08876998(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_089376A8(Cpu *c);

static void frame_out_tails449(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails449(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): when its +76 is set, +7 one up, +237 = 1 when +81 is set (else -1) and fn (fighter, a, b);
 * then 0x08861848 (0x20 frame). Two copies. */
static void if_76_up_237_call_at(Cpu *c, void (*fn)(Cpu *), uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = ARG(1) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        ARG(1) = a;
        ARG(2) = b; c->r[31] = b1; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails449(c);
}

/* (fighter): when its +77 is set, +7 one up, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, 0, 0x5C); then 0x08861848 (0x20 frame). */
static void if_77_up_237_fd2c_at(Cpu *c, uint32_t a, uint32_t b, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(1) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        ARG(1) = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = ARG(1) != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        ARG(1) = a;
        ARG(2) = b; c->r[31] = b1; f_0887FD2C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    frame_s0_out_tails449(c);
}

/* The end of a routine with the object in s0 (0x20 frame): for a0 = 1, 2, 3 or 4, 0x08847F2C,
 * 0x08847F90, 0x08847FE4 or 0x08848050 on it; then 0x088215C4 when its +1 is set. */
SFA_FUNC(08847DF4, tail_by_a0_four_then_end) {
    static void (*const fns[4])(Cpu *) = { f_08847F2C, f_08847F90, f_08847FE4, f_08848050 };
    static const uint32_t backs[4] = { 0x08847E08u, 0x08847E24u, 0x08847E40u, 0x08847E5Cu };
    uint32_t k = ARG(0);
    c->r[5] = 1;
    for (uint32_t i = 1; i <= 4; i++) {
        int hit = k == i;
        if (i < 4) c->r[5] = i + 1;
        if (hit) { ARG(0) = c->r[16]; c->r[31] = backs[i - 1]; fns[i - 1](c); break; }
    }
    ARG(0) = *B(c->r[16] + 1);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088215C4(c); }
    frame_s0_out_tails449(c);
}

/* (fighter): the high byte of +82 = 6, +7 one up, 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC
 * (fighter, 0x12 + +194) (0x20 frame). */
SFA_FUNC(088FE72C, set_82_high_6_four_calls_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) &= 0xFF;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    c->r[5] = (uint32_t)S16(c->r[16] + 82);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] | 0x600;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x12) & 0xFFFF;
    f_088616EC(c);
    frame_s0_out_tails449(c);
}

/* (fighter): 0x08861848; when its +76 is set, +7 one up, +237 cleared and +573 = 0 (when +81 is set) or
 * the byte for its +194 at 0x08A4BB40 (0x20 frame). */
SFA_FUNC(088FE80C, f61848_if_76_573_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0;
        if (c->r[5] != 0) *B(c->r[16] + 573) = 0;
        else {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A4BB40u;
            ARG(0) = *B(ARG(0) + c->r[5]);
            *B(c->r[16] + 573) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out_tails449(c);
}

/* (fighter): 0x089376A8; once y (+22) is above its floor (+132), it lands (+73, +16, +20 cleared, y the
 * floor, +7 one up), 0x0887C614, facing (+11) from +697 and 0x08864740 (0x20 frame). */
SFA_FUNC(08938240, f76a8_land_c614_4740) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_089376A8(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (int32_t)c->r[5] < (int32_t)ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 16) = 0;
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_0887C614(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        f_08864740(c);
    }
    frame_s0_out_tails449(c);
}

/* (obj): +128 = word +112 of the list for its +346 at 0x08A746E4, 0x0887C408 (its owner +88, the owner's
 * +337, 0x220), then 0x08876998 (0x20 frame). */
SFA_FUNC(08941A4C, pick_128_c408_220) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 346);
    c->r[6] = 0x08A70000u;
    ARG(0) <<= 2;
    c->r[6] = 0x08A746E4u;
    c->r[5] = (uint32_t)S16(c->r[16] + 112);
    ARG(0) += c->r[6];
    ARG(0) = *W(ARG(0));
    c->r[5] <<= 2;
    ARG(0) += c->r[5];
    ARG(0) = *W(ARG(0));
    c->r[5] = *W(c->r[16] + 88);
    *W(c->r[16] + 128) = ARG(0);
    ARG(0) = c->r[5];
    c->r[5] = (uint32_t)S8(c->r[5] + 337);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0x220; f_0887C408(c);
    ARG(0) = c->r[16]; f_08876998(c);
    frame_s0_out_tails449(c);
}

/* (obj): +78 = 1 when its x (+18) is past its owner's (+88), else 0; when that changes, 0x0882196C
 * (obj, the word for it at 0x08A739BC) (0x20 frame). */
SFA_FUNC(08942564, side_of_owner_picture) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = *H(ARG(0) + 18);
    ARG(3) = *H(ARG(1) + 18);
    ARG(1) = 0;
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) ARG(1) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    if (ARG(2) != ARG(1)) {
        *B(ARG(0) + 78) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S8(ARG(0) + 78);
        ARG(2) = 0x08A739BCu;
        ARG(1) = *W((ARG(1) << 2) + ARG(2));
        f_0882196C(c);
    }
    frame_out_tails449(c);
}

/* (obj): set up from the 8-byte entry for its +78 at 0x08A76388: x (+18), facing (+11), +73 and +82;
 * y (+22) = 16, +14 = 2, +9, +12 and +13 cleared. */
SFA_FUNC(08948120, set_up_by_78_6388) {
    ARG(1) = (uint32_t)S8(ARG(0) + 78);
    ARG(2) = 0x08A70000u;
    ARG(1) <<= 3;
    ARG(2) = 0x08A76388u;
    ARG(1) += ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1));
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) += 2;
    *H(ARG(0) + 22) = 0x10;
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(1) += 2;
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(2) = 2;
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 14) = 2;
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(1) += 2;
    *B(ARG(0) + 73) = (uint8_t)ARG(2);
    *B(ARG(0) + 13) = 0;
    *B(ARG(0) + 12) = 0;
    ARG(1) = (uint32_t)S16(ARG(1));
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
}

SFA_FUNC(0897DAD4, if_76_up_fd2c_51) { if_76_up_237_call_at(c, f_0887FD2C, 0xFFFFFFE2u, 0x51, 0x0897DB24u, 0x0897DB2Cu); }

SFA_FUNC(0897DE80, if_76_up_fd2c_51_b) { if_76_up_237_call_at(c, f_0887FD2C, 0xFFFFFFE2u, 0x51, 0x0897DED0u, 0x0897DED8u); }

/* (fighter): +196 one up, +82 = 2, in the air (+73 = 1), its speeds set (+96 0x40000, +104 0x800,
 * +100 0x26000, +108 -0x6000), +96 and +104 turned round when it faces left (+11 clear). */
SFA_FUNC(0897E16C, hop_196_by_facing) {
    ARG(1) = (uint32_t)S8(ARG(0) + 196) + 1;
    *B(ARG(0) + 196) = (uint8_t)ARG(1);
    ARG(1) = 1;
    *H(ARG(0) + 82) = 2;
    *B(ARG(0) + 73) = 1;
    ARG(1) = 0x40000;
    *W(ARG(0) + 96) = 0x40000;
    ARG(1) = 0x20000;
    *W(ARG(0) + 104) = 0x800;
    ARG(1) += 0x6000;
    *W(ARG(0) + 100) = ARG(1);
    ARG(1) = *B(ARG(0) + 11);
    *W(ARG(0) + 108) = 0xFFFFA000u;
    if (ARG(1) != 0) return;

    *W(ARG(0) + 96) = 0xFFFC0000u;
    *W(ARG(0) + 104) = 0xFFFFF800u;
}

SFA_FUNC(089A0958, if_77_up_fd2c_4f) { if_77_up_237_fd2c_at(c, 0xFFFFFFDDu, 0x4F, 0x089A09A8u, 0x089A09B0u); }

SFA_FUNC(089A12FC, if_77_up_fd2c_3a) { if_77_up_237_fd2c_at(c, 0xFFFFFFE4u, 0x3A, 0x089A134Cu, 0x089A1354u); }



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863748(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887C5CC(Cpu *c);
void f_0887D144(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3EC0(Cpu *c);

static void frame_out_tails450(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails450(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088616EC (fighter, k), 0x088D2DBC, 0x088D36D0 and 0x088D3960 (fighter, 0, 0) (0x20 frame). Three
 * copies. */
static void d35d0_1_up_landing_at(Cpu *c, uint32_t k, uint32_t b1, uint32_t b2, uint32_t b3, uint32_t b4, uint32_t b5, uint32_t b6, uint32_t b7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = b3; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == 1) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; ARG(1) = k; c->r[31] = b4; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = b5; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[31] = b6; f_088D36D0(c);
        ARG(0) = c->r[16]; ARG(1) = 0; ARG(2) = 0; c->r[31] = b7; f_088D3960(c);
    }
    frame_s0_out_tails450(c);
}

/* (fighter): its count at +820 one down; once it is used up while the round's +36 and +28 are clear,
 * +7 one up and 0x0886163C (fighter, 0x24); else 0x08861848 (0x20 frame). */
SFA_FUNC(089A87B0, count_820_quiet_163c_24) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 820) - 1;
    ARG(2) = 0x092E0000u;
    *W(ARG(0) + 820) = ARG(1);
    ARG(1) = 0x092E1228u;
    ARG(2) = (uint32_t)S8(ARG(1) + 36);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(ARG(1) + 28);
        if (ARG(1) == 0) {
            ARG(1) = *W(ARG(0) + 820);
            if ((int32_t)ARG(1) <= 0) {
                ARG(2) = *B(ARG(0) + 7);
                ARG(1) = 0x24;
                ARG(2) += 1;
                *B(ARG(0) + 7) = (uint8_t)ARG(2);
                f_0886163C(c);
                frame_out_tails450(c);
                return;
            }
        }
    }
    f_08861848(c);
    frame_out_tails450(c);
}

/* (fighter): its count at +82 one down; once it is below zero, step 5, +82 = 120, its place (+18, +22)
 * kept at +0x334 and 0x0886163C (fighter, 0x15); else 0x08861848 (0x20 frame). */
SFA_FUNC(089A9868, count_82_keep_place_163c_b) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { f_08861848(c); frame_out_tails450(c); return; }
    ARG(1) = 5;
    *B(ARG(0) + 7) = 5;
    ARG(2) = 0x78;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 82) = 0x78;
    ARG(2) = ARG(0) + 0x334;
    *H(ARG(2)) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 22);
    *H(ARG(2) + 2) = (uint16_t)ARG(1);
    ARG(1) = 0x15; f_0886163C(c);
    frame_out_tails450(c);
}

SFA_FUNC(089BB2B8, d35d0_1_up_landing_1e) { d35d0_1_up_landing_at(c, 0x1E, 0x089BB2CCu, 0x089BB2D4u, 0x089BB2DCu, 0x089BB304u, 0x089BB30Cu, 0x089BB314u, 0x089BB324u); }

/* (fighter): +7 = 1, 0x0887D144, 0x0886D468, 0x088370D8, +108 = -0x6000, +100 the word for its +194 at
 * 0x08A45524, then 0x088616EC (fighter, 0x1F + +194) (0x20 frame). */
SFA_FUNC(088F4014, three_calls_jump_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    c->r[6] = 0x08A45524u;
    c->r[5] = *W((ARG(0) << 2) + c->r[6]);
    ARG(0) += 0x1F;
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails450(c);
}

/* (fighter): 0x08861848; unless its +77 is set, step 2, x (+18) 20 its way, 0x08863748 and 0x0887C5CC;
 * then x (+16) by +96 (0x20 frame). */
SFA_FUNC(088F4B40, f61848_step_2_x_20_slide) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (!set) {
        *B(c->r[16] + 7) = 2;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) = c->r[6] != 0 ? 0x14 : 0xFFFFFFECu;
        ARG(0) = c->r[5] + ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_08863748(c);
        ARG(0) = c->r[16]; f_0887C5CC(c);
    }
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    ARG(0) += c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    frame_s0_out_tails450(c);
}

/* (obj): its +78 goes round 0..31 and y (+22) bobs one up for the first half, one down for the second;
 * then 0x088219B0 and 0x08821424 (0x20 frame). */
SFA_FUNC(0890D770, bob_by_78) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 78) + 1;
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 78) & 0x1F;
    *B(c->r[16] + 78) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = 1;
    c->r[5] &= 0x10;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) ARG(0) = 0xFFFFFFFFu;
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = ARG(0);
    c->r[5] = c->r[6] + c->r[5];
    ARG(0) = c->r[16];
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails450(c);
}



void f_08821368(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886D468(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0898C640(Cpu *c);

static void frame_out_tails451(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails451(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails451(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): it lands (y +22 its floor +132; +73, +20, +235 cleared) and 0x0887C614; then 0x0886469C
 * when its +373 is set, else step 4 and 0x0886163C (fighter, 0x11) (0x20 frame). */
SFA_FUNC(0896423C, land_c614_by_373) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0;
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    int set = ARG(0) != 0;
    ARG(0) = 4;
    if (set) { ARG(0) = c->r[16]; f_0886469C(c); }
    else {
        *B(c->r[16] + 7) = 4;
        ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
    }
    frame_s0_out_tails451(c);
}

/* (obj): while its owner's (+88) +539 is set, +5 cleared and its step (+4) one up; else the handler the
 * table at 0x08A90404 holds for its +5, called, then 0x08821424 (0x20 frame). */
SFA_FUNC(08979970, by_owner_539_next_or_step_5) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 539);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 5) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out_tails451(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = 0x08A90404u;
    c->r[5] = *W((ARG(0) << 2) + c->r[5]);
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails451(c);
}

/* (fighter): +196 = 5, it lands (y +20 its floor +132, +73 cleared), x (+16) to its whole pixel, all
 * four speeds cleared, 0x0887C614 and 0x088616EC (fighter, 0x2C) (0x20 frame). */
SFA_FUNC(0897E3CC, land_stop_c614_16ec_2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 5;
    *B(c->r[16] + 196) = 5;
    ARG(0) <<= 16;
    c->r[5] = *W(c->r[16] + 16);
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = 0xFFFF0000u;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[5] & ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x2C; f_088616EC(c);
    frame_s0_out_tails451(c);
}

/* (obj): while +96 is set, x (+16) by it (kept in the word at 0x08B03FD8); while +104 is set too, +96
 * sped by it, and the word at 0x08B03FDC = +104 ^ the speed kept (the speeds are never cleared here:
 * the test's mask can not match). */
SFA_FUNC(0897E438, slide_keep_speed_3fd8) {
    ARG(1) = *W(ARG(0) + 96);
    if (ARG(1) == 0) return;
    ARG(3) = *W(ARG(0) + 16);
    ARG(2) = 0x08B00000u;
    ARG(3) += ARG(1);
    *W(ARG(0) + 16) = ARG(3);
    *W(0x08B03FD8u) = ARG(1);
    ARG(1) = *W(ARG(0) + 104);
    if (ARG(1) == 0) return;
    ARG(3) = *W(ARG(0) + 96);
    ARG(3) += ARG(1);
    *W(ARG(0) + 96) = ARG(3);
    ARG(2) = *W(0x08B03FD8u);
    *W(0x08B03FDCu) = ARG(1);
    ARG(1) ^= ARG(2);
    ARG(2) = ARG(1) < 1u;
    *W(0x08B03FDCu) = ARG(1);
    ARG(1) = ARG(2) & 0x80;
    if (ARG(1) == 0) return;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0;
}

/* (obj): +12 = 0x19, +13 = 1, x (+18) by the low half of +100 (its complement facing right), y (+22) by
 * +108, then 0x0882196C (obj, the word at 0x08A90F98) (0x20 frame). */
SFA_FUNC(08980F64, nudge_picture_0f98) {
    c->r[29] -= 0x20;
    ARG(1) = 0x19;
    *B(ARG(0) + 12) = 0x19;
    ARG(2) = 1;
    ARG(1) = *W(ARG(0) + 100);
    *B(ARG(0) + 13) = 1;
    ARG(2) = *B(ARG(0) + 11);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) &= 0xFFFF;
    if (ARG(2) != 0) ARG(1) = ~ARG(1) & 0xFFFF;
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) = ARG(2) + ARG(1);
    ARG(2) = *W(ARG(0) + 108);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = *W(0x08A90F98u);
    f_0882196C(c);
    frame_out_tails451(c);
}

/* (fighter, k): +836 = 1, +235 cleared, 0x0898C640, +96 and +104 quartered, +236 = 5, then 0x088616EC
 * (fighter, k) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898B05C, c640_quarter_speeds_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *W(c->r[16] + 836) = 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5] & 0xFFFF;
    *B(c->r[16] + 235) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_0898C640(c);
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = *W(c->r[16] + 104);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 2);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 2);
    c->r[5] = 5;
    *W(c->r[16] + 104) = ARG(0);
    *B(c->r[16] + 236) = 5;
    ARG(0) = c->r[16]; c->r[5] = c->r[17]; f_088616EC(c);
    tail_s0_s1_tails451(c);
}

/* (fighter): +7 one up, 0x0887D144, 0x0886D468, 0x088370D8, +108 = -0x6000, +100 the word for its +194
 * at 0x08A9C0D8, then 0x088616EC (fighter, 0x24 + +194) (0x20 frame). */
SFA_FUNC(089A0F1C, up_three_calls_jump_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0xFFFFA000u;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    c->r[6] = 0x08A9C0D8u;
    c->r[5] = *W((ARG(0) << 2) + c->r[6]);
    ARG(0) += 0x24;
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails451(c);
}

/* (fighter): 0x08862004; when it says so, it lands and stops (all four speeds and +73 cleared, y +20 its
 * floor +132); then 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20 frame). */
SFA_FUNC(089A1ED4, f2004_land_stop_by_75) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        *W(c->r[16] + 108) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 96) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0886469C(c); }
    else { ARG(0) = c->r[16]; f_08861848(c); }
    frame_s0_out_tails451(c);
}

/* (fighter): unless its +692 is set, it becomes 0x08821368's answer kept below 6 (the remainder); then
 * +7 one up and 0x0886163C (fighter, 0x23 + the byte for +692 at 0x08AA6FE4) (0x20 frame). */
SFA_FUNC(089B42DC, pick_692_by_6_163c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        f_08821368(c);
        ARG(0) = 6;
        DIV(c, c->r[2], ARG(0));
        ARG(0) = c->hi;
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 692);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] + 0x08AA6FE4u;
    c->r[5] = *B(ARG(0)) + 0x23u;
    ARG(0) = c->r[16]; f_0886163C(c);
    frame_s0_out_tails451(c);
}

/* (obj): it shakes: +82 flipped each frame, and x (+18), y (+22) are its rest place (+126, +130) moved
 * by the low halves of +104 and +108 (the other way on the frames +82 is set). */
SFA_FUNC(089DB558, shake_about_rest) {
    ARG(1) = *W(ARG(0) + 104);
    ARG(3) = *W(ARG(0) + 108);
    c->r[8] = (uint32_t)S16(ARG(0) + 82);
    ARG(2) = ARG(1) << 16;
    ARG(1) = ARG(3) << 16;
    ARG(3) = c->r[8] ^ 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(3);
    ARG(3) = (uint32_t)S16(ARG(0) + 82);
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 16);
    if (ARG(3) != 0) {
        ARG(2) = (uint32_t)(int32_t)(int16_t)(0 - ARG(2));
        ARG(1) = (uint32_t)(int32_t)(int16_t)(0 - ARG(1));
    }
    ARG(3) = ARG(0) + 0x7C;
    c->r[8] = (uint32_t)S16(ARG(3) + 2);
    ARG(3) = (uint32_t)S16(ARG(3) + 6);
    ARG(2) += c->r[8];
    ARG(1) += ARG(3);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887335C(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_0891E914(Cpu *c);
void f_0891E940(Cpu *c);

static void frame_out_tails452(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails452(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the handler a table holds for its +7, called; then +824 cleared when it
 * is set, the fighter is falling (+100 below zero) and y (+22) is less than 16 above its floor (+132)
 * (0x20 frame). Two copies. */
static void step_7_then_clear_824_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *B(c->r[16] + 7);
    ARG(1) = table;
    ARG(0) = (ARG(0) << 2) + ARG(1);
    ARG(1) = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = back; rt_call_indirect(c, ARG(1));
    ARG(0) = *W(c->r[16] + 824);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 100);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 22);
            ARG(1) = (uint32_t)S16(c->r[16] + 132);
            ARG(0) = (int32_t)(ARG(0) - ARG(1)) < 16;
            if (ARG(0) != 0) *W(c->r[16] + 824) = 0;
        }
    }
    frame_s0_out_tails452(c);
}

/* (obj): while the byte at 0x092E124D is set, 0x08821424; else, while its owner's (+88) +539 and +73
 * are clear, 0x088219B0 and 0x08821424; otherwise +5 cleared and its step (+4) one up (0x20 frame).
 * Two copies. */
static void by_owner_539_73_show_or_next_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(0x092E1228u + 37);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 539);
        int next = ARG(1) != 0;
        if (!next) { ARG(0) = (uint32_t)S8(ARG(0) + 73); next = ARG(0) != 0; }
        if (next) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 5) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            frame_s0_out_tails452(c);
            return;
        }
        ARG(0) = c->r[16]; c->r[31] = b1; f_088219B0(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08821424(c);
    frame_s0_out_tails452(c);
}

/* (obj, x): while the byte at 0x092E1252 is set, its step (+4) one up; else the handler a table holds
 * for its +3, called with (obj, x) (0x20 frame). Two copies. */
static void by_1252_next_or_step_3_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(1);
    ARG(1) = 0x092E1228u;
    ARG(3) = (uint32_t)S8(ARG(1) + 42);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(2);
    if (ARG(3) != 0) {
        ARG(0) = *B(ARG(1) + 4) + 1u;
        *B(ARG(1) + 4) = (uint8_t)ARG(0);
        frame_out_tails452(c);
        return;
    }
    ARG(2) = ARG(0);
    ARG(0) = *B(ARG(1) + 3);
    ARG(3) = table;
    ARG(0) = (ARG(0) << 2) + ARG(3);
    ARG(3) = *W(ARG(0));
    ARG(0) = ARG(1);
    ARG(1) = ARG(2); c->r[31] = back; rt_call_indirect(c, ARG(3));
    frame_out_tails452(c);
}

/* (fighter): 0x08861848; then when its +76 or +77 is set, +7 one up, +237 = 1 when +81 is set (else
 * -1) and 0x0887FD2C (fighter, 0x34, 0x4C) (0x20 frame). */
SFA_FUNC(088FE79C, f61848_by_76_77_fd2c_4c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) |= c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x34;
        c->r[6] = 0x4C; f_0887FD2C(c);
    }
    frame_s0_out_tails452(c);
}

/* (fighter): when its +77 is set, +7 one up, the byte at 0x092E124B = 0x30, 0x0886B68C (fighter, 0x5C),
 * 0x0886E3CC (its owner (+92), 9, 8) and 0x0886E3CC (fighter, 9, 12); then 0x08861848 (0x20 frame). */
SFA_FUNC(088FFAE0, if_77_b68c_two_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 0x30;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        *B(ARG(0) + 35) = 0x30;
        ARG(0) = c->r[16]; c->r[5] = 0x5C; f_0886B68C(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 0xC; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails452(c);
}

/* (obj): while its +6 is clear: 0x0891E940; then, once y (+22) is not past its owner's (+88) floor
 * (+132), +6 one up, y set to it and 0x0891E914 (obj, 0xA); else 0x088219B0 (0x20 frame). */
SFA_FUNC(0891E7DC, e940_to_owner_floor_e914) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_0891E940(c);
        ARG(0) = *W(c->r[16] + 88);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = (uint32_t)S16(ARG(0) + 132);
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 6) + 1u;
            *B(c->r[16] + 6) = (uint8_t)c->r[5];
            c->r[5] = (uint32_t)S16(ARG(0) + 132);
            ARG(0) = c->r[16];
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = 0xA; f_0891E914(c);
        } else {
            ARG(0) = c->r[16]; f_088219B0(c);
        }
    }
    frame_s0_out_tails452(c);
}

/* (fighter): at step 0, +262 and +7 = 1, +254 one down unless its +80 is set, +696 cleared and
 * 0x088616EC (fighter, 9); later 0x0886469C when bit 7 of its +75 is set, else 0x08861848 (0x20
 * frame). */
SFA_FUNC(08931AD0, start_262_254_or_by_75) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(1) != 0;
    ARG(1) = 1;
    if (later) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)ARG(1) < 0) { f_0886469C(c); }
        else { f_08861848(c); }
        frame_out_tails452(c);
        return;
    }
    *B(ARG(0) + 262) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 7) = 1;
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 696) = 0;
    ARG(1) = 9; f_088616EC(c);
    frame_out_tails452(c);
}

SFA_FUNC(08963F74, step_7_then_clear_824_near_floor_b) { step_7_then_clear_824_at(c, 0x08A8A914u, 0x08963FA4u); }

SFA_FUNC(088F1D28, by_owner_539_73_show_or_next) { by_owner_539_73_show_or_next_at(c, 0x088F1D6Cu, 0x088F1D74u); }

/* (fighter): when its +77 is set, +7 one up and, when its +135 is set, 0x0886B144 (fighter, 0x24);
 * then 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(0897D8D8, if_77_up_b144_by_135) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t b1 = 0x0897D8F8u, b2 = 0x0897D900u;
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S8(c->r[16] + 135);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        if (c->r[5] != 0) {
            ARG(0) = c->r[16]; c->r[5] = 0x24; f_0886B144(c);
            b1 = 0x0897D948u; b2 = 0x0897D950u;
        } else { b1 = 0x0897D924u; b2 = 0x0897D92Cu; }
    }
    ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0886DDCC(c);
    frame_s0_out_tails452(c);
}

/* (fighter): 0x08861848; then unless its +76 is set, +7, +196, +237 cleared, 0x0886E294, +573 cleared
 * (when +81 is set) or the half-word for its +194 at 0x08A927EA, and +502 cleared (0x20 frame). */
SFA_FUNC(0897FCAC, f61848_unless_76_e294_573_502) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 196) = 0;
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        if (ARG(0) != 0) *B(c->r[16] + 573) = 0;
        else {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A927EAu;
            ARG(0) = ARG(0) + ARG(0) + c->r[5];
            ARG(0) = (uint32_t)S16(ARG(0));
            *B(c->r[16] + 573) = (uint8_t)ARG(0);
        }
        *B(c->r[16] + 502) = 0;
    }
    frame_s0_out_tails452(c);
}

/* (fighter): +7 one up; then when 0x0886AE04 (fighter, 0x1F when its +193 is set, else 0x1D) says so,
 * +7 = 2 and 0x088616EC (fighter, 4), else 0x088616EC (fighter, 2) (0x20 frame). */
SFA_FUNC(0898CE90, up_ae04_by_193_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x1F;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) ARG(0) = 0x1D;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886AE04(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 4; f_088616EC(c);
    } else {
        c->r[5] = 2; f_088616EC(c);
    }
    frame_s0_out_tails452(c);
}

SFA_FUNC(089934A0, by_1252_next_or_step_3) { by_1252_next_or_step_3_at(c, 0x08A96968u, 0x08993504u); }

SFA_FUNC(0899984C, by_1252_next_or_step_3_b) { by_1252_next_or_step_3_at(c, 0x08A98B88u, 0x089998B0u); }

/* (fighter): when its +77 is set, +77 cleared, +7 one up, 0x0887DD30 (fighter, 0x55), 0x0887335C (its
 * owner (+92)), 0x0886B144 (fighter, 1), 0x0886E3CC (owner, 9, 4) and (fighter, 9, 4); then 0x08861848
 * (0x20 frame). */
SFA_FUNC(089A1968, if_77_dd30_335c_b144_two_e3cc) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x55; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92); f_0887335C(c);
        ARG(0) = c->r[16]; c->r[5] = 1; f_0886B144(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails452(c);
}



void f_0880ABD4(Cpu *c);
void f_08821F58(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);

static void frame_out_tails453(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails453(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, rec): unless its +93 is set, 0x08821F58 and 0x0880ABD4, +2 = 3 and +4..+22 cleared (all but
 * +12, +14), and the rec's +55 and +56 cleared (s0, s1 kept, 0x10 frame). */
SFA_FUNC(088D1F28, unless_93_reset_and_rec) {
    c->r[29] -= 0x10;
    c->r[6] = (uint32_t)S8(ARG(0) + 93);
    *W(c->r[29] + 4) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 8) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0) {
        f_08821F58(c);
        f_0880ABD4(c);
        ARG(0) = 3;
        *H(c->r[17] + 2) = 3;
        static const uint8_t offs[8] = { 22, 20, 18, 16, 10, 8, 6, 4 };
        for (int k = 0; k < 8; k++) *H(c->r[17] + offs[k]) = 0;
        *B(c->r[16] + 55) = 0;
        *H(c->r[16] + 56) = 0;
    }
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[31] = *W(c->r[29] + 8);
    c->r[29] += 0x10;
}

/* (fighter): when its +77 is 1, +77 cleared and the byte at 0x092E124B = 0x18; its count at +82, when
 * set, one down, and at zero its side's bit (1 << +337) set in the byte at 0x092E1233; then 0x08861848
 * (0x20 frame). */
SFA_FUNC(088FBC5C, by_77_1_count_82_mark_side) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 77);
    ARG(1) = 1;
    *W(c->r[29] + 16) = c->r[31];
    int other = ARG(2) != 1;
    ARG(3) = 0x092E0000u;
    if (!other) {
        *B(ARG(0) + 77) = 0;
        ARG(2) = 0x18;
        ARG(3) += 0x1228;
        *B(ARG(3) + 35) = 0x18;
    }
    ARG(2) = (uint32_t)S16(ARG(0) + 82);
    int none = ARG(2) == 0;
    ARG(2) -= 1;
    if (!none) {
        ARG(3) = ARG(2) << 16;
        *H(ARG(0) + 82) = (uint16_t)ARG(2);
        ARG(2) = (uint32_t)((int32_t)ARG(3) >> 16);
        int run = ARG(2) != 0;
        ARG(3) = 0x092E0000u;
        if (!run) {
            ARG(2) = (uint32_t)S8(ARG(0) + 337);
            ARG(3) += 0x1228;
            c->r[8] = (uint32_t)S8(ARG(3) + 11);
            ARG(1) <<= (ARG(2) & 31);
            ARG(1) = c->r[8] | ARG(1);
            *B(ARG(3) + 11) = (uint8_t)ARG(1);
        }
    }
    f_08861848(c);
    frame_out_tails453(c);
}

/* (fighter): the handler for its +7 called, from the table at 0x08A644EC (then 0x0886DDCC) when its
 * +192 is 2, else from the one at 0x08A644D0 (then 0x0886DEC8) (0x20 frame). */
SFA_FUNC(0891BA1C, step_7_by_192_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) <<= 2;
    if (c->r[5] == 2) {
        c->r[5] = 0x08A644ECu;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else {
        c->r[5] = 0x08A644D0u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; f_0886DEC8(c);
    }
    frame_s0_out_tails453(c);
}



void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_088370D8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DB94(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887DF88(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D2E54(Cpu *c);
void f_088D3B64(Cpu *c);
void f_088D3B88(Cpu *c);

static void frame_out_tails454(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails454(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails454(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +262 = 1, its speeds (+96, +104, +108 from the 12 bytes for its +194 at
 * a table, +100 = 0xC0000), then 0x088616EC (fighter, 0x22 + +194) (0x20 frame). Two copies. */
static void up_262_leap_by_194_16ec_22_at(Cpu *c, uint32_t table, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    ARG(1) += 1;
    ARG(3) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    c->r[8] = ARG(2) + ARG(2);
    *B(ARG(0) + 262) = 1;
    ARG(1) = ARG(2) + c->r[8];
    ARG(3) = table;
    ARG(1) <<= 2;
    ARG(1) += ARG(3);
    ARG(3) = *W(ARG(1));
    c->r[8] = 0xC0000;
    *W(ARG(0) + 96) = ARG(3);
    *W(ARG(0) + 100) = 0xC0000;
    ARG(3) = *W(ARG(1) + 4);
    *W(ARG(0) + 104) = ARG(3);
    ARG(2) += 0x22;
    ARG(3) = *W(ARG(1) + 8);
    ARG(1) = ARG(2) & 0xFFFF;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 108) = ARG(3); c->r[31] = back; f_088616EC(c);
    frame_out_tails454(c);
}

/* (obj): step (+4) one up, its picture from its owner's (+88) (+14, +24, at its x +18 and y +22), +12
 * cleared, +86 = 5, then 0x0887DF88 (obj, 0x48 when its +3 is 5, else 0x49) (0x20 frame). Two
 * copies. */
static void copy_owner_picture_df88_at(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(2) + 14);
    *B(ARG(0) + 14) = (uint8_t)ARG(1);
    ARG(1) = *H(ARG(2) + 24);
    *B(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 22);
    ARG(2) = *B(ARG(0) + 3);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(3) = 5;
    ARG(1) = 5;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 86) = 5;
    if (ARG(2) == 5) { ARG(1) = 0x48; c->r[31] = b1; f_0887DF88(c); }
    else { ARG(1) = 0x49; c->r[31] = b2; f_0887DF88(c); }
    frame_out_tails454(c);
}

/* (obj): shown (+1) by the byte at its owner's (+88) record (+296) +k; when shown and its +78 already
 * holds that byte, 0x088D3B88 (obj, 0x08AAE47C), else +78 takes it and 0x088D3B64 (obj, 0x08AAE47C,
 * it); when hidden, +78 cleared too (0x20 frame). Two copies. */
static void shown_by_record_byte_at(Cpu *c, uint32_t k, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 88);
    ARG(3) = *W(ARG(2) + 296);
    ARG(3) = *B(ARG(3) + k);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = 0x08AAE47Cu;
    if (ARG(3) == 0) {
        *B(ARG(0) + 1) = 0;
        *B(ARG(0) + 78) = 0;
        frame_out_tails454(c);
        return;
    }
    ARG(3) = 1;
    *B(ARG(0) + 1) = 1;
    ARG(3) = *W(ARG(2) + 296);
    c->r[8] = (uint32_t)S8(ARG(0) + 78);
    ARG(3) = *B(ARG(3) + k);
    if (c->r[8] != ARG(3)) {
        *B(ARG(0) + 78) = (uint8_t)ARG(3);
        ARG(2) = *W(ARG(2) + 296);
        ARG(2) = *B(ARG(2) + k); c->r[31] = b[1]; f_088D3B64(c);
    } else {
        c->r[31] = b[0]; f_088D3B88(c);
    }
    frame_out_tails454(c);
}

/* (fighter): +196 one up, 0x0887D144, 0x0886D468, 0x088370D8, +837, +123 and +10 cleared, +82 the
 * half-word for its +194 at 0x08A927E4, then 0x088616EC (fighter, 0x1F + +194) (0x20 frame). */
SFA_FUNC(0897FBB8, up_196_three_calls_16ec_1f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 196) = (uint8_t)c->r[5]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16] + 0x334;
    *B(ARG(0) + 17) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = 0x08A90000u;
    *B(c->r[16] + 123) = 0;
    c->r[5] = ARG(0) + ARG(0);
    c->r[6] += 0x27E4;
    *B(c->r[16] + 10) = 0;
    c->r[5] += c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5]);
    ARG(0) += 0x1F;
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails454(c);
}

/* (fighter): when its +76 is set, +196 one up, +237 = 1 when +81 is set (else -1) and 0x0887FD2C
 * (fighter, -0x1E, 0x51); then 0x08861848 (0x20 frame). */
SFA_FUNC(0897FC34, if_76_196_fd2c_51) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails454(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    c->r[5] = (uint32_t)S8(c->r[16] + 81);
    ARG(0) += 1;
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
    *B(c->r[16] + 237) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFE2u;
    c->r[6] = 0x51; f_0887FD2C(c);
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails454(c);
}

/* (fighter): 0x08862004; when it says so, step 2, +282 and +73 cleared, it lands (y +20 its floor
 * +132), x (+16) to its whole pixel, 0x0887C614 and 0x0886163C (fighter, 0x11); else 0x08861848 (0x20
 * frame). */
SFA_FUNC(089802B4, f2004_land_whole_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails454(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 2;
    *B(c->r[16] + 7) = 2;
    *B(c->r[16] + 282) = 0;
    ARG(0) <<= 16;
    c->r[5] = 0xFFFF0000u;
    c->r[6] = *W(c->r[16] + 16);
    *B(c->r[16] + 73) = 0;
    ARG(0) &= c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[6] & c->r[5];
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
    frame_s0_out_tails454(c);
}

/* (fighter): +7 one up, 0x0887D144, 0x0886D468, 0x088370D8, +100 and +108 cleared, +827 the byte for
 * its +194 at 0x08A9C0B4, then 0x088616EC (fighter, +827) (0x20 frame). */
SFA_FUNC(089A08DC, up_three_calls_827_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A9C0B4u;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    ARG(0) += c->r[5];
    ARG(0) = *B(ARG(0));
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 7) = (uint8_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[5] + 7);
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; f_088616EC(c);
    frame_s0_out_tails454(c);
}

/* (fighter): when its +77 is set, +7 one up, it steps 0x20 forward (x +18, its way +11), 0x08861848 and
 * 0x0886DDCC; else 0x08861848 and 0x0886DEC8 (0x20 frame). */
SFA_FUNC(089A1B74, if_77_step_20_ddcc_or_dec8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DEC8(c);
        frame_s0_out_tails454(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[5] != 0 ? 0x20 : 0xFFFFFFE0u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_08861848(c);
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails454(c);
}

/* (fighter): v0 = 1 when bit 7 of its +386 is clear and 0x0886BF84 says so; then steps 1, 0, 7, 0,
 * +236 = 14, facing (+11) from +697 and 0x0886DB94 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AA8F0, unless_386_if_bf84_steps_db94) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)ARG(1) >= 0) {
        ARG(0) = c->r[16]; f_0886BF84(c);
        int yes = c->r[2] != 0;
        ARG(0) = 1;
        if (yes) {
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            *B(c->r[16] + 7) = 0;
            ARG(0) = 0xE;
            ARG(1) = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 236) = 0xE;
            *B(c->r[16] + 11) = (uint8_t)ARG(1);
            ARG(0) = c->r[16]; f_0886DB94(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails454(c);
}

SFA_FUNC(089B1538, up_262_leap_by_194_16ec_22_b) { up_262_leap_by_194_16ec_22_at(c, 0x08AA3C8Cu, 0x089B159Cu); }

SFA_FUNC(089B3604, copy_owner_picture_df88_b) { copy_owner_picture_df88_at(c, 0x089B365Cu, 0x089B3670u); }

SFA_FUNC(089C4C04, shown_by_record_10) {
    static const uint32_t b[2] = { 0x089C4C48u, 0x089C4C60u };
    shown_by_record_byte_at(c, 10, b);
}

SFA_FUNC(089C4C80, shown_by_record_11) {
    static const uint32_t b[2] = { 0x089C4CC4u, 0x089C4CDCu };
    shown_by_record_byte_at(c, 11, b);
}

/* (obj): when the byte at its record's (+296) +11 is 1..8 and not already its +142, +142 takes it and
 * 0x088D2E54 (the owner (+88)'s +92, the byte for it at 0x08AB18A7); a zero clears +142 (0x20
 * frame). */
SFA_FUNC(089C5BF4, set_142_by_record_11_2e54) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 296);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) = *B(ARG(1) + 11) & 0xFF;
    ARG(3) = (int32_t)ARG(1) < 9;
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = *W(ARG(2) + 92);
    if (ARG(3) != 0) {
        if (ARG(1) == 0) *B(ARG(0) + 142) = 0;
        else {
            ARG(3) = (uint32_t)S8(ARG(0) + 142);
            int same = ARG(3) == ARG(1);
            ARG(3) = ARG(1) - 1;
            if (!same) {
                *B(ARG(0) + 142) = (uint8_t)ARG(1);
                ARG(1) = 0x08AB18A8u;
                ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(3) + ARG(1);
                ARG(3) <<= 16;
                ARG(1) = *B(ARG(0));
                ARG(0) = ARG(2); f_088D2E54(c);
            }
        }
    }
    frame_out_tails454(c);
}

/* (obj): its step (+4) = 2 once the round clock (the half-word at 0x09358BE2) reaches its +119 or bit 7
 * of its +75 is set; until then 0x088219B0 and 0x088215C4 (0x20 frame). */
SFA_FUNC(089D96F8, until_clock_119_show) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 119);
    c->r[6] = 0x09358BE0u;
    c->r[6] = (uint32_t)S16(c->r[6] + 2);
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int stop = (int32_t)ARG(0) < 0;
        ARG(0) = 2;
        if (!stop) {
            ARG(0) = c->r[16]; f_088219B0(c);
            ARG(0) = c->r[16]; f_088215C4(c);
            frame_s0_out_tails454(c);
            return;
        }
    } else ARG(0) = 2;
    *B(c->r[16] + 4) = 2;
    frame_s0_out_tails454(c);
}



void f_0880ABD4(Cpu *c);
void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_0882235C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E294(Cpu *c);
void f_088D3724(Cpu *c);

static void frame_out_tails455(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails455(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (rec): its count at +18 one down; once below zero, 0x0882235C (with the count), +6 one up, +18 =
 * 0xB4, the byte at 0x092E891B = 4, a new object 0x08822EAC (0x92, 0) and 0x0880ABD4 (0x20 frame). */
SFA_FUNC(088D1B30, count_18_spawn_92) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        f_0882235C(c);
        ARG(0) = *H(c->r[16] + 6) + 1u;
        c->r[5] = 0xB4;
        *H(c->r[16] + 6) = (uint16_t)ARG(0);
        *H(c->r[16] + 18) = 0xB4;
        c->r[5] = 0x092E88A0u;
        ARG(0) = 4;
        *B(c->r[5] + 123) = 4;
        ARG(0) = 0x92;
        c->r[5] = 0; f_08822EAC(c);
        f_0880ABD4(c);
    }
    frame_s0_out_tails455(c);
}

/* (fighter): 0x088D3724 (fighter, the midpoint of +714/+716, of +718/+720, 13, 0xFF, 1) (0x30 frame). */
SFA_FUNC(088D3850, d3724_at_midpoint) {
    c->r[29] -= 0x30;
    ARG(1) = (uint32_t)S16(ARG(0) + 714);
    ARG(2) = (uint32_t)S16(ARG(0) + 716);
    ARG(1) -= ARG(2);
    c->r[8] = (uint32_t)((int32_t)ARG(1) >> 1);
    ARG(3) = (uint32_t)S16(ARG(0) + 718);
    c->r[8] >>= 31;
    c->r[9] = (uint32_t)S16(ARG(0) + 720);
    ARG(1) += c->r[8];
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 1);
    ARG(3) -= c->r[9];
    ARG(1) += ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 1);
    ARG(2) >>= 31;
    ARG(2) = ARG(3) + ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 1);
    ARG(2) += c->r[9];
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(1);
    ARG(2) = (uint32_t)(int32_t)(int16_t)ARG(2);
    ARG(3) = 0xD;
    c->r[8] = 0xFF;
    *W(c->r[29] + 32) = c->r[31];
    c->r[9] = 1; f_088D3724(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): its count at the byte +82 one down; once below zero, +7 one up, all four speeds halved and
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0891C38C, count_82b_halve_speeds) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)S8(ARG(1)) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1)) = (uint8_t)ARG(2);
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 7);
        ARG(2) = *W(ARG(0) + 96);
        ARG(1) += 1;
        ARG(3) = *W(ARG(0) + 104);
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 1);
        ARG(2) = *W(ARG(0) + 100);
        *W(ARG(0) + 96) = ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 1);
        ARG(3) = *W(ARG(0) + 108);
        *W(ARG(0) + 104) = ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(2) >> 1);
        *W(ARG(0) + 100) = ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 1);
        *W(ARG(0) + 108) = ARG(1); f_08861848(c);
    }
    frame_out_tails455(c);
}

/* (obj, x): while the byte at 0x092E1252 is set, steps 2, 0, 0, 0; else the handler the table at
 * 0x08A6DD4C holds for its +5, called with (obj, x), then 0x08821424 (0x20 frame). */
SFA_FUNC(089335C4, by_1252_reset_or_step_5) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(0x092E1228u + 42);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        frame_s0_out_tails455(c);
        return;
    }
    c->r[5] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[6] = 0x08A6DD4Cu;
    ARG(0) = (ARG(0) << 2) + c->r[6];
    c->r[6] = *W(ARG(0));
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[6]);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails455(c);
}

/* (obj, owner): it moves (x +16 by +96, y +20 by +100, +100 by +108); once y (+22) is no more than
 * 0x55 below the owner's floor (+132), +5 one up and +82 = 4; then 0x088219B0 (0x20 frame). */
SFA_FUNC(0893363C, fall_to_owner_floor_19b0) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    c->r[8] = *W(ARG(0) + 20);
    ARG(2) += ARG(3);
    ARG(3) = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 108);
    c->r[8] += ARG(3);
    *W(ARG(0) + 20) = c->r[8];
    ARG(2) = ARG(3) + ARG(2);
    *W(ARG(0) + 100) = ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 132);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) += 0x55;
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        ARG(2) = 4;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        *H(ARG(0) + 82) = 4;
    }
    f_088219B0(c);
    frame_out_tails455(c);
}

/* (obj, x): its step (+4) = 2 while the byte at 0x092E1252 is set or x's +338 is not its +127; else the
 * handler the table at 0x08A76740 holds for its +3, called with (obj, x) (0x20 frame). */
SFA_FUNC(08948368, by_1252_338_reset_or_step_3) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(1);
    ARG(1) = 0x092E1228u;
    ARG(3) = (uint32_t)S8(ARG(1) + 42);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(2);
    int go = 0;
    if (ARG(3) == 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 338);
        ARG(3) = (uint32_t)S8(ARG(1) + 127);
        go = ARG(2) == ARG(3);
        ARG(2) = ARG(0);
    }
    if (!go) { ARG(0) = 2; *B(ARG(1) + 4) = 2; frame_out_tails455(c); return; }
    ARG(0) = *B(ARG(1) + 3);
    ARG(3) = 0x08A76740u;
    ARG(0) = (ARG(0) << 2) + ARG(3);
    ARG(3) = *W(ARG(0));
    ARG(0) = ARG(1);
    ARG(1) = ARG(2); rt_call_indirect(c, ARG(3));
    frame_out_tails455(c);
}

/* (obj): its count at +82 one down (at zero +5 one up and +82 = 0x78); then it, its owner (+88) and
 * the owner's +92 all move by +96 along x (+16), its way (+11). */
SFA_FUNC(089799DC, count_82_push_three) {
    ARG(3) = *W(ARG(0) + 88);
    ARG(1) = (uint32_t)S16(ARG(0) + 82);
    ARG(2) = *W(ARG(3) + 92);
    ARG(1) -= 1;
    c->r[8] = ARG(1) << 16;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    c->r[8] = (uint32_t)((int32_t)c->r[8] >> 16);
    ARG(1) = *W(ARG(0) + 96);
    if (c->r[8] == 0) {
        c->r[8] = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)c->r[8];
        *H(ARG(0) + 82) = 0x78;
    }
    c->r[8] = *B(ARG(0) + 11);
    if (c->r[8] == 0) ARG(1) = 0 - ARG(1);
    c->r[8] = *W(ARG(0) + 16) + ARG(1);
    *W(ARG(0) + 16) = c->r[8];
    ARG(0) = *W(ARG(3) + 16) + ARG(1);
    *W(ARG(3) + 16) = ARG(0);
    ARG(0) = *W(ARG(2) + 16) + ARG(1);
    *W(ARG(2) + 16) = ARG(0);
}

/* (fighter): 0x08861848; facing (+11) = +76 ^ +78; then when its +77 is set, +77 cleared and its count
 * at +82 one down, and once below zero +7 one up and 0x088616EC (fighter, 0x25 + +194) (0x20 frame). */
SFA_FUNC(0897DD28, f61848_face_by_76_78_count_82) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = (uint32_t)S8(c->r[16] + 78);
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) ^= c->r[5];
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        *B(c->r[16] + 77) = 0;
        ARG(0) -= 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = (uint32_t)S8(c->r[16] + 194);
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            c->r[5] = (c->r[5] + 0x25) & 0xFFFF;
            ARG(0) = c->r[16]; f_088616EC(c);
        }
    }
    frame_s0_out_tails455(c);
}

/* (fighter): 0x08861848; then unless its +76 is set, +7 one up, +76, +237 and +196 cleared,
 * 0x0886E294 and +573 = 4 unless its +81 is set (then the byte for its +194 at 0x08A926CC) (0x20
 * frame). */
SFA_FUNC(0897DEE8, f61848_unless_76_e294_573_26cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 76) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 196) = 0;
        ARG(0) = c->r[16]; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 81);
        int clear = ARG(0) == 0;
        ARG(0) = 4;
        if (!clear) {
            ARG(0) = (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A926CCu;
            ARG(0) += c->r[5];
            ARG(0) = (uint32_t)S8(ARG(0));
        }
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails455(c);
}



void f_0880AA74(Cpu *c);
void f_08821044(Cpu *c);
void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_08821AA8(Cpu *c);
void f_08823338(Cpu *c);
void f_088233BC(Cpu *c);
void f_0882E138(Cpu *c);
void f_088370D8(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886D468(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887D144(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0893A760(Cpu *c);
void f_0893A7E4(Cpu *c);

static void frame_out_tails456(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails456(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails456(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +7 one up, +262 = 1, +828 cleared, its speeds set (+96 0x90000, +100 0x60000, +104
 * -0x2800, +108 -0x3C00), 0x0887D144, 0x0886D468, 0x088370D8, then 0x088616EC (fighter, 0x3C) (0x20
 * frame). */
SFA_FUNC(089A127C, up_262_leap_three_calls_16ec_3c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16] + 0x334;
    *B(ARG(0) + 8) = 0;
    ARG(0) = 0x90000;
    *W(c->r[16] + 96) = 0x90000;
    ARG(0) = 0x60000;
    c->r[5] = 0xFFFFD800u;
    *W(c->r[16] + 100) = 0x60000;
    ARG(0) = 0xFFFFC400u;
    *W(c->r[16] + 104) = 0xFFFFD800u;
    *W(c->r[16] + 108) = 0xFFFFC400u;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x3C; f_088616EC(c);
    frame_s0_out_tails456(c);
}

/* (fighter, obj): its count at +82 one down; once below zero, step 3, 0x0882E138, the obj shown (+1),
 * +10 = 0xFF, +82 = 0x3E and +825 cleared (s0, s1 kept, 0x20 frame). (A copy of 0x088F6328.) */
SFA_FUNC(089A9738, count_82_step_3_e138_show_b) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] -= 1;
    c->r[17] = ARG(0);
    c->r[7] = c->r[6] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    ARG(0) = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = 3;
        *B(c->r[17] + 7) = 3;
        ARG(0) = c->r[17]; f_0882E138(c);
        ARG(0) = 1;
        *B(c->r[16] + 1) = 1;
        ARG(0) = 0xFF;
        c->r[5] = 0x3E;
        *B(c->r[17] + 10) = 0xFF;
        *H(c->r[17] + 82) = 0x3E;
        ARG(0) = c->r[17] + 0x334;
        *B(ARG(0) + 5) = 0;
    }
    tail_s0_s1_tails456(c);
}

/* (fighter): its count at +825 one up, kept below 4; at zero, 0x0887DD30 (fighter, 0x68 when bit 3 of
 * its +82 is set, else 0x6A) and 0x0886E3CC (its owner (+92), 9, 4) (0x20 frame). (A copy of
 * 0x088F6958.) */
SFA_FUNC(089A9D68, count_825_dd30_e3cc_b) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S8(c->r[5] + 5) + 1;
    *B(c->r[5] + 5) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 5);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] & 3;
    *B(c->r[5] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 5);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 82) & 8;
        ARG(0) = 0x6A;
        if (c->r[5] != 0) ARG(0) = 0x68;
        c->r[5] = ARG(0) & 0xFFFF;
        ARG(0) = c->r[16]; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
    }
    frame_s0_out_tails456(c);
}

/* (list, obj): adds obj to the first free slot (+40, +44, +48, +52) of the chain of records from the
 * list's +40 whose kind (+2) matches the obj's; stops at a record of another kind. */
SFA_FUNC(089CAD50, chain_add_by_kind) {
    ARG(2) = *W(ARG(0) + 40);
    if (ARG(2) == 0) { *W(ARG(0) + 40) = ARG(1); return; }
    ARG(0) = *B(ARG(1) + 2);
    ARG(3) = *B(ARG(2) + 2);
    if (ARG(0) != ARG(3)) return;
    ARG(3) = *W(ARG(2) + 40);
    for (;;) {
        if (ARG(3) == 0) { *W(ARG(2) + 40) = ARG(1); return; }
        c->r[8] = *W(ARG(2) + 44);
        if (c->r[8] == 0) { *W(ARG(2) + 44) = ARG(1); return; }
        c->r[8] = *W(ARG(2) + 48);
        if (c->r[8] == 0) { *W(ARG(2) + 48) = ARG(1); return; }
        c->r[8] = *W(ARG(2) + 52);
        if (c->r[8] == 0) { *W(ARG(2) + 52) = ARG(1); return; }
        ARG(2) = ARG(3);
        ARG(3) = *B(ARG(2) + 2);
        if (ARG(0) != ARG(3)) return;
        ARG(3) = *W(ARG(2) + 40);
    }
}

/* (obj): the object kept at 0x09525E04 (when the byte at 0x09525E00 says one is) let go with
 * 0x088233BC; a new one 0x08823338 (0xD, 0x1A) kept there, the byte set, the byte at 0x08E7596E = 1 and
 * its step (+4) = 2 (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089DB5BC, replace_5e04_spawn_d_1a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = 0x09520000u;
    c->r[5] = *B(c->r[18] + 24064);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = 0x09520000u;
    if (c->r[5] != 0) { ARG(0) = *W(c->r[17] + 24068); f_088233BC(c); }
    ARG(0) = 0xD;
    c->r[5] = 0x1A; f_08823338(c);
    ARG(0) = 1;
    *W(c->r[17] + 24068) = c->r[2];
    *B(c->r[18] + 24064) = 1;
    ARG(0) = 0x08E75910u;
    c->r[5] = 1;
    *B(ARG(0) + 94) = 1;
    ARG(0) = 2;
    *B(c->r[16] + 4) = 2;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj, rec): while the rec's +2 is below its +119, at its owner's (+88) place moved by +108 and +104
 * and 0x08821424; then its step (+4) one up (0x20 frame). */
SFA_FUNC(089DBA1C, follow_owner_until_119) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    int wait = ARG(1) != 0;
    ARG(1) = ARG(0);
    if (!wait) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        frame_out_tails456(c);
        return;
    }
    ARG(0) = *W(ARG(1) + 88);
    ARG(2) = *W(ARG(1) + 108);
    ARG(3) = (uint32_t)S16(ARG(0) + 18);
    c->r[8] = *W(ARG(1) + 104);
    ARG(2) = ARG(3) + ARG(2);
    *H(ARG(1) + 18) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(0) = ARG(1);
    ARG(2) += c->r[8];
    *H(ARG(1) + 22) = (uint16_t)ARG(2); f_08821424(c);
    frame_out_tails456(c);
}

/* (obj): y (+20) by +100; once y (+22) is above its +114, +5 one up and its speeds swap round (+100
 * from +96, +108 from +104, +96 and +104 cleared, +88 the negated new +100); then 0x08821AA8 (0x20
 * frame). */
SFA_FUNC(089DBD98, rise_to_114_swap_speeds) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = (uint32_t)S16(ARG(0) + 114);
    ARG(1) += ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(3);
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 5);
        ARG(2) = *W(ARG(0) + 96);
        ARG(1) += 1;
        *W(ARG(0) + 100) = ARG(2);
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(1) = *W(ARG(0) + 104);
        ARG(2) = *W(ARG(0) + 100);
        *W(ARG(0) + 108) = ARG(1);
        *W(ARG(0) + 104) = 0;
        ARG(1) = 0 - ARG(2);
        *W(ARG(0) + 96) = 0;
        ARG(2) = ARG(0) + 0x58;
        *W(ARG(2)) = ARG(1);
    }
    f_08821AA8(c);
    frame_out_tails456(c);
}

/* (rec): its count at +18 one down; once below zero, +6 cleared and +4 one up (set to 5 instead unless
 * its +114 is 7 or 0x12), 0x0880AA74 and the byte at 0x092E891B cleared (0x10 frame). */
SFA_FUNC(088D1BF4, count_18_next_by_114) {
    c->r[29] -= 0x10;
    c->r[5] = (uint32_t)S16(ARG(0) + 18) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29]) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 114);
        c->r[6] = 7;
        int seven = c->r[5] == 7;
        c->r[6] = 0x12;
        int up = seven;
        if (!seven) {
            int other = c->r[5] != 0x12;
            c->r[5] = 5;
            up = !other;
        }
        if (up) {
            c->r[5] = *H(ARG(0) + 4);
            *H(ARG(0) + 6) = 0;
            c->r[5] += 1;
            *H(ARG(0) + 4) = (uint16_t)c->r[5];
        } else {
            *H(ARG(0) + 4) = 5;
            *H(ARG(0) + 6) = 0;
        }
        f_0880AA74(c);
        ARG(0) = 0x092E88A0u;
        *B(ARG(0) + 123) = 0;
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (fighter): 0x08861848; when its +77 is set, +7 one up, +77 cleared, it turns round (+11 flipped), y
 * (+22) 0x27 less and x (+18) 0x11 forward its new way; then 0x0886DDCC (0x20 frame). */
SFA_FUNC(088FB060, f61848_if_77_turn_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 22);
        c->r[5] ^= 1;
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) -= 0x27;
        c->r[5] = *B(c->r[16] + 11);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[5] != 0 ? 0xFFFFFFEFu : 0x11u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails456(c);
}

/* (fighter): when bit 7 of its +75 is set, step 11 and 0x088616EC (fighter, 0x18); else, when its +76
 * and +77 are clear and a direction of 0x70 is held (+760), +7 one up and 0x088616EC (fighter, 0x15);
 * otherwise 0x08861848 (0x20 frame). */
SFA_FUNC(088FE9A8, by_75_or_dir_16ec_18_15) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int neg = (int32_t)ARG(1) < 0;
    ARG(1) = 0xB;
    if (neg) {
        *B(ARG(0) + 7) = 0xB;
        ARG(1) = 0x18; f_088616EC(c);
        frame_out_tails456(c);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 76);
    ARG(2) = (uint32_t)S8(ARG(0) + 77);
    ARG(1) |= ARG(2);
    if (ARG(1) != 0) { f_08861848(c); frame_out_tails456(c); return; }
    ARG(1) = *H(ARG(0) + 760) & 0x70;
    if (ARG(1) == 0) { f_08861848(c); frame_out_tails456(c); return; }
    ARG(2) = *B(ARG(0) + 7);
    ARG(1) = 0x15;
    ARG(2) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(2); f_088616EC(c);
    frame_out_tails456(c);
}

/* (obj): 0x08821044; once y (+22) is above its owner's (+88) floor (+132), 0x0886E3CC (its +92, 8, 12),
 * step (+4) one up, y set to the floor (+20 cleared), 0x0893A760 and 0x0893A7E4 twice; then
 * 0x088219B0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0893AE88, f1044_to_owner_floor_a760) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 8; c->r[6] = 0xC; f_0886E3CC(c);
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; f_0893A760(c);
        ARG(0) = c->r[16]; f_0893A7E4(c);
        ARG(0) = c->r[16]; f_0893A7E4(c);
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    tail_s0_s1_tails456(c);
}

/* (fighter): step 1, +640 cleared, 0x0886D468, 0x088370D8, 0x0887D144, +104 = -0x8000, +108 = -0x5000,
 * +96 and +100 from the 8 bytes for its +194 at 0x08A76330, then 0x088616EC (fighter, 0x18) (0x20
 * frame). */
SFA_FUNC(08945380, start_three_calls_leap_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 640) = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0886D468(c);
    ARG(0) = c->r[16]; f_088370D8(c);
    ARG(0) = c->r[16]; f_0887D144(c);
    ARG(0) = 0xFFFF8000u;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 104) = 0xFFFF8000u;
    ARG(0) = c->r[5] << 3;
    c->r[5] = 0x08A76330u;
    c->r[6] = 0xFFFFB000u;
    *W(c->r[16] + 108) = 0xFFFFB000u;
    c->r[5] = ARG(0) + c->r[5];
    c->r[6] = *W(c->r[5]);
    *W(c->r[16] + 96) = c->r[6];
    c->r[6] = *W(c->r[5] + 4);
    ARG(0) = c->r[16];
    c->r[5] = 0x18;
    *W(c->r[16] + 100) = c->r[6]; f_088616EC(c);
    frame_s0_out_tails456(c);
}



void f_0880A6CC(Cpu *c);
void f_0880AA74(Cpu *c);
void f_0880ABD4(Cpu *c);
void f_08821424(Cpu *c);
void f_0882324C(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_089A0454(Cpu *c);
void f_089A04A4(Cpu *c);

static void frame_out_tails457(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails457(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): step (+4) one up, +24 from its owner's (+88), +3 the owner's +338, +12 = 1, +13 = 0x15 + its
 * +78, +14 cleared, x (+18) the half-word for the owner's +337 in a table (0x10 more when its +78 is
 * set) and y (+22) 0xD2. Two copies. */
static void picture_by_owner_side_at(Cpu *c, uint32_t table) {
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = *H(ARG(2) + 24);
    ARG(3) = (uint32_t)S8(ARG(0) + 78);
    *H(ARG(0) + 24) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 338);
    *B(ARG(0) + 3) = (uint8_t)ARG(1);
    *B(ARG(0) + 12) = 1;
    ARG(1) = ARG(3) + 0x15;
    *B(ARG(0) + 13) = (uint8_t)ARG(1);
    *B(ARG(0) + 14) = 0;
    ARG(1) = (uint32_t)S8(ARG(2) + 337);
    ARG(2) = table;
    ARG(1) += ARG(1);
    ARG(1) += ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1));
    if (ARG(3) != 0) ARG(1) += 0x10;
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    *H(ARG(0) + 22) = 0xD2;
}

/* (obj, rec): once the rec's +2 reaches its +119, its step (+4) one up; until then the handler a table
 * holds for its +5, called with (obj, rec), then fn (0x20 frame). Three copies. */
static void until_119_step_5_then_at(Cpu *c, uint32_t table, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119);
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    *W(c->r[29] + 16) = c->r[16];
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = ARG(1);
    if (ARG(2) == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out_tails457(c);
        return;
    }
    ARG(1) = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    ARG(2) = table;
    ARG(0) = (ARG(0) << 2) + ARG(2);
    ARG(2) = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = b1; rt_call_indirect(c, ARG(2));
    ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    frame_s0_out_tails457(c);
}

SFA_FUNC(089B3C28, picture_by_owner_side_b) { picture_by_owner_side_at(c, 0x08AA3E5Cu); }

/* (fighter): +7 one up, +262 = 1, +825 and +820 cleared, +82 = 0x20 when its +826 is 3 (else 1),
 * 0x0886CA2C (fighter, 3), 0x08837098, 0x089A0454, 0x089A04A4, then 0x088616EC (fighter, 15) (0x20
 * frame). */
SFA_FUNC(089A05C0, up_262_82_by_826_four_calls) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    ARG(0) = 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 262) = 1;
    c->r[5] = c->r[16] + 0x334;
    *B(c->r[5] + 5) = 0;
    c->r[6] = (uint32_t)S8(c->r[5] + 6);
    *H(c->r[5]) = 0;
    c->r[5] = 3;
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] != 3) *H(c->r[16] + 82) = 1;
    else { ARG(0) = 0x20; *H(c->r[16] + 82) = 0x20; }
    ARG(0) = c->r[16]; c->r[5] = 3; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = c->r[16]; f_089A0454(c);
    ARG(0) = c->r[16]; f_089A04A4(c);
    ARG(0) = c->r[16]; c->r[5] = 0xF; f_088616EC(c);
    frame_s0_out_tails457(c);
}

/* (obj): it moves (x +16 by +96, +96 by +104, y +20 by +100, +100 by +108), its count at +82 one down
 * and at zero +5 one up; then 0x08821424 (0x20 frame). */
SFA_FUNC(089A92D8, move_count_82_up_1424) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    c->r[8] = *W(ARG(0) + 20);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    ARG(2) = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = *W(ARG(0) + 108);
    ARG(3) = c->r[8] + ARG(2);
    c->r[8] = (uint32_t)S16(ARG(0) + 82);
    *W(ARG(0) + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    ARG(2) = c->r[8] - 1;
    *W(ARG(0) + 100) = ARG(1);
    ARG(1) = (uint32_t)(int32_t)(int16_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 5) + 1u;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
    }
    f_08821424(c);
    frame_out_tails457(c);
}

/* (obj): 0x0882324C when its +139 is not its owner's (+88) owner's +139; else +24 from its owner and,
 * unless the byte at 0x092E124D is set, the handler the table at 0x08AB5FBC holds for its step (+4),
 * called (0x20 frame). */
SFA_FUNC(089CAE50, by_owner_139_step_4_5fbc) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 88);
    ARG(2) = (uint32_t)S8(ARG(0) + 139);
    ARG(3) = *W(ARG(1) + 88);
    ARG(3) = (uint32_t)S8(ARG(3) + 139);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != ARG(3)) { f_0882324C(c); frame_out_tails457(c); return; }
    ARG(1) = *H(ARG(1) + 24);
    ARG(2) = 0x092E0000u;
    *H(ARG(0) + 24) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 0x1228;
    ARG(1) = (uint32_t)S8(ARG(1) + 37);
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 4);
        ARG(2) = 0x08AB5FBCu;
        ARG(1) = (ARG(1) << 2) + ARG(2);
        ARG(1) = *W(ARG(1));
        rt_call_indirect(c, ARG(1));
    }
    frame_out_tails457(c);
}

SFA_FUNC(089DB904, until_119_step_5_6c8c_1424) { until_119_step_5_then_at(c, 0x08AB6C8Cu, f_08821424, 0x089DB968u, 0x089DB970u); }

SFA_FUNC(089DBCE0, until_119_step_5_6c94_1424) { until_119_step_5_then_at(c, 0x08AB6C94u, f_08821424, 0x089DBD44u, 0x089DBD4Cu); }

/* The end of a routine with s0..s2 kept in a 0x30 frame (s0 a record, s1 a counter record, s2 a
 * picture): 0x0880A6CC (0x08A00194, 2, 0x60, 0xA0, 3) and (s2, 2, 0x88, 0xB0, 3); then s1's count at
 * +18 one down, and once below zero s1's +6 one up, +18 = 30, s0's +36 cleared and 0x0880AA74. */
SFA_FUNC(088D18DC, tail_two_a6cc_count_18) {
    ARG(0) = 0x08A00000u;
    ARG(1) = 2;
    ARG(2) = 0x60;
    ARG(3) = 0xA0;
    c->r[8] = 3;
    ARG(0) += 0x194; f_0880A6CC(c);
    ARG(0) = c->r[18];
    ARG(1) = 2;
    ARG(2) = 0x88;
    ARG(3) = 0xB0;
    c->r[8] = 3; f_0880A6CC(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 18) - 1;
    ARG(1) = ARG(0) << 16;
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *H(c->r[17] + 6) + 1u;
        ARG(1) = 0x1E;
        *H(c->r[17] + 6) = (uint16_t)ARG(0);
        *H(c->r[17] + 18) = 0x1E;
        *B(c->r[16] + 36) = 0; f_0880AA74(c);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (obj): while its +93 is clear, +4 one up, +6 and +8 cleared and 0x0880ABD4; else its frame (+20) one
 * up, wrapping 8 to 1, and 0x0880A6CC (0x08A001A4, 2, 0x18, 0x70, the frame) (0x30 frame). */
SFA_FUNC(088D1D48, frame_20_a6cc_1a4_or_abd4) {
    c->r[29] -= 0x30;
    ARG(1) = (uint32_t)S8(ARG(0) + 93);
    *W(c->r[29] + 32) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *H(ARG(0) + 4);
        *H(ARG(0) + 6) = 0;
        ARG(1) += 1;
        *H(ARG(0) + 4) = (uint16_t)ARG(1);
        *H(ARG(0) + 8) = 0; f_0880ABD4(c);
    } else {
        ARG(1) = (uint32_t)S16(ARG(0) + 20);
        ARG(2) = 8;
        ARG(1) += 1;
        ARG(3) = ARG(1) << 16;
        *H(ARG(0) + 20) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
        int eight = ARG(1) == 8;
        ARG(1) = 1;
        if (eight) *H(ARG(0) + 20) = 1;
        c->r[8] = (uint32_t)S16(ARG(0) + 20) & 0xFF;
        ARG(0) = 0x08A001A4u;
        ARG(1) = 2;
        ARG(2) = 0x18;
        ARG(3) = 0x70; f_0880A6CC(c);
    }
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): when bit 7 of its +75 is set, step 11 and 0x088616EC (fighter, 0x18); else, when its +76
 * and +77 are clear, its +290 one down and, while bit 7 of that is set, +7 one up and 0x088616EC
 * (fighter, 0x15), once it clears step 11 and 0x088616EC (fighter, 0x18); otherwise 0x08861848 (0x20
 * frame). */
SFA_FUNC(088FEBF4, by_75_or_count_290_16ec) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int to_b = (int32_t)ARG(1) < 0;
    ARG(1) = 0xB;
    if (!to_b) {
        ARG(1) = (uint32_t)S8(ARG(0) + 76);
        ARG(2) = (uint32_t)S8(ARG(0) + 77);
        ARG(1) |= ARG(2);
        if (ARG(1) != 0) { f_08861848(c); frame_out_tails457(c); return; }
        ARG(1) = *H(ARG(0) + 290) - 1u;
        *H(ARG(0) + 290) = (uint16_t)ARG(1);
        ARG(1) = *H(ARG(0) + 290) & 0x80;
        to_b = ARG(1) == 0;
        ARG(1) = 0xB;
        if (!to_b) {
            ARG(2) = *B(ARG(0) + 7);
            ARG(1) = 0x15;
            ARG(2) += 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(2); f_088616EC(c);
            frame_out_tails457(c);
            return;
        }
    }
    *B(ARG(0) + 7) = 0xB;
    ARG(1) = 0x18; f_088616EC(c);
    frame_out_tails457(c);
}

/* (obj): y (+20) by +100 and +100 by +108; once y (+22) is above its floor (+132), set there, +5 one
 * up, the byte at 0x092E124B 8 more and 0x0886E3CC (its owner (+88), 6, 4) (0x20 frame). */
SFA_FUNC(08913848, fall_to_floor_e3cc_6) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(3) = *W(ARG(0) + 100);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += ARG(3);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = *W(ARG(0) + 108);
    c->r[8] = (uint32_t)S16(ARG(0) + 22);
    ARG(3) += ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    *W(ARG(0) + 100) = ARG(3);
    ARG(3) = (int32_t)c->r[8] < (int32_t)ARG(1);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) != 0) {
        ARG(3) = *B(ARG(0) + 5);
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        ARG(1) = ARG(3) + 1;
        *B(ARG(0) + 5) = (uint8_t)ARG(1);
        ARG(0) = 0x092E0000u;
        ARG(1) = ARG(0) + 0x1228;
        ARG(3) = (uint32_t)S8(ARG(1) + 35);
        ARG(0) = ARG(2);
        ARG(2) = ARG(3) + 8;
        *B(ARG(1) + 35) = (uint8_t)ARG(2);
        ARG(1) = 6;
        ARG(2) = 4; f_0886E3CC(c);
    }
    frame_out_tails457(c);
}



void f_08821044(Cpu *c);
void f_08821368(Cpu *c);
void f_088219B0(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863114(Cpu *c);
void f_08864D40(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886D678(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_089A8A18(Cpu *c);

static void frame_out_tails458(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails458(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails458(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044; once y (+22) is above its owner's (+88) floor (+132), +5 one up, y set there (+20
 * cleared) and it leaps toward the owner's +92 (+96 the gap in x +16 >> sh, +100 up, +108 grav); then
 * 0x088219B0 (0x20 frame). Two copies. */
static void leap_toward_owner_92_at(Cpu *c, int sh, uint32_t up, uint32_t grav, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b1; f_08821044(c);
    ARG(1) = *W(c->r[16] + 88);
    ARG(2) = (uint32_t)S16(c->r[16] + 22);
    ARG(3) = (uint32_t)S16(ARG(1) + 132);
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(3);
    ARG(0) = *W(ARG(1) + 92);
    if (ARG(2) != 0) {
        ARG(2) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(2);
        ARG(2) = (uint32_t)S16(ARG(1) + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(2);
        ARG(0) = *W(ARG(0) + 16);
        ARG(1) = *W(ARG(1) + 16);
        ARG(2) = up;
        ARG(0) -= ARG(1);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> sh);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = grav;
        *W(c->r[16] + 100) = up;
        *W(c->r[16] + 108) = grav;
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_088219B0(c);
    frame_s0_out_tails458(c);
}

/* (fighter): its count at +820 one down; unless the byte at 0x092E124C or 0x092E1244 is set, once it
 * runs out +7 one up, 0x089A8A18 (fighter, k) and 0x0886163C (fighter, m); otherwise 0x08861848 (0x20
 * frame). Two copies. */
static void count_820_8a18_163c_at(Cpu *c, uint32_t k, uint32_t m, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *W(c->r[16] + 820) - 1;
    ARG(1) = 0x092E0000u;
    *W(c->r[16] + 820) = ARG(0);
    ARG(0) = ARG(1) + 0x1228;
    ARG(1) = (uint32_t)S8(ARG(0) + 36);
    *W(c->r[29] + 20) = c->r[31];
    int done = 0;
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 28);
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 820);
            done = (int32_t)ARG(0) <= 0;
        }
    }
    if (!done) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); frame_s0_out_tails458(c); return; }
    ARG(1) = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    ARG(1) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(1);
    ARG(1) = k; c->r[31] = b[1]; f_089A8A18(c);
    ARG(0) = c->r[16]; ARG(1) = m; c->r[31] = b[2]; f_0886163C(c);
    frame_s0_out_tails458(c);
}

/* (fighter): y (+20) by +100 and +100 by +108; once it is down to its floor (+132), step 6, y (+22) the
 * floor, +235 and +73 cleared, 0x0887C614 and 0x08861848; before that 0x08861848 only while its
 * +77 is clear (s0 kept, 0x20 frame). Two copies. */
static void fall_land_c614_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *W(c->r[16] + 20);
    ARG(1) = *W(c->r[16] + 100);
    ARG(2) = *W(c->r[16] + 108);
    ARG(0) += ARG(1);
    *W(c->r[16] + 20) = ARG(0);
    ARG(1) += ARG(2);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(2) = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = ARG(1);
    ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(2);
    *W(c->r[29] + 20) = c->r[31];
    int above = ARG(1) != 0;
    ARG(1) = 6;
    if (above) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); }
        frame_s0_out_tails458(c);
        return;
    }
    *B(c->r[16] + 7) = 6;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 235) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0887C614(c);
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861848(c);
    frame_s0_out_tails458(c);
}

/* (obj): 0x08821044; then when it is above its owner's (+88) floor (+132), +5 one up, it stands on that
 * floor, +96 the x distance from the owner to the owner's owner (+92) >> shift and +100, +108 set; then
 * 0x088219B0 (s0 kept, 0x20 frame). Two copies. */
static void hop_to_owner_owner_at(Cpu *c, uint32_t v100, int shift, uint32_t v108, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b[0]; f_08821044(c);
    ARG(0) = *W(c->r[16] + 88);
    ARG(1) = (uint32_t)S16(c->r[16] + 22);
    ARG(2) = (uint32_t)S16(ARG(0) + 132);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    if (ARG(1) != 0) {
        ARG(1) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S16(ARG(0) + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(1);
        ARG(1) = *W(ARG(0) + 92);
        ARG(0) = *W(ARG(0) + 16);
        ARG(1) = *W(ARG(1) + 16);
        ARG(2) = v100;
        ARG(0) = ARG(1) - ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(0) >> shift);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = v108;
        *W(c->r[16] + 100) = ARG(2);
        *W(c->r[16] + 108) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_088219B0(c);
    frame_s0_out_tails458(c);
}

SFA_FUNC(0893AD88, leap_toward_owner_92) { leap_toward_owner_92_at(c, 6, 0x40000, 0xFFFF8000u, 0x0893AD9Cu, 0x0893ADF8u); }

SFA_FUNC(0893AE08, leap_toward_owner_92_b) { leap_toward_owner_92_at(c, 7, 0x20000, 0xFFFFC000u, 0x0893AE1Cu, 0x0893AE78u); }

/* (fighter): 0x08862004; when it says so, +7 one up, 0x08864D40, +126, +125, +778, +73, +560..+562 and
 * +656 cleared, y (+22) its floor (+132), the byte at 0x092E124B cleared and 0x0887C614; else
 * 0x08861848 (0x20 frame). */
SFA_FUNC(0897CC8C, f2004_up_4d40_land_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails458(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = c->r[16];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; f_08864D40(c);
    *B(c->r[16] + 126) = 0;
    *B(c->r[16] + 125) = 0;
    *H(c->r[16] + 778) = 0;
    *B(c->r[16] + 73) = 0;
    *B(c->r[16] + 561) = 0;
    *B(c->r[16] + 560) = 0;
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 562) = 0;
    *B(c->r[16] + 656) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = 0x092E1228u;
    *B(ARG(0) + 35) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    frame_s0_out_tails458(c);
}

/* (fighter): 0x08861848 unless bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x69) says so,
 * step 3, +240 = 0xB4, +82 cleared and 0x088616EC (fighter, 0x11), else +7 one up and 0x088616EC
 * (fighter, 1) (0x20 frame). */
SFA_FUNC(0898CB44, by_75_a6d4_69_16ec_11_or_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) { f_08861848(c); frame_s0_out_tails458(c); return; }
    c->r[5] = 0x69; f_0886A6D4(c);
    int no = c->r[2] == 0;
    ARG(0) = 3;
    if (!no) {
        c->r[5] = 0xB4;
        *B(c->r[16] + 7) = 3;
        *H(c->r[16] + 240) = 0xB4;
        *H(c->r[16] + 82) = 0;
        ARG(0) = c->r[16]; c->r[5] = 0x11; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1; f_088616EC(c);
    }
    frame_s0_out_tails458(c);
}

/* (fighter): 0x08862004; when it says so, it lands and stops (all four speeds and +73 cleared, y +20 its
 * floor +132); then when bit 7 of its +77 is set, +7 one up and 0x0886B144 (fighter, 2), else 0x08861848
 * and 0x0886DDCC (0x20 frame). */
SFA_FUNC(089A1E4C, f2004_land_stop_by_77_b144_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        *W(c->r[16] + 108) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 96) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) <<= 16;
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 2; f_0886B144(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
    }
    frame_s0_out_tails458(c);
}

SFA_FUNC(089A86F4, count_820_8a18_2_163c_23) {
    static const uint32_t b[3] = { 0x089A8744u, 0x089A8760u, 0x089A876Cu };
    count_820_8a18_163c_at(c, 2, 0x23, b);
}

SFA_FUNC(089A8854, count_820_8a18_3_163c_25) {
    static const uint32_t b[3] = { 0x089A88A4u, 0x089A88C0u, 0x089A88CCu };
    count_820_8a18_163c_at(c, 3, 0x25, b);
}

/* (fighter): at step 0, +235 and +7 = 1, facing (+11) from +697, 0x08863114, 0x0886CA2C (fighter,
 * +194) and 0x08861674 (fighter, 0xC + +194, 3 more when its +193 is set); later 0x0886D678 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089AA2CC, start_3114_ca2c_1674_or_d678_b) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_0886D678(c); tail_s0_s1_tails458(c); return; }
    ARG(0) = 1;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; f_08863114(c);
    c->r[17] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) != 0) c->r[17] += 3;
    c->r[5] = (c->r[17] + 0xC) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails458(c);
}

/* (fighter): +7 one up and +692 kept below 5 (when it is clear, 0x08821368's answer below 5 instead),
 * then 0x0886163C (fighter, 0x23 + +692) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089B82D8, pick_692_by_5_163c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    int none = ARG(0) == 0;
    c->r[17] = 5;
    if (!none) {
        DIV(c, ARG(0), c->r[17]);
    } else {
        f_08821368(c);
        DIV(c, c->r[2], c->r[17]);
    }
    ARG(0) = c->hi;
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 692) + 0x23;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886163C(c);
    tail_s0_s1_tails458(c);
}

SFA_FUNC(088F4670, fall_land_c614_a) {
    static const uint32_t b[3] = { 0x088F46C4u, 0x088F46E4u, 0x088F46ECu };
    fall_land_c614_at(c, b);
}

/* (fighter): x (+16) by +96, y (+20) by +100 and +100 by +108; once it is down to its floor (+132),
 * step 4, y (+22) the floor and +20 cleared, +73 cleared and 0x0886163C (fighter, 0x11); before that
 * 0x08861848 (0x20 frame). */
SFA_FUNC(088F4C10, arc_land_step_4_163c_11) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 100);
    ARG(2) = *W(ARG(0) + 108);
    ARG(3) = *W(ARG(0) + 16);
    c->r[8] = *W(ARG(0) + 96);
    ARG(1) += ARG(2);
    ARG(2) = *W(ARG(0) + 20);
    ARG(3) += c->r[8];
    *W(ARG(0) + 16) = ARG(3);
    ARG(2) += ARG(1);
    *W(ARG(0) + 20) = ARG(2);
    *W(ARG(0) + 100) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(2);
    int above = ARG(2) != 0;
    ARG(2) = 4;
    if (above) { f_08861848(c); frame_out_tails458(c); return; }
    *B(ARG(0) + 7) = 4;
    ARG(2) = 0;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *B(ARG(0) + 73) = 0;
    ARG(1) = 0;
    *H(ARG(0) + 20) = 0;
    ARG(1) = 0x11; f_0886163C(c);
    frame_out_tails458(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, its owner's (+92) +698 = 1, 0x0886B144
 * (fighter, 0x5F), its speeds set (+96 0x28000, +104 0, +100 0x70000, +108 -0x5400) and in the air
 * (+73 = 1); then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088FB264, f1848_if_77_b144_5f_leap_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[17] = 1;
        *B(c->r[5] + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x5F; f_0886B144(c);
        ARG(0) = 0x28000;
        *W(c->r[16] + 96) = 0x28000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x70000;
        c->r[5] = 0xFFFFAC00u;
        *W(c->r[16] + 100) = 0x70000;
        *W(c->r[16] + 108) = 0xFFFFAC00u;
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails458(c);
}

/* (fighter): +6 one up, +82 = 0x3C, +692 picked from 0x08A498E4 by 0x08821368 & 0xF when it is clear,
 * then 0x0886163C (fighter, the byte for +692 at 0x08A498F4) (s0 kept, 0x20 frame). */
SFA_FUNC(088FBBD8, pick_692_by_98e4_163c_by_98f4) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 6) + 1u;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(ARG(0) + 692);
    *H(ARG(0) + 82) = 0x3C;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        f_08821368(c);
        c->r[5] = 0x08A498E4u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692) + 0x08A498F4u;
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF; f_0886163C(c);
    frame_s0_out_tails458(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +75 is set, +7 one up, in the air (+73 = 1), +77
 * cleared and its speeds set (+100 0x40000, +108 -0x8000, +96 0xD0000 with +104 -0x2000 its way, +11)
 * (s0 kept, 0x20 frame). */
SFA_FUNC(089381BC, f1848_by_75_leap_d0000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *B(c->r[16] + 77) = 0;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        c->r[5] = 0xFFFF8000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFF8000u;
        if (ARG(0) != 0) {
            ARG(0) = 0xD0000;
            c->r[5] = 0xFFFFE000u;
        } else {
            ARG(0) = 0xFFF30000u;
            c->r[5] = 0x2000;
        }
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = c->r[5];
    }
    frame_s0_out_tails458(c);
}

SFA_FUNC(0893B2C0, hop_to_owner_owner_a) {
    static const uint32_t b[2] = { 0x0893B2D4u, 0x0893B334u };
    hop_to_owner_owner_at(c, 0x40000, 7, 0xFFFF8000u, b);
}

SFA_FUNC(0893B344, hop_to_owner_owner_b) {
    static const uint32_t b[2] = { 0x0893B358u, 0x0893B3B8u };
    hop_to_owner_owner_at(c, 0x20000, 8, 0xFFFFC000u, b);
}



void f_08821368(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088231C8(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886B6A8(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c);
void f_0887E560(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_088FABB8(Cpu *c);
void f_0891E914(Cpu *c);
void f_08971D6C(Cpu *c);
void f_08971DA8(Cpu *c);

static void frame_out_tails459(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails459(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails459(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): unless the byte at 0x092E1244 is set, +6 one up and 0x0882196C (obj, a script from 0x08A739BC):
 * its +16 after 0x0887C408 (owner, owner's +337, 0x212) when the owner (+88) is the word at 0x092E1298,
 * else its +20; then 0x088219B0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089424B8, script_by_owner_196c_19b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x092E1228u;
    c->r[5] = (uint32_t)S8(c->r[17] + 28);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 6);
        c->r[5] = *W(c->r[16] + 88);
        ARG(0) += 1;
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        c->r[6] = *W(c->r[17] + 112);
        c->r[17] = 0x08A739BCu;
        ARG(0) = c->r[5];
        if (c->r[6] == ARG(0)) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[6] = 0x212; f_0887C408(c);
            c->r[5] = *W(c->r[17] + 16);
            ARG(0) = c->r[16]; f_0882196C(c);
        } else {
            c->r[5] = *W(c->r[17] + 20);
            ARG(0) = c->r[16]; f_0882196C(c);
        }
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    tail_s0_s1_tails459(c);
}

/* (fighter): 0x08862004; when it says so, step 0x10, it lands (y +20 its floor +132, +73 cleared), the
 * byte at 0x092E124B = 0x3C + 8 * its +194, then 0x0887E560, 0x088616EC (fighter, 0x20), 0x0886B6A8
 * (fighter, 0x5C) and 0x0886B68C (fighter, 0x60); otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08945ACC, f2004_land_e560_16ec_20) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails459(c); return; }
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 0x10;
    *B(c->r[16] + 7) = 0x10;
    ARG(0) <<= 16;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[5] << 3;
    c->r[5] = 0x092E1228u;
    *B(c->r[16] + 73) = 0;
    ARG(0) += 0x3C;
    *B(c->r[5] + 35) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; f_0887E560(c);
    ARG(0) = c->r[16]; c->r[5] = 0x20; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x5C; f_0886B6A8(c);
    ARG(0) = c->r[16]; c->r[5] = 0x60; f_0886B68C(c);
    frame_s0_out_tails459(c);
}

/* (obj): while its +5 is clear, 0x08971D6C and, once y (+22) is down to its floor (+132, as unsigned
 * halves), it stands on it, +5 one up and 0x0882196C (obj, one of four scripts at 0x08A8CA04 by
 * 0x08821368 & 3); then 0x088219B0; always 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(08970E68, d6c_land_196c_by_1368) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08971D6C(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = ARG(0) & 0xFFFF;
        c->r[5] &= 0xFFFF;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 5);
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            f_08821368(c);
            ARG(0) = (c->r[2] & 3) << 2;
            c->r[5] = 0x08A8C90Cu;
            ARG(0) += c->r[5];
            c->r[5] = *W(ARG(0) + 248);
            ARG(0) = c->r[16]; f_0882196C(c);
        }
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails459(c);
}

/* (obj): +4 one up, 0x08971DA8, +9 = 2, it sits on its owner (+88: x +18, y +22), +86 the owner's +337,
 * +164 the owner's, then 0x0882196C (obj, the script word at 0x08A8CB2C) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08971368, start_on_owner_196c_cb2c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08971DA8(c);
    *B(c->r[16] + 9) = 2;
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 22);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    c->r[5] = 0x08A90000u;
    *W(c->r[16] + 164) = ARG(0);
    ARG(0) = c->r[5] - 0x36F4;
    c->r[5] = *W(ARG(0) + 544);
    ARG(0) = c->r[16]; f_0882196C(c);
    tail_s0_s1_tails459(c);
}

/* (obj): two new objects 0x08822EAC (0x27, 1) and (0x27, 2), each owned by obj (+88) with its +78, +86
 * and +164; the second only when the first was made (s0 kept, 0x20 frame). */
SFA_FUNC(08971BE8, spawn_27_pair_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x27;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[6] = ARG(0);
    if (ARG(0) != 0) {
        *W(c->r[6] + 88) = c->r[16];
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        *B(c->r[6] + 78) = (uint8_t)ARG(0);
        c->r[5] = *H(c->r[16] + 86);
        ARG(0) = 0x27;
        *H(c->r[6] + 86) = (uint16_t)c->r[5];
        c->r[7] = *W(c->r[16] + 164);
        c->r[5] = 2;
        *W(c->r[6] + 164) = c->r[7]; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *W(ARG(0) + 88) = c->r[16];
            c->r[5] = (uint32_t)S8(c->r[16] + 78);
            *B(ARG(0) + 78) = (uint8_t)c->r[5];
            c->r[5] = *H(c->r[16] + 86);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            *W(ARG(0) + 164) = c->r[5];
        }
    }
    frame_s0_out_tails459(c);
}

/* (fighter): for its two linked objects (+40, +44), +0x66 = 8 and 0x20, each one's word 0 passed to
 * 0x088231C8 unless the matching flag at +0x33D, +0x33C is set; then both flags = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08988CCC, links_40_44_31c8_once) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 40);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = c->r[16] + 0x33C;
    if (ARG(0) != 0) {
        c->r[5] = 8;
        ARG(0) += 0x60;
        *B(ARG(0) + 6) = 8;
        c->r[5] = (uint32_t)S8(c->r[17] + 1);
        if (c->r[5] == 0) {
            ARG(0) = *W(ARG(0)); f_088231C8(c);
        }
        ARG(0) = *W(c->r[16] + 44);
        int none = ARG(0) == 0;
        c->r[5] = 0x20;
        if (!none) {
            ARG(0) += 0x60;
            *B(ARG(0) + 6) = 0x20;
            c->r[5] = (uint32_t)S8(c->r[17]);
            if (c->r[5] == 0) {
                ARG(0) = *W(ARG(0)); f_088231C8(c);
            }
        }
    }
    ARG(0) = 1;
    *B(c->r[17]) = 1;
    *B(c->r[17] + 1) = 1;
    tail_s0_s1_tails459(c);
}

/* (fighter): when its +76 is 2, +76 and +237 cleared and +573 the byte at 0x08A9C0E4 for its +194 (for
 * 0x0886E294's answer when its +81 is set); then when +76 is 1, +76 cleared and 0x0887FD2C (fighter,
 * -0x14, 0x10) (s0 kept, 0x20 frame). */
SFA_FUNC(089A105C, by_76_573_by_c0e4_or_fd2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 76) = 0;
        *B(c->r[16] + 237) = 0;
        ARG(0) = c->r[16]; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A9C0E4u;
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S8(ARG(0));
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFECu;
        c->r[6] = 0x10; f_0887FD2C(c);
    }
    frame_s0_out_tails459(c);
}

/* (fighter): 0x088D3EC0 and 0x08862004; when its +238 is clear, steps 1, 0, 3, 1; else when 0x088D35D0
 * answers 1, step 0xE, +73 cleared, 0x088D36D0 and 0x0886163C (fighter, 0x11) (s0 kept, 0x20 frame). */
SFA_FUNC(089BB654, f3ec0_2004_by_238_35d0_36d0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 238);
    int clear = ARG(0) == 0;
    ARG(0) = 1;
    if (clear) {
        *B(c->r[16] + 4) = 1;
        c->r[5] = 3;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 3;
        *B(c->r[16] + 7) = 1;
        frame_s0_out_tails459(c);
        return;
    }
    ARG(0) = c->r[16]; f_088D35D0(c);
    int one = c->r[2] == 1;
    ARG(0) = 0xE;
    if (!one) { frame_s0_out_tails459(c); return; }
    *B(c->r[16] + 7) = 0xE;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; f_088D36D0(c);
    ARG(0) = c->r[16]; c->r[5] = 0x11; f_0886163C(c);
    frame_s0_out_tails459(c);
}

/* (fighter): y (+20) by +100 and +100 by +108; once it is down to its floor (+132), +235 cleared, +7
 * one up, +73 cleared, y (+22) the floor, 0x0887C614 and 0x08861848; before that 0x08861848 while its
 * +77 is clear (s0 kept, 0x20 frame). */
SFA_FUNC(088F42A4, fall_land_7_c614_1848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = *W(c->r[16] + 108);
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    c->r[5] += c->r[6];
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
        frame_s0_out_tails459(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 7);
    *B(c->r[16] + 235) = 0;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails459(c);
}

/* (fighter): x (+16) by +96 its way (+11) and +96 by +104; once +96 runs below zero, +7 one up,
 * 0x088616EC (fighter, 0x3B) and 0x0886DB2C; before that 0x0886DB2C, 0x08861848 and 0x088FABB8 (s0
 * kept, 0x20 frame). */
SFA_FUNC(088FAF7C, slide_slow_16ec_3b_or_abb8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 96);
    c->r[5] = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
    *W(c->r[16] + 16) = c->r[5];
    c->r[5] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    *W(c->r[16] + 96) = ARG(0);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x3B; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DB2C(c);
    } else {
        ARG(0) = c->r[16]; f_0886DB2C(c);
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16]; f_088FABB8(c);
    }
    frame_s0_out_tails459(c);
}

/* (fighter): step 0xB and 0x088616EC (fighter, 0x19) when bit 7 of its +75 is set or (with +76 and +77
 * clear) its +194 is clear; with +76 or +77 set 0x08861848; else by bits 4..6 of +760, +7 one up and
 * 0x088616EC (fighter, 0x16), or 0x08861848 (0x20 frame). */
SFA_FUNC(088FEA38, by_75_76_77_194_760_16ec) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int go_b = (int32_t)ARG(1) < 0;
    ARG(1) = 0xB;
    if (!go_b) {
        ARG(1) = (uint32_t)S8(ARG(0) + 76);
        ARG(2) = (uint32_t)S8(ARG(0) + 77);
        ARG(1) |= ARG(2);
        if (ARG(1) != 0) { f_08861848(c); frame_out_tails459(c); return; }
        ARG(1) = (uint32_t)S8(ARG(0) + 194);
        go_b = ARG(1) == 0;
        ARG(1) = 0xB;
        if (!go_b) {
            ARG(1) = *H(ARG(0) + 760) & 0x70;
            if (ARG(1) == 0) { f_08861848(c); frame_out_tails459(c); return; }
            ARG(2) = *B(ARG(0) + 7);
            ARG(1) = 0x16;
            ARG(2) += 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(2); f_088616EC(c);
            frame_out_tails459(c);
            return;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x19; f_088616EC(c);
    frame_out_tails459(c);
}

/* (obj): +9 = 1, its speeds set (+96 -0x10000 and +104 0 its way, +11; +100 0x20000, +108 -0x2000),
 * x (+18) 0x38 forward and y (+22) up by 0x49, then 0x0891E914 (obj, 9) (0x20 frame). */
SFA_FUNC(0891E248, start_hop_e914_9) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    *B(ARG(0) + 9) = 1;
    ARG(1) = 0xFFFF0000u;
    *W(ARG(0) + 96) = 0xFFFF0000u;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 0x20000;
    *W(ARG(0) + 100) = 0x20000;
    ARG(2) = 0xFFFFE000u;
    ARG(3) = *B(ARG(0) + 11);
    *W(ARG(0) + 108) = 0xFFFFE000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    if (ARG(3) != 0) {
        ARG(2) = *W(ARG(0) + 96);
        ARG(1) -= 0x38;
        ARG(3) = *W(ARG(0) + 104);
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
        ARG(1) = 0 - ARG(2);
        *W(ARG(0) + 96) = ARG(1);
        ARG(1) = 0 - ARG(3);
        *W(ARG(0) + 104) = ARG(1);
    } else {
        ARG(1) += 0x38;
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
    }
    ARG(2) = (uint32_t)S16(ARG(0) + 22) + 0x49;
    ARG(1) = 9;
    *H(ARG(0) + 22) = (uint16_t)ARG(2); f_0891E914(c);
    frame_out_tails459(c);
}



void f_08821368(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_08867708(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886C5D0(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0887684C(Cpu *c);
void f_088768F0(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D3B88(Cpu *c);
void f_0891E914(Cpu *c);
void f_08939A98(Cpu *c);

static void frame_out_tails460(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails460(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails460(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, rec): once the rec's +2 reaches the obj's +119, +4 one up; before that the handler for its +5 at
 * table called with (obj, rec) and 0x08821424 (obj, rec) (s0, s1 kept, 0x20 frame). Two copies. */
static void by_119_handler_1424_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) <<= 16;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    *W(c->r[29] + 20) = c->r[17];
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(2) == 0) {
        ARG(0) = *B(c->r[17] + 4) + 1u;
        *B(c->r[17] + 4) = (uint8_t)ARG(0);
        tail_s0_s1_tails460(c);
        return;
    }
    ARG(0) = *B(c->r[17] + 5);
    ARG(1) = table;
    ARG(0) <<= 2;
    ARG(0) += ARG(1);
    ARG(2) = *W(ARG(0));
    ARG(0) = c->r[17];
    ARG(1) = c->r[16]; c->r[31] = b[0]; rt_call_indirect(c, ARG(2));
    ARG(0) = c->r[17]; ARG(1) = c->r[16]; c->r[31] = b[1]; f_08821424(c);
    tail_s0_s1_tails460(c);
}

/* (obj): +4 = 2 when the byte at 0x092E1252 is set or its +3 is not its owner's (+88) +338; else unless
 * the byte at 0x092E124D is set, the handler for its +5 at 0x08A7472C called with it; then 0x08821424
 * (s0 kept, 0x20 frame). */
SFA_FUNC(08941FCC, by_owner_338_handler_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 42);
    *W(c->r[29] + 20) = c->r[31];
    int out = c->r[5] != 0;
    if (!out) {
        c->r[5] = *W(c->r[16] + 88);
        c->r[6] = *B(c->r[16] + 3);
        c->r[5] = (uint32_t)S8(c->r[5] + 338);
        out = c->r[5] != c->r[6];
    }
    if (out) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out_tails460(c);
        return;
    }
    ARG(0) = (uint32_t)S8(ARG(0) + 37);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[5] = 0x08A7472Cu;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails460(c);
}

/* (fighter): 0x08861848 until its +77 is set; then step 0x11, in the air (+73 = 1), +104 and +77
 * cleared, +100 = 0x80000, +108 = -0x8800, +96 = 0x48000 (-0x48000 when its +11 is set), its owner's
 * (+92) +568 and +698 = 1 and 0x0886B144 (fighter, 0x61) (0x20 frame). */
SFA_FUNC(08945B60, by_77_leap_owner_b144_61) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    int set = ARG(1) != 0;
    ARG(1) = 0x11;
    if (!set) { f_08861848(c); frame_out_tails460(c); return; }
    ARG(2) = 1;
    *B(ARG(0) + 7) = 0x11;
    *B(ARG(0) + 73) = 1;
    *W(ARG(0) + 104) = 0;
    *B(ARG(0) + 77) = 0;
    *W(ARG(0) + 100) = 0x80000;
    ARG(1) = 0xFFFF7800u;
    *W(ARG(0) + 108) = 0xFFFF7800u;
    ARG(3) = *B(ARG(0) + 11);
    ARG(1) = ARG(3) == 0 ? 0x48000u : 0xFFFB8000u;
    ARG(3) = *W(ARG(0) + 92);
    *W(ARG(0) + 96) = ARG(1);
    *B(ARG(3) + 568) = 1;
    *B(ARG(3) + 698) = 1;
    ARG(1) = 0x61; f_0886B144(c);
    frame_out_tails460(c);
}

/* (obj): the handler for its +78 at 0x08A903E4 called with it, its owner (+92) placed on it (x +18,
 * y +22, +11), 0x0882196C (owner, the script for its +77 at 0x08A8E9FC) and 0x08821424 (obj) (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(08979204, handler_by_78_owner_script_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    c->r[5] = 0x08A903E4u;
    ARG(0) <<= 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; rt_call_indirect(c, c->r[5]);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[17] + 22) = (uint16_t)ARG(0);
    ARG(0) = *B(c->r[16] + 11);
    *B(c->r[17] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 0x08A8E920u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0) + 220);
    ARG(0) = c->r[17]; f_0882196C(c);
    ARG(0) = c->r[16]; f_08821424(c);
    tail_s0_s1_tails460(c);
}

/* (fighter): 0x08861848 and x (+16) by +96 while its +76 is set; then when its +77 is set, +77 cleared,
 * +7 one up, 0x0887C408 (fighter, +337, 0x209) and 0x0887DD30 (fighter, 0x28) when 0x0886A6D4 (fighter,
 * 0x24) says so, and 0x0886DEC8 (s0 kept, 0x20 frame). */
SFA_FUNC(0897D844, f1848_slide_76_if_77_a6d4_c408) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x24; f_0886A6D4(c);
        if (c->r[2] != 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 337);
            ARG(0) = c->r[16];
            c->r[6] = 0x209; f_0887C408(c);
            ARG(0) = c->r[16]; c->r[5] = 0x28; f_0887DD30(c);
        }
        ARG(0) = c->r[16]; f_0886DEC8(c);
    }
    frame_s0_out_tails460(c);
}

/* (fighter): +196 one up, all four speeds cleared, and a new object 0x08822EAC (0x1C, 0) with steps 1,
 * 0, 0x1C, 0, the fighter as its owner (+88), +86 its +337 and +164 its (s0 kept, 0x20 frame). */
SFA_FUNC(0897DFDC, stop_spawn_1c_owned) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[16] + 96) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    ARG(0) = 0x1C;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = 1;
    if (ARG(0) != 0) {
        *B(ARG(0)) = 1;
        c->r[5] = 0x1C;
        *B(ARG(0) + 1) = 0;
        *B(ARG(0) + 2) = 0x1C;
        *B(ARG(0) + 3) = 0;
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    frame_s0_out_tails460(c);
}

/* (obj): +4 one up, it takes its owner's (+88) +24, +338 (as +3), +12, +13, +14, x (+18), y (+22),
 * +11, +86 and +164, then 0x0882196C (obj, the script word at 0x08A92D70) (0x20 frame). */
SFA_FUNC(08988B98, copy_owner_196c_2d70) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    ARG(1) = *H(ARG(2) + 24);
    *H(ARG(0) + 24) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 338);
    *B(ARG(0) + 3) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 12);
    *B(ARG(0) + 12) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(2) + 13);
    *B(ARG(0) + 13) = (uint8_t)ARG(1);
    ARG(1) = *B(ARG(2) + 14);
    *B(ARG(0) + 14) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 22);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = *B(ARG(2) + 11);
    *B(ARG(0) + 11) = (uint8_t)ARG(1);
    ARG(1) = *H(ARG(2) + 86);
    *H(ARG(0) + 86) = (uint16_t)ARG(1);
    ARG(1) = *W(ARG(2) + 164);
    ARG(2) = 0x08A90000u;
    *W(ARG(0) + 164) = ARG(1);
    ARG(1) = ARG(2) + 0x2D68;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1) + 8); f_0882196C(c);
    frame_out_tails460(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then +7 one up, the byte at 0x092E124B = 0x1E,
 * and 0x0886B68C (fighter, 2) and 0x088616EC (fighter, 7) while its +820 is clear, else 0x0886B68C
 * (fighter, 0x1C) and 0x088616EC (fighter, 10) (s0 kept, 0x20 frame). */
SFA_FUNC(0898C988, by_75_b68c_16ec_by_820) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails460(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x1E;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x092E1228u;
    *B(ARG(0) + 35) = 0x1E;
    ARG(0) = *W(c->r[16] + 820);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) {
        c->r[5] = 2; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 7; f_088616EC(c);
    } else {
        c->r[5] = 0x1C; f_0886B68C(c);
        ARG(0) = c->r[16]; c->r[5] = 0xA; f_088616EC(c);
    }
    frame_s0_out_tails460(c);
}

/* (fighter): +77 cleared, y (+20) by +100 and +100 by +108; once +100 runs below zero, +7 one up,
 * +108 = -0x4000 and 0x088616EC (fighter, 0x2A + +194); until then +74 = 1 when +760 & 0x3FF is set and
 * 0x08861848 (0x20 frame). */
SFA_FUNC(089A10E0, rise_until_100_16ec_2a) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) *B(ARG(0) + 77) = 0;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) = *W(ARG(0) + 108);
    ARG(1) += ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    *W(ARG(0) + 100) = ARG(1);
    if ((int32_t)ARG(1) >= 0) {
        ARG(1) = *H(ARG(0) + 760) & 0x3FF;
        int none = ARG(1) == 0;
        ARG(1) = 1;
        if (!none) *B(ARG(0) + 74) = 1;
        f_08861848(c);
        frame_out_tails460(c);
        return;
    }
    ARG(1) = *B(ARG(0) + 7);
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    ARG(1) += 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(3) = 0xFFFFC000u;
    ARG(1) = ARG(2) + 0x2A;
    *W(ARG(0) + 108) = 0xFFFFC000u;
    ARG(1) &= 0xFFFF; f_088616EC(c);
    frame_out_tails460(c);
}

/* (fighter): v0 = 1 when its +386 is not above zero, its +366 has reached 144 and 0x0886C5D0 says so;
 * then steps 1, 0, 8, 0, +236 = 0xB, facing (+11) from +697 and +194 and +552 = 2; else v0 = 0 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089AAABC, try_start_8_c5d0_by_366) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] <= 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366);
        ARG(0) = (int32_t)ARG(0) < 144;
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; f_0886C5D0(c);
            int no = c->r[2] == 0;
            ARG(0) = 1;
            if (!no) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 0xB;
                c->r[5] = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 0xB;
                ARG(0) = 2;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
                *B(c->r[16] + 194) = 2;
                c->r[17] = 1;
                *B(c->r[16] + 552) = 2;
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails460(c);
}

/* (obj): at step 0, by its owner (+88): when the owner's +123 is set, step 1 and +1 = 1; else unless the
 * owner's +76 is 0x11, +1 cleared and +4 one up; later 0x088D3B88 and, once bit 7 of its +75 is set,
 * +1 cleared and +4 one up (s0 kept, 0x20 frame). */
SFA_FUNC(089C40F4, by_owner_123_76_or_3b88) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 88);
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_088D3B88(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 1) = 0;
            ARG(0) += 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        }
        frame_s0_out_tails460(c);
        return;
    }
    c->r[6] = (uint32_t)S8(c->r[5] + 123);
    ARG(0) += 1;
    if (c->r[6] != 0) {
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 1;
        frame_s0_out_tails460(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[5] + 76);
    c->r[5] = 0x11;
    if (ARG(0) != c->r[5]) {
        ARG(0) = *B(c->r[16] + 4);
        *B(c->r[16] + 1) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails460(c);
}

SFA_FUNC(089DAB14, by_119_handler_6b24_1424) {
    static const uint32_t b[2] = { 0x089DAB7Cu, 0x089DAB88u };
    by_119_handler_1424_at(c, 0x08AB6B24u, b);
}

SFA_FUNC(089DB10C, by_119_handler_6c54_1424) {
    static const uint32_t b[2] = { 0x089DB174u, 0x089DB180u };
    by_119_handler_1424_at(c, 0x08AB6C54u, b);
}

/* (fighter): step 0xB and 0x088616EC (fighter, 0x1A) when bit 7 of its +75 is set or (with +76 and +77
 * clear) its +194 is below 2; with +76 or +77 set 0x08861848; else by bits 4..6 of +760, +7 one up and
 * 0x088616EC (fighter, 0x17), or 0x08861848 (0x20 frame). */
SFA_FUNC(088FEAD8, by_75_76_77_194_760_16ec_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int go_b = (int32_t)ARG(1) < 0;
    ARG(1) = 0xB;
    if (!go_b) {
        ARG(1) = (uint32_t)S8(ARG(0) + 76);
        ARG(2) = (uint32_t)S8(ARG(0) + 77);
        ARG(1) |= ARG(2);
        if (ARG(1) != 0) { f_08861848(c); frame_out_tails460(c); return; }
        ARG(1) = (uint32_t)S8(ARG(0) + 194);
        ARG(1) = (int32_t)ARG(1) < 2;
        go_b = ARG(1) != 0;
        ARG(1) = 0xB;
        if (!go_b) {
            ARG(1) = *H(ARG(0) + 760) & 0x70;
            if (ARG(1) == 0) { f_08861848(c); frame_out_tails460(c); return; }
            ARG(2) = *B(ARG(0) + 7);
            ARG(1) = 0x17;
            ARG(2) += 1;
            *B(ARG(0) + 7) = (uint8_t)ARG(2); f_088616EC(c);
            frame_out_tails460(c);
            return;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x1A; f_088616EC(c);
    frame_out_tails460(c);
}

/* (fighter): step 0xB and 0x088616EC (fighter, 0x19) when bit 7 of its +75 is set, (with +76 and +77
 * clear) its +194 is clear, or (+290 one down) bit 7 of +290 is clear; with +76 or +77 set 0x08861848;
 * else +7 one up and 0x088616EC (fighter, 0x16) (0x20 frame). */
SFA_FUNC(088FEC84, by_75_76_77_194_290_16ec) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int go_b = (int32_t)ARG(1) < 0;
    ARG(1) = 0xB;
    if (!go_b) {
        ARG(1) = (uint32_t)S8(ARG(0) + 76);
        ARG(2) = (uint32_t)S8(ARG(0) + 77);
        ARG(1) |= ARG(2);
        if (ARG(1) != 0) { f_08861848(c); frame_out_tails460(c); return; }
        ARG(1) = (uint32_t)S8(ARG(0) + 194);
        go_b = ARG(1) == 0;
        ARG(1) = 0xB;
        if (!go_b) {
            ARG(1) = *H(ARG(0) + 290) - 1u;
            *H(ARG(0) + 290) = (uint16_t)ARG(1);
            ARG(1) = *H(ARG(0) + 290) & 0x80;
            if (ARG(1) != 0) {
                ARG(2) = *B(ARG(0) + 7);
                ARG(1) = 0x16;
                ARG(2) += 1;
                *B(ARG(0) + 7) = (uint8_t)ARG(2); f_088616EC(c);
                frame_out_tails460(c);
                return;
            }
            ARG(1) = 0xB;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x19; f_088616EC(c);
    frame_out_tails460(c);
}

/* (fighter): at step 0, step 1, +262 = 1, +254 one down unless its +80 is set, +696 and +235 cleared and
 * 0x088616EC (fighter, 0x25, 0x26 with bit 1 of +290); later 0x0886469C when bit 7 of its +75 is set,
 * else 0x08861848 (0x20 frame). */
SFA_FUNC(088FEEB8, start_16ec_25_by_290_or_469c) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(1) != 0;
    ARG(1) += 1;
    if (later) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)ARG(1) < 0) { f_0886469C(c); }
        else { f_08861848(c); }
        frame_out_tails460(c);
        return;
    }
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(2) = 1;
    ARG(1) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 262) = 1;
    if (ARG(1) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 696) = 0;
    ARG(2) = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    ARG(1) = 0x25;
    ARG(2) &= 2;
    if (ARG(2) != 0) ARG(1) = 0x26;
    f_088616EC(c);
    frame_out_tails460(c);
}

/* (fighter): +82 kept to its low byte with 0x3C00 set, +6 one up, +692 picked from 0x08A4BBF4 by
 * 0x08821368 & 0xF when it is clear, then 0x0886163C (fighter, the byte for +692 at 0x08A4BC04) (s0
 * kept, 0x20 frame). */
SFA_FUNC(08900090, pick_692_by_bbf4_163c_by_bc04) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    c->r[6] = *B(ARG(0) + 6);
    c->r[5] &= 0xFF;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 1;
    c->r[6] = (uint32_t)S16(ARG(0) + 82);
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] | 0x3C00;
    c->r[6] = (uint32_t)S8(ARG(0) + 692);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] == 0) {
        f_08821368(c);
        c->r[5] = 0x08A4BBF4u;
        ARG(0) = (c->r[2] & 0xF) + c->r[5];
        ARG(0) = *B(ARG(0));
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692) & 0xFF;
    c->r[5] = 0x08A4BC04u;
    ARG(0) += c->r[5];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16]; f_0886163C(c);
    frame_s0_out_tails460(c);
}

/* (obj): +9 = 1, it sits on its owner (+88: x +18, y +22, +11), then 7 forward and 5 down, +78 = 10 +
 * 0x08821368 & 0x1F and 0x0891E914 (obj, 3) (s0 kept, 0x20 frame). */
SFA_FUNC(0891E108, on_owner_78_by_1368_e914_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = *W(c->r[16] + 88);
    *B(c->r[16] + 9) = 1;
    ARG(0) = (uint32_t)S16(c->r[5] + 18);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[5] + 22);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    c->r[5] = *B(c->r[5] + 11);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) += c->r[5] != 0 ? 0xFFFFFFF9u : 7u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 22) - 5;
    *H(c->r[16] + 22) = (uint16_t)ARG(0); f_08821368(c);
    ARG(0) = (c->r[2] & 0x1F) + 0xA;
    *B(c->r[16] + 78) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 3; f_0891E914(c);
    frame_s0_out_tails460(c);
}

/* (fighter): when 0x08939A98 (with +373 set) or 0x08867708 (fighter, +0x390, 1; +919 = 1 first) says
 * so, +0x3C0 = -1, +912..+918 cleared and +919 = 1 (s0 kept, 0x20 frame). */
SFA_FUNC(08937D14, check_reset_912_block) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08939A98(c);
    } else {
        ARG(0) = 1;
        *B(c->r[16] + 919) = 1;
        c->r[5] = c->r[16] + 0x390;
        ARG(0) = c->r[16];
        c->r[6] = 1; f_08867708(c);
    }
    if (c->r[2] == 0) { frame_s0_out_tails460(c); return; }
    ARG(0) = 0xFFFFFFFFu;
    c->r[5] = c->r[16] + 0x3A0;
    *B(c->r[5] + 32) = 0xFF;
    for (int k = 918; k >= 913; k--) *B(c->r[16] + k) = 0;
    ARG(0) = 1;
    *B(c->r[16] + 912) = 0;
    *B(c->r[16] + 919) = 1;
    frame_s0_out_tails460(c);
}

/* (obj): its count at +82 one down; at zero +0 = 1, steps 1, 0, 0, 0, its speeds +96, +104 and +100
 * negated and 0x0887684C (obj, +344); otherwise 0x088768F0 (0x20 frame). */
SFA_FUNC(08940C50, count_82_bounce_684c_or_68f0) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) != 0) { f_088768F0(c); frame_out_tails460(c); return; }
    ARG(1) = 1;
    *B(ARG(0)) = 1;
    ARG(2) = *W(ARG(0) + 96);
    *B(ARG(0) + 4) = 1;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = 0;
    ARG(1) = *W(ARG(0) + 104);
    *B(ARG(0) + 7) = 0;
    ARG(2) = 0 - ARG(2);
    ARG(3) = *W(ARG(0) + 100);
    *W(ARG(0) + 96) = ARG(2);
    ARG(1) = 0 - ARG(1);
    ARG(2) = (uint32_t)S8(ARG(0) + 344);
    *W(ARG(0) + 104) = ARG(1);
    ARG(1) = 0 - ARG(3);
    ARG(2) <<= 24;
    *W(ARG(0) + 100) = ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24) & 0xFFFF; f_0887684C(c);
    frame_out_tails460(c);
}



void f_0880A6CC(Cpu *c);
void f_0880AA74(Cpu *c);
void f_08821044(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886C6EC(Cpu *c);
void f_0886D2EC(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887DF88(Cpu *c);
void f_0890DA50(Cpu *c);

static void frame_out_tails461(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails461(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails461(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, owner): while the owner is at steps 1, 0, 7 (+4..+6), its count at +82 one down and 0x088219B0
 * and 0x088215C4; once the count runs below zero or the owner moves on, +4 one up (s0 kept, 0x20 frame).
 * Two copies. */
static void count_82_while_owner_107_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(1) + 4);
    ARG(3) = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    int on = ARG(2) == ARG(3);
    if (on) {
        ARG(0) = *B(ARG(1) + 5);
        on = ARG(0) == 0;
        if (on) {
            ARG(0) = *B(ARG(1) + 6);
            ARG(1) = 7;
            on = ARG(0) == ARG(1);
        }
    }
    if (on) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        ARG(1) = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
        if ((int32_t)ARG(0) >= 0) {
            ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = b[1]; f_088215C4(c);
            frame_s0_out_tails461(c);
            return;
        }
    }
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    frame_s0_out_tails461(c);
}

/* (obj): a new object 0x08822EAC (0x29, kind) owned by it (+88) with its +14, +12, +13, +38, +24, +11,
 * x (+18), y (+22), +86 and +164 (s0 kept, 0x20 frame). Two copies. */
static void spawn_29_copy_at(Cpu *c, uint32_t kind, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = 0x29;
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = kind; c->r[31] = back; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        ARG(1) = *B(c->r[16] + 14);
        *B(ARG(0) + 14) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S8(c->r[16] + 12);
        *B(ARG(0) + 12) = (uint8_t)ARG(1);
        ARG(1) = *B(c->r[16] + 13);
        *B(ARG(0) + 13) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S16(c->r[16] + 38);
        *H(ARG(0) + 38) = (uint16_t)ARG(1);
        ARG(1) = *H(c->r[16] + 24);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 24) = (uint16_t)ARG(1);
        ARG(1) = *B(c->r[16] + 11);
        *B(ARG(0) + 11) = (uint8_t)ARG(1);
        ARG(1) = (uint32_t)S16(c->r[16] + 18);
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
        ARG(1) = (uint32_t)S16(c->r[16] + 22);
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        ARG(1) = *H(c->r[16] + 86);
        *H(ARG(0) + 86) = (uint16_t)ARG(1);
        ARG(1) = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = ARG(1);
    }
    frame_s0_out_tails461(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +77 cleared and, unless its +373 is set, +7 one up and
 * 0x088616EC (fighter, 0x30) at once, or with bit 15 of +362 once its count at +82 runs out (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0897E634, f1848_if_77_16ec_30_by_362) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { frame_s0_out_tails461(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 77) = 0;
    if (ARG(0) != 0) { frame_s0_out_tails461(c); return; }
    ARG(0) = *H(c->r[16] + 362) & 0x8000;
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x30; f_088616EC(c);
        frame_s0_out_tails461(c);
        return;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x30; f_088616EC(c);
    }
    frame_s0_out_tails461(c);
}

/* (fighter): its count at +82 one down (at zero +0x345 = -1); while its +10 is set the count at +0x344
 * one down, at zero +10 and +123 cleared; then the handler for its +196 at 0x08A92734 called with it
 * (0x20 frame). */
SFA_FUNC(0897E75C, counts_82_344_handler_by_196) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = 0xFFFFFFFFu;
        ARG(2) = ARG(0) + 0x334;
        *B(ARG(2) + 17) = 0xFF;
    }
    ARG(1) = *B(ARG(0) + 10);
    int clear = ARG(1) == 0;
    ARG(1) = ARG(0) + 0x334;
    if (!clear) {
        ARG(2) = (uint32_t)S8(ARG(1) + 16) - 1;
        ARG(3) = ARG(2) << 24;
        *B(ARG(1) + 16) = (uint8_t)ARG(2);
        ARG(1) = (uint32_t)((int32_t)ARG(3) >> 24);
        if (ARG(1) == 0) {
            *B(ARG(0) + 10) = 0;
            *B(ARG(0) + 123) = 0;
        }
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 196);
    ARG(2) = 0x08A92734u;
    ARG(1) <<= 2;
    ARG(1) += ARG(2);
    ARG(1) = *W(ARG(1));
    rt_call_indirect(c, ARG(1));
    frame_out_tails461(c);
}

SFA_FUNC(08993740, count_82_while_owner_107_a) {
    static const uint32_t b[2] = { 0x089937B8u, 0x089937C0u };
    count_82_while_owner_107_at(c, b);
}

SFA_FUNC(08999A5C, count_82_while_owner_107_b) {
    static const uint32_t b[2] = { 0x08999AD4u, 0x08999ADCu };
    count_82_while_owner_107_at(c, b);
}

/* (fighter): x (+16) by +96 and +96 by +104; once it passes its target x (+100, by the sign of +96), step
 * 6 (+6), x the target, +82 = 0x3E and its x, y (+18, +22) kept at +0x334; else 0x08861848 (0x20 frame).
 * The same as 0x088F6820. */
SFA_FUNC(089A9C30, slide_to_100_mark_334_b) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16);
    ARG(2) = *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 104);
    ARG(1) += ARG(2);
    *W(ARG(0) + 16) = ARG(1);
    ARG(3) = ARG(2) + ARG(3);
    *W(ARG(0) + 96) = ARG(3);
    ARG(2) = 1;
    ARG(1) = *W(ARG(0) + 100);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(3) < 0) ARG(2) = 0xFFFFFFFFu;
    ARG(3) = *W(ARG(0) + 16);
    ARG(3) = ARG(1) - ARG(3);
    ARG(2) ^= ARG(3);
    int before = (int32_t)ARG(2) >= 0;
    ARG(2) = 6;
    if (before) { f_08861848(c); frame_out_tails461(c); return; }
    *B(ARG(0) + 6) = 6;
    ARG(3) = 0x3E;
    *W(ARG(0) + 16) = ARG(1);
    *H(ARG(0) + 82) = 0x3E;
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    ARG(2) = ARG(0) + 0x334;
    *H(ARG(2)) = (uint16_t)ARG(1);
    ARG(0) = (uint32_t)S16(ARG(0) + 22);
    *H(ARG(2) + 2) = (uint16_t)ARG(0);
    frame_out_tails461(c);
}

/* (fighter): v0 = 1 when its +386 is clear, its +366 has reached 48 and 0x0886C6EC says so; then steps
 * 1, 0, 8, 0, +236 = 7, facing (+11) and +78 from +697, +235 = 1 and 0x0886D2EC; else v0 = 0 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089AADF8, try_start_8_c6ec_by_366) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366);
        ARG(0) = (int32_t)ARG(0) < 48;
        if (ARG(0) == 0) {
            ARG(0) = c->r[16]; f_0886C6EC(c);
            int no = c->r[2] == 0;
            ARG(0) = 1;
            if (!no) {
                *B(c->r[16] + 4) = 1;
                ARG(0) = 8;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 8;
                *B(c->r[16] + 7) = 0;
                ARG(0) = 7;
                ARG(1) = (uint32_t)S8(c->r[16] + 697);
                *B(c->r[16] + 236) = 7;
                *B(c->r[16] + 11) = (uint8_t)ARG(1);
                ARG(0) = 1;
                *B(c->r[16] + 78) = (uint8_t)ARG(1);
                *B(c->r[16] + 235) = 1;
                ARG(0) = c->r[16]; f_0886D2EC(c);
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails461(c);
}

/* (obj): it rides its owner (+88): facing (+11) the owner's, x (+16) the owner's + +96 with +112 its way
 * on +18, y (+20) the owner's + +100, +22 by +114, and +96, +100 by +104, +108 (leaf). */
SFA_FUNC(0887FB60, ride_owner_offsets) {
    c->r[9] = *W(ARG(0) + 88);
    c->r[10] = *B(c->r[9] + 11);
    c->r[8] = *W(ARG(0) + 96);
    *B(ARG(0) + 11) = (uint8_t)c->r[10];
    ARG(3) = *W(c->r[9] + 16);
    ARG(1) = (uint32_t)S16(ARG(0) + 112);
    ARG(3) += c->r[8];
    ARG(2) = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = ARG(3);
    ARG(3) = (uint32_t)S16(ARG(0) + 18);
    ARG(1) = c->r[10] != 0 ? ARG(3) - ARG(1) : ARG(3) + ARG(1);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = *W(c->r[9] + 20) + ARG(2);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 22);
    ARG(3) = (uint32_t)S16(ARG(0) + 114);
    c->r[9] = *W(ARG(0) + 104);
    ARG(1) += ARG(3);
    ARG(3) = *W(ARG(0) + 108);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = c->r[8] + c->r[9];
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = ARG(2) + ARG(3);
    *W(ARG(0) + 100) = ARG(1);
}

/* (rec): its count at +18 one down (at zero +4 one up and 0x0880AA74), its frame at +20 one up (8 wraps to
 * 1), then 0x0880A6CC (0x08A001A4, 2, 0x18, 0x70, the frame's low byte) (s0 kept, 0x30 frame). */
SFA_FUNC(088D1CB8, count_18_frame_20_a6cc_1a4) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 32) = c->r[16];
    c->r[5] -= 1;
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 36) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *H(c->r[16] + 4) + 1u;
        *H(c->r[16] + 4) = (uint16_t)ARG(0); f_0880AA74(c);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 20);
    c->r[5] = 8;
    ARG(0) += 1;
    c->r[6] = ARG(0) << 16;
    *H(c->r[16] + 20) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 16);
    int wrap = ARG(0) == c->r[5];
    ARG(0) = 1;
    if (wrap) *H(c->r[16] + 20) = 1;
    c->r[8] = (uint32_t)S16(c->r[16] + 20);
    ARG(0) = 0x08A00000u;
    c->r[5] = 2;
    c->r[8] &= 0xFF;
    c->r[6] = 0x18;
    c->r[7] = 0x70;
    ARG(0) += 0x1A4; f_0880A6CC(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): at step 0, +262 and +7 = 1, +254 one down unless its +80 is set, +696 and +235 cleared and
 * 0x088616EC (fighter, 0x25, 0x26 with bit 1 of +290); later 0x0886469C when bit 7 of its +75 is set,
 * else +77 cleared and 0x08861848 (0x20 frame). */
SFA_FUNC(088F4808, start_16ec_25_by_290_or_469c_b) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    int later = ARG(1) != 0;
    ARG(1) = 1;
    if (later) {
        ARG(1) = (uint32_t)S8(ARG(0) + 75);
        if ((int32_t)ARG(1) < 0) { f_0886469C(c); frame_out_tails461(c); return; }
        ARG(1) = (uint32_t)S8(ARG(0) + 77);
        if (ARG(1) != 0) *B(ARG(0) + 77) = 0;
        f_08861848(c);
        frame_out_tails461(c);
        return;
    }
    *B(ARG(0) + 262) = 1;
    ARG(2) = (uint32_t)S8(ARG(0) + 80);
    *B(ARG(0) + 7) = 1;
    if (ARG(2) == 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 254) - 1;
        *B(ARG(0) + 254) = (uint8_t)ARG(1);
    }
    *B(ARG(0) + 696) = 0;
    ARG(2) = *H(ARG(0) + 290);
    *B(ARG(0) + 235) = 0;
    ARG(1) = 0x25;
    ARG(2) &= 2;
    if (ARG(2) != 0) ARG(1) = 0x26;
    ARG(1) &= 0xFFFF; f_088616EC(c);
    frame_out_tails461(c);
}

/* (fighter): 0x08861848; then unless its +77 is set, y (+20) by +100, x (+16) by +96 and +100 by +108,
 * and once it is down to its floor (+132) +73 cleared, +7 one up, y (+22) the floor and 0x088616EC
 * (fighter, 0x30); then 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(088FACEC, f1848_arc_land_16ec_30) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 20);
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 100);
        c->r[7] = *W(c->r[16] + 96);
        ARG(0) += c->r[6];
        c->r[5] += c->r[7];
        *W(c->r[16] + 20) = ARG(0);
        *W(c->r[16] + 16) = c->r[5];
        c->r[5] = *W(c->r[16] + 108);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = c->r[6] + c->r[5];
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 100) = c->r[5];
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[6];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 7);
            *B(c->r[16] + 73) = 0;
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x30; f_088616EC(c);
        }
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails461(c);
}

/* (fighter): step 0xB and 0x088616EC (fighter, 0x1A) when bit 7 of its +75 is set, (with +76 and +77
 * clear) its +194 is below 2, or (+290 one down) bit 7 of +290 is clear; with +76 or +77 set 0x08861848;
 * else +7 one up and 0x088616EC (fighter, 0x17) (0x20 frame). */
SFA_FUNC(088FED20, by_75_76_77_194_290_16ec_b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int go_b = (int32_t)ARG(1) < 0;
    ARG(1) = 0xB;
    if (!go_b) {
        ARG(1) = (uint32_t)S8(ARG(0) + 76);
        ARG(2) = (uint32_t)S8(ARG(0) + 77);
        ARG(1) |= ARG(2);
        if (ARG(1) != 0) { f_08861848(c); frame_out_tails461(c); return; }
        ARG(1) = (uint32_t)S8(ARG(0) + 194);
        ARG(1) = (int32_t)ARG(1) < 2;
        go_b = ARG(1) != 0;
        ARG(1) = 0xB;
        if (!go_b) {
            ARG(1) = *H(ARG(0) + 290) - 1u;
            *H(ARG(0) + 290) = (uint16_t)ARG(1);
            ARG(1) = *H(ARG(0) + 290) & 0x80;
            if (ARG(1) != 0) {
                ARG(2) = *B(ARG(0) + 7);
                ARG(1) = 0x17;
                ARG(2) += 1;
                *B(ARG(0) + 7) = (uint8_t)ARG(2); f_088616EC(c);
                frame_out_tails461(c);
                return;
            }
            ARG(1) = 0xB;
        }
    }
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    ARG(1) = 0x1A; f_088616EC(c);
    frame_out_tails461(c);
}

/* (obj): at its first step (+5), when 0x0890DA50 says so, +5 one up, it stands on its floor (+132), +82
 * = 8, +74 = 1 and 0x088219B0; at its second its count at +82 one down and +4 = 2 once it runs below
 * zero; then 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(0890D94C, da50_land_or_count_82) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    int later = ARG(0) != 0;
    c->r[5] = 1;
    if (!later) {
        ARG(0) = c->r[16]; f_0890DA50(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 8;
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = 1;
            *H(c->r[16] + 82) = 8;
            *B(c->r[16] + 74) = 1;
            ARG(0) = c->r[16]; f_088219B0(c);
        }
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int left = (int32_t)ARG(0) >= 0;
        ARG(0) = 2;
        if (!left) *B(c->r[16] + 4) = 2;
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails461(c);
}

SFA_FUNC(0891EC9C, spawn_29_7_copy) { spawn_29_copy_at(c, 7, 0x0891ECB8u); }

SFA_FUNC(0891EF20, spawn_29_9_copy) { spawn_29_copy_at(c, 9, 0x0891EF3Cu); }

SFA_FUNC(0891EFAC, spawn_29_a_copy) { spawn_29_copy_at(c, 0xA, 0x0891EFC8u); }

/* (obj): 0x08821044; then once it is above its owner's (+88) floor (+132), +5 one up, it stands on that
 * floor, +12 and +13 cleared, +86 = 5, 0x0887DF88 (obj, 0x16) and 0x0887C408 (obj, the owner's +337,
 * 0x220); else 0x088219B0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0893B3C8, f1044_on_owner_floor_df88_c408) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08821044(c);
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_088219B0(c); tail_s0_s1_tails461(c); return; }
    ARG(0) = *B(c->r[16] + 5) + 1u;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *B(c->r[16] + 12) = 0;
    ARG(0) = 5;
    *B(c->r[16] + 13) = 0;
    *H(c->r[16] + 86) = 5;
    ARG(0) = c->r[16];
    c->r[5] = 0x16; f_0887DF88(c);
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x220; f_0887C408(c);
    tail_s0_s1_tails461(c);
}



void f_08821330(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0887C614(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0891E914(Cpu *c);
void f_08979D40(Cpu *c);
void f_089C47B0(Cpu *c);

static void frame_out_tails462(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails462(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails462(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): at step 0, step 1, +86, +164 and +148 its owner's (+88), +9 = 3 and 0x0882196C (obj, the script
 * word at 0x08A8E9FC); at step 1 0x088219B0 and 0x08821424; later 0x08979D40 (s0 kept, 0x20 frame). */
SFA_FUNC(0897979C, start_from_owner_196c_e9fc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = *H(c->r[5] + 86);
        c->r[6] = 3;
        *H(c->r[16] + 86) = (uint16_t)ARG(0);
        ARG(0) = *W(c->r[5] + 164);
        *W(c->r[16] + 164) = ARG(0);
        ARG(0) = *W(c->r[5] + 148);
        *B(c->r[16] + 9) = 3;
        *W(c->r[16] + 148) = ARG(0);
        ARG(0) = 0x08A8E920u;
        c->r[5] = *W(ARG(0) + 220);
        ARG(0) = c->r[16]; f_0882196C(c);
        frame_s0_out_tails462(c);
        return;
    }
    c->r[5] = 1;
    if (ARG(0) != c->r[5]) { ARG(0) = c->r[16]; f_08979D40(c); frame_s0_out_tails462(c); return; }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails462(c);
}

/* (obj): +4 one up when its +127 is not its owner's (+88) +338 or bit 7 of its +75 is set; else unless
 * the bytes at 0x092E124D or 0x092E1276 are set 0x088219B0; then 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(08981028, by_owner_338_19b0_1424_b) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(ARG(0) + 127);
    c->r[5] = (uint32_t)S8(c->r[5] + 338);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out_tails462(c);
        return;
    }
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    ARG(0) = (uint32_t)S8(ARG(0) + 78);
    ARG(0) = c->r[5] | ARG(0);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 4) + 1u;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            frame_s0_out_tails462(c);
            return;
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_08821424(c);
        frame_s0_out_tails462(c);
        return;
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails462(c);
}

/* (fighter): y (+20) by +100 and +100 by +108; once y (+22) is below its floor (+132), +7 one up, +73
 * cleared, y the floor, +235 cleared, 0x0887C614 and 0x088616EC (fighter, 0x2D + +194); before that
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089A116C, fall_below_floor_c614_16ec_2d) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = *W(c->r[16] + 108);
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    c->r[5] += c->r[6];
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *W(c->r[16] + 100) = c->r[5];
    c->r[5] = (int32_t)c->r[6] < (int32_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails462(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    ARG(0) <<= 16;
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 73) = 0;
    *W(c->r[16] + 20) = ARG(0);
    *B(c->r[16] + 235) = 0;
    ARG(0) = c->r[16]; f_0887C614(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x2D) & 0xFFFF; f_088616EC(c);
    frame_s0_out_tails462(c);
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, +7 one up and its speeds set (+96 0x40000 for +194
 * 1, else 0x80000, its way +11; +104 and +100 0, +108 -0x6000) (s0 kept, 0x20 frame). */
SFA_FUNC(089BB478, f3ec0_unless_77_dash_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[6] = 1;
        int one = c->r[5] == c->r[6];
        ARG(0) = 0xFFFFA000u;
        c->r[5] = one ? 0x40000u : 0x80000u;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    frame_s0_out_tails462(c);
}

/* (obj): +4 one up, +5 and +1 cleared, 0x089C47B0 (obj, 8), +24 its owner's (+88), +140 = 1, +13, +12,
 * +11 the owner's, +86 the owner's +337 and +164 the owner's (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C4580, start_47b0_8_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 1) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 8; f_089C47B0(c);
    ARG(0) = *H(c->r[17] + 24);
    c->r[5] = 1;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *B(c->r[16] + 140) = 1;
    ARG(0) = *B(c->r[17] + 13);
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 12);
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 11);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    *W(c->r[16] + 164) = ARG(0);
    tail_s0_s1_tails462(c);
}

/* (obj, rec): +4 one up once the rec's +2 reaches its +119; before that y (+20) by +100 and +100 by
 * +108, and +4 one up while y (+22) is below 96, else 0x08821424 (0x20 frame). */
SFA_FUNC(089DBC4C, by_119_rise_to_96_1424) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 119) & 0xFF;
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) <<= 16;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    ARG(1) = (int32_t)ARG(1) < (int32_t)ARG(2);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        frame_out_tails462(c);
        return;
    }
    ARG(1) = *W(ARG(0) + 100);
    ARG(2) = *W(ARG(0) + 108);
    ARG(3) = *W(ARG(0) + 20);
    ARG(1) += ARG(2);
    ARG(2) = ARG(3) + ARG(1);
    *W(ARG(0) + 20) = ARG(2);
    *W(ARG(0) + 100) = ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) = (int32_t)ARG(1) < 96;
    if (ARG(1) != 0) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        frame_out_tails462(c);
        return;
    }
    f_08821424(c);
    frame_out_tails462(c);
}

/* (fighter): +543 = 2; once +96 is below zero, step 4; until then (in the air, +73 = 1, y +20 by +100
 * and +100 by +108 while its +77 is clear) x (+16) by +96 its way (+11) and +96 by +104; then 0x08861848
 * (0x20 frame). */
SFA_FUNC(088F459C, drift_until_96_step_4) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 96);
    ARG(2) = 2;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 543) = 2;
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = 4;
        *B(ARG(0) + 7) = 4;
    } else {
        ARG(3) = (uint32_t)S8(ARG(0) + 77);
        ARG(2) = *W(ARG(0) + 16);
        if (ARG(3) == 0) {
            ARG(3) = *W(ARG(0) + 20);
            c->r[8] = 1;
            c->r[9] = *W(ARG(0) + 100);
            *B(ARG(0) + 73) = 1;
            c->r[8] = *W(ARG(0) + 108);
            ARG(3) += c->r[9];
            *W(ARG(0) + 20) = ARG(3);
            ARG(3) = c->r[9] + c->r[8];
            *W(ARG(0) + 100) = ARG(3);
        }
        ARG(3) = *B(ARG(0) + 11);
        ARG(2) = ARG(3) == 0 ? ARG(2) - ARG(1) : ARG(2) + ARG(1);
        *W(ARG(0) + 16) = ARG(2);
        ARG(2) = *W(ARG(0) + 104);
        ARG(1) += ARG(2);
        *W(ARG(0) + 96) = ARG(1);
    }
    f_08861848(c);
    frame_out_tails462(c);
}

/* (fighter): x (+16) by +96, y (+20) by +100 and +100 by +108; once +100 runs below zero, +7 one up,
 * +100, +104, +96 cleared, +108 = -0x9000 and 0x088616EC (fighter, 0x3D); until then 0x08861848; then
 * 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(088FB0E0, arc_until_100_16ec_3d_ddcc) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = *W(ARG(0) + 20);
    c->r[5] += c->r[6];
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = c->r[5];
    c->r[5] = *W(ARG(0) + 108);
    c->r[7] += c->r[6];
    *W(ARG(0) + 20) = c->r[7];
    c->r[5] = c->r[6] + c->r[5];
    *W(ARG(0) + 100) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        *W(c->r[16] + 100) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0xFFFF7000u;
        *W(c->r[16] + 108) = 0xFFFF7000u;
        ARG(0) = c->r[16];
        c->r[5] = 0x3D; f_088616EC(c);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails462(c);
}

/* (fighter): y (+20) by +100, x (+16) by +96 and +100 by +108; once y (+22) is below its floor (+132),
 * it stands on it, the byte at 0x092E124B = 0x18, step 5 and +96 = 0x60000 (negated when its +11 is
 * set); then 0x08861848 (0x20 frame). */
SFA_FUNC(088FBA00, arc_below_floor_step_5_slide) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 100);
    c->r[8] = *W(ARG(0) + 96);
    ARG(1) += ARG(3);
    ARG(2) += c->r[8];
    *W(ARG(0) + 20) = ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(1) = *W(ARG(0) + 108);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(3) += ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(1);
    *W(ARG(0) + 100) = ARG(3);
    if (ARG(2) != 0) {
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        ARG(2) = 0x092E0000u;
        *H(ARG(0) + 20) = 0;
        ARG(1) = 0x18;
        ARG(2) += 0x1228;
        *B(ARG(2) + 35) = 0x18;
        ARG(1) = 5;
        *B(ARG(0) + 7) = 5;
        ARG(1) = 0x60000;
        ARG(2) = *B(ARG(0) + 11);
        *W(ARG(0) + 96) = 0x60000;
        if (ARG(2) != 0) {
            ARG(1) = 0 - *W(ARG(0) + 96);
            *W(ARG(0) + 96) = ARG(1);
        }
    }
    f_08861848(c);
    frame_out_tails462(c);
}

/* (fighter): step 2 (7 with +193 set); when 0x0886AE04 (fighter, 0x52, or 0x53 with +193) says so,
 * 0x08821330 when its +373 is set and +82 kept to its low byte with 0xC00 set; else step 1 and
 * 0x088616EC (fighter, 0x2A) (s0 kept, 0x20 frame). */
SFA_FUNC(088FFC24, ae04_by_193_82_c00_or_16ec_2a) {
    c->r[29] -= 0x20;
    c->r[5] = 2;
    c->r[6] = (uint32_t)S8(ARG(0) + 193);
    *B(ARG(0) + 7) = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        ARG(0) = 7;
        *B(c->r[16] + 7) = 7;
        ARG(0) = 0x53;
    } else {
        ARG(0) = 0x52;
    }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886AE04(c);
    int no = c->r[2] == 0;
    ARG(0) = 1;
    if (no) {
        *B(c->r[16] + 7) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; f_088616EC(c);
        frame_s0_out_tails462(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08821330(c); }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 0xFF;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) | 0xC00;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    frame_s0_out_tails462(c);
}

/* (obj): +4 one up, +9 and +14 cleared, +38 its owner's (+88), +12 = 1, +13 the owner's + 2, placed at
 * the pair of halves for the owner's +337 at 0x08A5B308, then 0x0882196C (obj, the script word at
 * 0x08A586B0) (0x20 frame). */
SFA_FUNC(08913FCC, start_at_owner_side_196c_86b0) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4);
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) += 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
    *B(ARG(0) + 9) = 0;
    *B(ARG(0) + 14) = 0;
    ARG(1) = (uint32_t)S16(ARG(2) + 38);
    ARG(3) = 1;
    *H(ARG(0) + 38) = (uint16_t)ARG(1);
    *B(ARG(0) + 12) = 1;
    ARG(1) = *B(ARG(2) + 13) + 2u;
    *B(ARG(0) + 13) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 337);
    ARG(3) = 0x08A5B308u;
    ARG(1) <<= 1;
    ARG(1) += ARG(1);
    ARG(1) += ARG(3);
    ARG(1) = *H(ARG(1));
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 337);
    ARG(1) <<= 1;
    ARG(1) += ARG(1);
    ARG(1) += ARG(3);
    ARG(1) = *H(ARG(1) + 2);
    ARG(2) = 0x08A60000u;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) - 0x7978;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(1) + 40); f_0882196C(c);
    frame_out_tails462(c);
}

/* (obj): +9 = 1, it sits 0x40 ahead of its owner's owner (+88, +92: x +18 on its floor +132, its way
 * +11) with +96 0x20000 that way and +104 cleared, y (+22) up by 0x40, +100 = 0x80000, +108 = -0x8000
 * and 0x0891E914 (obj, 0xC) (0x20 frame). */
SFA_FUNC(0891E2F0, ahead_of_owner_owner_e914_c) {
    c->r[29] -= 0x20;
    ARG(1) = 1;
    ARG(2) = *W(ARG(0) + 88);
    *B(ARG(0) + 9) = 1;
    ARG(2) = *W(ARG(2) + 92);
    ARG(1) = (uint32_t)S16(ARG(2) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(3) = (uint32_t)S16(ARG(2) + 132);
    ARG(1) = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 22) = (uint16_t)ARG(3);
    ARG(2) = *B(ARG(2) + 11);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(2) != 0) {
        ARG(1) += 0x40;
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
        ARG(1) = 0x20000;
        *W(ARG(0) + 96) = 0x20000;
    } else {
        ARG(1) -= 0x40;
        *H(ARG(0) + 18) = (uint16_t)ARG(1);
        ARG(1) = 0xFFFE0000u;
        *W(ARG(0) + 96) = 0xFFFE0000u;
    }
    *W(ARG(0) + 104) = 0;
    ARG(1) = (uint32_t)S16(ARG(0) + 22) + 0x40;
    ARG(2) = 0x80000;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = 0xFFFF8000u;
    *W(ARG(0) + 100) = 0x80000;
    *W(ARG(0) + 108) = 0xFFFF8000u;
    ARG(1) = 0xC; f_0891E914(c);
    frame_out_tails462(c);
}

/* (obj): a new object 0x08822EAC (0x29, 5) owned by it (+88) with its +14, +38, +24, +11, x (+18), y
 * (+22) and its own owner's +12, +13, +86 and +164 (s0 kept, 0x20 frame). */
SFA_FUNC(0891EE04, spawn_29_5_copy_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x29;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 5; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 14);
        *B(ARG(0) + 14) = (uint8_t)c->r[5];
        c->r[5] = *W(c->r[16] + 88);
        *W(ARG(0) + 88) = c->r[16];
        c->r[6] = (uint32_t)S8(c->r[5] + 12);
        *B(ARG(0) + 12) = (uint8_t)c->r[6];
        c->r[6] = *B(c->r[5] + 13);
        *B(ARG(0) + 13) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[16] + 38);
        *H(ARG(0) + 38) = (uint16_t)c->r[6];
        c->r[6] = *H(c->r[16] + 24);
        *H(ARG(0) + 24) = (uint16_t)c->r[6];
        c->r[6] = *B(c->r[16] + 11);
        *B(ARG(0) + 11) = (uint8_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[16] + 18);
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *H(ARG(0) + 22) = (uint16_t)c->r[6];
        c->r[6] = *H(c->r[5] + 86);
        *H(ARG(0) + 86) = (uint16_t)c->r[6];
        c->r[5] = *W(c->r[5] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    frame_s0_out_tails462(c);
}



void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_088768F0(Cpu *c);
void f_0887C408(Cpu *c);
void f_0892EF20(Cpu *c);

static void frame_out_tails463(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails463(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails463(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, owner): while the owner is at steps 1, 0, 7 (+4..+6), y (+20) by +100 and +100 by +108, then +4
 * one up once bit 7 of its +75 is set, else 0x088219B0 and 0x088215C4; once the owner moves on, +4 one
 * up (s0 kept, 0x20 frame). Two copies. */
static void while_owner_107_fall_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(1) + 4);
    ARG(3) = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    int on = ARG(2) == ARG(3);
    if (on) {
        ARG(0) = *B(ARG(1) + 5);
        on = ARG(0) == 0;
        if (on) {
            ARG(0) = *B(ARG(1) + 6);
            ARG(1) = 7;
            on = ARG(0) == ARG(1);
        }
    }
    if (on) {
        ARG(0) = *W(c->r[16] + 20);
        ARG(1) = *W(c->r[16] + 100);
        ARG(2) = *W(c->r[16] + 108);
        ARG(0) += ARG(1);
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = ARG(1) + ARG(2);
        ARG(1) = (uint32_t)S8(c->r[16] + 75);
        *W(c->r[16] + 100) = ARG(0);
        if ((int32_t)ARG(1) >= 0) {
            ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c);
            ARG(0) = c->r[16]; c->r[31] = b[1]; f_088215C4(c);
            frame_s0_out_tails463(c);
            return;
        }
    }
    ARG(0) = *B(c->r[16] + 4) + 1u;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    frame_s0_out_tails463(c);
}

/* (obj, owner): +9 = 1, y (+22) up by the owner's floor (+132) + 0x70, +100 = -0x20000, +108 = -0x1000,
 * x (+18) moved by the half for +78 / 2 in tab its way (+11), then 0x0882196C (obj, the script word at
 * script) (0x20 frame). Two copies. */
static void drop_by_78_196c_at(Cpu *c, uint32_t tab, uint32_t script, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(2) = 1;
    *B(ARG(0) + 9) = 1;
    ARG(1) = (uint32_t)S16(ARG(1) + 132);
    ARG(2) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) += ARG(2);
    ARG(3) = (uint32_t)S8(ARG(0) + 78);
    ARG(1) += 0x70;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = 0xFFFE0000u;
    ARG(2) = 0xFFFFF000u;
    *W(ARG(0) + 100) = 0xFFFE0000u;
    *W(ARG(0) + 108) = 0xFFFFF000u;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 1);
    ARG(2) = tab;
    ARG(1) += ARG(1);
    ARG(3) = ARG(1) + ARG(2);
    c->r[8] = *B(ARG(0) + 11);
    ARG(3) = (uint32_t)S16(ARG(3));
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = script;
    ARG(2) = c->r[8] != 0 ? ARG(2) - ARG(3) : ARG(2) + ARG(3);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(3) = *W(ARG(1) + 4);
    ARG(1) = ARG(3); c->r[31] = back; f_0882196C(c);
    frame_out_tails463(c);
}

/* (obj, owner): while the owner is at steps 1, 0, 7 (+4..+6), 0x088219B0, a pending +76 cleared with x
 * (+18) moved 0xC its way (+11), and 0x088215C4; once the owner moves on, +4 one up (s0 kept, 0x20
 * frame). */
SFA_FUNC(08993610, while_owner_107_19b0_nudge_15c4) {
    c->r[29] -= 0x20;
    c->r[6] = *B(c->r[5] + 4);
    c->r[7] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int on = c->r[6] == c->r[7];
    if (on) {
        ARG(0) = *B(c->r[5] + 5);
        on = ARG(0) == 0;
        if (on) {
            ARG(0) = *B(c->r[5] + 6);
            c->r[5] = 7;
            on = ARG(0) == c->r[5];
        }
    }
    if (!on) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out_tails463(c);
        return;
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) != 0) {
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 76) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += c->r[5] != 0 ? 0xC : 0xFFFFFFF4u;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails463(c);
}

SFA_FUNC(089936A8, while_owner_107_fall_a) {
    static const uint32_t b[2] = { 0x08993728u, 0x08993730u };
    while_owner_107_fall_at(c, b);
}

SFA_FUNC(089999C4, while_owner_107_fall_b) {
    static const uint32_t b[2] = { 0x08999A44u, 0x08999A4Cu };
    while_owner_107_fall_at(c, b);
}

/* (fighter): +7 one up, +123 and +10 cleared, +260 the byte for its +194 at 0x08AA3CC0, 0x0887C408
 * (fighter, +337, 0x208 + +194), 0x0886CA2C (fighter, 2), 0x08837098, +262 = 1, +83 = 0x18 and
 * 0x088616EC (fighter, 0x17 + +194) (s0 kept, 0x20 frame). As 0x08959440 with another table. */
SFA_FUNC(089B1794, start_260_by_194_c408_ca2c_16ec_17_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x08AA0000u;
    *B(c->r[16] + 123) = 0;
    ARG(0) += 0x3CC0;
    *B(c->r[16] + 10) = 0;
    ARG(0) = c->r[6] + ARG(0);
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 260) = (uint8_t)ARG(0);
    c->r[6] += 0x208;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[5] = 2; f_0886CA2C(c);
    ARG(0) = c->r[16]; f_08837098(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    ARG(0) = c->r[16] + 0x53;
    c->r[5] = 0x18;
    *B(ARG(0)) = 0x18;
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] = (c->r[5] + 0x17) & 0xFFFF; f_088616EC(c);
    frame_s0_out_tails463(c);
}

/* (angle, r): v0 = r * the sine for the low five bits of angle (a quarter-wave of halves at 0x08AB5FAA,
 * mirrored) / 0xFFFF, negated for the second half-turn (leaf). */
SFA_FUNC(089CB5B4, sine_by_angle_5faa) {
    ARG(0) &= 0xFF;
    ARG(0) &= 0x1F;
    ARG(2) = (int32_t)ARG(0) < 9;
    int q0 = ARG(2) != 0;
    ARG(2) = (int32_t)ARG(0) < 17;
    if (q0) {
        ARG(2) = (uint32_t)(int32_t)(int8_t)ARG(0);
    } else {
        int q1 = ARG(2) != 0;
        ARG(2) = (int32_t)ARG(0) < 25;
        if (q1) {
            ARG(2) = 0x10 - ARG(0);
            ARG(2) = (uint32_t)(int32_t)(int8_t)ARG(2);
        } else {
            int q2 = ARG(2) != 0;
            ARG(2) = 0x20;
            if (q2) {
                ARG(2) = ARG(0) & 0xF;
            } else {
                ARG(2) = ARG(2) - ARG(0);
                ARG(2) = (uint32_t)(int32_t)(int8_t)ARG(2);
            }
        }
    }
    ARG(3) = 0x08AB5FAAu;
    ARG(2) += ARG(2);
    ARG(2) += ARG(3);
    ARG(2) = *H(ARG(2));
    ARG(3) = 0xFFFF;
    { int64_t m = (int64_t)(int32_t)ARG(2) * (int32_t)ARG(1); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(1) = c->lo;
    DIV(c, ARG(1), ARG(3));
    ARG(0) = (int32_t)ARG(0) < 16;
    c->r[2] = c->lo;
    if (ARG(0) == 0) c->r[2] = 0 - c->r[2];
}

/* (menu): +128 one up, +3 cleared, +55 = 7, +6 = 0xC0, +10 = 0x50, +12 = -0x70, +24 = 0x14, +14 = 0xF0,
 * +26 = 0x24, +56 = 10, +136 = 0xA0, the rows at +36 and +42 cleared and at +48 set to 0xE0 (leaf). */
SFA_FUNC(088D1598, menu_rows_e0_c0_50) {
    ARG(1) = *B(ARG(0) + 128);
    ARG(2) = 7;
    ARG(1) += 1;
    *B(ARG(0) + 128) = (uint8_t)ARG(1);
    *B(ARG(0) + 3) = 0;
    ARG(1) = 0xC0;
    *B(ARG(0) + 55) = 7;
    ARG(2) = 0x50;
    *H(ARG(0) + 6) = 0xC0;
    ARG(1) = 0xFFFFFF90u;
    *H(ARG(0) + 10) = 0x50;
    ARG(2) = 0x14;
    *H(ARG(0) + 12) = 0xFF90;
    ARG(1) = 0xF0;
    *H(ARG(0) + 24) = 0x14;
    ARG(2) = 0x24;
    *H(ARG(0) + 14) = 0xF0;
    ARG(1) = 0xA;
    *H(ARG(0) + 26) = 0x24;
    ARG(2) = 0xA0;
    *B(ARG(0) + 56) = 0xA;
    *B(ARG(0) + 136) = 0xA0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0;
    ARG(1) = 0xE0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0xE0;
}

/* (fighter): +7 one up, in the air (+73 = 1), its link (+0x334) at steps 2, 0, 0, 0, its owner (+92) on
 * its floor with +656 cleared and turned round (+11), its speeds set (+96 0x40000 its way, +11; +104,
 * +100 0, +108 -0x6000) and 0x088616EC (fighter, 2) (0x20 frame). */
SFA_FUNC(0891BEA4, link_2_owner_turn_hop_16ec_2) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 92);
    ARG(3) = *B(ARG(0) + 7);
    ARG(2) = ARG(0) + 0x334;
    ARG(2) = *W(ARG(2));
    ARG(3) += 1;
    c->r[8] = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(3);
    *B(ARG(0) + 73) = 1;
    ARG(3) = 2;
    *B(ARG(2) + 4) = 2;
    *B(ARG(2) + 5) = 0;
    *B(ARG(2) + 6) = 0;
    *B(ARG(2) + 7) = 0;
    ARG(2) = (uint32_t)S16(ARG(1) + 132);
    *B(ARG(1) + 656) = 0;
    *H(ARG(1) + 22) = (uint16_t)ARG(2);
    ARG(2) = 0x40000;
    *W(ARG(0) + 96) = 0x40000;
    *W(ARG(0) + 104) = 0;
    *W(ARG(0) + 100) = 0;
    ARG(3) = *B(ARG(0) + 11);
    ARG(2) = 0xFFFFA000u;
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 108) = 0xFFFFA000u;
    if (ARG(3) == 0) {
        ARG(2) = 0 - *W(ARG(0) + 96);
        *W(ARG(0) + 96) = ARG(2);
    }
    ARG(2) = *B(ARG(1) + 11) ^ 1;
    *B(ARG(1) + 11) = (uint8_t)ARG(2);
    ARG(1) = 2; f_088616EC(c);
    frame_out_tails463(c);
}

/* (obj): unless the bytes at 0x092E124D or 0x092E1276 are set: at its first step (+6) step 1, 0x0892EF20
 * and +82 = 2; later its count at +82 one down and at zero +0 = 1 and steps 1, 0, 0, 0; then
 * 0x088768F0; and 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(0892ED78, start_ef20_count_82_68f0_1424) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 78);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[6] | c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 6);
        int first = ARG(0) == 0;
        ARG(0) = 1;
        if (first) {
            *B(c->r[16] + 6) = 1;
            ARG(0) = c->r[16]; f_0892EF20(c);
            ARG(0) = 2;
            *H(c->r[16] + 82) = 2;
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int run = ARG(0) != 0;
            ARG(0) = 1;
            if (!run) {
                *B(c->r[16]) = 1;
                *B(c->r[16] + 4) = 1;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                *B(c->r[16] + 7) = 0;
            }
        }
        ARG(0) = c->r[16]; f_088768F0(c);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails463(c);
}

/* (obj, owner): x (+16) by +96, y (+20) by +100 and +100 by +108; once it is down to the owner's floor
 * (+132), +5 one up, it stands on that floor and 0x0882196C (obj, the script word at 0x08A6C140); before
 * that 0x088219B0 (0x20 frame). */
SFA_FUNC(089336F0, arc_to_owner_floor_196c) {
    c->r[29] -= 0x20;
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 96);
    c->r[8] = ARG(1);
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) += ARG(3);
    ARG(3) = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 108);
    ARG(1) += ARG(3);
    *W(ARG(0) + 20) = ARG(1);
    ARG(1) = ARG(3) + ARG(2);
    *W(ARG(0) + 100) = ARG(1);
    ARG(2) = (uint32_t)S16(c->r[8] + 132);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    ARG(1) = ARG(0);
    ARG(2) = (int32_t)ARG(2) < (int32_t)ARG(3);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[8];
    if (ARG(2) != 0) { ARG(0) = ARG(1); f_088219B0(c); frame_out_tails463(c); return; }
    ARG(2) = *B(ARG(1) + 5) + 1u;
    *B(ARG(1) + 5) = (uint8_t)ARG(2);
    ARG(0) = (uint32_t)S16(ARG(0) + 132);
    ARG(2) = 0x08A70000u;
    *H(ARG(1) + 22) = (uint16_t)ARG(0);
    ARG(0) = ARG(2) - 0x3F08;
    ARG(2) = *W(ARG(0) + 72);
    ARG(0) = ARG(1);
    ARG(1) = ARG(2); f_0882196C(c);
    frame_out_tails463(c);
}

/* (fighter): when its +77 is set, +7 one up, 0x0886E3CC (9, 0xF) for it and its owner (+92) and
 * 0x0886B144 (fighter, 0x6B/0x6C, or 1/0x1B when the owner's +698 is set; the second with its +820 set);
 * then 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898CA20, if_77_e3cc_both_b144_by_698_820) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 9;
        c->r[6] = 0xF; f_0886E3CC(c);
        ARG(0) = c->r[17]; c->r[5] = 9; c->r[6] = 0xF; f_0886E3CC(c);
        ARG(0) = (uint32_t)S8(c->r[17] + 698);
        int set = ARG(0) != 0;
        c->r[17] = *W(c->r[16] + 820);
        if (set) ARG(0) = c->r[17] == 0 ? 1 : 0x1B;
        else ARG(0) = c->r[17] == 0 ? 0x6B : 0x6C;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16]; f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    tail_s0_s1_tails463(c);
}

/* (obj, owner): +9 = 1, +13 up by 4, turned round (+11), x (+18) 0x80 back toward its old way, y (+22)
 * up by 0x20, 0x0882196C (obj, the script word at 0x08A95D90) and 0x0887C408 (owner, owner's +337,
 * 0x225) and (.., 0x228) (s0 kept, 0x20 frame). */
SFA_FUNC(08993244, turn_back_196c_c408_pair) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 13);
    *W(c->r[29] + 16) = c->r[16];
    c->r[7] = *B(ARG(0) + 11);
    c->r[8] = 1;
    c->r[16] = c->r[5];
    *B(ARG(0) + 9) = 1;
    c->r[5] = c->r[6] + 4;
    c->r[6] = c->r[7] ^ 1;
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 11);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] += c->r[6] != 0 ? 0xFFFFFF80u : 0x80u;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22) + 0x20;
    c->r[6] = 0x08A90000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 0x5D58;
    c->r[5] = *W(c->r[5] + 56); f_0882196C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x225; f_0887C408(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x228; f_0887C408(c);
    frame_s0_out_tails463(c);
}

SFA_FUNC(08993340, drop_by_78_196c_a) { drop_by_78_196c_at(c, 0x08A96960u, 0x08A95D58u, 0x089933C8u); }

SFA_FUNC(08999604, drop_by_78_196c_b) { drop_by_78_196c_at(c, 0x08A98B60u, 0x08A96F98u, 0x0899968Cu); }

/* (obj, owner): +9 = 1, +13 up by 4, turned round (+11), x (+18) 0x80 back toward its old way, y (+22)
 * up by 0x20, 0x0882196C (obj, the script word at 0x08A96FD0) and 0x0887C408 (owner, owner's +337,
 * 0x225) and (.., 0x228) (s0 kept, 0x20 frame). As 0x08993244 with another script. */
SFA_FUNC(08999558, turn_back_196c_c408_pair_b) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 13);
    *W(c->r[29] + 16) = c->r[16];
    c->r[7] = *B(ARG(0) + 11);
    c->r[8] = 1;
    c->r[16] = c->r[5];
    *B(ARG(0) + 9) = 1;
    c->r[5] = c->r[6] + 4;
    c->r[6] = c->r[7] ^ 1;
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = *B(ARG(0) + 11);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] += c->r[6] != 0 ? 0xFFFFFF80u : 0x80u;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22) + 0x20;
    c->r[6] = 0x08A90000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = c->r[6] + 0x6F98;
    c->r[5] = *W(c->r[5] + 56); f_0882196C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x225; f_0887C408(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x228; f_0887C408(c);
    frame_s0_out_tails463(c);
}

/* (fighter): a pending +77 cleared with +7 one up, 0x0886B68C (fighter, 0x53) and 0x0886E3CC (9, 4) for
 * its owner (+92) and itself; then while the owner's +698 is clear step 2, 0x0886B144 (fighter, 1) and
 * 0x088616EC (fighter, 0xC), else 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089A1854, if_77_b68c_53_by_owner_698) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 77) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x53; f_0886B68C(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 4; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[17] + 698);
    int set = ARG(0) != 0;
    ARG(0) = 2;
    if (set) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails463(c); return; }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16]; c->r[5] = 1; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[5] = 0xC; f_088616EC(c);
    tail_s0_s1_tails463(c);
}

/* (fighter): its owner (+92) takes its four speeds and moves by them (x +16, y +20, +96 by +104, +100 by
 * +108); v0 = 1 when the owner's y (+22) + its script's (+296) +3 is still below the fighter's floor
 * (+132), else 0 (leaf). */
SFA_FUNC(089A1F44, owner_takes_speeds_below_floor) {
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = *W(ARG(0) + 96);
    *W(ARG(1) + 96) = ARG(2);
    ARG(2) = *W(ARG(0) + 100);
    *W(ARG(1) + 100) = ARG(2);
    ARG(2) = *W(ARG(0) + 104);
    ARG(3) = *W(ARG(1) + 16);
    *W(ARG(1) + 104) = ARG(2);
    ARG(2) = *W(ARG(0) + 108);
    c->r[8] = *W(ARG(1) + 96);
    *W(ARG(1) + 108) = ARG(2);
    ARG(2) = *W(ARG(1) + 104);
    ARG(3) += c->r[8];
    c->r[9] = *W(ARG(1) + 20);
    *W(ARG(1) + 16) = ARG(3);
    ARG(2) = c->r[8] + ARG(2);
    ARG(3) = *W(ARG(1) + 100);
    *W(ARG(1) + 96) = ARG(2);
    ARG(2) = *W(ARG(1) + 108);
    c->r[8] = c->r[9] + ARG(3);
    *W(ARG(1) + 20) = c->r[8];
    ARG(2) = ARG(3) + ARG(2);
    *W(ARG(1) + 100) = ARG(2);
    ARG(2) = *W(ARG(1) + 296);
    ARG(1) = (uint32_t)S16(ARG(1) + 22);
    ARG(2) = *B(ARG(2) + 3);
    ARG(0) = (uint32_t)S16(ARG(0) + 132);
    ARG(1) += ARG(2);
    ARG(1) += 0x100;
    ARG(0) += 0x100;
    c->r[2] = 0;
    ARG(0) = (int32_t)ARG(1) < (int32_t)ARG(0);
    if (ARG(0) != 0) c->r[2] = 1;
}



void f_0880AA74(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_088233BC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886C2B4(Cpu *c);
void f_0886C7E4(Cpu *c);
void f_0886C9F0(Cpu *c);
void f_0886DD68(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08877258(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887DD30(Cpu *c);
void f_08881F70(Cpu *c);
void f_088B9F50(Cpu *c);
void f_088D2C8C(Cpu *c);
void f_088D2D54(Cpu *c);
void f_088D2D74(Cpu *c);
void f_088D2DBC(Cpu *c);
void f_088D35D0(Cpu *c);
void f_088D36D0(Cpu *c);
void f_088D3960(Cpu *c);
void f_088D3968(Cpu *c);
void f_088D3B88(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_089885CC(Cpu *c);

static void frame_out_tails464(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails464(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails464(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x088D3EC0; then unless its +77 is set, +7 one up and its speeds set (for +194 1: +96
 * 0x20000, +100 -0x20000; else +96 0x80000, +100 -0x10000; +104 0, +108 -0x8000; +96 its way, +11) (s0
 * kept, 0x20 frame). */
SFA_FUNC(089BB36C, f3ec0_unless_77_dive_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[6] = 1;
        int one = c->r[5] == c->r[6];
        ARG(0) = 0xFFFF8000u;
        c->r[5] = one ? 0x20000u : 0x80000u;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = 0;
        c->r[5] = one ? 0xFFFE0000u : 0xFFFF0000u;
        *W(c->r[16] + 100) = c->r[5];
        *W(c->r[16] + 108) = 0xFFFF8000u;
        ARG(0) = *B(c->r[16] + 11);
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    frame_s0_out_tails464(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088D36D0, 0x088D2DBC, 0x088616EC (fighter, 0x11), 0x0886DDCC, 0x088D3960 (fighter, 0, 0),
 * 0x088D3968 (fighter, -0x2E, 0), 0x088D2D54, 0x088D2D74 (owner +92) and 0x0886B68C (fighter, 0x6B);
 * then 0x0886DDCC (s0, s1 kept, 0x20 frame). As 0x089BA7F0 with another effect. */
SFA_FUNC(089BB6EC, f35d0_land_36d0_16ec_11_b68c_6b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_088D3EC0(c);
    ARG(0) = c->r[16]; f_08862004(c);
    ARG(0) = c->r[16]; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_088D36D0(c);
        ARG(0) = c->r[16]; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x11; f_088616EC(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; f_088D3960(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFD2u; c->r[6] = 0; f_088D3968(c);
        ARG(0) = c->r[16]; f_088D2D54(c);
        ARG(0) = c->r[17]; f_088D2D74(c);
        ARG(0) = c->r[16]; c->r[5] = 0x6B; f_0886B68C(c);
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    tail_s0_s1_tails464(c);
}

/* (obj): +4 one up once bit 7 of its +75 is set; else 0x088D3B88, a pending +77 of 1 cleared with
 * 0x088D2C8C (owner +88, 4), and a pending +76 cleared with 0x0887C408 (owner, owner's +337, the half for
 * it in the owner's list at +292, when both are set) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C3D4C, by_75_or_3b88_2c8c_c408_by_76) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        tail_s0_s1_tails464(c);
        return;
    }
    ARG(0) = c->r[16]; f_088D3B88(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[17];
        c->r[5] = 4; f_088D2C8C(c);
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    if (c->r[5] == 0) { tail_s0_s1_tails464(c); return; }
    ARG(0) = *W(c->r[17] + 292);
    int none = ARG(0) == 0;
    c->r[5] += c->r[5];
    if (!none) {
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0));
        int zero = ARG(0) == 0;
        c->r[6] = ARG(0);
        if (!zero) {
            c->r[5] = (uint32_t)S8(c->r[17] + 337);
            ARG(0) = c->r[17]; f_0887C408(c);
        }
    }
    *B(c->r[16] + 76) = 0;
    tail_s0_s1_tails464(c);
}

/* (rec, _, flags): 0x088B9F50 (2), 0x088233BC for each of the 32 0x94-byte entries at 0x092E2B88 that is
 * live (+90) and of kind 0x1A (+91), then the four flags and the rec's +138 cleared (s0..s4 kept, 0x30
 * frame). */
SFA_FUNC(08835A38, clear_kind_1a_entries) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    c->r[16] = c->r[6];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = 2; f_088B9F50(c);
    c->r[20] = 0x092E2B88u;
    c->r[19] = 0;
    c->r[18] = 0x1A;
    int more;
    do {
        ARG(0) = *B(c->r[20] + 90);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[20] + 91);
            if (ARG(0) == c->r[18]) { ARG(0) = c->r[20]; f_088233BC(c); }
        }
        c->r[19] += 1;
        ARG(0) = (int32_t)c->r[19] < 32;
        more = ARG(0) != 0;
        c->r[20] += 0x94;
    } while (more);
    *B(c->r[16] + 3) = 0;
    *B(c->r[16] + 2) = 0;
    *B(c->r[16] + 1) = 0;
    *B(c->r[16]) = 0;
    *B(c->r[17] + 138) = 0;
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): unless the byte at 0x092E124D or its owner's (+88) +127 is set, x (+16) by +96 and y (+20) by
 * +100, and while the bytes at 0x08E7594B and 0x08E75952 add up to more than zero 0x088219B0 and +4
 * one up once bit 7 of its +75 is set (else nothing more); then 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(08941DDC, drift_19b0_by_594b_1424) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[5] = (uint32_t)S8(c->r[5] + 37);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 127);
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = *W(c->r[16] + 20);
            ARG(0) += c->r[5];
            c->r[5] = *W(c->r[16] + 100);
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = c->r[6] + c->r[5];
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = 0x08E75910u;
            c->r[5] = (uint32_t)S8(ARG(0) + 59);
            ARG(0) = (uint32_t)S8(ARG(0) + 66);
            ARG(0) = c->r[5] + ARG(0);
            if (ARG(0) == 0) { frame_s0_out_tails464(c); return; }
            ARG(0) = c->r[16]; f_088219B0(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) {
                ARG(0) = *B(c->r[16] + 4) + 1u;
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails464(c);
}

/* (obj): by its owner's (+88) steps (+4, +5): at 1, 4, or at 1, 0, 7 (+6), 0x0882196C (obj, the script
 * for the owner's +77 + 2 at 0x08A92D68); otherwise 0x089885CC (0x20 frame). */
SFA_FUNC(08988C1C, by_owner_steps_196c_or_85cc) {
    c->r[29] -= 0x20;
    ARG(3) = *W(ARG(0) + 88);
    ARG(2) = (uint32_t)S8(ARG(3) + 77);
    ARG(1) = *B(ARG(3) + 4);
    c->r[8] = *B(ARG(3) + 5);
    ARG(1) <<= 8;
    ARG(1) |= c->r[8];
    c->r[8] = 0x104;
    *W(c->r[29] + 16) = c->r[31];
    int s14 = ARG(1) == c->r[8];
    ARG(2) += 2;
    if (s14) {
        ARG(1) = ARG(2) << 2;
        ARG(2) = 0x08A92D68u;
        ARG(1) += ARG(2);
        ARG(1) = *W(ARG(1)); f_0882196C(c);
        frame_out_tails464(c);
        return;
    }
    c->r[8] = 0x100;
    if (ARG(1) != c->r[8]) { f_089885CC(c); frame_out_tails464(c); return; }
    ARG(1) = *B(ARG(3) + 6);
    ARG(3) = 7;
    int s7 = ARG(1) == ARG(3);
    ARG(1) = ARG(2) << 2;
    if (!s7) { f_089885CC(c); frame_out_tails464(c); return; }
    ARG(2) = 0x08A92D68u;
    ARG(1) += ARG(2);
    ARG(1) = *W(ARG(1)); f_0882196C(c);
    frame_out_tails464(c);
}

/* (obj, owner): +4 one up, it takes the owner's +24, +12, +13, +11, +14, +38, x (+18), floor (+132, as
 * its y +22), +86 (its +337) and +164, then the handler for its +3 at 0x08A96938 called with (obj,
 * owner) (0x20 frame). */
SFA_FUNC(089931A4, copy_owner_handler_by_3) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)ARG(2);
    ARG(2) = *H(ARG(1) + 24);
    *H(ARG(0) + 24) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1) + 12);
    *B(ARG(0) + 12) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 13);
    *B(ARG(0) + 13) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 11);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 14);
    *B(ARG(0) + 14) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 38);
    *H(ARG(0) + 38) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 132);
    *H(ARG(0) + 22) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1) + 337);
    ARG(3) = *B(ARG(0) + 3);
    *H(ARG(0) + 86) = (uint16_t)ARG(2);
    ARG(2) = *W(ARG(1) + 164);
    *W(ARG(0) + 164) = ARG(2);
    ARG(2) = 0x08A96938u;
    ARG(3) <<= 2;
    ARG(2) = ARG(3) + ARG(2);
    ARG(2) = *W(ARG(2));
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(2));
    frame_out_tails464(c);
}

/* (obj): unless bit 0 or 1 of the byte at 0x08E75930 is set, for two of 0x08881F70's answers (s2 = 2,
 * then 1, while there is one) its x (+18) moved by the half for s2 at 0x08A9E91A, the other way when the
 * obj faces right (+11) (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089A85AC, nudge_1f70_two_by_e91a) {
    c->r[29] -= 0x20;
    ARG(1) = *B(0x08E75930u);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = ARG(1) & 3;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    if (ARG(0) == 0) {
        do {
            ARG(0) = c->r[16]; f_08881F70(c);
            ARG(2) = c->r[2];
            ARG(0) = c->r[18] + c->r[18];
            if (ARG(2) == 0) break;
            ARG(1) = (uint32_t)S16(ARG(0) + c->r[17]);
            ARG(3) = *B(c->r[16] + 11);
            ARG(0) = (uint32_t)S16(ARG(2) + 18);
            if (ARG(3) != 0) { ARG(1) = 0 - ARG(1); }
            ARG(0) += ARG(1);
            ARG(1) = c->r[18] - 1;
            *H(ARG(2) + 18) = (uint16_t)ARG(0);
        } while ((int32_t)c->r[18] > 0);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): 0 when its +634 is set; else on the ground (+73 clear) after 0x0886C9F0 and 0x0886C7E4 both
 * answer it faces its +697 (+11), or in the air with +251 clear after 0x0886C2B4 answers, it goes to
 * step 1, 0, 8, 0 (+4..+7), +236 = 0xF, 0x0886DD68 and 1; otherwise 0 (s0 kept, 0x20 frame). */
SFA_FUNC(089AA83C, try_step_1_0_8_dd68) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 634);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    int go = 0;
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 251);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; f_0886C2B4(c);
                go = c->r[2] != 0;
                ARG(0) = 1;
            }
        } else {
            ARG(0) = c->r[16]; f_0886C9F0(c);
            if (c->r[2] != 0) {
                ARG(0) = c->r[16]; f_0886C7E4(c);
                if (c->r[2] != 0) {
                    ARG(0) = (uint32_t)S8(c->r[16] + 697);
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                    ARG(0) = 1;
                    go = 1;
                }
            }
        }
    }
    if (go) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 8;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 8;
        ARG(0) = 0xF;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 0xF;
        ARG(0) = c->r[16]; f_0886DD68(c);
        c->r[2] = 1;
    } else {
        c->r[2] = 0;
    }
    frame_s0_out_tails464(c);
}

/* (angle, length): the cosine of a 32-step angle (its low five bits) scaled to the length, from the
 * quarter-wave of halves at 0x08AB5F98 (0xFFFF = 1); negative from step 8 to step 23. */
SFA_FUNC(089CB50C, cosine_32_by_5f98) {
    ARG(0) &= 0x1F;
    int32_t a = (int32_t)ARG(0);
    if (a < 9) ARG(2) = (uint32_t)a;
    else if (a < 17) ARG(2) = (uint32_t)(16 - a);
    else if (a < 25) ARG(2) = (uint32_t)(a & 0xF);
    else ARG(2) = (uint32_t)(32 - a);
    ARG(2) = *H(0x08AB5F98u + ARG(2) * 2);
    ARG(3) = 0xFFFF;
    { int64_t m = (int64_t)(int32_t)ARG(2) * (int32_t)ARG(1); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    ARG(1) = c->lo;
    DIV(c, ARG(1), ARG(3));
    ARG(1) = a < 8;
    c->r[2] = c->lo;
    ARG(0) = a < 24;
    if (ARG(1) == 0 && ARG(0) != 0) c->r[2] = 0 - c->r[2];
}

/* (obj): unless the round's +93 is set, its +18 cleared when a side named by its +53 (bit 0, bit 1) has
 * bit 15 of its settings word (0x08E75BA4, 0x08E75BD0) set; then +18 one down, and below zero +6 one up,
 * +18 = 0x1E and 0x0880AA74 (0x10 frame). */
SFA_FUNC(088D1A8C, count_18_by_settings_aa74) {
    c->r[29] -= 0x10;
    c->r[5] = (uint32_t)S8(0x08E7596Du);
    *W(c->r[29]) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 53);
        c->r[6] = c->r[5] & 1;
        int clear = 0;
        if (c->r[6] != 0) {
            c->r[6] = *W(0x08E75BA4u) & 0x8000;
            clear = c->r[6] != 0;
        } else {
            c->r[6] = 0x08E70000u;
        }
        if (!clear) {
            c->r[5] &= 2;
            if (c->r[5] != 0) {
                c->r[5] = *W(0x08E75BD0u) & 0x8000;
                clear = c->r[5] != 0;
            } else {
                c->r[5] = 0x08E70000u;
            }
        }
        if (clear) *H(ARG(0) + 18) = 0;
    }
    c->r[5] = (uint32_t)S16(ARG(0) + 18) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *H(ARG(0) + 6) + 1u;
        c->r[6] = 0x1E;
        *H(ARG(0) + 6) = (uint16_t)c->r[5];
        *H(ARG(0) + 18) = 0x1E; f_0880AA74(c);
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (fighter): y (+20) by +100 and +100 by +108; once +100 is below zero +7 one up and 0x088616EC
 * (fighter, +194 + 0x34); until then +74 = 1 when 0x08877258 (fighter, 0x08A45284) answers (with +373
 * set) or its +760 has any of bits 0..9 (with +373 clear), and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088F41F8, rise_by_373_7258_or_760_74) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(ARG(0) + 100) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (c->r[5] + 0x34) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
        frame_s0_out_tails464(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = 0x08A40000u;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 0x08A45284u; f_08877258(c);
        int none = c->r[2] == 0;
        ARG(0) = 1;
        if (!none) *B(c->r[16] + 74) = 1;
    } else {
        ARG(0) = *H(c->r[16] + 760) & 0x3FF;
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (!none) *B(c->r[16] + 74) = 1;
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails464(c);
}

/* (fighter): when its +77 is set, +7 one up, +77 cleared, its speeds set (+96 0x20000 its way, the
 * other way when it faces right (+11), +104 0, +100 0x4A000, +108 -0x6000), 0x0887DD30 (fighter, 0x54),
 * 0x0886E3CC (its opponent (+92), 9, 8) and (fighter, 9, 0xC) and 0x0886B144 (fighter, 0x53); then
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088FFEC0, by_77_leap_dd30_e3cc_b144_53) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] != 0 ? 0xFFFE0000u : 0x20000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x4A000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x4A000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = c->r[16];
        c->r[5] = 0x54; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9;
        c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 0xC; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x53; f_0886B144(c);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails464(c);
}



void f_08821330(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08828C04(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886C8F4(Cpu *c);
void f_0886D2EC(Cpu *c);
void f_0887684C(Cpu *c);
void f_088768F0(Cpu *c);
void f_088D2C8C(Cpu *c);
void f_088D3D94(Cpu *c);
void f_088D3DD8(Cpu *c);
void f_088D3EC0(Cpu *c);
void f_0891B994(Cpu *c);
void f_08971D6C(Cpu *c);

static void frame_out_tails465(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails465(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails465(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj, timer): from a count (+2) of 32 on, +1 = 1 and 0x0882196C (obj, the script for the count's
 * level (0 below 121, then 241, 481, 961, 1441, 1921, 2401, 2881, 3361, else 9) in its owner's (+88)
 * +0x3D8 list) (0x20 frame). Two copies. */
static void by_count_level_196c_at(Cpu *c, uint32_t ra) {
    static const uint16_t lim[9] = { 121, 241, 481, 961, 1441, 1921, 2401, 2881, 3361 };
    c->r[29] -= 0x20;
    ARG(1) += 2;
    ARG(2) = *H(ARG(1));
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = (int32_t)ARG(2) < 32;
    int early = ARG(2) != 0;
    ARG(2) = 1;
    if (!early) {
        *B(ARG(0) + 1) = 1;
        ARG(2) = *H(ARG(1));
        uint32_t lvl = 9;
        for (uint32_t k = 0; k < 9; k++) {
            ARG(3) = (int32_t)ARG(2) < lim[k];
            if (ARG(3) != 0) { lvl = k; break; }
        }
        ARG(1) = lvl << 2;
        ARG(2) = *W(*W(ARG(0) + 88) + 0x3D8);
        ARG(1) = ARG(2) + ARG(1);
        ARG(1) = *W(ARG(1)); c->r[31] = ra; f_0882196C(c);
    }
    frame_out_tails465(c);
}

/* (obj): it faces as its owner's (+88) opponent (+92) does and sits at that one's spot (+18, +22) moved
 * by the point pair for the opponent's +338 and the owner's (+296) +8 in the owner's block's (+416) +36
 * lists (x the obj's way), plus the high halves of its +96 and +100. */
SFA_FUNC(0893B1A4, place_by_opponent_point) {
    ARG(1) = *W(ARG(0) + 88);
    ARG(3) = *W(ARG(1) + 92);
    ARG(2) = *W(ARG(1) + 416);
    c->r[8] = (uint32_t)S8(ARG(3) + 338);
    ARG(2) = *W(ARG(2) + 36);
    ARG(1) = *W(ARG(1) + 296);
    c->r[8] <<= 2;
    ARG(2) += c->r[8];
    ARG(1) = *B(ARG(1) + 8);
    ARG(2) = *W(ARG(2));
    ARG(1) <<= 2;
    c->r[8] = *B(ARG(3) + 11);
    ARG(1) += ARG(1);
    ARG(2) += ARG(1);
    *B(ARG(0) + 11) = (uint8_t)c->r[8];
    ARG(1) = *W(ARG(0) + 96);
    c->r[8] = (uint32_t)S16(ARG(2));
    c->r[9] = *B(ARG(0) + 11);
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 16);
    ARG(1) = c->r[8] + ARG(1);
    if (c->r[9] != 0) ARG(1) = 0 - ARG(1);
    ARG(1) = (uint32_t)((int32_t)(ARG(1) << 16) >> 16);
    c->r[8] = (uint32_t)S16(ARG(3) + 18);
    c->r[9] = *W(ARG(0) + 100);
    ARG(1) = c->r[8] + ARG(1);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(2) + 2);
    ARG(2) = (uint32_t)((int32_t)c->r[9] >> 16);
    ARG(3) = (uint32_t)S16(ARG(3) + 22);
    ARG(1) = ARG(1) + ARG(2) + ARG(3);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
}

SFA_FUNC(089B3CFC, by_count_level_196c_b) { by_count_level_196c_at(c, 0x089B3DACu); }

/* (fighter): +591 = 1 and a new object 0x08822EAC (0x16, 0) kept at its +88 and owned by it (+88), with
 * its +338 (+3), +73 = 5, +72 = 1, its +12, +13, +14, +24, +38, +15 and its floor (+132) as y (+22) (s0,
 * s1 kept, 0x20 frame). */
SFA_FUNC(08978A3C, spawn_16_shadow_at_88) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 1;
    *B(c->r[16] + 591) = 1;
    ARG(0) = 0x16;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 338);
        c->r[6] = 5;
        *B(ARG(0) + 3) = (uint8_t)c->r[5];
        *B(ARG(0) + 73) = 5;
        *W(ARG(0) + 88) = c->r[16];
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        c->r[5] = *H(c->r[16] + 24);
        *B(ARG(0) + 72) = 1;
        *H(ARG(0) + 24) = (uint16_t)c->r[5];
        *H(ARG(0) + 38) = *H(c->r[16] + 38);
        *B(ARG(0) + 15) = *B(c->r[16] + 15);
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        *W(c->r[16] + 88) = ARG(0);
    }
    tail_s0_s1_tails465(c);
}

/* (fighter): until bit 7 of its +75 is set, +828 = its +77 when that and +123 are set, and 0x08861848;
 * then +7 one up, and with +123 above zero and its opponent (+92) on the ground (+73 clear) 0x088616EC
 * (fighter, 0x3D with +828 set, else 0x3E); otherwise +7 = 9 and 0x088616EC (fighter, 0x41) (0x20
 * frame). */
SFA_FUNC(089A13E0, by_75_123_16ec_3d_3e_41) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = *W(ARG(0) + 92);
    if ((int32_t)ARG(2) >= 0) {
        ARG(1) = (uint32_t)S8(ARG(0) + 77);
        if (ARG(1) != 0) {
            ARG(2) = (uint32_t)S8(ARG(0) + 123);
            int none = ARG(2) == 0;
            ARG(2) = ARG(0) + 0x334;
            if (!none) *B(ARG(2) + 8) = (uint8_t)ARG(1);
        }
        f_08861848(c);
        frame_out_tails465(c);
        return;
    }
    ARG(2) = *B(ARG(0) + 7) + 1u;
    ARG(3) = (uint32_t)S8(ARG(0) + 123);
    *B(ARG(0) + 7) = (uint8_t)ARG(2);
    int nine = (int32_t)ARG(3) <= 0;
    if (!nine) {
        ARG(1) = (uint32_t)S8(ARG(1) + 73);
        nine = ARG(1) != 0;
    }
    if (nine) {
        ARG(1) = 9;
        *B(ARG(0) + 7) = 9;
        ARG(1) = 0x41; f_088616EC(c);
        frame_out_tails465(c);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 0x33C);
    if (ARG(1) != 0) { ARG(1) = 0x3D; f_088616EC(c); }
    else { ARG(1) = 0x3E; f_088616EC(c); }
    frame_out_tails465(c);
}

/* (obj): waits out its +82; then x (+16) by +96, +96 by +104, y (+20) by +100 and +100 by +108, +112 one
 * down (and at zero +5 one up), 0x088219B0 and 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(089A8F60, wait_82_then_move_count_112) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    int zero = ARG(0) == 0;
    ARG(0) -= 1;
    if (!zero) { *H(c->r[16] + 82) = (uint16_t)ARG(0); frame_s0_out_tails465(c); return; }
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 104);
    ARG(0) += c->r[5];
    c->r[7] = *W(c->r[16] + 20);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    c->r[5] = *W(c->r[16] + 100);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = *W(c->r[16] + 108);
    c->r[6] = c->r[7] + c->r[5];
    c->r[7] = (uint32_t)S16(c->r[16] + 112);
    *W(c->r[16] + 20) = c->r[6];
    ARG(0) = c->r[5] + ARG(0);
    c->r[5] = c->r[7] - 1;
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    *H(c->r[16] + 112) = (uint16_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1u;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails465(c);
}

/* The same as 0x088F64C4 with its byte pairs at 0x08AA29B4 (0x20 frame). */
SFA_FUNC(089A98D4, shake_about_334_163c_a_29b4) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(0);
    ARG(0) = (uint32_t)S16(ARG(2) + 82) - 2;
    *H(ARG(2) + 82) = (uint16_t)ARG(0);
    ARG(3) = (uint32_t)S16(ARG(2) + 82);
    c->r[8] = 0x08AA29B4u;
    ARG(1) = ARG(2) + 0x334;
    ARG(0) = (ARG(3) & 0xF) + c->r[8];
    c->r[9] = (uint32_t)S16(ARG(1) + 2);
    c->r[8] = c->r[9] + (uint32_t)S8(ARG(0) + 1);
    *H(ARG(2) + 22) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(ARG(1));
    c->r[9] = (uint32_t)S8(ARG(0));
    ARG(0) = ARG(2);
    c->r[8] += c->r[9];
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(2) + 18) = (uint16_t)c->r[8];
    if (ARG(3) != 0) { f_08861848(c); frame_out_tails465(c); return; }
    *B(ARG(0) + 7) = 6;
    ARG(2) = (uint32_t)S16(ARG(1));
    ARG(3) = *B(ARG(0) + 11);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(1) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) = ARG(3) ^ 1;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(1) = 0xA; f_0886163C(c);
    frame_out_tails465(c);
}

/* (fighter): with its +251 or +254 set and 0x0886BF84 answering, step 1, 0, 7, 0 (+4..+7), +236 = 0xC,
 * it faces its +697 (+11), 0x08828C04 and 1; otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AAA18, try_bf84_step_1_0_7_8c04) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254);
        if (ARG(0) == 0) { c->r[2] = 0; tail_s0_s1_tails465(c); return; }
    }
    ARG(0) = c->r[16]; f_0886BF84(c);
    int go = c->r[2] != 0;
    ARG(0) = 1;
    if (go) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        ARG(0) = 0xC;
        ARG(1) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 0xC;
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
        ARG(0) = c->r[16]; f_08828C04(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails465(c);
}

/* (obj): with the bytes +37 and +78 at 0x092E1228 clear, at its first sub-step (+5) +5 = 1, its owner's
 * (+88) +536 one down (its +228 cleared when it is this obj) and 0x088D3D94 (obj, 0x08AA417C, 1); later
 * 0x088D3DD8 and once bit 7 of its +75 is set +5 cleared and +4 one up; then 0x08821424 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089B8160, by_round_d3d94_or_d3dd8_1424) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 78);
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 5);
            int later = c->r[5] != 0;
            c->r[5] += 1;
            if (!later) {
                *B(c->r[16] + 5) = (uint8_t)c->r[5];
                c->r[5] = *B(ARG(0) + 536) - 1u;
                c->r[6] = *W(ARG(0) + 228);
                *B(ARG(0) + 536) = (uint8_t)c->r[5];
                if (c->r[6] == c->r[16]) *W(ARG(0) + 228) = 0;
                ARG(0) = c->r[16];
                c->r[6] = 1;
                c->r[5] = 0x08AA417Cu; f_088D3D94(c);
            } else {
                ARG(0) = c->r[16]; f_088D3DD8(c);
                ARG(0) = (uint32_t)S8(c->r[16] + 75);
                if ((int32_t)ARG(0) < 0) {
                    ARG(0) = *B(c->r[16] + 4);
                    *B(c->r[16] + 5) = 0;
                    ARG(0) += 1;
                    *B(c->r[16] + 4) = (uint8_t)ARG(0);
                }
            }
        }
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails465(c);
}

/* (fighter): 0x0891B994; once bit 7 of its +75 is set, +7 one up, 0x0886B144 (fighter, 0x40 when its
 * opponent's (+92) +698 is set, else 0x3F) and its speeds set (+96 0x20000, +100 0x40000, +104 0, +108
 * -0x4000, +96 and +104 turned the other way when it faces left (+11 clear)); until then 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(0891C460, b994_by_75_b144_leap) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_0891B994(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails465(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 698);
    int none = ARG(0) == 0;
    ARG(0) = c->r[16];
    if (!none) { c->r[5] = 0x40; f_0886B144(c); }
    else { c->r[5] = 0x3F; f_0886B144(c); }
    ARG(0) = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0x40000;
    c->r[5] = 0xFFFFC000u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFC000u;
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 96);
        c->r[5] = *W(c->r[16] + 104);
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) = 0 - c->r[5];
        *W(c->r[16] + 104) = ARG(0);
    }
    frame_s0_out_tails465(c);
}

/* (obj): +82 one down; until it is below zero 0x088768F0; then step 1, 1, 0, 0, 0 (+0, +4..+7), +96 the
 * word for its +346 at 0x08A74630 (negated while +96 was not below zero), +100 the word three after it
 * and 0x0887684C (obj, +344) (0x20 frame). */
SFA_FUNC(08940D48, count_82_relaunch_by_346_684c) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { f_088768F0(c); frame_out_tails465(c); return; }
    ARG(1) = 1;
    *B(ARG(0)) = 1;
    *B(ARG(0) + 4) = 1;
    ARG(1) = (uint32_t)S8(ARG(0) + 346);
    *B(ARG(0) + 5) = 0;
    ARG(2) = ARG(1) << 2;
    *B(ARG(0) + 6) = 0;
    *B(ARG(0) + 7) = 0;
    ARG(1) = 0x08A74630u;
    ARG(3) = *W(ARG(0) + 96);
    ARG(2) += ARG(1);
    ARG(1) = *W(ARG(2));
    if ((int32_t)ARG(3) >= 0) ARG(1) = 0 - ARG(1);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = *W(ARG(2) + 12);
    ARG(2) = (uint32_t)S8(ARG(0) + 344);
    *W(ARG(0) + 100) = ARG(1);
    ARG(1) = (uint32_t)((int32_t)(ARG(2) << 24) >> 24) & 0xFFFF;
    f_0887684C(c);
    frame_out_tails465(c);
}

/* (obj): 0x08971D6C; once y (+22) is down to its floor (+132, as unsigned halves) it stands on it and
 * +83 one down: below zero step 2 (+4), else it bounces (+100 halved and turned round); then 0x088219B0
 * and 0x088215C4 on odd frames (the round's bytes +59 + +66 at 0x08E75910) (s0 kept, 0x20 frame). */
SFA_FUNC(08971288, d6c_bounce_by_83_19b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08971D6C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    int above = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x52;
    if (!above) {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        int done = (int32_t)ARG(0) < 0;
        ARG(0) = 2;
        if (done) {
            *B(c->r[16] + 4) = 2;
        } else {
            ARG(0) = 0 - (uint32_t)((int32_t)*W(c->r[16] + 100) >> 1);
            *W(c->r[16] + 100) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = 0x08E75910u;
    c->r[5] = (uint32_t)S8(ARG(0) + 59);
    ARG(0) = (uint32_t)S8(ARG(0) + 66);
    ARG(0) = (c->r[5] + ARG(0)) & 1;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_088215C4(c); }
    frame_s0_out_tails465(c);
}

/* (fighter): +820 = 1 when it should turn round: with +373 set when it faces away from 0x08821330's
 * answer (past it by 0xC0 or not); with +373 clear when bits 0..1 of its +362 are clear, or bit 0 of
 * +290 is set; else +820 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(0898C6CC, set_820_by_facing) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[5] = *B(c->r[16] + 11);
        c->r[6] = (uint32_t)S16(c->r[2] + 18);
        c->r[7] = (uint32_t)S16(c->r[16] + 18);
        c->r[6] += 0xC0;
        c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[7];
        ARG(0) = c->r[5];
        if (c->r[6] == 0) ARG(0) = (c->r[5] ^ 1) & 0xFF;
    } else {
        ARG(0) = *H(c->r[16] + 362) & 3;
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (none) { *W(c->r[16] + 820) = 1; frame_s0_out_tails465(c); return; }
        c->r[5] = *B(c->r[16] + 11);
        c->r[6] = *H(c->r[16] + 290) & 1;
        ARG(0) = c->r[5];
        if (c->r[6] != 0) ARG(0) = (c->r[5] ^ 1) & 0xFF;
    }
    int differ = c->r[5] != ARG(0);
    ARG(0) = 1;
    *W(c->r[16] + 820) = differ ? 1 : 0;
    frame_s0_out_tails465(c);
}

/* (obj, owner): +4 one up, +72 = 1, it takes the owner's +24, +12, +13, +11, +14, +38, x (+18), floor
 * (+132, as its y +22), +86 (its +337) and +164, then the handler for its +3 at 0x08A98B38 called with
 * (obj, owner) (0x20 frame). */
SFA_FUNC(089994B0, copy_owner_72_handler_by_3) {
    c->r[29] -= 0x20;
    ARG(2) = *B(ARG(0) + 4) + 1u;
    ARG(3) = 1;
    *B(ARG(0) + 4) = (uint8_t)ARG(2);
    *B(ARG(0) + 72) = 1;
    ARG(2) = *H(ARG(1) + 24);
    *H(ARG(0) + 24) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1) + 12);
    *B(ARG(0) + 12) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 13);
    *B(ARG(0) + 13) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 11);
    *B(ARG(0) + 11) = (uint8_t)ARG(2);
    ARG(2) = *B(ARG(1) + 14);
    *B(ARG(0) + 14) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 38);
    *H(ARG(0) + 38) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 18);
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S16(ARG(1) + 132);
    *H(ARG(0) + 22) = (uint16_t)ARG(2);
    ARG(2) = (uint32_t)S8(ARG(1) + 337);
    ARG(3) = *B(ARG(0) + 3);
    *H(ARG(0) + 86) = (uint16_t)ARG(2);
    ARG(2) = *W(ARG(1) + 164);
    *W(ARG(0) + 164) = ARG(2);
    ARG(2) = 0x08A98B38u;
    ARG(3) <<= 2;
    ARG(2) = ARG(3) + ARG(2);
    ARG(2) = *W(ARG(2));
    *W(c->r[29] + 16) = c->r[31];
    rt_call_indirect(c, ARG(2));
    frame_out_tails465(c);
}

/* (fighter): with its +386 clear, +366 at least 48, +536 clear, in the air (+73) and 0x0886C8F4
 * answering, +81 its +564, step 1, 0, 8, 0 (+4..+7), +236 = 9, it faces its +697 (+11), +235 = 1,
 * 0x0886D2EC and 1; otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AABFC, try_c8f4_step_1_0_8_d2ec) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(1) == 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 366);
        ARG(0) = (int32_t)ARG(0) < 48;
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 536);
            if (ARG(0) == 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 73);
                if (ARG(0) != 0) {
                    ARG(0) = c->r[16]; f_0886C8F4(c);
                    if (c->r[2] != 0) {
                        ARG(0) = (uint32_t)S8(c->r[16] + 564);
                        ARG(1) = 1;
                        *B(c->r[16] + 81) = (uint8_t)ARG(0);
                        *B(c->r[16] + 4) = 1;
                        ARG(0) = 8;
                        *B(c->r[16] + 5) = 0;
                        *B(c->r[16] + 6) = 8;
                        *B(c->r[16] + 7) = 0;
                        ARG(0) = 9;
                        ARG(1) = (uint32_t)S8(c->r[16] + 697);
                        *B(c->r[16] + 236) = 9;
                        ARG(0) = 1;
                        *B(c->r[16] + 11) = (uint8_t)ARG(1);
                        *B(c->r[16] + 235) = 1;
                        ARG(0) = c->r[16]; f_0886D2EC(c);
                    }
                }
            }
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails465(c);
}

/* (fighter): +7 one up, 0x088D3EC0, then by its +692 (below 6) 0x088D2C8C (fighter, 3 for 0 and 2, 4
 * for 1 and 5, 5 for 3, 6 for 4) and +82 = 0x4E (0x3C for 3) (s0 kept, 0x20 frame). */
SFA_FUNC(089B8358, d3ec0_d2c8c_by_692) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 7) = (uint8_t)c->r[5]; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    c->r[5] = ARG(0) < 6u;
    if (c->r[5] != 0) {
        uint32_t k = ARG(0), arg, n = 0x4E, at, ra;
        if (k == 1) { at = 3; arg = 4; ra = 0x089B83E8u; }
        else if (k == 3) { at = 4; arg = 5; n = 0x3C; ra = 0x089B8400u; }
        else if (k == 4) { at = 5; arg = 6; ra = 0x089B83D0u; }
        else if (k == 5) { at = 5; arg = 4; ra = 0x089B83E8u; }
        else { at = 5; arg = 3; ra = 0x089B83B8u; }
        c->r[1] = at;
        ARG(0) = c->r[16];
        c->r[5] = arg; c->r[31] = ra; f_088D2C8C(c);
        ARG(0) = n;
        *H(c->r[16] + 82) = (uint16_t)n;
    }
    frame_s0_out_tails465(c);
}

/* (obj, dx, dy): a new object 0x08822EAC (4, 0x10) owned by it (+88) with +119 = 0xFF, its +121, +135 =
 * -1, +139 and +82 cleared, its facing (+11), placed (dx, dy) from it and +86 = 5 (s0..s2 kept, 0x20
 * frame). */
SFA_FUNC(0887DEE4, spawn_4_10_at_offset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[16] = ARG(0);
    c->r[18] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
    c->r[17] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    ARG(0) = 4;
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = 0x10; f_08822EAC(c);
    ARG(0) = 0xFF;
    if (c->r[2] != 0) {
        *W(c->r[2] + 88) = c->r[16];
        *B(c->r[2] + 119) = 0xFF;
        ARG(0) = (uint32_t)S8(c->r[16] + 121);
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[2] + 121) = (uint8_t)ARG(0);
        *B(c->r[2] + 135) = 0xFF;
        *B(c->r[2] + 139) = 0;
        ARG(0) = 0;
        *H(c->r[2] + 82) = 0;
        ARG(0) = *B(c->r[16] + 11);
        *B(c->r[2] + 11) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 18) + c->r[18];
        c->r[5] = 5;
        *H(c->r[2] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 22) + c->r[17];
        *H(c->r[2] + 22) = (uint16_t)ARG(0);
        *H(c->r[2] + 86) = 5;
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886BF84(Cpu *c);
void f_0886DB94(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887C614(Cpu *c);
void f_08971D6C(Cpu *c);
void f_08987D2C(Cpu *c);
void f_08987D68(Cpu *c);
void f_08987D8C(Cpu *c);
void f_089880E4(Cpu *c);

static void frame_out_tails466(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails466(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails466(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): +82 two down and it shakes about its spot (+18, +22) by the byte pair for +82's low four
 * bits in the table; once +82 is zero step 1, 0, 0, 0 (+4..+7), it is back on the spot and 0x0886163C
 * (fighter, 0); until then 0x08861848 (0x20 frame). Three copies. */
static void shake_about_163c_0_at(Cpu *c, uint32_t spot, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(0);
    ARG(0) = (uint32_t)S16(ARG(2) + 82) - 2;
    *H(ARG(2) + 82) = (uint16_t)ARG(0);
    ARG(3) = (uint32_t)S16(ARG(2) + 82);
    c->r[8] = table;
    ARG(1) = ARG(2) + spot;
    ARG(0) = (ARG(3) & 0xF) + c->r[8];
    c->r[9] = (uint32_t)S16(ARG(1) + 2);
    c->r[8] = c->r[9] + (uint32_t)S8(ARG(0) + 1);
    *H(ARG(2) + 22) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(ARG(1));
    c->r[9] = (uint32_t)S8(ARG(0));
    ARG(0) = ARG(2);
    c->r[8] += c->r[9];
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(2) + 18) = (uint16_t)c->r[8];
    if (ARG(3) != 0) { c->r[31] = b[0]; f_08861848(c); frame_out_tails466(c); return; }
    ARG(2) = ARG(0);
    ARG(0) = 1;
    *B(ARG(2) + 4) = 1;
    *B(ARG(2) + 5) = 0;
    *B(ARG(2) + 6) = 0;
    *B(ARG(2) + 7) = 0;
    ARG(3) = (uint32_t)S16(ARG(1));
    ARG(0) = ARG(2);
    *H(ARG(2) + 18) = (uint16_t)ARG(3);
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(1) = 0;
    *H(ARG(2) + 22) = (uint16_t)ARG(3); c->r[31] = b[1]; f_0886163C(c);
    frame_out_tails466(c);
}

/* (fighter): 0x08861848 while its +77 is set; else in the air (+73 = 1), y (+20) by +100, x (+16) by +96
 * and +100 by +108, and once y (+22) is down to its floor (+132) +7 = 3, it stands on it, +235 and +73
 * cleared and 0x08861674 (fighter, 0x20); until then 0x08861848 (0x20 frame). Two copies. */
static void arc_land_1674_20_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) != 0) { c->r[31] = b[0]; f_08861848(c); frame_out_tails466(c); return; }
    ARG(1) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 16);
    ARG(3) = *W(ARG(0) + 100);
    c->r[8] = 1;
    c->r[9] = *W(ARG(0) + 96);
    *B(ARG(0) + 73) = 1;
    ARG(1) += ARG(3);
    ARG(2) += c->r[9];
    *W(ARG(0) + 20) = ARG(1);
    *W(ARG(0) + 16) = ARG(2);
    ARG(2) = *W(ARG(0) + 108);
    ARG(1) = (uint32_t)S16(ARG(0) + 132);
    ARG(2) = ARG(3) + ARG(2);
    ARG(3) = (uint32_t)S16(ARG(0) + 22);
    *W(ARG(0) + 100) = ARG(2);
    ARG(2) = (int32_t)ARG(1) < (int32_t)ARG(3);
    int above = ARG(2) != 0;
    ARG(2) = 3;
    if (above) { c->r[31] = b[1]; f_08861848(c); frame_out_tails466(c); return; }
    *B(ARG(0) + 7) = 3;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = 0;
    *B(ARG(0) + 235) = 0;
    *B(ARG(0) + 73) = 0;
    *H(ARG(0) + 20) = 0;
    ARG(1) = 0x20; c->r[31] = b[2]; f_08861674(c);
    frame_out_tails466(c);
}

/* (the tail of an object step; a0 a count, s0 the obj, s1 its block, s2 a pick, s3 its owner): the block's
 * +6 = the count less one; with the obj's +3 not the owner's +338, 0x08987D2C; else by the owner's script
 * (+296) half at +10: zero clears the obj's +100; otherwise 0x08987D68 (obj, owner), +1 = 1 when the
 * pick's byte is set, and the setter (obj, the half for it in the pairs at 0x08A93D8C) when +100
 * differs; then the caller's s0..s4 and ra back and its 0x30 frame gone. Two copies. */
static void step_tail_by_script_10_at(Cpu *c, uint32_t half, uint32_t pick, void (*set)(Cpu *), const uint32_t *b) {
    ARG(0) -= 1;
    *B(c->r[17] + 6) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 3);
    ARG(1) = (uint32_t)S8(c->r[19] + 338);
    if (ARG(0) != ARG(1)) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08987D2C(c);
    } else {
        ARG(0) = *W(c->r[19] + 296);
        ARG(1) = *B(ARG(0) + 10);
        ARG(0) = *B(ARG(0) + 11);
        ARG(1) <<= 8;
        ARG(0) = ARG(1) | ARG(0);
        if (ARG(0) == 0) {
            *H(c->r[17] + 4) = 0;
        } else {
            ARG(0) <<= 1;
            ARG(1) = 0x08A93D8Cu;
            ARG(0) += ARG(0);
            ARG(0) += ARG(1);
            ARG(0) = c->r[16];
            ARG(1) = c->r[19]; c->r[31] = b[1]; f_08987D68(c);
            ARG(0) = (uint32_t)S8(c->r[20] + pick);
            int none = ARG(0) == 0;
            ARG(0) = 1;
            if (!none) *B(c->r[16] + 1) = 1;
            ARG(0) = *H(c->r[17] + 4);
            int same = ARG(0) == c->r[18];
            ARG(0) = c->r[16];
            if (!same) { ARG(1) = c->r[18]; c->r[31] = b[2]; set(c); }
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

SFA_FUNC(089A9CBC, shake_about_334_163c_0_b) {
    static const uint32_t b[2] = { 0x089A9D5Cu, 0x089A9D48u };
    shake_about_163c_0_at(c, 0x334, 0x08AA29E0u, b);
}

SFA_FUNC(089AA1D0, arc_land_1674_20_b) {
    static const uint32_t b[3] = { 0x089AA278u, 0x089AA264u, 0x089AA250u };
    arc_land_1674_20_at(c, b);
}

/* (obj): three countdowns: +94 (from 0x13: +104 turned round and +9 flipped by 3), +95 (from 0x1F: +108
 * turned round) and +73 (from 0x27: +9 flipped by 3) (leaf). */
SFA_FUNC(0891E9E0, three_countdowns_flip) {
    ARG(1) = ARG(0) + 0x5C;
    ARG(2) = (uint32_t)S8(ARG(1) + 2) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 2) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 24);
    int keep = (int32_t)ARG(2) >= 0;
    ARG(2) = 0x13;
    if (!keep) {
        *B(ARG(1) + 2) = 0x13;
        ARG(2) = *W(ARG(0) + 104);
        ARG(3) = *B(ARG(0) + 9);
        ARG(2) = 0 - ARG(2);
        *W(ARG(0) + 104) = ARG(2);
        ARG(2) = ARG(3) ^ 3;
        *B(ARG(0) + 9) = (uint8_t)ARG(2);
    }
    ARG(2) = (uint32_t)S8(ARG(1) + 3) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 3) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 24);
    keep = (int32_t)ARG(2) >= 0;
    ARG(2) = 0x1F;
    if (!keep) {
        *B(ARG(1) + 3) = 0x1F;
        ARG(1) = 0 - *W(ARG(0) + 108);
        *W(ARG(0) + 108) = ARG(1);
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 73) - 1;
    ARG(2) = ARG(1) << 24;
    *B(ARG(0) + 73) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 24);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(ARG(0) + 9);
        *B(ARG(0) + 73) = 0x27;
        ARG(1) ^= 3;
        *B(ARG(0) + 9) = (uint8_t)ARG(1);
    }
}

/* (obj): 0x08971D6C; once y (+22) is down to its floor (+132, as unsigned halves), +5 one up, it stands
 * on it, +104 and +96 cleared, +100 a quarter of itself turned round and 0x0882196C (obj, the script for
 * its +82 at 0x08A8CA14); before that 0x088219B0; then 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(08970F68, d6c_land_by_82_196c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08971D6C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_088219B0(c);
    } else {
        c->r[5] = *B(c->r[16] + 5) + 1u;
        c->r[6] = *W(c->r[16] + 100);
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        *W(c->r[16] + 104) = 0;
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 2);
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0 - ARG(0);
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 0x52) << 2;
        c->r[5] = 0x08A8C90Cu;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0) + 264);
        ARG(0) = c->r[16]; f_0882196C(c);
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    frame_s0_out_tails466(c);
}

/* (fighter): 0x08861848; when its +76 is clear, +237 cleared, +7 one up, 0x0886E294, +573 the byte for
 * +194 at 0x08A92684 and +96, +104 the pair for +194 at 0x08A92688 (facing right) or 0x08A926A0 (s0
 * kept, 0x20 frame). */
SFA_FUNC(0897DB3C, after_1848_e294_573_push) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0886E294(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A92684u;
        c->r[5] = (uint32_t)S8(ARG(0) + c->r[5]);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) <<= 3;
        *B(c->r[16] + 573) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] != 0 ? 0x08A92688u : 0x08A926A0u;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = ARG(0);
    }
    frame_s0_out_tails466(c);
}

/* (fighter): with its +76 set, the push pair for it (0 when bit 7 is set) at 0x08A92704 (the index kept
 * at 0x08B03FE0) as +96 and +104, both inverted when it faces right (+11, through 0x08B03FE4 and
 * 0x08B03FE8) (leaf). */
SFA_FUNC(0897E4A4, push_by_76_2704) {
    c->r[8] = (uint32_t)S8(ARG(0) + 76);
    ARG(1) = 0x08A90000u;
    if (c->r[8] == 0) return;
    ARG(3) = 0;
    c->r[9] = c->r[8] & 0x80;
    ARG(1) = 0x08A92704u;
    ARG(2) = 0x08B00000u;
    if (c->r[9] == 0) ARG(3) = c->r[8];
    *W(0x08B03FE0u) = ARG(3);
    c->r[8] = ARG(3) << 1;
    ARG(3) = c->r[8] << 2;
    c->r[9] = *B(ARG(0) + 11);
    ARG(3) += ARG(1);
    ARG(3) = *W(ARG(3));
    if (c->r[9] == 0) {
        *W(ARG(0) + 96) = ARG(3);
        ARG(2) = *W(0x08B03FE0u);
        ARG(2) = ((ARG(2) << 1) + 1) << 2;
        ARG(1) = *W(ARG(2) + ARG(1));
        *W(ARG(0) + 104) = ARG(1);
        return;
    }
    ARG(2) = (c->r[8] + 1) << 2;
    *W(0x08B03FE4u) = ARG(3);
    ARG(1) = *W(ARG(2) + ARG(1));
    ARG(2) = *W(0x08B03FE4u);
    *W(0x08B03FE8u) = ARG(1);
    ARG(1) = ~ARG(2);
    *W(ARG(0) + 96) = ARG(1);
    ARG(1) = ~*W(0x08B03FE8u);
    *W(ARG(0) + 104) = ARG(1);
}

SFA_FUNC(08987B18, step_tail_by_script_10) {
    static const uint32_t b[3] = { 0x08987B38u, 0x08987B88u, 0x08987BACu };
    step_tail_by_script_10_at(c, 0, 1, f_08987D8C, b);
}

SFA_FUNC(08987EF0, step_tail_by_script_10_b) {
    static const uint32_t b[3] = { 0x08987F10u, 0x08987F60u, 0x08987F84u };
    step_tail_by_script_10_at(c, 2, 0, f_089880E4, b);
}

/* (obj): +96 and +104 cleared, +100 = -0x20000, +108 = -0x6000, then by the four bytes for its +78 at
 * 0x08A98B68: +9 the second, +82 the third, x (+18) moved by the fourth its way (+11), y (+22) 0xE0 up and
 * 0x0882196C (obj, the script for the first at 0x08A96F98) (0x20 frame). */
SFA_FUNC(08999754, setup_by_78_8b68_196c) {
    c->r[29] -= 0x20;
    *W(ARG(0) + 96) = 0;
    *W(ARG(0) + 104) = 0;
    ARG(1) = 0xFFFE0000u;
    ARG(2) = (uint32_t)S8(ARG(0) + 78);
    ARG(3) = 0xFFFFA000u;
    *W(ARG(0) + 100) = 0xFFFE0000u;
    *W(ARG(0) + 108) = 0xFFFFA000u;
    ARG(1) = 0x08A98B68u;
    ARG(3) = (ARG(2) << 2) + ARG(1);
    ARG(1) = (uint32_t)S8(ARG(3) + 1);
    *B(ARG(0) + 9) = (uint8_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(3) + 2);
    c->r[8] = *B(ARG(0) + 11);
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S8(ARG(3) + 3);
    ARG(1) = c->r[8] != 0 ? ARG(2) - ARG(1) : ARG(2) + ARG(1);
    *H(ARG(0) + 18) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S16(ARG(0) + 22) + 0xE0;
    ARG(2) = 0x08A90000u;
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)S8(ARG(3));
    ARG(2) = 0x08A96F98u;
    ARG(1) = (ARG(1) << 2) + ARG(2);
    ARG(1) = *W(ARG(1)); f_0882196C(c);
    frame_out_tails466(c);
}

/* (fighter): unless bit 7 of its +386 is set, with +251 set or +542 clear and 0x0886BF84 answering,
 * step 1, 0, 7, 0 (+4..+7), +236 = 0xD, it faces its +697 (+11), 0x0886DB94 and 1; otherwise 0 (s0, s1
 * kept, 0x20 frame). */
SFA_FUNC(089AA968, try_bf84_step_1_0_7_db94_d) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 386);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if ((int32_t)ARG(1) < 0) { c->r[2] = 0; tail_s0_s1_tails466(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 251);
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 542);
        if (ARG(0) != 0) { c->r[2] = 0; tail_s0_s1_tails466(c); return; }
    }
    ARG(0) = c->r[16]; f_0886BF84(c);
    int go = c->r[2] != 0;
    ARG(0) = 1;
    if (go) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 7;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 7;
        *B(c->r[16] + 7) = 0;
        ARG(0) = 0xD;
        ARG(1) = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 236) = 0xD;
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
        ARG(0) = c->r[16]; f_0886DB94(c);
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails466(c);
}

/* (fighter): when (with +251 set) +536 is below 2 or (with +251 clear) +536 is clear, and 0x0886BF84
 * answers, +236 = 0xA, it faces its +697 (+11), step 1, 0, 7, 0 (+4..+7), +235 = 1, 0x0886DB94 and 1;
 * otherwise 0 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AAB48, try_bf84_step_1_0_7_db94_a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 251);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = *B(c->r[16] + 536);
    if (c->r[5] != 0) {
        ARG(0) = (int32_t)ARG(0) < 2;
        if (ARG(0) != 0) c->r[17] = 1;
    } else if (ARG(0) == 0) {
        c->r[17] = 1;
    }
    if (c->r[17] != 0) {
        ARG(0) = c->r[16]; f_0886BF84(c);
        int none = c->r[2] == 0;
        ARG(0) = 0xA;
        if (none) {
            c->r[17] = 0;
        } else {
            c->r[5] = (uint32_t)S8(c->r[16] + 697);
            *B(c->r[16] + 236) = 0xA;
            ARG(0) = 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            *B(c->r[16] + 4) = 1;
            ARG(0) = 7;
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 6) = 7;
            ARG(0) = 1;
            *B(c->r[16] + 7) = 0;
            *B(c->r[16] + 235) = 1;
            ARG(0) = c->r[16]; f_0886DB94(c);
        }
    }
    c->r[2] = c->r[17];
    tail_s0_s1_tails466(c);
}

/* (obj, spot, look): a new object 0x08822EAC (0x4D, 2) at the point pair for the spot at 0x08AB6998,
 * +116 = 0x77, +12 = 1, +13 the look, owned by it (+88), with its +119, +86 = 5 and its +148 (s0..s2
 * kept, 0x20 frame). */
SFA_FUNC(089D97C0, spawn_4d_at_6998) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = c->r[5] & 0xFF;
    c->r[17] = c->r[6] & 0xFF;
    ARG(0) = 0x4D;
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = 2; f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = c->r[18] << 1;
    if (ARG(0) != 0) {
        c->r[6] = 0x08AB6998u;
        c->r[5] += c->r[5];
        c->r[5] += c->r[6];
        c->r[6] = (uint32_t)S16(c->r[5]);
        c->r[5] += 2;
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[5] = (uint32_t)S16(c->r[5]);
        c->r[6] = 0x77;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = 1;
        *B(ARG(0) + 116) = 0x77;
        *B(ARG(0) + 12) = 1;
        *B(ARG(0) + 13) = (uint8_t)c->r[17];
        *W(ARG(0) + 88) = c->r[16];
        c->r[5] = *B(c->r[16] + 119);
        c->r[6] = 5;
        *B(ARG(0) + 119) = (uint8_t)c->r[5];
        *H(ARG(0) + 86) = 5;
        c->r[5] = *W(c->r[16] + 148);
        *W(ARG(0) + 148) = c->r[5];
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 while its +77 is set; else x (+16) by +96 its way (+11), y (+20) by +100 and +100
 * by +108, and once y (+22) is down to its floor (+132) 0x0887C614, +73 cleared, on the floor and
 * 0x0886469C; until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088FB2EC, arc_land_c614_469c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails466(c); return; }
    c->r[6] = *B(c->r[16] + 11);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = *W(c->r[16] + 96);
    ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = *W(c->r[16] + 108);
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    c->r[6] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 100) = ARG(0);
    ARG(0) = (int32_t)c->r[5] < (int32_t)c->r[6];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails466(c); return; }
    ARG(0) = c->r[16]; f_0887C614(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; f_0886469C(c);
    frame_s0_out_tails466(c);
}



void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_0882E1A0(Cpu *c);
void f_08837098(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A530(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_088768F0(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887CF24(Cpu *c);
void f_0887DD30(Cpu *c);
void f_0887FD2C(Cpu *c);
void f_08881F94(Cpu *c);
void f_0891E940(Cpu *c);
void f_0897B4FC(Cpu *c);

static void frame_s0_out_tails467(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails467(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter, held): every fourth frame (+825) 0x0887DD30 (fighter, 0x68) and 0x0886E3CC (held, 9, 4) and
 * (fighter, 9, 4); +82 one down and below zero +7 = 4, 0x0882E1A0, +82 = 0x40 and 0x0886163C (fighter,
 * 0) (s0, s1 kept, 0x20 frame). Two copies. */
static void hold_tick_dd30_68_count_82_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(0) + 0x334;
    ARG(3) = (uint32_t)S8(ARG(2) + 5) + 1;
    *B(ARG(2) + 5) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)S8(ARG(2) + 5);
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = ARG(3) & 3;
    ARG(3) = ARG(0) << 24;
    *B(ARG(2) + 5) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = c->r[17];
        ARG(1) = 0x68; c->r[31] = b[0]; f_0887DD30(c);
        ARG(0) = c->r[16];
        ARG(1) = 9;
        ARG(2) = 4; c->r[31] = b[1]; f_0886E3CC(c);
        ARG(0) = c->r[17];
        ARG(1) = 9;
        ARG(2) = 4; c->r[31] = b[2]; f_0886E3CC(c);
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 82) - 1;
    ARG(1) = ARG(0) << 16;
    *H(c->r[17] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)ARG(1) >> 16);
    int keep = (int32_t)ARG(0) >= 0;
    ARG(0) = 4;
    if (!keep) {
        *B(c->r[17] + 7) = 4;
        ARG(0) = c->r[17]; c->r[31] = b[3]; f_0882E1A0(c);
        ARG(0) = 0x40;
        *H(c->r[17] + 82) = 0x40;
        ARG(0) = c->r[17];
        ARG(1) = 0; c->r[31] = b[4]; f_0886163C(c);
    }
    tail_s0_s1_tails467(c);
}

/* (obj): its speeds (+96, +104, +100, +108) the four words for its +10 in one table (kind +3 = 0x13) or
 * the other, with +96 and +104 inverted when its owner's (+88) +337 is set (leaf). Two copies. */
static void speeds_by_10_at(Cpu *c, uint32_t t13, uint32_t tother) {
    ARG(2) = *W(ARG(0) + 88);
    ARG(1) = *B(ARG(0) + 10);
    ARG(3) = *B(ARG(0) + 3);
    ARG(1) <<= 2;
    c->r[8] = 0x13;
    int k13 = ARG(3) == c->r[8];
    ARG(1) <<= 2;
    ARG(3) = k13 ? t13 : tother;
    ARG(1) += ARG(3);
    ARG(3) = *W(ARG(1));
    *W(ARG(0) + 96) = ARG(3);
    ARG(3) = *W(ARG(1) + 4);
    *W(ARG(0) + 104) = ARG(3);
    ARG(3) = *W(ARG(1) + 8);
    *W(ARG(0) + 100) = ARG(3);
    ARG(1) = *W(ARG(1) + 12);
    *W(ARG(0) + 108) = ARG(1);
    ARG(1) = (uint32_t)S8(ARG(2) + 337);
    if (ARG(1) != 0) {
        ARG(1) = *W(ARG(0) + 96);
        ARG(2) = *W(ARG(0) + 104);
        ARG(1) = ~ARG(1);
        *W(ARG(0) + 96) = ARG(1);
        ARG(1) = ~ARG(2);
        *W(ARG(0) + 104) = ARG(1);
    }
}

/* (fighter): 0x08861848; +77 cleared; x (+16) by +96 its way (+11), y (+20) by +100, +96 by +104 and +100
 * by +108, and once y (+22) is down to its floor (+132) +73 cleared, +7 one up, +262 cleared, on the
 * floor and 0x088616EC (fighter, 0x42) (s0 kept, 0x20 frame). Two copies. */
static void after_1848_arc_land_16ec_42_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b[0]; f_08861848(c);
    ARG(3) = (uint32_t)S8(c->r[16] + 77);
    ARG(2) = *W(c->r[16] + 16);
    ARG(1) = *W(c->r[16] + 96);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if (ARG(3) != 0) *B(c->r[16] + 77) = 0;
    ARG(3) = *B(c->r[16] + 11);
    ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(c->r[16] + 16) = ARG(2);
    ARG(2) = *W(c->r[16] + 20);
    ARG(3) = *W(c->r[16] + 100);
    c->r[8] = *W(c->r[16] + 104);
    ARG(2) += ARG(3);
    ARG(1) += c->r[8];
    *W(c->r[16] + 20) = ARG(2);
    *W(c->r[16] + 96) = ARG(1);
    ARG(1) = *W(c->r[16] + 108);
    ARG(2) = (uint32_t)S16(c->r[16] + 22);
    ARG(1) = ARG(3) + ARG(1);
    *W(c->r[16] + 100) = ARG(1);
    ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(2);
    if (ARG(1) == 0) {
        ARG(1) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(1) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        *B(c->r[16] + 262) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        ARG(1) = 0x42; c->r[31] = b[1]; f_088616EC(c);
    }
    frame_s0_out_tails467(c);
}

/* The same as 0x088F6604 (0x20 frame). */
SFA_FUNC(089A9A14, launch_from_88a0_cf24_c408_221_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[5] = *W(c->r[16] + 16);
    *B(c->r[16] + 6) = 1;
    *B(c->r[16] + 1) = 1;
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[16] + 100) = c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x092E88A0u;
    if (c->r[6] != 0) {
        c->r[5] = 0x70000;
        *W(c->r[16] + 96) = 0x70000;
        c->r[5] = (uint32_t)S16(ARG(0) + 18) - 0x30;
        c->r[6] = 0xA0;
    } else {
        c->r[5] = 0xFFF90000u;
        *W(c->r[16] + 96) = 0xFFF90000u;
        c->r[5] = (uint32_t)S16(ARG(0) + 18) + 0x1B0;
        c->r[6] = 0xE0;
    }
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    *B(c->r[16] + 10) = 0;
    ARG(0) = (ARG(0) + c->r[6]) << 16;
    *W(c->r[16] + 108) = ARG(0);
    c->r[5] = c->r[16] + 0xA;
    ARG(0) = c->r[16]; f_0887CF24(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x221; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x29; f_088616EC(c);
    frame_s0_out_tails467(c);
}

/* (obj): with the round's bytes at 0x092E124D and 0x092E1276 clear, at its first sub-step (+6) +6 = 1
 * and +82 = 0x18, then +82 one down to step 3, 0, 0, 0 (+4..+7), and 0x088768F0; then 0x08821424 on the
 * counts in the mask 0x02482482 (+82) (s0 kept, 0x20 frame). */
SFA_FUNC(088765C0, count_82_68f0_1424_by_mask) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[31];
    int idle = c->r[5] != 0;
    if (!idle) {
        ARG(0) = (uint32_t)S8(ARG(0) + 78);
        idle = ARG(0) != 0;
    }
    if (!idle) {
        ARG(0) = *B(c->r[16] + 6);
        int later = ARG(0) != 0;
        ARG(0) += 1;
        if (!later) {
            c->r[5] = 0x18;
            *B(c->r[16] + 6) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = 0x18;
        } else {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            c->r[5] = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
            int left = ARG(0) != 0;
            ARG(0) = 3;
            if (!left) {
                *B(c->r[16] + 4) = 3;
                *B(c->r[16] + 5) = 0;
                *B(c->r[16] + 6) = 0;
                *B(c->r[16] + 7) = 0;
            }
        }
        ARG(0) = c->r[16]; f_088768F0(c);
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    c->r[5] = 1;
    ARG(0) = c->r[5] << (ARG(0) & 31);
    c->r[5] = 0x02482482u;
    ARG(0) &= c->r[5];
    if (ARG(0) != 0) { ARG(0) = c->r[16]; f_08821424(c); }
    frame_s0_out_tails467(c);
}

SFA_FUNC(089A97AC, hold_tick_dd30_68_count_82_b) {
    static const uint32_t b[5] = { 0x089A97F8u, 0x089A9808u, 0x089A9818u, 0x089A9840u, 0x089A9854u };
    hold_tick_dd30_68_count_82_at(c, b);
}

SFA_FUNC(08913C8C, speeds_by_10_b218_b158) { speeds_by_10_at(c, 0x08A5B218u, 0x08A5B158u); }

SFA_FUNC(0898270C, speeds_by_10_2a94_29d4) { speeds_by_10_at(c, 0x08A92A94u, 0x08A929D4u); }

/* (obj): at its first sub-step (+6) 0x0891E940, and once y (+22) is down to its owner's (+88) floor
 * (+132) +6 one up, +82 = 0x17 and on that floor; then 0x088219B0; at +6 = 1 +82 counts down to step 2
 * (+4), with +123 the round's frame bit (bit 0 of the byte at 0x08E7594B) meanwhile (s0 kept, 0x20
 * frame). */
SFA_FUNC(0891E85C, drop_to_owner_floor_blink) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0891E940(c);
        ARG(0) = *W(c->r[16] + 88);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = (uint32_t)S16(ARG(0) + 132);
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] == 0) {
            c->r[5] = *B(c->r[16] + 6) + 1u;
            c->r[6] = 0x17;
            *B(c->r[16] + 6) = (uint8_t)c->r[5];
            ARG(0) = (uint32_t)S16(ARG(0) + 132);
            *H(c->r[16] + 82) = 0x17;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
        }
        ARG(0) = c->r[16]; f_088219B0(c);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        int keep = (int32_t)ARG(0) >= 0;
        ARG(0) = 0x08E70000u;
        if (!keep) {
            ARG(0) = 2;
            *B(c->r[16] + 4) = 2;
        } else {
            ARG(0) = (uint32_t)S8(0x08E7594Bu) & 1;
            *B(c->r[16] + 123) = (uint8_t)ARG(0);
        }
    }
    frame_s0_out_tails467(c);
}

/* (obj): with its +77 set: positive, x (+18) moved by it its way (+11), +77 cleared and 0x08881F94;
 * then while +96 is set x (+16) by +96 and +96 by +104 (both cleared once +96 changes sign against
 * +104), and 0x08881F94 every fourth round frame (the byte at 0x08E7594B) (s0 kept, 0x20 frame). */
SFA_FUNC(08937DF0, by_77_nudge_glide_1f94) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { frame_s0_out_tails467(c); return; }
    if ((int32_t)ARG(0) >= 0) {
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = c->r[6] != 0 ? c->r[5] + ARG(0) : c->r[5] - ARG(0);
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; f_08881F94(c);
    }
    ARG(0) = *W(c->r[16] + 96);
    if (ARG(0) != 0) {
        c->r[5] = *W(c->r[16] + 16);
        c->r[6] = *W(c->r[16] + 104);
        c->r[5] += ARG(0);
        *W(c->r[16] + 16) = c->r[5];
        ARG(0) += c->r[6];
        *W(c->r[16] + 96) = ARG(0);
        ARG(0) ^= c->r[6];
        if ((int32_t)ARG(0) >= 0) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
    }
    ARG(0) = (uint32_t)S8(0x08E7594Bu) & 3;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08881F94(c); }
    frame_s0_out_tails467(c);
}

/* (fighter): at its first step (+7 clear) +262, +73 and +7 = 1, +644 and +543 = 2, +235 cleared,
 * 0x08837098, +96 0x40000 facing right (else -0x40000) and 0x088616EC (fighter, +194 + 0x1C); later once
 * bit 7 of its +75 is set 0x0886A530 and 0x08864740, until then x (+16) by +96 while +77 is clear and
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088F4744, start_slide_16ec_1c_or_a530) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 1;
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 73) = 1;
        c->r[5] = 2;
        *B(c->r[16] + 7) = 1;
        *B(c->r[16] + 644) = 2;
        *B(c->r[16] + 543) = 2;
        *B(c->r[16] + 235) = 0;
        ARG(0) = c->r[16]; f_08837098(c);
        c->r[5] = *B(c->r[16] + 11);
        ARG(0) = c->r[5] != 0 ? 0x40000u : 0xFFFC0000u;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 96) = ARG(0);
        c->r[5] = (c->r[5] + 0x1C) & 0xFFFF;
        ARG(0) = c->r[16]; f_088616EC(c);
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = c->r[16]; f_0886A530(c);
        ARG(0) = c->r[16]; f_08864740(c);
        frame_s0_out_tails467(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) += c->r[5];
        *W(c->r[16] + 16) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08861848(c);
    frame_s0_out_tails467(c);
}

/* (obj): step 2 (+4) once bit 7 of its +75 is set; x (+18) 0x14 (-0x18 for kind +3 = 7) from its
 * owner's (+88) the way it faces (+11), 0x088219B0, and 0x088215C4 on frames where the round's byte at
 * 0x08E7594B + the owner's +337 + its kind is odd, else +1 cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(088F5D04, by_owner_x_19b0_blink) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
    }
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x14;
    c->r[6] = 7;
    if (ARG(0) == c->r[6]) c->r[5] = 0xFFFFFFE8u;
    c->r[6] = *B(c->r[16] + 11);
    ARG(0) = c->r[5];
    if (c->r[6] != 0) ARG(0) = (uint32_t)((int32_t)((0 - c->r[5]) << 16) >> 16);
    c->r[6] = (uint32_t)S16(c->r[17] + 18);
    c->r[5] = ARG(0);
    c->r[5] = c->r[6] + c->r[5];
    ARG(0) = c->r[16];
    *H(c->r[16] + 18) = (uint16_t)c->r[5]; f_088219B0(c);
    c->r[5] = 0x08E70000u;
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    c->r[5] = (uint32_t)S8(0x08E7594Bu);
    c->r[6] = *B(c->r[16] + 3);
    ARG(0) = c->r[5] + ARG(0);
    ARG(0) = (ARG(0) + c->r[6]) & 1;
    if (ARG(0) == 0) *B(c->r[16] + 1) = 0;
    else { ARG(0) = c->r[16]; f_088215C4(c); }
    tail_s0_s1_tails467(c);
}

SFA_FUNC(088FB3A4, after_1848_arc_land_16ec_42) {
    static const uint32_t b[2] = { 0x088FB3B8u, 0x088FB448u };
    after_1848_arc_land_16ec_42_at(c, b);
}

/* (fighter): with bit 7 of its +824 set, +7 = 2, +262 = 1, +696 cleared, the words at 0x08B03FEC..
 * 0x08B03FF4 = 0x11, 0x55, 8, 0x0897B4FC (fighter, 0x11, 0x55, 8) and 0x088616EC (fighter, 0x31); else
 * +262 = 1, +7 one up, +696 cleared, +82 = 4 and 0x088616EC (fighter, 0x15) (s0 kept, 0x20 frame). */
SFA_FUNC(0897E57C, by_338_b4fc_16ec_31_or_15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = (uint32_t)S8(ARG(0) + 4);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] &= 0x80;
    ARG(0) = 1;
    if (c->r[5] != 0) {
        c->r[5] = 2;
        *B(c->r[16] + 7) = 2;
        *B(c->r[16] + 262) = 1;
        *B(c->r[16] + 696) = 0;
        *W(0x08B03FECu) = 0x11;
        *W(0x08B03FF0u) = 0x55;
        *W(0x08B03FF4u) = 8;
        ARG(0) = c->r[16];
        c->r[5] = 0x11;
        c->r[6] = 0x55;
        c->r[7] = 8; f_0897B4FC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x31; f_088616EC(c);
    } else {
        c->r[5] = *B(c->r[16] + 7);
        *B(c->r[16] + 262) = 1;
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 4;
        *B(c->r[16] + 696) = 0;
        *H(c->r[16] + 82) = 4;
        ARG(0) = c->r[16];
        c->r[5] = 0x15; f_088616EC(c);
    }
    frame_s0_out_tails467(c);
}

/* (fighter): when 0x08862004 answers, +7 one up, on its floor, +73 cleared, the round's byte at
 * 0x092E124B = 0x1E, 0x0886E3CC (fighter, 0xA, 0x19) and (its opponent (+92), 0xA, 0x19), then with +193
 * clear 0x0886B68C (fighter, 0x1E) and 0x088616EC (fighter, 7), else (0x20) and (0xA); otherwise
 * 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0898D010, by_2004_land_e3cc_b68c_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; f_08861848(c); tail_s0_s1_tails467(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *H(c->r[16] + 20) = 0;
    c->r[5] = 0x092E1228u;
    *B(c->r[16] + 73) = 0;
    ARG(0) = 0x1E;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16];
    c->r[5] = 0xA;
    c->r[6] = 0x19; f_0886E3CC(c);
    ARG(0) = c->r[17];
    c->r[5] = 0xA;
    c->r[6] = 0x19; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int set = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!set) {
        c->r[5] = 0x1E; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 7; f_088616EC(c);
    } else {
        c->r[5] = 0x20; f_0886B68C(c);
        ARG(0) = c->r[16];
        c->r[5] = 0xA; f_088616EC(c);
    }
    tail_s0_s1_tails467(c);
}

/* (fighter): it bobs on its floor (+132) by the half at 0x08A45530 for bits 1..3 of its +77; at +76 = 2
 * +237 and +76 cleared, 0x0886E294 and +573 the byte at 0x08A45538 for its answer (for +194 with +81
 * clear); at +76 = 1 +76 cleared and 0x0887FD2C (fighter, -0x18, 0x1C) (s0 kept, 0x20 frame). */
SFA_FUNC(088F4140, bob_by_77_e294_fd2c_by_76) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = (uint32_t)S16(ARG(0) + 132);
    c->r[5] &= 0xE;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 1);
    c->r[7] = 0x08A40000u;
    *H(ARG(0) + 22) = (uint16_t)c->r[6];
    c->r[5] += c->r[5];
    c->r[7] = 0x08A45530u;
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = (uint32_t)S16(c->r[5] + c->r[7]);
    c->r[7] = (uint32_t)S8(ARG(0) + 76);
    c->r[5] = c->r[6] + c->r[5];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] == c->r[5]) {
        *B(c->r[16] + 237) = 0;
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16]; f_0886E294(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) = c->r[2];
        if (c->r[5] == 0) ARG(0) = (uint32_t)S8(c->r[16] + 194);
        c->r[5] = 0x08A45538u;
        ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
        *B(c->r[16] + 573) = (uint8_t)ARG(0);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 76) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFE8u;
        c->r[6] = 0x1C; f_0887FD2C(c);
    }
    frame_s0_out_tails467(c);
}



void f_08821044(Cpu *c);
void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_08821424(Cpu *c);
void f_088214E8(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DF88(Cpu *c);
void f_088D3B64(Cpu *c);
void f_08971DA8(Cpu *c);
void f_089C47B0(Cpu *c);

static void frame_s0_out_tails468(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails468(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set (or, for the first copy, while +75 is above zero);
 * then when 0x0886A6D4 (fighter, kind) answers, +7 = 3, it faces right (+11) when (with +373 set) it is
 * past 0xC0 right of 0x08821330's answer, or (with +373 clear and bits 0..1 of +362 set) bit 1 is clear,
 * and 0x088616EC (fighter, step); else +7 one up and 0x088616EC (fighter, 0x31) (s0 kept, 0x20 frame).
 * Two copies. */
static void by_75_a6d4_face_16ec_at(Cpu *c, int le0, uint32_t kind, uint32_t step, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    int go = le0 ? (int32_t)ARG(1) <= 0 : (int32_t)ARG(1) < 0;
    if (!go) { ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c); frame_s0_out_tails468(c); return; }
    ARG(0) = c->r[16];
    ARG(1) = kind; c->r[31] = b[1]; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 3;
    if (!got) {
        ARG(1) = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        ARG(1) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(1) = 0x31; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails468(c);
        return;
    }
    ARG(1) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (ARG(1) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[3]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        ARG(1) = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        ARG(1) = ARG(0) & 3;
        ARG(0) &= 2;
        if (ARG(1) != 0) {
            int clear = ARG(0) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = clear ? 1 : 0;
        }
    }
    ARG(0) = c->r[16];
    ARG(1) = step; c->r[31] = b[4]; f_088616EC(c);
    frame_s0_out_tails468(c);
}

/* (obj): 0x0886E3CC (its owner (+88), 0xA, 0xA); for kind 5 (+3) a new object 0x08822EAC (0x15, 0xC) set
 * to 1, 0, 0x15, 0xC (+0..+3) owned by the owner with its +337 (+86) and +164; then +4 cleared, +10 the
 * byte for its kind's low five bits at 0x08A5B130 and kind 0xB (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0891397C, by_kind_spawn_15_to_kind_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    c->r[5] = 0xA;
    ARG(0) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 0xA; f_0886E3CC(c);
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 5;
    int five = ARG(0) == c->r[5];
    ARG(0) = 0x15;
    if (five) {
        c->r[5] = 0xC; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0)) = 1;
            c->r[5] = 0x15;
            *B(ARG(0) + 1) = 0;
            c->r[6] = 0xC;
            *B(ARG(0) + 2) = 0x15;
            *B(ARG(0) + 3) = 0xC;
            *W(ARG(0) + 88) = c->r[17];
            c->r[5] = (uint32_t)S8(c->r[17] + 337);
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[17] + 164);
            *W(ARG(0) + 164) = c->r[5];
        }
    }
    ARG(0) = *B(c->r[16] + 3);
    c->r[5] = 0x08A5B130u;
    ARG(0) &= 0x1F;
    *B(c->r[16] + 4) = 0;
    ARG(0) = (uint32_t)S8(ARG(0) + c->r[5]);
    c->r[5] = 0xB;
    *B(c->r[16] + 10) = (uint8_t)ARG(0);
    *B(c->r[16] + 3) = 0xB;
    tail_s0_s1_tails468(c);
}

/* (obj): while its owner's (+88) +915 is set, +5 one up, +96 the word for its +82 at 0x08A8E3D4, +100
 * 0x40000, +104 0, +108 -0x5800, +96 and +100 each with 0x08821368 added, and +82 = 2; then 0x088215C4
 * (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089711CC, scatter_by_owner_393) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] + 0x390;
    ARG(0) = (uint32_t)S8(ARG(0) + 3);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 5);
        c->r[17] = c->r[16] + 0x52;
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)((uint32_t)*B(c->r[17]) << 24) >> 24) << 2;
        c->r[5] = 0x08A8E3D4u;
        ARG(0) += c->r[5];
        ARG(0) = *W(ARG(0));
        c->r[5] = 0x40000;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 100) = 0x40000;
        ARG(0) = 0xFFFFA800u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFA800u;
        c->r[18] = *W(c->r[16] + 96); f_08821368(c);
        ARG(0) = c->r[18] + c->r[2];
        *W(c->r[16] + 96) = ARG(0);
        c->r[18] = *W(c->r[16] + 100); f_08821368(c);
        ARG(0) = c->r[18] + c->r[2];
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = 2;
        *B(c->r[17]) = 2;
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): +4 one up, 0x08971DA8, +9 = 1, +12 and +13 cleared, at its owner's (+88) x and floor (+18,
 * +22), +100 = -0x8000, +108 0x1800 plus 0x08821368 & 0xF, +96 0x40000 with +104 that less 0x1300
 * (facing right -0x40000 and 0x1300 less it), +86 = 5 and 0x0887DF88 (obj, 0x16) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089714DC, scatter_from_owner_df88) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08971DA8(c);
    ARG(0) = 1;
    *B(c->r[16] + 9) = 1;
    *B(c->r[16] + 12) = 0;
    *B(c->r[16] + 13) = 0;
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 22) = (uint16_t)ARG(0); f_08821368(c);
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0xFFFF8000u;
    ARG(0) = c->r[2] & 0xF;
    c->r[5] = *B(c->r[16] + 11);
    c->r[6] = ARG(0) + 0x1800;
    *W(c->r[16] + 108) = c->r[6];
    if (c->r[5] != 0) {
        c->r[5] = 0x1300;
        c->r[6] = 0xFFFC0000u;
        *W(c->r[16] + 96) = 0xFFFC0000u;
        ARG(0) = c->r[5] - ARG(0);
        *W(c->r[16] + 104) = ARG(0);
    } else {
        c->r[5] = 0x40000;
        ARG(0) += 0xFFFFED00u;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = 5;
    *H(c->r[16] + 86) = 5;
    ARG(0) = c->r[16];
    c->r[5] = 0x16; f_0887DF88(c);
    tail_s0_s1_tails468(c);
}

/* (obj): +4 one up, +5, +1 and +78 cleared, 0x089C47B0 (obj, 0), and it takes its owner's (+88) +24,
 * +140 + 1, +13, +12, +11, position (+16, +20), +337 (+86) and +164 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C4040, start_47b0_copy_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 1) = 0;
    *B(c->r[16] + 78) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0; f_089C47B0(c);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    ARG(0) = (uint32_t)S8(c->r[17] + 140) + 1;
    *B(c->r[16] + 140) = (uint8_t)ARG(0);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    ARG(0) = *B(c->r[17] + 11);
    c->r[5] = c->r[17] + 0x10;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[5]);
    c->r[6] = c->r[16] + 0x10;
    c->r[5] = c->r[17] + 0x14;
    *W(c->r[6]) = ARG(0);
    c->r[5] = *W(c->r[5]);
    ARG(0) = c->r[16] + 0x14;
    *W(ARG(0)) = c->r[5];
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    *W(c->r[16] + 164) = ARG(0);
    tail_s0_s1_tails468(c);
}

/* (obj, timer): +4 one up once the timer's count (+2) reaches its +119; before that, with +5 clear,
 * 0x08821044 until its +120 and +5 = 1 from there; with +5 set x (+16) by +96 and y (+20) by +100; then
 * 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(089DAA58, by_count_119_120_1044_drift_1424) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (uint32_t)((int32_t)((c->r[6] & 0xFF) << 16) >> 16);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        frame_s0_out_tails468(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)((int32_t)((*B(c->r[16] + 120) & 0xFF) << 16) >> 16);
        int before = (int32_t)ARG(0) < (int32_t)c->r[6];
        ARG(0) = c->r[5] + 1;
        if (before) {
            ARG(0) = c->r[16]; f_08821044(c);
        } else {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
        }
        c->r[5] = *B(c->r[16] + 5);
    }
    if (c->r[5] != 0) {
        ARG(0) = *W(c->r[16] + 16);
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 20);
        ARG(0) += c->r[5];
        c->r[5] = *W(c->r[16] + 100);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[6] + c->r[5];
        *W(c->r[16] + 20) = ARG(0);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails468(c);
}

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then when 0x0886A6D4 (fighter, 0x34) answers, +7
 * = 3, it faces right (+11) when (with +373 set) it is past 0xC0 right of 0x08821330's answer, or (with
 * +373 clear and bits 0..1 of +362 set) bit 1 is set, and 0x088616EC (fighter, 0); else +7 one up and
 * 0x088616EC (fighter, 0x26) (s0 kept, 0x20 frame). */
SFA_FUNC(0891BAC0, by_75_a6d4_face_16ec_0_or_26) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) { ARG(0) = c->r[16]; f_08861848(c); frame_s0_out_tails468(c); return; }
    ARG(0) = c->r[16];
    c->r[5] = 0x34; f_0886A6D4(c);
    int got = c->r[2] != 0;
    ARG(0) = 3;
    if (!got) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x26; f_088616EC(c);
        frame_s0_out_tails468(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) += 0xC0;
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int past = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = past ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int clear = ARG(0) == 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = clear ? 0 : 1;
        }
    }
    ARG(0) = c->r[16];
    c->r[5] = 0; f_088616EC(c);
    frame_s0_out_tails468(c);
}

/* (obj): a new object 0x08822EAC (0x29, 2) owned by it (+88) with its +14, +12, +13, +38, +24 and facing
 * (+11), 0x31 ahead of it and 0x52 above it, its +86 and +164 (s0 kept, 0x20 frame). */
SFA_FUNC(0891EBE4, spawn_29_ahead) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x29;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 2; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) { frame_s0_out_tails468(c); return; }
    *B(ARG(0) + 14) = *B(c->r[16] + 14);
    *B(ARG(0) + 12) = *B(c->r[16] + 12);
    *B(ARG(0) + 13) = *B(c->r[16] + 13);
    *H(ARG(0) + 38) = *H(c->r[16] + 38);
    c->r[5] = *H(c->r[16] + 24);
    *W(ARG(0) + 88) = c->r[16];
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    c->r[5] = *B(c->r[16] + 11);
    *B(ARG(0) + 11) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = *B(ARG(0) + 11);
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[7] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 22) = (uint16_t)c->r[7];
    c->r[5] += c->r[6] != 0 ? 0x31u : 0xFFFFFFCFu;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 22) + 0x52;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    c->r[5] = *H(c->r[16] + 86);
    *H(ARG(0) + 86) = (uint16_t)c->r[5];
    c->r[5] = *W(c->r[16] + 164);
    *W(ARG(0) + 164) = c->r[5];
    frame_s0_out_tails468(c);
}

SFA_FUNC(089A1740, by_75_a6d4_face_16ec_33) {
    static const uint32_t b[5] = { 0x089A1760u, 0x089A1774u, 0x089A1794u, 0x089A17B0u, 0x089A1808u };
    by_75_a6d4_face_16ec_at(c, 1, 1, 0x33, b);
}

SFA_FUNC(089A1A60, by_75_a6d4_face_16ec_34) {
    static const uint32_t b[5] = { 0x089A1A80u, 0x089A1A94u, 0x089A1AB4u, 0x089A1AD0u, 0x089A1B28u };
    by_75_a6d4_face_16ec_at(c, 0, 2, 0x34, b);
}

/* (obj): +4 one up, +5 and +78 cleared, +1 = 1, 0x088D3B64 (obj, 0x08AA4010, 5), it takes its owner's
 * (+88) position (+16, +20), +12, +13, +11, +337 (+86) and +164, and +170, +171 = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089B7C7C, start_3b64_copy_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 78) = 0;
    ARG(0) = c->r[16];
    c->r[6] = 5;
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0x08AA4010u; f_088D3B64(c);
    ARG(0) = *W(c->r[17] + 0x10);
    c->r[5] = c->r[16] + 0x10;
    c->r[6] = c->r[17] + 0x14;
    *W(c->r[5]) = ARG(0);
    c->r[5] = *W(c->r[6]);
    ARG(0) = c->r[16] + 0x14;
    *W(ARG(0)) = c->r[5];
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    c->r[5] = 1;
    *W(c->r[16] + 164) = ARG(0);
    *B(c->r[16] + 170) = 1;
    *B(c->r[16] + 171) = 1;
    tail_s0_s1_tails468(c);
}

/* (obj): with the round's bytes at 0x092E124D and 0x092E125C clear, 0x08821044 and 0x088219B0; once
 * within 0x30 of 0xA8 right of the object at 0x092E88A0, sub-step 2, 0 (+5, +6), +82 = 0x78 plus
 * 0x08821368 & 0x3F, +112, +135 and its speeds cleared; then 0x088214E8 (obj, 0x180) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08853128, near_88a0_wait_14e8) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[6] = (uint32_t)S8(c->r[5] + 37);
    c->r[5] = (uint32_t)S8(c->r[5] + 52);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x092F0000u;
    c->r[5] = c->r[6] | c->r[5];
    c->r[17] = 0x092E88A0u;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; f_08821044(c);
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[17] = ARG(0) - c->r[5] + 0xA8;
    if ((int32_t)c->r[17] < 0) c->r[17] = 0 - c->r[17];
    c->r[17] &= 0xFFFF;
    ARG(0) = (int32_t)c->r[17] < 48;
    int near = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (near) {
        ARG(0) = 2;
        *B(c->r[16] + 5) = 2;
        *B(c->r[16] + 6) = 0; f_08821368(c);
        ARG(0) = (c->r[2] & 0x3F) + 0x78;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        *H(c->r[16] + 112) = 0;
        *B(c->r[16] + 135) = 0;
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0;
        ARG(0) = c->r[16];
    }
    c->r[5] = 0x180; f_088214E8(c);
    tail_s0_s1_tails468(c);
}

/* (obj): with the round's byte at 0x092E124D and its owner's (+88) +127 clear, +82 counts down and at
 * zero +4 one up and 0x0882196C (obj, the script at 0x08A737C8); x (+16) by +96 and y (+20) by +100, and
 * 0x088219B0 and 0x08821424 unless the round's bytes at 0x08E7594B and 0x08E75952 sum to zero; with either
 * set only 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(08941D14, count_82_drift_19b0_1424) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x092E124Du);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    int idle = c->r[5] != 0;
    if (!idle) {
        ARG(0) = (uint32_t)S8(ARG(0) + 127);
        idle = ARG(0) != 0;
        ARG(0) = c->r[16] + 0x52;
    }
    if (idle) { ARG(0) = c->r[16]; f_08821424(c); frame_s0_out_tails468(c); return; }
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 4);
        c->r[5] = 0x08A70000u;
        ARG(0) += 1;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 0x08A737BCu;
        c->r[5] = *W(ARG(0) + 12);
        ARG(0) = c->r[16]; f_0882196C(c);
    }
    ARG(0) = *W(c->r[16] + 16);
    c->r[5] = *W(c->r[16] + 96);
    c->r[6] = *W(c->r[16] + 20);
    ARG(0) += c->r[5];
    c->r[5] = *W(c->r[16] + 100);
    *W(c->r[16] + 16) = ARG(0);
    ARG(0) = c->r[6] + c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = 0x08E75910u;
    c->r[5] = (uint32_t)S8(ARG(0) + 59);
    ARG(0) = (uint32_t)S8(ARG(0) + 66);
    ARG(0) = c->r[5] + ARG(0);
    if (ARG(0) == 0) { frame_s0_out_tails468(c); return; }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails468(c);
}



void f_08821330(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08822F54(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887DD30(Cpu *c);
void f_089885CC(Cpu *c);
void f_089C47B0(Cpu *c);

static void frame_s0_out_tails469(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails469(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (the tail of an object step; a0 its owner, s0 the obj): x (+16) by +96, y (+20) by +100, +96 by +104
 * and +100 by +108, and falling below its floor (+132) it lands on it (+20 cleared): the first time
 * (+134 clear) it bounces at half speed and +134 = 1, the next +4 one up and the owner's +656 cleared;
 * then +82 one down, 0x088219B0 and on even counts 0x08821424; then the caller's s0 and ra back and its
 * 0x20 frame gone. Two copies. */
static void step_tail_bounce_once_1424_at(Cpu *c, const uint32_t *b) {
    ARG(1) = *W(c->r[16] + 16);
    ARG(2) = *W(c->r[16] + 96);
    ARG(3) = *W(c->r[16] + 20);
    ARG(1) += ARG(2);
    c->r[8] = *W(c->r[16] + 100);
    *W(c->r[16] + 16) = ARG(1);
    ARG(1) = *W(c->r[16] + 104);
    ARG(3) += c->r[8];
    c->r[9] = *W(c->r[16] + 108);
    *W(c->r[16] + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    *W(c->r[16] + 96) = ARG(1);
    ARG(2) = c->r[8] + c->r[9];
    *W(c->r[16] + 100) = ARG(2);
    if ((int32_t)ARG(2) < 0) {
        ARG(1) = (uint32_t)S16(c->r[16] + 132);
        ARG(3) = (uint32_t)S16(c->r[16] + 22);
        ARG(3) = (int32_t)ARG(1) < (int32_t)ARG(3);
        if (ARG(3) == 0) {
            *H(c->r[16] + 22) = (uint16_t)ARG(1);
            ARG(1) = (uint32_t)S8(c->r[16] + 134);
            *H(c->r[16] + 20) = 0;
            if (ARG(1) != 0) {
                ARG(1) = *B(c->r[16] + 4) + 1u;
                *B(c->r[16] + 4) = (uint8_t)ARG(1);
                *B(ARG(0) + 656) = 0;
            } else {
                ARG(0) = (uint32_t)((int32_t)(0 - ARG(2)) >> 1);
                ARG(1) += 1;
                *W(c->r[16] + 100) = ARG(0);
                *B(c->r[16] + 134) = (uint8_t)ARG(1);
            }
        }
    }
    ARG(1) = (uint32_t)S16(c->r[16] + 82);
    ARG(0) = c->r[16];
    ARG(1) -= 1;
    *H(c->r[16] + 82) = (uint16_t)ARG(1); c->r[31] = b[0]; f_088219B0(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) & 1;
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = b[1]; f_08821424(c); }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, target): +4 one up once the target's count (+2) reaches its +119; else +82 counts down and below
 * zero +82 = its +73 less one and +83 steps (2 at a time, wrapping below 12): the target's +107 = 1, its
 * +144 and +148 its +112 and +116, and its +146 the pair for the step at 0x08B0431C as (first << 4) |
 * second (leaf). */
SFA_FUNC(089DA99C, cycle_83_target_431c) {
    ARG(2) = *B(ARG(0) + 119);
    ARG(3) = (uint32_t)S16(ARG(1) + 2);
    ARG(2) &= 0xFF;
    ARG(2) = (uint32_t)((int32_t)(ARG(2) << 16) >> 16);
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(2);
    int before = ARG(2) != 0;
    ARG(2) = ARG(0) + 0x52;
    if (!before) {
        ARG(1) = *B(ARG(0) + 4) + 1u;
        *B(ARG(0) + 4) = (uint8_t)ARG(1);
        return;
    }
    ARG(3) = (uint32_t)S8(ARG(2)) - 1;
    c->r[8] = ARG(3) << 24;
    *B(ARG(2)) = (uint8_t)ARG(3);
    ARG(3) = (uint32_t)((int32_t)c->r[8] >> 24);
    if ((int32_t)ARG(3) >= 0) return;
    ARG(0) = (uint32_t)S8(ARG(0) + 73);
    ARG(3) = (uint32_t)S8(ARG(2) + 1);
    ARG(0) -= 1;
    ARG(3) += 2;
    *B(ARG(2)) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)(ARG(3) << 16) >> 16);
    ARG(3) = (int32_t)ARG(0) < 12;
    if (ARG(3) == 0) ARG(0) = 0;
    *B(ARG(2) + 1) = (uint8_t)ARG(0);
    ARG(2) = 1;
    ARG(3) = (uint32_t)S16(ARG(1) + 112);
    *B(ARG(1) + 107) = 1;
    ARG(2) = (uint32_t)S16(ARG(1) + 116);
    *H(ARG(1) + 144) = (uint16_t)ARG(3);
    *H(ARG(1) + 148) = (uint16_t)ARG(2);
    ARG(2) = 0x08B0431Cu;
    ARG(0) = ARG(0) + ARG(0) + ARG(2);
    ARG(2) = (uint32_t)S16(ARG(0));
    ARG(0) = (uint32_t)S16(ARG(0) + 2);
    ARG(2) <<= 4;
    ARG(0) = ARG(2) | ARG(0);
    *H(ARG(1) + 146) = (uint16_t)ARG(0);
}

SFA_FUNC(08905540, step_tail_bounce_once_1424) {
    static const uint32_t b[2] = { 0x089055DCu, 0x089055F4u };
    step_tail_bounce_once_1424_at(c, b);
}

/* (obj): +4 one up, +9 = 1, it takes its owner's (+88) +11, +14, +38, +12, +13, +24 and floor (+132, also
 * as its y +22), x (+18) 0x5E past 0x08821330's answer's for the owner (0x122 with the owner's +337 set),
 * +82 = 0x52 and 0x0882196C (obj, the script at 0x08A586AC) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08913D68, copy_owner_place_by_1330_86ac) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    c->r[5] = 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *B(c->r[16] + 9) = 1;
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    *H(c->r[16] + 38) = *H(c->r[17] + 38);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 132) = (uint16_t)c->r[5];
    ARG(0) = c->r[17];
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    *W(c->r[29] + 24) = c->r[31];
    *H(c->r[16] + 22) = (uint16_t)c->r[5]; f_08821330(c);
    c->r[6] = (uint32_t)S8(c->r[17] + 337);
    c->r[5] = c->r[2];
    ARG(0) = c->r[6] != 0 ? 0x122u : 0x5Eu;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] = 0x52;
    ARG(0) = c->r[5] + ARG(0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = 0x08A60000u;
    *H(c->r[16] + 82) = 0x52;
    ARG(0) = 0x08A58688u;
    c->r[5] = *W(ARG(0) + 36);
    ARG(0) = c->r[16]; f_0882196C(c);
    tail_s0_s1_tails469(c);
}

/* (): 0 when any of the four fighters (0x092E3EA0 + 0x498 * k) is at step 1, 7 (+4, +5), else 1 (leaf). */
SFA_FUNC(08948058, none_at_step_1_7) {
    static const uint32_t f[3] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u };
    ARG(0) = 1;
    for (int k = 0; k < 3; k++) {
        ARG(1) = f[k];
        ARG(2) = *B(ARG(1) + 4);
        if (ARG(2) == ARG(0)) {
            ARG(1) = *B(ARG(1) + 5);
            ARG(2) = 7;
            if (ARG(1) == ARG(2)) { c->r[2] = 0; return; }
        }
        ARG(1) = k < 2 ? 0x092E0000u : ARG(0);
    }
    ARG(0) = 0x092E4C68u;
    ARG(2) = *B(ARG(0) + 4);
    c->r[2] = 0;
    if (ARG(2) != ARG(1)) { c->r[2] = 1; return; }
    ARG(0) = *B(ARG(0) + 5);
    ARG(1) = 7;
    if (ARG(0) == ARG(1)) return;
    c->r[2] = 1;
}

/* (obj): when it is within 0x18 either side of its owner (+88) and the owner, on the ground with +696
 * clear, is at step 1, 0 (+4, +5) with +6 at 0 or 2, +4 one up, the owner's +828 = 1, 0x0887C408 (owner,
 * its +337, 0x226) and 0x089885CC; then 0x088219B0 and 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(08988850, catch_owner_c408_226_85cc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    c->r[6] = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = c->r[6] - c->r[5] + 0x18;
    c->r[5] = c->r[5] < 0x31u;
    *W(c->r[29] + 20) = c->r[31];
    int go = c->r[5] != 0;
    if (go) { c->r[5] = (uint32_t)S8(ARG(0) + 696); go = c->r[5] == 0; }
    if (go) { c->r[5] = (uint32_t)S8(ARG(0) + 73); go = c->r[5] == 0; }
    if (go) {
        c->r[5] = *B(ARG(0) + 4);
        c->r[6] = *B(ARG(0) + 5);
        c->r[5] <<= 8;
        c->r[5] |= c->r[6];
        c->r[6] = 0x100;
        go = c->r[5] == c->r[6];
    }
    if (go) {
        c->r[5] = *B(ARG(0) + 6);
        int zero = c->r[5] == 0;
        c->r[6] = 2;
        if (!zero && c->r[5] != c->r[6]) {
            ARG(0) = c->r[16]; f_088219B0(c);
            ARG(0) = c->r[16]; f_08821424(c);
            frame_s0_out_tails469(c);
            return;
        }
        c->r[5] = *B(c->r[16] + 4) + 1u;
        c->r[6] = 1;
        *B(c->r[16] + 4) = (uint8_t)c->r[5];
        c->r[5] = ARG(0) + 0x33C;
        *B(c->r[5]) = 1;
        c->r[5] = (uint32_t)S8(ARG(0) + 337);
        c->r[6] = 0x226; f_0887C408(c);
        ARG(0) = c->r[16]; f_089885CC(c);
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails469(c);
}

/* (fighter, source): a new object 0x08822D2C (fighter, 0x2B, 0) set to 1 (+0), owned by the fighter (+88)
 * with its +139, +194 (+3 and +194), +121, +251, the source's y (+22), its +24, +14, +337 (+86), +164,
 * +122 and +194 again (+346), the fighter's +536 one up; the fighter holds it (+228) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089B7E18, spawn_held_2b_from_source) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    c->r[5] = 0x2B;
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 0; f_08822D2C(c);
    ARG(0) = 1;
    if (c->r[2] != 0) {
        *B(c->r[2]) = 1;
        *W(c->r[2] + 88) = c->r[17];
        *B(c->r[2] + 139) = *B(c->r[17] + 139);
        *B(c->r[2] + 3) = *B(c->r[17] + 194);
        *B(c->r[2] + 194) = *B(c->r[17] + 194);
        *B(c->r[2] + 121) = *B(c->r[17] + 121);
        *B(c->r[2] + 251) = *B(c->r[17] + 251);
        *H(c->r[2] + 22) = *H(c->r[16] + 22);
        *H(c->r[2] + 24) = *H(c->r[17] + 24);
        ARG(0) = *B(c->r[17] + 536);
        c->r[5] = *B(c->r[17] + 14);
        ARG(0) += 1;
        *B(c->r[17] + 536) = (uint8_t)ARG(0);
        *B(c->r[2] + 14) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)S8(c->r[17] + 337);
        *H(c->r[2] + 86) = (uint16_t)ARG(0);
        ARG(0) = *W(c->r[17] + 164);
        *W(c->r[2] + 164) = ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 122);
        *B(c->r[2] + 122) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[17] + 194);
        *B(c->r[2] + 346) = (uint8_t)ARG(0);
    }
    *W(c->r[17] + 228) = c->r[2];
    tail_s0_s1_tails469(c);
}

/* (obj): +4 one up, +5 and +78 cleared, +1 = 1, 0x089C47B0 (obj, 5), and it takes its owner's (+88) +24,
 * +140 + 1, +13, +12, +11, position (+16, +20), +337 (+86) and +164, and +171 = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089C3C8C, start_47b0_5_copy_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) += 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 78) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 5; f_089C47B0(c);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    ARG(0) = (uint32_t)S8(c->r[17] + 140) + 1;
    *B(c->r[16] + 140) = (uint8_t)ARG(0);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    ARG(0) = *B(c->r[17] + 11);
    c->r[5] = c->r[17] + 0x10;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[5]);
    c->r[6] = c->r[16] + 0x10;
    c->r[5] = c->r[17] + 0x14;
    *W(c->r[6]) = ARG(0);
    c->r[5] = *W(c->r[5]);
    ARG(0) = c->r[16] + 0x14;
    *W(ARG(0)) = c->r[5];
    ARG(0) = (uint32_t)S8(c->r[17] + 337);
    *H(c->r[16] + 86) = (uint16_t)ARG(0);
    ARG(0) = *W(c->r[17] + 164);
    c->r[5] = 1;
    *W(c->r[16] + 164) = ARG(0);
    *B(c->r[16] + 171) = 1;
    tail_s0_s1_tails469(c);
}

/* (fighter): 0x08861848; with bit 7 of +75 set +7 one up, +262 cleared, the opponent's (+92) +698 = 1,
 * 0x0886B144 (fighter, 0x5E) and 0x088616EC (fighter, 0x36); then with +77 set 0x0886E3CC (9, 8) for
 * the opponent and the fighter, +77 cleared, 0x0887DD30 (fighter, 0x61), the shake of 0x092E1228 (+28 =
 * 0xA, +29 and +30 = 2) when none runs and its +35 = +194 * 2 + 0x14; then 0x0886DDCC (s0 kept, 0x20
 * frame). */
SFA_FUNC(088FAD84, grab_hit_e3cc_shake) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) {
        c->r[5] = *W(c->r[16] + 92);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 262) = 0;
        *B(c->r[5] + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x5E; f_0886B144(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x36; f_088616EC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9;
        c->r[6] = 8; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 8; f_0886E3CC(c);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x61; f_0887DD30(c);
        ARG(0) = 0x092E1228u;
        int busy = S8(ARG(0) + 28) != 0;
        c->r[5] = 0xA;
        if (!busy) {
            c->r[6] = 2;
            *B(ARG(0) + 28) = 0xA;
            *B(ARG(0) + 29) = 2;
            *B(ARG(0) + 30) = 2;
        }
        c->r[5] = ((uint32_t)S8(c->r[16] + 194) << 1) + 0x14;
        *B(ARG(0) + 35) = (uint8_t)c->r[5];
    }
    ARG(0) = c->r[16]; f_0886DDCC(c);
    frame_s0_out_tails469(c);
}

/* (obj): a new object 0x08822F54 (0x20, 0) owned by it (+88, and its +48 holds it) with its +14, +12,
 * +13 and +38, +78 = 0x31, speed (0xA0000, -0xA000) turned its way, +11 the other way, +337 (+86) and
 * +164 (s0 kept, 0x20 frame). */
SFA_FUNC(0891D8D8, spawn_20_speed_a0000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x20;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; f_08822F54(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        c->r[6] = 0x31;
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        *B(ARG(0) + 78) = 0x31;
        *H(ARG(0) + 38) = *H(c->r[16] + 38);
        *W(ARG(0) + 88) = c->r[16];
        *W(c->r[16] + 48) = ARG(0);
        *W(ARG(0) + 96) = 0xA0000;
        *W(ARG(0) + 104) = 0xFFFF6000u;
        if (*B(c->r[16] + 11) == 0) {
            c->r[6] = *W(ARG(0) + 104);
            *W(ARG(0) + 96) = 0 - *W(ARG(0) + 96);
            *W(ARG(0) + 104) = 0 - c->r[6];
        }
        *B(ARG(0) + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
        *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
    }
    frame_s0_out_tails469(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then +7 = 2 and with 0x0886A6D4 (fighter, 0x6B)
 * failing +7 = 3 and 0x088616EC (fighter, 0x2A); else it turns (+11) when +373 is set and it is left of
 * the layer 0x092E88A0's x + 0xC0 (from facing right), or by bit 0 of +752, +240 = 0xB4, +82 cleared and
 * 0x088616EC (fighter, 0) (s0 kept, 0x20 frame). */
SFA_FUNC(088F53CC, turn_by_373_or_752) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails469(c);
        return;
    }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 0x6B; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 3;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; f_088616EC(c);
        frame_s0_out_tails469(c);
        return;
    }
    int turn;
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[5] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        turn = (int32_t)S16(c->r[16] + 18) < (int32_t)c->r[5];
    } else {
        turn = (*H(c->r[16] + 752) & 1) != 0;
    }
    if (turn) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
    *H(c->r[16] + 240) = 0xB4;
    *H(c->r[16] + 82) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0; f_088616EC(c);
    frame_s0_out_tails469(c);
}

/* (fighter): until bit 7 of +75 is set (or with no object) 0x08861848; then a new object 0x08822EAC
 * (0x29, 6) owned by it (+88, its +0x334 holding it) with its +14, +12, +13, +24, +38, +86 and +164; +82
 * cleared, +7 one up, +240 = 0x3C, 0x0887C408 (fighter, the opponent's +337, 0x2B) and 0x088616EC
 * (fighter, 1) (s0 kept, 0x20 frame). */
SFA_FUNC(0891BBD4, spawn_29_hold_334) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails469(c);
        return;
    }
    ARG(0) = 0x29;
    c->r[5] = 6; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails469(c);
        return;
    }
    *B(ARG(0) + 14) = *B(c->r[16] + 14);
    *B(ARG(0) + 12) = *B(c->r[16] + 12);
    *B(ARG(0) + 13) = *B(c->r[16] + 13);
    *H(ARG(0) + 24) = *H(c->r[16] + 24);
    *W(ARG(0) + 88) = c->r[16];
    *H(ARG(0) + 38) = *H(c->r[16] + 38);
    *W(c->r[16] + 0x334) = ARG(0);
    *H(ARG(0) + 86) = *H(c->r[16] + 86);
    c->r[5] = *W(c->r[16] + 164);
    *W(ARG(0) + 164) = c->r[5];
    *H(c->r[16] + 82) = 0;
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *H(c->r[16] + 240) = 0x3C;
    c->r[5] = (uint32_t)S8(*W(c->r[16] + 92) + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x2B; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 1; f_088616EC(c);
    frame_s0_out_tails469(c);
}



void f_08821330(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_08822D2C(Cpu *c);
void f_0882324C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887C408(Cpu *c);
void f_0887E560(Cpu *c);
void f_088D3B64(Cpu *c);
void f_088D3B88(Cpu *c);
void f_089C47B0(Cpu *c);

static void frame_s0_out_tails470(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails470(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The fighter (s0) faces (+11) away from the 0x08821330 object when beyond its x + 0xC0 (with +373 set),
 * or by bits 0..1 of +362 (bit 1 clear faces right, neither left as it is). */
static void face_by_1330_or_362_at(Cpu *c, uint32_t ra) {
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; c->r[31] = ra; f_08821330(c);
        ARG(1) = (uint32_t)S16(c->r[16] + 18);
        int beyond = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)ARG(1);
        *B(c->r[16] + 11) = beyond ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        ARG(1) = ARG(0) & 3;
        if (ARG(1) != 0) *B(c->r[16] + 11) = (ARG(0) & 2) == 0 ? 1 : 0;
    }
}

/* Two copies: the fighter (a0): 0x08861848 and the flight (x by +96 its way, the speeds by their pulls)
 * until y reaches the floor +132; then +7 one up (with +80 set +262 and +73 cleared), y the floor, speed
 * 0x20000 with the side's pull from the list and 0x088616EC (fighter, 0x3A) (s0 kept, 0x20 frame). */
static void fly_land_pull_at(Cpu *c, uint32_t pulls, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = b[0]; f_08861848(c);
    ARG(3) = *B(c->r[16] + 11);
    ARG(2) = *W(c->r[16] + 16);
    ARG(1) = *W(c->r[16] + 96);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(2) = ARG(3) != 0 ? ARG(2) + ARG(1) : ARG(2) - ARG(1);
    *W(c->r[16] + 16) = ARG(2);
    ARG(2) = *W(c->r[16] + 20);
    ARG(3) = *W(c->r[16] + 100);
    c->r[8] = *W(c->r[16] + 104);
    ARG(2) += ARG(3);
    ARG(1) += c->r[8];
    *W(c->r[16] + 20) = ARG(2);
    *W(c->r[16] + 96) = ARG(1);
    ARG(1) = *W(c->r[16] + 108);
    ARG(2) = (uint32_t)S16(c->r[16] + 22);
    ARG(1) = ARG(3) + ARG(1);
    *W(c->r[16] + 100) = ARG(1);
    ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(2);
    if (ARG(1) != 0) { frame_s0_out_tails470(c); return; }
    ARG(1) = *B(c->r[16] + 7) + 1;
    ARG(2) = (uint32_t)S8(c->r[16] + 80);
    *B(c->r[16] + 7) = (uint8_t)ARG(1);
    if (ARG(2) != 0) {
        *B(c->r[16] + 262) = 0;
        *B(c->r[16] + 73) = 0;
    }
    ARG(1) = (uint32_t)S8(c->r[16] + 194);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *W(c->r[16] + 96) = 0x20000;
    ARG(1) = *W((ARG(1) << 2) + pulls);
    *W(c->r[16] + 104) = ARG(1);
    ARG(0) = c->r[16];
    ARG(1) = 0x3A; c->r[31] = b[1]; f_088616EC(c);
    frame_s0_out_tails470(c);
}

/* Two copies: the fighter (a0) moves by its speed; falling (up speed negative) onto the floor +132 it lands: 0x0886E3CC
 * (9, 8) for the opponent (+92) and itself, +7 one up, +73 cleared, y the floor, 0x0887E560, the shake
 * (+35 of 0x092E1228 = +194 * 2 + 0x14), 0x0886B68C (fighter, 0x62) and 0x088616EC (fighter, 0x3E);
 * else 0x08861848; then 0x0886DDCC (s0 kept, 0x20 frame). */
static void fall_land_shake_62_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = *W(ARG(0) + 16) + *W(ARG(0) + 96);
    ARG(3) = *W(ARG(0) + 20);
    ARG(2) = *W(ARG(0) + 100);
    *W(ARG(0) + 16) = ARG(1);
    ARG(1) = *W(ARG(0) + 108);
    ARG(3) += ARG(2);
    *W(ARG(0) + 20) = ARG(3);
    ARG(1) = ARG(2) + ARG(1);
    *W(ARG(0) + 100) = ARG(1);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    int land = 0;
    if ((int32_t)ARG(1) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        ARG(1) = (uint32_t)S16(c->r[16] + 22);
        ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
        land = ARG(0) == 0;
    }
    if (land) {
        ARG(0) = *W(c->r[16] + 92);
        ARG(1) = 9;
        ARG(2) = 8; c->r[31] = b[0]; f_0886E3CC(c);
        ARG(0) = c->r[16];
        ARG(1) = 9;
        ARG(2) = 8; c->r[31] = b[1]; f_0886E3CC(c);
        ARG(1) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(1);
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_0887E560(c);
        ARG(1) = ((uint32_t)S8(c->r[16] + 194) << 1) + 0x14;
        ARG(2) = 0x092E1228u;
        *B(ARG(2) + 35) = (uint8_t)ARG(1);
        ARG(0) = c->r[16];
        ARG(1) = 0x62; c->r[31] = b[3]; f_0886B68C(c);
        ARG(0) = c->r[16];
        ARG(1) = 0x3E; c->r[31] = b[4]; f_088616EC(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = b[5]; f_08861848(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[6]; f_0886DDCC(c);
    frame_s0_out_tails470(c);
}

/* (obj): one step on (+4) with +9 = 2, +72 = 1 and its owner's (+88) +24, +12, +13, +14 and +38; x the
 * owner's 0x08821330 object's +18 plus 0x2E0 (less 0x160 when +11 is set), y the owner's floor +132,
 * speed (0xC0000, 0) with no pull and 0x0882196C (obj, the word +688 of 0x08A90CF0) (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(08982148, place_by_owner_floor_c0000) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 2;
    *B(c->r[16] + 72) = 1;
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    *B(c->r[16] + 12) = *B(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    ARG(0) = c->r[17];
    c->r[5] = (uint32_t)S16(c->r[17] + 38);
    *W(c->r[29] + 24) = c->r[31];
    *H(c->r[16] + 38) = (uint16_t)c->r[5];
    f_08821330(c);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = (uint32_t)S16(c->r[2] + 18) + (c->r[5] != 0 ? 0xFFFFFEA0u : 0x2E0);
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    c->r[17] = (uint32_t)S16(c->r[17] + 132);
    *H(c->r[16] + 22) = (uint16_t)c->r[17];
    *W(c->r[16] + 96) = 0xC0000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 108) = 0;
    c->r[5] = *W(0x08A90CF0u + 688);
    ARG(0) = c->r[16]; f_0882196C(c);
    tail_s0_s1_tails470(c);
}

/* (fighter): a new object 0x08822D2C (fighter, 6, 0) owned and held by it (+88, +228, its +536 one up)
 * with its +122, +81, +121, side (+346, +112 = side + 2), +255 = 5, +347 = 1, +14, +11, +12, +13 + 3,
 * +38, x and y, and +139 cleared (s0 kept, 0x20 frame). */
SFA_FUNC(0899A368, spawn_6_held_side) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 6;
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0; f_08822D2C(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *B(ARG(0) + 122) = *B(c->r[16] + 122);
        *B(ARG(0) + 81) = *B(c->r[16] + 81);
        *B(ARG(0) + 121) = *B(c->r[16] + 121);
        *B(ARG(0) + 346) = *B(c->r[16] + 194);
        c->r[6] = 5;
        c->r[7] = 1;
        *H(ARG(0) + 112) = (uint16_t)((uint32_t)S8(c->r[16] + 194) + 2);
        *B(ARG(0) + 255) = 5;
        *B(ARG(0) + 347) = 1;
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        *B(ARG(0) + 11) = *B(c->r[16] + 11);
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        *B(ARG(0) + 13) = (uint8_t)(*B(c->r[16] + 13) + 3);
        *H(ARG(0) + 38) = *H(c->r[16] + 38);
        *H(ARG(0) + 18) = *H(c->r[16] + 18);
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 22) = *H(c->r[16] + 22);
        *B(ARG(0) + 139) = 0;
        c->r[5] = *B(c->r[16] + 536);
        *W(c->r[16] + 228) = ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 536) = (uint8_t)ARG(0);
    }
    frame_s0_out_tails470(c);
}

/* (obj): gone by 0x0882324C once its +139 differs from its owner's (+88); else it takes the owner's
 * facing and position and runs 0x088D3B88; at its first step (+5) with the owner's +296 entry not at
 * +10 = 4, once bit 7 of +75 is set +5 = 1 and 0x088D3B64 (obj, 0x08AA4010, 6); later bit 7 of +75 ends
 * it by 0x0882324C (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089B7D34, follow_owner_3b88_4010) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 139);
    c->r[6] = (uint32_t)S8(c->r[17] + 139);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) {
        ARG(0) = c->r[16]; f_0882324C(c);
        tail_s0_s1_tails470(c);
        return;
    }
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *W(c->r[16] + 16) = *W(c->r[17] + 16);
    c->r[6] = *W(c->r[17] + 20);
    c->r[5] = c->r[16] + 0x14;
    *W(c->r[5]) = c->r[6];
    ARG(0) = c->r[16]; f_088D3B88(c);
    ARG(0) = *B(c->r[16] + 5);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_0882324C(c); }
        tail_s0_s1_tails470(c);
        return;
    }
    c->r[5] = *W(c->r[17] + 296);
    c->r[6] = 4;
    c->r[5] = *B(c->r[5] + 10);
    if (c->r[5] == c->r[6]) { tail_s0_s1_tails470(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 75);
    ARG(0) += 1;
    if ((int32_t)c->r[5] >= 0) { tail_s0_s1_tails470(c); return; }
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    c->r[5] = 0x08AA4010u;
    ARG(0) = c->r[16];
    c->r[6] = 6; f_088D3B64(c);
    tail_s0_s1_tails470(c);
}

/* (obj): at its first step (+5) it moves by its speed and, while above its owner's (+88) floor +132,
 * lands there (+5 = 1, +20 cleared) with 0x089C47B0 (obj, 7), else 0x088D3B88; later 0x088D3B88 only.
 * Then with +76 set the owner's entry +76 of its +292 table (when there is one, and not 0) goes to
 * 0x0887C408 (owner, +337, it), and +76 is cleared (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C3F30, step_land_owner_floor_c408) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        c->r[7] = *W(c->r[16] + 20);
        *W(c->r[16] + 16) = *W(c->r[16] + 16) + *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 100);
        c->r[5] = c->r[7] + c->r[6];
        *W(c->r[16] + 20) = c->r[5];
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[6] = (uint32_t)S16(c->r[17] + 132);
        c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S16(c->r[17] + 132);
            *H(c->r[16] + 20) = 0;
            *H(c->r[16] + 22) = (uint16_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 7; f_089C47B0(c);
        } else {
            ARG(0) = c->r[16]; f_088D3B88(c);
        }
    } else {
        ARG(0) = c->r[16]; f_088D3B88(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) { tail_s0_s1_tails470(c); return; }
    c->r[5] = *W(c->r[17] + 292);
    ARG(0) += ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S16(c->r[5] + ARG(0));
        c->r[6] = ARG(0);
        if (ARG(0) != 0) {
            c->r[5] = (uint32_t)S8(c->r[17] + 337);
            ARG(0) = c->r[17]; f_0887C408(c);
        }
    }
    *B(c->r[16] + 76) = 0;
    tail_s0_s1_tails470(c);
}

/* (obj, source): one step on (+4) with +9 = 1, +82 = 0x3C, +112 = 0x50, the source's +11, +13 and +12,
 * at its x 0x100 ahead (behind when facing left) and 0x140 below its y, moving 0x20000 back towards it
 * with up -0x70000 and 0x2000 pull; then 0x0882196C (obj, the word +28 of 0x08A9D968) and 0x08821424
 * (s0 kept, 0x20 frame). */
SFA_FUNC(089A8E5C, place_from_source_d968) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 1;
    *H(c->r[16] + 82) = 0x3C;
    *H(c->r[16] + 112) = 0x50;
    *H(c->r[16] + 18) = *H(c->r[5] + 18);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[5] + 22) + 0x140);
    *B(c->r[16] + 11) = *B(c->r[5] + 11);
    *B(c->r[16] + 13) = *B(c->r[5] + 13);
    *B(c->r[16] + 12) = *B(c->r[5] + 12);
    *W(c->r[16] + 100) = 0xFFF90000u;
    c->r[5] = 0x2000;
    c->r[6] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0x2000;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (c->r[6] != 0) {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x100);
        *W(c->r[16] + 96) = 0xFFFE0000u;
    } else {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x100);
        *W(c->r[16] + 96) = 0x20000;
    }
    *W(c->r[16] + 104) = 0;
    c->r[5] = *W(0x08A9D968u + 28);
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails470(c);
}

/* (fighter): with 0x08862004 holding +11 = +697 and 0x0886469C; until bit 7 of +75 is set 0x08861848;
 * then the special 0x0886AE04 (fighter, 0x23), failing with +7 one up and the move 3; else it faces by
 * 0x08821330 or +362, +7 = 3 and the move 0x1E (s0 kept, 0x20 frame). */
SFA_FUNC(08980358, special_23_face_1e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08862004(c);
    if (c->r[2] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        ARG(0) = c->r[16];
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        f_0886469C(c);
        frame_s0_out_tails470(c);
        return;
    }
    int go = ((uint32_t)S8(c->r[16] + 75) & 0x80) != 0;
    ARG(0) = c->r[16];
    if (!go) { f_08861848(c); frame_s0_out_tails470(c); return; }
    c->r[5] = 0x23; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 3; f_088616EC(c);
        frame_s0_out_tails470(c);
        return;
    }
    face_by_1330_or_362_at(c, 0x089803D4u);
    *B(c->r[16] + 7) = 3;
    ARG(0) = c->r[16];
    c->r[5] = 0x1E; f_088616EC(c);
    frame_s0_out_tails470(c);
}

/* (obj, source): one step on (+4) with +9 = 1, +82 = 0x28, the source's +11, +13 and +12, 0xC0 behind
 * its x (ahead when facing left) and 0x110 below its y, moving 0x40000 its way with -0x800 drag, up
 * -0x40000 with 0x800 pull; then 0x0882196C (obj, the word +56 of 0x08A9D968) and 0x08821424 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089A91D0, place_from_source_d968_56) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 9) = 1;
    *H(c->r[16] + 82) = 0x28;
    *H(c->r[16] + 18) = *H(c->r[5] + 18);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[5] + 22) + 0x110);
    *B(c->r[16] + 11) = *B(c->r[5] + 11);
    *B(c->r[16] + 13) = *B(c->r[5] + 13);
    *B(c->r[16] + 12) = *B(c->r[5] + 12);
    c->r[6] = 0xFFFC0000u;
    *W(c->r[16] + 100) = c->r[6];
    c->r[5] = 0x800;
    c->r[8] = *B(c->r[16] + 11);
    *W(c->r[16] + 108) = 0x800;
    c->r[7] = (uint32_t)S16(c->r[16] + 18);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x08A9D968u;
    if (c->r[8] != 0) {
        c->r[5] = c->r[7] - 0xC0;
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[5] = 0x40000;
        c->r[6] = 0xFFFFF800u;
        *W(c->r[16] + 96) = 0x40000;
        *W(c->r[16] + 104) = 0xFFFFF800u;
    } else {
        c->r[7] += 0xC0;
        *H(c->r[16] + 18) = (uint16_t)c->r[7];
        *W(c->r[16] + 96) = c->r[6];
        *W(c->r[16] + 104) = c->r[5];
    }
    c->r[7] = *W(ARG(0) + 56);
    ARG(0) = c->r[16];
    c->r[5] = c->r[7]; f_0882196C(c);
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails470(c);
}

/* (fighter): the flight and landing with the pulls at 0x08A4988C. */
SFA_FUNC(088FAEA8, fly_land_pull_988c) {
    static const uint32_t b[2] = { 0x088FAEBCu, 0x088FAF6Cu };
    fly_land_pull_at(c, 0x08A4988Cu, b);
}

/* (fighter): the fall and landing 0x62 / 0x3E. */
SFA_FUNC(088FB178, fall_land_shake_62) {
    static const uint32_t b[7] = { 0x088FB1DCu, 0x088FB1ECu, 0x088FB20Cu, 0x088FB230u, 0x088FB23Cu, 0x088FB24Cu, 0x088FB254u };
    fall_land_shake_62_at(c, b);
}



void f_08821424(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822F54(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08863114(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886B6A8(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886EB48(Cpu *c);
void f_0887E560(Cpu *c);
void f_088D3B64(Cpu *c);
void f_0890DA50(Cpu *c);
void f_0890DAC8(Cpu *c);

static void frame_s0_out_tails471(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails471(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: the fighter (a0): until bit 7 of +75 is set 0x08861848; then with 0x0886A6D4 (fighter, 0x5A, or 0x5C with
 * +193 set) failing +7 = 2 and the move 1; else +7 = 3, it faces right and turns when +373 is set and it
 * is left of the layer 0x092E88A0's x + 0xC0, or by bit 1 of +364, and the move +193 + 4 (s0 kept, 0x20
 * frame). */
static void special_5a_5c_turn_364_at(Cpu *c, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(1) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_08861848(c);
        frame_s0_out_tails471(c);
        return;
    }
    ARG(1) = S8(c->r[16] + 193) != 0 ? 0x5C : 0x5A;
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        ARG(1) = 1; c->r[31] = b[2]; f_088616EC(c);
        frame_s0_out_tails471(c);
        return;
    }
    *B(c->r[16] + 7) = 3;
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 11) = 0;
    int turn;
    if (ARG(0) != 0) {
        ARG(1) = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        turn = (int32_t)S16(c->r[16] + 18) < (int32_t)ARG(1);
    } else {
        turn = (*H(c->r[16] + 364) & 2) != 0;
    }
    if (turn) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
    ARG(1) = ((uint32_t)S8(c->r[16] + 193) + 4) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_088616EC(c);
    frame_s0_out_tails471(c);
}

/* Two copies: the fighter (a0): +235 and +7 = 1, +11 = +697 and 0x08863114; side 1 with bit 1 of +290 dashes (+7 = 2,
 * 0x0886CA2C (fighter, 1), the move 0x1E); else 0x0886CA2C (fighter, +194) and the move +194 * 2, one
 * more when the side's half in the table is below +508 (with +373 set or +386 not positive), else when
 * bit 0 of +290 is clear, by 0x08861674 (s0, s1 kept, 0x20 frame). */
static void start_move_by_table_290_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    ARG(1) = ARG(0);
    if (ARG(0) == c->r[17] && (*H(c->r[16] + 290) & 2) != 0) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16];
        ARG(1) = 1; c->r[31] = b[1]; f_0886CA2C(c);
        ARG(0) = c->r[16];
        ARG(1) = 0x1E; c->r[31] = b[2]; f_08861674(c);
        tail_s0_s1_tails471(c);
        return;
    }
    ARG(1) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    ARG(2) = (uint32_t)S8(c->r[16] + 373);
    ARG(1) = ARG(0) << 1;
    int strong;
    if (ARG(2) == 0 && (int32_t)S8(c->r[16] + 386) > 0) {
        ARG(2) = (uint32_t)S8(c->r[16] + 386);
        ARG(0) = *H(c->r[16] + 290) & 1;
        strong = ARG(0) == 0;
    } else {
        ARG(2) = (uint32_t)S16(c->r[16] + 508);
        ARG(0) = (int32_t)S16(ARG(0) * 2 + table) < (int32_t)ARG(2);
        strong = ARG(0) != 0;
    }
    if (strong) ARG(1) += 1;
    ARG(1) &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861674(c);
    tail_s0_s1_tails471(c);
}

/* (obj): at its first step (+5) once 0x0890DA50 holds it bounces off the floor (+5 one up, y the floor
 * +132, side speed 0x2000 its way by bit 0 of +3 against +11, up 0x1C000 with -0x1800 pull) and runs
 * 0x088219B0; at step 1 once 0x0890DA50 holds +5 one up, y the floor and 0x0890DAC8 (obj, bit 0 of +3 +
 * 0x18), and 0x088219B0; then 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(0890D7DC, bounce_floor_da50) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_0890DA50(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 3) & 1;
            *W(c->r[16] + 96) = 0x2000;
            c->r[5] = ARG(0) ^ *B(c->r[16] + 11);
            ARG(0) = *B(c->r[16] + 5);
            if (c->r[5] != 0) {
                c->r[5] = 0 - *W(c->r[16] + 96);
                *W(c->r[16] + 96) = c->r[5];
            }
            ARG(0) += 1;
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            ARG(0) = 0x1C000;
            c->r[5] = 0xFFFFE800u;
            *W(c->r[16] + 100) = 0x1C000;
            *W(c->r[16] + 108) = 0xFFFFE800u;
        }
        ARG(0) = c->r[16]; f_088219B0(c);
    } else if (ARG(0) == c->r[5]) {
        ARG(0) = c->r[16]; f_0890DA50(c);
        if (c->r[2] != 0) {
            ARG(0) = *B(c->r[16] + 5) + 1;
            c->r[5] = (uint32_t)S16(c->r[16] + 132);
            c->r[6] = *B(c->r[16] + 3);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = (c->r[6] & 1) + 0x18;
            ARG(0) = c->r[16]; f_0890DAC8(c);
        }
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    ARG(0) = c->r[16]; f_08821424(c);
    frame_s0_out_tails471(c);
}

/* (fighter): while +77 is clear 0x08861848; at 0xF (cleared) the shake (+35 of 0x092E1228 = +194 * 8 +
 * 0x3C), 0x0887E560, 0x08861848, 0x0886B6A8 (fighter, 0x5C) and 0x0886B68C (fighter, 0x5E); else +7 =
 * 0xC, +73 = 1, +77 cleared, the opponent's (+92) +568 and +698 = 1, 0x0886B144 (fighter, 0x5F) and the
 * jump (0x48000 its way, up 0x90000 with -0x8800 pull) (s0 kept, 0x20 frame). */
SFA_FUNC(089458CC, hit_77_f_or_jump_5f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0xF;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails471(c);
        return;
    }
    int f = ARG(0) == c->r[5];
    ARG(0) = 0xC;
    if (f) {
        ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 3) + 0x3C;
        c->r[5] = 0x092E1228u;
        *B(c->r[16] + 77) = 0;
        *B(c->r[5] + 35) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; f_0887E560(c);
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x5C; f_0886B6A8(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x5E; f_0886B68C(c);
        frame_s0_out_tails471(c);
        return;
    }
    c->r[5] = 1;
    *B(c->r[16] + 7) = 0xC;
    *B(c->r[16] + 73) = 1;
    ARG(0) = *W(c->r[16] + 92);
    *B(c->r[16] + 77) = 0;
    *B(ARG(0) + 568) = 1;
    *B(ARG(0) + 698) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x5F; f_0886B144(c);
    *W(c->r[16] + 100) = 0x90000;
    *W(c->r[16] + 108) = 0xFFFF7800u;
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 104) = 0;
    ARG(0) = c->r[5] != 0 ? 0x48000 : 0xFFFB8000u;
    *W(c->r[16] + 96) = ARG(0);
    frame_s0_out_tails471(c);
}

/* (fighter): the special 0x5A / 0x5C with the turn by +364. */
SFA_FUNC(088FB6F8, special_5a_5c_turn_364) {
    static const uint32_t b[4] = { 0x088FB7D0u, 0x088FB72Cu, 0x088FB748u, 0x088FB7C0u };
    special_5a_5c_turn_364_at(c, b);
}

/* (fighter): +171 cleared, +12 = -1, the 39 words of 0x08AA28E0 into its +416 buffer, 0x0886EB48
 * (fighter, 0x24, 0x08AA297C), +549 cleared, +86 = +337, +164 = 1 and a new object 0x08822F54 (2, 0) it
 * owns and holds (+88, +40) with its +86, +164, +12, +13 and +14 (s0 kept, 0x20 frame). */
SFA_FUNC(089A9430, init_buffer_28e0_spawn_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *B(c->r[16] + 171) = 0;
    *B(c->r[16] + 12) = 0xFF;
    c->r[5] = *W(c->r[16] + 416);
    ARG(0) = c->r[5];
    c->r[5] = 0x08AA28E0u;
    c->r[6] = 0;
    *W(c->r[29] + 20) = c->r[31];
    do {
        c->r[7] = *W(c->r[5]);
        c->r[6] += 1;
        *W(ARG(0)) = c->r[7];
        c->r[5] += 4;
        c->r[7] = c->r[6] < 0x27u;
        ARG(0) += 4;
    } while (c->r[7] != 0);
    ARG(0) = c->r[16];
    c->r[5] = 0x24;
    c->r[6] = 0x08AA297Cu; f_0886EB48(c);
    *B(c->r[16] + 549) = 0;
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[16] + 337);
    c->r[5] = 1;
    *W(c->r[16] + 164) = 1;
    ARG(0) = 2;
    c->r[5] = 0; f_08822F54(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 86) = (uint16_t)S8(c->r[16] + 337);
        *W(ARG(0) + 164) = *W(c->r[16] + 164);
        *W(c->r[16] + 40) = ARG(0);
        *B(ARG(0) + 12) = *B(c->r[16] + 12);
        *B(ARG(0) + 13) = *B(c->r[16] + 13);
        c->r[5] = *B(c->r[16] + 14);
        *B(ARG(0) + 14) = (uint8_t)c->r[5];
    }
    frame_s0_out_tails471(c);
}

/* (obj): one step on (+4) with +78 = +3, 0x088D3B64 (obj, 0x08AB26B8, 0x14), its owner's (+88)
 * position, +13 (also into +12) and +11, +140 = 0x3C, +142 = -0x30, +143 = 7, +1 and +170 = 1, and the
 * owner's owner's +337 (+86) and +164 (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089CAED0, start_26b8_by_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[17] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 78) = *B(c->r[16] + 3);
    ARG(0) = c->r[16];
    c->r[6] = 0x14;
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = 0x08AB26B8u; f_088D3B64(c);
    *W(c->r[16] + 16) = *W(c->r[17] + 16);
    c->r[6] = c->r[17] + 0x14;
    c->r[5] = *W(c->r[6]);
    *W(c->r[16] + 20) = c->r[5];
    *B(c->r[16] + 12) = *B(c->r[17] + 13);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *B(c->r[16] + 140) = 0x3C;
    c->r[6] = 0xFFFFFFD0u;
    *B(c->r[16] + 142) = 0xD0;
    *B(c->r[16] + 143) = 7;
    c->r[5] = 1;
    *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 170) = 1;
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[18] + 337);
    ARG(0) = *W(c->r[18] + 164);
    *W(c->r[16] + 164) = ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): the start with the halves at 0x08AA29FC. */
SFA_FUNC(089A9F04, start_move_by_29fc_290) {
    static const uint32_t b[5] = { 0x089A9F34u, 0x089A9F64u, 0x089A9F70u, 0x089A9F80u, 0x089A9FE4u };
    start_move_by_table_290_at(c, 0x08AA29FCu, b);
}



void f_08821330(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863A50(Cpu *c);
void f_0886469C(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_088D3BEC(Cpu *c);
void f_088D3DD8(Cpu *c);
void f_088D3EB8(Cpu *c);

static void frame_out_tails472(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails472(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails472(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: the object (a0): at step 0 0x088219B0 and on +77 the next step with +13 one down; at step 1 once bit 7 of +75 is
 * set step 2 with +82 = 1 and +78 cleared, and 0x088219B0; at step 2 every +82 frames its +78 (mod 32)
 * moves y by the word for it in the table, and 0x088219B0; then 0x088215C4 (s0 kept, 0x20 frame). */
static void bob_by_table_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 1;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(1) = *B(c->r[16] + 13);
            *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
            ARG(0) = ARG(1) - 1;
            *B(c->r[16] + 13) = (uint8_t)ARG(0);
        }
    } else if (ARG(0) == ARG(1)) {
        ARG(2) = (uint32_t)S8(c->r[16] + 75);
        ARG(0) += 1;
        if ((int32_t)ARG(2) < 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = 1;
            *B(c->r[16] + 78) = 0;
        }
        ARG(0) = c->r[16]; c->r[31] = b[1]; f_088219B0(c);
    } else {
        ARG(2) = 2;
        if (ARG(0) == ARG(2)) {
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            ARG(2) = ARG(0) << 16;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            ARG(0) = (uint32_t)((int32_t)ARG(2) >> 16);
            if ((int32_t)ARG(0) < 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 78);
                *H(c->r[16] + 82) = 1;
                ARG(0) = (ARG(0) + 1) & 0x1F;
                *B(c->r[16] + 78) = (uint8_t)ARG(0);
                ARG(2) = table;
                ARG(1) = *W(c->r[16] + 20);
                ARG(0) = *W(((uint32_t)S8(c->r[16] + 78) << 2) + ARG(2));
                ARG(0) = ARG(1) + ARG(0);
                *W(c->r[16] + 20) = ARG(0);
            }
            ARG(0) = c->r[16]; c->r[31] = b[2]; f_088219B0(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_088215C4(c);
    frame_s0_out_tails472(c);
}

/* (obj): the bob with the words at 0x08A96990. */
SFA_FUNC(08993518, bob_by_6990) {
    static const uint32_t b[4] = { 0x0899353Cu, 0x0899358Cu, 0x089935F8u, 0x08993600u };
    bob_by_table_at(c, 0x08A96990u, b);
}

/* (obj): the bob with the words at 0x08A98BB0. */
SFA_FUNC(089998C4, bob_by_8bb0) {
    static const uint32_t b[4] = { 0x089998E8u, 0x08999938u, 0x089999A4u, 0x089999ACu };
    bob_by_table_at(c, 0x08A98BB0u, b);
}

/* (fighter): the same as 0x088F6F9C: +192 = 2, +7 = 3, +235 = 1, 0x08863A50 and 0x0886CA2C (fighter,
 * +194); over 0x50 above the floor, rising (+78 positive), +193 set, side 1 and bit 2 of +290 restart at
 * step 1.0.5.0 with the move 0x21; else the move side + 0x12 (0x18 with +78 set), 3 more with +193 set,
 * by 0x08861674 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089AA3A0, start_air_12_18_or_21_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 2;
    c->r[5] = 3;
    *B(c->r[16] + 192) = 2;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 7) = 3;
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08863A50(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; f_0886CA2C(c);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (uint32_t)S16(c->r[16] + 132) + 0x50;
    c->r[7] = (int32_t)ARG(0) < (int32_t)c->r[5];
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = (uint32_t)S8(c->r[16] + 78);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    int special = c->r[7] != 0 && (int32_t)c->r[6] > 0 && ARG(0) != 0 && c->r[5] == c->r[17];
    if (special) { c->r[7] = *H(c->r[16] + 290) & 4; special = c->r[7] != 0; }
    if (special) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 5;
        *B(c->r[16] + 7) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x21; f_08861674(c);
        tail_s0_s1_tails472(c);
        return;
    }
    c->r[7] = c->r[6];
    c->r[6] = c->r[7] != 0 ? 0x18 : 0x12;
    c->r[7] = ARG(0);
    ARG(0) = c->r[7] != 0 ? c->r[6] + 3 : c->r[6];
    c->r[5] = (ARG(0) + c->r[5]) & 0xFFFF;
    ARG(0) = c->r[16]; f_08861674(c);
    tail_s0_s1_tails472(c);
}

/* (obj): with no shake (+37 and +78 of 0x092E1228 clear) and 0x088D3EB8 not ending it, 0x088D3DD8, a move
 * by its speed while +77 is clear and 0x088D3BEC; when that fails +1 cleared and +4 one up, else its
 * count +141 one down and, once spent or below its owner's (+88) floor +132, +4 one up; then 0x08821424
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089B8064, count_141_or_floor) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x092E1228u;
    c->r[5] = (uint32_t)S8(ARG(0) + 37);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    int shake = c->r[5] != 0;
    if (!shake) { ARG(0) = (uint32_t)S8(ARG(0) + 78); shake = ARG(0) != 0; }
    if (!shake) {
        ARG(0) = c->r[16]; f_088D3EB8(c);
        if (c->r[2] != 0) { tail_s0_s1_tails472(c); return; }
        ARG(0) = c->r[16]; f_088D3DD8(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = *W(c->r[16] + 20);
            ARG(0) += c->r[5];
            c->r[5] = *W(c->r[16] + 100);
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = c->r[6] + c->r[5];
            *W(c->r[16] + 20) = ARG(0);
        }
        ARG(0) = c->r[16]; f_088D3BEC(c);
        ARG(0) = c->r[16] + 2;
        if (c->r[2] == 0) {
            *B(c->r[16] + 1) = 0;
            ARG(0) = *B(c->r[16] + 4) + 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
        } else {
            c->r[5] = (uint32_t)S8(ARG(0) + 139);
            c->r[6] = c->r[5] - 1;
            c->r[5] &= 0xFF;
            *B(ARG(0) + 139) = (uint8_t)c->r[6];
            int up = (int32_t)c->r[5] <= 0;
            if (!up) {
                ARG(0) = (uint32_t)S16(c->r[16] + 22);
                c->r[5] = (uint32_t)S16(c->r[17] + 132);
                ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
                up = ARG(0) != 0;
            }
            if (up) {
                ARG(0) = *B(c->r[16] + 4) + 1;
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; f_08821424(c);
    tail_s0_s1_tails472(c);
}

/* (fighter): until bit 7 of +75 is set 0x08861848; then +7 = 2 and with 0x0886A6D4 (fighter, 0x6A)
 * failing +7 = 4 and the move 0x2A; else it turns (+11) when +373 is set and it is left of the layer
 * 0x092E88A0's x + 0xC0 (from facing right), or by bit 1 of +752, the hop (0x48000 its way, up 0x20000
 * with -0x2000 pull) and the move 1 (s0 kept, 0x20 frame). */
SFA_FUNC(088F5160, special_6a_turn_hop_1) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails472(c);
        return;
    }
    *B(c->r[16] + 7) = 2;
    ARG(0) = c->r[16];
    c->r[5] = 0x6A; f_0886A6D4(c);
    if (c->r[2] == 0) {
        *B(c->r[16] + 7) = 4;
        ARG(0) = c->r[16];
        c->r[5] = 0x2A; f_088616EC(c);
        frame_s0_out_tails472(c);
        return;
    }
    int turn;
    if (S8(c->r[16] + 373) != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[6] = (uint32_t)S16(0x092E88A0u + 18) + 0xC0;
        c->r[5] = (int32_t)S16(c->r[16] + 18) < (int32_t)c->r[6];
        turn = c->r[5] != 0;
    } else {
        c->r[5] = *H(c->r[16] + 752) & 2;
        turn = c->r[5] != 0;
    }
    if (turn) *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
    ARG(0) = *B(c->r[16] + 11);
    c->r[5] = ARG(0);
    ARG(0) = c->r[5] != 0 ? 0xFFFB8000u : 0x48000;
    *W(c->r[16] + 96) = ARG(0);
    *W(c->r[16] + 100) = 0x20000;
    c->r[5] = 0xFFFFE000u;
    *W(c->r[16] + 108) = 0xFFFFE000u;
    ARG(0) = c->r[16];
    c->r[5] = 1; f_088616EC(c);
    frame_s0_out_tails472(c);
}

/* (obj): 0x088219B0 and +9 = +77 / 2; with bit 7 of +76 set +5 one up and it takes its owner's (+88)
 * facing and position plus the offset pair at 0x08A245E8 for the owner's look +338 (0x2A or 0x2B at look
 * 0x1C by its +296 entry's +8); then 0x088215C4 (s0..s2 kept, 0x20 frame). */
SFA_FUNC(0887F91C, follow_owner_45e8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    c->r[5] = (uint32_t)S8(c->r[17] + 338);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = c->r[5] & 0xFFFF;
    *W(c->r[29] + 28) = c->r[31];
    f_088219B0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] & 0x80;
    if (ARG(0) != 0) {
        *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
        c->r[5] = 0x1C;
        c->r[6] = (uint32_t)S8(c->r[17] + 338);
        ARG(0) = 0x08A245E8u;
        if (c->r[6] == c->r[5]) {
            c->r[5] = *B(*W(c->r[17] + 296) + 8);
            c->r[18] = c->r[5] != 0 ? 0x2B : 0x2A;
        }
        c->r[6] = *B(c->r[17] + 11);
        c->r[5] = c->r[18] << 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[6];
        c->r[7] = c->r[5] + c->r[5];
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        ARG(0) = c->r[7] + ARG(0);
        c->r[18] = (uint32_t)S16(ARG(0));
        c->r[5] = c->r[6] != 0 ? c->r[5] - c->r[18] : c->r[5] + c->r[18];
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        c->r[17] = (uint32_t)S16(c->r[17] + 22);
        ARG(0) = (uint32_t)S16(ARG(0) + 2);
        c->r[17] += ARG(0);
        *H(c->r[16] + 22) = (uint16_t)c->r[17];
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): every 0x20 frames (+82) a step on (+5) with +14 cleared, its position the pair for its owner's
 * (+88) side +337 at 0x08A5B2F0 and a new object 0x08822EAC (0x15, 0xD) at 1.0.0x15.0xD owned by the
 * owner with its +82, +337 (+86) and +164; then 0x088215C4 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08913E60, spawn_15_d_every_20) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) - 1;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
        c->r[5] = 0x20;
        *H(c->r[16] + 82) = 0x20;
        *B(c->r[16] + 14) = 0;
        c->r[5] = 0x08A5B2F0u;
        ARG(0) = ((uint32_t)S8(c->r[17] + 337) << 2) + c->r[5];
        *H(c->r[16] + 18) = *H(ARG(0));
        ARG(0) = ((uint32_t)S8(c->r[17] + 337) << 2) + c->r[5];
        c->r[5] = *H(ARG(0) + 2);
        ARG(0) = 0x15;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        c->r[5] = 0xD; f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0)) = 1;
            c->r[5] = 0x15;
            *B(ARG(0) + 1) = 0;
            c->r[6] = 0xD;
            *B(ARG(0) + 2) = 0x15;
            *B(ARG(0) + 3) = 0xD;
            c->r[5] = (uint32_t)S16(c->r[16] + 82);
            *W(ARG(0) + 88) = c->r[17];
            *H(ARG(0) + 82) = (uint16_t)c->r[5];
            *H(ARG(0) + 86) = (uint16_t)S8(c->r[17] + 337);
            c->r[5] = *W(c->r[17] + 164);
            *W(ARG(0) + 164) = c->r[5];
        }
    }
    ARG(0) = c->r[16]; f_088215C4(c);
    tail_s0_s1_tails472(c);
}

/* (fighter): 0x0886469C when 0x08862004 holds; until bit 7 of +75 is set 0x08861848; then the special
 * 0x0886AE04 (fighter, 0x3F), failing with +7 one up and the move 0x28; else +7 = 3, it faces away from
 * the 0x08821330 object when beyond its x + 0xC0 (with +373 set) or by bits 0..1 of +362 (bit 1 set faces
 * left), +0x33A = 2, +0x52 cleared, +0x53 = 0xE, +240 = 0x3C and the move 0x29 (s0 kept, 0x20 frame). */
SFA_FUNC(0891C00C, special_3f_face_29) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails472(c);
        return;
    }
    int go = S8(c->r[16] + 75) < 0;
    ARG(0) = c->r[16];
    if (!go) { f_08861848(c); frame_s0_out_tails472(c); return; }
    c->r[5] = 0x3F; f_0886AE04(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x28; f_088616EC(c);
        frame_s0_out_tails472(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 373);
    *B(c->r[16] + 7) = 3;
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        ARG(0) = (int32_t)((uint32_t)S16(c->r[2] + 18) + 0xC0) < (int32_t)c->r[5];
        int beyond = ARG(0) != 0;
        ARG(0) = 1;
        *B(c->r[16] + 11) = beyond ? 1 : 0;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        c->r[5] = ARG(0) & 3;
        ARG(0) &= 2;
        if (c->r[5] != 0) {
            int left = ARG(0) != 0;
            ARG(0) = 1;
            *B(c->r[16] + 11) = left ? 1 : 0;
        }
    }
    ARG(0) = 2;
    c->r[5] = c->r[16] + 0x334;
    *H(c->r[5] + 6) = 2;
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = 0xE;
    *B(ARG(0)) = 0;
    *B(ARG(0) + 1) = 0xE;
    *H(c->r[16] + 240) = 0x3C;
    ARG(0) = c->r[16];
    c->r[5] = 0x29; f_088616EC(c);
    frame_s0_out_tails472(c);
}

/* (obj): at its opponent's (+92) position plus the pair for the opponent's look +338 at 0x08A90318
 * (0x08A90368 with the opponent's +696 set), x its way. */
SFA_FUNC(08978D00, place_at_opp_by_338) {
    ARG(3) = *W(ARG(0) + 92);
    *H(ARG(0) + 18) = *H(ARG(3) + 18);
    ARG(1) = (uint32_t)S16(ARG(3) + 22);
    ARG(2) = (uint32_t)S16(ARG(0) + 18);
    *H(ARG(0) + 22) = (uint16_t)ARG(1);
    c->r[10] = (uint32_t)S8(ARG(3) + 696);
    c->r[8] = (uint32_t)S8(ARG(3) + 338);
    ARG(1) = (uint32_t)S16(ARG(0) + 22);
    c->r[9] = *B(ARG(0) + 11);
    c->r[8] <<= 1;
    uint32_t table = c->r[10] != 0 ? 0x08A90368u : 0x08A90318u;
    c->r[10] = c->r[9];
    c->r[9] = table;
    c->r[8] = (uint32_t)S8(c->r[8] + c->r[9]);
    ARG(2) = c->r[10] != 0 ? ARG(2) + c->r[8] : ARG(2) - c->r[8];
    *H(ARG(0) + 18) = (uint16_t)ARG(2);
    ARG(2) = ((uint32_t)S8(ARG(3) + 338) << 1) + c->r[9];
    ARG(3) = (uint32_t)S8(ARG(2) + 1);
    ARG(3) = ARG(1) + ARG(3);
    *H(ARG(0) + 22) = (uint16_t)ARG(3);
}

/* (fighter): with a pause (+0x345, +7 or +13 of 0x092E1228, or +38 of 0x08E75910) +11 = +697 and
 * 0x0886469C (0x08864740 in the air, +192); else the step handler for +197 from 0x08A927B8 with +696
 * cleared (0x08A927C0 with +696 = 1 in the air) (0x20 frame). */
SFA_FUNC(0897F594, step_by_197_27b8) {
    c->r[29] -= 0x20;
    c->r[9] = (uint32_t)S8(ARG(0) + 192);
    ARG(2) = 0x092E1228u;
    c->r[8] = (uint32_t)S8(ARG(2) + 13);
    ARG(3) = 0x08E75910u;
    ARG(2) = (uint32_t)S8(ARG(2) + 7);
    ARG(1) = ARG(0) + 0x334;
    ARG(3) = (uint32_t)S8(ARG(3) + 38);
    c->r[8] &= 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(1) = (uint32_t)S8(ARG(1) + 17);
    int air = c->r[9] != 0;
    ARG(3) = (ARG(3) | c->r[8]) & 0xFF;
    ARG(2) = (ARG(2) | ARG(3)) & 0xFF;
    ARG(1) = (ARG(1) | ARG(2)) & 0xFF;
    if (ARG(1) != 0) {
        ARG(2) = (uint32_t)S8(ARG(0) + 697);
        *B(ARG(0) + 11) = (uint8_t)ARG(2);
        if (air) { f_08864740(c); }
        else { f_0886469C(c); }
        frame_out_tails472(c);
        return;
    }
    ARG(1) = (uint32_t)S8(ARG(0) + 197);
    if (air) { ARG(2) = 1; *B(ARG(0) + 696) = 1; ARG(2) = 0x08A927C0u; }
    else { ARG(2) = 0x08A927B8u; *B(ARG(0) + 696) = 0; }
    ARG(1) = *W((ARG(1) << 2) + ARG(2));
    c->r[31] = air ? 0x0897F68Cu : 0x0897F624u; rt_call_indirect(c, ARG(1));
    frame_out_tails472(c);
}



void f_0880A6CC(Cpu *c);
void f_0880AEA8(Cpu *c);
void f_08821368(Cpu *c);
void f_08821424(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08822F54(Cpu *c);
void f_08971D6C(Cpu *c);

static void frame_out_tails473(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails473(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails473(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (object): five 0x27 objects of kind 3 (each with +88 the object, +123 from 0x08A8E458 by the owner's
 * (+88) +376, +78 copied, and the y and x speed halves (+98, +102) picked from the rows of 0x08A8E460 and
 * 0x08A8E488 by a 0x08821368 roll & 3, the row going down by 4 each time) (s0..s7 and ra kept at +16,
 * 0x40 frame). */
SFA_FUNC(08971C70, spawn_five_27) {
    c->r[29] -= 0x40;
    for (int k = 0; k < 8; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 48) = c->r[31];
    c->r[23] = *W(ARG(0) + 88);
    c->r[22] = 4;
    c->r[19] = 0x10;
    c->r[16] = ARG(0);
    c->r[20] = 0x08A8E458u;
    c->r[18] = 0x08A8E460u;
    c->r[17] = 0x08A8E488u;
    do {
        ARG(0) = 0x27; c->r[5] = 3;
        f_08822EAC(c);
        c->r[21] = c->r[2];
        if (c->r[21] != 0) {
            ARG(0) = *B((uint32_t)S8(c->r[23] + 376) + c->r[20]);
            *W(c->r[21] + 88) = c->r[16];
            *B(c->r[21] + 123) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            *B(c->r[21] + 78) = (uint8_t)ARG(0);
            f_08821368(c);
            ARG(0) = (uint32_t)S16(((c->r[2] & 3) + c->r[19]) * 2 + c->r[18]);
            c->r[5] = c->r[21] + 0x60;
            *H(c->r[5] + 2) = (uint16_t)ARG(0);
            f_08821368(c);
            ARG(0) = (uint32_t)S16(((c->r[2] & 3) + c->r[19]) * 2 + c->r[17]);
            c->r[5] = c->r[21] + 0x64;
            *H(c->r[5] + 2) = (uint16_t)ARG(0);
        }
        c->r[22] -= 1;
        c->r[19] -= 4;
    } while ((int32_t)c->r[22] >= 0);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* (object): by its +5 step through the jump table at 0x08A01790: 0x088215C4; the rise (0x08971D6C, the
 * next step once it is coming down within 113 of the floor +132), 0x088219B0 and 0x088215C4; the +82 count
 * (0x08971D6C, the next step at 0 and 0x088215C4 on odd counts); or the end (+4 on, the owner's (+88) +228
 * cleared when it is this one). */
SFA_FUNC(08971AD4, rise_count_end_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = ARG(0) < 7u;
    c->r[5] = *W(c->r[16] + 88);
    if (c->r[6] != 0) {
        c->r[1] = *W(0x08A01790u + (ARG(0) << 2));
        switch (c->r[1]) {
        case 0x08971B0Cu:
            ARG(0) = c->r[16]; f_088215C4(c);
            break;
        case 0x08971B14u:
        case 0x08971B64u:
            break;
        case 0x08971B1Cu:
            ARG(0) = c->r[16]; f_08971D6C(c);
            if ((int32_t)*W(c->r[16] + 100) < 0
                && (int32_t)((uint32_t)S16(c->r[16] + 22) - (uint32_t)S16(c->r[16] + 132)) < 113)
                *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
            ARG(0) = c->r[16]; f_088219B0(c);
            ARG(0) = c->r[16]; f_088215C4(c);
            break;
        case 0x08971B6Cu:
            ARG(0) = c->r[16]; f_08971D6C(c);
            ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            if ((int16_t)ARG(0) != 0) {
                if (S16(c->r[16] + 82) & 1) { ARG(0) = c->r[16]; f_088215C4(c); }
            } else {
                *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
            }
            break;
        case 0x08971BBCu:
            *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
            if (*W(c->r[5] + 228) == c->r[16]) *W(c->r[5] + 228) = 0;
            break;
        default:
            rt_bad_jump(c, c->r[1], 0x08971B04u);
            return;
        }
    }
    frame_s0_out_tails473(c);
}

/* (object, its +88 the owner): moves (+16 by +96, +20 by +100, +100 by +108); at or under the owner's
 * floor (+132) the next step at +5 on the floor, 0x0882196C with the second word of 0x08A92E1C and,
 * without +139 and outside modes 0xD and 0x13 of 0x08E75910's +114, a 0x12 object (0x08822F54) linked
 * both ways (+88, +92, +96 the owner's +0x33C, +86, +164; the object's +40); then 0x088219B0 and
 * 0x08821424. */
SFA_FUNC(0898873C, fall_and_spawn_12) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    *W(ARG(0) + 16) += *W(ARG(0) + 96);
    c->r[6] = *W(ARG(0) + 100);
    *W(ARG(0) + 20) += c->r[6];
    *W(ARG(0) + 100) = c->r[6] + *W(ARG(0) + 108);
    c->r[5] = (uint32_t)S16(c->r[17] + 132);
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    if (!((int32_t)c->r[5] < (int32_t)c->r[6])) {
        *B(c->r[16] + 5) = (uint8_t)(*B(c->r[16] + 5) + 1);
        ARG(0) = (uint32_t)S16(c->r[17] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        c->r[5] = *W(0x08A92E1Cu + 4);
        ARG(0) = c->r[16]; f_0882196C(c);
        if (S8(c->r[16] + 139) == 0) {
            ARG(0) = (uint32_t)S8(0x08E75910u + 114);
            if (ARG(0) != 0xD && ARG(0) != 0x13) {
                ARG(0) = 0x12; c->r[5] = 0;
                f_08822F54(c);
                ARG(0) = c->r[2];
                if (ARG(0) != 0) {
                    *B(ARG(0) + 1) = 0;
                    *W(ARG(0) + 88) = c->r[16];
                    *W(ARG(0) + 92) = *W(c->r[16] + 88);
                    *W(ARG(0) + 96) = c->r[17] + 0x33C;
                    c->r[5] = *H(c->r[16] + 86);
                    *W(c->r[16] + 40) = ARG(0);
                    *H(ARG(0) + 86) = (uint16_t)c->r[5];
                    *W(ARG(0) + 164) = *W(c->r[16] + 164);
                }
            }
        }
    }
    ARG(0) = c->r[16]; f_088219B0(c);
    ARG(0) = c->r[16]; f_08821424(c);
    tail_s0_s1_tails473(c);
}

/* (object): set up on the first visit (+4: shown, look 7 at (0xC0, 0x38), +86 0x19, +148 3, +84 from
 * +312 of 0x09358BE0, then 0x0880AEA8 for 0x08AB6978); afterwards the three texts 0x08A018A0,
 * 0x08A018B8 and 0x08A018C8 by 0x0880A6CC and 0x088215C4 (s0 and ra kept at +32, 0x30 frame). */
SFA_FUNC(089D948C, title_texts_step) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4);
    *W(c->r[29] + 36) = c->r[31];
    if (ARG(0) == 0) {
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 1) = 1;
        *B(c->r[16] + 9) = 0;
        *H(c->r[16] + 24) = 7;
        *B(c->r[16] + 14) = 0;
        *B(c->r[16] + 11) = 0;
        *H(c->r[16] + 18) = 0xC0;
        *H(c->r[16] + 22) = 0x38;
        *B(c->r[16] + 12) = 1;
        *B(c->r[16] + 13) = 0;
        *H(c->r[16] + 86) = 0x19;
        *W(c->r[16] + 148) = 3;
        *H(c->r[16] + 84) = (uint16_t)*W(0x09358BE0u + 312);
        ARG(0) = 0; c->r[5] = 0x08AB6978u; c->r[6] = 0; c->r[7] = 0; c->r[8] = 1;
        f_0880AEA8(c);
    } else {
        ARG(0) = 0x08A018A0u; c->r[5] = 2; c->r[6] = 0x18; c->r[7] = 0x30; c->r[8] = 3;
        f_0880A6CC(c);
        ARG(0) = 0x08A018B8u; c->r[5] = 3; c->r[6] = 0x7C; c->r[7] = 0x8A; c->r[8] = 3;
        f_0880A6CC(c);
        ARG(0) = 0x08A018C8u; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xD0; c->r[8] = 4;
        f_0880A6CC(c);
        ARG(0) = c->r[16]; f_088215C4(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (object): by its +6 phase, each start set by 0x0882196C from the words of 0x08A8E920: 0 starts +196;
 * 1 waits for +75 bit 0x80, then 120 at +82 and +208; 2 runs +82 down, then +200; 3 waits for bit 0x80
 * again, then back to phase 0 and +5 with 300 at +82 and +192; while waiting 0x088219B0. */
SFA_FUNC(08979670, four_phase_anim) {
    const uint32_t t = 0x08A8E920u;
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 6);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 1;
    if (ARG(1) == 0) {
        *B(ARG(0) + 6) = 1;
        ARG(1) = *W(t + 196);
        f_0882196C(c);
    } else if (ARG(1) == 1) {
        ARG(2) = (uint32_t)S8(ARG(0) + 75) & 0x80;
        ARG(1) = 2;
        if (ARG(2) != 0) {
            *B(ARG(0) + 6) = 2;
            ARG(2) = 0x78;
            *H(ARG(0) + 82) = 0x78;
            ARG(1) = *W(t + 208);
            f_0882196C(c);
        } else {
            f_088219B0(c);
        }
    } else if (ARG(1) == 2) {
        ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
        *H(ARG(0) + 82) = (uint16_t)ARG(2);
        ARG(1) = 3;
        if ((int16_t)ARG(2) == 0) {
            *B(ARG(0) + 6) = 3;
            ARG(1) = *W(t + 200);
            f_0882196C(c);
        } else {
            f_088219B0(c);
        }
    } else {
        ARG(2) = 2;
        ARG(1) = (uint32_t)S8(ARG(0) + 75) & 0x80;
        if (ARG(1) != 0) {
            *B(ARG(0) + 6) = 0;
            *B(ARG(0) + 5) = 0;
            *H(ARG(0) + 82) = 0x12C;
            ARG(1) = *W(t + 192);
            f_0882196C(c);
        } else {
            f_088219B0(c);
        }
    }
    frame_out_tails473(c);
}



void f_08821330(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08822F54(Cpu *c);
void f_08837098(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0887C408(Cpu *c);
void f_0893B604(Cpu *c);
void f_089C47B0(Cpu *c);

static void frame_out_tails474(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails474(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails474(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* A speed push: +add on top of v the way it runs (the facing +11 when it is still). */
static uint32_t push_along(Cpu *c, uint32_t v, uint32_t add) {
    if (v == 0) return *B(c->r[16] + 11) != 0 ? v + add : v - add;
    return (int32_t)v >= 0 ? v + add : v - add;
}

/* Two copies: (fighter): the next step at +7, +824 clear, +262 set, 0x0887C408 (+337, 0x209; +824 set first when
 * coming down from 48 or more up), 0x0886CA2C (6), 0x08837098, the +194 pair of the given table (push into +96,
 * halved first with +78 negative; +108), +820 2 and step 0xD. */
static void knockback_step_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[16] + 824) = 0;
    ARG(1) = 1;
    ARG(2) = *W(c->r[16] + 100);
    *B(c->r[16] + 262) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    if ((int32_t)ARG(2) >= 0) {
        ARG(1) = ARG(0); ARG(0) = c->r[16]; ARG(2) = 0x209;
        c->r[31] = b[0]; f_0887C408(c);
    } else {
        if (!((int32_t)((uint32_t)S16(c->r[16] + 22) - (uint32_t)S16(c->r[16] + 132)) < 48))
            *W(c->r[16] + 824) = ARG(1);
        ARG(1) = ARG(0); ARG(0) = c->r[16]; ARG(2) = 0x209;
        c->r[31] = b[1]; f_0887C408(c);
    }
    ARG(0) = c->r[16]; ARG(1) = 6;
    c->r[31] = b[2]; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_08837098(c);
    ARG(0) = ((uint32_t)S8(c->r[16] + 194) << 3) + table;
    ARG(1) = *W(ARG(0));
    *W(c->r[16] + 108) = *W(ARG(0) + 4);
    ARG(0) = *W(c->r[16] + 96);
    if (S8(c->r[16] + 78) < 0) { ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1); *W(c->r[16] + 96) = ARG(0); }
    *W(c->r[16] + 96) = push_along(c, ARG(0), ARG(1));
    *W(c->r[16] + 820) = 2;
    ARG(0) = c->r[16]; ARG(1) = 0xD;
    c->r[31] = b[4]; f_088616EC(c);
    frame_s0_out_tails474(c);
}

/* Two 0x20 objects for a pair spark: copied from the fighter (+14, +12, +13, +38, facing, +78 0x30, +88
 * the fighter, +86 from +337, +164) with its speeds; kept at the fighter's slot. */
static void pair_spark_child(Cpu *c, uint32_t o, uint32_t slot, uint32_t vx, uint32_t vz) {
    *B(o + 14) = *B(c->r[16] + 14);
    *B(o + 12) = (uint8_t)S8(c->r[16] + 12);
    *B(o + 13) = *B(c->r[16] + 13);
    *H(o + 38) = (uint16_t)S16(c->r[16] + 38);
    *B(o + 78) = (uint8_t)c->r[17];
    *B(o + 11) = *B(c->r[16] + 11);
    *W(o + 88) = c->r[16];
    *W(c->r[16] + slot) = o;
    *W(o + 96) = vx;
    *W(o + 104) = vz;
    *H(o + 86) = (uint16_t)S8(c->r[16] + 337);
    *W(o + 164) = *W(c->r[16] + 164);
}

/* One of the pair of 0x16 objects: on the owner's floor with its look and layer, linked to the other. */
static void twin_16_setup(Cpu *c, uint32_t o, uint32_t other, uint32_t air) {
    *B(o + 3) = (uint8_t)S8(c->r[16] + 338);
    *B(o + 73) = (uint8_t)air;
    *W(o + 88) = c->r[16];
    *W(o + 92) = other;
    *B(o + 12) = (uint8_t)S8(c->r[16] + 12);
    *B(o + 13) = *B(c->r[16] + 13);
    *B(o + 14) = *B(c->r[16] + 14);
    *B(o + 72) = 1;
    *H(o + 24) = *H(c->r[16] + 24);
    *H(o + 38) = (uint16_t)S16(c->r[16] + 38);
    *B(o + 15) = *B(c->r[16] + 15);
    *H(o + 22) = (uint16_t)S16(c->r[16] + 132);
}

/* (object, its +88 the partner): the next step at +4, +86/+164/+148 from the partner, shown (+9 2) 16
 * higher; placed 0x1E0 behind (or 0x60 ahead, facing right, when the partner faces left) the
 * 0x08821330 fighter, the partner 34 further in and 0x39 lower; +96 0x40000, 30 at +82, 0x0882196C with
 * +76 of 0x08A8E920 and 0x08821424. */
SFA_FUNC(0897986C, place_pair_by_fighter) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *H(c->r[16] + 86) = *H(c->r[17] + 86);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    *W(c->r[16] + 148) = *W(c->r[17] + 148);
    c->r[6] = 2;
    *B(c->r[16] + 9) = 2;
    *H(c->r[16] + 22) = (uint16_t)(c->r[5] - 16);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_08821330(c);
    if (*B(c->r[17] + 11) != 0) {
        *B(c->r[16] + 11) = 0;
        c->r[6] = 0x1E0; c->r[5] = 0xFFFFFFDEu;
    } else {
        *B(c->r[16] + 11) = 1;
        c->r[6] = 0xFFFFFFA0u; c->r[5] = 0x22;
    }
    *H(c->r[16] + 18) = (uint16_t)S16(c->r[2] + 18);
    *H(c->r[16] + 18) = (uint16_t)(S16(c->r[16] + 18) + c->r[6]);
    *H(c->r[17] + 18) = (uint16_t)S16(c->r[16] + 18);
    *H(c->r[17] + 18) = (uint16_t)(S16(c->r[17] + 18) + c->r[5]);
    *H(c->r[17] + 22) = (uint16_t)S16(c->r[16] + 22);
    *H(c->r[17] + 22) = (uint16_t)(S16(c->r[17] + 22) + 0x39);
    c->r[5] = 0x40000;
    *W(c->r[16] + 96) = c->r[5];
    *H(c->r[16] + 82) = 0x1E;
    c->r[5] = *W(0x08A8E920u + 76);
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = c->r[16]; f_08821424(c);
    tail_s0_s1_tails474(c);
}

/* (owner, x, y, look): three 0x50 objects of kind 0x17 (+78 2, 1, 0) copied from the owner (+14, +24,
 * +148, +86 5, +12 1, +13 the look & 31, +88 the owner) with offsets (+112, +114) of x and y; r2 is 1,
 * or 0 when one could not be made (s0..s6 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089D903C, spawn_three_17) {
    c->r[29] -= 0x30;
    for (int k = 0; k < 7; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 44) = c->r[31];
    c->r[22] = (uint32_t)(int32_t)(int16_t)c->r[5];
    c->r[21] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[17] = c->r[7] & 0x1F;
    c->r[20] = 2;
    c->r[19] = 5;
    c->r[18] = 1;
    c->r[16] = ARG(0);
    c->r[2] = 1;
    do {
        ARG(0) = 0x50; c->r[5] = 0x17;
        f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) == 0) { c->r[2] = 0; break; }
        *B(ARG(0) + 9) = 0;
        *B(ARG(0) + 73) = 0;
        *B(ARG(0) + 78) = (uint8_t)c->r[20];
        *B(ARG(0) + 14) = *B(c->r[16] + 14);
        c->r[5] = *H(c->r[16] + 24);
        *H(ARG(0) + 86) = (uint16_t)c->r[19];
        *H(ARG(0) + 24) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 148);
        *B(ARG(0) + 12) = (uint8_t)c->r[18];
        *W(ARG(0) + 148) = c->r[5];
        *B(ARG(0) + 13) = (uint8_t)c->r[17];
        *W(ARG(0) + 88) = c->r[16];
        *H(ARG(0) + 112) = (uint16_t)c->r[22];
        *H(ARG(0) + 114) = (uint16_t)c->r[21];
        c->r[20] -= 1;
        c->r[2] = c->r[18];
    } while ((int32_t)c->r[20] >= 0);
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (object, its +88 the owner): the next step at +4, copied from the owner (facing xor, +14, +38, +12,
 * +13, +24, floor +132, +337 into +121, x), high up (+20 0x1000000) falling (+108 -0x5800); its +3 look
 * picks +82, the x offset (flipped with +337) and the floor offset from the halves at 0x08A5B0E8,
 * 0x08A5B0F8 and 0x08A5B108; then 0x0882196C with +12 of 0x08A58688. */
SFA_FUNC(089136C4, drop_from_owner) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 4) = (uint8_t)(*B(ARG(0) + 4) + 1);
    ARG(3) = *W(ARG(0) + 88);
    *B(ARG(0) + 11) = (uint8_t)(*B(ARG(0) + 11) ^ *B(ARG(3) + 11));
    *B(ARG(0) + 14) = *B(ARG(3) + 14);
    *H(ARG(0) + 38) = (uint16_t)S16(ARG(3) + 38);
    *B(ARG(0) + 12) = (uint8_t)S8(ARG(3) + 12);
    *B(ARG(0) + 13) = *B(ARG(3) + 13);
    *H(ARG(0) + 24) = *H(ARG(3) + 24);
    *H(ARG(0) + 132) = (uint16_t)S16(ARG(3) + 132);
    *B(ARG(0) + 121) = (uint8_t)S8(ARG(3) + 337);
    c->r[8] = *B(ARG(0) + 3);
    *W(ARG(0) + 16) = *W(ARG(3) + 16);
    *W(ARG(0) + 20) = 0x1000000;
    *W(ARG(0) + 100) = 0;
    *W(ARG(0) + 108) = 0xFFFFA800u;
    ARG(2) = c->r[8] + c->r[8];
    *H(ARG(0) + 82) = (uint16_t)S16(ARG(2) + 0x08A5B0E8u);
    ARG(1) = (uint32_t)S16(ARG(2) + 0x08A5B0F8u);
    ARG(3) = (uint32_t)S8(ARG(3) + 337);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(3) != 0) ARG(1) = (uint32_t)(int32_t)(int16_t)~ARG(1);
    *H(ARG(0) + 18) = (uint16_t)(S16(ARG(0) + 18) + ARG(1));
    ARG(3) = (uint32_t)S16(ARG(0) + 132);
    ARG(1) = ARG(3) + (uint32_t)S16(ARG(2) + 0x08A5B108u);
    *H(ARG(0) + 132) = (uint16_t)ARG(1);
    ARG(2) = 0x08A60000u;
    c->r[8] = 0x08A60000u;
    ARG(1) = *W(0x08A58688u + 12);
    f_0882196C(c);
    frame_out_tails474(c);
}

/* (fighter): the knockback with its pairs at 0x08A8A928. */
SFA_FUNC(08963FE8, knockback_step_a928) {
    static const uint32_t b[5] = { 0x0896402Cu, 0x0896405Cu, 0x08964068u, 0x08964070u, 0x089640F0u };
    knockback_step_at(c, 0x08A8A928u, b);
}

/* (object, +88 the owner, +92 the partner): on the first visit (+5) 120 at +82, placed 0x60 behind (or
 * 0x240 ahead) of the 0x08821330 fighter running at 0x50000 the owner's way, facing back, and
 * 0x0882196C with +192 of 0x08A8E920; then it runs (+16 by +96, 0x088219B0) until +82 is out, when it and
 * its partner move on (+4 on, +5 clear). */
SFA_FUNC(08979290, run_across_pair) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        *B(c->r[16] + 5) = 1;
        *H(c->r[16] + 82) = 0x78;
        ARG(0) = c->r[16]; f_08821330(c);
        *H(c->r[16] + 18) = (uint16_t)S16(c->r[2] + 18);
        c->r[5] = *B(c->r[17] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x60);
            *W(c->r[16] + 96) = 0x50000;
        } else {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x240);
            *W(c->r[16] + 96) = 0xFFFB0000u;
        }
        c->r[17] = *B(c->r[17] + 11) ^ 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[17];
        c->r[5] = *W(0x08A8E920u + 192);
        ARG(0) = c->r[16]; f_0882196C(c);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if ((int16_t)ARG(0) == 0) {
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
            *B(c->r[5] + 5) = 0;
            *B(c->r[5] + 4) = (uint8_t)(*B(c->r[5] + 4) + 1);
        }
        c->r[5] = *W(c->r[16] + 16) + *W(c->r[16] + 96);
        *W(c->r[16] + 16) = c->r[5];
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    tail_s0_s1_tails474(c);
}

/* (fighter): at a +77 of 1 (cleared) the next step at +7 and a 0x3B object of kind 6 (shown, +88 the
 * fighter, its facing, 0x33 in front and 0x3B over the floor, +86 from +337, +164) kept at +96, then a
 * 0x08822D2C child of kind 0x1F set up by 0x0893B604 (+255 and +347 clear, +346 from +78, +112 0xFFF,
 * +96 the object) and linked (+228, +536 on); then 0x08861848. */
SFA_FUNC(08937F24, spawn_3b_and_child) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 1;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = 0x3B; c->r[5] = 6;
        f_08822EAC(c);
        ARG(0) = c->r[2];
        c->r[5] = 1;
        if (ARG(0) != 0) {
            *B(ARG(0) + 9) = 1;
            *W(ARG(0) + 88) = c->r[16];
            *B(ARG(0) + 11) = *B(c->r[16] + 11);
            c->r[17] = (uint32_t)S16(c->r[16] + 18);
            *H(ARG(0) + 18) = (uint16_t)(c->r[17] + (*B(c->r[16] + 11) != 0 ? 0x33 : 0xFFFFFFCDu));
            c->r[17] = (uint32_t)S16(c->r[16] + 132) + 0x3B;
            c->r[5] = ARG(0);
            *H(c->r[5] + 22) = (uint16_t)c->r[17];
            *H(c->r[5] + 86) = (uint16_t)S8(c->r[16] + 337);
            *W(c->r[5] + 164) = *W(c->r[16] + 164);
            *W(c->r[16] + 96) = c->r[5];
            ARG(0) = c->r[16]; c->r[5] = 0x1F; c->r[6] = 0;
            f_08822D2C(c);
            c->r[17] = c->r[2];
            if (c->r[17] != 0) {
                ARG(0) = c->r[17]; c->r[5] = c->r[16];
                f_0893B604(c);
                *B(c->r[17] + 255) = 0;
                *B(c->r[17] + 346) = (uint8_t)S8(c->r[16] + 78);
                *B(c->r[17] + 347) = 0;
                *H(c->r[17] + 112) = 0xFFF;
                *W(c->r[17] + 96) = *W(c->r[16] + 96);
                *W(c->r[16] + 228) = c->r[17];
                *B(c->r[16] + 536) = (uint8_t)(*B(c->r[16] + 536) + 1);
            }
        }
    }
    ARG(0) = c->r[16]; f_08861848(c);
    tail_s0_s1_tails474(c);
}

/* (fighter, +92 the owner): three 0x08822EAC objects of kind 9 (2) for the owner (+14, +82 from its
 * +338, +88 the owner, +78 0x10 / 0x24 / 0x34, +73 2 / 1 / 2); once the third is made the owner's +702
 * and +703 are set and 0x0887C408 (+337, 0x2D). */
SFA_FUNC(08978BEC, spawn_three_9) {
    static const uint32_t ra[3] = { 0x08978C10u, 0x08978C54u, 0x08978C98u };
    static const uint8_t look[3] = { 0x10, 0x24, 0x34 }, air[3] = { 2, 1, 2 };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    *W(c->r[29] + 24) = c->r[31];
    for (int k = 0; k < 3; k++) {
        ARG(0) = 9; c->r[5] = 2;
        c->r[31] = ra[k]; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            *B(ARG(0) + 14) = *B(c->r[17] + 14);
            c->r[6] = look[k];
            *H(ARG(0) + 82) = (uint16_t)S8(c->r[17] + 338);
            *W(ARG(0) + 88) = c->r[17];
            c->r[5] = air[k];
            *B(ARG(0) + 78) = look[k];
            *B(ARG(0) + 73) = air[k];
            if (k == 2) {
                *B(c->r[17] + 703) = 1;
                *B(c->r[17] + 702) = 1;
                c->r[5] = (uint32_t)S8(c->r[16] + 337);
                ARG(0) = c->r[16]; c->r[6] = 0x2D;
                f_0887C408(c);
            }
        }
    }
    tail_s0_s1_tails474(c);
}

/* (fighter): 0x08861848 until +75 goes negative; then 0x0886A6D4 with 0x58 (0x59 with +193): when it
 * fails the next step and 0x28; otherwise the facing set (away from the layer 0x092E88A0 past 0xC0 with
 * +373, else from the +362 pad bit 1) and step 6 with 0, or with +193 step 3 with 180 at +240, +82 clear
 * and 3. */
SFA_FUNC(088FF72C, start_turn_58) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        f_08861848(c);
        frame_s0_out_tails474(c);
        return;
    }
    c->r[5] = S8(c->r[16] + 193) != 0 ? 0x59 : 0x58;
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x28;
        f_088616EC(c);
        frame_s0_out_tails474(c);
        return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        ARG(0) = ((uint32_t)S16(0x092E88A0u + 18) + 0xC0) & 0xFFFF;
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        *B(c->r[16] + 11) = (int32_t)ARG(0) < (int32_t)c->r[5] ? 0 : 1;
    } else {
        ARG(0) = *H(c->r[16] + 362);
        if (ARG(0) & 3) *B(c->r[16] + 11) = (ARG(0) & 1) ? 1 : 0;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    if (c->r[5] != 0) {
        *B(c->r[16] + 7) = 3;
        *H(c->r[16] + 240) = 0xB4;
        *H(c->r[16] + 82) = 0;
        c->r[5] = 3;
    } else {
        *B(c->r[16] + 7) = 6;
        c->r[5] = 0;
    }
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails474(c);
}

/* (fighter): two 0x20 sparks (0x08822F54 kinds 0 and 1), kept at +48 and +52, one running out each way
 * (+96 0x50000 / -0x50000, +104 -0x5000 / 0x5000). */
SFA_FUNC(0891D7C4, spawn_pair_sparks) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = 0x20; c->r[5] = 0;
    f_08822F54(c);
    ARG(0) = c->r[2];
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        c->r[17] = 0x30;
        pair_spark_child(c, c->r[5], 48, 0x50000, 0xFFFFB000u);
        ARG(0) = 0x20; c->r[5] = 1;
        f_08822F54(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            pair_spark_child(c, ARG(0), 52, 0xFFFB0000u, 0x5000);
            c->r[5] = *W(c->r[16] + 164);
            c->r[6] = 0x5000;
        }
    }
    tail_s0_s1_tails474(c);
}

/* (object, its +88 the owner): the next step at +4, shown, 0x089C47B0 (6), copied from the owner
 * (+24, +140 + 1, +13, +12, facing, place) and thrown 0x68 back (+96 0x40000 the facing way) from 0xD0
 * up falling at -0x80000, +86 from the owner's +337, +164 and +171 set. */
SFA_FUNC(089C3E24, throw_back_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 1) = 1;
    c->r[5] = 6;
    *B(c->r[16] + 78) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; f_089C47B0(c);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    *B(c->r[16] + 140) = (uint8_t)((uint32_t)S8(c->r[17] + 140) + 1);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 12) = (uint8_t)S8(c->r[17] + 12);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *W(c->r[16] + 16) = *W(c->r[17] + 16);
    *W(c->r[16] + 20) = *W(c->r[17] + 20);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (*B(c->r[17] + 11) == 0) {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x68);
        *W(c->r[16] + 96) = 0xFFFC0000u;
    } else {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x68);
        *W(c->r[16] + 96) = 0x40000;
    }
    *W(c->r[16] + 104) = 0;
    *H(c->r[16] + 22) = (uint16_t)(S16(c->r[16] + 22) + 0xD0);
    *W(c->r[16] + 100) = 0xFFF80000u;
    *W(c->r[16] + 108) = 0;
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[17] + 337);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    c->r[5] = 1;
    *B(c->r[16] + 171) = 1;
    tail_s0_s1_tails474(c);
}

/* (owner, look): with +30451 of 0x09510000 at 2 or more a linked pair of 0x16 objects (+73 3 and 4, the
 * first with +78 the look) set up on the owner (s0..s2 and ra kept at +16). */
SFA_FUNC(08978AD8, spawn_twin_16) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = (uint32_t)(int32_t)(int8_t)c->r[5];
    c->r[5] = (uint32_t)S8(0x09510000u + 30451);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    if (!((int32_t)c->r[5] < 2)) {
        ARG(0) = 0x16; c->r[5] = 0;
        f_08822EAC(c);
        c->r[18] = c->r[2];
        ARG(0) = 0x16; c->r[5] = 0;
        f_08822EAC(c);
        twin_16_setup(c, c->r[18], c->r[2], 3);
        *B(c->r[18] + 78) = (uint8_t)c->r[17];
        twin_16_setup(c, c->r[2], c->r[18], 4);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 1; c->r[6] = 4;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (object, count): until the count's +2 reaches its +119 the next step at +4; then once (+5, with
 * +30451 of 0x09510000 at 6 or more) six 0x4D objects of kind 1 placed by the pairs of 0x08AB6C68 (+88
 * the object, +116 0x78, +12 -1, its +13, +119, +86 and +148) (s0..s5 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089DB2F4, spawn_six_4d) {
    c->r[29] -= 0x30;
    c->r[6] = (uint32_t)(int32_t)(int16_t)(*B(ARG(0) + 119) & 0xFF);
    c->r[5] = (int32_t)(uint32_t)S16(c->r[5] + 2) < (int32_t)c->r[6];
    for (int k = 0; k < 6; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    } else {
        c->r[21] = *B(c->r[16] + 5);
        if (c->r[21] == 0 && !((int32_t)S8(0x09510000u + 30451) < 6)) {
            c->r[19] = 0x08AB6C68u;
            *B(c->r[16] + 5) = (uint8_t)(c->r[21] + 1);
            c->r[21] = 5;
            c->r[20] = 0;
            c->r[18] = 0x78;
            c->r[17] = 0xFFFFFFFFu;
            do {
                ARG(0) = 0x4D; c->r[5] = 1;
                f_08822EAC(c);
                ARG(0) = c->r[2];
                c->r[5] = c->r[20] + c->r[20];
                if (ARG(0) == 0) break;
                c->r[5] += c->r[19];
                *H(ARG(0) + 18) = (uint16_t)S16(c->r[5]);
                c->r[5] = (uint32_t)S16(c->r[5] + 2);
                *W(ARG(0) + 88) = c->r[16];
                *H(ARG(0) + 22) = (uint16_t)c->r[5];
                *B(ARG(0) + 116) = (uint8_t)c->r[18];
                *B(ARG(0) + 12) = (uint8_t)c->r[17];
                *B(ARG(0) + 13) = *B(c->r[16] + 13);
                *B(ARG(0) + 119) = *B(c->r[16] + 119);
                *H(ARG(0) + 86) = *H(c->r[16] + 86);
                c->r[5] = *W(c->r[16] + 148);
                *W(ARG(0) + 148) = c->r[5];
                c->r[20] = (uint32_t)(int32_t)(int16_t)(c->r[20] + 2);
                c->r[21] = (uint32_t)(int32_t)(int16_t)(c->r[21] - 1);
            } while ((int32_t)c->r[21] >= 0);
        }
    }
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08821A64(Cpu *c);
void f_08821AA8(Cpu *c);
void f_08822D2C(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0882324C(Cpu *c);
void f_0886163C(Cpu *c);
void f_08861674(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_08863114(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886E294(Cpu *c);
void f_0887C408(Cpu *c);
void f_0889DB8C(Cpu *c);
void f_088D3B88(Cpu *c);
void f_088D3D94(Cpu *c);
void f_088D3E9C(Cpu *c);
void f_088F84BC(Cpu *c);
void f_08971DA8(Cpu *c);
void f_089C3B0C(Cpu *c);
void f_089C47B0(Cpu *c);

static void frame_out_tails475(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

static void frame_s0_out_tails475(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails475(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* Two copies: (fighter): faces +697, step 1, +235 set, 0x08863114; at +194 1 with pad +290 bit 2 a hop (step 2,
 * 0x0886CA2C (1), +96 0x36000 the facing way, +100 0x40000, +108 -0x6000, 0x1F); otherwise 0x0886CA2C
 * (+194) and 0x08861674 with +194 * 2 + 6, one on (with +373 or +386 not above 0) when the +194 half of
 * the table is under +508, else when +290 bit 1 is clear, and 0xA read as 0x22 for a negative +386. */
static void attack_or_hop_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    ARG(0) = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 235) = 1;
    *B(c->r[16] + 7) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_08863114(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    ARG(1) = ARG(0);
    if (ARG(0) == c->r[17] && (*H(c->r[16] + 290) & 2)) {
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; ARG(1) = 1;
        c->r[31] = b[1]; f_0886CA2C(c);
        ARG(0) = 0x36000;
        ARG(1) = *B(c->r[16] + 11);
        *W(c->r[16] + 96) = ARG(0);
        if (ARG(1) == 0) *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 100) = 0x40000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = c->r[16]; ARG(1) = 0x1F;
        c->r[31] = b[2]; f_08861674(c);
        tail_s0_s1_tails475(c);
        return;
    }
    ARG(1) = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = b[3]; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    ARG(3) = (uint32_t)S8(c->r[16] + 373);
    ARG(2) = (ARG(0) << 1) + 6;
    ARG(1) = (uint32_t)S8(c->r[16] + 386);
    if (ARG(3) != 0 || !((int32_t)ARG(1) > 0)) {
        ARG(3) = table;
        ARG(0) = (int32_t)(uint32_t)S16(ARG(0) + ARG(0) + ARG(3)) < (int32_t)(uint32_t)S16(c->r[16] + 508);
        if (ARG(0) != 0) ARG(2) += 1;
    } else {
        ARG(0) = *H(c->r[16] + 290) & 1;
        if (ARG(0) == 0) ARG(2) += 1;
    }
    if ((int32_t)ARG(1) < 0) {
        ARG(0) = 0xA;
        if (ARG(2) == ARG(0)) ARG(2) = 0x22;
    }
    ARG(1) = ARG(2) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = b[4]; f_08861674(c);
    tail_s0_s1_tails475(c);
}

/* A 0x08822D2C child of kind 2 (1) set up by 0x088F84BC with +346 3 on, the floor from the fighter, +260
 * and +312 8, +311 2. */
static uint32_t spawn_child_2b(Cpu *c, uint32_t ra_spawn, uint32_t ra_setup) {
    ARG(0) = c->r[16]; ARG(1) = 2; ARG(2) = 1;
    c->r[31] = ra_spawn; f_08822D2C(c);
    ARG(0) = c->r[16];
    if (c->r[19] == 0) return 0;
    ARG(1) = c->r[19];
    c->r[31] = ra_setup; f_088F84BC(c);
    *B(c->r[19] + 346) = (uint8_t)((uint32_t)S8(c->r[19] + 346) + 3);
    *H(c->r[19] + 132) = (uint16_t)S16(c->r[16] + 132);
    return 1;
}

/* Two copies: (object, +88 the owner): unless paused (+37, +78 of 0x092E1228: 0x088215C4) it rides the
 * owner while the owner is in state 1/0/8 (else the next step at +4), its +0x52 count running down (its
 * end too): 0x088219B0, then placed at the owner plus the pair for +77 / 2 of the table (x turned, facing
 * from +76, flipped when the owner faces left) and 0x088215C4. */
static void ride_owner_at(Cpu *c, uint32_t table, const uint32_t *b) {
    c->r[29] -= 0x20;
    ARG(2) = (uint32_t)S8(0x092E1228u + 37);
    ARG(1) = (uint32_t)S8(0x092E1228u + 78);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = ARG(2) | ARG(1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = b[2]; f_088215C4(c);
        tail_s0_s1_tails475(c);
        return;
    }
    int ride = S8(c->r[17] + 76) >= 0 && *B(c->r[17] + 4) == 1 && *B(c->r[17] + 5) == 0 && *B(c->r[17] + 6) == 8;
    if (ride) {
        ARG(0) = c->r[16] + 0x52;
        ARG(1) = (uint32_t)S8(ARG(0)) - 1;
        *B(ARG(0)) = (uint8_t)ARG(1);
        ride = (int8_t)ARG(1) >= 0;
    }
    if (!ride) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        tail_s0_s1_tails475(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = b[0]; f_088219B0(c);
    ARG(0) = (uint32_t)(int32_t)(int8_t)((int32_t)S8(c->r[16] + 77) >> 1);
    ARG(3) = table;
    ARG(2) = *B(c->r[17] + 11);
    ARG(0) = ARG(0) + ARG(0) + ARG(3);
    ARG(1) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(2) != 0) {
        *B(c->r[16] + 11) = (uint8_t)(ARG(1) ^ 1);
        *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) - (uint32_t)S16(ARG(0)));
    } else {
        *B(c->r[16] + 11) = (uint8_t)ARG(1);
        *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) + (uint32_t)S16(ARG(0)));
    }
    *H(c->r[16] + 22) = (uint16_t)c->r[17];
    ARG(0) = c->r[16]; c->r[31] = b[1]; f_088215C4(c);
    tail_s0_s1_tails475(c);
}

/* (fighter): the +197 count on, +696 and +543 clear, airborne; with a pad direction (+362 & 3) step
 * 0x13 (+78 1) or, against the facing's mask of 0x08A927B4, 0x14 (+78 -1), else 0x12 (+78 0), by
 * 0x0886163C; then the four speeds from the +78 row of 0x08A92784. */
SFA_FUNC(0897F198, jump_by_direction) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (c->r[5] < 1u) & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        frame_s0_out_tails475(c);
        return;
    }
    c->r[6] = 1;
    *B(c->r[16] + 197) = (uint8_t)((uint32_t)S8(c->r[16] + 197) + 1);
    *B(c->r[16] + 696) = 0;
    *B(c->r[16] + 73) = 1;
    *B(c->r[16] + 543) = 0;
    ARG(0) = *H(c->r[16] + 362);
    c->r[5] = 0x12;
    c->r[7] = ARG(0) & 3;
    *B(c->r[16] + 78) = 0;
    if (c->r[7] != 0) {
        c->r[7] = 0x08A927B4u;
        c->r[5] = *H(*B(c->r[16] + 11) * 2 + c->r[7]);
        ARG(0) &= c->r[5];
        if (ARG(0) != 0) { ARG(0) = 0xFFFFFFFFu; c->r[5] = 0x14; *B(c->r[16] + 78) = 0xFF; }
        else { ARG(0) = 0xFFFFFFFFu; c->r[5] = 0x13; *B(c->r[16] + 78) = 1; }
    }
    ARG(0) = c->r[16]; f_0886163C(c);
    ARG(0) = ((uint32_t)S8(c->r[16] + 78) + 1) << 2;
    c->r[7] = 0x08A92784u;
    for (int k = 0; k < 4; k++) *W(c->r[16] + 96 + 4 * k) = *W((((ARG(0) + k) & 0xFFFF) << 2) + c->r[7]);
    frame_s0_out_tails475(c);
}

/* (object, +88 the owner, its +92 the target): the next step at +4, facing xor the owner's, +14 and +38
 * from the owner, +12/+13/+24 from the target, +121 from +337; placed on the 0x08821330 fighter (0x180
 * further with +337) and the owner's floor plus its +3 look's offsets from 0x08A92B48 / 0x08A92B58 (x
 * flipped with +337); then 0x0882196C with +12 of 0x08A911AC. */
SFA_FUNC(089827E8, place_on_fighter_by_look) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    c->r[5] = *W(c->r[17] + 92);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ *B(c->r[17] + 11));
    *B(c->r[16] + 14) = *B(c->r[17] + 14);
    *H(c->r[16] + 38) = (uint16_t)S16(c->r[17] + 38);
    *B(c->r[16] + 12) = (uint8_t)S8(c->r[5] + 12);
    *B(c->r[16] + 13) = *B(c->r[5] + 13);
    *H(c->r[16] + 24) = *H(c->r[5] + 24);
    ARG(0) = c->r[17];
    c->r[5] = (uint32_t)S8(c->r[17] + 337);
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 121) = (uint8_t)c->r[5];
    f_08821330(c);
    *H(c->r[16] + 18) = (uint16_t)S16(c->r[2] + 18);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    if (S8(c->r[17] + 337) != 0) {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x180);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
    }
    *H(c->r[16] + 132) = (uint16_t)S16(c->r[17] + 132);
    *H(c->r[16] + 22) = (uint16_t)S16(c->r[17] + 132);
    c->r[6] = (uint32_t)*B(c->r[16] + 3) * 2;
    c->r[5] = (uint32_t)S16(c->r[6] + 0x08A92B58u) & 0xFFFF;
    c->r[6] = (uint32_t)S16(c->r[6] + 0x08A92B48u) & 0xFFFF;
    if (S8(c->r[17] + 337) != 0) c->r[6] = ~c->r[6] & 0xFFFF;
    *H(c->r[16] + 18) = (uint16_t)(ARG(0) + c->r[6]);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[16] + 22) + c->r[5]);
    c->r[5] = *W(0x08A911ACu + 12);
    ARG(0) = c->r[16]; f_0882196C(c);
    tail_s0_s1_tails475(c);
}

/* (fighter): the CPU's next move into +692: its +692 entry of 0x08AB1498, else a roll's remainder by 8
 * of 0x08AB1498 (or of 0x08AB14A0 without +5 of 0x092E1228); with +820 clear, move 2 is the next step
 * with +820 0x23 and 0x089C3B0C (1, 0), others 0x0886163C with the move + 0x23. */
SFA_FUNC(089BECB8, cpu_pick_move_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 692);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0x08AB1498u;
    if (ARG(0) != 0) {
        ARG(0) = *B(ARG(0) + c->r[17]);
        c->r[5] = *B(c->r[16] + 7) + 1;
    } else {
        int far = S8(0x092E1228u + 5) == 0;
        c->r[31] = far ? 0x089BED0Cu : 0x089BED50u; f_08821368(c);
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[2];
        ARG(0) = (int32_t)ARG(0) >= 0 ? ARG(0) & 7 : 0 - ((0 - ARG(0)) & 7);
        if (far) { c->r[17] = *B(ARG(0) + c->r[17] + 8); ARG(0) = c->r[17]; }
        else ARG(0) = *B(ARG(0) + c->r[17]);
    }
    *B(c->r[16] + 692) = (uint8_t)ARG(0);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[5] = 2;
    *W(c->r[16] + 820) = 0;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        *W(c->r[16] + 820) = 0x23;
        ARG(0) = c->r[16]; c->r[5] = 1; c->r[6] = 0;
        f_089C3B0C(c);
    } else {
        c->r[5] = ARG(0) + 0x23;
        ARG(0) = c->r[16]; f_0886163C(c);
    }
    tail_s0_s1_tails475(c);
}

/* (object, +88 the owner): the next step at +4, 0x08971DA8, shown; placed off the 0x08821330 fighter and
 * the owner's floor by the pair at +0x53 (12 on with the owner's +337) of its +0x52 row of 0x08A8E3BC
 * (x, then y 12 bytes on), +86 and +164 from the owner, then 0x0882196C with the 0x08A8C90C entry for
 * the +0x52 byte of 0x08A8E324 (s0..s4 and ra kept at +16, 0x30 frame). */
SFA_FUNC(08971068, place_by_row_3bc) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 32) = c->r[20];
    c->r[20] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = c->r[16]; f_08971DA8(c);
    *B(c->r[16] + 9) = 1;
    c->r[19] = c->r[16] + 0x52;
    c->r[18] = *W(((uint32_t)S8(c->r[19]) << 2) + 0x08A8E3BCu);
    c->r[17] = (uint32_t)S8(c->r[19] + 1);
    if (S8(c->r[20] + 337) != 0) c->r[17] += 0xC;
    ARG(0) = c->r[20]; f_08821330(c);
    ARG(0) = c->r[18] + c->r[17] + c->r[17];
    *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[2] + 18) + (uint32_t)S16(ARG(0)));
    *H(c->r[16] + 132) = (uint16_t)S16(c->r[20] + 132);
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[16] + 132) + (uint32_t)S16(ARG(0) + 12));
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[20] + 337);
    *W(c->r[16] + 164) = *W(c->r[20] + 164);
    c->r[5] = *W(((uint32_t)*B((uint32_t)S8(c->r[19]) + 0x08A8E324u) << 2) + 0x08A8C90Cu);
    ARG(0) = c->r[16]; f_0882196C(c);
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter, +92 the target): a +96 slide (bit 1 of +77 moves +16 by it, bit 2 slows it by +104 until
 * it turns, then stops); with +75 bit 0x80 it faces +697 and 0x0886469C; a +123 of 1 (cleared) on a
 * target on the ground and not marked (+112 bit 0x8000) is the next step, 0x0887C408 (+337, 0x209), +82
 * from 0x08A926B8 and step +194 + 0x22; otherwise 0x08861848. */
SFA_FUNC(0897DBE8, slide_then_grab) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 96);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 92);
    if (ARG(0) != 0) {
        c->r[6] = (uint32_t)S8(c->r[16] + 77);
        if (c->r[6] & 1) *W(c->r[16] + 16) += ARG(0);
        c->r[6] &= 2;
        if (c->r[6] != 0) {
            c->r[6] = *W(c->r[16] + 104);
            c->r[7] = 0x80000000u;
            ARG(0) += c->r[6];
            c->r[6] = ARG(0) ^ c->r[6];
            *W(c->r[16] + 96) = ARG(0);
            if ((c->r[6] & c->r[7]) == 0) {
                *W(c->r[16] + 96) = 0;
                *W(c->r[16] + 104) = 0;
            }
        }
    }
    if (S8(c->r[16] + 75) & 0x80) {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; f_0886469C(c);
        frame_s0_out_tails475(c);
        return;
    }
    c->r[6] = 1;
    uint32_t ra = 0;
    if ((uint32_t)S8(c->r[16] + 123) != c->r[6]) ra = 0x0897DC90u;
    else {
        *B(c->r[16] + 123) = 0;
        if (S8(c->r[5] + 73) != 0) ra = 0x0897DCACu;
        else if (S16(c->r[5] + 112) & 0x8000) ra = 0x0897DCC8u;
    }
    if (ra != 0) {
        ARG(0) = c->r[16]; c->r[31] = ra; f_08861848(c);
        frame_s0_out_tails475(c);
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    ARG(0) = c->r[16]; c->r[6] = 0x209;
    f_0887C408(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A926B8u;
    *H(c->r[16] + 82) = (uint16_t)S8(ARG(0) + c->r[5]);
    c->r[5] = (ARG(0) + 0x22) & 0xFFFF;
    ARG(0) = c->r[16]; f_088616EC(c);
    frame_s0_out_tails475(c);
}

/* (fighter): the same with its halves at 0x08AA2A14. */
SFA_FUNC(089AA090, attack_or_hop_2a14) {
    static const uint32_t b[5] = { 0x089AA0C0u, 0x089AA0F0u, 0x089AA12Cu, 0x089AA13Cu, 0x089AA1BCu };
    attack_or_hop_at(c, 0x08AA2A14u, b);
}

/* (object, +88 the owner and its +228 the fighter): on its first visit (+5) it follows the fighter
 * (place, facing) offset by the pair of 0x08AB17F0 for the fighter's +296 look (+10) and starts
 * 0x089C47B0 (8), once the fighter is in steps 0 or 1 (else it is hidden and moves on); afterwards
 * 0x088D3B88, hidden again and restarted when +75 goes negative. */
SFA_FUNC(089C460C, follow_fighter_look_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[7] = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(ARG(0) + 228);
    if (c->r[7] != 0) {
        ARG(0) = c->r[16]; f_088D3B88(c);
        if (S8(c->r[16] + 75) < 0) {
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 1) = 0;
        }
        frame_s0_out_tails475(c);
        return;
    }
    c->r[5] = (int32_t)*B(ARG(0) + 4) < 2;
    if (c->r[5] == 0) {
        *B(c->r[16] + 1) = 0;
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        frame_s0_out_tails475(c);
        return;
    }
    c->r[6] = (uint32_t)S8(*W(ARG(0) + 296) + 10);
    c->r[5] = c->r[7] + 1;
    if (c->r[6] == 0) { frame_s0_out_tails475(c); return; }
    *B(c->r[16] + 5) = (uint8_t)c->r[5];
    *B(c->r[16] + 1) = 1;
    *W(c->r[16] + 16) = *W(ARG(0) + 16);
    *W(c->r[16] + 20) = *W(ARG(0) + 20);
    *B(c->r[16] + 11) = *B(ARG(0) + 11);
    c->r[6] = (c->r[6] << 2) + 0x08AB17F0u;
    c->r[8] = *B(c->r[16] + 11);
    c->r[7] = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[6]);
    ARG(0) = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[16] + 18) = (uint16_t)(c->r[8] != 0 ? c->r[7] + c->r[5] : c->r[7] - c->r[5]);
    c->r[7] = ARG(0) + (uint32_t)S16(c->r[6] + 2);
    *H(c->r[16] + 22) = (uint16_t)c->r[7];
    ARG(0) = c->r[16]; c->r[5] = 8;
    f_089C47B0(c);
    frame_s0_out_tails475(c);
}

/* (fighter): 0x08861848; a negative +77 is step 3 in the air (+96/+100 from the +194 rows of
 * 0x08A45558 / 0x08A45564, +104 -0x8000, +108 -0x6000); a +77 of 2 (cleared) a slide (+96 0x80000,
 * +104 -0x8000); without +77 a +237 hit (cleared) sets +573 from 0x08A45570 (by the 0x0886E294 pick
 * with +81, else +194), and the slide runs (+16 by +96 the facing way, slowed by +104 until it stops);
 * +543 2 throughout. */
SFA_FUNC(088F4470, slide_by_77_c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[17] = 2;
    if ((int32_t)ARG(0) < 0) {
        *B(c->r[16] + 543) = 2;
        *B(c->r[16] + 7) = 3;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = (uint32_t)S8(c->r[16] + 194) << 2;
        *W(c->r[16] + 96) = *W(ARG(0) + 0x08A45558u);
        *W(c->r[16] + 100) = *W(ARG(0) + 0x08A45564u);
        tail_s0_s1_tails475(c);
        return;
    }
    if (ARG(0) == c->r[17]) {
        *B(c->r[16] + 77) = 0;
        *W(c->r[16] + 96) = 0x80000;
        *W(c->r[16] + 104) = 0xFFFF8000u;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
    }
    if (ARG(0) == 0) {
        if (S8(c->r[16] + 237) != 0) {
            *B(c->r[16] + 237) = 0;
            ARG(0) = c->r[16]; f_0886E294(c);
            c->r[5] = (uint32_t)S8(c->r[16] + 81);
            ARG(0) = c->r[5] != 0 ? c->r[2] : (uint32_t)S8(c->r[16] + 194);
            c->r[5] = 0x08A45570u;
            *B(c->r[16] + 573) = (uint8_t)S8(ARG(0) + c->r[5]);
        }
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] = *W(c->r[16] + 96);
        ARG(0) = *W(c->r[16] + 16);
        *W(c->r[16] + 16) = c->r[6] != 0 ? ARG(0) + c->r[5] : ARG(0) - c->r[5];
        ARG(0) = c->r[5] + *W(c->r[16] + 104);
        *W(c->r[16] + 96) = ARG(0);
        if ((int32_t)ARG(0) < 0) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
        }
    }
    *B(c->r[16] + 543) = 2;
    tail_s0_s1_tails475(c);
}

/* (spark, +88 the owner): first shown at the owner (place, layer) and started by 0x08821A64 with the
 * owner's +416 table entry for +78; then (unless +42 of 0x092E1228 ends it) it slides (+16 by +96,
 * slowed by +104 to a stop), blinking with +59 of 0x08E75910 + its +3, with 0x08821AA8; at the end it
 * clears the owner's +48 / +52 (by +3) if that is it and 0x0882324C. */
SFA_FUNC(0891D680, slide_spark_steps) {
    c->r[29] -= 0x20;
    ARG(1) = *B(ARG(0) + 4);
    *W(c->r[29] + 16) = c->r[31];
    ARG(2) = 1;
    if (ARG(1) == 0) {
        *B(ARG(0) + 4) = 1;
        ARG(1) = *W(ARG(0) + 88);
        *B(ARG(0) + 1) = 1;
        *H(ARG(0) + 18) = (uint16_t)S16(ARG(1) + 18);
        *H(ARG(0) + 22) = (uint16_t)S16(ARG(1) + 22);
        ARG(3) = (uint32_t)S8(ARG(0) + 78);
        *H(ARG(0) + 24) = *H(ARG(1) + 24);
        ARG(2) = ARG(3) << 2;
        ARG(1) = *W(*W(*W(ARG(1) + 416)) + ARG(2));
        f_08821A64(c);
    } else if (ARG(1) == ARG(2)) {
        ARG(2) = 2;
        if (S8(0x092E1228u + 42) != 0) {
            ARG(1) = 2;
            *B(ARG(0) + 4) = 2;
        } else {
            ARG(2) = *W(ARG(0) + 96);
            ARG(3) = *W(ARG(0) + 104);
            *W(ARG(0) + 16) += ARG(2);
            ARG(1) = ARG(2) + ARG(3);
            *W(ARG(0) + 96) = ARG(1);
            if (ARG(1) == 0) {
                *W(ARG(0) + 104) = 0;
                *W(ARG(0) + 96) = 0;
            }
            *B(ARG(0) + 1) = 1;
            ARG(2) = *B(ARG(0) + 3);
            ARG(1) = ((uint32_t)S8(0x08E75910u + 59) + ARG(2)) & 1;
            if (ARG(1) == 0) *B(ARG(0) + 1) = 0;
            f_08821AA8(c);
        }
    } else if (ARG(1) == 2) {
        ARG(2) = *B(ARG(0) + 3);
        ARG(1) = *W(ARG(0) + 88);
        uint32_t slot = ARG(2) != 0 ? 52 : 48;
        ARG(2) = *W(ARG(1) + slot);
        if (ARG(2) == ARG(0)) *W(ARG(1) + slot) = 0;
        f_0882324C(c);
    }
    frame_out_tails475(c);
}

/* (owner, row, look): a 0x4D object of kind 3 (+119 from the owner, +12 1, +13 the look & 31, +116 from
 * the row's +20) for the 32-byte row of +300 of 0x09358BE0, placed at the owner plus the row's offsets
 * (+2/+0) and random spreads (+6/+4, rolled by 0x08821368), facing back from the row's +11, +86 5,
 * +148 from the owner (s0..s3 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089D9864, spawn_4d_by_row) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[17] = c->r[5] & 0xFF;
    c->r[18] = c->r[6] & 0xFF;
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    ARG(0) = 0x4D; c->r[5] = 3;
    f_08822EAC(c);
    c->r[19] = c->r[2];
    if (c->r[19] != 0) {
        *B(c->r[19] + 119) = *B(c->r[16] + 119);
        c->r[5] = 1;
        *B(c->r[19] + 12) = 1;
        *B(c->r[19] + 13) = (uint8_t)(c->r[18] & 0x1F);
        c->r[18] = *W(0x09358BE0u + 300) + (c->r[17] << 5);
        ARG(0) = *B(c->r[18] + 20);
        *B(c->r[19] + 116) = (uint8_t)ARG(0);
        f_08821368(c);
        ARG(0) = (uint32_t)S16(c->r[18] + 6);
        c->r[6] = (uint32_t)S16(c->r[18] + 2);
        c->r[5] = c->r[2] & ARG(0);
        ARG(0) = c->r[5] - (uint32_t)((int32_t)ARG(0) >> 1) + c->r[6];
        c->r[17] = (uint32_t)(int32_t)(int16_t)ARG(0);
        f_08821368(c);
        ARG(0) = (uint32_t)S16(c->r[18] + 4);
        c->r[5] = (uint32_t)S16(c->r[18]);
        c->r[6] = c->r[2] & ARG(0);
        ARG(0) = c->r[6] - (uint32_t)((int32_t)ARG(0) >> 1);
        c->r[6] = *B(c->r[16] + 11);
        ARG(0) += c->r[5];
        c->r[5] = (uint32_t)(int32_t)(int16_t)ARG(0);
        *B(c->r[19] + 11) = (uint8_t)(c->r[6] & 1);
        c->r[6] = *B(c->r[19] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        *H(c->r[19] + 18) = (uint16_t)(c->r[6] != 0 ? ARG(0) - c->r[5] : ARG(0) + c->r[5]);
        c->r[17] = (uint32_t)S16(c->r[16] + 22) + c->r[17];
        *H(c->r[19] + 22) = (uint16_t)c->r[17];
        *B(c->r[19] + 11) = (uint8_t)(*B(c->r[18] + 11) ^ 1);
        c->r[5] = 5;
        *H(c->r[19] + 86) = 5;
        *W(c->r[19] + 148) = *W(c->r[16] + 148);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (digit, +88 its owner): 0x0889DB8C (0, 0x12, 0), the next step, +148 1; the owner's count (+426 &
 * 0xFF) of 2 or more set as one digit (0x08A2AC10.. with a blank) or two (0x08A2AC24 tens, 0x08A2AC38
 * ones) into the halves at 0x08A297C6 / 0x08A297DE and 0x08A297CC / 0x08A297E4, with the 0x08A29870
 * frame for 2 or 3 digits by 0x0882196C; then +22 lifted by +77 and +100 0x10000. */
SFA_FUNC(0889D4A0, count_digits_setup) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 0; c->r[6] = 0x12;
    *W(c->r[29] + 20) = c->r[31];
    c->r[7] = 0;
    f_0889DB8C(c);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    c->r[5] = 1;
    *W(c->r[16] + 148) = 1;
    ARG(0) = (uint32_t)S16(*W(c->r[16] + 88) + 426) & 0xFF;
    c->r[6] = (int32_t)ARG(0) < 2;
    c->r[5] = 2;
    if (c->r[6] == 0) {
        c->r[8] = 0xA;
        DIV(c, ARG(0), c->r[8]);
        c->r[6] = 0x08A30000u;
        c->r[10] = 0x08A297C2u;
        c->r[9] = c->r[10] + 0x18;
        c->r[5] = 3;
        c->r[7] = c->r[9] + 6;
        c->r[11] = c->lo;
        c->r[6] = c->r[10] + 6;
        if (c->r[11] == 0) {
            ARG(0) = *H(ARG(0) + ARG(0) + 0x08A2AC14u - 4);
            c->r[8] = 0x4000;
            *H(c->r[9] + 4) = (uint16_t)ARG(0);
            *H(c->r[10] + 4) = (uint16_t)ARG(0);
            *H(c->r[7] + 4) = 0x4000;
            *H(c->r[6] + 4) = 0x4000;
        } else {
            DIV(c, ARG(0), c->r[8]);
            c->r[11] = 0x08A2AC24u;
            c->r[2] = 0x08A2AC38u;
            c->r[3] = c->lo;
            DIV(c, ARG(0), c->r[8]);
            ARG(0) = *H(c->r[3] + c->r[3] + c->r[11]);
            *H(c->r[9] + 4) = (uint16_t)ARG(0);
            *H(c->r[10] + 4) = (uint16_t)ARG(0);
            ARG(0) = *H(c->hi + c->hi + c->r[2]);
            *H(c->r[7] + 4) = (uint16_t)ARG(0);
            *H(c->r[6] + 4) = (uint16_t)ARG(0);
        }
    }
    c->r[5] = *W((c->r[5] << 2) + 0x08A29870u);
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    *H(c->r[16] + 22) = (uint16_t)(c->r[5] - ARG(0));
    *W(c->r[16] + 100) = 0x10000;
    frame_s0_out_tails475(c);
}

/* (fighter): 0x08861848; at a +77 hit the next step and a 0x08822D2C child of kind 3 (1) copied from it
 * (+122, +121, +81, the hit into +132, +194 into +346, +255 6, +347 1, +14, facing, +12, +13, +38, the
 * place, +112 0, +260 from 0x08A4BB44, +311 2, +312 8, +86 from +337, +164), linked (+228/+88), with
 * +82 0x200 on and +536 on. */
SFA_FUNC(088FE874, spawn_child_3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    f_08861848(c);
    if (S8(c->r[16] + 77) != 0) {
        *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
        ARG(0) = c->r[16]; c->r[5] = 3; c->r[6] = 1;
        f_08822D2C(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            uint32_t o = ARG(0), s = c->r[16];
            *B(o + 122) = (uint8_t)S8(s + 122);
            *B(o + 121) = (uint8_t)S8(s + 121);
            *B(o + 81) = (uint8_t)S8(s + 81);
            *H(o + 132) = (uint16_t)S8(s + 77);
            *B(o + 346) = (uint8_t)S8(s + 194);
            *B(o + 255) = 6;
            *B(o + 347) = 1;
            *B(o + 14) = *B(s + 14);
            *B(o + 11) = *B(s + 11);
            *B(o + 12) = (uint8_t)S8(s + 12);
            *B(o + 13) = *B(s + 13);
            *H(o + 38) = (uint16_t)S16(s + 38);
            *H(o + 18) = (uint16_t)S16(s + 18);
            *H(o + 112) = 0;
            *H(o + 22) = (uint16_t)S16(s + 22);
            *W(s + 228) = o;
            *W(o + 88) = s;
            *H(s + 82) = (uint16_t)((uint32_t)S16(s + 82) + 0x200);
            *B(s + 536) = (uint8_t)(*B(s + 536) + 1);
            *B(o + 311) = 2;
            *B(o + 312) = 8;
            *B(o + 260) = *B((uint32_t)S8(s + 194) + 0x08A4BB44u);
            *H(o + 86) = (uint16_t)S8(s + 337);
            c->r[5] = *W(s + 164);
            *W(o + 164) = c->r[5];
            c->r[6] = 0x08A4BB44u;
        }
    }
    frame_s0_out_tails475(c);
}

/* (fighter): 0x08862004: landed, the restart (+4 1, +6 3, +7 2, on the floor, +73 and +235 clear) with
 * 0x0886163C (0x11); otherwise 0x08861848 and at a +77 of 1 (cleared) step 2 with a child (+108
 * -0x2800), and with +251 and +286 at least +662 a second one with +280 from +662 (s0..s3 and ra kept at
 * +16, 0x30 frame). */
SFA_FUNC(088F8BBC, land_or_double_child) {
    c->r[29] -= 0x30;
    for (int k = 0; k < 4; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 32) = c->r[31];
    c->r[16] = ARG(0);
    f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 235) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 4) = 1;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 3;
        *B(c->r[16] + 7) = 2;
        ARG(0) = c->r[16]; c->r[5] = 0x11;
        f_0886163C(c);
    } else {
        ARG(0) = c->r[16]; f_08861848(c);
        c->r[5] = 1;
        int hit = (uint32_t)S8(c->r[16] + 77) == c->r[5];
        ARG(0) = 2;
        if (hit) {
            *B(c->r[16] + 7) = 2;
            *B(c->r[16] + 77) = 0;
            if (spawn_child_2b(c, 0x088F8C54u, 0x088F8C68u)) {
                *B(c->r[19] + 260) = 8;
                *B(c->r[19] + 311) = 2;
                *B(c->r[19] + 312) = 8;
                ARG(0) = 0xFFFFD800u;
                c->r[5] = (uint32_t)S8(c->r[16] + 251);
                *W(c->r[16] + 108) = ARG(0);
                if (c->r[5] != 0
                    && !((int32_t)(uint32_t)S16(c->r[16] + 286) < (int32_t)(uint32_t)S16(c->r[16] + 662))
                    && spawn_child_2b(c, 0x088F8CC0u, 0x088F8CD4u)) {
                    ARG(0) = (uint32_t)S16(c->r[16] + 662);
                    *B(c->r[19] + 260) = 8;
                    *B(c->r[19] + 280) = (uint8_t)ARG(0);
                    *B(c->r[19] + 311) = 2;
                    *B(c->r[19] + 312) = 8;
                }
            }
        }
    }
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (object, +88 the owner): the next step at +4, shown, +112/+114 clear, +255 5, its tables (+356
 * 0x08AA4184, +128 0x08AA4384, +200 0x08AA432C), 0x088D3E9C (0) and 0x088D3D94 (0x08AA417C, 0), the
 * +3 row's speeds of 0x08AA7270 (turned and placed 0x40 behind the owner facing left, else 0x40 in
 * front), the owner's +12/+13/facing, +141 -0x4C, +260 0xE, +311 2, +312 8, +170 and +171 set. */
SFA_FUNC(089B7F30, launch_from_owner_7270) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *H(c->r[16] + 112) = 0;
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 1) = 1;
    *H(c->r[16] + 114) = (uint16_t)S16(c->r[16] + 112);
    *B(c->r[16] + 255) = 5;
    *W(c->r[16] + 356) = 0x08AA4184u;
    *W(c->r[16] + 128) = 0x08AA4384u;
    *W(c->r[16] + 200) = 0x08AA432Cu;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0;
    f_088D3E9C(c);
    ARG(0) = c->r[16]; c->r[5] = 0x08AA417Cu; c->r[6] = 0;
    f_088D3D94(c);
    ARG(0) = ((uint32_t)*B(c->r[16] + 3) << 3) + 0x08AA7270u;
    c->r[5] = *W(ARG(0));
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 100) = *W(ARG(0) + 4);
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    if (*B(c->r[17] + 11) != 0) {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x40);
    } else {
        *W(c->r[16] + 96) = 0 - *W(c->r[16] + 96);
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x40);
    }
    *B(c->r[16] + 12) = (uint8_t)S8(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    *B(c->r[16] + 11) = *B(c->r[17] + 11);
    *B(c->r[16] + 141) = 0xB4;
    *B(c->r[16] + 260) = 0xE;
    *B(c->r[16] + 311) = 2;
    *B(c->r[16] + 312) = 8;
    ARG(0) = 1;
    *B(c->r[16] + 170) = 1;
    *B(c->r[16] + 171) = 1;
    c->r[5] = 8; c->r[6] = 0xE;
    tail_s0_s1_tails475(c);
}

/* (object): the same with its pairs at 0x08AA3E18. */
SFA_FUNC(089B36F8, ride_owner_3e18) {
    static const uint32_t b[3] = { 0x089B3788u, 0x089B3808u, 0x089B3834u };
    ride_owner_at(c, 0x08AA3E18u, b);
}

/* (object, count): until the count's +2 reaches its +119 the next step at +4; then each time its +82
 * wait runs out (restarting at +73 - 1) a 0x4D object of kind 1 at a random point of the 0x08AB6B34
 * table (x and y / 16 shifted down by +138), +116 the point's bit 1, +12 -1 and +13/+119/+86/+148 from it
 * (s0..s4 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089DAE60, spawn_4d_random_point) {
    c->r[29] -= 0x30;
    c->r[6] = (uint32_t)(int32_t)(int16_t)(*B(ARG(0) + 119) & 0xFF);
    c->r[5] = (int32_t)(uint32_t)S16(c->r[5] + 2) < (int32_t)c->r[6];
    for (int k = 0; k < 5; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 36) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    } else {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if ((int16_t)ARG(0) < 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 73) - 1;
            c->r[5] = (uint32_t)S8(c->r[16] + 138);
            *H(c->r[16] + 82) = (uint16_t)ARG(0);
            c->r[17] = (uint32_t)(int32_t)(int8_t)c->r[5];
            f_08821368(c);
            c->r[18] = c->r[2] & 0x3F;
            c->r[20] = 0x08AB6B34u;
            ARG(0) = (uint32_t)S16((c->r[18] << 2) + c->r[20]);
            c->r[19] = (uint32_t)((int32_t)ARG(0) >> 4);
            c->r[19] = (uint32_t)((int32_t)c->r[19] >> (c->r[17] & 31));
            f_08821368(c);
            c->r[18] = (uint32_t)(int32_t)(int16_t)(c->r[18] + (c->r[2] & 0x3F));
            c->r[5] = (uint32_t)S16((c->r[18] << 2) + c->r[20] + 2);
            c->r[5] = (uint32_t)((int32_t)c->r[5] >> 4);
            c->r[17] = (uint32_t)((int32_t)c->r[5] >> (c->r[17] & 31));
            ARG(0) = 0x4D; c->r[5] = 1;
            f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *H(ARG(0) + 18) = (uint16_t)c->r[19];
                *H(ARG(0) + 22) = (uint16_t)c->r[17];
                *W(ARG(0) + 88) = c->r[16];
                *B(ARG(0) + 116) = (uint8_t)(c->r[18] & 1);
                *B(ARG(0) + 12) = 0xFF;
                *B(ARG(0) + 13) = *B(c->r[16] + 13);
                *B(ARG(0) + 119) = *B(c->r[16] + 119);
                *H(ARG(0) + 86) = *H(c->r[16] + 86);
                c->r[5] = *W(c->r[16] + 148);
                *W(ARG(0) + 148) = c->r[5];
                c->r[6] = 0xFFFFFFFFu;
            }
        }
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (object, +88 the owner, its +92 the target): the next step at +4, 0x08971DA8, shown at the owner
 * 0x48 up, its floor the owner's plus the +0x53 half of 0x08A8E214, flying at the target (+96 the gap
 * plus the 0x08A8E244 word / 64, +100 from 0x08A8E2A4, +108 -0x5800), +86/+164 from the owner; then
 * 0x0882196C with the +0x52 entry of 0x08A8CA14 and 0x088215C4 (s0..s2 and ra kept at +16). */
SFA_FUNC(08970D20, fly_at_target) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = *W(c->r[17] + 92);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; f_08971DA8(c);
    *B(c->r[16] + 9) = 1;
    *H(c->r[16] + 18) = (uint16_t)S16(c->r[17] + 18);
    c->r[5] = c->r[16] + 0x52;
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[17] + 22) + 0x48);
    uint32_t k = (uint32_t)S8(c->r[5] + 1);
    *H(c->r[16] + 132) = (uint16_t)((uint32_t)S16(c->r[17] + 132) + (uint32_t)S16(k * 2 + 0x08A8E214u));
    k = (uint32_t)S8(c->r[5] + 1);
    ARG(0) = *W((k << 2) + 0x08A8E244u) + *W(c->r[18] + 16) - *W(c->r[16] + 16);
    *W(c->r[16] + 96) = (uint32_t)((int32_t)ARG(0) >> 6);
    k = (uint32_t)S8(c->r[5] + 1);
    *W(c->r[16] + 100) = *W((k << 2) + 0x08A8E2A4u);
    c->r[6] = 0xFFFFA800u;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = c->r[6];
    *H(c->r[16] + 86) = (uint16_t)S8(c->r[17] + 337);
    *W(c->r[16] + 164) = *W(c->r[17] + 164);
    c->r[5] = *W(((uint32_t)S8(c->r[5]) << 2) + 0x08A8C90Cu + 264);
    ARG(0) = c->r[16]; f_0882196C(c);
    ARG(0) = c->r[16]; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (object, +88 the owner): as 0x08979290 (batch 474) on the first visit (+5): placed 0x60 behind (or
 * 0x240 ahead) of the 0x08821330 fighter running at 0x50000 the owner's way, facing back, 0x0882196C
 * with +192 of 0x08A8E920; then it runs (+16 by +96) until within 80 of the owner (+196), then waits
 * for +75 bit 0x80 (+204), with 0x088219B0 otherwise. */
SFA_FUNC(0897939C, run_to_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        *B(c->r[16] + 5) = 1;
        ARG(0) = c->r[16]; f_08821330(c);
        *H(c->r[16] + 18) = (uint16_t)S16(c->r[2] + 18);
        c->r[5] = *B(c->r[17] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x60);
            *W(c->r[16] + 96) = 0x50000;
        } else {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x240);
            *W(c->r[16] + 96) = 0xFFFB0000u;
        }
        c->r[17] = *B(c->r[17] + 11) ^ 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[17];
        c->r[5] = *W(0x08A8E920u + 192);
        ARG(0) = c->r[16]; f_0882196C(c);
    } else if (ARG(0) == 1) {
        c->r[5] = *W(c->r[16] + 16) + *W(c->r[16] + 96);
        *W(c->r[16] + 16) = c->r[5];
        c->r[5] = (((uint32_t)S16(c->r[16] + 18) - (uint32_t)S16(c->r[17] + 18) + 0x50) & 0xFFFF);
        c->r[5] = (int32_t)c->r[5] < 161;
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = *W(0x08A8E920u + 196);
            ARG(0) = c->r[16]; f_0882196C(c);
        } else {
            ARG(0) = c->r[16]; f_088219B0(c);
        }
    } else if (ARG(0) == 2) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75) & 0x80;
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = *W(0x08A8E920u + 204);
            ARG(0) = c->r[16]; f_0882196C(c);
        } else {
            ARG(0) = c->r[16]; f_088219B0(c);
        }
    } else {
        c->r[5] = 2;
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    tail_s0_s1_tails475(c);
}

/* (object, +88 the owner): as 0x0897939C on the first visit with +244 of 0x08A8E920; then it runs (+16
 * by +96) until within 32 of the owner (+216), then waits for +75 bit 0x80 (+192), with 0x088219B0
 * otherwise. */
SFA_FUNC(08979504, run_to_owner_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        *B(c->r[16] + 5) = 1;
        ARG(0) = c->r[16]; f_08821330(c);
        *H(c->r[16] + 18) = (uint16_t)S16(c->r[2] + 18);
        c->r[5] = *B(c->r[17] + 11);
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] == 0) {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) - 0x60);
            *W(c->r[16] + 96) = 0x50000;
        } else {
            *H(c->r[16] + 18) = (uint16_t)(ARG(0) + 0x240);
            *W(c->r[16] + 96) = 0xFFFB0000u;
        }
        c->r[17] = *B(c->r[17] + 11) ^ 1;
        *B(c->r[16] + 11) = (uint8_t)c->r[17];
        c->r[5] = *W(0x08A8E920u + 244);
        ARG(0) = c->r[16]; f_0882196C(c);
        tail_s0_s1_tails475(c);
        return;
    }
    c->r[6] = *W(c->r[16] + 16);
    c->r[7] = 1;
    c->r[5] = c->r[6] + *W(c->r[16] + 96);
    *W(c->r[16] + 16) = c->r[5];
    if (ARG(0) == c->r[7]) {
        c->r[5] = (((uint32_t)S16(c->r[16] + 18) - (uint32_t)S16(c->r[17] + 18)) & 0xFFFF) + 0x20;
        c->r[5] = (int32_t)c->r[5] < 65;
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = *W(0x08A8E920u + 216);
            ARG(0) = c->r[16]; f_0882196C(c);
        } else {
            ARG(0) = c->r[16]; f_088219B0(c);
        }
    } else if (ARG(0) == 2) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75);
        c->r[5] = c->r[6] & 0x80;
        ARG(0) += 1;
        if (c->r[5] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = *W(0x08A8E920u + 192);
            ARG(0) = c->r[16]; f_0882196C(c);
        } else {
            ARG(0) = c->r[16]; f_088219B0(c);
        }
    } else {
        c->r[6] = 2;
        ARG(0) = c->r[16]; f_088219B0(c);
    }
    tail_s0_s1_tails475(c);
}



void f_08821368(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_088D2E04(Cpu *c);
void f_088D3D94(Cpu *c);
void f_088D3E9C(Cpu *c);

static void frame_s0_out_tails476(Cpu *c) {
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

static void tail_s0_s1_tails476(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (object): +82 from +138 and a 0x4B object of kind 0x35 off it (+112/+114 its offset) copied from it
 * (facing, +12 1, +24, +13 from +137, +118..+120, +80, +136..+138, +73 0xA, +116 0x14, shown, +86, +148)
 * with its offset and speeds from the +136 row of 0x08AB6948. */
SFA_FUNC(089D8EF4, spawn_4b_by_136) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 138);
    *H(c->r[16] + 82) = (uint16_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x4B; c->r[5] = 0x35;
    f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        uint32_t o = ARG(0), s = c->r[16];
        *H(o + 18) = (uint16_t)((uint32_t)S16(s + 18) + (uint32_t)S16(s + 112));
        *H(o + 22) = (uint16_t)((uint32_t)S16(s + 22) + (uint32_t)S16(s + 114));
        *B(o + 11) = *B(s + 11);
        *B(o + 12) = 1;
        *H(o + 24) = *H(s + 24);
        *B(o + 13) = (uint8_t)S8(s + 137);
        *B(o + 118) = *B(s + 118);
        *B(o + 119) = *B(s + 119);
        *B(o + 120) = *B(s + 120);
        *B(o + 80) = (uint8_t)S8(s + 80);
        *B(o + 136) = (uint8_t)S8(s + 136);
        *B(o + 137) = (uint8_t)S8(s + 137);
        *B(o + 138) = (uint8_t)S8(s + 138);
        *B(o + 73) = 0xA;
        *B(o + 116) = 0x14;
        c->r[6] = 0x08AB6948u;
        c->r[7] = 0x14;
        uint32_t row = ((uint32_t)S8(s + 136) << 4) + c->r[6];
        *H(o + 112) = (uint16_t)*W(row);
        row = ((uint32_t)S8(s + 136) << 4) + c->r[6];
        *H(o + 114) = (uint16_t)*W(row + 4);
        row = ((uint32_t)S8(s + 136) << 4) + c->r[6];
        *W(o + 96) = *W(row + 8);
        row = ((uint32_t)S8(s + 136) << 4) + c->r[6];
        c->r[5] = *W(row + 12);
        *W(o + 108) = 0;
        *W(o + 100) = c->r[5];
        *W(o + 104) = 0;
        *B(o + 9) = 1;
        *H(o + 86) = *H(s + 86);
        c->r[5] = *W(s + 148);
        *W(o + 148) = c->r[5];
    }
    frame_s0_out_tails476(c);
}

/* (object, count): until the count's +2 reaches its +119 the next step at +4; once past its +120 (+5)
 * every +0x52 wait (restarting at +73 - 1) a 0x4D object of kind 2 placed by the next pair (+0x53, by
 * 2) of 0x08AB6C34 (+118, +119, +116, +13, facing, +86, +148 from it, +12 -1, +88 it), until past 16 when
 * it moves on (s0, s1 and ra kept at +16). */
SFA_FUNC(089DAFA8, spawn_4d_by_pairs) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (uint32_t)(int32_t)(int16_t)(c->r[6] & 0xFF);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        tail_s0_s1_tails476(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)(int32_t)(int16_t)(*B(c->r[16] + 120) & 0xFF);
        int early = (int32_t)ARG(0) < (int32_t)c->r[6];
        ARG(0) = c->r[5] + 1;
        if (!early) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            c->r[5] = *B(c->r[16] + 5);
        }
    }
    ARG(0) = c->r[16] + 0x52;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
        if ((int8_t)c->r[5] < 0) {
            c->r[5] = (uint32_t)S8(c->r[16] + 73) - 1;
            c->r[6] = (uint32_t)S8(ARG(0) + 1);
            c->r[7] = c->r[6] + 2;
            *B(ARG(0)) = (uint8_t)c->r[5];
            *B(ARG(0) + 1) = (uint8_t)c->r[7];
            ARG(0) = (uint32_t)S8(ARG(0) + 1);
            c->r[17] = (uint32_t)(int32_t)(int8_t)c->r[6];
            c->r[5] = 0x10;
            if ((int32_t)c->r[5] < (int32_t)ARG(0)) {
                *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
            } else {
                ARG(0) = 0x4D; c->r[5] = 2;
                f_08822EAC(c);
                ARG(0) = c->r[2];
                if (ARG(0) != 0) {
                    *B(ARG(0) + 118) = *B(c->r[16] + 118);
                    *B(ARG(0) + 12) = 0xFF;
                    *B(ARG(0) + 119) = *B(c->r[16] + 119);
                    *B(ARG(0) + 116) = *B(c->r[16] + 116);
                    *B(ARG(0) + 13) = *B(c->r[16] + 13);
                    *W(ARG(0) + 88) = c->r[16];
                    *B(ARG(0) + 11) = *B(c->r[16] + 11);
                    c->r[5] = c->r[17] + c->r[17] + 0x08AB6C34u;
                    *H(ARG(0) + 18) = (uint16_t)S16(c->r[5]);
                    *H(ARG(0) + 22) = (uint16_t)S16(c->r[5] + 2);
                    *H(ARG(0) + 86) = *H(c->r[16] + 86);
                    c->r[5] = *W(c->r[16] + 148);
                    *W(ARG(0) + 148) = c->r[5];
                    c->r[6] = c->r[17] + c->r[17];
                }
            }
        }
    }
    tail_s0_s1_tails476(c);
}

/* (object, +88 the owner): the next step at +4, its offsets and states clear, +255 5 and its tables
 * (+356 0x08AAE4AC, +128 0x08AAF22C, +200 0x08AAEFA6), 0x088D3E9C (0); thrown from the owner 0xA0 / 0x80
 * / 0x60 (+194 0..2) behind its facing at 0xD0 up (+96 0x80000 the other way, +100 -0x90000), 0x088D3D94
 * (0x08AAE05C, 0), with the owner's look, +12, +13, facing, shown, +140 -1 and +171 set. */
SFA_FUNC(089C5C70, throw_from_owner_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *H(c->r[16] + 112) = 0;
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    *B(c->r[16] + 7) = 0;
    *H(c->r[16] + 114) = (uint16_t)S16(c->r[16] + 112);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 255) = 5;
    *W(c->r[16] + 356) = 0x08AAE4ACu;
    *W(c->r[16] + 128) = 0x08AAF22Cu;
    *W(c->r[16] + 200) = 0x08AAEFA6u;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0;
    f_088D3E9C(c);
    int32_t k = (int32_t)S8(c->r[17] + 194);
    ARG(0) = (uint32_t)S16(c->r[17] + 18);
    if (k == 0) c->r[5] = 0xA0;
    else if (k == 1) c->r[5] = 0x80;
    else if (k == 2) c->r[5] = 0x60;
    else if (k > 2) c->r[5] = 0;
    else c->r[5] = (uint32_t)k;
    c->r[6] = *B(c->r[17] + 11);
    if (c->r[6] != 0) {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) - c->r[5]);
        *W(c->r[16] + 96) = 0x80000;
    } else {
        *H(c->r[16] + 18) = (uint16_t)(ARG(0) + c->r[5]);
        *W(c->r[16] + 96) = 0xFFF80000u;
    }
    *H(c->r[16] + 22) = (uint16_t)((uint32_t)S16(c->r[17] + 22) + 0xD0);
    *W(c->r[16] + 100) = 0xFFF70000u;
    *W(c->r[16] + 108) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x08AAE05Cu; c->r[6] = 0;
    f_088D3D94(c);
    *H(c->r[16] + 24) = *H(c->r[17] + 24);
    *B(c->r[16] + 140) = 0xFF;
    *B(c->r[16] + 12) = (uint8_t)S8(c->r[17] + 12);
    *B(c->r[16] + 13) = *B(c->r[17] + 13);
    ARG(0) = *B(c->r[17] + 11);
    *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 123) = 0;
    *B(c->r[16] + 142) = 0;
    ARG(0) = 1; c->r[5] = 1;
    *B(c->r[16] + 171) = 1;
    tail_s0_s1_tails476(c);
}

/* (object): +7 on; the pick (5 with +844 or +692 6, else byte +692 - 1 of 0x08AB5CBC, or a roll mod 6
 * into it for 0): under 6 it sets +828 and 0x088D2E04 (0: 0x24 / 0x11, 1: 0xE4 / 0x12, 2: 0x7E / 0x25,
 * 3: 0x60 / 0x26, 4: rolled 0x72 / 0x13 or 0x5A / 0x24, 5: 0x3C alone) with action 0x23 + (0, 1, 2, 2,
 * 3, 4), else action 0x23; by 0x0886163C (s0..s2 and ra kept at +16, 0x20 frame). */
SFA_FUNC(089C5EA4, pick_action_by_692) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1;
    c->r[6] = *W(ARG(0) + 844);
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != 0) {
        c->r[17] = 5;
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 692);
        c->r[18] = 6;
        if (ARG(0) == c->r[18]) {
            c->r[17] = 5;
        } else {
            c->r[17] = 0x08AB5CBCu;
            if (ARG(0) == 0) {
                f_08821368(c);
                DIV(c, c->r[2], c->r[18]);
                ARG(0) = c->hi + c->r[17];
                c->r[17] = *B(ARG(0));
            } else {
                ARG(0) += c->r[17];
                c->r[17] = *B(ARG(0) - 1);
            }
        }
    }
    ARG(0) = c->r[17] < 6u;
    c->r[5] = ARG(0) + 0x23;
    if (ARG(0) != 0) {
        static const uint32_t at[6] = { 5, 2, 3, 4, 5, 5 };
        c->r[1] = at[c->r[17]];
        switch (c->r[17]) {
        case 0:
            *W(c->r[16] + 828) = 0x24;
            ARG(0) = c->r[16]; c->r[5] = 0x11;
            f_088D2E04(c);
            ARG(0) = 0;
            break;
        case 1:
            *W(c->r[16] + 828) = 0xE4;
            ARG(0) = c->r[16]; c->r[5] = 0x12;
            f_088D2E04(c);
            ARG(0) = 1;
            break;
        case 2:
            *W(c->r[16] + 828) = 0x7E;
            ARG(0) = c->r[16]; c->r[5] = 0x25;
            f_088D2E04(c);
            ARG(0) = 2;
            break;
        case 3:
            *W(c->r[16] + 828) = 0x60;
            ARG(0) = c->r[16]; c->r[5] = 0x26;
            f_088D2E04(c);
            ARG(0) = 2;
            break;
        case 4:
            f_08821368(c);
            ARG(0) = c->r[2] & 1;
            if ((int32_t)c->r[2] < 0) ARG(0) = 0 - ARG(0);
            if (ARG(0) != 0) {
                *W(c->r[16] + 828) = 0x5A;
                ARG(0) = c->r[16]; c->r[5] = 0x24;
                f_088D2E04(c);
            } else {
                *W(c->r[16] + 828) = 0x72;
                ARG(0) = c->r[16]; c->r[5] = 0x13;
                f_088D2E04(c);
            }
            ARG(0) = 3;
            break;
        default:
            *W(c->r[16] + 828) = 0x3C;
            ARG(0) = 4;
            break;
        }
        c->r[5] = ARG(0) + 0x23;
    }
    ARG(0) = c->r[16]; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_0880A6CC(Cpu *c);
void f_0880AA74(Cpu *c);
void f_08821330(Cpu *c);
void f_08821368(Cpu *c);
void f_08821424(Cpu *c);
void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c);
void f_08821A64(Cpu *c);
void f_08822EAC(Cpu *c);
void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886CA2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0887DD30(Cpu *c);
void f_088D3D94(Cpu *c);
void f_088D3E9C(Cpu *c);
void f_08979D40(Cpu *c);
void f_08999370(Cpu *c);

static void tail_s0_s1_tails477(Cpu *c) {
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* A 0x16 piece of the three-part shadow: the fighter's look (+338 / +12 / +13 / +14 / +24 / +38 /
 * +15), +72 1, its floor (+132) and its part (+73), linked to the fighter (+88) and next (+92). */
static void shadow_part(Cpu *c, gaddr p, uint32_t part, int part_first, gaddr next, int mark78) {
    if (part_first) {
        ARG(0) = (uint32_t)S8(c->r[16] + 338);
        *B(p + 73) = (uint8_t)part;
        *B(p + 3) = (uint8_t)ARG(0);
    } else {
        ARG(0) = (uint32_t)S8(c->r[16] + 338);
        *B(p + 3) = (uint8_t)ARG(0);
        *B(p + 73) = (uint8_t)part;
    }
    *W(p + 88) = c->r[16];
    *W(p + 92) = next;
    *B(p + 12) = (uint8_t)S8(c->r[16] + 12);
    *B(p + 13) = *B(c->r[16] + 13);
    *B(p + 14) = *B(c->r[16] + 14);
    ARG(0) = *H(c->r[16] + 24);
    *B(p + 72) = 1;
    *H(p + 24) = (uint16_t)ARG(0);
    *H(p + 38) = (uint16_t)S16(c->r[16] + 38);
    *B(p + 15) = *B(c->r[16] + 15);
    *H(p + 22) = (uint16_t)S16(c->r[16] + 132);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if (mark78) { *B(p + 78) = 2; }
    *H(p + 132) = (uint16_t)ARG(0);
}

/* One 0x4F kind-0x16 spark of the pair for 0x089DBA94: at x, the parent's y - 0x10, layer 0x89,
 * +13 from +138, +119 / +9 / +86 / +148 from the spawner, -0x8000 up and -0x4800 fall. */
static void pair_spark(Cpu *c, gaddr p, uint32_t x, int second) {
    *H(p + 18) = (uint16_t)x;
    if (!second) c->r[21] -= 0x10;
    *H(p + 22) = (uint16_t)c->r[21];
    if (!second)
    *B(p + 116) = (uint8_t)c->r[20];
    if (!second)
    *B(p + 12) = (uint8_t)c->r[19];
    ARG(0) = (uint32_t)S8(c->r[16] + 138);
    if (!second)
    *B(p + 13) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 119);
    if (!second)
    *B(p + 119) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[16] + 9);
    if (!second) {
        *B(p + 9) = (uint8_t)ARG(0);
        *W(p + 100) = c->r[18];
    } else {
        *W(p + 100) = c->r[18];
        *B(p + 9) = (uint8_t)ARG(0);
    }
    *W(p + 108) = c->r[17];
    *W(p + 104) = 0;
    *W(p + 96) = 0;
    *H(p + 86) = *H(c->r[16] + 86);
    *W(p + 148) = *W(c->r[16] + 148);
}

/* (fighter): on a +75 bit 7 hit the 0x21 / 0x22 (by +193) move by 0x0886A6D4 (failing: the next step
 * +7 and 0x088616EC (1)); then for a CPU (+373) faced at its rival (0x08821330, +193 clear, turned when
 * more than 0xC0 past it) or for a player by the +362 pad (bits 1 / 2 by +193) the step 3 / 0x1D or
 * 5 / 0x1E; else 0x08861848 (s0 and ra kept at +16). */
SFA_FUNC(0897FE1C, hit_turn_and_step) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 0x80;
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        goto out;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = c->r[5] != 0 ? 0x22 : 0x21;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; f_0886A6D4(c);
    if (c->r[2] == 0) {
        c->r[5] = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 1;
        f_088616EC(c);
        goto out;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    uint32_t back;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16]; f_08821330(c);
        *B(c->r[16] + 193) = 0;
        c->r[7] = 0;
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        c->r[6] = c->r[2];
        c->r[5] = (uint32_t)S16(c->r[16] + 18);
        c->r[7] = 1;
        *B(c->r[16] + 11) = 1;
        c->r[6] = (uint32_t)S16(c->r[6] + 18) + 0xC0;
        c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
        if (c->r[5] != 0) {
            c->r[5] = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
        }
        back = 0x0897FF20u;
    } else {
        c->r[5] = *H(c->r[16] + 362);
        c->r[6] = c->r[5] & 3;
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (c->r[6] != 0) {
            *B(c->r[16] + 11) = 0;
            c->r[5] = ARG(0) != 0 ? (c->r[5] ^ 3) & 2 : c->r[5] & 2;
            if (c->r[5] != 0) {
                c->r[5] = *B(c->r[16] + 11) ^ 1;
                *B(c->r[16] + 11) = (uint8_t)c->r[5];
            }
        }
        back = 0x0897FFA0u;
    }
    if (ARG(0) != 0) { *B(c->r[16] + 7) = 5; ARG(0) = 0x1E; }
    else { *B(c->r[16] + 7) = 3; ARG(0) = 0x1D; }
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = back; f_088616EC(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (?, record): r2 1 when the record's +237 flag is the only one left: for the record's slot (+337
 * 0..3: 0x092E3EA0, 0x092E4338, 0x092E47D0, 0x092E4C68) its own flag clear while one of the other
 * three or +78 of 0x092E1228 is set, else 0. */
SFA_FUNC(08999D54, only_own_flag_clear) {
    static const uint32_t rec[4] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x092E4C68u };
    ARG(0) = (uint32_t)S8(ARG(1) + 337);
    c->r[2] = 1;
    if (ARG(0) > 3) { c->r[2] = 0; return; }
    uint32_t own = ARG(0);
    uint32_t others = (uint32_t)S8(0x092E1228u + 78);
    for (uint32_t k = 0; k < 4; k++) if (k != own) others |= (uint32_t)S8(rec[k] + 237);
    ARG(0) = others;
    ARG(1) = own + 1;
    if (others == 0) { c->r[2] = 0; return; }
    ARG(0) = (uint32_t)S8(rec[own] + 237);
    c->r[2] = ARG(0) == 0 ? 1 : 0;
}

/* (fighter, +92 the rival): +6 on and +82 0x3C; with +692 4 (or 0 and a CPU rival), the round on
 * (+13 / +63 of 0x092E1228), the rival not +338 nor facing the same way and 0x71..0x100 away: the jump
 * at it (+692 7, the speeds cleared, -3 across turned toward it, 0x0886163C 2); otherwise +692 rolled
 * from 0x08A45648 + 1 (unless set) and its action of 0x08A45658 (s0 and ra kept at +16). */
SFA_FUNC(088F5E8C, jump_at_rival_or_roll) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 6);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 6) = (uint8_t)ARG(0);
    ARG(0) = c->r[5];
    c->r[6] = 0x3C;
    c->r[5] = (uint32_t)S8(c->r[16] + 692);
    *H(c->r[16] + 82) = 0x3C;
    c->r[6] = 4;
    *W(c->r[29] + 20) = c->r[31];
    int roll = 0, look = 0;
    if (c->r[5] != c->r[6]) {
        if (c->r[5] != 0) { look = 1; }
        else if (S8(ARG(0) + 373) == 0) roll = 1;
    }
    if (!roll && !look) {
        c->r[5] = 0x092E1228u;
        if (S8(c->r[5] + 13) != 0 || S8(ARG(0) + 338) != 0 || S8(c->r[5] + 63) == 0) roll = 1;
        else {
            c->r[5] = (uint32_t)S8(c->r[5] + 63);
            c->r[5] = *B(c->r[16] + 11);
            c->r[6] = *B(ARG(0) + 11);
            if (c->r[5] == c->r[6]) roll = 1;
        }
        if (!roll) {
            c->r[7] = (uint32_t)S16(ARG(0) + 18);
            c->r[6] = (uint32_t)S16(c->r[16] + 18);
            c->r[5] = c->r[7] - c->r[6];
            if ((int32_t)c->r[5] < 0) c->r[5] = c->r[6] - c->r[7];
            c->r[8] = (int32_t)(c->r[5] + 0x70) < 225;
            if (c->r[8] != 0) roll = 1;
            else {
                c->r[7] = (int32_t)(c->r[5] + 0x100) < 513;
                c->r[5] = 7;
                if (c->r[7] == 0) roll = 1;
            }
        }
        if (!roll) {
            *B(c->r[16] + 692) = 7;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = 0;
            *W(c->r[16] + 100) = 0;
            *B(c->r[16] + 11) = 0;
            c->r[5] = 0xFFFD0000u;
            *W(c->r[16] + 96) = c->r[5];
            ARG(0) = (int32_t)S16(ARG(0) + 18) < (int32_t)c->r[6];
            int toward_left = ARG(0) != 0;
            ARG(0) = c->r[16];
            if (!toward_left) {
                ARG(0) = *W(c->r[16] + 96);
                c->r[5] = 1;
                *B(c->r[16] + 11) = 1;
                ARG(0) = 0 - ARG(0);
                *W(c->r[16] + 96) = ARG(0);
                ARG(0) = c->r[16];
            }
            c->r[5] = 2;
            f_0886163C(c);
            goto out;
        }
    }
    if (roll) {
        f_08821368(c);
        ARG(0) = (uint32_t)S8((c->r[2] & 0xF) + 0x08A45648u) + 1;
        *B(c->r[16] + 692) = (uint8_t)ARG(0);
        c->r[5] = (uint32_t)S8(c->r[16] + 692);
    }
    c->r[5] = (uint32_t)S8(c->r[5] + 0x08A45658u);
    ARG(0) = c->r[16];
    c->r[5] &= 0xFFFF;
    f_0886163C(c);
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (effect, +92 its fighter, +88 its owner): step 0 placed on the fighter (facing, place) and, for
 * a +76 fighter, thrown up from the owner (+5 1, +108 -0x8000, 0x10 lower, 0x0882196C 0x08A8E920
 * +236), else its look +228 / +232 by +77; step 1 falls (+20 / +100 by +108) to +132 (then +5 2 and
 * look +240); step 2 waits for its +75 hit (+5 3, the owner's +7 on) with 0x088219B0; later the owner's
 * +76 resets it (+5 0, +4 on); each drawn by 0x08821424 (s0 and ra kept at +16). */
SFA_FUNC(08979B5C, thrown_effect_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *W(c->r[16] + 92);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 88);
    if (ARG(0) == 0) {
        c->r[7] = *B(c->r[6] + 11);
        *B(c->r[16] + 11) = (uint8_t)c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6] + 18);
        c->r[8] = 0x08A90000u;
        *H(c->r[16] + 18) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)S16(c->r[6] + 22);
        *H(c->r[16] + 22) = (uint16_t)c->r[7];
        c->r[9] = (uint32_t)S8(c->r[6] + 76);
        c->r[7] = 0x08A8E920u;
        if (c->r[9] != 0) {
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0xFFFF8000u;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 108) = ARG(0);
            ARG(0) = (uint32_t)S16(c->r[5] + 18);
            c->r[6] = (uint32_t)S16(c->r[16] + 22);
            *H(c->r[16] + 18) = (uint16_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)(c->r[6] + 0x10);
            c->r[5] = *B(c->r[5] + 11);
            ARG(0) = c->r[16];
            *B(c->r[16] + 11) = (uint8_t)c->r[5];
            c->r[5] = *W(c->r[7] + 236);
            f_0882196C(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[6] + 77);
            int second = ARG(0) != 0;
            c->r[5] = *W(c->r[7] + (second ? 232 : 228));
            ARG(0) = c->r[16];
            c->r[31] = second ? 0x08979C10u : 0x08979C00u; f_0882196C(c);
        }
        ARG(0) = c->r[16]; f_08821424(c);
    } else if (ARG(0) == 1) {
        c->r[6] = 2;
        c->r[5] = *W(c->r[16] + 20);
        c->r[6] = *W(c->r[16] + 100);
        c->r[7] = *W(c->r[16] + 108);
        c->r[5] += c->r[6];
        *W(c->r[16] + 20) = c->r[5];
        c->r[6] += c->r[7];
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        c->r[7] = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 100) = c->r[6];
        c->r[6] = (int32_t)c->r[5] < (int32_t)c->r[7];
        ARG(0) += 1;
        if (c->r[6] == 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 22) = (uint16_t)c->r[5];
            c->r[5] = *W(0x08A8E920u + 240);
            ARG(0) = c->r[16]; f_0882196C(c);
        }
        ARG(0) = c->r[16]; f_08821424(c);
    } else if (ARG(0) == 2) {
        c->r[6] = (uint32_t)S8(c->r[16] + 75) & 0x80;
        ARG(0) += 1;
        if (c->r[6] != 0) {
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = *B(c->r[5] + 7) + 1;
            *B(c->r[5] + 7) = (uint8_t)ARG(0);
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_08821424(c);
    } else {
        ARG(0) = (uint32_t)S8(c->r[5] + 76);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[16] + 4);
            *B(c->r[16] + 5) = 0;
            *B(c->r[16] + 4) = (uint8_t)(ARG(0) + 1);
        }
        ARG(0) = c->r[16]; f_088219B0(c);
        ARG(0) = c->r[16]; f_08821424(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (aura, +88 its fighter): every fourth frame (+32 of 0x08E75910 with the side) while +77 spins, the
 * +78 angle stepped by 3 (by +77's sign, kept 0..63) and a 0x25 kind-0 spark from the fighter (its
 * look, 0x3A up and 0x28 in front, +86 the side) thrown along the angle's 0x08A71C0C entry (s0, s1
 * and ra kept at +16). */
SFA_FUNC(08941394, aura_spark_by_angle) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    ARG(1) = *B(0x08E75910u + 32);
    ARG(2) = (uint32_t)S8(c->r[17] + 337);
    *W(c->r[29] + 16) = c->r[16];
    ARG(0) = (ARG(1) + ARG(2)) & 3;
    *W(c->r[29] + 24) = c->r[31];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        ARG(1) = ARG(0);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 78);
            ARG(0) += (int32_t)ARG(1) >= 0 ? 0xFFFFFFFDu : 3;
            *B(c->r[16] + 78) = (uint8_t)ARG(0);
            ARG(0) = (uint32_t)S8(c->r[16] + 78) & 0x3F;
            *B(c->r[16] + 78) = (uint8_t)ARG(0);
            ARG(0) = 0x25; ARG(1) = 0;
            f_08822EAC(c);
            ARG(0) = c->r[2];
            if (ARG(0) != 0) {
                *W(ARG(0) + 88) = c->r[17];
                *B(ARG(0) + 12) = (uint8_t)S8(c->r[17] + 12);
                *B(ARG(0) + 13) = *B(c->r[17] + 13);
                *B(ARG(0) + 14) = *B(c->r[17] + 14);
                *H(ARG(0) + 18) = (uint16_t)S16(c->r[17] + 18);
                ARG(2) = (uint32_t)S16(c->r[17] + 22);
                ARG(1) = (uint32_t)S16(ARG(0) + 18);
                *H(ARG(0) + 22) = (uint16_t)(ARG(2) + 0x3A);
                ARG(2) = *B(c->r[17] + 11);
                ARG(1) += ARG(2) != 0 ? 0x28 : 0xFFFFFFD8u;
                *H(ARG(0) + 18) = (uint16_t)ARG(1);
                ARG(1) = 1;
                *B(ARG(0) + 9) = 1;
                *H(ARG(0) + 24) = *H(c->r[17] + 24);
                *B(ARG(0) + 11) = *B(c->r[17] + 11);
                ARG(1) = (uint32_t)S8(c->r[17] + 337);
                *H(ARG(0) + 86) = (uint16_t)ARG(1);
                ARG(1) = *W(c->r[17] + 164);
                ARG(2) = 0x08A70000u;
                *W(ARG(0) + 164) = ARG(1);
                ARG(1) = ((uint32_t)S8(c->r[16] + 78) & 0x1F) * 4 + 0x08A71C0Cu;
                ARG(1) = (uint32_t)S16(ARG(1) + 2) << 8;
                c->r[8] = *B(c->r[17] + 11);
                ARG(2) = c->r[16] << 3;
                ARG(3) = ARG(1) << 4;
                if (c->r[8] == 0) {
                    ARG(2) = 0 - ARG(2);
                }
                c->r[8] = *W(ARG(0) + 16);
                *W(ARG(0) + 96) = c->r[16];
                c->r[9] = *W(ARG(0) + 20);
                *W(ARG(0) + 100) = ARG(1);
                *W(ARG(0) + 16) = c->r[8] + ARG(2);
                *W(ARG(0) + 20) = c->r[9] + ARG(3);
            }
        }
    }
    tail_s0_s1_tails477(c);
}

/* (fighter): from stage 3 (+0x7AF3 of 0x09510000) its three 0x16 shadow parts (3 with the third
 * linked, 4 and 6 with the second) (s0..s2 and ra kept at +16). */
SFA_FUNC(08979D80, fighter_shadow_parts) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(0x09510000u + 30451);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < 3;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    int early = ARG(0) != 0;
    ARG(0) = 0x16;
    if (!early) {
        c->r[5] = 0;
        f_08822EAC(c);
        c->r[17] = c->r[2];
        ARG(0) = 0x16; c->r[5] = 0;
        f_08822EAC(c);
        c->r[18] = c->r[2];
        ARG(0) = 0x16; c->r[5] = 0;
        f_08822EAC(c);
        shadow_part(c, c->r[18], 3, 0, c->r[2], 1);
        shadow_part(c, c->r[2], 4, 0, c->r[18], 0);
        c->r[6] = 6;
        shadow_part(c, c->r[17], 6, 1, c->r[18], 0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (spawner, count): until the count's +2 reaches +119 (then the next step) every +82 wait (from +73 -
 * 1) a pair of 0x4F sparks either side (0xC) of a 0x4F step-7 parent (+88), else the next step
 * (s0..s6 and ra kept at +16, 0x30 frame). */
SFA_FUNC(089DBA94, spark_pair_from_parent) {
    c->r[29] -= 0x30;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)(int32_t)(int16_t)c->r[6];
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    for (int k = 0; k < 7; k++) *W(c->r[29] + 16 + 4 * k) = c->r[16 + k];
    *W(c->r[29] + 44) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        goto out;
    }
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    if ((int32_t)c->r[5] >= 0) goto out;
    ARG(0) = (uint32_t)S8(c->r[16] + 73) - 1;
    c->r[5] = *W(c->r[16] + 88);
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[5];
    if (*B(ARG(0) + 2) != 0x4F || *B(ARG(0) + 3) != 7) {
        *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
        goto out;
    }
    c->r[22] = (uint32_t)S16(ARG(0) + 18);
    c->r[21] = (uint32_t)S16(ARG(0) + 22);
    ARG(0) = 0x4F; c->r[5] = 0x16;
    f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[6] = ARG(0);
    if (ARG(0) == 0) goto out;
    pair_spark(c, c->r[6], c->r[22] + 0xC, 0);
    ARG(0) = 0x4F; c->r[5] = 0x16;
    f_08822EAC(c);
    ARG(0) = c->r[2];
    c->r[5] = c->r[22] - 0xC;
    if (ARG(0) == 0) goto out;
    pair_spark(c, ARG(0), c->r[5], 1);
out:
    for (int k = 0; k < 7; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (effect, parent): placed on its parent by the parent's frame's offset row (the +8 byte of the
 * +28 frame's entry in +276 of 0x09358BE0, 8 bytes each in 0x08ABB71E for kind 0xA, else 0x08AC032E):
 * x (mirrored by the facing), y, the flip bits (+9 2 for a negative third half, +11 by its low bits)
 * and its look from the fourth half's 10-byte row of the +272 list (+0x4C / +0x7C) by 0x08821A64; its
 * palette (+86) from the record of its side (+73 vs +338 of 0x092E4338 / 0x092E3EA0) (s0..s2 and ra kept
 * at +16). */
SFA_FUNC(089D8D40, effect_on_parent_frame) {
    c->r[29] -= 0x20;
    c->r[6] = *W(c->r[5] + 28);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *H(c->r[6] + 8);
    ARG(0) = 0x09358BE0u;
    c->r[7] = *W(ARG(0) + 276);
    c->r[6] = *B(c->r[7] + c->r[6] * 12 + 8);
    c->r[9] = (uint32_t)S8(c->r[16] + 73);
    c->r[6] <<= 2;
    c->r[7] = *B(c->r[5] + 11);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[17] = 0xA;
    c->r[6] += c->r[6];
    c->r[8] = (uint32_t)S16(c->r[5] + 18);
    *W(c->r[29] + 28) = c->r[31];
    c->r[18] = 0x092E4338u;
    if (c->r[9] == c->r[17]) { c->r[6] += 0x08ABB71Eu; c->r[10] = 0x4C; }
    else { c->r[6] += 0x08AC032Eu; c->r[10] = 0x7C; }
    c->r[9] = c->r[6] + 2;
    c->r[7] = c->r[7] != 0 ? c->r[8] - (uint32_t)S16(c->r[6]) : c->r[8] + (uint32_t)S16(c->r[6]);
    c->r[6] = c->r[9];
    *H(c->r[16] + 18) = (uint16_t)c->r[7];
    c->r[9] = c->r[6] + 2;
    c->r[8] = (uint32_t)S16(c->r[5] + 22);
    c->r[7] = (uint32_t)S16(c->r[6]);
    c->r[6] = c->r[9];
    *H(c->r[16] + 22) = (uint16_t)(c->r[8] + c->r[7]);
    c->r[7] = (uint32_t)S16(c->r[6]);
    *B(c->r[16] + 9) = (int32_t)c->r[7] >= 0 ? 0 : 2;
    c->r[7] = (uint32_t)S16(c->r[6]) & 3;
    c->r[5] = *B(c->r[5] + 11) ^ c->r[7];
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 2);
    ARG(0) = *W(*W(ARG(0) + 272) + c->r[10]);
    c->r[6] = c->r[5] * 9;
    c->r[5] = ARG(0) + c->r[5] * 10;
    ARG(0) = c->r[16]; f_08821A64(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    c->r[5] = (uint32_t)S8(c->r[18] + 338);
    c->r[6] = ARG(0);
    if (ARG(0) == c->r[5]) {
        *H(c->r[16] + 86) = *H(c->r[18] + 86);
    } else {
        ARG(0) = 0x092E3EA0u;
        c->r[5] = (uint32_t)S8(ARG(0) + 338);
        if (c->r[6] == c->r[5] || c->r[5] != c->r[17]) *H(c->r[16] + 86) = *H(ARG(0) + 86);
        else *H(c->r[16] + 86) = *H(c->r[18] + 86);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (missile, +88 its owner): set up from the owner: the next step, its tables (+356 0x08AB3024, +128
 * 0x08AB3C4C, +200 0x08AB3AC8), +112 0xFF, 0x088D3E9C (0); 2 across (turned by the owner's facing) from
 * 0x10 in front of and 0x50 below it, the 0x08AB2FDC look +194 + 5 (0x088D3D94), +311 2 / +312 8, +260
 * from 0x08AB6018 and +140 0x37 / 0x4B / 0x5F by +194 0..2, the owner's +12 / +13 / facing, shown
 * (s0, s1 and ra kept at +16). */
SFA_FUNC(089CC560, missile_from_owner) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 88);
    *B(c->r[16] + 4) = (uint8_t)(*B(c->r[16] + 4) + 1);
    c->r[5] = 5;
    *B(c->r[16] + 255) = 5;
    *W(c->r[16] + 356) = 0x08AB3024u;
    *W(c->r[16] + 128) = 0x08AB3C4Cu;
    ARG(0) = 0x08AB3AC8u;
    c->r[5] = 0xFF;
    *W(c->r[16] + 200) = ARG(0);
    *H(c->r[16] + 112) = 0xFF;
    *B(c->r[16] + 142) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = 0;
    f_088D3E9C(c);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0;
    ARG(0) = *W(c->r[17] + 16);
    *W(c->r[16] + 16) = ARG(0);
    c->r[6] = *W(c->r[17] + 20);
    *W(c->r[16] + 20) = c->r[6];
    c->r[5] = *B(c->r[17] + 11);
    ARG(0) = 0x08AB2FDCu;
    if (c->r[5] == 0) {
        c->r[5] = *W(c->r[16] + 96);
        c->r[6] = *W(c->r[16] + 104);
        *W(c->r[16] + 96) = 0 - c->r[5];
        *W(c->r[16] + 104) = 0 - c->r[6];
        *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) - 0x10);
    } else {
        *H(c->r[16] + 18) = (uint16_t)((uint32_t)S16(c->r[17] + 18) + 0x10);
    }
    c->r[5] = (uint32_t)S16(c->r[17] + 22) + 0x50;
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    c->r[7] = ARG(0);
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[6] += 5;
    ARG(0) = c->r[16]; c->r[5] = c->r[7];
    f_088D3D94(c);
    c->r[5] = 2;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = 8;
    *B(c->r[16] + 311) = 2;
    *B(c->r[16] + 312) = 8;
    c->r[6] = 0x08AB6018u;
    c->r[5] = (uint32_t)S8((ARG(0) << 1) + c->r[6]);
    *B(c->r[16] + 260) = (uint8_t)c->r[5];
    if ((int32_t)ARG(0) == 0) *B(c->r[16] + 140) = 0x37;
    else if ((int32_t)ARG(0) == 1) *B(c->r[16] + 140) = 0x4B;
    else if ((int32_t)ARG(0) == 2) *B(c->r[16] + 140) = 0x5F;
    ARG(0) = (uint32_t)S8(c->r[17] + 12);
    c->r[5] = 1;
    *B(c->r[16] + 12) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 13);
    c->r[6] = 1;
    *B(c->r[16] + 13) = (uint8_t)ARG(0);
    ARG(0) = *B(c->r[17] + 11);
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = 1;
    *B(c->r[16] + 170) = 1;
    *B(c->r[16] + 171) = 1;
    tail_s0_s1_tails477(c);
}

/* (bird, +88 its owner, the owner's +92 the rival): step 0 set up from the owner (+86 / +164 / +148,
 * 0x10 up, 0x08821330's place) entering 0x1E0 behind or 0x60 ahead by how far the rival is (under 192:
 * facing right), 8 across, +82 11, look +76 of 0x08A8E920; step 1 (until the owner's +539: step 2):
 * flies across until +82 runs out, waits 0x10, then flies off (step 2 at the next run-out); drawn by
 * 0x08821424; later steps 0x08979D40 (s0, s1 and ra kept at +16). */
SFA_FUNC(08978F94, bird_fly_across) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 88);
    c->r[5] = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(ARG(0) + 92);
    if (c->r[5] == 0) {
        *B(c->r[16] + 4) = (uint8_t)(c->r[5] + 1);
        *H(c->r[16] + 86) = *H(ARG(0) + 86);
        c->r[5] = *W(ARG(0) + 164);
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        *W(c->r[16] + 164) = c->r[5];
        ARG(0) = *W(ARG(0) + 148);
        c->r[5] = 2;
        *W(c->r[16] + 148) = ARG(0);
        *B(c->r[16] + 9) = 2;
        *H(c->r[16] + 22) = (uint16_t)(c->r[6] - 0x10);
        ARG(0) = c->r[16]; f_08821330(c);
        *H(c->r[16] + 18) = *H(c->r[2] + 18);
        c->r[5] = (uint32_t)S16(c->r[17] + 18);
        c->r[6] = (uint32_t)S16(c->r[2] + 18);
        c->r[5] = (c->r[5] - c->r[6]) & 0xFFFF;
        c->r[5] = (int32_t)c->r[5] < 192;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] != 0) {
            ARG(0) += 0x1E0;
            *B(c->r[16] + 11) = 0;
        } else {
            c->r[5] = 1;
            ARG(0) -= 0x60;
            *B(c->r[16] + 11) = 1;
        }
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        *W(c->r[16] + 96) = 0x80000;
        c->r[5] = 0xB;
        *H(c->r[16] + 82) = 0xB;
        c->r[5] = *W(0x08A8E920u + 76);
        ARG(0) = c->r[16]; f_0882196C(c);
        ARG(0) = c->r[16]; f_08821424(c);
    } else if (c->r[5] == 1) {
        c->r[6] = 1;
        ARG(0) = (uint32_t)S8(ARG(0) + 539);
        if (ARG(0) != 0) {
            ARG(0) = c->r[5] + 1;
            *B(c->r[16] + 4) = (uint8_t)ARG(0);
            *B(c->r[16] + 5) = 0;
            goto out;
        }
        c->r[7] = (uint32_t)S16(c->r[16] + 82);
        ARG(0) = *B(c->r[16] + 5);
        c->r[7] -= 1;
        if (ARG(0) == 0) {
            *H(c->r[16] + 82) = (uint16_t)c->r[7];
            c->r[5] = c->r[7] << 16;
            c->r[6] = *B(c->r[16] + 11);
            c->r[8] = (uint32_t)((int32_t)c->r[5] >> 16);
            c->r[7] = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 16);
            if (c->r[8] == 0) {
                ARG(0) += 1;
                c->r[8] = 0x78;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                *H(c->r[16] + 82) = 0x78;
            }
            if (c->r[6] == 0) c->r[7] = 0 - c->r[7];
            c->r[7] = c->r[5] + c->r[7];
            *W(c->r[16] + 16) = c->r[7];
        } else if (ARG(0) == c->r[6]) {
            c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[7];
            *H(c->r[16] + 82) = (uint16_t)c->r[7];
            if (c->r[5] == 0) {
                ARG(0) += 1;
                c->r[5] = 0x10;
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
                *H(c->r[16] + 82) = 0x10;
            }
        } else {
            *H(c->r[16] + 82) = (uint16_t)c->r[7];
            ARG(0) = c->r[7] << 16;
            c->r[6] = (uint32_t)((int32_t)ARG(0) >> 16);
            c->r[7] = *B(c->r[16] + 11);
            ARG(0) = *W(c->r[16] + 16);
            if (c->r[6] == 0) {
                c->r[5] += 1;
                *B(c->r[16] + 4) = (uint8_t)c->r[5];
                *B(c->r[16] + 5) = 0;
            }
            c->r[5] = c->r[7] != 0 ? 0xFFF80000u : 0x80000;
            ARG(0) += c->r[5];
            *W(c->r[16] + 16) = ARG(0);
        }
        ARG(0) = c->r[16]; f_08821424(c);
    } else {
        c->r[6] = 1;
        ARG(0) = c->r[16]; f_08979D40(c);
    }
out:
    tail_s0_s1_tails477(c);
}

/* (fighter, +92 the rival): the 0x4E slam (+196 the step): 0 waits (0x08861848) for +77 (negative:
 * 0x0886DEC8; else on, look 7); 1 on +77 the leap (1 across, 4 up, -0x7000); 2 lands (0x08999370 at
 * its floor: +73 clear, +74 set, both shaken 9 / 5); 3 the throw (the rival's +698, 0x13000 across, 8
 * up, -0xB000, +73, 0x0887DD30 0x50, 0x0886B144 0x4E); 4 lands again (+74); 5 0x08864740 on a +75 hit;
 * the waits with 0x08861848 / 0x0886DDCC (s0, s1 and ra kept at +16). */
SFA_FUNC(08995918, slam_4e_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[5] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if ((int32_t)ARG(0) < 0) {
            ARG(0) = c->r[16]; f_0886DEC8(c);
        } else {
            c->r[5] = (uint32_t)S8(c->r[16] + 196) + 1;
            ARG(0) = c->r[16];
            *B(c->r[16] + 196) = (uint8_t)c->r[5];
            c->r[5] = 7;
            f_0886CA2C(c);
            ARG(0) = c->r[16]; f_0886DDCC(c);
        }
        goto out;
    }
    c->r[17] = 1;
    if (ARG(0) == c->r[17]) {
        c->r[6] = 2;
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 196);
            c->r[5] = 0x10000;
            ARG(0) += 1;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *W(c->r[16] + 96) = c->r[5];
            *W(c->r[16] + 100) = 0x40000;
            ARG(0) = 0xFFFF9000u;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = ARG(0);
        }
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else if (ARG(0) == 2) {
        c->r[6] = 2;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != c->r[6]) { ARG(0) = c->r[16]; f_08861848(c); }
        ARG(0) = c->r[16]; f_08999370(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
            if (c->r[5] == 0) {
                c->r[5] = (uint32_t)S8(c->r[16] + 196);
                ARG(0) <<= 16;
                c->r[5] += 1;
                *B(c->r[16] + 196) = (uint8_t)c->r[5];
                *W(c->r[16] + 20) = ARG(0);
                *B(c->r[16] + 73) = 0;
                *B(c->r[16] + 74) = (uint8_t)c->r[17];
                ARG(0) = c->r[16]; f_08861848(c);
                ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 5;
                f_0886E3CC(c);
                ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 5;
                f_0886E3CC(c);
            }
        }
        ARG(0) = c->r[16]; f_0886DDCC(c);
    } else if (ARG(0) == 3) {
        c->r[6] = 3;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        ARG(0) = 0x10000;
        *B(c->r[5] + 698) = (uint8_t)c->r[17];
        ARG(0) += 0x3000;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 100) = 0x80000;
        ARG(0) = 0xFFFF0000u;
        *W(c->r[16] + 104) = 0;
        ARG(0) += 0x5000;
        *W(c->r[16] + 108) = ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[17];
        ARG(0) = c->r[16]; c->r[5] = 0x50;
        f_0887DD30(c);
        ARG(0) = c->r[16]; c->r[5] = 0x4E;
        f_0886B144(c);
    } else if (ARG(0) == 4) {
        c->r[5] = 5;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) == 0) {
            *B(c->r[16] + 74) = (uint8_t)c->r[17];
            ARG(0) = c->r[16]; f_08861848(c);
        }
        ARG(0) = c->r[16]; f_08999370(c);
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            if (ARG(0) == 0) {
                ARG(0) = (uint32_t)S8(c->r[16] + 196);
                *B(c->r[16] + 74) = (uint8_t)c->r[17];
                *B(c->r[16] + 196) = (uint8_t)(ARG(0) + 1);
                ARG(0) = c->r[16]; f_08861848(c);
            }
        }
    } else if (ARG(0) == 5) {
        c->r[5] = 5;
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; f_08864740(c); }
        else { ARG(0) = c->r[16]; f_08861848(c); }
    } else {
        c->r[5] = 5;
        c->r[6] = 3;
    }
out:
    tail_s0_s1_tails477(c);
}

/* (fighter, +92 the rival): the 0x4F hop throw (+196 the step): 0 waits for +77 (set: 0x0886DEC8)
 * then hops (+73, 4 across, 0x48000 up, -0x800 / -0x3800, look 7); 1 lands at its floor (+74), else
 * 0x08999370; 2 the grab (+35 of 0x092E1228 0x16, +82 0x10, +698, 0x0886B68C 0x50, both shaken 9 / 5);
 * 3 after +82 the throw (the rival's +698, 0x0886B144 0x4F, -2 back, 5 up, -0x3C00); 4 lands
 * (0x08999370 at the floor: 0x08864740; +74 on +77) (s0 and ra kept at +16). */
SFA_FUNC(08995B6C, hop_throw_4f_steps) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = *W(c->r[16] + 92);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; f_08861848(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            ARG(0) = c->r[16]; f_08861848(c);
            ARG(0) = c->r[16]; f_0886DEC8(c);
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 196);
            c->r[5] = 1;
            ARG(0) += 1;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *B(c->r[16] + 73) = 1;
            *W(c->r[16] + 96) = 0x40000;
            ARG(0) = 0x48000;
            c->r[5] = 0xFFFFF800u;
            *W(c->r[16] + 100) = ARG(0);
            ARG(0) = 0xFFFFC800u;
            *W(c->r[16] + 104) = c->r[5];
            *W(c->r[16] + 108) = ARG(0);
            ARG(0) = c->r[16]; c->r[5] = 7;
            f_0886CA2C(c);
            ARG(0) = c->r[16]; f_0886DDCC(c);
        }
        goto out;
    }
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        c->r[7] = 2;
        c->r[6] = *W(c->r[16] + 100);
        int landed = 0;
        if ((int32_t)c->r[6] < 0) {
            c->r[6] = (uint32_t)S16(c->r[16] + 132);
            c->r[7] = (uint32_t)S16(c->r[16] + 22);
            c->r[7] = (int32_t)c->r[6] < (int32_t)c->r[7];
            ARG(0) += 1;
            landed = c->r[7] == 0;
        }
        if (landed) {
            c->r[6] <<= 16;
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *W(c->r[16] + 20) = c->r[6];
            *B(c->r[16] + 74) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; f_08861848(c);
            ARG(0) = c->r[16]; f_0886DDCC(c);
        } else {
            ARG(0) = c->r[16]; f_08999370(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 77);
            if (ARG(0) == 0) { ARG(0) = c->r[16]; f_08861848(c); }
            ARG(0) = c->r[16]; f_0886DDCC(c);
        }
    } else if (ARG(0) == 2) {
        c->r[7] = 3;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        c->r[6] = 0x092E1228u;
        ARG(0) = 0x16;
        *B(c->r[6] + 35) = 0x16;
        ARG(0) = 0x10;
        *H(c->r[16] + 82) = 0x10;
        *B(c->r[16] + 698) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[5] = 0x50;
        f_0886B68C(c);
        ARG(0) = c->r[16]; f_0886DDCC(c);
        ARG(0) = c->r[16]; c->r[5] = 9; c->r[6] = 5;
        f_0886E3CC(c);
        ARG(0) = *W(c->r[16] + 92); c->r[5] = 9; c->r[6] = 5;
        f_0886E3CC(c);
    } else if (ARG(0) == 3) {
        c->r[7] = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[8] = c->r[7] << 16;
        *H(c->r[16] + 82) = (uint16_t)c->r[7];
        c->r[7] = (uint32_t)((int32_t)c->r[8] >> 16);
        ARG(0) += 1;
        if (c->r[7] != 0) {
            ARG(0) = c->r[16]; f_0886DDCC(c);
        } else {
            *B(c->r[16] + 196) = (uint8_t)ARG(0);
            *B(c->r[6] + 698) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; c->r[5] = 0x4F;
            f_0886B144(c);
            *W(c->r[16] + 96) = 0xFFFE0000u;
            *W(c->r[16] + 100) = 0x50000;
            ARG(0) = 0xFFFFC400u;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = ARG(0);
        }
    } else if (ARG(0) == 4) {
        c->r[6] = 4;
        ARG(0) = (uint32_t)S8(c->r[16] + 77);
        if (ARG(0) != 0) {
            *B(c->r[16] + 74) = (uint8_t)c->r[5];
            ARG(0) = c->r[16]; f_08861848(c);
        }
        ARG(0) = c->r[16]; f_08999370(c);
        int down = 0;
        if (c->r[2] != 0) {
            ARG(0) = (uint32_t)S16(c->r[16] + 132);
            c->r[5] = (uint32_t)S16(c->r[16] + 22);
            ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
            down = ARG(0) == 0;
        }
        ARG(0) = c->r[16];
        if (down) { f_08864740(c); }
        else { f_08861848(c); }
    } else {
        c->r[6] = 4;
    }
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (screen, round): the mode's caption (0x08A00118 at (0x40, 0x30)) with its two lines (mode 9:
 * 0x08A0012C / 0x08A0013C; 0xF: 0x08A00144; 0x11: 0x08A00160; 0x12: 0x08A00174; others 0x08A00184
 * or, for the round's +79, 0x08A00194; the second 0x08A00154) and its +18 count down: when it runs out
 * +6 on, 30 again, the round's +36 clear and 0x0880AA74 (s0..s2 and ra kept at +32, 0x30 frame). */
SFA_FUNC(088D16EC, mode_caption_countdown) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = (uint32_t)S8(0x08E75910u + 114);
    c->r[6] = 9;
    *W(c->r[29] + 40) = c->r[18];
    *W(c->r[29] + 44) = c->r[31];
    ARG(0) = 0x08A00118u;
    uint32_t a1, a2, x1, x2, r1, r2, r0;
    if (c->r[5] == c->r[6]) {
        a1 = 0x08A0012Cu; x1 = 0x50; r1 = 0x088D1754u; a2 = 0x08A0013Cu; x2 = 0x80; r2 = 0x088D1770u; r0 = 0x088D1738u;
    } else {
        c->r[18] = 0x08A00154u;
        a2 = c->r[18];
        if (c->r[5] == 0xF) { a1 = 0x08A00144u; x1 = 0x50; r1 = 0x088D17BCu; x2 = 0x88; r2 = 0x088D17D4u; r0 = 0x088D17A0u; }
        else if (c->r[5] == 0x11) { a1 = 0x08A00160u; x1 = 0x40; r1 = 0x088D181Cu; x2 = 0x88; r2 = 0x088D1834u; r0 = 0x088D1800u; }
        else if (c->r[5] == 0x12) { a1 = 0x08A00174u; x1 = 0x50; r1 = 0x088D1878u; x2 = 0x90; r2 = 0x088D1890u; r0 = 0x088D185Cu; }
        else { a1 = 0; x1 = 0; r1 = 0; x2 = 0x88; r2 = 0x088D1910u; r0 = 0x088D18ACu; }
    }
    c->r[5] = 2; c->r[6] = 0x40; c->r[7] = 0x30; c->r[8] = 3;
    c->r[31] = r0; f_0880A6CC(c);
    if (r1 == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 79);
        int alt = ARG(0) != 0;
        ARG(0) = alt ? 0x08A00194u : 0x08A00184u;
        c->r[5] = 2; c->r[6] = alt ? 0x60 : 0x50; c->r[7] = 0xA0; c->r[8] = 3;
        c->r[31] = alt ? 0x088D18F8u : 0x088D18D4u; f_0880A6CC(c);
    } else {
        ARG(0) = a1; c->r[5] = 2; c->r[6] = x1; c->r[7] = 0xA0; c->r[8] = 3;
        c->r[31] = r1; f_0880A6CC(c);
    }
    ARG(0) = a2; c->r[5] = 2; c->r[6] = x2; c->r[7] = 0xB0; c->r[8] = 3;
    c->r[31] = r2; f_0880A6CC(c);
    ARG(0) = (uint32_t)S16(c->r[17] + 18) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[17] + 18) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *H(c->r[17] + 6) + 1;
        c->r[5] = 0x1E;
        *H(c->r[17] + 6) = (uint16_t)ARG(0);
        *H(c->r[17] + 18) = 0x1E;
        *B(c->r[16] + 36) = 0;
        f_0880AA74(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

