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
void f_088054F0(Cpu *c); void f_089E32CC(Cpu *c); void f_089E34E8(Cpu *c); void f_089E724C(Cpu *c);
void f_089E7750(Cpu *c); void f_089E9BFC(Cpu *c); void f_089EA70C(Cpu *c); void f_089ED9B0(Cpu *c);
void f_089EE850(Cpu *c); void f_089F1C68(Cpu *c); void hle_sceGeListUpdateStallAddr(Cpu *c);

void hle_sceGeListUpdateStallAddr(Cpu *c);

/* The text cell loop of a message layout (t7 the text, t3 its byte, v0 the cell pair at +0 /
 * +320, a2 the colour, a0 the blank glyph, a1 the glyph table; t0 / t1 / t2 the space,
 * newline and end codes). A newline moves v0 down a row (0x100); a space puts a blank cell;
 * any other byte its glyph (the a1 table's halfword at byte * 2 - 64, the lower half 0x20
 * on). 0 or t2 ends it. The entries are the branch targets the original jumps to. */
static void text_cells_run(Cpu *c, uint32_t entry) {
    switch (entry) {
    case 0x0880A534u: goto e_0880A534;
    case 0x0880A53Cu: goto e_0880A53C;
    case 0x0880A550u: goto e_0880A550;
    case 0x0880A574u: goto e_0880A574;
    case 0x0880A57Cu: goto e_0880A57C;
    case 0x0880A584u: goto e_0880A584;
    default: goto e_0880A58C;
    }
e_0880A524:
    if (c->r[11] == 0) return;
    if (c->r[11] == c->r[10]) return;
e_0880A534:
    if (c->r[11] == c->r[9]) {
e_0880A53C:
        c->r[7]++;                         /* newline: the next row */
        c->r[2] += 0x100;
        c->r[11] = *B(c->r[7]);
    }
    if (c->r[11] == c->r[8]) {
e_0880A550:
        *B(c->r[2]) = (uint8_t)c->r[6];    /* space: a blank cell */
        *H(c->r[2] + 2) = (uint16_t)ARG(0);
        *B(c->r[2] + 320) = (uint8_t)c->r[6];
        *H(c->r[2] + 322) = (uint16_t)ARG(0);
        c->r[7]++;
        c->r[2] += 4;
        c->r[11] = *B(c->r[7]);
    }
    if (c->r[11] == c->r[9]) goto e_0880A524;
e_0880A574:
    if (c->r[11] == c->r[8]) goto e_0880A524;
e_0880A57C:
    if (c->r[11] == 0) goto e_0880A524;
e_0880A584:
    if (c->r[11] == c->r[10]) goto e_0880A524;
e_0880A58C:
    c->r[11] = *B(c->r[7]);                /* a glyph, its lower half 0x20 on */
    c->r[11] = (uint32_t)S16((c->r[11] << 1) + c->r[5] - 64);
    *B(c->r[2]) = (uint8_t)c->r[6];
    *B(c->r[2] + 1) = 0;
    *H(c->r[2] + 2) = (uint16_t)c->r[11];
    c->r[11] += 0x20;
    *B(c->r[2] + 320) = (uint8_t)c->r[6];
    c->r[7]++;
    *H(c->r[2] + 322) = (uint16_t)c->r[11];
    c->r[2] += 4;
    c->r[11] = *B(c->r[7]);
    goto e_0880A524;
}
SFA_FUNC(0880A534, text_cells_at_a534) { text_cells_run(c, 0x0880A534u); }
SFA_FUNC(0880A53C, text_cells_newline) { text_cells_run(c, 0x0880A53Cu); }
SFA_FUNC(0880A550, text_cells_space) { text_cells_run(c, 0x0880A550u); }
SFA_FUNC(0880A574, text_cells_at_a574) { text_cells_run(c, 0x0880A574u); }
SFA_FUNC(0880A57C, text_cells_at_a57c) { text_cells_run(c, 0x0880A57Cu); }
SFA_FUNC(0880A584, text_cells_at_a584) { text_cells_run(c, 0x0880A584u); }
SFA_FUNC(0880A58C, text_cells_glyph) { text_cells_run(c, 0x0880A58Cu); }

/* The load wait's test (s2 the -1 it compares against): while 0x089E32CC says it runs, a frame
 * (0x088054F0 (1)) and poll again; then on at 0x089E34E8. */
SFA_FUNC(089E34E0, load_wait_test) {
    while (c->r[2] == c->r[18]) {
        ARG(0) = 1; c->r[31] = 0x089E34D8u; f_088054F0(c);
        c->r[31] = 0x089E34E0u; f_089E32CC(c);
    }
    f_089E34E8(c);
}

/* The light switch loop (s0 the light, s2 the mask, s1 the list state, s3 1): lights 1..21
 * on or off by their mask bit (0x089E9BFC on +72), their bits kept in +68; then the frame
 * (s0..s3, ra) pops. */
