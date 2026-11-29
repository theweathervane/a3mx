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
void f_08805C64(Cpu *c); void f_0887C6E4(Cpu *c); void f_089E04EC(Cpu *c); void f_089E0B64(Cpu *c);
void f_089E0C54(Cpu *c); void f_089E0C5C(Cpu *c); void f_089E0C64(Cpu *c); void f_089E0C6C(Cpu *c);
void f_089E0C74(Cpu *c); void f_089E0C7C(Cpu *c); void f_089E0C84(Cpu *c); void f_089E0C8C(Cpu *c);
void f_089E0C94(Cpu *c); void f_089E0C9C(Cpu *c); void f_089E0CA4(Cpu *c); void f_089E0CAC(Cpu *c);
void f_089E0D54(Cpu *c); void f_089E4054(Cpu *c);

#define LK(off) (0x08AE0000u - (off))

/* the half of a 16-bit screen size, rounded toward zero, as the original works it */
static uint32_t half_of(Cpu *c, uint32_t v) {
    ARG(0) = v;
    c->r[5] = (uint32_t)((int32_t)ARG(0) >> 1) >> 31;
    ARG(0) += c->r[5];
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 1);
    return ARG(0);
}

/* (f12) the int bits in f[12] made a float and stored at a */
static void store_float_of(Cpu *c, uint32_t v, uint32_t a) {
    c->f[12] = v;
    FSET(c, 12, (float)(int32_t)c->f[12]);
    *W(a) = c->f[12];
}

/* One scene object's set-up (r[slot] + 96 the object): 0x08805C64 (its kind), +0 0, +4 the
 * flags (s5), its place (+12..+20) from r[pos] and its turn (+48..+56) from r[src], scales
 * +72..+84 f20, +96 / +100 f22. */
static void obj_setup(Cpu *c, int slot, int pos, int src, uint32_t kind, uint32_t back) {
    ARG(0) = *W(c->r[slot] + 96); c->r[5] = kind;
    c->r[31] = back; f_08805C64(c);
    ARG(0) = *W(c->r[slot] + 96);
    *W(ARG(0)) = 0;
    ARG(0) = *W(c->r[slot] + 96);
    *W(ARG(0) + 4) = c->r[21];
    ARG(0) = *W(c->r[slot] + 96);
    c->f[12] = *W(c->r[pos]);
    c->f[13] = *W(c->r[pos] + 4);
    ARG(0) += 0xC;
    c->r[5] = c->f[12];
    c->f[14] = *W(c->r[pos] + 8);
    c->r[6] = c->f[13];
    *W(ARG(0)) = c->r[5];
    c->r[5] = c->f[14];
    *W(ARG(0) + 4) = c->r[6];
    *W(ARG(0) + 8) = c->r[5];
    ARG(0) = *W(c->r[slot] + 96);
    c->r[5] = *W(c->r[src]);
    c->r[6] = *W(c->r[src] + 4);
    ARG(0) += 0x30;
    c->r[7] = *W(c->r[src] + 8);
    *W(ARG(0)) = c->r[5];
    *W(ARG(0) + 4) = c->r[6];
    *W(ARG(0) + 8) = c->r[7];
    ARG(0) = *W(c->r[slot] + 96);
    c->r[5] = *W(c->r[slot] + 96);
    *W(ARG(0) + 84) = c->f[20];
    ARG(0) = *W(c->r[slot] + 96);
    *W(c->r[5] + 80) = c->f[20];
    c->r[5] = *W(c->r[slot] + 96);
    *W(ARG(0) + 76) = c->f[20];
    *W(c->r[5] + 72) = c->f[20];
    ARG(0) = *W(c->r[slot] + 96);
    c->r[5] = *W(c->r[slot] + 96);
    *W(ARG(0) + 100) = c->f[22];
}

/* A model (0x089E0C9C, with sp + 36 / sp + 40 for its out values) from the loaded file at
 * LK(file), its handle stored at a. */
static void model_of(Cpu *c, uint32_t file_reg_val, uint32_t file_off, uint32_t back, uint32_t a) {
    ARG(0) = *W(file_reg_val - file_off);
    c->r[5] = c->r[20]; c->r[6] = c->r[19];
    c->r[31] = back; f_089E0C9C(c);
    *W(a) = c->r[2];
}

