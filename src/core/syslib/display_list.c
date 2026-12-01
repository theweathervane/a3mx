/* The graphics library's display list: the commands it adds to the list being written, the video
 * memory's address, the display's size, the frame's pools and buffers turned over.
 *
 * LIST points at the list being written: +8 the next place, +96 - +104 what the last 0xC9 command
 * said. A command is a word: its number in the top byte, its value below.
 *
 * Some of these are the ends of longer routines, entered part-way with what the first part left in
 * the registers; those stay close to the PSP code.
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
#include "../guest_mem.h"

#define LIST           0x08E69348u   /* u32: the list being written */
#define VRAM_ADDR      0x08E71C44u
#define BUFFER_TURN    0x08E69C38u   /* u32: which buffer is drawn to */

void hle_sceGeEdramGetAddr(Cpu *c);
void f_089E7B1C(Cpu *c); void f_089EAB00(Cpu *c); void f_089EAB30(Cpu *c); void f_089EA538(Cpu *c);
void f_089EA5E8(Cpu *c);

/* A command put on the list at `list`. */
static void list_put_on(gaddr list, uint32_t word) {
    gaddr at = *W(list + 8);
    *W(at) = word;
    *W(list + 8) = at + 4;
}

/* Two or three commands put on the list at `list`, the list's next place moved past them before the
   second is written, as the PSP code does. */
static void list_put_more(gaddr list, uint32_t first, uint32_t second, int three, uint32_t third) {
    gaddr at = *W(list + 8);
    *W(at) = first;
    *W(list + 8) = at + (three ? 12 : 8);
    *W(at + 4) = second;
    if (three) *W(at + 8) = third;
}

/* A command put on the list being written. */
static void list_put(uint32_t word) { list_put_on(*W(LIST), word); }

/* (a, b): command 0x36 with b above a. */
SFA_FUNC(089E7774, list_cmd_36) { list_put(0x36000000u | (ARG(1) << 8) | ARG(0)); }

/* (a): command 0x53 with the low three bits of a. */
SFA_FUNC(089E77A0, list_cmd_53) { list_put(0x53000000u | (ARG(0) & 7)); }

/* (a, b): command 0xC6 with b above a. */
SFA_FUNC(089E877C, list_cmd_c6) { list_put(0xC6000000u | (ARG(1) << 8) | ARG(0)); }

/* (a, b): command 0xC7 with b above a. */
SFA_FUNC(089E8818, list_cmd_c7) { list_put(0xC7000000u | (ARG(1) << 8) | ARG(0)); }

/* (a, b): commands 0x4C with sixteen times a and 0x4D with sixteen times b. */
SFA_FUNC(089E843C, list_cmd_4c_4d) {
    list_put_more(*W(LIST), 0x4C000000u | (ARG(0) << 4), 0x4D000000u | (ARG(1) << 4), 0, 0);
}

/* (a, b): command 0xC9 with a, b above it and the list's +96 above that; a and b kept at +100 and
   +104. */
SFA_FUNC(089E87A8, list_cmd_c9) {
    gaddr l = *W(LIST), at = *W(l + 8);
    uint32_t word = 0xC9000000u | (*W(l + 96) << 16) | (ARG(1) << 8) | ARG(0);
    *W(l + 104) = ARG(1);
    *W(l + 100) = ARG(0);
    *W(l + 8) = at + 4;
    *W(at) = word;
}

/* (a, b, d, e): command 0xC5 with a, four times b, d and e. */
SFA_FUNC(089E89EC, list_cmd_c5) { list_put(0xC5000000u | (ARG(3) << 16) | (ARG(2) << 8) | (ARG(1) << 2) | ARG(0)); }

/* (a, b, d): command 0xDB with a and the bytes b and d. */
SFA_FUNC(089E8AF8, list_cmd_db) { list_put(0xDB000000u | ((ARG(2) & 0xFF) << 16) | ((ARG(1) & 0xFF) << 8) | ARG(0)); }

/* (list, b, d, e, f): three commands on the list given: 0xC2 with d, e and f, 0xC3 with b, and 0xCB. */
SFA_FUNC(089EA460, list_cmd_c2_c3_cb) {
    gaddr list = ARG(0);
    list_put_more(list, 0xC2000000u | (ARG(2) << 16) | (ARG(3) << 8) | c->r[8], 0xC3000000u | ARG(1), 1, 0xCB000000u);
}

/* (list, on): command 0x50 with 1 or 0 on the list given; the routine's end (0x089EA538) puts it. */
SFA_FUNC(089EA524, list_cmd_50) {
    c->r[3] = ARG(1) == 0 ? 0x50000000u : 0x50000001u;
    c->r[2] = *W(ARG(0) + 8);
    f_089EA538(c);
}

/* The end of a routine that puts three commands past the place in r5 on the list in r8: 0xD5 with
   r4, 0x15, and 0x16 with r4. */
SFA_FUNC(089E9C8C, tail_list_d5_15_16) {
    gaddr at = c->r[5] + 4;
    *W(c->r[8] + 8) = at + 0xC;
    *W(at) = c->r[4] | 0xD5000000u;
    *W(at + 4) = 0x15000000u;
    *W(at + 8) = c->r[4] | 0x16000000u;
}

/* The video memory's address kept, and the buffer turn cleared. */
SFA_FUNC(089EAAD4, edram_address_fetch) {
    hle_sceGeEdramGetAddr(c);
    *W(VRAM_ADDR) = c->r[2];
    *W(BUFFER_TURN) = 0;
}

/* The end of a 0x10 frame with its return address at its start. */
SFA_FUNC(089E7B18, tail_e7b18) {
    c->r[31] = *W(c->r[29]);
    f_089E7B1C(c);
}

/* The end of a routine that swaps the buffers: the buffer turn turned over (0x089EAB00), the record
   in s0 gives its +36, +44 and +40 to 0x089EAB30, and its +44 is returned from a 0x10 frame that kept
   s0. */
SFA_FUNC(089E7C88, tail_buffers_swap) {
    f_089EAB00(c);
    gaddr rec = c->r[16];
    ARG(0) = *W(rec + 36); ARG(1) = *W(rec + 44); ARG(2) = *W(rec + 40);
    f_089EAB30(c);
    c->r[2] = *W(rec + 44);
    c->r[31] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (a, record): the record's routine (+4), when it has one, runs with the low sixteen bits of a; the
   routine's end (0x089EA5E8) closes the 0x10 frame. */
SFA_FUNC(089EA5D0, record_routine_run) {
    uint32_t fn = *W(ARG(1) + 4);
    c->r[2] = fn;
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    ARG(0) = ARG(0) & 0xFFFF;
    if (fn != 0) rt_call_indirect(c, fn);
    c->r[31] = *W(c->r[29]);
    f_089EA5E8(c);
}

/* ---- the list in use, the display's size, the frame's pools ---- */

#define GE             0x08E69300u   /* the drawing state: +12, +24 the list's handle, +36 the format,
                                        +52 / +56, +60 / +64 the size, +72 the list (LIST), from +76
                                        five lists of 252 bytes */
#define FRAME_POOL_TURN 0x08E65C64u  /* u8 */
#define FRAME_POOL_USED_A 0x08E65C40u
#define FRAME_POOL_USED_B 0x08E65C44u
#define FRAME_POOL     0x08E65C48u   /* u32: the frame's 0x18000 bytes */
#define FRAME_POOLS    0x08D65C40u

void f_089E49F0(Cpu *c); void f_089E732C(Cpu *c); void f_089E8EE8(Cpu *c); void f_089EA70C(Cpu *c);
void f_089EA1E8(Cpu *c); void f_089E9A30(Cpu *c); void f_089EA4A4(Cpu *c); void f_089EA740(Cpu *c);
void hle_sceGeListUpdateStallAddr(Cpu *c);

/* (a, b, d, e, f): `fn` with the list in use put first. */
static void with_list(Cpu *c, GuestFunc fn) {
    uint32_t a = ARG(0), b = ARG(1), d = ARG(2), e = ARG(3), f = c->r[8];
    ARG(0) = *W(LIST); ARG(1) = a; ARG(2) = b; ARG(3) = d; c->r[8] = e; c->r[9] = f;
    fn(c);
}

/* (v): 0x089E49F0 with v. */
SFA_FUNC(089E0BD8, word_8ad7ce0_set_framed) { f_089E49F0(c); }

/* (w, h, offset, width): the display's mode with the drawing state's format; the five lists then take
   the format and the size. */
SFA_FUNC(089E7BD8, display_size_set) {
    uint32_t w = ARG(0), h = ARG(1), offset = ARG(2), width = ARG(3);
    ARG(0) = *W(GE + 36); ARG(1) = w; ARG(2) = h; ARG(3) = offset; c->r[8] = width; f_089E732C(c);
    for (gaddr e = GE + 0x4C; e < GE + 0x4C + 5 * 0xFC; e += 0xFC) {
        *W(e + 24) = *W(GE + 36);
        *W(e + 28) = *W(GE + 60);
        *W(e + 32) = *W(GE + 64);
    }
}

/* (kind, type, count, indices, vertices): a primitive on the list in use, and the hardware told how
   far the list has got. */
SFA_FUNC(089E8010, list_primitive_here) { with_list(c, f_089E8EE8); f_089EA70C(c); }

/* (colour): the colour in all its places on the list in use. */
SFA_FUNC(089E8510, list_colour_all) {
    uint32_t colour = ARG(0);
    ARG(0) = *W(LIST); ARG(1) = 7; ARG(2) = colour; f_089EA1E8(c);
}

/* (level, w, h, width, address): a texture's level on the list in use. */
SFA_FUNC(089E8914, list_texture_level_here) { with_list(c, f_089E9A30); }

/* (x, y, w, h): the scissor on the list in use. */
SFA_FUNC(089E8BC0, list_scissor_here) {
    uint32_t x = ARG(0), y = ARG(1), w = ARG(2), h = ARG(3);
    ARG(0) = *W(LIST); ARG(1) = x; ARG(2) = y; ARG(3) = w; c->r[8] = h; f_089EA4A4(c);
}

/* (a, b): commands 0x9E with the low 24 bits of a and 0x9F with b and a's next four bits; both kept
   at the drawing state's +52 / +56. */
SFA_FUNC(089E7DD8, list_cmd_9e_9f) {
    uint32_t a = ARG(0), b = ARG(1);
    gaddr l = *W(GE + 72);
    list_put_more(l, 0x9E000000u | (a & 0x00FFFFFFu), 0x9F000000u | (((a >> 24) & 0xF) << 16) | b, 0, 0);
    *W(GE + 56) = b;
    *W(GE + 52) = a;
}

/* (a, b, d): commands 0xC0 with a's two low bits under the list's +108, and 0xC1 with b under d; the
   two bits kept at the list's +112. */
SFA_FUNC(089E886C, list_cmd_c0_c1) {
    gaddr l = *W(LIST);
    uint32_t bits = ARG(0) & 3;
    uint32_t first = 0xC0000000u | (*W(l + 108) << 8) | bits, second = 0xC1000000u | (ARG(2) << 8) | ARG(1);
    *W(l + 112) = bits;
    gaddr at = *W(l + 8);
    *W(l + 8) = at + 8;
    *W(at) = first;
    *W(at + 4) = second;
}

/* (a, b): commands 0xB0 and 0xB1 with the address b in two parts, and 0xC4 with a. */
SFA_FUNC(089E8A28, list_cmd_b0_b1_c4) {
    uint32_t a = ARG(0), b = ARG(1);
    gaddr l = *W(LIST);
    gaddr at = *W(l + 8);
    *W(at) = 0xB0000000u | (b & 0x00FFFFFFu);
    *W(l + 8) = at + 12;
    *W(at + 4) = 0xB1000000u | (((b >> 24) & 0xF) << 16);
    *W(at + 8) = 0xC4000000u | a;
}

/* The hardware told how far the list has got (its +8, for the handle at the state's +24), unless the
   state's +12 or the list's +116 is set. Gives 0 or the error; the routine's end closes the frame. */
SFA_FUNC(089EA70C, list_stall_update) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[2] = *W(GE + 12);
    c->r[3] = 0;
    if (c->r[2] == 0) {
        gaddr list = *W(GE + 72);
        if (*W(list + 116) == 0) {
            ARG(0) = *W(GE + 24); ARG(1) = *W(list + 8); hle_sceGeListUpdateStallAddr(c);
            c->r[3] = (int32_t)c->r[2] >= 0 ? 0 : c->r[2];
        }
    }
    c->r[31] = *W(c->r[29]);
    f_089EA740(c);
}

