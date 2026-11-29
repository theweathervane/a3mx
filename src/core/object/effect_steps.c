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
