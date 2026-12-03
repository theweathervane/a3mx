/* The fight task's screens: a few screens' starts (their set-up, music and own start), the wait for
 * the fighters before the music of the next fight is read ahead, and a stage's turn in a run of
 * fights.
 *
 * (a, b) are the task's step record and the battle record, as everywhere in the fight task. Where the
 * PSP code leaves values in argument registers that the callees may read, they are set the same way
 * (ARG(n) before a call).
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

void f_08821F58(Cpu *c);   /* (1): the screen's set-up */
void f_08808424(Cpu *c);   /* (n) */
void f_0887C6E4(Cpu *c);   /* (n): a piece of music */
void f_08881CF0(Cpu *c);   /* the screen's own start */
void f_0882B4E4(Cpu *c); void f_08881BEC(Cpu *c);
void f_08809934(Cpu *c);   /* (kind, name, list): a sound bank asked for */
void f_08823338(Cpu *c);   /* (kind, n): a piece asked for */
void f_08855AA4(Cpu *c);
void f_0887C724(Cpu *c);   /* (stage): its music */
void f_089E6050(Cpu *c);   /* (music): read ahead */
void f_08824AA0(Cpu *c);

#define BATTLE         0x092E1228u   /* +0 s16: the stage */
#define FIGHTER(n)     (0x092E3EA0u + (uint32_t)(n) * 0x498u)
#define A_STEP         4             /* u16 */
#define A_COUNT        8             /* u16 */
#define A_16           16            /* u16 */
#define STAGE_BITS     0x08A0E200u   /* s8 by stage: its bit in a fighter's +411 */
#define NEXT_BY_STAGE  0x08A0F48Au   /* 42 bytes a stage, one for each character */

/* The screen's step goes on, with `n` at +16. */
static void step_on(gaddr a, uint32_t n) { *H(a + A_STEP) = (uint16_t)(*H(a + A_STEP) + 1); *H(a + A_16) = (uint16_t)n; }

/* (a, b): a screen's start: a's step goes on with 0x1F at +16, b's +81 and +15 cleared and +37 set;
   the screen's set-up, 0x08808424 (4), the music 0x103 and the screen's own start. */
SFA_FUNC(0882B674, screen_start_music_103) {
    gaddr a = ARG(0), b = ARG(1);
    ARG(2) = *H(a + A_STEP) + 1u; ARG(3) = 0x1F;
    step_on(a, 0x1F);
    *B(b + 81) = 0;
    *B(b + 15) = 0;
    *B(b + 37) = 1;
    ARG(0) = 1; f_08821F58(c);
    ARG(0) = 4; f_08808424(c);
    ARG(0) = 0x103; f_0887C6E4(c);
    f_08881CF0(c);
}

/* (a, b): another screen's start: a's step goes on with 3 at +16; what 0x0882B4E4 gives is kept at
   b's +92; with b's +31 set the music 0x101 and 0x08881BEC. */
SFA_FUNC(0882B304, screen_start_music_101) {
    gaddr a = ARG(0), b = ARG(1);
    ARG(2) = 3;
    step_on(a, 3);
    f_0882B4E4(c);
    uint32_t kept = RESULT;
    ARG(0) = (uint32_t)S8(b + 31);
    *W(b + 92) = kept;
    if (ARG(0) == 0) return;
    ARG(0) = 0x101; f_0887C6E4(c);
    f_08881BEC(c);
}

/* (a, b): a third screen's start, as the first with the sound bank "SOSB" (kind 2, its list at
   0x08A01D10) asked for in place of 0x08808424, and b's +4 = -1 at the end. */
SFA_FUNC(089DEF90, screen_start_with_bank) {
    gaddr a = ARG(0), b = ARG(1);
    ARG(1) = *H(a + A_STEP) + 1u; ARG(2) = 0x1F;
    step_on(a, 0x1F);
    *B(b + 81) = 0;
    *B(b + 15) = 0;
    *B(b + 37) = 1;
    ARG(0) = 1; f_08821F58(c);
    ARG(0) = 2; ARG(1) = 0x42534F53u; ARG(2) = 0x08A01D10u; f_08809934(c);
    ARG(0) = 0x103; f_0887C6E4(c);
    f_08881CF0(c);
    ARG(0) = 0xFFFFFFFFu;
    *B(b + 4) = 0xFF;
}

/* (a): the music 0x100, a's step on, and twelve pieces asked for (six of kind 6, six of kind 0x1C);
   the byte at 0x08B01F34 set. */
SFA_FUNC(0883042C, step_music_100_and_pieces) {
    gaddr a = ARG(0);
    static const uint8_t pieces[12][2] = {
        { 6, 0x10 }, { 6, 0x11 }, { 6, 0x12 }, { 6, 0x13 }, { 6, 0x14 }, { 6, 0x19 },
        { 0x1C, 0 }, { 0x1C, 5 }, { 0x1C, 2 }, { 0x1C, 1 }, { 0x1C, 3 }, { 0x1C, 4 },
    };
    ARG(0) = 0x100; f_0887C6E4(c);
    *H(a + A_STEP) = (uint16_t)(*H(a + A_STEP) + 1);
    for (uint32_t i = 0; i < 12; i++) { ARG(0) = pieces[i][0]; ARG(1) = pieces[i][1]; f_08823338(c); }
    ARG(0) = 1; ARG(1) = 0x08B00000u;
    *B(0x08B01F34u) = 1;
}

/* The music of the battle's stage read ahead. */
static void read_music_ahead(Cpu *c) {
    ARG(0) = (uint32_t)S16(BATTLE); f_0887C724(c);
    ARG(0) = RESULT & 0xFF; f_089E6050(c);
}

/* (a, b): waits until none of the four fighters is in state 1 / 7; then a's count goes on (+72, +43
   cleared), b's +15 and +44 cleared, 0x08855AA4, and the next music is read ahead: in the first round
   always, later only with b's +155 set and +63 clear. */
SFA_FUNC(08825404, wait_fighters_then_read_music) {
    gaddr a = ARG(0), b = ARG(1);
    for (int i = 0; i < 4; i++) if (*B(FIGHTER(i) + 4) == 1 && *B(FIGHTER(i) + 5) == 7) return;
    ARG(1) = *H(a + A_COUNT) + 1u;
    *B(a + 72) = 0;
    *H(a + A_COUNT) = (uint16_t)ARG(1);
    *B(a + 43) = 0;
    *B(b + 15) = 0;
    *B(b + 44) = 0;
    f_08855AA4(c);
    if (S16(b + 2) == 0) read_music_ahead(c);
    else if (S8(b + 155) != 0 && S8(b + 63) == 0) read_music_ahead(c);
}

/* (a, b): a stage's turn in a run of fights: the stage (b's +59) has a bit in the player's fighter's
   +411 (the first fighter when a's +57 is odd, else the second). Set already, 0x08824AA0. Else it is
   set, both fighters' +415 = -1, a's count goes on (+72, +43 cleared), b's +15 cleared and b's +66
   taken from NEXT_BY_STAGE: -1 runs 0x08824AA0, anything else starts the music 0x10A, or 0x10B on
   stage 6. */
SFA_FUNC(08824F5C, run_stage_turn) {
    gaddr a = ARG(0), b = ARG(1);
    int32_t bit = S8(STAGE_BITS + (uint32_t)S8(b + 59));
    gaddr fighter = (S8(a + 57) & 1) != 0 ? FIGHTER(0) : FIGHTER(1);
    int32_t seen = S8(fighter + 411);
    ARG(4) = fighter; ARG(3) = (uint32_t)seen; ARG(5) = (uint32_t)(seen & bit); ARG(2) = (uint32_t)(seen | bit);
    if ((seen & bit) != 0) { f_08824AA0(c); return; }
    *B(fighter + 411) = (uint8_t)(seen | bit);
    ARG(2) = 0xFFFFFFFFu;
    *B(FIGHTER(1) + 415) = 0xFF;
    *B(FIGHTER(0) + 415) = 0xFF;
    ARG(3) = *H(a + A_COUNT) + 1u;
    *B(a + 72) = 0;
    *H(a + A_COUNT) = (uint16_t)ARG(3);
    *B(a + 43) = 0;
    int32_t stage = S8(b + 59);
    ARG(3) = (uint32_t)stage;
    *B(b + 15) = 0;
    int32_t next = S8(NEXT_BY_STAGE + (uint32_t)(stage * 42 + S8(fighter + 338)));
    ARG(4) = (uint32_t)next;
    *B(b + 66) = (uint8_t)next;
    if (next == -1) f_08824AA0(c);
    else { ARG(0) = stage == 6 ? 0x10B : 0x10A; f_0887C6E4(c); }
}

void f_0883584C(Cpu *c); void f_088480EC(Cpu *c); void f_088348F8(Cpu *c);

/* (game, battle): while the game's +89 is set, the menu's frame: 0x0883584C with its +138 set,
   0x088480EC (battle, game) in mode 2, else 0x088348F8. */
SFA_FUNC(08828B88, menu_frame_by_mode) {
    gaddr game = ARG(0), battle = ARG(1);
    if (S8(game + 89) == 0) return;
    ARG(2) = battle;
    if (S8(game + 138) != 0) { ARG(0) = game; ARG(1) = battle; f_0883584C(c); }
    else if (S8(game + 114) == 2) { ARG(0) = battle; ARG(1) = game; f_088480EC(c); }
    else { ARG(0) = game; ARG(1) = battle; f_088348F8(c); }
}

/* ---- a fight's start and frame, and a player's next opponent ---------------------------------- */

void f_0882F194(Cpu *c);   /* (a, b, fighter, g): its side's place for the next fight */
void f_0882FFE4(Cpu *c);   /* (a, b): the list's next entry */
void f_08831A78(Cpu *c);   /* (b, character) */
void f_0882FEB8(Cpu *c);   /* (a, b, fighter, g): the first the list allows */
void f_08821FC8(Cpu *c); void f_088317B4(Cpu *c); void f_088967C4(Cpu *c);
void f_0881CEF4(Cpu *c);   /* (n, 1) */
void f_08819144(Cpu *c);
void f_088969BC(Cpu *c);   /* (n, 0x14, 0xA) */
void f_08812DDC(Cpu *c);   /* (list): its buffers freed */
void f_08815D60(Cpu *c);   /* fighters_select_slots */
void f_088131E0(Cpu *c);   /* (f, f, f): the fighters of a fight of two against one */
void f_08814D94(Cpu *c); void f_08819984(Cpu *c);
void f_088D7C1C(Cpu *c);   /* (): a continuing match */
void f_08837690(Cpu *c); void f_0883771C(Cpu *c); void f_08887AFC(Cpu *c); void f_0880B6CC(Cpu *c);
void f_088961DC(Cpu *c);
void rt_call_indirect(Cpu *c, uint32_t addr);

#define B_LAYOUT_AT    56            /* y + 56, s16: the line-up (BATTLE + 56) */
#define FIGHT_STEPS    0x08A27318u   /* by x + 10 */
#define FIGHTER_BLOCKS ((const gaddr[4]){ 0x0951CE68u, 0x0951D910u, 0x0951E3B8u, 0x0951EE60u })

/* (a, b, fighter, g): a person's next opponent (nothing for the computer): its side's place for the
   next fight, then by the mode (b + 79): 7, 8 and 10 the list's next entry and 0x08831A78 (b, 0); 6
   the same with fighter 3's character; the others the first the list allows. */
SFA_FUNC(0882FD70, next_opponent_by_mode) {
    gaddr a = ARG(0), b = ARG(1), fighter = ARG(2);
    uint32_t g = ARG(3);
    if (S8(fighter + 373) != 0) return;
    ARG(0) = a; ARG(1) = b; ARG(2) = fighter; ARG(3) = g; f_0882F194(c);
    int32_t mode = S8(b + 79);
    if (mode == 7 || mode == 8 || mode == 0xA || mode == 6) {
        ARG(0) = a; ARG(1) = b; f_0882FFE4(c);
        ARG(0) = b; ARG(1) = mode == 6 ? (uint32_t)(int32_t)S8(FIGHTER(2) + 338) : 0; f_08831A78(c);
    } else { ARG(0) = a; ARG(1) = b; ARG(2) = fighter; ARG(3) = g; f_0882FEB8(c); }
}

/* The three parts of the screen every frame of a fight. */
static void screen_parts(Cpu *c) { f_08837690(c); f_0883771C(c); f_08887AFC(c); }

