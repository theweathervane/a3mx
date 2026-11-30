/* The smallest routines, one or two lines each: fields set or read, the answers some checks give, ends
 * of routines whose frames they give back, and a few that never come back (the PSP code loops on
 * itself). Many are entered part-way through a PSP function, so the ones that give back a frame or
 * read the caller's saved registers keep working on the registers on purpose; the rest are plain.
 * Written by reading the translations; checked with the snapshot test where it can run them.
 */
#include "step.h"
#include "../guest_mem.h"

/* Ends of routines: the return address given back from a 0x10 (at +0) or 0x20 (at +16) frame. */
SFA_FUNC(08804904, tail_frame10_a) { c->r[31] = *W(c->r[29]); c->r[29] += 0x10; }
SFA_FUNC(088049C0, tail_frame10_b) { c->r[31] = *W(c->r[29]); c->r[29] += 0x10; }
SFA_FUNC(088049DC, tail_frame10_c) { c->r[31] = *W(c->r[29]); c->r[29] += 0x10; }
SFA_FUNC(0883F170, tail_frame20) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }

/* Stops: the original loops on itself for good. */
SFA_FUNC(0881BD20, stop_0881BD20) { (void)c; for (;;) { } }
SFA_FUNC(08897000, stop_08897000) { (void)c; for (;;) { } }
SFA_FUNC(088DC3CC, stop_088DC3CC) { (void)c; for (;;) { } }
SFA_FUNC(088E0720, stop_088E0720) { (void)c; for (;;) { } }

/* (obj): a field set (the value left in a1). */
SFA_FUNC(08817CF4, obj_2_is_7) { ARG(1) = 7; *B(ARG(0) + 2) = 7; }
SFA_FUNC(08818390, obj_2_is_1) { ARG(1) = 1; *B(ARG(0) + 2) = 1; }
SFA_FUNC(0883AFE8, obj_8_is_9) { ARG(1) = 9; *H(ARG(0) + 8) = 9; }
SFA_FUNC(08840950, obj_24_is_7) { ARG(1) = 7; *H(ARG(0) + 24) = 7; }
SFA_FUNC(0884200C, obj_1_clear) { *B(ARG(0) + 1) = 0; }
SFA_FUNC(088CFA98, obj_93_is_1_a) { ARG(1) = 1; *B(ARG(0) + 93) = 1; }
SFA_FUNC(088D1628, obj_93_is_1_b) { ARG(1) = 1; *B(ARG(0) + 93) = 1; }
SFA_FUNC(08947EB4, obj_step_is_2) { ARG(1) = 2; *B(ARG(0) + 4) = 2; }
SFA_FUNC(089CD704, obj_82_clear) { *H(ARG(0) + 82) = 0; }
SFA_FUNC(0892DC70, fighter_123_696_clear) { *B(ARG(0) + 123) = 0; *B(ARG(0) + 696) = 0; }

/* (fighter, a1, a2, n): its +574 = n - 1. */
SFA_FUNC(08859540, fighter_574_from_a3) { ARG(1) = ARG(3) - 1u; *B(ARG(0) + 574) = (uint8_t)ARG(1); }
/* (obj, a1, n): its +6 = n + 1. */
SFA_FUNC(08899714, obj_6_from_a2) { ARG(1) = ARG(2) + 1u; *B(ARG(0) + 6) = (uint8_t)ARG(1); }
/* (fighter): its +194 = 1; 1 returned. */
SFA_FUNC(08953BD8, fighter_194_is_1) { c->r[2] = 1; *B(ARG(0) + 194) = 1; }

/* Answers. */
SFA_FUNC(088785DC, second_arg_a) { c->r[2] = ARG(1); }
SFA_FUNC(088786C4, second_arg_b) { c->r[2] = ARG(1); }
SFA_FUNC(08878780, second_arg_c) { c->r[2] = ARG(1); }
SFA_FUNC(088D7DAC, yes_088D7DAC) { c->r[2] = 1; }
SFA_FUNC(088DD1A0, record_3820) { c->r[2] = 0x09523820u; }
SFA_FUNC(089E0CB4, float_zero_a) { c->f[0] = 0; }
SFA_FUNC(089E0CBC, float_zero_b) { c->f[0] = 0; }
SFA_FUNC(088F3388, fighter_73) { c->r[2] = (uint32_t)S8(ARG(0) + 73); }
SFA_FUNC(088FDB20, fighter_536_clear_a) { c->r[2] = *B(ARG(0) + 536) == 0; }
SFA_FUNC(089265CC, fighter_536_clear_b) { c->r[2] = *B(ARG(0) + 536) == 0; }
SFA_FUNC(08930550, fighter_536_clear_c) { c->r[2] = *B(ARG(0) + 536) == 0; }
SFA_FUNC(08935934, fighter_536_clear_d) { c->r[2] = *B(ARG(0) + 536) == 0; }
SFA_FUNC(0893DCB0, fighter_536_clear_e) { c->r[2] = *B(ARG(0) + 536) == 0; }
SFA_FUNC(089068C0, fighter_254_clear) { c->r[2] = (uint32_t)S8(ARG(0) + 254) == 0; }
SFA_FUNC(0892E028, fighter_752_bit_8) { c->r[2] = *H(ARG(0) + 752) & 0x8u; }
SFA_FUNC(0892E170, fighter_752_bits_3) { c->r[2] = *H(ARG(0) + 752) & 0x3u; }
SFA_FUNC(0892E1E4, fighter_752_bit_4) { c->r[2] = *H(ARG(0) + 752) & 0x4u; }
SFA_FUNC(0892E254, fighter_760_bits_3f0) { c->r[2] = *H(ARG(0) + 760) & 0x3F0u; }
SFA_FUNC(08939B00, obj_falling) { c->r[2] = (int32_t)*W(ARG(0) + 100) < 0; }

