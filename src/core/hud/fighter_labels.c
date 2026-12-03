/* The fighters' labels at the start of a fight (the name plate over each side), and the four fighters
 * drawn.
 *
 * A label: +5 whether it is set up, +12 / +13 how it is drawn (+13 0x1B + the display side), +18 / +22
 * its place, +82 a wait, +88 the piece it made, +92 its fighter, +127 the kind of fight it shows.
 */
#include "../decomp.h"
#include "frames.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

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

static uint32_t display_side(Cpu *c, gaddr fighter) { ARG(0) = fighter; f_088988FC(c); return RESULT; }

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
    gaddr made = RESULT;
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
    ARG(0) = t; ARG(1) = font; ARG(2) = x; ARG(3) = y; ARG(4) = colour; f_0880A6CC(c);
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

/* ---- the combo count's text ---- */

#define PARTY_1_L      0x09517A28u   /* +0 the length, +1 the place, +3 on the entries */
#define PARTY_2_L      0x09517A50u
#define TEXT_PLAIN     0x089FE2A4u
#define TEXT_COUNT     0x089FE2ACu
#define ENTRY_NUDGES   0x08A0F7C0u   /* s8 by entry */
#define ENTRY_TEXTS    0x08A0F718u   /* by entry */

static void text_at(Cpu *c, gaddr t, uint32_t x, uint32_t colour) {
    ARG(0) = t; ARG(1) = 1; ARG(2) = x; ARG(3) = 0; ARG(4) = colour; f_0880A6CC(c);
}

/* (fighter, x, y): its combo count's text while its panel is shown, from its side's list: at the
   list's end, or in the first quarter of each 256 frames, the plain text at y; else the count's text
   at x (the first side's moved by its entry) with the entry's own text 0x24 further on. */
SFA_FUNC(08832728, combo_text) {
    gaddr fighter = ARG(0);
    int32_t x = (int16_t)ARG(1), y = (int16_t)ARG(2);
    if (S8(fighter + F_PANEL_SHOWN) == 0) return;
    gaddr party = S8(fighter + F_ID) == 0 ? PARTY_1_L : PARTY_2_L;
    int32_t at = (int16_t)(S8(party + 1) + 1);
    if (party == PARTY_1_L) x = (int16_t)(x + S8(ENTRY_NUDGES + (uint32_t)(int32_t)S8(party + (uint32_t)at + 3)));
    if (at >= S8(party) + 1) { text_at(c, TEXT_PLAIN, (uint32_t)y, 4); return; }
    int32_t entry = S8(party + (uint32_t)at + 3);
    if (*B(GAME + G_FRAME_L) < 64) { text_at(c, TEXT_PLAIN, (uint32_t)y, 4); return; }
    text_at(c, TEXT_COUNT, (uint32_t)x, 5);
    text_at(c, *W(ENTRY_TEXTS + (uint32_t)(entry << 2)), (uint32_t)(int32_t)(int16_t)(x + 0x24), 1);
}

/* (fighter, x): its wins (+426) as text at (x, 0): the "1" text for one, else two digits (a space for
   no tens) in the shared buffer. */
#define WINS_ONE_TEXT  0x089FEF64u
#define WINS_BUFFER    0x08A25A48u   /* a word: the buffer */
SFA_FUNC(0888722C, show_count_426) {
    gaddr fighter = ARG(0);
    int32_t x = (int16_t)ARG(1);
    int32_t wins = S16(fighter + 426);
    ARG(2) = (uint32_t)x;
    if (wins == 0) return;
    gaddr shown = WINS_ONE_TEXT;
    if (wins != 1) {
        shown = *W(WINS_BUFFER);
        DIV(c, (uint32_t)wins, 10);
        *B(shown) = c->lo == 0 ? 0x20 : (uint8_t)(c->lo + 0x30);
        *B(shown + 1) = (uint8_t)(c->hi + 0x30);
    }
    ARG(0) = shown; ARG(1) = 1; ARG(3) = 0; ARG(4) = 5; f_0880A6CC(c);
    *B(RESULT + 3) = 7;
    *B(RESULT + 12) = 1;
}