/* (x, y): a fight. The first time (x + 8): its counters cleared (x + 10, + 20, + 22, + 43, + 72, y +
   81), 0x08821FC8, the fights through lists (y + 155) take their first fighters, the stage set up
   (0x088967C4, 0x0881CEF4 with y's +102, 0x08819144, 0x088969BC with eleven times the stage plus
   0x101), and unless x's +38 is set list 0x13 freed, the four fighters given their blocks (+416) and
   the fighters of the line-up started: 0 by fighters_select_slots, the others by 0x088131E0 with the
   three taking part; then 0x08814D94 (0) and 0x08819984 (0). Afterwards the step from FIGHT_STEPS (by
   x + 10), and the screen's parts unless a continuing match says so while x's +145 is set.
   0x0880B6CC ends both. */
SFA_FUNC(088961DC, fight_frame) {
    uint32_t back = c->r[31];   /* the return address comes back as the PSP code leaves it */
    gaddr x = ARG(0), y = ARG(1);
    if (*H(x + 8) != 0) {
        uint32_t step = *W(FIGHT_STEPS + ((uint32_t)*H(x + 10) << 2));
        ARG(0) = x; ARG(1) = y; ARG(2) = step;
        rt_call_indirect(c, step);
        f_088D7C1C(c);
        if (RESULT == 0 || S8(x + 145) == 0) screen_parts(c);
    } else {
        *H(x + 8) = 1;
        *H(x + 20) = 0;
        *B(y + 81) = 0;
        *B(x + 72) = 0;
        *B(x + 43) = 0;
        *H(x + 22) = 0; *H(x + 20) = 0; *H(x + 10) = 0;
        ARG(0) = 0; f_08821FC8(c);
        if (S8(y + 155) != 0) { ARG(0) = x; ARG(1) = y; f_088317B4(c); }
        else ARG(0) = x;
        f_088967C4(c);
        ARG(0) = (uint32_t)(int32_t)S16(y + 102); ARG(1) = 1; f_0881CEF4(c);
        f_08819144(c);
        uint32_t stage = (uint32_t)(int32_t)S16(BATTLE + 102);
        ARG(0) = stage * 11 + 0x101; ARG(1) = 0x14; ARG(2) = 0xA; f_088969BC(c);
        if (S8(x + 38) == 0) {
            ARG(0) = 0x13; f_08812DDC(c);
            for (int i = 0; i < 4; i++) *W(FIGHTER(i) + 416) = FIGHTER_BLOCKS[i];
            int32_t layout = S16(y + B_LAYOUT_AT);
            if (layout == 0) {
                ARG(0) = FIGHTER(3); ARG(1) = FIGHTER(2); ARG(2) = FIGHTER(3); ARG(3) = FIGHTER(0);
                f_08815D60(c);
            } else if (layout >= 1 && layout <= 3) {
                static const int three[3][3] = { { 0, 2, 3 }, { 1, 2, 3 }, { 0, 1, 2 } };
                const int *f = three[layout - 1];
                ARG(0) = FIGHTER(f[0]); ARG(1) = FIGHTER(f[1]); ARG(2) = FIGHTER(f[2]); f_088131E0(c);
            }
            ARG(0) = 0; f_08814D94(c);
            ARG(0) = 0; f_08819984(c);
        }
    }
    f_0880B6CC(c);
    c->r[31] = back;
}

/* The same, straight through (keeping the return address, as the PSP code does). */
SFA_FUNC(088243E8, fight_frame_framed) { uint32_t back = c->r[31]; f_088961DC(c); c->r[31] = back; }

/* ---- the fight task's step ------------------------------------------------------------------------- */

void f_088D5E44(Cpu *c);   /* (): 1 in a network session */
void f_08832C28(Cpu *c);   /* (game, battle): the network fight's step */
void f_0883A388(Cpu *c);   /* (game, battle): the set-up */
void f_0883D368(Cpu *c);   /* (2, 0): the fight's sub-step */
void f_08823970(Cpu *c); void f_0880A39C(Cpu *c); void f_08823BEC(Cpu *c);

/* (game, battle): in a session the network fight's step; else by the game's +4: 0 the set-up; 1 the
   fight's sub-step until +10, then 2; 2 back to 0 with 0x08823970 and 0x0880A39C; 3 to +2 = 2 / +4 = 5
   with +56 and +41 cleared and 0x08823BEC. Keeps the caller's return address, as a task step does. */
SFA_FUNC(08837B90, fight_task_step) {
    gaddr game = ARG(0), battle = ARG(1);
    uint32_t back = c->r[31];
    f_088D5E44(c);
    if (RESULT != 0) { ARG(0) = game; ARG(1) = battle; f_08832C28(c); }
    else switch (*H(game + 4)) {
    case 0: ARG(0) = game; ARG(1) = battle; f_0883A388(c); break;
    case 1:
        if (*H(game + 10) != 0) *H(game + 4) = 2;
        else { ARG(0) = 2; ARG(1) = 0; f_0883D368(c); }
        break;
    case 2:
        *H(game + 4) = 0;
        ARG(0) = game; ARG(1) = battle; f_08823970(c);
        f_0880A39C(c);
        break;
    case 3:
        *H(game + 2) = 2; *H(game + 4) = 5; *B(game + 56) = 0; *B(game + 41) = 0;
        ARG(0) = game; ARG(1) = battle; f_08823BEC(c);
        break;
    }
    c->r[31] = back;
}

/* ---- the fighters' extra pictures, a record's frame calls ------------------------------------------ */


void f_0880D68C(Cpu *c);   /* (fighter): its extra pictures */
void f_0880A39C(Cpu *c); void f_08821FC8(Cpu *c); void f_08896DE8(Cpu *c); void f_088967C4(Cpu *c);
void f_08896808(Cpu *c);

#define PICTURES_OFF   0x08E7602Cu   /* a word: set, no extra pictures */

/* Each frame, unless the battle's +36 or PICTURES_OFF: the four fighters' extra pictures. */
SFA_FUNC(0880D62C, fighters_extra_pictures) {
    if ((S8(0x092E1228u + 36) | *W(PICTURES_OFF)) != 0) { ARG(0) = 0x092E0000u; return; }
    for (uint32_t side = 0; side < 4; side++) CALL1(f_0880D68C, fighter_at(side));
}

/* (record, x): its +6 counted, then 0x0880A39C, 0x08821FC8, 0x08896DE8 for the two players, 0x088967C4
   and 0x08896808 (x). */
SFA_FUNC(08893D94, record_frame_calls) {
    gaddr record = ARG(0);
    uint32_t x = ARG(1);
    ARG(1) = (uint16_t)(*H(record + 6) + 1);
    *H(record + 6) = (uint16_t)ARG(1);
    f_0880A39C(c);
    f_08821FC8(c);
    CALL1(f_08896DE8, fighter_at(0));
    CALL1(f_08896DE8, fighter_at(1));
    f_088967C4(c);
    CALL1(f_08896808, x);
}

/* ---- a screen's start in black, the flash a fighter asks for --------------------------------------- */

void f_08821F58(Cpu *c);
void f_0882E264(Cpu *c);   /* (colour): the screen's colour */

#define F_ASKS_FLASH   590           /* s8 */
#define NET_PICK       0x09523C98u   /* s8 */

/* (x, y): a screen starts: x's +6 on, its counters cleared, y's +15 and +42 and x's +125 set, and x's
   +47 the link's pick in mode 7 (or with x's +137 and y's +5 set); then 0x08821F58 and black. */
SFA_FUNC(08826EC4, screen_start_black) {
    gaddr x = ARG(0), y = ARG(1);
    *H(x + 22) = 0;
    *H(x + 6) = (uint16_t)(*H(x + 6) + 1);
    *H(x + 20) = 0; *H(x + 18) = 0; *H(x + 10) = 0; *H(x + 8) = 0;
    *B(y + 42) = 1; *B(y + 15) = 1;
    *B(x + 125) = 1;
    if (S8(x + 114) == 7) {
        ARG(2) = 7; ARG(1) = (uint32_t)(int32_t)S8(NET_PICK);
        *B(x + 47) = (uint8_t)ARG(1);
    } else {
        ARG(2) = (uint32_t)(int32_t)S8(x + 137);
        if (ARG(2) != 0) {
            ARG(1) = 0x09520000u;
            if (S8(y + 5) != 0) { ARG(1) = (uint32_t)(int32_t)S8(NET_PICK); *B(x + 47) = (uint8_t)ARG(1); }
        }
    }
    f_08821F58(c);
    CALL1(f_0882E264, 0);
}

/* (-, y): the flash the fighters ask for: it starts when none runs (y + 96) and y's +36 is clear
   (+36 = -1, +43 = 0xB, the asks kept, 0xF frames at +97, the screen white); when the frames are out
   +36, +96 and the four fighters' asks are cleared and the screen is black again. */
SFA_FUNC(0882E28C, fight_flash) {
    gaddr y = ARG(1);
    uint32_t asked = 0;
    for (uint32_t side = 0; side < 4; side++) asked |= (uint32_t)(int32_t)S8(fighter_at(side) + F_ASKS_FLASH);
    if (asked == 0) return;
    if (S8(y + 96) == 0) {
        if (S8(y + 36) != 0) return;
        *B(y + 36) = 0xFF; *B(y + 43) = 0xB;
        *B(y + 96) = (uint8_t)asked; *B(y + 97) = 0xF;
        CALL1(f_0882E264, 0xFF);
    }
    int8_t left = (int8_t)(S8(y + 97) - 1);
    *B(y + 97) = (uint8_t)left;
    if (left >= 0) return;
    *B(y + 36) = 0; *B(y + 96) = 0;
    for (uint32_t side = 0; side < 4; side++) *B(fighter_at(side) + F_ASKS_FLASH) = 0;
    CALL1(f_0882E264, 0);
}

/* ---- a mode screen's start, the VS screen's start ------------------------------------------------ */

void f_08814260(Cpu *c); void f_08822EAC(Cpu *c); void f_08823338(Cpu *c);
void f_088D7EA0(Cpu *c);   /* (1 / 0): around the VS screen's loading */
void f_089E0C24(Cpu *c);   /* (texture): freed */
void f_088075F8(Cpu *c);   /* (file, 0, 0): loaded */
void f_088054F0(Cpu *c);   /* (1): a frame's wait */

#define RECORD_PICKED  0x08A05894u   /* s32: the player record picked, or below 0 */
#define PLAYER_RECORDS 0x09519588u   /* 0x354 bytes each */
#define RECORD_SIZE    0x354u
#define RECORD_IN_USE  0x0951CAD0u
#define MODE_BYTES     0x09524A28u   /* four bytes, then a u16 at +8 */
#define SCREEN_TABLES  0x08A05AA8u   /* three 0x2F8-byte tables of 34 20-byte entries; +8 the character */
#define TABLE_SIZE     0x2F8u
#define TABLE_SHOWN    0x09357C00u   /* s8 */
#define TEXTURES_FREED 0x08E75C54u   /* u16: set once 0xE0 - 0xE5 have been used */
#define SOUND_SLOT     0x08E76084u   /* u8: the slot in use */
#define SOUND_SLOTS    0x08E76088u   /* 216 bytes each */
#define FILES          0x08A03140u   /* +72 the VS screen's file, +384 the music by character */
#define LOAD_STATE     0x08E76068u   /* +4 set once loaded */
#define TILE_BUFFERS   0x08A056D4u   /* by list */
#define PALETTE_BUFFERS_VS 0x08A0577Cu

/* (screen): with a player record picked it is copied in; step 2, 0x08814260, sounds 6 / 0x10 - 0x14,
   6 / 0x19 and 0x10 / 4, five objects of list 0x9A (kinds 0, 1, 1, 1, 2 with +10 = 0, 0, 1, 2, 0), the
   mode bytes -1 / 0 / 3 / 0 and their count, +14 and +193 cleared. */
