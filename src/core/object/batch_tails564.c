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
void f_0880A6CC(Cpu *c); void f_0880A7B0(Cpu *c); void f_088354A8(Cpu *c); void f_0883550C(Cpu *c);
void f_08835BA0(Cpu *c); void f_08835E3C(Cpu *c); void f_088370D8(Cpu *c); void f_088616EC(Cpu *c);
void f_08861848(Cpu *c); void f_08867708(Cpu *c); void f_08868488(Cpu *c); void f_08868640(Cpu *c);
void f_08869008(Cpu *c); void f_088699FC(Cpu *c); void f_0886A1E4(Cpu *c); void f_0886A264(Cpu *c);
void f_0886A2D8(Cpu *c); void f_0886D468(Cpu *c); void f_0886E294(Cpu *c); void f_0887C4CC(Cpu *c);
void f_0887D144(Cpu *c); void f_0887FD2C(Cpu *c); void f_088B9F50(Cpu *c); void f_0894ADBC(Cpu *c);
void f_0894CBCC(Cpu *c); void f_0894F5D4(Cpu *c); void f_0894F644(Cpu *c); void f_0894F6C4(Cpu *c);
void f_0894F78C(Cpu *c); void f_0894F80C(Cpu *c); void f_0894F8BC(Cpu *c); void f_0894F978(Cpu *c);
void f_0894F9F8(Cpu *c); void f_0894FA84(Cpu *c); void f_0894FB04(Cpu *c); void f_0894FBB0(Cpu *c);
void f_0894FD28(Cpu *c); void f_089AA83C(Cpu *c); void f_089AA8F0(Cpu *c); void f_089AA968(Cpu *c);
void f_089AAA18(Cpu *c); void f_089AAABC(Cpu *c); void f_089AAB48(Cpu *c); void f_089AABFC(Cpu *c);
void f_089AACB0(Cpu *c); void f_089AAD88(Cpu *c); void f_089AADF8(Cpu *c); void f_089AAE8C(Cpu *c);
void f_089AAFCC(Cpu *c); void f_089AB068(Cpu *c); void f_089AB108(Cpu *c); void f_089AB1FC(Cpu *c);
void f_089AB254(Cpu *c);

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

/* A fighter's special-input checks: each check (x, x + slot, code) that holds runs its move
 * (x); a move that starts (non-zero) ends the chain. Before the table comes 0x0886A1E4 with
 * its move, after it the plain checks 0x0886A264 and 0x0886A2D8 with theirs. */
