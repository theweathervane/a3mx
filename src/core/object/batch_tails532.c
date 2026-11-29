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

/* A return of v0 through register `via` (the original's move), popping a 0x10 frame with ra at
 * +0: the shared end of the checked sound and sequence calls. */
static void pop16_return(Cpu *c, int via) {
    c->r[via] = c->r[2];
    c->r[31] = *W(c->r[29]);
    c->r[2] = c->r[via];
    c->r[29] += 0x10;
}

/* One display-list word cmd | arg appended at the context's write position (tmp the original's
 * registers: the context in ctx, the position in pos). */
static void list_put(Cpu *c, int ctx, int pos, uint32_t word) {
    c->r[ctx] = *W(LIST_CTX);
    c->r[pos] = *W(c->r[ctx] + 8);
    c->r[2] = word;
    c->r[3] = c->r[pos] + 4;
    *W(c->r[pos]) = word;
    *W(c->r[ctx] + 8) = c->r[3];
}

/* Tail of the save start: the busy result 0xFFFFFF05. */
SFA_FUNC(089E3B64, save_start_busy) { c->r[2] = 0xFFFFFF05u; }
/* Tails of the stick check: none present. */
SFA_FUNC(089E3DE8, stick_present_none_a) { c->r[2] = 0; }
SFA_FUNC(089E3DF0, stick_present_none_b) { c->r[2] = 0; }
SFA_FUNC(089E3DF8, stick_present_none_c) { c->r[2] = 0; }
/* Tail of the stick check: nothing more to do. */
SFA_FUNC(089E3E70, stick_present_done) { (void)c; }
/* Tail of the save status fetch: the status byte at 0x08AD7CCD. */
SFA_FUNC(089E3E9C, save_status_byte) {
    ARG(0) = 0x08AD0000u;
    c->r[2] = *B(0x08AD7CCDu);
}

/* The stub library calls after 089E403C: each returns 0 or nothing. */
SFA_FUNC(089E4044, stub_zero_1) { c->r[2] = 0; }
SFA_FUNC(089E404C, stub_none_1) { (void)c; }
SFA_FUNC(089E4054, stub_zero_2) { c->r[2] = 0; }
SFA_FUNC(089E405C, stub_none_2) { (void)c; }
SFA_FUNC(089E4064, stub_zero_3) { c->r[2] = 0; }
SFA_FUNC(089E406C, stub_zero_4) { c->r[2] = 0; }
SFA_FUNC(089E4074, stub_none_3) { (void)c; }
SFA_FUNC(089E407C, stub_zero_5) { c->r[2] = 0; }
SFA_FUNC(089E4084, stub_zero_6) { c->r[2] = 0; }
SFA_FUNC(089E408C, stub_zero_7) { c->r[2] = 0; }
SFA_FUNC(089E4094, stub_zero_8) { c->r[2] = 0; }
SFA_FUNC(089E409C, stub_zero_9) { c->r[2] = 0; }
SFA_FUNC(089E40A4, stub_zero_10) { c->r[2] = 0; }
/* Another empty stub. */
SFA_FUNC(089E491C, stub_none_4) { (void)c; }