SFA_FUNC(08832C5C, mode_screen_start) {
    gaddr screen = ARG(0);
    int32_t picked = (int32_t)*W(RECORD_PICKED);
    ARG(0) = (uint32_t)picked;
    if (picked >= 0) {
        gaddr from = PLAYER_RECORDS + (uint32_t)picked * RECORD_SIZE;
        for (uint32_t i = 0; i < RECORD_SIZE; i += 4) *W(RECORD_IN_USE + i) = *W(from + i);
        ARG(0) = RECORD_IN_USE + 0x350;
    }
    *H(screen + 4) = 2;
    f_08814260(c);
    static const uint8_t sounds[7][2] = { {6, 0x10}, {6, 0x11}, {6, 0x12}, {6, 0x13}, {6, 0x14}, {6, 0x19}, {0x10, 4} };
    for (int i = 0; i < 7; i++) { ARG(0) = sounds[i][0]; ARG(1) = sounds[i][1]; f_08823338(c); }
    static const uint8_t kinds[5] = { 0, 1, 1, 1, 2 }, tens[5] = { 0, 0, 1, 2, 0 };
    for (int i = 0; i < 5; i++) { ARG(0) = 0x9A; ARG(1) = kinds[i]; f_08822EAC(c); *B(RESULT + 10) = tens[i]; }
    *B(MODE_BYTES) = 0xFF; *B(MODE_BYTES + 3) = 0; *B(MODE_BYTES + 1) = 0; *B(MODE_BYTES + 2) = 3;
    *H(MODE_BYTES + 8) = 0;
    *H(screen + 14) = 0;
    *B(screen + 193) = 0;
}

/* The VS screen's start, between 0x088D7EA0 (1) and (0): the table with an entry marked (+15) is the
   one shown, and its +8 the character; the textures 0xE0 - 0xE5 freed if they were used; the sound
   slot's flags cleared; lists 22 and 23 take their kept buffers; the screen's file and the character's
   music (0x13 as 0x11, 0x25 as 0x15) loaded, and a wait until loading is done. */
SFA_FUNC(08814B88, vs_screen_start) {
    uint32_t back = return_address(c);   /* it waits for frames: its own frame, and the caller's return address back */
    frame_alloc(c, 0x30);
    ARG(0) = 1; f_088D7EA0(c);
    uint32_t used = *H(TEXTURES_FREED);
    for (uint32_t t = 0; t < 3; t++) {
        gaddr entry = SCREEN_TABLES + TABLE_SIZE * t;
        for (int j = 0; j < 34; j++, entry += 20)
            if (S8(entry + 15) != 0) { *B(TABLE_SHOWN) = (uint8_t)t; break; }
    }
    uint32_t character = *B(SCREEN_TABLES + TABLE_SIZE * (uint32_t)S8(TABLE_SHOWN) + 8);
    if (used != 0) for (uint32_t i = 0; i < 6; i++) { ARG(0) = i + 0xE0; f_089E0C24(c); }
    *H(TEXTURES_FREED) = 1;
    gaddr slot = SOUND_SLOTS + 216u * *B(SOUND_SLOT);
    *B(slot + 202) = 0; *B(slot + 203) = 0; *H(slot + 208) = 0; *B(slot + 204) = 0;
    *W(list_pictures_at(22)) = *W(list_pictures_kept_at(22));
    *W(list_tiles_at(22)) = *W(TILE_BUFFERS + 4 * 22);
    ARG(0) = *W(FILES + 72); ARG(1) = 0; ARG(2) = 0; f_088075F8(c);
    *W(list_pictures_at(23)) = *W(list_pictures_kept_at(23));
    *W(list_tiles_at(23)) = *W(TILE_BUFFERS + 4 * 23);
    *W(list_palettes_at(23)) = *W(PALETTE_BUFFERS_VS + 4 * 23);
    if (character == 0x13) character = 0x11;
    else if (character == 0x25) character = 0x15;
    ARG(0) = *W(FILES + 384 + (character << 2)); ARG(1) = 0; ARG(2) = 0; f_088075F8(c);
    while (*B(LOAD_STATE + 4) == 0) { ARG(0) = 1; f_088054F0(c); }
    ARG(0) = 0; f_088D7EA0(c);
    frame_free(c, 0x30);
    set_return_address(c, back);
}

/* ---- the run's lines ---------------------------------------------------------------------------- */

void f_0883323C(Cpu *c);   /* (game, battle, fighter, x, y): a fighter's line drawn */

/* (game, battle): in the fight proper (the game's first three words 1, 2, 3) both first fighters'
   +412 cleared, and unless the battle's +36 the side the game's +53 names gets it set; then unless the
   battle's +23 the two lines drawn, fighter 1's at (0x128, 0xE4) and fighter 2's at (0x14, 0x34). */
SFA_FUNC(08832898, run_lines) {
    gaddr game = ARG(0), battle = ARG(1);
    if (!(*H(game) == 1 && *H(game + 2) == 2 && *H(game + 4) == 3)) return;
    *B(fighter_at(0) + 412) = 0; *B(fighter_at(1) + 412) = 0;
    if (S8(battle + 36) == 0) *B(fighter_at((S8(game + 53) & 1) ? 0 : 1) + 412) = 1;
    if (S8(battle + 23) != 0) return;
    ARG(0) = game; ARG(1) = battle; ARG(2) = fighter_at(0); ARG(3) = 0x128; ARG(4) = 0xE4; f_0883323C(c);
    ARG(0) = game; ARG(1) = battle; ARG(2) = fighter_at(1); ARG(3) = 0x14; ARG(4) = 0x34; f_0883323C(c);
}

/* ---- a game mode's start and its first screen ---------------------------------------------------- */

void f_0887C6E4(Cpu *c);   /* (n): the music n */
void f_08896808(Cpu *c); void f_0880A39C(Cpu *c); void f_08821FC8(Cpu *c); void f_088967C4(Cpu *c);
void f_08896DE8(Cpu *c); void f_0889682C(Cpu *c); void f_08837690(Cpu *c); void f_0883771C(Cpu *c);
void f_0880B6CC(Cpu *c); void f_0882E264(Cpu *c); void f_08814320(Cpu *c); void f_0881CE4C(Cpu *c);
void f_089E11C8(Cpu *c); void f_088969BC(Cpu *c); void f_0882E0D0(Cpu *c); void f_088D7C1C(Cpu *c);
void f_08896B8C(Cpu *c); void f_088939DC(Cpu *c); void f_08893F38(Cpu *c);

#define MODE_COLOURS   0x092D9E20u   /* a pointer: 0x200 bytes of colours */
#define PALETTE_RAM_FS 0x092DF980u
#define PALETTES_DIRTY_FS 0x092E0980u
#define MODE_BYTES_49  0x08A26F60u   /* 49 bytes, set from the 49 after them */
#define MODE_HIDDEN_6  0x08A26FC2u   /* six of them made -1 */
#define MODE_RECORDS   0x08A28418u   /* 6 bytes each: +4 and +286 a u16 */

/* The game's counters for a mode's first screen. */
static void mode_counters(gaddr game) {
    *H(game + 10) = 0; *H(game + 8) = 0; *H(game + 18) = 0; *H(game + 20) = 1; *H(game + 22) = 0;
    *B(game + 72) = 0; *B(game + 43) = 0;
}

/* (game, battle): the mode's first screen. Its first part plays the music 0x100, waits 16 frames, sets
   the game's counters and makes the screen with both first fighters; later parts count the wait down,
   and at its end the game's step goes on. */
SFA_FUNC(08893F38, mode_first_screen) {
    gaddr game = ARG(0), battle = ARG(1);
    uint32_t back = return_address(c);   /* the screen's set-up may wait: its own frame, and the caller's return address back */
    frame_alloc(c, 0x20);
    ARG(2) = *H(game + 6);
    if (*H(game + 6) == 0) {
        ARG(0) = 0x100; f_0887C6E4(c);
        *H(game + 6) = (uint16_t)(*H(game + 6) + 1);
        *H(game + 16) = 0x10;
        mode_counters(game);
        *B(game + 39) = 0;
        ARG(0) = battle; f_08896808(c);
        f_0880A39C(c); f_08821FC8(c); f_088967C4(c);
        ARG(0) = fighter_at(0); f_08896DE8(c);
        ARG(0) = fighter_at(1); f_08896DE8(c);
        f_0889682C(c); f_08837690(c); f_0883771C(c); f_0880B6CC(c);
    } else {
        int16_t left = (int16_t)(S16(game + 16) - 1);
        *H(game + 16) = (uint16_t)left;
        if (left == 0) { *H(game + 18) = 0; *H(game + 4) = (uint16_t)(*H(game + 4) + 1); *H(game + 16) = 0; *H(game + 6) = 0; }
    }
    frame_free(c, 0x20);
    set_return_address(c, back);
}

/* (game, battle): a mode's start: the screens before put away, the stage for the battle's +102 loaded,
   its colours copied in, voice 0x6A1, the 49 mode bytes set with six made -1, and twelve words of 0x4000
   in the mode records. Then one of two routines by the link's state; with the game's +39 the first
   screen at once, else the game's counters set and the music 0x100. */
SFA_FUNC(08893BE8, mode_start) {
    gaddr game = ARG(0), battle = ARG(1);
    uint32_t back = return_address(c);   /* the stage's load may wait: its own frame, and the caller's return address back */
    frame_alloc(c, 0x20);
    *B(game + 145) = 0;
    ARG(0) = 0; f_0882E264(c);
    f_08814320(c);
    f_08814260(c);
    ARG(0) = (uint32_t)S16(battle + 102); ARG(1) = 1; f_0881CE4C(c);
    ARG(0) = PALETTE_RAM_FS; ARG(1) = *W(MODE_COLOURS); ARG(2) = 0x200; f_089E11C8(c);
    *W(PALETTES_DIRTY_FS) = 1;
    ARG(0) = 0x6A1; ARG(1) = 0x24; ARG(2) = 8; f_088969BC(c);
    *B(game + 56) = 1; *B(game + 134) = 0;
    f_0882E0D0(c);
    for (uint32_t i = 0; i < 49; i++) *B(MODE_BYTES_49 + i) = *B(MODE_BYTES_49 + 49 + i);
    for (uint32_t i = 0; i < 6; i++) {
        gaddr record = MODE_RECORDS + 6 * i;
        *H(record + 4) = 0x4000;
        *B(MODE_BYTES_49 + (uint32_t)S8(MODE_HIDDEN_6 + i)) = 0xFF;
        *H(record + 286) = 0x4000;
    }
    f_088D7C1C(c);
    ARG(0) = game;
    if (RESULT != 0) f_08896B8C(c); else f_088939DC(c);
    if (S8(game + 39) != 0) {
        *H(game + 4) = (uint16_t)(*H(game + 4) + 1);
        ARG(0) = game; ARG(1) = battle; f_08893F38(c);
    } else {
        *H(game + 6) = (uint16_t)(*H(game + 6) + 1);
        mode_counters(game);
        *H(game + 16) = 0;
        ARG(0) = 0x100; f_0887C6E4(c);
    }
    frame_free(c, 0x20);
    set_return_address(c, back);
}

/* ---- a screen's timed way out ----------------------------------------------------------------- */

void f_089DF164(Cpu *c); void f_089DF1E0(Cpu *c);

/* (screen, b): once 0x089DF1E0 says so, or its wait (+16) runs out, the next step and 0x089DF164. */
SFA_FUNC(089DF0F8, screen_timed_quit) {
    gaddr screen = ARG(0), b = ARG(1);
    f_089DF1E0(c);
    int out = RESULT != 0;
    if (!out) {
        int16_t left = (int16_t)(S16(screen + 16) - 1);
        *H(screen + 16) = (uint16_t)left;
        out = left < 0;
    }
    if (!out) return;
    *H(screen + 4) = (uint16_t)(*H(screen + 4) + 1);
    ARG(0) = screen; ARG(1) = b; f_089DF164(c);
}

/* ---- a screen's step with the object lists ---- */

#define G_STEP_FS      4             /* u16 */
#define LIST_SCREEN_STEPS 0x08A381F0u   /* by the screen's +4 */

void f_08819144(Cpu *c);   /* (): the VS backdrop drawn */

/* (screen): its step, the object lists 1, 4 and 3, the frame's end, and the VS backdrop while
   GAME + 4 is set. */
SFA_FUNC(088BBFA0, screen_step_lists_vs) {
    uint32_t back = return_address(c);
    frame_alloc(c, 0x20);
    gaddr screen = ARG(0);
    gaddr step = *W(LIST_SCREEN_STEPS + (uint32_t)*H(screen + 4) * 4);
    ARG(1) = step; ARG(2) = LIST_SCREEN_STEPS;
    rt_call_indirect(c, step);
    f_08837690(c); f_0883771C(c); f_08887AFC(c); f_0880B6CC(c);
    if (*H(0x08E75910u + G_STEP_FS) != 0) f_08819144(c);
    frame_free(c, 0x20);
    set_return_address(c, back);
}

/* ---- a frame by screen ---- */

#define G_PAUSED_145   145
#define B_SKIP_23      23
#define FRAME_SCREENS  0x08A3F310u   /* the screens' routines by GAME + 4 */