/* The frame's pools turn over: the turn flips, the used counts are cleared and the frame's pool is
   the new turn's 0x18000 bytes. */
SFA_FUNC(089E4544, frame_pools_flip) {
    *B(FRAME_POOL_TURN) = (uint8_t)(*B(FRAME_POOL_TURN) ^ 1);
    *W(FRAME_POOL_USED_B) = 0;
    *H(FRAME_POOL_USED_A) = 0;
    *W(FRAME_POOL) = FRAME_POOLS + (uint32_t)*B(FRAME_POOL_TURN) * 0x18000;
}

/* ---- a texture's level, the scissor, and two more on the list in use ---- */

#define CLEAR_WORD     0x08AD7CE0u

void f_089EA524(Cpu *c); void f_089EA460(Cpu *c);

/* (v): CLEAR_WORD. */
SFA_FUNC(089E49F0, word_8ad7ce0_set) { *W(CLEAR_WORD) = ARG(0); }

/* (on): command 0x50 on the list in use. */
SFA_FUNC(089E85E4, list_cmd_50_here) { ARG(1) = ARG(0); ARG(0) = *W(LIST); f_089EA524(c); }

/* (a, b, d, e): the three texture commands (0xC2, 0xC3, 0xCB) on the list in use. */
SFA_FUNC(089E8740, list_cmd_c2_c3_cb_here) {
    uint32_t a = ARG(0), b = ARG(1), d = ARG(2), e = ARG(3);
    ARG(0) = *W(LIST); ARG(1) = a; ARG(2) = b; ARG(3) = d; c->r[8] = e; f_089EA460(c);
}

/* (list, level, w, h, width, address): a texture's level: its address in two commands (0xA0 and 0xA8
   past the level, the second with the buffer's width), its size as two powers of two (0xB8 past the
   level), and 0xCB. */
SFA_FUNC(089E9A30, list_texture_level) {
    gaddr list = ARG(0), at = *W(list + 8);
    uint32_t level = ARG(1), w = ARG(2), h = ARG(3), width = c->r[8], addr = c->r[9];
    *W(at) = ((level + 0xA0) << 24) | (addr & 0x00FFFFFFu);
    *W(list + 8) = at + 16;
    *W(at + 4) = ((level + 0xA8) << 24) | (((addr >> 24) & 0xF) << 16) | width;
    *W(at + 8) = ((level + 0xB8) << 24) | ((0x1F - CLZ(h)) << 8) | (0x1F - CLZ(w));
    *W(at + 12) = 0xCB000000u;
}

/* (list, x, y, w, h): the scissor kept at the list's +40 - +52; while the list's +36 is set the commands
   0xD4, 0xD5, 0x15 and 0x16 put it on the list. */
SFA_FUNC(089EA4A4, list_scissor) {
    gaddr list = ARG(0);
    uint32_t x = ARG(1), y = ARG(2), w = ARG(3), h = c->r[8];
    uint32_t right = x + w - 1, bottom = y + h - 1, far = (bottom << 10) | right, on = *W(list + 36);
    *W(list + 40) = x;
    *W(list + 44) = y;
    *W(list + 48) = right;
    *W(list + 52) = bottom;
    if (on == 0) return;
    gaddr at = *W(list + 8);
    *W(at) = 0xD4000000u | (y << 10) | x;
    *W(list + 8) = at + 16;
    *W(at + 4) = 0xD5000000u | far;
    *W(at + 8) = 0x15000000u;
    *W(at + 12) = 0x16000000u | far;
}

/* ---- the first list's set-up ---- */

void f_089E6DAC(Cpu *c); void f_089E75A4(Cpu *c); void f_089E7774(Cpu *c); void f_089E77A0(Cpu *c);
void f_089E77C8(Cpu *c); void f_089E77F4(Cpu *c);

/* One more end of the routine that begins a list (the drawing state's page in s4): the first list ever
   (the state's +4 clear) also sets the dither matrix at 0x08A02480, commands 0x36 (16, 16) and 0x53
   (7), and the three float commands with the constant at 0x08A02DC8, and marks the state. The list's
   own beginning follows. */
SFA_FUNC(089E6D9C, tail_list_begin_first) {
    c->r[16] = c->r[20] + 0xFFFF9300u;
    gaddr st = c->r[16];
    c->r[20] = *W(st + 4);
    c->r[2] = 0x08A00000u;
    if (c->r[20] == 0) {
        ARG(0) = 0x08A02480u; f_089E75A4(c);
        ARG(0) = 0x10; ARG(1) = 0x10; f_089E7774(c);
        ARG(0) = 7; f_089E77A0(c);
        ARG(1) = 0x08A00000u;
        c->f[20] = *W(0x08A02DC8u);
        c->f[12] = c->f[20];
        f_089E77C8(c);
        c->f[12] = c->f[20];
        c->f[13] = c->f[20];
        f_089E77F4(c);
        ARG(2) = 1;
        *W(st + 4) = 1;
    }
    f_089E6DAC(c);
}

/* ---- the drawing states, the viewport, command 0xC8, and a list's beginning ---- */

void f_089E9BFC(Cpu *c);   /* (list, state, on) */
void f_089E97F0(Cpu *c); void f_089E99E0(Cpu *c); void f_089E6E40(Cpu *c);

/* (state): the drawing state switched on, and its bit set at the drawing state's +68. */
SFA_FUNC(089E7E34, draw_state_enable) {
    uint32_t state = ARG(0);
    ARG(0) = *W(GE + 72); ARG(1) = state; ARG(2) = 1; f_089E9BFC(c);
    *W(GE + 68) |= 1u << (state & 31);
}

/* (state): the drawing state switched off, and its bit cleared. */
SFA_FUNC(089E7E8C, draw_state_disable) {
    uint32_t state = ARG(0);
    ARG(0) = *W(GE + 72); ARG(1) = state; ARG(2) = 0; f_089E9BFC(c);
    *W(GE + 68) &= ~(1u << (state & 31));
}

/* (cx, cy, w, h): the viewport on the list in use. */
SFA_FUNC(089E8384, list_viewport_here) {
    uint32_t a = ARG(0), b = ARG(1), d = ARG(2), e = ARG(3);
    ARG(0) = *W(LIST); ARG(1) = a; ARG(2) = b; ARG(3) = d; c->r[8] = e; f_089E97F0(c);
}

/* (a; f12): command 0xC8 on the list in use. */
SFA_FUNC(089E8844, list_cmd_c8_here) { ARG(1) = ARG(0); ARG(0) = *W(LIST); f_089E99E0(c); }

/* The end of a routine that begins a list (the drawing state in s0): unless the list is a called one
   (+12) or no buffer is chosen (+40), the list takes the state's format and size and begins with the
   buffer's three commands (0xD2, 0x9C, 0x9D). The frame's end returns 0. */
SFA_FUNC(089E6DAC, tail_list_begin) {
    gaddr st = c->r[16];
    ARG(0) = *W(st + 12);
    c->r[3] = 0;
    if (ARG(0) == 0) {
        ARG(3) = *W(st + 40);
        if (ARG(3) != 0) {
            gaddr list = *W(st + 72);
            c->r[11] = list;
            *W(list + 24) = *W(st + 36);
            *W(list + 28) = *W(st + 60);
            *W(list + 32) = *W(st + 64);
            uint32_t addr = *W(st + 44), width = *W(st + 40);
            gaddr p = *W(list + 8);
            *W(p) = *W(st + 36) | 0xD2000000u;
            *W(list + 8) = p + 12;
            *W(p + 4) = (addr & 0x00FFFFFFu) | 0x9C000000u;
            *W(p + 8) = (((addr >> 24) & 0xF) << 16) | width | 0x9D000000u;
            c->r[3] = 0;
        }
    }
    f_089E6E40(c);
}

/* ---- the list finished, the display's buffer, and the blend ---- */

void f_089E7064(Cpu *c); void hle_sceKernelCpuSuspendIntr(Cpu *c); void hle_sceDisplaySetFrameBuf(Cpu *c);

/* The end of a routine that finishes a drawing list: how long it got is kept in s1, and with
   interrupts off the list (number at the state's +12, 252 bytes each from +76) hands over to the
   one it names at +324, or to none. */
SFA_FUNC(089E7008, tail_list_finish) {
    c->r[16] = c->r[16] + 0xFFFF9300u;
    gaddr st = c->r[16];
    c->r[14] = *W(st + 72);
    ARG(0) = *W(c->r[14] + 8);
    c->r[13] = *W(c->r[14] + 4);
    c->r[17] = ARG(0) - c->r[13];
    hle_sceKernelCpuSuspendIntr(c);
    c->r[12] = *W(st + 12);
    c->r[10] = 0xFFFFFFFFu;
    ARG(0) = c->r[2];
    c->r[7] = c->r[12] << 6;
    c->r[11] = c->r[7] - c->r[12];
    c->r[3] = c->r[11] << 2;
    c->r[9] = c->r[3] + st;
    ARG(1) = *W(c->r[9] + 324);
    *W(c->r[9] + 324) = 0xFFFFFFFFu;
    *W(st + 12) = ARG(1);
    if ((int32_t)ARG(1) < 0) *W(st + 72) = 0;
    else {
        c->r[8] = ARG(1) << 6;
        c->r[6] = c->r[8] - ARG(1);
        c->r[24] = c->r[6] << 2;
        c->r[25] = st + 0x4C;
        c->r[15] = c->r[24] + c->r[25];
        *W(st + 72) = c->r[15];
    }
    f_089E7064(c);
}

/* (on): the screen's buffer shown (the drawing state's +20 and +48 together, its width and format from
   +40 and +36) or, for 0, none. The state's +8 keeps the setting; the old one is given. */
SFA_FUNC(089E7B6C, display_buffer_set) {
    uint32_t on = ARG(0);
    if (on != 0) { ARG(0) = *W(GE + 20) + *W(GE + 48); ARG(1) = *W(GE + 40); ARG(2) = *W(GE + 36); }
    else { ARG(1) = 0; ARG(2) = 0; }
    ARG(3) = 1;
    hle_sceDisplaySetFrameBuf(c);
    RETURN(*W(GE + 8));
    *W(GE + 8) = on;
}

