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
void f_088054F0(Cpu *c); void f_0880A6CC(Cpu *c); void f_0880ABD4(Cpu *c); void f_0880B6CC(Cpu *c);
void f_08813770(Cpu *c); void f_08814384(Cpu *c); void f_08819144(Cpu *c); void f_08821368(Cpu *c);
void f_088215C4(Cpu *c); void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c); void f_08821F9C(Cpu *c);
void f_088325DC(Cpu *c); void f_08837098(Cpu *c); void f_088370D8(Cpu *c); void f_08837690(Cpu *c);
void f_0883D4D4(Cpu *c); void f_0886163C(Cpu *c); void f_088616EC(Cpu *c); void f_08861848(Cpu *c);
void f_08861A38(Cpu *c); void f_08861BE8(Cpu *c); void f_08862004(Cpu *c); void f_0886469C(Cpu *c);
void f_08864740(Cpu *c); void f_0886B880(Cpu *c); void f_0886B954(Cpu *c); void f_0886CA2C(Cpu *c);
void f_0886D440(Cpu *c); void f_0886DDCC(Cpu *c); void f_0886DEC8(Cpu *c); void f_08874798(Cpu *c);
void f_08877F44(Cpu *c); void f_0887A10C(Cpu *c); void f_0887BB9C(Cpu *c); void f_0887C408(Cpu *c);
void f_0887C614(Cpu *c); void f_0887CDD0(Cpu *c); void f_088823E0(Cpu *c); void f_08883818(Cpu *c);
void f_08886E18(Cpu *c); void f_08887AFC(Cpu *c); void f_088D2B5C(Cpu *c); void f_088D5E44(Cpu *c);
void f_088DC48C(Cpu *c); void f_088DD3DC(Cpu *c); void f_088DD418(Cpu *c); void f_088E0EF4(Cpu *c);
void f_088E2304(Cpu *c); void f_088E36EC(Cpu *c); void f_088F8D84(Cpu *c); void f_088FFBDC(Cpu *c);
void f_08908B44(Cpu *c); void f_08912BD0(Cpu *c); void f_08917934(Cpu *c); void f_0891DDF0(Cpu *c);
void f_0891EC9C(Cpu *c); void f_0892CB00(Cpu *c); void f_0892DFA8(Cpu *c); void f_08932B24(Cpu *c);
void f_08938E78(Cpu *c); void f_0894067C(Cpu *c); void f_08948690(Cpu *c); void f_0895A43C(Cpu *c);
void f_0895FBF8(Cpu *c); void f_08963F34(Cpu *c); void f_0896423C(Cpu *c); void f_0896F18C(Cpu *c);
void f_0897E438(Cpu *c); void f_0897E4A4(Cpu *c); void f_0897F594(Cpu *c); void f_0897F9D0(Cpu *c);
void f_0898D634(Cpu *c); void f_08990690(Cpu *c); void f_0899102C(Cpu *c); void f_08992668(Cpu *c);
void f_08997584(Cpu *c); void f_089989B8(Cpu *c); void f_0899C8F4(Cpu *c); void f_0899FF14(Cpu *c);
void f_089A105C(Cpu *c); void f_089A1FD4(Cpu *c); void f_089A9574(Cpu *c); void f_089A95DC(Cpu *c);
void f_089A99E0(Cpu *c); void f_089ABE3C(Cpu *c); void f_089ABE88(Cpu *c); void f_089AC1FC(Cpu *c);
void f_089B2784(Cpu *c); void f_089D89A4(Cpu *c); void f_089D8EEC(Cpu *c); void f_089D903C(Cpu *c);
void f_089D9864(Cpu *c); void f_089DB9D8(Cpu *c); void f_089DC488(Cpu *c); void f_089DD3E0(Cpu *c);
void f_089DD448(Cpu *c); void f_089E0324(Cpu *c); void hle_sceKernelSignalSema(Cpu *c);
/* check (obj) negative runs neg; otherwise once the owner is gone state 3 (+7) and move 0x21, else
 * 0x08861848. */
