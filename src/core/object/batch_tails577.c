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
void f_08804460(Cpu *c); void f_08804538(Cpu *c); void f_08805B14(Cpu *c); void f_08805B1C(Cpu *c);
void f_08806860(Cpu *c); void f_0880A534(Cpu *c); void f_0880B3A8(Cpu *c); void f_089E3E00(Cpu *c);
void f_089E9890(Cpu *c); void f_089E9934(Cpu *c); void f_089E9AB4(Cpu *c); void f_089EA344(Cpu *c);
void f_089EA7E4(Cpu *c); void f_089EBAF0(Cpu *c); void f_089EC5BC(Cpu *c); void f_089EE7E0(Cpu *c);
void f_089F1584(Cpu *c); void f_089F2570(Cpu *c); void f_089F2898(Cpu *c); void f_089F2928(Cpu *c);

/* Branch pieces of the boot code's thread start: a0 set goes on at 0x08804460, else 0x08804538. */
SFA_FUNC(08804530, boot_branch_a0) {
    if (ARG(0) != 0) { f_08804460(c); return; }
    f_08804538(c);
}
/* The boot code's result (v0) as the argument of 0x08804460. */
SFA_FUNC(08804540, boot_result_on_a) { ARG(0) = c->r[2]; f_08804460(c); }
SFA_FUNC(08804550, boot_result_on_b) { ARG(0) = c->r[2]; f_08804460(c); }

/* 0x08806860, then on at 0x08805B14. */
SFA_FUNC(08805B0C, boot_call_6860) {
    c->r[31] = 0x08805B14u; f_08806860(c);
    f_08805B14(c);
}
/* a0 == a1 goes to the 0x08806860 step (0x08805B0C), else on at 0x08805B1C. */
SFA_FUNC(08805B04, boot_compare_step) {
    if (ARG(0) != c->r[5]) { f_08805B1C(c); return; }
    f_08805B0C(c);
}

/* A loop's end test: t3 == t2 returns, else the next pass (0x0880A534). */
SFA_FUNC(0880A52C, loop_end_t3_t2) {
    if (c->r[11] == c->r[10]) return;
    f_0880A534(c);
}

/* The next scale step: t0 *= s3, then on at 0x0880B3A8. */
SFA_FUNC(0880B398, scale_multiply) {
    int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)c->r[19];
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    c->r[8] = c->lo;
    f_0880B3A8(c);
}
/* A scale step: a0 = s0 / a0, then on at 0x0880B398. */
SFA_FUNC(0880B388, scale_divide) {
    DIV(c, c->r[16], ARG(0));
    ARG(0) = c->lo;
    f_0880B398(c);
}