/* (a0, rec): the rec's +4 = 0x2000; 0 returned (v1 left 0x2000). */
SFA_FUNC(088048DC, rec_4_is_2000) { c->r[3] = 0x2000; c->r[2] = 0; *W(ARG(1) + 4) = 0x2000; }
/* (p): *p = -1; 0 returned (v1 left -1). */
SFA_FUNC(088049F0, word_minus_one) { c->r[3] = 0xFFFFFFFFu; c->r[2] = 0; *W(ARG(0)) = 0xFFFFFFFFu; }
/* The end of a routine with s0 kept in a 0x10 frame (s0 at +0, the return address at +4). */
SFA_FUNC(08804974, tail_frame10_s0) { c->r[31] = *W(c->r[29] + 4); c->r[16] = *W(c->r[29]); c->r[29] += 0x10; }
/* (rec): its word and its +4 byte cleared. */
SFA_FUNC(08806FF0, rec_clear_word_and_4) { *W(ARG(0)) = 0; *B(ARG(0) + 4) = 0; }
/* The word at 0x08E76078. */
SFA_FUNC(08807F00, word_6078) { ARG(0) = 0x08E76068u; c->r[2] = *W(0x08E76068u + 16); }
/* The low byte of the word at 0x08A03788. */
SFA_FUNC(08808408, byte_3788) { ARG(0) = 0x08A00000u; c->r[2] = *W(0x08A00000u + 14216) & 0xFF; }
/* (rec): its +80 grows by its +132. */
SFA_FUNC(0881D894, rec_80_by_132) {
    c->r[6] = *W(ARG(0) + 132);
    c->r[5] = *W(ARG(0) + 80) + c->r[6];
    *W(ARG(0) + 80) = c->r[5];
}
/* The end of a routine with s0 kept (0x20 frame): 1 returned. */
SFA_FUNC(08869FC4, tail_yes_s0) {
    c->r[2] = 1;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
/* A stop: a 0x10 frame is made, the return address kept, and the original loops for good. */
SFA_FUNC(088772B0, stop_088772B0) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    for (;;) { }
}
/* (fighter, n): +506 takes +494; n returned (a2 left holding it). Three copies. */
static void keep_494_return_n(Cpu *c) {
    c->r[6] = (uint32_t)S16(ARG(0) + 494);
    c->r[2] = ARG(1);
    *H(ARG(0) + 506) = (uint16_t)c->r[6];
}
SFA_FUNC(088785E4, keep_494_return_n_a) { keep_494_return_n(c); }
SFA_FUNC(088786CC, keep_494_return_n_b) { keep_494_return_n(c); }
SFA_FUNC(08878788, keep_494_return_n_c) { keep_494_return_n(c); }
/* (a, b): the bytes *a and *b swapped. */
SFA_FUNC(088A1030, swap_bytes) {
    c->r[6] = (uint32_t)S8(ARG(1));
    c->r[7] = (uint32_t)S8(ARG(0));
    *B(ARG(0)) = (uint8_t)c->r[6];
    *B(ARG(1)) = (uint8_t)c->r[7];
}
/* (obj): its +82 one up. */
SFA_FUNC(088A8DC4, obj_82_up) { ARG(1) = (uint32_t)S16(ARG(0) + 82) + 1u; *H(ARG(0) + 82) = (uint16_t)ARG(1); }
/* (obj): its step one up and +1 cleared. */
SFA_FUNC(088B1E78, obj_next_step_clear_1) {
    c->r[5] = *B(ARG(0) + 4);
    *B(ARG(0) + 1) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
}
/* The byte at 0x095239BB cleared; the one at 0x09523708 cleared. */
SFA_FUNC(088D7E70, clear_39bb) { ARG(0) = 0x09523980u; *B(0x09523980u + 59) = 0; }
SFA_FUNC(088E4770, clear_3708) { ARG(0) = 0x095236E0u; *B(0x095236E0u + 40) = 0; }
/* The record at 0x095238B8. */
SFA_FUNC(088DD298, record_38b8) { ARG(0) = 0x09520000u; c->r[2] = 0x095238B8u; }
/* (fighter): whether its +386 is not below zero (a0 left holding it). */
static void fighter_386_not_negative(Cpu *c) {
    ARG(0) = (uint32_t)S8(ARG(0) + 386);
    c->r[2] = ((int32_t)ARG(0) < 0) ^ 1;
}
SFA_FUNC(089023D0, fighter_386_ok_a) { fighter_386_not_negative(c); }
SFA_FUNC(08909FE0, fighter_386_ok_b) { fighter_386_not_negative(c); }
SFA_FUNC(08935A0C, fighter_386_ok_c) { fighter_386_not_negative(c); }
SFA_FUNC(0894FE98, fighter_386_ok_d) { fighter_386_not_negative(c); }
SFA_FUNC(08953C1C, fighter_386_ok_e) { fighter_386_not_negative(c); }
SFA_FUNC(089A6454, fighter_386_ok_f) { fighter_386_not_negative(c); }
/* (fighter): whether its +386 is 1 (a0 left holding it). */
SFA_FUNC(0895CE30, fighter_386_is_1_a) { ARG(0) = (uint32_t)S8(ARG(0) + 386); c->r[2] = (ARG(0) ^ 1) == 0; }
SFA_FUNC(089846CC, fighter_386_is_1_b) { ARG(0) = (uint32_t)S8(ARG(0) + 386); c->r[2] = (ARG(0) ^ 1) == 0; }
SFA_FUNC(0896354C, fighter_536_clear_f) { c->r[2] = *B(ARG(0) + 536) == 0; }
SFA_FUNC(0899B690, fighter_536_clear_g) { c->r[2] = *B(ARG(0) + 536) == 0; }
SFA_FUNC(089AB304, fighter_536_clear_h) { c->r[2] = *B(ARG(0) + 536) == 0; }
/* (fighter): its +197 one up. Two copies. */
SFA_FUNC(0897EAF8, fighter_197_up_a) { ARG(1) = (uint32_t)S8(ARG(0) + 197) + 1u; *B(ARG(0) + 197) = (uint8_t)ARG(1); }
SFA_FUNC(0897EC68, fighter_197_up_b) { ARG(1) = (uint32_t)S8(ARG(0) + 197) + 1u; *B(ARG(0) + 197) = (uint8_t)ARG(1); }
/* (fighter): whether bits of its +752 / +760 / +362 are set (a0 left holding the half-word). */
SFA_FUNC(0897ED90, fighter_752_has_8) { ARG(0) = *H(ARG(0) + 752); c->r[2] = (ARG(0) & 0x8u) != 0; }
SFA_FUNC(0897EDDC, fighter_752_has_4) { ARG(0) = *H(ARG(0) + 752); c->r[2] = (ARG(0) & 0x4u) != 0; }
SFA_FUNC(0897EE54, fighter_760_has_3f0) { ARG(0) = *H(ARG(0) + 760); c->r[2] = (ARG(0) & 0x3F0u) != 0; }
SFA_FUNC(0897EEC0, fighter_362_has_3) { ARG(0) = *H(ARG(0) + 362); c->r[2] = (ARG(0) & 0x3u) != 0; }
/* (fighter): it turns round (+11 flips). */
SFA_FUNC(0897EE44, fighter_turn) { ARG(1) = *B(ARG(0) + 11) ^ 1u; *B(ARG(0) + 11) = (uint8_t)ARG(1); }
SFA_FUNC(0897F9D0, fighter_696_123_clear) { *B(ARG(0) + 696) = 0; *B(ARG(0) + 123) = 0; }
/* (fighter): its +836 set to 1 (or cleared); 1 returned. */
SFA_FUNC(0898A8F8, fighter_836_is_1) { c->r[2] = 1; *W(ARG(0) + 836) = 1; }
SFA_FUNC(0898A988, fighter_836_clear) { *W(ARG(0) + 836) = 0; c->r[2] = 1; }
SFA_FUNC(0898DA68, obj_step_is_2_b) { ARG(1) = 2; *B(ARG(0) + 4) = 2; }
SFA_FUNC(089CD484, obj_78_is_1) { ARG(1) = 1; *B(ARG(0) + 78) = 1; }
SFA_FUNC(089DFA48, obj_101_is_1) { ARG(1) = 1; *B(ARG(0) + 101) = 1; }
SFA_FUNC(089DFD5C, obj_109_is_1) { ARG(1) = 1; *B(ARG(0) + 109) = 1; }
/* (node, prev, next, data): a list node set up: node+4 = data, *node = prev, *prev = next (as the
   library has it). */