static void sign_gone_move21(Cpu *c, void (*check)(Cpu *), uint32_t b0, void (*neg)(Cpu *), uint32_t b1,
                             uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    if ((int32_t)c->r[2] < 0) { ARG(0) = c->r[16]; c->r[31] = b1; neg(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int live = (int32_t)ARG(0) >= 0;
        ARG(0) = 3;
        if (!live) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            ARG(0) = c->r[16];
            c->r[5] = 0x21; c->r[31] = b2; f_0886163C(c);
        } else { ARG(0) = c->r[16]; c->r[31] = b3; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}


/* (fighter): the state (+7) on, +1 set, 0x08883818 (fighter, 0), voice 0x2A (+656), y 224 below the
 * floor and move 0x22. */
SFA_FUNC(0885FAE0, step7_drop_move22) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 0; c->r[31] = 0x0885FB10u; f_08883818(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = 0x2A;
    *B(c->r[16] + 656) = (uint8_t)c->r[5];
    ARG(0) += 0xE0;
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x22; c->r[31] = 0x0885FB30u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +1 set, +82 60, 0x08883818 for the partner (+92, 5) and the
 * fighter (6), then move 0. */
SFA_FUNC(08860990, step7_pair_5_6) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 1) = (uint8_t)c->r[5];
    ARG(0) = 0x3C;
    c->r[5] = *W(c->r[16] + 92);
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 5; c->r[31] = 0x088609CCu; f_08883818(c);
    ARG(0) = c->r[16];
    c->r[5] = 6; c->r[31] = 0x088609D8u; f_08883818(c);
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x088609E4u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0 unless its data (+296)'s +1 is set; then 1 when 0x08874798 matches either list
 * (0x09510F28 or 0x09512008), else 0. */
SFA_FUNC(08874894, in_either_list) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 296);
    c->r[5] = *B(c->r[5] + 1);
    c->r[2] = 0;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 0x09510000u;
        c->r[5] = 0x09510F28u;
        ARG(0) = c->r[16]; c->r[31] = 0x088748C8u; f_08874798(c);
        int hit = c->r[2] != 0;
        ARG(0) = 0x09510000u;
        if (!hit) {
            c->r[5] = 0x09512008u;
            ARG(0) = c->r[16]; c->r[31] = 0x088748E0u; f_08874798(c);
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, a0 the count, s0 the menu): with fewer than 2 and 0x088E36EC set, the page (+4) on by 2
 * with +6 / +8 cleared, and 0x088E2304 in the confirm form; then the shared passes, the end of frame
 * and 0x08819144; s0 and ra restored from the 0x10 frame. */
SFA_FUNC(088A0D7C, menu_page_tail) {
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) != 0) {
        c->r[31] = 0x088A0DB8u; f_088E36EC(c);
        if (c->r[2] != 0) {
            ARG(0) = *H(c->r[16] + 4);
            *H(c->r[16] + 8) = 0;
            ARG(0) += 2;
            *H(c->r[16] + 4) = (uint16_t)ARG(0);
            *H(c->r[16] + 6) = 0;
            c->r[31] = 0x088A0DD8u; f_088D5E44(c);
            if (c->r[2] != 0) { c->r[31] = 0x088A0DE8u; f_088E2304(c); }
        }
    }
    c->r[31] = 0x088A0DF0u; f_08837690(c);
    c->r[31] = 0x088A0DF8u; f_08887AFC(c);
    c->r[31] = 0x088A0E00u; f_0880B6CC(c);
    c->r[31] = 0x088A0E08u; f_08819144(c);
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (): a screen's endless frame loop: its page handler (0x08E75912 into 0x08A3B100), the shared
 * passes, the end of frame, 0x08819144, 0x088D2B5C and the wait for the next frame (0x088054F0
 * (1)). It never returns. */
SFA_FUNC(088BEF70, screen_loop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 0x08E70000u;
    for (;;) {
        ARG(0) += 0x5910;
        ARG(0) += 2;
        ARG(0) = (uint32_t)S8(ARG(0));
        c->r[5] = 0x08A3B100u;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        ARG(0) = *W(ARG(0));
        c->r[31] = 0x088BEFA4u; rt_call_indirect(c, ARG(0));
        c->r[31] = 0x088BEFACu; f_08886E18(c);
        c->r[31] = 0x088BEFB4u; f_08887AFC(c);
        c->r[31] = 0x088BEFBCu; f_08837690(c);
        c->r[31] = 0x088BEFC4u; f_0880B6CC(c);
        c->r[31] = 0x088BEFCCu; f_08819144(c);
        c->r[31] = 0x088BEFD4u; f_088D2B5C(c);
        ARG(0) = 1; c->r[31] = 0x088BEFDCu; f_088054F0(c);
        ARG(0) = 0x08E70000u;
    }
}

