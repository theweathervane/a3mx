/* Small routines that no scenario reaches, in the handful of shapes they share, one line each:
 * empty ones, constants, a call inside a frame, a counter one up, a test of a field, a choice of two
 * calls by a field's sign or bit, a row of words cleared. Written from the translations by matching
 * each shape exactly; the helpers below leave the registers as the originals leave them. Checked
 * with the snapshot test (snaptest.c) from a fight's state. The names carry the address until the
 * object each belongs to is named.
 */
#include "step.h"
#include "../guest_mem.h"

/* f, called inside a 0x20 frame that keeps the return address at +16; `back` is where it returns. */
static void call_framed(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back;
    f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The byte (half-word) at a0 + off one up; the new value is left in a1, not cut to the field. */
static void byte_up(Cpu *c, uint32_t off) { c->r[5] = *B(ARG(0) + off) + 1u; *B(ARG(0) + off) = (uint8_t)c->r[5]; }
static void half_up(Cpu *c, uint32_t off) { c->r[5] = *H(ARG(0) + off) + 1u; *H(ARG(0) + off) = (uint16_t)c->r[5]; }

/* 1 when the signed byte at a0 + flag is clear and the signed half-word at a0 + value is at least
   `least`, else 0. */
static void clear_and_at_least(Cpu *c, uint32_t flag, uint32_t value, int32_t least) {
    gaddr obj = ARG(0);
    c->r[5] = (uint32_t)S8(obj + flag);
    c->r[2] = 0;
    if (c->r[5] != 0) return;
    c->r[4] = (int32_t)S16(obj + value) < least;
    if (c->r[4] != 0) return;
    c->r[2] = 1;
}

/* One of two calls (each in its frame, call_framed) by the signed byte at a0 + off: `neg` when it is
   below zero, `pos` otherwise; by_bit: `set` when the byte, sign-extended, has `bit`. The byte (or
   its bit) is left in a1. */
static void by_sign(Cpu *c, uint32_t off, GuestFn neg, uint32_t back_neg, GuestFn pos, uint32_t back_pos) {
    c->r[5] = (uint32_t)S8(ARG(0) + off);
    if ((int32_t)c->r[5] < 0) call_framed(c, neg, back_neg);
    else call_framed(c, pos, back_pos);
}
static void by_bit(Cpu *c, uint32_t off, uint32_t bit, GuestFn set, uint32_t back_set, GuestFn clear, uint32_t back_clear) {
    c->r[5] = (uint32_t)S8(ARG(0) + off) & bit;
    if (c->r[5] != 0) call_framed(c, set, back_set);
    else call_framed(c, clear, back_clear);
}

/* `count` words from a0 + off cleared (the original's loop leaves a0 = count, a1 past the last
   word, a2 and a3 zero). */
static void clear_words(Cpu *c, uint32_t off, int32_t count) {
    gaddr p = ARG(0) + off;
    for (int32_t i = 0; i < count; i++, p += 4) *W(p) = 0;
    c->r[4] = (uint32_t)count; c->r[5] = p; c->r[6] = 0; c->r[7] = 0;
}

/* The byte at a0 + off one up (the new value in a2, not cut), then f with a1 = arg. */
static void up_then_call(Cpu *c, uint32_t off, uint32_t arg, GuestFn f, uint32_t back) {
    c->r[6] = *B(ARG(0) + off) + 1u;
    *B(ARG(0) + off) = (uint8_t)c->r[6];
    c->r[5] = arg;
    call_framed(c, f, back);
}

/* The byte at a0 + off set to `value` (left in a1 too), then f with a1 = arg. */
static void set_then_call(Cpu *c, uint32_t off, uint32_t value, uint32_t arg, GuestFn f, uint32_t back) {
    c->r[5] = value;
    *B(ARG(0) + off) = (uint8_t)value;
    c->r[5] = arg;
    call_framed(c, f, back);
}

/* Two calls on the object (kept in s0, saved at +16 with the return address at +20 of a 0x20
   frame); the first returns to `back`, the second 8 further on. */
static void two_calls(Cpu *c, GuestFn first, GuestFn second, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = back; first(c);
    ARG(0) = c->r[16]; c->r[31] = back + 8; second(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* By the signed byte at a0 + off (left in a1): below zero, `neg_a` then `neg_b` (the second
   returning 8 after `back_neg`), otherwise `pos`; the object kept in s0 as in two_calls. */
static void by_sign_two(Cpu *c, uint32_t off, GuestFn neg_a, GuestFn neg_b, uint32_t back_neg, GuestFn pos, uint32_t back_pos) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + off);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        c->r[31] = back_neg; neg_a(c);
        ARG(0) = c->r[16]; c->r[31] = back_neg + 8; neg_b(c);
    } else {
        c->r[31] = back_pos; pos(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* The byte at a0 + off one up (left in a1, not cut), the signed byte at a0 + src copied to
   a0 + dst (left in a2), then f with a1 = 0. */
static void up_copy_call(Cpu *c, uint32_t off, uint32_t src, uint32_t dst, GuestFn f, uint32_t back) {
    c->r[5] = *B(ARG(0) + off) + 1u;
    c->r[6] = (uint32_t)S8(ARG(0) + src);
    *B(ARG(0) + off) = (uint8_t)c->r[5];
    *B(ARG(0) + dst) = (uint8_t)c->r[6];
    c->r[5] = 0;
    call_framed(c, f, back);
}

/* While the signed half-word at a1 + val is below the byte at a0 + lim, the object's step: the
   handler its table holds for the byte at a0 + st, called with a0 and a1 (the handler left in a2),
   then f on the object, returning 8 after `back`; otherwise the byte at a0 + fld becomes `to`
   (left in a0). The object is kept in s0 as in two_calls. */
static void step_while_below(Cpu *c, uint32_t lim, uint32_t val, uint32_t st, gaddr table, uint32_t back,
                             GuestFn f, uint32_t fld, uint32_t to) {
    gaddr obj = ARG(0), other = ARG(1);
    c->r[29] -= 0x20;
    c->r[6] = *B(obj + lim);
    c->r[7] = (uint32_t)S16(other + val);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = obj;
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[6] != 0) {
        ARG(1) = other;
        gaddr handler = *W(table + *B(obj + st) * 4u);
        c->r[6] = handler;
        ARG(0) = obj; c->r[31] = back; rt_call_indirect(c, handler);
        ARG(0) = c->r[16]; c->r[31] = back + 8; f(c);
    } else {
        ARG(0) = to;
        *B(c->r[16] + fld) = (uint8_t)to;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

void f_08821424(Cpu *c); void f_088215C4(Cpu *c); void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c);
void f_088230F4(Cpu *c); void f_0882319C(Cpu *c); void f_088231C8(Cpu *c); void f_088231F4(Cpu *c);
void f_08823220(Cpu *c); void f_08823278(Cpu *c); void f_088233BC(Cpu *c); void f_088243B4(Cpu *c);
void f_08831B34(Cpu *c); void f_0886163C(Cpu *c); void f_08861674(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_088623BC(Cpu *c); void f_08862DF8(Cpu *c); void f_0886469C(Cpu *c);
void f_08864740(Cpu *c); void f_0886A530(Cpu *c); void f_0886D678(Cpu *c); void f_0886DDCC(Cpu *c);
void f_0886DEC8(Cpu *c); void f_08876520(Cpu *c); void f_088768F0(Cpu *c); void f_0887B1A8(Cpu *c);
void f_0887DF88(Cpu *c); void f_088D3218(Cpu *c); void f_088D32C8(Cpu *c); void f_088D3A80(Cpu *c);
void f_088D3C88(Cpu *c); void f_088D3EC0(Cpu *c); void f_088F6160(Cpu *c); void f_0890DAA8(Cpu *c);
void f_0890DAC8(Cpu *c); void f_0890DB44(Cpu *c); void f_0891E914(Cpu *c); void f_0893202C(Cpu *c);
void f_089A0308(Cpu *c); void f_089B298C(Cpu *c); void f_089B29F8(Cpu *c); void f_089B58B4(Cpu *c);
void f_089B7598(Cpu *c); void f_089B9DB8(Cpu *c); void f_089C1284(Cpu *c); void f_089C791C(Cpu *c);
void f_089E1618(Cpu *c); void f_4(Cpu *c);

/* nothing */
SFA_FUNC(08804E60, nothing_08804E60) { (void)c; }
SFA_FUNC(088059C8, nothing_088059C8) { (void)c; }
SFA_FUNC(088059D0, nothing_088059D0) { (void)c; }
SFA_FUNC(088059D8, nothing_088059D8) { (void)c; }
SFA_FUNC(088059E0, nothing_088059E0) { (void)c; }
SFA_FUNC(08805AB8, nothing_08805AB8) { (void)c; }
SFA_FUNC(08806FD0, nothing_08806FD0) { (void)c; }
SFA_FUNC(08806FD8, nothing_08806FD8) { (void)c; }
SFA_FUNC(08806FE0, nothing_08806FE0) { (void)c; }
SFA_FUNC(08807414, nothing_08807414) { (void)c; }
SFA_FUNC(0880774C, nothing_0880774C) { (void)c; }
SFA_FUNC(08807754, nothing_08807754) { (void)c; }
SFA_FUNC(08807EF8, nothing_08807EF8) { (void)c; }
SFA_FUNC(08807F10, nothing_08807F10) { (void)c; }
SFA_FUNC(08808400, nothing_08808400) { (void)c; }
SFA_FUNC(0880AABC, nothing_0880AABC) { (void)c; }
SFA_FUNC(0880AE78, nothing_0880AE78) { (void)c; }
SFA_FUNC(0880AE80, nothing_0880AE80) { (void)c; }
SFA_FUNC(0880AE88, nothing_0880AE88) { (void)c; }
SFA_FUNC(0880AE90, nothing_0880AE90) { (void)c; }
SFA_FUNC(0880AE98, nothing_0880AE98) { (void)c; }
SFA_FUNC(0880AEA0, nothing_0880AEA0) { (void)c; }
SFA_FUNC(08813ABC, nothing_08813ABC) { (void)c; }
SFA_FUNC(08814318, nothing_08814318) { (void)c; }
SFA_FUNC(08814B3C, nothing_08814B3C) { (void)c; }
SFA_FUNC(08814B44, nothing_08814B44) { (void)c; }
SFA_FUNC(08814B80, nothing_08814B80) { (void)c; }
SFA_FUNC(08815788, nothing_08815788) { (void)c; }
SFA_FUNC(08815790, nothing_08815790) { (void)c; }
SFA_FUNC(08815798, nothing_08815798) { (void)c; }
SFA_FUNC(08818E54, nothing_08818E54) { (void)c; }
SFA_FUNC(0881913C, nothing_0881913C) { (void)c; }
SFA_FUNC(08821B64, nothing_08821B64) { (void)c; }
SFA_FUNC(088232FC, nothing_088232FC) { (void)c; }
SFA_FUNC(08828C28, nothing_08828C28) { (void)c; }
SFA_FUNC(08828C38, nothing_08828C38) { (void)c; }
SFA_FUNC(0882DB08, nothing_0882DB08) { (void)c; }
SFA_FUNC(08833060, nothing_08833060) { (void)c; }
SFA_FUNC(08838644, nothing_08838644) { (void)c; }
SFA_FUNC(0883AC88, nothing_0883AC88) { (void)c; }
SFA_FUNC(0883F11C, nothing_0883F11C) { (void)c; }
SFA_FUNC(0883F17C, nothing_0883F17C) { (void)c; }
SFA_FUNC(0883F310, nothing_0883F310) { (void)c; }
SFA_FUNC(0883F8E8, nothing_0883F8E8) { (void)c; }
SFA_FUNC(0883FE7C, nothing_0883FE7C) { (void)c; }
SFA_FUNC(0883FFAC, nothing_0883FFAC) { (void)c; }
SFA_FUNC(08840948, nothing_08840948) { (void)c; }
SFA_FUNC(08841ACC, nothing_08841ACC) { (void)c; }
SFA_FUNC(08842948, nothing_08842948) { (void)c; }
SFA_FUNC(08842E00, nothing_08842E00) { (void)c; }
SFA_FUNC(08842E34, nothing_08842E34) { (void)c; }
SFA_FUNC(08842E3C, nothing_08842E3C) { (void)c; }
SFA_FUNC(088432B0, nothing_088432B0) { (void)c; }
SFA_FUNC(08845564, nothing_08845564) { (void)c; }
SFA_FUNC(0884556C, nothing_0884556C) { (void)c; }
SFA_FUNC(08845574, nothing_08845574) { (void)c; }
SFA_FUNC(0884557C, nothing_0884557C) { (void)c; }
SFA_FUNC(08845584, nothing_08845584) { (void)c; }
SFA_FUNC(0884558C, nothing_0884558C) { (void)c; }
SFA_FUNC(08845594, nothing_08845594) { (void)c; }
SFA_FUNC(08845A00, nothing_08845A00) { (void)c; }
SFA_FUNC(08845FD0, nothing_08845FD0) { (void)c; }
SFA_FUNC(08846098, nothing_08846098) { (void)c; }
SFA_FUNC(08867CA4, nothing_08867CA4) { (void)c; }
SFA_FUNC(08867CAC, nothing_08867CAC) { (void)c; }
SFA_FUNC(08867CB4, nothing_08867CB4) { (void)c; }
SFA_FUNC(0886D294, nothing_0886D294) { (void)c; }
SFA_FUNC(0886E284, nothing_0886E284) { (void)c; }
SFA_FUNC(0886E28C, nothing_0886E28C) { (void)c; }
SFA_FUNC(08876A04, nothing_08876A04) { (void)c; }
SFA_FUNC(08883B08, nothing_08883B08) { (void)c; }
SFA_FUNC(08884B2C, nothing_08884B2C) { (void)c; }
SFA_FUNC(0888A214, nothing_0888A214) { (void)c; }
SFA_FUNC(0888A21C, nothing_0888A21C) { (void)c; }
SFA_FUNC(0888A8D4, nothing_0888A8D4) { (void)c; }
SFA_FUNC(088982CC, nothing_088982CC) { (void)c; }
SFA_FUNC(0889D964, nothing_0889D964) { (void)c; }
SFA_FUNC(0889DA74, nothing_0889DA74) { (void)c; }
SFA_FUNC(0889DACC, nothing_0889DACC) { (void)c; }
SFA_FUNC(0889DB24, nothing_0889DB24) { (void)c; }
SFA_FUNC(088A9F4C, nothing_088A9F4C) { (void)c; }
SFA_FUNC(088AC018, nothing_088AC018) { (void)c; }
SFA_FUNC(088AE238, nothing_088AE238) { (void)c; }
SFA_FUNC(088B0384, nothing_088B0384) { (void)c; }
SFA_FUNC(088B0554, nothing_088B0554) { (void)c; }
SFA_FUNC(088B3FD8, nothing_088B3FD8) { (void)c; }
SFA_FUNC(088B4748, nothing_088B4748) { (void)c; }
SFA_FUNC(088B74BC, nothing_088B74BC) { (void)c; }
SFA_FUNC(088BD834, nothing_088BD834) { (void)c; }
SFA_FUNC(088BD83C, nothing_088BD83C) { (void)c; }
SFA_FUNC(088BEE20, nothing_088BEE20) { (void)c; }
SFA_FUNC(088BEE28, nothing_088BEE28) { (void)c; }
SFA_FUNC(088BFFFC, nothing_088BFFFC) { (void)c; }
SFA_FUNC(088C1410, nothing_088C1410) { (void)c; }
SFA_FUNC(088C31E4, nothing_088C31E4) { (void)c; }
SFA_FUNC(088CEC98, nothing_088CEC98) { (void)c; }
SFA_FUNC(088CECA0, nothing_088CECA0) { (void)c; }
SFA_FUNC(088CECA8, nothing_088CECA8) { (void)c; }
SFA_FUNC(088CECB0, nothing_088CECB0) { (void)c; }
SFA_FUNC(088CECB8, nothing_088CECB8) { (void)c; }
SFA_FUNC(088CECC0, nothing_088CECC0) { (void)c; }
SFA_FUNC(088CECC8, nothing_088CECC8) { (void)c; }
SFA_FUNC(088CECD0, nothing_088CECD0) { (void)c; }
SFA_FUNC(088CECD8, nothing_088CECD8) { (void)c; }
SFA_FUNC(088CECE0, nothing_088CECE0) { (void)c; }
SFA_FUNC(088CECE8, nothing_088CECE8) { (void)c; }
SFA_FUNC(088CECF0, nothing_088CECF0) { (void)c; }
SFA_FUNC(088CFB74, nothing_088CFB74) { (void)c; }
SFA_FUNC(088D138C, nothing_088D138C) { (void)c; }
SFA_FUNC(088D155C, nothing_088D155C) { (void)c; }
SFA_FUNC(088D2B0C, nothing_088D2B0C) { (void)c; }
SFA_FUNC(088D2B14, nothing_088D2B14) { (void)c; }
SFA_FUNC(088D2B1C, nothing_088D2B1C) { (void)c; }
SFA_FUNC(088D2B24, nothing_088D2B24) { (void)c; }
SFA_FUNC(088D2B2C, nothing_088D2B2C) { (void)c; }
SFA_FUNC(088D2B34, nothing_088D2B34) { (void)c; }
SFA_FUNC(088D2B3C, nothing_088D2B3C) { (void)c; }
SFA_FUNC(088D2B44, nothing_088D2B44) { (void)c; }
SFA_FUNC(088D2B4C, nothing_088D2B4C) { (void)c; }
SFA_FUNC(088D2E4C, nothing_088D2E4C) { (void)c; }
SFA_FUNC(088D35B0, nothing_088D35B0) { (void)c; }
SFA_FUNC(088D3C80, nothing_088D3C80) { (void)c; }
SFA_FUNC(088D4370, nothing_088D4370) { (void)c; }
SFA_FUNC(088D4378, nothing_088D4378) { (void)c; }
SFA_FUNC(088D4380, nothing_088D4380) { (void)c; }
SFA_FUNC(088E3EA8, nothing_088E3EA8) { (void)c; }
SFA_FUNC(088E499C, nothing_088E499C) { (void)c; }
SFA_FUNC(088E4B00, nothing_088E4B00) { (void)c; }
SFA_FUNC(089140A4, nothing_089140A4) { (void)c; }
SFA_FUNC(0891E854, nothing_0891E854) { (void)c; }
SFA_FUNC(0892DC7C, nothing_0892DC7C) { (void)c; }
SFA_FUNC(08934728, nothing_08934728) { (void)c; }
SFA_FUNC(08964CCC, nothing_08964CCC) { (void)c; }
SFA_FUNC(0897AEF0, nothing_0897AEF0) { (void)c; }
SFA_FUNC(0897AEF8, nothing_0897AEF8) { (void)c; }
SFA_FUNC(0897F58C, nothing_0897F58C) { (void)c; }
SFA_FUNC(0898248C, nothing_0898248C) { (void)c; }
SFA_FUNC(0898F360, nothing_0898F360) { (void)c; }
SFA_FUNC(0899323C, nothing_0899323C) { (void)c; }
SFA_FUNC(08993490, nothing_08993490) { (void)c; }
SFA_FUNC(08993498, nothing_08993498) { (void)c; }
SFA_FUNC(08993510, nothing_08993510) { (void)c; }
SFA_FUNC(08993818, nothing_08993818) { (void)c; }
SFA_FUNC(08993820, nothing_08993820) { (void)c; }
SFA_FUNC(08994C68, nothing_08994C68) { (void)c; }
SFA_FUNC(08999550, nothing_08999550) { (void)c; }
SFA_FUNC(089995F4, nothing_089995F4) { (void)c; }
SFA_FUNC(089995FC, nothing_089995FC) { (void)c; }
SFA_FUNC(089998BC, nothing_089998BC) { (void)c; }
SFA_FUNC(089999BC, nothing_089999BC) { (void)c; }
SFA_FUNC(089CA26C, nothing_089CA26C) { (void)c; }
SFA_FUNC(089CD400, nothing_089CD400) { (void)c; }
SFA_FUNC(089CD474, nothing_089CD474) { (void)c; }
SFA_FUNC(089CD47C, nothing_089CD47C) { (void)c; }
SFA_FUNC(089CD4E4, nothing_089CD4E4) { (void)c; }
SFA_FUNC(089CD4EC, nothing_089CD4EC) { (void)c; }
SFA_FUNC(089CD6FC, nothing_089CD6FC) { (void)c; }
SFA_FUNC(089CD70C, nothing_089CD70C) { (void)c; }
SFA_FUNC(089CE22C, nothing_089CE22C) { (void)c; }
SFA_FUNC(089CE5A4, nothing_089CE5A4) { (void)c; }
SFA_FUNC(089CE64C, nothing_089CE64C) { (void)c; }
SFA_FUNC(089CE838, nothing_089CE838) { (void)c; }
SFA_FUNC(089CE840, nothing_089CE840) { (void)c; }
SFA_FUNC(089CEB78, nothing_089CEB78) { (void)c; }
SFA_FUNC(089CF56C, nothing_089CF56C) { (void)c; }
SFA_FUNC(089D7324, nothing_089D7324) { (void)c; }
SFA_FUNC(089D8EEC, nothing_089D8EEC) { (void)c; }
SFA_FUNC(089DFA04, nothing_089DFA04) { (void)c; }
SFA_FUNC(089E0B34, nothing_089E0B34) { (void)c; }
SFA_FUNC(089E0B3C, nothing_089E0B3C) { (void)c; }
SFA_FUNC(089E0B44, nothing_089E0B44) { (void)c; }
SFA_FUNC(089E0B4C, nothing_089E0B4C) { (void)c; }
SFA_FUNC(089E0B54, nothing_089E0B54) { (void)c; }
SFA_FUNC(089E0B5C, nothing_089E0B5C) { (void)c; }
SFA_FUNC(089E0BA0, nothing_089E0BA0) { (void)c; }
SFA_FUNC(089E0C04, nothing_089E0C04) { (void)c; }
SFA_FUNC(089E0C0C, nothing_089E0C0C) { (void)c; }
SFA_FUNC(089E0C14, nothing_089E0C14) { (void)c; }
SFA_FUNC(089E0C1C, nothing_089E0C1C) { (void)c; }
SFA_FUNC(089E0C44, nothing_089E0C44) { (void)c; }
SFA_FUNC(089E0C54, nothing_089E0C54) { (void)c; }
SFA_FUNC(089E0C5C, nothing_089E0C5C) { (void)c; }
SFA_FUNC(089E0C64, nothing_089E0C64) { (void)c; }
SFA_FUNC(089E0C6C, nothing_089E0C6C) { (void)c; }
SFA_FUNC(089E0C74, nothing_089E0C74) { (void)c; }
SFA_FUNC(089E0C7C, nothing_089E0C7C) { (void)c; }
SFA_FUNC(089E0C84, nothing_089E0C84) { (void)c; }
SFA_FUNC(089E0C8C, nothing_089E0C8C) { (void)c; }
SFA_FUNC(089E0CA4, nothing_089E0CA4) { (void)c; }
SFA_FUNC(089E0CAC, nothing_089E0CAC) { (void)c; }
SFA_FUNC(089E0CC4, nothing_089E0CC4) { (void)c; }
SFA_FUNC(089E0CCC, nothing_089E0CCC) { (void)c; }
SFA_FUNC(089E0CD4, nothing_089E0CD4) { (void)c; }
SFA_FUNC(089E0CE4, nothing_089E0CE4) { (void)c; }
SFA_FUNC(089E0CEC, nothing_089E0CEC) { (void)c; }
SFA_FUNC(089E0D4C, nothing_089E0D4C) { (void)c; }
SFA_FUNC(089E1600, nothing_089E1600) { (void)c; }
SFA_FUNC(089E3088, nothing_089E3088) { (void)c; }
SFA_FUNC(089E3090, nothing_089E3090) { (void)c; }
SFA_FUNC(089E3098, nothing_089E3098) { (void)c; }
SFA_FUNC(089E30A0, nothing_089E30A0) { (void)c; }
SFA_FUNC(089E30C0, nothing_089E30C0) { (void)c; }
SFA_FUNC(089E30C8, nothing_089E30C8) { (void)c; }
SFA_FUNC(089E30D0, nothing_089E30D0) { (void)c; }
SFA_FUNC(089E30D8, nothing_089E30D8) { (void)c; }
SFA_FUNC(089E3100, nothing_089E3100) { (void)c; }
SFA_FUNC(089E3140, nothing_089E3140) { (void)c; }
SFA_FUNC(089E3148, nothing_089E3148) { (void)c; }

/* constant */
SFA_FUNC(088E3074, const_088E3074) { c->r[2] = 0x1u; }
SFA_FUNC(088F32FC, const_088F32FC) { c->r[2] = 0x1u; }
SFA_FUNC(088FDAF8, const_088FDAF8) { c->r[2] = 0x1u; }
SFA_FUNC(08902510, const_08902510) { c->r[2] = 0x1u; }
SFA_FUNC(08920F5C, const_08920F5C) { c->r[2] = 0x1u; }
SFA_FUNC(089265D8, const_089265D8) { c->r[2] = 0x1u; }
SFA_FUNC(0893055C, const_0893055C) { c->r[2] = 0x1u; }
SFA_FUNC(08935A1C, const_08935A1C) { c->r[2] = 0x1u; }
SFA_FUNC(08939AF8, const_08939AF8) { c->r[2] = 0x1u; }
SFA_FUNC(0893DCBC, const_0893DCBC) { c->r[2] = 0x1u; }
SFA_FUNC(0894FFD8, const_0894FFD8) { c->r[2] = 0x1u; }
SFA_FUNC(08953C14, const_08953C14) { c->r[2] = 0x1u; }
SFA_FUNC(08958E10, const_08958E10) { c->r[2] = 0x1u; }
SFA_FUNC(08963544, const_08963544) { c->r[2] = 0x1u; }
SFA_FUNC(089679E8, const_089679E8) { c->r[2] = 0x1u; }
SFA_FUNC(0896CB94, const_0896CB94) { c->r[2] = 0x1u; }
SFA_FUNC(08973BD0, const_08973BD0) { c->r[2] = 0x1u; }
SFA_FUNC(0897C4E0, const_0897C4E0) { c->r[2] = 0x1u; }
SFA_FUNC(0898F1BC, const_0898F1BC) { c->r[2] = 0x1u; }
SFA_FUNC(0899B67C, const_0899B67C) { c->r[2] = 0x1u; }
SFA_FUNC(0899F2B4, const_0899F2B4) { c->r[2] = 0x1u; }
SFA_FUNC(089A643C, const_089A643C) { c->r[2] = 0x1u; }
SFA_FUNC(089AB2FC, const_089AB2FC) { c->r[2] = 0x1u; }
SFA_FUNC(089B1164, const_089B1164) { c->r[2] = 0x1u; }
SFA_FUNC(089E0D44, const_089E0D44) { c->r[2] = 0x1u; }

/* zero */
SFA_FUNC(08807A30, zero_08807A30) { c->r[2] = 0; }
SFA_FUNC(08809FA0, zero_08809FA0) { c->r[2] = 0; }
SFA_FUNC(0892AEE4, zero_0892AEE4) { c->r[2] = 0; }
SFA_FUNC(08935A24, zero_08935A24) { c->r[2] = 0; }
SFA_FUNC(08939AF0, zero_08939AF0) { c->r[2] = 0; }
SFA_FUNC(089635C0, zero_089635C0) { c->r[2] = 0; }
SFA_FUNC(0897C4D8, zero_0897C4D8) { c->r[2] = 0; }
SFA_FUNC(0898F1B4, zero_0898F1B4) { c->r[2] = 0; }
SFA_FUNC(08994AC4, zero_08994AC4) { c->r[2] = 0; }
SFA_FUNC(089E0C94, zero_089E0C94) { c->r[2] = 0; }
SFA_FUNC(089E0C9C, zero_089E0C9C) { c->r[2] = 0; }
SFA_FUNC(089E0CDC, zero_089E0CDC) { c->r[2] = 0; }
SFA_FUNC(089E0DBC, zero_089E0DBC) { c->r[2] = 0; }
SFA_FUNC(089E1608, zero_089E1608) { c->r[2] = 0; }
SFA_FUNC(089E1610, zero_089E1610) { c->r[2] = 0; }
SFA_FUNC(089E1E4C, zero_089E1E4C) { c->r[2] = 0; }
SFA_FUNC(089E1E54, zero_089E1E54) { c->r[2] = 0; }
SFA_FUNC(089E1E5C, zero_089E1E5C) { c->r[2] = 0; }
SFA_FUNC(089E1F58, zero_089E1F58) { c->r[2] = 0; }
SFA_FUNC(089E1F60, zero_089E1F60) { c->r[2] = 0; }
SFA_FUNC(089E1F68, zero_089E1F68) { c->r[2] = 0; }
SFA_FUNC(089E216C, zero_089E216C) { c->r[2] = 0; }
SFA_FUNC(089E278C, zero_089E278C) { c->r[2] = 0; }
SFA_FUNC(089E27C0, zero_089E27C0) { c->r[2] = 0; }
SFA_FUNC(089E27C8, zero_089E27C8) { c->r[2] = 0; }
SFA_FUNC(089E27D0, zero_089E27D0) { c->r[2] = 0; }
SFA_FUNC(089E27D8, zero_089E27D8) { c->r[2] = 0; }
SFA_FUNC(089E3080, zero_089E3080) { c->r[2] = 0; }
SFA_FUNC(089E30A8, zero_089E30A8) { c->r[2] = 0; }
SFA_FUNC(089E30B0, zero_089E30B0) { c->r[2] = 0; }
SFA_FUNC(089E30B8, zero_089E30B8) { c->r[2] = 0; }
SFA_FUNC(089E30E0, zero_089E30E0) { c->r[2] = 0; }
SFA_FUNC(089E30E8, zero_089E30E8) { c->r[2] = 0; }
SFA_FUNC(089E30F8, zero_089E30F8) { c->r[2] = 0; }
SFA_FUNC(089E3108, zero_089E3108) { c->r[2] = 0; }
SFA_FUNC(089E3110, zero_089E3110) { c->r[2] = 0; }
SFA_FUNC(089E3118, zero_089E3118) { c->r[2] = 0; }
SFA_FUNC(089E3120, zero_089E3120) { c->r[2] = 0; }
SFA_FUNC(089E3128, zero_089E3128) { c->r[2] = 0; }
SFA_FUNC(089E3130, zero_089E3130) { c->r[2] = 0; }
SFA_FUNC(089E3150, zero_089E3150) { c->r[2] = 0; }

/* minus */
SFA_FUNC(088048EC, const_088048EC) { c->r[2] = 0x1u; }
SFA_FUNC(08804910, const_08804910) { c->r[2] = 0xFFFFFFFFu; }
SFA_FUNC(08804918, const_08804918) { c->r[2] = 0xFFFFFFFFu; }
SFA_FUNC(08804920, const_08804920) { c->r[2] = 0xFFFFFFFFu; }
SFA_FUNC(08804928, const_08804928) { c->r[2] = 0xFFFFFFFFu; }
SFA_FUNC(08804930, const_08804930) { c->r[2] = 0xFFFFFFFFu; }
SFA_FUNC(088049E8, const_088049E8) { c->r[2] = 0xFFFFFFFFu; }
SFA_FUNC(08804A00, const_08804A00) { c->r[2] = 0xFFFFFFFFu; }

/* framed_call */
SFA_FUNC(08824D18, call_08824D18) { call_framed(c, f_08831B34, 0x08824D28u); }
SFA_FUNC(08824ECC, call_08824ECC) { call_framed(c, f_08831B34, 0x08824EDCu); }
SFA_FUNC(088270B0, call_088270B0) { call_framed(c, f_08831B34, 0x088270C0u); }
SFA_FUNC(08837F48, call_08837F48) { call_framed(c, f_088243B4, 0x08837F58u); }
SFA_FUNC(0883FA80, call_0883FA80) { call_framed(c, f_088215C4, 0x0883FA90u); }
SFA_FUNC(08840990, call_08840990) { call_framed(c, f_088215C4, 0x088409A0u); }
SFA_FUNC(088411F8, call_088411F8) { call_framed(c, f_088231C8, 0x08841208u); }
SFA_FUNC(088432E0, call_088432E0) { call_framed(c, f_088233BC, 0x088432F0u); }
SFA_FUNC(088456AC, call_088456AC) { call_framed(c, f_088215C4, 0x088456BCu); }
SFA_FUNC(088456C8, call_088456C8) { call_framed(c, f_088231C8, 0x088456D8u); }
SFA_FUNC(08846280, call_08846280) { call_framed(c, f_088233BC, 0x08846290u); }
SFA_FUNC(088480B4, call_088480B4) { call_framed(c, f_08823220, 0x088480C4u); }
SFA_FUNC(088480D0, call_088480D0) { call_framed(c, f_08823220, 0x088480E0u); }
SFA_FUNC(08853DE4, call_08853DE4) { call_framed(c, f_08823220, 0x08853DF4u); }
SFA_FUNC(08857BB4, call_08857BB4) { call_framed(c, f_0882319C, 0x08857BC4u); }
SFA_FUNC(08858B84, call_08858B84) { call_framed(c, f_0882319C, 0x08858B94u); }
SFA_FUNC(0885F220, call_0885F220) { call_framed(c, f_08861848, 0x0885F230u); }
SFA_FUNC(0885F340, call_0885F340) { call_framed(c, f_08861848, 0x0885F350u); }
SFA_FUNC(0885F490, call_0885F490) { call_framed(c, f_08861848, 0x0885F4A0u); }
SFA_FUNC(088623C8, call_088623C8) { call_framed(c, f_088623BC, 0x088623D8u); }
SFA_FUNC(0887A334, call_0887A334) { call_framed(c, f_0887B1A8, 0x0887A344u); }
SFA_FUNC(0887A678, call_0887A678) { call_framed(c, f_0887B1A8, 0x0887A688u); }
SFA_FUNC(08881BD0, call_08881BD0) { call_framed(c, f_088231C8, 0x08881BE0u); }
SFA_FUNC(08884028, call_08884028) { call_framed(c, f_088215C4, 0x08884038u); }
SFA_FUNC(08884218, call_08884218) { call_framed(c, f_088215C4, 0x08884228u); }
SFA_FUNC(08884340, call_08884340) { call_framed(c, f_088231C8, 0x08884350u); }
SFA_FUNC(08884CC4, call_08884CC4) { call_framed(c, f_08821424, 0x08884CD4u); }
SFA_FUNC(0888777C, call_0888777C) { call_framed(c, f_08823278, 0x0888778Cu); }
SFA_FUNC(08887CA0, call_08887CA0) { call_framed(c, f_088233BC, 0x08887CB0u); }
SFA_FUNC(088884AC, call_088884AC) { call_framed(c, f_088233BC, 0x088884BCu); }
SFA_FUNC(088893F0, call_088893F0) { call_framed(c, f_088233BC, 0x08889400u); }
SFA_FUNC(0888A6F0, call_0888A6F0) { call_framed(c, f_088233BC, 0x0888A700u); }
SFA_FUNC(0888B018, call_0888B018) { call_framed(c, f_088233BC, 0x0888B028u); }
SFA_FUNC(0888B154, call_0888B154) { call_framed(c, f_088233BC, 0x0888B164u); }
SFA_FUNC(0889D948, call_0889D948) { call_framed(c, f_088231C8, 0x0889D958u); }
SFA_FUNC(0889DA58, call_0889DA58) { call_framed(c, f_088231C8, 0x0889DA68u); }
SFA_FUNC(0889DAB0, call_0889DAB0) { call_framed(c, f_088231C8, 0x0889DAC0u); }
SFA_FUNC(0889DB08, call_0889DB08) { call_framed(c, f_088231C8, 0x0889DB18u); }
SFA_FUNC(088A8840, call_088A8840) { call_framed(c, f_088233BC, 0x088A8850u); }
SFA_FUNC(088A8DD4, call_088A8DD4) { call_framed(c, f_088231C8, 0x088A8DE4u); }
SFA_FUNC(088A8DF0, call_088A8DF0) { call_framed(c, f_088231C8, 0x088A8E00u); }
SFA_FUNC(088A90BC, call_088A90BC) { call_framed(c, f_088231C8, 0x088A90CCu); }
SFA_FUNC(088A90D8, call_088A90D8) { call_framed(c, f_088231C8, 0x088A90E8u); }
SFA_FUNC(088AD2BC, call_088AD2BC) { call_framed(c, f_088231C8, 0x088AD2CCu); }
SFA_FUNC(088ADCD0, call_088ADCD0) { call_framed(c, f_088231C8, 0x088ADCE0u); }
SFA_FUNC(088AE2CC, call_088AE2CC) { call_framed(c, f_088231C8, 0x088AE2DCu); }
SFA_FUNC(088AEA88, call_088AEA88) { call_framed(c, f_088231C8, 0x088AEA98u); }
SFA_FUNC(088AED40, call_088AED40) { call_framed(c, f_088231C8, 0x088AED50u); }
SFA_FUNC(088AF340, call_088AF340) { call_framed(c, f_088231C8, 0x088AF350u); }
SFA_FUNC(088AF35C, call_088AF35C) { call_framed(c, f_088231C8, 0x088AF36Cu); }
SFA_FUNC(088B022C, call_088B022C) { call_framed(c, f_088231C8, 0x088B023Cu); }
SFA_FUNC(088B0A18, call_088B0A18) { call_framed(c, f_088231C8, 0x088B0A28u); }
SFA_FUNC(088B0A34, call_088B0A34) { call_framed(c, f_088231C8, 0x088B0A44u); }
SFA_FUNC(088B1170, call_088B1170) { call_framed(c, f_08823220, 0x088B1180u); }
SFA_FUNC(088B1DC4, call_088B1DC4) { call_framed(c, f_08823220, 0x088B1DD4u); }
SFA_FUNC(088B53D8, call_088B53D8) { call_framed(c, f_088231C8, 0x088B53E8u); }
SFA_FUNC(088BB470, call_088BB470) { call_framed(c, f_088231C8, 0x088BB480u); }
SFA_FUNC(088BB48C, call_088BB48C) { call_framed(c, f_088231C8, 0x088BB49Cu); }
SFA_FUNC(088BFDBC, call_088BFDBC) { call_framed(c, f_088233BC, 0x088BFDCCu); }
SFA_FUNC(088C0004, call_088C0004) { call_framed(c, f_088231C8, 0x088C0014u); }
SFA_FUNC(088C0020, call_088C0020) { call_framed(c, f_088231C8, 0x088C0030u); }
SFA_FUNC(088C1418, call_088C1418) { call_framed(c, f_088231C8, 0x088C1428u); }
SFA_FUNC(088C1434, call_088C1434) { call_framed(c, f_088231C8, 0x088C1444u); }
SFA_FUNC(088C31EC, call_088C31EC) { call_framed(c, f_088231C8, 0x088C31FCu); }
SFA_FUNC(088C3208, call_088C3208) { call_framed(c, f_088231C8, 0x088C3218u); }
SFA_FUNC(088CBAA8, call_088CBAA8) { call_framed(c, f_088233BC, 0x088CBAB8u); }
SFA_FUNC(088CBCB4, call_088CBCB4) { call_framed(c, f_088231C8, 0x088CBCC4u); }
SFA_FUNC(088CBCD0, call_088CBCD0) { call_framed(c, f_088231C8, 0x088CBCE0u); }
SFA_FUNC(088CBF28, call_088CBF28) { call_framed(c, f_08821424, 0x088CBF38u); }
SFA_FUNC(088CEEB4, call_088CEEB4) { call_framed(c, f_088231C8, 0x088CEEC4u); }
SFA_FUNC(088CEED0, call_088CEED0) { call_framed(c, f_088231C8, 0x088CEEE0u); }
SFA_FUNC(088CFCB0, call_088CFCB0) { call_framed(c, f_088233BC, 0x088CFCC0u); }
SFA_FUNC(088D0E4C, call_088D0E4C) { call_framed(c, f_088231F4, 0x088D0E5Cu); }
SFA_FUNC(088D0E68, call_088D0E68) { call_framed(c, f_088231F4, 0x088D0E78u); }
SFA_FUNC(088D1370, call_088D1370) { call_framed(c, f_088215C4, 0x088D1380u); }
SFA_FUNC(088D1524, call_088D1524) { call_framed(c, f_088231F4, 0x088D1534u); }
SFA_FUNC(088D1540, call_088D1540) { call_framed(c, f_088231F4, 0x088D1550u); }
SFA_FUNC(088D28DC, call_088D28DC) { call_framed(c, f_088231C8, 0x088D28ECu); }
SFA_FUNC(088D28F8, call_088D28F8) { call_framed(c, f_088231C8, 0x088D2908u); }
SFA_FUNC(088D325C, call_088D325C) { call_framed(c, f_088D3218, 0x088D326Cu); }
SFA_FUNC(088D32D8, call_088D32D8) { call_framed(c, f_088D32C8, 0x088D32E8u); }
SFA_FUNC(088EA980, call_088EA980) { call_framed(c, f_088233BC, 0x088EA990u); }
SFA_FUNC(088EA99C, call_088EA99C) { call_framed(c, f_088233BC, 0x088EA9ACu); }
SFA_FUNC(088EAEF0, call_088EAEF0) { call_framed(c, f_088233BC, 0x088EAF00u); }
SFA_FUNC(088EB2E8, call_088EB2E8) { call_framed(c, f_088233BC, 0x088EB2F8u); }
SFA_FUNC(088EB62C, call_088EB62C) { call_framed(c, f_088233BC, 0x088EB63Cu); }
SFA_FUNC(088F65B4, call_088F65B4) { call_framed(c, f_088F6160, 0x088F65C4u); }
SFA_FUNC(088FC7D8, call_088FC7D8) { call_framed(c, f_088231C8, 0x088FC7E8u); }
SFA_FUNC(088FCE04, call_088FCE04) { call_framed(c, f_0886D678, 0x088FCE14u); }
SFA_FUNC(089008EC, call_089008EC) { call_framed(c, f_088231C8, 0x089008FCu); }
SFA_FUNC(08900ABC, call_08900ABC) { call_framed(c, f_08876520, 0x08900ACCu); }
SFA_FUNC(08901508, call_08901508) { call_framed(c, f_0886D678, 0x08901518u); }
SFA_FUNC(0890E140, call_0890E140) { call_framed(c, f_08861848, 0x0890E150u); }
SFA_FUNC(089133CC, call_089133CC) { call_framed(c, f_088231C8, 0x089133DCu); }
SFA_FUNC(08928F5C, call_08928F5C) { call_framed(c, f_088231C8, 0x08928F6Cu); }
SFA_FUNC(089290FC, call_089290FC) { call_framed(c, f_088231C8, 0x0892910Cu); }
SFA_FUNC(0892CFC0, call_0892CFC0) { call_framed(c, f_08861848, 0x0892CFD0u); }
SFA_FUNC(0892F48C, call_0892F48C) { call_framed(c, f_088231C8, 0x0892F49Cu); }
SFA_FUNC(0893378C, call_0893378C) { call_framed(c, f_088219B0, 0x0893379Cu); }
SFA_FUNC(089337B8, call_089337B8) { call_framed(c, f_088231C8, 0x089337C8u); }
SFA_FUNC(08942548, call_08942548) { call_framed(c, f_088219B0, 0x08942558u); }
SFA_FUNC(0894803C, call_0894803C) { call_framed(c, f_088231C8, 0x0894804Cu); }
SFA_FUNC(08948674, call_08948674) { call_framed(c, f_088215C4, 0x08948684u); }
SFA_FUNC(0894EFD0, call_0894EFD0) { call_framed(c, f_0886D678, 0x0894EFE0u); }
SFA_FUNC(0896287C, call_0896287C) { call_framed(c, f_0886D678, 0x0896288Cu); }
SFA_FUNC(0896663C, call_0896663C) { call_framed(c, f_088231C8, 0x0896664Cu); }
SFA_FUNC(0896A6A8, call_0896A6A8) { call_framed(c, f_088230F4, 0x0896A6B8u); }
SFA_FUNC(08971018, call_08971018) { call_framed(c, f_088215C4, 0x08971028u); }
SFA_FUNC(089729F8, call_089729F8) { call_framed(c, f_0886D678, 0x08972A08u); }
SFA_FUNC(08972BE8, call_08972BE8) { call_framed(c, f_0886D678, 0x08972BF8u); }
SFA_FUNC(08972E2C, call_08972E2C) { call_framed(c, f_0886D678, 0x08972E3Cu); }
SFA_FUNC(0897315C, call_0897315C) { call_framed(c, f_0886D678, 0x0897316Cu); }
SFA_FUNC(0897A940, call_0897A940) { call_framed(c, f_08861848, 0x0897A950u); }
SFA_FUNC(0897B2E4, call_0897B2E4) { call_framed(c, f_0886D678, 0x0897B2F4u); }
SFA_FUNC(0897B4E0, call_0897B4E0) { call_framed(c, f_0886D678, 0x0897B4F0u); }
SFA_FUNC(0897B7A4, call_0897B7A4) { call_framed(c, f_0886D678, 0x0897B7B4u); }
SFA_FUNC(0897EA7C, call_0897EA7C) { call_framed(c, f_08861848, 0x0897EA8Cu); }
SFA_FUNC(08980A34, call_08980A34) { call_framed(c, f_08876520, 0x08980A44u); }
SFA_FUNC(08982454, call_08982454) { call_framed(c, f_088231C8, 0x08982464u); }
SFA_FUNC(08982470, call_08982470) { call_framed(c, f_088231C8, 0x08982480u); }
SFA_FUNC(08989B80, call_08989B80) { call_framed(c, f_0886D678, 0x08989B90u); }
SFA_FUNC(08989C60, call_08989C60) { call_framed(c, f_0886D678, 0x08989C70u); }
SFA_FUNC(08989DA4, call_08989DA4) { call_framed(c, f_0886D678, 0x08989DB4u); }
SFA_FUNC(0898DA90, call_0898DA90) { call_framed(c, f_088231C8, 0x0898DAA0u); }
SFA_FUNC(0898E5EC, call_0898E5EC) { call_framed(c, f_088231C8, 0x0898E5FCu); }
SFA_FUNC(08993828, call_08993828) { call_framed(c, f_088231C8, 0x08993838u); }
SFA_FUNC(08999CFC, call_08999CFC) { call_framed(c, f_088231C8, 0x08999D0Cu); }
SFA_FUNC(0899AC48, call_0899AC48) { call_framed(c, f_0886D678, 0x0899AC58u); }
SFA_FUNC(0899CE48, call_0899CE48) { call_framed(c, f_08861848, 0x0899CE58u); }
SFA_FUNC(089A02EC, call_089A02EC) { call_framed(c, f_089A0308, 0x089A02FCu); }
SFA_FUNC(089A54E0, call_089A54E0) { call_framed(c, f_08876520, 0x089A54F0u); }
SFA_FUNC(089AFC18, call_089AFC18) { call_framed(c, f_088231C8, 0x089AFC28u); }
SFA_FUNC(089B4D78, call_089B4D78) { call_framed(c, f_0886D678, 0x089B4D88u); }
SFA_FUNC(089B4EAC, call_089B4EAC) { call_framed(c, f_0886D678, 0x089B4EBCu); }
SFA_FUNC(089B4F70, call_089B4F70) { call_framed(c, f_0886D678, 0x089B4F80u); }
SFA_FUNC(089B5034, call_089B5034) { call_framed(c, f_0886D678, 0x089B5044u); }
SFA_FUNC(089B58E8, call_089B58E8) { call_framed(c, f_089B58B4, 0x089B58F8u); }
SFA_FUNC(089B8210, call_089B8210) { call_framed(c, f_088D3C88, 0x089B8220u); }
SFA_FUNC(089B8F00, call_089B8F00) { call_framed(c, f_0886D678, 0x089B8F10u); }
SFA_FUNC(089B9034, call_089B9034) { call_framed(c, f_0886D678, 0x089B9044u); }
SFA_FUNC(089B90F8, call_089B90F8) { call_framed(c, f_0886D678, 0x089B9108u); }
SFA_FUNC(089B9DEC, call_089B9DEC) { call_framed(c, f_089B9DB8, 0x089B9DFCu); }
SFA_FUNC(089C12B8, call_089C12B8) { call_framed(c, f_089C1284, 0x089C12C8u); }
SFA_FUNC(089C7900, call_089C7900) { call_framed(c, f_089C791C, 0x089C7910u); }
SFA_FUNC(089CC010, call_089CC010) { call_framed(c, f_088D3C88, 0x089CC020u); }
SFA_FUNC(089CF15C, call_089CF15C) { call_framed(c, f_088231C8, 0x089CF16Cu); }
SFA_FUNC(089CF3BC, call_089CF3BC) { call_framed(c, f_088231C8, 0x089CF3CCu); }
SFA_FUNC(089CFC48, call_089CFC48) { call_framed(c, f_08821AA8, 0x089CFC58u); }
SFA_FUNC(089D6DD8, call_089D6DD8) { call_framed(c, f_088215C4, 0x089D6DE8u); }
SFA_FUNC(089D9770, call_089D9770) { call_framed(c, f_088231C8, 0x089D9780u); }
SFA_FUNC(089DD3C4, call_089DD3C4) { call_framed(c, f_088231C8, 0x089DD3D4u); }
SFA_FUNC(089E141C, call_089E141C) { call_framed(c, f_089E1618, 0x089E142Cu); }

/* byte_up */
SFA_FUNC(0883FAD0, byte_up_0883FAD0) { byte_up(c, 4); }
SFA_FUNC(08846270, byte_up_08846270) { byte_up(c, 128); }
SFA_FUNC(08853DD4, byte_up_08853DD4) { byte_up(c, 4); }
SFA_FUNC(0888238C, byte_up_0888238C) { byte_up(c, 4); }
SFA_FUNC(0888287C, byte_up_0888287C) { byte_up(c, 4); }
SFA_FUNC(08887C90, byte_up_08887C90) { byte_up(c, 128); }
SFA_FUNC(0888849C, byte_up_0888849C) { byte_up(c, 128); }
SFA_FUNC(088893E0, byte_up_088893E0) { byte_up(c, 128); }
SFA_FUNC(088BABEC, byte_up_088BABEC) { byte_up(c, 128); }
SFA_FUNC(088BFDAC, byte_up_088BFDAC) { byte_up(c, 128); }
SFA_FUNC(088CBA98, byte_up_088CBA98) { byte_up(c, 128); }
SFA_FUNC(088CFCA0, byte_up_088CFCA0) { byte_up(c, 128); }
SFA_FUNC(088EAEE0, byte_up_088EAEE0) { byte_up(c, 128); }
SFA_FUNC(088EB2D8, byte_up_088EB2D8) { byte_up(c, 128); }
SFA_FUNC(088EB61C, byte_up_088EB61C) { byte_up(c, 128); }
SFA_FUNC(088F1A54, byte_up_088F1A54) { byte_up(c, 4); }
SFA_FUNC(088F5C58, byte_up_088F5C58) { byte_up(c, 4); }
SFA_FUNC(088FC5E4, byte_up_088FC5E4) { byte_up(c, 4); }
SFA_FUNC(088FC7C8, byte_up_088FC7C8) { byte_up(c, 4); }
SFA_FUNC(089008DC, byte_up_089008DC) { byte_up(c, 4); }
SFA_FUNC(08905194, byte_up_08905194) { byte_up(c, 4); }
SFA_FUNC(08908D88, byte_up_08908D88) { byte_up(c, 4); }
SFA_FUNC(0890CE14, byte_up_0890CE14) { byte_up(c, 6); }
SFA_FUNC(089131AC, byte_up_089131AC) { byte_up(c, 4); }
SFA_FUNC(089246F8, byte_up_089246F8) { byte_up(c, 4); }
SFA_FUNC(089334DC, byte_up_089334DC) { byte_up(c, 4); }
SFA_FUNC(089337A8, byte_up_089337A8) { byte_up(c, 4); }
SFA_FUNC(0893B5C8, byte_up_0893B5C8) { byte_up(c, 4); }
SFA_FUNC(089426D4, byte_up_089426D4) { byte_up(c, 4); }
SFA_FUNC(08952728, byte_up_08952728) { byte_up(c, 4); }
SFA_FUNC(089527B8, byte_up_089527B8) { byte_up(c, 4); }
SFA_FUNC(08956A50, byte_up_08956A50) { byte_up(c, 6); }
SFA_FUNC(08956FF4, byte_up_08956FF4) { byte_up(c, 4); }
SFA_FUNC(0895A94C, byte_up_0895A94C) { byte_up(c, 4); }
SFA_FUNC(0895B95C, byte_up_0895B95C) { byte_up(c, 4); }
SFA_FUNC(089662F0, byte_up_089662F0) { byte_up(c, 4); }
SFA_FUNC(0896A698, byte_up_0896A698) { byte_up(c, 4); }
SFA_FUNC(08971F74, byte_up_08971F74) { byte_up(c, 4); }
SFA_FUNC(08981D50, byte_up_08981D50) { byte_up(c, 4); }
SFA_FUNC(089820E4, byte_up_089820E4) { byte_up(c, 4); }
SFA_FUNC(0898E5DC, byte_up_0898E5DC) { byte_up(c, 4); }
SFA_FUNC(0899AD5C, byte_up_0899AD5C) { byte_up(c, 7); }
SFA_FUNC(089A21B0, byte_up_089A21B0) { byte_up(c, 4); }
SFA_FUNC(089AFA1C, byte_up_089AFA1C) { byte_up(c, 4); }
SFA_FUNC(089AFC08, byte_up_089AFC08) { byte_up(c, 4); }
SFA_FUNC(089B2C94, byte_up_089B2C94) { byte_up(c, 4); }
SFA_FUNC(089B3CA0, byte_up_089B3CA0) { byte_up(c, 4); }
SFA_FUNC(089D6F64, byte_up_089D6F64) { byte_up(c, 5); }
SFA_FUNC(089DA570, byte_up_089DA570) { byte_up(c, 4); }

/* half_up */
SFA_FUNC(08892A04, half_up_08892A04) { half_up(c, 8); }

/* s8_positive */
SFA_FUNC(088EF428, positive_088EF428) { c->r[2] = S8(ARG(0) + 73) > 0; }
SFA_FUNC(088EF4AC, positive_088EF4AC) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(088F7E80, positive_088F7E80) { c->r[2] = S8(ARG(0) + 73) > 0; }
SFA_FUNC(088FDBB0, positive_088FDBB0) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(08902504, positive_08902504) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(0890A088, positive_0890A088) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(0891057C, positive_0891057C) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(0892664C, positive_0892664C) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(089305A0, positive_089305A0) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(089305AC, positive_089305AC) { c->r[2] = S8(ARG(0) + 73) > 0; }
SFA_FUNC(0894FFCC, positive_0894FFCC) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(08953CC4, positive_08953CC4) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(08963558, positive_08963558) { c->r[2] = S8(ARG(0) + 73) > 0; }
SFA_FUNC(089635C8, positive_089635C8) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(0896CBE0, positive_0896CBE0) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(0898F320, positive_0898F320) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(08994C28, positive_08994C28) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(0899B684, positive_0899B684) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(0899F2BC, positive_0899F2BC) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(0899F2C8, positive_0899F2C8) { c->r[2] = S8(ARG(0) + 386) > 0; }
SFA_FUNC(089A37A4, positive_089A37A4) { c->r[2] = S8(ARG(0) + 254) > 0; }
SFA_FUNC(089AB310, positive_089AB310) { c->r[2] = S8(ARG(0) + 73) > 0; }

/* flag_and_below */
SFA_FUNC(088EF45C, clear_and_at_least_088EF45C) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(088EF484, clear_and_at_least_088EF484) { clear_and_at_least(c, 386, 366, 144); }
SFA_FUNC(088F3390, clear_and_at_least_088F3390) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(088F33B8, clear_and_at_least_088F33B8) { clear_and_at_least(c, 386, 366, 144); }
SFA_FUNC(08906870, clear_and_at_least_08906870) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(08910500, clear_and_at_least_08910500) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(08910528, clear_and_at_least_08910528) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(089265E0, clear_and_at_least_089265E0) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(0895CD94, clear_and_at_least_0895CD94) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(08963598, clear_and_at_least_08963598) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(089635FC, clear_and_at_least_089635FC) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(08967988, clear_and_at_least_08967988) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(0897C594, clear_and_at_least_0897C594) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(0897C5E4, clear_and_at_least_0897C5E4) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(089846DC, clear_and_at_least_089846DC) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(0898F1C4, clear_and_at_least_0898F1C4) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(08994AE0, clear_and_at_least_08994AE0) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(089A37E8, clear_and_at_least_089A37E8) { clear_and_at_least(c, 386, 366, 48); }
SFA_FUNC(089A6464, clear_and_at_least_089A6464) { clear_and_at_least(c, 386, 366, 48); }

/* by_sign_75 */
SFA_FUNC(08860920, by_sign_08860920) { by_sign(c, 75, f_0886469C, 0x0886093Cu, f_08861848, 0x08860950u); }
SFA_FUNC(088F05FC, by_sign_088F05FC) { by_sign(c, 75, f_0886469C, 0x088F0618u, f_08861848, 0x088F062Cu); }
SFA_FUNC(088F06D4, by_sign_088F06D4) { by_sign(c, 75, f_0886469C, 0x088F06F0u, f_08861848, 0x088F0704u); }
SFA_FUNC(088F4C98, by_sign_088F4C98) { by_sign(c, 75, f_0886469C, 0x088F4CB4u, f_08861848, 0x088F4CC8u); }
SFA_FUNC(088F5618, by_sign_088F5618) { by_sign(c, 75, f_0886469C, 0x088F5634u, f_08861848, 0x088F5648u); }
SFA_FUNC(088F8E2C, by_sign_088F8E2C) { by_sign(c, 75, f_08864740, 0x088F8E48u, f_08861848, 0x088F8E5Cu); }
SFA_FUNC(088F9BA4, by_sign_088F9BA4) { by_sign(c, 75, f_08864740, 0x088F9BC0u, f_08861848, 0x088F9BD4u); }
SFA_FUNC(088FB7E0, by_sign_088FB7E0) { by_sign(c, 75, f_0886469C, 0x088FB7FCu, f_08861848, 0x088FB810u); }
SFA_FUNC(088FEB7C, by_sign_088FEB7C) { by_sign(c, 75, f_08864740, 0x088FEB98u, f_08861848, 0x088FEBACu); }
SFA_FUNC(088FEBB8, by_sign_088FEBB8) { by_sign(c, 75, f_0886469C, 0x088FEBD4u, f_08861848, 0x088FEBE8u); }
SFA_FUNC(089046C0, by_sign_089046C0) { by_sign(c, 75, f_0886469C, 0x089046DCu, f_08861848, 0x089046F0u); }
SFA_FUNC(089049A8, by_sign_089049A8) { by_sign(c, 75, f_0886469C, 0x089049C4u, f_08861848, 0x089049D8u); }
SFA_FUNC(08905ED8, by_sign_08905ED8) { by_sign(c, 75, f_08864740, 0x08905EF4u, f_08861848, 0x08905F08u); }
SFA_FUNC(08907884, by_sign_08907884) { by_sign(c, 75, f_0886469C, 0x089078A0u, f_08861848, 0x089078B4u); }
SFA_FUNC(08907F34, by_sign_08907F34) { by_sign(c, 75, f_0886469C, 0x08907F50u, f_08861848, 0x08907F64u); }
SFA_FUNC(08908070, by_sign_08908070) { by_sign(c, 75, f_0886469C, 0x0890808Cu, f_08861848, 0x089080A0u); }
SFA_FUNC(089085E8, by_sign_089085E8) { by_sign(c, 75, f_0886469C, 0x08908604u, f_08861848, 0x08908618u); }
SFA_FUNC(08908750, by_sign_08908750) { by_sign(c, 75, f_0886469C, 0x0890876Cu, f_08861848, 0x08908780u); }
SFA_FUNC(0892E5F8, by_sign_0892E5F8) { by_sign(c, 75, f_0886469C, 0x0892E614u, f_08861848, 0x0892E628u); }
SFA_FUNC(0892FA40, by_sign_0892FA40) { by_sign(c, 75, f_0886469C, 0x0892FA5Cu, f_08861848, 0x0892FA70u); }
SFA_FUNC(08932744, by_sign_08932744) { by_sign(c, 75, f_0886469C, 0x08932760u, f_08861848, 0x08932774u); }
SFA_FUNC(0893C7E0, by_sign_0893C7E0) { by_sign(c, 75, f_08864740, 0x0893C7FCu, f_08861848, 0x0893C810u); }
SFA_FUNC(0893F690, by_sign_0893F690) { by_sign(c, 75, f_08864740, 0x0893F6ACu, f_08861848, 0x0893F6C0u); }
SFA_FUNC(08942C44, by_sign_08942C44) { by_sign(c, 75, f_0886469C, 0x08942C60u, f_08861848, 0x08942C74u); }
SFA_FUNC(08946368, by_sign_08946368) { by_sign(c, 75, f_0886469C, 0x08946384u, f_08861848, 0x08946398u); }
SFA_FUNC(08946628, by_sign_08946628) { by_sign(c, 75, f_0886469C, 0x08946644u, f_08861848, 0x08946658u); }
SFA_FUNC(08946AE8, by_sign_08946AE8) { by_sign(c, 75, f_08864740, 0x08946B04u, f_08861848, 0x08946B18u); }
SFA_FUNC(089521A0, by_sign_089521A0) { by_sign(c, 75, f_0886469C, 0x089521BCu, f_08861848, 0x089521D0u); }
SFA_FUNC(08952488, by_sign_08952488) { by_sign(c, 75, f_0886469C, 0x089524A4u, f_08861848, 0x089524B8u); }
SFA_FUNC(0895936C, by_sign_0895936C) { by_sign(c, 75, f_08864740, 0x08959388u, f_08861848, 0x0895939Cu); }
SFA_FUNC(089595A4, by_sign_089595A4) { by_sign(c, 75, f_0886469C, 0x089595C0u, f_08861848, 0x089595D4u); }
SFA_FUNC(0895E104, by_sign_0895E104) { by_sign(c, 75, f_08864740, 0x0895E120u, f_08861848, 0x0895E134u); }
SFA_FUNC(0895F24C, by_sign_0895F24C) { by_sign(c, 75, f_08864740, 0x0895F268u, f_08861848, 0x0895F27Cu); }
SFA_FUNC(08960768, by_sign_08960768) { by_sign(c, 75, f_0886469C, 0x08960784u, f_08861848, 0x08960798u); }
SFA_FUNC(089608F0, by_sign_089608F0) { by_sign(c, 75, f_08864740, 0x0896090Cu, f_08861848, 0x08960920u); }
SFA_FUNC(08960BA8, by_sign_08960BA8) { by_sign(c, 75, f_0886469C, 0x08960BC4u, f_08861848, 0x08960BD8u); }
SFA_FUNC(08969F88, by_sign_08969F88) { by_sign(c, 75, f_0886469C, 0x08969FA4u, f_08861848, 0x08969FB8u); }
SFA_FUNC(0896EDF0, by_sign_0896EDF0) { by_sign(c, 75, f_0886469C, 0x0896EE0Cu, f_08861848, 0x0896EE20u); }
SFA_FUNC(089838F0, by_sign_089838F0) { by_sign(c, 75, f_0886469C, 0x0898390Cu, f_08861848, 0x08983920u); }
SFA_FUNC(08985234, by_sign_08985234) { by_sign(c, 75, f_08864740, 0x08985250u, f_08861848, 0x08985264u); }
SFA_FUNC(089854D8, by_sign_089854D8) { by_sign(c, 75, f_08864740, 0x089854F4u, f_08861848, 0x08985508u); }
SFA_FUNC(089863E4, by_sign_089863E4) { by_sign(c, 75, f_08864740, 0x08986400u, f_08861848, 0x08986414u); }
SFA_FUNC(08986938, by_sign_08986938) { by_sign(c, 75, f_08864740, 0x08986954u, f_08861848, 0x08986968u); }
SFA_FUNC(089903C4, by_sign_089903C4) { by_sign(c, 75, f_0886469C, 0x089903E0u, f_08861848, 0x089903F4u); }
SFA_FUNC(08996698, by_sign_08996698) { by_sign(c, 75, f_0886469C, 0x089966B4u, f_08861848, 0x089966C8u); }
SFA_FUNC(08996DBC, by_sign_08996DBC) { by_sign(c, 75, f_0886469C, 0x08996DD8u, f_08861848, 0x08996DECu); }
SFA_FUNC(0899E858, by_sign_0899E858) { by_sign(c, 75, f_0886469C, 0x0899E874u, f_08861848, 0x0899E888u); }
SFA_FUNC(0899F918, by_sign_0899F918) { by_sign(c, 75, f_0886469C, 0x0899F934u, f_08861848, 0x0899F948u); }
SFA_FUNC(089A0E00, by_sign_089A0E00) { by_sign(c, 75, f_0886469C, 0x089A0E1Cu, f_08861848, 0x089A0E30u); }
SFA_FUNC(089A161C, by_sign_089A161C) { by_sign(c, 75, f_0886469C, 0x089A1638u, f_08861848, 0x089A164Cu); }
SFA_FUNC(089A1818, by_sign_089A1818) { by_sign(c, 75, f_0886469C, 0x089A1834u, f_08861848, 0x089A1848u); }
SFA_FUNC(089A19E8, by_sign_089A19E8) { by_sign(c, 75, f_0886469C, 0x089A1A04u, f_08861848, 0x089A1A18u); }
SFA_FUNC(089A1B38, by_sign_089A1B38) { by_sign(c, 75, f_0886469C, 0x089A1B54u, f_08861848, 0x089A1B68u); }
SFA_FUNC(089A1C48, by_sign_089A1C48) { by_sign(c, 75, f_0886469C, 0x089A1C64u, f_08861848, 0x089A1C78u); }
SFA_FUNC(089A4F38, by_sign_089A4F38) { by_sign(c, 75, f_0886469C, 0x089A4F54u, f_08861848, 0x089A4F68u); }
SFA_FUNC(089A5120, by_sign_089A5120) { by_sign(c, 75, f_0886469C, 0x089A513Cu, f_08861848, 0x089A5150u); }
SFA_FUNC(089A7080, by_sign_089A7080) { by_sign(c, 75, f_08864740, 0x089A709Cu, f_08861848, 0x089A70B0u); }
SFA_FUNC(089A7454, by_sign_089A7454) { by_sign(c, 75, f_0886469C, 0x089A7470u, f_08861848, 0x089A7484u); }
SFA_FUNC(089A78F8, by_sign_089A78F8) { by_sign(c, 75, f_08864740, 0x089A7914u, f_08861848, 0x089A7928u); }
SFA_FUNC(089A8084, by_sign_089A8084) { by_sign(c, 75, f_0886469C, 0x089A80A0u, f_08861848, 0x089A80B4u); }
SFA_FUNC(089A81D8, by_sign_089A81D8) { by_sign(c, 75, f_0886469C, 0x089A81F4u, f_08861848, 0x089A8208u); }
SFA_FUNC(089A84A0, by_sign_089A84A0) { by_sign(c, 75, f_08864740, 0x089A84BCu, f_08861848, 0x089A84D0u); }
SFA_FUNC(089AD658, by_sign_089AD658) { by_sign(c, 75, f_0886469C, 0x089AD674u, f_08861848, 0x089AD688u); }
SFA_FUNC(089AEA24, by_sign_089AEA24) { by_sign(c, 75, f_0886469C, 0x089AEA40u, f_08861848, 0x089AEA54u); }
SFA_FUNC(089AEBFC, by_sign_089AEBFC) { by_sign(c, 75, f_0886469C, 0x089AEC18u, f_08861848, 0x089AEC2Cu); }
SFA_FUNC(089B16C0, by_sign_089B16C0) { by_sign(c, 75, f_08864740, 0x089B16DCu, f_08861848, 0x089B16F0u); }
SFA_FUNC(089B725C, by_sign_089B725C) { by_sign(c, 75, f_0886469C, 0x089B7278u, f_088D3EC0, 0x089B728Cu); }
SFA_FUNC(089B8D50, by_sign_089B8D50) { by_sign(c, 75, f_0886469C, 0x089B8D6Cu, f_088D3EC0, 0x089B8D80u); }
SFA_FUNC(089BD600, by_sign_089BD600) { by_sign(c, 75, f_0886469C, 0x089BD61Cu, f_08861848, 0x089BD630u); }
SFA_FUNC(089C2F7C, by_sign_089C2F7C) { by_sign(c, 75, f_0886469C, 0x089C2F98u, f_08861848, 0x089C2FACu); }
SFA_FUNC(089C31E8, by_sign_089C31E8) { by_sign(c, 75, f_0886469C, 0x089C3204u, f_088D3EC0, 0x089C3218u); }
SFA_FUNC(089C9928, by_sign_089C9928) { by_sign(c, 75, f_0886469C, 0x089C9944u, f_08861848, 0x089C9958u); }
SFA_FUNC(089C9D30, by_sign_089C9D30) { by_sign(c, 75, f_0886469C, 0x089C9D4Cu, f_088D3EC0, 0x089C9D60u); }
SFA_FUNC(089C9EDC, by_sign_089C9EDC) { by_sign(c, 75, f_0886469C, 0x089C9EF8u, f_088D3EC0, 0x089C9F0Cu); }

/* by_bit_75 */
SFA_FUNC(08860030, by_bit_08860030) { by_bit(c, 75, 0x80u, f_0886469C, 0x08860050u, f_08861848, 0x08860064u); }
SFA_FUNC(08911858, by_bit_08911858) { by_bit(c, 75, 0x80u, f_0886469C, 0x08911878u, f_08861848, 0x0891188Cu); }
SFA_FUNC(08911CC0, by_bit_08911CC0) { by_bit(c, 75, 0x80u, f_0886469C, 0x08911CE0u, f_08861848, 0x08911CF4u); }
SFA_FUNC(08912818, by_bit_08912818) { by_bit(c, 75, 0x80u, f_0886469C, 0x08912838u, f_08861848, 0x0891284Cu); }
SFA_FUNC(08912C84, by_bit_08912C84) { by_bit(c, 75, 0x80u, f_0886469C, 0x08912CA4u, f_08861848, 0x08912CB8u); }
SFA_FUNC(08916D54, by_bit_08916D54) { by_bit(c, 75, 0x80u, f_0886469C, 0x08916D74u, f_08861848, 0x08916D88u); }
SFA_FUNC(08917358, by_bit_08917358) { by_bit(c, 75, 0x80u, f_0886469C, 0x08917378u, f_08861848, 0x0891738Cu); }
SFA_FUNC(08927B4C, by_bit_08927B4C) { by_bit(c, 75, 0x80u, f_0886469C, 0x08927B6Cu, f_08861848, 0x08927B80u); }
SFA_FUNC(08927E30, by_bit_08927E30) { by_bit(c, 75, 0x80u, f_0886469C, 0x08927E50u, f_08861848, 0x08927E64u); }
SFA_FUNC(08928148, by_bit_08928148) { by_bit(c, 75, 0x80u, f_0886469C, 0x08928168u, f_08861848, 0x0892817Cu); }
SFA_FUNC(08928338, by_bit_08928338) { by_bit(c, 75, 0x80u, f_0886469C, 0x08928358u, f_08861848, 0x0892836Cu); }
SFA_FUNC(08964980, by_bit_08964980) { by_bit(c, 75, 0x80u, f_0886469C, 0x089649A0u, f_08861848, 0x089649B4u); }
SFA_FUNC(08964A60, by_bit_08964A60) { by_bit(c, 75, 0x80u, f_0886469C, 0x08964A80u, f_08861848, 0x08964A94u); }
SFA_FUNC(08964C8C, by_bit_08964C8C) { by_bit(c, 75, 0x80u, f_0886469C, 0x08964CACu, f_08861848, 0x08964CC0u); }
SFA_FUNC(08965980, by_bit_08965980) { by_bit(c, 75, 0x80u, f_0886469C, 0x089659A0u, f_08861848, 0x089659B4u); }
SFA_FUNC(08974208, by_bit_08974208) { by_bit(c, 75, 0x80u, f_08864740, 0x08974228u, f_08861848, 0x0897423Cu); }
SFA_FUNC(0897532C, by_bit_0897532C) { by_bit(c, 75, 0x80u, f_08864740, 0x0897534Cu, f_08861848, 0x08975360u); }
SFA_FUNC(0897700C, by_bit_0897700C) { by_bit(c, 75, 0x80u, f_08864740, 0x0897702Cu, f_08861848, 0x08977040u); }
SFA_FUNC(0897B96C, by_bit_0897B96C) { by_bit(c, 75, 0x80u, f_08864740, 0x0897B98Cu, f_08861848, 0x0897B9A0u); }
SFA_FUNC(08989CB4, by_bit_08989CB4) { by_bit(c, 75, 0x80u, f_0886469C, 0x08989CD4u, f_08861848, 0x08989CE8u); }
SFA_FUNC(0898B9AC, by_bit_0898B9AC) { by_bit(c, 75, 0x80u, f_0886469C, 0x0898B9CCu, f_08861848, 0x0898B9E0u); }
SFA_FUNC(0898BADC, by_bit_0898BADC) { by_bit(c, 75, 0x80u, f_0886469C, 0x0898BAFCu, f_08861848, 0x0898BB10u); }
SFA_FUNC(0898BF94, by_bit_0898BF94) { by_bit(c, 75, 0x80u, f_0886469C, 0x0898BFB4u, f_08861848, 0x0898BFC8u); }
SFA_FUNC(0898C484, by_bit_0898C484) { by_bit(c, 75, 0x80u, f_0886469C, 0x0898C4A4u, f_08861848, 0x0898C4B8u); }
SFA_FUNC(0898C8E4, by_bit_0898C8E4) { by_bit(c, 75, 0x80u, f_0886469C, 0x0898C904u, f_08861848, 0x0898C918u); }
SFA_FUNC(0898CBD0, by_bit_0898CBD0) { by_bit(c, 75, 0x80u, f_0886469C, 0x0898CBF0u, f_08861848, 0x0898CC04u); }
SFA_FUNC(0898CE50, by_bit_0898CE50) { by_bit(c, 75, 0x80u, f_0886469C, 0x0898CE70u, f_08861848, 0x0898CE84u); }
SFA_FUNC(08992058, by_bit_08992058) { by_bit(c, 75, 0x80u, f_0886469C, 0x08992078u, f_08861848, 0x0899208Cu); }
SFA_FUNC(089921C0, by_bit_089921C0) { by_bit(c, 75, 0x80u, f_08864740, 0x089921E0u, f_08861848, 0x089921F4u); }
SFA_FUNC(0899246C, by_bit_0899246C) { by_bit(c, 75, 0x80u, f_0886469C, 0x0899248Cu, f_08861848, 0x089924A0u); }
SFA_FUNC(08996498, by_bit_08996498) { by_bit(c, 75, 0x80u, f_0886469C, 0x089964B8u, f_08861848, 0x089964CCu); }
SFA_FUNC(089983A8, by_bit_089983A8) { by_bit(c, 75, 0x80u, f_0886469C, 0x089983C8u, f_08861848, 0x089983DCu); }
SFA_FUNC(089987BC, by_bit_089987BC) { by_bit(c, 75, 0x80u, f_0886469C, 0x089987DCu, f_08861848, 0x089987F0u); }

/* clear_words */
SFA_FUNC(088F12E0, clear_words_088F12E0) { clear_words(c, 0x350u, 72); }
SFA_FUNC(088F58E4, clear_words_088F58E4) { clear_words(c, 0x350u, 72); }
SFA_FUNC(088FBDF0, clear_words_088FBDF0) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08904B1C, clear_words_08904B1C) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08908C24, clear_words_08908C24) { clear_words(c, 0x350u, 72); }
SFA_FUNC(0890D230, clear_words_0890D230) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08913038, clear_words_08913038) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08917934, clear_words_08917934) { clear_words(c, 0x350u, 72); }
SFA_FUNC(0891C570, clear_words_0891C570) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08929244, clear_words_08929244) { clear_words(c, 0x350u, 72); }
SFA_FUNC(0892EB0C, clear_words_0892EB0C) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08932F1C, clear_words_08932F1C) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08947BA8, clear_words_08947BA8) { clear_words(c, 0x350u, 72); }
SFA_FUNC(0894C6AC, clear_words_0894C6AC) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08952558, clear_words_08952558) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08956E6C, clear_words_08956E6C) { clear_words(c, 0x350u, 72); }
SFA_FUNC(089613C0, clear_words_089613C0) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08965B60, clear_words_08965B60) { clear_words(c, 0x350u, 72); }
SFA_FUNC(0896A324, clear_words_0896A324) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08978DEC, clear_words_08978DEC) { clear_words(c, 0x350u, 72); }
SFA_FUNC(0898049C, clear_words_0898049C) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08987838, clear_words_08987838) { clear_words(c, 0x350u, 72); }
SFA_FUNC(0898D198, clear_words_0898D198) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08993004, clear_words_08993004) { clear_words(c, 0x350u, 72); }
SFA_FUNC(08999310, clear_words_08999310) { clear_words(c, 0x350u, 72); }
SFA_FUNC(089A2010, clear_words_089A2010) { clear_words(c, 0x350u, 72); }
SFA_FUNC(089A5344, clear_words_089A5344) { clear_words(c, 0x350u, 72); }
SFA_FUNC(089A8AB4, clear_words_089A8AB4) { clear_words(c, 0x350u, 72); }
SFA_FUNC(089AF20C, clear_words_089AF20C) { clear_words(c, 0x350u, 72); }
SFA_FUNC(089B6E4C, clear_words_089B6E4C) { clear_words(c, 0x350u, 72); }
SFA_FUNC(089BD53C, clear_words_089BD53C) { clear_words(c, 0x350u, 72); }
SFA_FUNC(089C2EB8, clear_words_089C2EB8) { clear_words(c, 0x350u, 72); }
SFA_FUNC(089C96C4, clear_words_089C96C4) { clear_words(c, 0x350u, 72); }

