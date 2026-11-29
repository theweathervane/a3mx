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
void f_089E9ED0(Cpu *c);

/* A GE matrix data word: the command in the top byte over the float's high 24 bits, read the
 * way the original's LWR at (float + 1) reads it. */
static uint32_t ge_float24(uint32_t cmd, uint32_t a) {
    uint32_t s = (a & 3) * 8, w = *W(a & ~3u);
    return (cmd & ~(0xFFFFFFFFu >> s)) | (w >> s);
}
/* (ctx, kind, m): a matrix into the display list (the list end +8): kind 0 the projection
 * (0x3E, then 16 0x3F words from the 4x4 m), 1 the view (0x3C / 0x3D), 2 the world (0x3A /
 * 0x3B) and 3 the texture matrix (0x40 / 0x41), these from the 4x3 rows of m (16 bytes
 * apart). The new end goes back by 0x089E9ED0; another kind does nothing. */
SFA_FUNC(089E9E08, list_matrix_upload) {
    int32_t kind = (int32_t)c->r[5];
    uint32_t m = c->r[6];
    uint32_t start, data;
    int cols;
    c->r[3] = 1;
    c->r[3] = kind < 2;
    if (kind == 1) { start = 0x3C000000u; data = 0x3D000000u; cols = 3; }
    else {
        c->r[7] = 2;
        if (kind < 2) {
            if (kind != 0) return;
            start = 0x3E000000u; data = 0x3F000000u; cols = 4;
        } else {
            c->r[8] = 3;
            if (kind == 2) { start = 0x3A000000u; data = 0x3B000000u; cols = 3; }
            else if (kind == 3) { start = 0x40000000u; data = 0x41000000u; cols = 3; }
            else return;
        }
    }
    uint32_t p = *W(ARG(0) + 8);
    c->r[8] = start;
    *W(p) = start;
    uint32_t o = p + 4;
    for (uint32_t row = 0; row < 4; row++)
        for (int k = 0; k < cols; k++) {
            uint32_t v = ge_float24(data, m + 16 * row + 4 * (uint32_t)k + 1);
            c->r[8 + k] = v;
            *W(o) = v;
            o += 4;
        }
    c->r[2] = o;
    f_089E9ED0(c);
}
