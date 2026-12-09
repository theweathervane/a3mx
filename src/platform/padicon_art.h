/* The player bubbles: a disc in the player's colour with its number, as the game's own 1P / 2P / 3P boxes
 * are coloured (4 - 8 are ours: yellow, orange, purple, pink, silver; Dan, 9 Dec). Two sizes:
 *   - padicon_bubble, 16 x 16: PLAYER CONFIG's pages (padicons.c) and the launcher's Inputs tab (Current,
 *     Pad icon, and Test);
 *   - padicon_small, 12 x 12 (0.332.0): the MODE MENU's bar (padicons.c), eight in a row.
 *
 * Shared by the game (C) and the launcher (C++): plain data and one function, no SDL, no game memory. */
#pragma once
#include <stdint.h>
#include <string.h>

#define PADICON_SIZE 16                        /* a bubble, with its outline and shadow: 16 x 16 */
#define PADICON_SET  (1u << 24)                /* a pixel that is drawn (black is PADICON_SET alone) */
#define PADICON_LIGHT 0xF7F7E7u                /* the outline round it, like the boxes' frame */
#define PADICON_PLAYERS 8                      /* pads 1 - 8 */
#define PADICON_NONE 8                         /* the launcher's (0) bubble, light grey: a player set to None (never in the game) */
#define PADICON_SMALL 12                       /* a small bubble, with its outline and shadow: 12 x 12 */

/* the numbers, 6 x 5, in the chunky style of the game's 1P / 2P / 3P */
static const char *const padicon_digits[PADICON_PLAYERS + 1][5] = {
    { ".###..", "..##..", "..##..", "..##..", ".####." },
    { "######", "....##", "######", "##....", "######" },
    { "######", "....##", ".#####", "....##", "######" },
    { "##..##", "##..##", "######", "....##", "....##" },
    { "######", "##....", "######", "....##", "######" },
    { "######", "##....", "######", "##..##", "######" },
    { "######", "....##", "...##.", "..##..", "..##.." },
    { ".####.", "##..##", ".####.", "##..##", ".####." },   /* (rounded: a square 8 read as a box) */
    { "######", "##..##", "##..##", "##..##", "######" },   /* 0: PADICON_NONE */
};
/* the small bubbles' numbers, 3 x 5 */
static const char *const padicon_small_digits[PADICON_PLAYERS + 1][5] = {
    { ".#.", "##.", ".#.", ".#.", "###" }, { "###", "..#", "###", "#..", "###" },
    { "###", "..#", ".##", "..#", "###" }, { "#.#", "#.#", "###", "..#", "..#" },
    { "###", "#..", "###", "..#", "###" }, { "###", "#..", "###", "#.#", "###" },
    { "###", "..#", "..#", ".#.", ".#." }, { ".#.", "#.#", ".#.", "#.#", ".#." },
    { "###", "#.#", "#.#", "#.#", "###" },   /* 0: PADICON_NONE */
};
/* per player: number outline, bubble, bubble rim, number (RGB) */
static const uint32_t padicon_colours[PADICON_PLAYERS + 1][4] = {
    { 0x520000, 0x842110, 0xAD7C29, 0xF7F7E7 },   /* 1 red, as the game's 1P box */
    { 0x002163, 0x104284, 0x1F7384, 0xE7F7F7 },   /* 2 blue */
    { 0x082108, 0x214219, 0x5B7319, 0xF7F7E7 },   /* 3 green */
    { 0x4A3100, 0x9C7B10, 0xD6B529, 0xF7F7E7 },   /* 4 yellow (ours) */
    { 0x5A2400, 0xC0600F, 0xE8A040, 0xF7F7E7 },   /* 5 orange */
    { 0x2E0F4A, 0x6A2A9C, 0xA070C8, 0xF7F7E7 },   /* 6 purple */
    { 0x5A1036, 0xC0407C, 0xF0A0C8, 0xF7F7E7 },   /* 7 pink */
    { 0x303038, 0x8A8A96, 0xD0D0DA, 0xFFFFFF },   /* 8 silver */
    { 0x6B6B6B, 0xC6C6C6, 0xA5A5A5, 0xF7F7F7 },   /* 0 light grey: PADICON_NONE (the launcher only) */
};

static int padicon_near(const uint32_t p[PADICON_SIZE][PADICON_SIZE], int y, int x, int diagonals) {
    for (int dy = -1; dy <= 1; dy++) for (int dx = -1; dx <= 1; dx++) {
        if (!(dx || dy) || (!diagonals && dx && dy)) continue;
        int yy = y + dy, xx = x + dx;
        if (yy >= 0 && yy < PADICON_SIZE && xx >= 0 && xx < PADICON_SIZE && p[yy][xx]) return 1;
    }
    return 0;
}

