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

static void frame_out(Cpu *c) { c->r[31] = *W(c->r[29] + 16); c->r[29] += 0x20; }
static void frame_s0_out(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
static void tail_s0_s1(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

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

void f_088D35D0(Cpu *c); void f_088D36D0(Cpu *c); void f_088D2DBC(Cpu *c); void f_088D3960(Cpu *c);
void f_088D3968(Cpu *c); void f_088D2D54(Cpu *c); void f_088D2D74(Cpu *c); void f_088D31AC(Cpu *c);
void f_088D31CC(Cpu *c); void f_088D3B88(Cpu *c); void f_088D2C8C(Cpu *c); void f_0887C408(Cpu *c);
void f_08821AA8(Cpu *c);

/* (fighter): 0x088D3EC0; then unless its +77 is set, +7 one up and its speeds set (for +194 1: +96
 * 0x20000, +100 -0x20000; else +96 0x80000, +100 -0x10000; +104 0, +108 -0x8000; +96 its way, +11) (s0
 * kept, 0x20 frame). */
SFA_FUNC(089BB36C, f3ec0_unless_77_dive_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089BB380u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[6] = 1;
        int one = c->r[5] == c->r[6];
        ARG(0) = 0xFFFF8000u;
        c->r[5] = one ? 0x20000u : 0x80000u;
        *W(c->r[16] + 96) = c->r[5];
        *W(c->r[16] + 104) = 0;
        c->r[5] = one ? 0xFFFE0000u : 0xFFFF0000u;
        *W(c->r[16] + 100) = c->r[5];
        *W(c->r[16] + 108) = 0xFFFF8000u;
        ARG(0) = *B(c->r[16] + 11);
        if (ARG(0) == 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0, 0x08862004 and 0x088D35D0; when that answers 1, +73 cleared, +7 one up,
 * 0x088D36D0, 0x088D2DBC, 0x088616EC (fighter, 0x11), 0x0886DDCC, 0x088D3960 (fighter, 0, 0),
 * 0x088D3968 (fighter, -0x2E, 0), 0x088D2D54, 0x088D2D74 (owner +92) and 0x0886B68C (fighter, 0x6B);
 * then 0x0886DDCC (s0, s1 kept, 0x20 frame). As 0x089BA7F0 with another effect. */
SFA_FUNC(089BB6EC, f35d0_land_36d0_16ec_11_b68c_6b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x089BB708u; f_088D3EC0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BB710u; f_08862004(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BB718u; f_088D35D0(c);
    ARG(0) = 1;
    if (c->r[2] == ARG(0)) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 73) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089BB73Cu; f_088D36D0(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BB744u; f_088D2DBC(c);
        ARG(0) = c->r[16]; c->r[5] = 0x11; c->r[31] = 0x089BB750u; f_088616EC(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BB758u; f_0886DDCC(c);
        ARG(0) = c->r[16]; c->r[5] = 0; c->r[6] = 0; c->r[31] = 0x089BB768u; f_088D3960(c);
        ARG(0) = c->r[16]; c->r[5] = 0xFFFFFFD2u; c->r[6] = 0; c->r[31] = 0x089BB778u; f_088D3968(c);
        ARG(0) = c->r[16]; c->r[31] = 0x089BB780u; f_088D2D54(c);
        ARG(0) = c->r[17]; c->r[31] = 0x089BB788u; f_088D2D74(c);
        ARG(0) = c->r[16]; c->r[5] = 0x6B; c->r[31] = 0x089BB794u; f_0886B68C(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BB79Cu; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): while its +82 is set, y (+22) up by 2 and +82 down by 2; 0x08861848; then when 0x08862004
 * says so, +7 one up, +73 cleared, x (+16) the word for its +337 at 0x08AB147C, y (+20) its floor (+132)
 * and 0x0886163C (fighter, 0x11) (s0 kept, 0x20 frame). */
SFA_FUNC(089BF864, rise_82_1848_land_at_147c_163c_11) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[16] + 82);
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) {
        c->r[5] = (uint32_t)S16(c->r[16] + 22);
        ARG(0) -= 2;
        c->r[5] += 2;
        *H(c->r[16] + 22) = (uint16_t)c->r[5];
        *H(c->r[16] + 82) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BF89Cu; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089BF8A4u; f_08862004(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[5] << 2;
        c->r[5] = 0x08AB147Cu;
        *B(c->r[16] + 73) = 0;
        ARG(0) += c->r[5];
        ARG(0) = *W(ARG(0));
        c->r[5] = (uint32_t)S16(c->r[16] + 132);
        *W(c->r[16] + 16) = ARG(0);
        ARG(0) = c->r[5] << 16;
        *W(c->r[16] + 20) = ARG(0);
        ARG(0) = c->r[16];
        c->r[5] = 0x11; c->r[31] = 0x089BF8F0u; f_0886163C(c);
    }
    frame_s0_out(c);
}

/* (fighter): 0x088D3EC0; 0x0886469C when bit 7 of its +75 is set; else +96 the word for its +76 at
 * 0x08AB1534 its way (+11), +76 cleared and 0x088D31AC; then with its +77 set it stands on its floor
 * (+132, +73 cleared), else in the air (+73 = 1) and 0x088D31CC (s0 kept, 0x20 frame). */
SFA_FUNC(089C00B4, f3ec0_dash_by_76_31ac_by_77) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089C00C8u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x089C00DCu; f_0886469C(c); frame_s0_out(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    c->r[5] = 0x08AB1534u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    ARG(0) = *W(ARG(0));
    c->r[5] = *B(c->r[16] + 11);
    *W(c->r[16] + 96) = ARG(0);
    *B(c->r[16] + 76) = 0;
    if (c->r[5] == 0) {
        ARG(0) = 0 - *W(c->r[16] + 96);
        *W(c->r[16] + 96) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C011Cu; f_088D31AC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int none = ARG(0) == 0;
    ARG(0) = 1;
    if (!none) {
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        *B(c->r[16] + 73) = 0;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *H(c->r[16] + 20) = 0;
        frame_s0_out(c);
        return;
    }
    *B(c->r[16] + 73) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x089C0148u; f_088D31CC(c);
    frame_s0_out(c);
}

/* (obj): +4 one up once bit 7 of its +75 is set; else 0x088D3B88, a pending +77 of 1 cleared with
 * 0x088D2C8C (owner +88, 4), and a pending +76 cleared with 0x0887C408 (owner, owner's +337, the half for
 * it in the owner's list at +292, when both are set) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089C3D4C, by_75_or_3b88_2c8c_c408_by_76) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 88);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 4) + 1u;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089C3D84u; f_088D3B88(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = 1;
    if (ARG(0) == c->r[5]) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[17];
        c->r[5] = 4; c->r[31] = 0x089C3DA4u; f_088D2C8C(c);
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 76);
    if (c->r[5] == 0) { tail_s0_s1(c); return; }
    ARG(0) = *W(c->r[17] + 292);
    int none = ARG(0) == 0;
    c->r[5] += c->r[5];
    if (!none) {
        ARG(0) += c->r[5];
        ARG(0) = (uint32_t)S16(ARG(0));
        int zero = ARG(0) == 0;
        c->r[6] = ARG(0);
        if (!zero) {
            c->r[5] = (uint32_t)S8(c->r[17] + 337);
            ARG(0) = c->r[17]; c->r[31] = 0x089C3DD8u; f_0887C408(c);
        }
    }
    *B(c->r[16] + 76) = 0;
    tail_s0_s1(c);
}

/* (obj, rec): once the rec's +2 reaches its +119, +4 = 2; before that +5 = 1 once the rec's +2 reaches
 * its +120, 0x08821AA8 from then on, and 0x088215C4 (s0 kept, 0x20 frame). */
SFA_FUNC(089CF7AC, by_119_120_1aa8_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = c->r[6] & 0xFF;
    c->r[5] <<= 16;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[6] <<= 16;
        c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
        int before = ARG(0) != 0;
        ARG(0) = c->r[5] + 1;
        if (before) { ARG(0) = c->r[16]; c->r[31] = 0x089CF828u; f_088215C4(c); frame_s0_out(c); return; }
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CF810u; f_08821AA8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089CF818u; f_088215C4(c);
    frame_s0_out(c);
}

void f_089CEFC8(Cpu *c); void f_0880A39C(Cpu *c); void f_08822934(Cpu *c); void f_08823304(Cpu *c);
void f_088D2B54(Cpu *c); void f_08823338(Cpu *c); void f_088B9F50(Cpu *c); void f_088233BC(Cpu *c);

/* (obj, rec): once the rec's +2 reaches its +119, +4 = 2; before that, at step 0 once the rec's +2
 * reaches its +120, +5 = 1 and +88 = -+100; then 0x089CEFC8, 0x08821AA8 and 0x088215C4 (s0 kept, 0x20
 * frame). */
SFA_FUNC(089CF84C, by_119_120_efc8_1aa8_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = c->r[6] & 0xFF;
    c->r[5] <<= 16;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 16);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = *B(c->r[16] + 120) & 0xFF;
        c->r[6] <<= 16;
        c->r[6] = (uint32_t)((int32_t)c->r[6] >> 16);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[6];
        int before = ARG(0) != 0;
        ARG(0) = c->r[5] + 1;
        if (!before) {
            c->r[5] = *W(c->r[16] + 100);
            *B(c->r[16] + 5) = (uint8_t)ARG(0);
            ARG(0) = 0 - c->r[5];
            c->r[5] = c->r[16] + 0x58;
            *W(c->r[5]) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CF8C0u; f_089CEFC8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089CF8C8u; f_08821AA8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089CF8D0u; f_088215C4(c);
    frame_s0_out(c);
}

/* (rec): 0x0880A39C, 0x08822934, 0x08823304, 0x088D2B54, new objects 0x08822EAC (0x99, 12) and (0x99,
 * 13), 0x08823338 (0x18, 0), (0x18, 1) and (6, k) for k 0x10, 0x19, 0x11..0x14, then +2 = 2, +4 = 0x34
 * and +9 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(088187DC, start_scene_objects_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088187F0u; f_0880A39C(c);
    c->r[31] = 0x088187F8u; f_08822934(c);
    c->r[31] = 0x08818800u; f_08823304(c);
    c->r[31] = 0x08818808u; f_088D2B54(c);
    ARG(0) = 0x99; c->r[5] = 0xC; c->r[31] = 0x08818814u; f_08822EAC(c);
    ARG(0) = 0x99; c->r[5] = 0xD; c->r[31] = 0x08818820u; f_08822EAC(c);
    static const uint32_t a[8] = { 0x18, 0x18, 6, 6, 6, 6, 6, 6 };
    static const uint32_t k[8] = { 0, 1, 0x10, 0x19, 0x11, 0x12, 0x13, 0x14 };
    static const uint32_t b[8] = { 0x0881882Cu, 0x08818838u, 0x08818844u, 0x08818850u,
                                   0x0881885Cu, 0x08818868u, 0x08818874u, 0x08818880u };
    for (int i = 0; i < 8; i++) { ARG(0) = a[i]; c->r[5] = k[i]; c->r[31] = b[i]; f_08823338(c); }
    ARG(0) = 2;
    c->r[5] = 0x34;
    *B(c->r[16] + 2) = 2;
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 4) = 0x34;
    *B(c->r[16] + 9) = 0xFF;
    frame_s0_out(c);
}

/* (rec, _, flags): 0x088B9F50 (2), 0x088233BC for each of the 32 0x94-byte entries at 0x092E2B88 that is
 * live (+90) and of kind 0x1A (+91), then the four flags and the rec's +138 cleared (s0..s4 kept, 0x30
 * frame). */
SFA_FUNC(08835A38, clear_kind_1a_entries) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0);
    c->r[16] = c->r[6];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[20];
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = 2; c->r[31] = 0x08835A64u; f_088B9F50(c);
    c->r[20] = 0x092E2B88u;
    c->r[19] = 0;
    c->r[18] = 0x1A;
    int more;
    do {
        ARG(0) = *B(c->r[20] + 90);
        if (ARG(0) != 0) {
            ARG(0) = *B(c->r[20] + 91);
            if (ARG(0) == c->r[18]) { ARG(0) = c->r[20]; c->r[31] = 0x08835A94u; f_088233BC(c); }
        }
        c->r[19] += 1;
        ARG(0) = (int32_t)c->r[19] < 32;
        more = ARG(0) != 0;
        c->r[20] += 0x94;
    } while (more);
    *B(c->r[16] + 3) = 0;
    *B(c->r[16] + 2) = 0;
    *B(c->r[16] + 1) = 0;
    *B(c->r[16]) = 0;
    *B(c->r[17] + 138) = 0;
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (obj): while its owner (+88) is live (+1), placed by it: with its +3 set at (+0x30, -0x14) from the
 * owner, else at (+0xD8, -4) with +84 = 0x9D + the byte at 0x08ACCB8E for +1 of the owner's record for
 * +78 at 0x09524AF0 when that is set (leaf). */
SFA_FUNC(08847BF8, place_by_owner_record) {
    c->r[6] = *W(ARG(0) + 88);
    c->r[5] = *B(c->r[6] + 1);
    if (c->r[5] == 0) return;
    c->r[5] = *B(ARG(0) + 3);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S16(c->r[6] + 18) + 0x30;
        *H(ARG(0) + 18) = (uint16_t)c->r[5];
        c->r[5] = (uint32_t)S16(c->r[6] + 22) - 0x14;
        *H(ARG(0) + 22) = (uint16_t)c->r[5];
        return;
    }
    c->r[5] = (uint32_t)S8(c->r[6] + 78);
    c->r[7] = 0x354;
    { int64_t m = (int64_t)(int32_t)c->r[5] * (int32_t)c->r[7]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[5] = 0x09524AF0u;
    c->r[7] = c->lo;
    c->r[5] = c->r[7] + c->r[5];
    c->r[7] = (uint32_t)S8(c->r[5]);
    if (c->r[7] != 0) {
        c->r[5] = (uint32_t)S8(c->r[5] + 1);
        c->r[7] = 0x08ACCB8Eu;
        c->r[5] += c->r[7];
        c->r[5] = *B(c->r[5]) + 0x9D;
        *H(ARG(0) + 84) = (uint16_t)c->r[5];
    }
    c->r[5] = (uint32_t)S16(c->r[6] + 18) + 0xD8;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)S16(c->r[6] + 22) - 4;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
}

/* (_, fighter, rec, n): n (an eighth more with its +588 set) taken from its +112 (not below zero when
 * mode 2 at 0x08E75982, or bit 7 of the rec's +8, says so) and added to +778, +782 = n and +780 kept as
 * the most of +778 (leaf). */
SFA_FUNC(08872AB8, take_112_add_778) {
    c->r[9] = (uint32_t)S8(c->r[5] + 588);
    c->r[8] = 2;
    ARG(0) = (uint32_t)S16(c->r[5] + 778);
    if (c->r[9] != 0) {
        c->r[9] = (uint32_t)((int32_t)c->r[7] >> 3);
        c->r[7] += c->r[9];
        c->r[7] = (uint32_t)(int32_t)(int16_t)c->r[7];
    }
    c->r[9] = (uint32_t)S16(c->r[5] + 112);
    c->r[10] = 0x08E70000u;
    c->r[9] -= c->r[7];
    *H(c->r[5] + 112) = (uint16_t)c->r[9];
    c->r[9] = c->r[10] + 0x5910;
    c->r[9] = (uint32_t)S8(c->r[9] + 114);
    int clamp;
    if (c->r[9] != c->r[8]) {
        c->r[6] = *B(c->r[6] + 8);
        c->r[6] &= 0x80;
        clamp = c->r[6] != 0;
    } else {
        clamp = 1;
    }
    if (clamp) {
        c->r[6] = (uint32_t)S16(c->r[5] + 112);
        if ((int32_t)c->r[6] < 0) *H(c->r[5] + 112) = 0;
    }
    ARG(0) += c->r[7];
    *H(c->r[5] + 778) = (uint16_t)ARG(0);
    *H(c->r[5] + 782) = (uint16_t)c->r[7];
    c->r[6] = (uint32_t)S16(c->r[5] + 780);
    ARG(0) = (uint32_t)S16(c->r[5] + 778);
    c->r[6] = (int32_t)c->r[6] < (int32_t)ARG(0);
    if (c->r[6] != 0) *H(c->r[5] + 780) = (uint16_t)ARG(0);
}

/* The end of a routine with s0..s2 kept in a 0x10 frame (s0 a fighter, s1 a list of scripts, s2 flags, a0
 * a kind): the script picked (kinds 0..2: 0, or 2 with flag bit 1; kind 3: 0, or 3 with bit 2; else 0),
 * +511 its number, +512 and +532 just past its first half, +486 that half and +565, +501 cleared. */
SFA_FUNC(0887B234, tail_pick_script_by_kind_flags) {
    c->r[5] = (int32_t)ARG(0) < 3;
    int low = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 4;
    if (low) {
        ARG(0) = 0;
        c->r[5] = c->r[18] & 2;
        if (c->r[5] != 0) ARG(0) = 2;
        c->r[5] = ARG(0) << 2;
        c->r[17] += c->r[5];
        c->r[17] = *W(c->r[17]);
    } else if (ARG(0) != 0) {
        ARG(0) = 0;
        c->r[5] = c->r[18] & 4;
        if (c->r[5] != 0) ARG(0) = 3;
        c->r[5] = ARG(0) << 2;
        c->r[17] += c->r[5];
        c->r[17] = *W(c->r[17]);
    } else {
        ARG(0) = 0;
        c->r[17] = *W(c->r[17]);
    }
    *B(c->r[16] + 511) = (uint8_t)ARG(0);
    c->r[2] = c->r[17] + 2;
    ARG(0) = (uint32_t)S16(c->r[17]);
    *W(c->r[16] + 512) = c->r[2];
    *H(c->r[16] + 486) = (uint16_t)ARG(0);
    *W(c->r[16] + 532) = c->r[2];
    *B(c->r[16] + 565) = 0;
    *B(c->r[16] + 501) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[17] = *W(c->r[29] + 4);
    c->r[18] = *W(c->r[29] + 8);
    c->r[31] = *W(c->r[29] + 12);
    c->r[29] += 0x10;
}

void f_088A373C(Cpu *c); void f_088A4EB4(Cpu *c); void f_088DD124(Cpu *c); void f_088DD114(Cpu *c);
void f_088DD380(Cpu *c); void f_0886D678(Cpu *c); void f_0891B9E0(Cpu *c);

/* (rec, a, b): with bit 1 of its +424, +82 = 1 and 0x088A373C (rec, a, b); else +6 cleared, +5 one up,
 * 0x08823338 (10, 0xB + 0x088A4EB4's answer) with the new object linked back (+124 the rec, +140 its +6)
 * and +82 = 0x258 (s0 kept, 0x20 frame). */
SFA_FUNC(088A31F8, by_424_373c_or_spawn_by_4eb4) {
    c->r[29] -= 0x20;
    c->r[7] = (uint32_t)S16(ARG(0) + 424);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[7] &= 2;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[6];
    if (c->r[7] != 0) {
        c->r[6] = ARG(0);
        ARG(0) = 1;
        *H(c->r[16] + 82) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x088A322Cu; f_088A373C(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 5);
    *B(c->r[16] + 6) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 5) = (uint8_t)ARG(0);
    ARG(0) = c->r[16]; c->r[31] = 0x088A324Cu; f_088A4EB4(c);
    ARG(0) = c->r[2] << 24;
    ARG(0) = (uint32_t)((int32_t)ARG(0) >> 24);
    ARG(0) &= 0xFFFF;
    c->r[5] = (ARG(0) + 0xB) & 0xFF;
    ARG(0) = 0xA; c->r[31] = 0x088A3268u; f_08823338(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        *W(ARG(0) + 124) = c->r[16];
        c->r[5] = *B(c->r[16] + 6);
        *B(ARG(0) + 140) = (uint8_t)c->r[5];
    }
    ARG(0) = 0x258;
    *H(c->r[16] + 82) = 0x258;
    frame_s0_out(c);
}

/* (): v0 = 1 unless the byte at 0x09523708 is set and some entry below 0x088DD114's answer other than
 * 0x088DD124's (by 0x088DD380) is empty or has kind 2 (+2), then 0 (s0..s3 kept, 0x30 frame). */
SFA_FUNC(088E4840, none_of_kind_2_by_dd380) {
    c->r[29] -= 0x30;
    ARG(0) = 0x095236E0u;
    ARG(0) = (uint32_t)S8(ARG(0) + 40);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[19];
    *W(c->r[29] + 32) = c->r[31];
    c->r[19] = 1;
    if (ARG(0) != 0) {
        c->r[31] = 0x088E4874u; f_088DD124(c);
        c->r[18] = c->r[2]; c->r[31] = 0x088E487Cu; f_088DD114(c);
        c->r[17] = c->r[2];
        c->r[16] = 2;
        if ((int32_t)c->r[17] >= 0) {
            int more;
            do {
                if (c->r[17] != c->r[18]) {
                    ARG(0) = c->r[17]; c->r[31] = 0x088E4898u; f_088DD380(c);
                    ARG(0) = c->r[2];
                    if (ARG(0) != 0) {
                        c->r[5] = (uint32_t)S16(ARG(0));
                        if ((int32_t)c->r[5] <= 0) c->r[19] = 0;
                        ARG(0) = *B(ARG(0) + 2);
                        if (ARG(0) == c->r[16]) c->r[19] = 0;
                    }
                }
                c->r[17] -= 1;
                more = (int32_t)c->r[17] >= 0;
            } while (more);
        }
    }
    c->r[2] = c->r[19];
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (obj): +4 one up, +9, +14, +13, +11, +1, +10, +164 cleared, +12 = 1, +24 = 8, +84 = 0xED, placed at
 * (0xC0, 0x64), +86 = 0x12, +148 = 3, +169 = 1, then 0x0880AEA8 (0, the word at 0x092D9E48, 0, 0, 1)
 * (0x30 frame). */
SFA_FUNC(088ED63C, start_label_ed_aea8) {
    c->r[29] -= 0x30;
    c->r[5] = *B(ARG(0) + 4);
    *B(ARG(0) + 9) = 0;
    c->r[5] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 1;
    *B(ARG(0) + 14) = 0;
    *B(ARG(0) + 12) = 1;
    c->r[6] = 8;
    *B(ARG(0) + 13) = 0;
    *H(ARG(0) + 24) = 8;
    c->r[6] = 0xED;
    *B(ARG(0) + 11) = 0;
    c->r[7] = 0xC0;
    *H(ARG(0) + 84) = 0xED;
    c->r[6] = 0x64;
    *H(ARG(0) + 18) = 0xC0;
    *H(ARG(0) + 22) = 0x64;
    c->r[6] = 0x12;
    *B(ARG(0) + 1) = 0;
    c->r[7] = 3;
    *H(ARG(0) + 86) = 0x12;
    *W(ARG(0) + 148) = 3;
    *W(ARG(0) + 164) = 0;
    *B(ARG(0) + 169) = 1;
    *B(ARG(0) + 10) = 0;
    ARG(0) = 0x092D9E00u;
    c->r[5] = *W(ARG(0) + 72);
    ARG(0) = 0;
    c->r[6] = 0;
    c->r[7] = 0;
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = 1; c->r[31] = 0x088ED6C8u; f_0880AEA8(c);
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

/* (fighter): +696 = 1; at step 0, step 1, facing (+11) from +697, +235 = 1, 0x08863114, 0x0886CA2C
 * (fighter, +194) and 0x08861674 (fighter, 0xC + +194, 3 more with +193); later 0x0886D678 (s0, s1 kept,
 * 0x20 frame). */
SFA_FUNC(088FD0EC, start_3114_ca2c_1674_c_or_d678) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *B(c->r[16] + 7);
    ARG(0) = 1;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 696) = 1;
    if (c->r[17] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088FD17Cu; f_0886D678(c); tail_s0_s1(c); return; }
    c->r[5] = c->r[17] + 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x088FD12Cu; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16];
    c->r[5] <<= 24;
    c->r[17] = (uint32_t)((int32_t)c->r[5] >> 24);
    c->r[17] &= 0xFFFF;
    c->r[5] = c->r[17]; c->r[31] = 0x088FD148u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    c->r[5] = c->r[17] + 0xC;
    if (ARG(0) != 0) {
        c->r[17] = (c->r[17] + 3) & 0xFFFF;
        c->r[5] = c->r[17] + 0xC;
    }
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x088FD16Cu; f_08861674(c);
    tail_s0_s1(c);
}

/* (fighter): a pending +0x33C cleared with the byte at 0x092E124B = 0x18 once its owner (+92) is on the
 * ground (+73 clear); 0x0891B9E0; then once it is falling (+100 below zero) +7 one up, turned round
 * (+11) and 0x088616EC (fighter, 0xB), else 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08919CAC, by_33c_b9e0_fall_turn_16ec_b_or_1848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x334;
    c->r[5] = *B(ARG(0) + 8);
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] != 0) {
        c->r[5] = *W(c->r[16] + 92);
        c->r[5] = (uint32_t)S8(c->r[5] + 73);
        if (c->r[5] == 0) {
            *B(ARG(0) + 8) = 0;
            c->r[5] = 0x092E1228u;
            ARG(0) = 0x18;
            *B(c->r[5] + 35) = 0x18;
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08919CF8u; f_0891B9E0(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = 0x80000000u;
    ARG(0) &= c->r[5];
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08919D40u; f_08861848(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[5] ^ 1;
    *B(c->r[16] + 11) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 0xB; c->r[31] = 0x08919D30u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x0891B9E0 and 0x08861848; when its +77 is set, +7 one up and, with its +123 set and its
 * owner's (+92) +117 not 0xFF, +0x33D = 0xFF and +123 cleared, else its speeds +104, +96 cleared; then
 * (unless stopped) +104 and +96 cleared once it is within 0x24 of the owner (x +18) (s0 kept, 0x20
 * frame). */
SFA_FUNC(0891A958, b9e0_1848_by_77_123_near_owner_stop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0891A96Cu; f_0891B9E0(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891A974u; f_08861848(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 77);
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        c->r[5] = *B(c->r[16] + 7) + 1u;
        c->r[6] = (uint32_t)S8(c->r[16] + 123);
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        int stop = c->r[6] == 0;
        if (!stop) {
            c->r[5] = *B(ARG(0) + 117);
            c->r[6] = 0xFF;
            stop = c->r[5] == c->r[6];
            c->r[5] = 0xFF;
        }
        if (stop) {
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
            frame_s0_out(c);
            return;
        }
        c->r[6] = c->r[16] + 0x334;
        *B(c->r[6] + 9) = 0xFF;
        *B(c->r[16] + 123) = 0;
    }
    ARG(0) = (uint32_t)S16(ARG(0) + 18);
    c->r[5] = (uint32_t)S16(c->r[16] + 18);
    ARG(0) -= c->r[5];
    ARG(0) += 0x24;
    ARG(0) = ARG(0) < 0x49u;
    if (ARG(0) != 0) {
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 96) = 0;
    }
    frame_s0_out(c);
}

void f_0886C9F0(Cpu *c); void f_0886C7E4(Cpu *c); void f_0886DD68(Cpu *c); void f_0886C2B4(Cpu *c);
void f_0887C614(Cpu *c);

/* (fighter): +656 cleared, +7 one up, 0x0886CA2C (fighter, 5), 0x08837098, +644 = 2, +654 = -1, +78
 * cleared, +0x3A9 = 2, +83 the byte for its +194 at 0x08A66E50, +502 = 1, +0x3A7, +0x3A8 and +237
 * cleared and 0x088616EC (fighter, 0x3A) (s0 kept, 0x20 frame). */
SFA_FUNC(08923164, start_ca2c_5_83_by_194_16ec_3a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    *B(c->r[16] + 656) = 0;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 5; c->r[31] = 0x08923190u; f_0886CA2C(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08923198u; f_08837098(c);
    ARG(0) = 2;
    c->r[5] = 0xFFFFFFFFu;
    *B(c->r[16] + 644) = 2;
    *B(c->r[16] + 654) = 0xFF;
    *B(c->r[16] + 78) = 0;
    c->r[5] = c->r[16] + 0x3A0;
    *B(c->r[5] + 9) = 2;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[6] = 0x08A66E50u;
    ARG(0) += c->r[6];
    ARG(0) = (uint32_t)S8(ARG(0));
    c->r[6] = c->r[16] + 0x53;
    *B(c->r[6]) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 502) = 1;
    *B(c->r[5] + 7) = 0;
    *B(c->r[5] + 8) = 0;
    *B(c->r[16] + 237) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x3A; c->r[31] = 0x089231F4u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): while its count at +83 is set, one down, and when it runs out bit +337 set in the byte at
 * 0x092E1233; then the handler for its step (+7) at 0x08A706F0 called with it and 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(08934424, count_83_mark_handler_by_7_1848) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[16] + 0x52;
    c->r[5] = *B(ARG(0) + 1);
    c->r[5] <<= 24;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) += 1;
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(ARG(0)) - 1;
        c->r[6] = c->r[5] << 24;
        *B(ARG(0)) = (uint8_t)c->r[5];
        ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
        if (ARG(0) == 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 337);
            c->r[5] = 1;
            ARG(0) = c->r[5] << (ARG(0) & 31);
            c->r[5] = 0x092E1228u;
            c->r[6] = (uint32_t)S8(c->r[5] + 11);
            ARG(0) = c->r[6] | ARG(0);
            *B(c->r[5] + 11) = (uint8_t)ARG(0);
        }
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x08A706F0u;
    ARG(0) <<= 2;
    ARG(0) += c->r[5];
    c->r[5] = *W(ARG(0));
    ARG(0) = c->r[16]; c->r[31] = 0x089344A8u; rt_call_indirect(c, c->r[5]);
    ARG(0) = c->r[16]; c->r[31] = 0x089344B0u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, it stands on its floor (+132), +73 and +235 cleared
 * and 0x088616EC (fighter, 2); else 0x088616EC (fighter, 7) within 16 of the floor, (fighter, 6) within
 * 32, otherwise 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08936594, f2004_land_or_near_floor_16ec) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089365A8u; f_08862004(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    if (c->r[2] != 0) {
        c->r[5] = *B(c->r[16] + 7);
        *H(c->r[16] + 20) = 0;
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        *B(c->r[16] + 73) = 0;
        *B(c->r[16] + 235) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 2; c->r[31] = 0x089365D8u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    ARG(0) = c->r[5] - ARG(0);
    ARG(0) = (uint32_t)(int32_t)(int16_t)ARG(0);
    ARG(0) &= 0xFFFF;
    c->r[5] = (int32_t)ARG(0) < 17;
    int near16 = c->r[5] != 0;
    ARG(0) = (int32_t)ARG(0) < 33;
    if (near16) {
        ARG(0) = c->r[16];
        c->r[5] = 7; c->r[31] = 0x0893660Cu; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    int near32 = ARG(0) != 0;
    ARG(0) = c->r[16];
    if (near32) { c->r[5] = 6; c->r[31] = 0x08936624u; f_088616EC(c); }
    else { c->r[31] = 0x08936634u; f_08861848(c); }
    frame_s0_out(c);
}

/* (fighter): unless its +77 is set, +7 one up, in the air (+73 = 1), 0x0887C614 and its four speeds (+96,
 * +104, +100, +108) from the 16-byte record for its +78 at 0x08A7093C (+96 and +104 negated when its +11
 * is set); then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08938600, unless_77_c614_speeds_by_78) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x08938634u; f_0887C614(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 78);
        c->r[5] = 0x08A7093Cu;
        ARG(0) <<= 4;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        c->r[5] = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = c->r[5];
        c->r[5] = *W(ARG(0) + 8);
        c->r[6] = *B(c->r[16] + 11);
        *W(c->r[16] + 100) = c->r[5];
        ARG(0) = *W(ARG(0) + 12);
        *W(c->r[16] + 108) = ARG(0);
        if (c->r[6] != 0) {
            ARG(0) = *W(c->r[16] + 96);
            c->r[5] = *W(c->r[16] + 104);
            ARG(0) = 0 - ARG(0);
            *W(c->r[16] + 96) = ARG(0);
            ARG(0) = 0 - c->r[5];
            *W(c->r[16] + 104) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08938690u; f_08861848(c);
    frame_s0_out(c);
}

/* (obj): unless the byte at 0x092E124D or its owner's (+88) +127 is set, x (+16) by +96 and y (+20) by
 * +100, and while the bytes at 0x08E7594B and 0x08E75952 add up to more than zero 0x088219B0 and +4
 * one up once bit 7 of its +75 is set (else nothing more); then 0x08821424 (s0 kept, 0x20 frame). */
SFA_FUNC(08941DDC, drift_19b0_by_594b_1424) {
    c->r[29] -= 0x20;
    c->r[5] = 0x092E1228u;
    c->r[5] = (uint32_t)S8(c->r[5] + 37);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 88);
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(ARG(0) + 127);
        if (ARG(0) == 0) {
            ARG(0) = *W(c->r[16] + 16);
            c->r[5] = *W(c->r[16] + 96);
            c->r[6] = *W(c->r[16] + 20);
            ARG(0) += c->r[5];
            c->r[5] = *W(c->r[16] + 100);
            *W(c->r[16] + 16) = ARG(0);
            ARG(0) = c->r[6] + c->r[5];
            *W(c->r[16] + 20) = ARG(0);
            ARG(0) = 0x08E75910u;
            c->r[5] = (uint32_t)S8(ARG(0) + 59);
            ARG(0) = (uint32_t)S8(ARG(0) + 66);
            ARG(0) = c->r[5] + ARG(0);
            if (ARG(0) == 0) { frame_s0_out(c); return; }
            ARG(0) = c->r[16]; c->r[31] = 0x08941E50u; f_088219B0(c);
            ARG(0) = (uint32_t)S8(c->r[16] + 75);
            if ((int32_t)ARG(0) < 0) {
                ARG(0) = *B(c->r[16] + 4) + 1u;
                *B(c->r[16] + 4) = (uint8_t)ARG(0);
            }
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08941E70u; f_08821424(c);
    frame_s0_out(c);
}

/* (fighter): v0 = 1 when its +634 is clear and either (on the ground) 0x0886C9F0 and 0x0886C7E4 say so
 * (facing (+11) from +697) or (in the air, with +251 clear) 0x0886C2B4 does; then steps 1, 0, 8, 0,
 * +236 = 0xC and 0x0886DD68; else v0 = 0 (s0 kept, 0x20 frame). */
SFA_FUNC(0894FD28, try_start_8_c9f0_c7e4_or_c2b4) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 634);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int ok = 0;
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 251);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x0894FDC0u; f_0886C2B4(c);
                ok = c->r[2] != 0;
                ARG(0) = 1;
            }
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0894FD54u; f_0886C9F0(c);
            if (c->r[2] != 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x0894FD64u; f_0886C7E4(c);
                if (c->r[2] != 0) {
                    ARG(0) = (uint32_t)S8(c->r[16] + 697);
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                    ARG(0) = 1;
                    ok = 1;
                }
            }
        }
    }
    if (!ok) { c->r[2] = 0; frame_s0_out(c); return; }
    *B(c->r[16] + 4) = 1;
    ARG(0) = 8;
    *B(c->r[16] + 5) = 0;
    *B(c->r[16] + 6) = 8;
    ARG(0) = 0xC;
    *B(c->r[16] + 7) = 0;
    *B(c->r[16] + 236) = 0xC;
    ARG(0) = c->r[16]; c->r[31] = 0x0894FD9Cu; f_0886DD68(c);
    c->r[2] = 1;
    frame_s0_out(c);
}