void f_088379B8(Cpu *c);   /* (): the object list 2 */
void f_0881DF10(Cpu *c);   /* (): the fight's effects */

/* (game, battle): a frame by screen: in mode 6 on screen 0 only that screen's routine; else, unless
   paused or the battle skips it, the screen's routine and the three object lists; then the fight's
   effects (not in mode 6) and the frame's end. The screens may wait for frames, so the caller's return
   address and the frame stay as the PSP code has them. */
SFA_FUNC(088E9DD8, frame_by_screen) {
    gaddr game = ARG(0), battle = ARG(1);
    uint32_t back = return_address(c);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 24)) = back;
    if (S8(game + 114) == 6 && *H(game + 4) == 0) {
        ARG(0) = game; ARG(1) = battle; ARG(2) = battle;
        rt_call_indirect(c, *W(FRAME_SCREENS));
    } else {
        if (S8(game + G_PAUSED_145) == 0 && S8(battle + B_SKIP_23) == 0) {
            ARG(0) = game; ARG(1) = 0;
            rt_call_indirect(c, *W(FRAME_SCREENS + *H(game + 4) * 4));
            f_08837690(c); f_088379B8(c); f_08887AFC(c);
        }
        if (S8(game + 114) != 6) f_0881DF10(c);
        f_0880B6CC(c);
    }
    frame_free(c, 0x20);
    set_return_address(c, back);
}

/* ---- the fight hidden and shown, by the clear colour ---- */

void f_089E0B64(Cpu *c); void f_0882E264(Cpu *c);

/* (colour): the clear colours all the colour, made opaque. */
SFA_FUNC(0882E264, colour_set_opaque) {
    uint32_t colour = ARG(0) | 0xFF000000u;
    ARG(0) = colour; ARG(1) = colour; ARG(2) = colour; f_089E0B64(c);
}

/* The fight hidden: BATTLE +36 = -1, +43 = 0xB, the four fighters' +1 cleared, the colour white. */
SFA_FUNC(0882E138, fight_off_white) {
    *B(BATTLE + 36) = 0xFF;
    *B(BATTLE + 43) = 0xB;
    for (uint32_t n = 0; n < 4; n++) *B(FIGHTER(n) + 1) = 0;
    ARG(0) = 0x00FFFFFFu; f_0882E264(c);
}

/* The fight shown: BATTLE +36 from -1 to 0, the four fighters' +1 set, the colour black. */
SFA_FUNC(0882E1A0, fight_on_black) {
    if (S8(BATTLE + 36) == -1) *B(BATTLE + 36) = 0;
    for (uint32_t n = 0; n < 4; n++) *B(FIGHTER(n) + 1) = 1;
    ARG(0) = 0; f_0882E264(c);
}


void f_0882E264(Cpu *c);

/* (obj): the round state at 0x092E1228 gets -1 at +36 and 11 at +43; the object's +1 is cleared. */
SFA_FUNC(0882E208, round_state_reset_36_43) {
    *B(0x092E1228u + 36) = 0xFF;
    *B(0x092E1228u + 43) = 11;
    *B(ARG(0) + 1) = 0;
}

/* (obj): its +20 count one down; below zero its step (+8, a half-word) goes one up. */
SFA_FUNC(08827080, count_20_then_next_step) {
    ARG(1) = (uint32_t)S16(ARG(0) + 20) - 1u;
    ARG(2) = ARG(1) << 16;
    *H(ARG(0) + 20) = (uint16_t)ARG(1);
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 16);
    if ((int32_t)ARG(1) >= 0) return;
    ARG(1) = *H(ARG(0) + 8) + 1u;
    *H(ARG(0) + 8) = (uint16_t)ARG(1);
}

/* (obj): the round state's (0x092E1228) +36 cleared when it is -1, the object's +1 = 1, then
   0x0882E264 (0) (0x20 frame). */
SFA_FUNC(0882E228, round_36_reset_then_2e264) {
    frame_ra_in(c);
    ARG(1) = 0x092E1228u;
    ARG(3) = (uint32_t)S8(0x092E1228u + 36);
    ARG(2) = 0xFFFFFFFFu;
    if (ARG(3) == 0xFFFFFFFFu) *B(0x092E1228u + 36) = 0;
    ARG(1) = 1;
    *B(ARG(0) + 1) = 1;
    ARG(0) = 0;
    call(c, f_0882E264, 0x0882E258u);
    frame_out(c);
}



/* (obj, rec): the rec's +12 = 1 when the fighter of the obj's side (+53 bit 0) has +337 set, else 2. */
SFA_FUNC(08838264, rec_12_by_side) {
    ARG(0) = (uint32_t)S8(ARG(0) + 53) & 1u;
    ARG(0) = ARG(0) == 0 ? 0x092E4338u : 0x092E3EA0u;
    ARG(0) = (uint32_t)S8(ARG(0) + 337);
    ARG(0) = ARG(0) != 0 ? 1 : 2;
    *B(ARG(1) + 12) = (uint8_t)ARG(0);
}



/* (fighter, obj): when the settings at 0x09517A78 have +857 set and bits 0..4 of +858 all set: with
 * +856 at 5 (or below 5 with the word +8 of the side block for the fighter's +53 bit 0 (0x0935887C clear,
 * 0x09358528 set) under 0x2DC6C0) the obj's +150 cleared (set to 1 at 5), its +70 = 1 and the side
 * block's +58 = 1 (leaf). */
SFA_FUNC(088384B4, by_settings_flag_150_70) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    ARG(3) = 0x09517A78u;
    ARG(2) = (uint32_t)S8(ARG(3) + 857);
    t1 = set_reg(c, R_T1, 0);
    if (ARG(2) == 0) return;
    t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(3) + 858));
    ARG(2) = 1;
    t2 = set_reg(c, R_T2, 1);
    for (;;) {
        t2 = set_reg(c, R_T2, t0 & t2);
        t1 = set_reg(c, R_T1, t1 + 1);
        if (t2 == 0) return;
        t2 = set_reg(c, R_T2, (int32_t)t1 < 5);
        int more = t2 != 0;
        t2 = set_reg(c, R_T2, ARG(2) << (t1 & 31));
        if (!more) break;
    }
    ARG(0) = (uint32_t)S8(ARG(0) + 53);
    t0 = set_reg(c, R_T0, 0x09360000u);
    t1 = set_reg(c, R_T1, ARG(0) & 1);
    ARG(0) = t1 == 0 ? 0x0935887Cu : 0x09358528u;
    t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(3) + 856));
    t0 = set_reg(c, R_T0, (int32_t)t0 < 5);
    if (t0 == 0) {
        *B(ARG(1) + 150) = 0;
    } else {
        t0 = set_reg(c, R_T0, *W(ARG(0) + 8));
        t1 = set_reg(c, R_T1, 0x2DC6C0);
        t0 = set_reg(c, R_T0, t0 < t1);
        if (t0 == 0) return;
        *B(ARG(1) + 150) = 0;
    }
    ARG(3) = (uint32_t)S8(ARG(3) + 856);
    t0 = set_reg(c, R_T0, 5);
    if (ARG(3) == t0) *B(ARG(1) + 150) = 1;
    *B(ARG(1) + 70) = 1;
    *B(ARG(0) + 58) = 1;
}



void f_08826424(Cpu *c);
void f_08836F24(Cpu *c);

/* (the tail of a round start; a0 a fighter, s0 the round, s1 the round block, s2 a value): the
 * fighter's +422 its +366, 0x08826424 (block, round), with the round's +13 clear +28 = 0x3C and +29, +30
 * = 3; the block's +6 one up and +8 cleared, the round's +14 and +7 and the block's +43 = s2, the block's
 * +72 = -1, the round's +45 and the four fighters' +237 cleared and 0x08836F24; then the caller's s0..s3
 * and ra back and its 0x30 frame gone. */
SFA_FUNC(0883815C, round_start_tail_6424_6f24) {
    ARG(1) = (uint32_t)S16(ARG(0) + 366);
    *H(ARG(0) + 422) = (uint16_t)ARG(1);
    ARG(0) = c->r[17];
    ARG(1) = c->r[16]; call(c, f_08826424, 0x088381D0u);
    ARG(0) = (uint32_t)S8(c->r[16] + 13);
    int set = ARG(0) != 0;
    ARG(0) = 0x3C;
    if (!set) {
        ARG(1) = 3;
        *B(c->r[16] + 28) = 0x3C;
        *B(c->r[16] + 29) = 3;
        *B(c->r[16] + 30) = 3;
    }
    ARG(0) = *H(c->r[17] + 6);
    *H(c->r[17] + 8) = 0;
    ARG(0) += 1;
    *H(c->r[17] + 6) = (uint16_t)ARG(0);
    *B(c->r[16] + 14) = (uint8_t)c->r[18];
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[17] + 43) = (uint8_t)c->r[18];
    *B(c->r[17] + 72) = 0xFF;
    *B(c->r[16] + 7) = (uint8_t)c->r[18];
    *B(c->r[16] + 45) = 0;
    *B(0x092E3EA0u + 237) = 0;
    *B(0x092E4338u + 237) = 0;
    *B(0x092E47D0u + 237) = 0;
    ARG(0) = 0x092E4C68u;
    *B(ARG(0) + 237) = 0; call(c, f_08836F24, 0x08838248u);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 24 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



/* (obj, other): +4 one up; its +47 cleared while +904 of 0x09517A78 is 0, 3 with the other's +79 set,
 * else at +904 = 2 it is 2 and the pad for the side picked by bit 0 of +53 (0x09517A28 from 0x092E3EA0,
 * else 0x09517A50 from 0x092E4338) takes its +338 (+3), +386 (+6) and +376 (+9) with +0 cleared, and else
 * 0; then 3 unless +906 is set (not -1). */
SFA_FUNC(08837E78, pick_47_by_904_pad) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    *H(ARG(0) + 4) = (uint16_t)(*H(ARG(0) + 4) + 1);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    ARG(3) = 0x09517A78u;
    t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(3) + 904));
    ARG(2) = 3;
    if (t0 == 0) {
        *B(ARG(0) + 47) = 0;
    } else {
        ARG(1) = (uint32_t)S8(ARG(1) + 79);
        if (ARG(1) != 0) {
            *B(ARG(0) + 47) = 3;
        } else {
            ARG(1) = 2;
            if (t0 != ARG(1)) {
                *B(ARG(0) + 47) = 0;
            } else {
                t0 = set_reg(c, R_T0, (uint32_t)S8(ARG(0) + 53));
                *B(ARG(0) + 47) = 2;
                ARG(1) = t0 & 1;
                if (ARG(1) != 0) { t1 = set_reg(c, R_T1, 0x092E3EA0u); t0 = set_reg(c, R_T0, 0x09517A28u); }
                else { t1 = set_reg(c, R_T1, 0x092E4338u); t0 = set_reg(c, R_T0, 0x09517A50u); }
                *B(t0 + 3) = (uint8_t)S8(t1 + 338);
                *B(t0 + 6) = (uint8_t)S8(t1 + 386);
                ARG(1) = (uint32_t)S8(t1 + 376);
                *B(t0) = 0;
                *B(t0 + 9) = (uint8_t)ARG(1);
            }
        }
    }
    t1 = set_reg(c, R_T1, (uint32_t)S8(ARG(0) + 47));
    if (t1 == ARG(2)) return;
    ARG(1) = (uint32_t)S8(ARG(3) + 906);
    ARG(3) = 0xFFFFFFFFu;
    if (ARG(1) != ARG(3)) return;
    *B(ARG(0) + 47) = 3;
}



void f_08822AEC(Cpu *c);
void f_088386B0(Cpu *c);

/* (mode, pad): 0x088386B0, then the side (+53) noted in +41 and +57 and its block (0x092E3EA0 /
 * 0x092E4338) reset (+407 1, +336 2, flags clear, 0x08822AEC, +388 0); the mode's +58 and +43 set, the
 * pad's flags clear, pages +2 2 and +4 5 and the halves +6..+22 cleared (s0..s3 and ra kept at +16,
 * 0x30 frame). */