/* step_then */
SFA_FUNC(08844BCC, step_then_08844BCC) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A12FF0u, 0x08844BFCu, f_08821424, NULL); }
SFA_FUNC(08846668, step_then_08846668) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A13298u, 0x08846698u, f_08821424, NULL); }
SFA_FUNC(08846900, step_then_08846900) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A132B8u, 0x08846930u, f_08821424, NULL); }
SFA_FUNC(088469A8, step_then_088469A8) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A132C8u, 0x088469D8u, f_08821424, NULL); }
SFA_FUNC(08860F18, step_then_08860F18) { run_step_then(c, ARG(0), *B(ARG(0) + 6), 0x08A194D4u, 0x08860F48u, f_08862DF8, NULL); }
SFA_FUNC(0887F4E8, step_then_0887F4E8) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A245C0u, 0x0887F518u, f_088215C4, NULL); }
SFA_FUNC(088822D8, step_then_088822D8) { run_step_then(c, ARG(0), *B(ARG(0) + 3), 0x08A24C74u, 0x08882308u, f_088215C4, NULL); }
SFA_FUNC(088A90F4, step_then_088A90F4) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A2BFF8u, 0x088A9124u, f_08821424, NULL); }
SFA_FUNC(088F50F4, step_then_088F50F4) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A455B8u, 0x088F5124u, f_0886DDCC, NULL); }
SFA_FUNC(088F5360, step_then_088F5360) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A455CCu, 0x088F5390u, f_0886DDCC, NULL); }
SFA_FUNC(088F5654, step_then_088F5654) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A455DCu, 0x088F5684u, f_0886DDCC, NULL); }
SFA_FUNC(088FB684, step_then_088FB684) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A498A4u, 0x088FB6B4u, f_0886DDCC, NULL); }
SFA_FUNC(088FB8A8, step_then_088FB8A8) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A498B8u, 0x088FB8D8u, f_0886DDCC, NULL); }
SFA_FUNC(088FFBDC, step_then_088FFBDC) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A4BBBCu, 0x088FFC0Cu, f_0886DDCC, NULL); }
SFA_FUNC(089005C8, step_then_089005C8) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A4BC30u, 0x089005F8u, f_08821424, NULL); }
SFA_FUNC(08904520, step_then_08904520) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A51688u, 0x08904550u, f_0886DDCC, NULL); }
SFA_FUNC(089046FC, step_then_089046FC) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A51698u, 0x0890472Cu, f_0886DDCC, NULL); }
SFA_FUNC(089137C4, step_then_089137C4) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A5B120u, 0x089137F4u, f_088215C4, NULL); }
SFA_FUNC(08919E58, step_then_08919E58) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A643E8u, 0x08919E88u, f_0886DDCC, NULL); }
SFA_FUNC(089233D8, step_then_089233D8) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A66E60u, 0x08923408u, f_0886DDCC, NULL); }
SFA_FUNC(089235B4, step_then_089235B4) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A66E74u, 0x089235E4u, f_0886DDCC, NULL); }
SFA_FUNC(08933FD8, step_then_08933FD8) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A706C4u, 0x08934008u, f_08861848, NULL); }
SFA_FUNC(0893917C, step_then_0893917C) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A709A4u, 0x089391ACu, f_0886DDCC, NULL); }
SFA_FUNC(089401BC, step_then_089401BC) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A7459Cu, 0x089401ECu, f_0886DDCC, NULL); }
SFA_FUNC(089402B4, step_then_089402B4) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A745B4u, 0x089402E4u, f_0886DDCC, NULL); }
SFA_FUNC(08945338, step_then_08945338) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A7659Cu, 0x08945368u, f_0886DDCC, NULL); }
SFA_FUNC(08946F4C, step_then_08946F4C) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A7667Cu, 0x08946F7Cu, f_0886DDCC, NULL); }
SFA_FUNC(08952000, step_then_08952000) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A7E960u, 0x08952030u, f_0886DDCC, NULL); }
SFA_FUNC(089521DC, step_then_089521DC) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A7E970u, 0x0895220Cu, f_0886DDCC, NULL); }
SFA_FUNC(08953D34, step_then_08953D34) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A830BCu, 0x08953D64u, f_0886DDCC, NULL); }
SFA_FUNC(08954894, step_then_08954894) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A83170u, 0x089548C4u, f_0886DDCC, NULL); }
SFA_FUNC(089554C4, step_then_089554C4) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A831D0u, 0x089554F4u, f_0886DDCC, NULL); }
SFA_FUNC(0895A43C, step_then_0895A43C) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A84358u, 0x0895A46Cu, f_0886DDCC, NULL); }
SFA_FUNC(0895A880, step_then_0895A880) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A8437Cu, 0x0895A8B0u, f_08821424, NULL); }
SFA_FUNC(0896A5F8, step_then_0896A5F8) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A8BA04u, 0x0896A628u, f_08821424, NULL); }
SFA_FUNC(0896F18C, step_then_0896F18C) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A8DFFCu, 0x0896F1BCu, f_0886DDCC, NULL); }
SFA_FUNC(08977F50, step_then_08977F50) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A902ECu, 0x08977F80u, f_0886DDCC, NULL); }
SFA_FUNC(089780FC, step_then_089780FC) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A902FCu, 0x0897812Cu, f_0886DDCC, NULL); }
SFA_FUNC(089807CC, step_then_089807CC) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A92860u, 0x089807FCu, f_08821424, NULL); }
SFA_FUNC(08982904, step_then_08982904) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A92B84u, 0x08982934u, f_088215C4, NULL); }
SFA_FUNC(0898D318, step_then_0898D318) { run_step_then(c, ARG(0), *B(ARG(0) + 5), 0x08A95890u, 0x0898D348u, f_08821424, NULL); }
SFA_FUNC(0898D690, step_then_0898D690) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A9589Cu, 0x0898D6C0u, f_08821424, NULL); }
SFA_FUNC(0898D764, step_then_0898D764) { run_step_then(c, ARG(0), *B(ARG(0) + 4), 0x08A958ACu, 0x0898D794u, f_08821424, NULL); }
SFA_FUNC(0899C8F4, step_then_0899C8F4) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A9AECCu, 0x0899C924u, f_0886DDCC, NULL); }
SFA_FUNC(089A1C84, step_then_089A1C84) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08A9C144u, 0x089A1CB4u, f_0886DEC8, NULL); }
SFA_FUNC(089AD208, step_then_089AD208) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08AA2BCCu, 0x089AD238u, f_0886DDCC, NULL); }
SFA_FUNC(089AEAA0, step_then_089AEAA0) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08AA2C80u, 0x089AEAD0u, f_0886DDCC, NULL); }
SFA_FUNC(089AECC4, step_then_089AECC4) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08AA2C94u, 0x089AECF4u, f_0886DDCC, NULL); }
SFA_FUNC(089B2784, step_then_089B2784) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08AA3D44u, 0x089B27B4u, f_0886DDCC, NULL); }
SFA_FUNC(089B6504, step_then_089B6504) { run_step_then(c, ARG(0), *B(ARG(0) + 7), 0x08AA70E0u, 0x089B6534u, f_089B7598, NULL); }

