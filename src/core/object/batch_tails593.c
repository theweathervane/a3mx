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
void f_089EA37C(Cpu *c);

/* (ctx, x0, x1, y): the screen offset and scissor x range for a centre: GE 0x44 the half
 * width ((x0 + x1) / 2 - x0, as a float), 0x47 the centre + y, then 0xD6 / 0xD7 the smaller
 * and larger x. */
SFA_FUNC(089E9890, list_viewport_x) {
    uint32_t ctx = ARG(0);
    int32_t x0 = (int32_t)c->r[5], x1 = (int32_t)c->r[6];
    c->r[11] = (uint32_t)(x0 + x1);
    c->r[2] = c->r[11] >> 31;
    c->r[10] = c->r[11] + c->r[2];
    c->r[9] = (uint32_t)((int32_t)c->r[10] >> 1);
    c->f[6] = (uint32_t)x0;
    c->f[4] = c->r[9];
    c->f[3] = c->r[7];
    FSET(c, 1, (float)(int32_t)c->f[6]);
    FSET(c, 2, (float)(int32_t)c->f[4]);
    FSET(c, 5, (float)(int32_t)c->f[3]);
    c->r[8] = (uint32_t)x0;
    c->r[11] = x0 < x1;
    FSET(c, 0, FS(c, 2) - FS(c, 1));
    c->r[10] = ctx;
    ARG(0) = (uint32_t)x0;
    c->r[5] = 0x44000000u;
    c->r[3] = c->f[0];
    c->r[7] = (uint32_t)x1;
    FSET(c, 3, FS(c, 2) + FS(c, 5));
    c->r[12] = c->r[3] >> 8;
    c->r[9] = c->r[12] | c->r[5];
    if (c->r[11] == 0) { ARG(0) = (uint32_t)x1; c->r[7] = c->r[8]; }
    uint32_t p = *W(ctx + 8);
    c->r[24] = p;
    c->r[3] = c->f[3];
    c->r[25] = 0xD7000000u;
    c->r[8] = c->r[7] | c->r[25];
    c->r[5] = c->r[3] >> 8;
    c->r[7] = p + 4;
    c->r[6] = 0x47000000u;
    c->r[12] = 0xD6000000u;
    c->r[14] = c->r[5] | c->r[6];
    c->r[13] = ARG(0) | c->r[12];
    c->r[15] = c->r[7] + 0xC;
    *W(p) = c->r[9];
    *W(ctx + 8) = c->r[15];
    *W(c->r[7]) = c->r[14];
    *W(c->r[7] + 4) = c->r[13];
    *W(c->r[7] + 8) = c->r[8];
}

/* (ctx, light, vec; f12, f13): a light's GE words: 0x87 + light and 0x8B + light from the
 * floats, then 0x6F / 0x70 / 0x71 + 3 * light from the vector's three floats. */
SFA_FUNC(089E9934, list_light_params) {
    uint32_t ctx = ARG(0), n = c->r[5], v = c->r[6];
    uint32_t p = *W(ctx + 8);
    c->r[12] = p;
    c->r[14] = c->f[12];
    c->r[9] = c->f[13];
    c->r[15] = n + 0x87;
    c->r[10] = n + 0x8B;
    c->r[7] = c->r[15] << 24;
    c->r[13] = c->r[14] >> 8;
    c->r[25] = c->r[10] << 24;
    c->r[11] = c->r[9] >> 8;
    c->r[10] = p + 4;
    c->r[8] = c->r[7] | c->r[13];
    c->r[3] = c->r[25] | c->r[11];
    c->r[24] = c->r[10] + 4;
    *W(p) = c->r[8];
    c->r[15] = n << 1;
    c->r[25] = c->r[15] + n;                    /* 3 * light */
    *W(ctx + 8) = c->r[24];
    c->r[2] = c->r[25] + 0x6F;
    c->r[12] = c->r[2] << 24;
    *W(c->r[10]) = c->r[3];
    c->r[7] = c->r[10] + 8;
    c->r[8] = c->r[25] + 0x70;
    c->r[14] = *W(v);
    *W(ctx + 8) = c->r[7];
    c->r[24] = c->r[10] + 0xC;
    c->r[13] = c->r[14] >> 8;
    c->r[11] = c->r[12] | c->r[13];
    *W(c->r[10] + 4) = c->r[11];
    c->r[12] = c->r[8] << 24;
    c->r[15] = c->r[25] + 0x71;
    c->r[14] = *W(v + 4);
    *W(ctx + 8) = c->r[24];
    c->r[8] = c->r[15] << 24;
    c->r[13] = c->r[14] >> 8;
    c->r[11] = c->r[12] | c->r[13];
    *W(c->r[10] + 8) = c->r[11];
    c->r[2] = c->r[10] + 0x10;
    c->r[7] = *W(v + 8);
    *W(ctx + 8) = c->r[2];
    c->r[5] = c->r[7] >> 8;
    ARG(0) = c->r[8] | c->r[5];
    *W(c->r[10] + 12) = ARG(0);
}

