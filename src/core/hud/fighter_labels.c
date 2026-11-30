/* The fighters' labels at the start of a fight (the name plate over each side), and the four fighters
 * drawn.
 *
 * A label: +5 whether it is set up, +12 / +13 how it is drawn (+13 0x1B + the display side), +18 / +22
 * its place, +82 a wait, +88 the piece it made, +92 its fighter, +127 the kind of fight it shows.
 */
#include "../decomp.h"
#include "../guest_mem.h"

#define GAME           0x08E75910u
#define G_LABELS       20            /* s16: low byte 0x1F once every label is ready; bits 5 on by side */
#define G_SIDES        57            /* s8: a bit for the side the one fighter is on */
#define G_MODE         114           /* s8 */
#define G_137          137

#define BATTLE         0x092E1228u
#define B_LAYOUT       56            /* s16 */
#define B_KIND         79
#define B_SHOW_NOW     81            /* s8: labels shown at once */
#define B_159          159

#define L_SET_UP       5
#define L_WAIT         82            /* s16 */
#define L_MADE         88
#define L_FIGHTER      92
#define L_FIGHT_KIND   127

#define F_ID           337           /* s8: its side */
#define F_CHARACTER    338           /* s8 */
#define F_LABEL_SHOWN  128           /* of the piece the label made: 2 once it shows */

#define LABEL_X        0x08A2A05Cu   /* s16 by display side */
#define LABEL_Y_PAIRS  0x08A2A060u   /* s16 by side, for line-ups with partners */
#define LABEL_ENTRIES  0x08A287FEu   /* 8 bytes by side: +4 the picture */
#define LABEL_PICTURES 0x08ACCAE6u   /* by character: added to 0x127 */
#define DRAWN_FIGHTERS 0x092E22E8u   /* four words, drawn last first */

void f_0880BA94(Cpu *c);   /* (fighter): drawn with its parts */
void f_088988FC(Cpu *c);   /* (fighter): its display side */
void f_0882196C(Cpu *c);   /* (object, animation) */
void f_088215C4(Cpu *c);   /* (object): drawn */
void f_0889CFE8(Cpu *c);   /* (record, layer): set up */
void f_08823338(Cpu *c);   /* (kind, type): a piece made */
void f_088980F4(Cpu *c);   /* show_fighter_label */

static uint32_t display_side(Cpu *c, gaddr fighter) { ARG(0) = fighter; f_088988FC(c); return c->r[2]; }

/* (): the four fighters drawn, the fourth first. */
SFA_FUNC(0880BA48, draw_four_fighters) {
    for (int side = 3; side >= 0; side--) { ARG(0) = *W(DRAWN_FIGHTERS + 4u * (uint32_t)side); f_0880BA94(c); }
}

/* (label): drawn; the first time, unless shown at once, after its wait: set up, its piece marked
   shown, +13 / +12 its fighter's display side (+12 0xFF with one), kind 8, the side's bit in GAME + 20;
   the side's entry gets its picture (0x127 + the character's, or 0x14C with partners in some fights)
   and becomes the animation. */
SFA_FUNC(088980F4, show_fighter_label) {
    gaddr label = ARG(0);
    if (*B(label + L_SET_UP) == 0) {
        if (S8(BATTLE + B_SHOW_NOW) == 0) {
            *H(label + L_WAIT) = (uint16_t)(S16(label + L_WAIT) - 1);
            if (S16(label + L_WAIT) != 0) return;
        }
        *B(label + L_SET_UP) = 1;
        gaddr made = *W(label + L_MADE);
        if (made != 0) *B(made + F_LABEL_SHOWN) = 2;
        gaddr fighter = *W(label + L_FIGHTER);
        uint32_t side = display_side(c, fighter);
        *B(label + 13) = (uint8_t)side;
        *B(label + 12) = (side & 0xFF) != 0 ? 0xFF : 0;
        *W(label + 148) = 0;
        *H(label + 86) = 8;
        *H(GAME + G_LABELS) = (uint16_t)((uint32_t)(int32_t)S16(GAME + G_LABELS) | (0x20u << (side & 31)));
        int32_t own = S8(fighter + F_ID);
        gaddr entry = (uint32_t)(own & 0xFF) * 8 + LABEL_ENTRIES;
        int32_t character = S8(fighter + F_CHARACTER);
        int pairs = (1u << (S16(BATTLE + B_LAYOUT) & 31)) & 6;
        int plain = !pairs || character == 10 || (S8(GAME + G_SIDES) & (1 << (own & 31))) != 0
                    || S8(BATTLE + B_KIND) != 0 || S8(label + L_FIGHT_KIND) == 4;
        *H(entry + 4) = plain ? (uint16_t)(*B(LABEL_PICTURES + (uint32_t)character) + 0x127) : 0x14C;
        ARG(0) = label; ARG(1) = entry; f_0882196C(c);
    }
    ARG(0) = label; f_088215C4(c);
}

