/* The save screen's small pieces around the PSP's save dialog: its list mode, the busy flag, the
 * memory sticks counted, a load started by number, and a load into memory through the dialog.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"

void f_089E352C(Cpu *c);   /* the dialog's list mode */
void f_089E3EA8(Cpu *c);   /* (): whether the dialog is still busy */
void f_08816AE4(Cpu *c);   /* (): the memory sticks counted */
void f_08816FBC(Cpu *c);   /* (0, slot) */
void f_08816EDC(Cpu *c);   /* (load, n): a load started */
void f_089E3158(Cpu *c);   /* (name): the save's name */
void f_089E36D0(Cpu *c);   /* (parameters, name, to, bytes): the dialog's parameters set */
void hle_sceUtilitySavedataInitStart(Cpu *c);

#define SAVE           0x08D5C7C0u   /* the save dialog's parameters */
#define SAVE_BUSY      0x08A077CCu   /* u8: set while the dialog runs */
#define STICK_SLOTS    0x09523C70u   /* s8 x 8: a slot with a memory stick */
#define DIALOG_STATE   (0x08AD0000u + 15672)

/* The save dialog's list mode, straight through. */
SFA_FUNC(08816B74, save_list_start_framed) { f_089E352C(c); }

/* The busy flag cleared once the dialog is no longer busy. */
SFA_FUNC(08816E84, busy_byte_clear) {
    if (*B(SAVE_BUSY) == 0) return;
    f_089E3EA8(c);
    if (RESULT == 0) *B(SAVE_BUSY) = 0;
}

/* The memory sticks counted, and 0x08816FBC (0, slot) for each slot that has one. */
SFA_FUNC(08816F5C, sticks_each) {
    f_08816AE4(c);
    for (uint32_t slot = 0; slot < 8; slot++)
        if (S8(STICK_SLOTS + slot) != 0) { ARG(0) = 0; ARG(1) = slot; f_08816FBC(c); }
}

/* (p): p's +4 = 0x4F and +2 = 9, and the load its +10 names starts (with its +3). */
SFA_FUNC(08817D30, load_by_10) {
    gaddr p = ARG(0);
    *B(p + 4) = 0x4F;
    *B(p + 2) = 9;
    ARG(2) = (uint32_t)(int32_t)S8(p + 3);
    ARG(0) = (uint32_t)(int32_t)S8(p + 10); ARG(1) = ARG(2); f_08816EDC(c);
}

/* (.., name, to, n): a load into `to`: the dialog's parameters with the save's name and n blocks of
   512 bytes (no limit for 0), and the dialog started. -1 when it refuses; else the dialog's state
   = 0x100 and 0. */
SFA_FUNC(089E3B6C, save_load_into) {
    uint32_t name = ARG(1), to = ARG(2), n = ARG(3);
    ARG(0) = name;
    f_089E3158(c);
    ARG(3) = n != 0 ? n << 9 : 0xFFFFFFFFu;
    ARG(0) = SAVE; ARG(1) = RESULT; ARG(2) = to; f_089E36D0(c);
    ARG(0) = SAVE; hle_sceUtilitySavedataInitStart(c);
    if (RESULT & 0x80000000u) { RETURN(0xFFFFFFFFu); return; }
    *W(DIALOG_STATE) = 0x100;
    RETURN(0);
}

/* ---- the save screen's question ---------------------------------------------------------------- */

void f_08818BA4(Cpu *c);   /* (screen): the question's answer: 1 yes, -1 no */
void f_088168E0(Cpu *c);   /* (kind, slot): the save */
void f_08816A78(Cpu *c);   /* (kind, slot): the load */

/* (p): the save screen asks before it saves or loads. Without a memory stick (p + 7) step 6 with the
   text 0x13. Answered no: step 8 with the text 0x49 (0x4A for a load) and -1 at +9; answered yes, once
   the dialog is no longer busy: step 3 and the save (text 0xD) or the load (text 0x10) of the kind at
   +10 in the slot at +3. */
SFA_FUNC(08817A4C, save_screen_ask) {
    gaddr p = ARG(0);
    if (S8(p + 7) == 0) { *B(p + 2) = 6; *B(p + 4) = 0x13; *B(p + 9) = 0; return; }
    f_08818BA4(c);
    int32_t answer = (int32_t)RESULT;
    if (answer == -1) {
        *B(p + 4) = S8(p + 8) == 0 ? 0x4A : 0x49;
        *B(p + 2) = 8;
        *B(p + 9) = 0xFF;
        return;
    }
    if (answer != 1) return;
    ARG(0) = 1; ARG(1) = 1; f_089E3EA8(c);
    if (RESULT == 0) return;
    int32_t saving = S8(p + 8);
    *B(p + 2) = 3;
    uint32_t kind = (uint32_t)(int32_t)S8(p + 10), slot = (uint32_t)(int32_t)S8(p + 3);
    ARG(2) = slot;
    ARG(0) = kind; ARG(1) = slot;
    if (saving != 0) { *B(p + 4) = 0xD; f_088168E0(c); }
    else { *B(p + 4) = 0x10; f_08816A78(c); }
}

/* (p, yes, no): the question's answer moves the screen: yes to step `yes`, no to step `no` with -1 at
   +11. */
static void answer_moves(Cpu *c, uint8_t yes, uint8_t no) {
    gaddr p = ARG(0);
    f_08818BA4(c);
    int32_t answer = (int32_t)RESULT;
    if (answer == 1) *B(p + 2) = yes;
    else if (answer == -1) { *B(p + 2) = no; *B(p + 11) = 0xFF; }
}
SFA_FUNC(08817F94, save_screen_answer_5_7) { answer_moves(c, 5, 7); }
SFA_FUNC(088183CC, save_screen_answer_0_1) { answer_moves(c, 0, 1); }

/* ---- the dialog's answers, the memory stick, a load started ---- */

#define SAVE_STATE     0x08AD7CD0u   /* u32: the dialog's last state */
#define SAVE_EVENT     0x08AD7CD4u   /* u32 */
#define STICK_DEVICE   0x08A01DC0u   /* "fatms0:" */
#define STICK_INSERTED 0x02425823u   /* the device command: is a stick in */
#define STICK_COUNT    (0x09523C60u + 7)   /* u8 */
#define SAVE_NAME_TAIL 0x08AD3D28u   /* 16 bytes copied to the parameters' +0x5DC */
#define LOAD_BUFFER    0x08D5CDD4u   /* 0x8000 bytes */
#define LOAD_ENTRIES   0x08A07768u   /* 16 bytes a load */
#define LIST_BLOCK     0x08D5CDC0u   /* 0x14 bytes */

void f_089E3400(Cpu *c); void f_089E3248(Cpu *c); void f_089F3430(Cpu *c); void f_089F3470(Cpu *c);
void f_089E31E0(Cpu *c); void f_089E3D08(Cpu *c); void f_089E37EC(Cpu *c);
void hle_sceIoDevctl(Cpu *c);

/* 1 when the dialog's +28 is 1. */
SFA_FUNC(089E3CE0, save_word_28_is_1) { RETURN(*W(SAVE + 28) == 1 ? 1 : 0); }

/* The event word. */
SFA_FUNC(089E3EA8, word_at_8ad7cd4) { RETURN(*W(SAVE_EVENT)); }

/* The save's outcome by the dialog's last state: 0x089E3400's answer for 0 and for 0x80110005, -0x100
   for the other errors, and -1 for the rest. */
SFA_FUNC(089E3C74, save_outcome) {
    uint32_t state = *W(SAVE_STATE);
    if (state == 0x80110005u || state == 0) { ARG(0) = SAVE; f_089E3400(c); }
    else RETURN((state & 0x80000000u) ? 0xFFFFFF00u : 0xFFFFFFFFu);
}

/* The stick device asked whether a stick is in (four bytes back at `out`): below 0 when it fails, else
   whether the answer is 1. */
static int32_t stick_ask(Cpu *c, gaddr out) {
    ARG(0) = STICK_DEVICE; ARG(1) = STICK_INSERTED; ARG(2) = 0; ARG(3) = 0; c->r[8] = out; c->r[9] = 4;
    hle_sceIoDevctl(c);
    if ((int32_t)RESULT < 0) return (int32_t)RESULT;
    return *W(out) == 1;
}

/* (n): 1 when the memory stick is there, asked twice; 0 for any n but 0. The answers come back
   through the frame, so it stays. */
SFA_FUNC(089E3D08, stick_present) {
    uint32_t n = ARG(0), found = 0;
    c->r[29] -= 0x40;
    gaddr sp = c->r[29];
    if (n == 0 && stick_ask(c, sp + 0x20) > 0 && stick_ask(c, sp + 0x24) > 0) found = 1;
    c->r[29] += 0x40;
    RETURN(found);
}

/* The eight slots asked for a stick: their answers to STICK_SLOTS and how many are there. */
SFA_FUNC(08816AE4, sticks_count) {
    int8_t count = 0;
    for (uint32_t i = 0; i < 8; i++) {
        ARG(0) = i; f_089E3D08(c);
        *B(STICK_SLOTS + i) = (uint8_t)RESULT;
        if ((int8_t)RESULT != 0) count++;
    }
    *B(STICK_COUNT) = (uint8_t)count;
}

/* (params, name, to, bytes): the dialog's parameters filled (0x089E3248), mode 0, the place and size
   at +116 / +120, and the name's tail copied to +0x5DC. */
SFA_FUNC(089E36D0, save_params_load) {
    gaddr p = ARG(0);
    uint32_t to = ARG(2), bytes = ARG(3);
    f_089E3248(c);
    *W(p + 48) = 0;
    *W(p + 116) = to;
    *W(p + 120) = bytes;
    ARG(0) = p + 0x5DC; ARG(1) = SAVE_NAME_TAIL; ARG(2) = 0x10; f_089F3430(c);
}

/* (load): a load starts: its name (0x089E3158), the parameters into LOAD_BUFFER, and the dialog.
   Gives 0. */
SFA_FUNC(089E37EC, save_load_start) {
    f_089E3158(c);
    ARG(0) = SAVE; ARG(1) = RESULT; ARG(2) = LOAD_BUFFER; ARG(3) = 0x8000; f_089E36D0(c);
    ARG(0) = SAVE; hle_sceUtilitySavedataInitStart(c);
    RETURN(0);
}

/* (n): the n-th load started. */
SFA_FUNC(08816EDC, save_load_nth) { ARG(0) = (ARG(0) << 4) + LOAD_ENTRIES; f_089E37EC(c); }

/* The dialog's list mode: the list block cleared, the parameters reset (0x089E31E0), mode 8 with the
   block at +1488, and the dialog. */
SFA_FUNC(089E352C, save_list_start) {
    ARG(0) = LIST_BLOCK; ARG(1) = 0; ARG(2) = 0x14; f_089F3470(c);
    ARG(0) = SAVE; f_089E31E0(c);
    *W(SAVE + 48) = 8;
    *W(SAVE + 1488) = LIST_BLOCK;
    ARG(0) = SAVE; hle_sceUtilitySavedataInitStart(c);
}

/* ---- a save from the save screen ---- */

#define SAVE_DATA      0x08AEF4D8u   /* 0x12000 bytes */
#define SAVE_HEAD      0x08AEF4CCu
#define SAVE_MARK      0x3399
#define SAVE_SIZES     0x08A077B8u   /* u32 by kind */
#define SAVE_SCREEN    0x09523C60u   /* +6 the slot, +8 busy, +12 the kind */
#define SAVE_WRITTEN   0x0951F94Bu

void f_089E0DC4(Cpu *c);   /* (to, from, n): copied */
void f_089E30F0(Cpu *c); void f_089E3AB0(Cpu *c); void f_08816FBC(Cpu *c); void f_089E39B8(Cpu *c);

static void save_copy(Cpu *c, uint32_t at, gaddr from, uint32_t n) { ARG(0) = SAVE_DATA + at; ARG(1) = from; ARG(2) = n; f_089E0DC4(c); }