void f_08961448(Cpu *c); void f_08864740(Cpu *c); void f_08861BCC(Cpu *c); void f_0896F62C(Cpu *c);

/* (fighter): 0x08861848 until bit 7 of its +75 is set; then +7 one up, its owner's (+92) +698 = 1,
 * 0x0886B144 (fighter, 0x4C), the owner's +541 cleared, its speeds set (+96 -0x20000, +100 0x44000, +104
 * 0, +108 -0x4800), in the air (+73 = 1) and 0x088616EC (fighter, 0xD) (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089558A4, by_75_owner_698_b144_4c_leap_16ec_d) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089558CCu; f_08861848(c);
    } else {
        ARG(0) = *B(c->r[16] + 7);
        c->r[17] = *W(c->r[16] + 92);
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[18] = 1;
        *B(c->r[17] + 698) = 1;
        ARG(0) = c->r[16];
        c->r[5] = 0x4C; c->r[31] = 0x089558F8u; f_0886B144(c);
        *B(c->r[17] + 541) = 0;
        *W(c->r[16] + 96) = 0xFFFE0000u;
        ARG(0) = 0x44000;
        *W(c->r[16] + 100) = 0x44000;
        ARG(0) = 0xFFFFB800u;
        *W(c->r[16] + 104) = 0;
        *W(c->r[16] + 108) = 0xFFFFB800u;
        *B(c->r[16] + 73) = (uint8_t)c->r[18];
        ARG(0) = c->r[16];
        c->r[5] = 0xD; c->r[31] = 0x0895592Cu; f_088616EC(c);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): with its +196 clear, 0x08961448 and once it is down to its floor (+132) it stands on it,
 * +196 one up, +73 cleared and 0x088616EC (fighter, 0x1C), else 0x08861848; with +196 set, its owner's
 * (+92) +543 = 5 and 0x08864740 when bit 7 of its +75 is set, else 0x0886DB2C and 0x08861848 (s0 kept,
 * 0x20 frame). */
