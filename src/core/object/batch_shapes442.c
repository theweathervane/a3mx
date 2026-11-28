/* Character and object step routines no scenario reaches, in nine repeated shapes: a count at +82
 * that moves a step on, steps that wait for a quiet round, a round mark set when a count runs out,
 * and steps chosen from tables. Written by reading the translations; each shape is one helper below,
 * the routines differing only in their numbers. Checked with the snapshot test (snaptest.c).
 */
#include "step.h"
#include "../guest_mem.h"

/* The 0x20 frame these routines keep (the return address at +16, s0 at +16 / ra at +20 when s0 is kept). */
static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its count at +82 one down; when it reaches zero (at_zero) or does not (!at_zero), +372 is
 * cleared and the step at +7 moves on. Then f (obj). */
static void count_82_step_then(Cpu *c, int at_zero, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if ((c->r[5] == 0) == at_zero) {
        c->r[5] = *B(ARG(0) + 7);
        *B(ARG(0) + 372) = 0;
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
    }
    c->r[31] = back; f(c);
    frame_out(c);
}

/* (obj): when the round's flags at +o1 and +o2 are both clear, the obj's +fld one up. Then f (obj). */
static void up_if_both_clear(Cpu *c, uint32_t round, int o1, int o2, int fld, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = round;
    c->r[6] = (uint32_t)S8(round + o1);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)S8(round + o2);
        if (c->r[5] == 0) {
            c->r[5] = *B(ARG(0) + fld) + 1u;
            *B(ARG(0) + fld) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = back; f(c);
    frame_out(c);
}

/* (fighter): its count at +82, if running, one down; when it runs out, the fighter's bit (1 << +337)
 * is set in the round's byte at +o. Then f (fighter). */
static void count_82_then_mark(Cpu *c, uint32_t round, int o, GuestFn f, uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[31];
    int idle = c->r[5] == 0;
    c->r[5] -= 1;
    if (!idle) {
        c->r[6] = c->r[5] << 16;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
        if (c->r[5] == 0) {
            c->r[5] = (uint32_t)S8(ARG(0) + 337);
            c->r[6] = 1;
            c->r[5] = 1u << (c->r[5] & 31);
            c->r[6] = round;
            c->r[7] = (uint32_t)S8(round + o);
            c->r[5] |= c->r[7];
            *B(round + o) = (uint8_t)c->r[5];
        }
    }
    c->r[31] = back; f(c);
    frame_out(c);
}

/* (obj): when its +o is set, its +fld one up and f1 (obj, k). Then f2 (obj). */
static void if_flag_up_call_then(Cpu *c, int o, int fld, uint32_t k, GuestFn f1, uint32_t b1, GuestFn f2, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + o);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + fld);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + fld) = (uint8_t)c->r[5];
        c->r[5] = k;
        c->r[31] = b1; f1(c);
    }
    ARG(0) = c->r[16];
    c->r[31] = b2; f2(c);
    frame_s0_out(c);
}

/* (obj): the routine for its step (+o) from the table, then g (obj) while its +o2 is below lim. */
static void steps_then_if_below(Cpu *c, int o, uint32_t table, uint32_t b1, int o2, int lim, GuestFn g, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = table;
    ARG(0) = ((uint32_t)*B(c->r[16] + o) << 2) + table;
    c->r[5] = *W(ARG(0));
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16];
    c->r[31] = b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = (int32_t)*B(c->r[16] + o2) < lim;
    if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = b2; g(c); }
    frame_s0_out(c);
}

/* (obj, rec): when the rec's +h has reached the obj's +o (a byte, signed when s8), the obj's +fld
 * one up and f1 (obj, k); otherwise f2 (obj). */