SFA_FUNC(08837CC4, mode_side_reset) {
    frame_alloc(c, 0x30);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(1));
    frame_keep_s(c, 20, 1);
    frame_keep_s(c, 24, 2);
    frame_keep_s(c, 28, 3);
    frame_keep_ra(c, 32);
    gaddr s1 = set_s(c, 1, ARG(0));
    call(c, f_088386B0, 0x08837CE8u);
    ARG(0) = (uint32_t)S8(s1 + 53);
    ARG(1) = ARG(0) & 1;
    gaddr s2 = set_s(c, 2, ARG(1) ? 0x092E3EA0u : 0x092E4338u);
    *B(s1 + 41) = (uint8_t)ARG(0);
    *B(s1 + 57) = (uint8_t)ARG(0);
    set_s(c, 3, 1);
    static const uint16_t clear[] = { 412, 432, 413, 431, 428, 385, 430, 356, 451, 374, 373 };
    for (unsigned k = 0; k < sizeof clear / sizeof clear[0]; k++) *B(s2 + clear[k]) = 0;
    *B(s2 + 407) = 1;
    *H(s2 + 426) = 0;
    *B(s2 + 336) = 2;
    ARG(0) = s2; call(c, f_08822AEC, 0x08837D60u);
    *W(s2 + 388) = 0;
    *B(s1 + 58) = 1;
    *B(s0 + 67) = 0;
    *B(s1 + 43) = 1;
    *B(s1 + 38) = 0;
    *B(s0 + 59) = 0;
    *B(s0 + 45) = 0;
    *B(s0 + 36) = 0;
    *B(s1 + 72) = 0;
    *B(s0 + 81) = 0;
    *B(s1 + 69) = 0;
    *B(s1 + 43) = 1;
    *H(s1 + 2) = 2;
    *H(s1 + 4) = 5;
    for (int k = 6; k <= 22; k += 2) *H(s1 + k) = 0;
    ARG(0) = 2; ARG(1) = 5;
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_s(c, 24, 2);
    frame_take_s(c, 28, 3);
    frame_take_ra(c, 32);
    frame_free(c, 0x30);
}



void f_08814320(Cpu *c);
void f_08814574(Cpu *c);
void f_08828F60(Cpu *c);
void f_0882B5FC(Cpu *c);
void f_0882F794(Cpu *c);
void f_088325DC(Cpu *c);
void f_0883BC3C(Cpu *c);

/* (): back to the mode menu (0x088325DC). */
SFA_FUNC(08833044, to_mode_menu) { framed_call(c, 0x20, 16, f_088325DC, 0x08833054u); }

/* (): the fight screen's four steps (0x0882B5FC). */
SFA_FUNC(08837DE0, fight_screen_steps) { framed_call(c, 0x20, 16, f_0882B5FC, 0x08837DF0u); }

/* (): 0x0883BC3C's step by 6. */
SFA_FUNC(08838628, step_by_6) { framed_call(c, 0x20, 16, f_0883BC3C, 0x08838638u); }

/* (_, team): the team's pick counted on (+20) and the member picked (0x0882F794). */
SFA_FUNC(0882FE94, team_pick_next) {
    frame_ra_in(c);
    ARG(2) = (uint32_t)S16(ARG(1) + 20);
    ARG(2) += 1;
    *H(ARG(1) + 20) = (uint16_t)ARG(2);
    call(c, f_0882F794, 0x0882FEACu);
    frame_out(c);
}

/* (): the fight screen's seventh step, then the select portraits and slots 29..13 freed. */
SFA_FUNC(08837E4C, fight_screen_leave) {
    frame_ra_in(c);
    call(c, f_08828F60, 0x08837E5Cu);
    call(c, f_08814320, 0x08837E64u);
    call(c, f_08814574, 0x08837E6Cu);
    frame_out(c);
}



void f_08809BE4(Cpu *c);
void f_08814320(Cpu *c);
void f_08826EC4(Cpu *c);
void f_088325DC(Cpu *c);

