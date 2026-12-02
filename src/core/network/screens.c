/* The network screens' whole-screen panels: the rectangles drawn across the screen behind the network
 * menus, messages and their fades (0x088D6BC0, 0x088D6D3C, 0x088E3B8C, 0x088E3BEC, 0x088E3DB0), and the
 * two states of Cammy's CPU routine that pass the screen's width to 0x0895FF6C (0x0895FD00, 0x0895FDB0;
 * docs/PSP_PROGRAM_MAP.md). No scenario reaches 0x088D6D3C or the two states yet.
 *
 * WIDE NATIVE: each panel is 480 wide instead of 384 (and 0x0895FF6C gets 480), so it reaches the
 * sides of the 16:9 picture, as Rickow's 16:9 patch (sfa3-PSP-widescreen, MIT) had it
 * (docs/WIDESCREEN.md).
 *
 * The rectangle drawer 0x0880E788 takes six arguments (a0 - t1) and the original leaves registers the
 * callees see, so the calls here set the registers as the original does and call directly.
 */
#include "../decomp.h"
#include "../frames.h"

extern int rt_widescreen;   /* WIDE NATIVE (extensions/widescreen.c; extensions_off.c: 0) */

#include "../guest_mem.h"

void f_0880E788(Cpu *c);   /* a flat rectangle: a0 x0, a1 y0, a2 x1, a3 y1 (game pixels), t0 colour, t1 depth */
void f_088DD114(Cpu *c);   /* returns the network session's word at 0x0952390C (2 or more: a third player row) */
void f_088E3B18(Cpu *c);   /* counts a message box's frame (+22) */
void f_0895FE60(Cpu *c);
void f_0895FE7C(Cpu *c);
void f_0895FE94(Cpu *c);
void f_0895FF08(Cpu *c);
void f_0896000C(Cpu *c);
void f_0895FF6C(Cpu *c);   /* a0 the fighter, a1, a2 the screen's width */

#define PANEL_COLOURS 0x08A3EC44u   /* u32[2]: the message panel's colour, by whether the box's +4 is set */

static uint32_t screen_w(void) { return rt_widescreen ? 0x1E0u : 0x180u; }

static void rect(Cpu *c, uint32_t x0, uint32_t y0, uint32_t x1, uint32_t y1, uint32_t colour, uint32_t depth) {
    ARG(0) = x0; ARG(1) = y0; ARG(2) = x1; ARG(3) = y1; c->r[8] = colour; c->r[9] = depth;
    f_0880E788(c);
}

/* The network menu's backdrop (o the network task's state): with +57, two bars (x 5 - 171 and
   213 - 379) at row +56, and a third (109 - 275) a row lower when 0x088DD114 is 2 or more in a session
   of kind 2 or 3 (+42); with +58, a dark panel from y 20 to 168 (to 144 in such a session). */
static void menu_backdrop(Cpu *c, gaddr o) {
    if (S8(o + 57) != 0) {
        int32_t y = S8(o + 56) + 0x5E;
        uint32_t y0 = (uint32_t)(int16_t)(y + 2), y1 = (uint32_t)(int16_t)(y + 0x18);
        const uint32_t colour = 0xA0800080u;
        rect(c, 5, y0, 0xAB, y1, colour, (uint32_t)S8(o + 57));
        rect(c, 0xD5, y0, 0x17B, y1, colour, (uint32_t)S8(o + 57));
        uint32_t kind = *B(o + 42);
        if (kind == 3 || kind == 2) {
            f_088DD114(c);
            if ((int32_t)RESULT >= 2) {
                int32_t y2 = y + 0x29;
                rect(c, 0x6D, (uint32_t)(int16_t)(y2 + 2), 0x113, (uint32_t)(int16_t)(y2 + 0x18), colour,
                     (uint32_t)S8(o + 57));
            }
        }
    }
    if (S8(o + 58) == 0) return;
    uint32_t kind = *B(o + 42), bottom = 0xA8;
    if (kind == 3 || kind == 2) {
        f_088DD114(c);
        if ((int32_t)RESULT >= 2) bottom = 0x90;
    }
    rect(c, 0, 0x14, screen_w(), bottom, 0x90000000u, 0x11);
}

/* The network text's black backdrop over the whole screen while +61 is set (o the text's state) */
static void text_backdrop(Cpu *c, gaddr o) {
    if (S8(o + 61) != 0) rect(c, 0, 0, screen_w(), 0xE0, 0xFF000000u, 0x10);
}

/* A message box's panel, y 52 - 172, coloured by a0 (whether the box's +4 is set) */
static void message_panel(Cpu *c, uint32_t second) {
    rect(c, 0, 0x34, screen_w(), 0xAC, *W(PANEL_COLOURS + (second & 0xFF) * 4u), 0x11);
}

/* The panel opening or closing: v (+20) high, centred on the screen's 224 rows */
static void message_panel_part(Cpu *c, gaddr o, int32_t v) {
    int32_t d = 0xE0 - v;
    int16_t top = (int16_t)(d / 2);
    int16_t bottom = (int16_t)(top + v);
    uint32_t second = *W(o + 4) != 0;
    rect(c, 0, (uint32_t)top, screen_w(), (uint32_t)bottom, *W(PANEL_COLOURS + second * 4u), 0x11);
}

/* A message box opening (o its state): +20 grows by 12 a frame up to 120, then +23 is set and the
   panel is drawn whole and the box's frames counted. */
static void message_open(Cpu *c, gaddr o) {
    uint32_t second = *W(o + 4) != 0;
    if (S8(o + 23) == 0) {
        *H(o + 20) = (uint16_t)(S16(o + 20) + 0xC);
        int32_t v = S16(o + 20);
        if (v < 120) { message_panel_part(c, o, v); return; }
        *B(o + 23) = 1;
        *H(o + 20) = 0x78;
    }
    message_panel(c, second);
    ARG(0) = o; f_088E3B18(c);
}

/* A message box closing: its texts (+8, +12, +16) taken down, then +20 shrinks by 12 a frame; when
   below 0 the box is done (+23, +20, +24 cleared). A box that never opened just clears +0 and +4. */