SFA_FUNC(0895E56C, by_196_1448_land_16ec_1c_or_4740) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = *W(c->r[16] + 92);
    if (c->r[5] != 0) {
        c->r[5] = (uint32_t)S8(c->r[16] + 75);
        int clear = (int32_t)c->r[5] >= 0;
        c->r[5] = 5;
        if (!clear) {
            *B(ARG(0) + 543) = 5;
            ARG(0) = c->r[16]; c->r[31] = 0x0895E5F8u; f_08864740(c);
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x0895E608u; f_0886DB2C(c);
            ARG(0) = c->r[16]; c->r[31] = 0x0895E610u; f_08861848(c);
        }
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0895E590u; f_08961448(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0895E5D8u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = (uint32_t)S8(c->r[16] + 196);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 196) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16];
    c->r[5] = 0x1C; c->r[31] = 0x0895E5C8u; f_088616EC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848; then when its +77 is set, its owner's (+92) +599 = 1, +7 one up, +77 cleared, x
 * (+18) 0x50 its way (+11), its speeds set (+96 0x20000, +100 0x80000, +108 -0x8000), in the air (+73 =
 * 1) and 0x0886B144 (fighter, kind); then 0x08861BCC (s0, s1 kept, 0x20 frame). Two copies. */
static void if_77_owner_599_hop_b144_at(Cpu *c, uint32_t kind, const uint32_t *b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = b[0]; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    int none = ARG(0) == 0;
    ARG(0) = 1;
    if (!none) {
        *B(c->r[17] + 599) = 1;
        c->r[5] = *B(c->r[16] + 7);
        c->r[6] = *B(c->r[16] + 11);
        c->r[5] += 1;
        *B(c->r[16] + 7) = (uint8_t)c->r[5];
        *B(c->r[16] + 77) = 0;
        c->r[17] = (uint32_t)S16(c->r[16] + 18);
        c->r[5] = c->r[17] + (c->r[6] != 0 ? 0x50u : 0xFFFFFFB0u);
        *H(c->r[16] + 18) = (uint16_t)c->r[5];
        *W(c->r[16] + 96) = 0x20000;
        c->r[5] = 0x80000;
        c->r[6] = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0x80000;
        *W(c->r[16] + 108) = 0xFFFF8000u;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16];
        c->r[5] = kind; c->r[31] = b[1]; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = b[2]; f_08861BCC(c);
    tail_s0_s1(c);
}
SFA_FUNC(089695DC, if_77_owner_599_hop_b144_55) {
    static const uint32_t b[3] = { 0x089695F8u, 0x08969660u, 0x08969668u };
    if_77_owner_599_hop_b144_at(c, 0x55, b);
}
SFA_FUNC(08969C5C, if_77_owner_599_hop_b144_46) {
    static const uint32_t b[3] = { 0x08969C78u, 0x08969CE0u, 0x08969CE8u };
    if_77_owner_599_hop_b144_at(c, 0x46, b);
}