/* A sound (a0) played (0x08809BE4), then fn (a0, a1) with the caller's two arguments. */
static void sound_then(Cpu *c, uint32_t snd, uint32_t b1, void (*fn)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = ARG(1);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = snd; c->r[31] = b1; f_08809BE4(c);
    ARG(0) = c->r[16]; ARG(1) = c->r[17];
    c->r[31] = b2; fn(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* fn () then back to the mode menu with the caller's two arguments. */
static void free_then_menu(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(1);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0);
    c->r[31] = b1; fn(c);
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    c->r[31] = b2; f_088325DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (a, b): sound 0x78, then 0x08826EC4 (a, b). */
SFA_FUNC(088270CC, sound78_then_6ec4) { sound_then(c, 0x78, 0x088270ECu, f_08826EC4, 0x088270F8u); }

/* (game, state): the select portraits freed, then back to the mode menu. */
SFA_FUNC(0883864C, portraits_free_to_menu) { free_then_menu(c, f_08814320, 0x08838668u, 0x08838674u); }



void f_0880B6CC(Cpu *c);
void f_088131E0(Cpu *c);
void f_08814D94(Cpu *c);
void f_08819984(Cpu *c);
void f_0882F630(Cpu *c);
void f_08833060(Cpu *c);
void f_088938C8(Cpu *c);
void f_088D5E44(Cpu *c);

/* (tail, a3 the game, s0 / s1 kept): the game's 0x088131E0 (a3, a0), 0x08814D94 (0),
 * 0x08819984 (0) and the end of the frame, closing the 0x20 frame. */
SFA_FUNC(08896338, mode_leave_tail) {
    ARG(2) = ARG(0);
    ARG(0) = ARG(3); call(c, f_088131E0, 0x08896344u);
    ARG(0) = 0; call(c, f_08814D94, 0x08896378u);
    ARG(0) = 0; call(c, f_08819984, 0x08896380u);
    call(c, f_0880B6CC, 0x08896408u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (_, team, fighter): for a fighter not in play (+373 clear) the team's pick (+20) counted on and
 * 0x0882F630 (team, team). */
SFA_FUNC(0882FE50, team_pick_if_out) {
    frame_ra_in(c);
    ARG(3) = ARG(1);
    ARG(2) = (uint32_t)S8(ARG(2) + 373);
    ARG(1) = ARG(0);
    ARG(0) = ARG(3);
    if (ARG(2) == 0) {
        ARG(2) = ARG(0);
        ARG(3) = (uint32_t)S16(ARG(2) + 20);
        ARG(0) = ARG(1);
        ARG(1) = ARG(3) + 1;
        *H(ARG(2) + 20) = (uint16_t)ARG(1);
        ARG(1) = ARG(2);
        call(c, f_0882F630, 0x0882FE88u);
    }
    frame_out(c);
}

/* (game, state): 0x08833060 (game, state) in the confirm form (0x088D5E44), else 0x088938C8 (game). */
SFA_FUNC(08837C74, by_form_3060_38c8) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(1));
    frame_keep_s(c, 20, 1);
    frame_keep_ra(c, 24);
    gaddr s1 = set_s(c, 1, ARG(0));
    call(c, f_088D5E44, 0x08837C90u);
    ARG(0) = s1;
    if (RESULT != 0) { ARG(1) = s0; call(c, f_08833060, 0x08837CB0u); }
    else { call(c, f_088938C8, 0x08837CA0u); }
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_088246DC(Cpu *c);
void f_08832898(Cpu *c);
void f_08832A6C(Cpu *c);

/* (game, state): its page handler (+6, table at 0x08A12048) (game, state), 0x088246DC, 0x08832898
 * with the state's +79, then 0x08832A6C. */
SFA_FUNC(08837F64, game_page_step) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 20, 1);
    gaddr s1 = set_s(c, 1, ARG(0));
    frame_keep_s(c, 16, 0);
    ARG(0) = *H(s1 + 6);
    gaddr s0 = set_s(c, 0, ARG(1));
    ARG(1) = 0x08A12048u;
    ARG(0) <<= 2;
    ARG(0) += ARG(1);
    ARG(2) = *W(ARG(0));
    ARG(0) = s1;
    frame_keep_ra(c, 24);
    ARG(1) = s0;
    rt_call_indirect(c, ARG(2));
    ARG(0) = s1;
    ARG(1) = s0; call(c, f_088246DC, 0x08837FACu);
    ARG(0) = (uint32_t)S8(s0 + 79);
    int set = ARG(0) != 0;
    ARG(0) = s1;
    if (set) { ARG(1) = s0; call(c, f_08832898, 0x08837FC0u); }
    call(c, f_08832A6C, 0x08837FC8u);
    frame_take_s(c, 16, 0);
    frame_take_s(c, 20, 1);
    frame_take_ra(c, 24);
    frame_free(c, 0x20);
}



void f_0880A6CC(Cpu *c);
void f_0880AA74(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C6E4(Cpu *c);
void f_08887AFC(Cpu *c);

/* (state): first (+6 clear) it starts (0x0880AA74, sound 0x134); once the game's +93 clears the
 * page (+2) steps on with +4 / +6 cleared and 0x08821F9C; then the 0x089FE2BC message (0x88, 5),
 * the shared passes and the end of frame. */
SFA_FUNC(08832F78, intro_page_step) {
    frame_ra_in_at(c, 0x30, 32);
    ARG(1) = *H(ARG(0) + 6);
    int started = ARG(1) != 0;
    ARG(1) += 1;
    if (!started) {
        *H(ARG(0) + 6) = (uint16_t)ARG(1);
        call(c, f_0880AA74, 0x08832F94u);
        ARG(0) = 0x134; call(c, f_0887C6E4, 0x08832F9Cu);
    } else {
        ARG(1) = (uint32_t)S8(ARG(0) + 93);
        if (ARG(1) == 0) {
            ARG(1) = *H(ARG(0) + 2);
            *H(ARG(0) + 4) = 0;
            ARG(1) += 1;
            *H(ARG(0) + 2) = (uint16_t)ARG(1);
            *H(ARG(0) + 6) = 0;
            call(c, f_08821F9C, 0x08832FC8u);
        }
    }
    ARG(1) = 2; ARG(2) = 0x88; ARG(3) = 5; c->r[8] = 0xB;
    ARG(0) = 0x089FE2BCu; call(c, f_0880A6CC, 0x08832FE4u);
    call(c, f_08837690, 0x08832FECu);
    call(c, f_08887AFC, 0x08832FF4u);
    call(c, f_0880B6CC, 0x08832FFCu);
    frame_out_at(c, 0x30, 32);
}



void f_088222C4(Cpu *c);
void f_0882235C(Cpu *c);
void f_08826EC4(Cpu *c);
void f_0887C6E4(Cpu *c);

/* (menu, side): without the 0x09517E24 record 0x08826EC4; with it the page (+8) on, the side
 * readied (+15 / +43 / +72 cleared, +66 set), then sound 0x10A with 0x088222C4 / 0x0882235C when
 * the record's +12 is set, else 0x08826EC4 and the side's +59 cleared. */
SFA_FUNC(08827140, side_ready_page) {
    frame_alloc(c, 0x20);
    ARG(2) = 0x09517A78u;
    ARG(3) = *W(ARG(2) + 940);
    frame_keep_ra(c, 20);
    if (ARG(3) == 0) { call(c, f_08826EC4, 0x08827164u); }
    else {
        ARG(3) = *H(ARG(0) + 8);
        c->r[8] = 1;
        ARG(3) += 1;
        *H(ARG(0) + 8) = (uint16_t)ARG(3);
        *B(ARG(1) + 15) = 0;
        *B(ARG(0) + 43) = 0;
        *B(ARG(0) + 72) = 0;
        *B(ARG(1) + 66) = (uint8_t)c->r[8];
        ARG(2) = *W(ARG(2) + 940);
        ARG(2) = *W(ARG(2) + 12);
        if (ARG(2) != 0) {
            ARG(0) = 0x10A; call(c, f_0887C6E4, 0x088271A4u);
            call(c, f_088222C4, 0x088271ACu);
            call(c, f_0882235C, 0x088271B4u);
        } else {
            *W(frame_at(c, 16)) = ARG(1);
            call(c, f_08826EC4, 0x088271C8u);
            ARG(0) = *W(frame_at(c, 16));
            *B(ARG(0) + 59) = 0;
        }
    }
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_088222C4(Cpu *c);
void f_0882235C(Cpu *c);
void f_08826EC4(Cpu *c);
void f_0887C6E4(Cpu *c);

/* (a, b): the side picked by a's +57 bit 1 already flagged (+411 bit 4, or bit 2 for b's +59 4)
 * goes to 0x08826EC4; else it is flagged, a's +8 step on, flags cleared, b's +66 from the 0x08A0F508
 * table by b's +59 (42 each) and the side's +338: set gives 0x0887C6E4 (0x10A), 0x088222C4 and
 * 0x0882235C; -1 gives 0x08826EC4 with b's +59 cleared. */
SFA_FUNC(08826F88, side_flag_select_b) {
    frame_alloc(c, 0x20);
    ARG(2) = (uint32_t)S8(ARG(1) + 59);
    ARG(3) = (uint32_t)S8(ARG(0) + 57);
    ARG(3) &= 2;
    frame_keep_ra(c, 20);
    set_reg(c, R_T0, ARG(3) != 0 ? 0x092E4338u : 0x092E3EA0u);
    set_reg(c, R_T1, ARG(2));
    ARG(3) = 0x10;
    set_reg(c, R_T2, 4);
    ARG(2) = (uint32_t)S8(get_reg(c, R_T0) + 411);
    if (get_reg(c, R_T1) == get_reg(c, R_T2)) ARG(3) = 4;
    set_reg(c, R_T1, ARG(2) & ARG(3));
    {
        int set = get_reg(c, R_T1) != 0;
        ARG(2) |= ARG(3);
        if (set) { f_08826EC4(c); goto done; }
    }
    *B(get_reg(c, R_T0) + 411) = (uint8_t)ARG(2);
    ARG(2) = *H(ARG(0) + 8) + 1;
    *H(ARG(0) + 8) = (uint16_t)ARG(2);
    *B(ARG(1) + 15) = 0;
    *B(ARG(0) + 43) = 0;
    *B(ARG(0) + 72) = 0;
    ARG(2) = (uint32_t)S8(ARG(1) + 59);
    ARG(3) = (uint32_t)S8(get_reg(c, R_T0) + 338);
    set_reg(c, R_T0, ARG(2) + ARG(2));
    ARG(2) += get_reg(c, R_T0);
    ARG(2) += ARG(2);
    set_reg(c, R_T0, ARG(2) << 3);
    ARG(2) = get_reg(c, R_T0) - ARG(2);
    ARG(2) += ARG(3);
    ARG(3) = 0x08A0F5B0u;
    ARG(2) += ARG(3);
    ARG(2) = (uint32_t)S8(ARG(2) - 168);
    ARG(3) = 0xFFFFFFFFu;
    *B(ARG(1) + 66) = (uint8_t)ARG(2);
    if (ARG(2) != ARG(3)) {
        ARG(0) = 0x10A; f_0887C6E4(c);
        f_088222C4(c);
        f_0882235C(c);
    } else {
        *W(frame_at(c, 16)) = ARG(1); f_08826EC4(c);
        ARG(0) = *W(frame_at(c, 16));
        *B(ARG(0) + 59) = 0;
    }
done:
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_0880A6CC(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08821B6C(Cpu *c);
void f_08837690(Cpu *c);
void f_0887C4CC(Cpu *c);
void f_08887AFC(Cpu *c);

/* (a): the pad (0x08E75BA0, or +0x2C for an even +53) copied to 0x09524A38; with a direction
 * 0x08821B6C on 0x09524A28 until the row is 0 or 3 (once when +193 is set), its row to
 * 0x09524A30 and +14; else a confirm (0x0887C4CC 0x39) to page row + 2 or a cancel (0x2F) to
 * page 6; always 0x0880A6CC (0x089FE2BC), 0x08837690, 0x08887AFC and 0x0880B6CC. */
SFA_FUNC(08832DDC, row_pick_steps) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x40);
    frame_keep_s(c, 32, 0);
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = (uint32_t)S8(s0 + 53);
    ARG(2) = ARG(0) & 1;
    ARG(0) = 0x09520000u;
    ARG(1) = ARG(2) != 0 ? 0x08E75BA0u : 0x08E75BCCu;
    frame_keep_s(c, 36, 1);
    frame_keep_s(c, 40, 2);
    frame_keep_s(c, 44, 3);
    frame_keep_ra(c, 48);
    s1 = set_s(c, 1, 0x09524A38u);
    {
        uint32_t w[11];
        for (int i = 0; i < 11; i++) w[i] = *W(ARG(1) + 4 * i);
        for (int i = 0; i < 11; i++) *W(s1 + 4 * i) = w[i];
        ARG(2) = w[9];
        ARG(3) = w[7];
        ARG(1) = w[10];
    }
    ARG(0) = *W(s1 + 4) & 0xF;
    if (ARG(0) != 0) {
        s3 = set_s(c, 3, 0x09524A28u);
        s2 = set_s(c, 2, 3);
        ARG(0) = s3;
        for (;;) {
            ARG(1) = s1; call(c, f_08821B6C, 0x08832E98u);
            ARG(1) = (uint32_t)S8(s0 + 193);
            ARG(0) = *B(s3 + 1);
            if (ARG(1) != 0 || ARG(0) == 0 || ARG(0) == s2) break;
            ARG(0) = s3;
        }
        ARG(0) &= 0xFF;
        ARG(1) = 0x09520000u;
        *H(0x09524A30u) = (uint16_t)ARG(0);
        *H(s0 + 14) = (uint16_t)ARG(0);
        ARG(0) = 0x08A00000u;
        goto tail;
    }
    s1 = set_s(c, 1, *W(s1 + 12));
    ARG(0) = s1 & 0x80;
    {
        int none = ARG(0) == 0;
        ARG(0) = s1 & 0x100;
        if (!none) {
            ARG(0) = 0;
            ARG(1) = 0x39;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08832EE8u);
            ARG(0) = *B(0x09524A29u);
            *H(s0 + 6) = 0;
            ARG(0) += 2;
            *H(s0 + 4) = (uint16_t)ARG(0);
        } else {
            int cancel = ARG(0) != 0;
            ARG(0) = 0x08A00000u;
            if (cancel) {
                ARG(0) = 0;
                ARG(1) = 0x2F;
                ARG(2) = 0xC0; call(c, f_0887C4CC, 0x08832F1Cu);
                ARG(0) = 6;
                *H(s0 + 4) = 6;
                *H(s0 + 6) = 0;
            }
        }
    }
    ARG(0) = 0x08A00000u;
tail:
    ARG(1) = 2;
    ARG(2) = 0x88;
    ARG(3) = 5;
    c->r[8] = 0xB;
    ARG(0) = 0x089FE2BCu; call(c, f_0880A6CC, 0x08832F44u);
    call(c, f_08837690, 0x08832F4Cu);
    call(c, f_08887AFC, 0x08832F54u);
    call(c, f_0880B6CC, 0x08832F5Cu);
    frame_take_s(c, 32, 0);
    frame_take_s(c, 36, 1);
    frame_take_s(c, 40, 2);
    frame_take_s(c, 44, 3);
    frame_take_ra(c, 48);
    frame_free(c, 0x40);
}



void f_088259E8(Cpu *c);
void f_08825C08(Cpu *c);
void f_08825C88(Cpu *c);
void f_08826148(Cpu *c);
void f_08826424(Cpu *c);
void f_08833068(Cpu *c);
void f_08836F24(Cpu *c);
void f_08838264(Cpu *c);
void f_08839098(Cpu *c);
void f_08839BE4(Cpu *c);

static void t_call0(Cpu *c, void (*fn)(Cpu *), uint32_t back) { c->r[31] = back; fn(c); }
static void t_call2(Cpu *c, uint32_t a, uint32_t b, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; ARG(1) = b; c->r[31] = back; fn(c);
}

/* Tail of a round start (s0 the round data d, s1 the round r): 0x08838264 (r, d), 0x08825C08 /
 * 0x08825C88 with a mode +79, 0x08833068; when d's +12 is set the pairing for the 0x09517A78
 * kind (+904): 2 the pair 0x088259E8 with the +366 stance copied or 0x08839098 for a multi-round
 * set, 3 0x08826148 into +112/+116, else 0x08826148 and 0x08839BE4; then 0x08826424, the
 * 0x3C / 3 / 3 timer when +13 is clear, the round's counters and the four fighters' +237
 * cleared, and 0x08836F24; the caller's 0x30 frame (s0..s3, ra at +24) popped. */
SFA_FUNC(088380CC, round_start_tail) {
    uint32_t d = c->r[16], r = c->r[17];
    t_call2(c, r, d, f_08838264, 0x088380D8u);
    if (S8(d + 79) != 0) {
        t_call2(c, r, d, f_08825C08, 0x088380F0u);
        t_call0(c, f_08825C88, 0x088380F8u);
    }
    t_call2(c, r, d, f_08833068, 0x08838104u);
    if (S8(d + 12) != 0) {
        c->r[19] = 0x09517A78u;
        int32_t kind = S8(c->r[19] + 904);
        c->r[18] = 1;
        if (kind == 2) {
            t_call2(c, r, d, f_088259E8, 0x08838130u);
            uint32_t f = *W(d + 112);
            if (S8(f + 373) == 0) {
                if (S8(d + 5) == 0) *H(f + 422) = (uint16_t)S16(f + 366);
                else call1(c, c->r[19], f_08839098, 0x08838154u);
            }
        } else if ((uint32_t)S8(d + 12) == 3) {
            ARG(2) = c->r[29] + 0x14;
            *B(d + 36) = 0;
            *B(d + 76) = 1;
            t_call2(c, d, c->r[29] + 0x10, f_08826148, 0x08838190u);
            *W(d + 112) = *W(c->r[29] + 16);
            *W(d + 116) = *W(c->r[29] + 20);
        } else {
            ARG(2) = c->r[29] + 0x14;
            t_call2(c, d, c->r[29] + 0x10, f_08826148, 0x088381B0u);
            ARG(2) = *W(c->r[29] + 16);
            ARG(3) = *W(c->r[29] + 20);
            t_call2(c, r, d, f_08839BE4, 0x088381C4u);
        }
        t_call2(c, r, d, f_08826424, 0x088381D0u);
        if (S8(d + 13) == 0) {
            *B(d + 28) = 0x3C;
            *B(d + 29) = 3;
            *B(d + 30) = 3;
        }
        *H(r + 8) = 0;
        *H(r + 6) = (uint16_t)(*H(r + 6) + 1);
        *B(d + 14) = 1;
        *B(r + 43) = 1;
        *B(r + 72) = 0xFF;
        *B(d + 7) = 1;
        *B(d + 45) = 0;
        *B(0x092E3EA0u + 237) = 0;
        *B(0x092E4338u + 237) = 0;
        *B(0x092E47D0u + 237) = 0;
        *B(0x092E4C68u + 237) = 0;
        t_call0(c, f_08836F24, 0x08838248u);
    }
    c->r[16] = *W(c->r[29] + 24);
    c->r[17] = *W(c->r[29] + 28);
    c->r[18] = *W(c->r[29] + 32);
    c->r[19] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}


void f_088CBF44(Cpu *c);

/* Plain calls of one routine each. */
SFA_FUNC(08837DFC, call_cbf44) { framed_call(c, 0x20, 16, f_088CBF44, 0x08837E0Cu); }



void f_08809FC8(Cpu *c);
void f_088186F8(Cpu *c);
void f_08821F9C(Cpu *c);

/* (x): 0x08809FC8, 0x088186F8, 0x08821F9C, then x's +4 and +6 cleared. */
SFA_FUNC(08833008, screen_reset_counts) {
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    frame_keep_ra(c, 4);
    s0 = set_s(c, 0, ARG(0));
    call(c, f_08809FC8, 0x0883301Cu);
    call(c, f_088186F8, 0x08833024u);
    call(c, f_08821F9C, 0x0883302Cu);
    *H(s0 + 4) = 0;
    *H(s0 + 6) = 0;
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_take_ra(c, 4);
    frame_free(c, 0x10);
}



void f_0883A754(Cpu *c);
void f_088D2B0C(Cpu *c);
void f_088D2B3C(Cpu *c);

/* (round, data): mode 3 (+114) of the round runs 0x0883A754; else the data's fighter (+112)
 * side picks 0x088D2B3C or 0x088D2B0C (by +337's 0x2 when the data's +56 is 3, else by +373). */
SFA_FUNC(08838558, round_side_call) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    frame_alloc(c, 0x20);
    uint32_t a = ARG(0), b = ARG(1);
    ARG(3) = b;
    t0 = set_reg(c, R_T0, (uint32_t)S8(a + 114));
    ARG(1) = a;
    ARG(2) = 3;
    frame_keep_ra(c, 16);
    ARG(0) = b;
    void (*fn)(Cpu *);
    t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1);
    uint32_t ra;
    if (t0 == 3) { fn = f_0883A754; ra = 0x08838588u; }
    else {
        t0 = set_reg(c, R_T0, 3);
        t1 = set_reg(c, R_T1, (uint32_t)S16(b + 56));
        ARG(2) = *W(b + 112);
        int left;
        if (t1 == 3) {
            left = (S8(ARG(2) + 337) & 2) != 0;
            if (left) { fn = f_088D2B3C; ra = 0x088385DCu; } else { fn = f_088D2B0C; ra = 0x088385C4u; }
        } else {
            left = S8(ARG(2) + 373) != 0;
            if (left) { fn = f_088D2B3C; ra = 0x0883861Cu; } else { fn = f_088D2B0C; ra = 0x08838604u; }
        }
    }
    ARG(0) = a; ARG(1) = b; ARG(2) = b;
    set_return_address(c, ra); fn(c);
    frame_take_ra(c, 16);
    frame_free(c, 0x20);
}



