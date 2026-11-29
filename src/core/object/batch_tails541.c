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
void f_08912AF8(Cpu *c); void f_08920134(Cpu *c); void f_089203B4(Cpu *c); void f_08923E48(Cpu *c);
void f_0893476C(Cpu *c); void f_08934AC8(Cpu *c); void f_089380B8(Cpu *c); void f_089380FC(Cpu *c);
void f_08952D50(Cpu *c); void f_08952E18(Cpu *c); void f_08952FFC(Cpu *c); void f_089595A4(Cpu *c);
void f_08959890(Cpu *c); void f_0896BED8(Cpu *c); void f_0896C048(Cpu *c); void f_0896ED88(Cpu *c);
void f_0896EDF0(Cpu *c); void f_089B18F8(Cpu *c); void f_089B1BE4(Cpu *c); void f_089E3500(Cpu *c);
void f_089E63C0(Cpu *c); void f_089E7A2C(Cpu *c); void f_089E7F38(Cpu *c); void f_089E9BFC(Cpu *c);
void f_089EA17C(Cpu *c); void f_089EA288(Cpu *c); void f_089EB328(Cpu *c); void f_089EBE28(Cpu *c);
void f_089EC0E0(Cpu *c); void f_089ECECC(Cpu *c); void f_089ECF08(Cpu *c); void f_089EDEBC(Cpu *c);
void f_089EE17C(Cpu *c); void f_089EE1C0(Cpu *c); void f_089EE2EC(Cpu *c); void f_089EE3A0(Cpu *c);
void f_089EE418(Cpu *c); void f_089EE490(Cpu *c); void f_089EE508(Cpu *c); void f_089EE580(Cpu *c);
void f_089EE634(Cpu *c); void f_089EE670(Cpu *c); void f_089EE6AC(Cpu *c); void f_089EE6E8(Cpu *c);
void f_089EF688(Cpu *c); void f_089EF97C(Cpu *c); void f_089EFDE4(Cpu *c); void f_089EFE48(Cpu *c);
void f_089EFF00(Cpu *c); void f_089EFF40(Cpu *c); void f_089EFF8C(Cpu *c); void f_089EFFC8(Cpu *c);
void f_089F0004(Cpu *c); void f_089F007C(Cpu *c); void f_089F00C0(Cpu *c); void f_089F1C68(Cpu *c);
void f_089F2844(Cpu *c); void f_089F2F3C(Cpu *c); void f_089F7B80(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The voice library's state at 0x08AD80D0 (-1 before its start). */
#define VOICE_STATE 0x08AD80D0u

/* A checked library call: 0x80450001 (in register `err`) while the voice library is not
 * started; else fn in a 0x10 frame with ra at +0, its end `then` returning its result. */
static void checked_then(Cpu *c, int err, void (*fn)(Cpu *), uint32_t back, void (*then)(Cpu *)) {
    c->r[3] = 0x08AE0000u;
    uint32_t st = *W(VOICE_STATE);
    c->r[29] -= 0x10;
    c->r[2] = 0x80450000u;
    *W(c->r[29]) = c->r[31];
    c->r[err] = 0x80450001u;
    if (st == 0xFFFFFFFFu) {
        c->r[31] = *W(c->r[29]);
        c->r[2] = c->r[err];
        c->r[29] += 0x10;
        return;
    }
    c->r[31] = back; fn(c);
    then(c);
}
/* The same with the end inline: the result kept in `err`. */
static void checked_inline(Cpu *c, int err, void (*fn)(Cpu *), uint32_t back) {
    c->r[3] = 0x08AE0000u;
    uint32_t st = *W(VOICE_STATE);
    c->r[29] -= 0x10;
    c->r[2] = 0x80450000u;
    *W(c->r[29]) = c->r[31];
    c->r[err] = 0x80450001u;
    if (st != 0xFFFFFFFFu) { c->r[31] = back; fn(c); c->r[err] = c->r[2]; }
    c->r[31] = *W(c->r[29]);
    c->r[2] = c->r[err];
    c->r[29] += 0x10;
}

/* (v): 0x089E63C0 (v & 0xFFFF); 0. */
SFA_FUNC(08809FA8, sound_thread_start_call) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) &= 0xFFFF;
    c->r[31] = 0x08809FB8u; f_089E63C0(c);
    c->r[2] = 0;
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): with +290's 0x2 the counter +834 (+820 + 14) on and +842 4; then 0x08912AF8. */
SFA_FUNC(08912980, count834_then_2af8) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 290) & 2;
    *W(c->r[29] + 16) = c->r[31];
    int set = c->r[5] != 0;
    c->r[5] = ARG(0) + 0x334;
    if (set) {
        c->r[6] = (uint32_t)S16(c->r[5] + 14) + 1;
        c->r[7] = 4;
        *H(c->r[5] + 14) = (uint16_t)c->r[6];
        *H(c->r[5] + 22) = 4;
    }
    c->r[31] = 0x089129B4u; f_08912AF8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