/* Tail of the music request run: its 0x20 frame (ra at +16) popped. */
SFA_FUNC(089E5B24, music_requests_end) {
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
/* Tail of the sound thread start: nothing more. */
SFA_FUNC(089E63C0, sound_thread_started) { (void)c; }
/* Tail of the sound start: the word at 0x08E692B0 cleared. */
SFA_FUNC(089E6880, sound_start_clear) {
    ARG(0) = 0x08E70000u;
    *W(0x08E692B0u) = 0;
}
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
    ARG(0) = 0x08E70000u;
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
    list_put(c, 6, 5, ARG(3) | c->r[8]);
}
/* The texture sync command 0xCC. */
SFA_FUNC(089E88F4, list_tex_sync) {
    ARG(2) = 0x08E70000u;
    list_put(c, 5, 4, 0xCC000000u);
}
/* The texture flush command 0xCB. */
SFA_FUNC(089E89A0, list_tex_flush) {
    ARG(2) = 0x08E70000u;
    list_put(c, 5, 4, 0xCB000000u);
}
/* (f): the depth test command 0xDE f. */
SFA_FUNC(089E8B34, list_depth_func) {
    c->r[8] = 0x08E70000u;
    ARG(3) = 0xDE000000u;
    list_put(c, 6, 5, ARG(0) | ARG(3));
}
/* (m): the depth mask command 0xE7 m. */
SFA_FUNC(089E8B58, list_depth_mask) {
    c->r[8] = 0x08E70000u;
    ARG(3) = 0xE7000000u;
    list_put(c, 6, 5, ARG(0) | ARG(3));
}
/* (op): the logic op command 0xE6 (op & 15). */
SFA_FUNC(089E8C30, list_logic_op) {
    c->r[9] = 0x08E70000u;
    ARG(3) = ARG(0) & 0xF;
    c->r[8] = 0xE6000000u;
    list_put(c, 6, 5, ARG(3) | c->r[8]);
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

/* Tails of the channel release: 0. */
SFA_FUNC(089EAF58, channel_release_zero_a) { c->r[3] = 0; c->r[2] = 0; }
SFA_FUNC(089EB208, channel_release_zero_b) { ARG(3) = 0; c->r[2] = 0; }
SFA_FUNC(089EB328, channel_release_zero_c) { ARG(3) = 0; c->r[2] = 0; }
SFA_FUNC(089EB3C4, channel_release_zero_d) { c->r[3] = 0; c->r[2] = 0; }
/* Tails of the channel rest. */
SFA_FUNC(089EBE28, channel_rest_end) {
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[29] += 0x10;
}
SFA_FUNC(089EC0E0, channel_rest_32_v1) { *W(c->r[2] + 32) = c->r[3]; }
SFA_FUNC(089EC3F0, channel_rest_32_sum) {
    ARG(1) = c->r[9] + c->r[10];
    *W(ARG(0) + 32) = ARG(1);
}
/* Tail of the voice key-off: a 0x10 frame popped. */
SFA_FUNC(089ECBE0, voice_key_off_end) { c->r[29] += 0x10; }
/* Tail: v1 returned, s0/s1 and ra restored, the 0x10 frame popped. */
SFA_FUNC(089ED40C, tail_ed33c_end) {
    c->r[31] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[2] = c->r[3];
    c->r[29] += 0x10;
}
SFA_FUNC(089EDEBC, tail_ede3c_end_a) { pop16_return(c, 5); }
SFA_FUNC(089EDEF8, tail_ede3c_end_b) { pop16_return(c, 6); }
/* Tail of the voice byte set: bit s0 of v0 returned, s0 and ra restored. */
SFA_FUNC(089EE17C, voice_bit_return) {
    ARG(0) = c->r[2] >> (c->r[16] & 31);
    ARG(1) = ARG(0) & 1;
    c->r[31] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[2] = ARG(1);
    c->r[29] += 0x10;
}
SFA_FUNC(089EE1C0, voice_byte99_end_a) { pop16_return(c, 5); }
SFA_FUNC(089EE1FC, voice_byte99_end_b) { pop16_return(c, 7); }
SFA_FUNC(089EE2EC, sequence_start_end) { pop16_return(c, 5); }
SFA_FUNC(089EE3A0, sequence_stop_end_a) { pop16_return(c, 5); }
SFA_FUNC(089EE3DC, sequence_stop_end_b) { pop16_return(c, 6); }
SFA_FUNC(089EE418, sequence_stop_end_c) { pop16_return(c, 5); }
SFA_FUNC(089EE454, sequence_stop_end_d) { pop16_return(c, 6); }
SFA_FUNC(089EE490, sequence_stop_end_e) { pop16_return(c, 5); }
SFA_FUNC(089EE4CC, sequence_stop_end_f) { pop16_return(c, 6); }
SFA_FUNC(089EE508, sequence_stop_end_g) { pop16_return(c, 5); }
SFA_FUNC(089EE544, sequence_stop_end_h) { pop16_return(c, 6); }
SFA_FUNC(089EE580, sequence_stop_end_i) { pop16_return(c, 5); }
SFA_FUNC(089EE634, record_state_end_a) { pop16_return(c, 5); }
SFA_FUNC(089EE670, record_state_end_b) { pop16_return(c, 6); }
SFA_FUNC(089EE6AC, record_state_end_c) { pop16_return(c, 6); }
SFA_FUNC(089EE6E8, record_state_end_d) { pop16_return(c, 5); }
/* (a, b, d, v): v returned. */
SFA_FUNC(089EF228, tail_ef194_return_a3) { c->r[2] = ARG(3); }
/* An empty stub. */
SFA_FUNC(089F2F3C, stub_none_5) { (void)c; }
/* Tail of memalign: the arena 0x08AD89D4. */
SFA_FUNC(089F7B80, malloc_arena) { c->r[2] = 0x08AD89D4u; }
/* Tail of the malloc unlock: the pair at 0x08AD8A28 + 8 * (t4 < 0) returned in v0/v1, the 0x30
 * frame popped. */
SFA_FUNC(089F7F94, malloc_pair_return) {
    ARG(0) = (c->r[12] >> 31) << 3;
    ARG(1) = 0x08AD8A28u;
    ARG(0) += ARG(1);
    c->r[3] = *W(ARG(0) + 4);
    c->r[2] = *W(ARG(0));
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}
/* Tail of mbtowc: *s4 = 0, 1 returned, s0..s5 and ra restored, the 0x30 frame popped. */
SFA_FUNC(089F9128, mbtowc_one) {
    *W(c->r[20]) = 0;
    c->r[2] = 1;
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 20 + 4 * k);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}