static void message_close(Cpu *c, gaddr o) {
    if (S8(o + 25) == 0) {
        *W(o + 8) = 0;
    } else {
        gaddr p;
        if ((p = *W(o + 12)) != 0) *B(p) = 0;
        if ((p = *W(o + 8)) != 0) *B(p) = 0;
        if ((p = *W(o + 16)) != 0) *B(p) = 0;
        *B(o + 25) = 0;
        *W(o + 8) = 0;
    }
    *W(o + 12) = 0;
    *W(o + 16) = 0;
    if (S8(o + 23) == 0) { *W(o) = 0; *W(o + 4) = 0; return; }
    *H(o + 20) = (uint16_t)(S16(o + 20) - 12);
    int32_t v = S16(o + 20);
    if (v < 0) { *B(o + 23) = 0; *H(o + 20) = 0; *B(o + 24) = 0; return; }
    message_panel_part(c, o, v);
}

/* Two states of Cammy's routines 23 / 24 (o the fighter) that, when 0x0895FE94 says so, pass the
   screen's width on to 0x0895FF6C; otherwise 0x0895FF08 / 0x0896000C. Called directly: the callees
   see what the earlier ones leave in the other registers. */
static void fighter_width(Cpu *c, gaddr o) {
    ARG(0) = o; f_0895FE94(c);
    if ((int32_t)RESULT <= 0) return;
    ARG(0) = o; ARG(1) = 0; ARG(2) = screen_w(); f_0895FF6C(c);
}
static void fighter_step_a(Cpu *c, gaddr o) {
    ARG(0) = o; f_0895FE60(c);
    if ((int32_t)RESULT < 0) { ARG(0) = o; f_0895FF08(c); return; }
    fighter_width(c, o);
}
static void fighter_step_b(Cpu *c, gaddr o) {
    ARG(0) = o; f_0895FE7C(c);
    if ((int32_t)RESULT > 0) { ARG(0) = o; f_0896000C(c); return; }
    fighter_width(c, o);
}

SFA_FUNC(088D6BC0, net_menu_backdrop) { gaddr o = ARG(0); c->r[29] -= 0x40; menu_backdrop(c, o); c->r[29] += 0x40; }
SFA_FUNC(088D6D3C, net_text_backdrop) { gaddr o = ARG(0); c->r[29] -= 0x30; text_backdrop(c, o); c->r[29] += 0x30; }
SFA_FUNC(088E3B8C, net_message_panel) { uint32_t s = ARG(0); c->r[29] -= 0x30; message_panel(c, s); c->r[29] += 0x30; }
SFA_FUNC(088E3BEC, net_message_open) { gaddr o = ARG(0); c->r[29] -= 0x30; message_open(c, o); c->r[29] += 0x30; }
SFA_FUNC(088E3DB0, net_message_close) { gaddr o = ARG(0); c->r[29] -= 0x30; message_close(c, o); c->r[29] += 0x30; }
SFA_FUNC(0895FD00, fighter_width_step_a) { gaddr o = ARG(0); c->r[29] -= 0x20; fighter_step_a(c, o); c->r[29] += 0x20; }
SFA_FUNC(0895FDB0, fighter_width_step_b) { gaddr o = ARG(0); c->r[29] -= 0x20; fighter_step_b(c, o); c->r[29] += 0x20; }


void f_08821330(Cpu *c);
void f_08861848(Cpu *c);
void f_08864740(Cpu *c);

/* (fighter): 0x08861848, then, once landed (+75 below zero), 0x0886469C or 0x08864740 (0x20 frame,
   s0 the fighter). */
static void go_then_if_landed(Cpu *c, GuestFn landed, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = back + 20; landed(c); }
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

SFA_FUNC(08961078, go_then_4740) { go_then_if_landed(c, f_08864740, 0x0896108Cu); }

/* (obj): its +18 less the +18 of what 0x08821330 answers, as a signed half-word (0x20 frame, s0). */
SFA_FUNC(0895FED0, x_distance_to_21330) {
    gaddr o = frame_x_in(c);
    call(c, f_08821330, 0x0895FEE4u);
    ARG(0) = (uint32_t)S16(o + 18);
    ARG(1) = (uint32_t)S16(RESULT + 18);
    ARG(0) -= ARG(1);
    c->r[2] = (uint32_t)(int32_t)(int16_t)ARG(0);
    frame_s0_out(c);
}



void f_08821330(Cpu *c);
void f_08861848(Cpu *c);
void f_08862004(Cpu *c);
void f_0886469C(Cpu *c);

/* (fighter): unless its +77 is set, its +7 one up and +73 = 1; then 0x08861848 (0x20 frame). */
static void step_up_73_unless_77(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (ARG(1) == 0) {
        ARG(1) = *B(ARG(0) + 7) + 1u;
        ARG(2) = 1;
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *B(ARG(0) + 73) = 1;
    }
    c->r[31] = back; f_08861848(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): its +18 less 384 and less the +18 of what 0x08821330 answers, as a signed half-word (0x20
   frame, s0). */
SFA_FUNC(0895FE94, x_distance_to_21330_less_180) {
    gaddr o = frame_x_in(c);
    call(c, f_08821330, 0x0895FEA8u);
    ARG(0) = (uint32_t)S16(o + 18);
    ARG(1) = (uint32_t)S16(RESULT + 18);
    ARG(0) = ARG(0) - ARG(1) + 0xFFFFFE80u;
    c->r[2] = (uint32_t)(int32_t)(int16_t)ARG(0);
    frame_s0_out(c);
}

SFA_FUNC(08960424, step_up_73_unless_77_c) { step_up_73_unless_77(c, 0x08960454u); }

SFA_FUNC(08960D24, by_62004_g) {
    gaddr o = frame_x_in(c);
    call(c, f_08862004, 0x08960D38u);
    ARG(0) = o;
    if (RESULT != 0) { call(c, f_0886469C, 0x08960D48u); }
    else { call(c, f_08861848, 0x08960D58u); }
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_089613E8(Cpu *c);

/* (fighter): 0x08861848; when +77 is set, it is cleared and 0x089613E8; then 0x0886469C when +75 is
 * below zero (0x20 frame). */
SFA_FUNC(089603D4, f61848_13e8_then_469c) {
    gaddr o = frame_x_in(c);
    call(c, f_08861848, 0x089603E8u);
    ARG(0) = (uint32_t)S8(o + 77);
    if (ARG(0) != 0) {
        *B(o + 77) = 0;
        ARG(0) = o; call(c, f_089613E8, 0x08960400u);
    }
    ARG(0) = (uint32_t)S8(o + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = o; call(c, f_0886469C, 0x08960414u); }
    frame_s0_out(c);
}

/* As 0x0890F404, with 0x57. */
SFA_FUNC(08960DB4, if_77_up_57_then_two) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) != 0) {
        ARG(1) = *B(o + 7) + 1u;
        ARG(0) = o;
        *B(o + 7) = (uint8_t)ARG(1);
        ARG(1) = 0x57;
        call(c, f_0886B144, 0x08960DE4u);
    }
    ARG(0) = o; call(c, f_08861848, 0x08960DECu);
    ARG(0) = o; call(c, f_0886DDCC, 0x08960DF4u);
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);