/* (x): the +842 count down; past 0 the +834 counter cleared; then 0x08912AF8. */
SFA_FUNC(08912AAC, count842_then_2af8) {
    c->r[5] = ARG(0) + 0x334;
    c->r[6] = (uint32_t)S16(c->r[5] + 22) - 1;
    *H(c->r[5] + 22) = (uint16_t)c->r[6];
    c->r[6] &= 0x80;
    int past = c->r[6] != 0;
    if (past) *H(c->r[5] + 14) = 0;
    ra20_pick(c, !past, f_08912AF8, 0x08912AD8u, f_08912AF8, 0x08912AECu);
}

/* (x): a step pair picked by a flag. */
SFA_FUNC(089200F8, pick_192_20134) {
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    ra20_pick(c, c->r[5] != 0, f_08920134, 0x08920114u, f_089203B4, 0x08920128u);
}
SFA_FUNC(08934730, pick_192_3476c) {
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    ra20_pick(c, c->r[5] != 0, f_0893476C, 0x0893474Cu, f_08934AC8, 0x08934760u);
}
SFA_FUNC(0893807C, pick_7_380b8) {
    c->r[5] = *B(ARG(0) + 7);
    ra20_pick(c, c->r[5] != 0, f_089380B8, 0x08938098u, f_089380FC, 0x089380ACu);
}
SFA_FUNC(08959854, pick_7_59890) {
    c->r[5] = *B(ARG(0) + 7);
    ra20_pick(c, c->r[5] != 0, f_08959890, 0x08959870u, f_089595A4, 0x08959884u);
}
SFA_FUNC(0896ED4C, pick_7_6ed88) {
    c->r[5] = *B(ARG(0) + 7);
    ra20_pick(c, c->r[5] != 0, f_0896ED88, 0x0896ED68u, f_0896EDF0, 0x0896ED7Cu);
}
SFA_FUNC(089B1BA8, pick_7_b1be4) {
    c->r[5] = *B(ARG(0) + 7);
    ra20_pick(c, c->r[5] != 0, f_089B1BE4, 0x089B1BC4u, f_089B18F8, 0x089B1BD8u);
}
SFA_FUNC(0896BE9C, pick_193_6bed8) {
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *B(ARG(0) + 696) = 0;
    ra20_pick(c, c->r[5] != 0, f_0896BED8, 0x0896BEB8u, f_0896C048, 0x0896BECCu);
}
/* (x): +192 set: 0x08952FFC; else by +193 (+696 cleared) 0x08952E18 or 0x08952D50. */
SFA_FUNC(08952CF4, pick_192_193_52d50) {
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    if (c->r[5] != 0) { ra20_pick(c, 1, f_08952FFC, 0x08952D44u, f_08952FFC, 0x08952D44u); return; }
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *B(ARG(0) + 696) = 0;
    ra20_pick(c, c->r[5] != 0, f_08952D50, 0x08952D1Cu, f_08952E18, 0x08952D30u);
}