/* (a, b, d, e, f): the blend: commands 0xDF with b, sixteen times d and a above them, 0xE0 with the low
   24 bits of e, and 0xE1 with those of f. */
SFA_FUNC(089E8C8C, list_cmd_df_e0_e1) {
    list_put_more(*W(LIST), 0xDF000000u | (ARG(0) << 8) | (ARG(2) << 4) | ARG(1), 0xE0000000u | (ARG(3) & 0x00FFFFFFu),
                  1, 0xE1000000u | (c->r[8] & 0x00FFFFFFu));
}

#include "../guest_mem.h"
#define VOICES   0x08E74534u /* the sound's voices, 0x68 bytes each */
#define VOICE_N  0x08E74080u /* how many voices the masks below go over */

void f_089E6CA4(Cpu *c);
void f_089E6F70(Cpu *c);
void f_089EA600(Cpu *c);
void f_089EAAD4(Cpu *c);
void f_089ECBF8(Cpu *c);
void f_089ECC5C(Cpu *c);
void f_089ECFDC(Cpu *c);
void f_089ED778(Cpu *c);
void f_089ED860(Cpu *c);
void f_089EDA24(Cpu *c);
void f_089EDA4C(Cpu *c);
void f_089EDB58(Cpu *c);
void f_089EEC08(Cpu *c);
void f_089EF2B0(Cpu *c);
void f_089F0104(Cpu *c);
void f_089F0554(Cpu *c);
void f_089F1C68(Cpu *c);
void f_089F1E98(Cpu *c);
void f_089F2ABC(Cpu *c);
void f_089F2E50(Cpu *c);
void hle_sceGeDrawSync(Cpu *c);
void hle_sceGeEdramGetAddr(Cpu *c);
void hle_sceGeListEnQueue(Cpu *c);
void hle_sceGeListSync(Cpu *c);
void hle_sceGeSetCallback(Cpu *c);
void hle_sceGeUnsetCallback(Cpu *c);
void hle_sceKernelCreateEventFlag(Cpu *c);
void hle_sceKernelDeleteEventFlag(Cpu *c);
void f_089E6BB8(Cpu *c); void f_089E7894(Cpu *c); void f_089ED7D4(Cpu *c); void f_089ED8C0(Cpu *c); void f_089ED95C(Cpu *c); void f_089ED9EC(Cpu *c); void f_089EF238(Cpu *c); void f_089F29FC(Cpu *c); void f_089F2CA8(Cpu *c);





/* The drawing hardware is set up, once (the drawing state's first word says so; 0x80000020 the
   second time): the video memory's address is kept (+20), the state reset, an event flag made
   (kept at 0x08E692FC), the two callbacks 0x089EA550 and 0x089EA5D0 registered (the number at
   +32), and the empty list at 0x08A020E8 queued (its number at +24) and waited for. A failure
   undoes what was made and is returned. A 0x30 frame keeping s0..s3. */
SFA_FUNC(089E6BB8, draw_hardware_start) {
    const gaddr own = 0x08E692D0u;
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 24) = c->r[18];
    c->r[18] = 0x08E70000u;
    ARG(0) = *W(GE);
    *W(sp + 28) = c->r[19];
    c->r[3] = 0x80000020u;
    c->r[19] = GE;
    *W(sp + 32) = c->r[31];
    *W(sp + 20) = c->r[17];
    *W(sp + 16) = c->r[16];
    if (ARG(0) == 0) {
        hle_sceGeEdramGetAddr(c);
        *W(GE + 20) = c->r[2];
        f_089EA600(c);
        f_089EAAD4(c);
        ARG(1) = 0x200; ARG(2) = 1; ARG(3) = 0;
        ARG(0) = 0x08A02470u; hle_sceKernelCreateEventFlag(c);
        c->r[17] = own;
        c->r[3] = c->r[2];
        if ((int32_t)c->r[2] >= 0) {
            *W(sp + 8) = 0x089EA5D0u;
            *W(own + 44) = c->r[2];
            *W(sp) = 0x089EA550u;
            *W(sp + 4) = own;
            *W(sp + 12) = own;
            ARG(0) = sp; hle_sceGeSetCallback(c);
            c->r[16] = c->r[2];
            if ((int32_t)c->r[2] < 0) {
                ARG(0) = *W(own + 44); hle_sceKernelDeleteEventFlag(c);
                c->r[3] = c->r[16];
            } else {
                *W(GE + 32) = c->r[2];
                ARG(1) = 0; ARG(2) = 0xFFFFFFFFu; ARG(3) = 0;
                ARG(0) = 0x08A020E8u; hle_sceGeListEnQueue(c);
                c->r[16] = c->r[2];
                if ((int32_t)c->r[2] < 0) {
                    ARG(0) = *W(own + 44); hle_sceKernelDeleteEventFlag(c);
                    ARG(0) = *W(GE + 32); hle_sceGeUnsetCallback(c);
                    c->r[3] = c->r[16];
                } else {
                    *W(GE + 24) = c->r[2];
                    ARG(1) = 0;
                    ARG(0) = c->r[2]; hle_sceGeListSync(c);
                    ARG(0) = 0; hle_sceGeDrawSync(c);
                    *W(GE) = 1;
                    c->r[3] = 0;
                }
            }
        }
    }
    f_089E6CA4(c);
}

/* The drawing list in use is finished, with 0. A 0x10 frame. */
SFA_FUNC(089E7894, list_finish_0) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x10;
    *W(c->r[29]) = ra;
    ARG(0) = 0; f_089E6F70(c);
    c->r[31] = ra; c->r[29] += 0x10;
}


#include "../guest_mem.h"
#define VOICE_COUNT  0x08E74508u /* how many there are */
#define VOICES_READY 0x08AD81ECu /* -1 until they are set up */

void f_089ECAA0(Cpu *c);
void f_089ECBF8(Cpu *c);
void f_089ECC5C(Cpu *c);
void f_089ECE78(Cpu *c);
void f_089ED018(Cpu *c);
void f_089EDA30(Cpu *c);
void f_089EDA4C(Cpu *c);
void f_089EDB58(Cpu *c);
void f_089EDE3C(Cpu *c);
void f_089EEB70(Cpu *c);
void f_089EEE44(Cpu *c);
void f_089EEEC4(Cpu *c);
void f_089EEFE0(Cpu *c);
void f_089EF148(Cpu *c);
void f_089F1F44(Cpu *c);
void f_089F1F48(Cpu *c);
void f_089F249C(Cpu *c);
void f_089F2928(Cpu *c);
void f_089F2E50(Cpu *c);
void f_089FBDEC(Cpu *c);
void f_089EA600(Cpu *c); void f_089EDA24(Cpu *c); void f_089EDE14(Cpu *c); void f_089EEAD0(Cpu *c); void f_089EEF64(Cpu *c); void f_089F1E98(Cpu *c); void f_089F2ABC(Cpu *c); void f_089FBEF8(Cpu *c);





/* The drawing state back to its start: a screen of 480 by 272 in the format 1, no list in use
   (-1 at +12), and each of the five lists (252 bytes from +76) empty with the same size, 0x64 at
   +16, 0xFFFF at +80 and -1 in its last word; the two words at 0x08E692D0 are cleared. */
SFA_FUNC(089EA600, draw_state_reset) {
    *W(GE + 60) = 0x1E0;
    *W(GE + 12) = 0xFFFFFFFFu;
    *W(GE + 4) = 0;
    *W(GE + 40) = 0x1E0;
    *W(GE + 44) = 0; *W(GE + 48) = 0; *W(GE + 52) = 0; *W(GE + 56) = 0;
    *W(GE + 8) = 0; *W(GE + 16) = 0; *W(GE + 72) = 0; *W(GE + 68) = 0;
    *W(GE + 36) = 1;
    *W(GE + 64) = 0x110;
    gaddr e = GE + 0x4C;
    for (int i = 0; i < 5; i++, e += 0xFC) {
        *W(e) = 4;
        *W(e + 116) = 0;
        *W(e + 16) = 0x64;
        *W(e + 20) = 0;
        *W(e + 24) = 1;
        *W(e + 28) = 0x1E0;
        *W(e + 32) = 0x110;
        for (uint32_t k = 36; k <= 52; k += 4) *W(e + k) = 0;
        *W(e + 84) = 0;
        *W(e + 88) = 1;
        *W(e + 92) = 0;
        for (uint32_t k = 56; k <= 76; k += 4) *W(e + k) = 0;
        *W(e + 80) = 0xFFFF;
        *W(e + 96) = 0; *W(e + 104) = 0; *W(e + 100) = 0; *W(e + 108) = 0; *W(e + 112) = 0;
        *W(e + 0xF8) = 0xFFFFFFFFu;
    }
    ARG(1) = e; ARG(2) = e + 0xF8;
    c->r[3] = 0xFFFFFFFFu;
    c->r[14] = GE;
    c->r[8] = 0x08E70000u; c->r[7] = 0x08E692D0u;
    *W(0x08E692D0u) = 0;
    *W(0x08E692D4u) = 0;
}


#include "../guest_mem.h"

void f_089EAB30(Cpu *c);
void f_089ECAA0(Cpu *c);
void f_089ECADC(Cpu *c);
void f_089ECBF8(Cpu *c);
void f_089ECC5C(Cpu *c);
void f_089ECCAC(Cpu *c);
void f_089ECD54(Cpu *c);
void f_089ECDC0(Cpu *c);
void f_089F22D4(Cpu *c);
void f_089F23A4(Cpu *c);
void f_089F2460(Cpu *c);
void f_089F2534(Cpu *c);
void f_089F2898(Cpu *c);
void f_089F3470(Cpu *c);
void f_089E5838(Cpu *c); void f_089E73F0(Cpu *c); void f_089F0E28(Cpu *c); void f_089F224C(Cpu *c); void f_089F2324(Cpu *c); void f_089F23D4(Cpu *c); void f_089F249C(Cpu *c);





/* (format, address, width): the buffer to draw into: three commands on the list in use (0xD2 with
   the format, 0x9C and 0x9D with the address and the width), the five lists and the drawing state
   take the format, and the state keeps the address (+44) and width (+40); its +52 (when clear,
   and the height at +64 is known) becomes the address past height times width words, and its +56
   (when clear) the width. A 0x10 frame keeping s0..s2. */
SFA_FUNC(089E73F0, draw_buffer_set) {
    uint32_t format = ARG(0), addr = ARG(1), width = ARG(2);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    *W(sp + 8) = s2; *W(sp + 4) = s1; *W(sp) = s0; *W(sp + 12) = ra;
    c->r[18] = width; c->r[17] = addr; c->r[16] = format;
    f_089EAB30(c);
    gaddr list = *W(GE + 72);
    gaddr p = *W(list + 8);
    c->r[13] = list; c->r[24] = p;
    *W(p) = format | 0xD2000000u;
    *W(list + 8) = p + 12;
    *W(p + 4) = (addr & 0x00FFFFFFu) | 0x9C000000u;
    *W(p + 8) = (((addr >> 24) & 0xF) << 16) | width | 0x9D000000u;
    gaddr e = GE + 0x4C;
    for (int i = 0; i < 5; i++, e += 0xFC) {
        *W(e + 28) = *W(GE + 60);
        *W(e + 32) = *W(GE + 64);
        *W(e + 24) = format;
    }
    c->r[3] = GE;
    uint32_t depth = *W(GE + 52);
    *W(GE + 36) = format;
    *W(GE + 44) = addr;
    *W(GE + 40) = width;
    if (depth == 0) {
        uint32_t h = *W(GE + 64);
        if (h != 0) {
            int64_t m = (int64_t)(int32_t)h * (int32_t)width;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            *W(GE + 52) = addr + (c->lo << 2);
        }
    }
    c->r[7] = GE;
    c->r[9] = *W(GE + 56);
    if (c->r[9] == 0) *W(GE + 56) = width;
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; c->r[29] += 0x10;
}