/* (fighter): 0x0896F62C; once y (+22) is down to its floor (+132, as unsigned halves), +7 one up, it
 * stands on it, +16 and +73 cleared, x (+18) the x of 0x08821330's answer + the half for its +337 at
 * 0x08A8DD54 and 0x0886163C (fighter, 0x37); before that 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(0896B094, f62c_land_by_1330_163c_37) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0896B0A8u; f_0896F62C(c);
    ARG(0) = (uint32_t)S16(c->r[16] + 132);
    c->r[5] = (uint32_t)S16(c->r[16] + 22);
    c->r[6] = ARG(0) & 0xFFFF;
    c->r[5] &= 0xFFFF;
    c->r[5] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x0896B128u; f_08861848(c); frame_s0_out(c); return; }
    c->r[5] = *B(c->r[16] + 7);
    *H(c->r[16] + 22) = (uint16_t)ARG(0);
    ARG(0) = c->r[5] + 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *H(c->r[16] + 20) = 0;
    *H(c->r[16] + 16) = 0;
    *B(c->r[16] + 73) = 0;
    ARG(0) = c->r[16]; c->r[31] = 0x0896B0E8u; f_08821330(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 337);
    c->r[6] = 0x08A8DD54u;
    ARG(0) += ARG(0);
    c->r[5] = (uint32_t)S16(c->r[2] + 18);
    ARG(0) += c->r[6];
    c->r[6] = (uint32_t)S16(ARG(0));
    ARG(0) = c->r[16];
    c->r[5] += c->r[6];
    *H(c->r[16] + 18) = (uint16_t)c->r[5];
    c->r[5] = 0x37; c->r[31] = 0x0896B118u; f_0886163C(c);
    frame_s0_out(c);
}

/* (fighter): 0x08861848 while its +77 is set; else in the air (+73 = 1), x (+16) by +96, y (+20) by +100
 * and +100 by +108, and once y (+22) is below its floor (+132), +73 cleared, +7 one up, it stands on it
 * and 0x08861674 (fighter, 0x1E); until then 0x08861848 (0x20 frame). */
SFA_FUNC(08972E48, arc_below_floor_1674_1e) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = 0x08972E64u; f_08861848(c); frame_out(c); return; }
    c->r[5] = *W(ARG(0) + 100);
    c->r[6] = *W(ARG(0) + 108);
    c->r[7] = *W(ARG(0) + 16);
    c->r[8] = 1;
    c->r[9] = *W(ARG(0) + 96);
    c->r[5] += c->r[6];
    *B(ARG(0) + 73) = 1;
    c->r[6] = *W(ARG(0) + 20);
    c->r[7] += c->r[9];
    *W(ARG(0) + 16) = c->r[7];
    c->r[6] += c->r[5];
    *W(ARG(0) + 20) = c->r[6];
    *W(ARG(0) + 100) = c->r[5];
    c->r[6] = (uint32_t)S16(ARG(0) + 22);
    c->r[5] = (uint32_t)S16(ARG(0) + 132);
    c->r[6] = (int32_t)c->r[6] < (int32_t)c->r[5];
    if (c->r[6] == 0) { c->r[31] = 0x08972EBCu; f_08861848(c); frame_out(c); return; }
    c->r[6] = *B(ARG(0) + 7);
    *B(ARG(0) + 73) = 0;
    c->r[6] += 1;
    *B(ARG(0) + 7) = (uint8_t)c->r[6];
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *H(ARG(0) + 20) = 0;
    c->r[5] = 0x1E; c->r[31] = 0x08972EE4u; f_08861674(c);
    frame_out(c);
}

void f_08978890(Cpu *c);

/* (fighter): 0x08862004; when it says so, +7 one up, +73 cleared, it stands on its floor (+132),
 * 0x0886E3CC (10, 0x14) for it and its owner (+92), the byte at 0x092E124B = 0x1E, 0x0887DD30 (fighter,
 * 0x5A), 0x088616EC (fighter, 0x1A) and 0x0886DDCC; otherwise 0x08978890 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08975CFC, f2004_land_e3cc_dd30_5a_16ec_1a) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x08975D18u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08975D28u; f_08978890(c); tail_s0_s1(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    *H(c->r[16] + 20) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x14; c->r[31] = 0x08975D58u; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x14; c->r[31] = 0x08975D68u; f_0886E3CC(c);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0x1E;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16]; c->r[5] = 0x5A; c->r[31] = 0x08975D84u; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0x1A; c->r[31] = 0x08975D90u; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08975D98u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08861848; then when its +77 is set, +7 one up, +100 = 0x7C000, +108 = -0x8000, +104
 * cleared and +96 = 0x3C000 with x (+18) up by 0x24 (both the other way when its +11 is set); then
 * 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08976460, f1848_if_77_hop_3c000_24) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x08976474u; f_08861848(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0x80000;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = 0x7C000;
        c->r[5] = 0xFFFF8000u;
        *W(c->r[16] + 100) = 0x7C000;
        *W(c->r[16] + 108) = 0xFFFF8000u;
        c->r[5] = *B(c->r[16] + 11);
        *W(c->r[16] + 104) = 0;
        ARG(0) = (uint32_t)S16(c->r[16] + 18);
        if (c->r[5] != 0) {
            c->r[5] = 0xFFFC4000u;
            ARG(0) -= 0x24;
        } else {
            c->r[5] = 0x3C000;
            ARG(0) += 0x24;
        }
        *W(c->r[16] + 96) = c->r[5];
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089764F0u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): x (+16) by +96; 0x08978890 until its +77 is set, then +7 one up, +74 = 0x16, +77 cleared,
 * in the air (+73 = 1), its speeds set (+96 0x50000, -0x50000 when its +11 is set; +100 0xA8000, +108
 * -0x8000), 0x08861848 and 0x0886DDCC (s0 kept, 0x20 frame). */
SFA_FUNC(08977578, slide_8890_or_leap_a8000) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 16);
    c->r[6] = *W(ARG(0) + 96);
    c->r[7] = (uint32_t)S8(ARG(0) + 77);
    c->r[5] += c->r[6];
    *W(ARG(0) + 16) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[7] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x089775A8u; f_08978890(c); frame_s0_out(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = 0x16;
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 74) = 0x16;
    ARG(0) = 1;
    *B(c->r[16] + 77) = 0;
    *B(c->r[16] + 73) = 1;
    c->r[5] = *B(c->r[16] + 11);
    ARG(0) = c->r[5] != 0 ? 0xFFFB0000u : 0x50000u;
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = 0xA8000;
    c->r[5] = 0xFFFF8000u;
    *W(c->r[16] + 100) = 0xA8000;
    *W(c->r[16] + 108) = 0xFFFF8000u;
    ARG(0) = c->r[16]; c->r[31] = 0x08977600u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x08977608u; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): 0x08862004; when it says so, +7 one up, +73 cleared, it stands on its floor (+132), the
 * byte at 0x092E124B = 0x1E, 0x0886E3CC (10, 0x14) for it and its owner (+92), 0x0887DD30 (fighter,
 * 0x36), 0x088616EC (fighter, 0x46) and 0x0886DDCC; otherwise 0x08978890 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08977618, f2004_land_e3cc_dd30_36_16ec_46) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = *W(c->r[16] + 92); c->r[31] = 0x08977634u; f_08862004(c);
    if (c->r[2] == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08977644u; f_08978890(c); tail_s0_s1(c); return; }
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S16(c->r[16] + 132);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *B(c->r[16] + 73) = 0;
    *H(c->r[16] + 22) = (uint16_t)c->r[5];
    c->r[5] = 0x092E0000u;
    *H(c->r[16] + 20) = 0;
    ARG(0) = 0x1E;
    c->r[5] += 0x1228;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0x14; c->r[31] = 0x08977684u; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0x14; c->r[31] = 0x08977694u; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[5] = 0x36; c->r[31] = 0x089776A0u; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0x46; c->r[31] = 0x089776ACu; f_088616EC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089776B4u; f_0886DDCC(c);
    tail_s0_s1(c);
}

/* (fighter): 0x08864740 when bit 7 of its +75 is set; else 0x08861848 until its +77 is set, then +77
 * cleared, 0x0887DD30 (fighter, 0x32), 0x0886B144 (fighter, 0x25), the byte at 0x092E124B = 0x1E,
 * 0x08861848 and 0x0886E3CC (10, 0xF) for it and its owner (+92) (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08978048, by_75_4740_or_77_dd30_b144_25) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *W(ARG(0) + 92);
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    c->r[5] &= 0x80;
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x08978074u; f_08864740(c); tail_s0_s1(c); return; }
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) == 0) { ARG(0) = c->r[16]; c->r[31] = 0x08978090u; f_08861848(c); tail_s0_s1(c); return; }
    *B(c->r[16] + 77) = 0;
    ARG(0) = c->r[16]; c->r[5] = 0x32; c->r[31] = 0x089780A4u; f_0887DD30(c);
    ARG(0) = c->r[16]; c->r[5] = 0x25; c->r[31] = 0x089780B0u; f_0886B144(c);
    c->r[5] = 0x092E1228u;
    ARG(0) = 0x1E;
    *B(c->r[5] + 35) = 0x1E;
    ARG(0) = c->r[16]; c->r[31] = 0x089780C8u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[5] = 0xA; c->r[6] = 0xF; c->r[31] = 0x089780D8u; f_0886E3CC(c);
    ARG(0) = c->r[17]; c->r[5] = 0xA; c->r[6] = 0xF; c->r[31] = 0x089780E8u; f_0886E3CC(c);
    tail_s0_s1(c);
}

/* (fighter): unless its +77 is set, +237 cleared, +7 one up, 0x0886E294, +573 the byte at 0x08A946AC for
 * its +194 (index 3 unless its +81 is set), in the air (+73 = 1) and +96, +104 the pair of words for
 * +194 at 0x08A946B0; then 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08986790, unless_77_e294_573_leap_by_194) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *B(c->r[16] + 7);
        *B(c->r[16] + 237) = 0;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16]; c->r[31] = 0x089867C0u; f_0886E294(c);
        c->r[6] = (uint32_t)S8(c->r[16] + 81);
        c->r[5] = 3;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        if (c->r[6] != 0) c->r[5] = ARG(0);
        c->r[6] = 0x08A946ACu;
        c->r[5] += c->r[6];
        c->r[5] = (uint32_t)S8(c->r[5]);
        ARG(0) <<= 1;
        *B(c->r[16] + 573) = (uint8_t)c->r[5];
        c->r[5] = 0x08A90000u;
        c->r[6] = 1;
        ARG(0) <<= 2;
        c->r[5] += 0x46B0;
        *B(c->r[16] + 73) = 1;
        ARG(0) += c->r[5];
        c->r[5] = *W(ARG(0));
        *W(c->r[16] + 96) = c->r[5];
        ARG(0) = *W(ARG(0) + 4);
        *W(c->r[16] + 104) = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0898681Cu; f_08861848(c);
    frame_s0_out(c);
}

void f_089885CC(Cpu *c); void f_08995134(Cpu *c); void f_08999370(Cpu *c); void f_08821368(Cpu *c);

/* (obj): by its owner's (+88) steps (+4, +5): at 1, 4, or at 1, 0, 7 (+6), 0x0882196C (obj, the script
 * for the owner's +77 + 2 at 0x08A92D68); otherwise 0x089885CC (0x20 frame). */
SFA_FUNC(08988C1C, by_owner_steps_196c_or_85cc) {
    c->r[29] -= 0x20;
    c->r[7] = *W(ARG(0) + 88);
    c->r[6] = (uint32_t)S8(c->r[7] + 77);
    c->r[5] = *B(c->r[7] + 4);
    c->r[8] = *B(c->r[7] + 5);
    c->r[5] <<= 8;
    c->r[5] |= c->r[8];
    c->r[8] = 0x104;
    *W(c->r[29] + 16) = c->r[31];
    int s14 = c->r[5] == c->r[8];
    c->r[6] += 2;
    if (s14) {
        c->r[5] = c->r[6] << 2;
        c->r[6] = 0x08A92D68u;
        c->r[5] += c->r[6];
        c->r[5] = *W(c->r[5]); c->r[31] = 0x08988C60u; f_0882196C(c);
        frame_out(c);
        return;
    }
    c->r[8] = 0x100;
    if (c->r[5] != c->r[8]) { c->r[31] = 0x08988C80u; f_089885CC(c); frame_out(c); return; }
    c->r[5] = *B(c->r[7] + 6);
    c->r[7] = 7;
    int s7 = c->r[5] == c->r[7];
    c->r[5] = c->r[6] << 2;
    if (!s7) { c->r[31] = 0x08988CA0u; f_089885CC(c); frame_out(c); return; }
    c->r[6] = 0x08A92D68u;
    c->r[5] += c->r[6];
    c->r[5] = *W(c->r[5]); c->r[31] = 0x08988CC0u; f_0882196C(c);
    frame_out(c);
}

/* (fighter): when its +10 is set, +7 one up, +1 = 1, placed 0x24 (0x15C with its +337 set) past the x of
 * 0x08821330's answer and 0x58 above its floor (+132), its speeds set (+96 0x18000, +100 0x30000, +108
 * -0x4445), in the air (+73 = 1) and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(089895D0, by_10_place_by_1330_hop) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 10);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 1;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 1) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x08989604u; f_08821330(c);
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        ARG(0) = (uint32_t)S16(c->r[2] + 18);
        ARG(0) += c->r[5] != 0 ? 0x15C : 0x24;
        *H(c->r[16] + 18) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[16] + 132);
        c->r[5] = 0x20000;
        ARG(0) += 0x58;
        *H(c->r[16] + 22) = (uint16_t)ARG(0);
        ARG(0) = 0x18000;
        *W(c->r[16] + 96) = 0x18000;
        ARG(0) = 0x30000;
        c->r[5] = 0xFFFFBBBBu;
        *W(c->r[16] + 100) = 0x30000;
        ARG(0) = 1;
        *W(c->r[16] + 108) = 0xFFFFBBBBu;
        *B(c->r[16] + 73) = 1;
        ARG(0) = c->r[16]; c->r[31] = 0x0898965Cu; f_08861848(c);
    }
    frame_s0_out(c);
}

/* (obj): new objects 0x08822EAC (0x22, 1) and (0x22, 2) owned by it (+88) with its +86, +164 and +148,
 * kept at +0x70 (on its floor) and +0x74 (s0 kept, 0x20 frame). */
