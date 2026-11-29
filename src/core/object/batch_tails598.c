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
void f_089EDC1C(Cpu *c); void f_089EDE14(Cpu *c); void f_089EDF94(Cpu *c); void f_089EE070(Cpu *c);

/* x * y / 127 the way the original takes it: the high word of x * 0x81020409 plus x, >> 6 (lo /
 * hi left as that multiply leaves them). */
static int32_t div127(Cpu *c, int32_t x, uint32_t magic) {
    int64_t m = (int64_t)x * (int32_t)magic;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    return (int32_t)(c->hi + (uint32_t)x) >> 6;
}
static int32_t mul_lo(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    return (int32_t)c->lo;
}
/* A sequence's scale (expression +40 or velocity +42) set for all its voices: the scale kept
 * at the sequence's +off, then for each of the 16 tracks the voices 0x089EDE14 names get their
 * own level (0x089EDC1C) * the scale / 127 * the track's +65 / 127 * its +66 / 127 through
 * `apply`. 0, or 0x80540007 / 0x8054000A as for the levels. A 0x30 frame keeping s0..s7 and fp;
 * `entry` enters at the voice loop's test. */
struct seq_scale { uint32_t off; void (*apply)(Cpu *); uint32_t ra_tracks, ra_level, ra_apply; };
static void seq_scale_run(Cpu *c, const struct seq_scale *k, int entry) {
    uint32_t sp;
    if (entry) goto e_test;
    c->r[29] -= 0x30;
    sp = c->r[29];
    c->r[2] = 0x80540000u;
    c->r[6] = ARG(0) < 0x81;
    *W(sp + 36) = c->r[31];
    c->r[3] = 0x80540007u;
    *W(sp + 32) = c->r[30];
    for (int r = 23; r >= 16; r--) *W(sp + 4 * (r - 16)) = c->r[r];
    if (c->r[6] == 0) goto out;
    c->r[3] = 0x08E70000u;
    c->r[7] = 0x08E74308u;
    c->r[23] = ARG(0) << 2;
    c->r[6] = c->r[23] + c->r[7];
    ARG(0) = *W(c->r[6]);
    c->r[8] = 0x80540000u;
    c->r[3] = 0x80540007u;
    if (ARG(0) == 0) goto out;
    c->r[10] = 0x80540000u;
    c->r[9] = c->r[5] < 0x80;
    c->r[3] = 0x8054000Au;
    if (c->r[9] == 0) goto out;
    *B(ARG(0) + k->off) = (uint8_t)c->r[5];
    c->r[22] = c->r[6];
    c->r[30] = c->r[7];
    c->r[21] = 0;
    c->r[5] = *W(c->r[22]);
    for (;;) {
        c->r[20] = c->r[21] << 4;
        ARG(0) = c->r[21];
        c->r[6] = c->r[20] + c->r[5];
        c->r[5] = *W(c->r[6] + 72);
        c->r[31] = k->ra_tracks; f_089EDE14(c);
        c->r[17] = c->r[2];
        if (c->r[2] != 0) {
            ARG(0) = 0x81020000u;
            c->r[16] = 0;
            c->r[19] = c->r[23] + c->r[30];
            c->r[18] = 0x81020409u;
            c->r[11] = c->r[17] >> (c->r[16] & 31);
            do {
                c->r[7] = c->r[11] & 1;
                ARG(0) = c->r[16];
                if (c->r[7] != 0) {
                    c->r[31] = k->ra_level; f_089EDC1C(c);
                    uint32_t seq = *W(c->r[19]);
                    c->r[3] = seq;
                    c->r[25] = c->r[2] & 0xFF;
                    ARG(0) = c->r[16];
                    c->r[24] = *B(seq + k->off);
                    c->r[8] = c->r[20] + seq;
                    c->r[15] = c->r[8] + 0x40;
                    c->r[14] = (uint32_t)mul_lo(c, c->r[25], c->r[24]);
                    c->r[7] = *B(c->r[15] + 1);
                    c->r[8] = *B(c->r[15] + 2);
                    c->r[11] = (uint32_t)div127(c, (int32_t)c->r[14], c->r[18]);
                    c->r[13] = c->hi;
                    c->r[12] = c->r[13] + c->r[14];
                    c->r[6] = c->r[11] & 0xFF;
                    c->r[2] = (uint32_t)mul_lo(c, c->r[6], c->r[7]);
                    c->r[9] = (uint32_t)div127(c, (int32_t)c->r[2], c->r[18]);
                    c->r[5] = c->hi;
                    c->r[10] = c->r[5] + c->r[2];
                    c->r[3] = c->r[9] & 0xFF;
                    c->r[25] = (uint32_t)mul_lo(c, c->r[3], c->r[8]);
                    c->r[13] = (uint32_t)div127(c, (int32_t)c->r[25], c->r[18]);
                    c->r[14] = (uint32_t)((int32_t)c->r[25] >> 31);
                    c->r[24] = c->hi;
                    c->r[15] = c->r[24] + c->r[25];
                    c->r[12] = c->r[13] - c->r[14];
                    c->r[5] = c->r[12] & 0xFF;
                    c->r[31] = k->ra_apply; k->apply(c);
                }
                c->r[16]++;
e_test:
                ARG(0) = c->r[16] < 32;
                c->r[11] = c->r[17] >> (c->r[16] & 31);
            } while (ARG(0) != 0);
        }
        c->r[21]++;
        c->r[16] = c->r[21] < 16;
        if (c->r[16] == 0) break;
        c->r[5] = *W(c->r[22]);
    }
    c->r[3] = 0;
out:
    sp = c->r[29];
    c->r[31] = *W(sp + 36);
    c->r[30] = *W(sp + 32);
    for (int r = 23; r >= 16; r--) c->r[r] = *W(sp + 4 * (r - 16));
    c->r[2] = c->r[3];
    c->r[29] += 0x30;
}
static const struct seq_scale seq_expression = { 40, f_089EDF94, 0x089EF86Cu, 0x089EF8F4u, 0x089EF974u };
static const struct seq_scale seq_velocity = { 42, f_089EE070, 0x089EFA4Cu, 0x089EFAD4u, 0x089EFB54u };
SFA_FUNC(089EF7D8, sequence_set_expression) { seq_scale_run(c, &seq_expression, 0); }
SFA_FUNC(089EF898, sequence_expression_voices) { seq_scale_run(c, &seq_expression, 1); }
SFA_FUNC(089EF9B8, sequence_set_velocity) { seq_scale_run(c, &seq_velocity, 0); }
SFA_FUNC(089EFA78, sequence_velocity_voices) { seq_scale_run(c, &seq_velocity, 1); }