struct special { void (*check)(Cpu *); uint32_t slot, code, ra_check; void (*move)(Cpu *); uint32_t ra_move; };
struct special_set {
    void (*first)(Cpu *); uint32_t ra_a1e4, ra_first;
    const struct special *t; int n;
    void (*after264)(Cpu *); uint32_t ra_a264, ra_after264;
    void (*after2d8)(Cpu *); uint32_t ra_a2d8, ra_after2d8;
};
static void special_chain_run(Cpu *c, const struct special_set *k) {
    uint32_t x = frame_x_in(c);
    const struct special *t = k->t;
    call_x(c, x, f_0886A1E4, k->ra_a1e4);
    c->r[5] = x + t[0].slot;
    if (c->r[2] != 0) {
        call_x(c, x, k->first, k->ra_first);
        if (c->r[2] != 0) goto out;
        c->r[5] = x + t[0].slot;
    }
    for (int i = 0; i < k->n; i++) {
        int more = i + 1 < k->n;
        c->r[6] = t[i].code;
        call_x(c, x, t[i].check, t[i].ra_check);
        if (more) c->r[5] = x + t[i + 1].slot;
        if (c->r[2] != 0) {
            call_x(c, x, t[i].move, t[i].ra_move);
            if (c->r[2] != 0) goto out;
            if (more) c->r[5] = x + t[i + 1].slot;
        }
    }
    call_x(c, x, f_0886A264, k->ra_a264);
    if (c->r[2] != 0) {
        call_x(c, x, k->after264, k->ra_after264);
        if (c->r[2] != 0) goto out;
    }
    call_x(c, x, f_0886A2D8, k->ra_a2d8);
    if (c->r[2] != 0) call_x(c, x, k->after2d8, k->ra_after2d8);
out:
    frame_x_out(c);
}
SFA_FUNC(0894F3F8, special_checks_f) {
    static const struct special t[] = {
        { f_08867708, 0x390, 0x1C, 0x0894F434u, f_0894FA84, 0x0894F444u },
        { f_08869008, 0x388, 0x35, 0x0894F45Cu, f_0894F9F8, 0x0894F46Cu },
        { f_08869008, 0x380, 0x32, 0x0894F484u, f_0894F978, 0x0894F494u },
        { f_08869008, 0x360, 0x2C, 0x0894F4ACu, f_0894F78C, 0x0894F4BCu },
        { f_08869008, 0x378, 0x2D, 0x0894F4D4u, f_0894F6C4, 0x0894F4E4u },
        { f_08869008, 0x368, 0x2B, 0x0894F4FCu, f_0894F8BC, 0x0894F50Cu },
        { f_08867708, 0x358, 0x0D, 0x0894F524u, f_0894F80C, 0x0894F534u },
        { f_08867708, 0x370, 0x14, 0x0894F54Cu, f_0894F644, 0x0894F55Cu },
        { f_088699FC, 0x350, 0x3F, 0x0894F574u, f_0894F5D4, 0x0894F584u },
    };
    static const struct special_set k = {
        f_0894FD28, 0x0894F40Cu, 0x0894F41Cu, t, 9,
        f_0894FBB0, 0x0894F594u, 0x0894F5A4u, f_0894FB04, 0x0894F5B4u, 0x0894F5C4u,
    };
    special_chain_run(c, &k);
}
SFA_FUNC(089AA5C0, special_checks_g) {
    static const struct special t[] = {
        { f_08868488, 0x398, 0x21, 0x089AA5FCu, f_089AAABC, 0x089AA60Cu },
        { f_08867708, 0x388, 0x1C, 0x089AA624u, f_089AABFC, 0x089AA634u },
        { f_08867708, 0x368, 0x1E, 0x089AA64Cu, f_089AAFCC, 0x089AA65Cu },
        { f_08867708, 0x370, 0x17, 0x089AA674u, f_089AADF8, 0x089AA684u },
        { f_08867708, 0x378, 0x15, 0x089AA69Cu, f_089AAD88, 0x089AA6ACu },
        { f_08867708, 0x380, 0x16, 0x089AA6C4u, f_089AACB0, 0x089AA6D4u },
        { f_08867708, 0x358, 0x05, 0x089AA6ECu, f_089AB254, 0x089AA6FCu },
        { f_08867708, 0x3A8, 0x0F, 0x089AA714u, f_089AA8F0, 0x089AA724u },
        { f_08867708, 0x390, 0x13, 0x089AA73Cu, f_089AAB48, 0x089AA74Cu },
        { f_08867708, 0x350, 0x01, 0x089AA764u, f_089AB108, 0x089AA774u },
        { f_08867708, 0x360, 0x04, 0x089AA78Cu, f_089AB068, 0x089AA79Cu },
        { f_08867708, 0x3A0, 0x03, 0x089AA7B4u, f_089AA968, 0x089AA7C4u },
        { f_08868640, 0x3B0, 0x22, 0x089AA7DCu, f_089AB1FC, 0x089AA7ECu },
    };
    static const struct special_set k = {
        f_089AA83C, 0x089AA5D4u, 0x089AA5E4u, t, 13,
        f_089AAE8C, 0x089AA7FCu, 0x089AA80Cu, f_089AAA18, 0x089AA81Cu, 0x089AA82Cu,
    };
    special_chain_run(c, &k);
}

/* (x): a throw's follow-up by +7 (s1 the partner +92): 0 starts it (0x0886D468, 0x088370D8,
 * 0x0887D144, action 0x49 + strength +194); 1 waits for the +77 bit 1 (step 2, +123 / +199 0,
 * +237 1 or -1 by +81); 2 on the bit 1 picks the hit sound +573 (0x08A79108 table by
 * 0x0886E294 or +194; +237 / +594 0) and on the bit 2 drops the 0x4F effect (-6) by 0x0887FD2C;
 * 3 hands the +594 hits to the four side blocks (0x0894ADBC each) and, once +75 goes negative,
 * marks the partner's +543 5 and ends by 0x0894CBCC. A 0x20 frame keeping s0..s2. */
