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
void f_0880A39C(Cpu *c); void f_0880ABD4(Cpu *c); void f_08814670(Cpu *c); void f_088148A4(Cpu *c);
void f_0881584C(Cpu *c); void f_08819CFC(Cpu *c); void f_0881A614(Cpu *c); void f_088215C4(Cpu *c);
void f_0882196C(Cpu *c); void f_088219B0(Cpu *c); void f_08821F58(Cpu *c); void f_08822EAC(Cpu *c);
void f_08839014(Cpu *c); void f_08839E40(Cpu *c); void f_0883DF50(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_0886469C(Cpu *c); void f_0886E3CC(Cpu *c); void f_0887C408(Cpu *c);
void f_0887C6E4(Cpu *c); void f_0887E14C(Cpu *c); void f_08883968(Cpu *c); void f_088839E8(Cpu *c);
void f_08883A80(Cpu *c); void f_088D2AC0(Cpu *c); void f_089021D4(Cpu *c); void f_0894FC9C(Cpu *c);
void f_08950160(Cpu *c); void f_08950374(Cpu *c); void f_08975864(Cpu *c); void f_089758A4(Cpu *c);
void f_089758F8(Cpu *c); void f_0897594C(Cpu *c); void f_0897F7A4(Cpu *c); void f_089823D4(Cpu *c);
void f_0898D50C(Cpu *c); void f_0898D548(Cpu *c); void f_0898D580(Cpu *c); void f_0898D5D4(Cpu *c);
void f_0898DBB8(Cpu *c); void f_089E0B64(Cpu *c); void f_089EB35C(Cpu *c);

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

/* (round, data, f): unless f is on the 2P side (+373) or the 0x09517A78 +900 flag is set (then
 * the data's +17 cleared), the round's row set-up 0x08839E40 (round, data, 0x09517A78, f, the
 * fighter of the round's side +53) and 0x08839014, the data's +17 cleared. A 0x30 frame. */
SFA_FUNC(08839130, round_row_start) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 40) = c->r[18];
    c->r[7] = (uint32_t)S8(c->r[6] + 373);
    c->r[18] = 0x09517A78u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = ARG(0);
    c->r[16] = c->r[5];
    *W(c->r[29] + 44) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        c->r[5] = (uint32_t)S8(c->r[18] + 900);
        if (c->r[5] != 0) *B(c->r[16] + 17) = 0;
        else {
            c->r[5] = (uint32_t)S8(c->r[17] + 53) & 1;
            c->r[5] = c->r[5] != 0 ? 0x092E4338u : 0x092E3EA0u;
            c->r[7] = ARG(0);
            c->r[8] = c->r[5];
            ARG(0) = c->r[17]; c->r[5] = c->r[16]; c->r[6] = c->r[18];
            c->r[31] = 0x088391A4u; f_08839E40(c);
            ARG(0) = c->r[17]; c->r[5] = c->r[16]; c->r[6] = c->r[18];
            c->r[31] = 0x088391B4u; f_08839014(c);
            *B(c->r[16] + 17) = 0;
        }
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* (e): an effect's sway: part 0 moves x +18 by the 0x08A25158 table at the +82 timer off its
 * +96, and at the timer's end goes on (speeds 0 / -0x8000 / 0 / 0x400, +82 0x40); part 1 runs
 * 0x08883968 and 0x088839E8; then 0x08883A80. */
SFA_FUNC(08883130, effect_sway) {
    uint32_t x = frame_x_in(c);
    uint32_t part = *B(x + 5);
    if (part != 0) {
        call_x(c, x, f_08883968, 0x088831C0u);
        call_x(c, x, f_088839E8, 0x088831C8u);
        call_x(c, x, f_08883A80, 0x088831D0u);
        frame_x_out(c);
        return;
    }
    int32_t t = S16(x + 82);
    c->r[7] = *W(x + 96);
    *H(x + 18) = (uint16_t)(c->r[7] + (uint32_t)S8(0x08A25158u + t));
    *H(x + 82) = (uint16_t)(t - 1);
    if ((int16_t)(t - 1) == 0) {
        *B(x + 5) = 1;
        *W(x + 104) = 0;
        *W(x + 96) = 0;
        *W(x + 100) = 0xFFFF8000u;
        *W(x + 108) = 0x400;
        *H(x + 82) = 0x40;
    }
    call_x(c, x, f_08883A80, 0x088831B0u);
    frame_x_out(c);
}

