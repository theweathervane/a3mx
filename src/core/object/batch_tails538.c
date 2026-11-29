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
void f_08809FC8(Cpu *c); void f_088186F8(Cpu *c); void f_08821F9C(Cpu *c); void f_0883A754(Cpu *c);
void f_0883E1EC(Cpu *c); void f_0884A1EC(Cpu *c); void f_0886D678(Cpu *c); void f_0887E14C(Cpu *c);
void f_088D3108(Cpu *c); void f_088D3EC0(Cpu *c); void f_088DEA18(Cpu *c); void f_088DEE78(Cpu *c);
void f_088DF778(Cpu *c); void f_088E1EC4(Cpu *c); void f_088E35B8(Cpu *c); void f_088FCA84(Cpu *c);
void f_088FD0EC(Cpu *c); void f_089173D0(Cpu *c); void f_08920170(Cpu *c); void f_08920290(Cpu *c);
void f_089347A8(Cpu *c); void f_089348E0(Cpu *c); void f_0893F790(Cpu *c); void f_0893F818(Cpu *c);
void f_0895303C(Cpu *c); void f_089530BC(Cpu *c); void f_08957CC8(Cpu *c); void f_08957F58(Cpu *c);
void f_089595A4(Cpu *c); void f_0895B370(Cpu *c); void f_0895B3B0(Cpu *c); void f_0895B774(Cpu *c);
void f_0895B7B4(Cpu *c); void f_0896BF14(Cpu *c); void f_0899A97C(Cpu *c); void f_0899AE24(Cpu *c);
void f_089B18F8(Cpu *c); void f_089B2E2C(Cpu *c); void f_089B2EA8(Cpu *c); void f_089B36B8(Cpu *c);
void f_089B36F8(Cpu *c); void f_089D961C(Cpu *c); void f_089F3430(Cpu *c);

/* One of two routines on x (a0) in a fresh 0x20 frame with ra at +16: `b` when take_b, else
 * `a`. */