/* (kind, slot): a save from the save screen: the save's data cleared and filled (kind 0: the mark and
   six blocks of the game's settings and records; kind 1: the mark and the 0x174C bytes at 0x09517E38),
   its head (0x089E30F0), SAVE_WRITTEN set, and the save itself (the kind's name and size); then
   0x08816FBC (1, slot), and the save's answer is given. */
SFA_FUNC(088168E0, save_screen_save) {
    uint32_t kind = ARG(0), slot = ARG(1);
    *B(SAVE_SCREEN + 6) = (uint8_t)slot;
    *B(SAVE_SCREEN + 8) = 1;
    *B(SAVE_SCREEN + 12) = (uint8_t)kind;
    for (uint32_t i = 0; i < 18432; i++) *W(SAVE_DATA + 4 * i) = 0;
    if ((int32_t)kind == 0) {
        *W(SAVE_DATA + 640) = SAVE_MARK;
        save_copy(c, 0x284, 0x08A058A0u, 0x208);
        save_copy(c, 0x48C, 0x08A05AA8u, 0x17C0);
        save_copy(c, 0x1C4C, 0x08A07268u, 0x3C0);
        save_copy(c, 0x200C, 0x08A07628u, 0x140);
        save_copy(c, 0x214C, 0x09519588u, 0x13F8);
        save_copy(c, 0x3544, 0x08A05894u, 4);
    } else if ((int32_t)kind == 1) {
        *W(SAVE_DATA + 640) = SAVE_MARK;
        save_copy(c, 0x284, 0x09517E38u, 0x174C);
    }
    ARG(0) = SAVE_HEAD; f_089E30F0(c);
    *B(SAVE_WRITTEN) = 1;
    ARG(0) = slot; ARG(1) = LOAD_ENTRIES + (kind << 4); ARG(2) = SAVE_DATA; ARG(3) = *W(SAVE_SIZES + (kind << 2));
    c->r[8] = SAVE_HEAD; c->r[9] = 0x80000000u;
    f_089E3AB0(c);
    uint32_t answer = RESULT;
    ARG(0) = 1; ARG(1) = slot; f_08816FBC(c);
    RETURN(answer);
}

/* (-, kind): the room the kind's save needs. */
SFA_FUNC(08816B90, save_room_by_kind) { ARG(0) = *W(SAVE_SIZES + (ARG(1) << 2)); f_089E39B8(c); }

/* The free room on the memory stick once the dialog's list mode (8) has answered: the two words of its
   block (+1488) multiplied; -1 otherwise. */
SFA_FUNC(089E358C, stick_free_room) {
    ARG(0) = SAVE; f_089E3400(c);
    if (RESULT != 0 || *W(SAVE + 48) != 8) { RETURN(0xFFFFFFFFu); return; }
    gaddr block = *W(SAVE + 1488);
    RETURN(*W(block + 4) * *W(block));
}

#include "../guest_mem.h"


void f_089E6D9C(Cpu *c);
void f_089E6E40(Cpu *c);
void f_089E7B18(Cpu *c);
void f_089E7B1C(Cpu *c);
void f_089ED064(Cpu *c);
void f_089ED33C(Cpu *c);
void f_089EFE9C(Cpu *c);
void f_089F0E28(Cpu *c);
void hle_sceGeDrawSync(Cpu *c);
void hle_sceGeListEnQueue(Cpu *c);
void hle_sceGeListSync(Cpu *c);
void hle_sceKernelPowerUnlock(Cpu *c);
void hle_sceUtilitySavedataShutdownStart(Cpu *c);
void hle_sceUtilitySavedataUpdate(Cpu *c);
void f_089E32CC(Cpu *c); void f_089E3C30(Cpu *c); void f_089E6D94(Cpu *c); void f_089E7AE4(Cpu *c); void f_089E7B34(Cpu *c); void f_089ED320(Cpu *c);





/* The save dialog's step, by its state (0x08AD7CD0): 3 starts its shutdown and unlocks the power
   switch (the byte at 0x08AD7CCD cleared), 2 waits for the drawing and updates it; both return
   -1, as does any other state but 0 and 0x80110005, which clear the word at 0x08AD3D38 and
   return 0. A 0x20 frame. */
SFA_FUNC(089E32CC, save_dialog_step) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    uint32_t state = *W(0x08AD7CD0u);
    ARG(0) = state;
    *W(c->r[29] + 16) = ra;
    c->r[2] = 0xFFFFFFFFu;
    if (state == 3) {
        ARG(1) = 2;
        hle_sceUtilitySavedataShutdownStart(c);
        ARG(0) = 0; hle_sceKernelPowerUnlock(c);
        ARG(0) = 0x08AD0000u;
        *B(0x08AD7CCDu) = 0;
        c->r[2] = 0xFFFFFFFFu;
    } else if (state == 2) {
        ARG(0) = 3; ARG(1) = 0; f_089E7AE4(c);
        ARG(0) = 1; hle_sceUtilitySavedataUpdate(c);
        c->r[2] = 0xFFFFFFFFu;
    } else {
        ARG(1) = 0x80110000u;
        if (state != 0) ARG(1) = 0x80110005u;
        if (state == 0 || state == 0x80110005u) {
            ARG(0) = 0x08AD0000u;
            *W(0x08AD3D38u) = 0;
            c->r[2] = 0;
        }
    }
    c->r[31] = ra; c->r[29] += 0x20;
}

/* The save dialog's step while it is up (the word at 0x08AD3D38 has 1 in its second byte);
   otherwise the word is cleared and 0 returned. A 0x10 frame. */
SFA_FUNC(089E3C30, save_dialog_poll) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x10;
    ARG(0) = 0x08AD0000u;
    ARG(2) = *W(0x08AD3D38u) & 0xFF00;
    ARG(1) = 0x100;
    *W(c->r[29]) = ra;
    if (ARG(2) != 0x100) {
        *W(0x08AD3D38u) = 0;
        c->r[2] = 0;
    } else {
        f_089E32CC(c);
    }
    c->r[31] = ra; c->r[29] += 0x10;
}


void f_08816FBC(Cpu *c);

/* Two ways out of a routine with s0..s5 kept in a 0x30 frame. */
static void tail_s0_s5_frame30(Cpu *c) {
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28); c->r[20] = *W(c->r[29] + 32); c->r[21] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* The end of a routine with a 0x30 frame (s0 the object, s1 a value): the object's +2 becomes s1
   and its +4 0x13; s0, s1 and the return address are given back. */