/* up_then_call */
SFA_FUNC(088F1D00, up_then_088F1D00) { up_then_call(c, 5, 0xFu, f_0887DF88, 0x088F1D1Cu); }
SFA_FUNC(088FF704, up_then_088FF704) { up_then_call(c, 7, 0x27u, f_088616EC, 0x088FF720u); }
SFA_FUNC(088FFE98, up_then_088FFE98) { up_then_call(c, 7, 0x30u, f_088616EC, 0x088FFEB4u); }
SFA_FUNC(08907D6C, up_then_08907D6C) { up_then_call(c, 7, 0x1Eu, f_088616EC, 0x08907D88u); }
SFA_FUNC(0890C890, up_then_0890C890) { up_then_call(c, 7, 0x31u, f_088616EC, 0x0890C8ACu); }
SFA_FUNC(089126C0, up_then_089126C0) { up_then_call(c, 7, 0x2Du, f_088616EC, 0x089126DCu); }
SFA_FUNC(08917200, up_then_08917200) { up_then_call(c, 7, 0x43u, f_088616EC, 0x0891721Cu); }
SFA_FUNC(08917514, up_then_08917514) { up_then_call(c, 7, 0x45u, f_088616EC, 0x08917530u); }
SFA_FUNC(0891BA98, up_then_0891BA98) { up_then_call(c, 7, 0x25u, f_088616EC, 0x0891BAB4u); }
SFA_FUNC(0891BFE4, up_then_0891BFE4) { up_then_call(c, 7, 0x27u, f_088616EC, 0x0891C000u); }
SFA_FUNC(08923420, up_then_08923420) { up_then_call(c, 7, 0x33u, f_088616EC, 0x0892343Cu); }
SFA_FUNC(089235FC, up_then_089235FC) { up_then_call(c, 7, 0x35u, f_088616EC, 0x08923618u); }
SFA_FUNC(089281FC, up_then_089281FC) { up_then_call(c, 7, 0x1Bu, f_088616EC, 0x08928218u); }
SFA_FUNC(089391C4, up_then_089391C4) { up_then_call(c, 7, 0x3Au, f_088616EC, 0x089391E0u); }
SFA_FUNC(08939768, up_then_08939768) { up_then_call(c, 7, 0x3Cu, f_088616EC, 0x08939784u); }
SFA_FUNC(0895632C, up_then_0895632C) { up_then_call(c, 7, 0x2Fu, f_088616EC, 0x08956348u); }
SFA_FUNC(089564CC, up_then_089564CC) { up_then_call(c, 7, 0x31u, f_088616EC, 0x089564E8u); }
SFA_FUNC(0896062C, up_then_0896062C) { up_then_call(c, 7, 0x2Du, f_088616EC, 0x08960648u); }
SFA_FUNC(0896584C, up_then_0896584C) { up_then_call(c, 7, 0x2u, f_088616EC, 0x08965868u); }
SFA_FUNC(0896659C, up_then_0896659C) { up_then_call(c, 5, 0xFu, f_0887DF88, 0x089665B8u); }
SFA_FUNC(08969DC8, up_then_08969DC8) { up_then_call(c, 7, 0x3u, f_088616EC, 0x08969DE4u); }
SFA_FUNC(0896EE90, up_then_0896EE90) { up_then_call(c, 7, 0x39u, f_088616EC, 0x0896EEACu); }
SFA_FUNC(0897C674, up_then_0897C674) { up_then_call(c, 7, 0x4u, f_088616EC, 0x0897C690u); }
SFA_FUNC(08980330, up_then_08980330) { up_then_call(c, 7, 0x2u, f_088616EC, 0x0898034Cu); }
SFA_FUNC(08991F28, up_then_08991F28) { up_then_call(c, 7, 0x2Du, f_088616EC, 0x08991F44u); }
SFA_FUNC(0899C5EC, up_then_0899C5EC) { up_then_call(c, 7, 0x12u, f_088616EC, 0x0899C608u); }
SFA_FUNC(089A1718, up_then_089A1718) { up_then_call(c, 7, 0x30u, f_088616EC, 0x089A1734u); }
SFA_FUNC(089B6FB8, up_then_089B6FB8) { up_then_call(c, 7, 0x2Du, f_088616EC, 0x089B6FD4u); }
SFA_FUNC(089BD6F4, up_then_089BD6F4) { up_then_call(c, 7, 0x45u, f_088616EC, 0x089BD710u); }
SFA_FUNC(089C3048, up_then_089C3048) { up_then_call(c, 7, 0x29u, f_088616EC, 0x089C3064u); }
SFA_FUNC(089C9B94, up_then_089C9B94) { up_then_call(c, 7, 0x3Cu, f_088616EC, 0x089C9BB0u); }