#include "../guest_mem.h"


void f_089E4978(Cpu *c); void f_089E6E40(Cpu *c); void f_089E77C8(Cpu *c); void f_089E77F4(Cpu *c); void f_089E895C(Cpu *c); void f_089E97F0(Cpu *c); void f_089E99E0(Cpu *c); void f_089F9F64(Cpu *c); void f_089FAC88(Cpu *c); void f_089FACA0(Cpu *c);



/* (f12, f13): two commands of the drawing list, a and b, each with a float's top 24 bits. */
static void list_two_floats(Cpu *c, uint32_t a, uint32_t b) {
    c->r[13] = 0x08E70000u;
    c->r[9] = *W(LIST);
    c->r[12] = c->f[12];
    ARG(1) = c->f[13];
    c->r[10] = *W(c->r[9] + 8);
    c->r[11] = a;
    ARG(0) = (c->r[12] >> 8) | a;
    c->r[3] = ARG(1) >> 8;
    ARG(3) = c->r[10] + 4;
    ARG(2) = b;
    c->r[8] = c->r[3] | b;
    c->r[2] = ARG(3) + 4;
    *W(c->r[10]) = ARG(0);
    *W(c->r[9] + 8) = c->r[2];
    *W(ARG(3)) = c->r[8];
}

/* The end of a routine: r3 is returned from a 0x30 frame that kept s0..s4 and, at +32, f20. */
SFA_FUNC(089E6E40, tail_e6e40) {
    gaddr sp = c->r[29];
    c->r[31] = *W(sp + 20);
    c->r[20] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->f[20] = *W(sp + 32);
    c->r[2] = c->r[3];
    c->r[29] += 0x30;
}

/* (f12): the drawing list's command 0x5B with the float's top 24 bits. */
SFA_FUNC(089E77C8, list_cmd_5b_float) {
    c->r[9] = 0x08E70000u;
    ARG(2) = *W(LIST);
    c->r[3] = c->f[12];
    c->r[8] = 0x5B000000u;
    ARG(1) = *W(ARG(2) + 8);
    ARG(3) = c->r[3] >> 8;
    ARG(0) = ARG(3) | 0x5B000000u;
    c->r[2] = ARG(1) + 4;
    *W(ARG(1)) = ARG(0);
    *W(ARG(2) + 8) = c->r[2];
}

/* (f12, f13): the drawing list's commands 0x48 and 0x49. */
SFA_FUNC(089E77F4, list_cmd_48_49_floats) {
    list_two_floats(c, 0x48000000u, 0x49000000u);
}

/* (f12, f13): the drawing list's commands 0x4A and 0x4B. */
SFA_FUNC(089E895C, list_cmd_4a_4b_floats) {
    list_two_floats(c, 0x4A000000u, 0x4B000000u);
}

/* The end of a routine that sets the viewport on the list in r4: half the width in r7 and half
   the height in r8 turned over (each halved towards 0), and the centre in r5 and r6, go as
   floats in the commands 0x42, 0x43, 0x45 and 0x46. */
SFA_FUNC(089E97F0, tail_viewport) {
    gaddr list = ARG(0);
    c->r[3] = 0 - c->r[8];
    c->r[9] = ARG(3) >> 31;
    c->r[15] = ARG(3) + c->r[9];
    ARG(3) = c->r[3] >> 31;
    c->r[13] = c->r[3] + ARG(3);
    c->r[14] = (uint32_t)((int32_t)c->r[15] >> 1);
    c->r[2] = (uint32_t)((int32_t)c->r[13] >> 1);
    c->f[0] = c->r[14];
    c->f[3] = ARG(1);
    c->f[8] = ARG(2);
    c->f[2] = c->r[2];
    FSET(c, 7, (float)(int32_t)c->f[0]);
    FSET(c, 5, (float)(int32_t)c->f[3]);
    FSET(c, 6, (float)(int32_t)c->f[2]);
    FSET(c, 4, (float)(int32_t)c->f[8]);
    c->r[15] = *W(list + 8);
    c->r[24] = c->f[6];
    ARG(1) = c->f[4];
    c->r[8] = c->f[5] >> 8;
    c->r[14] = c->r[24] >> 8;
    c->r[9] = c->r[15] + 4;
    c->r[13] = ARG(1) >> 8;
    ARG(2) = 0x43000000u; ARG(3) = 0x45000000u; c->r[3] = 0x46000000u;
    c->r[25] = (c->f[7] >> 8) | 0x42000000u;
    c->r[12] = c->r[14] | 0x43000000u;
    c->r[11] = c->r[8] | 0x45000000u;
    c->r[10] = c->r[13] | 0x46000000u;
    c->r[2] = c->r[9] + 0xC;
    *W(c->r[15]) = c->r[25];
    *W(list + 8) = c->r[2];
    *W(c->r[9]) = c->r[12];
    *W(c->r[9] + 4) = c->r[11];
    *W(c->r[9] + 8) = c->r[10];
}

/* (list, a; f12): the command 0xC8 on the list given, with a and the float times the constant at
   0x08A02DCC, kept between -128 and 127, as a byte above it. */
SFA_FUNC(089E99E0, list_cmd_c8_float) {
    gaddr list = ARG(0);
    c->r[14] = 0x08A00000u;
    c->f[2] = *W(0x08A02DCCu);
    c->r[2] = 0xFFFFFF80u;
    c->r[11] = 0x7F;
    FSET(c, 1, FS(c, 12) * FS(c, 2));
    c->r[9] = *W(list + 8);
    ARG(3) = 0xC8000000u;
    c->f[0] = (uint32_t)CVT_TRUNC(c, FS(c, 1));
    c->r[13] = c->f[0];
    c->r[10] = (uint32_t)MAX((int32_t)c->r[13], -128);
    c->r[12] = (int32_t)c->r[13] < 128;
    if (c->r[12] == 0) c->r[10] = 0x7F;
    c->r[8] = c->r[10] & 0xFF;
    c->r[3] = c->r[8] << 16;
    ARG(2) = c->r[3] | ARG(1);
    ARG(1) = ARG(2) | 0xC8000000u;
    c->r[2] = c->r[9] + 4;
    *W(c->r[9]) = ARG(1);
    *W(list + 8) = c->r[2];
}

#include "../guest_mem.h"

void f_088098CC(Cpu *c);
void f_0880A020(Cpu *c);
void f_089E0BF4(Cpu *c);
void f_089E0BFC(Cpu *c);
void f_089E3138(Cpu *c);
void f_089E4034(Cpu *c);
void f_089E403C(Cpu *c);
void f_089E73B8(Cpu *c);
void f_089EAB14(Cpu *c);
void f_089ECECC(Cpu *c);
void f_089ED51C(Cpu *c);
void f_089F3470(Cpu *c);
void hle_sceDisplaySetFrameBuf(Cpu *c);
void hle_sceDisplaySetMode(Cpu *c);
void hle_sceIoDevctl(Cpu *c);
void hle_sceKernelCreateCallback(Cpu *c);
void hle_sceKernelDeleteCallback(Cpu *c);
void hle_scePowerRegisterCallback(Cpu *c);
void f_088059E8(Cpu *c); void f_089E203C(Cpu *c); void f_089E3F00(Cpu *c); void f_089E732C(Cpu *c); void f_089EA1E8(Cpu *c); void f_089ED490(Cpu *c); void f_089F2898(Cpu *c);





/* (format, w, h, offset, width): the display's mode: the three go to 0x08E71C48 on, the drawing
   state keeps them all (+36, +60, +64, +48, +40), the display is set to w by h, and while the
   state's +8 is 1 the screen's buffer is shown again. A 0x20 frame keeping s0..s5. */
SFA_FUNC(089E732C, display_mode_set) {
    uint32_t format = ARG(0), w = ARG(1), h = ARG(2), offset = ARG(3), width = c->r[8];
    uint32_t sv[6];
    for (int i = 0; i < 6; i++) sv[i] = c->r[16 + i];
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    for (int i = 0; i < 6; i++) *W(sp + 4 * (uint32_t)i) = sv[i];
    *W(sp + 24) = ra;
    c->r[21] = format; c->r[20] = width; c->r[18] = offset; c->r[17] = h; c->r[16] = w;
    f_089EAB14(c);
    c->r[19] = GE;
    c->r[3] = *W(GE + 40);
    *W(GE + 60) = w;
    *W(GE + 64) = h;
    *W(GE + 48) = offset;
    *W(GE + 36) = format;
    *W(GE + 40) = width;
    ARG(0) = 0; ARG(1) = *W(GE + 60); ARG(2) = *W(GE + 64); hle_sceDisplaySetMode(c);
    c->r[2] = *W(GE + 8);
    ARG(0) = 1; ARG(1) = width; ARG(2) = format; ARG(3) = 1;
    if (c->r[2] == 1) {
        c->r[9] = *W(GE + 48);
        c->r[8] = *W(GE + 20);
        ARG(0) = c->r[8] + c->r[9]; hle_sceDisplaySetFrameBuf(c);
    }
    c->r[31] = *W(sp + 24);
    f_089E73B8(c);
}

/* (list, which, colour): the colour on the list given, for each of the bits of `which`: 1 the
   commands 0x55 and 0x58 (its top byte), 2 the command 0x56, 4 the command 0x57. */
SFA_FUNC(089EA1E8, list_colour) {
    gaddr list = ARG(0);
    uint32_t which = ARG(1), colour = ARG(2);
    uint32_t low = colour & 0x00FFFFFFu;
    c->r[2] = 0x00FFFFFFu;
    c->r[24] = 0x55000000u; c->r[14] = 0x56000000u;
    c->r[3] = colour >> 24;
    c->r[10] = low | 0x57000000u;
    c->r[11] = which & 4;
    c->r[7] = low | 0x55000000u;
    ARG(1) = which & 2;
    c->r[8] = low | 0x56000000u;
    ARG(2) = (colour >> 24) | 0x58000000u;
    c->r[12] = which & 1;
    if (which & 1) {
        c->r[3] = *W(list + 8);
        c->r[12] = c->r[3] + 4;
        c->r[25] = c->r[12] + 4;
        *W(c->r[3]) = c->r[7];
        *W(list + 8) = c->r[25];
        *W(c->r[12]) = ARG(2);
    }
    if (which & 2) {
        ARG(2) = *W(list + 8);
        ARG(1) = ARG(2) + 4;
        *W(ARG(2)) = c->r[8];
        *W(list + 8) = ARG(1);
    }
    c->r[9] = 0x58000000u;
    if (which & 4) {
        c->r[9] = *W(list + 8);
        c->r[11] = c->r[9] + 4;
        *W(c->r[9]) = c->r[10];
        *W(list + 8) = c->r[11];
    }
}


#include "../guest_mem.h"