SFA_FUNC(0898DB18, spawn_22_pair_70_74) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x22;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 1; c->r[31] = 0x0898DB34u; f_08822EAC(c);
    ARG(0) = c->r[2];
    if (ARG(0) != 0) {
        c->r[5] = *H(c->r[16] + 86);
        *H(ARG(0) + 86) = (uint16_t)c->r[5];
        c->r[5] = *W(c->r[16] + 164);
        *W(ARG(0) + 164) = c->r[5];
        c->r[5] = *W(c->r[16] + 148);
        *W(ARG(0) + 88) = c->r[16];
        *W(ARG(0) + 148) = c->r[5];
        c->r[5] = c->r[16] + 0x70;
        c->r[6] = (uint32_t)S16(c->r[16] + 132);
        *W(c->r[5]) = ARG(0);
        *H(ARG(0) + 22) = (uint16_t)c->r[6];
        ARG(0) = 0x22;
        c->r[5] = 2; c->r[31] = 0x0898DB78u; f_08822EAC(c);
        ARG(0) = c->r[2];
        if (ARG(0) != 0) {
            c->r[5] = *H(c->r[16] + 86);
            c->r[6] = c->r[16] + 0x74;
            *H(ARG(0) + 86) = (uint16_t)c->r[5];
            c->r[5] = *W(c->r[16] + 164);
            *W(ARG(0) + 164) = c->r[5];
            c->r[5] = *W(c->r[16] + 148);
            *W(ARG(0) + 88) = c->r[16];
            *W(ARG(0) + 148) = c->r[5];
            *W(c->r[6]) = ARG(0);
        }
    }
    frame_s0_out(c);
}

/* (fighter): step 4 (+6; 3 when it has a link +600), +82 = 0x3C, +197 = -1, +96 = 0x258, +196 the byte at
 * 0x08A968EC (+0x10 with a link) for +692 less one (for 0x08821368 & 0xF when +692 is clear) and
 * 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08992B54, step_4_196_by_692_68ec) {
    c->r[29] -= 0x20;
    c->r[5] = 4;
    c->r[6] = 0x3C;
    *B(ARG(0) + 6) = 4;
    c->r[5] = 0xFFFFFFFFu;
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 197) = 0xFF;
    c->r[6] = 0x258;
    c->r[5] = *W(ARG(0) + 600);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(ARG(0) + 96) = 0x258;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 3;
        *B(c->r[16] + 6) = 3;
        c->r[17] = 0x10;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692) - 1;
    int set = (int32_t)ARG(0) >= 0;
    c->r[5] = 0x08A90000u;
    if (!set) {
        c->r[31] = 0x08992BB8u; f_08821368(c);
        ARG(0) = c->r[2] & 0xF;
        c->r[5] = 0x08A90000u;
    }
    ARG(0) = c->r[17] + ARG(0);
    c->r[5] += 0x68EC;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    *B(c->r[16] + 196) = (uint8_t)c->r[5]; c->r[31] = 0x08992BDCu; f_08861848(c);
    tail_s0_s1(c);
}

/* (obj, owner): +4 one up, it takes the owner's +24, +12, +13, +11, +14, +38, x (+18), floor (+132, as
 * its y +22), +86 (its +337) and +164, then the handler for its +3 at 0x08A96938 called with (obj,
 * owner) (0x20 frame). */
SFA_FUNC(089931A4, copy_owner_handler_by_3) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 4) + 1u;
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    c->r[6] = *H(c->r[5] + 24);
    *H(ARG(0) + 24) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 12);
    *B(ARG(0) + 12) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 13);
    *B(ARG(0) + 13) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 11);
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[6] = *B(c->r[5] + 14);
    *B(ARG(0) + 14) = (uint8_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 38);
    *H(ARG(0) + 38) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 18);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S16(c->r[5] + 132);
    *H(ARG(0) + 22) = (uint16_t)c->r[6];
    c->r[6] = (uint32_t)S8(c->r[5] + 337);
    c->r[7] = *B(ARG(0) + 3);
    *H(ARG(0) + 86) = (uint16_t)c->r[6];
    c->r[6] = *W(c->r[5] + 164);
    *W(ARG(0) + 164) = c->r[6];
    c->r[6] = 0x08A96938u;
    c->r[7] <<= 2;
    c->r[6] = c->r[7] + c->r[6];
    c->r[6] = *W(c->r[6]);
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08993230u; rt_call_indirect(c, c->r[6]);
    frame_out(c);
}

/* (fighter): 0x08995134 when its +77 and +123 are both set; else +123 cleared (+96, +104 cleared once +96
 * is below zero), then once it is falling (+100 below zero) +7 one up, +96 = 0x8000, +104 cleared and
 * 0x088616EC (fighter, 6 + +194), until then 0x08999370 and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(08996378, by_77_123_5134_or_fall_16ec_6) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 123);
        if (ARG(0) != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089963A4u; f_08995134(c); frame_s0_out(c); return; }
    }
    ARG(0) = *W(c->r[16] + 96);
    *B(c->r[16] + 123) = 0;
    if ((int32_t)ARG(0) < 0) {
        *W(c->r[16] + 96) = 0;
        *W(c->r[16] + 104) = 0;
    }
    ARG(0) = *W(c->r[16] + 100);
    if ((int32_t)ARG(0) >= 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x08996408u; f_08999370(c);
        ARG(0) = c->r[16]; c->r[31] = 0x08996410u; f_08861848(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = *B(c->r[16] + 7);
    c->r[6] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) += 1;
    c->r[5] = 0x8000;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[16] + 96) = 0x8000;
    c->r[5] = c->r[6] + 6;
    *W(c->r[16] + 104) = 0;
    c->r[5] &= 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x089963F8u; f_088616EC(c);
    frame_s0_out(c);
}

void f_08863114(Cpu *c); void f_0886CA2C(Cpu *c); void f_08861674(Cpu *c); void f_0886D678(Cpu *c);
void f_08881F70(Cpu *c); void f_0886C9F0(Cpu *c); void f_0886C7E4(Cpu *c); void f_0886DD68(Cpu *c);
void f_0886C2B4(Cpu *c); void f_089B2A64(Cpu *c); void f_0886163C(Cpu *c);

/* The same as 0x08992B54 with its table at 0x08A98AEC (s0, s1 kept, 0x20 frame). */
SFA_FUNC(08998EA4, step_4_196_by_692_8aec) {
    c->r[29] -= 0x20;
    *B(ARG(0) + 6) = 4;
    c->r[6] = 0x3C;
    c->r[5] = 0xFFFFFFFFu;
    *H(ARG(0) + 82) = 0x3C;
    *B(ARG(0) + 197) = 0xFF;
    c->r[6] = 0x258;
    c->r[5] = *W(ARG(0) + 600);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = 0;
    *W(ARG(0) + 96) = 0x258;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = 3;
        *B(c->r[16] + 6) = 3;
        c->r[17] = 0x10;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 692) - 1;
    int set = (int32_t)ARG(0) >= 0;
    c->r[5] = 0x08AA0000u;
    if (!set) {
        c->r[31] = 0x08998F08u; f_08821368(c);
        ARG(0) = c->r[2] & 0xF;
        c->r[5] = 0x08AA0000u;
    }
    ARG(0) = c->r[17] + ARG(0);
    c->r[5] -= 0x7514;
    ARG(0) += c->r[5];
    c->r[5] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[16];
    *B(c->r[16] + 196) = (uint8_t)c->r[5]; c->r[31] = 0x08998F2Cu; f_08861848(c);
    tail_s0_s1(c);
}

/* (fighter): +696 = 1; at its first step (+7 clear) +7 one up, it faces its +697 (+11), +235 = 1,
 * 0x08863114, 0x0886CA2C (fighter, the step for +194) and 0x08861674 (fighter, that step + 0xC, + 3 more
 * with +193 set); else 0x0886D678 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0899AE24, first_step_ca2c_1674_or_d678) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = *B(c->r[16] + 7);
    ARG(0) = 1;
    *W(c->r[29] + 24) = c->r[31];
    *B(c->r[16] + 696) = 1;
    if (c->r[17] != 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x0899AEB4u; f_0886D678(c);
        tail_s0_s1(c);
        return;
    }
    c->r[5] = c->r[17] + 1;
    c->r[6] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *B(c->r[16] + 11) = (uint8_t)c->r[6];
    *B(c->r[16] + 235) = 1;
    ARG(0) = c->r[16]; c->r[31] = 0x0899AE64u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194) << 24;
    ARG(0) = c->r[16];
    c->r[17] = (uint32_t)((int32_t)c->r[5] >> 24) & 0xFFFF;
    c->r[5] = c->r[17]; c->r[31] = 0x0899AE80u; f_0886CA2C(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 193);
    if (ARG(0) != 0) c->r[17] = (c->r[17] + 3) & 0xFFFF;
    c->r[5] = (c->r[17] + 0xC) & 0xFFFF;
    ARG(0) = c->r[16]; c->r[31] = 0x0899AEA4u; f_08861674(c);
    tail_s0_s1(c);
}

/* (obj): unless bit 0 or 1 of the byte at 0x08E75930 is set, for two of 0x08881F70's answers (s2 = 2,
 * then 1, while there is one) its x (+18) moved by the half for s2 at 0x08A9E91A, the other way when the
 * obj faces right (+11) (s0..s2 kept, 0x20 frame). */
SFA_FUNC(089A85AC, nudge_1f70_two_by_e91a) {
    c->r[29] -= 0x20;
    c->r[5] = *B(0x08E75930u);
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = c->r[5] & 3;
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[17] = 0x08AA0000u;
    if (ARG(0) == 0) {
        c->r[18] = 2;
        c->r[17] = 0x08A9E91Au;
        do {
            ARG(0) = c->r[16]; c->r[31] = 0x089A85ECu; f_08881F70(c);
            c->r[6] = c->r[2];
            ARG(0) = c->r[18] + c->r[18];
            if (c->r[6] == 0) break;
            c->r[5] = (uint32_t)S16(ARG(0) + c->r[17]);
            c->r[7] = *B(c->r[16] + 11);
            ARG(0) = (uint32_t)S16(c->r[6] + 18);
            if (c->r[7] != 0) { c->r[5] = 0 - c->r[5]; }
            ARG(0) += c->r[5];
            c->r[5] = c->r[18] - 1;
            c->r[18] = (uint32_t)((int32_t)(c->r[5] << 16) >> 16);
            *H(c->r[6] + 18) = (uint16_t)ARG(0);
        } while ((int32_t)c->r[18] > 0);
    }
    for (int k = 0; k < 3; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}

/* (fighter): 0 when its +634 is set; else on the ground (+73 clear) after 0x0886C9F0 and 0x0886C7E4 both
 * answer it faces its +697 (+11), or in the air with +251 clear after 0x0886C2B4 answers, it goes to
 * step 1, 0, 8, 0 (+4..+7), +236 = 0xF, 0x0886DD68 and 1; otherwise 0 (s0 kept, 0x20 frame). */
SFA_FUNC(089AA83C, try_step_1_0_8_dd68) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 634);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    int go = 0;
    if (c->r[5] == 0) {
        ARG(0) = (uint32_t)S8(c->r[16] + 73);
        if (ARG(0) != 0) {
            ARG(0) = (uint32_t)S8(c->r[16] + 251);
            if (ARG(0) == 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x089AA8D4u; f_0886C2B4(c);
                go = c->r[2] != 0;
                ARG(0) = 1;
            }
        } else {
            ARG(0) = c->r[16]; c->r[31] = 0x089AA868u; f_0886C9F0(c);
            if (c->r[2] != 0) {
                ARG(0) = c->r[16]; c->r[31] = 0x089AA878u; f_0886C7E4(c);
                if (c->r[2] != 0) {
                    ARG(0) = (uint32_t)S8(c->r[16] + 697);
                    *B(c->r[16] + 11) = (uint8_t)ARG(0);
                    ARG(0) = 1;
                    go = 1;
                }
            }
        }
    }
    if (go) {
        *B(c->r[16] + 4) = 1;
        ARG(0) = 8;
        *B(c->r[16] + 5) = 0;
        *B(c->r[16] + 6) = 8;
        ARG(0) = 0xF;
        *B(c->r[16] + 7) = 0;
        *B(c->r[16] + 236) = 0xF;
        ARG(0) = c->r[16]; c->r[31] = 0x089AA8B0u; f_0886DD68(c);
        c->r[2] = 1;
    } else {
        c->r[2] = 0;
    }
    frame_s0_out(c);
}

/* (obj): 0x08861848; when its +77 is set, +7 = 3, y (+22) 0x28 up, +77 cleared and +82 = 0xA; then x
 * (+16) by +96 its way (+11), +96 by +104, y (+20) by +100 and +100 by +108 (s0 kept, 0x20 frame). */
SFA_FUNC(089AD928, after_1848_by_77_rise_then_move) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089AD93Cu; f_08861848(c);
    c->r[6] = (uint32_t)S8(c->r[16] + 77);
    c->r[5] = *W(c->r[16] + 16);
    ARG(0) = *W(c->r[16] + 96);
    if (c->r[6] != 0) {
        c->r[6] = (uint32_t)S16(c->r[16] + 22);
        c->r[7] = 3;
        *B(c->r[16] + 7) = 3;
        c->r[6] += 0x28;
        *H(c->r[16] + 22) = (uint16_t)c->r[6];
        c->r[6] = 0xA;
        *B(c->r[16] + 77) = 0;
        *H(c->r[16] + 82) = 0xA;
    }
    c->r[6] = *B(c->r[16] + 11);
    if (c->r[6] != 0) {
        c->r[5] += ARG(0);
    } else {
        c->r[6] = 0 - ARG(0);
        c->r[5] += c->r[6];
    }
    c->r[6] = *W(c->r[16] + 104);
    c->r[7] = *W(c->r[16] + 20);
    *W(c->r[16] + 16) = c->r[5];
    ARG(0) += c->r[6];
    c->r[5] = *W(c->r[16] + 100);
    *W(c->r[16] + 96) = ARG(0);
    ARG(0) = *W(c->r[16] + 108);
    c->r[6] = c->r[7] + c->r[5];
    *W(c->r[16] + 20) = c->r[6];
    ARG(0) = c->r[5] + ARG(0);
    *W(c->r[16] + 100) = ARG(0);
    frame_s0_out(c);
}

