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
void f_088054F0(Cpu *c); void f_08818BA4(Cpu *c); void f_0887684C(Cpu *c); void f_08876998(Cpu *c);
void f_08941768(Cpu *c); void f_089419F0(Cpu *c); void f_08941A4C(Cpu *c); void f_089E0B64(Cpu *c);
void f_089E32CC(Cpu *c); void f_089E3E00(Cpu *c); void f_089EC648(Cpu *c); void f_089EC6C8(Cpu *c);

/* (state): a load step with a fade: 0x08818BA4's answer 1 blacks the screen, runs the loader
 * 0x089E3E00 and waits for it, then fades in (0xFF000080 to 0xFF000010); -1 goes straight on;
 * then +2 5, +9 -1 and +4 the next screen (0x49, or 0x4A with +8 clear). Other answers do
 * nothing. A 0x20 frame keeping s0 / s1. */
SFA_FUNC(0881856C, load_step_fade) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    uint32_t s = ARG(0);
    c->r[16] = s;
    c->r[31] = 0x08818584u; f_08818BA4(c);
    int32_t r = (int32_t)c->r[2];
    ARG(0) = (uint32_t)r;
    c->r[5] = 1;
    if (r >= 0) {
        ARG(0) = 0xFF000000u;
        if (r != 1) goto out;
        c->r[5] = 0xFF000000u; c->r[6] = 0xFF000000u;
        c->r[31] = 0x088185BCu; f_089E0B64(c);
        c->r[31] = 0x088185C4u; f_089E3E00(c);
        c->r[17] = 0xFFFFFFFFu;
        do {
            ARG(0) = 1; c->r[31] = 0x088185D0u; f_088054F0(c);
            c->r[31] = 0x088185D8u; f_089E32CC(c);
            ARG(0) = 0xFF000000u;
        } while (c->r[2] == c->r[17]);
        ARG(0) = 0xFF000080u; c->r[5] = 0xFF000080u; c->r[6] = 0xFF000010u;
        c->r[31] = 0x088185F4u; f_089E0B64(c);
    } else {
        ARG(0) = r < -1;
        if (ARG(0) != 0) goto out;
    }
    *B(s + 2) = 5;
    c->r[5] = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(s + 8);
    *B(s + 9) = 0xFF;
    ARG(0) = ARG(0) != 0 ? 0x49 : 0x4A;
    *B(s + 4) = (uint8_t)ARG(0);
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}

/* (x): a fighter's summoned helper starts: +4 on, +9 0, the owner's (+88) +292 copied, the
 * move tables (+352 0x08A734E4, +356 0x08A73564, +128 0x08A71358, +200 0x08A71294), then
 * 0x08876998, +73 0, 0x08941A4C, 0x089419F0, +344 -1, the action +346 + 0x15 (0x1C with +3)
 * by 0x0887684C, and the first step 0x08941768. */
SFA_FUNC(0894169C, helper_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    uint32_t x = ARG(0);
    c->r[16] = x;
    ARG(0) = (uint32_t)*B(x + 4) + 1;
    c->r[5] = *W(x + 88);
    *B(x + 4) = (uint8_t)ARG(0);
    *B(x + 9) = 0;
    ARG(0) = *W(c->r[5] + 292);
    c->r[5] = 0x08A70000u;
    *W(x + 292) = ARG(0);
    *W(x + 352) = 0x08A734E4u;
    *W(x + 356) = 0x08A73564u;
    *W(x + 128) = 0x08A71358u;
    ARG(0) = 0x08A71294u;
    *W(x + 200) = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = x; c->r[31] = 0x08941700u; f_08876998(c);
    *B(x + 73) = 0;
    ARG(0) = x; c->r[31] = 0x0894170Cu; f_08941A4C(c);
    ARG(0) = x; c->r[31] = 0x08941714u; f_089419F0(c);
    c->r[5] = *B(x + 3);
    *B(x + 344) = 0xFF;
    ARG(0) = (uint32_t)S8(x + 346);
    c->r[5] = (ARG(0) + (c->r[5] != 0 ? 0x1C : 0x15)) & 0xFFFF;
    ARG(0) = x; c->r[31] = *B(x + 3) != 0 ? 0x08941750u : 0x08941738u; f_0887684C(c);
    ARG(0) = x; c->r[31] = 0x08941758u; f_08941768(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (ch, a1, a2): a voice's volume step begins (the 0x08E72AE4 entry, its twin at 0x08E72D44): a
 * voice without the +24 0x100000 ramp takes the full 0x7F (+56) and goes on at 0x089EC6C8;
 * else +56 is the ramp's (+60 - +64) * 127 / +60, not below 0, for 0x089EC648. Opens the 0x10
 * frame (s0..s2) its tails pop. */
SFA_FUNC(089EC5BC, voice_volume_begin) {
    uint32_t ch = ARG(0);
    c->r[7] = 0x4C;
    int64_t m = (int64_t)(int32_t)ch * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    c->r[29] -= 0x10;
    c->r[3] = 0x08E70000u;
    *W(c->r[29]) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = 0x08E70000u;
    uint32_t off = c->lo;
    c->r[25] = off;
    *W(c->r[29] + 4) = c->r[17];
    ARG(0) = 0x08E72D44u;
    c->r[17] = 0x08E72AE4u;
    c->r[3] = 0x81020000u;
    *W(c->r[29] + 8) = c->r[18];
    c->r[13] = off + ARG(0);
    c->r[18] = c->r[6];
    c->r[15] = 0;
    uint32_t e = off + c->r[17];
    c->r[11] = e;
    c->r[24] = 0x81020409u;
    c->r[14] = c->r[6];
    c->r[6] = *W(e + 24);
    c->r[9] = 0x100000;
    c->r[8] = c->r[6] & c->r[9];
    c->r[12] = 0x7F;
    if (c->r[8] == 0) { *W(e + 56) = 0x7F; f_089EC6C8(c); return; }
    ARG(0) = *W(e + 60);
    c->r[5] = *W(e + 64);
    if (ARG(0) == 0) rt_break(c, 0x089EC628u);
    c->r[3] = ARG(0) - c->r[5];
    c->r[12] = c->r[3] << 7;
    c->r[10] = c->r[12] - c->r[3];
    DIV(c, c->r[10], ARG(0));
    c->r[2] = c->lo;
    *W(e + 56) = c->r[2];
    if ((int32_t)c->r[2] < 0) *W(e + 56) = 0;
    f_089EC648(c);
}
