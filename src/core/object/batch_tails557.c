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
void f_088215C4(Cpu *c); void f_088370D8(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_0886469C(Cpu *c); void f_0886D440(Cpu *c); void f_0886DC78(Cpu *c);
void f_0887E14C(Cpu *c); void f_088823E0(Cpu *c); void f_08882E68(Cpu *c); void f_08883968(Cpu *c);
void f_08883A20(Cpu *c); void f_08883A80(Cpu *c); void f_0890CC04(Cpu *c); void f_08956840(Cpu *c); void f_0892DF2C(Cpu *c);
void f_0892DF48(Cpu *c); void f_0892E028(Cpu *c); void f_0892E034(Cpu *c); void f_0892E1E4(Cpu *c);
void f_0892E254(Cpu *c); void f_0892E260(Cpu *c); void f_0892E358(Cpu *c); void f_0892E3A8(Cpu *c);
void f_0894C6AC(Cpu *c); void f_08993004(Cpu *c); void f_08999310(Cpu *c); void f_089E3868(Cpu *c);
void f_089E8DF0(Cpu *c); void f_089E8FBC(Cpu *c); void f_089E93B4(Cpu *c); void f_089E96EC(Cpu *c);
void f_089EA70C(Cpu *c); void f_089EB208(Cpu *c); void f_089EB214(Cpu *c);

/* x kept in s0 in a fresh 0x20 frame (s0 +16, ra +20). */
static uint32_t frame_x_in(Cpu *c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    return c->r[16];
}
static void frame_x_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void call_x(Cpu *c, uint32_t x, void (*fn)(Cpu *), uint32_t back) { ARG(0) = x; c->r[31] = back; fn(c); }

/* A jump attack's step table: the return points and the pushes of one fighter's routine. */
struct jump_attack {
    uint32_t ra_d440, ra_370d8, ra_act_gnd, ra_act_air;
    uint32_t dxg, dyg, ra_push_g, dxa, dya, ra_push_a;
    void (*after)(Cpu *);
    uint32_t ra_after, ra_run1, ra_run2, ra_land;
    int clear696;
};
/* (x): step 0 starts (step 1, 0x0886D440, 0x088370D8, action 0x2B or 0x2F in the air +73); step 1
 * waits for a +76 hit to step on (+237 -1, +82 0x1E, the 0x088823E0 push by the air state, then
 * `after`), with 0x08861848; step 2 the +82 timer, at 0 the landing (+73) and 0x0886DC78, else
 * 0x08861848. */
static void jump_attack_run(Cpu *c, const struct jump_attack *j) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        *B(x + 7) = 1;
        if (j->clear696) *B(x + 696) = 0;
        call_x(c, x, f_0886D440, j->ra_d440);
        call_x(c, x, f_088370D8, j->ra_370d8);
        if (S8(x + 73) != 0) { c->r[5] = 0x2F; call_x(c, x, f_0886163C, j->ra_act_air); }
        else { c->r[5] = 0x2B; call_x(c, x, f_0886163C, j->ra_act_gnd); }
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 76);
        if (c->r[5] != 0) {
            *B(x + 7) = 2;
            *B(x + 237) = 0xFF;
            *H(x + 82) = 0x1E;
            if (S8(x + 73) != 0) { c->r[5] = j->dxa; c->r[6] = j->dya; call_x(c, x, f_088823E0, j->ra_push_a); }
            else { c->r[5] = j->dxg; c->r[6] = j->dyg; call_x(c, x, f_088823E0, j->ra_push_g); }
            call_x(c, x, j->after, j->ra_after);
        }
        call_x(c, x, f_08861848, j->ra_run1);
    } else if (s == 2) {
        int32_t t = S16(x + 82) - 1;
        c->r[5] = (uint32_t)t << 16;
        *H(x + 82) = (uint16_t)t;
        if ((int16_t)t != 0) call_x(c, x, f_08861848, j->ra_run2);
        else {
            if (S8(x + 73) != 0) {
                *B(x + 4) = 1;
                c->r[5] = 3;
                *B(x + 5) = 0;
                *B(x + 6) = 3;
                *B(x + 7) = 1;
            }
            call_x(c, x, f_0886DC78, j->ra_land);
        }
    }
    frame_x_out(c);
}
SFA_FUNC(0894C570, jump_attack_steps_e) {
    static const struct jump_attack j = {
        0x0894C59Cu, 0x0894C5A4u, 0x0894C5BCu, 0x0894C5CCu,
        8, 0x47, 0x0894C614u, 0xFFFFFFF2u, 0x47, 0x0894C62Cu,
        f_0894C6AC, 0x0894C634u, 0x0894C63Cu, 0x0894C670u, 0x0894C69Cu, 0,
    };
    jump_attack_run(c, &j);
}
SFA_FUNC(0898F518, jump_attack_steps_f) {
    static const struct jump_attack j = {
        0x0898F548u, 0x0898F550u, 0x0898F568u, 0x0898F578u,
        1, 0x49, 0x0898F5C0u, 0xFFFFFFFBu, 0x44, 0x0898F5D8u,
        f_08993004, 0x0898F5E0u, 0x0898F5E8u, 0x0898F61Cu, 0x0898F648u, 1,
    };
    jump_attack_run(c, &j);
}