/* set_then_call */
SFA_FUNC(088822B4, set_then_088822B4) { set_then_call(c, 9, 0x1u, 0x27u, f_0887DF88, 0x088822CCu); }
SFA_FUNC(088F513C, set_then_088F513C) { set_then_call(c, 7, 0x1u, 0x29u, f_088616EC, 0x088F5154u); }
SFA_FUNC(088F53A8, set_then_088F53A8) { set_then_call(c, 7, 0x1u, 0x29u, f_088616EC, 0x088F53C0u); }
SFA_FUNC(088FCF7C, set_then_088FCF7C) { set_then_call(c, 7, 0x5u, 0x21u, f_08861674, 0x088FCF94u); }
SFA_FUNC(0890D6F4, set_then_0890D6F4) { set_then_call(c, 9, 0x1u, 0x1Au, f_0890DAC8, 0x0890D70Cu); }
SFA_FUNC(08912BD0, set_then_08912BD0) { set_then_call(c, 7, 0x7u, 0x2u, f_088616EC, 0x08912BE8u); }
SFA_FUNC(0891E0E4, set_then_0891E0E4) { set_then_call(c, 9, 0x1u, 0x1u, f_0891E914, 0x0891E0FCu); }
SFA_FUNC(0891E2CC, set_then_0891E2CC) { set_then_call(c, 9, 0x1u, 0xBu, f_0891E914, 0x0891E2E4u); }
SFA_FUNC(089468FC, set_then_089468FC) { set_then_call(c, 7, 0x5u, 0x1u, f_088616EC, 0x08946914u); }
SFA_FUNC(08946C34, set_then_08946C34) { set_then_call(c, 7, 0x4u, 0x3u, f_088616EC, 0x08946C4Cu); }
SFA_FUNC(089AEA00, set_then_089AEA00) { set_then_call(c, 7, 0x1u, 0x20u, f_088616EC, 0x089AEA18u); }

