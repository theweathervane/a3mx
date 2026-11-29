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

/* The display-list context pointer at 0x08E69348 (+4 the list start, +8 the write position). */
#define LIST_CTX 0x08E69348u

/* The context's write position, and its advance past n words. */
static uint32_t list_pos(void) { return *W(*W(LIST_CTX) + 8); }
static void list_advance(uint32_t to) { *W(*W(LIST_CTX) + 8) = to; }

/* The base (0x10, the address's top nibble) and jump (0x08, its low 24 bits) pair at p for the
 * address to. */
static void list_jump_at(uint32_t p, uint32_t to) {
    *W(p) = ((to >> 24) & 0xF) << 16 | 0x10000000u;
    *W(p + 4) = (to & 0xFFFFFF) | 0x08000000u;
}

/* One word cmd << 24 | (v & 0xFFFFFF) appended. */
static void list_cmd(uint32_t cmd, uint32_t v) {
    uint32_t p = list_pos();
    *W(p) = cmd << 24 | (v & 0xFFFFFF);
    list_advance(p + 4);
    (void)0;
}

/* (size): size bytes (rounded up to words) reserved in the list behind a jump over them; their
 * address returned. */
SFA_FUNC(089E78B0, list_memory) {
    uint32_t p = list_pos();
    uint32_t to = p + ((ARG(0) + 3) >> 2 << 2) + 8;
    list_jump_at(p, to);
    list_advance(to);
    c->r[3] = p + 4;
    c->r[2] = p + 8;
}

/* (align, size): size bytes reserved at the next align boundary behind a jump at the old
 * position; their address returned. */
SFA_FUNC(089E7910, list_memory_aligned) {
    uint32_t p = list_pos();
    uint32_t at = ((p - 1) | (ARG(0) - 1)) + 1;
    uint32_t to = at + ((ARG(1) + 3) >> 2 << 2);
    list_advance(to);
    list_jump_at(p, to);
    c->r[3] = to >> 24;
    c->r[2] = at;
}

/* (to): a jump to `to` appended; the position after it returned. */
SFA_FUNC(089E7A94, list_jump) {
    uint32_t p = list_pos();
    list_jump_at(p, ARG(0));
    list_advance(p + 8);
    c->r[3] = p + 4;
    c->r[2] = p + 8;
}

/* (format, address, width): the draw buffer commands 0xD2 format, 0x9C the address's low 24 bits
 * and 0x9D its top nibble << 16 | width. */
SFA_FUNC(089E7D7C, list_draw_buffer) {
    uint32_t p = list_pos();
    *W(p) = ARG(0) | 0xD2000000u;
    list_advance(p + 12);
    *W(p + 4) = (ARG(1) & 0xFFFFFF) | 0x9C000000u;
    *W(p + 8) = (((ARG(1) >> 24) & 0xF) << 16 | ARG(2)) | 0x9D000000u;
    c->r[3] = p + 12;
    c->r[2] = 0x9D000000u;
}

/* (v): the 0x5C (low 24 bits) and 0x5D (top byte) pair. */
SFA_FUNC(089E84A0, list_cmd_5c_5d) {
    uint32_t p = list_pos();
    *W(p) = (ARG(0) & 0xFFFFFF) | 0x5C000000u;
    c->r[2] = p + 8;
    list_advance(p + 8);
    *W(p + 4) = (ARG(0) >> 24) | 0x5D000000u;
    c->r[3] = ARG(0) >> 24;
}

/* (colour): the ambient colour 0x55 (rgb) and its alpha 0x58. */
SFA_FUNC(089E853C, list_ambient_colour) {
    uint32_t p = list_pos();
    *W(p) = (ARG(0) & 0xFFFFFF) | 0x55000000u;
    c->r[2] = p + 8;
    list_advance(p + 8);
    *W(p + 4) = (ARG(0) >> 24) | 0x58000000u;
    c->r[3] = ARG(0) >> 24;
}

/* (colour): the texture environment colour 0xCA. */
SFA_FUNC(089E87E8, list_tex_env_colour) {
    uint32_t p = list_pos();
    c->r[3] = (ARG(0) & 0xFFFFFF) | 0xCA000000u;
    list_cmd(0xCA, ARG(0));
    c->r[2] = p + 4;
}

/* (mode): the texture mapping mode (mode & 3, kept at the context's +108) with the context's
 * +112 projection bits, command 0xC0. */
SFA_FUNC(089E88BC, list_tex_map_mode) {
    uint32_t ctx = *W(LIST_CTX), p = *W(ctx + 8);
    uint32_t mode = ARG(0) & 3;
    *W(ctx + 108) = mode;
    *W(ctx + 8) = p + 4;
    *W(p) = (mode << 8 | *W(ctx + 112)) | 0xC0000000u;
    c->r[3] = mode << 8;
    c->r[2] = p + 4;
}

/* (func, ref, mask): the colour test 0xD8 func, 0xD9 ref and 0xDA mask. */
SFA_FUNC(089E8AA8, list_colour_func) {
    uint32_t p = list_pos();
    *W(p) = ARG(0) | 0xD8000000u;
    list_advance(p + 12);
    *W(p + 4) = (ARG(1) & 0xFFFFFF) | 0xD9000000u;
    *W(p + 8) = (ARG(2) & 0xFFFFFF) | 0xDA000000u;
    c->r[3] = p + 12;
    c->r[2] = 0xDA000000u;
}

