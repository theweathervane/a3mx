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
void f_0880A6CC(Cpu *c); void f_0880AA74(Cpu *c); void f_0880B6CC(Cpu *c); void f_08813770(Cpu *c);
void f_08814134(Cpu *c); void f_08814320(Cpu *c); void f_08814574(Cpu *c); void f_08821044(Cpu *c);
void f_08821330(Cpu *c); void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_0882196C(Cpu *c);
void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c); void f_08821F9C(Cpu *c); void f_08822F54(Cpu *c);
void f_08837098(Cpu *c); void f_08837690(Cpu *c); void f_0883D44C(Cpu *c); void f_0886163C(Cpu *c);
void f_088616EC(Cpu *c); void f_08861848(Cpu *c); void f_08861A14(Cpu *c); void f_0886BF84(Cpu *c);
void f_0886CA2C(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_0886DFC4(Cpu *c);
void f_0886E3CC(Cpu *c); void f_08877258(Cpu *c); void f_0887C408(Cpu *c); void f_0887C614(Cpu *c);
void f_0887C6E4(Cpu *c); void f_088823E0(Cpu *c); void f_0888288C(Cpu *c); void f_08887AFC(Cpu *c);
void f_088D2E04(Cpu *c); void f_088D35B0(Cpu *c); void f_088DC0E0(Cpu *c); void f_088DF754(Cpu *c);
void f_088E0C48(Cpu *c); void f_088E60CC(Cpu *c); void f_08911550(Cpu *c); void f_08911C30(Cpu *c);
void f_08913018(Cpu *c); void f_089217D4(Cpu *c); void f_08921988(Cpu *c); void f_089335C4(Cpu *c);
void f_0893F894(Cpu *c); void f_08947BA8(Cpu *c); void f_08963F34(Cpu *c); void f_0896423C(Cpu *c);
void f_0897FD20(Cpu *c); void f_0898AF18(Cpu *c); void f_0898C640(Cpu *c); void f_0898D50C(Cpu *c);
void f_0898DA68(Cpu *c); void f_0898DBB8(Cpu *c); void f_089992CC(Cpu *c); void f_0899E9C4(Cpu *c);
void f_089A1FD4(Cpu *c); void f_089A5304(Cpu *c); void f_089A84DC(Cpu *c); void f_089A8AB4(Cpu *c);
void f_089AAD28(Cpu *c); void f_089ABE3C(Cpu *c); void f_089ABE88(Cpu *c); void f_089AF20C(Cpu *c);
void f_089B29CC(Cpu *c); void f_089CAD50(Cpu *c); void f_089CEF6C(Cpu *c); void f_089CEFC8(Cpu *c);
void f_089CF024(Cpu *c); void f_089CF0A4(Cpu *c); void f_089D1394(Cpu *c); void f_089D3C4C(Cpu *c);
void f_089D44D4(Cpu *c); void f_089E0B64(Cpu *c);
/* With +76 set: state 2 (+7), out of play (+237 -1), +82 30, 0x088823E0 (fighter, dx, look) by +73
 * (clear / set pairs) and fn; then 0x08861848. */
static void out_by_76(Cpu *c, uint32_t dx0, uint32_t lk0, uint32_t dx1, uint32_t lk1,
                      void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2; c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        if (c->r[5] != 0) { c->r[5] = dx1; ARG(0) = lk1; }
        else { c->r[5] = dx0; ARG(0) = lk0; }
        c->r[6] = ARG(0);
        ARG(0) = c->r[16]; c->r[31] = b1; f_088823E0(c);
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* check negative runs neg; otherwise once the owner is gone a timer byte (+0x334 + at) counts down
 * and at 0 state 2 (+7) and the move; else 0x08861848. */
static void sign_gone_timer(Cpu *c, void (*check)(Cpu *), uint32_t b0, void (*neg)(Cpu *), uint32_t b1,
                            uint32_t at, uint32_t move, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    if ((int32_t)c->r[2] < 0) { ARG(0) = c->r[16]; c->r[31] = b1; neg(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int live = (int32_t)ARG(0) >= 0;
        ARG(0) = c->r[16] + 0x334;
        int fire = 0;
        if (!live) {
            c->r[5] = (uint32_t)S8(ARG(0) + at) - 1;
            c->r[6] = c->r[5] << 24;
            *B(ARG(0) + at) = (uint8_t)c->r[5];
            ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
            fire = ARG(0) == 0;
            ARG(0) = 2;
        }
        if (fire) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = move; c->r[31] = b2; f_088616EC(c);
        } else { ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


/* (state): first (+6 clear) it starts (0x0880AA74, sound 0x134); once the game's +93 clears the
 * page (+2) steps on with +4 / +6 cleared and 0x08821F9C; then the 0x089FE2BC message (0x88, 5),
 * the shared passes and the end of frame. */
SFA_FUNC(08832F78, intro_page_step) {
    c->r[29] -= 0x30;
    c->r[5] = *H(ARG(0) + 6);
    *W(c->r[29] + 32) = c->r[31];
    int started = c->r[5] != 0;
    c->r[5] += 1;
    if (!started) {
        *H(ARG(0) + 6) = (uint16_t)c->r[5];
        c->r[31] = 0x08832F94u; f_0880AA74(c);
        ARG(0) = 0x134; c->r[31] = 0x08832F9Cu; f_0887C6E4(c);
    } else {
        c->r[5] = (uint32_t)S8(ARG(0) + 93);
        if (c->r[5] == 0) {
            c->r[5] = *H(ARG(0) + 2);
            *H(ARG(0) + 4) = 0;
            c->r[5] += 1;
            *H(ARG(0) + 2) = (uint16_t)c->r[5];
            *H(ARG(0) + 6) = 0;
            c->r[31] = 0x08832FC8u; f_08821F9C(c);
        }
    }
    c->r[5] = 2; c->r[6] = 0x88; c->r[7] = 5; c->r[8] = 0xB;
    ARG(0) = 0x089FE2BCu; c->r[31] = 0x08832FE4u; f_0880A6CC(c);
    c->r[31] = 0x08832FECu; f_08837690(c);
    c->r[31] = 0x08832FF4u; f_08887AFC(c);
    c->r[31] = 0x08832FFCu; f_0880B6CC(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (state): unless 0x08E75910's +93 is set: 0x089E0B64 (0, 0, 0), 0x08E75C48's three halfwords -1,
 * 0x08821F9C, the game's +4 / +6 / +8 / +18 cleared and 0x0883D44C. */
SFA_FUNC(0883DA8C, game_reset_d44c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0x08E75910u;
    c->r[5] = (uint32_t)S8(c->r[17] + 93);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 0; c->r[5] = 0;
        c->r[6] = 0; c->r[31] = 0x0883DAC0u; f_089E0B64(c);
        c->r[5] = 0x08E70000u;
        ARG(0) = 0xFFFFFFFFu;
        c->r[6] = c->r[5] + 0x5C48;
        *H(c->r[6] + 4) = (uint16_t)ARG(0);
        *H(c->r[6] + 2) = (uint16_t)ARG(0);
        *H(c->r[5] + 23624) = (uint16_t)ARG(0);
        c->r[31] = 0x0883DADCu; f_08821F9C(c);
        *H(c->r[17] + 4) = 0;
        *H(c->r[17] + 6) = 0;
        *H(c->r[17] + 8) = 0;
        *H(c->r[17] + 18) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0883DAF4u; f_0883D44C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (tail, s0 the link session): unless +36 is set 0x088E0C48 and its two buffers (+12 / +16) freed
 * (0x088DF754); the page (+0) on, slots and portraits freed, 0x08813770, 0x088DC0E0, the page on
 * again then reset with +24 counted on and +2 / +47 cleared; s0 and ra restored from the 0x20
 * frame. */
SFA_FUNC(088D7814, link_close_tail) {
    ARG(0) = (uint32_t)S8(c->r[16] + 36);
    if (ARG(0) == 0) {
        c->r[31] = 0x088D7828u; f_088E0C48(c);
        ARG(0) = *W(c->r[16] + 12); c->r[31] = 0x088D7830u; f_088DF754(c);
        ARG(0) = *W(c->r[16] + 16); c->r[31] = 0x088D7838u; f_088DF754(c);
    }
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    c->r[31] = 0x088D784Cu; f_08814134(c);
    c->r[31] = 0x088D7854u; f_08814574(c);
    c->r[31] = 0x088D785Cu; f_08814320(c);
    c->r[31] = 0x088D7864u; f_08813770(c);
    c->r[31] = 0x088D786Cu; f_088DC0E0(c);
    ARG(0) = *H(c->r[16]) + 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    ARG(0) = *H(c->r[16] + 24);
    *H(c->r[16] + 2) = 0;
    ARG(0) += 1;
    *H(c->r[16] + 24) = (uint16_t)ARG(0);
    *H(c->r[16]) = 0;
    *B(c->r[16] + 47) = 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (league): the round's stage for kinds 4 / 5 (+43) by the round (+37): 0..1 stage 23, 2
 * 0x088E60CC + 30, others 0x088E60CC + 32; other kinds return +37 + 22. */
SFA_FUNC(088E6150, league_round_stage) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 37);
    c->r[5] = *B(ARG(0) + 43);
    c->r[7] = 4;
    *W(c->r[29] + 16) = c->r[31];
    c->r[2] = c->r[6] + 0x16;
    int cup = c->r[5] == c->r[7];
    if (!cup) { c->r[7] = 5; cup = c->r[5] == c->r[7]; }
    if (cup) {
        c->r[5] = (int32_t)c->r[6] < 2;
        int early = c->r[5] != 0;
        c->r[5] = (int32_t)c->r[6] < 3;
        if (early && (int32_t)c->r[6] >= 0) c->r[2] = 0x17;
        else if (!early && c->r[5] != 0) { c->r[31] = 0x088E61ACu; f_088E60CC(c); c->r[2] += 0x1E; }
        else { c->r[31] = 0x088E61C4u; f_088E60CC(c); c->r[2] += 0x20; }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08911550 and 0x08913018; with +77: 0x08911C30 while +123 is clear, else the state
 * (+7) on, speeds 0x10000, pulls / +123 cleared; then 0x08861848 (also without +77). */
SFA_FUNC(08911A54, by_77_123_launch) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08911A68u; f_08911550(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08911A70u; f_08913018(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08911A84u; f_08861848(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08911A9Cu; f_08911C30(c); }
        else {
            ARG(0) = *B(c->r[16] + 7);
            c->r[5] = 0x10000;
            ARG(0) += 1;
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *W(c->r[16] + 96) = c->r[5];
            *W(c->r[16] + 100) = c->r[5];
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 108) = 0;
            *B(c->r[16] + 123) = 0;
            ARG(0) = c->r[16]; c->r[31] = 0x08911ACCu; f_08861848(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): without +77, 0x08921988 and, when 0x089217D4 says so, the state (+7) on, 0x0887C614,
 * y at the floor, +20 / +73 / +262 cleared and move 0x30; otherwise 0x08861848. */
SFA_FUNC(08921748, land_move30) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int land = 0;
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08921768u; f_08921988(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08921770u; f_089217D4(c);
        land = c->r[2] != 0;
    }
    if (land) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x0892178Cu; f_0887C614(c);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *H(c->r[16] + 20) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 262) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x30; c->r[31] = 0x089217ACu; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089217C4u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, target): thrown at the target (+4 1, y speed 0x20000, pull -0x1000, x speed the distance /
 * 64), look 0x08A6C0F8's +68 and 0x089335C4. */
SFA_FUNC(0893354C, throw_at_target) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    ARG(0) = 0x20000u;
    c->r[5] = 0xFFFFF000u;
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[16] + 108) = c->r[5];
    ARG(0) = *W(c->r[17] + 16);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = (uint32_t)((int32_t)(ARG(0) - c->r[5]) >> 6);
    c->r[6] = 0x08A70000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0x08A6C0F8u;
    c->r[5] = *W(ARG(0) + 68);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089335A4u; f_0882196C(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x089335B0u; f_089335C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): 0x0893F894 and its +82 timer; at 0 it restarts (+4 1, +5 0, +6 3, +7 1, pull -0x3000)
 * into move 0x21, else 0x08861848. */
SFA_FUNC(0893F818, timer82_move21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0893F82Cu; f_0893F894(c);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = (uint32_t)S8(ARG(0)) - 1;
    c->r[6] = c->r[5] << 24;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    int wait = ARG(0) != 0;
    ARG(0) = 1;
    if (!wait) {
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        c->r[5] = 3;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = (uint8_t)c->r[5];
        c->r[5] = 0xFFFFD000u;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *W(c->r[16] + 108) = c->r[5];
        ARG(0) = c->r[16];
        c->r[5] = 0x21; c->r[31] = 0x0893F874u; f_0886163C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0893F884u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +76 state 2, out of play, +82 30, 0x088823E0 (fighter, 0 / -36, 0x55 / 0x53 by
 * +73) and 0x08947BA8; then 0x08861848. */
SFA_FUNC(08943B08, out_by_76_7ba8) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 2; c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        ARG(0) = 0x1E;
        c->r[5] = (uint32_t)S8(c->r[16] + 73);
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        if (c->r[5] != 0) { c->r[5] = 0xFFFFFFDCu; c->r[6] = 0x53; c->r[31] = 0x08943B68u; f_088823E0(c); }
        else { c->r[5] = 0; c->r[6] = 0x55; c->r[31] = 0x08943B50u; f_088823E0(c); }
        ARG(0) = c->r[16]; c->r[31] = 0x08943B70u; f_08947BA8(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08943B78u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): first (+7 clear) the state on, +11 cleared and move 0x25 (0x26 when left of its
 * target, +600); after, 0x089992CC and 0x08861848. */
SFA_FUNC(0899913C, first_move25_26_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = *W(c->r[16] + 600);
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 11) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = (uint32_t)S16(c->r[5] + 18);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        int left = ARG(0) != 0;
        ARG(0) = c->r[16];
        if (left) { c->r[5] = 0x26; c->r[31] = 0x08999194u; f_0886163C(c); }
        else { c->r[5] = 0x25; c->r[31] = 0x08999184u; f_0886163C(c); }
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x089991A4u; f_089992CC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089991ACu; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its state handler (+7) from 0x08A9D740 and 0x089A5304, or at +192 2 from 0x08A9D754
 * and 0x0886DDCC. */
SFA_FUNC(089A4F74, state_tables_by_192) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 192);
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = 2;
    *W(c->r[29] + 20) = c->r[31];
    int two = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    c->r[5] = two ? 0x08A9D754u : 0x08A9D740u;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    if (two) {
        c->r[31] = 0x089A4FD8u; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x089A4FE0u; f_0886DDCC(c);
    } else {
        c->r[31] = 0x089A4FB0u; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x089A4FB8u; f_089A5304(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): out on +76 (-10 / -28, 0x68), then 0x089A8AB4. */
SFA_FUNC(089A6548, out_by_76_8ab4) { out_by_76(c, 0xFFFFFFF6u, 0x68, 0xFFFFFFE4u, 0x68, f_089A8AB4, 0x089A65A0u, 0x089A65A8u, 0x089A65B0u); }

/* (fighter): once the owner is gone the state (+7) on with a jump (y 0x90000, pull -0x2800, +73
 * set), move 0x16 and 0x0886DDCC; else 0x089A84DC. */
SFA_FUNC(089A7934, gone_jump_move16) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0xFFFFD800u;
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        *W(c->r[16] + 108) = ARG(0);
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
        ARG(0) = 0x90000u;
        *W(c->r[16] + 100) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x16; c->r[31] = 0x089A7984u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089A798Cu; f_0886DDCC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089A799Cu; f_089A84DC(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089ABE3C when 0x089ABE88 is negative, else the gone timer (+0x338) into move 0xD. */
SFA_FUNC(089ABD0C, sign_be88_timer) { sign_gone_timer(c, f_089ABE88, 0x089ABD20u, f_089ABE3C, 0x089ABD80u, 4, 0xD, 0x089ABD60u, 0x089ABD70u); }

/* (fighter): out on +76, then 0x089AF20C. */
SFA_FUNC(089AE8EC, out_by_76_f20c) { out_by_76(c, 0xD, 0x39, 1, 0x47, f_089AF20C, 0x089AE944u, 0x089AE94Cu, 0x089AE954u); }

/* (fighter): the state (+7) on, +235 / +696 cleared, 0x088D2E04 (fighter, 0x2D), +82 0x54, +262
 * set, +254 down by one without +80, 0x088D35B0 and move 0. */
SFA_FUNC(089BCA80, step7_2e04_move0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 235) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 696) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x2D; c->r[31] = 0x089BCAB0u; f_088D2E04(c);
    ARG(0) = 0x54;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 80);
    c->r[5] = 1;
    *B(c->r[16] + 262) = (uint8_t)c->r[5];
    if (ARG(0) == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 254) - 1;
        *B(c->r[16] + 254) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BCADCu; f_088D35B0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x089BCAE8u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Until the counter's +2 reaches the object's +119: by its +5 first (zero) or next with (obj,
 * counter), then drawn; once reached step 2 (+4). */
static void until_count(Cpu *c, void (*first)(Cpu *), uint32_t b1, void (*next)(Cpu *), uint32_t b2,
                        uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if (c->r[6] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        int on = c->r[5] != 0;
        c->r[5] = ARG(0);
        ARG(0) = c->r[16];
        if (on) { c->r[31] = b2; next(c); }
        else { c->r[31] = b1; first(c); }
        ARG(0) = c->r[16]; c->r[31] = b3; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, s0 the fighter): on 0x08877258 (fighter, 0x08A78D70) the state (+7) on, +262 cleared and
 * move 0x11 + +194 * 2, else 0x08861848; then 0x0886E3CC (fighter, 8, 4); s0..s2 and ra restored
 * from the 0x20 frame. */
SFA_FUNC(0894DA20, check_7258_move11_tail) {
    c->r[5] = 0x08A78D70u;
    ARG(0) = c->r[16];
    c->r[31] = 0x0894DA30u; f_08877258(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 1;
        c->r[5] = ARG(0) + 0x11;
        *B(c->r[16] + 262) = 0;
        c->r[5] &= 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0894D8E8u; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0894DA40u; f_08861848(c); }
    ARG(0) = c->r[16];
    c->r[5] = 8;
    c->r[6] = 4; c->r[31] = 0x0894DA80u; f_0886E3CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): 0x0896423C when 0x08963F34 is set; else once the owner is gone its +820 timer (at 0 the
 * state (+7) on and move 15), else 0x08861848. */
SFA_FUNC(08964100, by_3f34_timer820) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08964114u; f_08963F34(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08964124u; f_0896423C(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 820) - 1;
            *W(c->r[16] + 820) = ARG(0);
            if (ARG(0) == 0) {
                c->r[5] = *B(c->r[16] + 7);
                ARG(0) = c->r[16];
                c->r[5] += 1;
                *B(c->r[16] + 7) = (uint8_t)c->r[5];
                c->r[5] = 0xF; c->r[31] = 0x0896417Cu; f_088616EC(c);
            } else { ARG(0) = c->r[16]; c->r[31] = 0x0896415Cu; f_08861848(c); }
        } else { ARG(0) = c->r[16]; c->r[31] = 0x08964140u; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897FD20; within 96..288 of the nearest it restarts (+4 1, +5..+7 0, x from +108)
 * into move 0, else 0x08861848. */
SFA_FUNC(0897AD90, near_restart) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897ADA4u; f_0897FD20(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897ADACu; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ((ARG(0) - c->r[5]) - 0x60) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 193;
    int near = ARG(0) != 0;
    ARG(0) = 1;
    if (near) {
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 5) = 0;
        ARG(0) = *W(c->r[16] + 108);
        *B(c->r[16] + 6) = 0;
        *B(c->r[16] + 7) = 0;
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0; c->r[31] = 0x0897AE00u; f_0886163C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x0897ADD4u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 and 0x0886DEC8; with +77 the state (+7) on, +77 cleared, y 26 lower,
 * 0x0886DFC4, motion cleared with pull -0x5000 and 0x08861A14 (fighter, 0x2E, 2). */
SFA_FUNC(08980094, by_77_drop_1a14) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089800A8u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089800B0u; f_0886DEC8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] + 0x1A;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089800E0u; f_0886DFC4(c);
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0xFFFFB000u;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = ARG(0);
        ARG(0) = c->r[16]; c->r[5] = 0x2E;
        c->r[6] = 2; c->r[31] = 0x08980104u; f_08861A14(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0898AF18 at state (+7) 2; else the state on, 0x0886CA2C (fighter, 1), 0x08837098,
 * 0x0898C640, +836 1 and move 0x15 + +194. */
SFA_FUNC(0898AE68, state2_or_move15) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 2;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    int two = ARG(0) == c->r[5];
    ARG(0) += 1;
    if (two) { ARG(0) = c->r[16]; c->r[31] = 0x0898AE94u; f_0898AF18(c); }
    else {
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[17] = 1;
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = 0x0898AEB0u; f_0886CA2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0898AEB8u; f_08837098(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0898AEC0u; f_0898C640(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        *W(c->r[16] + 836) = c->r[17];
        c->r[5] = (ARG(0) + 0x15) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x0898AED8u; f_088616EC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x0898DBB8 and 0x0898D50C; within -64..448 of the nearest moved, else the parent's voice
 * 0x221 and 0x0898DA68. */
SFA_FUNC(0898D484, near_move_or_voice) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 88);
    c->r[31] = 0x0898D4A0u; f_0898DBB8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898D4A8u; f_0898D50C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898D4B0u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) = ((ARG(0) - c->r[5]) + 0x40) & 0xFFFF;
    ARG(0) = (int32_t)ARG(0) < 513;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0898D4F8u; f_088219B0(c); }
    else {
        c->r[5] = (uint32_t)S8(c->r[17] + 337);
        ARG(0) = c->r[16];
        c->r[6] = 0x221; c->r[31] = 0x0898D4E0u; f_0887C408(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0898D4E8u; f_0898DA68(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): layer 1 (+9), x moved 256 back toward its facing with speed 0x40000 the other way, look
 * 0x08A94BB0's +12 and 0x0888288C. */
SFA_FUNC(0898DE94, step_back_look_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 1;
    c->r[6] = *B(c->r[16] + 11);
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    ARG(0) = 0x08A90000u;
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 0x08A94BB0u;
    if (c->r[6] != 0) { c->r[6] = 0x40000u; c->r[5] -= 0x100; }
    else { c->r[6] = 0xFFFC0000u; c->r[5] += 0x100; }
    *W(c->r[16] + 96) = c->r[6];
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = *W(ARG(0) + 12);
    ARG(0) = c->r[16]; c->r[31] = 0x0898DEF4u; f_0882196C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898DEFCu; f_0888288C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): without +77 0x08861848 and 0x0899E9C4; 0x089A1FD4; at or below the floor the state (+7)
 * on, y at the floor and motion / +73 cleared. */
SFA_FUNC(0899E908, step_a1fd4_land) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0899E928u; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x0899E930u; f_0899E9C4(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0899E938u; f_089A1FD4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) <<= 16;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *W(c->r[16] + 20) = ARG(0);
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0;
        *B(c->r[16] + 73) = 0;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 1 after starting (+4 1, +5 0, +11 from +697, +6 7, +7 0, +236 8, +78 the facing
 * flipped, 0x089AAD28) when 0x0886BF84 allows it, else 0. */
SFA_FUNC(089AACB0, try_start_ad28_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = 0;
    c->r[31] = 0x089AACCCu; f_0886BF84(c);
    int ok = c->r[2] != 0;
    ARG(0) = 1;
    if (ok) {
        c->r[5] = (uint32_t)S8(c->r[16] + 697);
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        *B(c->r[16] + 5) = 0;
        ARG(0) = 7;
        *B(c->r[16] + 11) = (uint8_t)c->r[5];
        *B(c->r[16] + 6) = (uint8_t)ARG(0);
        *B(c->r[16] + 7) = 0;
        ARG(0) = 8;
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 236) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] ^ 1;
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        c->r[17] = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089AAD10u; f_089AAD28(c);
    }
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x089B29CC; at or below the floor the state (+5) on at the floor with +83 16; moved while
 * +77 is clear; then freed. */
SFA_FUNC(089B2E2C, b29cc_land_free) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B2E40u; f_089B29CC(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 5);
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = c->r[5] + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = c->r[16] + 0x52;
        c->r[5] = 0x10;
        ARG(0) += 1;
        *B(ARG(0)) = (uint8_t)c->r[5];
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089B2E90u; f_088219B0(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x089B2E98u; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, kind): a child 0x36 (0x08822F54) tied to the object (+88) with the parent's +139 / +14,
 * the kind (+3) and +0 1, then 0x089CAD50. */
SFA_FUNC(089CADD8, child_36) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    c->r[18] = c->r[5] & 0xFF;
    c->r[17] = *W(c->r[16] + 88);
    ARG(0) = 0x36;
    *W(c->r[29] + 28) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x089CAE04u; f_08822F54(c);
    ARG(0) = c->r[2];
    c->r[5] = ARG(0);
    if (ARG(0) != 0) {
        *W(c->r[5] + 88) = c->r[16];
        ARG(0) = (uint32_t)S8(c->r[17] + 139);
        c->r[6] = 1;
        *B(c->r[5] + 139) = (uint8_t)ARG(0);
        *B(c->r[5] + 3) = (uint8_t)c->r[18];
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[6] = *B(c->r[17] + 14);
        ARG(0) = c->r[16];
        *B(c->r[5] + 14) = (uint8_t)c->r[6];
        c->r[31] = 0x089CAE38u; f_089CAD50(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (tail, a0 the kind, s0 the object): below 3 the steps and, without +78, the state (+5) on with
 * speed 0x4000, pull -0x200 and +88 -0x4000; kind 3 0x089CEFC8; then drawn; s0 and ra restored
 * from the 0x20 frame. */
SFA_FUNC(089CDE58, kind_steps_tail) {
    c->r[5] = (int32_t)ARG(0) < 3;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (low) {
        ARG(0) = c->r[16]; c->r[31] = 0x089CDF08u; f_08821044(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089CDF10u; f_089CF024(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089CDF18u; f_089CF0A4(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 5);
            c->r[5] = 0x4000;
            ARG(0) += 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0xFFFFFE00u;
            *W(c->r[16] + 100) = c->r[5];
            *W(c->r[16] + 108) = ARG(0);
            ARG(0) = 0xFFFFC000u;
            c->r[5] = c->r[16] + 0x58;
            *W(c->r[5]) = ARG(0);
        }
    } else if (ARG(0) != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089CDF58u; f_089CEFC8(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CDF60u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): first (+5 clear) it steps on with +78 3; until step 2 the steps (0x08821044, 0x089CF024,
 * 0x089CF0A4) and the state on once +78 clears; then moved and drawn. */
SFA_FUNC(089CE51C, steps_until_2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 2;
    if (ARG(0) == 0) {
        ARG(0) += 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
        ARG(0) = 3;
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        ARG(0) = *B(c->r[16] + 5);
    }
    if (ARG(0) != c->r[5]) {
        ARG(0) = c->r[16]; c->r[31] = 0x089CE55Cu; f_08821044(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089CE564u; f_089CF024(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089CE56Cu; f_089CF0A4(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        if (ARG(0) == 0) {
            ARG(0) = *B(c->r[16] + 5) + 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CE58Cu; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089CE594u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the count, 0x089D1394 then 0x08821AA8. */
SFA_FUNC(089D1318, until_count_1394) { until_count(c, f_089D1394, 0x089D135Cu, f_08821AA8, 0x089D136Cu, 0x089D1374u); }

/* (obj, counter): until the count, 0x089D3C4C then 0x089CEF6C. */
SFA_FUNC(089D3BD0, until_count_3c4c) { until_count(c, f_089D3C4C, 0x089D3C14u, f_089CEF6C, 0x089D3C24u, 0x089D3C2Cu); }

/* (obj, counter): until the count, 0x089D44D4 then 0x08821AA8. */
SFA_FUNC(089D4458, until_count_44d4) { until_count(c, f_089D44D4, 0x089D449Cu, f_08821AA8, 0x089D44ACu, 0x089D44B4u); }