/* Whether the label takes its y by side: in modes 0xD, 0x11 and 0x13, and in some other fights for
   the kind-4 labels. */
static int y_by_side(gaddr label) {
    int32_t mode = S8(GAME + G_MODE);
    if (mode == 0xD || mode == 0x13 || mode == 0x11) return 1;
    if (S8(BATTLE + B_KIND) != 0 || S8(GAME + G_137) != 0 || S8(BATTLE + B_159) != 0)
        return S8(label + L_FIGHT_KIND) == 4;
    return 0;
}

/* (label): the first time its record set up (layer 0), +12 = 1, +13 = 0x1B + the display side, x by
   that side, y 0x1F (by side in layout 3, and for sides 2 - 3 where y_by_side). Then once shown at
   once or every label is ready, the next step: shown at once, show_fighter_label; otherwise a kind-5
   piece of type 0xC made (its +124 this label) and kept, with a wait of 0x12. */
SFA_FUNC(08897F34, fighter_label_setup) {
    gaddr label = ARG(0);
    if (*B(label + L_SET_UP) == 0) {
        *B(label + L_SET_UP) = 1;
        gaddr fighter = *W(label + L_FIGHTER);
        ARG(0) = label; ARG(1) = 0; f_0889CFE8(c);
        int16_t side = (int16_t)(display_side(c, fighter) & 0xFF);
        *B(label + 12) = 1;
        *B(label + 13) = (uint8_t)(side + 0x1B);
        *H(label + 18) = (uint16_t)S16(LABEL_X + (uint32_t)(side * 2));
        uint16_t y = 0x1F;
        if (S16(BATTLE + B_LAYOUT) == 3) y = (uint16_t)S16(LABEL_Y_PAIRS + (uint32_t)(S8(fighter + F_ID) * 2));
        if (y_by_side(label)) {
            int32_t own = S8(fighter + F_ID);
            if (own & 2) y = (uint16_t)S16(LABEL_Y_PAIRS + (uint32_t)((own & 1) * 2));
        }
        *H(label + 22) = y;
        return;
    }
    int now = S8(BATTLE + B_SHOW_NOW) != 0;
    if (!now && (S16(GAME + G_LABELS) & 0xFF) != 0x1F) return;
    *B(label + L_SET_UP) = 0;
    *B(label + 4) = (uint8_t)(*B(label + 4) + 1);
    if (now) { ARG(0) = label; f_088980F4(c); return; }
    ARG(0) = 5; ARG(1) = 0xC; f_08823338(c);
    gaddr made = c->r[2];
    if (made != 0) *W(made + 124) = label;
    *W(label + L_MADE) = made;
    *H(label + L_WAIT) = 0x12;
}

/* ---- a fighter's name panel with its win count ---- */

#define F_WINS         462           /* s8 */
#define F_NAME         456           /* four letters */
#define F_NAME_TEXT    464           /* the name as text, five bytes */
#define WIN_DIGITS     0x08A26F18u   /* a text by digit */
#define WIN_PLACES     0x08A26F40u   /* (x, y) s16 by side; +4 with tags */
#define WIN_LABELS     0x08A26F04u   /* a text by the count, the fifth from 5 */
#define NAME_LETTERS   0x08A26DC0u   /* a character by letter */
#define TAG_SIDE_2     0x089FF184u
#define TAG_SIDE_1     0x089FF188u
#define MODE_TAGGED    0x12

void f_0880A6CC(Cpu *c);   /* (text, font, x, y, colour): a text shown */

static void text(Cpu *c, gaddr t, uint32_t font, uint32_t x, uint32_t y, uint32_t colour) {
    ARG(0) = t; ARG(1) = font; ARG(2) = x; ARG(3) = y; c->r[8] = colour; f_0880A6CC(c);
}

/* (fighter, show): when shown, its win count in one or two digits at the side's place, the label for
   the count after it, and its name (its four letters made text) after that; then, with tags (BATTLE +
   79 or mode 0x12), the side's tag. */