SFA_FUNC(088189C4, tail_set_2_and_13_frame30) {
    ARG(0) = 0x13;
    *B(c->r[16] + 2) = (uint8_t)c->r[17];
    *B(c->r[16] + 4) = 0x13;
    c->r[16] = *W(c->r[29] + 32); c->r[17] = *W(c->r[29] + 36); c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* The same in a 0x20 frame. */
SFA_FUNC(08818B20, tail_set_2_and_13_frame20) {
    ARG(0) = 0x13;
    *B(c->r[16] + 2) = (uint8_t)c->r[17];
    *B(c->r[16] + 4) = 0x13;
    c->r[16] = *W(c->r[29] + 16); c->r[17] = *W(c->r[29] + 20); c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}

/* The end of a routine with s0..s5 kept (0x30 frame): 0x08816FBC on (3, s1's +6), then 0xFFFFFF41
   (an error number) returned. */
SFA_FUNC(088170A8, tail_6fbc_error) {
    ARG(1) = (uint32_t)S8(c->r[17] + 6);
    ARG(0) = 3;
    call(c, f_08816FBC, 0x088170B4u);
    c->r[2] = 0xFFFFFF41u;
    tail_s0_s5_frame30(c);
}



/* (obj): when any of buttons 0x8180 is held (the word at 0x08B014D8): at step 15, +2 = 5, +9 = 1 and
 * step 1; at any other step, +2 cleared. */
SFA_FUNC(08818A50, obj_on_buttons_8180) {
    ARG(1) = *W(0x08B014D8u) & 0x8180u;
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S8(ARG(0) + 4);
    ARG(2) = 0xF;
    int other = ARG(1) != ARG(2);
    if (other) { *B(ARG(0) + 2) = 0; return; }
    *B(ARG(0) + 2) = 5;
    *B(ARG(0) + 9) = 1;
    *B(ARG(0) + 4) = 1;
}



void f_08816FBC(Cpu *c);
void f_089E0DC4(Cpu *c);

/* The end of a routine (s0..s5 kept, 0x30 frame): 0x089E0DC4 (0x0951A980, 0x08AF1624, 0x13F8),
 * 0x08816FBC (2, s1's +6); s0 returned. */
SFA_FUNC(088171FC, tail_0dc4_6fbc) {
    ARG(0) = 0x08AF0000u;
    ARG(1) = 0x08AF1624u;
    ARG(2) = 0x13F8;
    ARG(0) = 0x0951A980u;
    call(c, f_089E0DC4, 0x08817218u);
    ARG(1) = (uint32_t)S8(c->r[17] + 6);
    ARG(0) = 2;
    call(c, f_08816FBC, 0x08817224u);
    c->r[2] = c->r[16];
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_0880A39C(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void f_08823338(Cpu *c);
void f_088D2B54(Cpu *c);

/* A reset: 0x0880A39C, 0x08822934, 0x08823304, 0x088D2B54, then 0x08823338 (6, k) for k = 0x10..0x14
 * and 0x19 (0x20 frame). */
SFA_FUNC(088177A0, reset_and_six_3338) {
    static const uint8_t ks[6] = { 0x10, 0x11, 0x12, 0x13, 0x14, 0x19 };
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    call(c, f_0880A39C, 0x088177B0u);
    call(c, f_08822934, 0x088177B8u);
    call(c, f_08823304, 0x088177C0u);
    call(c, f_088D2B54, 0x088177C8u);
    for (int i = 0; i < 6; i++) {
        ARG(0) = 6; ARG(1) = ks[i];
        c->r[31] = 0x088177D4u + 12u * (uint32_t)i; f_08823338(c);
    }
    frame_out(c);
}

/* (obj): when any of the buttons 0x8180 in the word at 0x08B014D8 is held, +2 = 8, +9 = -1 and step
 * 0x50 (5 and 0x49 when its +5 is not 4). */
SFA_FUNC(0881830C, by_buttons_8180_step) {
    ARG(2) = (uint32_t)S8(ARG(0) + 5);
    ARG(1) = *W(0x08B014D8u);
    ARG(1) &= 0x8180;
    int four = ARG(2) == 4;
    int none = ARG(1) == 0;
    ARG(1) = four ? 8 : 5;
    if (none) return;
    *B(ARG(0) + 2) = (uint8_t)ARG(1);
    ARG(1) = four ? 0x50 : 0x49;
    *B(ARG(0) + 9) = 0xFF;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
}

/* (obj): +2 = 1 while its +7 is set; else, when any of the buttons 0x8180 in the word at 0x08B014D8 is
 * held, +2 = 5, +9 = -1 and step 0x49 (0x4A when its +8 is clear). */
SFA_FUNC(08818368, by_7_or_buttons_8180) {
    ARG(1) = (uint32_t)S8(ARG(0) + 7);
    int set = ARG(1) != 0;
    ARG(1) = 1;
    if (set) { *B(ARG(0) + 2) = 1; return; }
    ARG(1) = *W(0x08B014D8u) & 0x8180;
    int held = ARG(1) != 0;
    ARG(1) = 5;
    if (!held) return;
    *B(ARG(0) + 2) = 5;
    ARG(1) = (uint32_t)S8(ARG(0) + 8);
    *B(ARG(0) + 9) = 0xFF;
    ARG(1) = ARG(1) == 0 ? 0x4A : 0x49;
    *B(ARG(0) + 4) = (uint8_t)ARG(1);
}



void f_0887C4CC(Cpu *c);

/* (obj): when any of the buttons 0x8180 in the word at 0x08B014D8 is down: step (+4) 0x13 becomes 0x35;
 * any other step, 0x0887C4CC (0, 0x2F, 0xC0), +2 = 5, +9 = 1 and step 1 (0x20 frame). */
SFA_FUNC(088188A8, by_buttons_8180_step_88a8) {
    gaddr o = frame_x_in(c);
    ARG(1) = *W(0x08B014D8u);
    ARG(0) = ARG(1) & 0x8180;
    if (ARG(0) != 0) {
        ARG(0) = (uint32_t)S8(o + 4);
        ARG(1) = 0x13;
        int other = ARG(0) != 0x13;
        ARG(0) = 0;
        if (other) {
            ARG(1) = 0x2F;
            ARG(2) = 0xC0; call(c, f_0887C4CC, 0x088188F4u);
            ARG(0) = 5;
            ARG(1) = 1;
            *B(o + 2) = 5;
            *B(o + 9) = 1;
            *B(o + 4) = 1;
        } else {
            ARG(0) = 0x35;
            *B(o + 4) = 0x35;
        }
    }
    frame_s0_out(c);
}



void f_0880A39C(Cpu *c);
void f_08822934(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823304(Cpu *c);
void f_08823338(Cpu *c);
void f_088D2B54(Cpu *c);

/* (rec): +2 = 1, +4 = 0x4F, +3 cleared, then 0x0880A39C, 0x08822934, 0x08823304, 0x088D2B54, new
 * objects 0x08822EAC (0x99, 12) and (0x99, 13), 0x08823338 (0x18, k) for k 0..2 and 0x08823338 (6,
 * 0x10) and (6, 0x19) (s0 kept, 0x20 frame). */
SFA_FUNC(0881817C, start_scene_objects) {
    frame_s0_save(c);
    gaddr o;
    ARG(1) = 1;
    ARG(2) = 0x4F;
    *B(ARG(0) + 2) = 1;
    *B(ARG(0) + 4) = 0x4F;
    *B(ARG(0) + 3) = 0; call(c, f_0880A39C, 0x088181A0u);
    call(c, f_08822934, 0x088181A8u);
    call(c, f_08823304, 0x088181B0u);
    call(c, f_088D2B54, 0x088181B8u);
    ARG(0) = 0x99; ARG(1) = 0xC; call(c, f_08822EAC, 0x088181C4u);
    ARG(0) = 0x99; ARG(1) = 0xD; call(c, f_08822EAC, 0x088181D0u);
    o = 0;
    ARG(0) = 0x18;
    int more;
    do {
        ARG(1) = o; call(c, f_08823338, 0x088181E0u);
        o = (o + 1) & 0xFF;
        more = (int32_t)o < 3;
        ARG(0) = 0x18;
    } while (more);
    ARG(0) = 6; ARG(1) = 0x10; call(c, f_08823338, 0x08818200u);
    ARG(0) = 6; ARG(1) = 0x19; call(c, f_08823338, 0x0881820Cu);
    frame_s0_out(c);
}



void f_0880A39C(Cpu *c);
void f_08822934(Cpu *c);
void f_08822EAC(Cpu *c);
void f_08823304(Cpu *c);
void f_08823338(Cpu *c);
void f_088D2B54(Cpu *c);

/* (rec): 0x0880A39C, 0x08822934, 0x08823304, 0x088D2B54, new objects 0x08822EAC (0x99, 12) and (0x99,
 * 13), 0x08823338 (0x18, 0), (0x18, 1) and (6, k) for k 0x10, 0x19, 0x11..0x14, then +2 = 2, +4 = 0x34
 * and +9 = -1 (s0 kept, 0x20 frame). */
SFA_FUNC(088187DC, start_scene_objects_b) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    c->r[16] = ARG(0);
    call(c, f_0880A39C, 0x088187F0u);
    call(c, f_08822934, 0x088187F8u);
    call(c, f_08823304, 0x08818800u);
    call(c, f_088D2B54, 0x08818808u);
    ARG(0) = 0x99; ARG(1) = 0xC; call(c, f_08822EAC, 0x08818814u);
    ARG(0) = 0x99; ARG(1) = 0xD; call(c, f_08822EAC, 0x08818820u);
    static const uint32_t a[8] = { 0x18, 0x18, 6, 6, 6, 6, 6, 6 };
    static const uint32_t k[8] = { 0, 1, 0x10, 0x19, 0x11, 0x12, 0x13, 0x14 };
    static const uint32_t b[8] = { 0x0881882Cu, 0x08818838u, 0x08818844u, 0x08818850u,
                                   0x0881885Cu, 0x08818868u, 0x08818874u, 0x08818880u };
    for (int i = 0; i < 8; i++) { ARG(0) = a[i]; ARG(1) = k[i]; c->r[31] = b[i]; f_08823338(c); }
    ARG(0) = 2;
    ARG(1) = 0x34;
    *B(c->r[16] + 2) = 2;
    ARG(0) = 0xFFFFFFFFu;
    *B(c->r[16] + 4) = 0x34;
    *B(c->r[16] + 9) = 0xFF;
    frame_s0_out(c);
}



void f_0880A6CC(Cpu *c);
void f_0881781C(Cpu *c);
void f_0887C4CC(Cpu *c);

/* (menu): the three-line choice (+1) moved by the pad word 0x08B014D8 (bit 8 up, bit 4 down, wrapped
 * 0..2; sound 0x38), bit 0x100 cancels (sound 0x2F, +0 4), 0x8080 confirms (sound 0x39, +0 the choice
 * + 2, 0x0881781C); then the three texts 0x089FE080 / 0x089FE088 / 0x089FE090 at (0x98, 0x68 / 0x88 /
 * 0xA8) lit from the choice's row of 0x08A077E4 (s0, s1 and ra kept at +32, 0x30 frame). */
SFA_FUNC(0881753C, three_choice_menu) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08B00000u;
    ARG(1) = *W(c->r[17] + 5336);
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 40) = c->r[31];
    if (ARG(1) & 8) {
        *B(c->r[16] + 1) = (uint8_t)((uint32_t)S8(c->r[16] + 1) - 1);
        if (S8(c->r[16] + 1) < 0) *B(c->r[16] + 1) = 2;
    }
    if (*W(c->r[17] + 5336) & 4) {
        *B(c->r[16] + 1) = (uint8_t)((uint32_t)S8(c->r[16] + 1) + 1);
        if (!(S8(c->r[16] + 1) < 3)) *B(c->r[16] + 1) = 0;
    }
    ARG(0) = *W(c->r[17] + 5336);
    if (ARG(0) & 0xC) {
        ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x088175D0u);
        ARG(0) = *W(c->r[17] + 5336);
    }
    ARG(1) = ARG(0) & 0x100;
    ARG(0) &= 0x8080;
    if (ARG(1) != 0) {
        ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x088175F0u);
        *B(c->r[16]) = 4;
    } else if (ARG(0) != 0) {
        ARG(0) = 0; ARG(1) = 0x39; ARG(2) = 0xC0;
        call(c, f_0887C4CC, 0x08817610u);
        ARG(0) = (uint32_t)S8(c->r[16] + 1) + 2;
        *B(c->r[16]) = (uint8_t)ARG(0);
        call(c, f_0881781C, 0x08817620u);
    }
    static const uint32_t txt[3] = { 0x089FE080u, 0x089FE088u, 0x089FE090u };
    static const uint32_t ra[3] = { 0x08817654u, 0x08817680u, 0x088176ACu };
    c->r[17] = 0x08A077E4u;
    for (int k = 0; k < 3; k++) {
        c->r[8] = *B((uint32_t)S8(c->r[16] + 1) * 3 + c->r[17] + (uint32_t)k);
        ARG(0) = txt[k]; ARG(1) = 2; ARG(2) = 0x98; ARG(3) = 0x68 + 0x20 * (uint32_t)k;
        c->r[31] = ra[k]; f_0880A6CC(c);
    }
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_088168E0(Cpu *c);
void f_088177A0(Cpu *c);
void f_088179FC(Cpu *c);
void f_088325DC(Cpu *c);

/* (rec): the record marked (+0 1, +1 0) and reset (0x088177A0). */
SFA_FUNC(08817518, rec_mark_and_reset) {
    frame_ra_in(c);
    ARG(1) = 1;
    *B(ARG(0)) = (uint8_t)ARG(1);
    *B(ARG(0) + 1) = 0;
    call(c, f_088177A0, 0x08817530u);
    frame_out(c);
}

/* (): back to the mode menu (0x088325DC (0x08E75910, 0x092E1228)). */
SFA_FUNC(08817778, back_to_mode_menu) {
    frame_ra_in(c);
    ARG(0) = 0x08E75910u;
    ARG(1) = 0x092E1228u;
    call(c, f_088325DC, 0x08817794u);
    frame_out(c);
}

/* (): the 0x09523C60 table's byte for its +6 (0x088179FC). */
SFA_FUNC(08818634, table_byte_by_3c66) {
    frame_ra_in(c);
    ARG(0) = 0x09523C60u;
    ARG(0) = (uint32_t)S8(ARG(0) + 6);
    call(c, f_088179FC, 0x0881864Cu);
    frame_out(c);
}

/* (): the save screen's save (0x088168E0 (1, 0x09523C60's +6)). */
SFA_FUNC(08818658, save_screen_save_now) {
    frame_ra_in(c);
    ARG(0) = 0x09523C60u;
    ARG(1) = (uint32_t)S8(ARG(0) + 6);
    ARG(0) = 1; call(c, f_088168E0, 0x08818674u);
    frame_out(c);
}



void f_0880A6CC(Cpu *c);
void f_08816EDC(Cpu *c);
void f_08816FC4(Cpu *c);
void f_088177A0(Cpu *c);
void f_08817834(Cpu *c);

/* (screen): 0x08816FC4's answer: -1 leaves it, 0 sets the step (+2) to 4 and +4 to 0x37, others +4
 * 0xF. */
SFA_FUNC(08818A00, by_6fc4_answer) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 4) = c->r[31];
    c->r[16] = ARG(0);
    call(c, f_08816FC4, 0x08818A14u);
    ARG(0) = RESULT;
    ARG(1) = 0xFFFFFFFFu;
    int none = ARG(0) == ARG(1);
    ARG(1) = 4;
    if (!none) {
        *B(c->r[16] + 2) = (uint8_t)ARG(1);
        ARG(0) = ARG(0) != 0 ? 0xF : 0x37;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29]);
    c->r[31] = *W(c->r[29] + 4);
    c->r[29] += 0x10;
}

/* (): 1 when any of the eight slots answers 0x08816EDC (3, slot), else 0. */
SFA_FUNC(08816F04, any_slot_6edc) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0;
    *W(c->r[29] + 20) = c->r[31];
    ARG(0) = 3;
    do {
        ARG(1) = c->r[16];
        call(c, f_08816EDC, 0x08816F20u);
        int hit = RESULT != 0;
        c->r[16] += 1;
        if (hit) { c->r[2] = 1; goto out; }
        ARG(0) = (int32_t)c->r[16] < 8;
        int more = ARG(0) != 0;
        ARG(0) = 3;
        if (!more) break;
    } while (1);
    c->r[2] = 0;
out:
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}

/* (rec): the 0x089FE0A4 message (at 0x78, 5), 0x08817834 (0, 0), the record reset (0x088177A0) and
 * marked (+0 1). */
SFA_FUNC(08817720, rec_message_reset) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x089FE0A4u;
    ARG(1) = 2; ARG(2) = 0x78; ARG(3) = 5; c->r[8] = 0xB;
    *W(c->r[29] + 36) = c->r[31];
    call(c, f_0880A6CC, 0x0881774Cu);
    ARG(0) = 0;
    ARG(1) = 0; call(c, f_08817834, 0x08817758u);
    ARG(0) = c->r[16]; call(c, f_088177A0, 0x08817760u);
    ARG(0) = 1;
    *B(c->r[16]) = (uint8_t)ARG(0);
    c->r[16] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_0880A6CC(Cpu *c);