void f_089E43FC(Cpu *c);
void f_089EECB8(Cpu *c);
void f_089E4408(Cpu *c); void f_089E8EE8(Cpu *c); void f_089EEC08(Cpu *c); void f_089EF4E4(Cpu *c); void f_089F0104(Cpu *c);





/* (list, kind, type, count, indices, vertices): a primitive on the list given: its vertex type
   (0x12) when there is one, the two addresses when there are any (0x10 with each one's top bits,
   0x02 for the indices and 0x01 for the vertices), and the command 0x04 with the kind and the
   count. */
SFA_FUNC(089E8EE8, list_primitive) {
    gaddr list = ARG(0);
    uint32_t kind = ARG(1), type = ARG(2), count = ARG(3), indices = c->r[8], vertices = c->r[9];
    c->r[14] = (type & 0x00FFFFFFu) | 0x12000000u;
    c->r[12] = (((indices >> 24) & 0xF) << 16) | 0x10000000u;
    c->r[10] = (indices & 0x00FFFFFFu) | 0x02000000u;
    c->r[13] = (((vertices >> 24) & 0xF) << 16) | 0x10000000u;
    c->r[11] = (vertices & 0x00FFFFFFu) | 0x01000000u;
    uint32_t draw = ((kind & 7) << 16) | count | 0x04000000u;
    if (type != 0) {
        gaddr p = *W(list + 8);
        *W(p) = c->r[14];
        *W(list + 8) = p + 4;
    }
    if (indices != 0) {
        gaddr p = *W(list + 8);
        *W(p) = c->r[12];
        *W(list + 8) = p + 8;
        *W(p + 4) = c->r[10];
    }
    if (vertices != 0) {
        gaddr p = *W(list + 8);
        *W(p) = c->r[13];
        *W(list + 8) = p + 8;
        *W(p + 4) = c->r[11];
    }
    c->r[12] = *W(list + 8);
    *W(c->r[12]) = draw;
    ARG(1) = c->r[12] + 4;
    *W(list + 8) = ARG(1);
}


#include "../guest_mem.h"


void f_089E6D9C(Cpu *c);
void f_089E6E40(Cpu *c);
void f_089E7B18(Cpu *c);
void f_089E7B1C(Cpu *c);
void f_089ED064(Cpu *c);
void f_089ED33C(Cpu *c);
void f_089EFE9C(Cpu *c);
void f_089F0E28(Cpu *c);
void hle_sceGeDrawSync(Cpu *c);
void hle_sceGeListEnQueue(Cpu *c);
void hle_sceGeListSync(Cpu *c);
void hle_sceKernelPowerUnlock(Cpu *c);
void hle_sceUtilitySavedataShutdownStart(Cpu *c);
void hle_sceUtilitySavedataUpdate(Cpu *c);
void f_089E32CC(Cpu *c); void f_089E3C30(Cpu *c); void f_089E6D94(Cpu *c); void f_089E7AE4(Cpu *c); void f_089E7B34(Cpu *c); void f_089ED320(Cpu *c);





/* A part of the routine that begins a drawing list (the drawing state in s0): when s3 is 0 the
   list in use (+72) is handed to the system with the state's +32 and the callbacks at 0x08A02460,
   the word at 0x08E692F8 cleared first; its number is kept at +24, or its error returned. */
SFA_FUNC(089E6D94, tail_list_enqueue) {
    gaddr st = c->r[16];
    if (c->r[19] == 0) {
        c->r[3] = *W(st + 72);
        ARG(2) = *W(st + 32);
        c->r[25] = 0x08A00000u;
        ARG(1) = *W(c->r[3] + 8);
        ARG(0) = *W(c->r[3] + 4);
        c->r[24] = 0x08E70000u;
        ARG(3) = 0x08A02460u;
        *W(0x08E692F8u) = 0;
        hle_sceGeListEnQueue(c);
        c->r[3] = c->r[2];
        if ((int32_t)c->r[2] < 0) { f_089E6E40(c); return; }
        *W(st + 24) = c->r[2];
    }
    f_089E6D9C(c);
}

/* The end of a routine: the drawing lists are waited for, then the frame's end. */
SFA_FUNC(089E7B34, tail_list_sync) {
    hle_sceGeListSync(c);
    c->r[31] = *W(c->r[29]);
    f_089E7B1C(c);
}

/* (mode, a): the wait for drawing: mode 0 waits for all of it (with a), 3 and 4 wait for one list
   (the numbers at 0x08E69318 and 0x08E6931C), anything else returns 0. A 0x10 frame the ends
   close. */
SFA_FUNC(089E7AE4, draw_sync) {
    uint32_t mode = ARG(0);
    c->r[29] -= 0x10;
    c->r[3] = mode < 5;
    *W(c->r[29]) = c->r[31];
    if (mode >= 5) { c->r[2] = 0; f_089E7B18(c); return; }
    c->r[7] = 0x08A00000u;
    c->r[6] = mode << 2;
    c->r[2] = 0x08A024D4u;
    ARG(0) = c->r[6] + c->r[2];
    c->r[3] = *W(ARG(0));
    switch (mode) {
    case 0:
        ARG(0) = ARG(1);
        hle_sceGeDrawSync(c);
        f_089E7B18(c);
        return;
    case 3:
        c->r[8] = 0x08E70000u;
        ARG(0) = *W(0x08E69318u);
        f_089E7B34(c);
        return;
    case 4:
        c->r[9] = 0x08E70000u;
        ARG(0) = *W(0x08E6931Cu);
        f_089E7B34(c);
        return;
    default:
        c->r[2] = 0;
        f_089E7B18(c);
        return;
    }
}


#include "../guest_mem.h"

void f_089E57D0(Cpu *c);
void f_089E7008(Cpu *c);
void f_089EA70C(Cpu *c);
void f_089F1CE0(Cpu *c);
void f_089F1D20(Cpu *c);
void f_089F1D3C(Cpu *c);
void f_089F2928(Cpu *c);
void f_089E2174(Cpu *c); void f_089E6F70(Cpu *c); void f_089E75A4(Cpu *c); void f_089F0554(Cpu *c); void f_089F1C68(Cpu *c);





/* (arg): the drawing list in use is finished, by its kind (the drawing state's +12): the first
   ends with the commands 0x0F (with arg) and 0x0C and tells the hardware; a called one ends with
   0x0B, or with 0x0E 0x12 and 0x0C when the state's +16 is 1; the others with 0x0F and 0x0C. The
   list's own end follows. 0x80000021 for a list that is already ended (+116) and 0x80000107 for
   a kind past 4. A 0x10 frame keeping s0, s1. */
SFA_FUNC(089E6F70, list_finish) {
    uint32_t arg = ARG(0) & 0xFFFF;
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    *W(sp) = c->r[16];
    c->r[16] = 0x08E70000u;
    *W(sp + 8) = c->r[31];
    c->r[7] = arg;
    *W(sp + 4) = c->r[17];
    gaddr list = *W(GE + 72);
    uint32_t error = 0;
    uint32_t kind = *W(GE + 12);
    if (*W(list + 116) != 0) error = 0x80000021u;
    else if (!(kind < 5)) error = 0x80000107u;
    else if (kind == 1 || kind == 3) {
        gaddr p = *W(list + 8);
        if (*W(GE + 16) == 1) {
            *W(p) = 0x0E120000u;
            *W(list + 8) = p + 8;
            *W(p + 4) = 0x0C000000u;
        } else {
            *W(p) = 0x0B000000u;
            *W(list + 8) = p + 4;
        }
    } else {
        gaddr p = *W(list + 8);
        c->r[17] = p;
        *W(p) = arg | 0x0F000000u;
        *W(list + 8) = p + 8;
        *W(p + 4) = 0x0C000000u;
        if (kind == 0) {
            f_089EA70C(c);
            if ((int32_t)c->r[2] < 0) error = c->r[2];
        }
    }
    if (error != 0) {
        c->r[31] = *W(sp + 8);
        c->r[17] = *W(sp + 4);
        c->r[16] = *W(sp);
        c->r[2] = error;
        c->r[29] += 0x10;
        return;
    }
    f_089E7008(c);
}

/* (matrix): the dither matrix: sixteen words, four bits each, in the four commands 0xE2 to 0xE5
   of the drawing list. */
SFA_FUNC(089E75A4, list_dither_matrix) {
    gaddr m = ARG(0);
    gaddr list = *W(LIST);
    gaddr p = *W(list + 8);
    uint32_t cmd = 0;
    c->r[11] = list;
    for (uint32_t k = 0; k < 4; k++) {
        gaddr row = m + 16 * k;
        cmd = ((*W(row + 12) & 0xF) << 12) | ((*W(row + 8) & 0xF) << 8) | ((*W(row + 4) & 0xF) << 4)
              | (*W(row) & 0xF) | ((0xE2 + k) << 24);
        if (k == 3) *W(list + 8) = p + 16;
        *W(p + 4 * k) = cmd;
    }
    c->r[10] = p + 4;
    c->r[9] = p + 16;
    ARG(0) = cmd;
}


#include "../guest_mem.h"


void f_089E9C2C(Cpu *c);
void f_089E9C8C(Cpu *c);
void f_089ED808(Cpu *c);
void f_089ED8F4(Cpu *c);
void f_089EDAC0(Cpu *c);
void f_089F1FB8(Cpu *c);
void f_089E1DB4(Cpu *c); void f_089E9BFC(Cpu *c); void f_089EDF0C(Cpu *c); void f_089EF6E0(Cpu *c);





/* (list, state, on): one of the 22 drawing states is switched on or off on the list given. Most
   are a single command with the switch in it (the table below); the scissor (2) puts its
   rectangle, or the whole screen, in the two scissor commands and keeps the switch at the list's
   +36; the last (21) keeps the switch at +96 and sends the command 0xC9 with it and the list's
   +100 and +104. */
SFA_FUNC(089E9BFC, list_state_switch) {
    static const uint8_t cmd[21] = { 0x22, 0x23, 0, 0x24, 0x21, 0x1D, 0x20, 0x1F, 0x1C, 0x1E, 0x17,
                                     0x18, 0x19, 0x1A, 0x1B, 0x25, 0x26, 0x27, 0x28, 0x51, 0x38 };
    gaddr list = ARG(0);
    uint32_t state = ARG(1), on = ARG(2);
    c->r[3] = state < 0x16;
    c->r[8] = list;
    if (!(state < 0x16)) return;
    ARG(3) = state << 2;
    ARG(1) = 0x08A00000u;
    ARG(0) = (state << 2) + 0x08A024E8u;
    if (state == 2) {
        if (on != 0) {
            ARG(3) = *W(list + 44);
            ARG(0) = *W(list + 40);
            c->r[14] = *W(list + 52);
            c->r[12] = *W(list + 48);
            c->r[25] = ARG(3) << 10;
            ARG(1) = *W(list + 8);
            c->r[15] = c->r[25] | ARG(0);
            c->r[24] = 0xD4000000u;
            c->r[11] = c->r[14] << 10;
            c->r[10] = c->r[15] | 0xD4000000u;
            c->r[13] = 1;
            ARG(0) = c->r[11] | c->r[12];
            *W(list + 36) = 1;
            *W(ARG(1)) = c->r[10];
        } else {
            c->r[2] = *W(list + 32);
            ARG(1) = *W(list + 8);
            c->r[11] = *W(list + 28);
            c->r[3] = 0xD4000000u;
            c->r[10] = c->r[2] - 1;
            *W(list + 36) = 0;
            c->r[9] = c->r[11] - 1;
            ARG(2) = c->r[10] << 10;
            *W(ARG(1)) = 0xD4000000u;
            ARG(0) = ARG(2) | c->r[9];
        }
        f_089E9C8C(c);
    } else if (state == 21) {
        if (on != 0) { ARG(1) = 1; *W(list + 96) = 1; }
        else *W(list + 96) = 0;
        c->r[2] = *W(list + 104);
        c->r[15] = *W(list + 96);
        c->r[12] = *W(list + 100);
        ARG(2) = *W(list + 8);
        c->r[14] = c->r[2] << 8;
        c->r[13] = c->r[15] << 16;
        c->r[11] = c->r[13] | c->r[14];
        c->r[9] = c->r[11] | c->r[12];
        c->r[10] = 0xC9000000u;
        ARG(0) = c->r[9] | 0xC9000000u;
        ARG(3) = ARG(2) + 4;
        *W(ARG(2)) = ARG(0);
        *W(list + 8) = ARG(3);
    } else {
        c->r[3] = *W(list + 8);
        c->r[2] = (uint32_t)cmd[state] << 24;
        f_089E9C2C(c);
    }
}


