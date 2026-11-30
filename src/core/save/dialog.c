/* The save screen's small pieces around the PSP's save dialog: its list mode, the busy flag, the
 * memory sticks counted, a load started by number, and a load into memory through the dialog.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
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
    if (c->r[2] == 0) *B(SAVE_BUSY) = 0;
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
    ARG(0) = SAVE; ARG(1) = c->r[2]; ARG(2) = to; f_089E36D0(c);
    ARG(0) = SAVE; hle_sceUtilitySavedataInitStart(c);
    if (c->r[2] & 0x80000000u) { RETURN(0xFFFFFFFFu); return; }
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
    int32_t answer = (int32_t)c->r[2];
    if (answer == -1) {
        *B(p + 4) = S8(p + 8) == 0 ? 0x4A : 0x49;
        *B(p + 2) = 8;
        *B(p + 9) = 0xFF;
        return;
    }
    if (answer != 1) return;
    ARG(0) = 1; ARG(1) = 1; f_089E3EA8(c);
    if (c->r[2] == 0) return;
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
    int32_t answer = (int32_t)c->r[2];
    if (answer == 1) *B(p + 2) = yes;
    else if (answer == -1) { *B(p + 2) = no; *B(p + 11) = 0xFF; }
}
SFA_FUNC(08817F94, save_screen_answer_5_7) { answer_moves(c, 5, 7); }
SFA_FUNC(088183CC, save_screen_answer_0_1) { answer_moves(c, 0, 1); }