/* (): unless 0x08E75910's +93 is set, its 27 bytes from +2 cleared and back to the mode menu. */
SFA_FUNC(088BF254, clear_and_to_menu) {
    c->r[29] -= 0x20;
    c->r[5] = 0x08E75910u;
    ARG(0) = (uint32_t)S8(c->r[5] + 93);
    *W(c->r[29] + 16) = c->r[31];
    int busy = ARG(0) != 0;
    ARG(0) = c->r[5] + 2;
    if (!busy) {
        c->r[6] = 0;
        do {
            c->r[6] = (c->r[6] + 1) << 24;
            *B(ARG(0)) = 0;
            c->r[6] = (uint32_t)((int32_t)c->r[6] >> 24);
            c->r[7] = c->r[6] < 0x1Bu;
            ARG(0) += 1;
        } while (c->r[7] != 0);
        ARG(0) = 0x092E0000u;
        c->r[6] = 0x092E1228u;
        ARG(0) = c->r[5];
        c->r[5] = c->r[6];
        c->r[31] = 0x088BF2A4u; f_088325DC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (list head, s0 the entry, s2 the link): the list walked from a0 for the entry; when found
 * 0x088DC48C (link, entry, previous) unlinks it; then the link's semaphore (+8) signalled; s0..s2
 * and ra restored from the 0x20 frame. */
SFA_FUNC(088DC84C, link_unlink_signal) {
    c->r[17] = ARG(0);
    for (;;) {
        ARG(0) = *W(c->r[17]);
        if (ARG(0) == 0) { ARG(0) = *W(c->r[18] + 8); break; }
        if (ARG(0) != c->r[16]) { c->r[17] = ARG(0); continue; }
        ARG(0) = c->r[18]; c->r[5] = c->r[16]; c->r[6] = c->r[17];
        c->r[31] = 0x088DC844u; f_088DC48C(c);
        ARG(0) = *W(c->r[18] + 8);
        break;
    }
    if (ARG(0) != 0) { c->r[5] = 1; c->r[31] = 0x088DC870u; hle_sceKernelSignalSema(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (): the sum of 0x088E0EF4 over every entry's +228 (0x088DD3DC / 0x088DD418 walk), counting only
 * positive results. */
SFA_FUNC(088E100C, sum_entries) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[16];
    *W(c->r[29] + 24) = c->r[17];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = 0;
    c->r[31] = 0x088E1024u; f_088DD3DC(c);
    *W(c->r[29] + 16) = c->r[2];
    c->r[16] = c->r[29] + 0x10;
    for (;;) {
        ARG(0) = c->r[16]; c->r[31] = 0x088E1034u; f_088DD418(c);
        ARG(0) = c->r[2];
        c->r[5] = ARG(0) + 0xAC;
        if (ARG(0) == 0) break;
        ARG(0) = *W(ARG(0) + 228);
        c->r[31] = 0x088E1048u; f_088E0EF4(c);
        ARG(0) = c->r[2];
        if ((int32_t)ARG(0) > 0) c->r[17] = ARG(0) + c->r[17];
    }
    c->r[2] = c->r[17];
    c->r[16] = *W(c->r[29] + 20);
    c->r[17] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (obj): 0x088F8D84 on 0x08862004; else once the owner is gone state 3 (+7), +235 cleared and move
 * 0x21, or 0x08861848. */
SFA_FUNC(088F8D18, land_or_gone_move21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088F8D2Cu; f_08862004(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088F8D74u; f_088F8D84(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int live = (int32_t)ARG(0) >= 0;
        ARG(0) = 3;
        if (!live) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 235) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x21; c->r[31] = 0x088F8D54u; f_0886163C(c);
        } else { ARG(0) = c->r[16]; c->r[31] = 0x088F8D64u; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x088FFBDC at +192 2, else its state handler (+7, table at 0x08A4BB98) and
 * 0x0886DDCC. */
SFA_FUNC(088FF6A0, by_192_or_table_bb98) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) { ARG(0) = c->r[16]; c->r[31] = 0x088FF6C4u; f_088FFBDC(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x08A4BB98u;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        c->r[31] = 0x088FF6ECu; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x088FF6F4u; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08908B44 and the countdown (+82); at 0 the state (+7) on and move 0x19 (0x088616EC),
 * else 0x08861848. */
SFA_FUNC(08907820, countdown_move19) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08907834u; f_08908B44(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
    c->r[5] = ARG(0) << 16;
    *H(c->r[16] + 82) = (uint16_t)ARG(0);
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x19; c->r[31] = 0x08907874u; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x08907858u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08912BD0 while the owner's (+92) +698 is clear; else 0x0886B880, then 0x08912BD0
 * when 0x0886B954 is set, 0x08861848 when not. */
SFA_FUNC(08912B60, by_owner_698) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S8(c->r[5] + 698);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08912B88u; f_08912BD0(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = 0x08912B98u; f_0886B880(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08912BA0u; f_0886B954(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08912BB0u; f_08912BD0(c); }
        else { ARG(0) = c->r[16]; c->r[31] = 0x08912BC0u; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0899FF14; at or below the floor (+132 >= +22) the state (+7) on and move 0x40
 * (0x088616EC), else 0x08861848. */
SFA_FUNC(089A15BC, land_move40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A15D0u; f_0899FF14(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (ARG(0) == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) = c->r[16];
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        c->r[5] = 0x40; c->r[31] = 0x089A15FCu; f_088616EC(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089A160Cu; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): by the owner's (+92) character (+338): 0x11 / 0x13 run 0x089A95DC (obj, owner), 0x17 runs
 * 0x089A99E0, others 0x089A9574. */
SFA_FUNC(089A950C, by_owner_character) {
    c->r[29] -= 0x20;
    c->r[6] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(c->r[6] + 338);
    c->r[7] = 0x11;
    *W(c->r[29] + 16) = c->r[31];
    int k11 = c->r[5] == c->r[7];
    c->r[7] = 0x13;
    int k13 = 0;
    if (!k11) { k13 = c->r[5] == c->r[7]; c->r[7] = 0x17; }
    if (k11 || k13) { c->r[5] = c->r[6]; c->r[31] = 0x089A9538u; f_089A95DC(c); }
    else if (c->r[5] == c->r[7]) { c->r[5] = c->r[6]; c->r[31] = 0x089A9554u; f_089A99E0(c); }
    else { c->r[31] = 0x089A9568u; f_089A9574(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): with 0x089ABE88 negative it lands: y at the floor, +73 cleared, +20 cleared, 0x0887C614
 * and 0x0886469C; else 0x08861848. */
SFA_FUNC(089ABBB4, land_and_free) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089ABBC8u; f_089ABE88(c);
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = 0;
        *H(c->r[16] + 20) = (uint16_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089ABBF0u; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089ABBF8u; f_0886469C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = 0x089ABC08u; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089ABE3C when 0x089ABE88 is negative, else gone / 0x08861848. */
SFA_FUNC(089ABD90, sign_be88_gone) { sign_gone_move21(c, f_089ABE88, 0x089ABDA4u, f_089ABE3C, 0x089ABDE8u, 0x089ABDC8u, 0x089ABDD8u); }

/* (obj, arg): +123 cleared once the owner is gone, 0x089D89A4 (obj, arg), and the state (+5) on at
 * +123 5. */
SFA_FUNC(089D8B48, step5_at_123_5) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[6] = (uint32_t)S8(ARG(0) + 75);
    c->r[16] = ARG(0);
    ARG(0) = c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)c->r[6] < 0) *B(c->r[16] + 123) = 0;
    c->r[5] = ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x089D8B74u; f_089D89A4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 123);
    c->r[5] = 5;
    if (ARG(0) == c->r[5]) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): once the counter's +2 reaches the object's +120 the state (+5) steps on and
 * 0x089DB9D8 (obj, counter). */
SFA_FUNC(089DB980, step5_at_count) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 120);
    c->r[7] = c->r[5];
    c->r[5] = (c->r[6] & 0xFF) << 16;
    c->r[6] = (uint32_t)S16(c->r[7] + 2);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    c->r[5] = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = c->r[7];
    if (c->r[6] == 0) {
        c->r[7] = *B(c->r[5] + 5);
        c->r[6] = ARG(0);
        c->r[7] += 1;
        ARG(0) = c->r[5];
        *B(c->r[5] + 5) = (uint8_t)c->r[7];
        c->r[5] = c->r[6]; c->r[31] = 0x089DB9CCu; f_089DB9D8(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj, arg): the state (+4) on, +38 / +14 cleared, 0x089DD3E0, 0x089DD448 (obj, +116) and
 * 0x089DC488 (obj, arg). */
SFA_FUNC(089DC364, step4_d3e0_d448) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 4) + 1;
    *B(c->r[16] + 4) = (uint8_t)ARG(0);
    *H(c->r[16] + 38) = 0;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = c->r[5];
    *B(c->r[16] + 14) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x089DC398u; f_089DD3E0(c);
    c->r[5] = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; c->r[31] = 0x089DC3A4u; f_089DD448(c);
    ARG(0) = c->r[16];
    c->r[5] = c->r[17]; c->r[31] = 0x089DC3B0u; f_089DC488(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (state): 0x08813770 and 0x08814384, then the state counted on (+0) with its fields cleared,
 * 0x08821F9C and 0x0880ABD4. */
SFA_FUNC(089DEED8, state_reset_next) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089DEEECu; f_08813770(c);
    c->r[31] = 0x089DEEF4u; f_08814384(c);
    ARG(0) = *H(c->r[16]);
    *H(c->r[16] + 22) = 0;
    ARG(0) += 1;
    *H(c->r[16]) = (uint16_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 18) = 0;
    *H(c->r[16] + 16) = 0;
    *H(c->r[16] + 10) = 0;
    *H(c->r[16] + 8) = 0;
    *H(c->r[16] + 6) = 0;
    *H(c->r[16] + 4) = 0;
    c->r[31] = 0x089DEF24u; f_08821F9C(c);
    c->r[31] = 0x089DEF2Cu; f_0880ABD4(c);
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* The state (+7) on with fld cleared, 0x0886D440 and 0x088370D8, then move 0x2B, or 0x2F with +73. */
static void step7_clear_2b_2f(Cpu *c, uint32_t fld, uint32_t b1, uint32_t b2, uint32_t b2b, uint32_t b2f) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + fld) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0886D440(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_088370D8(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 73);
    int alt = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (alt) { c->r[5] = 0x2F; c->r[31] = b2f; f_0886163C(c); }
    else { c->r[5] = 0x2B; c->r[31] = b2b; f_0886163C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): with +76 set the state (+7) on, out of play (+237 -1), +82 30, 0x088823E0 (fighter,
 * -11, 0x6A) and 0x08917934; then 0x08861848. */
SFA_FUNC(08916E28, by_76_leave) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 76);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xFFFFFFFFu;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x1E;
        *B(c->r[16] + 237) = (uint8_t)c->r[5];
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0xFFFFFFF5u;
        c->r[6] = 0x6A; c->r[31] = 0x08916E6Cu; f_088823E0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08916E74u; f_08917934(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08916E7Cu; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its +78 timer counted down; below 0 it restarts at 8..39 with 0x0891EC9C; then 0x0891DDF0
 * and moved. */
SFA_FUNC(0891E668, timer78_ec9c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 78) - 1;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = c->r[5] << 24;
    *B(ARG(0) + 78) = (uint8_t)c->r[5];
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    if ((int32_t)ARG(0) < 0) {
        c->r[31] = 0x0891E69Cu; f_08821368(c);
        ARG(0) = (c->r[2] & 0x1F) + 8;
        *B(c->r[16] + 78) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x0891E6B0u; f_0891EC9C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0891E6B8u; f_0891DDF0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891E6C0u; f_088219B0(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on with the voice (+656) cleared, then move 0x2B / 0x2F. */
SFA_FUNC(08922FC8, step7_quiet_2b_2f) { step7_clear_2b_2f(c, 656, 0x08922FF0u, 0x08922FF8u, 0x08923020u, 0x08923010u); }

/* (fighter): 0x0892CB00, or once the owner is gone the state (+7) on, +73 cleared, +82's low byte
 * 0x30, +696 set and move 0x1F (0x088616EC). */
SFA_FUNC(0892C8B0, gone_move1f) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] >= 0) { c->r[31] = 0x0892C908u; f_0892CB00(c); }
    else {
        c->r[5] = *B(ARG(0) + 7);
        c->r[6] = (uint32_t)S16(ARG(0) + 82);
        c->r[5] += 1;
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] & 0xFF00;
        *B(ARG(0) + 73) = 0;
        c->r[5] |= 0x30;
        c->r[6] = 1;
        *H(ARG(0) + 82) = (uint16_t)c->r[5];
        *B(ARG(0) + 696) = (uint8_t)c->r[6];
        c->r[5] = 0x1F; c->r[31] = 0x0892C8F4u; f_088616EC(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +196 2, +197 1, 0x0892DFA8, then move 2 (3 without +752 bit 1). */
SFA_FUNC(0892DF48, setup_196_move2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = 2;
    ARG(0) = 1;
    *B(c->r[16] + 196) = (uint8_t)c->r[17];
    *B(c->r[16] + 197) = (uint8_t)ARG(0);
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0892DF74u; f_0892DFA8(c);
    c->r[5] = *H(c->r[16] + 752);
    ARG(0) = c->r[17];
    c->r[5] &= 2;
    if (c->r[5] == 0) ARG(0) = 3;
    c->r[5] = ARG(0) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0892DF94u; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): 0x08932B24; falling (+100 negative) at or below the floor it lands (y at the floor, +73
 * cleared, 0x0886469C), else 0x08861848 twice. */
SFA_FUNC(089326D8, fall_land_or_twice) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089326ECu; f_08932B24(c);
    ARG(0) = *W(c->r[16] + 100);
    int land = 0;
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = c->r[5] == 0;
    }
    if (land) {
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0893271Cu; f_0886469C(c);
    } else {
        ARG(0) = c->r[16]; c->r[31] = 0x0893272Cu; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08932734u; f_08861848(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +262 set, 0x08837098, x speed (+96) halved, 0x0886CA2C (fighter,
 * 1), move 0x39 and 0x08938E78. */
SFA_FUNC(08938E10, step7_half_move39) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    c->r[5] = 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 262) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08938E3Cu; f_08837098(c);
    c->r[5] = *W(c->r[16] + 96);
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 1);
    ARG(0) = c->r[16];
    *W(c->r[16] + 96) = c->r[5];
    c->r[5] = 1; c->r[31] = 0x08938E54u; f_0886CA2C(c);
    ARG(0) = c->r[16];
    c->r[5] = 0x39; c->r[31] = 0x08938E60u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08938E68u; f_08938E78(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): y (+20) moved by the speed (+100) and the speed by the pull (+108); once rising stops the
 * state (+6) on with speed -0x18000 and pull 0x2000; then 0x0894067C. */
SFA_FUNC(089405C4, rise_then_fall) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = c->r[5];
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *B(ARG(0) + 6) + 1;
        c->r[6] = 0xFFFF0000u;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] - 0x8000;
        c->r[6] = 0x2000;
        *W(ARG(0) + 100) = c->r[5];
        *W(ARG(0) + 108) = c->r[6];
    }
    c->r[31] = 0x08940614u; f_0894067C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): the same motion the other way: once falling stops the state (+6) steps back with speed
 * 0x18000 and pull -0x2000; then 0x0894067C. */
SFA_FUNC(08940620, fall_then_rise) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = c->r[5];
    if ((int32_t)c->r[5] >= 0) {
        c->r[5] = *B(ARG(0) + 6) - 1;
        c->r[6] = 0x20000u;
        *B(ARG(0) + 6) = (uint8_t)c->r[5];
        c->r[5] = c->r[6] - 0x8000;
        c->r[6] = 0xFFFFE000u;
        *W(ARG(0) + 100) = c->r[5];
        *W(ARG(0) + 108) = c->r[6];
    }
    c->r[31] = 0x08940670u; f_0894067C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): once the owner is gone its countdown (+82); below 0 step 3 (+5), +82 1 and 0x08948690
 * (obj, 0xD); then moved and drawn. */
SFA_FUNC(089485B8, gone_countdown_8690) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 82);
        int wait = (int32_t)ARG(0) >= 0;
        ARG(0) = 3;
        if (!wait) {
            c->r[5] = 1;
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            *H(c->r[16] + 82) = (uint16_t)c->r[5];
            ARG(0) = c->r[16];
            c->r[5] = 0xD; c->r[31] = 0x08948600u; f_08948690(c);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08948608u; f_088219B0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08948610u; f_088215C4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* By +192 2 fn2, else the state handler (+7, table at tab) and after. */
static void by_192_table(Cpu *c, void (*fn2)(Cpu *), uint32_t b2, uint32_t tab, uint32_t b1,
                         void (*after)(Cpu *), uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) { ARG(0) = c->r[16]; c->r[31] = b2; fn2(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = tab;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        c->r[31] = b1; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = b3; after(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0895A43C at +192 2, else its state handler (0x08A84340) and 0x0886DDCC. */
SFA_FUNC(0895A178, by_192_table_4340) { by_192_table(c, f_0895A43C, 0x0895A1CCu, 0x08A84340u, 0x0895A1B4u, f_0886DDCC, 0x0895A1BCu); }

/* (fighter): with the owner's (+92) +73 set the timer (+840) counts down; while it lasts state 9
 * (+7), y 200 below the floor and move 0x4F; otherwise 0x0895FBF8. */
SFA_FUNC(0895FF08, timer_840_move4f) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(c->r[5] + 73);
    *W(c->r[29] + 16) = c->r[31];
    int hold = 0;
    if (c->r[5] != 0) {
        c->r[5] = *W(ARG(0) + 840) - 1;
        *W(ARG(0) + 840) = c->r[5];
        hold = (int32_t)c->r[5] >= 0;
    }
    if (hold) {
        c->r[5] = (uint32_t)S16(ARG(0) + 132);
        c->r[6] = 9;
        *B(ARG(0) + 7) = (uint8_t)c->r[6];
        c->r[5] += 0xC8;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        c->r[5] = 0x4F; c->r[31] = 0x0895FF60u; f_088616EC(c);
    } else { c->r[31] = 0x0895FF38u; f_0895FBF8(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0896423C when 0x08963F34 is set; else once the owner is gone the state (+7) on and move
 * 0x21, or 0x08861848. */
SFA_FUNC(0896418C, by_3f34_or_move21) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089641A0u; f_08963F34(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089641B0u; f_0896423C(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75) & 0x80;
        if (ARG(0) != 0) {
            c->r[5] = *B(c->r[16] + 7);
            ARG(0) = c->r[16];
            c->r[5] += 1;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
            c->r[5] = 0x21; c->r[31] = 0x089641E8u; f_0886163C(c);
        } else { ARG(0) = c->r[16]; c->r[31] = 0x089641CCu; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the state on with +696 cleared, then move 0x2B / 0x2F. */
SFA_FUNC(08967A58, step7_696_2b_2f) { step7_clear_2b_2f(c, 696, 0x08967A80u, 0x08967A88u, 0x08967AA0u, 0x08967AB0u); }

/* (fighter): 0x0896F18C at +192 2, else its state handler (0x08A8DFE0) and 0x0886DEC8. */
SFA_FUNC(0896EE2C, by_192_table_dfe0) { by_192_table(c, f_0896F18C, 0x0896EE80u, 0x08A8DFE0u, 0x0896EE68u, f_0886DEC8, 0x0896EE70u); }

/* With +77 set: +196 counted on, +77 cleared, +73 set, the jump (speed sp, pull -0x6000); then
 * 0x0897E4A4 and 0x0897E438. */
static void jump_on_77(Cpu *c, uint32_t sp, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 196);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 196) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        *B(c->r[16] + 73) = (uint8_t)c->r[5];
        ARG(0) = sp;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = ARG(0);
        *W(c->r[16] + 108) = c->r[5];
    }
    ARG(0) = c->r[16]; c->r[31] = b1; f_0897E4A4(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f_0897E438(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): the small jump (0x40000) on +77. */
SFA_FUNC(0897E060, jump_small_on_77) { jump_on_77(c, 0x40000u, 0x0897E0A8u, 0x0897E0B0u); }

/* (fighter): the big jump (0x90000) on +77. */
SFA_FUNC(0897E214, jump_big_on_77) { jump_on_77(c, 0x90000u, 0x0897E25Cu, 0x0897E264u); }

/* (fighter): state 0 (+7), +196 5, +197 / +194 / +193 cleared; with +752 bit 2 +696 2 and +192 1,
 * else both cleared; then 0x0897F594. */
SFA_FUNC(0897EE64, reset_by_752) {
    c->r[29] -= 0x20;
    c->r[5] = 5;
    *B(ARG(0) + 7) = 0;
    *B(ARG(0) + 196) = (uint8_t)c->r[5];
    *B(ARG(0) + 197) = 0;
    c->r[5] = *H(ARG(0) + 752);
    *B(ARG(0) + 194) = 0;
    c->r[5] &= 4;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 193) = 0;
    if (c->r[5] != 0) {
        c->r[5] = 2; c->r[6] = 1;
        *B(ARG(0) + 696) = (uint8_t)c->r[5];
        *B(ARG(0) + 192) = (uint8_t)c->r[6];
    } else {
        *B(ARG(0) + 696) = 0;
        *B(ARG(0) + 192) = 0;
    }
    c->r[31] = 0x0897EEB4u; f_0897F594(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): +197 3, +235 1, +266 clear, 0x0897F9D0, +194 clear, +193 1, +192 2 and move 0x3A. */
SFA_FUNC(0897F3B4, setup_197_move3a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 3;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 1;
    *B(c->r[16] + 197) = (uint8_t)ARG(0);
    *B(c->r[16] + 235) = (uint8_t)c->r[17];
    *B(c->r[16] + 266) = 0;
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x0897F3E4u; f_0897F9D0(c);
    *B(c->r[16] + 194) = 0;
    ARG(0) = 2;
    *B(c->r[16] + 193) = (uint8_t)c->r[17];
    *B(c->r[16] + 192) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0x3A; c->r[31] = 0x0897F400u; f_088616EC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (obj): its +82 counter down; when it wraps it restarts at 4 and 0x0898D634 (obj, random even
 * 0..0x7E). */
SFA_FUNC(0898D5D4, counter82_random_row) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0898D5E8u; f_08821368(c);
    ARG(0) = c->r[16] + 0x52;
    c->r[6] = *B(ARG(0)) - 1;
    c->r[7] = c->r[6] & 0xFF;
    *B(ARG(0)) = (uint8_t)c->r[6];
    c->r[6] = c->r[7] & 0x80;
    c->r[5] = c->r[2] & 0x7E;
    if (c->r[6] != 0) {
        c->r[6] = 4;
        c->r[5] &= 0xFF;
        *B(ARG(0)) = (uint8_t)c->r[6];
        c->r[5] = (uint32_t)(int32_t)(int16_t)c->r[5];
        ARG(0) = c->r[16]; c->r[31] = 0x0898D624u; f_0898D634(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (state): the 0x089FE5E8 message (at 0x78, 5) from +1 2 on; first (+0 clear) the state set on,
 * after it 0x0883D4D4. */
SFA_FUNC(0883D470, message_then_d4d4) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S8(ARG(0) + 1);
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (int32_t)c->r[5] < 2;
    *W(c->r[29] + 36) = c->r[31];
    int early = ARG(0) != 0;
    ARG(0) = 0x08A00000u;
    if (!early) {
        c->r[5] = 2; c->r[6] = 0x78; c->r[7] = 5; c->r[8] = 0xB;
        ARG(0) = 0x089FE5E8u; c->r[31] = 0x0883D4A8u; f_0880A6CC(c);
    }
    ARG(0) = (uint32_t)S8(c->r[16]);
    int started = ARG(0) != 0;
    ARG(0) += 1;
    if (!started) *B(c->r[16]) = (uint8_t)ARG(0);
    else { ARG(0) = c->r[16]; c->r[31] = 0x0883D4C4u; f_0883D4D4(c); }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): the state (+7) on, +82 60, +1 cleared; unless character 0x1F 0x08883818 (fighter, 1)
 * with voice 0x2B; then move 0. */
SFA_FUNC(088605E8, step7_wait60_voice) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1;
    c->r[6] = 0x3C;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S8(ARG(0) + 338);
    *B(ARG(0) + 1) = 0;
    c->r[6] = 0x1F;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != c->r[6]) {
        ARG(0) = c->r[16];
        c->r[5] = 1; c->r[31] = 0x08860628u; f_08883818(c);
        ARG(0) = 0x2B;
        *B(c->r[16] + 656) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16];
    c->r[5] = 0; c->r[31] = 0x0886063Cu; f_0886163C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, arg): 0x0887A10C (fighter, arg) when 0x0887BB9C is set, else +482 cleared, +483 13 and
 * 0x08877F44 (fighter, arg). */
SFA_FUNC(08877D60, by_bb9c_a10c_7f44) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    c->r[31] = 0x08877D7Cu; f_0887BB9C(c);
    int set = c->r[2] != 0;
    ARG(0) = 0xD;
    if (set) {
        ARG(0) = c->r[17]; c->r[5] = c->r[16];
        c->r[31] = 0x08877D90u; f_0887A10C(c);
    } else {
        *B(c->r[17] + 482) = 0;
        *B(c->r[17] + 483) = (uint8_t)ARG(0);
        ARG(0) = c->r[17]; c->r[5] = c->r[16];
        c->r[31] = 0x08877DB8u; f_08877F44(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (fighter): the state (+7) on, +262 set, +696 cleared, voice 0x212 (0x0887C408 by +337), 0x0886CA2C
 * (fighter, 6), 0x08837098 and 0x08990690. */
SFA_FUNC(08990628, step7_voice212) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    c->r[5] = 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 337);
    *B(c->r[16] + 262) = (uint8_t)c->r[5];
    c->r[5] = c->r[6];
    *B(c->r[16] + 696) = 0;
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = 0x212; c->r[31] = 0x08990664u; f_0887C408(c);
    ARG(0) = c->r[16];
    c->r[5] = 6; c->r[31] = 0x08990670u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08990678u; f_08837098(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08990680u; f_08990690(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* Once the owner is gone a countdown (+82); when it runs out 0x08864740; otherwise 0x08861848 and
 * fn. */
static void gone_countdown_or(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int out = 0;
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 82) - 1;
        c->r[5] = ARG(0) << 16;
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)((int32_t)c->r[5] >> 16);
        out = (int32_t)ARG(0) < 0;
    }
    if (out) { ARG(0) = c->r[16]; c->r[31] = b3; f_08864740(c); }
    else {
        ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c);
        ARG(0) = c->r[16]; c->r[31] = b2; fn(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848 and 0x0899102C, or 0x08864740 when the gone countdown runs out. */
SFA_FUNC(08990F60, gone_countdown_102c) { gone_countdown_or(c, f_0899102C, 0x08990F9Cu, 0x08990FA4u, 0x08990FB4u); }

/* When the other is gone (+75 negative): +196 counted on, +78 -1, 0x08861A38 (other, 0x63, 1) and
 * 0x0887CDD0; else 0x08861BE8 (other). */
static void other_gone_hit(Cpu *c, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(c->r[5] + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[5];
    if ((int32_t)c->r[6] < 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 196);
        c->r[6] = 0xFFFFFFFFu;
        c->r[5] += 1;
        *B(c->r[16] + 196) = (uint8_t)c->r[5];
        *B(c->r[16] + 78) = (uint8_t)c->r[6];
        c->r[5] = 0x63;
        c->r[6] = 1; c->r[31] = b1; f_08861A38(c);
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887CDD0(c);
    } else { c->r[31] = b3; f_08861BE8(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter, other): hit when the other is gone, else 0x08861BE8. */
SFA_FUNC(089911B4, other_gone_hit_a) { other_gone_hit(c, 0x089911F0u, 0x089911F8u, 0x08991208u); }

/* check (obj) set and at or below the floor: y at the floor, +73 cleared, 0x0887C614 and
 * 0x0886469C; else 0x08861848. */
static void check_land(Cpu *c, void (*check)(Cpu *), uint32_t b0, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b0; check(c);
    int land = 0;
    if (c->r[2] != 0) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
        land = c->r[5] == 0;
        ARG(0) <<= 16;
    }
    if (land) {
        *W(c->r[16] + 20) = ARG(0);
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = b2; f_0887C614(c);
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886469C(c);
    } else { ARG(0) = c->r[16]; c->r[31] = b1; f_08861848(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): lands by 0x08992668. */
SFA_FUNC(08992760, check_land_2668) { check_land(c, f_08992668, 0x08992774u, 0x08992798u, 0x089927B0u, 0x089927B8u); }

/* (fighter): 0x08861848 and 0x08997584, or 0x08864740 when the gone countdown runs out. */
SFA_FUNC(089974B8, gone_countdown_7584) { gone_countdown_or(c, f_08997584, 0x089974F4u, 0x089974FCu, 0x0899750Cu); }

/* (fighter, other): hit when the other is gone, else 0x08861BE8. */
SFA_FUNC(0899770C, other_gone_hit_b) { other_gone_hit(c, 0x08997748u, 0x08997750u, 0x08997760u); }

/* (obj): lands by 0x089989B8. */
SFA_FUNC(08998AB0, check_land_89b8) { check_land(c, f_089989B8, 0x08998AC4u, 0x08998AE8u, 0x08998B00u, 0x08998B08u); }

/* By +192 2 fn2, else the state handler (+7, table at tab) and 0x0886DDCC. */
static void by_192_table_ddcc(Cpu *c, void (*fn2)(Cpu *), uint32_t b2, uint32_t tab, uint32_t b1, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) { ARG(0) = c->r[16]; c->r[31] = b2; fn2(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = tab;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        c->r[31] = b1; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = b3; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x0899C8F4 at +192 2, else its state handler (0x08A9AEAC) and 0x0886DDCC. */
SFA_FUNC(0899C588, by_192_table_aeac) { by_192_table_ddcc(c, f_0899C8F4, 0x0899C5ACu, 0x08A9AEACu, 0x0899C5D4u, 0x0899C5DCu); }

/* (obj): 0x089A1FD4; at or below the floor the state (+7) on, y at the floor, speed / pull and +73
 * cleared and 0x0887C614. */
SFA_FUNC(0899E7F8, a1fd4_land) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899E80Cu; f_089A1FD4(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] == 0) {
        c->r[5] = *B(c->r[16] + 7);
        ARG(0) <<= 16;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *W(c->r[16] + 20) = ARG(0);
        *W(c->r[16] + 100) = 0;
        *W(c->r[16] + 108) = 0;
        *B(c->r[16] + 73) = 0;
        ARG(0) = c->r[16]; c->r[31] = 0x0899E848u; f_0887C614(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x08861848; with +77 set the state (+7) on, +237 1 (-1 without +81) and 0x089A105C. */
SFA_FUNC(089A0F90, by_77_237_105c) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089A0FA4u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 81);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] != 0 ? 1 : 0xFFFFFFFFu;
        *B(c->r[16] + 237) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089A0FE0u; f_089A105C(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): 0x089AC1FC on 0x08862004; else once the owner is gone state 4 (+7), +235 cleared and move
 * 0x21, or 0x08861848. */
SFA_FUNC(089AC23C, land_or_gone_move21_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089AC250u; f_08862004(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089AC298u; f_089AC1FC(c); }
    else {
        ARG(0) = (uint32_t)S8(c->r[16] + 75);
        int live = (int32_t)ARG(0) >= 0;
        ARG(0) = 4;
        if (!live) {
            *B(c->r[16] + 7) = (uint8_t)ARG(0);
            *B(c->r[16] + 235) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0x21; c->r[31] = 0x089AC278u; f_0886163C(c);
        } else { ARG(0) = c->r[16]; c->r[31] = 0x089AC288u; f_08861848(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x089B2784 at +192 2, else its state handler (0x08AA3D2C) and 0x0886DDCC. */
SFA_FUNC(089B24C0, by_192_table_3d2c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == c->r[6]) { ARG(0) = c->r[16]; c->r[31] = 0x089B2514u; f_089B2784(c); }
    else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x08AA3D2Cu;
        ARG(0) <<= 2;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        ARG(0) = c->r[16];
        c->r[31] = 0x089B24FCu; rt_call_indirect(c, c->r[5]);
        ARG(0) = c->r[16]; c->r[31] = 0x089B2504u; f_0886DDCC(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* With +77 set: the state (+5) on, 0x089E0324 (0x11) and 0x089D903C (obj, a1, a2, +138); then
 * 0x08821AA8. */
static void on77_d903c(Cpu *c, uint32_t a1, uint32_t a2, uint32_t b1, uint32_t b2, uint32_t b3) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 5);
        ARG(0) = 0x11;
        c->r[5] += 1;
        *B(c->r[16] + 5) = (uint8_t)c->r[5];
        c->r[31] = b1; f_089E0324(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 138);
        ARG(0) = c->r[16];
        c->r[5] <<= 24;
        c->r[7] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
        c->r[5] = a1;
        c->r[6] = a2; c->r[31] = b2; f_089D903C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b3; f_08821AA8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): on +77, 0x089D903C (10, 0x58). */
SFA_FUNC(089D4FE0, on77_d903c_a) { on77_d903c(c, 0xA, 0x58, 0x089D500Cu, 0x089D502Cu, 0x089D5034u); }

/* (obj): on +77, 0x089D903C (0, 0x5C). */
SFA_FUNC(089D62C8, on77_d903c_b) { on77_d903c(c, 0, 0x5C, 0x089D62F4u, 0x089D6314u, 0x089D631Cu); }

/* (obj): its +82 counter (0..3) stepped; at 0 0x089D9864 (obj, random facing, +138). */
SFA_FUNC(089D6608, counter4_9864) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S16(ARG(0) + 82) + 1;
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 3;
    c->r[16] = ARG(0);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ARG(0) = (uint32_t)S16(ARG(0) + 82);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) == 0) {
        c->r[31] = 0x089D6644u; f_08821368(c);
        c->r[5] = c->r[2] & 1;
        c->r[6] = (uint32_t)S8(c->r[16] + 138);
        c->r[5] ^= 1;
        ARG(0) = c->r[16]; c->r[31] = 0x089D6658u; f_089D9864(c);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj, counter): until the counter's +2 reaches its +119: 0x08821AA8, 0x089D8EEC and drawn; then
 * step 2 (+4). */
SFA_FUNC(089D73A4, until_count_draw) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119) & 0xFF;
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)(c->r[6] << 16) >> 16);
    c->r[5] = (int32_t)c->r[5] < (int32_t)c->r[6];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089D73D8u; f_08821AA8(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D73E0u; f_089D8EEC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089D73E8u; f_088215C4(c);
    } else {
        ARG(0) = 2;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