#include "../guest_mem.h"
#define GE       0x08E69300u /* the drawing state: +8 whether the screen is shown, +20 the video
                                memory, +36 and +40 the screen's format and width, +44 and +48
                                the two screens */
#define TEXT_SET 0x08E69C38u /* which of the two sets of text is being filled */
#define TEXT     0x08E69C3Cu /* the sets: 0x4000 bytes each, 16 bytes a letter (x, y, colour,
                                letter) */
#define TEXT_N   0x08E71C3Cu /* how many letters each set holds */
#define FONT     0x08A02560u /* eight bytes a letter, a row each, the left dot the low bit */

void f_089E7C88(Cpu *c);
void hle_sceDisplaySetFrameBuf(Cpu *c);
void f_089E48B4(Cpu *c); void f_089E7C4C(Cpu *c); void f_089EA8BC(Cpu *c); void f_089EA9D4(Cpu *c); void f_089EAA30(Cpu *c);



/* The text's drawing: every letter of the set being filled that lies wholly inside the picture
   is drawn dot by dot (8 by 8) in its colour, as 16-bit dots or, in format 3, 32-bit ones; then
   the set is emptied. The picture's format, its two addresses, its width in memory and its size
   are read from 0x08E71C44 on and kept at the bottom of the 0x50 frame, which keeps s0..s8.
   `from` says where the routine is entered: 0 at its start, 1 where a row of a letter begins
   (the original's 0x089EA9D4), 2 after a dot (0x089EAA30); the registers hold the rest. */
static void text_draw(Cpu *c, int from) {
    gaddr sp;
    if (from == 1) { sp = c->r[29]; goto row_begin; }
    if (from == 2) { sp = c->r[29]; goto dot_done; }
    c->r[9] = 0x08E70000u;
    c->r[7] = *W(TEXT_SET);
    c->r[29] -= 0x50;
    sp = c->r[29];
    *W(sp + 64) = c->r[30]; *W(sp + 60) = c->r[23]; *W(sp + 56) = c->r[22]; *W(sp + 52) = c->r[21];
    *W(sp + 48) = c->r[20]; *W(sp + 44) = c->r[19]; *W(sp + 40) = c->r[18]; *W(sp + 36) = c->r[17];
    *W(sp + 32) = c->r[16];
    c->r[18] = *W(TEXT_N + (c->r[7] << 2));
    c->r[25] = TEXT + (c->r[7] << 14);
    if (c->r[18] == 0) goto done;
    c->r[19] = *W(0x08E71C54u);
    c->r[16] = *W(0x08E71C48u);
    c->r[14] = *W(0x08E71C4Cu);
    c->r[12] = *W(0x08E71C44u);
    c->r[22] = *W(0x08E71C58u);
    *W(sp + 16) = c->r[19];
    c->r[7] = 0;
    *W(sp) = c->r[16];
    *W(sp + 4) = c->r[14];
    *W(sp + 8) = c->r[12];
    *W(sp + 12) = *W(0x08E71C50u);
    c->r[10] = 0;
    for (;;) {
        c->r[15] = *W(c->r[25] + 4);
        c->r[30] = c->r[15] + 7;
        c->r[23] = (int32_t)c->r[30] < (int32_t)c->r[22];
        c->r[24] = *W(c->r[25]);
        if (c->r[23] == 0) goto letter_done;
        if (!((int32_t)(c->r[24] + 7) < (int32_t)*W(sp + 16) && (int32_t)c->r[15] >= 0)) goto letter_done;
        c->r[23] = 4;
        if ((int32_t)c->r[24] < 0) goto letter_done;
        c->r[14] = (uint32_t)S8(c->r[25] + 12);
        c->r[9] = *W(c->r[25] + 8);
        c->r[20] = *W(sp);
        c->r[17] = *W(sp + 4);
        c->r[16] = *W(sp + 8);
        c->r[19] = *W(sp + 12);
        c->r[13] = 0;
        c->r[21] = FONT + (c->r[14] << 3);
        for (;;) {
            /* A row: the letter's rows come four to a word, the mask starting again with each. */
            if (c->r[13] == 0) c->r[10] = *W(c->r[21]);
            else if (c->r[13] == c->r[23]) c->r[10] = *W(c->r[21] + 4);
            else { c->r[8] = c->r[15] + c->r[13]; goto row_place; }
row_begin:
            c->r[7] = 1;
            c->r[8] = c->r[15] + c->r[13];
row_place:
            {
                int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)c->r[19];
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            }
            c->r[12] = 3;
            c->r[8] = c->r[20];
            c->r[11] = 0x40000000u;
            c->r[14] = (uint32_t)((int32_t)c->r[9] >> 16);
            ARG(0) = c->r[24] + c->lo;
            c->r[2] = (ARG(0) << 1) + c->r[17] + c->r[16];
            c->r[3] = (ARG(0) << 2) + c->r[17] + c->r[16];
            c->r[30] = (ARG(0) << 2) + c->r[17];
            c->r[6] = 7;
            for (;;) {
                ARG(1) = c->r[10] & c->r[7];
                if (c->r[8] == 3) {
                    gaddr dot = 0x40000000u | (c->r[3] & 0x1FFFFFFFu);
                    if (ARG(1) != 0) {
                        *H(dot + 2) = (uint16_t)c->r[14];
                        *H(dot) = (uint16_t)c->r[9];
                    }
                } else {
                    gaddr dot = 0x40000000u | (c->r[2] & 0x1FFFFFFFu);
                    if (ARG(1) != 0) *H(dot) = (uint16_t)c->r[9];
                }
dot_done:
                c->r[6]--;
                c->r[7] <<= 1;
                c->r[3] += 4;
                c->r[2] += 2;
                if ((int32_t)c->r[6] < 0) break;
            }
            c->r[13]++;
            c->r[11] = (int32_t)c->r[13] < 8;
            if (c->r[11] == 0) break;
        }
letter_done:
        c->r[18]--;
        c->r[25] += 0x10;
        if (c->r[18] == 0) break;
    }
    c->r[10] = 0x08E70000u;
    c->r[25] = *W(TEXT_SET);
    c->r[7] = 0x08E70000u;
    c->r[24] = TEXT_N;
    c->r[22] = c->r[25] << 2;
    c->r[18] = c->r[22] + TEXT_N;
    *W(c->r[18]) = 0;
done:
    c->r[30] = *W(sp + 64); c->r[23] = *W(sp + 60); c->r[22] = *W(sp + 56); c->r[21] = *W(sp + 52);
    c->r[20] = *W(sp + 48); c->r[19] = *W(sp + 44); c->r[18] = *W(sp + 40); c->r[17] = *W(sp + 36);
    c->r[16] = *W(sp + 32);
    c->r[29] += 0x50;
}

SFA_FUNC(089EA8BC, text_flush) { text_draw(c, 0); }

SFA_FUNC(089EA9D4, text_flush_from_row) { text_draw(c, 1); }

SFA_FUNC(089EAA30, text_flush_from_dot) { text_draw(c, 2); }

/* The frame's drawing ends: the text is drawn, the two screens change places and, when the
   screen is shown (+8 at 1), the one just drawn is put up; the routine's end follows. A 0x10
   frame keeping s0. */
SFA_FUNC(089E7C4C, screens_swap) {
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    *W(sp) = c->r[16];
    *W(sp + 4) = c->r[31];
    f_089EA8BC(c);
    ARG(0) = 0x08E70000u;
    c->r[16] = GE;
    c->r[8] = *W(GE + 44);
    c->r[3] = *W(GE + 48);
    ARG(1) = *W(GE + 8);
    ARG(0) = 1;
    c->r[7] = 0;
    *W(GE + 44) = c->r[3];
    *W(GE + 48) = c->r[8];
    if (ARG(1) == 1) {
        c->r[2] = *W(GE + 20);
        ARG(1) = *W(GE + 40);
        ARG(2) = *W(GE + 36);
        ARG(0) = c->r[2] + c->r[8];
        hle_sceDisplaySetFrameBuf(c);
    }
    f_089E7C88(c);
}

/* The frame's drawing ends, and the screen now being drawn to is kept at 0x08E65C4C. A 0x10
   frame. */
SFA_FUNC(089E48B4, frame_draw_end) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x10;
    *W(c->r[29]) = ra;
    f_089E7C4C(c);
    ARG(0) = 0x08E60000u;
    *W(0x08E65C4Cu) = c->r[2];
    c->r[31] = ra; c->r[29] += 0x10;
}

#include "../guest_mem.h"
#define GE 0x08E69300u /* the drawing state: +0 set once it is ready, +12 the kind of list in use,
                          +72 that list's record, +76.. a record of 252 bytes for each kind
                          (its +248 the kind in use before it, below 0 while it is not open) */

void f_089E6BB8(Cpu *c);
void f_089E6D94(Cpu *c);
void f_089E6E40(Cpu *c);
void f_089E73F0(Cpu *c);
void f_089E77F4(Cpu *c);
void f_089E7894(Cpu *c);
void f_089E7AE4(Cpu *c);
void f_089E7B6C(Cpu *c);
void f_089E7BD8(Cpu *c);
void f_089E7DD8(Cpu *c);
void f_089E7E34(Cpu *c);
void f_089E7E8C(Cpu *c);
void f_089E8290(Cpu *c);
void f_089E8384(Cpu *c);
void f_089E843C(Cpu *c);
void f_089E8510(Cpu *c);
void f_089E85E4(Cpu *c);
void f_089E8818(Cpu *c);
void f_089E8844(Cpu *c);
void f_089E886C(Cpu *c);
void f_089E895C(Cpu *c);
void f_089E8AF8(Cpu *c);
void f_089E8BC0(Cpu *c);
void f_089E8C8C(Cpu *c);
void hle_sceDisplaySetFrameBuf(Cpu *c);
void hle_sceDisplaySetMode(Cpu *c);
void hle_sceDisplayWaitVblank(Cpu *c);
void hle_sceGeEdramGetAddr(Cpu *c);
void hle_sceKernelCpuResumeIntr(Cpu *c);
void hle_sceKernelCpuSuspendIntr(Cpu *c);
void f_089E4110(Cpu *c); void f_089E6CEC(Cpu *c); void f_089E6F5C(Cpu *c);





