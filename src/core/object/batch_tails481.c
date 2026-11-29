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
void f_08804974(Cpu *c); void f_088054F0(Cpu *c); void f_08809BE4(Cpu *c); void f_08809FC8(Cpu *c);
void f_0880AA74(Cpu *c); void f_0880AABC(Cpu *c); void f_0880AEA8(Cpu *c); void f_08814320(Cpu *c);
void f_08814574(Cpu *c); void f_08816F5C(Cpu *c); void f_08817834(Cpu *c); void f_088215C4(Cpu *c);
void f_088219B0(Cpu *c); void f_08821AA8(Cpu *c); void f_088221B8(Cpu *c); void f_08822808(Cpu *c);
void f_08822934(Cpu *c); void f_088229CC(Cpu *c); void f_08822AA8(Cpu *c); void f_08823304(Cpu *c);
void f_08824AA0(Cpu *c); void f_08826EC4(Cpu *c); void f_088325DC(Cpu *c); void f_08835210(Cpu *c);
void f_0885D6C4(Cpu *c); void f_08861848(Cpu *c); void f_08862004(Cpu *c); void f_0886469C(Cpu *c);
void f_08864740(Cpu *c); void f_0886B144(Cpu *c); void f_0886D678(Cpu *c); void f_08876520(Cpu *c);
void f_0887C408(Cpu *c); void f_0887DF88(Cpu *c); void f_0887F91C(Cpu *c); void f_0887FA0C(Cpu *c);
void f_0887FA88(Cpu *c); void f_0888239C(Cpu *c); void f_08883B50(Cpu *c); void f_088A8D8C(Cpu *c);
void f_088D3B2C(Cpu *c); void f_088DD124(Cpu *c); void f_088E4840(Cpu *c); void f_088E50E4(Cpu *c);
void f_088EA688(Cpu *c); void f_088F333C(Cpu *c); void f_088F7FD8(Cpu *c); void f_088FB684(Cpu *c);
void f_088FB8A8(Cpu *c); void f_088FCAC0(Cpu *c); void f_088FCBBC(Cpu *c); void f_08904520(Cpu *c);
void f_089046FC(Cpu *c); void f_0890D9EC(Cpu *c); void f_08916CD4(Cpu *c); void f_08916D54(Cpu *c);
void f_0891BEA4(Cpu *c); void f_0891FF3C(Cpu *c); void f_0891FFFC(Cpu *c); void f_089201AC(Cpu *c);
void f_089202CC(Cpu *c); void f_089221A0(Cpu *c); void f_08922F24(Cpu *c); void f_089233D8(Cpu *c);
void f_089235B4(Cpu *c); void f_08925884(Cpu *c); void f_08925954(Cpu *c); void f_089347E4(Cpu *c);
void f_089367D4(Cpu *c); void f_0893682C(Cpu *c); void f_08939CD4(Cpu *c); void f_08939D28(Cpu *c);
void f_0893ACE0(Cpu *c); void f_0893AF50(Cpu *c); void f_0893C37C(Cpu *c); void f_0893C51C(Cpu *c);
void f_0893E9D0(Cpu *c); void f_0893F708(Cpu *c); void f_089424B8(Cpu *c); void f_08942548(Cpu *c);
void f_08948690(Cpu *c); void f_08952000(Cpu *c); void f_089521DC(Cpu *c); void f_08954694(Cpu *c);
void f_08957628(Cpu *c); void f_08957F0C(Cpu *c); void f_08957F94(Cpu *c); void f_089582A4(Cpu *c);
void f_08958360(Cpu *c); void f_0895A644(Cpu *c); void f_0895A6B0(Cpu *c); void f_0896C084(Cpu *c);
void f_0896EC9C(Cpu *c); void f_0896ECF0(Cpu *c); void f_08970F68(Cpu *c); void f_08971018(Cpu *c);
void f_089711CC(Cpu *c); void f_08971288(Cpu *c); void f_08971428(Cpu *c); void f_0897144C(Cpu *c);
void f_0897594C(Cpu *c); void f_089759BC(Cpu *c); void f_08977BF8(Cpu *c); void f_08977DA4(Cpu *c);
void f_08977F50(Cpu *c); void f_089784BC(Cpu *c); void f_089786B4(Cpu *c); void f_0897E3CC(Cpu *c);
void f_0897EF7C(Cpu *c); void f_0898179C(Cpu *c); void f_08982394(Cpu *c); void f_08982400(Cpu *c);
void f_08987064(Cpu *c); void f_0898947C(Cpu *c); void f_0898B05C(Cpu *c); void f_0898DA68(Cpu *c);
void f_0899A9B8(Cpu *c); void f_0899AB0C(Cpu *c); void f_0899E9C4(Cpu *c); void f_089A8944(Cpu *c);
void f_089AB468(Cpu *c); void f_089AEAA0(Cpu *c); void f_089AECC4(Cpu *c); void f_089AF87C(Cpu *c);
void f_089B0694(Cpu *c); void f_089C4800(Cpu *c); void f_089C4854(Cpu *c); void f_089CEF6C(Cpu *c);
void f_089CF330(Cpu *c); void f_089D89A4(Cpu *c); void f_089D978C(Cpu *c); void f_089DBF10(Cpu *c);
void f_089DBF60(Cpu *c); void f_089DC0A8(Cpu *c); void f_089DC488(Cpu *c); void f_089E0BD8(Cpu *c);
void hle_sceIoRead(Cpu *c); void hle_sceKernelFreePartitionMemory(Cpu *c);