/* (m): the ending screen's start unless its +93 is set (then 0x08819CFC): the page +4 on
 * (0x0880A39C with it), 0x08821F58, the 0x089E0B64 fade (0xFF0000FF, 0xFF0000FF, 0xFFCCCCCC),
 * 0x08814670, 0x088148A4, the 0x092E88A0 window at (0x140, -0x10), 0x0881A614, the 0x0887C6E4
 * music 0x102, 0x08822EAC (0x8E, 0 / 1), 0x088D2AC0, 0x0880ABD4, +18 0x1D4C and 0x0881584C. */
SFA_FUNC(088CBFCC, ending_screen_start) {
    c->r[5] = (uint32_t)S8(ARG(0) + 93);
    uint32_t m = frame_x_in(c);
    if (c->r[5] != 0) { c->r[31] = 0x088CC08Cu; f_08819CFC(c); frame_x_out(c); return; }
    ARG(0) = *H(m + 4) + 1;
    *H(m + 4) = (uint16_t)ARG(0);
    c->r[31] = 0x088CBFF4u; f_0880A39C(c);
    c->r[31] = 0x088CBFFCu; f_08821F58(c);
    ARG(0) = 0xFF0000FFu; c->r[5] = 0xFF0000FFu; c->r[6] = 0xFFCCCCCCu;
    c->r[31] = 0x088CC014u; f_089E0B64(c);
    c->r[31] = 0x088CC01Cu; f_08814670(c);
    c->r[31] = 0x088CC024u; f_088148A4(c);
    c->r[5] = 0x092E88A0u;
    ARG(0) = 0x140;
    c->r[6] = 0xFFFFFFF0u;
    *H(c->r[5] + 18) = 0x140;
    *H(c->r[5] + 22) = 0xFFF0;
    c->r[31] = 0x088CC040u; f_0881A614(c);
    ARG(0) = 0x102; c->r[31] = 0x088CC048u; f_0887C6E4(c);
    ARG(0) = 0x8E; c->r[5] = 0; c->r[31] = 0x088CC054u; f_08822EAC(c);
    ARG(0) = 0x8E; c->r[5] = 1; c->r[31] = 0x088CC060u; f_08822EAC(c);
    c->r[31] = 0x088CC068u; f_088D2AC0(c);
    c->r[31] = 0x088CC070u; f_0880ABD4(c);
    ARG(0) = 0x1D4C;
    *H(m + 18) = 0x1D4C;
    c->r[31] = 0x088CC07Cu; f_0881584C(c);
    frame_x_out(c);
}

/* (m): the camera hand-over by +12: 0 copies the 0x09525DA0 view (+20..+28, +12) into its
 * target (+38..+46, +24 / +28, +58 1) and sets +12 1, +10 0; 1 runs 0x0883DF50 (0); later ones
 * reset (+2 6, +4..+12 0). */
SFA_FUNC(088D4A38, camera_handover) {
    c->r[29] -= 0x20;
    uint32_t m = ARG(0);
    c->r[6] = (uint32_t)S16(m + 12);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 1;
    if (c->r[6] == 0) {
        *H(m + 12) = 1;
        c->r[7] = 0x09525DA0u;
        c->r[6] = *W(0x09525DA0u);
        uint32_t src = c->r[7], dst = c->r[6];
        for (int k = 0; k < 5; k++) *H(dst + 38 + 2 * k) = (uint16_t)S16(src + 20 + 2 * k);
        c->r[8] = (uint32_t)S16(src + 28);
        c->r[7] = *W(src + 12);
        *B(dst + 58) = 1;
        *W(dst + 24) = c->r[7];
        *W(dst + 28) = c->r[7];
        *H(m + 10) = 0;
    } else if (c->r[6] == 1) {
        c->r[5] = 6;
        ARG(0) = 0; c->r[31] = 0x088D4AB4u; f_0883DF50(c);
    } else {
        c->r[5] = 6;
        *H(m + 2) = 6;
        *H(m + 12) = 0;
        *H(m + 10) = 0;
        *H(m + 8) = 0;
        *H(m + 6) = 0;
        *H(m + 4) = 0;
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): step 0: a hit (+75) sets the step 1, moves +18 0x18 toward the facing +11 and takes
 * action 8, else the +77 clear and 0x08861848; later a hit runs 0x0886469C, else 0x08861848. */
SFA_FUNC(088F48A4, step0_hit_shift_8) {
    uint32_t x = frame_x_in(c);
    c->r[5] = *B(x + 7);
    int32_t hit = S8(x + 75);
    if (c->r[5] != 0) {
        if (hit < 0) call_x(c, x, f_0886469C, 0x088F4948u);
        else call_x(c, x, f_08861848, 0x088F4938u);
    } else if (hit < 0) {
        *B(x + 7) = 1;
        uint32_t dx = *B(x + 11) != 0 ? 0x18 : 0xFFFFFFE8u;
        *H(x + 18) = (uint16_t)((uint32_t)S16(x + 18) + dx);
        c->r[5] = 8;
        call_x(c, x, f_088616EC, 0x088F48F8u);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x088F4918u); }
        call_x(c, x, f_08861848, 0x088F4920u);
    }
    frame_x_out(c);
}