SFA_FUNC(0894ABA0, throw_follow_up) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    uint32_t x = ARG(0);
    c->r[16] = x;
    uint32_t s = *B(x + 7);
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[31];
    c->r[17] = *W(x + 92);
    if (s == 0) {
        *B(x + 7) = 1;
        call_x(c, x, f_0886D468, 0x0894ABD4u);
        call_x(c, x, f_088370D8, 0x0894ABDCu);
        call_x(c, x, f_0887D144, 0x0894ABE4u);
        c->r[5] = ((uint32_t)S8(x + 194) + 0x49) & 0xFFFF;
        call_x(c, x, f_088616EC, 0x0894ABF8u);
        goto out;
    }
    c->r[18] = 1;
    c->r[5] = 2;
    if (s == 1) {
        call_x(c, x, f_08861848, 0x0894AC14u);
        if (S8(x + 77) & 1) {
            *B(x + 123) = 0;
            *B(x + 7) = (uint8_t)(*B(x + 7) + 1);
            ARG(0) = (uint32_t)S8(x + 81);
            *B(x + 199) = 0;
            if (ARG(0) != 0) *B(x + 237) = 1;
            else { ARG(0) = 0xFFFFFFFFu; *B(x + 237) = 0xFF; }
        }
        goto out;
    }
    c->r[5] = 3;
    if (s == 2) {
        call_x(c, x, f_08861848, 0x0894AC64u);
        c->r[5] = (uint32_t)S8(x + 77);
        if (!(c->r[5] & 1)) {
            c->r[5] = (uint32_t)*B(x + 7) + 1;
            *B(x + 7) = (uint8_t)c->r[5];
            call_x(c, x, f_0886E294, 0x0894AC88u);
            c->r[6] = (uint32_t)S8(x + 81);
            uint32_t pick = c->r[6] == 0 ? (uint32_t)S8(x + 194) : c->r[2];
            c->r[5] = (uint32_t)S8(x + 77);
            c->r[6] = 0x08A79108u;
            ARG(0) = (uint32_t)S8(pick + 0x08A79108u);
            *B(x + 237) = 0;
            *B(x + 573) = (uint8_t)ARG(0);
            *B(x + 594) = 0;
        }
        ARG(0) = c->r[5] & 0xFD;
        if (c->r[5] & 2) {
            *B(x + 77) = (uint8_t)ARG(0);
            c->r[5] = 0xFFFFFFFAu; c->r[6] = 0x4F;
            call_x(c, x, f_0887FD2C, 0x0894ACD8u);
        }
        goto out;
    }
    if (s == 3) {
        if (S8(x + 77) == 0) *B(x + 123) = 0;
        if (S8(x + 123) != 0) {
            static const uint32_t side[4] = { 0x092E3EA0u, 0x092E4338u, 0x092E47D0u, 0x092E4C68u };
            static const uint32_t ra[4] = { 0x0894AD20u, 0x0894AD40u, 0x0894AD60u, 0x0894AD7Cu };
            *B(x + 123) = 0;
            for (int k = 0; k < 4; k++) {
                uint32_t bit = (uint32_t)S8(x + 594) & (1u << k);
                c->r[5] = k == 3 ? 0x092E0000u : bit;
                if (bit != 0) { c->r[5] = side[k]; call_x(c, x, f_0894ADBC, ra[k]); }
            }
        }
        ARG(0) = 5;
        if (S8(x + 75) >= 0) call_x(c, x, f_08861848, 0x0894ADA4u);
        else {
            *B(c->r[17] + 543) = 5;
            call_x(c, x, f_0894CBCC, 0x0894AD94u);
        }
    }
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}

/* (round, list, menu): a round menu's step. With the 0x08E75910 +33 bit 0x40 the help text is
 * drawn (0x0880A6CC / 0x0880A7B0). Mode 13 (+114) runs 0x08835E3C and, when the cursor
 * (+5) moved from +6, plays the move (+4 0, 0x088B9F50 (1)) and, unless 0x08835BA0 (1) holds,
 * opens the page (+1 2, 0x088354A8); any player's 0x100 press steps +1 on. Else the first of
 * the round's +89 players (bits 0..2) works the menu with its 0x08E75BA0 pad block (44 bytes,
 * copied to the stack for 0x0883550C, the choice going to +4), and its 0x100 press confirms
 * (sound 0x2F, +1 on). A 0x60 frame keeping s0..s3. */