/* by_sign_75b */
SFA_FUNC(088FEE7C, by_sign_088FEE7C) { by_sign(c, 75, f_0886469C, 0x088FEEACu, f_08861848, 0x088FEE98u); }
SFA_FUNC(088FF00C, by_sign_088FF00C) { by_sign(c, 75, f_0886469C, 0x088FF03Cu, f_08861848, 0x088FF028u); }
SFA_FUNC(088FF85C, by_sign_088FF85C) { by_sign(c, 75, f_0886469C, 0x088FF88Cu, f_08861848, 0x088FF878u); }
SFA_FUNC(088FFBA0, by_sign_088FFBA0) { by_sign(c, 75, f_0886469C, 0x088FFBD0u, f_08861848, 0x088FFBBCu); }
SFA_FUNC(088FFE5C, by_sign_088FFE5C) { by_sign(c, 75, f_0886469C, 0x088FFE8Cu, f_08861848, 0x088FFE78u); }
SFA_FUNC(0891BB98, by_sign_0891BB98) { by_sign(c, 75, f_0886469C, 0x0891BBC8u, f_08861848, 0x0891BBB4u); }
SFA_FUNC(08920548, by_sign_08920548) { by_sign(c, 75, f_08864740, 0x08920578u, f_08861848, 0x08920564u); }
SFA_FUNC(0895643C, by_sign_0895643C) { by_sign(c, 75, f_0886469C, 0x0895646Cu, f_08861848, 0x08956458u); }
SFA_FUNC(0899ACCC, by_sign_0899ACCC) { by_sign(c, 75, f_0886469C, 0x0899ACFCu, f_08861848, 0x0899ACE8u); }
SFA_FUNC(0899BA80, by_sign_0899BA80) { by_sign(c, 75, f_0886469C, 0x0899BAB0u, f_08861848, 0x0899BA9Cu); }
SFA_FUNC(0899C734, by_sign_0899C734) { by_sign(c, 75, f_0886469C, 0x0899C764u, f_08861848, 0x0899C750u); }
SFA_FUNC(0899C8B8, by_sign_0899C8B8) { by_sign(c, 75, f_0886469C, 0x0899C8E8u, f_08861848, 0x0899C8D4u); }
SFA_FUNC(0899CBC4, by_sign_0899CBC4) { by_sign(c, 75, f_0886469C, 0x0899CBF4u, f_08861848, 0x0899CBE0u); }