static void reached_or(Cpu *c, int s8, int o, int h, int fld, uint32_t k,
                       GuestFn f1, uint32_t b1, GuestFn f2, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[6] = s8 ? (uint32_t)S8(ARG(0) + o) : *B(ARG(0) + o);
    c->r[5] = (uint32_t)S16(ARG(1) + h);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b2; f2(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + fld) + 1u;
    c->r[5] = k;
    *B(ARG(0) + fld) = (uint8_t)c->r[6];
    c->r[31] = b1; f1(c);
    frame_out(c);
}

/* (obj): the routine for its step (+st) from one table, or another when its +o is k. Then g (obj). */
static void two_tables_then(Cpu *c, int o, int st, uint32_t k, uint32_t t1, uint32_t b1,
                            uint32_t t2, uint32_t b2, GuestFn g, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + o);
    ARG(0) = *B(c->r[16] + st);
    c->r[6] = k;
    *W(c->r[29] + 20) = c->r[31];
    int other = c->r[5] == c->r[6];
    ARG(0) <<= 2;
    c->r[5] = other ? t2 : t1;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16];
    c->r[31] = other ? b2 : b1; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16];
    c->r[31] = b3; g(c);
    frame_s0_out(c);
}

void f_08821424(Cpu *c); void f_08821AA8(Cpu *c); void f_08861848(Cpu *c); void f_0886B144(Cpu *c);
void f_0886DDCC(Cpu *c); void f_088D3EC0(Cpu *c); void f_089D8C40(Cpu *c);

/* count82_step_at_zero */
SFA_FUNC(0885F8C8, count_82_0885F8C8) { count_82_step_then(c, 1, f_08861848, 0x0885F900u); }
SFA_FUNC(0885FCAC, count_82_0885FCAC) { count_82_step_then(c, 1, f_08861848, 0x0885FCE4u); }

/* count82_step_unless_zero */
SFA_FUNC(0885FF9C, count_82_0885FF9C) { count_82_step_then(c, 0, f_08861848, 0x0885FFD4u); }
SFA_FUNC(08860100, count_82_08860100) { count_82_step_then(c, 0, f_08861848, 0x08860138u); }
SFA_FUNC(08860264, count_82_08860264) { count_82_step_then(c, 0, f_08861848, 0x0886029Cu); }
SFA_FUNC(088603C8, count_82_088603C8) { count_82_step_then(c, 0, f_08861848, 0x08860400u); }
SFA_FUNC(08860528, count_82_08860528) { count_82_step_then(c, 0, f_08861848, 0x08860560u); }
SFA_FUNC(0886064C, count_82_0886064C) { count_82_step_then(c, 0, f_08861848, 0x08860684u); }
SFA_FUNC(088609F4, count_82_088609F4) { count_82_step_then(c, 0, f_08861848, 0x08860A2Cu); }
SFA_FUNC(08860E44, count_82_08860E44) { count_82_step_then(c, 0, f_08861848, 0x08860E7Cu); }

/* round_quiet_up */
SFA_FUNC(088F2374, quiet_up_088F2374) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x088F23B0u); }
SFA_FUNC(088FBB90, quiet_up_088FBB90) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x088FBBCCu); }
SFA_FUNC(08900048, quiet_up_08900048) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x08900084u); }
SFA_FUNC(08914458, quiet_up_08914458) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x08914494u); }
SFA_FUNC(08924964, quiet_up_08924964) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x089249A0u); }
SFA_FUNC(08940460, quiet_up_08940460) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x0894049Cu); }
SFA_FUNC(08961BA8, quiet_up_08961BA8) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x08961BE4u); }
SFA_FUNC(08966950, quiet_up_08966950) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x0896698Cu); }
SFA_FUNC(089830AC, quiet_up_089830AC) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x089830E8u); }
SFA_FUNC(089892E8, quiet_up_089892E8) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x08989324u); }
SFA_FUNC(089AEFAC, quiet_up_089AEFAC) { up_if_both_clear(c, 0x092E1228u, 36, 28, 6, f_08861848, 0x089AEFE8u); }
SFA_FUNC(089B4294, quiet_up_089B4294) { up_if_both_clear(c, 0x092E1228u, 36, 28, 7, f_088D3EC0, 0x089B42D0u); }
SFA_FUNC(089B8290, quiet_up_089B8290) { up_if_both_clear(c, 0x092E1228u, 36, 28, 7, f_088D3EC0, 0x089B82CCu); }
SFA_FUNC(089BEC70, quiet_up_089BEC70) { up_if_both_clear(c, 0x092E1228u, 36, 28, 7, f_088D3EC0, 0x089BECACu); }
SFA_FUNC(089C5E5C, quiet_up_089C5E5C) { up_if_both_clear(c, 0x092E1228u, 36, 28, 7, f_088D3EC0, 0x089C5E98u); }