/* Player K's bubble (0 - 7, or PADICON_NONE): each pixel 0 (clear) or PADICON_SET | RGB. A disc 13 across at 1, 1 with
 * its rim, the number in its outline (columns 5 - 10), then a light outline round it all and a black
 * shadow down and to the right. */
static void padicon_bubble(int k, uint32_t out[PADICON_SIZE][PADICON_SIZE]) {
    uint32_t p[PADICON_SIZE][PADICON_SIZE], digit[PADICON_SIZE][PADICON_SIZE];
    memset(p, 0, sizeof p); memset(digit, 0, sizeof digit);
    for (int y = 0; y < 13; y++) for (int x = 0; x < 13; x++) {
        double dx = x - 6.0, dy = y - 6.0, d = dx * dx + dy * dy;
        if (d <= 6.6 * 6.6) p[y + 1][x + 1] = (d >= 5.4 * 5.4 ? padicon_colours[k][2] : padicon_colours[k][1]) | PADICON_SET;
    }
    for (int y = 0; y < 5; y++) for (int x = 0; x < 6; x++) digit[y + 1][x + 1] = padicon_digits[k][y][x] == '#';
    for (int y = 0; y < PADICON_SIZE; y++) for (int x = 0; x < PADICON_SIZE; x++) {   /* the number, at 4 + its place */
        int yy = 4 + y, xx = 4 + x;
        if (yy >= PADICON_SIZE || xx >= PADICON_SIZE) continue;
        if (digit[y][x]) p[yy][xx] = padicon_colours[k][3] | PADICON_SET;
        else if (padicon_near((const uint32_t (*)[PADICON_SIZE])digit, y, x, 1)) p[yy][xx] = padicon_colours[k][0] | PADICON_SET;
    }
    memcpy(out, p, sizeof p);
    for (int y = 0; y < PADICON_SIZE; y++) for (int x = 0; x < PADICON_SIZE; x++)
        if (!p[y][x] && padicon_near((const uint32_t (*)[PADICON_SIZE])p, y, x, 0)) out[y][x] = PADICON_LIGHT | PADICON_SET;
    for (int y = PADICON_SIZE - 1; y >= 1; y--) for (int x = PADICON_SIZE - 1; x >= 1; x--)
        if (!out[y][x] && out[y - 1][x - 1] && out[y - 1][x - 1] != PADICON_SET) out[y][x] = PADICON_SET;
}

/* Player K's small bubble (0 - 7, or PADICON_NONE), for the MODE MENU's bar: a disc 9 across at 1, 1 with
 * its rim, the 3 x 5 number in its outline in the middle, a light outline round it all and a black shadow
 * down and to the right, as the big one. Drawn in the top left 12 x 12 of OUT (the rest clear). */
static inline void padicon_small(int k, uint32_t out[PADICON_SIZE][PADICON_SIZE]) {
    uint32_t p[PADICON_SIZE][PADICON_SIZE], digit[PADICON_SIZE][PADICON_SIZE];
    memset(p, 0, sizeof p); memset(digit, 0, sizeof digit);
    for (int y = 0; y < 9; y++) for (int x = 0; x < 9; x++) {
        double dx = x - 4.0, dy = y - 4.0, d = dx * dx + dy * dy;
        if (d <= 4.6 * 4.6) p[y + 1][x + 1] = (d >= 3.6 * 3.6 ? padicon_colours[k][2] : padicon_colours[k][1]) | PADICON_SET;
    }
    for (int y = 0; y < 5; y++) for (int x = 0; x < 3; x++) digit[y + 1][x + 1] = padicon_small_digits[k][y][x] == '#';
    for (int y = 0; y < 7; y++) for (int x = 0; x < 5; x++) {   /* the number and its outline, at 3, 2 */
        int yy = 2 + y, xx = 3 + x;
        if (digit[y][x]) p[yy][xx] = padicon_colours[k][3] | PADICON_SET;
        else if (padicon_near((const uint32_t (*)[PADICON_SIZE])digit, y, x, 1)) p[yy][xx] = padicon_colours[k][0] | PADICON_SET;
    }
    memcpy(out, p, sizeof p);
    for (int y = 0; y < PADICON_SMALL; y++) for (int x = 0; x < PADICON_SMALL; x++)
        if (!p[y][x] && padicon_near((const uint32_t (*)[PADICON_SIZE])p, y, x, 0)) out[y][x] = PADICON_LIGHT | PADICON_SET;
    for (int y = PADICON_SMALL - 1; y >= 1; y--) for (int x = PADICON_SMALL - 1; x >= 1; x--)
        if (!out[y][x] && out[y - 1][x - 1] && out[y - 1][x - 1] != PADICON_SET) out[y][x] = PADICON_SET;
}