/* two_calls */
SFA_FUNC(0887EAF8, two_calls_0887EAF8) { two_calls(c, f_088219B0, f_088215C4, 0x0887EB0Cu); }
SFA_FUNC(0890D668, two_calls_0890D668) { two_calls(c, f_0890DB44, f_0890DAA8, 0x0890D67Cu); }
SFA_FUNC(0890D9EC, two_calls_0890D9EC) { two_calls(c, f_088219B0, f_08821424, 0x0890DA00u); }
SFA_FUNC(08931EB8, two_calls_08931EB8) { two_calls(c, f_08861848, f_0893202C, 0x08931ECCu); }
SFA_FUNC(08947BD0, two_calls_08947BD0) { two_calls(c, f_08861848, f_0886DDCC, 0x08947BE4u); }
SFA_FUNC(08957628, two_calls_08957628) { two_calls(c, f_088219B0, f_08821424, 0x0895763Cu); }
SFA_FUNC(0895AB60, two_calls_0895AB60) { two_calls(c, f_088219B0, f_08821424, 0x0895AB74u); }
SFA_FUNC(0896A3C4, two_calls_0896A3C4) { two_calls(c, f_08861848, f_0886DDCC, 0x0896A3D8u); }
SFA_FUNC(089806C4, two_calls_089806C4) { two_calls(c, f_088768F0, f_08821424, 0x089806D8u); }
SFA_FUNC(089B29CC, two_calls_089B29CC) { two_calls(c, f_089B298C, f_089B29F8, 0x089B29E0u); }
SFA_FUNC(089B2EA8, two_calls_089B2EA8) { two_calls(c, f_088219B0, f_08821424, 0x089B2EBCu); }
SFA_FUNC(089B6CA0, two_calls_089B6CA0) { two_calls(c, f_088D3A80, f_089B7598, 0x089B6CB4u); }
SFA_FUNC(089D2CEC, two_calls_089D2CEC) { two_calls(c, f_08821AA8, f_088215C4, 0x089D2D00u); }