/* (x): the part +5 on, +0 2 and the owner's (+88) +228 cleared, then 0x08923E48. */
SFA_FUNC(08923E14, part_on_owner_clear) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 5) = (uint8_t)(*B(ARG(0) + 5) + 1);
    c->r[6] = 2;
    c->r[5] = *W(ARG(0) + 88);
    *B(ARG(0)) = 2;
    *W(c->r[29] + 16) = c->r[31];
    *W(c->r[5] + 228) = 0;
    c->r[31] = 0x08923E3Cu; f_08923E48(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* Tail (s0 the wanted size, s1 the entry): the entry's size product (0x089E3500) when its +48 is
 * s0 and its +28 clear, else -1; s0..s2 and ra restored. */
SFA_FUNC(089E34E8, entry_size_or_none) {
    c->r[2] = 0xFFFFFFFFu;
    if (*W(c->r[17] + 48) == c->r[16] && *W(c->r[17] + 28) == 0) { f_089E3500(c); return; }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (a, v, w): the word at v1 + 4 / at 0x08E692D0 swapped for a1; the old value returned through
 * 0x089E7A2C. */
SFA_FUNC(089E7A34, word_swap_4) {
    c->r[6] = *W(c->r[3] + 4);
    *W(c->r[3] + 4) = c->r[5];
    f_089E7A2C(c);
}
SFA_FUNC(089E7A40, word_swap_92d0) {
    c->r[6] = *W(c->r[3] - 27952);
    *W(c->r[3] - 27952) = c->r[5];
    f_089E7A2C(c);
}

/* Tail of the draw state disable (s2 the context, s0 the state): 0x089E9BFC (+72), bit s0 of +68
 * cleared, then the end 0x089E7F38. */
SFA_FUNC(089E7F50, draw_state_bit_clear) {
    ARG(0) = *W(c->r[18] + 72);
    c->r[31] = 0x089E7F58u; f_089E9BFC(c);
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
    c->r[31] = 0x089E85B0u; f_089EA17C(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (ctx, on): the 0x9B command (1 for on, 0) at the context's position (0x089EA288). */
SFA_FUNC(089EA278, list_cmd_9b) {
    c->r[2] = *W(ARG(0) + 8);
    c->r[3] = c->r[5] != 0 ? 0x9B000000u : 0x9B000001u;
    f_089EA288(c);
}

/* Tail of the channel release (t1 the channel): taken (+28 1) with +8 a1, +12 a2 and the rest
 * cleared; then 0 (0x089EB328). */
SFA_FUNC(089EB334, channel_take_set) {
    c->r[3] = 1;
    *W(c->r[7] + 28) = 1;
    *W(c->r[7] + 8) = c->r[5];
    *W(c->r[7] + 12) = c->r[6];
    *W(c->r[7] + 44) = 0;
    *W(c->r[7] + 32) = 0;
    *W(c->r[7] + 48) = 0;
    *W(c->r[7] + 52) = 0;
    *W(c->r[7] + 40) = 0;
    f_089EB328(c);
}
/* Tail of the channel rest: ra from +8, then the end 0x089EBE28. */
SFA_FUNC(089EBE24, channel_rest_end_ra) {
    c->r[31] = *W(c->r[29] + 8);
    f_089EBE28(c);
}
/* Tails of the channel rest: entry t0 (of a0 bytes) of the t2 + 0x2AE4 table, its +32 plus
 * 0x38 / 0x70 into the next 0x089EC0E0; or the lo product plus a0 with v1 less t1. */
SFA_FUNC(089EC0C8, channel_rest_next_38) {
    int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)ARG(0);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[14] = c->r[10] + 0x2AE4;
    c->r[6] = c->lo;
    c->r[2] = c->r[6] + c->r[14];
    c->r[8] = *W(c->r[2] + 32);
    c->r[3] = c->r[8] + 0x38;
    f_089EC0E0(c);
}
SFA_FUNC(089EC1A8, channel_rest_next_70) {
    int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)ARG(0);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[24] = c->r[10] + 0x2AE4;
    c->r[5] = c->lo;
    c->r[2] = c->r[5] + c->r[24];
    c->r[8] = *W(c->r[2] + 32);
    c->r[3] = c->r[8] + 0x70;
    f_089EC0E0(c);
}
SFA_FUNC(089EC314, channel_rest_next_lo) {
    c->r[2] = c->lo;
    c->r[3] = c->r[3] - c->r[9];
    c->r[2] = c->r[2] + ARG(0);
    f_089EC0E0(c);
}

/* The checked calls of the voice and sequence library. */
SFA_FUNC(089EDE94, checked_voice_1c68) { checked_then(c, 5, f_089F1C68, 0x089EDEBCu, f_089EDEBC); }
SFA_FUNC(089EE198, checked_voice_cf08) { checked_then(c, 5, f_089ECF08, 0x089EE1C0u, f_089EE1C0); }
SFA_FUNC(089EE2C4, checked_seq_state1) { checked_then(c, 5, f_089EF688, 0x089EE2ECu, f_089EE2EC); }
SFA_FUNC(089EE378, checked_seq_sum) { checked_then(c, 5, f_089EFF40, 0x089EE3A0u, f_089EE3A0); }
SFA_FUNC(089EE3F0, checked_seq_byte40) { checked_then(c, 5, f_089EF97C, 0x089EE418u, f_089EE418); }
SFA_FUNC(089EE468, checked_seq_byte42) { checked_then(c, 5, f_089EFF8C, 0x089EE490u, f_089EE490); }
SFA_FUNC(089EE4E0, checked_seq_byte41) { checked_then(c, 5, f_089EFFC8, 0x089EE508u, f_089EE508); }
SFA_FUNC(089EE558, checked_seq_byte43) { checked_then(c, 5, f_089F0004, 0x089EE580u, f_089EE580); }
SFA_FUNC(089EE60C, checked_seq_44_reset) { checked_then(c, 5, f_089F007C, 0x089EE634u, f_089EE634); }
SFA_FUNC(089EE648, checked_seq_44_low) { checked_then(c, 6, f_089EFE48, 0x089EE670u, f_089EE670); }
SFA_FUNC(089EE684, checked_seq_44_get) { checked_then(c, 6, f_089F00C0, 0x089EE6ACu, f_089EE6AC); }
SFA_FUNC(089EE6C0, checked_bank_byte1) { checked_then(c, 5, f_089F2844, 0x089EE6E8u, f_089EE6E8); }
SFA_FUNC(089EE33C, checked_seq_set20) { checked_inline(c, 6, f_089EFF00, 0x089EE364u); }
SFA_FUNC(089EE5D0, checked_seq_bit_clear) { checked_inline(c, 6, f_089EFDE4, 0x089EE5F8u); }

/* (v): a checked voice call keeping v in s0: 0x089ECECC (-1), then its end 0x089EE17C. */
SFA_FUNC(089EE14C, checked_voice_cecc) {
    c->r[3] = 0x08AE0000u;
    uint32_t st = *W(VOICE_STATE);
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[2] = 0x80450000u;
    c->r[16] = ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    *W(c->r[29] + 4) = c->r[31];
    c->r[5] = 0x80450001u;
    if (st == 0xFFFFFFFFu) {
        c->r[31] = *W(c->r[29] + 4);
        c->r[16] = *W(c->r[29]);
        c->r[2] = c->r[5];
        c->r[29] += 0x10;
        return;
    }
    c->r[31] = 0x089EE17Cu; f_089ECECC(c);
    f_089EE17C(c);
}

/* (): the word at 4, or the 0x08AD84DC one when it is clear (on through 0x089F2F3C). */
SFA_FUNC(089F2F24, lib_state_or_default) {
    c->r[2] = *W(4);
    if (c->r[2] != 0) { f_089F2F3C(c); return; }
    ARG(0) = 0x08AE0000u;
    c->r[2] = *W(0x08AD84DCu);
}
/* (): 0x089F7B80 on the reent at 0x08AD84DC. */
SFA_FUNC(089F7BB4, memalign_default) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08AE0000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = *W(0x08AD84DCu);
    c->r[31] = 0x089F7BC8u; f_089F7B80(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