static void ra20_pick(Cpu *c, int take_b, void (*a)(Cpu *), uint32_t ra_a, void (*b)(Cpu *), uint32_t ra_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    if (take_b) { c->r[31] = ra_b; b(c); }
    else { c->r[31] = ra_a; a(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}
/* (x): 0x08809FC8, 0x088186F8, 0x08821F9C, then x's +4 and +6 cleared. */
SFA_FUNC(08833008, screen_reset_counts) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0883301Cu; f_08809FC8(c);
    c->r[31] = 0x08833024u; f_088186F8(c);
    c->r[31] = 0x0883302Cu; f_08821F9C(c);
    *H(c->r[16] + 4) = 0;
    *H(c->r[16] + 6) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (): the training state at 0x0950FF60 (+18, +25, +30..+36) cleared, then 0x0884A1EC. */
SFA_FUNC(0884A07C, training_state_clear) {
    c->r[29] -= 0x10;
    ARG(0) = 0x0950FF60u;
    *B(ARG(0) + 18) = 0;
    *B(ARG(0) + 25) = 0;
    *H(ARG(0) + 30) = 0;
    *H(ARG(0) + 32) = 0;
    *H(ARG(0) + 34) = 0;
    *W(c->r[29]) = c->r[31];
    *H(ARG(0) + 36) = 0;
    c->r[31] = 0x0884A0A8u; f_0884A1EC(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (x, y): 0x0883E1EC (x, y), then 0x0883A754 (x, y). */
static void e1ec_then_a754(Cpu *c, uint32_t back, uint32_t back2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0);
    c->r[31] = back; f_0883E1EC(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[31] = back2; f_0883A754(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}
SFA_FUNC(088D1DCC, e1ec_then_a754_a) { e1ec_then_a754(c, 0x088D1DE8u, 0x088D1DF4u); }
SFA_FUNC(089DEE9C, e1ec_then_a754_b) { e1ec_then_a754(c, 0x089DEEB8u, 0x089DEEC4u); }

/* (): the five ending-screen routines 0x088E35B8, 0x088DF778, 0x088E1EC4, 0x088DEE78,
 * 0x088DEA18. */
SFA_FUNC(088D7EDC, screen_parts_run) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x088D7EECu; f_088E35B8(c);
    c->r[31] = 0x088D7EF4u; f_088DF778(c);
    c->r[31] = 0x088D7EFCu; f_088E1EC4(c);
    c->r[31] = 0x088D7F04u; f_088DEE78(c);
    c->r[31] = 0x088D7F0Cu; f_088DEA18(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (x): a step pair picked by x's flag: +192 (set: the first), +193 (with +696 set to 0 or 1),
 * +7, +5. */
SFA_FUNC(088FCA48, pick_192_fd0ec) {
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    ra20_pick(c, c->r[5] == 0, f_088FD0EC, 0x088FCA64u, f_088FCA84, 0x088FCA78u);
}
SFA_FUNC(0899A940, pick_192_ae24) {
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    ra20_pick(c, c->r[5] == 0, f_0899AE24, 0x0899A95Cu, f_0899A97C, 0x0899A970u);
}
SFA_FUNC(08920134, pick_193_20170) {
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *B(ARG(0) + 696) = 0;
    ra20_pick(c, c->r[5] != 0, f_08920170, 0x08920150u, f_08920290, 0x08920164u);
}
SFA_FUNC(0893476C, pick_193_347a8) {
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *B(ARG(0) + 696) = 0;
    ra20_pick(c, c->r[5] != 0, f_089347A8, 0x08934788u, f_089348E0, 0x0893479Cu);
}
SFA_FUNC(08952FFC, pick_193_5303c) {
    c->r[6] = (uint32_t)S8(ARG(0) + 193);
    c->r[5] = 1;
    *B(ARG(0) + 696) = 1;
    ra20_pick(c, c->r[6] != 0, f_0895303C, 0x0895301Cu, f_089530BC, 0x08953030u);
}
SFA_FUNC(0893F754, pick_7_3f790) {
    c->r[5] = *B(ARG(0) + 7);
    ra20_pick(c, c->r[5] != 0, f_0893F790, 0x0893F770u, f_0893F818, 0x0893F784u);
}
SFA_FUNC(0896BED8, pick_7_6bf14) {
    c->r[5] = *B(ARG(0) + 7);
    ra20_pick(c, c->r[5] != 0, f_0896BF14, 0x0896BEF4u, f_0886D678, 0x0896BF08u);
}
SFA_FUNC(0895B334, pick_5_5b370) {
    c->r[5] = *B(ARG(0) + 5);
    ra20_pick(c, c->r[5] != 0, f_0895B370, 0x0895B350u, f_0895B3B0, 0x0895B364u);
}
SFA_FUNC(0895B738, pick_5_5b774) {
    c->r[5] = *B(ARG(0) + 5);
    ra20_pick(c, c->r[5] != 0, f_0895B774, 0x0895B754u, f_0895B7B4, 0x0895B768u);
}
SFA_FUNC(089B2DF0, pick_5_b2e2c) {
    c->r[5] = *B(ARG(0) + 5);
    ra20_pick(c, c->r[5] != 0, f_089B2E2C, 0x089B2E0Cu, f_089B2EA8, 0x089B2E20u);
}
SFA_FUNC(089B367C, pick_5_b36b8) {
    c->r[5] = *B(ARG(0) + 5);
    ra20_pick(c, c->r[5] != 0, f_089B36B8, 0x089B3698u, f_089B36F8, 0x089B36ACu);
}

/* (x): by x's +373 its +6 is 1 (0x08957CC8) or 2 (0x08957F58). */
SFA_FUNC(08957C88, side_mode_pick) {
    c->r[5] = (uint32_t)S8(ARG(0) + 373);
    int one = c->r[5] != 0;
    c->r[5] = one ? 1 : 2;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    ra20_pick(c, one, f_08957F58, 0x08957CA8u, f_08957CC8, 0x08957CBCu);
}

/* (x): the step on and the +240 timer 0x60, +82 and the +827 flag cleared, then 0x089173D0. */
SFA_FUNC(08917398, step_on_timer_60) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7) + 1;
    c->r[6] = 0x60;
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *H(ARG(0) + 240) = 0x60;
    *H(ARG(0) + 82) = 0;
    c->r[5] = ARG(0) + 0x334;
    *W(c->r[29] + 16) = c->r[31];
    *B(c->r[5] + 7) = 0;
    c->r[31] = 0x089173C4u; f_089173D0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (x): the step on, 0x0887E14C, then 0x089595A4 / 0x089B18F8. */
static void step_on_7e14c_then(Cpu *c, void (*then)(Cpu *), uint32_t back, uint32_t back2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 7);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 7) = (uint8_t)c->r[5];
    c->r[31] = back; f_0887E14C(c);
    ARG(0) = c->r[16];
    c->r[31] = back2; then(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
SFA_FUNC(08959890, step_on_then_595a4) { step_on_7e14c_then(c, f_089595A4, 0x089598B0u, 0x089598B8u); }
SFA_FUNC(089B1BE4, step_on_then_b18f8) { step_on_7e14c_then(c, f_089B18F8, 0x089B1C04u, 0x089B1C0Cu); }

/* (x): a countdown (+828 word / +82 half): 0x088D3108 at 0, else one less and 0x088D3EC0. */
SFA_FUNC(089B4388, count828_down) {
    c->r[5] = *W(ARG(0) + 828);
    int left = c->r[5] != 0;
    c->r[5] -= 1;
    if (left) *W(ARG(0) + 828) = c->r[5];
    ra20_pick(c, left, f_088D3108, 0x089B43A4u, f_088D3EC0, 0x089B43B8u);
}
SFA_FUNC(089B8418, count82_down) {
    c->r[5] = (uint32_t)S16(ARG(0) + 82);
    int left = c->r[5] != 0;
    c->r[5] -= 1;
    if (left) *H(ARG(0) + 82) = (uint16_t)c->r[5];
    ra20_pick(c, left, f_088D3108, 0x089B8434u, f_088D3EC0, 0x089B8448u);
}

/* (x): x's position +18 / +22 moved by its owner's (+88), then 0x089D961C. */
SFA_FUNC(089D9648, follow_owner_move) {
    c->r[29] -= 0x20;
    uint32_t x = ARG(0), o = *W(x + 88);
    c->r[5] = o;
    c->r[8] = (uint32_t)S16(x + 22);
    *H(x + 18) = (uint16_t)(S16(x + 18) + S16(o + 18));
    *W(c->r[29] + 16) = c->r[31];
    *H(x + 22) = (uint16_t)(c->r[8] + S16(o + 22));
    c->r[31] = 0x089D9678u; f_089D961C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a, f): 0x089F3430 (a, f's +88, f's +92); f's +92 in 512-byte blocks returned. */
SFA_FUNC(089E3A78, read_blocks) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = *W(c->r[16] + 88);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = *W(c->r[16] + 92);
    c->r[31] = 0x089E3A94u; f_089F3430(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[2] = (ARG(0) + 0x1FF) >> 9;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (p): the display list at 0x08E69300 +72: the room left (+12 less the used +8 - +4) into *p when
 * p is set; its write position +8 returned. */
SFA_FUNC(089E798C, list_room_left) {
    c->r[6] = ARG(0);
    c->r[7] = 0x08E70000u;
    if (ARG(0) != 0) {
        c->r[2] = 0x08E69300u;
        c->r[5] = *W(c->r[2] + 72);
        c->r[3] = *W(c->r[5] + 4);
        c->r[9] = *W(c->r[5] + 8);
        c->r[8] = *W(c->r[5] + 12);
        ARG(0) = c->r[9] - c->r[3];
        c->r[2] = c->r[8] - ARG(0);
        *W(c->r[6]) = c->r[2];
    }
    c->r[10] = 0x08E69300u;
    c->r[6] = *W(c->r[10] + 72);
    c->r[2] = *W(c->r[6] + 8);
}

/* The sequence slots at 0x08E74308 (129): slot n's entry, or 0 (v0 0x80540007) for a bad or
 * empty slot. */
static uint32_t seq_slot(Cpu *c, uint32_t n) {
    c->r[3] = 0x08E74308u + (n << 2);
    c->r[6] = 0x80540000u;
    c->r[2] = 0x80540007u;
    if (!(n < 0x81)) return 0;
    c->r[3] = *W(c->r[3]);
    ARG(0) = 0x80540000u;
    return c->r[3];
}
/* (n): slot n's byte +40 / +41 / +42 / +43. */
SFA_FUNC(089EF97C, seq_slot_byte40) { uint32_t s = seq_slot(c, ARG(0)); if (s) c->r[2] = *B(s + 40); }
SFA_FUNC(089EFFC8, seq_slot_byte41) { uint32_t s = seq_slot(c, ARG(0)); if (s) c->r[2] = *B(s + 41); }
SFA_FUNC(089EFF8C, seq_slot_byte42) { uint32_t s = seq_slot(c, ARG(0)); if (s) c->r[2] = *B(s + 42); }
SFA_FUNC(089F0004, seq_slot_byte43) { uint32_t s = seq_slot(c, ARG(0)); if (s) c->r[2] = *B(s + 43); }
/* (n, v): slot n's +20 set to v; 0. */
SFA_FUNC(089EFF00, seq_slot_set20) {
    uint32_t s = seq_slot(c, ARG(0));
    if (s) { *W(s + 20) = c->r[5]; c->r[2] = 0; }
}