SFA_FUNC(08892020, name_panel_texts) {
    gaddr fighter = ARG(0);
    int tagged = S8(BATTLE + B_KIND) != 0 || S8(GAME + G_MODE) == MODE_TAGGED;
    if (ARG(1) != 0) {
        int8_t at = (int8_t)((tagged ? 4 : 0) + (S8(fighter + F_ID) & 1) * 2);
        uint32_t x = (uint32_t)(int32_t)S16(WIN_PLACES + (uint32_t)(int32_t)at * 2);
        uint32_t y = (uint32_t)(int32_t)S16(WIN_PLACES + (uint32_t)(int32_t)(int8_t)(at + 1) * 2);
        int32_t wins = S8(fighter + F_WINS);
        gaddr label = WIN_LABELS + (uint32_t)(wins < 5 ? wins : 4) * 4;
        uint32_t label_x;
        if (wins < 10) {
            text(c, *W(WIN_DIGITS + (uint32_t)wins * 4), 2, x, y, 4);
            label_x = x + 0x10;
        } else {
            text(c, *W(WIN_DIGITS + (uint32_t)wins / 10 * 4), 2, x, y, 4);
            uint32_t second = (uint32_t)(int32_t)(int16_t)(x + 0x10);
            text(c, *W(WIN_DIGITS + (uint32_t)wins % 10 * 4), 2, second, y, 4);
            label_x = second + 0x10;
            x = second;
        }
        text(c, *W(label), 0, label_x, y + 8, 4);
        for (uint32_t k = 0; k < 4; k++)
            *B(fighter + F_NAME_TEXT + k) = *B(NAME_LETTERS + (uint32_t)(int32_t)S8(fighter + F_NAME + k));
        *B(fighter + F_NAME_TEXT + 4) = 0;
        text(c, fighter + F_NAME_TEXT, 2, x + 0x20, y, 4);
    }
    if (!tagged) return;
    if (S8(fighter + F_ID) & 1) text(c, TAG_SIDE_2, 3, 0x10, 0x8C, 1);
    else text(c, TAG_SIDE_1, 3, 0x10, 0x74, 6);
}

#define F_PANEL_WAIT   347
#define F_PANEL_STEP   341
#define G_FRAME_L      32

void f_08892020(Cpu *c);   /* name_panel_texts */

/* (fighter): its panel's wait counts down (at 0 the next panel step); then its name panel, shown on
   odd frames. */
SFA_FUNC(08891FA0, name_panel_count) {
    gaddr fighter = ARG(0);
    uint32_t wait = *B(fighter + F_PANEL_WAIT);
    *B(fighter + F_PANEL_WAIT) = (uint8_t)(wait - 1);
    if (wait == 0) *B(fighter + F_PANEL_STEP) = (uint8_t)(S8(fighter + F_PANEL_STEP) + 1);
    ARG(2) = wait; ARG(3) = wait - 1;
    ARG(1) = *B(GAME + G_FRAME_L) & 1;
    f_08892020(c);
}

/* ---- the panel's count and step ---- */

#define F_PANEL_SHOWN  412
#define F_361          361
#define F_SCORE_L      352
#define G_SHOWN_SIDES  53            /* s8: a bit for each side shown */
#define G_43           43
#define PANEL_STEPS    0x08A0F8F0u   /* by +341 */

void f_088347B4(Cpu *c);   /* (fighter, n): +412 = n */

/* (game, record, fighter): its panel's wait counts down, the panel shown meanwhile (+412 = 10); at 0
   the next panel step, +361 and the score cleared, its side unmarked in GAME + 53 and +412 = 0. */
SFA_FUNC(08834558, fighter_count_347) {
    gaddr game = ARG(0), fighter = ARG(2);
    uint8_t left = (uint8_t)(*B(fighter + F_PANEL_WAIT) - 1);
    *B(fighter + F_PANEL_WAIT) = left;
    if (left != 0) { ARG(0) = fighter; ARG(1) = 10; f_088347B4(c); return; }
    *B(fighter + F_PANEL_STEP) = (uint8_t)(S8(fighter + F_PANEL_STEP) + 1);
    *B(fighter + F_361) = 0;
    *W(fighter + F_SCORE_L) = 0;
    *B(game + G_SHOWN_SIDES) = (uint8_t)(S8(game + G_SHOWN_SIDES) & ~(1 << (S8(fighter + F_ID) & 31)));
    *B(fighter + F_PANEL_SHOWN) = 0;
    ARG(1) = fighter; c->r[8] = 1;
}

/* (game, record, fighter): the panel's step by +341 (with game, record, fighter), unless the record
   is past its first part or GAME + 43 holds it: then not shown and its wait counted down to 0. */
SFA_FUNC(08834430, fighter_press_step) {
    gaddr game = ARG(0), record = ARG(1), fighter = ARG(2);
    if (S8(record + 6) == 0 && (S8(game + G_43) == 0 || S8(record + 4) != 0)) {
        gaddr step = *W(PANEL_STEPS + (uint32_t)(int32_t)S8(fighter + F_PANEL_STEP) * 4);
        ARG(0) = game; ARG(1) = record; ARG(2) = fighter; ARG(3) = fighter; c->r[8] = step;
        rt_call_indirect(c, step);
        return;
    }
    *B(fighter + F_PANEL_SHOWN) = 0;
    int32_t wait = *B(fighter + F_PANEL_WAIT);
    if (wait > 0) *B(fighter + F_PANEL_WAIT) = (uint8_t)(wait - 1);
    ARG(0) = fighter; ARG(1) = (uint32_t)wait;
}