/* (x): with +386 set the next routine; else a thrown start (steps 1, 0, 7, 0, +236 0xA, facing
 * +697, +696 0, +235 1, +194 1, +127 0, the thrower's +127 0x14, +573 0x18, +777 1), 0x0887E14C
 * and action 7. */
static void thrown_start_7(Cpu *c, void (*alt)(Cpu *), uint32_t ra_alt, uint32_t ra) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) { call_x(c, x, alt, ra_alt); frame_x_out(c); return; }
    uint32_t t = *W(x + 92);
    *B(x + 4) = 1;
    *B(x + 5) = 0;
    *B(x + 6) = 7;
    *B(x + 7) = 0;
    c->r[6] = (uint32_t)S8(x + 697);
    *B(x + 236) = 0xA;
    *B(x + 11) = (uint8_t)c->r[6];
    *B(x + 696) = 0;
    *B(x + 235) = 1;
    *B(x + 194) = 1;
    *B(x + 127) = 0;
    *B(t + 127) = 0x14;
    *B(x + 573) = 0x18;
    *B(x + 777) = 1;
    call_x(c, x, f_0887E14C, ra);
    c->r[5] = 7;
    call_x(c, x, f_088616EC, ra + 0xC);
    frame_x_out(c);
}
SFA_FUNC(08902134, thrown_start_7a) { thrown_start_7(c, f_089021D4, 0x089021C4u, 0x089021A8u); }
SFA_FUNC(0894FBFC, thrown_start_7b) { thrown_start_7(c, f_0894FC9C, 0x0894FC8Cu, 0x0894FC70u); }

/* (x): with a +77 the step 2 and the +82 timer: on the 2P side +373 from the 0x08A7E7C4 table by
 * +193 with 0x08950374, else 0xF with 0x0886E3CC (the 0x08A7E5B4 byte by +194, 8) and
 * 0x08950160; without, 0x08861848. */
SFA_FUNC(089500BC, flag77_timer_pick) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in(c);
    if (c->r[5] == 0) { call_x(c, x, f_08861848, 0x08950150u); frame_x_out(c); return; }
    *B(x + 7) = 2;
    c->r[5] = 0xF;
    *H(x + 82) = 0xF;
    if (S8(x + 373) != 0) {
        c->r[5] = (uint32_t)S16(0x08A7E7C4u + 2 * (uint32_t)S8(x + 193));
        *H(x + 82) = (uint16_t)c->r[5];
        call_x(c, x, f_08950374, 0x08950110u);
    } else {
        c->r[5] = *B(0x08A7E5B4u + (uint32_t)S8(x + 194));
        c->r[6] = 8;
        call_x(c, x, f_0886E3CC, 0x08950138u);
        call_x(c, x, f_08950160, 0x08950140u);
    }
    frame_x_out(c);
}

/* (x): a hit (+75) steps on with +262 and +73 1, +551 / +123 / +20 cleared, the speeds 0xA0000 /
 * -0x7000 / 0xE0000 / -0xC000 and action 0x3C; else the +77 clear and 0x08861848. */