void f_088177A0(Cpu *c);
void f_08817834(Cpu *c);

/* (rec): the 0x089FE098 message (at 0x78, 5), 0x08817834 (1, 0), the record reset and marked. */
SFA_FUNC(088176C0, rec_message_reset_1) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    ARG(0) = 0x089FE098u;
    ARG(1) = 2; ARG(2) = 0x78; ARG(3) = 5; c->r[8] = 0xB;
    *W(c->r[29] + 36) = c->r[17];
    *W(c->r[29] + 40) = c->r[31];
    call(c, f_0880A6CC, 0x088176F0u);
    c->r[17] = 1;
    ARG(0) = 1;
    ARG(1) = 0; call(c, f_08817834, 0x08817700u);
    ARG(0) = c->r[16]; call(c, f_088177A0, 0x08817708u);
    *B(c->r[16]) = (uint8_t)c->r[17];
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_088054F0(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08818CB8(Cpu *c);
void f_08818CD8(Cpu *c);
void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D2B5C(Cpu *c);

/* (): the save screen's endless loop on 0x09523C60 (+0 / +1 cleared first): 0x08818CB8, its page
 * handler (+0 into 0x08A077D0), the shared passes, 0x08818CD8, the end of frame and the wait for the
 * next frame. It never returns. */
SFA_FUNC(0881749C, save_screen_loop) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = 0x09523C60u;
    *B(c->r[16]) = 0;
    *B(c->r[16] + 1) = 0;
    *W(c->r[29] + 20) = c->r[31];
    for (;;) {
        call(c, f_08818CB8, 0x088174C0u);
        ARG(0) = (uint32_t)S8(c->r[16]);
        ARG(1) = 0x08A077D0u;
        ARG(0) <<= 2;
        ARG(0) += ARG(1);
        ARG(1) = *W(ARG(0));
        ARG(0) = c->r[16];
        rt_call_indirect(c, ARG(1));
        call(c, f_08887AFC, 0x088174E8u);
        call(c, f_08837690, 0x088174F0u);
        call(c, f_088D2B5C, 0x088174F8u);
        call(c, f_08818CD8, 0x08817500u);
        call(c, f_0880B6CC, 0x08817508u);
        ARG(0) = 1; call(c, f_088054F0, 0x08817510u);
    }
}



void f_08816FC4(Cpu *c);

/* (): the save check's answer (0x08816FC4) as a state: -1 gives 0, 0 gives 1, -245 gives -2 and
 * anything else -1. */
SFA_FUNC(08818680, save_check_state) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    call(c, f_08816FC4, 0x08818690u);
    ARG(0) = RESULT;
    c->r[2] = 0xFFFFFFFFu;
    int none = ARG(0) == RESULT;
    ARG(1) = (int32_t)ARG(0) < -244;
    if (none) c->r[2] = 0;
    else if (ARG(1) == 0) {
        if (ARG(0) == 0) c->r[2] = 1;
    } else {
        ARG(0) = (int32_t)ARG(0) < -245;
        if (ARG(0) == 0) c->r[2] = 0xFFFFFFFEu;
    }
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}



void f_08816EDC(Cpu *c);

/* (slot): first (+7 clear) the slot set to state 19 (+8 1, +2 4, +11 -1); after it +4 0x4F,
 * 0x08816EDC (1, +3) and +2 6. */
SFA_FUNC(0881821C, slot_state_19_or_4f) {
    gaddr o = frame_x_in(c);
    ARG(1) = (uint32_t)S8(ARG(0) + 7);
    if (ARG(1) == 0) {
        ARG(0) = 1; ARG(1) = 0x13;
        *B(o + 8) = (uint8_t)ARG(0);
        ARG(0) = 4;
        *B(o + 4) = (uint8_t)ARG(1);
        ARG(1) = 0xFFFFFFFFu;
        *B(o + 2) = (uint8_t)ARG(0);
        *B(o + 11) = (uint8_t)ARG(1);
    } else {
        ARG(0) = 0x4F;
        ARG(1) = (uint32_t)S8(o + 3);
        *B(o + 4) = (uint8_t)ARG(0);
        ARG(0) = 1; call(c, f_08816EDC, 0x08818278u);
        ARG(0) = 6;
        *B(o + 2) = (uint8_t)ARG(0);
    }
    frame_s0_out(c);
}



void f_08816A78(Cpu *c);
void f_08816B74(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E3838(Cpu *c);

/* (task): once 0x089E32CC is done, by 0x089E3838's result: 0 step 2 and 0x08816A78 (1, +3); -251
 * or -191 step 7 and 0x08816B74 (+3, 1); else step 4 with +4 0x13 and +9 cleared. */
SFA_FUNC(08818424, io_result_step) {
    gaddr o = frame_x_in(c);
    call(c, f_089E32CC, 0x08818438u);
    ARG(0) = 0xFFFFFFFFu;
    if (RESULT != ARG(0)) {
        call(c, f_089E3838, 0x0881844Cu);
        ARG(0) = RESULT;
        ARG(1) = 0xFFFFFF05u;
        if (ARG(0) == 0) {
            ARG(0) = 2;
            ARG(1) = (uint32_t)S8(o + 3);
            *B(o + 2) = (uint8_t)ARG(0);
            ARG(0) = 1; call(c, f_08816A78, 0x0881846Cu);
        } else {
            int err = ARG(0) == ARG(1);
            ARG(1) = 0xFFFFFF41u;
            if (!err) err = ARG(0) == ARG(1);
            if (!err) ARG(0) = 4;
            if (err) {
                ARG(0) = 7;
                ARG(1) = (uint32_t)S8(o + 3);
                *B(o + 2) = (uint8_t)ARG(0);
                ARG(0) = ARG(1);
                ARG(1) = 1; call(c, f_08816B74, 0x0881849Cu);
            } else {
                ARG(1) = 0x13;
                *B(o + 2) = (uint8_t)ARG(0);
                *B(o + 4) = (uint8_t)ARG(1);
                *B(o + 9) = 0;
            }
        }
    }
    frame_s0_out(c);
}



void f_08816B90(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E358C(Cpu *c);

/* (task): once 0x089E32CC is done, by 0x089E358C's result: negative step 4 with +4 0x13; past
 * 0x08816B90 (+3, 1) step 3 with +4 cleared, +11 -1 and +5 4; else step 0 with +11 cleared and +6
 * from +3. */
SFA_FUNC(088184C4, io_size_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[18];
    *W(c->r[29] + 28) = c->r[31];
    c->r[16] = ARG(0);
    call(c, f_089E32CC, 0x088184E0u);
    c->r[18] = 0xFFFFFFFFu;
    if (RESULT != c->r[18]) {
        call(c, f_089E358C, 0x088184F4u);
        c->r[17] = RESULT;
        ARG(0) = 4;
        if ((int32_t)c->r[17] < 0) {
            ARG(1) = 0x13;
            *B(c->r[16] + 2) = (uint8_t)ARG(0);
            *B(c->r[16] + 4) = (uint8_t)ARG(1);
            *B(c->r[16] + 9) = 0;
        } else {
            ARG(0) = (uint32_t)S8(c->r[16] + 3);
            ARG(1) = 1; call(c, f_08816B90, 0x08818520u);
            ARG(0) = (int32_t)c->r[17] < (int32_t)RESULT;
            int big = ARG(0) != 0;
            ARG(0) = 3;
            if (big) {
                *B(c->r[16] + 2) = (uint8_t)ARG(0);
                *B(c->r[16] + 4) = 0;
                ARG(0) = 4;
                *B(c->r[16] + 11) = (uint8_t)c->r[18];
                *B(c->r[16] + 5) = (uint8_t)ARG(0);
            } else {
                ARG(0) = (uint32_t)S8(c->r[16] + 3);
                *B(c->r[16] + 2) = 0;
                *B(c->r[16] + 11) = 0;
                *B(c->r[16] + 6) = (uint8_t)ARG(0);
            }
        }
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[31] = *W(c->r[29] + 28);
    c->r[29] += 0x20;
}



void f_08816B74(Cpu *c);
void f_088179FC(Cpu *c);
void f_08818BA4(Cpu *c);

/* (task): by 0x08818BA4: -1 step 0; 1 with +9 not negative: without 0x088179FC (0) step 1 with +4
 * 0x13, else without 0x08816B74 (0, 2) step 1 with +4 0x35; negative +9 step 0. */
SFA_FUNC(08818A94, io_check_step) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[17];
    *W(c->r[29] + 24) = c->r[31];
    c->r[16] = ARG(0);
    call(c, f_08818BA4, 0x08818AACu);
    ARG(0) = RESULT;
    ARG(1) = 0xFFFFFFFFu;
    int fail = ARG(0) == ARG(1);
    c->r[17] = 1;
    if (fail) { *B(c->r[16] + 2) = 0; goto done; }
    if (ARG(0) != c->r[17]) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 9);
    if ((int32_t)ARG(0) < 0) { *B(c->r[16] + 2) = 0; goto done; }
    ARG(0) = 0; call(c, f_088179FC, 0x08818AFCu);
    {
        int none = RESULT == 0;
        ARG(0) = 0x13;
        if (none) { *B(c->r[16] + 2) = (uint8_t)c->r[17]; *B(c->r[16] + 4) = (uint8_t)ARG(0); goto done; }
    }
    ARG(0) = 0;
    ARG(1) = 2; call(c, f_08816B74, 0x08818B10u);
    {
        int none = RESULT == 0;
        ARG(0) = 0x35;
        if (none) { *B(c->r[16] + 2) = (uint8_t)c->r[17]; *B(c->r[16] + 4) = (uint8_t)ARG(0); }
    }
done:
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088054F0(Cpu *c);
void f_0880A39C(Cpu *c);
void f_0880A6CC(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08816AE4(Cpu *c);
void f_08816F5C(Cpu *c);
void f_08818CB8(Cpu *c);
void f_08818CD8(Cpu *c);
void f_08822934(Cpu *c);
void f_08823304(Cpu *c);
void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D2B5C(Cpu *c);

/* The 0x09523C60 dialog loop: +8 / +10 set, then each frame its +2 step handler (0x08A07820 table)
 * with the frame's usual calls and the 0x089FE098 message, until the step is 0; 0x0880A39C,
 * 0x08822934, 0x08823304 and its +11 returned. */
SFA_FUNC(08818094, dialog_loop_7820) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 40) = c->r[18];
    c->r[18] = 0x09523C60u;
    ARG(0) = 1;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    *B(c->r[18] + 8) = (uint8_t)ARG(0);
    c->r[17] = 0x08A07820u;
    c->r[16] = 0x089FE098u;
    *B(c->r[18] + 10) = (uint8_t)ARG(0);
    *W(c->r[29] + 44) = c->r[31];
    do {
        call(c, f_08818CB8, 0x088180D4u);
        call(c, f_08816AE4, 0x088180DCu);
        ARG(1) = (uint32_t)S8(c->r[18] + 2) << 2;
        ARG(1) += c->r[17];
        ARG(1) = *W(ARG(1));
        ARG(0) = c->r[18]; rt_call_indirect(c, ARG(1));
        call(c, f_08887AFC, 0x088180FCu);
        call(c, f_08837690, 0x08818104u);
        call(c, f_08818CD8, 0x0881810Cu);
        ARG(0) = c->r[16]; ARG(1) = 2; ARG(2) = 0x78; ARG(3) = 5;
        c->r[8] = 0xB; call(c, f_0880A6CC, 0x08818124u);
        call(c, f_088D2B5C, 0x0881812Cu);
        call(c, f_0880B6CC, 0x08818134u);
        ARG(0) = 1; call(c, f_088054F0, 0x0881813Cu);
        ARG(0) = (uint32_t)S8(c->r[18] + 2);
    } while (ARG(0) != 0);
    call(c, f_0880A39C, 0x08818150u);
    call(c, f_08822934, 0x08818158u);
    call(c, f_08823304, 0x08818160u);
    c->r[2] = (uint32_t)S8(c->r[18] + 11);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}

/* The 0x09523C60 dialog loop from step 0: each frame its +2 step handler (0x08A07844 table) with
 * the frame's usual calls and the 0x089FE0B0 message, until the step is 0; then 0x0880A39C,
 * 0x08822934, 0x08823304 and 0x08816F5C. */
SFA_FUNC(088186F8, dialog_loop_7844) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 40) = c->r[18];
    c->r[18] = 0x09523C60u;
    *W(c->r[29] + 32) = c->r[16];
    *W(c->r[29] + 36) = c->r[17];
    c->r[17] = 0x08A07844u;
    c->r[16] = 0x089FE0B0u;
    *B(c->r[18] + 2) = 0;
    *W(c->r[29] + 44) = c->r[31];
    do {
        call(c, f_08818CB8, 0x08818730u);
        call(c, f_08816AE4, 0x08818738u);
        ARG(1) = (uint32_t)S8(c->r[18] + 2) << 2;
        ARG(1) += c->r[17];
        ARG(1) = *W(ARG(1));
        ARG(0) = c->r[18]; rt_call_indirect(c, ARG(1));
        call(c, f_08887AFC, 0x08818758u);
        call(c, f_08837690, 0x08818760u);
        ARG(0) = c->r[16]; ARG(1) = 2; ARG(2) = 0x88; ARG(3) = 5;
        c->r[8] = 0xB; call(c, f_0880A6CC, 0x08818778u);
        call(c, f_088D2B5C, 0x08818780u);
        call(c, f_08818CD8, 0x08818788u);
        call(c, f_0880B6CC, 0x08818790u);
        ARG(0) = 1; call(c, f_088054F0, 0x08818798u);
        ARG(0) = (uint32_t)S8(c->r[18] + 2);
    } while (ARG(0) != 0);
    call(c, f_0880A39C, 0x088187ACu);
    call(c, f_08822934, 0x088187B4u);
    call(c, f_08823304, 0x088187BCu);
    call(c, f_08816F5C, 0x088187C4u);
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[18] = *W(c->r[29] + 40);
    c->r[31] = *W(c->r[29] + 44);
    c->r[29] += 0x30;
}