SFA_FUNC(089E7550, light_mask_loop) {
    for (;;) {
        c->r[16]++;
        c->r[11] = (int32_t)c->r[16] < 22;
        if (c->r[11] == 0) break;
        ARG(0) = c->r[18] >> (c->r[16] & 31);
        c->r[3] = ARG(0) & 1;
        c->r[5] = c->r[16];
        c->r[6] = 1;
        if (c->r[3] != 0) {
            ARG(0) = *W(c->r[17] + 72);
            c->r[31] = 0x089E7540u; f_089E9BFC(c);
            c->r[6] = *W(c->r[17] + 68);
            c->r[2] = c->r[19] << (c->r[16] & 31);
            c->r[5] = c->r[6] | c->r[2];
            *W(c->r[17] + 68) = c->r[5];
        } else {
            ARG(0) = *W(c->r[17] + 72); c->r[5] = c->r[16]; c->r[6] = 0;
            c->r[31] = 0x089E758Cu; f_089E9BFC(c);
            c->r[8] = *W(c->r[17] + 68);
            c->r[10] = c->r[19] << (c->r[16] & 31);
            c->r[9] = ~c->r[10];
            c->r[7] = c->r[8] & c->r[9];
            *W(c->r[17] + 68) = c->r[7];
        }
    }
    uint32_t sp = c->r[29];
    c->r[31] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[29] += 0x20;
}

/* The debug print's glyph loop from its byte read (see 0x089EA7E4): glyphs until the end
 * byte or a full buffer, newlines back to the line start; the count stored at the end. */
SFA_FUNC(089EA82C, debug_print_loop) {
    for (;;) {
        ARG(0) = (uint32_t)S8(c->r[7]);
        c->r[3] = ARG(0);
        if (ARG(0) == 0) break;
        ARG(0) = c->r[3] - 0x20;
        if (c->r[3] == c->r[10]) {
            c->r[8] = c->r[14];
            c->r[5] += 8;
            c->r[7]++;
            continue;
        }
        c->r[11]++;
        c->r[12] = (int32_t)c->r[11] < 1024;
        *W(c->r[9]) = c->r[8];
        c->r[7]++;
        c->r[8] += 8;
        *B(c->r[9] + 12) = (uint8_t)ARG(0);
        *W(c->r[9] + 4) = c->r[5];
        *W(c->r[9] + 8) = c->r[6];
        c->r[9] += 0x10;
        if (c->r[12] == 0) break;
    }
    c->r[9] = *W(c->r[24] - 25544);
    c->r[14] = c->r[15] + 0x1C3C;
    c->r[7] = c->r[9] << 2;
    c->r[5] = c->r[7] + c->r[14];
    *W(c->r[5]) = c->r[11];
}

/* The display-list call in the list state's mode 1 (from 0x089E71C8: t1 the state, t2 / a1 the
 * 0xE1 / 0x0C words): both words queued on the context (+72, its end +8), then 0x089EA70C; v1
 * its answer, 0 when it holds. On at 0x089E724C with ra back. */
SFA_FUNC(089E7258, list_call_queued) {
    uint32_t ctx = *W(c->r[9] + 72);
    c->r[7] = ctx;
    uint32_t p = *W(ctx + 8);
    c->r[3] = p;
    c->r[6] = p + 4;
    ARG(0) = c->r[6] + 4;
    *W(p) = c->r[10];
    *W(ctx + 8) = ARG(0);
    *W(c->r[6]) = c->r[5];
    c->r[31] = 0x089E7278u; f_089EA70C(c);
    c->r[3] = c->r[2];
    if ((int32_t)c->r[2] >= 0) c->r[3] = 0;
    c->r[31] = *W(c->r[29]);
    f_089E724C(c);
}

/* The display-list return's stall update (t0 the list state: +24 the list id) through
 * sceGeListUpdateStallAddr; a1 its answer, 0 when it holds. On at 0x089E7750 with ra back. */
SFA_FUNC(089E775C, list_return_stall) {
    ARG(0) = *W(c->r[8] + 24);
    c->r[31] = 0x089E7764u; hle_sceGeListUpdateStallAddr(c);
    c->r[5] = c->r[2];
    if ((int32_t)c->r[2] >= 0) c->r[5] = 0;
    c->r[31] = *W(c->r[29]);
    f_089E7750(c);
}

/* The voice stop loop (s0 the voice, s2 the mask, s1 the library base, t1 the count at
 * +16512): every later voice whose mask bit is set stops (0x089ED9B0, then 0x089F1C68); the
 * end goes on at 0x089EE850 with a0 the voice. */
SFA_FUNC(089EE8B4, voice_stop_loop) {
    for (;;) {
        c->r[16]++;
        c->r[8] = c->r[16] < c->r[9];
        c->r[7] = c->r[18] >> (c->r[16] & 31);
        if (c->r[8] == 0) break;
        c->r[6] = c->r[7] & 1;
        ARG(0) = c->r[16];
        c->r[5] = 0;
        if (c->r[6] != 0) {
            c->r[31] = 0x089EE8D4u; f_089ED9B0(c);
            ARG(0) = c->r[16];
            c->r[31] = 0x089EE8DCu; f_089F1C68(c);
        }
        c->r[9] = *W(c->r[17] + 16512);
    }
    ARG(0) = c->r[16];
    f_089EE850(c);
}
