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
void f_08809BE4(Cpu *c); void f_0880ABD4(Cpu *c); void f_0880B6CC(Cpu *c); void f_088131E0(Cpu *c);
void f_08814134(Cpu *c); void f_08814320(Cpu *c); void f_08814574(Cpu *c); void f_08814D94(Cpu *c);
void f_08819984(Cpu *c); void f_0881A614(Cpu *c); void f_08821044(Cpu *c); void f_08821424(Cpu *c);
void f_0882AE20(Cpu *c); void f_0882F630(Cpu *c); void f_088325DC(Cpu *c); void f_08833060(Cpu *c);
void f_08837690(Cpu *c); void f_0885BF54(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_08862004(Cpu *c); void f_0886469C(Cpu *c); void f_08864740(Cpu *c);
void f_08869C88(Cpu *c); void f_08869E20(Cpu *c); void f_08869FC4(Cpu *c); void f_0886B144(Cpu *c);
void f_0886DB2C(Cpu *c); void f_08870198(Cpu *c); void f_088768F0(Cpu *c); void f_08877258(Cpu *c);
void f_0887A334(Cpu *c); void f_0887A350(Cpu *c); void f_0887B1A8(Cpu *c); void f_0887B6B8(Cpu *c);
void f_0887B7CC(Cpu *c); void f_0887BB9C(Cpu *c); void f_088823E0(Cpu *c); void f_08886E18(Cpu *c);
void f_08887AFC(Cpu *c); void f_088938C8(Cpu *c); void f_088B07E8(Cpu *c); void f_088B09B0(Cpu *c);
void f_088C08D4(Cpu *c); void f_088C0B70(Cpu *c); void f_088C2928(Cpu *c); void f_088C3734(Cpu *c);
void f_088D2AC0(Cpu *c); void f_088D31EC(Cpu *c); void f_088D35D0(Cpu *c); void f_088D38F8(Cpu *c);
void f_088D3A80(Cpu *c); void f_088D3B2C(Cpu *c); void f_088D3EC0(Cpu *c); void f_088D5E44(Cpu *c);
void f_088DC080(Cpu *c); void f_088E35B8(Cpu *c); void f_088E3ED8(Cpu *c); void f_088EFBF4(Cpu *c);
void f_088EFEF0(Cpu *c); void f_088F3F48(Cpu *c); void f_088F3FA4(Cpu *c); void f_088F8A9C(Cpu *c);
void f_088F8AF8(Cpu *c); void f_088F8D84(Cpu *c); void f_0890035C(Cpu *c); void f_08913848(Cpu *c);
void f_0891397C(Cpu *c); void f_089195F4(Cpu *c); void f_0891D7C4(Cpu *c); void f_0891EBE4(Cpu *c);
void f_0891EF20(Cpu *c); void f_08923F3C(Cpu *c); void f_0892E30C(Cpu *c); void f_0892E46C(Cpu *c);
void f_08937DF0(Cpu *c); void f_08939CD4(Cpu *c); void f_08940E68(Cpu *c); void f_089419AC(Cpu *c);
void f_089419F0(Cpu *c); void f_08941A4C(Cpu *c); void f_089425C8(Cpu *c); void f_08942614(Cpu *c);
void f_0894AE00(Cpu *c); void f_0894FFF0(Cpu *c); void f_08951444(Cpu *c); void f_0895A644(Cpu *c);
void f_0895A71C(Cpu *c); void f_0895B3B0(Cpu *c); void f_0895B7B4(Cpu *c); void f_08961498(Cpu *c);
void f_08963F34(Cpu *c); void f_0896423C(Cpu *c); void f_0897AF00(Cpu *c); void f_0897E384(Cpu *c);
void f_0897F9D0(Cpu *c); void f_0897FD20(Cpu *c); void f_089808B8(Cpu *c); void f_0898333C(Cpu *c);
void f_08985070(Cpu *c); void f_089874A4(Cpu *c); void f_08989CF4(Cpu *c); void f_0898C690(Cpu *c);
void f_0899102C(Cpu *c); void f_08997584(Cpu *c); void f_089ABE3C(Cpu *c); void f_089ABE88(Cpu *c);
void f_089AC1FC(Cpu *c); void f_089ACAE0(Cpu *c); void f_089B36F8(Cpu *c); void f_089C8764(Cpu *c);
void f_089CA064(Cpu *c); void f_089CF024(Cpu *c); void f_089D6800(Cpu *c); void f_089DD414(Cpu *c);
void f_089E1F68(Cpu *c); void f_089E30E8(Cpu *c); void hle_sceIoOpen(Cpu *c); void hle_sceKernelCreateSema(Cpu *c);
void hle_sceKernelWaitThreadEnd(Cpu *c); void hle_sceNetFreeThreadinfo(Cpu *c);

/* check (obj); a non-zero result runs yes (obj), zero runs no (obj) (s0 at +16, ra at +20). */
static void check_then(Cpu *c, void (*check)(Cpu *), uint32_t b0, void (*yes)(Cpu *), uint32_t b1,
                       void (*no)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = b1; yes(c); }
    else { c->r[31] = b2; no(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* check (obj); a negative result runs neg (obj), otherwise the fighter's 0x08861848. */
static void sign_then(Cpu *c, void (*check)(Cpu *), uint32_t b0, void (*neg)(Cpu *), uint32_t b1,
                      uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    ARG(0) = c->r[16];
    if ((int32_t)c->r[2] < 0) { c->r[31] = b1; neg(c); }
    else { c->r[31] = b2; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* +77 at 2 cleared with fn (obj) run, then the fighter's 0x08861848. */
static void on77_then(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[31] = b1; fn(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b2; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* A countdown (+82) stepped; when it is done (dec: below 0, else at 0) the state (+at) steps on and
 * fn (obj, state) runs. */
static void countdown_step(Cpu *c, uint32_t at, int below0, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    int done = below0 ? (int32_t)c->r[5] < 0 : c->r[5] == 0;
    if (done) {
        c->r[6] = *B(ARG(0) + at) + 1;
        *B(ARG(0) + at) = (uint8_t)c->r[6];
        c->r[31] = back; fn(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail, a3 the game, s0 / s1 kept): the game's 0x088131E0 (a3, a0), 0x08814D94 (0),
 * 0x08819984 (0) and the end of the frame, closing the 0x20 frame. */
SFA_FUNC(08896338, mode_leave_tail) {
    c->r[6] = ARG(0);
    ARG(0) = c->r[7]; c->r[31] = 0x08896344u; f_088131E0(c);
    ARG(0) = 0; c->r[31] = 0x08896378u; f_08814D94(c);
    ARG(0) = 0; c->r[31] = 0x08896380u; f_08819984(c);
    c->r[31] = 0x08896408u; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (game, state): 0x08814134, slots 29..13 and the select portraits freed, then back to the mode
 * menu. */
SFA_FUNC(088D4D9C, free_all_to_menu) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0);
    c->r[31] = 0x088D4DB8u; f_08814134(c);
    c->r[31] = 0x088D4DC0u; f_08814574(c);
    c->r[31] = 0x088D4DC8u; f_08814320(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[31] = 0x088D4DD4u; f_088325DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (rec, data): an empty record (+8 clear) takes the data with +2 100, then 0x088E3ED8 and
 * 0x088E35B8. */
SFA_FUNC(088E48EC, rec_take_data) {
    c->r[29] -= 0x20;
    c->r[6] = c->r[5];
    c->r[7] = *W(ARG(0) + 8);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] == 0) {
        c->r[6] = 0x64;
        *W(c->r[5] + 8) = ARG(0);
        *H(c->r[5] + 2) = (uint16_t)c->r[6];
        c->r[31] = 0x088E4918u; f_088E3ED8(c);
        c->r[31] = 0x088E4920u; f_088E35B8(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x088EFEF0 when 0x088EFBF4 says so, else 0x08861848. */
SFA_FUNC(088EFEAC, check_fbf4) { check_then(c, f_088EFBF4, 0x088EFEC0u, f_088EFEF0, 0x088EFED0u, f_08861848, 0x088EFEE0u); }

/* (obj): 0x088F3F48 when 0x088F3FA4 is negative, else 0x08861848. */
SFA_FUNC(088F3EBC, sign_3fa4) { sign_then(c, f_088F3FA4, 0x088F3ED0u, f_088F3F48, 0x088F3EF0u, 0x088F3EE0u); }

/* (obj): 0x088F8A9C when 0x088F8AF8 is negative, else 0x08861848. */
SFA_FUNC(088F8A10, sign_8af8) { sign_then(c, f_088F8AF8, 0x088F8A24u, f_088F8A9C, 0x088F8A44u, 0x088F8A34u); }

/* (obj): 0x088F8D84 when 0x08862004 says so, else 0x08861848. */
SFA_FUNC(088F8DE8, check_62004_8d84) { check_then(c, f_08862004, 0x088F8DFCu, f_088F8D84, 0x088F8E0Cu, f_08861848, 0x088F8E1Cu); }

/* (obj): +82 down by 0x100; below 0 the state (+6) steps on and 0x0890035C runs. */
SFA_FUNC(08900320, fade_82_step) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 0x100;
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) {
        c->r[6] = *B(ARG(0) + 6) + 1;
        *B(ARG(0) + 6) = (uint8_t)c->r[6];
        c->r[31] = 0x08900350u; f_0890035C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the countdown; below 0 the state (+5) steps on (0x08913848). */
SFA_FUNC(0891380C, countdown_5_3848) { countdown_step(c, 5, 1, f_08913848, 0x0891383Cu); }

/* (fighter): at +77 2 it is cleared and 0x0891EBE4 runs; then 0x08861848. */
SFA_FUNC(08918490, on77_ebe4) { on77_then(c, f_0891EBE4, 0x089184B8u, 0x089184C0u); }

/* (fighter): at +77 2 it is cleared and 0x0891D7C4 runs; then 0x08861848. */
SFA_FUNC(089184D0, on77_d7c4) { on77_then(c, f_0891D7C4, 0x089184F8u, 0x08918500u); }

/* (fighter): at +77 2 it is cleared and 0x0891EF20 runs; then 0x08861848. */
SFA_FUNC(089185F0, on77_ef20) { on77_then(c, f_0891EF20, 0x08918618u, 0x08918620u); }

/* (fighter): 0x0892E30C's halfword split into +194 (low) and +193 (high), and +752 copied to
 * +290. */
SFA_FUNC(0892E2CC, split_e30c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0892E2E0u; f_0892E30C(c);
    ARG(0) = c->r[2] & 0xFF;
    c->r[5] = c->r[2] & 0xFF00;
    *B(c->r[16] + 194) = (uint8_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 8);
    c->r[5] = *H(c->r[16] + 752);
    *B(c->r[16] + 193) = (uint8_t)ARG(0);
    *H(c->r[16] + 290) = (uint16_t)c->r[5];
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): state 4 (+7), +262 clear, move 0x16 (0x088616EC) and 0x08937DF0. */
SFA_FUNC(08937C84, move16_7df0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 4;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0x16; c->r[31] = 0x08937CACu; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08937CB4u; f_08937DF0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08864740 once the owner is gone (+75 negative), else 0x08861848 and 0x08937DF0. */
SFA_FUNC(089380FC, gone_or_61848_7df0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0893811Cu; f_08864740(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0893812Cu; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08938134u; f_08937DF0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, s0 the fighter): 0x088823E0 (fighter, -15, 0x54), its 20 words at +0x350 cleared and
 * 0x08861848; s0 and ra restored from the 0x20 frame. */
SFA_FUNC(089383A0, clear_350_tail) {
    ARG(0) = c->r[16];
    c->r[5] = 0xFFFFFFF1u;
    c->r[6] = 0x54; c->r[31] = 0x089383B0u; f_088823E0(c);
    c->r[5] = c->r[16] + 0x350;
    ARG(0) = 0;
    do {
        *W(c->r[5]) = 0;
        ARG(0) += 1;
        c->r[6] = (int32_t)ARG(0) < 20;
        c->r[5] += 4;
    } while (c->r[6] != 0);
    ARG(0) = c->r[16]; c->r[31] = 0x089383D4u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): its +0x3A0 block's +30 from +194 and +31 cleared, the random 0x3BC pick, then the
 * block's +28 grown by half. */
SFA_FUNC(08939C94, random_3bc_grow) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0) + 0x3A0;
    *B(c->r[16] + 30) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    *B(c->r[16] + 31) = 0;
    c->r[31] = 0x08939CB4u; f_08939CD4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 28);
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 1);
    ARG(0) += c->r[5];
    *H(c->r[16] + 28) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the state (+6) on, 0x08941A4C and 0x089419F0, then +82 14 and 0x088768F0. */
SFA_FUNC(089418E4, step6_1a4c_19f0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 6);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 6) = (uint8_t)c->r[5];
    c->r[31] = 0x08941904u; f_08941A4C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0894190Cu; f_089419F0(c);
    ARG(0) = 0xE;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x0894191Cu; f_088768F0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): first 0x089419AC, then 0x08940E68 (by +5); then freed (0x08821424). */
SFA_FUNC(08941964, state5_then_free) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16];
    if (c->r[5] == 0) { c->r[31] = 0x08941984u; f_089419AC(c); }
    else { c->r[31] = 0x08941994u; f_08940E68(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x0894199Cu; f_08821424(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a, b): 0x0894AE00 (a, b) unless b's +117 is 0xFF or its +112 is negative. */
SFA_FUNC(0894ADBC, call_ae00_if_set) {
    c->r[29] -= 0x20;
    c->r[6] = c->r[5];
    c->r[7] = *B(c->r[6] + 117);
    c->r[5] = ARG(0);
    c->r[8] = 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] != c->r[8]) {
        c->r[6] = (uint32_t)S16(ARG(0) + 112);
        int neg = (int32_t)c->r[6] < 0;
        c->r[6] = ARG(0);
        if (!neg) {
            ARG(0) = c->r[5]; c->r[5] = c->r[6];
            c->r[31] = 0x0894ADF4u; f_0894AE00(c);
        }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail, s0 the object, s1 / a0 its two bytes): started (+4 1, +5 0, +6 7, +7 0) with +236 / +235,
 * then 0x0894FFF0; s0, s1 and ra restored from the 0x20 frame. */
SFA_FUNC(0894F2DC, start_236_235_tail) {
    c->r[5] = 1;
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    c->r[5] = 7;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = (uint8_t)c->r[5];
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    ARG(0) = c->r[16]; c->r[31] = 0x0894F304u; f_0894FFF0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x0895A644; once its +96 goes negative the state (+7) steps on; then 0x08861848. */
SFA_FUNC(089590B4, a644_then_step7) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089590C8u; f_0895A644(c);
    ARG(0) = *W(c->r[16] + 96);
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089590E8u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* When the parent's (+88) +76 is set: the state (+5) on, +82 the time and fn. */
static void on_parent_76(Cpu *c, uint32_t time, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(c->r[5] + 76);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 5) + 1;
        c->r[6] = time;
        *B(ARG(0) + 5) = (uint8_t)c->r[5];
        c->r[5] = ARG(0) + 0x52;
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[31] = back; fn(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): on the parent's +76, 60 frames of 0x0895B3B0. */
SFA_FUNC(0895B370, on_parent_60) { on_parent_76(c, 0x3C, f_0895B3B0, 0x0895B3A4u); }

/* (obj): on the parent's +76, 120 frames of 0x0895B7B4. */
SFA_FUNC(0895B774, on_parent_120) { on_parent_76(c, 0x78, f_0895B7B4, 0x0895B7A8u); }

/* (obj): the direction (0..63, rounded) from the object to its owner's (+92) x and y + 22
 * (0x08961498). */
SFA_FUNC(089600F4, dir_to_owner) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[6] = (uint32_t)S16(c->r[5] + 22) + 0x16;
    c->r[5] = (uint32_t)S16(c->r[5] + 18);
    c->r[6] <<= 16;
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
    c->r[31] = 0x08960118u; f_08961498(c);
    ARG(0) = c->r[2] + 2;
    c->r[2] = (uint32_t)((int32_t)ARG(0) >> 2) & 0x3F;
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0896423C when 0x08963F34 says so, else 0x08861848. */
SFA_FUNC(089641F8, check_3f34) { check_then(c, f_08963F34, 0x0896420Cu, f_0896423C, 0x0896421Cu, f_08861848, 0x0896422Cu); }

/* (obj): the state (+6) on, 0x089808B8, then +82 2 and 0x088768F0. */
SFA_FUNC(08980754, step6_08b8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 6);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 6) = (uint8_t)c->r[5];
    c->r[31] = 0x08980774u; f_089808B8(c);
    ARG(0) = 2;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x08980784u; f_088768F0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): the countdown; at 0 the state (+7) steps on (0x08985070). */
SFA_FUNC(08985034, countdown_7_5070) { countdown_step(c, 7, 0, f_08985070, 0x08985064u); }

/* (obj): 0x089ABE3C when 0x089ABE88 is negative, else 0x08861848. */
SFA_FUNC(089ABDF8, sign_be88) { sign_then(c, f_089ABE88, 0x089ABE0Cu, f_089ABE3C, 0x089ABE2Cu, 0x089ABE1Cu); }

/* (obj): 0x089AC1FC when 0x08862004 says so, else 0x08861848. */
SFA_FUNC(089AC2A8, check_62004_c1fc) { check_then(c, f_08862004, 0x089AC2BCu, f_089AC1FC, 0x089AC2CCu, f_08861848, 0x089AC2DCu); }

/* A screen's frame: its page handler (the table at tab by the screen's +off) called, then the four
 * shared passes. */
static void screen_frame(Cpu *c, uint32_t off, uint32_t tab, uint32_t back, void (*p1)(Cpu *), uint32_t b1,
                         void (*p2)(Cpu *), uint32_t b2, void (*p3)(Cpu *), uint32_t b3, uint32_t b4) {
    c->r[29] -= 0x20;
    c->r[6] = *H(ARG(0) + off) << 2;
    c->r[7] = tab;
    c->r[6] = *W(c->r[6] + c->r[7]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; rt_call_indirect(c, c->r[6]);
    c->r[31] = b1; p1(c);
    c->r[31] = b2; p2(c);
    c->r[31] = b3; p3(c);
    c->r[31] = b4; f_0880B6CC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (_, team, fighter): for a fighter not in play (+373 clear) the team's pick (+20) counted on and
 * 0x0882F630 (team, team). */
SFA_FUNC(0882FE50, team_pick_if_out) {
    c->r[29] -= 0x20;
    c->r[7] = c->r[5];
    c->r[6] = (uint32_t)S8(c->r[6] + 373);
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[6] == 0) {
        c->r[6] = ARG(0);
        c->r[7] = (uint32_t)S16(c->r[6] + 20);
        ARG(0) = c->r[5];
        c->r[5] = c->r[7] + 1;
        *H(c->r[6] + 20) = (uint16_t)c->r[5];
        c->r[5] = c->r[6];
        c->r[31] = 0x0882FE88u; f_0882F630(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail, a0 the side, s0 the game, s3 the other, s4 the value): the side's +70 and the other's +58
 * set, +150 cleared, then 0x0882AE20, 0x08887AFC and the end of frame; s0..s5 and ra restored from
 * the 0x60 frame. */
SFA_FUNC(08839B98, side_set_tail) {
    c->r[5] = ARG(0);
    *B(c->r[5] + 70) = (uint8_t)c->r[20];
    *B(c->r[5] + 150) = 0;
    *B(c->r[19] + 58) = (uint8_t)c->r[20];
    ARG(0) = c->r[16]; c->r[31] = 0x08839BB0u; f_0882AE20(c);
    c->r[31] = 0x08839BB8u; f_08887AFC(c);
    c->r[31] = 0x08839BC0u; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 60);
    c->r[17] = *W(c->r[29] + 64);
    c->r[18] = *W(c->r[29] + 68);
    c->r[19] = *W(c->r[29] + 72);
    c->r[20] = *W(c->r[29] + 76);
    c->r[21] = *W(c->r[29] + 80);
    c->r[31] = *W(c->r[29] + 84);
    c->r[29] += 0x60;
}

/* (game): a menu screen's frame by its page (+8, handlers at 0x08A12368). */
SFA_FUNC(0883BD9C, menu_frame_a) {
    screen_frame(c, 8, 0x08A12368u, 0x0883BDC4u, f_08837690, 0x0883BDCCu, f_08887AFC, 0x0883BDD4u,
                 f_0881A614, 0x0883BDDCu, 0x0883BDE4u);
}

/* (game): a menu screen's frame by its page (+8, handlers at 0x08A12370). */
SFA_FUNC(0883C1A8, menu_frame_b) {
    screen_frame(c, 8, 0x08A12370u, 0x0883C1D0u, f_08837690, 0x0883C1D8u, f_08887AFC, 0x0883C1E0u,
                 f_0881A614, 0x0883C1E8u, 0x0883C1F0u);
}

/* (fighter): the state (+7) on and the countdown (+82) from the table at 0x08A191AC by +607, then
 * 0x0885BF54. */
SFA_FUNC(0885BF10, step7_time_by_607) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    c->r[6] = (uint32_t)S8(ARG(0) + 607);
    c->r[5] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    c->r[5] = 0x08A191ACu;
    c->r[5] = (uint32_t)S8(c->r[6] + c->r[5]);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[31] = 0x0885BF48u; f_0885BF54(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x08869C88 set goes on to 0x08869FC4; else 1 when 0x08869E20 is set, 0 otherwise. */
SFA_FUNC(08869F90, check_9c88_9e20) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08869FA4u; f_08869C88(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { f_08869FC4(c); return; }
    c->r[16] = 0;
    c->r[31] = 0x08869FB4u; f_08869E20(c);
    if (c->r[2] != 0) c->r[16] = 1;
    c->r[2] = c->r[16];
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08870198 (fighter, 0, 0), and (fighter, 1, 1) from +593 2 on. */
SFA_FUNC(0886F1F0, both_8198) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = 0;
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0; c->r[31] = 0x0886F20Cu; f_08870198(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 593);
    ARG(0) = (int32_t)ARG(0) < 2;
    int one = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (!one) { c->r[5] = 1; c->r[6] = 1; c->r[31] = 0x0886F228u; f_08870198(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0887A334 when 0x08877258 (obj, 0x08A22820) is set, else 0x0887A350. */
SFA_FUNC(0887A3B4, by_7258_a334_a350) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] = 0x08A22820u;
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    c->r[31] = 0x0887A3D0u; f_08877258(c);
    ARG(0) = c->r[16];
    if (c->r[2] != 0) { c->r[31] = 0x0887A3F0u; f_0887A334(c); }
    else { c->r[31] = 0x0887A3E0u; f_0887A350(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0887B7CC when 0x0887B6B8 is set; else 0x0887B1A8 when 0x0887BB9C is. */
SFA_FUNC(0887AA1C, by_b6b8_or_bb9c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0887AA30u; f_0887B6B8(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887AA40u; f_0887B7CC(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x0887AA50u; f_0887BB9C(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0887AA60u; f_0887B1A8(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (screen): the select screen's frame by its page (+4, handlers at 0x08A3C620). */
SFA_FUNC(088CBF44, select_frame) {
    screen_frame(c, 4, 0x08A3C620u, 0x088CBF6Cu, f_08887AFC, 0x088CBF74u, f_08837690, 0x088CBF7Cu,
                 f_08886E18, 0x088CBF84u, 0x088CBF8Cu);
}

/* (): the link thread (0x09523740) stopped: its net thread info freed (sceNetFreeThreadinfo) and
 * its end waited for (sceKernelWaitThreadEnd). */
SFA_FUNC(088DEE78, link_thread_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x09523740u;
    ARG(0) = *W(c->r[16]);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) >= 0) {
        c->r[31] = 0x088DEEA0u; hle_sceNetFreeThreadinfo(c);
        ARG(0) = *W(c->r[16]);
        if ((int32_t)ARG(0) >= 0) { c->r[5] = 0; c->r[31] = 0x088DEEB4u; hle_sceKernelWaitThreadEnd(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0891397C when the parent's (+88) +10 has bit 7, or when the object's +78 matches it. */
SFA_FUNC(08913930, by_parent_10) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[5] = *B(c->r[5] + 10);
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] = c->r[5] & 0x80;
    if (c->r[6] != 0) { c->r[31] = 0x08913954u; f_0891397C(c); }
    else {
        c->r[6] = (uint32_t)S8(ARG(0) + 78);
        if (c->r[6] == c->r[5]) { c->r[31] = 0x08913970u; f_0891397C(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the state (+6) on, 0x08923F3C, then +83 3 and 0x088768F0. */
SFA_FUNC(08923D3C, step6_3f3c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 6);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 6) = (uint8_t)c->r[5];
    c->r[31] = 0x08923D5Cu; f_08923F3C(c);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = 3;
    ARG(0) += 1;
    *B(ARG(0)) = (uint8_t)c->r[5];
    ARG(0) = c->r[16]; c->r[31] = 0x08923D74u; f_088768F0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x0886469C once the owner is gone (+75 negative), else 0x0886DB2C, 0x08861848 and
 * 0x08937DF0. */
SFA_FUNC(08937CC4, gone_or_db2c_7df0) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; c->r[31] = 0x08937D04u; f_0886469C(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x08937CE4u; f_0886DB2C(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08937CECu; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08937CF4u; f_08937DF0(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +77 clear, state 2 (+7) and +73 set; then 0x08951444 and 0x08861848. */
SFA_FUNC(0895130C, state2_if_77) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = 2; c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895133Cu; f_08951444(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08951344u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* When 0x08862004 is set: +196 counted on, +74 set and 0x0897E384. */
static void hit_count_then(Cpu *c, uint32_t b0, uint32_t b1) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        *B(c->r[16] + 74) = (uint8_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = b1; f_0897E384(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): on 0x08862004, +196 on, +74 set and 0x0897E384. */
SFA_FUNC(0897E0C0, hit_count_a) { hit_count_then(c, 0x0897E0D4u, 0x0897E0F8u); }

/* (obj): the same (a second kind). */
SFA_FUNC(0897E1CC, hit_count_b) { hit_count_then(c, 0x0897E1E0u, 0x0897E204u); }

/* (obj): 0x0897FD20, then y (+20) moved by its speed (+100) and the speed by its pull (+108). */
SFA_FUNC(0897FD50, fd20_then_fall) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897FD64u; f_0897FD20(c);
    ARG(0) = *W(c->r[16] + 20);
    c->r[5] = *W(c->r[16] + 100);
    c->r[6] = *W(c->r[16] + 108);
    ARG(0) += c->r[5];
    *W(c->r[16] + 20) = ARG(0);
    ARG(0) = c->r[5] + c->r[6];
    *W(c->r[16] + 100) = ARG(0);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* With +78 set: it is cleared, the state (+7) steps on and move 0x6D (0x0886B144); else fn. */
static void on78_move6d(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 78);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *B(ARG(0) + 7);
        *B(ARG(0) + 78) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x6D; c->r[31] = b2; f_0886B144(c);
    } else { c->r[31] = b1; fn(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): move 0x6D on +78, else 0x0899102C. */
SFA_FUNC(08990D90, on78_or_102c) { on78_move6d(c, f_0899102C, 0x08990DACu, 0x08990DCCu); }

/* (fighter): move 0x6D on +78, else 0x08997584. */
SFA_FUNC(089972E8, on78_or_7584) { on78_move6d(c, f_08997584, 0x08997304u, 0x08997324u); }

/* (obj): state 1 (+7) and 0x089ACAE0 once the owner is gone (+75 negative), else x (+18) moved by
 * +77 and 0x08861848. */
SFA_FUNC(089ACA98, gone_or_drift) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int live = (int32_t)c->r[5] >= 0;
    c->r[5] = 1;
    if (!live) {
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x089ACAB4u; f_089ACAE0(c);
    } else {
        c->r[6] = (uint32_t)S16(ARG(0) + 18);
        c->r[7] = (uint32_t)S8(ARG(0) + 77);
        c->r[6] += c->r[7];
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[31] = 0x089ACAD4u; f_08861848(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): on the parent's +76, 60 frames of 0x089B36F8. */
SFA_FUNC(089B36B8, on_parent_60_b) { on_parent_76(c, 0x3C, f_089B36F8, 0x089B36ECu); }

/* (obj): its delay (+828) counted down, or at 0 0x088D3B2C; then 0x088D3EC0. */
SFA_FUNC(089C6040, delay_828) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 828);
    *W(c->r[29] + 20) = c->r[31];
    int zero = ARG(0) == 0;
    ARG(0) -= 1;
    if (!zero) *W(c->r[16] + 828) = ARG(0);
    else { ARG(0) = c->r[16]; c->r[31] = 0x089C606Cu; f_088D3B2C(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x089C6074u; f_088D3EC0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x088D31EC, 0x088D3EC0 and 0x089CA064, then 0x089C8764 when 0x088D35D0 gives 1. */
SFA_FUNC(089C8714, steps_then_8764) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C8728u; f_088D31EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C8730u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C8738u; f_089CA064(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C8740u; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) { ARG(0) = c->r[16]; c->r[31] = 0x089C8754u; f_089C8764(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x08821044 and 0x089CF024, then the state (+5) on unless +78 is set. */
SFA_FUNC(089CF528, steps_then_step5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089CF53Cu; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089CF544u; f_089CF024(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 78);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The state (+5) on, +128 / +92 pointed at the record pair at rec (+0x184 apart), its byte cleared
 * and 0x089D6800. */
static void start_on_rec(Cpu *c, uint32_t lo, uint32_t rec, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5) + 1;
    c->r[6] = 0x08B00000u;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = c->r[6] + lo;
    *W(ARG(0) + 128) = c->r[5];
    c->r[5] = 0x08B00000u;
    c->r[6] = c->r[5] + rec;
    *W(ARG(0) + 92) = c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *B(c->r[5] + rec) = 0;
    c->r[31] = back; f_089D6800(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): started on the record at 0x08B04018 (+128 0x08B0401C). */
SFA_FUNC(089D66EC, start_on_4018) { start_on_rec(c, 0x401C, 0x4018, 0x089D6720u); }

/* (obj): started on the record at 0x08B04019 (+128 0x08B0419C). */
SFA_FUNC(089D6AA4, start_on_4019) { start_on_rec(c, 0x419C, 0x4019, 0x089D6AD8u); }

/* (obj): the state (+4) on, +82 21 (26 with +78) and 0x089DD414 with 0x7E. */
SFA_FUNC(089DC448, step4_dd414) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 4);
    c->r[6] = (uint32_t)S8(ARG(0) + 78);
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 0x15;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] != 0) c->r[5] = 0x1A;
    c->r[6] = ARG(0) + 0x52;
    *B(c->r[6]) = (uint8_t)c->r[5];
    c->r[5] = 0x7E; c->r[31] = 0x089DC47Cu; f_089DD414(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail, t5 the C open flags, t4 the access bits): the PSP open flags built (append 8 -> 0x100,
 * create 0x200, truncate 0x400, exclusive 0x800, 0x4000 -> 0x4) and the file opened (sceIoOpen
 * (name, flags, 0644)); ra restored from the 0x30 frame. */
SFA_FUNC(088043D8, io_open_tail) {
    c->r[24] = c->r[13] & 8;
    c->r[15] = c->r[12] | 0x100;
    c->r[14] = c->r[13] & 0x200;
    if (c->r[24] != 0) c->r[12] = c->r[15];
    c->r[11] = c->r[13] & 0x400;
    c->r[8] = c->r[14] | c->r[12];
    c->r[9] = c->r[13] & 0x800;
    c->r[2] = c->r[11] | c->r[8];
    c->r[3] = c->r[9] | c->r[2];
    c->r[10] = c->r[13] & 0x4000;
    c->r[7] = c->r[3] | 4;
    if (c->r[10] != 0) c->r[3] = c->r[7];
    c->r[6] = 0x1A4;
    c->r[5] = c->r[3];
    c->r[31] = 0x08804414u; hle_sceIoOpen(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x30;
}

/* (on): 0x089E1F68 with the tag 0x4F4E4F4D when on, 0x4F525453 when off, then 0x089E30E8 (on). */
SFA_FUNC(088098E8, power_hold) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { c->r[16] = 1; ARG(0) = 0x4F4E4F4Du; }
    else { c->r[16] = 0; ARG(0) = 0x4F525453u; }
    c->r[31] = 0x0880991Cu; f_089E1F68(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08809924u; f_089E30E8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (game, state): 0x08833060 (game, state) in the confirm form (0x088D5E44), else 0x088938C8 (game). */
SFA_FUNC(08837C74, by_form_3060_38c8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0);
    c->r[31] = 0x08837C90u; f_088D5E44(c);
    ARG(0) = c->r[17];
    if (c->r[2] != 0) { c->r[5] = c->r[16]; c->r[31] = 0x08837CB0u; f_08833060(c); }
    else { c->r[31] = 0x08837CA0u; f_088938C8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): started (+5 on, +96 from +74, +100 from +28), 0x088B09B0 and 0x088B07E8. */
SFA_FUNC(088B0770, obj_start_09b0) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 5);
    c->r[5] = (uint32_t)S8(c->r[16] + 74);
    ARG(0) += 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = *W(c->r[16] + 28);
    *W(c->r[16] + 96) = c->r[5];
    *W(c->r[16] + 100) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x088B07A4u; f_088B09B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x088B07ACu; f_088B07E8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* By the pads (0x08E75BA0's +12 | +56, bit 0x100): pressed sets the screen's step (+4) to 2, else
 * fn runs (a1 2). */
static void unless_start(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08E75BA0u;
    c->r[6] = *W(c->r[5] + 12);
    c->r[5] = *W(c->r[5] + 56);
    c->r[5] = (c->r[6] | c->r[5]) & 0x100;
    *W(c->r[29] + 16) = c->r[31];
    int pressed = c->r[5] != 0;
    c->r[5] = 2;
    if (pressed) *B(ARG(0) + 4) = (uint8_t)c->r[5];
    else { c->r[31] = back; fn(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (screen): leaves on 0x100, else 0x088C08D4. */
SFA_FUNC(088C0888, unless_start_08d4) { unless_start(c, f_088C08D4, 0x088C08C8u); }

/* (screen): leaves on 0x100, else 0x088C0B70. */
SFA_FUNC(088C0B24, unless_start_0b70) { unless_start(c, f_088C0B70, 0x088C0B64u); }

/* (screen): leaves on 0x100, else 0x088C2928. */
SFA_FUNC(088C1CA4, unless_start_2928) { unless_start(c, f_088C2928, 0x088C1CE4u); }

/* (screen): leaves on 0x100, else 0x088C3734. */
SFA_FUNC(088C36E8, unless_start_3734) { unless_start(c, f_088C3734, 0x088C3728u); }

/* (): unless 0x08E75910's +93 is set: slots 29..13 freed, 0x0880ABD4, and back to the mode menu. */
SFA_FUNC(088CC8A4, leave_unless_93) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x08E75910u;
    ARG(0) = (uint32_t)S8(c->r[16] + 93);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[31] = 0x088CC8CCu; f_08814574(c);
        c->r[31] = 0x088CC8D4u; f_0880ABD4(c);
        c->r[5] = 0x092E1228u;
        ARG(0) = c->r[16];
        c->r[31] = 0x088CC8E4u; f_088325DC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (credits): the timer (+18) counted down; below 0 the page (+6) steps on with 7500 frames,
 * 0x088D2AC0 and 0x0880ABD4. */
SFA_FUNC(088D1A40, credits_timer_7500) {
    c->r[29] -= 0x10;
    c->r[6] = (uint32_t)S16(ARG(0) + 18) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29]) = c->r[31];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *H(ARG(0) + 6) + 1;
        c->r[6] = 0x1D4C;
        *H(ARG(0) + 6) = (uint16_t)c->r[5];
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
        c->r[31] = 0x088D1A78u; f_088D2AC0(c);
        c->r[31] = 0x088D1A80u; f_0880ABD4(c);
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (credits): the timer (+18) counted down; below 0 the page (+6) steps on with 300 frames and
 * sound 0xF0. */
SFA_FUNC(088D1BAC, credits_timer_300) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 18) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *H(ARG(0) + 6) + 1;
        c->r[6] = 0x12C;
        *H(ARG(0) + 6) = (uint16_t)c->r[5];
        *H(ARG(0) + 18) = (uint16_t)c->r[6];
        ARG(0) = 0xF0; c->r[31] = 0x088D1BE8u; f_08809BE4(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (): the link buffers (0x08B02EA0 = 0x09316A00) and their semaphore (sceKernelCreateSema
 * ("...", 0, 1, 1, 0) at 0x08B02EA4), then 0x088DC080. */
SFA_FUNC(088DBF3C, link_buffers_init) {
    c->r[29] -= 0x30;
    ARG(0) = 0x09316A00u;
    c->r[9] = 0x08B00000u;
    *W(c->r[9] + 11936) = ARG(0);
    ARG(0) = 0x08A012B8u;
    c->r[5] = 0; c->r[6] = 1; c->r[7] = 1; c->r[8] = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[31] = 0x088DBF70u; hle_sceKernelCreateSema(c);
    ARG(0) = 0x08B00000u;
    *W(ARG(0) + 11940) = c->r[2];
    c->r[31] = 0x088DBF7Cu; f_088DC080(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): the 196s cleared (0x089195F4) when +251 or +254 is set, else 0. */
SFA_FUNC(089195A4, clear_196s_if_251_254) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 251);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x089195D4u; f_089195F4(c); }
    else {
        c->r[5] = (uint32_t)S8(ARG(0) + 254);
        c->r[2] = 0;
        if (c->r[5] != 0) { c->r[31] = 0x089195E8u; f_089195F4(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0892E46C when +824 is set, else its +551 / +235 / +696 / +197 / +196 / +7 cleared
 * and 0x0886163C (fighter, 0). */
SFA_FUNC(0892E358, by_824_e46c) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 824);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x0892E374u; f_0892E46C(c); }
    else {
        *B(ARG(0) + 551) = 0;
        *B(ARG(0) + 235) = 0;
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 197) = 0;
        *B(ARG(0) + 196) = 0;
        *B(ARG(0) + 7) = 0;
        c->r[5] = 0; c->r[31] = 0x0892E39Cu; f_0886163C(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 1 when both 0x089425C8 and 0x08942614 are set, else 0. */
SFA_FUNC(0894266C, both_25c8_2614) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08942680u; f_089425C8(c);
    if (c->r[2] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08942690u; f_08942614(c);
    }
    c->r[2] = c->r[2] != 0 ? 1 : 0;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +83 counter, when set, counted down; every fourth step 0x0895A71C with 4. */
SFA_FUNC(0895A6D0, counter_83_every_4) {
    c->r[29] -= 0x20;
    c->r[5] = ARG(0) + 0x52;
    c->r[6] = (uint32_t)(int32_t)(int8_t)*B(c->r[5] + 1);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] += 1;
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S8(c->r[5]) - 1;
        *B(c->r[5]) = (uint8_t)c->r[6];
        c->r[5] = c->r[6] & 3;
        if (c->r[5] == 0) { c->r[5] = 4; c->r[31] = 0x0895A710u; f_0895A71C(c); }
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x0897AF00 and 0x08861848; with +77 above 0 the state (+7) steps on and move 0x41
 * (0x0886163C). */
SFA_FUNC(0897AC80, af00_then_move41) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0897AC94u; f_0897AF00(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0897AC9Cu; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if ((int32_t)ARG(0) > 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x41; c->r[31] = 0x0897ACC0u; f_0886163C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): +197 counted on, +235 set, 0x0897F9D0 and move 0x36 (0x088616EC). */
SFA_FUNC(0897F75C, count_197_move36) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[16] + 197) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 197) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897F788u; f_0897F9D0(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x36; c->r[31] = 0x0897F794u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* An object's state handler (the table at tab by its +at, signed or not) called, then after. */
static void state_table(Cpu *c, uint32_t at, int sgn, uint32_t tab, uint32_t back,
                        void (*after)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = sgn ? (uint32_t)S8(c->r[16] + at) : *B(c->r[16] + at);
    c->r[5] = tab;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = back; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = b2; after(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +196 handler (0x08A9449C), then 0x0898333C. */
SFA_FUNC(08983194, by_196_table) { state_table(c, 196, 1, 0x08A9449Cu, 0x089831C4u, f_0898333C, 0x089831CCu); }

/* (obj): its state handler (0x08A94588), then 0x089874A4. */
SFA_FUNC(08984F24, state_table_4588) { state_table(c, 7, 0, 0x08A94588u, 0x08984F54u, f_089874A4, 0x08984F5Cu); }

/* (obj): its state handler (0x08A94628), then 0x089874A4. */
SFA_FUNC(08985E48, state_table_4628) { state_table(c, 7, 0, 0x08A94628u, 0x08985E78u, f_089874A4, 0x08985E80u); }

/* (obj): its state handler (0x08A95778), then 0x08989CF4. */
SFA_FUNC(0898B9EC, state_table_5778) { state_table(c, 7, 0, 0x08A95778u, 0x0898BA1Cu, f_08989CF4, 0x0898BA24u); }

/* (obj): its state handler (0x08A957F4), then 0x0898C690. */
SFA_FUNC(0898C35C, state_table_57f4) { state_table(c, 7, 0, 0x08A957F4u, 0x0898C38Cu, f_0898C690, 0x0898C394u); }

/* (obj): 0x088D3A80; at +77 1 it is cleared and 0x088D38F8 (obj, 8, 0xBE). */
SFA_FUNC(089B6820, d3a80_then_38f8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089B6834u; f_088D3A80(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16]; c->r[5] = 8;
        c->r[6] = 0xBE; c->r[31] = 0x089B6858u; f_088D38F8(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