/* (type, count, indices, vertices): the object begin 0x089E8DF0 on the list context. */
SFA_FUNC(089E7FD0, list_object_begin_call) {
    c->r[3] = 0x08E70000u;
    c->r[9] = *W(0x08E69348u);
    c->r[2] = ARG(0);
    c->r[10] = c->r[5];
    c->r[11] = c->r[6];
    c->r[29] -= 0x10;
    c->r[8] = c->r[7];
    ARG(0) = c->r[9];
    c->r[5] = c->r[2];
    c->r[6] = c->r[10];
    *W(c->r[29]) = c->r[31];
    c->r[7] = c->r[11];
    c->r[31] = 0x089E8004u; f_089E8DF0(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (prim, type, count, n, indices, vertices): the draw 0x089E8FBC on the list context, then
 * 0x089EA70C. */
SFA_FUNC(089E8060, list_draw_array_n_call) {
    c->r[3] = 0x08E70000u;
    c->r[11] = *W(0x08E69348u);
    c->r[12] = c->r[5];
    c->r[13] = c->r[6];
    c->r[14] = c->r[7];
    c->r[15] = c->r[8];
    c->r[2] = ARG(0);
    c->r[29] -= 0x10;
    c->r[10] = c->r[9];
    ARG(0) = c->r[11];
    c->r[5] = c->r[2];
    c->r[6] = c->r[12];
    c->r[7] = c->r[13];
    c->r[8] = c->r[14];
    *W(c->r[29]) = c->r[31];
    c->r[9] = c->r[15];
    c->r[31] = 0x089E80A4u; f_089E8FBC(c);
    c->r[31] = 0x089E80ACu; f_089EA70C(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (psm, sx, sy, width, height, srcw, src, dx, dy, destw, dest): the image copy 0x089E93B4 on the
 * list context, the stack arguments moved down. A 0x20 frame keeping s0..s2. */
SFA_FUNC(089E81FC, list_copy_image_call) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    c->r[3] = 0x08E70000u;
    c->r[12] = *W(0x08E69348u);
    c->r[3] = *W(sp + 32);
    c->r[2] = *W(sp + 36);
    c->r[25] = ARG(0);
    *W(sp + 4) = c->r[3];
    c->r[13] = c->r[5];
    c->r[14] = c->r[6];
    c->r[3] = *W(sp + 40);
    c->r[15] = c->r[7];
    *W(sp + 24) = c->r[18];
    c->r[18] = c->r[10];
    c->r[24] = c->r[11];
    *W(sp + 20) = c->r[17];
    c->r[17] = c->r[9];
    c->r[10] = c->r[17];
    *W(sp + 16) = c->r[16];
    c->r[16] = c->r[8];
    c->r[9] = c->r[16];
    c->r[11] = c->r[18];
    ARG(0) = c->r[12];
    c->r[5] = c->r[25];
    c->r[6] = c->r[13];
    c->r[7] = c->r[14];
    c->r[8] = c->r[15];
    *W(sp + 28) = c->r[31];
    *W(sp) = c->r[24];
    *W(sp + 8) = c->r[2];
    *W(sp + 12) = c->r[3];
    c->r[31] = 0x089E8278u; f_089E93B4(c);
    c->r[31] = *W(c->r[29] + 28);
    c->r[18] = *W(c->r[29] + 24);
    c->r[17] = *W(c->r[29] + 20);
    c->r[16] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (ctx, kind, ...): a sprite draw's state word t8 by kind (3 or 1: t3 << 31, 2: t3 << 28 with
 * t2), then the common draw 0x089E96EC. A 0x20 frame keeping s0..s4. */
SFA_FUNC(089E9694, sprite_draw_by_kind) {
    c->r[29] -= 0x20;
    c->r[25] = c->r[6];
    c->r[6] = 3;
    *W(c->r[29] + 16) = c->r[20];
    c->r[24] = c->r[10];
    c->r[3] = c->r[11] << 24;
    *W(c->r[29] + 12) = c->r[19];
    c->r[19] = c->r[7];
    *W(c->r[29] + 8) = c->r[18];
    c->r[18] = ARG(0);
    ARG(0) = c->r[9];
    *W(c->r[29] + 20) = c->r[31];
    *W(c->r[29] + 4) = c->r[17];
    *W(c->r[29]) = c->r[16];
    c->r[20] = *W(c->r[29] + 32);
    if (c->r[5] == 3) { c->r[24] |= c->r[3]; f_089E96EC(c); return; }
    c->r[6] = 1;
    c->r[3] = c->r[11] << 31;
    if (c->r[5] == 1) { c->r[24] |= c->r[3]; f_089E96EC(c); return; }
    c->r[3] = 2;
    c->r[11] <<= 28;
    if (c->r[5] == 2) { c->r[24] = c->r[10] | c->r[11]; f_089E96EC(c); return; }
    f_089E96EC(c);
}

/* (x): a slide-in by +5: 0 runs 0x08883968, then while the distance of +18 from 640 (by the side
 * +11) is under 161 steps on to 0x08883A20 (4), else 0x08883A80, and 0x088215C4; 1 waits for the
 * round byte 0x092E1228 +151 (then step 2, the byte -1, +11 flipped, 0x08883A20 (6)); 2 waits for
 * +74 to reach 112 (step 3, 0x08883A20 (5)), else 0x08883A80; later steps 0x08882E68. */
SFA_FUNC(088836D4, slide_in_steps) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 5);
    c->r[5] = 1;
    if (s == 0) {
        call_x(c, x, f_08883968, 0x088836F8u);
        c->r[5] = *B(x + 11);
        int32_t p = S16(x + 18);
        int16_t d;
        if (c->r[5] != 0) { c->r[5] = 0x280; d = (int16_t)(0x280 - p); }
        else d = (int16_t)(p - 0x280);
        if (d < 161) {
            c->r[5] = (uint32_t)*B(x + 5) + 1;
            *B(x + 5) = (uint8_t)c->r[5];
            c->r[5] = 4;
            call_x(c, x, f_08883A20, 0x08883748u);
        } else call_x(c, x, f_08883A80, 0x08883758u);
        call_x(c, x, f_088215C4, 0x08883760u);
    } else {
        c->r[5] = 2;
        if (s == 1) {
            const uint32_t round = 0x092E1228u;
            c->r[5] = round;
            c->r[6] = (uint32_t)S8(round + 151);
            if (c->r[6] == 0) call_x(c, x, f_08883A80, 0x0888378Cu);
            else {
                *B(x + 5) = 2;
                *B(round + 151) = 0xFF;
                *B(x + 11) = (uint8_t)(*B(x + 11) ^ 1);
                c->r[5] = 6;
                call_x(c, x, f_08883A20, 0x088837B8u);
            }
        } else if (s == 2) {
            c->r[5] = S8(x + 74) < 112;
            if (c->r[5] != 0) call_x(c, x, f_08883A80, 0x088837E0u);
            else {
                *B(x + 5) = 3;
                c->r[5] = 5;
                call_x(c, x, f_08883A20, 0x088837F8u);
            }
        } else call_x(c, x, f_08882E68, 0x08883808u);
    }
    frame_x_out(c);
}

/* (x): a five-step move by +7: 0 waits for +77 (0x0887E14C, step on); 1 for +75 to go negative
 * (step 2, speeds +96 0xC0000 / +104 -0x10000, action 0x1B); 2 by +77 (2, or +96 negative: step
 * 3 with +104 -0x6000; else `check`); 3 for +96 negative (step 4, else `check`); 4 for +75
 * negative to 0x0886469C. Each waiting step runs 0x08861848. */
static void five_step_run(Cpu *c, uint32_t base, void (*check)(Cpu *)) {
    uint32_t x = frame_x_in(c);
    uint32_t s = *B(x + 7);
    c->r[5] = 1;
    if (s == 0) {
        if (S8(x + 77) != 0) {
            call_x(c, x, f_0887E14C, base + 0x30);
            *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
        }
        call_x(c, x, f_08861848, base + 0x44);
    } else if (s == 1) {
        c->r[5] = (uint32_t)S8(x + 75);
        if ((int32_t)c->r[5] < 0) {
            *B(x + 7) = 2;
            *W(x + 96) = 0xC0000u;
            *W(x + 104) = 0xFFFF0000u;
            c->r[5] = 0x1B;
            call_x(c, x, f_088616EC, base + 0x90);
        } else call_x(c, x, f_08861848, base + 0x68);
    } else if (s == 2) {
        c->r[5] = 2;
        c->r[6] = (uint32_t)S8(x + 77);
        if (c->r[6] != 0) {
            int next = c->r[6] == 2;
            if (!next) {
                c->r[5] = *W(x + 96);
                next = (int32_t)c->r[5] < 0;
                if (!next) call_x(c, x, check, base + 0xDC);
            }
            if (next) {
                c->r[5] = 0xFFFFA000u;
                *B(x + 7) = 3;
                *W(x + 104) = 0xFFFFA000u;
            }
        }
        call_x(c, x, f_08861848, base + 0xE4);
    } else if (s == 3) {
        c->r[5] = *W(x + 96);
        if ((int32_t)c->r[5] < 0) *B(x + 7) = 4;
        else call_x(c, x, check, base + 0x108);
        call_x(c, x, f_08861848, base + 0x11C);
    } else {
        c->r[5] = 4;
        if (s == 4) {
            if (S8(x + 75) < 0) call_x(c, x, f_0886469C, base + 0x150);
            else call_x(c, x, f_08861848, base + 0x140);
        }
    }
    frame_x_out(c);
}

SFA_FUNC(0890B728, five_step_move) { five_step_run(c, 0x0890B728u, f_0890CC04); }
SFA_FUNC(08955364, five_step_move_b) { five_step_run(c, 0x08955364u, f_08956840); }

/* (x): a guard choice by +197. The 0x0892E254 / 0x0892E028 checks (and, with +197 clear,
 * 0x0892DF2C) each run their action when they take it. Then 0x0892E1E4 decides: the switch case
 * (with +197 set when it fails, without when it passes) toggles +197 and starts action +77 + 10
 * (+197 set) or + 13; otherwise +75 negative runs 0x0892E3A8 / 0x0892E358, else +11 takes +697
 * and 0x08861848 runs. */
SFA_FUNC(0892D640, guard_choice_197) {
    c->r[5] = (uint32_t)S8(ARG(0) + 197);
    uint32_t x = frame_x_in(c);
    int set = c->r[5] != 0;
    call_x(c, x, f_0892E254, set ? 0x0892D660u : 0x0892D700u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E260, set ? 0x0892D670u : 0x0892D710u); goto out; }
    call_x(c, x, f_0892E028, set ? 0x0892D680u : 0x0892D720u);
    if (c->r[2] != 0) { call_x(c, x, f_0892E034, set ? 0x0892D690u : 0x0892D730u); goto out; }
    if (!set) {
        call_x(c, x, f_0892DF2C, 0x0892D740u);
        if (c->r[2] != 0) { call_x(c, x, f_0892DF48, 0x0892D750u); goto out; }
    }
    call_x(c, x, f_0892E1E4, set ? 0x0892D6A0u : 0x0892D760u);
    if ((c->r[2] == 0) == set) {
        uint32_t kind = (uint32_t)S8(x + 77) & 0xFF;
        *B(x + 197) = set ? 0 : 1;
        c->r[5] = (kind + (set ? 0xA : 0xD)) & 0xFFFF;
        call_x(c, x, f_0886163C, set ? 0x0892D6F0u : 0x0892D7B4u);
    } else if (S8(x + 75) < 0) {
        call_x(c, x, set ? f_0892E3A8 : f_0892E358, set ? 0x0892D6BCu : 0x0892D77Cu);
    } else {
        c->r[5] = (uint32_t)S8(x + 697);
        *B(x + 11) = (uint8_t)c->r[5];
        call_x(c, x, f_08861848, set ? 0x0892D6D0u : 0x0892D790u);
    }
out:
    frame_x_out(c);
}

