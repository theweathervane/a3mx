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
void f_08863A50(Cpu *c); void f_0886CA2C(Cpu *c); void f_088D3180(Cpu *c); void f_088D3A64(Cpu *c);
void f_089C07BC(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}
static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* (x, code, ra): a hit reaction's action 0x088D3A64 (x, code). */
static void react_action(Cpu *c, uint32_t x, uint32_t code, uint32_t ra) {
    ARG(0) = x; c->r[5] = code; c->r[31] = ra; f_088D3A64(c);
}
/* The knock-down state: +192 2, steps 1, 0, 5, 0. */
static void knock_down_state(Cpu *c, uint32_t x) {
    c->r[5] = 1;
    *B(x + 192) = 2;
    *B(x + 4) = 1;
    ARG(0) = 5;
    *B(x + 5) = 0;
    *B(x + 6) = 5;
    *B(x + 7) = 0;
}
/* (x): a landed hit's reaction (step 3) for a second fighter. The 2P side holding the +491 bit
 * 8 takes the special start 0x089C07BC. Else 0x08863A50 and 0x0886CA2C (+194, +235 1) run; a
 * crouching fighter caught on the ground with the +290 bits 6 and more than 64 above the
 * floor is launched (knocked down, +96 0x20000 / 0x40000 / 0x60000 by the strength +194, +100
 * -0x20000, +108 -0x4000, 0x088D3180, action 0x1F). Otherwise the reaction comes from the air
 * state +78, the crouch +193 and the strength (0..2): standing 0x12 (knocked down) / 0x13 /
 * 0x14, crouching 0x15 / 0x16 / 0x17, in the air 0x18 (knocked down) / 0x19 / 0x1A, crouching
 * in the air 0x1B / 0x1C / 0x1D. */
SFA_FUNC(089C3634, hit_reaction_pick_b) {
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0 && (S8(x + 491) & 8)) { call_x(c, x, f_089C07BC, 0x089C36A0u); goto out; }
    *B(x + 7) = 3;
    call_x(c, x, f_08863A50, 0x089C366Cu);
    c->r[5] = (uint32_t)S8(x + 194);
    *B(x + 235) = 1;
    call_x(c, x, f_0886CA2C, 0x089C3680u);
    int crouch = S8(x + 193) != 0;
    c->r[5] = (uint32_t)S8(x + 193);
    int32_t s = S8(x + 194);
    c->r[6] = (uint32_t)s;
    int32_t air = S8(x + 78);
    ARG(0) = (uint32_t)air;
    if (crouch && air >= 0) {
        c->r[7] = *H(x + 290) & 6;
        c->r[8] = 6;
        if (c->r[7] == 6) {
            c->r[8] = (uint32_t)S16(x + 22);
            c->r[7] = (S16(x + 132) + 0x40) < (int32_t)c->r[8];
            if (c->r[7] != 0) {
                knock_down_state(c, x);
                *W(x + 104) = 0;
                ARG(0) = 0xFFFE0000u;
                c->r[5] = 0xFFFFC000u;
                *W(x + 100) = 0xFFFE0000u;
                *W(x + 108) = 0xFFFFC000u;
                if (s >= 0 && s <= 2) *W(x + 96) = 0x20000u * (uint32_t)(s + 1);
                call_x(c, x, f_088D3180, 0x089C3764u);
                c->r[5] = 0x1F;
                call_x(c, x, f_088D3A64, 0x089C3770u);
                goto out;
            }
        }
    }
    if (s < 0) { ARG(0) = crouch ? x : 2; goto out; }
    if (s > 2) { ARG(0) = x; goto out; }
    if (air == 0) {
        if (!crouch) {
            static const uint32_t ra[3] = { 0x089C37C8u, 0x089C37FCu, 0x089C37ECu };
            if (s == 0) knock_down_state(c, x);
            react_action(c, x, 0x12 + (uint32_t)s, ra[s]);
        } else {
            static const uint32_t ra[3] = { 0x089C381Cu, 0x089C3850u, 0x089C3840u };
            react_action(c, x, 0x15 + (uint32_t)s, ra[s]);
        }
    } else if (!crouch) {
        static const uint32_t ra[3] = { 0x089C3898u, 0x089C38CCu, 0x089C38BCu };
        if (s == 0) knock_down_state(c, x);
        react_action(c, x, 0x18 + (uint32_t)s, ra[s]);
    } else {
        static const uint32_t ra[3] = { 0x089C38ECu, 0x089C391Cu, 0x089C392Cu };
        react_action(c, x, 0x1B + (uint32_t)s, ra[s]);
    }
out:
    frame_x_out(c);
}