SFA_FUNC(0896E230, hit_launch_3c) {
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    uint32_t x = frame_x_in(c);
    if ((int32_t)c->r[5] < 0) {
        *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        *B(x + 262) = 1;
        *B(x + 73) = 1;
        *B(x + 551) = 0;
        *B(x + 123) = 0;
        *H(x + 20) = 0;
        *W(x + 96) = 0xA0000;
        *W(x + 104) = 0xFFFF9000u;
        *W(x + 100) = 0xE0000;
        *W(x + 108) = 0xFFFF4000u;
        c->r[5] = 0x3C;
        call_x(c, x, f_088616EC, 0x0896E29Cu);
    } else {
        if (S8(x + 77) != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x0896E2BCu); }
        call_x(c, x, f_08861848, 0x0896E2C4u);
    }
    frame_x_out(c);
}

/* (x): the +82 timer down; at 0 0x0886469C; else on the 2P side +373 0x0897594C, or by the pad
 * bits +760 / +752: none 0x08861848, +752's 0x3 0x08975864, +760's 0x70 0x089758A4, else
 * 0x089758F8. */
SFA_FUNC(089757A0, timer82_pad_pick) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0);
    c->r[6] = (uint32_t)S16(x + 82) - 1;
    c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *H(x + 82) = (uint16_t)c->r[6];
    void (*fn)(Cpu *);
    uint32_t ra;
    if (c->r[5] == 0) { fn = f_0886469C; ra = 0x089757C8u; }
    else if (S8(x + 373) != 0) { fn = f_0897594C; ra = 0x089757E8u; }
    else {
        c->r[5] = *H(x + 760);
        c->r[6] = c->r[5] & 0x3F0;
        if (c->r[6] == 0) { fn = f_08861848; ra = 0x08975808u; }
        else {
            c->r[6] = *H(x + 752) & 3;
            c->r[5] &= 0x70;
            if (c->r[6] != 0) { fn = f_08975864; ra = 0x08975828u; }
            else if (c->r[5] != 0) { fn = f_089758A4; ra = 0x08975844u; }
            else { fn = f_089758F8; ra = 0x08975858u; }
        }
    }
    c->r[31] = ra; fn(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): 0x0897F7A4. */
SFA_FUNC(0897F740, call_7f7a4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x0897F750u; f_0897F7A4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): a +77 is cleared with the owner's (+88) 0x0887C408 hit (its side +337, 0x222); when the
 * owner's frame +1 is set the part on with the speeds -0xA0000 / 0 / 0x60000 / -0x4800 and
 * 0x0882196C (the 0x08A90F84 word); then 0x089823D4, 0x088219B0, 0x088215C4. */
SFA_FUNC(08982270, owner_hit_launch) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16], o = c->r[17];
    if (c->r[5] != 0) {
        *B(x + 77) = 0;
        c->r[5] = (uint32_t)S8(o + 337);
        ARG(0) = o; c->r[6] = 0x222;
        c->r[31] = 0x089822A4u; f_0887C408(c);
    }
    if (*B(*W(o + 296) + 1) != 0) {
        *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
        *W(x + 96) = 0xFFF60000u;
        *W(x + 104) = 0;
        *W(x + 100) = 0x60000;
        *W(x + 108) = 0xFFFFB800u;
        c->r[5] = *W(0x08A90CF0u + 660);
        call_x(c, x, f_0882196C, 0x089822F0u);
    }
    call_x(c, x, f_089823D4, 0x089822F8u);
    call_x(c, x, f_088219B0, 0x08982300u);
    call_x(c, x, f_088215C4, 0x08982308u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): 0x0898DBB8, 0x0898D548, 0x0898D50C, 0x0898D5D4; a hit (+75) moves the part on, sets the
 * owner's (+88) +10 -1 and bounces x away from the owner's facing +11 (speeds +-0x20000 /
 * -+0x800, 0 / 0x2000) with 0x0898D580; then 0x088219B0. */
SFA_FUNC(0898D3D0, child_hit_bounce) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t x = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(x + 88);
    c->r[31] = 0x0898D3ECu; f_0898DBB8(c);
    call_x(c, x, f_0898D548, 0x0898D3F4u);
    call_x(c, x, f_0898D50C, 0x0898D3FCu);
    call_x(c, x, f_0898D5D4, 0x0898D404u);
    if (S8(x + 75) & 0x80) {
        uint32_t o = c->r[17];
        *B(x + 5) = (uint8_t)(*B(x + 5) + 1);
        c->r[5] = 0xFF;
        uint32_t facing = *B(o + 11);
        *B(o + 10) = 0xFF;
        if (facing != 0) { *W(x + 96) = 0xFFFE0000u; *W(x + 104) = 0xFFFFF800u; }
        else { *W(x + 96) = 0x20000; *W(x + 104) = 0x800; }
        *W(x + 100) = 0;
        *W(x + 108) = 0x2000;
        call_x(c, x, f_0898D580, 0x0898D468u);
    }
    call_x(c, x, f_088219B0, 0x0898D470u);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (x): a +77 is cleared through 0x0887E14C; a +76 hit knocks x back (step 1, +502 1, +194 2, x
 * speed +-0x42000 / -+0x800 against the facing +11, y 0x38000 / -0x2800); then 0x08861848. */