/* (fighter): +7 one up, x (+18) 0xA0 its +337 way, 0x089B2A64 (fighter, 2) and (fighter, 3), +82 = 0x20,
 * +108 the x of 0x08821330's answer, 0x0887C408 (fighter, +337, 0x207), +1 = 1 and 0x0886163C (fighter,
 * 0x40) (s0 kept, 0x20 frame). */
SFA_FUNC(089AFFAC, shift_a0_2a64_c408_207_163c_40) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) += 1;
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = (uint32_t)S16(c->r[16] + 18);
    ARG(0) += c->r[5] != 0 ? 0xA0u : 0xFFFFFF60u;
    *H(c->r[16] + 18) = (uint16_t)ARG(0);
    ARG(0) = c->r[16];
    c->r[5] = 2; c->r[31] = 0x089AFFF4u; f_089B2A64(c);
    ARG(0) = c->r[16];
    c->r[5] = 3; c->r[31] = 0x089B0000u; f_089B2A64(c);
    ARG(0) = 0x20;
    c->r[5] = c->r[16] + 0x52;
    *B(c->r[5]) = 0x20;
    ARG(0) = c->r[16]; c->r[31] = 0x089B0014u; f_08821330(c);
    ARG(0) = (uint32_t)S16(c->r[2] + 18);
    c->r[5] = c->r[16] + 0x6C;
    *H(c->r[5]) = (uint16_t)ARG(0);
    c->r[5] = (uint32_t)S8(c->r[16] + 337);
    ARG(0) = c->r[16];
    c->r[6] = 0x207; c->r[31] = 0x089B0030u; f_0887C408(c);
    ARG(0) = 1;
    *B(c->r[16] + 1) = 1;
    ARG(0) = c->r[16];
    c->r[5] = 0x40; c->r[31] = 0x089B0044u; f_0886163C(c);
    frame_s0_out(c);
}

void f_088D3EC0(Cpu *c); void f_0886B144(Cpu *c); void f_0886DB2C(Cpu *c); void f_0886DDCC(Cpu *c);
void f_088D34F4(Cpu *c); void f_088616EC(Cpu *c); void f_08821044(Cpu *c); void f_088215C4(Cpu *c);

/* (fighter): 0x088D3EC0; when its +77 is set, +77 cleared, 0x0886B144 (fighter, 0x53) and +262 cleared;
 * then with +76 set, +7 one up, in the air (+73 = 1) and its speeds set (+96 0x30000, the other way when
 * it faces right (+11), +104 0, +100 0x40000, +108 -0x6000), else 0x0886DB2C; then 0x0886DDCC (s0 kept,
 * 0x20 frame). */
SFA_FUNC(089BA8B4, d3ec0_by_76_leap_or_db2c_ddcc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x089BA8C8u; f_088D3EC0(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 77);
    if (ARG(0) != 0) {
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[16];
        c->r[5] = 0x53; c->r[31] = 0x089BA8E4u; f_0886B144(c);
        *B(c->r[16] + 262) = 0;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 76);
    if (ARG(0) == 0) {
        ARG(0) = c->r[16]; c->r[31] = 0x089BA944u; f_0886DB2C(c);
    } else {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 73) = 1;
        *W(c->r[16] + 96) = 0x30000;
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x40000;
        *W(c->r[16] + 100) = 0x40000;
        c->r[5] = 0xFFFFA000u;
        ARG(0) = *B(c->r[16] + 11);
        *W(c->r[16] + 108) = 0xFFFFA000u;
        if (ARG(0) != 0) {
            ARG(0) = 0 - *W(c->r[16] + 96);
            *W(c->r[16] + 96) = ARG(0);
        }
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089BA94Cu; f_0886DDCC(c);
    frame_s0_out(c);
}

/* (fighter): +7 one up, 0x088D34F4 (fighter, 4), 0x08837098, its speeds cleared (+96 -0x30000 down (+100)
 * when +194 is 0 to 2), 0x088616EC (fighter, +194 + 0x15) and +262 = 1 (s0 kept, 0x20 frame). */
SFA_FUNC(089C82CC, d34f4_7098_stop_16ec_by_194) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7) + 1u;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = 4; c->r[31] = 0x089C82F0u; f_088D34F4(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089C82F8u; f_08837098(c);
    *W(c->r[16] + 96) = 0;
    *W(c->r[16] + 104) = 0;
    *W(c->r[16] + 100) = 0;
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    *W(c->r[16] + 108) = 0;
    if ((int32_t)ARG(0) >= 0 && (int32_t)ARG(0) < 3) {
        c->r[5] = 0xFFFD0000u;
        *W(c->r[16] + 100) = 0xFFFD0000u;
    }
    c->r[5] = ARG(0) + 0x15;
    ARG(0) = c->r[16]; c->r[31] = 0x089C8360u; f_088616EC(c);
    ARG(0) = 1;
    *B(c->r[16] + 262) = 1;
    frame_s0_out(c);
}

/* (angle, length): the cosine of a 32-step angle (its low five bits) scaled to the length, from the
 * quarter-wave of halves at 0x08AB5F98 (0xFFFF = 1); negative from step 8 to step 23. */
SFA_FUNC(089CB50C, cosine_32_by_5f98) {
    ARG(0) &= 0x1F;
    int32_t a = (int32_t)ARG(0);
    if (a < 9) c->r[6] = (uint32_t)a;
    else if (a < 17) c->r[6] = (uint32_t)(16 - a);
    else if (a < 25) c->r[6] = (uint32_t)(a & 0xF);
    else c->r[6] = (uint32_t)(32 - a);
    c->r[6] = *H(0x08AB5F98u + c->r[6] * 2);
    c->r[7] = 0xFFFF;
    { int64_t m = (int64_t)(int32_t)c->r[6] * (int32_t)c->r[5]; c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[5] = c->lo;
    DIV(c, c->r[5], c->r[7]);
    c->r[5] = a < 8;
    c->r[2] = c->lo;
    ARG(0) = a < 24;
    if (c->r[5] == 0 && ARG(0) != 0) c->r[2] = 0 - c->r[2];
}

/* (obj): +82 one up and a shake by its +137 and +138 (turned the other way on even counts) added to the
 * halves at 0x0951F9F6 and 0x0951FA8E and to the y (+22) of the objects at 0x092E88A0 and 0x092E8940. */
SFA_FUNC(089CE39C, shake_by_137_138) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82) + 1;
    c->r[6] = (uint32_t)S8(ARG(0) + 137);
    *H(ARG(0) + 82) = (uint16_t)c->r[5];
    c->r[7] = (uint32_t)S8(ARG(0) + 138);
    c->r[5] = c->r[6] << 24;
    c->r[6] = c->r[7] << 24;
    c->r[7] = (uint32_t)S16(ARG(0) + 82);
    ARG(0) = (uint32_t)((int32_t)c->r[6] >> 24);
    c->r[6] = c->r[7] & 1;
    c->r[5] = (uint32_t)((int32_t)c->r[5] >> 24);
    if (c->r[6] == 0) {
        c->r[5] = (uint32_t)((int32_t)((0 - c->r[5]) << 16) >> 16);
        ARG(0) = (uint32_t)((int32_t)((0 - ARG(0)) << 16) >> 16);
    }
    c->r[6] = 0x0951F950u;
    c->r[7] = (uint32_t)S16(c->r[6] + 166);
    c->r[8] = (uint32_t)S16(c->r[6] + 318);
    c->r[7] += c->r[5];
    c->r[9] = 0x092E88A0u;
    *H(c->r[6] + 166) = (uint16_t)c->r[7];
    c->r[7] = c->r[8] + ARG(0);
    c->r[8] = (uint32_t)S16(c->r[9] + 22);
    *H(c->r[6] + 318) = (uint16_t)c->r[7];
    c->r[6] = 0x092E8940u;
    c->r[7] = (uint32_t)S16(c->r[6] + 22);
    c->r[5] = c->r[8] + c->r[5];
    *H(c->r[9] + 22) = (uint16_t)c->r[5];
    ARG(0) = c->r[7] + ARG(0);
    *H(c->r[6] + 22) = (uint16_t)ARG(0);
}

/* (obj, timer): step 2 (+4) once the timer's count (+2) reaches the obj's +119; else at +5 clear, before
 * its +120 only 0x088215C4, from there +5 = 1; with +5 set, 0x08821044, 0x08821AA8 and 0x088215C4 (s0
 * kept, 0x20 frame). */
SFA_FUNC(089CF704, by_count_119_120_1044_1aa8_15c4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[6] = *B(c->r[16] + 119);
    ARG(0) = (uint32_t)S16(c->r[5] + 2);
    c->r[5] = (uint32_t)((int32_t)((c->r[6] & 0xFF) << 16) >> 16);
    c->r[5] = (int32_t)ARG(0) < (int32_t)c->r[5];
    *W(c->r[29] + 20) = c->r[31];
    if (c->r[5] == 0) {
        ARG(0) = 2;
        *B(c->r[16] + 4) = 2;
        frame_s0_out(c);
        return;
    }
    c->r[5] = *B(c->r[16] + 5);
    if (c->r[5] == 0) {
        c->r[6] = (uint32_t)((int32_t)((*B(c->r[16] + 120) & 0xFF) << 16) >> 16);
        int before = (int32_t)ARG(0) < (int32_t)c->r[6];
        ARG(0) = c->r[5] + 1;
        if (before) {
            ARG(0) = c->r[16]; c->r[31] = 0x089CF788u; f_088215C4(c);
            frame_s0_out(c);
            return;
        }
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x089CF768u; f_08821044(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089CF770u; f_08821AA8(c);
    ARG(0) = c->r[16]; c->r[31] = 0x089CF778u; f_088215C4(c);
    frame_s0_out(c);
}

/* (obj, timer): step 2 (+4) once the timer's count (+2) reaches the obj's +119; before that 0x088215C4,
 * the handler for its +5 (below 4) at 0x08AB68E0 called with (obj, timer), and 0x08821AA8 from +5 = 2
 * (s0, s1 kept, 0x20 frame). */
SFA_FUNC(089D7BB0, by_count_119_15c4_handler_68e0) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 119);
    c->r[7] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = (uint32_t)((int32_t)((c->r[6] & 0xFF) << 16) >> 16);
    *W(c->r[29] + 20) = c->r[17];
    c->r[6] = (int32_t)c->r[7] < (int32_t)c->r[6];
    c->r[17] = ARG(0);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = c->r[5];
    if (c->r[6] == 0) {
        ARG(0) = 2;
        *B(c->r[17] + 4) = 2;
        tail_s0_s1(c);
        return;
    }
    ARG(0) = c->r[17]; c->r[31] = 0x089D7BECu; f_088215C4(c);
    ARG(0) = *B(c->r[17] + 5);
    c->r[5] = (int32_t)ARG(0) < 4;
    int in = c->r[5] != 0;
    c->r[5] = 0x08AB0000u;
    if (in) {
        ARG(0) <<= 2;
        c->r[5] += 0x68E0;
        ARG(0) += c->r[5];
        c->r[6] = *W(ARG(0));
        ARG(0) = c->r[17];
        c->r[5] = c->r[16]; c->r[31] = 0x089D7C18u; rt_call_indirect(c, c->r[6]);
        ARG(0) = *B(c->r[17] + 5);
    }
    ARG(0) = (int32_t)ARG(0) < 2;
    if (ARG(0) == 0) { ARG(0) = c->r[17]; c->r[31] = 0x089D7C30u; f_08821AA8(c); }
    tail_s0_s1(c);
}

void f_089E11C8(Cpu *c); void f_08812F90(Cpu *c);

/* (n): 0x089E11C8 (0x092DF980, the 0x20 bytes for n at 0x08ACBF00, 0x10), and for n 20 and 0x29 also
 * (0x092DF9A0, 0x08ACC440 or 0x08ACC460, 0x10); then the word at 0x092E0980 = 1 (s0, s1 kept, 0x20
 * frame). */
SFA_FUNC(089DA230, copy_palette_by_n_bf00) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[17];
    c->r[17] = ARG(0) & 0xFFFF;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x092DF980u;
    c->r[5] = (c->r[17] << 5) + 0x08ACBF00u;
    ARG(0) = c->r[16];
    *W(c->r[29] + 24) = c->r[31];
    c->r[6] = 0x10; c->r[31] = 0x089DA268u; f_089E11C8(c);
    int32_t n = (int32_t)c->r[17];
    if (n == 20) {
        ARG(0) = c->r[16] + 0x20;
        c->r[6] = 0x10;
        c->r[5] = 0x08ACC440u; c->r[31] = 0x089DA294u; f_089E11C8(c);
    } else if (n == 0x29) {
        ARG(0) = c->r[16] + 0x20;
        c->r[6] = 0x10;
        c->r[5] = 0x08ACC460u; c->r[31] = 0x089DA2BCu; f_089E11C8(c);
    }
    ARG(0) = 1;
    c->r[5] = 0x092E0000u;
    *W(0x092E0980u) = 1;
    tail_s0_s1(c);
}

/* (): the two fighters at 0x092E3EA0 and 0x092E4338 set up as sides 0 and 1 (+2, +337, +122) and each
 * other's opponent (+92), the four at 0x092E3EA0 + 0x498 * k given their blocks (+416) at 0x0951CE68,
 * 0x0951D910, 0x0951E3B8 and 0x0951EE60, and 0x08812F90 for the first two (s0 kept, 0x20 frame). */