void f_0880A6CC(Cpu *c);
void f_0880A7B0(Cpu *c);
void f_08816B74(Cpu *c);
void f_088179FC(Cpu *c);
void f_08818BA4(Cpu *c);

/* (task): the 0x089FE0B8 message and 0x0880A7B0 (0, 0x98, 0xB4) drawn; then by 0x08818BA4: -1 step
 * 0; 1 with +9 not negative: without 0x088179FC (0) step 1 with +4 0x13, else without 0x08816B74
 * (0, 2) step 1 with +4 0x35; negative +9 step 0. */
SFA_FUNC(08818918, io_check_step_msg) {
    c->r[29] -= 0x30;
    *W(c->r[29] + 32) = c->r[16];
    c->r[16] = ARG(0);
    *W(c->r[29] + 36) = c->r[17];
    ARG(0) = 0x08A00000u;
    c->r[17] = 1;
    ARG(1) = 1; ARG(2) = 0x68; ARG(3) = 0xCA; c->r[8] = 0xB;
    *W(c->r[29] + 40) = c->r[31];
    ARG(0) += 0xFFFFE0B8u; call(c, f_0880A6CC, 0x0881894Cu);
    ARG(0) = 0; ARG(1) = 0x98;
    ARG(2) = 0xB4; call(c, f_0880A7B0, 0x0881895Cu);
    ARG(0) = c->r[16]; call(c, f_08818BA4, 0x08818964u);
    ARG(0) = RESULT;
    ARG(1) = 0xFFFFFFFFu;
    if (ARG(0) == ARG(1)) { *B(c->r[16] + 2) = 0; goto done; }
    if (ARG(0) != c->r[17]) goto done;
    ARG(0) = (uint32_t)S8(c->r[16] + 9);
    if ((int32_t)ARG(0) < 0) { *B(c->r[16] + 2) = 0; goto done; }
    ARG(0) = 0; call(c, f_088179FC, 0x088189A0u);
    {
        int none = RESULT == 0;
        ARG(0) = 0x13;
        if (none) { *B(c->r[16] + 2) = (uint8_t)c->r[17]; *B(c->r[16] + 4) = (uint8_t)ARG(0); goto done; }
    }
    ARG(0) = 0;
    ARG(1) = 2; call(c, f_08816B74, 0x088189B4u);
    {
        int none = RESULT == 0;
        ARG(0) = 0x35;
        if (none) { *B(c->r[16] + 2) = (uint8_t)c->r[17]; *B(c->r[16] + 4) = (uint8_t)ARG(0); }
    }
done:
    c->r[16] = *W(c->r[29] + 32);
    c->r[17] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



/* Tails of the stick check: none present. */
SFA_FUNC(089E3DE8, stick_present_none_a) { c->r[2] = 0; }

SFA_FUNC(089E3DF0, stick_present_none_b) { c->r[2] = 0; }

SFA_FUNC(089E3DF8, stick_present_none_c) { c->r[2] = 0; }

/* Tail of the stick check: nothing more to do. */
SFA_FUNC(089E3E70, stick_present_done) { (void)c; }

/* Tail of the save status fetch: the status byte at 0x08AD7CCD. */
SFA_FUNC(089E3E9C, save_status_byte) {
    c->r[2] = *B(0x08AD7CCDu);
}



void f_08816FC4(Cpu *c);
void f_089E3E70(Cpu *c);

/* (o): a file object's open: +4 0x10, 0x08816FC4; with a handle the 0x089E3E70 check (0) and
 * then +5 the handle, +11 -1, +2 3 and +4 0x12 (a nonzero result), or +2 0 and +11 1. */
SFA_FUNC(08818290, file_open_state) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 20) = c->r[16];
    c->r[16] = ARG(0);
    uint32_t o = c->r[16];
    ARG(0) = 0x10;
    *W(c->r[29] + 24) = c->r[31];
    *B(o + 4) = 0x10;
    call(c, f_08816FC4, 0x088182ACu);
    ARG(1) = RESULT;
    ARG(0) = 0xFFFFFFFFu;
    if (ARG(1) != 0xFFFFFFFFu) {
        *W(c->r[29] + 16) = ARG(1);
        ARG(0) = 0;
        call(c, f_089E3E70, 0x088182C8u);
        ARG(1) = *W(c->r[29] + 16);
        ARG(0) = 0xFFFFFFFFu;
        *B(o + 5) = (uint8_t)ARG(1);
        if (ARG(1) != 0) {
            ARG(1) = 3;
            *B(o + 11) = 0xFF;
            ARG(0) = 0x12;
            *B(o + 2) = 3;
            *B(o + 4) = 0x12;
        } else {
            ARG(0) = 1;
            *B(o + 2) = 0;
            *B(o + 11) = 1;
        }
    }
    c->r[16] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_089E3E00(Cpu *c);

/* 0x089E3E00 in a 0x10 frame. */
SFA_FUNC(08816AC8, call_089E3E00) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    call(c, f_089E3E00, 0x08816AD8u);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}