/* The end of a routine that begins a drawing list when it cannot: no list is in use any more,
   and r3 is returned. */
SFA_FUNC(089E6F5C, tail_list_begin_fail) {
    *W(c->r[17] + 72) = 0;
    f_089E6E40(c);
}

/* (kind, list, flags): a drawing list of that kind is begun at `list`. 0x80000001 before the
   drawing is ready, 0x80000021 when that kind is open already. Otherwise its record becomes the
   one in use (the kind in use before kept in it), with the list's start, its next place and the
   flags. Kinds 3 and 4 take the address as it is; the others take it as an uncached one and,
   unless bit 30 of the address is set, clear the list from its next place up to the next
   boundary of 64 bytes. The routine's other parts hand the list to the system and write its
   first commands. A 0x30 frame keeping s0..s4 and f20, which the ends close. */
SFA_FUNC(089E6CEC, list_begin) {
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 16) = c->r[20];
    c->r[20] = 0x08E70000u;
    *W(sp + 12) = c->r[19];
    c->r[19] = ARG(2);
    *W(sp + 8) = c->r[18];
    c->r[18] = ARG(1);
    *W(sp + 4) = c->r[17];
    c->r[17] = GE;
    *W(sp) = c->r[16];
    *W(sp + 20) = c->r[31];
    *W(sp + 32) = c->f[20];
    c->r[3] = *W(GE);
    uint32_t kind = ARG(0);
    c->r[16] = kind;
    if (c->r[3] == 0) {
        c->r[2] = 0x80000000u;
        c->r[3] = 0x80000001u;
        f_089E6F5C(c);
        return;
    }
    hle_sceKernelCpuSuspendIntr(c);
    uint32_t off = kind * 252;
    ARG(1) = off;
    gaddr rec = GE + off;
    c->r[6] = rec;
    c->r[3] = *W(rec + 324);
    ARG(0) = c->r[2];
    if ((int32_t)c->r[3] >= 0) {
        hle_sceKernelCpuResumeIntr(c);
        ARG(0) = 0x80000000u;
        c->r[3] = 0x80000021u;
        f_089E6F5C(c);
        return;
    }
    c->r[10] = *W(GE + 12);
    c->r[11] = GE + 0x4C;
    c->r[9] = off + GE + 0x4C;
    *W(rec + 324) = c->r[10];
    *W(GE + 72) = c->r[9];
    *W(GE + 12) = kind;
    hle_sceKernelCpuResumeIntr(c);
    c->r[8] = kind - 3;
    c->r[7] = c->r[8] < 2;
    gaddr list = c->r[18];
    if (c->r[7] != 0) {
        gaddr in_use = *W(GE + 72);
        c->r[12] = in_use;
        c->r[13] = list & 0x1FFFFFFFu;
        *W(in_use + 12) = c->r[19];
        *W(in_use + 8) = c->r[13];
        *W(in_use + 4) = c->r[13];
    } else {
        gaddr in_use = *W(GE + 72);
        c->r[15] = in_use;
        c->r[16] = 0x40000000u;
        ARG(0) = 0x40000000u | (list & 0x1FFFFFFFu);
        c->r[14] = (list >> 30) & 1;
        *W(in_use + 12) = c->r[19];
        *W(in_use + 8) = ARG(0);
        *W(in_use + 4) = ARG(0);
        if (c->r[14] == 0) {
            hle_sceKernelCpuSuspendIntr(c);
            ARG(0) = c->r[2];
            in_use = *W(GE + 72);
            gaddr p = *W(in_use + 8);
            ARG(1) = p;
            c->r[17] = p & 0x3F;
            c->r[6] = in_use;
            c->r[3] = in_use;
            if (c->r[17] != 0) {
                *W(p) = 0;
                for (;;) {
                    p += 4;
                    c->r[18] = p & 0x3F;
                    if (c->r[18] == 0) break;
                    *W(p) = 0;
                }
                c->r[3] = p;
                *W(in_use + 8) = p;
            }
            c->r[16] = GE;
            hle_sceKernelCpuResumeIntr(c);
            c->r[19] = *W(GE + 12);
            f_089E6D94(c);
            return;
        }
    }
    c->r[16] = GE;
    c->r[19] = *W(GE + 12);
    f_089E6D94(c);
}

/* The display is set up at the program's start: the video memory's four areas noted (the two
   screens and the depth buffer, 0x44000 bytes each), the mode 480 by 272 set with no picture
   yet, the drawing started, and a first list (at 0x08D65C40) that gives every setting its
   starting value: the buffers, the offset and viewport for the middle of a 4096 square, the
   states switched on (9, 4, 0) and off (twelve of them), and so on; the list is finished and
   waited for, and one screen refresh waited. A 0x30 frame keeping s0 and f20. */
SFA_FUNC(089E4110, display_setup) {
    uint32_t s0 = c->r[16], ra = c->r[31], f20 = c->f[20];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 32) = f20;
    *W(sp + 36) = s0; *W(sp + 40) = ra;
    hle_sceGeEdramGetAddr(c);
    uint32_t base = c->r[2];
    *W(0x08D65C00u) = base;
    *W(0x08D65C04u) = base + 0x44000;
    *W(0x08D65C08u) = base + 0x88000;
    *W(0x08D65C0Cu) = base + 0xCC000;
    *W(0x09525E08u) = base + 0xCC000 - 0x1000;
    *B(0x08E65C65u) = 0;
    *W(0x08E65C44u) = 0;
    *B(0x08E65C64u) = 0;
    c->r[16] = 0x08E60000u;
    *W(0x08E65C48u) = 0x08D65C40u;
    ARG(0) = 0; ARG(1) = 0x1E0; ARG(2) = 0x110; hle_sceDisplaySetMode(c);
    ARG(0) = 0; ARG(1) = 0x200; ARG(2) = 1; ARG(3) = 1; hle_sceDisplaySetFrameBuf(c);
    f_089E6BB8(c);
    ARG(0) = 1; f_089E7B6C(c);
    ARG(0) = 0; ARG(1) = *W(0x08E65C48u); ARG(2) = 4; f_089E6CEC(c);
    ARG(0) = 1; ARG(1) = 0; ARG(2) = 0x200; f_089E73F0(c);
    ARG(0) = 0x1E0; ARG(1) = 0x110; ARG(2) = 0x44000; ARG(3) = 0x200; f_089E7BD8(c);
    ARG(0) = 0x88000; ARG(1) = 0x200; f_089E7DD8(c);
    ARG(0) = 0x710; ARG(1) = 0x778; f_089E843C(c);
    ARG(0) = 0x800; ARG(1) = 0x800; ARG(2) = 0x1E0; ARG(3) = 0x110; f_089E8384(c);
    ARG(0) = 1; f_089E85E4(c);
    c->f[20] = 0;
    c->f[12] = 0;
    ARG(0) = 0; f_089E8844(c);
    ARG(0) = 0; ARG(1) = 0; ARG(2) = 0; f_089E886C(c);
    ARG(0) = 0x3F800000u;
    c->f[12] = 0x3F800000u; c->f[13] = 0x3F800000u;
    f_089E77F4(c);
    c->f[12] = c->f[20]; c->f[13] = c->f[20];
    f_089E895C(c);
    ARG(0) = 9; f_089E7E34(c);
    ARG(0) = 4; f_089E7E34(c);
    ARG(0) = 0; f_089E7E34(c);
    ARG(0) = 0; ARG(1) = 0; f_089E8818(c);
    ARG(0) = 6; ARG(1) = 0; ARG(2) = 0xFF; f_089E8AF8(c);
    ARG(0) = 0; ARG(1) = 0; ARG(2) = 0x1E0; ARG(3) = 0x110; f_089E8BC0(c);
    c->r[8] = 0;
    ARG(0) = 0; ARG(1) = 2; ARG(2) = 3; ARG(3) = 0; f_089E8C8C(c);
    static const uint8_t off[12] = { 5, 7, 6, 0xA, 0x10, 3, 0x12, 0x11, 0xF, 8, 1, 2 };
    for (uint32_t i = 0; i < 12; i++) { ARG(0) = off[i]; f_089E7E8C(c); }
    ARG(0) = 0xFFFFFFFFu; f_089E8510(c);
    ARG(0) = 0; f_089E8290(c);
    f_089E7894(c);
    ARG(0) = 0; ARG(1) = 0; f_089E7AE4(c);
    hle_sceDisplayWaitVblank(c);
    c->f[20] = *W(sp + 32);
    c->r[16] = s0; c->r[31] = ra; c->r[29] += 0x30;
}


#define LIST_CTX 0x08E69348u

/* One display-list word cmd | arg appended at the context's write position (tmp the original's
 * registers: the context in ctx, the position in pos). */
static void list_put_tails532(Cpu *c, int ctx, int pos, uint32_t word) {
    c->r[ctx] = *W(LIST_CTX);
    c->r[pos] = *W(c->r[ctx] + 8);
    c->r[2] = word;
    c->r[3] = c->r[pos] + 4;
    *W(c->r[pos]) = word;
    *W(c->r[ctx] + 8) = c->r[3];
}

/* Another empty stub. */
SFA_FUNC(089E491C, stub_none_4) { (void)c; }

/* Tail of the interrupt resume: v1 returned, the 0x10 frame popped. */
SFA_FUNC(089E724C, intr_resume_end) {
    c->r[2] = c->r[3];
    c->r[29] += 0x10;
}

/* Tail of the dither matrix list: a1 returned, the 0x10 frame popped. */
SFA_FUNC(089E7750, dither_matrix_end) {
    c->r[2] = ARG(1);
    c->r[29] += 0x10;
}

/* The display list's size so far (write position less start). */
SFA_FUNC(089E7974, list_size) {
    c->r[3] = 0x08E70000u;
    ARG(0) = *W(LIST_CTX);
    ARG(2) = *W(ARG(0) + 4);
    ARG(1) = *W(ARG(0) + 8);
    c->r[2] = ARG(1) - ARG(2);
}

/* (p): the display list's write position set to p. */
SFA_FUNC(089E79C8, list_position_set) {
    c->r[3] = 0x08E70000u;
    ARG(1) = *W(LIST_CTX);
    *W(ARG(1) + 8) = ARG(0);
}