SFA_FUNC(08994C70, jump_attack_steps_g) {
    static const struct jump_attack j = {
        0x08994CA0u, 0x08994CA8u, 0x08994CC0u, 0x08994CD0u,
        1, 0x49, 0x08994D18u, 0xFFFFFFFBu, 0x44, 0x08994D30u,
        f_08999310, 0x08994D38u, 0x08994D40u, 0x08994D74u, 0x08994DA0u, 1,
    };
    jump_attack_run(c, &j);
}

/* (o): the memory an object set needs: the 0x8000-aligned sizes (0x089E3868) of the +124 block
 * and a 0x1330 header, plus each of the four optional parts (+1412.., +1428.., +1444.., +1460..)
 * whose two flag words are set, sized by its third word; then one 0x8000 page per 1024 parts
 * counted (the count starts at 3 and adds one per part present). A 0x30 frame keeping s0..s3. */
SFA_FUNC(089E3890, object_set_memory_size) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[19];
    *W(sp + 32) = c->r[31];
    uint32_t o = ARG(0);
    c->r[16] = o;
    c->r[18] = 0x8000;
    ARG(0) = *W(o + 124); c->r[5] = 0x8000; c->r[31] = 0x089E38BCu; f_089E3868(c);
    uint32_t total = c->r[2];
    ARG(0) = 0x1330; c->r[5] = 0x8000; c->r[31] = 0x089E38CCu; f_089E3868(c);
    total += c->r[2];
    uint32_t count = 3;
    static const uint32_t part[4] = { 1412, 1428, 1444, 1460 };
    static const uint32_t ra[4] = { 0x089E38F4u, 0x089E3920u, 0x089E394Cu, 0x089E3978u };
    for (int k = 0; k < 4; k++) {
        if (*W(o + part[k]) == 0 || *W(o + part[k] + 4) == 0) continue;
        ARG(0) = *W(o + part[k] + 8); c->r[5] = 0x8000; c->r[31] = ra[k]; f_089E3868(c);
        total += c->r[2];
        count++;
    }
    c->r[17] = count;
    c->r[19] = total;
    DIVU(c, count, 0x400u);
    c->r[4] = (c->lo + 1) << 15;
    c->r[2] = total + c->r[4];
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[31] = *W(sp + 32);
    c->r[29] += 0x30;
}

