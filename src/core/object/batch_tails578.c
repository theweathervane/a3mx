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
void f_0880448C(Cpu *c); void f_08805AFC(Cpu *c); void f_08805B04(Cpu *c); void f_08806204(Cpu *c);
void f_088C2A14(Cpu *c); void f_088E69CC(Cpu *c); void f_088E7380(Cpu *c); void f_089E9890(Cpu *c);
void f_089EB8B4(Cpu *c); void f_089EDEF8(Cpu *c); void f_089EE3DC(Cpu *c); void f_089EE454(Cpu *c);
void f_089EE4CC(Cpu *c); void f_089EE544(Cpu *c); void f_089EF7D8(Cpu *c); void f_089EF9B8(Cpu *c);
void f_089EFB5C(Cpu *c); void f_089EFCA0(Cpu *c); void f_089F1E24(Cpu *c);

/* A sound library entry: before the library starts (voice state 0x08AD80D0 -1) it fails with
 * 0x80450001; else the worker runs in a 0x10 frame that its tail pops. */
static void sound_guarded(Cpu *c, void (*work)(Cpu *), uint32_t ra, void (*tail)(Cpu *)) {
    c->r[3] = 0x08AE0000u;
    c->r[8] = *W(0x08AD80D0u);
    c->r[29] -= 0x10;
    c->r[2] = 0x80450000u;
    c->r[7] = 0xFFFFFFFFu;
    *W(c->r[29]) = c->r[31];
    c->r[6] = 0x80450001u;
    if (c->r[8] == c->r[7]) {
        c->r[31] = *W(c->r[29]);
        c->r[2] = c->r[6];
        c->r[29] += 0x10;
        return;
    }
    c->r[31] = ra; work(c);
    tail(c);
}
SFA_FUNC(089EDED0, sound_guarded_1e24) { sound_guarded(c, f_089F1E24, 0x089EDEF8u, f_089EDEF8); }
SFA_FUNC(089EE3B4, sound_guarded_f7d8) { sound_guarded(c, f_089EF7D8, 0x089EE3DCu, f_089EE3DC); }
SFA_FUNC(089EE42C, sound_guarded_f9b8) { sound_guarded(c, f_089EF9B8, 0x089EE454u, f_089EE454); }
SFA_FUNC(089EE4A4, sound_guarded_fb5c) { sound_guarded(c, f_089EFB5C, 0x089EE4CCu, f_089EE4CC); }
SFA_FUNC(089EE51C, sound_guarded_fca0) { sound_guarded(c, f_089EFCA0, 0x089EE544u, f_089EE544); }

/* The boot code's thread start, in its 0x10 frame (s0 the count): a negative a0 fails (-9);
 * else s1 takes the count (the compare chain of the original keeps it as it is) and it goes
 * on at 0x0880448C. */
SFA_FUNC(08804460, boot_thread_count) {
    c->r[2] = 0xFFFFFFF7u;
    if ((int32_t)ARG(0) < 0) {
        uint32_t sp = c->r[29];
        c->r[31] = *W(sp + 12);
        c->r[18] = *W(sp + 8);
        c->r[17] = *W(sp + 4);
        c->r[16] = *W(sp);
        c->r[29] += 0x10;
        return;
    }
    int32_t n = (int32_t)c->r[16];
    c->r[6] = 1;
    c->r[17] = 1;
    if (n != 1) {
        c->r[7] = n < 2;
        c->r[8] = 2;
        c->r[17] = n < 2 ? 0 : 2;
        if (n != 0 && n != 2) c->r[17] = (uint32_t)n;
    }
    f_0880448C(c);
}

/* The main loop's first step (0x08E75910 +2 0 runs the boot set-up 0x08806204 first), in the
 * loop's 0x30 frame (s0..s5). */
SFA_FUNC(08805AC0, main_loop_enter) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[17];
    c->r[17] = 0x08E70000u;
    *W(sp + 16) = c->r[16];
    c->r[16] = 0x08E75910u;
    ARG(0) = *H(0x08E75910u + 2);
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[19];
    *W(sp + 32) = c->r[20];
    *W(sp + 36) = c->r[21];
    *W(sp + 40) = c->r[31];
    c->r[5] = 1;
    if (ARG(0) != 0) { f_08805B04(c); return; }
    c->r[31] = 0x08805AFCu; f_08806204(c);
    f_08805AFC(c);
}

/* (x): a 0x100 press on either pad sets +4 to 2, else 0x088C2A14 runs. */
SFA_FUNC(088C1E14, press_or_run_2a14) {
    c->r[29] -= 0x20;
    const uint32_t pads = 0x08E75BA0u;
    c->r[6] = *W(pads + 12);
    c->r[5] = (c->r[6] | *W(pads + 56)) & 0x100;
    *W(c->r[29] + 16) = c->r[31];
    uint32_t press = c->r[5];
    c->r[5] = 2;
    if (press != 0) *B(ARG(0) + 4) = 2;
    else { c->r[31] = 0x088C1E54u; f_088C2A14(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): the ending's scene by +43: 4 and 5 run 0x088E69CC, the rest 0x088E7380. */
SFA_FUNC(088E5B30, ending_scene_pick) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 43);
    c->r[6] = 5;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 4 || c->r[5] == 5) { c->r[31] = 0x088E5B58u; f_088E69CC(c); }
    else { c->r[31] = 0x088E5B6Cu; f_088E7380(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a, b): the list context's +84 / +88 set, then 0x089E9890 (ctx, a, b, +92). */
SFA_FUNC(089E83C4, list_set_84_88_call) {
    c->r[29] -= 0x10;
    c->r[6] = 0x08E70000u;
    uint32_t ctx = *W(0x08E69348u);
    c->r[7] = ctx;
    *W(c->r[29]) = c->r[31];
    c->r[2] = ARG(0);
    c->r[3] = c->r[5];
    ARG(0) = ctx;
    *W(ctx + 84) = c->r[2];
    c->r[5] = c->r[2];
    c->r[6] = c->r[3];
    *W(ctx + 88) = c->r[3];
    c->r[7] = *W(ctx + 92);
    c->r[31] = 0x089E83F8u; f_089E9890(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (n): a channel call 0x089EB8B4 for n in 8..0x77 once the library is up (0x08E71C5C 1):
 * 0x80440003 before, 0x80440012 for a bad n. */
SFA_FUNC(089EB590, channel_call_checked) {
    c->r[6] = 0x08E70000u;
    c->r[3] = *W(0x08E71C5Cu);
    c->r[2] = 0x80440000u;
    c->r[29] -= 0x10;
    c->r[5] = ARG(0) - 8;
    c->r[7] = 1;
    c->r[6] = 0x80440003u;
    *W(c->r[29]) = c->r[31];
    c->r[2] = c->r[5] < 0x70;
    if (c->r[3] == c->r[7]) {
        c->r[8] = 0x80440000u;
        c->r[6] = 0x80440012u;
        if (c->r[2] != 0) {
            c->r[31] = 0x089EB5CCu; f_089EB8B4(c);
            c->r[6] = c->r[2];
        }
    }
    c->r[31] = *W(c->r[29]);
    c->r[2] = c->r[6];
    c->r[29] += 0x10;
}