/* (mask): the pixel mask 0xE8 (rgb) and 0xE9 (alpha). */
SFA_FUNC(089E8B7C, list_pixel_mask) {
    uint32_t p = list_pos();
    *W(p) = (ARG(0) & 0xFFFFFF) | 0xE8000000u;
    c->r[2] = p + 8;
    list_advance(p + 8);
    *W(p + 4) = (ARG(0) >> 24) | 0xE9000000u;
    c->r[3] = ARG(0) >> 24;
}

/* (func, ref, mask): the stencil test 0xDC func | ref << 8 | mask << 16. */
SFA_FUNC(089E8BFC, list_stencil_func) {
    uint32_t p = list_pos();
    c->r[3] = (ARG(2) << 16 | ARG(1) << 8 | ARG(0)) | 0xDC000000u;
    *W(p) = c->r[3];
    list_advance(p + 4);
    c->r[2] = p + 4;
}

/* (fail, zfail, zpass): the stencil op 0xDD fail | zfail << 8 | zpass << 16. */
SFA_FUNC(089E8C58, list_stencil_op) {
    uint32_t p = list_pos();
    c->r[3] = (ARG(2) << 16 | ARG(1) << 8 | ARG(0)) | 0xDD000000u;
    *W(p) = c->r[3];
    list_advance(p + 4);
    c->r[2] = p + 4;
}

/* One bone word: 0x2B with the float at a's top 24 bits (the original's unaligned load). */
static uint32_t bone_word(uint32_t a) {
    uint32_t at = a + 1;
    unsigned s = (at & 3) * 8;
    return (0x2B000000u & ~(0xFFFFFFFFu >> s)) | (*W(at & ~3u) >> s);
}

/* (index, m): bone matrix index (the 0x2A offset index * 12) from the 4x4 m's three columns of
 * each row, behind a 0xFF000000 word. */
SFA_FUNC(089E8CEC, list_bone_matrix) {
    uint32_t ctx = *W(LIST_CTX), p = *W(ctx + 8), m = ARG(1);
    *W(p) = 0xFF000000u;
    *W(p + 4) = (ARG(0) * 12) | 0x2A000000u;
    for (int row = 0; row < 4; row++) {
        uint32_t w[3];
        for (int k = 0; k < 3; k++) w[k] = bone_word(m + 16 * row + 4 * k);
        for (int k = 0; k < 3; k++) *W(p + 8 + 12 * row + 4 * k) = w[k];
    }
    *W(ctx + 8) = p + 0x38;
    c->r[2] = 0x08E70000u;
    c->r[3] = 0xFF000000u;
}

/* (ctx, mode, ambient, diffuse, specular in t0): the material 0x54 mode, diffuse 0x56, ambient
 * 0x55 / 0x58 alpha and specular 0x57. */
SFA_FUNC(089EA17C, list_material) {
    uint32_t p = *W(ARG(0) + 8);
    *W(p) = (ARG(1) & 0xFFFFFF) | 0x54000000u;
    *W(ARG(0) + 8) = p + 0x14;
    *W(p + 4) = (ARG(3) & 0xFFFFFF) | 0x56000000u;
    *W(p + 8) = (ARG(2) & 0xFFFFFF) | 0x55000000u;
    *W(p + 12) = (ARG(2) >> 24) | 0x58000000u;
    *W(p + 16) = (c->r[8] & 0xFFFFFF) | 0x57000000u;
    c->r[3] = p + 0x14;
    c->r[2] = 0x57000000u;
}

/* Tail of the channel release: the channel v1's state cleared (+8 a0), 0 returned, s0..s3 and
 * ra restored and the 0x20 frame popped. */
SFA_FUNC(089EAD70, channel_release_clear) {
    static const uint8_t zero[] = { 32, 28, 48, 52, 40, 44, 36, 16, 20 };
    uint32_t ch = c->r[3];
    *W(ch + 8) = ARG(0);
    for (unsigned k = 0; k < sizeof zero; k++) *W(ch + zero[k]) = 0;
    c->r[3] = 0;
    c->r[31] = *W(c->r[29] + 16);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 4 * k);
    c->r[2] = 0;
    c->r[29] += 0x20;
}

/* Tail of a pitch step: the 16-bit pitch ((t2 + t1 * 12 + t4 - 0x90) + (t3 + a1 + 1) / 128) << 8
 * plus the fine part ((t3 + a1 + 1) & 0x7E). */
SFA_FUNC(089EEDEC, pitch_from_note) {
    uint32_t fine = (c->r[11] + ARG(1) + 1) & 0xFFFF;
    uint32_t note = (c->r[10] + c->r[9] * 12 + c->r[12] - 0x90) & 0xFFFF;
    c->r[3] = note;
    c->r[2] = ((((note + (fine >> 7)) & 0xFFFF) << 8) + (fine & 0x7E)) & 0xFFFF;
}
