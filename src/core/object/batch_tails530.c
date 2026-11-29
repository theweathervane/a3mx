/* Still longer character and object steps no scenario reaches, each written by hand from its translation,
 * the registers each leaves set kept as the PSP code leaves them. Checked with the snapshot test
 * (snaptest.c) where it can run them.
 */
#include "step.h"
#include "../guest_mem.h"

void f_08861848(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861674(Cpu *c);
void f_0886469C(Cpu *c); void f_0886DB2C(Cpu *c); void f_0886A530(Cpu *c); void f_08862004(Cpu *c);
void f_0886B144(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c); void f_08821424(Cpu *c); void f_0887C614(Cpu *c); void f_08864740(Cpu *c);
void f_088D3EC0(Cpu *c); void f_0886CA2C(Cpu *c);

void f_08863114(Cpu *c); void f_088D3A64(Cpu *c); void f_0886D468(Cpu *c); void f_088370D8(Cpu *c);
void f_088D31AC(Cpu *c); void f_08821368(Cpu *c); void f_088D2E04(Cpu *c); void f_089D8C40(Cpu *c);
void f_08821AA8(Cpu *c); void f_08821044(Cpu *c);

void f_0886B68C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887DD30(Cpu *c); void f_0887C408(Cpu *c);
void f_0882196C(Cpu *c); void f_08822EAC(Cpu *c); void f_0886E294(Cpu *c); void f_0886AE04(Cpu *c);
void f_0886C6EC(Cpu *c); void f_0886D2EC(Cpu *c); void f_08837098(Cpu *c); void f_08863A50(Cpu *c);
void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_08821330(Cpu *c); void f_0886BB1C(Cpu *c);
void f_088768F0(Cpu *c); void f_0887684C(Cpu *c); void f_0887DF88(Cpu *c); void f_088231C8(Cpu *c);
void f_08821A64(Cpu *c); void f_08863114(Cpu *c); void f_0886A6D4(Cpu *c); void f_0887FD2C(Cpu *c);
void f_0880A6CC(Cpu *c); void f_0880AEA8(Cpu *c); void f_08822D2C(Cpu *c); void f_089426E4(Cpu *c);
void f_088D3A64(Cpu *c); void f_088D2E04(Cpu *c); void f_088D31AC(Cpu *c); void f_08821AA8(Cpu *c);
void f_0880A6CC(Cpu *c); void f_0880B6CC(Cpu *c); void f_0881DF10(Cpu *c); void f_088259E8(Cpu *c);
void f_08825C08(Cpu *c); void f_08825C88(Cpu *c); void f_08826148(Cpu *c); void f_08826424(Cpu *c);
void f_0882C384(Cpu *c); void f_0882C410(Cpu *c); void f_0882C4D0(Cpu *c); void f_0882C558(Cpu *c);
void f_08833068(Cpu *c); void f_08836F24(Cpu *c); void f_08837690(Cpu *c); void f_0883771C(Cpu *c);
void f_088379B8(Cpu *c); void f_08838264(Cpu *c); void f_08839098(Cpu *c); void f_08839BE4(Cpu *c);
void f_0887C4CC(Cpu *c); void f_08886E18(Cpu *c); void f_08887AFC(Cpu *c); void f_088D2B5C(Cpu *c);

static void t_call0(Cpu *c, void (*fn)(Cpu *), uint32_t back) { c->r[31] = back; fn(c); }
static void t_call1(Cpu *c, uint32_t a, void (*fn)(Cpu *), uint32_t back) { ARG(0) = a; c->r[31] = back; fn(c); }
static void t_call2(Cpu *c, uint32_t a, uint32_t b, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; c->r[5] = b; c->r[31] = back; fn(c);
}
static void t_call3(Cpu *c, uint32_t a, uint32_t b, uint32_t d, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; c->r[5] = b; c->r[6] = d; c->r[31] = back; fn(c);
}

/* The rest of 0882C0A4's grid menu from step `from` of its direction checks (0-3 the new
 * presses 4/1/8/2 with the pressed word in a1, 4-7 the held ones with the held word in a0), in
 * its 0x40 frame (x s0, y s1, the pad s2). */
static void grid_menu_rest(Cpu *c, int from) {
    static void (*const move[4])(Cpu *) = { f_0882C384, f_0882C410, f_0882C4D0, f_0882C558 };
    static const uint32_t bit[4] = { 4, 1, 8, 2 };
    static const uint32_t back_new[4] = { 0x0882C110u, 0x0882C138u, 0x0882C160u, 0x0882C184u };
    static const uint32_t back_held[4] = { 0x0882C1C8u, 0x0882C208u, 0x0882C248u, 0x0882C284u };
    const uint32_t wait = 0x08B01F35u;
    uint32_t x = c->r[16], y = c->r[17], pad = c->r[18];
    int done = 0;
    if (from < 4) {
        uint32_t pressed = c->r[5];
        for (int i = from; i < 4 && !done; i++) {
            if (pressed & bit[i]) {
                *B(wait) = 0x14;
                t_call1(c, y, move[i], back_new[i]);
                done = 1;
            }
        }
        from = 4;
        if (!done) c->r[4] = *W(pad + 4);
    }
    if (!done) {
        uint32_t held = c->r[4];
        for (int i = from - 4; i < 4; i++) {
            if (held & bit[i]) {
                int32_t t = S8(wait) - 1;
                *B(wait) = (uint8_t)t;
                if ((int8_t)t < 0) {
                    *B(wait) = 6;
                    t_call1(c, y, move[i], back_held[i]);
                }
                break;
            }
        }
    }
    uint32_t buttons = *W(pad + 12);
    c->r[18] = buttons;
    if (buttons & 0x8080) {
        *H(x + 4) = (uint16_t)(*H(x + 4) + 1);
        t_call3(c, 0, 0x39, 0xC0, f_0887C4CC, 0x0882C2B0u);
        int32_t mode = S8(y + 79);
        if (mode == (int32_t)c->r[19] || mode == 4) *H(y + 56) = 3;
        else if (mode == 6) {
            int32_t side = S8(x + 53);
            c->r[16] = (uint32_t)side;
            if (side & 1) *H(y + 56) = 1;
            else if (side & 2) *H(y + 56) = 2;
        }
    } else if (buttons & 0x100) {
        *B(y + 79) = 0;
        *H(x + 4) = (uint16_t)(*H(x + 4) + 1);
        t_call3(c, 0, 0x39, 0xC0, f_0887C4CC, 0x0882C334u);
    }
    c->r[5] = 2; c->r[6] = 0x58; c->r[7] = 5; c->r[8] = 0xB;
    t_call1(c, 0x089FE0D0u, f_0880A6CC, 0x0882C350u);
    t_call0(c, f_08887AFC, 0x0882C358u);
    t_call0(c, f_0880B6CC, 0x0882C360u);
    t_call0(c, f_088D2B5C, 0x0882C368u);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
}

/* Tails of 0882C0A4's grid menu (entered from its direction checks). */
SFA_FUNC(0882C118, grid_menu_tail_new1) { grid_menu_rest(c, 1); }
SFA_FUNC(0882C140, grid_menu_tail_new8) { grid_menu_rest(c, 2); }
SFA_FUNC(0882C168, grid_menu_tail_new2) { grid_menu_rest(c, 3); }
SFA_FUNC(0882C1D0, grid_menu_tail_held1) { grid_menu_rest(c, 5); }
SFA_FUNC(0882C210, grid_menu_tail_held8) { grid_menu_rest(c, 6); }
SFA_FUNC(0882C250, grid_menu_tail_held2) { grid_menu_rest(c, 7); }

/* Tail of 0882CB34's three-row menu (a1 the pad word, after up/down): a confirm moves the page
 * +4 on (0x39); the three rows (s3/s2/s1 their texts) lit by the cursor +22, then the seven
 * calls of the frame; its 0x40 frame (s0..s3, ra) popped. */
SFA_FUNC(0882CC0C, three_row_menu_tail) {
    static const uint8_t y[3] = { 0x9D, 0xAD, 0xBD };
    static const uint32_t ra_lit[3] = { 0x0882CC58u, 0x0882CC9Cu, 0x0882CCE0u };
    static const uint32_t ra_dim[3] = { 0x0882CC74u, 0x0882CCB8u, 0x0882CCFCu };
    if (c->r[5] & 0x80) {
        *H(c->r[16] + 4) = (uint16_t)(*H(c->r[16] + 4) + 1);
        t_call3(c, 0, 0x39, 0xC0, f_0887C4CC, 0x0882CC34u);
    }
    uint32_t text[3] = { c->r[19], c->r[18], c->r[17] };
    for (int i = 0; i < 3; i++) {
        int lit = S16(c->r[16] + 22) == i;
        c->r[5] = 3; c->r[6] = 0x90; c->r[7] = y[i]; c->r[8] = lit ? 3 : 9;
        t_call1(c, text[i], f_0880A6CC, lit ? ra_lit[i] : ra_dim[i]);
        c->r[19] = (uint32_t)S16(c->r[16] + 22);
    }
    t_call0(c, f_08837690, 0x0882CD04u);
    t_call0(c, f_088379B8, 0x0882CD0Cu);
    t_call0(c, f_0883771C, 0x0882CD14u);
    t_call0(c, f_08886E18, 0x0882CD1Cu);
    t_call0(c, f_08887AFC, 0x0882CD24u);
    t_call0(c, f_0881DF10, 0x0882CD2Cu);
    t_call0(c, f_0880B6CC, 0x0882CD34u);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 32 + 4 * k);
    c->r[31] = *W(c->r[29] + 48);
    c->r[29] += 0x40;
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
                else t_call1(c, c->r[19], f_08839098, 0x08838154u);
            }
        } else if ((uint32_t)S8(d + 12) == 3) {
            c->r[6] = c->r[29] + 0x14;
            *B(d + 36) = 0;
            *B(d + 76) = 1;
            t_call2(c, d, c->r[29] + 0x10, f_08826148, 0x08838190u);
            *W(d + 112) = *W(c->r[29] + 16);
            *W(d + 116) = *W(c->r[29] + 20);
        } else {
            c->r[6] = c->r[29] + 0x14;
            t_call2(c, d, c->r[29] + 0x10, f_08826148, 0x088381B0u);
            c->r[6] = *W(c->r[29] + 16);
            c->r[7] = *W(c->r[29] + 20);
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