/* at_least */
SFA_FUNC(088FDB68, at_least_088FDB68) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 48; }
SFA_FUNC(08902518, at_least_08902518) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 72; }
SFA_FUNC(089068CC, at_least_089068CC) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 72; }
SFA_FUNC(08926608, at_least_08926608) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 48; }
SFA_FUNC(0892AEB0, at_least_0892AEB0) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 48; }
SFA_FUNC(08930590, at_least_08930590) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 48; }
SFA_FUNC(0894FFE0, at_least_0894FFE0) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 72; }
SFA_FUNC(0895CD84, at_least_0895CD84) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 48; }
SFA_FUNC(089679B0, at_least_089679B0) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 48; }
SFA_FUNC(08973BA0, at_least_08973BA0) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 48; }
SFA_FUNC(0899B6D4, at_least_0899B6D4) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 48; }
SFA_FUNC(0899F2EC, at_least_0899F2EC) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 48; }
SFA_FUNC(089A6444, at_least_089A6444) { c->r[4] = (uint32_t)S16(ARG(0) + 366); c->r[2] = (int32_t)c->r[4] >= 48; }

/* by_sign_two */
SFA_FUNC(088EFF40, by_sign_two_088EFF40) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x088EFF60u, f_08861848, 0x088EFF78u); }
SFA_FUNC(088F3F00, by_sign_two_088F3F00) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x088F3F20u, f_08861848, 0x088F3F38u); }
SFA_FUNC(088F4334, by_sign_two_088F4334) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x088F4354u, f_08861848, 0x088F436Cu); }
SFA_FUNC(088F46FC, by_sign_two_088F46FC) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x088F471Cu, f_08861848, 0x088F4734u); }
SFA_FUNC(088F6E74, by_sign_two_088F6E74) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x088F6E94u, f_08861848, 0x088F6EACu); }
SFA_FUNC(088F8A54, by_sign_two_088F8A54) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x088F8A74u, f_08861848, 0x088F8A8Cu); }
SFA_FUNC(088F94EC, by_sign_two_088F94EC) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x088F950Cu, f_08861848, 0x088F9524u); }
SFA_FUNC(08903318, by_sign_two_08903318) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x08903338u, f_08861848, 0x08903350u); }
SFA_FUNC(08904330, by_sign_two_08904330) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x08904350u, f_08861848, 0x08904368u); }
SFA_FUNC(08906144, by_sign_two_08906144) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x08906164u, f_08861848, 0x0890617Cu); }
SFA_FUNC(089506A4, by_sign_two_089506A4) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x089506C4u, f_08861848, 0x089506DCu); }
SFA_FUNC(08950E08, by_sign_two_08950E08) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x08950E28u, f_08861848, 0x08950E40u); }
SFA_FUNC(08951940, by_sign_two_08951940) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x08951960u, f_08861848, 0x08951978u); }
SFA_FUNC(08951CE0, by_sign_two_08951CE0) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x08951D00u, f_08861848, 0x08951D18u); }
SFA_FUNC(08951E10, by_sign_two_08951E10) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x08951E30u, f_08861848, 0x08951E48u); }
SFA_FUNC(089627BC, by_sign_two_089627BC) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x089627DCu, f_08861848, 0x089627F4u); }
SFA_FUNC(089A1200, by_sign_two_089A1200) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x089A1220u, f_08861848, 0x089A1238u); }
SFA_FUNC(089AA284, by_sign_two_089AA284) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x089AA2A4u, f_08861848, 0x089AA2BCu); }
SFA_FUNC(089AC970, by_sign_two_089AC970) { by_sign_two(c, 75, f_0886A530, f_0886469C, 0x089AC990u, f_08861848, 0x089AC9A8u); }