SFA_FUNC(088352C0, round_menu_step) {
    c->r[29] -= 0x60;
    uint32_t sp = c->r[29];
    c->r[7] = *B(0x08E75910u + 33);
    *W(sp + 80) = c->r[17];
    *W(sp + 84) = c->r[18];
    uint32_t round = ARG(0), list = c->r[5], menu = c->r[6];
    c->r[17] = round;
    const uint32_t pads = 0x08E75BA0u;
    *W(sp + 88) = c->r[19];
    ARG(0) = c->r[7] & 0x40;
    c->r[19] = list;
    c->r[18] = pads;
    *W(sp + 76) = c->r[16];
    *W(sp + 92) = c->r[31];
    c->r[16] = menu;
    if (ARG(0) != 0) {
        ARG(0) = 0x089FE38Cu; c->r[5] = 1; c->r[6] = 0x68; c->r[7] = 0xCA; c->r[8] = 0xB;
        c->r[31] = 0x0883531Cu; f_0880A6CC(c);
        ARG(0) = 0; c->r[5] = 0x98; c->r[6] = 0xCA;
        c->r[31] = 0x0883532Cu; f_0880A7B0(c);
    }
    ARG(0) = (uint32_t)S8(round + 114);
    c->r[5] = 0xD;
    if (ARG(0) == 0xD) {
        c->r[31] = 0x08835344u; f_08835E3C(c);
        ARG(0) = *B(menu + 6);
        c->r[5] = *B(menu + 5);
        if (ARG(0) != c->r[5]) {
            *B(menu + 4) = 0;
            ARG(0) = 1; c->r[31] = 0x08835360u; f_088B9F50(c);
            ARG(0) = 1; c->r[31] = 0x08835368u; f_08835BA0(c);
            ARG(0) = 2;
            if (c->r[2] == 0) {
                *B(menu + 1) = 2;
                ARG(0) = round; c->r[5] = list; c->r[6] = menu;
                c->r[31] = 0x08835384u; f_088354A8(c);
            }
        }
        ARG(0) = *B(menu + 5);
        *B(menu + 6) = (uint8_t)ARG(0);
        c->r[5] = *W(pads + 56);
        c->r[6] = *W(pads + 100);
        ARG(0) = (*W(pads + 12) | c->r[5] | c->r[6]) & 0x100;
        if (ARG(0) != 0) *B(menu + 1) = (uint8_t)(*B(menu + 1) + 1);
        goto out;
    }
    uint32_t who = (uint32_t)S8(round + 89);
    c->r[17] = who;
    uint32_t i = 0;
    c->r[5] = *B(menu + 4);
    while (i < 3 && !(who & (1u << i))) i++;
    c->r[7] = i < 3 ? who & (1u << i) : 0;
    uint32_t e = pads + 44 * i;
    for (int k = 0; k < 11; k++) *W(sp + 32 + 4 * k) = *W(e + 4 * k);
    c->r[7] = *W(e + 28);
    c->r[8] = *W(e + 32);
    ARG(0) = sp + 32; c->r[6] = 0;
    c->r[31] = 0x08835460u; f_0883550C(c);
    ARG(0) = *W(c->r[29] + 44) & 0x100;
    *B(menu + 4) = (uint8_t)c->r[2];
    if (ARG(0) != 0) {
        ARG(0) = 6; c->r[5] = 0x2F; c->r[6] = 0xC0;
        c->r[31] = 0x08835480u; f_0887C4CC(c);
        ARG(0) = (uint32_t)*B(menu + 1) + 1;
        *B(menu + 1) = (uint8_t)ARG(0);
    }
out:
    c->r[16] = *W(sp + 76);
    c->r[17] = *W(sp + 80);
    c->r[18] = *W(sp + 84);
    c->r[19] = *W(sp + 88);
    c->r[31] = *W(sp + 92);
    c->r[29] += 0x60;
}
