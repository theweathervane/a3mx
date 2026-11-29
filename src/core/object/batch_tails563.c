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
void f_08821424(Cpu *c); void f_08863A50(Cpu *c); void f_0886CA2C(Cpu *c); void f_088D31EC(Cpu *c);
void f_088D3A64(Cpu *c); void f_088D3D94(Cpu *c); void f_088D3DD8(Cpu *c); void f_088D3E9C(Cpu *c);
void f_088D3EB8(Cpu *c); void f_088D4110(Cpu *c); void f_089B9114(Cpu *c); void f_089CACC8(Cpu *c);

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
/* (x): a landed hit's reaction (step 3). The 2P side holding the +491 bit 8 takes the special
 * start 0x089B9114 instead. Else 0x08863A50 and 0x0886CA2C (+194, +235 1) run and the reaction
 * comes from the air state +78, the crouch +193 and the strength +194 (0..2):
 *   standing 0x12 / 0x13 / 0x14 (0x1E for the +290 bit 4 on a medium hit),
 *   crouching 0x15 / 0x16 / 0x17,
 *   in the air 0x18 / 0x19 / 0x1A (0x1E with +96 halved for the +290 bit 4), and
 *   crouching in the air 0x1B / 0x1C / 0x1D. */
SFA_FUNC(089BDEF0, hit_reaction_pick) {
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0 && (S8(x + 491) & 8)) { call_x(c, x, f_089B9114, 0x089BDF5Cu); goto out; }
    *B(x + 7) = 3;
    call_x(c, x, f_08863A50, 0x089BDF28u);
    c->r[5] = (uint32_t)S8(x + 194);
    *B(x + 235) = 1;
    call_x(c, x, f_0886CA2C, 0x089BDF3Cu);
    c->r[6] = (uint32_t)S8(x + 78);
    int32_t s = S8(x + 194);
    c->r[5] = (uint32_t)s;
    int crouch = S8(x + 193) != 0;
    ARG(0) = x;
    if (s < 0 || s > 2) goto out;
    if (c->r[6] == 0) {
        if (!crouch) {
            static const uint32_t ra[3] = { 0x089BDF8Cu, 0x089BDFE0u, 0x089BDFACu };
            if (s == 1 && (*H(x + 290) & 4)) react_action(c, x, 0x1E, 0x089BDFD0u);
            else react_action(c, x, 0x12 + (uint32_t)s, ra[s]);
        } else {
            static const uint32_t ra[3] = { 0x089BE000u, 0x089BE034u, 0x089BE024u };
            react_action(c, x, 0x15 + (uint32_t)s, ra[s]);
        }
    } else if (!crouch) {
        static const uint32_t ra[3] = { 0x089BE05Cu, 0x089BE0C8u, 0x089BE07Cu };
        if (s == 1 && (*H(x + 290) & 4)) {
            int32_t v = (int32_t)*W(x + 96);
            c->r[5] = (uint32_t)(v >> 1) >> 31;
            *W(x + 96) = (uint32_t)((v + (int32_t)c->r[5]) >> 1);
            react_action(c, x, 0x1E, 0x089BE0B8u);
        } else react_action(c, x, 0x18 + (uint32_t)s, ra[s]);
    } else {
        static const uint32_t ra[3] = { 0x089BE0E8u, 0x089BE118u, 0x089BE128u };
        react_action(c, x, 0x1B + (uint32_t)s, ra[s]);
    }
out:
    frame_x_out(c);
}

/* (x): a fighter's guard crush recovery. Outside the round's pause (0x092E1228 +37 / +78) and
 * unless 0x088D3EB8 holds: without 0x088D4110 the state resets (+4 on, +1 / +5..+7 0). With
 * +142 clear, 0x088D31EC and the +140 countdown (or +123, or the +0 stage under 2) let the
 * +142 count rise and, when 0x088D4110 then agrees, the crush starts (0x089CACC8 (0), +0 1,
 * +234 0, +82 2, the 0x08AB2FDC table by +194 + 8, the speeds cleared, 0x088D3E9C (0), +260
 * by the 0x08AB6018 step pair). With +142 set, 0x088D31EC; +75 negative resets the state, else
 * at stage 2 up with +142 within +194 the +82 timer steps +142 on. Then 0x088D3DD8; always
 * 0x08821424. */