/* ---- the fight's name plates ---- */

#define POOL_32_FREE   0x095176F3u   /* s8: how many of the pool of 32 are free */
#define PLATE_PAIRS    0x08A27361u   /* (type, which fighter) pairs, -1 ends; bit 7: only for sets 3 on */
#define F_HAS_4TH      411           /* s8: bit 5, the fourth fighter shows too */
#define G_BUSY_40      40
#define G_FRAME_32_FL  32
#define PLATE_X        0x08A2A136u   /* s16 by display side */
#define PLATE_HEIGHT   0x08A2A13Eu   /* s16 by side */
#define PLATE_Y        0x08A2A144u   /* s8 by side */
#define PLATE_Y_MOVING 0x08A2A13Au   /* s8 by side */
#define PLATE_ANIM     0x08A2773Cu

void f_08822EAC(Cpu *c);   /* (kind, type): an object from the pool of 32 */
void f_08819144(Cpu *c);   /* (): the VS backdrop drawn */
void f_0889CEE4(Cpu *c);   /* (object, motion): its motion by mode */
void f_08897E2C(Cpu *c);   /* (object): arrived, reported */

/* The plates' set: the line-up, or 3 more for 1 and 2 in modes 0xD / 0x11 / 0x13 and the special
   fights (BATTLE +79, GAME +137, BATTLE +159); the modes take 3 more for any line-up. */
static uint32_t plate_set(gaddr g, gaddr rec) {
    uint32_t layout = (uint32_t)(int32_t)S16(rec + B_LAYOUT);
    int32_t mode = S8(g + G_MODE);
    if (mode == 0xD || mode == 0x13 || mode == 0x11) return (layout + 3) & 0xFFFF;
    if ((S8(rec + B_KIND) != 0 || S8(g + G_137) != 0 || S8(rec + B_159) != 0) && (layout == 1 || layout == 2))
        return (layout + 3) & 0xFFFF;
    return layout & 0xFFFF;
}

/* (game, record): unless the game is busy or fewer than 10 of the pool of 32 are free, the fight's name
   plates for the set's three fighters (each pair's type and which of them), and one more for fighter 4
   when sets 1 or 2 lead with a fighter whose fourth shows. The VS backdrop drawn (it waits, so the frame
   and the caller's return address stay). */
SFA_FUNC(0889783C, fight_name_plates) {
    gaddr g = ARG(0), rec = ARG(1);
    uint32_t back = return_address(c);
    frame_alloc(c, 0x40);
    if (S8(g + G_BUSY_40) == 0 && S8(POOL_32_FREE) >= 10) {
        *H(g + 10) = (uint16_t)(*H(g + 10) + 1);
        uint32_t colour = *B(g + G_FRAME_32_FL) & 3;
        gaddr three = frame_at(c, 16);   /* on the stack: set 0 leaves its third as the stack has it */
        *W(three) = *W(rec + 136); *W(three + 4) = *W(rec + 140);
        uint32_t set = plate_set(g, rec);
        gaddr f0 = fighter_at(0), f1 = fighter_at(1), f2 = fighter_at(2), f3 = fighter_at(3);
        if (set == 1) {
            *W(three) = f0; *W(three + 4) = f2; *W(three + 8) = f1;
            if ((S8(f0 + F_HAS_4TH) & 0x20) == 0) { *W(three + 4) = f1; *W(three + 8) = f2; }
        }
        if (set == 2) {
            *W(three) = f1; *W(three + 4) = f2; *W(three + 8) = f0;
            if ((S8(f1 + F_HAS_4TH) & 0x20) == 0) { *W(three + 4) = f0; *W(three + 8) = f2; }
        }
        if (set == 3) {
            *W(three) = f0; *W(three + 4) = f2; *W(three + 8) = f1;
            if ((S8(g + G_SIDES) & 1) == 0) { *W(three) = f1; *W(three + 8) = f0; }
        }
        if (set & 4) {
            *W(three) = (set & 1) ? f1 : f0; *W(three + 4) = f2; *W(three + 8) = f3;
            set = 4;
        }
        for (gaddr p = PLATE_PAIRS; S8(p) != -1; p += 2) {
            int32_t type = S8(p);
            if (type < 0 && (int32_t)set < 3) continue;
            ARG(0) = 0xE; ARG(1) = (uint32_t)type & 0x7F; f_08822EAC(c);
            gaddr o = RESULT;
            *B(o + 10) = (uint8_t)colour;
            *B(o + L_FIGHT_KIND) = (uint8_t)set;
            *W(o + L_FIGHTER) = *W(three + (uint32_t)(int32_t)S8(p + 1) * 4);
        }
        if ((set == 1 || set == 2) && (S8(*W(three) + F_HAS_4TH) & 0x20)) {
            ARG(0) = 0xE; ARG(1) = 0; f_08822EAC(c);
            gaddr o = RESULT;
            if (o != 0) {
                *B(o) = 1; *B(o + 10) = (uint8_t)colour;
                *W(o + L_FIGHTER) = f3;
                *B(o + L_FIGHT_KIND) = (uint8_t)set;
            }
        }
    }
    f_08819144(c);
    frame_free(c, 0x40);
    set_return_address(c, back);
}