SFA_FUNC(089E15F0, lib_node_link) { *W(ARG(0) + 4) = ARG(3); *W(ARG(0)) = ARG(1); *W(ARG(1)) = ARG(2); }
/* The end of a library routine (0x10 frame): 0 returned. */
SFA_FUNC(089E1D2C, lib_tail_zero) { c->r[2] = 0; c->r[31] = *W(c->r[29]); c->r[29] += 0x10; }

void f_088B8E80(Cpu *c); void f_0887D990(Cpu *c); void f_08880B84(Cpu *c); void f_0890DAA8(Cpu *c);
void f_0890DAC8(Cpu *c); void f_0894410C(Cpu *c); void f_0896A34C(Cpu *c); void f_08861674(Cpu *c);
void f_08861BE8(Cpu *c); void f_089F3430(Cpu *c);

/* A call inside a 0x20 frame (the return address at +16), with a1 set first where named. */
static void framed20(Cpu *c, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = back; f(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a, b): the pair at 0x09523C78 / 0x09523C7C set; 0 returned. */
SFA_FUNC(088168C8, pair_3c78_set) {
    c->r[6] = 0x09523C60u;
    *W(0x09523C78u) = ARG(0);
    *W(0x09523C7Cu) = ARG(1);
    c->r[2] = 0;
}

/* (a0, a1, *y, *x): x and y get the half-word at 0x092E88B2 + 0xC0 (a0 left holding it). */
SFA_FUNC(0881E894, both_from_88b2) {
    ARG(0) = (uint32_t)S16(0x092E88A0u + 18) + 0xC0u;
    *H(ARG(3)) = (uint16_t)ARG(0);
    *H(ARG(2)) = (uint16_t)ARG(0);
}
/* (a0, a1, *y): y gets the half-word at 0x092E88B6 + 0x28. */
SFA_FUNC(0881EBB4, y_from_88b6) {
    ARG(0) = (uint32_t)S16(0x092E88A0u + 22) + 0x28u;
    *H(ARG(2)) = (uint16_t)ARG(0);
}

/* The half-word at 0x08E75918 one up. */
SFA_FUNC(08827B80, count_5918_up) {
    ARG(0) = 0x08E75910u;
    ARG(1) = *H(0x08E75910u + 8) + 1u;
    *H(0x08E75910u + 8) = (uint16_t)ARG(1);
}

/* (rec): 0 when the rec's kind (+0) is 0, else its +12 & 0x100 (a1 left holding the kind). */
SFA_FUNC(08833220, rec_bit_100) {
    ARG(1) = *H(ARG(0));
    c->r[2] = 0;
    if (ARG(1) == 0) return;
    c->r[2] = *W(ARG(0) + 12) & 0x100u;
}

/* 0x088B8E80 inside a 0x10 frame (the return address at +0). */
SFA_FUNC(088485F8, call_b8e80) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x08848608u; f_088B8E80(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* Ends of routines with s0 kept (0x20 frame): s0's +75 = -1. Two copies. */
static void tail_75_is_minus_one(Cpu *c) {
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 75) = 0xFF;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(0887695C, tail_75_is_minus_one_a) { tail_75_is_minus_one(c); }
SFA_FUNC(088D3E58, tail_75_is_minus_one_b) { tail_75_is_minus_one(c); }

/* (obj): its +9 cleared, then 0x0887D990 (0x20 frame). */
SFA_FUNC(0887D71C, clear_9_then_d990) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 9) = 0;
    c->r[31] = 0x0887D72Cu; f_0887D990(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08880B84 (obj, 4 or 6) (0x20 frame). */
SFA_FUNC(08880C70, b84_with_4) { ARG(1) = 4; framed20(c, f_08880B84, 0x08880C80u); }
SFA_FUNC(08880C8C, b84_with_6) { ARG(1) = 6; framed20(c, f_08880B84, 0x08880C9Cu); }

/* (fighter): whether bits 4..6 of its +760 are all set (a0 left holding them). */
SFA_FUNC(088D30F4, fighter_760_all_70) {
    ARG(0) = *H(ARG(0) + 760) & 0x70u;
    c->r[2] = (ARG(0) ^ 0x70u) == 0;
}

/* The flags of the record at 0x095236E0: +40 set to 1, or +36 and +32 cleared. */
SFA_FUNC(088E475C, flag_3708_on) { ARG(1) = 0x095236E0u; ARG(0) = 1; *B(0x09523708u) = 1; }
SFA_FUNC(088E4780, clear_3704_3700) { ARG(0) = 0x095236E0u; *H(0x09523704u) = 0; *H(0x09523700u) = 0; }

/* (obj): 1 when its +228 is clear, else 0 (a0 left holding it). */
SFA_FUNC(088F3370, obj_228_clear) {
    ARG(0) = *W(ARG(0) + 228);
    c->r[2] = 0;
    if (ARG(0) == 0) c->r[2] = 1;
}

/* (obj): its +78 cleared, then 0x0890DAA8 (0x20 frame). */
SFA_FUNC(0890D62C, clear_78_then_daa8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 78) = 0;
    c->r[31] = 0x0890D63Cu; f_0890DAA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
/* (obj): 0x0890DAC8 (obj, 0x16) (0x20 frame). */
SFA_FUNC(0890D6D8, dac8_with_16) { ARG(1) = 0x16; framed20(c, f_0890DAC8, 0x0890D6E8u); }

/* (fighter): +196..+199 cleared; 1 returned. Two copies (in either order). */
SFA_FUNC(089152DC, fighter_clear_196s_a) {
    *B(ARG(0) + 196) = 0; *B(ARG(0) + 197) = 0; *B(ARG(0) + 198) = 0; *B(ARG(0) + 199) = 0;
    c->r[2] = 1;
}
SFA_FUNC(089195F4, fighter_clear_196s_b) {
    *B(ARG(0) + 199) = 0; *B(ARG(0) + 198) = 0; *B(ARG(0) + 197) = 0; *B(ARG(0) + 196) = 0;
    c->r[2] = 1;
}

/* (fighter): 1 when its +386 is not below zero, else 0. */
SFA_FUNC(08921080, fighter_386_ok_g) {
    ARG(0) = (uint32_t)S8(ARG(0) + 386);
    c->r[2] = (int32_t)ARG(0) < 0 ? 0 : 1;
}

/* (fighter): its +236 = 12 when its +386 is below zero; 1 returned. */
SFA_FUNC(089265B4, fighter_236_12_if_386_negative) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    int negative = (int32_t)c->r[5] < 0;
    c->r[5] = 12;
    if (negative) *B(ARG(0) + 236) = 12;
    c->r[2] = 1;
}

/* (fighter): its +0x3BE takes +194 and +0x3BF is cleared (a0 left at +0x3A0). */
SFA_FUNC(08939C64, fighter_3be_from_194) {
    c->r[5] = (uint32_t)S8(ARG(0) + 194);
    ARG(0) += 0x3A0;
    *B(ARG(0) + 30) = (uint8_t)c->r[5];
    *B(ARG(0) + 31) = 0;
}

/* (fighter): whether its +366 (unsigned) is at least 48. Two copies. */
SFA_FUNC(0893DCC4, fighter_u48_a) { ARG(0) = *H(ARG(0) + 366); c->r[2] = ((int32_t)ARG(0) < 48) ^ 1; }
SFA_FUNC(0896CB9C, fighter_u48_b) { ARG(0) = *H(ARG(0) + 366); c->r[2] = ((int32_t)ARG(0) < 48) ^ 1; }

/* Whether the round state's (0x092E1228) +7 is above zero. */
SFA_FUNC(089426C0, round_7_up) { ARG(0) = 0x092E1228u; c->r[2] = (int32_t)S8(0x092E1228u + 7) > 0; }

/* The end of a routine (0x20 frame): the fighter's +7 = 3 and +262 cleared, then 0x0894410C. */
SFA_FUNC(08944044, tail_step_3_then_4410c) {
    ARG(1) = 3;
    *B(ARG(0) + 7) = 3;
    *B(ARG(0) + 262) = 0;
    c->r[31] = 0x08944054u; f_0894410C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, fighter): the object's +5 = 1 when the fighter's +77 is set (a1 left 1 either way). */
SFA_FUNC(08948474, obj_5_if_fighter_77) {
    ARG(1) = (uint32_t)S8(ARG(1) + 77);
    int set = ARG(1) != 0;
    ARG(1) = 1;
    if (set) *B(ARG(0) + 5) = 1;
}

/* (fighter): 1 when its +254 is set, else 0 (a0 left holding it). Two copies. */
SFA_FUNC(08958E6C, fighter_254_set_a) { ARG(0) = (uint32_t)S8(ARG(0) + 254); c->r[2] = ARG(0) != 0; }
SFA_FUNC(089B11C0, fighter_254_set_b) { ARG(0) = (uint32_t)S8(ARG(0) + 254); c->r[2] = ARG(0) != 0; }

/* (obj): how far it is below its +132 (+132 - +22), as a signed half-word. */
SFA_FUNC(0895FE7C, obj_depth_below_132) {
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    ARG(0) = c->r[5] - (uint32_t)S16(ARG(0) + 22);
    c->r[2] = (uint32_t)(int32_t)(int16_t)ARG(0);
}

/* (obj): 0x0896A34C on its owner (+92) (0x20 frame). */
SFA_FUNC(0896A3A8, owner_a34c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = *W(ARG(0) + 92);
    c->r[31] = 0x0896A3B8u; f_0896A34C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The end of a routine with the object in s0 (0x20 frame): 0x08861674 (s0, 0x20). */
SFA_FUNC(089732B4, tail_61674_20) {
    ARG(0) = c->r[16]; ARG(1) = 0x20;
    c->r[31] = 0x089732C0u; f_08861674(c);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (a0, fighter): 0x08861BE8 on the fighter (0x20 frame). Three copies. */
static void fighter_61be8(Cpu *c, uint32_t back) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = ARG(1);
    c->r[31] = back; f_08861BE8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(089905D8, fighter_61be8_a) { fighter_61be8(c, 0x089905E8u); }
SFA_FUNC(08991344, fighter_61be8_b) { fighter_61be8(c, 0x08991354u); }
SFA_FUNC(0899789C, fighter_61be8_c) { fighter_61be8(c, 0x089978ACu); }

/* (obj): 0x08861674 (obj, 0x1F) (0x20 frame). */
SFA_FUNC(0899ABDC, f61674_with_1f) { ARG(1) = 0x1F; framed20(c, f_08861674, 0x0899ABECu); }

/* (fighter): its +0x33A takes the low two bits of +290; 1 returned (a0 left at +0x334). */
SFA_FUNC(0899F2D4, fighter_33a_from_290) {
    c->r[5] = *H(ARG(0) + 290) & 3u;
    ARG(0) += 0x334;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    c->r[2] = 1;
}

/* (obj): its +656 = 0x11 unless its +80 is set (a1 left 0x11 either way). */
SFA_FUNC(089ACB8C, obj_656_unless_80) {
    c->r[5] = (uint32_t)S8(ARG(0) + 80);
    int set = c->r[5] != 0;
    c->r[5] = 0x11;
    if (!set) *B(ARG(0) + 656) = 0x11;
}

/* The end of a routine with s0 kept (0x20 frame): s0's +7 and +567 cleared. */
SFA_FUNC(089B894C, tail_clear_7_567) {
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 567) = 0;
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +1 cleared, step 2, +0 = 2. */
SFA_FUNC(089C5AB0, obj_restart_2) {
    ARG(1) = 2;
    *B(ARG(0) + 1) = 0;
    *B(ARG(0) + 4) = 2;
    *B(ARG(0)) = 2;
}

/* The end of a routine with s0 kept (0x20 frame): s0's +82 = a0 - 1. */
SFA_FUNC(089C618C, tail_82_from_a0) {
    ARG(0) -= 1;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +5 one up and +123 cleared. */
SFA_FUNC(089D36D0, obj_5_up_clear_123) {
    c->r[5] = *B(ARG(0) + 5);
    *B(ARG(0) + 123) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* (obj): +16 moved by +96. */
SFA_FUNC(089D67EC, obj_move_x) {
    c->r[6] = *W(ARG(0) + 96);
    c->r[5] = *W(ARG(0) + 16) + c->r[6];
    *W(ARG(0) + 16) = c->r[5];
}

/* (obj): +33 = 1, +37 = 2, +41 = 1. */
SFA_FUNC(089DFE60, obj_33_37_41) {
    c->r[5] = 1; c->r[6] = 2;
    *B(ARG(0) + 33) = 1;
    *B(ARG(0) + 37) = 2;
    *B(ARG(0) + 41) = 1;
}

/* (dst, src, n): n 32-byte blocks copied with the library's memcpy (0x20 frame). */
SFA_FUNC(089E14BC, lib_copy_blocks) { ARG(2) <<= 5; framed20(c, f_089F3430, 0x089E14CCu); }

void f_08822EAC(Cpu *c); void f_0886ABB4(Cpu *c); void f_0889995C(Cpu *c); void f_0887C408(Cpu *c);
void f_089F33E4(Cpu *c); void f_088DD2A8(Cpu *c); void f_088DF690(Cpu *c); void f_088DD370(Cpu *c);
void f_0891DFE0(Cpu *c); void f_088231C8(Cpu *c); void f_089E3400(Cpu *c);

/* 0x08822EAC (0x80, 5) and (0x81, 0xF) (0x20 frame). */
SFA_FUNC(0883B3D4, f22eac_80_5) { ARG(0) = 0x80; ARG(1) = 5; framed20(c, f_08822EAC, 0x0883B3E8u); }
SFA_FUNC(0883B4F0, f22eac_81_f) { ARG(0) = 0x81; ARG(1) = 0xF; framed20(c, f_08822EAC, 0x0883B504u); }

/* (obj): 0x0886ABB4 (obj, its owner at +92); 1 returned (0x20 frame). */
SFA_FUNC(0886AC60, abb4_with_owner) {
    ARG(1) = *W(ARG(0) + 92);
    framed20(c, f_0886ABB4, 0x0886AC70u);
    c->r[2] = 1;
}

/* Ends of routines with s0, s1 kept (0x20 frame). */
static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
/* s0's +240 cleared; 1 returned. */
SFA_FUNC(0886BA00, tail_clear_240) { *H(c->r[16] + 240) = 0; c->r[2] = 1; tail_s0_s1(c); }
/* 0x0889995C (s1, s0). */
SFA_FUNC(088998D8, tail_9995c_s1_s0) {
    ARG(0) = c->r[17]; ARG(1) = c->r[16];
    c->r[31] = 0x088998E4u; f_0889995C(c);
    tail_s0_s1(c);
}
/* s0's step = 2. */
SFA_FUNC(088FC8D4, tail_step_2) { ARG(0) = 2; *B(c->r[16] + 4) = 2; tail_s0_s1(c); }
/* 0x08861674 (s0, a2) or (s0, 0x1E). */
SFA_FUNC(088FCD34, tail_61674_a2) {
    ARG(0) = c->r[16]; ARG(1) = ARG(2);
    c->r[31] = 0x088FCD40u; f_08861674(c);
    tail_s0_s1(c);
}
SFA_FUNC(0899AA44, tail_61674_1e) {
    ARG(0) = c->r[16]; ARG(1) = 0x1E;
    c->r[31] = 0x0899AA50u; f_08861674(c);
    tail_s0_s1(c);
}
/* s0's +820 = a0 - 1. */
SFA_FUNC(089BF2C8, tail_820_from_a0) { ARG(0) -= 1; *W(c->r[16] + 820) = ARG(0); tail_s0_s1(c); }

/* The end of a routine with s0 kept (0x20 frame): s0's +7 one up. */
SFA_FUNC(0899C66C, tail_7_up) {
    ARG(0) = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +554 / +139 looked up from a byte table by +375 / +346. */
SFA_FUNC(0887712C, obj_554_from_table) {
    c->r[6] = 0x08A2137Eu;
    c->r[5] = (uint32_t)S8(ARG(0) + 375) + c->r[6];
    c->r[5] = *B(c->r[5]);
    *B(ARG(0) + 554) = (uint8_t)c->r[5];
}
SFA_FUNC(0892ECB4, obj_139_from_table) {
    c->r[6] = 0x08A6BC2Eu;
    c->r[5] = (uint32_t)S8(ARG(0) + 346) + c->r[6];
    c->r[5] = *B(c->r[5]);
    *B(ARG(0) + 139) = (uint8_t)c->r[5];
}

/* (obj): its +128 = 2 unless the byte at 0x092E5100 is set (a1 left 2 either way). */
SFA_FUNC(08888440, obj_128_unless_5100) {
    int set = *B(0x092E5100u) != 0;
    c->r[5] = 2;
    if (!set) *B(ARG(0) + 128) = 2;
}

/* (fighter): 0x0887C408 (fighter, its +337, 0x2B / 0x22 / 0x20) (0x20 frame). */
static void c408_with(Cpu *c, uint32_t kind, uint32_t back) {
    ARG(1) = (uint32_t)S8(ARG(0) + 337);
    ARG(2) = kind;
    framed20(c, f_0887C408, back);
}
SFA_FUNC(088D2D34, c408_2b) { c408_with(c, 0x2B, 0x088D2D48u); }
SFA_FUNC(088D2D94, c408_22) { c408_with(c, 0x22, 0x088D2DA8u); }
SFA_FUNC(088D2DE4, c408_20) { c408_with(c, 0x20, 0x088D2DF8u); }

/* (obj): +2 and +0 cleared, +47 cleared, +24 one up. */
SFA_FUNC(088D5664, obj_restart_count_24) {
    c->r[5] = *H(ARG(0) + 24) + 1u;
    *H(ARG(0) + 2) = 0;
    *H(ARG(0) + 24) = (uint16_t)c->r[5];
    *H(ARG(0)) = 0;
    *B(ARG(0) + 47) = 0;
}

/* (a, b): whether the library's memcmp of 6 bytes finds them equal (0x20 frame). */
SFA_FUNC(088DC46C, same_6_bytes) {
    ARG(2) = 6;
    framed20(c, f_089F33E4, 0x088DC47Cu);
    c->r[2] = c->r[2] == 0;
}

/* 0x088DF690 on what 0x088DD2A8 answers (0x20 frame). */
SFA_FUNC(088DF6B0, df690_of_dd2a8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x088DF6C0u; f_088DD2A8(c);
    ARG(0) = c->r[2];
    c->r[31] = 0x088DF6C8u; f_088DF690(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* The byte at +2 of what 0x088DD370 answers (0x10 frame, the return address at +0). */
SFA_FUNC(088E44EC, dd370_byte_2) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x088E44FCu; f_088DD370(c);
    c->r[2] = *B(c->r[2] + 2);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (fighter): whether its +366 is at least 48 / 144 (a0 left holding the "below" test). */
SFA_FUNC(088F33E0, fighter_366_48) { ARG(0) = (int32_t)S16(ARG(0) + 366) < 48; c->r[2] = ARG(0) == 0; }
SFA_FUNC(088F800C, fighter_366_144_a) { ARG(0) = (int32_t)S16(ARG(0) + 366) < 144; c->r[2] = ARG(0) == 0; }
SFA_FUNC(089AB49C, fighter_366_144_b) { ARG(0) = (int32_t)S16(ARG(0) + 366) < 144; c->r[2] = ARG(0) == 0; }

/* (fighter): 0 when its +386 is below zero, else whether +542 is clear (a1 left holding +386). */
SFA_FUNC(088FDB00, fighter_542_clear) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    if ((int32_t)c->r[5] < 0) { c->r[2] = 0; return; }
    c->r[2] = (uint32_t)S8(ARG(0) + 542) == 0;
}

/* (fighter): when its +386 is below zero, +192 cleared and 1 returned; else 0. Two copies. */
static void clear_192_if_386_negative(Cpu *c) {
    c->r[5] = (uint32_t)S8(ARG(0) + 386);
    if ((int32_t)c->r[5] >= 0) { c->r[2] = 0; return; }
    *B(ARG(0) + 192) = 0;
    c->r[2] = 1;
}
SFA_FUNC(089023E0, clear_192_if_negative_a) { clear_192_if_386_negative(c); }
SFA_FUNC(0894FEA8, clear_192_if_negative_b) { clear_192_if_386_negative(c); }

/* (obj): its +78 = 0x10 / its +72 = 1, then the next routine (0x20 frame). */
SFA_FUNC(0890D648, set_78_then_daa8) {
    c->r[29] -= 0x20;
    c->r[5] = 0x10;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 78) = 0x10;
    c->r[31] = 0x0890D65Cu; f_0890DAA8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
SFA_FUNC(0891E074, set_72_then_dfe0) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 72) = 1;
    c->r[31] = 0x0891E088u; f_0891DFE0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): -1 when the low two bits of its +752 are set, else 0 (a0 left holding them). */
SFA_FUNC(0892DF2C, fighter_752_low_bits) {
    ARG(0) = *H(ARG(0) + 752) & 3u;
    c->r[2] = ARG(0) != 0 ? 0xFFFFFFFFu : 0;
}

/* (obj): -1 when its +11 differs from its +697, else 0. */
SFA_FUNC(0892E17C, obj_11_differs_697) {
    c->r[5] = *B(ARG(0) + 11);
    ARG(0) = (uint32_t)S8(ARG(0) + 697);
    c->r[2] = c->r[5] != ARG(0) ? 0xFFFFFFFFu : 0;
}

/* (obj): how far it is below its +132, plus 200, as a signed half-word. */
SFA_FUNC(0895FE60, obj_depth_below_132_200) {
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    ARG(0) = c->r[5] - (uint32_t)S16(ARG(0) + 22) + 0xC8u;
    c->r[2] = (uint32_t)(int32_t)(int16_t)ARG(0);
}

/* (fighter): the half-word at 0x08B03FFA takes the low two bits of +362; whether they are set. */
SFA_FUNC(0897F148, fighter_362_to_3ffa) {
    ARG(0) = *H(ARG(0) + 362) & 3u;
    c->r[5] = 0x08B00000u;
    *H(0x08B03FFAu) = (uint16_t)ARG(0);
    c->r[2] = *H(0x08B03FFAu) != 0;
}

/* (obj): its record's (+88) +108 cleared, then 0x088231C8 (0x20 frame). */
SFA_FUNC(089820F4, clear_rec_108_then_231c8) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    *W(c->r[29] + 16) = c->r[31];
    *W(c->r[5] + 108) = 0;
    c->r[31] = 0x08982108u; f_088231C8(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): step 2 when bit 7 of its +75 is set (a1 left 2 either way). */
SFA_FUNC(0898E5C0, obj_step_2_if_75_high) {
    int set = ((uint32_t)S8(ARG(0) + 75) & 0x80u) != 0;
    c->r[5] = 2;
    if (set) *B(ARG(0) + 4) = 2;
}

/* (obj): its speeds (+96, +104) divided by 256, keeping the sign. */
SFA_FUNC(089CD4F4, obj_speeds_down_8) {
    c->r[6] = *W(ARG(0) + 104);
    *W(ARG(0) + 96) = (uint32_t)((int32_t)*W(ARG(0) + 96) >> 8);
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 8);
    *W(ARG(0) + 104) = c->r[5];
}

/* (obj): its +82 takes +120, and +5 one up. */
SFA_FUNC(089D78D0, obj_82_from_120_5_up) {
    c->r[6] = *B(ARG(0) + 5);
    *H(ARG(0) + 82) = *B(ARG(0) + 120);
    c->r[5] = c->r[6] + 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
}

/* 0x089E3400 on the record at 0x08D5C7C0 (0x20 frame). */
SFA_FUNC(089E345C, e3400_on_c7c0) { ARG(0) = 0x08D5C7C0u; framed20(c, f_089E3400, 0x089E3470u); }

/* ---- objects moved, counted down and freed; records stepped; small tables ---- */

#define POOL_7_FREE    0x095176F4u   /* s8: pool 7's free count */

void f_088232B0(Cpu *c);   /* (object, pool): back to its pool */
void f_08821368(Cpu *c);   /* (): a random number */
void f_088215C4(Cpu *c);   /* (object): drawn */

/* (object): +16 / +20 moved by +96 / +100. */
SFA_FUNC(0884FEAC, move_by_96_100) {
    gaddr o = ARG(0);
    *W(o + 16) += *W(o + 96);
    *W(o + 20) += *W(o + 100);
}

/* (object): +20 moved by +100, its high half (+22) brought back by 0x1C0 from 353 up. */
SFA_FUNC(08880E74, move_down_wrapping) {
    gaddr o = ARG(0);
    *W(o + 20) += *W(o + 100);
    int16_t y = S16(o + 22);
    if (!(y < 353)) *H(o + 22) = (uint16_t)(y - 0x1C0);
}

/* (object): +16 moved by +96 (back when +11, its facing, is 0), +96 by +104; returns +96. */
SFA_FUNC(08908BA8, move_x_accelerating) {
    gaddr o = ARG(0);
    uint32_t v = *W(o + 96);
    uint32_t d = *B(o + 11) == 0 ? 0u - v : v;
    *W(o + 16) += d;
    v += *W(o + 104);
    *W(o + 96) = v;
    RETURN(v);
}

/* (object, n): +84 from 0x08A2A098 by n. */
SFA_FUNC(0889858C, set_84_from_table) {
    *H(ARG(0) + 84) = *H(0x08A2A098u + (uint32_t)(int32_t)(int16_t)ARG(1) * 2);
}

/* (n): the half-word the n-th pointer of 0x08A22DD0 points at. */
SFA_FUNC(0887CAD0, halfword_by_pointer) {
    RETURN(*H(*W(0x08A22DD0u + (uint32_t)(int32_t)(int8_t)ARG(0) * 4)));
}

/* (record): +20 counts down; at 0 the next step (+8). */
SFA_FUNC(08826D44, count_20_then_8) {
    gaddr r = ARG(0);
    int32_t v = S16(r + 20);
    if (v != 0) *H(r + 20) = (uint16_t)(v - 1);
    else *H(r + 8) = (uint16_t)(*H(r + 8) + 1);
}

/* (record): +22 counts down; past 0 the next step (+10). */
SFA_FUNC(08831C90, count_22_then_10) {
    gaddr r = ARG(0);
    int16_t v = (int16_t)(S16(r + 22) - 1);
    *H(r + 22) = (uint16_t)v;
    if (v < 0) *H(r + 10) = (uint16_t)(*H(r + 10) + 1);
}

/* (record, object): the record's step 5 for 0xF frames; the object +65 = -1, +82 = 2, +18 = 0, +151 = 1. */
SFA_FUNC(08831FF4, step_5_object_ready) {
    gaddr r = ARG(0), o = ARG(1);
    *H(r + 10) = 5;
    *H(r + 22) = 0xF;
    *B(o + 65) = 0xFF;
    *B(o + 82) = 2;
    *H(o + 18) = 0;
    *B(o + 151) = 1;
}

/* (record): next part (+6), +18 = 0x168, +43 = 1 unless +57 (then +43 and +72 cleared). */
SFA_FUNC(08827ED4, part_with_168) {
    gaddr r = ARG(0);
    *H(r + 6) = (uint16_t)(*H(r + 6) + 1);
    *H(r + 18) = 0x168;
    *B(r + 43) = 1;
    if (S8(r + 57) != 0) { *B(r + 43) = 0; *B(r + 72) = 0; }
}

/* (object): +1 off; +5 counts up, from 3 the next step (+4). */
SFA_FUNC(088D0D34, count_5_then_4) {
    gaddr o = ARG(0);
    *B(o + 1) = 0;
    uint32_t v = *B(o + 5);
    *B(o + 5) = (uint8_t)(v + 1);
    if (!((int32_t)v < 3)) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
}

/* (object): +5 from 0 to 1 the first time, then drawn. */
SFA_FUNC(089CE80C, step_once_then_draw) {
    gaddr o = ARG(0);
    uint32_t v = *B(o + 5);
    ARG(1) = v + 1;
    if (v == 0) *B(o + 5) = 1;
    f_088215C4(c);
}

/* (object): +82 a random 0x40 - 0x23F. */
SFA_FUNC(0884E570, random_82) {
    gaddr o = ARG(0);
    f_08821368(c);
    *H(o + 82) = (uint16_t)((c->r[2] & 0x1FF) + 0x40);
}

/* (object): +102 = 1, +134 from +68, +308 from +70, +103 the top four bits of +66. */
SFA_FUNC(089DFC14, set_from_66_70) {
    gaddr o = ARG(0);
    int16_t a = S16(o + 68), b = S16(o + 66);
    *B(o + 102) = 1;
    *H(o + 134) = (uint16_t)a;
    *W(o + 308) = (uint32_t)(int32_t)S16(o + 70);
    *B(o + 103) = (uint8_t)(((int32_t)b & 0xF000) >> 12);
}

/* (object): returned to pool 7, its free count one more. */
SFA_FUNC(088231F4, object_free_7) {
    ARG(1) = 7;
    f_088232B0(c);
    *B(POOL_7_FREE) = (uint8_t)(S8(POOL_7_FREE) + 1);
}

/* (): the eleven bytes at 0x0950FF40 cleared. */
SFA_FUNC(08822B88, clear_0950FF40) {
    for (uint32_t i = 0; i < 0xB; i++) *B(0x0950FF40u + i) = 0;
}

/* (): 0x08A2B594 = 0, -1, 1, 2. */
SFA_FUNC(088A063C, set_08A2B594) {
    gaddr t = 0x08A2B594u;
    *B(t) = 0; *B(t + 1) = 0xFF; *B(t + 2) = 1; *B(t + 3) = 2;
}

/* (): the bytes 0x08B03F50 + n = n for n 7 down to 0. */
SFA_FUNC(088E4960, count_08B03F50) {
    for (int32_t n = 7; n >= 0; n--) *B(0x08B03F50u + (uint32_t)n) = (uint8_t)n;
}

/* (fighter, a, b): its +61, a computer fighter (+373), or b's +32 clear turn off b's +55. */
SFA_FUNC(08828890, clear_55_unless) {
    gaddr b = ARG(1), f = ARG(2);
    if ((S8(b + 61) | S8(f + 373) | (S8(b + 32) == 0)) != 0) *B(b + 55) = 0;
}

/* (fighter): +696 cleared; +117 = 4 with +588, else 5. */
SFA_FUNC(08871904, fighter_117_by_588) {
    gaddr f = ARG(0);
    *B(f + 696) = 0;
    *B(f + 117) = S8(f + 588) != 0 ? 4 : 5;
}

/* (object): whether its owner (+88) has none of +560 - 562 set. */
SFA_FUNC(08880A04, owner_free_560) {
    gaddr f = *W(ARG(0) + 88);
    RETURN((S8(f + 561) | S8(f + 560) | S8(f + 562)) != 0 ? 0 : 1);
}

/* (object): +100 not yet falling (negative) and +132 + 16 above +22: 1, else 0. */
SFA_FUNC(0895DE28, rising_above_132) {
    gaddr o = ARG(0);
    int32_t v = (int32_t)*W(o + 100);
    if (v < 0) {
        int32_t top = S16(o + 132) + 0x10, y = S16(o + 22);
        if (top < y) { RETURN(1); return; }
    }
    RETURN(0);
}

/* (object, record): the next step (+4) once the record's +2 reaches the object's +119. */
SFA_FUNC(089DA968, step_when_2_reaches_119) {
    gaddr o = ARG(0), r = ARG(1);
    int32_t limit = *B(o + 119);
    if (!(S16(r + 2) < limit)) *B(o + 4) = (uint8_t)(*B(o + 4) + 1);
}

/* (object): its speeds +96 - +108 from whole numbers to the 8-bit fractions moves use. */
SFA_FUNC(089DBF60, speeds_to_fixed) {
    gaddr o = ARG(0);
    for (uint32_t k = 96; k <= 108; k += 4) *W(o + k) <<= 8;
}

#define POOL_7         0x09513F70u   /* 16 objects of 0xC0 */

void f_08822FE4(Cpu *c);   /* (pool's last, kind, type, count, free count): an object made */
void f_0884FEAC(Cpu *c);   /* (object): moved by its speeds */
void f_088219B0(Cpu *c);   /* (object): animated */

/* (kind, type): an object from pool 7, looked for from its last. */
SFA_FUNC(08822EE4, object_make_7) {
    uint32_t type = ARG(1) & 0xFF, kind = ARG(0) & 0xFF;
    ARG(0) = POOL_7 + 0xB40;
    ARG(1) = kind; ARG(2) = type;
    ARG(3) = 0x10;
    c->r[8] = POOL_7_FREE;
    f_08822FE4(c);
}

/* (record): +16 counts down; past 0 the next step (+4), +43 and +72 cleared. */
SFA_FUNC(0882B35C, count_16_then_4) {
    gaddr r = ARG(0);
    int16_t v = (int16_t)(S16(r + 16) - 1);
    *H(r + 16) = (uint16_t)v;
    if (v < 0) {
        *B(r + 43) = 0;
        *H(r + 4) = (uint16_t)(*H(r + 4) + 1);
        *B(r + 72) = 0;
    }
}

/* (record, other): +16 counts down; past 0 the next step (+4), the other's +81 cleared and +16 = 120. */
SFA_FUNC(0882B77C, count_16_then_4_again) {
    gaddr r = ARG(0);
    int16_t v = (int16_t)(S16(r + 16) - 1);
    *H(r + 16) = (uint16_t)v;
    if (v < 0) {
        *H(r + 4) = (uint16_t)(*H(r + 4) + 1);
        *B(ARG(1) + 81) = 0;
        *H(r + 16) = 0x78;
    }
}

/* (object): +16 / +20 moved by +96 / +100, which grow by +104 / +108. */
SFA_FUNC(08961A6C, move_accelerating) {
    gaddr o = ARG(0);
    uint32_t vx = *W(o + 96), vy = *W(o + 100);
    *W(o + 16) += vx;
    *W(o + 96) = vx + *W(o + 104);
    *W(o + 20) += vy;
    *W(o + 100) = vy + *W(o + 108);
}

/* (object): moved and falling as 0x08961A6C, without +96's growth; 1 once +22 is down to +132. */
SFA_FUNC(088EFBF4, fall_to_132) {
    gaddr o = ARG(0);
    uint32_t vy = *W(o + 100);
    *W(o + 20) += vy;
    *W(o + 16) += *W(o + 96);
    *W(o + 100) = vy + *W(o + 108);
    RETURN(!(S16(o + 132) < S16(o + 22)));
}

/* (object): +5 = 0 from 768 down (+18); moved by its speeds, then animated. */
SFA_FUNC(0884FE6C, move_then_animate) {
    gaddr o = ARG(0);
    if (!(S16(o + 18) < 768)) *B(o + 5) = 0;
    ARG(0) = o; f_0884FEAC(c);
    ARG(0) = o; f_088219B0(c);
}

/* (object): when +75 is negative the next part (+5), +82 = 1, +78 cleared; then animated. */
SFA_FUNC(089619A0, part_when_75_then_animate) {
    gaddr o = ARG(0);
    if (S8(o + 75) < 0) {
        *B(o + 5) = (uint8_t)(*B(o + 5) + 1);
        *H(o + 82) = 1;
        *B(o + 78) = 0;
    }
    f_088219B0(c);
}

#define RANDOM_692     0x08A53B7Cu   /* sixteen halfwords */

/* (object): +692 one of the sixteen halfwords, at random. */
SFA_FUNC(089087C0, random_692) {
    gaddr o = ARG(0);
    f_08821368(c);
    *B(o + 692) = (uint8_t)S16(RANDOM_692 + (c->r[2] & 0xF) * 2);
}

void f_088230F4(Cpu *c);   /* (object): made ready for use again */

/* (object): the owner's (+88) count +536 down by one, its +228 cleared at 0; the object then made ready
   for use again. Three objects' steps are this. */
static void owner_536_down_then_clear(Cpu *c) {
    gaddr owner = *W(ARG(0) + 88);
    uint8_t n = (uint8_t)(*B(owner + 536) - 1);
    *B(owner + 536) = n;
    if (n == 0) *W(owner + 228) = 0;
    f_088230F4(c);
}
SFA_FUNC(088F169C, owner_536_down_088F169C) { owner_536_down_then_clear(c); }
SFA_FUNC(088FC40C, owner_536_down_088FC40C) { owner_536_down_then_clear(c); }
SFA_FUNC(089A55BC, owner_536_down_089A55BC) { owner_536_down_then_clear(c); }
