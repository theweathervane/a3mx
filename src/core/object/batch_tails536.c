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
void f_088043D8(Cpu *c); void f_088351E0(Cpu *c); void f_0883A754(Cpu *c); void f_0883DF50(Cpu *c);
void f_08876678(Cpu *c); void f_08876744(Cpu *c); void f_088CBF44(Cpu *c); void f_089576E4(Cpu *c);
void f_089E1D24(Cpu *c); void f_089E2004(Cpu *c); void f_089E7E34(Cpu *c); void f_089E7E8C(Cpu *c);
void f_089E8010(Cpu *c); void f_089E89EC(Cpu *c); void f_089E8A28(Cpu *c); void f_089EA70C(Cpu *c);
void f_089F1808(Cpu *c);

/* The texture the last record bound: its address at 0x08AD7EA0, its format at 0x08AD7EA4. */
#define TEX_LAST 0x08AD7EA0u
#define TEX_LAST_FORMAT 0x08AD7EA4u

/* A record's texture (+4, format +24, palette +25 into the 0x08AD7EB8 table) bound unless it is
 * the one already bound (`format` the caller's copy of +24): 0x089E89EC (the palette, 0, 0xFF,
 * 0), then 0x089E8A28 (mode, the texture). */
static void record_texture_bind(Cpu *c, uint32_t rec, uint32_t format, uint32_t mode, uint32_t ra) {
    uint32_t tex = *W(rec + 4);
    if (*B(TEX_LAST_FORMAT) == format && *W(TEX_LAST) == tex) return;
    *W(TEX_LAST) = tex;
    *B(TEX_LAST_FORMAT) = *B(rec + 24);
    ARG(0) = *W(0x08AD7EB8u + ((uint32_t)*B(rec + 25) << 2));
    c->r[5] = 0; c->r[6] = 0xFF; c->r[7] = 0;
    c->r[31] = ra; f_089E89EC(c);
    ARG(0) = mode; c->r[5] = *W(rec + 4);
    c->r[31] = ra + 0xC; f_089E8A28(c);
}

/* The end of the textured record draw (s0 the record): the state 4 on or off by +12, the +16
 * vertices at +0 as a strip of type 0x80011E; s0 and ra restored, the 0x30 frame popped. */
