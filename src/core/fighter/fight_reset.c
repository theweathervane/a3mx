/* The fight's memory, cleared before a first fight.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_088BE4E0(Cpu *c);   /* (fighter, player, 0): a player's fighter reset */
void f_08823BEC(Cpu *c);   /* (game, battle) */
void f_088BE69C(Cpu *c);   /* (game, battle) */
void f_088365A0(Cpu *c);   /* (): the line-up's handicaps */

#define GAME      0x08E75910u
#define BATTLE    0x092E1228u
#define FIGHTER_1 0x092E3EA0u
#define FIGHTER_2 0x092E4338u

/* (): the battle's and the game's flags and counts are cleared (a few start at other values), the
   two players' fighters reset, and the fight's set-up functions run. */
SFA_FUNC(088BE39C, fight_memory_reset) {
    static const uint8_t BATTLE_CLEARED[] = {
        79, 59, 66, 60, 85, 104, 63, 96, 37, 58, 35, 61, 30, 29, 28, 84, 36, 44, 42,
        15, 11, 13, 7, 5, 22, 45, 4,
    };
    static const uint8_t GAME_CLEARED[] = { 125, 41, 53, 56, 71, 69, 59, 58, 57, 39, 38, 44 };
    for (unsigned i = 0; i < sizeof BATTLE_CLEARED; i++) *B(BATTLE + BATTLE_CLEARED[i]) = 0;
    for (unsigned i = 0; i < sizeof GAME_CLEARED; i++) *B(GAME + GAME_CLEARED[i]) = 0;
    *B(GAME + 72) = 0xFF;
    *B(GAME + 43) = 1;
    *B(BATTLE + 48) = 0xFF;
    *B(BATTLE + 31) = (uint8_t)S8(GAME + 44);
    *H(BATTLE + 72) = 9;
    *H(BATTLE + 20) = 8;
    CALL3(f_088BE4E0, FIGHTER_1, 0, 0);
    CALL3(f_088BE4E0, FIGHTER_2, 1, 0);
    CALL2(f_08823BEC, GAME, BATTLE);
    CALL2(f_088BE69C, GAME, BATTLE);
    CALL0(f_088365A0);
}