SFA_FUNC(0881909C, pair_fighters_setup_2f90) {
    c->r[29] -= 0x20;
    ARG(0) = 0x092E3EA0u;
    *B(ARG(0) + 2) = 0;
    *B(ARG(0) + 337) = 0;
    c->r[6] = 0x092E0000u;
    *W(c->r[29] + 16) = c->r[16];
    *B(ARG(0) + 122) = 0;
    c->r[16] = 0x092E4338u;
    c->r[5] = 1;
    *W(ARG(0) + 92) = c->r[16];
    c->r[6] = 1;
    *B(c->r[16] + 2) = 1;
    *B(c->r[16] + 337) = 1;
    *B(c->r[16] + 122) = 1;
    *W(c->r[16] + 92) = ARG(0);
    *W(c->r[16] + 416) = 0x0951D910u;
    *W(ARG(0) + 416) = 0x0951CE68u;
    *W(0x092E47D0u + 416) = 0x0951E3B8u;
    c->r[5] = 0x0951EE60u;
    c->r[6] = 0x092E4C68u;
    *W(c->r[29] + 20) = c->r[31];
    *W(c->r[6] + 416) = c->r[5]; c->r[31] = 0x08819124u; f_08812F90(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0881912Cu; f_08812F90(c);
    frame_s0_out(c);
}

/* (obj): the 11 words at 0x08E75BA0 (0x08E75BCC when bit 0 of the byte at 0x08E75945 is clear) copied to
 * the stack below, and +1 = 5 when bits 7 or 8 of the fourth are set (0x30 frame, leaf). */
SFA_FUNC(0883D564, by_settings_word3_180_set_1_5) {
    c->r[29] -= 0x30;
    c->r[5] = (uint32_t)S8(0x08E75945u);
    c->r[6] = 0x08E70000u;
    c->r[7] = c->r[5] & 1;
    c->r[5] = 0x08E75BA0u;
    if (c->r[7] == 0) c->r[5] += 0x2C;
    for (int k = 0; k < 11; k++) *W(c->r[29] + 4 * k) = *W(c->r[5] + 4 * k);
    c->r[9] = *W(c->r[5] + 8);
    c->r[7] = *W(c->r[5] + 32);
    c->r[8] = *W(c->r[5] + 36);
    c->r[6] = *W(c->r[29] + 12);
    c->r[5] = c->r[6] & 0x180;
    int none = c->r[5] == 0;
    c->r[5] = 5;
    if (!none) *B(ARG(0) + 1) = 5;
    c->r[29] += 0x30;
}

/* (effect): kind 7 (+55), x (+6) 0xD, y (+10) and +26 the halves for its +98 at 0x08A12D28 (pairs), +12
 * and +24 cleared, +14 = 0xAE, +56 = 1, +136 = 0x60 and the bytes +36..+39, +42..+45, +48..+51 cleared. */
SFA_FUNC(08842950, effect_7_by_98_2d28) {
    c->r[5] = *H(ARG(0) + 98);
    c->r[6] = 7;
    c->r[7] = 0xD;
    *B(ARG(0) + 55) = 7;
    *H(ARG(0) + 6) = 0xD;
    c->r[5] += c->r[5];
    c->r[7] = 0x08A12D28u;
    c->r[6] = *H(c->r[5] + c->r[5] + c->r[7]);
    *H(ARG(0) + 12) = 0;
    c->r[5] += 1;
    *H(ARG(0) + 10) = (uint16_t)c->r[6];
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 14) = 0xAE;
    c->r[5] = *H(c->r[5] + c->r[5] + c->r[7]);
    *H(ARG(0) + 26) = (uint16_t)c->r[5];
    c->r[6] = 1;
    c->r[5] = 0x60;
    *B(ARG(0) + 56) = 1;
    *B(ARG(0) + 136) = 0x60;
    for (int k = 3; k >= 0; k--) {
        *B(ARG(0) + 48 + k) = 0;
        *B(ARG(0) + 42 + k) = 0;
        *B(ARG(0) + 36 + k) = 0;
    }
}

/* (effect): +128 one up, +93, +89, +137 and +56 = 1, +3 and +88 cleared, kind 6 (+55), at (0, 9) (+6,
 * +10), +12 and +24 cleared, +14 = 0x280, +26 = 0x20, +136 = 0xC0, the bytes +36..+39 and +42..+45 =
 * 0x76 and +48..+51 = 0xBC. */
SFA_FUNC(08845968, effect_6_76_bc) {
    c->r[5] = *B(ARG(0) + 128) + 1u;
    c->r[6] = 1;
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 3) = 0;
    *B(ARG(0) + 89) = 1;
    *B(ARG(0) + 137) = 1;
    *B(ARG(0) + 88) = 0;
    *B(ARG(0) + 55) = 6;
    *H(ARG(0) + 6) = 0;
    *H(ARG(0) + 10) = 9;
    *H(ARG(0) + 24) = 0;
    *H(ARG(0) + 12) = 0;
    c->r[7] = 0x20;
    *H(ARG(0) + 14) = 0x280;
    *H(ARG(0) + 26) = 0x20;
    *B(ARG(0) + 56) = 1;
    c->r[6] = 0x76;
    *B(ARG(0) + 136) = 0xC0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0x76;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0x76;
    c->r[5] = 0xBC;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0xBC;
}

/* (effect): +128 one up, +93 = 1, kind 5 (+55), +56, +1 and +3 cleared, +12, +24 and the bytes +36..+39,
 * +42..+45, +48..+51 cleared, +98 = 0xFF, +136 = 0x80, +14 = 0x60, +26 = 0x10, and at the x (+18) and y
 * (+22) of its owner (+124) (+6, +10). */
SFA_FUNC(08845E10, effect_5_at_owner) {
    c->r[5] = *B(ARG(0) + 128) + 1u;
    c->r[6] = *W(ARG(0) + 124);
    *B(ARG(0) + 128) = (uint8_t)c->r[5];
    *B(ARG(0) + 93) = 1;
    *B(ARG(0) + 55) = 5;
    *B(ARG(0) + 56) = 0;
    *B(ARG(0) + 1) = 0;
    *B(ARG(0) + 3) = 0;
    *H(ARG(0) + 12) = 0;
    *H(ARG(0) + 24) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 36 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 42 + k) = 0;
    for (int k = 3; k >= 0; k--) *B(ARG(0) + 48 + k) = 0;
    *H(ARG(0) + 98) = 0xFF;
    *B(ARG(0) + 136) = 0x80;
    *H(ARG(0) + 14) = 0x60;
    c->r[7] = 0x10;
    *H(ARG(0) + 26) = 0x10;
    *H(ARG(0) + 6) = *H(c->r[6] + 18);
    c->r[5] = (uint32_t)S16(c->r[6] + 22);
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
}

void f_08821F9C(Cpu *c); void f_0882E264(Cpu *c); void f_0889693C(Cpu *c); void f_0880AA74(Cpu *c);

/* (): the round's halves at 0x08E75910 (+0..+22) cleared, the bytes +15 and +81 at 0x092E1228 and +72,
 * +69, +89, +90, +57 of the round cleared, +43 = 1, +41 its +53, both fighters' +424 cleared, then
 * 0x08821F9C (the second fighter) and 0x0882E264 (0) (0x20 frame). */
SFA_FUNC(08848438, round_reset_1f9c_e264) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08E75910u;
    static const uint8_t hs[11] = { 22, 20, 18, 16, 10, 8, 6, 4, 14, 2, 0 };
    for (int k = 0; k < 11; k++) *H(ARG(0) + hs[k]) = 0;
    c->r[5] = 0x092E1228u;
    *B(c->r[5] + 15) = 0;
    *B(c->r[5] + 81) = 0;
    *B(ARG(0) + 72) = 0;
    *B(ARG(0) + 69) = 0;
    *B(ARG(0) + 43) = 1;
    *B(ARG(0) + 89) = 0;
    c->r[5] = (uint32_t)S8(ARG(0) + 53);
    *B(ARG(0) + 90) = 0;
    *B(ARG(0) + 57) = 0;
    *B(ARG(0) + 41) = (uint8_t)c->r[5];
    *H(0x092E3EA0u + 424) = 0;
    ARG(0) = 0x092E4338u;
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 424) = 0; c->r[31] = 0x088484C4u; f_08821F9C(c);
    ARG(0) = 0; c->r[31] = 0x088484CCu; f_0882E264(c);
    frame_out(c);
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, the palette for its +337 in its block's
 * (+416) +132 list, 0, +13 + 1, 1) and (0, the 0xA0 bytes for its +376 at the list for its +337 at
 * 0x092D9E00, 0, +13, 1) (s0 kept, 0x30 frame). */
SFA_FUNC(0886FA3C, by_657_palettes_aea8_pair) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 416);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    c->r[6] = (uint32_t)S8(c->r[16] + 657);
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = *W(ARG(0) + 132);
    if (c->r[6] != c->r[5]) {
        c->r[5] = ((uint32_t)S8(c->r[16] + 337) & 1) << 5;
        c->r[5] = ARG(0) + c->r[5];
        c->r[7] = *B(c->r[16] + 13) + 1u;
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = 0x0886FA8Cu; f_0880AEA8(c);
        ARG(0) = (uint32_t)S8(c->r[16] + 337) << 2;
        c->r[5] = 0x092D9E00u;
        ARG(0) += c->r[5];
        c->r[5] = (uint32_t)S8(c->r[16] + 376);
        ARG(0) = *W(ARG(0));
        c->r[6] = c->r[5] << 7;
        c->r[5] = c->r[6] + (c->r[5] << 5);
        c->r[5] = ARG(0) + c->r[5];
        c->r[7] = *B(c->r[16] + 13);
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = 0x0886FACCu; f_0880AEA8(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter, side): unless its +657 is that side, 0x0880AEA8 (0, its block's (+416) +132 list, 0, +13 +
 * 1, 1), (0, the list's 0x20 bytes for +376 + 1, 0, +13 + 3, 1) and (0, the list + 0xE0, 0, +13 + 4, 1)
 * (s0, s1 kept, 0x30 frame). */
SFA_FUNC(0886FCEC, by_657_palettes_aea8_three) {
    c->r[29] -= 0x30;
    c->r[6] = *W(ARG(0) + 416);
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = *W(c->r[6] + 132);
    c->r[5] = (uint32_t)((int32_t)(c->r[5] << 24) >> 24);
    c->r[6] = (uint32_t)S8(ARG(0) + 657);
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 40) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[6] != c->r[5]) {
        c->r[7] = *B(c->r[16] + 13) + 1u;
        ARG(0) = 0;
        c->r[5] = c->r[17];
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = 0x0886FD34u; f_0880AEA8(c);
        ARG(0) = ((uint32_t)S8(c->r[16] + 376) + 1) & 0xFFFF;
        c->r[7] = *B(c->r[16] + 13) + 3u;
        c->r[5] = c->r[17] + (ARG(0) << 5);
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = 0x0886FD60u; f_0880AEA8(c);
        c->r[7] = *B(c->r[16] + 13) + 4u;
        c->r[5] = c->r[17] + 0xE0;
        ARG(0) = 0;
        c->r[6] = 0;
        c->r[8] = 1; c->r[31] = 0x0886FD7Cu; f_0880AEA8(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* (obj): +9 cleared, +24 = 7, +12 = -1, +13 = 0x18, +148 = 3, at (0x41, 0xAE) (+18, +22), +84 the half
 * at 0x08ACC9C0 for the stage's (the word at 0x09525DA0) +1 (0x25 as 0x15), and 0x0889693C (that, 0, its
 * +3, 0x18) (0x20 frame). */
SFA_FUNC(088848C4, setup_by_stage_c9c0_693c) {
    c->r[29] -= 0x20;
    c->r[6] = *W(0x09525DA0u);
    *B(ARG(0) + 9) = 0;
    *H(ARG(0) + 24) = 7;
    *B(ARG(0) + 12) = 0xFF;
    *B(ARG(0) + 13) = 0x18;
    c->r[7] = 3;
    *W(ARG(0) + 148) = 3;
    c->r[7] = 0xAE;
    *H(ARG(0) + 18) = 0x41;
    *H(ARG(0) + 22) = 0xAE;
    c->r[5] = (uint32_t)S8(c->r[6] + 1);
    c->r[7] = 0x25;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[7]) c->r[5] = 0x15;
    c->r[7] = ARG(0);
    c->r[8] = 0x08ACC9C0u;
    ARG(0) = c->r[5] + c->r[5] + c->r[8];
    c->r[8] = *H(ARG(0));
    ARG(0) = c->r[5] & 0xFFFF;
    *H(c->r[7] + 84) = (uint16_t)c->r[8];
    c->r[6] = (uint32_t)S8(c->r[6] + 3) & 0xFFFF;
    c->r[5] = 0;
    c->r[7] = 0x18; c->r[31] = 0x08884954u; f_0889693C(c);
    frame_out(c);
}

/* (the tail of a menu draw, s6 its text, fp its list, s0 the offset into it): 0x0880A6CC (s6, 1, 0x68,
 * 0xC8, 0xA), then for seven rows the text for each list half from 15 up at 0x08A37B44 drawn by
 * 0x0880A6CC (that, 1, 0xB0, 0x18 + 0x10 * row, 0xB); then the caller's s0..s7, fp and ra back and its
 * 0x50 frame gone. */
SFA_FUNC(088B783C, menu_rows_7b44_tail) {
    ARG(0) = c->r[22];
    c->r[5] = 1;
    c->r[6] = 0x68;
    c->r[7] = 0xC8;
    c->r[8] = 0xA; c->r[31] = 0x088B7854u; f_0880A6CC(c);
    c->r[30] += c->r[16];
    c->r[17] = 0x08A37B44u;
    c->r[16] = 0;
    ARG(0) = *H(c->r[30]);
    for (;;) {
        c->r[5] = (int32_t)ARG(0) < 15;
        c->r[30] += 2;
        if (c->r[5] == 0) {
            ARG(0) = *W((ARG(0) << 2) + c->r[17]);
            c->r[7] = (c->r[16] << 4) + 0x18;
            c->r[5] = 1;
            c->r[6] = 0xB0;
            c->r[8] = 0xB; c->r[31] = 0x088B7898u; f_0880A6CC(c);
        }
        c->r[16] = (c->r[16] + 1) & 0xFF;
        ARG(0) = (int32_t)c->r[16] < 7;
        if (ARG(0) == 0) break;
        ARG(0) = *H(c->r[30]);
    }
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 36 + 4 * k);
    c->r[30] = *W(c->r[29] + 68);
    c->r[31] = *W(c->r[29] + 72);
    c->r[29] += 0x50;
}