/* up_copy_call */
SFA_FUNC(0885EF30, up_copy_0885EF30) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x0885EF54u); }
SFA_FUNC(088F2344, up_copy_088F2344) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x088F2368u); }
SFA_FUNC(088FBB60, up_copy_088FBB60) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x088FBB84u); }
SFA_FUNC(08900018, up_copy_08900018) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x0890003Cu); }
SFA_FUNC(08914428, up_copy_08914428) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x0891444Cu); }
SFA_FUNC(08918318, up_copy_08918318) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x0891833Cu); }
SFA_FUNC(0891FD48, up_copy_0891FD48) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x0891FD6Cu); }
SFA_FUNC(08924934, up_copy_08924934) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x08924958u); }
SFA_FUNC(08933D04, up_copy_08933D04) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x08933D28u); }
SFA_FUNC(08940430, up_copy_08940430) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x08940454u); }
SFA_FUNC(08961B78, up_copy_08961B78) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x08961B9Cu); }
SFA_FUNC(08966920, up_copy_08966920) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x08966944u); }
SFA_FUNC(0898307C, up_copy_0898307C) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x089830A0u); }
SFA_FUNC(089892B8, up_copy_089892B8) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x089892DCu); }
SFA_FUNC(0898C818, up_copy_0898C818) { up_copy_call(c, 7, 697, 11, f_088616EC, 0x0898C83Cu); }
SFA_FUNC(0898CB14, up_copy_0898CB14) { up_copy_call(c, 7, 697, 11, f_088616EC, 0x0898CB38u); }
SFA_FUNC(089A2894, up_copy_089A2894) { up_copy_call(c, 7, 697, 11, f_0886163C, 0x089A28B8u); }
SFA_FUNC(089AEF7C, up_copy_089AEF7C) { up_copy_call(c, 6, 697, 11, f_0886163C, 0x089AEFA0u); }
SFA_FUNC(089B4264, up_copy_089B4264) { up_copy_call(c, 7, 697, 11, f_0886163C, 0x089B4288u); }
SFA_FUNC(089B8260, up_copy_089B8260) { up_copy_call(c, 7, 697, 11, f_0886163C, 0x089B8284u); }
SFA_FUNC(089BEC40, up_copy_089BEC40) { up_copy_call(c, 7, 697, 11, f_0886163C, 0x089BEC64u); }
SFA_FUNC(089C5E2C, up_copy_089C5E2C) { up_copy_call(c, 7, 697, 11, f_0886163C, 0x089C5E50u); }

/* step_while_below */
SFA_FUNC(089CF8EC, step_below_089CF8EC) { step_while_below(c, 119, 2, 5, 0x08AB64B8u, 0x089CF940u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089CFAC8, step_below_089CFAC8) { step_while_below(c, 119, 2, 5, 0x08AB64C8u, 0x089CFB1Cu, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D03FC, step_below_089D03FC) { step_while_below(c, 119, 2, 5, 0x08AB6510u, 0x089D0450u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D0570, step_below_089D0570) { step_while_below(c, 119, 2, 5, 0x08AB651Cu, 0x089D05C4u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D06A4, step_below_089D06A4) { step_while_below(c, 119, 2, 5, 0x08AB6528u, 0x089D06F8u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D07FC, step_below_089D07FC) { step_while_below(c, 119, 2, 5, 0x08AB6538u, 0x089D0850u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D0D50, step_below_089D0D50) { step_while_below(c, 119, 2, 5, 0x08AB6568u, 0x089D0DA4u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D0ED8, step_below_089D0ED8) { step_while_below(c, 119, 2, 5, 0x08AB6578u, 0x089D0F2Cu, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D118C, step_below_089D118C) { step_while_below(c, 119, 2, 5, 0x08AB6594u, 0x089D11E0u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D13DC, step_below_089D13DC) { step_while_below(c, 119, 2, 5, 0x08AB65A4u, 0x089D1430u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D17A0, step_below_089D17A0) { step_while_below(c, 119, 2, 5, 0x08AB65B0u, 0x089D17F4u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D1984, step_below_089D1984) { step_while_below(c, 119, 2, 5, 0x08AB65C0u, 0x089D19D8u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D1ACC, step_below_089D1ACC) { step_while_below(c, 119, 2, 5, 0x08AB65CCu, 0x089D1B20u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D1DD4, step_below_089D1DD4) { step_while_below(c, 119, 2, 5, 0x08AB65E8u, 0x089D1E28u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D1EF4, step_below_089D1EF4) { step_while_below(c, 119, 2, 5, 0x08AB65F4u, 0x089D1F48u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D2014, step_below_089D2014) { step_while_below(c, 119, 2, 5, 0x08AB6600u, 0x089D2068u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D2154, step_below_089D2154) { step_while_below(c, 119, 2, 5, 0x08AB660Cu, 0x089D21A8u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D2504, step_below_089D2504) { step_while_below(c, 119, 2, 5, 0x08AB661Cu, 0x089D2558u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D298C, step_below_089D298C) { step_while_below(c, 119, 2, 5, 0x08AB6640u, 0x089D29E0u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D2D54, step_below_089D2D54) { step_while_below(c, 119, 2, 5, 0x08AB665Cu, 0x089D2DA8u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D2F20, step_below_089D2F20) { step_while_below(c, 119, 2, 5, 0x08AB666Cu, 0x089D2F74u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D333C, step_below_089D333C) { step_while_below(c, 119, 2, 5, 0x08AB6698u, 0x089D3390u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D3654, step_below_089D3654) { step_while_below(c, 119, 2, 5, 0x08AB66A8u, 0x089D36A8u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D3878, step_below_089D3878) { step_while_below(c, 119, 2, 5, 0x08AB66C4u, 0x089D38CCu, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D3CA8, step_below_089D3CA8) { step_while_below(c, 119, 2, 5, 0x08AB66DCu, 0x089D3CFCu, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D3DF0, step_below_089D3DF0) { step_while_below(c, 119, 2, 5, 0x08AB66ECu, 0x089D3E44u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D4088, step_below_089D4088) { step_while_below(c, 119, 2, 5, 0x08AB670Cu, 0x089D40DCu, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D42CC, step_below_089D42CC) { step_while_below(c, 119, 2, 5, 0x08AB6728u, 0x089D4320u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D45C0, step_below_089D45C0) { step_while_below(c, 119, 2, 5, 0x08AB6738u, 0x089D4614u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D4A04, step_below_089D4A04) { step_while_below(c, 119, 2, 5, 0x08AB6748u, 0x089D4A58u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D4EDC, step_below_089D4EDC) { step_while_below(c, 119, 2, 5, 0x08AB6764u, 0x089D4F30u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D50A0, step_below_089D50A0) { step_while_below(c, 119, 2, 5, 0x08AB677Cu, 0x089D50F4u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D5188, step_below_089D5188) { step_while_below(c, 119, 2, 5, 0x08AB678Cu, 0x089D51DCu, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D52BC, step_below_089D52BC) { step_while_below(c, 119, 2, 5, 0x08AB679Cu, 0x089D5310u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D567C, step_below_089D567C) { step_while_below(c, 119, 2, 5, 0x08AB67C8u, 0x089D56D0u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D58CC, step_below_089D58CC) { step_while_below(c, 119, 2, 5, 0x08AB67E4u, 0x089D5920u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D5A88, step_below_089D5A88) { step_while_below(c, 119, 2, 5, 0x08AB67F4u, 0x089D5ADCu, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D5CD0, step_below_089D5CD0) { step_while_below(c, 119, 2, 5, 0x08AB6810u, 0x089D5D24u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D5F10, step_below_089D5F10) { step_while_below(c, 119, 2, 5, 0x08AB6828u, 0x089D5F64u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D6038, step_below_089D6038) { step_while_below(c, 119, 2, 5, 0x08AB6834u, 0x089D608Cu, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D61F0, step_below_089D61F0) { step_while_below(c, 119, 2, 5, 0x08AB6840u, 0x089D6244u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089D63A4, step_below_089D63A4) { step_while_below(c, 119, 2, 5, 0x08AB6854u, 0x089D63F8u, f_088215C4, 4, 0x2u); }
SFA_FUNC(089DCD3C, step_below_089DCD3C) { step_while_below(c, 119, 2, 5, 0x08AB6E00u, 0x089DCD90u, f_088215C4, 4, 0x2u); }