void f_088054F0(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E3E00(Cpu *c);

/* Waits for the 0x089E32CC load to finish (-1 while it runs), the 0x088054F0 (1) frame wait
 * between polls, with s1 the -1 it compares against. */
static void wait_load(Cpu *c, uint32_t ra_wait, uint32_t ra_poll) {
    c->r[17] = 0xFFFFFFFFu;
    do {
        ARG(0) = 1; c->r[31] = ra_wait; f_088054F0(c);
        c->r[31] = ra_poll; f_089E32CC(c);
    } while (RESULT == c->r[17]);
}

/* Tail of a load step in its parent's 0x20 frame (s0 the state): with a0 1 the loader
 * 0x089E3E00 runs and is waited for, then +4 the next screen (0x49, or 0x4A with +8 clear),
 * +2 8 and +9 -1. */
SFA_FUNC(08818024, load_then_screen) {
    ARG(1) = 1;
    if (ARG(0) == ARG(1)) {
        call(c, f_089E3E00, 0x08818038u);
        wait_load(c, 0x08818044u, 0x0881804Cu);
        ARG(0) = (uint32_t)S8(c->r[16] + 8);
        int none = ARG(0) == 0;
        ARG(0) = 0x4A;
        if (!none) ARG(0) = 0x49;
        *B(c->r[16] + 4) = (uint8_t)ARG(0);
        ARG(0) = 8;
        ARG(1) = 0xFFFFFFFFu;
        *B(c->r[16] + 2) = 8;
        *B(c->r[16] + 9) = 0xFF;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088054F0(Cpu *c);
void f_089E0B64(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E3E00(Cpu *c);

/* Tail of a load step in its parent's 0x20 frame (s0 the state): with a0 1 the screen goes
 * black, the loader 0x089E3E00 runs and is waited for (0x088054F0 / 0x089E32CC), the screen
 * fades in (0xFF000080 to 0xFF000010), +2 5, +9 -1 and +4 the next screen (0x49, or 0x4A with
 * +8 clear). */
SFA_FUNC(088185A4, load_fade_screen) {
    ARG(1) = 1;
    uint32_t go = ARG(0) == ARG(1);
    ARG(0) = 0xFF000000u;
    if (go) {
        ARG(1) = 0xFF000000u; ARG(2) = 0xFF000000u;
        call(c, f_089E0B64, 0x088185BCu);
        call(c, f_089E3E00, 0x088185C4u);
        c->r[17] = 0xFFFFFFFFu;
        do {
            ARG(0) = 1; call(c, f_088054F0, 0x088185D0u);
            call(c, f_089E32CC, 0x088185D8u);
            ARG(0) = 0xFF000000u;
        } while (RESULT == c->r[17]);
        ARG(0) = 0xFF000080u; ARG(1) = 0xFF000080u; ARG(2) = 0xFF000010u;
        call(c, f_089E0B64, 0x088185F4u);
        uint32_t s = c->r[16];
        *B(s + 2) = 5;
        ARG(1) = 0xFFFFFFFFu;
        ARG(0) = (uint32_t)S8(s + 8);
        *B(s + 9) = 0xFF;
        ARG(0) = ARG(0) != 0 ? 0x49 : 0x4A;
        *B(s + 4) = (uint8_t)ARG(0);
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[31] = *W(c->r[29] + 24);
    c->r[29] += 0x20;
}



void f_088054F0(Cpu *c);
void f_08818BA4(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E3E00(Cpu *c);

/* (state): a load step: 0x08818BA4's answer 1 runs the loader 0x089E3E00 and waits for it
 * (0x088054F0 / 0x089E32CC), -1 goes straight on; then +4 the next screen (0x49, or 0x4A with
 * +8 clear), +2 8 and +9 -1. Other answers do nothing. A 0x20 frame keeping s0 / s1. */
SFA_FUNC(08817FEC, load_step_screen) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    uint32_t s = ARG(0);
    call(c, f_08818BA4, 0x08818004u);
    int32_t r = (int32_t)RESULT;
    ARG(0) = (uint32_t)r;
    ARG(1) = 1;
    if (r >= 0) {
        if (r != 1) goto out;
        call(c, f_089E3E00, 0x08818038u);
        do {
            ARG(0) = 1; call(c, f_088054F0, 0x08818044u);
            call(c, f_089E32CC, 0x0881804Cu);
        } while (RESULT == c->r[17]);
    } else {
        ARG(0) = r < -1;
        if (ARG(0) != 0) goto out;
    }
    ARG(0) = S8(s + 8) != 0 ? 0x49 : 0x4A;
    *B(s + 4) = (uint8_t)ARG(0);
    ARG(0) = 8;
    ARG(1) = 0xFFFFFFFFu;
    *B(s + 2) = 8;
    *B(s + 9) = 0xFF;
out:
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}



void f_088054F0(Cpu *c);
void f_08818BA4(Cpu *c);
void f_089E0B64(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E3E00(Cpu *c);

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
    call(c, f_08818BA4, 0x08818584u);
    int32_t r = (int32_t)RESULT;
    ARG(0) = (uint32_t)r;
    ARG(1) = 1;
    if (r >= 0) {
        ARG(0) = 0xFF000000u;
        if (r != 1) goto out;
        ARG(1) = 0xFF000000u; ARG(2) = 0xFF000000u;
        call(c, f_089E0B64, 0x088185BCu);
        call(c, f_089E3E00, 0x088185C4u);
        do {
            ARG(0) = 1; call(c, f_088054F0, 0x088185D0u);
            call(c, f_089E32CC, 0x088185D8u);
            ARG(0) = 0xFF000000u;
        } while (RESULT == c->r[17]);
        ARG(0) = 0xFF000080u; ARG(1) = 0xFF000080u; ARG(2) = 0xFF000010u;
        call(c, f_089E0B64, 0x088185F4u);
    } else {
        ARG(0) = r < -1;
        if (ARG(0) != 0) goto out;
    }
    *B(s + 2) = 5;
    ARG(1) = 0xFFFFFFFFu;
    ARG(0) = (uint32_t)S8(s + 8);
    *B(s + 9) = 0xFF;
    ARG(0) = ARG(0) != 0 ? 0x49 : 0x4A;
    *B(s + 4) = (uint8_t)ARG(0);
out:
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}



void f_089E3248(Cpu *c);
void hle_sceUtilitySavedataInitStart(Cpu *c);

/* The save data size check's start (mode 7 on the parameters 0x08D5C7C0 from 0x089E3248):
 * -1 when it does not start, else the state 0x08AD3D38 0x101 and 0. */
SFA_FUNC(089E3E00, savedata_size_start) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    const uint32_t prm = 0x08D5C7C0u;
    ARG(0) = prm;
    *W(c->r[29] + 20) = c->r[31];
    ARG(1) = 0;
    call(c, f_089E3248, 0x089E3E20u);
    *W(prm + 48) = 7;
    ARG(0) = prm; call(c, hle_sceUtilitySavedataInitStart, 0x089E3E30u);
    uint32_t neg = RESULT & 0x80000000u;
    if (neg) c->r[2] = 0xFFFFFFFFu;
    else {
        *W(0x08AD3D38u) = 0x101;
        c->r[2] = 0;
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_088054F0(Cpu *c);
void f_089E3158(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E36D0(Cpu *c);
void hle_sceUtilitySavedataInitStart(Cpu *c);

/* The save data load: the parameters 0x08D653F0 (0x089E36D0 with 0x089E3158's name, the
 * 0x200-byte buffer 0x08D659F0) start the dialog, which is waited for (0x088054F0 /
 * 0x089E32CC). 0 when it loaded, -251 when there is no save (0xF7), else 0xFFFF0000. A 0x20
 * frame keeping s0 / s1. */
SFA_FUNC(089E372C, savedata_load) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    const uint32_t prm = 0x08D653F0u;
    c->r[16] = prm;
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[31];
    call(c, f_089E3158, 0x089E3748u);
    ARG(0) = prm; ARG(1) = RESULT; ARG(2) = 0x08D659F0u; ARG(3) = 0x200;
    call(c, f_089E36D0, 0x089E3760u);
    ARG(0) = prm; call(c, hle_sceUtilitySavedataInitStart, 0x089E3768u);
    c->r[17] = 0xFFFFFFFFu;
    do {
        ARG(0) = 1; call(c, f_088054F0, 0x089E3774u);
        call(c, f_089E32CC, 0x089E377Cu);
    } while (RESULT == c->r[17]);
    ARG(0) = *W(prm + 48);
    if (ARG(0) != 0) c->r[2] = 0xFFFF0000u;
    else {
        c->r[16] = *W(prm + 28);
        ARG(0) = 0xF7;
        if (c->r[16] == 0) c->r[2] = 0;
        else if (c->r[16] != 0xF7) c->r[2] = 0xFFFF0000u;
        else c->r[2] = 0xFFFFFF05u;
    }
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[31] = *W(sp + 24);
    c->r[29] += 0x20;
}



void f_088054F0(Cpu *c);
void f_08816AC8(Cpu *c);
void f_08816FC4(Cpu *c);

/* Starts the loader (0x08816AC8) and waits a frame at a time until 0x08816FC4 answers. */
SFA_FUNC(08818B5C, load_start_wait) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    call(c, f_08816AC8, 0x08818B70u);
    for (;;) {
        call(c, f_08816FC4, 0x08818B7Cu);
        if (RESULT != c->r[16]) break;
        ARG(0) = 1; call(c, f_088054F0, 0x08818B8Cu);
    }
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



#define PRESSED 0x08B014D8u   /* the pads' newly pressed buttons */

void f_0887C4CC(Cpu *c);

/* (t): the save / load task's result shown (state 4; t +5 the result, +8 the mode): on any of
 * 0x8180 pressed, state 5 for a success; 4 (a full card) message 0x50 and state 0xB; a failure
 * message 0x4A (or 0x49 while saving, +8) and state 8 (+9 -1 the cursor). sysdata.c moves a
 * "Load / Save completed." on by itself. */
SFA_FUNC_WRAPPED(08817C10, save_result_wait, sysdata_result_shown) {
    uint32_t t = ARG(0);
    ARG(1) = *W(PRESSED) & 0x8180;
    if (ARG(1) == 0) return;
    ARG(1) = (uint32_t)S8(t + 5);
    ARG(2) = 4;
    if ((int32_t)ARG(1) > 0) {
        int full = ARG(1) == ARG(2);
        ARG(1) = 0x50;
        if (full) {
            *B(t + 4) = 0x50;
            ARG(1) = 0xFFFFFFFFu;
            *B(t + 2) = 0xB;
            *B(t + 9) = 0xFF;
            return;
        }
    } else {
        int failed = (int32_t)ARG(1) < 0;
        ARG(1) = 5;
        if (!failed) { *B(t + 2) = 5; return; }
    }
    ARG(1) = (uint32_t)S8(t + 8);
    ARG(1) = ARG(1) == 0 ? 0x4A : 0x49;
    *B(t + 4) = (uint8_t)ARG(1);

    *B(t + 2) = 8;
    *B(t + 9) = 0xFF;
}

/* (q): a Yes / No question's cursor (q +9: 1 Yes, -1 No), with its sounds (0x0887C4CC): 0x8 to
 * Yes, 0x4 to No; 0x100 cancels (-1), 0x8080 answers with the cursor (0 when none). The cursor
 * is cleared after. sysdata.c answers the load questions Yes by itself. A 0x20 frame keeping
 * s0..s2 and ra. */
SFA_FUNC_WRAPPED(08818BA4, yes_no_question, sysdata_question) {
    c->r[29] -= 0x20;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    uint32_t q = ARG(0);
    ARG(0) = *W(PRESSED);
    *W(sp + 24) = c->r[18];
    ARG(1) = ARG(0) & 0x8;
    *W(sp + 28) = c->r[31];
    {
        int yes = ARG(1) != 0;
        ARG(1) = ARG(0) & 0x4;
        if (yes) {
            ARG(1) = (uint32_t)S8(q + 9);
            int there = ARG(1) == c->r[18];
            ARG(1) = ARG(0) & 0x4;
            if (!there) {
                ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x08818BF0u);
                *B(q + 9) = (uint8_t)c->r[18];
                ARG(0) = *W(PRESSED);
                ARG(1) = ARG(0) & 0x4;
            }
        }
    }
    {
        int no = ARG(1) != 0;
        ARG(1) = ARG(0) & 0x100;
        if (no) {
            ARG(1) = (uint32_t)S8(q + 9);
            int there = ARG(1) == c->r[18];
            ARG(1) = ARG(0) & 0x100;
            if (!there) {
                ARG(0) = 0; ARG(1) = 0x38; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x08818C24u);
                *B(q + 9) = (uint8_t)c->r[18];
                ARG(0) = *W(PRESSED);
                ARG(1) = ARG(0) & 0x100;
            }
        }
    }
    {
        int cancel = ARG(1) != 0;
        ARG(0) &= 0x8080;
        if (cancel) {
            ARG(0) = 0; ARG(1) = 0x2F; ARG(2) = 0xC0;
            call(c, f_0887C4CC, 0x08818C7Cu);
            *B(q + 9) = 0;
            c->r[2] = 0xFFFFFFFFu;
        } else {
            int answer = ARG(0) != 0;
            ARG(0) = 0;
            if (answer) {
                ARG(1) = 0x39; ARG(2) = 0xC0;
                call(c, f_0887C4CC, 0x08818C4Cu);
                c->r[2] = (uint32_t)S8(q + 9);
                *B(q + 9) = 0;
            } else c->r[2] = 0;
        }
    }
    c->r[31] = *W(sp + 28);
    c->r[29] += 0x20;
}



void f_088054F0(Cpu *c);
void f_0880A6CC(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_08816AE4(Cpu *c);
void f_08816F5C(Cpu *c);
void f_08818CB8(Cpu *c);
void f_08818CD8(Cpu *c);
void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);
void f_088D2B5C(Cpu *c);
void f_089E3248(Cpu *c);
void f_089E35F4(Cpu *c);
void f_089E3B6C(Cpu *c);
void f_089F3430(Cpu *c);
void f_089E35F4(Cpu *c);

/* (n, slot): the save screen's load: the slot and n are kept (0x09523C66, 0x09523C6C) with
   0x09523C68 cleared, and the n-th entry of 0x08A07768 is loaded into 0x08AEF4D8. */
SFA_FUNC(08816A78, save_screen_load) {
    uint32_t n = ARG(0), slot = ARG(1);
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    *B(0x09523C60u + 6) = (uint8_t)slot;
    *B(0x09523C60u + 12) = (uint8_t)n;
    *B(0x09523C60u + 8) = 0;
    *W(c->r[29] + 16) = ra;
    ARG(0) = slot; ARG(1) = 0x08A07768u + (n << 4); ARG(2) = 0x08AEF4D8u; ARG(3) = 0;
    f_089E3B6C(c);
    c->r[31] = ra; c->r[29] += 0x20;
}

/* (a, b): the save screen's own loop, a and b kept at 0x09523C68 and 0x09523C6A. Every frame:
   0x08818CB8, the memory sticks counted, the step the byte at 0x09523C62 names in the table
   0x08A077F0, the screen's two parts, a line of text while the step is not 0 (the one at
   0x089FE098 with a set, the one at 0x089FE0A4 without), 0x088D2B5C, 0x08818CD8, 0x0880B6CC and
   the frame's end; until the step is 0. Then 0x08816F5C. A 0x40 frame keeping s0..s4. With
   Enhanced saves a save, or a load of a save that is there, is made directly instead, with no
   screen (saves_save_task, src/extensions/saves.c). */
SFA_FUNC_WRAPPED(08817834, save_screen_loop_7834, saves_save_task) {
    uint32_t a = ARG(0), b = ARG(1);
    const gaddr at = 0x09523C60u;
    uint32_t sv[6];
    for (int i = 0; i < 5; i++) sv[i] = c->r[16 + i];
    sv[5] = c->r[31];
    c->r[29] -= 0x40;
    gaddr sp = c->r[29];
    for (int i = 0; i < 5; i++) *W(sp + 32 + 4 * i) = sv[i];
    c->r[20] = at;
    *B(at + 8) = (uint8_t)a;
    c->r[19] = 0x08A077F0u; c->r[18] = 0x089FE098u; c->r[17] = 0x089FE0A4u;
    *B(at + 10) = (uint8_t)b;
    c->r[16] = a;
    *W(sp + 52) = sv[5];
    do {
        f_08818CB8(c);
        f_08816AE4(c);
        uint32_t fn = *W(0x08A077F0u + ((uint32_t)(int32_t)S8(at + 2) << 2));
        ARG(1) = fn;
        ARG(0) = at; c->r[31] = 0x088178A4u;
        rt_call_indirect(c, fn);
        f_08887AFC(c);
        f_08837690(c);
        if (S8(at + 2) != 0) {
            ARG(1) = 2; ARG(2) = 0x78; ARG(3) = 5; c->r[8] = 0xB;
            if (a != 0) { ARG(0) = 0x089FE098u; f_0880A6CC(c); }
            else { ARG(0) = 0x089FE0A4u; f_0880A6CC(c); }
        }
        f_088D2B5C(c);
        f_08818CD8(c);
        f_0880B6CC(c);
        ARG(0) = 1; f_088054F0(c);
    } while (S8(at + 2) != 0);
    f_08816F5C(c);
    for (int i = 0; i < 5; i++) c->r[16 + i] = sv[i];
    c->r[31] = sv[5]; c->r[29] += 0x40;
}

/* Nothing. */
SFA_FUNC(089E3618, save_nothing) {
    (void)c;
}

/* The save's picture: the 0x2AFD bytes at 0x08AD51D0 into the dialog's +1412 to +1420. */
SFA_FUNC(089E35F4, save_picture_set) {
    *W(SAVE + 1412) = 0x08AD51D0u;
    *W(SAVE + 1416) = 0x2AFD;
    *W(SAVE + 1420) = 0x2AFD;
}

/* (params, i, d, e): the dialog's parameters for a save: filled (0x089E3248), the mode 1 at +48,
   1 at +56, d at +116 and e at +120 and +124, sixteen bytes from 0x08AD3D28 to +0x5DC, the i-th
   block of 0x504 bytes from 0x08AD3DC0 to +0x80, and the picture. A 0x30 frame keeping s0..s3. */
SFA_FUNC(089E3620, save_params_save) {
    gaddr p = ARG(0);
    uint32_t i = ARG(1), d = ARG(2), e = ARG(3);
    uint32_t sv[5];
    for (int k = 0; k < 4; k++) sv[k] = c->r[16 + k];
    sv[4] = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    for (int k = 0; k < 4; k++) *W(sp + 16 + 4 * k) = sv[k];
    *W(sp + 32) = sv[4];
    c->r[16] = e; c->r[17] = i; c->r[18] = d; c->r[19] = p;
    f_089E3248(c);
    *W(p + 48) = 1;
    *W(p + 56) = 1;
    *W(p + 116) = d;
    *W(p + 120) = e;
    *W(p + 124) = e;
    ARG(2) = 0x10; ARG(0) = p + 0x5DC; ARG(1) = 0x08AD3D28u; f_089F3430(c);
    ARG(2) = 0x504; ARG(0) = p + 0x80; ARG(1) = 0x08AD3DC0u + i * 0x504; f_089F3430(c);
    ARG(0) = p; f_089E35F4(c);
    for (int k = 0; k < 4; k++) c->r[16 + k] = sv[k];
    c->r[31] = sv[4]; c->r[29] += 0x30;
}



#define NO_DATA 0xFFFFFF41u /* the answer when the file is not one of the game's */

void f_08816B74(Cpu *c);
void f_08816B90(Cpu *c);
void f_08816EC4(Cpu *c);
void f_08816FC4(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E358C(Cpu *c);
void f_089E3838(Cpu *c);

/* (o): the wait for a save or a load. When the job answers, the step becomes 4 with the answer at
   +5, and the message follows: for a save 0xE on success (and the routine after a save runs),
   0x52 for the answer 0xFFFFFF0B, 0xF for any other; for a load 0x11 on success, 0x51 or 6 (by
   +10 being 1) when the file is not the game's, 0x12 for any other. A 0x10 frame keeping s0. */
SFA_FUNC(08817B50, save_screen_wait_job) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], ra = c->r[31];
    c->r[29] -= 0x10;
    *W(c->r[29]) = s0; *W(c->r[29] + 4) = ra;
    c->r[16] = o;
    f_08816FC4(c);
    uint32_t r = RESULT;
    ARG(0) = r;
    ARG(1) = 0xFFFFFFFFu;
    if (r != 0xFFFFFFFFu) {
        *B(o + 2) = 4;
        *B(o + 5) = (uint8_t)r;
        int32_t saves = S8(o + 8);
        ARG(1) = (uint32_t)saves;
        uint32_t msg;
        if (r == 0) {
            if (saves == 0) msg = 0x11;
            else {
                msg = 0xE;
                *B(o + 4) = 0xE;
                ARG(0) = 0xE;
                f_08816EC4(c);
            }
        } else if (saves == 0) {
            if (r != NO_DATA) msg = 0x12;
            else {
                msg = S8(o + 10) != 1 ? 6 : 0x51;
            }
        } else {
            msg = r != 0xFFFFFF0Bu ? 0xF : 0x52;
        }
        if (!(r == 0 && saves != 0)) { *B(o + 4) = (uint8_t)msg; }
    }
    c->r[16] = s0; c->r[31] = ra; c->r[29] += 0x10;
}

/* (o): the wait for the check of what is on the card. While the dialog is up, nothing. When data
   is there: step 2, cursor -1, and the message 0x31 for a save, else 0x18 (or 0x41 when +10 is
   neither 0 nor 4). When there is none (0xFFFFFF05) or it is not the game's: a save goes on to
   its routine for the slot and step 0xA; a load ends at step 4 with 5 at +5 and a message by
   +10. Any other answer: step 6, message 0x13. A 0x20 frame keeping s0, s1. */
SFA_FUNC(08817D68, save_screen_wait_check) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 16) = s0; *W(sp + 20) = s1; *W(sp + 24) = ra;
    c->r[16] = o;
    f_089E32CC(c);
    c->r[17] = 0xFFFFFFFFu;
    if (RESULT != 0xFFFFFFFFu) {
        f_089E3838(c);
        uint32_t r = RESULT;
        ARG(0) = r;
        ARG(1) = 0xFFFFFF05u;
        if (r == 0) {
            *B(o + 2) = 2;
            int32_t saves = S8(o + 8);
            *B(o + 9) = 0xFF;
            if (saves != 0) *B(o + 4) = 0x31;
            else {
                int32_t k = S8(o + 10);
                ARG(1) = (uint32_t)k;
                *B(o + 4) = (k == 0 || k == 4) ? 0x18 : 0x41;
            }
        } else if (r == 0xFFFFFF05u || r == NO_DATA) {
            ARG(1) = NO_DATA;
            ARG(2) = (uint32_t)S8(o + 8);
            int32_t k = S8(o + 10);
            ARG(1) = (uint32_t)k;
            if (ARG(2) != 0) {
                ARG(0) = (uint32_t)S8(o + 3);
                f_08816B74(c);
                *B(o + 2) = 0xA;
            } else {
                *B(o + 9) = 0;
                *B(o + 2) = 4;
                *B(o + 5) = 5;
                if ((uint32_t)k < 5) {
                    if (k == 1) *B(o + 4) = r != NO_DATA ? 0x2F : 0x51;
                    else if (k == 2 || k == 3) *B(o + 4) = 0x2E;
                    else *B(o + 4) = r != NO_DATA ? 0x2D : 6;
                }
            }
        } else {
            *B(o + 2) = 6;
            *B(o + 4) = 0x13;
            *B(o + 9) = 0;
        }
    }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}

/* (o): the wait for the card's free space. While the dialog is up, nothing. An error: step 6,
   message 0x13. Enough space for what +10 needs: step 2, message 0x19, cursor -1. Too little:
   step 4 with 4 at +5 and the message 0x33 (none when +10 is set). A 0x20 frame keeping
   s0..s2. */
SFA_FUNC(08817EC4, save_screen_wait_space) {
    gaddr o = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 16) = s0; *W(sp + 20) = s1; *W(sp + 24) = s2; *W(sp + 28) = ra;
    c->r[16] = o;
    f_089E32CC(c);
    c->r[18] = 0xFFFFFFFFu;
    if (RESULT != 0xFFFFFFFFu) {
        f_089E358C(c);
        int32_t space = (int32_t)RESULT;
        c->r[17] = (uint32_t)space;
        if (space < 0) {
            ARG(0) = 6; ARG(1) = 0x13;
            *B(o + 2) = 6;
            *B(o + 4) = 0x13;
            *B(o + 9) = 0;
        } else {
            ARG(0) = (uint32_t)S8(o + 3);
            ARG(1) = (uint32_t)S8(o + 10);
            f_08816B90(c);
            if (space < (int32_t)RESULT) {
                *B(o + 9) = 0;
                ARG(1) = (uint32_t)S8(o + 10);
                *B(o + 2) = 4;
                if (ARG(1) != 0) *B(o + 4) = 0;
                else { *B(o + 4) = 0x33; }
                *B(o + 5) = 4;
            } else {
                *B(o + 4) = 0x19;
                *B(o + 2) = 2;
                *B(o + 9) = 0xFF;
            }
        }
    }
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; c->r[29] += 0x20;
}