#define CALL_RF(fn, ra) do { ARG(0) = round; ARG(1) = f; set_return_address(c, ra); fn(c); } while (0)

void f_088259E8(Cpu *c);
void f_08825C08(Cpu *c);
void f_08825C88(Cpu *c);
void f_08826148(Cpu *c);
void f_088261E0(Cpu *c);
void f_08826424(Cpu *c);
void f_08828184(Cpu *c);
void f_08828C30(Cpu *c);
void f_08833068(Cpu *c);
void f_08836F24(Cpu *c);
void f_08838264(Cpu *c);
void f_08839098(Cpu *c);
void f_088391D0(Cpu *c);
void f_08839BE4(Cpu *c);

/* (round, fighter): a round's frame. 0x08828C30 and 0x088391D0 run and 0x088261E0 decides the
 * round's end (+12). While it goes on, single play outside the mode 3 and the +36 / +37 holds
 * runs the clock (+10 frames, +9 seconds; at the end +13 -1 and the time-up 0x08828184, or
 * 0x08838264 in the 0x09517A78 +913 mode 6), the +79 effects (0x08825C08 / 0x08825C88), and
 * 0x08833068. At the end: by the round block's +904 mode the result goes in (mode 2 through
 * 0x088259E8 with the 2P side's +366 / +422 or 0x08839098; result 3 the draw, both kept from
 * 0x08826148; else 0x08839BE4 with them), 0x08826424, the +13 time-up banner (+28 0x3C, +29 /
 * +30 3), the next step (+6), +14 / +43 / +7 1, +72 -1, +45 and the four side blocks' +237
 * cleared, and 0x08836F24. A 0x30 frame keeping s0..s3. */
SFA_FUNC(08837FDC, round_frame) {
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    gaddr sp = frame_alloc(c, 0x30);
    uint32_t round = ARG(0), f = ARG(1);
    *W(sp + 24) = s0;
    *W(sp + 28) = s1;
    *W(sp + 32) = s2;
    *W(sp + 36) = s3;
    *W(sp + 40) = return_address(c);
    const uint32_t T = 0x09517A78u;
#define CALL_RF(fn, ra) do { ARG(0) = round; ARG(1) = f; set_return_address(c, ra); fn(c); } while (0)
    call(c, f_08828C30, 0x08838000u);
    CALL_RF(f_088391D0, 0x0883800Cu);
    CALL_RF(f_088261E0, 0x08838018u);
    ARG(0) = (uint32_t)(int32_t)(int8_t)RESULT;
    *B(f + 12) = (uint8_t)RESULT;
    if (ARG(0) == 0) {
        if (S8(round + 89) != 0) { ARG(0) = (uint32_t)S8(f + 12); goto ended; }
        ARG(1) = 3;
        int run = S8(round + 47) != 3;
        if (run) {
            ARG(1) = (uint32_t)S8(f + 36);
            run = (S8(f + 37) | (int32_t)ARG(1)) == 0;
        }
        if (run) {
            int32_t t = S8(f + 10) - 1;
            ARG(1) = (uint32_t)t << 24;
            *B(f + 10) = (uint8_t)t;
            if ((int8_t)t == 0) {
                int32_t sec = S8(f + 9) - 1;
                ARG(1) = 0x3B;
                *B(f + 10) = 0x3B;
                ARG(1) = (uint32_t)sec << 24;
                *B(f + 9) = (uint8_t)sec;
                ARG(0) = 0xFFFFFFFFu;
                if ((int8_t)sec < 0) {
                    *B(f + 9) = 0;
                    *B(f + 13) = 0xFF;
                    ARG(1) = (uint32_t)S8(T + 913);
                    ARG(0) = 6;
                    if (ARG(1) == 6) CALL_RF(f_08838264, 0x088380D8u);
                    else CALL_RF(f_08828184, 0x088380C4u);
                }
            }
        }
        ARG(0) = (uint32_t)S8(f + 79);
        if (ARG(0) != 0) {
            CALL_RF(f_08825C08, 0x088380F0u);
            call(c, f_08825C88, 0x088380F8u);
        }
        CALL_RF(f_08833068, 0x08838104u);
        ARG(0) = (uint32_t)S8(f + 12);
    }
ended:
    if (ARG(0) == 0) goto out;
    ARG(2) = (uint32_t)S8(T + 904);
    ARG(1) = 2;
    if (ARG(2) == 2) {
        CALL_RF(f_088259E8, 0x08838130u);
        uint32_t p2 = *W(f + 112);
        ARG(0) = p2;
        ARG(1) = (uint32_t)S8(p2 + 373);
        if (ARG(1) == 0) {
            ARG(1) = (uint32_t)S8(f + 5);
            if (ARG(1) == 0) {
                ARG(1) = (uint32_t)S16(p2 + 366);
                *H(p2 + 422) = (uint16_t)ARG(1);
            } else {
                ARG(0) = T; call(c, f_08839098, 0x08838154u);
            }
        }
    } else {
        uint32_t result = ARG(0);
        ARG(2) = result;
        ARG(3) = 3;
        ARG(0) = f; ARG(1) = sp + 0x10; ARG(2) = sp + 0x14;
        if (result == 3) {
            *B(f + 36) = 0;
            *B(f + 76) = 1;
            call(c, f_08826148, 0x08838190u);
            ARG(0) = *W(sp + 16);
            ARG(1) = *W(sp + 20);
            *W(f + 112) = ARG(0);
            *W(f + 116) = ARG(1);
        } else {
            call(c, f_08826148, 0x088381B0u);
            ARG(2) = *W(sp + 16);
            ARG(3) = *W(sp + 20);
            CALL_RF(f_08839BE4, 0x088381C4u);
        }
    }
    CALL_RF(f_08826424, 0x088381D0u);
    ARG(0) = 0x3C;
    if (S8(f + 13) == 0) {
        ARG(1) = 3;
        *B(f + 28) = 0x3C;
        *B(f + 29) = 3;
        *B(f + 30) = 3;
    }
    ARG(0) = (uint32_t)*H(round + 6) + 1;
    *H(round + 8) = 0;
    *H(round + 6) = (uint16_t)ARG(0);
    *B(f + 14) = 1;
    *B(round + 43) = 1;
    *B(round + 72) = 0xFF;
    *B(f + 7) = 1;
    *B(f + 45) = 0;
    *B(0x092E3EA0u + 237) = 0;
    *B(0x092E4338u + 237) = 0;
    *B(0x092E47D0u + 237) = 0;
    *B(0x092E4C68u + 237) = 0;
    ARG(0) = 0x092E4C68u;
    call(c, f_08836F24, 0x08838248u);
out:
#undef CALL_RF

    set_return_address(c, *W(sp + 40));
    frame_free(c, 0x30);
}



void f_0880B6CC(Cpu *c);
void f_08814384(Cpu *c);
void f_08819A20(Cpu *c);
void f_0881DF10(Cpu *c);
void f_0881F684(Cpu *c);
void f_08821F9C(Cpu *c);
void f_08822F8C(Cpu *c);
void f_0882744C(Cpu *c);
void f_08827910(Cpu *c);
void f_08827A94(Cpu *c);
void f_0882A874(Cpu *c);
void f_0882AE20(Cpu *c);
void f_088384B4(Cpu *c);
void f_0884AE40(Cpu *c);
void f_0888D5B0(Cpu *c);
void f_088D5E44(Cpu *c);

/* (round, fighter): a round's start. The round's halfwords and the fighter's flags are set
 * (+15 / +43 / +125 1; +14 / +11 / +78 0, the four side blocks' +1 0, +9 the time
 * 0x09517A78 +906, +10 59 frames), the sides placed (0x0882744C in mode 2, else 0x08827A94 for
 * both front blocks), 0x088384B4. Then: +70 runs the order screen 0x0882AE20; with +5 set the
 * training mode (+114 3) runs 0x0882A874, others wait for 0x088D5E44 and step on; else +63
 * runs 0x08827910, or the round begins (0x08821F9C, +2 on, 0x0881F684, 0x0881DF10 with +15
 * 0, 0x08822F8C (2, 0), 0x0888D5B0, 0x08819A20, 0x0884AE40, 0x0880B6CC). 0x08838364 enters
 * at the side placing. A 0x30 frame keeping s0..s2. */
static void round_start_run(Cpu *c, int entry) {
    uint32_t sp, round, f;
    if (entry) goto e_08838364;
    c->r[29] -= 0x30;
    sp = c->r[29];
    *W(sp + 24) = c->r[17];
    round = ARG(0);
    c->r[17] = round;
    *H(round + 22) = 0; *H(round + 20) = 0; *H(round + 18) = 0; *H(round + 10) = 0; *H(round + 8) = 0;
    *W(sp + 20) = c->r[16];
    *W(sp + 28) = c->r[18];
    f = ARG(1);
    c->r[16] = f;
    *H(round + 6) = 0;
    c->r[18] = 1;
    *B(f + 15) = 1;
    *B(round + 125) = 1;
    *B(round + 43) = 1;
    *B(f + 14) = 0;
    *B(f + 11) = 0;
    *B(f + 78) = 0;
    ARG(1) = 0x092E3EA0u;
    *B(0x092E3EA0u + 1) = 0;
    ARG(0) = 0x092E4338u;
    *B(0x092E4338u + 1) = 0;
    *B(0x092E47D0u + 1) = 0;
    *B(0x092E4C68u + 1) = 0;
    {
        const uint32_t T = 0x09517A78u;
        ARG(3) = (uint32_t)S8(T + 906);
        c->r[8] = 0x3B;
        *B(f + 9) = (uint8_t)ARG(3);
        *B(f + 10) = 0x3B;
        ARG(2) = (uint32_t)S8(T + 904);
        ARG(3) = 2;
        *W(sp + 32) = c->r[31];
        int two = ARG(2) == ARG(3);
        ARG(2) = ARG(1);
        if (two) {
            ARG(0) = round; ARG(1) = f;
            f_0882744C(c);
            goto placed;
        }
        goto e_08838368;
    }
e_08838364:
    ARG(2) = ARG(1);
e_08838368:
    sp = c->r[29];
    round = c->r[17];
    f = c->r[16];
    *W(sp + 16) = ARG(0);
    ARG(0) = round; ARG(1) = f;
    f_08827A94(c);
    ARG(2) = *W(sp + 16);
    ARG(0) = round; ARG(1) = f;
    f_08827A94(c);
placed:
    sp = c->r[29];
    round = c->r[17];
    f = c->r[16];
    ARG(0) = round; ARG(1) = f;
    f_088384B4(c);
    ARG(0) = (uint32_t)S8(f + 70);
    int order = ARG(0) != 0;
    ARG(0) = round;
    if (order) { ARG(1) = f; f_0882AE20(c); goto out; }
    ARG(0) = (uint32_t)S8(f + 5);
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(round + 114);
        ARG(1) = 3;
        if (ARG(0) == 3) {
            f_08814384(c);
            ARG(0) = round; ARG(1) = f;
            f_0882A874(c);
            goto out;
        }
        f_088D5E44(c);
        if (RESULT == 0) goto out;
        f_08814384(c);
        ARG(0) = (uint32_t)*H(round + 4) + 1;
        *H(round + 22) = 0;
        *H(round + 4) = (uint16_t)ARG(0);
        for (uint32_t o = 20; o >= 6; o -= 2) *H(round + o) = 0;
        goto out;
    }
    ARG(0) = (uint32_t)S8(f + 63);
    {
        int skip = ARG(0) != 0;
        ARG(0) = round;
        if (skip) { ARG(1) = f; f_08827910(c); goto out; }
    }
    f_08821F9C(c);
    ARG(0) = (uint32_t)S16(f + 2) + 1;
    *H(f + 2) = (uint16_t)ARG(0);
    f_0881F684(c);
    *B(f + 15) = 0;
    f_0881DF10(c);
    *B(f + 15) = (uint8_t)c->r[18];
    ARG(0) = 2; ARG(1) = 0; f_08822F8C(c);
    f_0888D5B0(c);
    f_08819A20(c);
    f_0884AE40(c);
    f_0880B6CC(c);