/* 0x089E3E00 in a 0x10 frame. */
SFA_FUNC(08816AC8, call_089E3E00) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x08816AD8u; f_089E3E00(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* A colour pack step: v0 |= v1 << 5, t4 >>= 3, then on at 0x089EA7E4. */
SFA_FUNC(089EA7D8, pack_colour_step) {
    ARG(0) = c->r[3] << 5;
    c->r[2] |= ARG(0);
    c->r[12] = (uint32_t)((int32_t)c->r[12] >> 3);
    f_089EA7E4(c);
}

/* A voice loop's body: 0x089EC5BC (s1, s5, the voice's +12212 word), s1 on, then the loop
 * test 0x089EBAF0. */
SFA_FUNC(089EBB5C, voice_loop_body) {
    c->r[6] = *W(c->r[3] + 12212);
    ARG(0) = c->r[17];
    c->r[5] = c->r[21];
    c->r[31] = 0x089EBB6Cu; f_089EC5BC(c);
    c->r[17]++;
    f_089EBAF0(c);
}

/* A file loop's body: 0x089F2928 (with the s7 + 0x4510 / s6 + 0x52B4 tables and s1), the
 * result's +1 byte set to s5, 0x089F2898 on it, t5 the s3 +17672 word, then the loop
 * 0x089F1584. */
SFA_FUNC(089F15D8, file_loop_body) {
    c->r[6] = c->r[23] + 0x4510;
    c->r[7] = c->r[22] + 0x52B4;
    c->r[8] = c->r[17];
    c->r[31] = 0x089F15E8u; f_089F2928(c);
    *B(c->r[2] + 1) = (uint8_t)c->r[21];
    ARG(0) = c->r[2];
    c->r[31] = 0x089F15F4u; f_089F2898(c);
    c->r[13] = *W(c->r[19] + 17672);
    f_089F1584(c);
}

/* (a0): the list context's (0x08E69348) +92 set to a0, then 0x089E9890 with its +84 / +88. */
SFA_FUNC(089E8404, list_set_92_call) {
    c->r[29] -= 0x10;
    c->r[3] = 0x08E70000u;
    uint32_t ctx = *W(0x08E69348u);
    c->r[6] = ctx;
    *W(c->r[29]) = c->r[31];
    c->r[2] = ARG(0);
    c->r[7] = ARG(0);
    *W(ctx + 92) = c->r[2];
    ARG(0) = ctx;
    c->r[5] = *W(ctx + 84);
    c->r[6] = *W(ctx + 88);
    c->r[31] = 0x089E8430u; f_089E9890(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (a0, a1): 0x089E9934 on the list context. */
SFA_FUNC(089E86DC, list_call_9934) {
    c->r[3] = 0x08E70000u;
    c->r[7] = *W(0x08E69348u);
    c->r[2] = ARG(0);
    c->r[29] -= 0x10;
    c->r[6] = c->r[5];
    ARG(0) = c->r[7];
    *W(c->r[29]) = c->r[31];
    c->r[5] = c->r[2];
    c->r[31] = 0x089E8700u; f_089E9934(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (a0, a1, a2): 0x089EA344 on the list context. */
SFA_FUNC(089E870C, list_call_a344) {
    c->r[7] = 0x08E70000u;
    c->r[3] = ARG(0);
    ARG(0) = *W(0x08E69348u);
    c->r[2] = c->r[5];
    c->r[29] -= 0x10;
    c->r[7] = c->r[6];
    c->r[5] = c->r[3];
    *W(c->r[29]) = c->r[31];
    c->r[6] = c->r[2];
    c->r[31] = 0x089E8734u; f_089EA344(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (a0): 0x089E9AB4 on the list context. */
SFA_FUNC(089E8A80, list_call_9ab4) {
    c->r[3] = 0x08E70000u;
    c->r[6] = *W(0x08E69348u);
    c->r[29] -= 0x10;
    c->r[5] = ARG(0);
    *W(c->r[29]) = c->r[31];
    ARG(0) = c->r[6];
    c->r[31] = 0x089E8A9Cu; f_089E9AB4(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (a0..a3, t0, t1): the image draw 0x089EE7E0 with the alpha pair (0xFF, a3) and t1 stacked:
 * the fixed-colour variants of two callers. A 0x20 frame keeping ra. */
SFA_FUNC(089EDDAC, image_draw_alpha_a) {
    c->r[29] -= 0x20;
    c->r[3] = c->r[9];
    c->r[11] = c->r[8];
    c->r[9] = 0;
    c->r[8] = c->r[7];
    c->r[10] = 0;
    c->r[7] = 0xFF;
    *W(c->r[29] + 16) = c->r[31];
    *W(c->r[29]) = c->r[3];
    c->r[31] = 0x089EDDD4u; f_089EE7E0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089EDDE0, image_draw_alpha_b) {
    c->r[29] -= 0x20;
    c->r[3] = c->r[9];
    c->r[11] = c->r[8];
    c->r[9] = c->r[7];
    c->r[8] = 0xFF;
    c->r[7] = 0xFF;
    c->r[10] = 0;
    *W(c->r[29] + 16) = c->r[31];
    *W(c->r[29]) = c->r[3];
    c->r[31] = 0x089EDE08u; f_089EE7E0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (): the voice state (0x08AD80D0, -1 before the sound library starts): 0 when not started,
 * else 0x089F2570's answer. */
SFA_FUNC(089EDE5C, voice_state_query) {
    c->r[3] = 0x08AE0000u;
    c->r[6] = *W(0x08AD80D0u);
    c->r[29] -= 0x10;
    c->r[5] = 0xFFFFFFFFu;
    *W(c->r[29]) = c->r[31];
    ARG(0) = 0;
    if (c->r[6] != c->r[5]) {
        c->r[31] = 0x089EDE80u; f_089F2570(c);
        ARG(0) = c->r[2];
    }
    c->r[31] = *W(c->r[29]);
    c->r[2] = ARG(0);
    c->r[29] += 0x10;
}