/* The boot logo scene's set-up: its two work areas (0x089E04EC: 0x3200 and 0x137800 bytes,
 * kept at 0x08AD9048 / 0x08AD904C), the clear colour and the 0x08AD9258 ramp black, the
 * display (0x089E0B64, 0x089E0C54 for a 240-line screen, 0x089E0C5C..0x089E0C7C, the camera
 * at 600 with the screen's size and centre, 0x089E0C84 / 0x089E0C8C), the scene's seven
 * files (0x089E0C94 from 0x089FD108..0x089FD168, 0x089E4054 around them) and their models
 * into the 0x08AD9220 / 0x08AD923C tables (0x089E0C9C, 0x089E0D54), the scene block
 * 0x08E75FA8 and its objects 0x08E75C68 cleared, the eight objects' places / turns
 * (0x08A02EF4 / 0x08A02F30) and kinds (0..5, then 3), +33 1, the frame counter 1 and the music
 * 0x133 (0x0887C6E4). A 0x80 frame keeping s0..s7, fp, ra and f20..f24. */
SFA_FUNC(08806204, logo_scene_start) {
    c->r[29] -= 0x80;
    uint32_t sp = c->r[29];
    *W(sp + 64) = c->f[20];
    *W(sp + 68) = c->f[22];
    *W(sp + 72) = c->f[24];
    *W(sp + 76) = c->r[16];
    *W(sp + 80) = c->r[17];
    *W(sp + 84) = c->r[18];
    *W(sp + 88) = c->r[19];
    *W(sp + 92) = c->r[20];
    *W(sp + 96) = c->r[21];
    *W(sp + 100) = c->r[22];
    *W(sp + 104) = c->r[23];
    *W(sp + 108) = c->r[30];
    *W(sp + 112) = c->r[31];
    ARG(0) = 0x3200; c->r[31] = 0x08806244u; f_089E04EC(c);
    c->r[16] = 0x08AE0000u;
    *W(LK(28600)) = c->r[2];
    ARG(0) = 0x137800; c->r[31] = 0x08806258u; f_089E04EC(c);
    c->r[17] = 0x08AE0000u;
    *W(LK(28596)) = c->r[2];
    /* the colour ramp black */
    ARG(0) = 0xFF000000u;
    c->r[5] = 0x08AE0000u;
    c->r[6] = LK(28072);
    *W(c->r[6] + 12) = ARG(0);
    *W(c->r[6] + 8) = ARG(0);
    *W(c->r[6] + 4) = ARG(0);
    *W(LK(28072)) = ARG(0);
    c->r[5] = ARG(0); c->r[6] = ARG(0);
    c->r[31] = 0x0880628Cu; f_089E0B64(c);
    c->r[18] = 0x08E70000u;
    ARG(0) = (uint32_t)S16(0x08E759FCu);
    c->r[5] = 0xF0;
    c->r[6] = 0x3F800000u;
    c->f[20] = c->r[6];                          /* 1.0 */
    c->r[19] = 0x08E75FA8u;
    c->r[20] = 0x08E75C68u;
    c->r[21] = 0x00202000u;
    c->r[22] = 0x08A02EF4u;
    c->r[23] = 0x08A02F30u;
    c->f[22] = 0;
    if (ARG(0) == c->r[5]) {
        /* a 240-line screen */
        ARG(0) = 0x3EE66666u;
        c->f[12] = c->f[20];
        c->f[13] = ARG(0);
        c->r[31] = 0x088062E4u; f_089E0C54(c);
    }
    *W(sp + 60) = c->r[19];
    *W(sp + 56) = c->r[20];
    *W(sp + 52) = c->r[21];
    *W(sp + 48) = c->r[22];
    *W(sp + 44) = c->r[23];
    ARG(0) = *W(c->r[16] - 28600); c->r[5] = 0xC8; c->r[6] = 1;
    c->r[31] = 0x08806308u; f_089E0C5C(c);
    ARG(0) = *W(c->r[17] - 28596); c->r[5] = 0x4E20;
    c->r[31] = 0x08806314u; f_089E0C64(c);
    ARG(0) = LK(28472); c->r[5] = 0x10;
    c->r[31] = 0x08806324u; f_089E0C6C(c);
    c->r[16] = LK(28592);
    ARG(0) = c->r[16]; c->r[31] = 0x08806334u; f_089E0C74(c);
    ARG(0) = 0x44160000u;
    c->f[24] = ARG(0);                           /* 600.0 */
    *W(c->r[16] + 72) = c->f[24];
    ARG(0) = c->r[16]; c->r[31] = 0x08806348u; f_089E0C7C(c);
    /* the view: 500, the screen's size and its centre, as floats at sp + 16.. */
    ARG(0) = 0x43FA0000u;
    c->f[12] = ARG(0);
    *W(sp + 16) = c->f[12];
    ARG(0) = 0x08E70000u;
    c->r[5] = (uint32_t)S16(0x08E759FAu);
    store_float_of(c, c->r[5], sp + 20);
    c->r[5] = (uint32_t)S16(0x08E759FCu);
    store_float_of(c, c->r[5], sp + 24);
    store_float_of(c, half_of(c, (uint32_t)S16(0x08E759FAu)), sp + 28);
    store_float_of(c, half_of(c, (uint32_t)S16(0x08E759FCu)), sp + 32);
    ARG(0) = sp + 0x10; c->r[31] = 0x088063C0u; f_089E0C84(c);
    c->f[12] = c->f[24]; c->r[31] = 0x088063C8u; f_089E0C8C(c);
    ARG(0) = 0x089FD100u; c->r[31] = 0x088063D4u; f_089E4054(c);
    /* the seven files */
    {
        static const struct { uint32_t name, back, slot; int reg; } F[7] = {
            { 0x089FD108u, 0x088063E0u, 28056, 16 }, { 0x089FD118u, 0x088063F4u, 28052, 17 },
            { 0x089FD128u, 0x08806408u, 28048, 18 }, { 0x089FD138u, 0x0880641Cu, 28044, 30 },
            { 0x089FD148u, 0x08806430u, 28040, 23 }, { 0x089FD158u, 0x08806444u, 28036, 22 },
            { 0x089FD168u, 0x08806458u, 28032, 21 },
        };
        for (int i = 0; i < 7; i++) {
            ARG(0) = F[i].name; c->r[31] = F[i].back; f_089E0C94(c);
            c->r[F[i].reg] = 0x08AE0000u;
            *W(LK(F[i].slot)) = c->r[2];
        }
    }
    /* the models: the first file's two, then one or two of each of the others */
    *W(sp + 36) = 0;
    c->r[20] = sp + 0x24;
    c->r[19] = sp + 0x28;
    model_of(c, c->r[16], 28056, 0x0880647Cu, LK(28100));
    c->r[21] = 0x08AE0000u;
    model_of(c, c->r[16], 28056, 0x08806494u, LK(28128));
    c->r[16] = 0x08AE0000u;
    *W(sp + 36) = 0;
    ARG(0) = *W(c->r[17] - 28052); c->r[5] = c->r[20]; c->r[6] = c->r[19];
    c->r[31] = 0x088064B0u; f_089E0C9C(c);
    c->r[21] = LK(28100);
    *W(c->r[21] + 4) = c->r[2];
    *W(c->r[21] + 8) = c->r[2];
    ARG(0) = *W(c->r[17] - 28052); c->r[5] = c->r[20]; c->r[6] = c->r[19];
    c->r[31] = 0x088064CCu; f_089E0C9C(c);
    c->r[16] = LK(28128);
    *W(c->r[16] + 4) = c->r[2];
    *W(sp + 36) = 0;
    model_of(c, c->r[18], 28048, 0x088064E8u, c->r[16] + 8);
    *W(sp + 36) = 0;
    ARG(0) = *W(c->r[30] - 28044); c->r[5] = c->r[20]; c->r[6] = c->r[19];
    c->r[31] = 0x08806500u; f_089E0C9C(c);
    *W(c->r[21] + 12) = c->r[2];
    *W(c->r[21] + 16) = c->r[2];
    model_of(c, c->r[30], 28044, 0x08806518u, c->r[16] + 12);
    *W(sp + 36) = 0;
    model_of(c, c->r[23], 28040, 0x08806530u, c->r[16] + 16);
    *W(sp + 36) = 0;
    model_of(c, c->r[22], 28036, 0x08806548u, c->r[21] + 20);
    model_of(c, c->r[22], 28036, 0x0880655Cu, c->r[16] + 20);
    *W(sp + 36) = 0;
    c->r[17] = 0x08AE0000u;
    model_of(c, c->r[17], 28032, 0x08806578u, c->r[21] + 24);
    model_of(c, c->r[17], 28032, 0x0880658Cu, c->r[16] + 24);
    ARG(0) = *W(LK(28100)); c->r[31] = 0x0880659Cu; f_089E0D54(c);
    ARG(0) = *W(c->r[21] + 4); c->r[31] = 0x088065A4u; f_089E0D54(c);
    ARG(0) = *W(c->r[21] + 12); c->r[31] = 0x088065ACu; f_089E0D54(c);
    ARG(0) = *W(c->r[21] + 24); c->r[31] = 0x088065B4u; f_089E0D54(c);
    ARG(0) = 0x089FD178u; c->r[31] = 0x088065C0u; f_089E4054(c);
    ARG(0) = 0x800; c->r[31] = 0x088065C8u; f_089E0CA4(c);
    c->r[5] = 0x01202000u;
    ARG(0) = 0xFFFFFFFFu; c->r[31] = 0x088065D8u; f_089E0CAC(c);
    /* the scene block and its objects cleared (ra the pointer, as the original has it) */
    c->r[19] = *W(sp + 60);
    c->r[31] = c->r[19];
    c->r[16] = 0;
    c->r[23] = *W(sp + 44);
    c->r[22] = *W(sp + 48);
    c->r[21] = *W(sp + 52);
    c->r[20] = *W(sp + 56);
    do {
        *B(c->r[31]) = 0;
        c->r[16]++;
        ARG(0) = c->r[16] < 0x80;
        c->r[31]++;
    } while (ARG(0) != 0);
    ARG(0) = c->r[20];
    c->r[5] = 0;
    do {
        *B(ARG(0)) = 0;
        c->r[5]++;
        c->r[6] = c->r[5] < 0x340;
        ARG(0)++;
    } while (c->r[6] != 0);
    /* the eight object pointers, 0x68 apart */
    ARG(0) = 0;
    c->r[20] = 0 + c->r[20];
    c->r[5] = 0;
    ARG(0) = c->r[19];
    do {
        *W(ARG(0) + 96) = c->r[20];
        c->r[5]++;
        c->r[20] += 0x68;
        c->r[6] = (int32_t)c->r[5] < 8;
        ARG(0) += 4;
    } while (c->r[6] != 0);
    /* the scene's place from 0x08A02ED0 */
    c->f[12] = *W(0x08A02ED0u);
    ARG(0) = 0x08A02ED0u;
    c->f[13] = *W(ARG(0) + 4);
    c->r[5] = c->f[12];
    c->f[14] = *W(ARG(0) + 8);
    ARG(0) = c->f[13];
    *W(c->r[19] + 36) = c->r[5];
    c->r[16] = 0;
    c->r[5] = c->f[14];
    *W(c->r[19] + 40) = ARG(0);
    c->r[17] = c->r[16] + c->r[22];
    *W(c->r[19] + 44) = c->r[5];
    c->r[20] = 0;
    c->r[18] = c->r[19];
    c->r[16] += c->r[23];
    /* objects 0..5, of kinds 0..5 */
    do {
        obj_setup(c, 18, 17, 16, c->r[20], 0x08806698u);
        c->r[20]++;
        *W(c->r[5] + 96) = c->f[22];
        c->r[18] += 4;
        c->r[17] += 0xC;
        ARG(0) = (int32_t)c->r[20] < 6;
        c->r[16] += 0xC;
    } while (ARG(0) != 0);
    /* objects 6 and 7, of kind 3 */
    c->r[18] = 0x48;
    c->r[22] = c->r[18] + c->r[22];
    c->r[16] = 6;
    c->r[17] = c->r[19] + 0x18;
    c->r[18] = c->r[18] + c->r[23];
    do {
        obj_setup(c, 17, 22, 18, 3, 0x0880675Cu);
        c->r[16]++;
        *W(c->r[5] + 96) = c->f[22];
        c->r[17] += 4;
        c->r[22] += 0xC;
        ARG(0) = (int32_t)c->r[16] < 8;
        c->r[18] += 0xC;
    } while (ARG(0) != 0);
    ARG(0) = 1;
    *B(c->r[19] + 33) = 1;
    c->r[5] = 0x08E70000u;
    *W(c->r[19] + 28) = c->f[22];
    c->r[5] = 0x08E75910u;
    *H(c->r[5] + 2) = 1;
    ARG(0) = 0x133; c->r[31] = 0x08806824u; f_0887C6E4(c);
    c->f[20] = *W(sp + 64);
    c->f[22] = *W(sp + 68);
    c->f[24] = *W(sp + 72);
    c->r[16] = *W(sp + 76);
    c->r[17] = *W(sp + 80);
    c->r[18] = *W(sp + 84);
    c->r[19] = *W(sp + 88);
    c->r[20] = *W(sp + 92);
    c->r[21] = *W(sp + 96);
    c->r[22] = *W(sp + 100);
    c->r[23] = *W(sp + 104);
    c->r[30] = *W(sp + 108);
    c->r[31] = *W(sp + 112);
    c->r[29] += 0x80;
}
#undef LK