/* The side for a plate's place: its fighter's side bit 0, or 2 when bit 1 is clear. */
static uint32_t plate_side(gaddr fighter) {
    int32_t s = S8(fighter + F_ID);
    return (s & 2) ? (uint32_t)(s & 1) : 2;
}

/* Whether the plate goes by its fighter's side: modes 0xD / 0x13 / 0x11, or a special fight with the
   plate's set at 4. */
static int plate_by_side(gaddr o) {
    int32_t mode = S8(GAME + G_MODE);
    if (mode == 0xD || mode == 0x13 || mode == 0x11) return 1;
    if (S8(BATTLE + B_KIND) != 0 || S8(GAME + G_137) != 0 || S8(BATTLE + B_159) != 0) return S8(o + L_FIGHT_KIND) == 4;
    return 0;
}

/* (plate): a name plate's start: set up on layer 0 facing its fighter's display side; without +10 bit 1
   it slides in from its side's x to its height (by side in line-up 3 or when it goes by side, else 0x100
   / 0x28); with it a motion by mode at its height. Then it waits until the labels show at once (and
   reports it arrived) or the labels are ready. */
SFA_FUNC(08898C6C, name_plate_start) {
    gaddr o = ARG(0);
    if (*B(o + L_SET_UP) == 0) {
        gaddr fighter = *W(o + L_FIGHTER);
        *B(o + L_SET_UP) = 1;
        *W(o + 148) = 0;
        *H(o + 86) = 8;
        ARG(0) = o; ARG(1) = 0; f_0889CFE8(c);
        ARG(0) = fighter; f_088988FC(c);
        uint32_t side = RESULT;
        *B(o + 12) = side != 0 ? 0xFF : 0;
        *B(o + 11) = (uint8_t)side;
        *B(o + 13) = (uint8_t)side;
        int lineup_3 = S16(BATTLE + B_LAYOUT) == 3, by_side = plate_by_side(o);
        uint32_t at = by_side ? plate_side(fighter) : (uint32_t)(int32_t)S8(fighter + F_ID);
        if ((*B(o + 10) & 2) == 0) {
            int32_t height = 0x100, y = 0x28;
            if (lineup_3 || by_side) { height = S16(PLATE_HEIGHT + at * 2); y = S8(PLATE_Y + at); }
            *H(o + 112) = (uint16_t)height;
            *H(o + 114) = (uint16_t)y;
            *W(o + 100) = 0xFFE69700u;
            *W(o + 108) = 0x19600;
            *H(o + 18) = *H(PLATE_X + side * 2);
            *H(o + 22) = *H(o + 112);
        } else {
            ARG(0) = o; ARG(1) = side + 0x3B; f_0889CEE4(c);
            *H(o + 22) = (uint16_t)(lineup_3 || by_side ? S8(PLATE_Y_MOVING + at) : 0x28);
        }
        ARG(0) = o; ARG(1) = *W(PLATE_ANIM); f_0882196C(c);
    } else if (S8(BATTLE + B_SHOW_NOW) != 0) {
        *B(o + L_SET_UP) = 0;
        *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
        ARG(0) = o; f_08897E2C(c);
    } else if ((S16(GAME + G_LABELS) & 0xFF) == 3) {
        *B(o + L_SET_UP) = 0;
        *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
    }
}