#define AUTOSAVE_ON 0x08A077CCu /* whether the game saves and loads by itself */
#define CARD_NAMES  0x08A07768u /* the names the files are looked up by, 16 bytes each */
#define FILE_SIZES  0x08A077B8u /* two sizes, in blocks of 512 bytes */

void f_088054F0(Cpu *c);
void f_0880B6CC(Cpu *c);
void f_088168E0(Cpu *c);
void f_08816A78(Cpu *c);
void f_08816FBC(Cpu *c);
void f_08816FC4(Cpu *c);
void f_08837690(Cpu *c);
void f_08887AFC(Cpu *c);
void f_0888BCC8(Cpu *c);
void f_089E32CC(Cpu *c);
void f_089E352C(Cpu *c);
void f_089E358C(Cpu *c);
void f_089E37EC(Cpu *c);
void f_089E3838(Cpu *c);
void f_089E39B8(Cpu *c);
void f_089E3D08(Cpu *c);

/* Frames are run (the first return address is at `at`, the rest 8 apart) until `step` answers
   something other than -1. `first` says whether the frame begins with the extra routine. */
static uint32_t frames_until(Cpu *c, uint32_t at, int first, void (*step)(Cpu *)) {
    do {
        uint32_t back = at;
        if (first) { c->r[31] = back; f_0888BCC8(c); back += 8; }
        c->r[31] = back; f_08837690(c);
        c->r[31] = back + 8; f_08887AFC(c);
        c->r[31] = back + 16; f_0880B6CC(c);
        ARG(0) = 1; c->r[31] = back + 24; f_088054F0(c);
        c->r[31] = back + 32; step(c);
    } while (RESULT == 0xFFFFFFFFu);
    return RESULT;
}

/* The auto-save (on the way back to the MODE MENU, src/core/task/mode_menu.c; the names of this
   one and the next were the wrong way round until the saves rework): 4 when the game does not save
   by itself; 0xA when the dialog cannot start, the check or the free space fails; 0x10 when there is
   no data (-251); then the save: 5 when it worked (the settings' +79 becomes the flag), 0x14 for the
   answer -245, 6 for any other error. A 0x20 frame keeping s0, s1. With Enhanced saves the save is
   made directly instead (saves_auto_save, src/extensions/saves.c). */