/* (ch, a, b): a channel (0..7) of the 0x08E72AE4 table (0x4C each) takes the levels a and b
 * (both under 0x80, each scaled to (v << 12) / 127). A channel neither set up (+0) nor marked
 * (+24 bit 0x400) fails with 0x80440006; bad arguments 0x80440005 / 0x8044000A. With +28 clear
 * the twin entry's tail 0x089EB214 takes them; else the twin (0x08E72D44) is taken (+28 1, +8 a,
 * +12 b, the rest cleared), +24 gains 0x110000, and 0 is returned by 0x089EB208. */
SFA_FUNC(089EB0F8, channel_set_levels) {
    uint32_t ch = ARG(0), a = c->r[5], b = c->r[6];
    c->r[2] = 0x80440000u;
    c->r[8] = ch < 8;
    c->r[3] = a < 0x80;
    c->r[7] = 0x80440005u;
    if (ch >= 8) { c->r[2] = c->r[7]; return; }
    c->r[9] = 0x80440000u;
    c->r[8] = b < 0x80;
    c->r[7] = 0x8044000Au;
    if (a >= 0x80) { c->r[2] = c->r[7]; return; }
    c->r[3] = 0x80440000u;
    c->r[2] = 0x08E72AE4u;
    if (b >= 0x80) { c->r[2] = c->r[7]; return; }
    uint32_t off = ch * 0x4C;
    c->lo = off; c->hi = 0;
    c->r[12] = 0x80440000u;
    c->r[8] = 0x08E72AE4u;
    c->r[11] = off;
    uint32_t entry = 0x08E72AE4u + off;
    c->r[3] = entry;
    c->r[10] = *W(entry);
    c->r[7] = 0x80440006u;
    if (c->r[10] == 0) {
        c->r[14] = *W(entry + 24);
        c->r[13] = c->r[14] & 0x400;
        if (c->r[13] == 0) { c->r[2] = c->r[7]; return; }
    }
    uint32_t a12 = a << 12, b12 = b << 12;
    uint32_t sa = (uint32_t)((int32_t)a12 >> 31), sb = (uint32_t)((int32_t)b12 >> 31);
    const uint32_t magic = 0x81020409u;             /* 1/127 as a high-word multiply */
    uint32_t twin = 0x08E72D44u + off;
    c->r[11] = a12; c->r[10] = b12;
    c->r[5] = sa; c->r[2] = off; c->r[8] = entry;
    c->r[25] = *W(entry + 28);
    c->r[24] = sb; c->r[4] = 0x08E72D44u; c->r[13] = magic;
    c->r[6] = b12; c->r[14] = sa; c->r[15] = sb;
    c->r[7] = twin;
    if (c->r[25] == 0) { f_089EB214(c); return; }
    int64_t m = (int64_t)(int32_t)b12 * (int32_t)magic;
    uint32_t hb = (uint32_t)(m >> 32);
    c->r[10] = *W(entry + 24);
    c->r[4] = 1;
    *W(twin + 28) = 1;
    c->r[5] = hb;
    m = (int64_t)(int32_t)a12 * (int32_t)magic;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[3] = hb + b12;
    c->r[2] = (uint32_t)((int32_t)c->r[3] >> 6);
    c->r[6] = c->r[2] - sb;                         /* b scaled */
    *W(twin + 44) = 0;
    c->r[25] = c->hi;
    c->r[13] = c->r[25] + a12;
    c->r[12] = (uint32_t)((int32_t)c->r[13] >> 6);
    c->r[11] = 0x110000;
    c->r[24] = c->r[12] - sa;                       /* a scaled */
    c->r[9] = c->r[10] | c->r[11];
    *W(twin + 32) = 0;
    *W(twin + 48) = 0;
    *W(twin + 52) = 0;
    *W(entry + 24) = c->r[9];
    *W(twin + 8) = c->r[24];
    *W(twin + 12) = c->r[6];
    *W(twin + 40) = 0;
    f_089EB208(c);
}