/* (obj): unless the round's +93 is set, its +18 cleared when a side named by its +53 (bit 0, bit 1) has
 * bit 15 of its settings word (0x08E75BA4, 0x08E75BD0) set; then +18 one down, and below zero +6 one up,
 * +18 = 0x1E and 0x0880AA74 (0x10 frame). */
SFA_FUNC(088D1A8C, count_18_by_settings_aa74) {
    c->r[29] -= 0x10;
    c->r[5] = (uint32_t)S8(0x08E7596Du);
    *W(c->r[29]) = c->r[31];
    if (c->r[5] == 0) {
        c->r[5] = (uint32_t)S8(ARG(0) + 53);
        c->r[6] = c->r[5] & 1;
        int clear = 0;
        if (c->r[6] != 0) {
            c->r[6] = *W(0x08E75BA4u) & 0x8000;
            clear = c->r[6] != 0;
        } else {
            c->r[6] = 0x08E70000u;
        }
        if (!clear) {
            c->r[5] &= 2;
            if (c->r[5] != 0) {
                c->r[5] = *W(0x08E75BD0u) & 0x8000;
                clear = c->r[5] != 0;
            } else {
                c->r[5] = 0x08E70000u;
            }
        }
        if (clear) *H(ARG(0) + 18) = 0;
    }
    c->r[5] = (uint32_t)S16(ARG(0) + 18) - 1;
    c->r[6] = c->r[5] << 16;
    *H(ARG(0) + 18) = (uint16_t)c->r[5];
    c->r[5] = (uint32_t)((int32_t)c->r[6] >> 16);
    if ((int32_t)c->r[5] < 0) {
        c->r[5] = *H(ARG(0) + 6) + 1u;
        c->r[6] = 0x1E;
        *H(ARG(0) + 6) = (uint16_t)c->r[5];
        *H(ARG(0) + 18) = 0x1E; c->r[31] = 0x088D1B24u; f_0880AA74(c);
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

void f_08877258(Cpu *c); void f_0890CC44(Cpu *c); void f_0890CC04(Cpu *c);

/* (fighter): y (+20) by +100 and +100 by +108; once +100 is below zero +7 one up and 0x088616EC
 * (fighter, +194 + 0x34); until then +74 = 1 when 0x08877258 (fighter, 0x08A45284) answers (with +373
 * set) or its +760 has any of bits 0..9 (with +373 clear), and 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088F41F8, rise_by_373_7258_or_760_74) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 100);
    c->r[7] = *W(ARG(0) + 108);
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[5] = c->r[6] + c->r[7];
    *W(ARG(0) + 100) = c->r[5];
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S8(c->r[16] + 194);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        c->r[5] = (c->r[5] + 0x34) & 0xFFFF;
        ARG(0) = c->r[16]; c->r[31] = 0x088F4294u; f_088616EC(c);
        frame_s0_out(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 373);
    c->r[5] = 0x08A40000u;
    if (ARG(0) != 0) {
        ARG(0) = c->r[16];
        c->r[5] = 0x08A45284u; c->r[31] = 0x088F4240u; f_08877258(c);
        int none = c->r[2] == 0;
        ARG(0) = 1;
        if (!none) *B(c->r[16] + 74) = 1;
    } else {
        ARG(0) = *H(c->r[16] + 760) & 0x3FF;
        int none = ARG(0) == 0;
        ARG(0) = 1;
        if (!none) *B(c->r[16] + 74) = 1;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088F426Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): +82 two down and it shakes about its spot at +820 (+18, +22) by the byte pair for +82's low
 * four bits at 0x08A495D8; once +82 is zero +7 = 6, it is back on the spot, turns round (+11) and
 * 0x0886163C (fighter, 0xA); until then 0x08861848 (0x20 frame). */
SFA_FUNC(088F64C4, shake_about_334_163c_a) {
    c->r[29] -= 0x20;
    c->r[6] = ARG(0);
    ARG(0) = (uint32_t)S16(c->r[6] + 82) - 2;
    *H(c->r[6] + 82) = (uint16_t)ARG(0);
    c->r[7] = (uint32_t)S16(c->r[6] + 82);
    c->r[8] = 0x08A495D8u;
    c->r[5] = c->r[6] + 0x334;
    ARG(0) = (c->r[7] & 0xF) + c->r[8];
    c->r[9] = (uint32_t)S16(c->r[5] + 2);
    c->r[8] = c->r[9] + (uint32_t)S8(ARG(0) + 1);
    *H(c->r[6] + 22) = (uint16_t)c->r[8];
    c->r[8] = (uint32_t)S16(c->r[5]);
    c->r[9] = (uint32_t)S8(ARG(0));
    ARG(0) = c->r[6];
    c->r[8] += c->r[9];
    *W(c->r[29] + 16) = c->r[31];
    *H(c->r[6] + 18) = (uint16_t)c->r[8];
    if (c->r[7] != 0) { c->r[31] = 0x088F655Cu; f_08861848(c); frame_out(c); return; }
    *B(ARG(0) + 7) = 6;
    c->r[6] = (uint32_t)S16(c->r[5]);
    c->r[7] = *B(ARG(0) + 11);
    *H(ARG(0) + 18) = (uint16_t)c->r[6];
    c->r[5] = (uint32_t)S16(c->r[5] + 2);
    c->r[6] = c->r[7] ^ 1;
    *H(ARG(0) + 22) = (uint16_t)c->r[5];
    *B(ARG(0) + 11) = (uint8_t)c->r[6];
    c->r[5] = 0xA; c->r[31] = 0x088F6548u; f_0886163C(c);
    frame_out(c);
}

/* (fighter): when its +77 is set, +7 one up, +77 cleared, its speeds set (+96 0x20000 its way, the
 * other way when it faces right (+11), +104 0, +100 0x4A000, +108 -0x6000), 0x0887DD30 (fighter, 0x54),
 * 0x0886E3CC (its opponent (+92), 9, 8) and (fighter, 9, 0xC) and 0x0886B144 (fighter, 0x53); then
 * 0x08861848 (s0 kept, 0x20 frame). */
SFA_FUNC(088FFEC0, by_77_leap_dd30_e3cc_b144_53) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 77);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = *B(c->r[16] + 11);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        *B(c->r[16] + 77) = 0;
        ARG(0) = c->r[5] != 0 ? 0xFFFE0000u : 0x20000u;
        *W(c->r[16] + 96) = ARG(0);
        *W(c->r[16] + 104) = 0;
        ARG(0) = 0x4A000;
        c->r[5] = 0xFFFFA000u;
        *W(c->r[16] + 100) = 0x4A000;
        *W(c->r[16] + 108) = 0xFFFFA000u;
        ARG(0) = c->r[16];
        c->r[5] = 0x54; c->r[31] = 0x088FFF28u; f_0887DD30(c);
        ARG(0) = *W(c->r[16] + 92);
        c->r[5] = 9;
        c->r[6] = 8; c->r[31] = 0x088FFF38u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 9;
        c->r[6] = 0xC; c->r[31] = 0x088FFF48u; f_0886E3CC(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x53; c->r[31] = 0x088FFF54u; f_0886B144(c);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x088FFF5Cu; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): 0x0890CC44; on the way down below 0x20000 (+100) the first time (+828 clear) +828 = 1 and
 * 0x088616EC (fighter, 0x10); once +100 is below zero +7 one up, +822 = 0xA and with +194 clear +7 =
 * 0xF, +104 and +96 cleared and 0x088616EC (fighter, 0xB); otherwise 0x0890CC04 and 0x08861848 (s0
 * kept, 0x20 frame). */
SFA_FUNC(0890B040, cc44_by_rise_16ec_10_or_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0); c->r[31] = 0x0890B054u; f_0890CC44(c);
    ARG(0) = *W(c->r[16] + 100);
    c->r[5] = (int32_t)ARG(0) < 0x20000;
    int below = c->r[5] != 0;
    c->r[5] = c->r[16] + 0x334;
    if (below) {
        c->r[6] = (uint32_t)S8(c->r[5] + 8);
        if (c->r[6] == 0) {
            ARG(0) = 1;
            *B(c->r[5] + 8) = 1;
            ARG(0) = c->r[16];
            c->r[5] = 0x10; c->r[31] = 0x0890B088u; f_088616EC(c);
            frame_s0_out(c);
            return;
        }
    }
    if ((int32_t)ARG(0) < 0) {
        ARG(0) = *B(c->r[16] + 7);
        c->r[5] = 0xA;
        ARG(0) += 1;
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16] + 0x334;
        *B(ARG(0) + 2) = 0xA;
        ARG(0) = (uint32_t)S8(c->r[16] + 194);
        int set = ARG(0) != 0;
        ARG(0) = 0xF;
        if (!set) {
            *B(c->r[16] + 7) = 0xF;
            *W(c->r[16] + 104) = 0;
            *W(c->r[16] + 96) = 0;
            ARG(0) = c->r[16];
            c->r[5] = 0xB; c->r[31] = 0x0890B0E8u; f_088616EC(c);
        }
        frame_s0_out(c);
        return;
    }
    ARG(0) = c->r[16]; c->r[31] = 0x0890B0A0u; f_0890CC04(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0890B0A8u; f_08861848(c);
    frame_s0_out(c);
}

/* (fighter): once bit 7 of its +75 is set, +7 one up, 0x0887C408 (fighter, +337, 0x225) and 0x088616EC
 * (fighter, 0x14); until then 0x0886E3CC (fighter, the byte for +194 at 0x08A58184, 4) and (its opponent
 * (+92), the byte after it, 4), 0x0890CC04 and 0x08861848 (s0, s1 kept, 0x20 frame). */
SFA_FUNC(0890B584, by_75_c408_225_or_e3cc_pair) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) {
        ARG(0) = *B(c->r[16] + 7) + 1u;
        c->r[5] = (uint32_t)S8(c->r[16] + 337);
        *B(c->r[16] + 7) = (uint8_t)ARG(0);
        ARG(0) = c->r[16];
        c->r[6] = 0x225; c->r[31] = 0x0890B5BCu; f_0887C408(c);
        ARG(0) = c->r[16];
        c->r[5] = 0x14; c->r[31] = 0x0890B5C8u; f_088616EC(c);
        tail_s0_s1(c);
        return;
    }
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = 0x08A60000u;
    c->r[17] = 0x08A58184u;
    ARG(0) += c->r[17];
    c->r[5] = *B(ARG(0));
    ARG(0) = c->r[16];
    c->r[6] = 4; c->r[31] = 0x0890B5F0u; f_0886E3CC(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    c->r[5] = *W(c->r[16] + 92);
    ARG(0) += c->r[17];
    c->r[6] = *B(ARG(0) + 1);
    ARG(0) = c->r[5];
    c->r[5] = c->r[6];
    c->r[6] = 4; c->r[31] = 0x0890B610u; f_0886E3CC(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0890B618u; f_0890CC04(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0890B620u; f_08861848(c);
    tail_s0_s1(c);
}

/* (fighter): +7 one up, it faces its +697 (+11), +235 = 1, 0x08863114, 0x0886CA2C (fighter, +194), then
 * 0x08861674 (fighter, +194 + 0xC, or + 0xF with +193 set (and +7 one more up at +194 = 2), + 0x1E more
 * with +430 set) (s0 kept, 0x20 frame). */
SFA_FUNC(089203F0, face_ca2c_1674_by_193_430) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *B(c->r[16] + 7) + 1u;
    c->r[5] = (uint32_t)S8(c->r[16] + 697);
    *B(c->r[16] + 7) = (uint8_t)ARG(0);
    ARG(0) = 1;
    *B(c->r[16] + 11) = (uint8_t)c->r[5];
    *B(c->r[16] + 235) = 1;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = 0x08920424u; f_08863114(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 194);
    ARG(0) = c->r[16]; c->r[31] = 0x08920430u; f_0886CA2C(c);
    c->r[5] = (uint32_t)S8(c->r[16] + 193);
    ARG(0) = (uint32_t)S8(c->r[16] + 194);
    if (c->r[5] != 0) {
        c->r[5] = ARG(0);
        ARG(0) = (c->r[5] + 0xF) & 0xFFFF;
        c->r[6] = 2;
        if (c->r[5] == 2) {
            c->r[5] = *B(c->r[16] + 7) + 1u;
            *B(c->r[16] + 7) = (uint8_t)c->r[5];
        }
    } else {
        ARG(0) = (ARG(0) + 0xC) & 0xFFFF;
    }
    c->r[5] = (uint32_t)S8(c->r[16] + 430);
    int set = c->r[5] != 0;
    c->r[5] = ARG(0);
    if (set) {
        ARG(0) = (ARG(0) + 0x1E) & 0xFFFF;
        c->r[5] = ARG(0);
    }
    ARG(0) = c->r[16]; c->r[31] = 0x08920488u; f_08861674(c);
    frame_s0_out(c);
}