/* Two steps on the same object (s0 kept at +16, ra at +20, 0x20 frame). */
static void two_steps(Cpu *c, void (*f1)(Cpu *), uint32_t b1, void (*f2)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; f1(c);
    ARG(0) = c->r[16]; c->r[31] = b2; f2(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* A step that runs check (obj) and, when it returns non-zero, then (obj) (s0 at +16, ra at +20). */
static void step_if(Cpu *c, void (*check)(Cpu *), uint32_t b1, void (*then)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = b1; check(c);
    if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = b2; then(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (tail, v0 the file or an error, s0 the buffer, s1 the size): the file read (sceIoRead) and its
 * result returned, or -9 when it never opened (s0, s1 and ra restored from the 0x10 frame). */
SFA_FUNC(08804748, io_read_tail) {
    c->r[3] = 0xFFFFFFF7u;
    if ((int32_t)c->r[2] >= 0) {
        ARG(0) = c->r[2]; c->r[5] = c->r[16]; c->r[6] = c->r[17];
        c->r[31] = 0x08804760u; hle_sceIoRead(c);
        c->r[3] = c->r[2];
    }
    c->r[31] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[2] = c->r[3];
    c->r[29] += 0x10;
}

/* (): the heap block (0x08ADF8CC) given back to the system (sceKernelFreePartitionMemory) and
 * forgotten, then the shared frame end 0x08804974. */
SFA_FUNC(08804958, heap_free) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = 0x08AE0000u;
    c->r[3] = *W(c->r[16] - 28724);
    *W(c->r[29] + 4) = c->r[31];
    ARG(0) = c->r[3];
    if (c->r[3] != 0) {
        c->r[31] = 0x0880498Cu; hle_sceKernelFreePartitionMemory(c);
        *W(c->r[16] - 28724) = 0;
    }
    f_08804974(c);
}

/* (): the object system's six per-frame passes. */
SFA_FUNC(08821F14, objects_frame) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x08821F24u; f_08822AA8(c);
    c->r[31] = 0x08821F2Cu; f_08822808(c);
    c->r[31] = 0x08821F34u; f_08822934(c);
    c->r[31] = 0x08821F3Cu; f_088229CC(c);
    c->r[31] = 0x08821F44u; f_08823304(c);
    c->r[31] = 0x08821F4Cu; f_088221B8(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (): 0x08835210 (0x08E75910, 0x092E1228, 0x0950FF40). */
SFA_FUNC(088351E0, game_step_35210) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08E75910u;
    c->r[5] = 0x092E1228u;
    c->r[6] = 0x0950FF40u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08835204u; f_08835210(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (state): its +1 counted on and 0x08817834 (0, 1). */
SFA_FUNC(0883D508, step_then_17834) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S8(ARG(0) + 1) + 1;
    c->r[5] = 1;
    *B(ARG(0) + 1) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 0; c->r[31] = 0x0883D528u; f_08817834(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (): the game's page (0x08E75910's +8) on by one and 0x0880AABC. */
SFA_FUNC(0883D7E0, page_next) {
    c->r[29] -= 0x10;
    ARG(0) = 0x08E75910u;
    c->r[5] = *H(ARG(0) + 8);
    *W(c->r[29]) = c->r[31];
    c->r[5] += 1;
    *H(ARG(0) + 8) = (uint16_t)c->r[5];
    c->r[31] = 0x0883D800u; f_0880AABC(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (): 0x08816F5C, then the sub-page (+10) set to 3 and 0x0880AABC. */
SFA_FUNC(0883E4CC, subpage_3) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x0883E4DCu; f_08816F5C(c);
    c->r[5] = 0x08E75910u;
    ARG(0) = 3;
    *H(c->r[5] + 10) = (uint16_t)ARG(0);
    c->r[31] = 0x0883E4F0u; f_0880AABC(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (): 0x08816F5C, then the sub-page (+10) on by one and 0x0880AABC. */
SFA_FUNC(0883E4FC, subpage_next) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = 0x0883E50Cu; f_08816F5C(c);
    ARG(0) = 0x08E75910u;
    c->r[5] = *H(ARG(0) + 10) + 1;
    *H(ARG(0) + 10) = (uint16_t)c->r[5];
    c->r[31] = 0x0883E524u; f_0880AABC(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (): the game's +47 from 0x09523C98 and back to the mode menu. */
SFA_FUNC(088484D8, mode_menu_with_3c98) {
    c->r[29] -= 0x20;
    ARG(0) = 0x09520000u;
    c->r[5] = (uint32_t)S8(ARG(0) + 15512);
    ARG(0) = 0x08E75910u;
    *B(ARG(0) + 47) = (uint8_t)c->r[5];
    c->r[5] = 0x092E1228u;
    *W(c->r[29] + 16) = c->r[31];
    c->r[31] = 0x08848500u; f_088325DC(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By the object's +5: its first step (fn0) or its running one (0x0887FA0C). */
static void first_or_run(Cpu *c, void (*fn0)(Cpu *), uint32_t b0, uint32_t b1) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = b0; fn0(c); }
    else { c->r[31] = b1; f_0887FA0C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): set up by 0x0887F91C, then run by 0x0887FA0C. */
SFA_FUNC(0887F8E0, obj_f91c_or_run) { first_or_run(c, f_0887F91C, 0x0887F8FCu, 0x0887F910u); }

/* (obj): set up by 0x0887FA88, then run by 0x0887FA0C. */
SFA_FUNC(0887FA4C, obj_fa88_or_run) { first_or_run(c, f_0887FA88, 0x0887FA68u, 0x0887FA7Cu); }

/* (obj): started (+5 on, +96 the speed from +74, +100 from +28) and swapped (0x088A8D8C). */
SFA_FUNC(088A8D2C, obj_start_swap) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 5);
    c->r[6] = (uint32_t)S8(ARG(0) + 74);
    c->r[5] += 1;
    *B(ARG(0) + 5) = (uint8_t)c->r[5];
    c->r[5] = *W(ARG(0) + 28);
    *W(ARG(0) + 96) = c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *W(ARG(0) + 100) = c->r[5];
    c->r[31] = 0x088A8D54u; f_088A8D8C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x088D3B2C when +75 is negative, then the fighter's 0x08861848. */
SFA_FUNC(088D3108, obj_3b2c_then_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if ((int32_t)c->r[5] < 0) { ARG(0) = c->r[16]; c->r[31] = 0x088D3128u; f_088D3B2C(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x088D3130u; f_08861848(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (flag, rows): with flag clear and 0x088DD124 set, the rows filled by 0x088E50E4. */
SFA_FUNC(088E4214, rows_fill_if) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = c->r[5];
    if (ARG(0) == 0) {
        c->r[31] = 0x088E4230u; f_088DD124(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x088E4240u; f_088E50E4(c); }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (rec): reset to 8 / 0 (+0 / +2) when 0x088E4840 finds it unset. */
SFA_FUNC(088E492C, rec_default_8) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088E4940u; f_088E4840(c);
    ARG(0) = 8;
    if (c->r[2] == 0) {
        *H(c->r[16] + 2) = 0;
        *H(c->r[16]) = (uint16_t)ARG(0);
    }
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (_): 0x088EA688 with 0x09525DA0's +44 and its +47 entry (6 bytes each). */
SFA_FUNC(088EA6E4, call_a688_by_5da0) {
    c->r[29] -= 0x20;
    c->r[5] = 0x09525DA0u;
    c->r[6] = (uint32_t)S8(c->r[5] + 47);
    c->r[7] = c->r[6] + c->r[6];
    c->r[5] = (uint32_t)S8(c->r[5] + 44);
    c->r[6] += c->r[7];
    *W(c->r[29] + 16) = c->r[31];
    c->r[6] += c->r[6];
    c->r[31] = 0x088EA70Cu; f_088EA688(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (tail, s0 the fighter): move 0x34 (0x0886B144), then 0x0891BEA4; s0..s4 and ra restored from the
 * 0x30 frame. */
SFA_FUNC(0891BD84, move_34_tail) {
    ARG(0) = c->r[16];
    c->r[5] = 0x34; c->r[31] = 0x0891BD90u; f_0886B144(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0891BD98u; f_0891BEA4(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): the random 0x3BC pick, then 0x08939D28. */
SFA_FUNC(08939C38, random_3bc_then) { two_steps(c, f_08939CD4, 0x08939C4Cu, f_08939D28, 0x08939C54u); }

/* (obj): +13 up by 3, kind 2 (+9) and 0x08948690 with 8. */
SFA_FUNC(089482A0, kind2_then_8690_by_8) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 13) + 3;
    c->r[6] = 2;
    *B(ARG(0) + 13) = (uint8_t)c->r[5];
    *B(ARG(0) + 9) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 8; c->r[31] = 0x089482C4u; f_08948690(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0895A644 then 0x0895A6B0. */
SFA_FUNC(0895A684, steps_a644_a6b0) { two_steps(c, f_0895A644, 0x0895A698u, f_0895A6B0, 0x0895A6A0u); }

/* (obj): 0x0897E3CC when 0x08862004 says so. */
SFA_FUNC(0897E320, e3cc_if_62004) { step_if(c, f_08862004, 0x0897E334u, f_0897E3CC, 0x0897E344u); }

/* (obj): 0x08982394 then 0x08982400. */
SFA_FUNC(089823D4, steps_2394_2400) { two_steps(c, f_08982394, 0x089823E8u, f_08982400, 0x089823F0u); }

/* (obj): 0x0898947C then the fighter's 0x08861848. */
SFA_FUNC(089893F0, step_947c_then_61848) { two_steps(c, f_0898947C, 0x08989404u, f_08861848, 0x0898940Cu); }

/* (obj): 0x089A8944 then the fighter's 0x08861848. */
SFA_FUNC(089A8918, step_8944_then_61848) { two_steps(c, f_089A8944, 0x089A892Cu, f_08861848, 0x089A8934u); }

/* (obj): 0x089C4800 then 0x089C4854. */
SFA_FUNC(089C47D4, steps_4800_4854) { two_steps(c, f_089C4800, 0x089C47E8u, f_089C4854, 0x089C47F0u); }

/* (obj): 0x089CF330 then drawn (0x088215C4). */
SFA_FUNC(089CF2B4, step_f330_draw) { two_steps(c, f_089CF330, 0x089CF2C8u, f_088215C4, 0x089CF2D0u); }

/* (obj): 0x089CEF6C then 0x08821AA8. */
SFA_FUNC(089D1DA8, step_ef6c_then_1aa8) { two_steps(c, f_089CEF6C, 0x089D1DBCu, f_08821AA8, 0x089D1DC4u); }

/* (obj): +11 clear and 0x089D978C with 0x87 + (+116 bit 0). */
SFA_FUNC(089D961C, call_978c_by_116) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 116) & 1;
    *B(ARG(0) + 11) = 0;
    c->r[5] += 0x87;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0xFFFF;
    c->r[31] = 0x089D963Cu; f_089D978C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): y (+20) moved by its speed (+104), then 0x089DBF10. */
SFA_FUNC(089DAE38, fall_then_bf10) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 20);
    c->r[6] = *W(ARG(0) + 104);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] += c->r[6];
    *W(ARG(0) + 20) = c->r[5];
    c->r[31] = 0x089DAE54u; f_089DBF10(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): +38 / +82 cleared, the state (+4) on and 0x089DC488. */
SFA_FUNC(089DC3C4, restart_dc488) {
    c->r[29] -= 0x20;
    c->r[6] = *B(ARG(0) + 4);
    *H(ARG(0) + 38) = 0;
    c->r[6] += 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[6];
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = 0;
    c->r[31] = 0x089DC3E4u; f_089DC488(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By the object's state byte (+at, read signed or not into a1): zero runs first, else next (from a
 * 0x20 frame). */
static void by_state(Cpu *c, uint32_t at, int sgn, void (*first)(Cpu *), uint32_t b1,
                     void (*next)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = sgn ? (uint32_t)S8(ARG(0) + at) : *B(ARG(0) + at);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) { c->r[31] = b1; first(c); }
    else { c->r[31] = b2; next(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By the object's +75 sign: negative sets its step (+4) to 2, otherwise fn runs. */
static void by_75_or_step2(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    int live = (int32_t)c->r[5] >= 0;
    c->r[5] = 2;
    if (live) { c->r[31] = back; fn(c); }
    else *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By the fighter's +254: 0 when clear, else fn's result. */
static void if_254(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 254);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == 0) c->r[2] = 0;
    else { c->r[31] = back; fn(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (fighter): 0x088F333C when +254 is set, else 0. */
SFA_FUNC(088F3304, if_254_f333c) { if_254(c, f_088F333C, 0x088F3320u); }

/* (fighter): 0x088F7FD8 when +254 is set, else 0. */
SFA_FUNC(088F7FA0, if_254_f7fd8) { if_254(c, f_088F7FD8, 0x088F7FBCu); }

/* (fighter): +696 cleared, then 0x088FCBBC when +193 is set, else 0x088FCAC0. */
SFA_FUNC(088FCA84, by_193_clear_696) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 696) = 0;
    if (c->r[5] == 0) { c->r[31] = 0x088FCAB4u; f_088FCAC0(c); }
    else { c->r[31] = 0x088FCAA0u; f_088FCBBC(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x0890D9EC, or step 2 once its owner is gone (+75 negative). */
SFA_FUNC(0890DA18, d9ec_or_step2) { by_75_or_step2(c, f_0890D9EC, 0x0890DA44u); }

/* (obj): first 0x08916CD4, then 0x08916D54. */
SFA_FUNC(08916C98, state7_6cd4_6d54) { by_state(c, 7, 0, f_08916CD4, 0x08916CB4u, f_08916D54, 0x08916CC8u); }

/* (obj): first 0x0891FF3C, then 0x0891FFFC. */
SFA_FUNC(0891FF00, state7_ff3c_fffc) { by_state(c, 7, 0, f_0891FF3C, 0x0891FF1Cu, f_0891FFFC, 0x0891FF30u); }

/* (obj): first 0x089201AC, then 0x0886D678. */
SFA_FUNC(08920170, state7_01ac_d678) { by_state(c, 7, 0, f_089201AC, 0x0892018Cu, f_0886D678, 0x089201A0u); }

/* (obj): first 0x089202CC, then 0x0886D678. */
SFA_FUNC(08920290, state7_02cc_d678) { by_state(c, 7, 0, f_089202CC, 0x089202ACu, f_0886D678, 0x089202C0u); }

/* (obj): first 0x08922F24, then 0x089221A0. */
SFA_FUNC(08922EE8, state7_2f24_21a0) { by_state(c, 7, 0, f_08922F24, 0x08922F04u, f_089221A0, 0x08922F18u); }

/* (fighter): 0x089233D8 while +192 is clear, else 0x089235B4. */
SFA_FUNC(0892339C, by_192_33d8_35b4) { by_state(c, 192, 1, f_089233D8, 0x089233B8u, f_089235B4, 0x089233CCu); }

/* (obj): first 0x08925884, then 0x08925954. */
SFA_FUNC(08925848, state7_5884_5954) { by_state(c, 7, 0, f_08925884, 0x08925864u, f_08925954, 0x08925878u); }

/* (obj): first 0x089347E4, then 0x0886D678. */
SFA_FUNC(089347A8, state7_47e4_d678) { by_state(c, 7, 0, f_089347E4, 0x089347C4u, f_0886D678, 0x089347D8u); }

/* (obj): first 0x089367D4, then 0x0893682C. */
SFA_FUNC(08936798, state7_67d4_682c) { by_state(c, 7, 0, f_089367D4, 0x089367B4u, f_0893682C, 0x089367C8u); }

/* (obj): first 0x0893AF50, then 0x0893ACE0 (by +5). */
SFA_FUNC(0893AF14, state5_af50_ace0) { by_state(c, 5, 0, f_0893AF50, 0x0893AF30u, f_0893ACE0, 0x0893AF44u); }

/* (obj): first 0x0893F708, then 0x0893E9D0. */
SFA_FUNC(0893F6CC, state7_f708_e9d0) { by_state(c, 7, 0, f_0893F708, 0x0893F6E8u, f_0893E9D0, 0x0893F6FCu); }

/* (obj): first 0x089424B8, then 0x08942548 (by +6). */
SFA_FUNC(0894247C, state6_24b8_2548) { by_state(c, 6, 0, f_089424B8, 0x08942498u, f_08942548, 0x089424ACu); }

/* (obj): 0x08954694, or 0x08864740 once its owner is gone (+75 negative). */
SFA_FUNC(08954714, by_75_4694_or_4740) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    if ((int32_t)c->r[5] < 0) { c->r[31] = 0x08954744u; f_08864740(c); }
    else { c->r[31] = 0x08954730u; f_08954694(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08957628, or step 2 once its owner is gone (+75 negative). */
SFA_FUNC(08957654, d7628_or_step2) { by_75_or_step2(c, f_08957628, 0x08957680u); }

/* (obj): first 0x08957F94, then 0x08957F0C. */
SFA_FUNC(08957F58, state7_7f94_7f0c) { by_state(c, 7, 0, f_08957F94, 0x08957F74u, f_08957F0C, 0x08957F88u); }

/* (obj): +696 cleared, then first 0x089582A4, then 0x0886D678. */
SFA_FUNC(08958268, state7_82a4_d678) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 7);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 696) = 0;
    if (c->r[5] == 0) { c->r[31] = 0x08958284u; f_089582A4(c); }
    else { c->r[31] = 0x08958298u; f_0886D678(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): first 0x0896C084, then 0x0886D678. */
SFA_FUNC(0896C048, state7_c084_d678) { by_state(c, 7, 0, f_0896C084, 0x0896C064u, f_0886D678, 0x0896C078u); }

/* (obj): first 0x0896EC9C, then 0x0896ECF0. */
SFA_FUNC(0896EC60, state7_ec9c_ecf0) { by_state(c, 7, 0, f_0896EC9C, 0x0896EC7Cu, f_0896ECF0, 0x0896EC90u); }

/* (obj): first 0x08970F68, then 0x08971018 (by +5). */
SFA_FUNC(08970F2C, state5_0f68_1018) { by_state(c, 5, 0, f_08970F68, 0x08970F48u, f_08971018, 0x08970F5Cu); }

/* (obj): first 0x089711CC, then 0x08971288 (by +5). */
SFA_FUNC(08971190, state5_11cc_1288) { by_state(c, 5, 0, f_089711CC, 0x089711ACu, f_08971288, 0x089711C0u); }

/* (obj): first 0x08971428, then 0x0897144C (by +5). */
SFA_FUNC(089713EC, state5_1428_144c) { by_state(c, 5, 0, f_08971428, 0x08971408u, f_0897144C, 0x0897141Cu); }

/* (fighter): 0x08977DA4 while +193 is clear, else 0x08977F50. */
SFA_FUNC(08977D68, by_193_7da4_7f50) { by_state(c, 193, 1, f_08977DA4, 0x08977D98u, f_08977F50, 0x08977D84u); }

/* (fighter): 0x089784BC while +193 is clear, else 0x089786B4. */
SFA_FUNC(08978480, by_193_84bc_86b4) { by_state(c, 193, 1, f_089784BC, 0x089784B0u, f_089786B4, 0x0897849Cu); }

/* (obj): the owner's (+92) voice 0x225 for its character (+337), then 0x0898179C. */
SFA_FUNC(08981764, owner_voice_225) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = *W(c->r[16] + 92);
    c->r[6] = 0x225;
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] = (uint32_t)S8(ARG(0) + 337);
    c->r[31] = 0x08981784u; f_0887C408(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0898178Cu; f_0898179C(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): started (+4 1, +5 0, +6 7, +7 0) as look 0xF (0x0898B05C). */
SFA_FUNC(0898AFF4, start_look_f) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[5] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = (uint8_t)c->r[5];
    *B(ARG(0) + 7) = 0;
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0xF; c->r[31] = 0x0898B01Cu; f_0898B05C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): started (+4 1, +5 0, +6 7, +7 1) as look 0x10 (0x0898B05C). */
SFA_FUNC(0898B028, start_look_10) {
    c->r[29] -= 0x20;
    c->r[5] = 1;
    *B(ARG(0) + 4) = (uint8_t)c->r[5];
    c->r[6] = 7;
    *B(ARG(0) + 5) = 0;
    *B(ARG(0) + 6) = (uint8_t)c->r[6];
    *B(ARG(0) + 7) = (uint8_t)c->r[5];
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] = 0x10; c->r[31] = 0x0898B050u; f_0898B05C(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By the fighter's +192: 2 runs on2, anything else other (a2 left 2). */
static void by_192_is_2(Cpu *c, void (*on2)(Cpu *), uint32_t b1, void (*other)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 192);
    c->r[6] = 2;
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] == c->r[6]) { c->r[31] = b1; on2(c); }
    else { c->r[31] = b2; other(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* +696 set to 1, then by the state byte (+at, a2): zero runs first, else next. */
static void mark_696_by(Cpu *c, uint32_t at, int sgn, void (*first)(Cpu *), uint32_t b1,
                        void (*next)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[6] = sgn ? (uint32_t)S8(ARG(0) + at) : *B(ARG(0) + at);
    c->r[5] = 1;
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 696) = (uint8_t)c->r[5];
    if (c->r[6] == 0) { c->r[31] = b1; first(c); }
    else { c->r[31] = b2; next(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By whether the owner is gone (+75 bit 7): gone runs gone_fn, else live_fn. */
static void by_75_gone(Cpu *c, void (*gone_fn)(Cpu *), uint32_t b1, void (*live_fn)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    if (c->r[5] != 0) { c->r[31] = b1; gone_fn(c); }
    else { c->r[31] = b2; live_fn(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* A sound (a0) played (0x08809BE4), then fn (a0, a1) with the caller's two arguments. */
static void sound_then(Cpu *c, uint32_t snd, uint32_t b1, void (*fn)(Cpu *), uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    c->r[16] = ARG(0);
    c->r[17] = c->r[5];
    *W(c->r[29] + 24) = c->r[31];
    ARG(0) = snd; c->r[31] = b1; f_08809BE4(c);
    ARG(0) = c->r[16]; c->r[5] = c->r[17];
    c->r[31] = b2; fn(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* fn () then back to the mode menu with the caller's two arguments. */
static void free_then_menu(Cpu *c, void (*fn)(Cpu *), uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[17] = ARG(0);
    c->r[31] = b1; fn(c);
    ARG(0) = c->r[17]; c->r[5] = c->r[16];
    c->r[31] = b2; f_088325DC(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* (): the screen fade reset: brightness 1.0 (0x08E75B9C), the fade colour black (0x089E0BD8),
 * 0x08E75B9A set and 0x088054F0 (1). */
SFA_FUNC(0880AAC4, fade_reset) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = 0x3F800000u;
    c->f[12] = ARG(0);
    ARG(0) = 0x08E70000u;
    *W(ARG(0) + 23452) = c->f[12];
    ARG(0) = 0xFF000000u; c->r[31] = 0x0880AAE4u; f_089E0BD8(c);
    ARG(0) = 1;
    c->r[5] = 0x08E70000u;
    *H(c->r[5] + 23450) = (uint16_t)ARG(0);
    ARG(0) = 1; c->r[31] = 0x0880AAF8u; f_088054F0(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (a, b): sound 0x96, then 0x08824AA0 (a, b). */
SFA_FUNC(08824D34, sound96_then_4aa0_a) { sound_then(c, 0x96, 0x08824D54u, f_08824AA0, 0x08824D60u); }

/* (a, b): sound 0x96, then 0x08824AA0 (a, b) (a second caller). */
SFA_FUNC(08824EE8, sound96_then_4aa0_b) { sound_then(c, 0x96, 0x08824F08u, f_08824AA0, 0x08824F14u); }

/* (a, b): sound 0x78, then 0x08826EC4 (a, b). */
SFA_FUNC(088270CC, sound78_then_6ec4) { sound_then(c, 0x78, 0x088270ECu, f_08826EC4, 0x088270F8u); }

/* (rec): 0x08809FC8 and 0x0880AA74, then the record's +2 / +4 set to 5 and +6 cleared. */
SFA_FUNC(0882D218, rec_reset_5) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0882D22Cu; f_08809FC8(c);
    c->r[31] = 0x0882D234u; f_0880AA74(c);
    ARG(0) = 5;
    *H(c->r[16] + 2) = (uint16_t)ARG(0);
    *H(c->r[16] + 4) = (uint16_t)ARG(0);
    *H(c->r[16] + 6) = 0;
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (game, state): the select portraits freed, then back to the mode menu. */
SFA_FUNC(0883864C, portraits_free_to_menu) { free_then_menu(c, f_08814320, 0x08838668u, 0x08838674u); }

/* (game, state): slots 29..13 freed, then back to the mode menu. */
SFA_FUNC(0883C364, slots_free_to_menu) { free_then_menu(c, f_08814574, 0x0883C380u, 0x0883C38Cu); }

/* (fighter): knocked down (+7 1, 0x0885D6C4), or 0x08861848 once the owner is gone. */
SFA_FUNC(0885D92C, knocked_or_61848) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 75);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x80;
    int live = c->r[5] == 0;
    c->r[5] = 1;
    if (live) { c->r[31] = 0x0885D960u; f_08861848(c); }
    else {
        *B(ARG(0) + 7) = (uint8_t)c->r[5];
        c->r[31] = 0x0885D94Cu; f_0885D6C4(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* An object's kind (+9) set, 0x0888239C, then 0x0887DF88 with the look. */
static void kind_then_look(Cpu *c, uint32_t kind, uint32_t look, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = kind;
    *B(c->r[16] + 9) = (uint8_t)ARG(0);
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = c->r[16]; c->r[31] = b1; f_0888239C(c);
    ARG(0) = c->r[16];
    c->r[5] = look; c->r[31] = b2; f_0887DF88(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): kind 1, look 0x25. */
SFA_FUNC(0888223C, kind1_look25) { kind_then_look(c, 1, 0x25, 0x0888225Cu, 0x08882268u); }

/* (obj): kind 2, look 0x26. */
SFA_FUNC(08882278, kind2_look26) { kind_then_look(c, 2, 0x26, 0x08882298u, 0x088822A4u); }

/* (obj, _, which): the palette 0x08883B50 picks for which loaded into slot 1 (0x0880AEA8 (1, it, 0,
 * the object's +13, 1)). */
SFA_FUNC(08883B10, obj_palette_pick) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[31];
    ARG(0) = c->r[6]; c->r[31] = 0x08883B28u; f_08883B50(c);
    c->r[7] = *B(c->r[16] + 13);
    ARG(0) = 1; c->r[5] = c->r[2]; c->r[6] = 0; c->r[8] = 1;
    c->r[31] = 0x08883B40u; f_0880AEA8(c);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}

/* (fighter): 0x088FB8A8 when +192 is 2, else 0x088FB684. */
SFA_FUNC(088FB644, by_192_b8a8_b684) { by_192_is_2(c, f_088FB8A8, 0x088FB664u, f_088FB684, 0x088FB678u); }

/* (fighter): 0x089046FC when +192 is 2, else 0x08904520. */
SFA_FUNC(089044E0, by_192_46fc_4520) { by_192_is_2(c, f_089046FC, 0x08904500u, f_08904520, 0x08904514u); }

/* (fighter): +696 set, then 0x0893C37C while +193 is clear, else 0x0893C51C. */
SFA_FUNC(0893C33C, mark_by_193_c37c_c51c) { mark_696_by(c, 193, 1, f_0893C37C, 0x0893C35Cu, f_0893C51C, 0x0893C370u); }

/* (fighter): 0x089521DC when +192 is 2, else 0x08952000. */
SFA_FUNC(08951FC0, by_192_21dc_2000) { by_192_is_2(c, f_089521DC, 0x08951FE0u, f_08952000, 0x08951FF4u); }

/* (obj): +696 set, then first 0x08958360, then 0x0886D678. */
SFA_FUNC(08958320, mark_state7_8360_d678) { mark_696_by(c, 7, 0, f_08958360, 0x08958340u, f_0886D678, 0x08958354u); }

/* (obj): 0x08977BF8, or 0x08861848 once the owner is gone. */
SFA_FUNC(0897561C, gone_7bf8_else_61848) { by_75_gone(c, f_08977BF8, 0x0897563Cu, f_08861848, 0x08975650u); }

/* (fighter): 0x0897594C when +760 has any of 0x70, else 0x089759BC. */
SFA_FUNC(08975864, by_760_594c_59bc) {
    c->r[29] -= 0x20;
    c->r[5] = *H(ARG(0) + 760);
    *W(c->r[29] + 16) = c->r[31];
    c->r[5] &= 0x70;
    if (c->r[5] != 0) { c->r[31] = 0x08975884u; f_0897594C(c); }
    else { c->r[31] = 0x08975898u; f_089759BC(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08861848 once the owner is gone, else 0x0897EF7C. */
SFA_FUNC(0897EC28, gone_61848_else_ef7c) { by_75_gone(c, f_08861848, 0x0897EC48u, f_0897EF7C, 0x0897EC5Cu); }

/* (fighter): the countdown (+82) stepped; at 0 the fighter leaves play (+591 / +237 clear) by
 * 0x08987064. */
SFA_FUNC(08986F78, countdown_leave) {
    c->r[29] -= 0x20;
    c->r[6] = (uint32_t)S16(ARG(0) + 82) - 1;
    c->r[7] = c->r[6] << 16;
    c->r[5] = (uint32_t)((int32_t)c->r[7] >> 16);
    *W(c->r[29] + 16) = c->r[31];
    *H(ARG(0) + 82) = (uint16_t)c->r[6];
    if (c->r[5] == 0) {
        *B(ARG(0) + 591) = 0;
        *B(ARG(0) + 237) = 0;
        c->r[31] = 0x08986FA4u; f_08987064(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* By the parent's (+88) first byte: set moves the object (0x088219B0), clear runs 0x0898DA68. */
static void by_parent_flag(Cpu *c, uint32_t b1, uint32_t b2) {
    c->r[29] -= 0x20;
    c->r[5] = *W(ARG(0) + 88);
    c->r[5] = *B(c->r[5]);
    *W(c->r[29] + 16) = c->r[31];
    if (c->r[5] != 0) { c->r[31] = b1; f_088219B0(c); }
    else { c->r[31] = b2; f_0898DA68(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): moved while its parent is on, else 0x0898DA68. */
SFA_FUNC(0898D724, by_parent_a) { by_parent_flag(c, 0x0898D744u, 0x0898D758u); }

/* (obj): the same (a second kind). */
SFA_FUNC(0898D7F8, by_parent_b) { by_parent_flag(c, 0x0898D818u, 0x0898D82Cu); }

/* (fighter): +696 cleared, then 0x0899A9B8 while +193 is clear, else 0x0899AB0C. */
SFA_FUNC(0899A97C, by_193_a9b8_ab0c) {
    c->r[29] -= 0x20;
    c->r[5] = (uint32_t)S8(ARG(0) + 193);
    *W(c->r[29] + 16) = c->r[31];
    *B(ARG(0) + 696) = 0;
    if (c->r[5] == 0) { c->r[31] = 0x0899A9ACu; f_0899A9B8(c); }
    else { c->r[31] = 0x0899A998u; f_0899AB0C(c); }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (obj): 0x08861848 and 0x0899E9C4, then 0x0886469C once the owner is gone (+75 negative). */
SFA_FUNC(0899E984, step_then_free_if_gone) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x0899E998u; f_08861848(c);
    ARG(0) = c->r[16]; c->r[31] = 0x0899E9A0u; f_0899E9C4(c);
    ARG(0) = (uint32_t)S8(c->r[16] + 75);
    if ((int32_t)ARG(0) < 0) { ARG(0) = c->r[16]; c->r[31] = 0x0899E9B4u; f_0886469C(c); }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (fighter): 0x089AB468 when +254 is set, else 0. */
SFA_FUNC(089AB430, if_254_b468) { if_254(c, f_089AB468, 0x089AB44Cu); }

/* (fighter): 0x089AECC4 when +192 is 2, else 0x089AEAA0. */
SFA_FUNC(089AEA60, by_192_ecc4_eaa0) { by_192_is_2(c, f_089AECC4, 0x089AEA80u, f_089AEAA0, 0x089AEA94u); }

/* (obj): 0x089AF87C when +3 is set, then 0x08876520. */
SFA_FUNC(089AF558, kind_f87c_then_6520) {
    c->r[29] -= 0x20;
    c->r[5] = *B(ARG(0) + 3);
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[5] != 0) { ARG(0) = c->r[16]; c->r[31] = 0x089AF578u; f_089AF87C(c); }
    ARG(0) = c->r[16]; c->r[31] = 0x089AF580u; f_08876520(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): +696 set, then first 0x089B0694, then 0x0886D678. */
SFA_FUNC(089B0654, mark_state7_0694_d678) { mark_696_by(c, 7, 0, f_089B0694, 0x089B0674u, f_0886D678, 0x089B0688u); }

/* (obj): its state (+5) on when 0x089D89A4 says so. */
SFA_FUNC(089D8A98, step_if_89a4) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x089D8AACu; f_089D89A4(c);
    if (c->r[2] != 0) {
        ARG(0) = *B(c->r[16] + 5) + 1;
        *B(c->r[16] + 5) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (obj): its state (+4) on, 0x089DBF60, then 0x089DC0A8 with its +116. */
SFA_FUNC(089DA534, step_bf60_c0a8) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = ARG(0);
    c->r[5] = *B(c->r[16] + 4);
    *W(c->r[29] + 20) = c->r[31];
    c->r[5] += 1;
    *B(c->r[16] + 4) = (uint8_t)c->r[5];
    c->r[31] = 0x089DA554u; f_089DBF60(c);
    c->r[5] = *B(c->r[16] + 116);
    ARG(0) = c->r[16]; c->r[31] = 0x089DA560u; f_089DC0A8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}