SFA_FUNC_WRAPPED(0881725C, auto_save, saves_auto_save) {
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 20) = s1;
    c->r[17] = 0x08A00000u;
    ARG(0) = *B(AUTOSAVE_ON);
    *W(sp + 16) = s0; *W(sp + 24) = ra;
    uint32_t answer;
    do {
        if (ARG(0) == 0) { answer = 4; break; }
        ARG(0) = 0; f_089E3D08(c);
        ARG(0) = 0x08A00000u;
        answer = 0xA;
        if (RESULT == 0) break;
        ARG(0) = CARD_NAMES; f_089E37EC(c);
        c->r[16] = 0xFFFFFFFFu;
        frames_until(c, 0x088172D4u, 0, f_089E32CC);
        f_089E3838(c);
        int32_t r = (int32_t)RESULT;
        ARG(0) = (uint32_t)r;
        ARG(1) = r < -250;
        if (r < -250) {
            ARG(0) = r < -251;
            if (r == -251) answer = 0x10;
            break;
        }
        if (r != 0) break;
        f_089E352C(c);
        frames_until(c, 0x08817370u, 0, f_089E32CC);
        f_089E358C(c);
        ARG(0) = 1;
        if ((int32_t)RESULT < 0) break;
        ARG(0) = 1; ARG(1) = 0; f_08816FBC(c);
        ARG(0) = 0; ARG(1) = 0; f_088168E0(c);
        r = (int32_t)frames_until(c, 0x088173E4u, 0, f_08816FC4);
        ARG(0) = (uint32_t)r;
        ARG(1) = r < -244;
        if (r < -244) {
            ARG(0) = r < -245;
            if (r == -245) { answer = 0x14; break; }
        } else if (r == 0) {
            ARG(0) = 2; ARG(1) = 0; f_08816FBC(c);
            ARG(0) = (uint32_t)S8(0x08A058A0u + 79);
            *B(AUTOSAVE_ON) = (uint8_t)ARG(0);
            answer = 5;
            break;
        }
        ARG(0) = 3; ARG(1) = 0; f_08816FBC(c);
        answer = 6;
    } while (0);
    c->r[2] = answer;
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x20;
}

/* The boot's auto-load (src/core/task/title.c). 9 when the dialog cannot start or the free space
   cannot be read. Both files are looked for, then the free space: when the first is there the load
   goes ahead (1 when it worked, 2 when not); otherwise the space is compared with what a save would
   need (the first size, or both when the second file is missing too): 0xB or 0xC when there is too
   little, 0x10 or 0x11 when there is enough. A 0x30 frame keeping s0..s4. With Enhanced saves the
   load is made directly instead (saves_boot_load, src/extensions/saves.c). */
SFA_FUNC_WRAPPED(08816BBC, boot_load, saves_boot_load) {
    uint32_t sv[6];
    for (int i = 0; i < 5; i++) sv[i] = c->r[16 + i];
    sv[5] = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 24) = sv[2];
    c->r[18] = 1;
    *W(sp + 16) = sv[0]; *W(sp + 20) = sv[1]; *W(sp + 28) = sv[3]; *W(sp + 32) = sv[4];
    *W(sp + 36) = sv[5];
    uint32_t answer;
    do {
        ARG(0) = 1; ARG(1) = 0; f_08816FBC(c);
        ARG(0) = 0; f_089E3D08(c);
        c->r[16] = 0x08A00000u;
        answer = 9;
        if (RESULT == 0) break;
        c->r[16] = CARD_NAMES;
        ARG(0) = CARD_NAMES; f_089E37EC(c);
        c->r[17] = 0xFFFFFFFFu;
        frames_until(c, 0x08816C38u, 1, f_089E32CC);
        f_089E3838(c);
        uint32_t first = RESULT;
        c->r[20] = first;
        ARG(0) = CARD_NAMES + 0x10; f_089E37EC(c);
        frames_until(c, 0x08816C84u, 1, f_089E32CC);
        f_089E3838(c);
        uint32_t second = RESULT;
        c->r[19] = second;
        f_089E352C(c);
        frames_until(c, 0x08816CCCu, 1, f_089E32CC);
        f_089E358C(c);
        int32_t space = (int32_t)RESULT;
        c->r[16] = (uint32_t)space;
        if (space < 0) break;
        ARG(0) = 0;
        if (first == 0) {
            ARG(0) = 0; ARG(1) = 0; f_08816A78(c);
            c->r[16] = 2;
            uint32_t r = frames_until(c, 0x08816DECu, 1, f_08816FC4);
            if (r == 0) { ARG(0) = 2; ARG(1) = 0; f_08816FBC(c); answer = 1; }
            else { ARG(0) = 3; ARG(1) = 0; f_08816FBC(c); answer = 2; }
            break;
        }
        c->r[17] = 0x08A00000u;
        ARG(0) = *W(FILE_SIZES) << 9;
        if (second == 0) {
            f_089E39B8(c);
            ARG(0) = space < (int32_t)RESULT;
            answer = ARG(0) ? 0xB : 0x10;
        } else {
            f_089E39B8(c);
            c->r[17] = RESULT;
            ARG(0) = *W(FILE_SIZES + 4) << 9;
            f_089E39B8(c);
            ARG(0) = space < (int32_t)(c->r[17] + RESULT);
            answer = ARG(0) ? 0xC : 0x11;
        }
    } while (0);
    c->r[2] = answer;
    for (int i = 0; i < 5; i++) c->r[16 + i] = sv[i];
    c->r[31] = sv[5]; c->r[29] += 0x30;
}


#define SAVE_JOB 0x09523C60u /* the job: +6 its slot, +8 whether it saves, +12 what it loads */
#define READ_BUF 0x08AEF4D8u /* where the dialog reads a file to */
#define OPTIONS  0x08A058A0u /* the game's settings */

void f_088051A0(Cpu *c);
void f_08815478(Cpu *c);
void f_088155C0(Cpu *c);
void f_08815644(Cpu *c);
void f_08816FBC(Cpu *c);
void f_088B70C0(Cpu *c);
void f_089E0DC4(Cpu *c);
void f_089E3C30(Cpu *c);
void f_089E3C74(Cpu *c);
void f_089E3CE0(Cpu *c);
void f_089E688C(Cpu *c);
void f_089E6898(Cpu *c);

static void copy(Cpu *c, uint32_t to, uint32_t from, uint32_t n, uint32_t back) {
    ARG(1) = from; ARG(2) = n; ARG(0) = to; c->r[31] = back; f_089E0DC4(c);
}

/* The job's step. -1 while the dialog is still up. When its result is an error, the job ends with
   3 and the error is returned; 0xFFFF0000 while the result is still awaited. A save ends with 2.
   A load is first checked (unless it is of kind 3 or 4, the file must have 0x3399 at +640, or the
   job ends with 3 and 0xFFFFFF41 is returned), then by its kind: 0 takes the settings (keeping
   the byte at +71), four more blocks and a word, applies them (the two volumes, the language's
   three routines when +510 changed, and +511) and copies +79 to 0x08A077CC; 1 takes 0x174C bytes
   to 0x09517E38; 4 takes 0x13F8 bytes to 0x0951A980. The job then ends with 2 and 0 is returned.
   A 0x30 frame keeping s0..s5. */
SFA_FUNC(08816FC4, save_job_step) {
    uint32_t sv[7];
    for (int i = 0; i < 6; i++) sv[i] = c->r[16 + i];
    sv[6] = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 20) = sv[1];
    c->r[17] = SAVE_JOB;
    *W(sp + 16) = sv[0]; *W(sp + 24) = sv[2]; *W(sp + 28) = sv[3]; *W(sp + 32) = sv[4];
    *W(sp + 36) = sv[5]; *W(sp + 40) = sv[6];
    uint32_t result;
    ARG(0) = (uint32_t)S8(SAVE_JOB + 6); f_089E3C30(c);
    c->r[16] = RESULT;
    ARG(0) = 0xFFFFFFFFu;
    result = c->r[16];
    if (c->r[16] == 0xFFFFFFFFu) goto done;
    ARG(0) = (uint32_t)S8(SAVE_JOB + 6); f_089E3C74(c);
    c->r[16] = RESULT;
    result = c->r[16];
    if (c->r[16] != 0) {
        ARG(0) = 3; ARG(1) = (uint32_t)S8(SAVE_JOB + 6); f_08816FBC(c);
        goto done;
    }
    f_089E3CE0(c);
    if (RESULT != 0) { result = 0xFFFF0000u; goto done; }
    ARG(0) = (uint32_t)S8(SAVE_JOB + 8);
    if (ARG(0) != 0) {
        ARG(0) = 2; ARG(1) = (uint32_t)S8(SAVE_JOB + 6); f_08816FBC(c);
        goto done;
    }
    {
        uint32_t kind = (uint32_t)S8(SAVE_JOB + 12);
        ARG(1) = kind;
        ARG(0) = 3;
        ARG(2) = 4;
        if (kind != 3) {
            ARG(3) = *W(READ_BUF + 640);
            ARG(2) = 0x3399;
            if (ARG(3) != 0x3399) {
                ARG(0) = 3; ARG(1) = (uint32_t)S8(SAVE_JOB + 6); f_08816FBC(c);
                result = 0xFFFFFF41u;
                goto done;
            }
            ARG(2) = 4;
        }
        if (kind == 4) {
            copy(c, 0x0951A980u, READ_BUF + 0x214C, 0x13F8, 0x08817218u);
        } else if (kind == 3) {
            ARG(0) = 1;
        } else if (kind == 1) {
            copy(c, 0x09517E38u, READ_BUF + 0x284, 0x174C, 0x088171F4u);
        } else if (kind != 0) {
            ARG(0) = 0x08AF0000u;
            c->r[18] = 0x08A00000u;
        } else {
            c->r[18] = OPTIONS;
            c->r[19] = (uint32_t)S8(OPTIONS + 71);
            c->r[20] = (uint32_t)S8(OPTIONS + 510);
            c->r[21] = READ_BUF;
            copy(c, OPTIONS, READ_BUF + 0x284, 0x208, 0x08817120u);
            *B(OPTIONS + 71) = (uint8_t)c->r[19];
            copy(c, 0x08A05AA8u, READ_BUF + 0x48C, 0x17C0, 0x08817138u);
            copy(c, 0x08A07268u, READ_BUF + 0x1C4C, 0x3C0, 0x0881714Cu);
            copy(c, 0x08A07628u, READ_BUF + 0x200C, 0x140, 0x08817160u);
            copy(c, 0x09519588u, READ_BUF + 0x214C, 0x13F8, 0x08817174u);
            copy(c, 0x08A05894u, READ_BUF + 0x3544, 4, 0x08817188u);
            f_088B70C0(c);
            ARG(0) = *B(OPTIONS + 508); f_089E6898(c);
            ARG(0) = *B(OPTIONS + 509); f_089E688C(c);
            ARG(0) = *B(OPTIONS + 510);
            if (c->r[20] != ARG(0)) {
                f_08815478(c);
                f_088155C0(c);
                f_08815644(c);
            }
            ARG(0) = *B(OPTIONS + 511); f_088051A0(c);
            ARG(0) = (uint32_t)S8(OPTIONS + 79);
            ARG(1) = 0x08A00000u;
            *B(0x08A077CCu) = (uint8_t)ARG(0);
        }
        ARG(0) = 2; ARG(1) = (uint32_t)S8(SAVE_JOB + 6); f_08816FBC(c);
    }
done:
    c->r[2] = result;
    for (int i = 0; i < 6; i++) c->r[16 + i] = sv[i];
    c->r[31] = sv[6]; c->r[29] += 0x30;
}


SFA_FUNC(08816FBC, answer_0_08816FBC) { RETURN(0); }

/* The byte at 0x08A077CC = the options block's (0x08A058A0) +79. */
SFA_FUNC(08816EC4, copy_option_79) { *B(0x08A077CCu) = (uint8_t)S8(0x08A058A0u + 79); }

/* The record at 0x09523C60: +2, +3, +9 cleared. */
SFA_FUNC(0881781C, clear_09523C60) { gaddr r = 0x09523C60u; *B(r + 2) = 0; *B(r + 3) = 0; *B(r + 9) = 0; }



/* The word at 0x08B014D8 = the pad words at 0x08E75BAC and 0x08E75BD8 together. */
SFA_FUNC(08818CB8, pads_together) { *W(0x08B014D8u) = *W(0x08E75BA0u + 12) | *W(0x08E75BA0u + 56); }

