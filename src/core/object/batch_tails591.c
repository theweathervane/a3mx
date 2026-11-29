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
void f_08807490(Cpu *c); void f_08807EF8(Cpu *c); void f_08807F18(Cpu *c); void f_089E298C(Cpu *c);
void f_089E29C0(Cpu *c); void f_089E29F4(Cpu *c); void f_089F31AC(Cpu *c); void f_089F351C(Cpu *c);
void hle_sceIoClose(Cpu *c); void hle_sceIoLseek(Cpu *c); void hle_sceIoOpen(Cpu *c); void hle_sceIoRead(Cpu *c);

void hle_sceIoOpen(Cpu *c); void hle_sceIoLseek(Cpu *c); void hle_sceIoRead(Cpu *c); void hle_sceIoClose(Cpu *c);

/* (name, dest): a whole file into dest through the current loader slot (0x08E76084, 216-byte
 * objects from 0x08E76088): -1 while the loader is busy (0x08E76070); 0x08807F18 opens it
 * (0x08807EF8 on a failure), then the read 0x08807490 returns its size. Opens the 0x40 frame
 * (s0..s3, ra) the read keeps. */
SFA_FUNC(0880741C, file_load_whole) {
    c->r[29] -= 0x40;
    uint32_t sp = c->r[29];
    c->r[6] = *H(0x08E76068u + 8);
    *W(sp + 32) = c->r[16];
    c->r[16] = 0xFFFFFFFFu;
    *W(sp + 36) = c->r[17];
    *W(sp + 40) = c->r[18];
    *W(sp + 44) = c->r[19];
    *W(sp + 48) = c->r[31];
    c->r[17] = c->r[5];
    if (c->r[6] != 0) {
        c->r[2] = c->r[16];
        c->r[16] = *W(sp + 32);
        c->r[17] = *W(sp + 36);
        c->r[18] = *W(sp + 40);
        c->r[19] = *W(sp + 44);
        c->r[31] = *W(sp + 48);
        c->r[29] += 0x40;
        return;
    }
    c->r[5] = ARG(0);
    uint32_t slot = *B(0x08E76084u);
    c->r[6] = slot << 5;
    c->r[16] = (((slot << 5) - slot) << 3) - c->r[6] + 0x08E76088u;   /* slot * 216 */
    ARG(0) = c->r[16];
    c->r[31] = 0x0880747Cu; f_08807F18(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) { c->r[31] = 0x08807490u; f_08807EF8(c); }
    f_08807490(c);
}

/* (name, magic, slot): a sound bank's two files for one of the seven slots (4612 bytes each
 * from 0x08ACCEE0): the name formatted (0x089F31AC with 0x08AD3CF8) and, for the 'BSOS'
 * magic, the header (+".0x08A01DB0" name) read into the slot when under 4096 bytes, then the
 * data file (0x08A01DB8) checked against the slot's buffer (0x08ACCEB0 pairs: a fitting one
 * goes on at 0x089E29F4, a missing one at 0x089E298C, a missing header at 0x089E29C0); one
 * that does not fit gets its entry table (+4100.., the header's +24 entry: (+20 - +16 + 1)
 * entries of +8 bytes from +0x20) and the count at +4096. Returns 0. A 0xD0 frame keeping
 * s0..s7 and fp. */