/* count82_mark_bit */
SFA_FUNC(0885EFF4, count_82_mark_0885EFF4) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x0885F044u); }
SFA_FUNC(088FBD94, count_82_mark_088FBD94) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x088FBDE4u); }
SFA_FUNC(08901164, count_82_mark_08901164) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x089011B4u); }
SFA_FUNC(0890E0E4, count_82_mark_0890E0E4) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x0890E134u); }
SFA_FUNC(08914530, count_82_mark_08914530) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x08914580u); }
SFA_FUNC(08924A2C, count_82_mark_08924A2C) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x08924A7Cu); }
SFA_FUNC(08947584, count_82_mark_08947584) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x089475D4u); }
SFA_FUNC(0894EC2C, count_82_mark_0894EC2C) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x0894EC7Cu); }
SFA_FUNC(08961C6C, count_82_mark_08961C6C) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x08961CBCu); }
SFA_FUNC(08966A58, count_82_mark_08966A58) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x08966AA8u); }
SFA_FUNC(0897A39C, count_82_mark_0897A39C) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x0897A3ECu); }
SFA_FUNC(089A2938, count_82_mark_089A2938) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x089A2988u); }
SFA_FUNC(089AF1B0, count_82_mark_089AF1B0) { count_82_then_mark(c, 0x092E1228u, 11, f_08861848, 0x089AF200u); }

/* if_flag_up_call_then */
SFA_FUNC(088FB81C, flag_up_088FB81C) { if_flag_up_call_then(c, 77, 7, 0x5Bu, f_0886B144, 0x088FB84Cu, f_08861848, 0x088FB854u); }
SFA_FUNC(088FFE14, flag_up_088FFE14) { if_flag_up_call_then(c, 77, 7, 0x52u, f_0886B144, 0x088FFE44u, f_08861848, 0x088FFE4Cu); }
SFA_FUNC(08912858, flag_up_08912858) { if_flag_up_call_then(c, 77, 7, 0x5Bu, f_0886B144, 0x08912888u, f_08861848, 0x08912890u); }
SFA_FUNC(08923528, flag_up_08923528) { if_flag_up_call_then(c, 77, 7, 0x4Bu, f_0886B144, 0x08923558u, f_08861848, 0x08923560u); }
SFA_FUNC(08939348, flag_up_08939348) { if_flag_up_call_then(c, 77, 7, 0x26u, f_0886B144, 0x08939378u, f_08861848, 0x08939380u); }
SFA_FUNC(08940228, flag_up_08940228) { if_flag_up_call_then(c, 77, 7, 0x4u, f_0886B144, 0x08940258u, f_08861848, 0x08940260u); }
SFA_FUNC(089403B4, flag_up_089403B4) { if_flag_up_call_then(c, 77, 7, 0x5Eu, f_0886B144, 0x089403E4u, f_08861848, 0x089403ECu); }
SFA_FUNC(0899C770, flag_up_0899C770) { if_flag_up_call_then(c, 77, 7, 0x50u, f_0886B144, 0x0899C7A0u, f_08861848, 0x0899C7A8u); }
SFA_FUNC(0899CB7C, flag_up_0899CB7C) { if_flag_up_call_then(c, 77, 7, 0x54u, f_0886B144, 0x0899CBACu, f_08861848, 0x0899CBB4u); }
SFA_FUNC(0899CC00, flag_up_0899CC00) { if_flag_up_call_then(c, 77, 7, 0x53u, f_0886B144, 0x0899CC30u, f_08861848, 0x0899CC38u); }
SFA_FUNC(089AEC38, flag_up_089AEC38) { if_flag_up_call_then(c, 77, 7, 0x5Bu, f_0886B144, 0x089AEC68u, f_08861848, 0x089AEC70u); }
SFA_FUNC(089C3284, flag_up_089C3284) { if_flag_up_call_then(c, 77, 7, 0x5Bu, f_0886B144, 0x089C32B4u, f_088D3EC0, 0x089C32BCu); }