static void textured_end(Cpu *c) {
    uint32_t rec = c->r[16];
    ARG(0) = 4;
    if (*W(rec + 12) != 0) { c->r[31] = 0x089E528Cu; f_089E7E34(c); }
    else { c->r[31] = 0x089E52A0u; f_089E7E8C(c); }
    c->r[6] = *W(rec + 16);
    c->r[16] = *W(rec);
    ARG(0) = 4; c->r[5] = 0x0080011Eu; c->r[7] = 0; c->r[8] = c->r[16];
    c->r[31] = 0x089E52C4u; f_089E8010(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* The end of the flagged record draw (s0 the record, s1 its vertex type): the state 4 by +12's
 * 0x40, the +16 vertices at +0 as a strip (5) or list (2) by +12's 0x20; s0, s1 and ra restored,
 * the 0x30 frame popped. */
static void flagged_end(Cpu *c) {
    uint32_t rec = c->r[16];
    ARG(0) = 4;
    if (*W(rec + 12) & 0x40) { c->r[31] = 0x089E54C4u; f_089E7E34(c); }
    else { c->r[31] = 0x089E54E0u; f_089E7E8C(c); }
    uint32_t strip = *W(rec + 12) & 0x20;
    c->r[6] = *W(rec + 16);
    c->r[16] = *W(rec);
    ARG(0) = strip ? 5 : 2; c->r[5] = c->r[17]; c->r[7] = 0; c->r[8] = c->r[16];
    c->r[31] = strip ? 0x089E5510u : 0x089E552Cu; f_089E8010(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* Tails of 089E50D4's textured record draw (s0 the record, a0 its format): the texture bound
 * for formats under 2 (mode 1 for format 0, 0x10 otherwise), then the end. */
SFA_FUNC(089E5194, textured_draw_tail_format) {
    uint32_t format = ARG(0);
    if ((int32_t)format < 2) record_texture_bind(c, c->r[16], format, 0x10, 0x089E526Cu);
    textured_end(c);
}
SFA_FUNC(089E51A8, textured_draw_tail_format0) {
    record_texture_bind(c, c->r[16], ARG(0), 1, 0x089E5200u);
    textured_end(c);
}
SFA_FUNC(089E5214, textured_draw_tail_format1) {
    record_texture_bind(c, c->r[16], ARG(0), 0x10, 0x089E526Cu);
    textured_end(c);
}

/* Tails of 089E52D4's flagged record draw, the same way. */
SFA_FUNC(089E53B8, flagged_draw_tail_format) {
    uint32_t format = ARG(0);
    if ((int32_t)format < 2) record_texture_bind(c, c->r[16], format, 0x10, 0x089E5490u);
    flagged_end(c);
}
SFA_FUNC(089E53CC, flagged_draw_tail_format0) {
    record_texture_bind(c, c->r[16], ARG(0), 1, 0x089E5424u);
    flagged_end(c);
}
SFA_FUNC(089E5438, flagged_draw_tail_format1) {
    record_texture_bind(c, c->r[16], ARG(0), 0x10, 0x089E5490u);
    flagged_end(c);
}

/* A call to fn in a fresh frame of `size` bytes keeping ra at `at`. */
static void framed_call(Cpu *c, uint32_t size, uint32_t at, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= size;
    *W(c->r[29] + at) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29] + at);
    c->r[29] += size;
}

/* Tail of the io open: on with t4 2. */
SFA_FUNC(08804420, io_open_mode2) { c->r[12] = 2; f_088043D8(c); }
/* Plain calls of one routine each. */
SFA_FUNC(08837DFC, call_cbf44) { framed_call(c, 0x20, 16, f_088CBF44, 0x08837E0Cu); }
SFA_FUNC(0883C30C, call_3df50_0) { ARG(0) = 0; framed_call(c, 0x20, 16, f_0883DF50, 0x0883C31Cu); }
SFA_FUNC(08848614, call_351e0) { framed_call(c, 0x10, 0, f_088351E0, 0x08848624u); }
SFA_FUNC(088CC540, call_3a754) { framed_call(c, 0x20, 16, f_0883A754, 0x088CC550u); }
SFA_FUNC(088F15EC, call_76678_a) { framed_call(c, 0x20, 16, f_08876678, 0x088F15FCu); }
SFA_FUNC(088F1608, call_76744_a) { framed_call(c, 0x20, 16, f_08876744, 0x088F1618u); }
SFA_FUNC(08900AF4, call_76678_b) { framed_call(c, 0x20, 16, f_08876678, 0x08900B04u); }
SFA_FUNC(08900B10, call_76744_b) { framed_call(c, 0x20, 16, f_08876744, 0x08900B20u); }
SFA_FUNC(08965E6C, call_76678_c) { framed_call(c, 0x20, 16, f_08876678, 0x08965E7Cu); }
SFA_FUNC(08965E88, call_76744_c) { framed_call(c, 0x20, 16, f_08876744, 0x08965E98u); }
SFA_FUNC(08980A6C, call_76678_d) { framed_call(c, 0x20, 16, f_08876678, 0x08980A7Cu); }
SFA_FUNC(08980A88, call_76744_d) { framed_call(c, 0x20, 16, f_08876744, 0x08980A98u); }
SFA_FUNC(0899D558, call_76678_e) { framed_call(c, 0x20, 16, f_08876678, 0x0899D568u); }
SFA_FUNC(0899D574, call_76744_e) { framed_call(c, 0x20, 16, f_08876744, 0x0899D584u); }
SFA_FUNC(089A5518, call_76678_f) { framed_call(c, 0x20, 16, f_08876678, 0x089A5528u); }
SFA_FUNC(089A5534, call_76744_f) { framed_call(c, 0x20, 16, f_08876744, 0x089A5544u); }
SFA_FUNC(089E7B50, call_ea70c) { framed_call(c, 0x10, 0, f_089EA70C, 0x089E7B60u); }

/* (x): x's +78 cleared / set to 0x10, then 0x089576E4. */
SFA_FUNC(08957268, mode78_clear_run) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 78) = 0;
    c->r[31] = 0x08957278u; f_089576E4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(08957284, mode78_set10_run) {
    c->r[29] -= 0x20;
    c->r[5] = 0x10;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 78) = 0x10;
    c->r[31] = 0x08957298u; f_089576E4(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* 0x089E2004 in a 0x10 frame, then on at 0x089E1D24 (which pops it). */
SFA_FUNC(089E1D14, polygon_queue_flush_then_on) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x089E1D24u; f_089E2004(c);
    f_089E1D24(c);
}

/* Tail: the product of the two words at s1's +1488 entry returned; s0..s2 and ra restored. */
SFA_FUNC(089E3500, entry_size_product) {
    uint32_t p = *W(c->r[17] + 1488);
    int64_t m = (int64_t)(int32_t)*W(p + 4) * (int32_t)*W(p);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[2] = c->lo;
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* Tail: with a1's top bit set the word at 0x08AD7CD4 cleared; 0. */
SFA_FUNC(089E3EE4, save_flag_clear) {
    ARG(0) = 0x08AD0000u;
    if (c->r[5] & 0x80000000u) *W(0x08AD7CD4u) = 0;
    c->r[2] = 0;
}

/* Tail of the channel rest: entry t0 (of a1 bytes each) of the t2 + 0x2AE4 table has its +28 and
 * +32 cleared. */
SFA_FUNC(089EC14C, channel_entry_clear) {
    int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)c->r[5];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[12] = c->r[10] + 0x2AE4;
    c->r[11] = c->lo;
    c->r[10] = c->r[11] + c->r[12];
    *W(c->r[10] + 28) = 0;
    *W(c->r[10] + 32) = 0;
}

/* Tail of the next-voice start: 0x089F1808 (a0, sp + 16); its result, or s0 when it is not
 * negative, returned; s0..s2 and ra restored, the 0x80 frame popped. */
SFA_FUNC(089EE850, next_voice_result) {
    c->r[5] = c->r[29] + 0x10;
    c->r[31] = 0x089EE858u; f_089F1808(c);
    int32_t r = (int32_t)c->r[2];
    c->r[10] = r < 0;
    c->r[12] = r < 0 ? c->r[2] : c->r[16];
    c->r[31] = *W(c->r[29] + 124);
    c->r[18] = *W(c->r[29] + 120);
    c->r[17] = *W(c->r[29] + 116);
    c->r[16] = *W(c->r[29] + 112);
    c->r[2] = c->r[12];
    c->r[29] += 0x80;
}