/* Tails of the list finish: the 0x10 frame (ra at +0) popped. */
SFA_FUNC(089E7A04, list_finish_end_a) {
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (a, b, v): v returned. */
SFA_FUNC(089E7A2C, list_return_a2) { c->r[2] = ARG(2); }

SFA_FUNC(089E7A7C, list_finish_end_b) {
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (v): the word at 0x08E69310 set. */
SFA_FUNC(089E7A88, list_word_9310_set) {
    c->r[3] = 0x08E70000u;
    *W(0x08E69310u) = ARG(0);
}

/* Tail of the draw state disable: s0..s2 and ra restored, the 0x10 frame popped. */
SFA_FUNC(089E7F38, draw_state_end) {
    c->r[31] = *W(c->r[29] + 12);
    c->r[18] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* The word at 0x08E69344. */
SFA_FUNC(089E7F98, list_word_9344) {
    c->r[2] = *W(0x08E69344u);
}

/* Tails of the primitive list: frames popped. */
SFA_FUNC(089E80FC, list_primitive_end_a) {
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

SFA_FUNC(089E8160, list_primitive_end_b) {
    c->r[31] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (a, b, d, e): the context's +56..+68 set to a, b, d, e. */
SFA_FUNC(089E8170, list_context_56_set) {
    c->r[3] = 0x08E70000u;
    c->r[8] = *W(LIST_CTX);
    *W(c->r[8] + 68) = ARG(3);
    *W(c->r[8] + 56) = ARG(0);
    *W(c->r[8] + 60) = ARG(1);
    *W(c->r[8] + 64) = ARG(2);
}

SFA_FUNC(089E81F0, list_primitive_end_c) {
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (v): the context's +76 / +80 set. */
SFA_FUNC(089E82AC, list_context_76_set) {
    c->r[3] = 0x08E70000u;
    ARG(1) = *W(LIST_CTX);
    *W(ARG(1) + 76) = ARG(0);
}

SFA_FUNC(089E82BC, list_context_80_set) {
    c->r[3] = 0x08E70000u;
    ARG(1) = *W(LIST_CTX);
    *W(ARG(1) + 80) = ARG(0);
}

/* Tail: a 0x20 frame popped. */
SFA_FUNC(089E8324, list_pop_20) { c->r[29] += 0x20; }

SFA_FUNC(089E85D8, list_colour_all_end) {
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (mode): the shade model command 0x5E (mode & 1). */
SFA_FUNC(089E8648, list_shade_model) {
    c->r[9] = 0x08E70000u;
    ARG(3) = ARG(0) & 1;
    c->r[8] = 0x5E000000u;
    list_put_tails532(c, 6, 5, ARG(3) | c->r[8]);
}

/* The texture sync command 0xCC. */
SFA_FUNC(089E88F4, list_tex_sync) {
    ARG(2) = 0x08E70000u;
    list_put_tails532(c, 5, 4, 0xCC000000u);
}

/* The texture flush command 0xCB. */
SFA_FUNC(089E89A0, list_tex_flush) {
    ARG(2) = 0x08E70000u;
    list_put_tails532(c, 5, 4, 0xCB000000u);
}

/* (f): the depth test command 0xDE f. */
SFA_FUNC(089E8B34, list_depth_func) {
    c->r[8] = 0x08E70000u;
    ARG(3) = 0xDE000000u;
    list_put_tails532(c, 6, 5, ARG(0) | ARG(3));
}

/* (m): the depth mask command 0xE7 m. */
SFA_FUNC(089E8B58, list_depth_mask) {
    c->r[8] = 0x08E70000u;
    ARG(3) = 0xE7000000u;
    list_put_tails532(c, 6, 5, ARG(0) | ARG(3));
}

/* (op): the logic op command 0xE6 (op & 15). */
SFA_FUNC(089E8C30, list_logic_op) {
    c->r[9] = 0x08E70000u;
    ARG(3) = ARG(0) & 0xF;
    c->r[8] = 0xE6000000u;
    list_put_tails532(c, 6, 5, ARG(3) | c->r[8]);
}

/* Tail: the write position +8 of context a0 set to v0. */
SFA_FUNC(089E9ED0, list_position_from_v0) { *W(ARG(0) + 8) = c->r[2]; }

/* Tail of the colour list: the word v1 at v0, then a0's position past it. */
SFA_FUNC(089EA288, list_colour_put) {
    *W(c->r[2]) = c->r[3];
    c->r[3] = c->r[2] + 4;
    *W(ARG(0) + 8) = c->r[3];
}

/* Tail of the colour list: the command v0 << 24 | (a3 & (v1 | 0xFFFF)) at context t0's
 * position. */
SFA_FUNC(089EA37C, list_colour_cmd) {
    c->r[14] = *W(c->r[8] + 8);
    c->r[25] = c->r[3] | 0xFFFF;
    c->r[24] = ARG(3) & c->r[25];
    c->r[15] = c->r[2] << 24;
    ARG(3) = c->r[15] | c->r[24];
    ARG(1) = c->r[14] + 4;
    *W(c->r[14]) = ARG(3);
    *W(c->r[8] + 8) = ARG(1);
}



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

/* One bone word: 0x2B with the float at a's top 24 bits (the original's unaligned load). */
static uint32_t bone_word(uint32_t a) {
    uint32_t at = a + 1;
    unsigned s = (at & 3) * 8;
    return (0x2B000000u & ~(0xFFFFFFFFu >> s)) | (*W(at & ~3u) >> s);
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



void f_089E8EE8(Cpu *c);

static void t_call2(Cpu *c, uint32_t a, uint32_t b, void (*fn)(Cpu *), uint32_t back) {
    ARG(0) = a; ARG(1) = b; c->r[31] = back; fn(c);
}

/* Tail of the primitive list: 0x089E8EE8 (t8, 6, 0x12800102, 2, 0, t7), then its 0x10 frame
 * popped. */
SFA_FUNC(089E9340, list_primitive_tail) {
    c->r[6] = 0x12800102u;
    c->r[9] = c->r[15];
    c->r[7] = 2;
    c->r[8] = 0;
    t_call2(c, c->r[24], 6, f_089E8EE8, 0x089E9360u);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}



void f_089EA70C(Cpu *c);

/* A call to fn in a fresh frame of `size` bytes keeping ra at `at`. */
static void framed_call(Cpu *c, uint32_t size, uint32_t at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + at);
    c->r[29] += size;
}

SFA_FUNC(089E7B50, call_ea70c) { framed_call(c, 0x10, 0, f_089EA70C, 0x089E7B60u); }



void f_089EA1E8(Cpu *c);

/* A 0x10 frame with ra at +0 around one call. */
static void ra10_call(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    *W(c->r[29]) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29]);
}

/* Tail: a result v0 not negative is kept at a0's +28 and 0 returned, else returned; s0 and ra
 * restored, the 0x20 frame popped. */
SFA_FUNC(089E72F8, result_to_28) {
    c->r[3] = c->r[2];
    if ((int32_t)c->r[2] >= 0) {
        *W(ARG(0) + 28) = c->r[2];
        c->r[3] = 0;
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[16] = *W(c->r[29] + 16);
    c->r[2] = c->r[3];
    c->r[29] += 0x20;
}

/* (n): bit n (under 22) of the word at 0x08E69344, else 0. */
SFA_FUNC(089E7F74, list_state_bit) {
    ARG(1) = (int32_t)ARG(0) < 22;
    c->r[3] = 0;
    if (ARG(1) != 0) {
        c->r[2] = 0x08E70000u;
        ARG(2) = *W(0x08E69344u);
        ARG(1) = ARG(2) >> (ARG(0) & 31);
        c->r[3] = ARG(1) & 1;
    }
    c->r[2] = c->r[3];
}

/* (a, b): 0x089EA1E8 (the list context, a, b). */
SFA_FUNC(089E84E4, list_colour_call) {
    c->r[2] = 0x08E70000u;
    c->r[7] = ARG(0);
    ARG(0) = *W(0x08E69348u);
    c->r[6] = c->r[5];
    c->r[5] = c->r[7];
    ra10_call(c, f_089EA1E8, 0x089E8504u);
}



/* (p): the display list at 0x08E69300 +72: the room left (+12 less the used +8 - +4) into *p when
 * p is set; its write position +8 returned. */
SFA_FUNC(089E798C, list_room_left) {
    ARG(2) = ARG(0);
    if (ARG(0) != 0) {
        c->r[2] = 0x08E69300u;
        ARG(1) = *W(c->r[2] + 72);
        c->r[3] = *W(ARG(1) + 4);
        c->r[9] = *W(ARG(1) + 8);
        c->r[8] = *W(ARG(1) + 12);
        ARG(0) = c->r[9] - c->r[3];
        c->r[2] = c->r[8] - ARG(0);
        *W(ARG(2)) = c->r[2];
    }
    c->r[10] = 0x08E69300u;
    ARG(2) = *W(c->r[10] + 72);
    c->r[2] = *W(ARG(2) + 8);
}



void f_089E8EE8(Cpu *c);

/* Tail of the primitive list (s0 the context, a2 its position): the 0xD3 state word (t3 << 10 |
 * t2 << 9 | t5 << 8 | 1), 0x089E8EE8 (the context, 6, 0x1280011C, a3, 0, t1), then a closing
 * 0xD3000000; s0 and ra restored, the 0x10 frame popped. */
SFA_FUNC(089E9588, list_primitive_d3_tail) {
    uint32_t ctx = c->r[16], p = c->r[6];
    *W(p) = (c->r[11] << 10 | c->r[10] << 9 | c->r[13] << 8) | 0xD3000001u;
    c->r[13] = p + 4;
    *W(ctx + 8) = p + 4;
    ARG(0) = ctx; c->r[5] = 6; c->r[6] = 0x1280011Cu; c->r[8] = 0;
    f_089E8EE8(c);
    c->r[10] = *W(ctx + 8);
    c->r[31] = *W(c->r[29] + 4);
    c->r[11] = 0xD3000000u;
    c->r[8] = c->r[10] + 4;
    *W(ctx + 8) = c->r[8];
    c->r[16] = *W(c->r[29]);
    *W(c->r[10]) = 0xD3000000u;
    c->r[29] += 0x10;
}



void f_089E7A2C(Cpu *c);
void f_089E7F38(Cpu *c);
void f_089E9BFC(Cpu *c);
void f_089EA17C(Cpu *c);
void f_089EA288(Cpu *c);

/* (a, v, w): the word at v1 + 4 / at 0x08E692D0 swapped for a1; the old value returned through
 * 0x089E7A2C. */
SFA_FUNC(089E7A34, word_swap_4) {
    ARG(2) = *W(c->r[3] + 4);
    *W(c->r[3] + 4) = ARG(1);
    f_089E7A2C(c);
}

SFA_FUNC(089E7A40, word_swap_92d0) {
    ARG(2) = *W(c->r[3] - 27952);
    *W(c->r[3] - 27952) = ARG(1);
    f_089E7A2C(c);
}

/* Tail of the draw state disable (s2 the context, s0 the state): 0x089E9BFC (+72), bit s0 of +68
 * cleared, then the end 0x089E7F38. */
SFA_FUNC(089E7F50, draw_state_bit_clear) {
    ARG(0) = *W(c->r[18] + 72);
    f_089E9BFC(c);
    c->r[9] = *W(c->r[18] + 68);
    c->r[12] = 1;
    c->r[11] = 1u << (c->r[16] & 31);
    c->r[10] = ~c->r[11];
    c->r[8] = c->r[9] & c->r[10];
    *W(c->r[18] + 68) = c->r[8];
    f_089E7F38(c);
}

/* (mode, ambient, diffuse, specular): 0x089EA17C (the list context, ...). */
SFA_FUNC(089E8580, list_material_call) {
    c->r[8] = 0x08E70000u;
    c->r[3] = ARG(0);
    ARG(0) = *W(0x08E69348u);
    c->r[2] = c->r[5];
    c->r[10] = c->r[6];
    c->r[29] -= 0x10;
    c->r[8] = c->r[7];
    c->r[5] = c->r[3];
    c->r[6] = c->r[2];
    *W(c->r[29]) = c->r[31];
    c->r[7] = c->r[10];
    f_089EA17C(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (ctx, on): the 0x9B command (1 for on, 0) at the context's position (0x089EA288). */
SFA_FUNC(089EA278, list_cmd_9b) {
    c->r[2] = *W(ARG(0) + 8);
    c->r[3] = ARG(1) != 0 ? 0x9B000000u : 0x9B000001u;
    f_089EA288(c);
}