/* step_table_then_if_below */
SFA_FUNC(088C03E8, steps_088C03E8) { steps_then_if_below(c, 4, 0x08A3B4F4u, 0x088C0418u, 4, 2, f_08821424, 0x088C0430u); }
SFA_FUNC(088C05D4, steps_088C05D4) { steps_then_if_below(c, 4, 0x08A3B504u, 0x088C0604u, 4, 2, f_08821424, 0x088C061Cu); }
SFA_FUNC(088C075C, steps_088C075C) { steps_then_if_below(c, 4, 0x08A3B514u, 0x088C078Cu, 4, 2, f_08821424, 0x088C07A4u); }
SFA_FUNC(088C0A00, steps_088C0A00) { steps_then_if_below(c, 4, 0x08A3B524u, 0x088C0A30u, 4, 2, f_08821424, 0x088C0A48u); }
SFA_FUNC(088C17FC, steps_088C17FC) { steps_then_if_below(c, 4, 0x08A3B8E8u, 0x088C182Cu, 4, 2, f_08821424, 0x088C1844u); }
SFA_FUNC(088C19E8, steps_088C19E8) { steps_then_if_below(c, 4, 0x08A3B8F8u, 0x088C1A18u, 4, 2, f_08821424, 0x088C1A30u); }
SFA_FUNC(088C1B78, steps_088C1B78) { steps_then_if_below(c, 4, 0x08A3B908u, 0x088C1BA8u, 4, 2, f_08821424, 0x088C1BC0u); }
SFA_FUNC(088C1CF0, steps_088C1CF0) { steps_then_if_below(c, 4, 0x08A3B918u, 0x088C1D20u, 4, 2, f_08821424, 0x088C1D38u); }
SFA_FUNC(088C3894, steps_088C3894) { steps_then_if_below(c, 4, 0x08A3C54Cu, 0x088C38C4u, 4, 2, f_08821424, 0x088C38DCu); }
SFA_FUNC(088C3A1C, steps_088C3A1C) { steps_then_if_below(c, 4, 0x08A3C55Cu, 0x088C3A4Cu, 4, 2, f_08821424, 0x088C3A64u); }
SFA_FUNC(088C3C2C, steps_088C3C2C) { steps_then_if_below(c, 4, 0x08A3C56Cu, 0x088C3C5Cu, 4, 2, f_08821424, 0x088C3C74u); }

