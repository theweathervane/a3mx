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
void f_088054F0(Cpu *c); void f_0880B6CC(Cpu *c); void f_08837690(Cpu *c); void f_08887AFC(Cpu *c);
void f_089E32CC(Cpu *c); void f_089E3E00(Cpu *c); void f_089EA5A8(Cpu *c); void f_089ECB18(Cpu *c);
void f_089EF358(Cpu *c); void f_089F1280(Cpu *c);

void rt_call_indirect(Cpu *c, uint32_t addr);

/* Waits for the 0x089E32CC load to finish (-1 while it runs), the 0x088054F0 (1) frame wait
 * between polls, with s1 the -1 it compares against. */
static void wait_load(Cpu *c, uint32_t ra_wait, uint32_t ra_poll) {
    c->r[17] = 0xFFFFFFFFu;
    do {
        ARG(0) = 1; c->r[31] = ra_wait; f_088054F0(c);
        c->r[31] = ra_poll; f_089E32CC(c);
    } while (c->r[2] == c->r[17]);
}
/* Tail of a load step in its parent's 0x20 frame (s0 the state): with a0 1 the loader
 * 0x089E3E00 runs and is waited for, then +4 the next screen (0x49, or 0x4A with +8 clear),
 * +2 8 and +9 -1. */
SFA_FUNC(08818024, load_then_screen) {
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        c->r[31] = 0x08818038u; f_089E3E00(c);
        wait_load(c, 0x08818044u, 0x0881804Cu);
        ARG(0) = (uint32_t)S8(c->r[16] + 8);
        int none = ARG(0) == 0;
        ARG(0) = 0x4A;
        if (!none) ARG(0) = 0x49;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 8;
        c->r[5] = 0xFFFFFFFFu;
        *B(c->r[16] + 2) = 8;
        *B(c->r[16] + 9) = 0xFF;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
/* Tail of a load step in its parent's 0x20 frame (s0 the scene): with a0 1 the loader runs and
 * is waited for, then 0x09523C69 -1, the scene's +4 3 and 0x09525880 0xF; the screen draws
 * (0x08837690, 0x08887AFC, 0x0880B6CC). */
SFA_FUNC(0888D530, load_then_scene) {
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        c->r[31] = 0x0888D544u; f_089E3E00(c);
        wait_load(c, 0x0888D550u, 0x0888D558u);
        c->r[5] = 0x09523C60u;
        ARG(0) = 0xFFFFFFFFu;
        *B(0x09523C60u + 9) = 0xFF;
        *H(c->r[16] + 4) = 3;
        ARG(0) = 0xF;
        c->r[5] = 0x09520000u;
        *B(0x09525880u) = 0xF;
    }
    c->r[31] = 0x0888D58Cu; f_08837690(c);
    c->r[31] = 0x0888D594u; f_08887AFC(c);
    c->r[31] = 0x0888D59Cu; f_0880B6CC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (value, ring): a 16-entry halfword ring (+8.., +40 the count) takes the value; the ring's
 * callback (+0) hears it, then 0x089EA5A8 goes on with +44. Opens the 0x10 frame (s0, ra) the
 * tail pops. */
SFA_FUNC(089EA550, ring_push_notify) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    uint32_t ring = c->r[5];
    c->r[16] = ring;
    c->r[7] = ARG(0);
    *W(c->r[29] + 4) = c->r[31];
    c->r[9] = c->r[7] & 0xFFFF;
    int32_t n = (int32_t)*W(ring + 40);
    c->r[10] = (uint32_t)n;
    c->r[6] = *W(ring);
    c->r[14] = (uint32_t)(n >> 31);
    c->r[13] = c->r[14] >> 28;
    c->r[12] = (uint32_t)n + c->r[13];
    c->r[11] = (uint32_t)((int32_t)c->r[12] >> 4);
    c->r[5] = c->r[11] << 4;
    ARG(0) = (uint32_t)n - c->r[5];              /* n % 16 */
    c->r[2] = ARG(0) << 1;
    c->r[8] = c->r[2] + ring;
    c->r[7] = (uint32_t)n + 1;
    ARG(0) = c->r[9];
    *H(c->r[8] + 8) = (uint16_t)c->r[9];
    *W(ring + 40) = c->r[7];
    if (c->r[6] != 0) { c->r[31] = 0x089EA5C8u; rt_call_indirect(c, c->r[6]); }
    ARG(0) = *W(c->r[16] + 44);
    f_089EA5A8(c);
}

/* (a, b, c): the sound library's 0x089F1280 after 0x089EF358 (-1, b, c); 0x80450001 before
 * the library starts, else 0. A 0x10 frame keeping s0..s2. */
SFA_FUNC(089EDCDC, sound_guarded_1280) {
    c->r[3] = 0x08AE0000u;
    c->r[8] = *W(0x08AD80D0u);
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    *W(sp) = c->r[16];
    c->r[2] = 0x80450000u;
    c->r[16] = ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    *W(sp + 8) = c->r[18];
    c->r[7] = 0x80450001u;
    c->r[18] = c->r[6];
    *W(sp + 4) = c->r[17];
    c->r[17] = c->r[5];
    *W(sp + 12) = c->r[31];
    if (c->r[8] != ARG(0)) {
        c->r[31] = 0x089EDD1Cu; f_089EF358(c);
        ARG(0) = c->r[16]; c->r[5] = c->r[17]; c->r[6] = c->r[18];
        c->r[31] = 0x089EDD2Cu; f_089F1280(c);
        c->r[7] = 0;
    }
    c->r[31] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[2] = c->r[7];
    c->r[29] += 0x10;
}

/* (slot, mode): a sequence slot's call 0x089ECB18 (mode 0 / 1) for a slot in use (+1 of its
 * 0x68-byte entry at 0x08E74534): 0x80540011 past the slot count 0x08E74508, 0x8054000A for a
 * bad mode, 0x80540012 for an empty slot. */
SFA_FUNC(089F1E24, sequence_slot_call) {
    c->r[3] = 0x08E70000u;
    c->r[7] = *W(0x08E74508u);
    c->r[2] = 0x80540000u;
    c->r[29] -= 0x10;
    c->r[8] = ARG(0) < c->r[7];
    *W(c->r[29]) = c->r[31];
    c->r[7] = 0x80540011u;
    c->r[2] = c->r[5] < 2;
    if (c->r[8] != 0) {
        c->r[8] = 0x80540000u;
        c->r[7] = 0x8054000Au;
        if (c->r[2] != 0) {
            c->r[15] = 0x68;
            int64_t m = (int64_t)(int32_t)ARG(0) * 0x68;
            c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
            c->r[13] = 0x08E70000u;
            c->r[12] = 0x08E74534u;
            c->r[14] = 0x80540000u;
            c->r[11] = c->lo;
            c->r[6] = c->r[11] + c->r[12];
            c->r[10] = (uint32_t)S8(c->r[6] + 1);
            c->r[7] = 0x80540012u;
            if (c->r[10] != 0) {
                c->r[31] = 0x089F1E84u; f_089ECB18(c);
                c->r[7] = c->r[2];
            }
        }
    }
    c->r[31] = *W(c->r[29]);
    c->r[2] = c->r[7];
    c->r[29] += 0x10;
}