out:
    sp = c->r[29];
    c->r[16] = *W(sp + 20);
    c->r[17] = *W(sp + 24);
    c->r[18] = *W(sp + 28);
    c->r[31] = *W(sp + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(088382A8, round_start) { round_start_run(c, 0); }

SFA_FUNC(08838364, round_start_sides) { round_start_run(c, 1); }



#define F1 0x092E3EA0u   /* the two fighters */
#define F2 0x092E4338u

void f_0882ECD0(Cpu *c);
void f_0882F194(Cpu *c);
void f_0882F220(Cpu *c);
void f_0882F53C(Cpu *c);
void f_0882F630(Cpu *c);
void f_0882F794(Cpu *c);
void f_0882FC2C(Cpu *c);
void f_0882FEB8(Cpu *c);
void f_08831318(Cpu *c);
void f_088D5E44(Cpu *c);

/* (game, battle): the next battle set up. A battle with its own set-up (+90) runs 0x08831318;
 * else by the game's kind (+114): 0x11 (0x0882F53C / 0x0882F630), 0x12 (0x0882F794), 9
 * (0x0882F220); 0 the Arcade ladder (0x0882ECD0, 0x0882FEB8; the second fighter first when
 * the 2P side, +53 2, plays); others, unless the link (0x088D5E44) says, either the
 * challenger's fighter number into the battle's +48 (two sides, +57 3 or the 0x08E75982 kind
 * 2 / 0x10, picked by +41 / +49) or the opponent picked (0x0882F194, 0x0882FEB8, by +53 bit
 * 1). Last the stage (0x0882FC2C: kinds 1 / 0xD / 0x13 by the battle's +0, else by the second
 * fighter's +338). hooks.c keeps both humans' choices in Arcade. A 0x30 frame keeping s0..s4
 * and ra. */
SFA_FUNC_WRAPPED(0882E380, battle_setup, hooks_battle_setup) {
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 24) = get_s(c, 2);
    set_s(c, 2, F1);
    *W(sp + 32) = get_s(c, 4);
    ARG(2) = (uint32_t)S8(ARG(1) + 90);
    *W(sp + 16) = get_s(c, 0);
    *W(sp + 28) = get_s(c, 3);
    set_s(c, 3, get_s(c, 2));
    set_s(c, 0, ARG(0));
    set_s(c, 4, F2);
    *W(sp + 20) = get_s(c, 1);
    *W(sp + 36) = c->r[31];
    set_s(c, 1, ARG(1));
    uint32_t g = get_s(c, 0), b = get_s(c, 1);
    if (ARG(2) != 0) {
        ARG(0) = g; ARG(1) = b; call(c, f_08831318, 0x0882E3CCu);
        goto out;
    }
    ARG(0) = (uint32_t)S8(g + 114);
    ARG(1) = 0x11;
    {
        int k11 = ARG(0) == ARG(1);
        ARG(1) = 0x12;
        if (k11) {
            ARG(0) = g; ARG(1) = b; call(c, f_0882F53C, 0x0882E3F0u);
            ARG(0) = g; ARG(1) = b; call(c, f_0882F630, 0x0882E3FCu);
            goto out;
        }
    }
    {
        int k12 = ARG(0) == ARG(1);
        ARG(1) = 9;
        if (k12) { ARG(0) = g; ARG(1) = b; call(c, f_0882F794, 0x0882E418u); goto out; }
    }
    if (ARG(0) == ARG(1)) { ARG(0) = g; ARG(1) = b; call(c, f_0882F220, 0x0882E434u); goto out; }
    if (ARG(0) == 0) {
        /* Arcade: the ladder's opponent */
        ARG(0) = (uint32_t)S8(g + 53);
        ARG(1) = 2;
        int second = ARG(0) == ARG(1);
        ARG(0) = g;
        if (second) { set_s(c, 3, get_s(c, 4)); set_s(c, 4, get_s(c, 2)); }
        ARG(1) = b; ARG(2) = get_s(c, 3);
        call(c, f_0882ECD0, 0x0882E468u);
        ARG(0) = g; ARG(1) = b; ARG(2) = get_s(c, 3); ARG(3) = get_s(c, 4);
        call(c, f_0882FEB8, 0x0882E47Cu);
        goto out;
    }
    call(c, f_088D5E44, 0x0882E48Cu);
    if (RESULT == 0) {
        ARG(0) = (uint32_t)S8(g + 57);
        ARG(1) = 3;
        int two = ARG(0) == ARG(1);
        ARG(2) = 0x08E70000u;
        if (!two) {
            ARG(2) = (uint32_t)S8(0x08E75982u);
            ARG(3) = 2;
            two = ARG(2) == ARG(3);
            ARG(3) = 0x10;
            if (!two) {
                two = ARG(2) == ARG(3);
                ARG(0) &= 1;
                if (!two) {
                    /* the opponent picked */
                    int swap = ARG(0) == 0;
                    ARG(0) = g;
                    if (swap) { set_s(c, 3, get_s(c, 4)); set_s(c, 4, get_s(c, 2)); }
                    ARG(1) = b; ARG(2) = get_s(c, 3); ARG(3) = get_s(c, 4);
                    call(c, f_0882F194, 0x0882E520u);
                    ARG(0) = g; ARG(1) = b; ARG(2) = get_s(c, 3); ARG(3) = get_s(c, 4);
                    call(c, f_0882FEB8, 0x0882E534u);
                    ARG(0) = (uint32_t)S8(g + 114);
                    goto stage;
                }
            }
        }
        /* two sides: the challenger's fighter number */
        ARG(0) = (uint32_t)S8(g + 41);
        if (ARG(0) == ARG(1)) {
            ARG(0) = (uint32_t)S8(b + 49);
            if (ARG(0) == 0) { set_s(c, 3, get_s(c, 4)); set_s(c, 4, get_s(c, 2)); ARG(0) = (uint32_t)S8(get_s(c, 3) + 337); }
            else ARG(0) = (uint32_t)S8(get_s(c, 3) + 337);
        } else {
            ARG(0) &= 1;
            if (ARG(0) == 0) ARG(0) = (uint32_t)S8(get_s(c, 3) + 337);
            else { set_s(c, 3, get_s(c, 4)); set_s(c, 4, get_s(c, 2)); ARG(0) = (uint32_t)S8(get_s(c, 3) + 337); }
        }
        *B(b + 48) = (uint8_t)ARG(0);
        ARG(0) = (uint32_t)S8(g + 114);
    } else ARG(0) = (uint32_t)S8(g + 114);
stage:
    ARG(1) = 1;
    if (ARG(0) == ARG(1) || (ARG(1) = 0xD, ARG(0) == ARG(1)) || (ARG(1) = 0x13, ARG(0) == ARG(1))) {
        ARG(3) = (uint32_t)S16(b);
        ARG(0) = g; ARG(1) = b; ARG(2) = get_s(c, 3);
        call(c, f_0882FC2C, 0x0882E568u);
    } else {
        ARG(3) = (uint32_t)S8(get_s(c, 4) + 338);
        ARG(0) = g; ARG(1) = b; ARG(2) = get_s(c, 3);
        call(c, f_0882FC2C, 0x0882E580u);
    }
out:
    set_s(c, 0, *W(sp + 16));
    set_s(c, 1, *W(sp + 20));
    set_s(c, 2, *W(sp + 24));
    set_s(c, 3, *W(sp + 28));
    set_s(c, 4, *W(sp + 32));
    c->r[31] = *W(sp + 36);
    frame_free(c, 0x30);
}


void f_08819144(Cpu *c);
void f_088858D8(Cpu *c);
void f_088D7C1C(Cpu *c);
void f_088E2304(Cpu *c);
void f_0882B8EC(Cpu *c);

static void enter2(Cpu *c, gaddr o, gaddr a1, uint32_t sv[3]) {
    sv[0] = c->r[16]; sv[1] = c->r[17]; sv[2] = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = sv[0]; *W(c->r[29] + 20) = sv[1]; *W(c->r[29] + 24) = sv[2];
    c->r[16] = a1; c->r[17] = o;
}

static void leave2(Cpu *c, const uint32_t sv[3]) { c->r[16] = sv[0]; c->r[17] = sv[1]; c->r[31] = sv[2]; c->r[29] += 0x20; }

static void call_oa(Cpu *c, gaddr o, gaddr a1, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = o; ARG(1) = a1; c->r[31] = back; fn(c);
}

/* the screen moves on once 0x088858D8 (0, 0xD) allows: 0x092E510A = 1, +10 on, +43 = 1, +72 / +40 = -1 */
static void screen_leave_d(Cpu *c, gaddr o, uint32_t back) {
    ARG(0) = 0; ARG(1) = 0xD; c->r[31] = back; f_088858D8(c);
    if (RESULT != 0) {
        *B(0x092E510Au) = 1;
        *H(o + 10) = (uint16_t)(*H(o + 10) + 1);
        *B(o + 43) = 1; *B(o + 72) = 0xFF; *B(o + 40) = 0xFF;
    }
}

/* (screen, a1): a menu press with 0x08E7606C set (a1's +81 = -1), or +20's low byte at 0x7F, moves +10 on
   with +22 = 0xC0; then 0x08819144. */
SFA_FUNC(0889641C, screen_press_or_7f) {
    gaddr o = ARG(0), a1 = ARG(1); uint32_t sv[3]; enter2(c, o, a1, sv);
    call_oa(c, o, a1, f_0882B8EC, 0x08896438u);
    if (RESULT != 0 && *B(0x08E70000u + 0x6068 + 4) != 0) {
        *B(a1 + 81) = 0xFF;
        *H(o + 10) = (uint16_t)(*H(o + 10) + 1); *H(o + 22) = 0xC0;
    } else if ((S16(o + 20) & 0xFF) == 0x7F) {
        *H(o + 10) = (uint16_t)(*H(o + 10) + 1); *H(o + 22) = 0xC0;
    }
    f_08819144(c);
    leave2(c, sv);
}

/* (screen, a1): when 0x088D7C1C says so it leaves at once with 0x08E7606C set (0x088E2304, +157 = -1);
   otherwise, unless +38, its timer +22 runs out (cut short by a menu press with 0x08E7606C set) and it
   leaves; then 0x08819144. */
SFA_FUNC(088964B0, screen_leave_or_time) {
    gaddr o = ARG(0), a1 = ARG(1);
    uint32_t s0 = get_s(c, 0), s1 = get_s(c, 1), ra = return_address(c);
    frame_alloc(c, 0x20);
    *W(frame_at(c, 16)) = s0; *W(frame_at(c, 20)) = s1; *W(frame_at(c, 24)) = ra;
    set_s(c, 1, a1); set_s(c, 0, o);
    f_088D7C1C(c);
    const gaddr flag = 0x08E70000u + 0x6068 + 4;
    if (RESULT != 0) {
        if (*B(flag) != 0) {
            f_088E2304(c);
            set_s(c, 1, 0xFFFFFFFFu);
            *B(o + 157) = 0xFF;
            screen_leave_d(c, o, 0x08896500u);
        }
    } else if (S8(o + 38) == 0) {
        ARG(0) = o; ARG(1) = a1; f_0882B8EC(c);
        int32_t t;
        if (RESULT != 0 && *B(flag) != 0) { *H(o + 22) = 0; t = S16(o + 22); }
        else {
            t = S16(o + 22);
            if (t != 0) { *H(o + 22) = (uint16_t)(t - 1); t = S16(o + 22); }
        }
        if (t == 0) screen_leave_d(c, o, 0x08896594u);
    }
    f_08819144(c);
    set_s(c, 0, s0); set_s(c, 1, s1); set_return_address(c, ra); frame_free(c, 0x20);
}


#include "../object/step.h"

SFA_FUNC(08826F54, step_08826F54) { run_step(c, *H(ARG(0) + 8), 0x08A0E2C0u, 6, 0x08826F7Cu); }

SFA_FUNC(0882710C, step_0882710C) { run_step(c, *H(ARG(0) + 8), 0x08A0E2D0u, 6, 0x08827134u); }

SFA_FUNC(08837E18, step_08837E18) { run_step(c, *H(ARG(0) + 4), 0x08A1202Cu, 6, 0x08837E40u); }

