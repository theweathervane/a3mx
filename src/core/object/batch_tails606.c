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
void f_089EC6C8(Cpu *c);

/* The volume ramp's step (t3 the voice's state, t5 the target levels, a1 the count, a0 the
 * ramp's length, a2 the flags): the count + 1 goes into +64, and until it reaches the length
 * the ramp goes on to the sample pair (0x089EC6C8). At the end +64 clears and the flags lose
 * 0x00100000 (+24); then the first pending change of the target is taken over and its flag
 * cleared: 0x10000 every level (+8 / +12, +28 / +32, +40 / +44, +48 / +52), 0x20000 all but
 * +8 / +12, 0x40000 only +28. On to the sample pair either way. */
SFA_FUNC(089EC648, volume_ramp_step) {
    uint32_t v = c->r[11], t = c->r[13];
    c->r[7] = c->r[5] + 1;
    c->r[5] = (int32_t)c->r[7] < (int32_t)ARG(0);
    *W(v + 64) = c->r[7];
    if (c->r[5] == 0) {
        c->r[9] = 0xFFEF0000u;
        c->r[8] = 0xFFEFFFFFu;
        uint32_t fl = c->r[6] & c->r[8];
        c->r[12] = fl;
        ARG(0) = 0x10000;
        c->r[6] = fl & 0x10000;
        *W(v + 24) = fl;
        *W(v + 64) = 0;
        if (c->r[6] != 0) {
            c->r[2] = 0xFFFEFFFFu;
            c->r[3] = *W(t + 28);
            ARG(0) = *W(t + 32);
            c->r[5] = *W(t + 8);
            c->r[6] = *W(t + 12);
            c->r[7] = *W(t + 48);
            c->r[8] = *W(t + 52);
            c->r[9] = *W(t + 40);
            c->r[10] = *W(t + 44);
            c->r[2] &= fl;
            *W(v + 24) = c->r[2];
            *W(v + 28) = c->r[3];
            *W(v + 32) = ARG(0);
            *W(v + 8) = c->r[5];
            *W(v + 12) = c->r[6];
            *W(v + 48) = c->r[7];
            *W(v + 52) = c->r[8];
            *W(v + 40) = c->r[9];
            *W(v + 44) = c->r[10];
        } else {
            c->r[3] = 0x20000;
            c->r[10] = fl & 0x20000;
            c->r[8] = 0x40000;
            if (c->r[10] != 0) {
                c->r[10] = 0xFFFD0000u;
                ARG(0) = *W(t + 28);
                c->r[5] = *W(t + 32);
                c->r[6] = *W(t + 48);
                c->r[7] = *W(t + 52);
                c->r[8] = *W(t + 40);
                c->r[9] = *W(t + 44);
                c->r[3] = 0xFFFDFFFFu;
                c->r[10] = fl & c->r[3];
                *W(v + 24) = c->r[10];
                *W(v + 28) = ARG(0);
                *W(v + 32) = c->r[5];
                *W(v + 48) = c->r[6];
                *W(v + 52) = c->r[7];
                *W(v + 40) = c->r[8];
                *W(v + 44) = c->r[9];
            } else {
                c->r[9] = fl & c->r[8];
                if (c->r[9] != 0) {
                    ARG(0) = 0xFFFB0000u;
                    c->r[7] = *W(t + 28);
                    c->r[5] = 0xFFFBFFFFu;
                    c->r[6] = fl & c->r[5];
                    *W(v + 24) = c->r[6];
                    *W(v + 28) = c->r[7];
                }
            }
        }
    }
    f_089EC6C8(c);
}