/* half_below_or_step_call */
SFA_FUNC(089D0074, reached_089D0074) { reached_or(c, 0, 120, 2, 5, 0x19u, f_089D8C40, 0x089D00B0u, f_08821AA8, 0x089D00C4u); }
SFA_FUNC(089D1E50, reached_089D1E50) { reached_or(c, 0, 120, 2, 5, 0x1Au, f_089D8C40, 0x089D1E8Cu, f_08821AA8, 0x089D1EA0u); }
SFA_FUNC(089D1F70, reached_089D1F70) { reached_or(c, 0, 120, 2, 5, 0x1Cu, f_089D8C40, 0x089D1FACu, f_08821AA8, 0x089D1FC0u); }
SFA_FUNC(089D2DD0, reached_089D2DD0) { reached_or(c, 0, 120, 2, 5, 0x1Eu, f_089D8C40, 0x089D2E0Cu, f_08821AA8, 0x089D2E20u); }
SFA_FUNC(089D2F9C, reached_089D2F9C) { reached_or(c, 0, 120, 2, 5, 0x1Du, f_089D8C40, 0x089D2FD8u, f_08821AA8, 0x089D2FECu); }
SFA_FUNC(089D626C, reached_089D626C) { reached_or(c, 0, 120, 2, 5, 0x19u, f_089D8C40, 0x089D62A8u, f_08821AA8, 0x089D62BCu); }
SFA_FUNC(089D6AE4, reached_089D6AE4) { reached_or(c, 0, 120, 2, 5, 0x19u, f_089D8C40, 0x089D6B20u, f_08821AA8, 0x089D6B34u); }

/* s8_below_or_step_call */
SFA_FUNC(089D0258, reached_089D0258) { reached_or(c, 1, 80, 2, 5, 0x1Bu, f_089D8C40, 0x089D0288u, f_08821AA8, 0x089D029Cu); }
SFA_FUNC(089D0A14, reached_089D0A14) { reached_or(c, 1, 136, 2, 5, 0x19u, f_089D8C40, 0x089D0A44u, f_08821AA8, 0x089D0A58u); }
SFA_FUNC(089D0FBC, reached_089D0FBC) { reached_or(c, 1, 80, 2, 5, 0x1Bu, f_089D8C40, 0x089D0FECu, f_08821AA8, 0x089D1000u); }

/* by_192_tables */
SFA_FUNC(0891264C, two_tables_0891264C) { two_tables_then(c, 192, 7, 0x2u, 0x08A5AF0Cu, 0x08912688u, 0x08A5AF30u, 0x089126A8u, f_0886DDCC, 0x089126B0u); }
SFA_FUNC(0891718C, two_tables_0891718C) { two_tables_then(c, 192, 7, 0x2u, 0x08A6000Cu, 0x089171C8u, 0x08A60024u, 0x089171E8u, f_0886DDCC, 0x089171F0u); }
SFA_FUNC(08928188, two_tables_08928188) { two_tables_then(c, 192, 7, 0x2u, 0x08A6A55Cu, 0x089281C4u, 0x08A6A578u, 0x089281E4u, f_0886DDCC, 0x089281ECu); }
SFA_FUNC(089562B8, two_tables_089562B8) { two_tables_then(c, 192, 7, 0x2u, 0x08A83220u, 0x089562F4u, 0x08A83230u, 0x08956314u, f_0886DDCC, 0x0895631Cu); }
SFA_FUNC(089657D8, two_tables_089657D8) { two_tables_then(c, 192, 7, 0x2u, 0x08A8AA0Cu, 0x08965814u, 0x08A8AA20u, 0x08965834u, f_0886DDCC, 0x0896583Cu); }
SFA_FUNC(089B6F28, two_tables_089B6F28) { two_tables_then(c, 192, 7, 0x2u, 0x08AA7148u, 0x089B6F64u, 0x08AA7160u, 0x089B6F84u, f_0886DDCC, 0x089B6F8Cu); }
SFA_FUNC(089C2FB8, two_tables_089C2FB8) { two_tables_then(c, 192, 7, 0x2u, 0x08AB1694u, 0x089C2FF4u, 0x08AB16A4u, 0x089C3014u, f_0886DDCC, 0x089C301Cu); }
SFA_FUNC(089C9B20, two_tables_089C9B20) { two_tables_then(c, 192, 7, 0x2u, 0x08AB5E78u, 0x089C9B5Cu, 0x08AB5E94u, 0x089C9B7Cu, f_0886DDCC, 0x089C9B84u); }
