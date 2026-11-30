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