/* (fighter): its count at +0x53 (a byte) one down; when below zero, +7 one up and the count cleared;
 * then f (0x20 frame). Two copies. */
static void count_53_up_then(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    ARG(1) = ARG(0) + 0x52;
    ARG(2) = (uint32_t)S8(ARG(1) + 1) - 1;
    ARG(3) = ARG(2) << 24;
    *B(ARG(1) + 1) = (uint8_t)ARG(2);
    ARG(2) = (uint32_t)((int32_t)ARG(3) >> 24);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)ARG(2) < 0) {
        ARG(2) = *B(ARG(0) + 7) + 1u;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        *B(ARG(1) + 1) = 0;
    }
    c->r[31] = back; f(c);
    frame_out(c);
}

/* (fighter): when +75 is below zero, its owner's (+92) +543 = 5 and f; else 0x0886DB2C then
 * 0x08861848 (0x20 frame). */
SFA_FUNC(08960574, owner_543_469c_by_75) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(o + 75);
    ARG(0) = *W(o + 92);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = o; call(c, f_0886469C, 0x089605A0u);
    } else {
        ARG(0) = o; call(c, f_0886DB2C, 0x089605B0u);
        ARG(0) = o; call(c, f_08861848, 0x089605B8u);
    }
    frame_s0_out(c);
}

SFA_FUNC(08960D68, count_53_up_ddcc) { count_53_up_then(c, f_0886DDCC, 0x08960DA8u); }

SFA_FUNC(08960E68, count_53_up_dec8) { count_53_up_then(c, f_0886DEC8, 0x08960EA8u); }



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DEC8(Cpu *c);

/* (fighter): 0x08861848; then 0x0886DEC8 when its +77 is below zero, or when above zero +77 cleared
 * and +7 one up (0x20 frame). */
SFA_FUNC(089607A4, f61848_by_77_sign) {
    gaddr o = frame_x_in(c);
    call(c, f_08861848, 0x089607B8u);
    ARG(0) = (uint32_t)S8(o + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = o; call(c, f_0886DEC8, 0x089607CCu);
    } else if ((int32_t)ARG(0) > 0) {
        ARG(0) = *B(o + 7);
        *B(o + 77) = 0;
        ARG(0) += 1;
        *B(o + 7) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}

/* (fighter): +7 one up, +262 = 1, +82 the half-word for its +194 at 0x08A85DD0, then 0x088616EC
 * (fighter, 0x5C + twice +194) (0x20 frame). */
SFA_FUNC(089601D8, up_82_by_kind_16ec) {
    frame_ra_in(c);
    ARG(1) = *B(ARG(0) + 7) + 1u;
    ARG(2) = (uint32_t)S8(ARG(0) + 194);
    ARG(3) = 1;
    *B(ARG(0) + 7) = (uint8_t)ARG(1);
    *B(ARG(0) + 262) = 1;
    ARG(3) = 0x08A85DD0u;
    ARG(1) = *H(ARG(2) + ARG(2) + ARG(3));
    ARG(2) <<= 1;
    *H(ARG(0) + 82) = (uint16_t)ARG(1);
    ARG(1) = ARG(2) + 0x5C;
    ARG(1) &= 0xFFFF;
    call(c, f_088616EC, 0x08960220u);
    frame_out(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08961428(Cpu *c);

/* (fighter): when its +77 is below zero, +7 one up, 0x08861848, 0x0886DDCC and 0x0886B144 (fighter,
 * 0x55); else 0x08861848 and 0x0886DDCC (0x20 frame). */
SFA_FUNC(08960888, by_77_neg_up_b144_55) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = *B(o + 7);
        ARG(0) = o;
        ARG(1) += 1;
        *B(o + 7) = (uint8_t)ARG(1);
        call(c, f_08861848, 0x089608B4u);
        ARG(0) = o; call(c, f_0886DDCC, 0x089608BCu);
        ARG(0) = o; ARG(1) = 0x55; call(c, f_0886B144, 0x089608C8u);
    } else {
        ARG(0) = o; call(c, f_08861848, 0x089608D8u);
        ARG(0) = o; call(c, f_0886DDCC, 0x089608E0u);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08961428; when it answers below zero and y (+22) is not past its floor (+132), it
 * lands there (+20, +73 cleared) and 0x0886469C; else 0x08861848 (0x20 frame). */
SFA_FUNC(08960E04, f1428_land_469c) {
    gaddr o = frame_x_in(c);
    call(c, f_08961428, 0x08960E18u);
    if ((int32_t)RESULT < 0) {
        ARG(0) = (uint32_t)S16(o + 132);
        ARG(1) = (uint32_t)S16(o + 22);
        ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
        if (ARG(1) == 0) {
            *H(o + 22) = (uint16_t)ARG(0);
            *H(o + 20) = 0;
            *B(o + 73) = 0;
            ARG(0) = o; call(c, f_0886469C, 0x08960E48u);
            frame_s0_out(c); return;
        }
    }
    ARG(0) = o; call(c, f_08861848, 0x08960E58u);
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_0886469C(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886DB2C(Cpu *c);
void f_0886DDCC(Cpu *c);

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
    frame_out(c);
}

/* (fighter): its count at +82 one down; once it is below zero, its owner's (+92) +543 = 5 and
 * 0x0886469C; else 0x0886DB2C and 0x08861848 (0x20 frame). */
SFA_FUNC(089602A4, count_82_owner_543_469c) {
    gaddr o = frame_x_in(c);
    ARG(0) = (uint32_t)S16(o + 82);
    ARG(2) = ARG(0) - 1;
    ARG(1) = ARG(2) << 16;
    ARG(0) = *W(o + 92);
    ARG(1) = (uint32_t)((int32_t)ARG(1) >> 16);
    *H(o + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) < 0) {
        ARG(1) = 5;
        *B(ARG(0) + 543) = 5;
        ARG(0) = o; call(c, f_0886469C, 0x089602E0u);
    } else {
        ARG(0) = o; call(c, f_0886DB2C, 0x089602F0u);
        ARG(0) = o; call(c, f_08861848, 0x089602F8u);
    }
    frame_s0_out(c);
}

/* (fighter): 0x08861848; when its +77 is below zero, +7 one up, +77 cleared, in the air (+73 = 1) and
 * 0x0886B144 (fighter, 0x58); else 0x0886DDCC (0x20 frame). */
SFA_FUNC(08960FA8, f61848_by_77_neg_jump_b144_58) {
    gaddr o = frame_x_in(c);
    call(c, f_08861848, 0x08960FBCu);
    ARG(0) = (uint32_t)S8(o + 77);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(o + 7);
        ARG(1) = 1;
        ARG(0) += 1;
        *B(o + 7) = (uint8_t)ARG(0);
        *B(o + 77) = 0;
        *B(o + 73) = 1;
        ARG(0) = o; ARG(1) = 0x58; call(c, f_0886B144, 0x08960FECu);
    } else {
        ARG(0) = o; call(c, f_0886DDCC, 0x08960FFCu);
    }
    frame_s0_out(c);
}

SFA_FUNC(089605C8, step_7_by_192_5e10) { step_7_by_192_at(c, 0x08A85E10u, 0x08A85E44u, 0x089605FCu, 0x08960620u); }



void f_08861848(Cpu *c);
void f_08961448(Cpu *c);

/* (fighter): 0x08861848 unless its +77 is set; then 0x08961448, and when that answers below zero and y
 * (+22) is not past its floor (+132), it lands (y the floor, +7 one up, +20 and +73 cleared) (0x20
 * frame). */
SFA_FUNC(0896100C, unless_77_61848_1448_land) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) == 0) { ARG(0) = o; call(c, f_08861848, 0x0896102Cu); }
    ARG(0) = o; call(c, f_08961448, 0x08961034u);
    if ((int32_t)RESULT < 0) {
        ARG(0) = (uint32_t)S16(o + 132);
        ARG(1) = (uint32_t)S16(o + 22);
        ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
        if (ARG(1) == 0) {
            ARG(1) = *B(o + 7);
            *H(o + 22) = (uint16_t)ARG(0);
            ARG(0) = ARG(1) + 1;
            *B(o + 7) = (uint8_t)ARG(0);
            *H(o + 20) = 0;
            *B(o + 73) = 0;
        }
    }
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);