/* (ctx, colour; f12 near, f13 far): the fog: GE 0xCF the colour, 0xCD the far end and 0xCE
 * the scale 1 / (far - near) (the 0x08A02DD0 one, 0 for an empty range). */
SFA_FUNC(089E9AB4, list_fog) {
    FSET(c, 1, FS(c, 13) - FS(c, 12));
    c->f[0] = 0;
    uint32_t ctx = ARG(0);
    c->r[7] = ctx;
    c->fcc = FCMP(FS(c, 0), FS(c, 1), 12);
    c->r[3] = c->r[5];
    int scale = c->fcc;
    if (!scale) { c->fcc = FCMP(FS(c, 1), FS(c, 0), 12); scale = c->fcc; }
    if (scale) {
        ARG(0) = 0x08A00000u;
        c->f[2] = *W(0x08A02DD0u);
        FSET(c, 0, FS(c, 2) / FS(c, 1));
    }
    uint32_t p = *W(ctx + 8);
    c->r[14] = p;
    c->r[8] = c->f[13];
    c->r[6] = c->f[0];
    ARG(0) = 0xFF0000;
    c->r[25] = 0x00FFFFFFu;
    c->r[12] = c->r[8] >> 8;
    c->r[15] = c->r[3] & c->r[25];
    c->r[8] = p + 4;
    c->r[24] = 0xCF000000u;
    c->r[11] = c->r[6] >> 8;
    c->r[13] = 0xCD000000u;
    c->r[2] = 0xCE000000u;
    c->r[5] = c->r[15] | c->r[24];
    c->r[10] = c->r[12] | c->r[13];
    c->r[9] = c->r[11] | c->r[2];
    c->r[3] = c->r[8] + 8;
    *W(p) = c->r[5];
    *W(ctx + 8) = c->r[3];
    *W(c->r[8]) = c->r[10];
    *W(c->r[8] + 4) = c->r[9];
}

/* Two light colour words (GE base + 3 * light, base + 1) with the colour's low 24 bits. */
static void light_colour_pair(Cpu *c, uint32_t base) {
    uint32_t ctx = c->r[8], n = c->r[5];
    uint32_t p = *W(ctx + 8);
    c->r[13] = p;
    ARG(0) = n << 1;
    c->r[15] = ARG(0) + n;
    c->r[3] = 0xFF0000;
    c->r[24] = c->r[15] + base;
    c->r[25] = 0x00FFFFFFu;
    c->r[5] = c->r[15] + base + 1;
    c->r[12] = c->r[7] & c->r[25];
    c->r[9] = p + 4;
    c->r[7] = c->r[24] << 24;
    c->r[11] = c->r[5] << 24;
    c->r[14] = c->r[7] | c->r[12];
    c->r[6] = c->r[11] | c->r[12];
    c->r[10] = c->r[9] + 4;
    *W(p) = c->r[14];
    *W(ctx + 8) = c->r[10];
    *W(c->r[9]) = c->r[6];
}
/* (ctx, light, kind, colour): a light's colours by kind (the 0x08A02540 jump table, 0..6):
 * one of the ambient / diffuse / specular words (0x8F / 0x90 / 0x91 + 3 * light, written by
 * 0x089EA37C), or the ambient + diffuse or diffuse + specular pair. */
SFA_FUNC(089EA344, list_light_colour) {
    uint32_t kind = c->r[6];
    c->r[3] = kind < 7;
    c->r[8] = ARG(0);
    if (c->r[3] == 0) return;
    c->r[9] = kind << 2;
    c->r[6] = 0x08A00000u;
    c->r[2] = 0x08A02540u;
    ARG(0) = c->r[9] + c->r[2];
    c->r[3] = *W(ARG(0));
    uint32_t n = c->r[5];
    switch (c->r[3]) {
    case 0x089EA36Cu:
        c->r[11] = n << 1; c->r[10] = c->r[11] + n;
        c->r[3] = 0xFF0000; c->r[2] = c->r[10] + 0x8F;
        f_089EA37C(c);
        return;
    case 0x089EA3A0u:
        c->r[13] = n << 1; c->r[12] = c->r[13] + n;
        c->r[3] = 0xFF0000; c->r[2] = c->r[12] + 0x90;
        f_089EA37C(c);
        return;
    case 0x089EA3B4u: light_colour_pair(c, 0x8F); return;
    case 0x089EA3FCu:
        c->r[3] = n << 1; ARG(0) = c->r[3] + n;
        c->r[2] = ARG(0) + 0x91; c->r[3] = 0xFF0000;
        f_089EA37C(c);
        return;
    case 0x089EA410u: return;
    case 0x089EA418u: light_colour_pair(c, 0x90); return;
    default: rt_bad_jump(c, c->r[3], 0x089EA364u); return;
    }
}