SFA_FUNC(089CBDE8, guard_crush_recover) {
    uint32_t x = frame_x_in(c);
    const uint32_t R = 0x092E1228u;
    ARG(0) = R;
    c->r[5] = (uint32_t)S8(R + 37);
    if (c->r[5] != 0 || S8(R + 78) != 0) goto tail;
    call_x(c, x, f_088D3EB8, 0x089CBE20u);
    if (c->r[2] != 0) goto out;
    call_x(c, x, f_088D4110, 0x089CBE30u);
    if (c->r[2] == 0) {
        ARG(0) = (uint32_t)*B(x + 4) + 1;
        *B(x + 1) = 0;
        *B(x + 4) = (uint8_t)ARG(0);
        *B(x + 5) = 0; *B(x + 6) = 0; *B(x + 7) = 0;
        goto done;
    }
    if (S8(x + 142) == 0) {
        call_x(c, x, f_088D31EC, 0x089CBE68u);
        ARG(0) = x + 1;
        c->r[5] = (uint32_t)S8(x + 140);
        c->r[6] = c->r[5] - 1;
        *B(x + 140) = (uint8_t)c->r[6];
        if ((int32_t)c->r[5] > 0 && S8(x + 123) == 0) {
            ARG(0) = *B(x) < 2;
            if (ARG(0) != 0) goto done;
        }
        c->r[5] = (uint32_t)S8(x + 142) + 1;
        *B(x + 142) = (uint8_t)c->r[5];
        call_x(c, x, f_088D4110, 0x089CBEACu);
        if (c->r[2] == 0) goto done;
        c->r[5] = 0;
        call_x(c, x, f_089CACC8, 0x089CBEBCu);
        *B(x + 234) = 0;
        *B(x) = 1;
        c->r[5] = 2;
        *H(x + 82) = 2;
        c->r[6] = (uint32_t)S8(x + 194) + 8;
        c->r[5] = 0x08AB2FDCu;
        call_x(c, x, f_088D3D94, 0x089CBEE8u);
        *W(x + 96) = 0;
        *W(x + 104) = 0;
        *W(x + 100) = 0;
        *W(x + 108) = 0;
        c->r[5] = 0;
        call_x(c, x, f_088D3E9C, 0x089CBF04u);
        uint32_t t = 0x08AB6018u + ((uint32_t)S8(x + 194) << 1);
        c->r[5] = (uint32_t)S8(x + 260);
        c->r[6] = (uint32_t)S8(t + 1);
        ARG(0) = c->r[5] + (c->r[6] - (uint32_t)S8(t));
        *B(x + 260) = (uint8_t)ARG(0);
        goto done;
    }
    call_x(c, x, f_088D31EC, 0x089CBF3Cu);
    if (S8(x + 75) < 0) {
        ARG(0) = (uint32_t)*B(x + 4) + 1;
        *B(x + 1) = 0;
        *B(x + 4) = (uint8_t)ARG(0);
        *B(x + 5) = 0; *B(x + 6) = 0; *B(x + 7) = 0;
        goto done;
    }
    {
        int32_t k = S8(x + 142);
        ARG(0) = (uint32_t)k;
        c->r[5] = S8(x + 194) < k;
        if (c->r[5] != 0) goto done;
        c->r[5] = *B(x) < 2;
        if (c->r[5] != 0) goto done;
        int32_t t = S16(x + 82) - 1;
        c->r[6] = (uint32_t)t << 16;
        *H(x + 82) = (uint16_t)t;
        c->r[5] = 1;
        if ((int16_t)t != 0) goto done;
        *B(x + 234) = 0;
        c->r[6] = 2;
        *B(x) = 1;
        ARG(0) = (uint32_t)k + 1;
        *H(x + 82) = 2;
        *B(x + 142) = (uint8_t)ARG(0);
    }
done:
    call_x(c, x, f_088D3DD8, 0x089CBFC4u);
tail:
    call_x(c, x, f_08821424, 0x089CBFCCu);
out:
    frame_x_out(c);
}