SFA_FUNC(089E27E0, sound_bank_load) {
    c->r[29] -= 0xD0;
    uint32_t sp = c->r[29];
    *W(sp + 200) = c->r[30];
    int32_t slot = (int32_t)(int8_t)c->r[6];
    c->r[30] = (uint32_t)slot;
    *W(sp + 168) = c->r[16];
    *W(sp + 184) = c->r[20];
    uint32_t magic = c->r[5];
    c->r[16] = magic;
    c->r[6] = ARG(0);
    uint32_t path = sp + 0x20;
    c->r[20] = path;
    ARG(0) = path; c->r[5] = 0x08AD3CF8u;
    *W(sp + 172) = c->r[17];
    *W(sp + 176) = c->r[18];
    *W(sp + 180) = c->r[19];
    *W(sp + 188) = c->r[21];
    *W(sp + 192) = c->r[22];
    *W(sp + 196) = c->r[23];
    *W(sp + 204) = c->r[31];
    c->r[31] = 0x089E2830u; f_089F31AC(c);
    ARG(0) = path; c->r[31] = 0x089E2838u; f_089F351C(c);
    ARG(0) = 0x42534F53u;
    c->r[22] = c->r[2];
    if (magic != 0x42534F53u) goto out;
    uint32_t off = (uint32_t)slot * 4612;
    ARG(0) = off;
    c->r[5] = 0x08ACCEE0u;
    uint32_t sb = off + 0x08ACCEE0u;
    c->r[23] = sb;
    *W(sp + 164) = off;
    *W(sb + 4096) = 0;
    ARG(0) = slot < 7;
    *W(sp + 160) = c->r[5];
    if (ARG(0) == 0) goto out;
    c->r[22] = sp + c->r[22] + 0x20;            /* the name's end */
    ARG(0) = c->r[22]; c->r[5] = 0x08A01DB0u;
    c->r[31] = 0x089E2898u; f_089F31AC(c);
    c->r[21] = 0x020F0001u;
    ARG(0) = path; c->r[5] = c->r[21]; c->r[6] = 0;
    c->r[31] = 0x089E28B0u; hle_sceIoOpen(c);
    c->r[16] = c->r[2];
    ARG(0) = 0x08AD0000u;
    if ((int32_t)c->r[16] < 0) { f_089E29C0(c); return; }
    c->r[19] = *W(0x08AD3D24u);
    c->r[18] = *W(0x08AD3D20u);
    ARG(0) = c->r[16]; c->r[7] = c->r[19]; c->r[6] = c->r[18]; c->r[8] = 2;
    c->r[31] = 0x089E28D8u; hle_sceIoLseek(c);
    c->r[17] = c->r[2];
    c->r[7] = c->r[19]; c->r[6] = c->r[18]; ARG(0) = c->r[16]; c->r[8] = 0;
    c->r[31] = 0x089E28F0u; hle_sceIoLseek(c);
    ARG(0) = (int32_t)c->r[17] < 4096;
    int fits = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (fits) {
        c->r[5] = c->r[23]; c->r[6] = c->r[17];
        c->r[31] = 0x089E2908u; hle_sceIoRead(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089E2910u; hle_sceIoClose(c);
    c->r[5] = 0x08A01DB8u;
    ARG(0) = c->r[22];
    c->r[31] = 0x089E2920u; f_089F31AC(c);
    ARG(0) = path; c->r[5] = c->r[21]; c->r[6] = 0;
    c->r[31] = 0x089E2930u; hle_sceIoOpen(c);
    c->r[16] = c->r[2];
    c->r[7] = c->r[19];
    if ((int32_t)c->r[16] < 0) { f_089E298C(c); return; }
    ARG(0) = c->r[16]; c->r[6] = c->r[18]; c->r[8] = 2;
    c->r[31] = 0x089E294Cu; hle_sceIoLseek(c);
    c->r[17] = c->r[2];
    c->r[7] = c->r[19]; ARG(0) = c->r[16]; c->r[6] = c->r[18]; c->r[8] = 0;
    c->r[31] = 0x089E2964u; hle_sceIoLseek(c);
    ARG(0) = 0x08ACCEB0u;
    c->r[30] = ((uint32_t)slot << 3) + 0x08ACCEB0u;
    ARG(0) = *W(c->r[30] + 4);
    ARG(0) = (int32_t)c->r[17] < (int32_t)ARG(0);
    if (ARG(0) != 0) { c->r[5] = *W(c->r[30]); f_089E29F4(c); return; }
    ARG(0) = c->r[16]; c->r[31] = 0x089E2A08u; hle_sceIoClose(c);
    c->r[8] = *W(sp + 164);
    ARG(0) = *W(c->r[23] + 24);
    c->r[7] = *W(sp + 160);
    c->r[16] = c->r[8] + ARG(0) + c->r[7];
    c->r[5] = *W(c->r[16] + 20);
    c->r[6] = *W(c->r[16] + 16);
    ARG(0) = 0;
    c->r[5] = c->r[5] - c->r[6] + 1;
    *W(c->r[23] + 4096) = c->r[5];
    c->r[23] = c->r[5];
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[23];
    int any = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x20;
    if (any) {
        c->r[6] = c->r[8] + c->r[7];
        do {
            c->r[7] = *W(c->r[16] + 8);
            int64_t m = (int64_t)(int32_t)c->r[7] * (int32_t)ARG(0);
            c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
            ARG(0)++;
            c->r[7] = (int32_t)ARG(0) < (int32_t)c->r[23];
            c->r[8] = c->r[5] + c->lo;
            *W(c->r[6] + 4100) = c->r[8];
            c->r[6] += 4;
        } while (c->r[7] != 0);
    }
out:
    c->r[2] = 0;
    c->r[16] = *W(sp + 168);
    c->r[17] = *W(sp + 172);
    c->r[18] = *W(sp + 176);
    c->r[19] = *W(sp + 180);
    c->r[20] = *W(sp + 184);
    c->r[21] = *W(sp + 188);
    c->r[22] = *W(sp + 192);
    c->r[23] = *W(sp + 196);
    c->r[30] = *W(sp + 200);
    c->r[31] = *W(sp + 204);
    c->r[29] += 0xD0;
}