/* (obj, a1, fighter): with the object's +69 set, the fighter's +412 is cleared; otherwise its
   +341 and +342 and +340 are cleared and +343 takes +341 (that is, 0). */
SFA_FUNC(088345D8, fighter_clear_340s) {
    gaddr f = ARG(2);
    ARG(0) = (uint32_t)S8(ARG(0) + 69);
    if (ARG(0) != 0) { *B(f + 412) = 0; return; }
    *B(f + 341) = 0;
    *B(f + 342) = 0;
    ARG(0) = (uint32_t)S8(f + 341);
    *B(f + 340) = 0;
    *B(f + 343) = (uint8_t)ARG(0);
}



#define DRAW    0x08AD9320u     /* the sprite drawer's state */

void f_0880C308(Cpu *c);
void f_0880C4C8(Cpu *c);
void f_0880E6E8(Cpu *c);

/* (object): drawn: its sprites before (+52, +48), itself at its place (x + its +268, 240 - y) with its
   facing (+11), colour (+160 - +163), +168 and +24, then its sprites after (+56, +44, +40). Nothing while
   +0 or +1 is clear. */
SFA_FUNC(0880BA94, object_draw_with_parts) {
    gaddr o = ARG(0), s16 = get_s(c, 0), s17 = get_s(c, 1);
    if (*B(o) == 0 || *B(o + 1) == 0) return;
    frame_alloc(c, 0x20);
    set_s(c, 0, o); set_s(c, 1, DRAW);
    gaddr p;
    if ((p = *W(o + 52)) != 0) { ARG(0) = p; f_0880C308(c); }
    if ((p = *W(o + 48)) != 0) { ARG(0) = p; f_0880C308(c); }
    *H(DRAW + 80) = (uint16_t)S16(o + 18);
    *H(DRAW + 82) = (uint16_t)(0xF0 - S16(o + 22));
    ARG(0) = DRAW; ARG(1) = o;
    f_0880E6E8(c);
    *H(DRAW) = (uint16_t)(S16(DRAW + 80) + S16(o + 268));
    *H(DRAW + 2) = (uint16_t)S16(DRAW + 82);
    *W(DRAW + 56) = *B(o + 11) & 1u;
    *W(DRAW + 60) = (uint32_t)*B(o + 11) >> 1;
    *W(DRAW + 48) = ((uint32_t)*B(o + 160) << 24) | ((uint32_t)*B(o + 161) << 16) | ((uint32_t)*B(o + 162) << 8) | *B(o + 163);
    *B(DRAW + 85) = (uint8_t)S8(o + 168);
    *W(DRAW + 44) = *H(o + 24);
    ARG(0) = DRAW; ARG(1) = o;
    f_0880C4C8(c);
    gaddr after = *W(o + 56);
    set_s(c, 1, after);
    if (after != 0) { ARG(0) = after; f_0880C308(c); }
    if ((p = *W(o + 44)) != 0) { ARG(0) = p; f_0880C308(c); }
    gaddr last = *W(o + 40);
    set_s(c, 0, last);
    if (last != 0) { ARG(0) = last; f_0880C308(c); }
    frame_free(c, 0x20);
    set_s(c, 0, s16); set_s(c, 1, s17);
}


#include "../object/step.h"

SFA_FUNC(08898298, step_08898298) { run_step(c, *B(ARG(0) + 4), 0x08A2A068u, 5, 0x088982C0u); }