/* (fighter): 0x08861848; when its +77 is set, +7 one up, its speeds set (+96 -0x10000, +100 0x40000,
 * +104 0, +108 -0x7000) and 0x0886DDCC; else 0x0886DEC8 (0x20 frame). */
SFA_FUNC(0896092C, f61848_if_77_jump_ddcc_or_dec8_c) {
    gaddr o = frame_x_in(c);
    call(c, f_08861848, 0x08960940u);
    ARG(0) = (uint32_t)S8(o + 77);
    if (ARG(0) == 0) { ARG(0) = o; call(c, f_0886DEC8, 0x0896098Cu); frame_s0_out(c); return; }
    ARG(0) = *B(o + 7);
    ARG(1) = 0xFFFF0000u;
    ARG(0) += 1;
    *B(o + 7) = (uint8_t)ARG(0);
    *W(o + 96) = 0xFFFF0000u;
    ARG(0) = 0x40000;
    *W(o + 100) = 0x40000;
    ARG(0) = 0xFFFF9000u;
    *W(o + 104) = 0;
    *W(o + 108) = 0xFFFF9000u;
    ARG(0) = o; call(c, f_0886DDCC, 0x0896097Cu);
    frame_s0_out(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_08961448(Cpu *c);

/* (fighter): 0x08961448; once y (+22) is not past its floor (+132), it lands there (+20, +73, +235,
 * +262 cleared), +7 one up and 0x088616EC (fighter, 0xC); else 0x08861848 (0x20 frame). */
SFA_FUNC(08960500, f1448_land_16ec_c) {
    gaddr o = frame_x_in(c);
    call(c, f_08961448, 0x08960514u);
    ARG(0) = (uint32_t)S16(o + 132);
    ARG(1) = (uint32_t)S16(o + 22);
    ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
    if (ARG(1) != 0) { ARG(0) = o; call(c, f_08861848, 0x08960564u); frame_s0_out(c); return; }
    ARG(1) = *B(o + 7);
    *H(o + 22) = (uint16_t)ARG(0);
    ARG(0) = ARG(1) + 1;
    *B(o + 7) = (uint8_t)ARG(0);
    *H(o + 20) = 0;
    *B(o + 73) = 0;
    *B(o + 235) = 0;
    *B(o + 262) = 0;
    ARG(0) = o; ARG(1) = 0xC; call(c, f_088616EC, 0x08960554u);
    frame_s0_out(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);

/* (fighter): its count at +82 one down; once below zero, +7 one up, +82 the half-word for its +194 at
 * 0x08A85DD6 and 0x088616EC (fighter, 0x62); else 0x08861848 (0x20 frame). */
SFA_FUNC(0896022C, count_82_16ec_62) {
    frame_ra_in(c);
    ARG(2) = (uint32_t)S16(ARG(0) + 82) - 1;
    ARG(3) = ARG(2) << 16;
    ARG(1) = (uint32_t)((int32_t)ARG(3) >> 16);
    *H(ARG(0) + 82) = (uint16_t)ARG(2);
    if ((int32_t)ARG(1) >= 0) { call(c, f_08861848, 0x08960254u); frame_out(c); return; }
    ARG(1) = ARG(0);
    ARG(0) = *B(ARG(1) + 7) + 1u;
    ARG(2) = (uint32_t)S8(ARG(1) + 194);
    *B(ARG(1) + 7) = (uint8_t)ARG(0);
    ARG(0) = ARG(2) + ARG(2);
    ARG(2) = 0x08A85DD6u;
    ARG(0) += ARG(2);
    ARG(2) = *H(ARG(0));
    ARG(0) = ARG(1);
    *H(ARG(1) + 82) = (uint16_t)ARG(2);
    ARG(1) = 0x62; call(c, f_088616EC, 0x08960298u);
    frame_out(c);
}

/* (fighter): +7 one up, the byte at 0x092E124B = 0x30, 0x0886B68C (fighter, 0x5D), 0x0886E3CC (fighter,
 * 9, 0x18) and (its owner (+92), 9, 0x18), then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08960A20, up_b68c_5d_two_e3cc_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(c->r[16] + 92);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(1) = 0x092E1228u;
    ARG(0) = 0x30;
    *B(ARG(1) + 35) = 0x30;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    ARG(1) = 0x5D; call(c, f_0886B68C, 0x08960A60u);
    ARG(0) = c->r[16]; ARG(1) = 9; ARG(2) = 0x18; call(c, f_0886E3CC, 0x08960A70u);
    ARG(0) = c->r[17]; ARG(1) = 9; ARG(2) = 0x18; call(c, f_0886E3CC, 0x08960A80u);
    ARG(0) = c->r[16]; call(c, f_0886DDCC, 0x08960A88u);
    tail_s0_s1(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_08961448(Cpu *c);

/* (fighter, k): +96 and +100 from the pair of half-words for k at 0x08A85CAC (each << 8), then
 * 0x088616EC (fighter, 0x52 + the byte for k at 0x08A85C6C) (0x20 frame). */
SFA_FUNC(08960130, speeds_by_k_16ec_52) {
    frame_ra_in(c);
    ARG(1) = (uint32_t)(int32_t)(int8_t)ARG(1);
    ARG(2) = ARG(1) << 1;
    ARG(3) = 0x08A85CACu;
    ARG(2) += ARG(2);
    ARG(2) += ARG(3);
    ARG(3) = (uint32_t)S16(ARG(2));
    *W(ARG(0) + 96) = ARG(3);
    ARG(2) = (uint32_t)S16(ARG(2) + 2);
    ARG(3) = *W(ARG(0) + 96);
    *W(ARG(0) + 100) = ARG(2);
    ARG(2) = *W(ARG(0) + 100);
    ARG(3) <<= 8;
    *W(ARG(0) + 96) = ARG(3);
    ARG(2) <<= 8;
    *W(ARG(0) + 100) = ARG(2);
    ARG(2) = 0x08A85C6Cu;
    ARG(1) += ARG(2);
    ARG(1) = *B(ARG(1));
    ARG(1) = (ARG(1) + 0x52) & 0xFFFF; call(c, f_088616EC, 0x08960198u);
    frame_out(c);
}

/* (fighter): 0x08861848 unless its +77 is 2; then 0x08961448, and when that answers below zero and y
 * (+22) is not past its floor (+132), it lands there (+20 cleared), +7 one up, +74 = 1 and 0x08861848;
 * then 0x0886DDCC (0x20 frame). */
SFA_FUNC(0896099C, unless_77_2_then_1448_land_ddcc) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    ARG(2) = 2;
    if (ARG(1) != 2) { ARG(0) = o; call(c, f_08861848, 0x089609C0u); }
    ARG(0) = o; call(c, f_08961448, 0x089609C8u);
    if ((int32_t)RESULT < 0) {
        ARG(0) = (uint32_t)S16(o + 132);
        ARG(1) = (uint32_t)S16(o + 22);
        ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
        if (ARG(1) == 0) {
            ARG(1) = *B(o + 7);
            *H(o + 22) = (uint16_t)ARG(0);
            ARG(0) = ARG(1) + 1;
            *B(o + 7) = (uint8_t)ARG(0);
            ARG(0) = 1;
            *H(o + 20) = 0;
            *B(o + 74) = 1;
            ARG(0) = o; call(c, f_08861848, 0x08960A08u);
        }
    }
    ARG(0) = o; call(c, f_0886DDCC, 0x08960A10u);
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_08961448(Cpu *c);

/* (fighter): unless its +77 is set, +74 = 1 and 0x08861848; then 0x08961448, and when that answers
 * below zero and y (+22) is not past its floor (+132), it lands there (+20, +73 cleared), +7 one up,
 * +74 = 1 and 0x08861848 (0x20 frame). */
SFA_FUNC(08960B24, unless_77_74_1448_land) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    if (ARG(1) == 0) {
        ARG(0) = 1;
        *B(o + 74) = 1;
        ARG(0) = o; call(c, f_08861848, 0x08960B4Cu);
    }
    ARG(0) = o; call(c, f_08961448, 0x08960B54u);
    if ((int32_t)RESULT < 0) {
        ARG(0) = (uint32_t)S16(o + 132);
        ARG(1) = (uint32_t)S16(o + 22);
        ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
        if (ARG(1) == 0) {
            ARG(1) = *B(o + 7);
            *H(o + 22) = (uint16_t)ARG(0);
            ARG(0) = ARG(1) + 1;
            *B(o + 7) = (uint8_t)ARG(0);
            *H(o + 20) = 0;
            ARG(0) = 1;
            *B(o + 73) = 0;
            *B(o + 74) = 1;
            ARG(0) = o; call(c, f_08861848, 0x08960B98u);
        }
    }
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_0886B144(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);

/* (fighter): when its +77 is set, +7 one up, the byte at 0x092E124B = 0x30, 0x0886E3CC (fighter, 9,
 * 0x18) and (its owner (+92), 9, 0x18) and 0x0886B68C (fighter, 0x5C); then 0x08861848 and 0x0886DDCC
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089607FC, if_77_two_e3cc_b68c_5c_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        ARG(1) = 0x30;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x092E1228u;
        *B(ARG(0) + 35) = 0x30;
        ARG(0) = c->r[16]; ARG(1) = 9; ARG(2) = 0x18; call(c, f_0886E3CC, 0x08960848u);
        ARG(0) = c->r[17]; ARG(1) = 9; ARG(2) = 0x18; call(c, f_0886E3CC, 0x08960858u);
        ARG(0) = c->r[16]; ARG(1) = 0x5C; call(c, f_0886B68C, 0x08960864u);
    }
    ARG(0) = c->r[16]; call(c, f_08861848, 0x0896086Cu);
    ARG(0) = c->r[16]; call(c, f_0886DDCC, 0x08960874u);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; then when bit 7 of its +77 is set, +77 cleared, +7 one up, its speeds set (+96
 * 0x13000, +100 0x80000, +104 0, +108 -0xB000), 0x0886DDCC and 0x0886B144 (fighter, 0x56); else
 * 0x0886DDCC (0x20 frame). */
SFA_FUNC(08960A9C, f61848_by_77_neg_leap_b144_56) {
    gaddr o = frame_x_in(c);
    call(c, f_08861848, 0x08960AB0u);
    ARG(0) = (uint32_t)S8(o + 77);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = o; call(c, f_0886DDCC, 0x08960B14u); frame_s0_out(c); return; }
    ARG(0) = *B(o + 7);
    *B(o + 77) = 0;
    ARG(0) += 1;
    *B(o + 7) = (uint8_t)ARG(0);
    ARG(0) = 0x13000;
    *W(o + 96) = 0x13000;
    ARG(0) = 0x80000;
    *W(o + 100) = 0x80000;
    ARG(0) = 0xFFFF0000u;
    *W(o + 104) = 0;
    ARG(0) = 0xFFFF5000u;
    *W(o + 108) = 0xFFFF5000u;
    ARG(0) = o; call(c, f_0886DDCC, 0x08960AF8u);
    ARG(0) = o; ARG(1) = 0x56; call(c, f_0886B144, 0x08960B04u);
    frame_s0_out(c);
}



void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_0895D3E0(Cpu *c);
void f_08961448(Cpu *c);

/* (fighter): with its +123 set, 0x0886E3CC (fighter, 9, 0x10) and 0x0895D3E0; else 0x08961448 (below
 * zero: +96 and +104 cleared) and once it is falling (+100 below zero) +7 one up, +96 = 0x8000, +104
 * cleared and 0x088616EC (fighter, 6), until then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08960460, by_123_d3e0_or_1448_fall_16ec_6) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 123);
    if (ARG(1) != 0) {
        ARG(0) = o; ARG(1) = 9; ARG(2) = 0x10; call(c, f_0886E3CC, 0x08960488u);
        ARG(0) = o; call(c, f_0895D3E0, 0x08960490u);
        frame_s0_out(c); return;
    }
    ARG(0) = o; call(c, f_08961448, 0x089604A0u);
    if ((int32_t)RESULT < 0) {
        *W(o + 96) = 0;
        *W(o + 104) = 0;
    }
    ARG(0) = *W(o + 100);
    if ((int32_t)ARG(0) >= 0) { ARG(0) = o; call(c, f_08861848, 0x089604F0u); frame_s0_out(c); return; }
    ARG(0) = *B(o + 7);
    ARG(1) = 0x8000;
    ARG(0) += 1;
    *B(o + 7) = (uint8_t)ARG(0);
    *W(o + 96) = 0x8000;
    *W(o + 104) = 0;
    ARG(0) = o;
    ARG(1) = 6; call(c, f_088616EC, 0x089604E0u);
    frame_s0_out(c);
}



void f_088616EC(Cpu *c);
void f_0887DD30(Cpu *c);

/* (fighter): +7 from the side's (+194) byte at 0x08A85DDC, +127 = 0xE and the opponent's (+92) +127
 * 0x15 when it is in the air (+73), else 0xE; 0x0887DD30 (fighter, +76), +696 and +123 cleared, +262 and
 * +235 = 1, the speeds +96, +104, +100 and +108 from the side's row of 0x08A85DE0 and the move +194 * 2
 * + 0x5D (s0 kept, 0x20 frame). */
SFA_FUNC(08960308, throw_start_5ddc_rows) {
    gaddr o = frame_x_in(c);
    ARG(0) = (uint32_t)S8(o + 194);
    ARG(1) = *W(o + 92);
    ARG(2) = *B(ARG(0) + 0x08A85DDCu);
    *B(o + 7) = (uint8_t)ARG(2);
    *B(o + 127) = 0xE;
    ARG(2) = (uint32_t)S8(ARG(1) + 73);
    ARG(0) = ARG(2) != 0 ? 0x15 : 0xE;
    *B(ARG(1) + 127) = (uint8_t)ARG(0);
    ARG(1) = (uint32_t)S8(o + 76);
    ARG(0) = o; call(c, f_0887DD30, 0x08960364u);
    ARG(0) = (uint32_t)S8(o + 194);
    *B(o + 696) = 0;
    *B(o + 123) = 0;
    *B(o + 262) = 1;
    *B(o + 235) = 1;
    ARG(1) = (ARG(0) << 4) + 0x08A85DE0u;
    *W(o + 96) = *W(ARG(1));
    *W(o + 104) = *W(ARG(1) + 4);
    ARG(2) = *W(ARG(1) + 8);
    *W(o + 100) = ARG(2);
    *W(o + 108) = *W(ARG(1) + 12);
    ARG(1) = ((ARG(0) << 1) + 0x5D) & 0xFFFF;
    ARG(0) = o; call(c, f_088616EC, 0x089603C4u);
    frame_s0_out(c);
}



void f_08861848(Cpu *c);
void f_0886B68C(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886E3CC(Cpu *c);
void f_08961448(Cpu *c);

/* (fighter): 0x08861848 while +77 is clear, then 0x08961448; above the floor +132 0x0886DDCC only; on it
 * y set to the floor (+20 and +73 cleared) and, with +77 set, the bounce: +7 one up, speed (0x20000, 0)
 * with up 0x80000 and -0x6000 pull, the shake (+35 of 0x092E1228 = 0x30), 0x0886B68C (fighter, 0x5E) and
 * 0x0886E3CC (9, 0x18) for it and its opponent (+92); then 0x0886DDCC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08960EB4, land_bounce_1448_5e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    ARG(1) = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (ARG(1) == 0) { ARG(0) = c->r[16]; call(c, f_08861848, 0x08960EDCu); }
    ARG(0) = c->r[16]; call(c, f_08961448, 0x08960EE4u);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    ARG(1) = (uint32_t)S16(c->r[16] + 22);
    ARG(1) = (int32_t)ARG(0) < (int32_t)ARG(1);
    if (ARG(1) != 0) {
        ARG(0) = c->r[16]; call(c, f_0886DDCC, 0x08960F00u);
        tail_s0_s1(c);
        return;
    }
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    *B(c->r[16] + 73) = 0;
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; call(c, f_0886DDCC, 0x08960F20u);
        tail_s0_s1(c);
        return;
    }
    *B(c->r[16] + 7) = (uint8_t)(*B(c->r[16] + 7) + 1);
    *W(c->r[16] + 96) = 0x20000;
    *W(c->r[16] + 100) = 0x80000;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 108) = 0xFFFFA000u;
    *B(0x092E1228u + 35) = 0x30;
    ARG(0) = c->r[16];
    ARG(1) = 0x5E; call(c, f_0886B68C, 0x08960F6Cu);
    ARG(0) = c->r[16];
    ARG(1) = 9;
    ARG(2) = 0x18; call(c, f_0886E3CC, 0x08960F7Cu);
    ARG(0) = c->r[17];
    ARG(1) = 9;
    ARG(2) = 0x18; call(c, f_0886E3CC, 0x08960F8Cu);
    ARG(0) = c->r[16]; call(c, f_0886DDCC, 0x08960F94u);
    tail_s0_s1(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_08861848(Cpu *c);
void f_0886A6D4(Cpu *c);
void f_0886DEC8(Cpu *c);

/* (fighter): while +77 is clear 0x08861848; then with 0x0886A6D4 (fighter, 0x55, or 0x56 with +193
 * set) failing +7 one up and 0x08861848; else it faces away from the 0x08821330 object when left of its
 * x + 0xC0 (with +373 set) or turns by bit 0 of +752, then +7 = 7, turned again and the move 0x1D with
 * +193 set, else +7 = 3 and the move 0x1E, and 0x0886DEC8 (s0 kept, 0x20 frame). */
SFA_FUNC(08960654, special_55_56_turn_1d_1e) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(1) = (uint32_t)S8(c->r[16] + 77);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x55;
    if (ARG(1) == 0) {
        ARG(0) = c->r[16]; call(c, f_08861848, 0x08960678u);
        frame_s0_out(c); return;
    }
    ARG(1) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(1) != 0) ARG(0) = 0x56;
    ARG(1) = ARG(0);
    ARG(0) = c->r[16]; call(c, f_0886A6D4, 0x08960698u);
    if (RESULT == 0) {
        ARG(1) = *B(c->r[16] + 7) + 1;
        ARG(0) = c->r[16];
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        call(c, f_08861848, 0x089606B4u);
        frame_s0_out(c); return;
    }
    if (S8(c->r[16] + 373) != 0) {
        ARG(0) = c->r[16]; call(c, f_08821330, 0x089606CCu);
        ARG(0) = (uint32_t)S16(RESULT + 18) + 0xC0;
        ARG(1) = (int32_t)S16(c->r[16] + 18) < (int32_t)ARG(0);
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (ARG(1) != 0) { ARG(1) = 1; *B(c->r[16] + 11) = 1; }
        else *B(c->r[16] + 11) = 0;
    } else {
        ARG(1) = *H(c->r[16] + 752) & 1;
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (ARG(1) != 0) {
            ARG(1) = *B(c->r[16] + 11) ^ 1;
            *B(c->r[16] + 11) = (uint8_t)ARG(1);
        }
    }
    int b193 = ARG(0) != 0;
    ARG(0) = 3;
    uint32_t ra;
    if (b193) {
        ARG(0) = *B(c->r[16] + 11);
        ARG(1) = 7;
        *B(c->r[16] + 7) = 7;
        ARG(0) ^= 1;
        *B(c->r[16] + 11) = (uint8_t)ARG(0);
        ARG(1) = 0x1D; ra = 0x08960738u;
    } else {
        *B(c->r[16] + 7) = 3;
        ARG(1) = 0x1E; ra = 0x08960750u;
    }
    ARG(0) = c->r[16]; c->r[31] = ra; f_088616EC(c);
    ARG(0) = c->r[16]; call(c, f_0886DEC8, 0x08960758u);
    frame_s0_out(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_0886AE04(Cpu *c);
void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c);

/* (fighter): 0x0886AE04 with 0x71 (0x72 with +193): when it fails the next step and 0x2E; otherwise
 * the facing set (towards the 0x08821330 partner within 0xC0 with +373, else turned by pad +752 bit 1),
 * 12 at +0x53 and step 2 standing (+100 0) with 0x20 and 0x0886DDCC, or with +193 step 7 turned round
 * and dropping (-0x4000) with 0x1F and 0x0886DEC8 (s0..s2 and ra kept at +16). */
SFA_FUNC(08960BE4, start_turn_71) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(1) = S8(c->r[16] + 193) != 0 ? 0x72 : 0x71;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    ARG(0) = c->r[16]; call(c, f_0886AE04, 0x08960C18u);
    if (RESULT == 0) {
        ARG(1) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(1);
        ARG(0) = c->r[16]; ARG(1) = 0x2E;
        call(c, f_088616EC, 0x08960C38u);
    } else {
        c->r[18] = 0xC;
        c->r[17] = c->r[16] + 0x52;
        if (S8(c->r[16] + 373) != 0) {
            ARG(0) = c->r[16]; call(c, f_08821330, 0x08960C54u);
            ARG(0) = (uint32_t)S16(RESULT + 18) + 0xC0;
            ARG(1) = (int32_t)(uint32_t)S16(c->r[16] + 18) < (int32_t)ARG(0);
            if (ARG(1) != 0) { ARG(1) = 1; *B(c->r[16] + 11) = 1; }
            else *B(c->r[16] + 11) = 0;
        } else {
            ARG(1) = *H(c->r[16] + 752) & 1;
            if (ARG(1) != 0) { ARG(1) = *B(c->r[16] + 11) ^ 1; *B(c->r[16] + 11) = (uint8_t)ARG(1); }
        }
        ARG(0) = (uint32_t)S8(c->r[16] + 193);
        if (ARG(0) != 0) {
            *B(c->r[16] + 7) = 7;
            *B(c->r[16] + 11) = (uint8_t)(*B(c->r[16] + 11) ^ 1);
            *W(c->r[16] + 96) = 0;
            *W(c->r[16] + 100) = 0;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = 0xFFFFC000u;
            *B(c->r[17] + 1) = (uint8_t)c->r[18];
            ARG(0) = c->r[16]; ARG(1) = 0x1F;
            call(c, f_088616EC, 0x08960CDCu);
            ARG(0) = c->r[16]; call(c, f_0886DEC8, 0x08960CE4u);
        } else {
            *B(c->r[16] + 7) = 2;
            *B(c->r[17] + 1) = (uint8_t)c->r[18];
            *W(c->r[16] + 100) = 0;
            ARG(0) = c->r[16]; ARG(1) = 0x20;
            call(c, f_088616EC, 0x08960D04u);
            ARG(0) = c->r[16]; call(c, f_0886DDCC, 0x08960D0Cu);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08961498(Cpu *c);

/* (obj): the direction (0..63, rounded) from the object to its owner's (+92) x and y + 22
 * (0x08961498). */
SFA_FUNC(089600F4, dir_to_owner) {
    frame_ra_in(c);
    ARG(1) = *W(ARG(0) + 92);
    ARG(2) = (uint32_t)S16(ARG(1) + 22) + 0x16;
    ARG(1) = (uint32_t)S16(ARG(1) + 18);
    ARG(2) <<= 16;
    ARG(2) = (uint32_t)((int32_t)ARG(2) >> 16);
    call(c, f_08961498, 0x08960118u);
    ARG(0) = RESULT + 2;
    c->r[2] = (uint32_t)((int32_t)ARG(0) >> 2) & 0x3F;
    frame_out(c);
}



void f_088616EC(Cpu *c);
void f_0895FBA8(Cpu *c);

/* (fighter): with the owner's (+92) +73 set the timer (+840) counts down; while it lasts state 8
 * (+7), y at the floor and move 0x51 (0x088616EC); otherwise 0x0895FBA8. */
SFA_FUNC(0896000C, timer_840_move51) {
    frame_ra_in(c);
    ARG(1) = *W(ARG(0) + 92);
    ARG(1) = (uint32_t)S8(ARG(1) + 73);
    int hold = 0;
    if (ARG(1) != 0) {
        ARG(1) = *W(ARG(0) + 840) - 1;
        *W(ARG(0) + 840) = ARG(1);
        hold = (int32_t)ARG(1) >= 0;
    }
    if (hold) {
        ARG(1) = 8;
        ARG(2) = (uint32_t)S16(ARG(0) + 132);
        *B(ARG(0) + 7) = (uint8_t)ARG(1);
        *H(ARG(0) + 22) = (uint16_t)ARG(2);
        ARG(1) = 0x51; call(c, f_088616EC, 0x08960060u);
    } else { call(c, f_0895FBA8, 0x0896003Cu); }
    frame_out(c);
}


void f_088616EC(Cpu *c);
void f_0895FBF8(Cpu *c);

/* (fighter): with the owner's (+92) +73 set the timer (+840) counts down; while it lasts state 9
 * (+7), y 200 below the floor and move 0x4F; otherwise 0x0895FBF8. */
SFA_FUNC(0895FF08, timer_840_move4f) {
    frame_ra_in(c);
    ARG(1) = *W(ARG(0) + 92);
    ARG(1) = (uint32_t)S8(ARG(1) + 73);
    int hold = 0;
    if (ARG(1) != 0) {
        ARG(1) = *W(ARG(0) + 840) - 1;
        *W(ARG(0) + 840) = ARG(1);
        hold = (int32_t)ARG(1) >= 0;
    }
    if (hold) {
        ARG(1) = (uint32_t)S16(ARG(0) + 132);
        ARG(2) = 9;
        *B(ARG(0) + 7) = (uint8_t)ARG(2);
        ARG(1) += 0xC8;
        *H(ARG(0) + 22) = (uint16_t)ARG(1);
        ARG(1) = 0x4F; call(c, f_088616EC, 0x0895FF60u);
    } else { call(c, f_0895FBF8, 0x0895FF38u); }
    frame_out(c);
}



void f_08821330(Cpu *c);
void f_088616EC(Cpu *c);
void f_0895FBA8(Cpu *c);

/* (fighter, facing, dx): 0x08821330; with its owner airborne the +840 wait counts down: while it
 * lasts state 10, the facing, x at 0x08821330's plus dx and move 0x50; else 0x0895FBA8. */
SFA_FUNC(0895FF6C, wait_place_m50) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[16] = ARG(0);
    c->r[18] = ARG(1) & 0xFF;
    c->r[17] = ARG(2) & 0xFFFF;
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[19] = *W(c->r[16] + 92);
    call(c, f_08821330, 0x0895FF98u);
    ARG(0) = (uint32_t)S8(c->r[19] + 73);
    int wait = 0;
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[16] + 840) - 1;
        *W(c->r[16] + 840) = ARG(0);
        wait = (int32_t)ARG(0) >= 0;
    }
    if (!wait) { ARG(0) = c->r[16]; call(c, f_0895FBA8, 0x0895FFBCu); }
    else {
        ARG(0) = 0xA;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = (uint8_t)c->r[18];
        ARG(0) = c->r[16]; call(c, f_08821330, 0x0895FFD8u);
        ARG(1) = (uint32_t)S16(RESULT + 18);
        ARG(0) = c->r[16];
        ARG(1) += c->r[17];
        *H(c->r[16] + 18) = (uint16_t)ARG(1);
        ARG(1) = 0x50; call(c, f_088616EC, 0x0895FFF0u);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_0895FE60(Cpu *c);
void f_0895FE7C(Cpu *c);
void f_0895FED0(Cpu *c);
void f_0895FF08(Cpu *c);
void f_0895FF6C(Cpu *c);
void f_0896000C(Cpu *c);

/* (x): `check` negative runs `neg`; else 0x0895FED0 negative runs 0x0895FF6C (x, 1, 0). */
static void check_then(Cpu *c, void (*check)(Cpu *), int le, void (*neg)(Cpu *), uint32_t ra) {
    uint32_t x = frame_x_in(c);
    call1(c, x, check, ra);
    int32_t r = (int32_t)RESULT;
    if (le ? r > 0 : r < 0) call1(c, x, neg, ra + 0x10);
    else {
        call1(c, x, f_0895FED0, ra + 0x20);
        if ((int32_t)RESULT < 0) {
            ARG(0) = x; ARG(1) = 1; ARG(2) = 0;
            c->r[31] = ra + 0x34; f_0895FF6C(c);
        } else ARG(0) = x;
    }
    frame_s0_out(c);
}

SFA_FUNC(0895FD58, check_fe60) { check_then(c, f_0895FE60, 0, f_0895FF08, 0x0895FD6Cu); }

SFA_FUNC(0895FE08, check_fe7c) { check_then(c, f_0895FE7C, 1, f_0896000C, 0x0895FE1Cu); }



void f_089600F4(Cpu *c);
void f_08960130(Cpu *c);

/* (x): the direction +78 from 0x089600F4, stepped by 2 away from its flipped 0x20 half when it
 * comes back the same; 0x08960130 (x, +78), and the facing +11 by the x speed +96's sign. */
SFA_FUNC(0896006C, direction_78_turn) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    ARG(1) = (uint32_t)S8(x + 78);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = (ARG(1) ^ 0x20) & 0xFF;
    call(c, f_089600F4, 0x08960090u);
    uint32_t d = RESULT;
    ARG(1) = c->r[17] & 0x20;
    if (c->r[17] == (d & 0xFF)) d = (ARG(1) == 0 ? d + 2 : d - 2) & 0xFF;
    *B(x + 78) = (uint8_t)d;
    ARG(0) = x; ARG(1) = (uint32_t)S8(x + 78);
    call(c, f_08960130, 0x089600C8u);
    *B(x + 11) = (int32_t)*W(x + 96) >= 0 ? 1 : 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}


#include "../object/step.h"

SFA_FUNC(089601A4, step_089601A4) { run_step(c, *B(ARG(0) + 7), 0x08A85DACu, 5, 0x089601CCu); }



#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_088E3B18(Cpu *c);

SFA_FUNC(088E3BD0, call_088E3B18) { WRAP20(0x088E3BE0u, f_088E3B18); }

