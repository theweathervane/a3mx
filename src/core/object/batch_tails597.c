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
void f_089EDE14(Cpu *c); void f_089EDFD0(Cpu *c); void f_089EE0AC(Cpu *c);

/* A sequence's level (volume or pan) set for all its voices: the level kept at the sequence's
 * +off, then for each of the 16 tracks (+72 of their 16-byte entries) the voices 0x089EDE14
 * names get the track's +67 + the level - 64, clamped to 0..0x7F, through `apply`. 0, or
 * 0x80540007 for a bad / empty sequence slot (0x08E74308, 129 of them), 0x8054000A for a
 * level of 0x80 or more. A 0x30 frame keeping s0..s7 and fp; `entry` enters at the voice
 * loop's test. */
struct seq_level { uint32_t off; void (*apply)(Cpu *); uint32_t ra_tracks, ra_apply; };
static void seq_level_run(Cpu *c, const struct seq_level *k, int entry) {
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
    c->r[6] = 0x08E70000u;
    c->r[3] = 0x08E74308u;
    c->r[30] = ARG(0) << 2;
    c->r[6] = c->r[30] + c->r[3];
    ARG(0) = *W(c->r[6]);
    c->r[7] = 0x80540000u;
    c->r[3] = 0x80540007u;
    if (ARG(0) == 0) goto out;
    c->r[9] = 0x80540000u;
    c->r[8] = c->r[5] < 0x80;
    c->r[3] = 0x8054000Au;
    if (c->r[8] == 0) goto out;
    *B(ARG(0) + k->off) = (uint8_t)c->r[5];
    c->r[23] = c->r[6];
    c->r[20] = 0;
    c->r[5] = *W(c->r[23]);
    for (;;) {
        c->r[19] = c->r[20] << 4;
        ARG(0) = c->r[20];
        c->r[10] = c->r[19] + c->r[5];
        c->r[5] = *W(c->r[10] + 72);
        c->r[31] = k->ra_tracks; f_089EDE14(c);
        c->r[17] = c->r[2];
        if (c->r[2] != 0) {
            c->r[11] = 0x08E70000u;
            ARG(0) = 0x08E74308u;
            c->r[16] = 0;
            c->r[18] = c->r[30] + ARG(0);
            c->r[22] = 0;
            c->r[21] = 0x7F;
            c->r[13] = c->r[17] >> (c->r[16] & 31);
            do {
                c->r[12] = c->r[13] & 1;
                ARG(0) = c->r[16];
                c->r[16]++;
                if (c->r[12] != 0) {
                    c->r[6] = *W(c->r[18]);
                    c->r[3] = c->r[19] + c->r[6];
                    c->r[7] = *B(c->r[3] + 67);
                    c->r[25] = *B(c->r[6] + k->off);
                    c->r[24] = c->r[25] + c->r[7];
                    c->r[15] = c->r[24] - 64;
                    c->r[14] = (uint32_t)MAX((int32_t)c->r[15], (int32_t)c->r[22]);
                    c->r[5] = (uint32_t)MIN((int32_t)c->r[14], (int32_t)c->r[21]);
                    c->r[31] = k->ra_apply; k->apply(c);
                }
                c->r[8] = c->r[16] < 32;
e_test:
                c->r[13] = c->r[17] >> (c->r[16] & 31);
            } while (c->r[8] != 0);
        }
        c->r[20]++;
        c->r[16] = c->r[20] < 16;
        if (c->r[16] == 0) break;
        c->r[5] = *W(c->r[23]);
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
static const struct seq_level seq_volume = { 41, f_089EDFD0, 0x089EFBECu, 0x089EFC98u };
static const struct seq_level seq_pan = { 43, f_089EE0AC, 0x089EFD30u, 0x089EFDDCu };
SFA_FUNC(089EFB5C, sequence_set_volume) { seq_level_run(c, &seq_volume, 0); }
SFA_FUNC(089EFC24, sequence_volume_voices) { seq_level_run(c, &seq_volume, 1); }
SFA_FUNC(089EFCA0, sequence_set_pan) { seq_level_run(c, &seq_pan, 0); }
SFA_FUNC(089EFD68, sequence_pan_voices) { seq_level_run(c, &seq_pan, 1); }