SFA_FUNC(089A4390, knock_back_76) {
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    uint32_t x = frame_x_in(c);
    if (c->r[5] != 0) { *B(x + 77) = 0; call_x(c, x, f_0887E14C, 0x089A43B4u); }
    if (S8(x + 76) < 0) {
        c->r[5] = 1;
        *B(x + 7) = 1;
        *B(x + 502) = 1;
        c->r[5] = *B(x + 11);
        *B(x + 194) = 2;
        if (c->r[5] != 0) { *W(x + 96) = 0x42000; *W(x + 104) = 0xFFFFF800u; }
        else { *W(x + 96) = 0xFFFBE000u; *W(x + 104) = 0x800; }
        *W(x + 100) = 0x38000;
        *W(x + 108) = 0xFFFFD800u;
    }
    call_x(c, x, f_08861848, 0x089A4424u);
    frame_x_out(c);
}

/* (ch, a, b): channel ch's +8 / +12 set from a / b (each under 0x80) scaled by 0x1000 / 127:
 * 0, 0x80440005 or 0x8044000A. */
SFA_FUNC(089EAE0C, channel_range_scaled) {
    c->r[9] = ARG(0);
    c->r[2] = 0x80440000u;
    ARG(0) = ARG(0) < 8;
    c->r[3] = c->r[5] < 0x80;
    c->r[7] = 0x80440005u;
    if (ARG(0) == 0) { c->r[2] = c->r[7]; return; }
    c->r[8] = 0x80440000u;
    ARG(0) = c->r[6] < 0x80;
    c->r[7] = 0x8044000Au;
    if (c->r[3] == 0) { c->r[2] = c->r[7]; return; }
    c->r[2] = c->r[5] << 12;
    c->r[6] <<= 12;
    c->r[10] = 0x80440000u;
    c->r[3] = 0x81020409u;
    c->r[8] = (uint32_t)((int32_t)c->r[2] >> 31);
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 31);
    if (ARG(0) == 0) { c->r[2] = c->r[7]; return; }
    int64_t m = (int64_t)(int32_t)c->r[6] * (int32_t)c->r[3];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[13] = 0x08E70000u;
    c->r[7] = 0;
    c->r[11] = c->hi;
    m = (int64_t)(int32_t)c->r[2] * (int32_t)c->r[3];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[3] = 0x4C;
    c->r[10] = c->r[11] + c->r[6];
    c->r[25] = (uint32_t)((int32_t)c->r[10] >> 6);
    c->r[11] = c->r[25] - c->r[5];
    c->r[24] = c->hi;
    m = (int64_t)(int32_t)c->r[9] * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[15] = c->r[24] + c->r[2];
    c->r[14] = (uint32_t)((int32_t)c->r[15] >> 6);
    c->r[5] = 0x08E72AE4u;
    c->r[9] = c->r[14] - c->r[8];
    c->r[12] = c->lo;
    c->r[6] = c->r[12] + c->r[5];
    *W(c->r[6] + 12) = c->r[11];
    *W(c->r[6] + 8) = c->r[9];
    c->r[2] = c->r[7];
}

/* (): all eight channels stopped (0x089EB35C). */
SFA_FUNC(089EB804, channels_stop_all) {
    c->r[29] -= 0x10;
    *W(c->r[29] + 4) = c->r[31];
    *W(c->r[29]) = c->r[16];
    for (c->r[16] = 0; ; ) {
        ARG(0) = c->r[16];
        c->r[16] += 1;
        c->r[31] = 0x089EB820u; f_089EB35C(c);
        c->r[2] = (int32_t)c->r[16] < 8;
        if (c->r[2] == 0) break;
    }
    ARG(0) = c->r[16];
    c->r[31] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[29] += 0x10;
}
