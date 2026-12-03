/* The library's two callback tables, filled from its own lists: 128 records, sixteen numbers, and one
 * entry looked up by its place.
 *
 * Offsets stay numbers until something shows what they are.
 */
#include "../decomp.h"
#include "../frames.h"
#include "../guest_mem.h"

void f_089E5A00(Cpu *c);   /* (word): entered in the second table */
void f_089E5804(Cpu *c);   /* (n): entered in the first table */

#define RECORDS_128    0x08D52380u   /* 128 records of 0x148 bytes: +24 the word */
#define ENTRIES_16     0x08AD3AF8u   /* sixteen entries of 0x14 bytes */
#define ENTRIES_8      0x08AD3C38u   /* eight entries of 0x18 bytes: +16 the word */

/* The 128 records each entered in the second table by their +24. Returns 0. (The PSP code keeps its
   counters on its stack; they are not kept here.) */
SFA_FUNC(089E1F78, enter_records_128) {
    for (uint32_t i = 0; i < 128; i++) {
        uint32_t word = *W(RECORDS_128 + i * 0x148 + 24);
        ARG(1) = word; ARG(0) = word; f_089E5A00(c);
    }
    RETURN(0);
}

/* The numbers 0 to 15 each entered in the first table. Returns 0. */
SFA_FUNC(089E2004, enter_sixteen) {
    for (uint32_t i = 0; i < 16; i++) { ARG(0) = i; f_089E5804(c); }
    RETURN(0);
}

/* (entry): one of the sixteen entries entered in the first table by its number. Returns 0. */
SFA_FUNC(089E22E8, enter_by_number) {
    gaddr entry = ARG(0);
    for (uint32_t i = 0; i < 16; i++)
        if (ENTRIES_16 + i * 0x14 == entry) { ARG(0) = i; f_089E5804(c); break; }
    RETURN(0);
}

/* (entry): one of the eight entries entered in the second table by its +16. Returns 0. */
SFA_FUNC(089E2590, enter_by_word) {
    gaddr entry = ARG(0);
    for (uint32_t i = 0; i < 8; i++) {
        gaddr at = ENTRIES_8 + i * 0x18;
        if (at == entry) { ARG(1) = at; ARG(0) = *W(at + 16); f_089E5A00(c); break; }
    }
    RETURN(0);
}

#define CALLBACK_FLAGS 0x092D9EECu  /* two bytes; they sit in the fourth word of the loader's palette
                                       row by heap (heap_palettes_at(3), select/slot_tables.h) */

/* Both callback tables entered afresh and the two flag bytes cleared. */
SFA_FUNC(088099D4, callbacks_reset) {
    f_089E1F78(c);
    f_089E2004(c);
    *B(CALLBACK_FLAGS) = 0;
    *B(CALLBACK_FLAGS + 1) = 0;
}

/* ---- the tables cleared, and an entry of kind 1 ---- */

#define CALLBACKS_FIRST  0x09525E10u   /* 0x380 bytes */
#define CALLBACKS_SECOND 0x09526190u   /* 0x280 bytes */

void f_089F3470(Cpu *c);   /* (to, value, n): memset */
void f_089E5784(Cpu *c);   /* (kind, six words): an entry in the first table */

/* The first callback table cleared. */
SFA_FUNC(089E575C, table_7_clear) { ARG(0) = CALLBACKS_FIRST; ARG(1) = 0; ARG(2) = 0x380; f_089F3470(c); }

/* The second callback table cleared. */
SFA_FUNC(089E5968, table_5_clear) { ARG(0) = CALLBACKS_SECOND; ARG(1) = 0; ARG(2) = 0x280; f_089F3470(c); }

/* (six words): an entry of kind 1 in the first table, with the six. */
SFA_FUNC(089E57D0, table_enter_7_kind1) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    set_reg(c, R_T2, t1); t1 = set_reg(c, R_T1, t0); t0 = set_reg(c, R_T0, ARG(3));
    ARG(3) = ARG(2); ARG(2) = ARG(1); ARG(1) = ARG(0);
    ARG(0) = 1;
    frame_alloc(c, 0x30);
    f_089E5784(c);
    frame_free(c, 0x30);
}

void f_089E5990(Cpu *c);   /* (kind, four words): an entry in the second table */

/* (a, b, d, e): an entry of kind 1 in the second callback table. */
SFA_FUNC(089E59D4, table_enter_5_kind1) {
    c->r[8] = ARG(3); ARG(3) = ARG(2); ARG(2) = ARG(1); ARG(1) = ARG(0);
    ARG(0) = 1;
    frame_alloc(c, 0x30);
    f_089E5990(c);
    frame_free(c, 0x30);
}

/* ---- the music requests carried out ---- */

void f_089EE300(Cpu *c);   /* (sequence): stopped */
void f_089EE24C(Cpu *c);   /* (sequence, bank, n, -, volume, once): started */

/* The 32 music requests of the second callback table carried out and cleared: kind 1 stops the
   sequence (+8) and starts it again with its +4, +12 and +16 (volume 0x40, once); kind 2 only stops it.
   The loop's place is kept in the frame as the PSP code keeps it. */
SFA_FUNC(089E5A2C, music_requests_run) {
    gaddr sp = frame_alloc(c, 0x30);
    gaddr e = CALLBACKS_SECOND;
    for (uint32_t i = 0; i < 32; i++, e += 0x14) {
        int32_t kind = (int32_t)*W(e);
        if (kind != 1 && kind != 2) continue;
        *W(sp + 36) = i;
        *W(sp + 32) = e;
        ARG(0) = *W(e + 8); f_089EE300(c);
        if (kind == 1) {
            ARG(0) = *W(e + 4); ARG(1) = *W(e + 12); ARG(2) = *W(e + 16); ARG(3) = 0; c->r[8] = 0x40; c->r[9] = 1;
            f_089EE24C(c);
        }
        ARG(0) = e; ARG(1) = 0; ARG(2) = 0x14; f_089F3470(c);
    }
    frame_free(c, 0x30);
}

/* ---- an entry made in either table ---- */

/* The first free entry (its first word 0) of a table's 32 takes `words` words from the argument
   registers. Gives its number, or -1 when all are taken. */
static void table_enter(Cpu *c, gaddr table, uint32_t size, uint32_t words) {
    for (uint32_t i = 0; i < 32; i++) {
        gaddr at = table + i * size;
        if (*W(at) != 0) continue;
        for (uint32_t k = 0; k < words; k++) *W(at + 4 * k) = c->r[4 + k];
        RETURN(i);
        return;
    }
    RETURN(0xFFFFFFFFu);
}

/* (seven words): an entry made in the first table. */
SFA_FUNC(089E5784, table_enter_7) { table_enter(c, CALLBACKS_FIRST, 0x1C, 7); }

/* (five words): an entry made in the second table. */
SFA_FUNC(089E5990, table_enter_5) { table_enter(c, CALLBACKS_SECOND, 0x14, 5); }

/* (a): an entry of kind 2 with a in the first table (2, a and five zeros). */
SFA_FUNC(089E5804, table_enter_7_kind2) {
    uint32_t a = ARG(0);
    ARG(0) = 2; ARG(1) = a; ARG(2) = 0; ARG(3) = 0; set_reg(c, R_T0, 0); set_reg(c, R_T1, 0); set_reg(c, R_T2, 0);
    frame_alloc(c, 0x30);
    f_089E5784(c);
    frame_free(c, 0x30);
}

/* (a): an entry of kind 2 with a in the second table (2, 0, a, 0, 0). */
SFA_FUNC(089E5A00, table_enter_5_kind2) {
    uint32_t a = ARG(0);
    ARG(0) = 2; ARG(1) = 0; ARG(2) = a; ARG(3) = 0; c->r[8] = 0;
    frame_alloc(c, 0x30);
    f_089E5990(c);
    frame_free(c, 0x30);
}

#include "../guest_mem.h"
#define GE      0x08E69300u /* the drawing state */
#define VOICES  0x08E74534u /* the sound's voices, 0x68 bytes each */
#define VOICE_COUNT 0x08E74508u /* how many there are */
#define VOICES_READY 0x08AD81ECu /* -1 until they are set up */

void f_089EAB30(Cpu *c);
void f_089ECAA0(Cpu *c);
void f_089ECADC(Cpu *c);
void f_089ECBF8(Cpu *c);
void f_089ECC5C(Cpu *c);
void f_089ECCAC(Cpu *c);
void f_089ECD54(Cpu *c);
void f_089ECDC0(Cpu *c);
void f_089F22D4(Cpu *c);
void f_089F23A4(Cpu *c);
void f_089F2460(Cpu *c);
void f_089F2534(Cpu *c);
void f_089F2898(Cpu *c);
void f_089F3470(Cpu *c);
void f_089E5838(Cpu *c); void f_089E73F0(Cpu *c); void f_089F0E28(Cpu *c); void f_089F224C(Cpu *c); void f_089F2324(Cpu *c); void f_089F23D4(Cpu *c); void f_089F249C(Cpu *c);





/* The 32 sound requests of the first callback table (0x1C bytes each at 0x09525E10) are carried
   out and cleared: kind 1 starts a voice (+4) with its samples (+8, +12), volumes (+16, +20) and
   pitch (+24) and a fixed envelope; kind 2 stops one. A 0x40 frame keeping s0..s3. */
SFA_FUNC(089E5838, sound_requests_run) {
    uint32_t sv[5];
    for (int i = 0; i < 4; i++) sv[i] = c->r[16 + i];
    sv[4] = return_address(c);
    gaddr sp = frame_alloc(c, 0x40);
    for (int i = 0; i < 4; i++) *W(sp + 32 + 4 * (uint32_t)i) = sv[i];
    *W(sp + 48) = sv[4];
    set_s(c, 1, 0x7FFFFFFFu); set_s(c, 0, 0x40000000u);
    gaddr e = 0x09525E10u;
    for (uint32_t i = 0; i < 32; i++, e += 0x1C) {
        set_s(c, 3, i); set_s(c, 2, e);
        int32_t kind = (int32_t)*W(e);
        if (kind == 1) {
            ARG(0) = *W(e + 4); f_089ECADC(c);
            ARG(3) = 1;
            ARG(0) = *W(e + 4); ARG(1) = *W(e + 8); ARG(2) = *W(e + 12); f_089ECCAC(c);
            ARG(3) = 0; set_reg(c, R_T0, 0);
            ARG(0) = *W(e + 4); ARG(1) = *W(e + 16); ARG(2) = *W(e + 20); f_089ECBF8(c);
            ARG(1) = *W(e + 24);
            ARG(0) = *W(e + 4); f_089ECC5C(c);
            ARG(3) = 5; set_reg(c, R_T0, 5); set_reg(c, R_T1, 1);
            ARG(0) = *W(e + 4); ARG(1) = 0xF; ARG(2) = 0; f_089ECDC0(c);
            ARG(3) = 0x40000000u; set_reg(c, R_T0, 0x40000000u); set_reg(c, R_T1, 0x7FFFFFFFu);
            ARG(0) = *W(e + 4); ARG(1) = 0xF; ARG(2) = 0x7FFFFFFFu; f_089ECD54(c);
            ARG(0) = *W(e + 4); f_089ECAA0(c);
            ARG(0) = e; ARG(1) = 0; ARG(2) = 0x1C; f_089F3470(c);
        } else if (kind == 2) {
            ARG(0) = *W(e + 4); f_089ECADC(c);
            ARG(0) = e; ARG(1) = 0; ARG(2) = 0x1C; f_089F3470(c);
        }
    }
    for (int i = 0; i < 4; i++) c->r[16 + i] = sv[i];
    set_return_address(c, sv[4]); frame_free(c, 0x40);
}



/* Tail of the music request run: its 0x20 frame (ra at +16) popped. */
SFA_FUNC(089E5B24, music_requests_end) {
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



void f_089E5B24(Cpu *c);
void hle_sceKernelCreateEventFlag(Cpu *c);
void hle_sceKernelDeleteEventFlag(Cpu *c);

/* (name): an event flag (attribute 0x200, clear) created. */
SFA_FUNC(089E5AF0, event_flag_create) {
    frame_ra_in(c);
    ARG(1) = 0x200; ARG(2) = 0;
    ARG(3) = 0;
    call(c, hle_sceKernelCreateEventFlag, 0x089E5B08u);
    frame_out(c);
}

/* (id): the event flag deleted; 0x089E5B24 finishes with the frame. */
SFA_FUNC(089E5B14, event_flag_delete) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    call(c, hle_sceKernelDeleteEventFlag, 0x089E5B24u);
    f_089E5B24(c);
}



void f_089ECAA0(Cpu *c);
void f_089ECADC(Cpu *c);
void f_089ECBF8(Cpu *c);
void f_089ECC5C(Cpu *c);
void f_089ECCAC(Cpu *c);
void f_089ECD54(Cpu *c);
void f_089ECDC0(Cpu *c);
void f_089F3470(Cpu *c);

/* The SAS voice slots' update loop (its 0x40 frame: s2 the 28-byte slot, s3 the index, s0 /
 * s1 the envelope pair) from a slot at state 2 or more: state 1 slots start their voice (key
 * on 0x089ECADC, then pitch / volume / envelope set-up 0x089ECCAC, 0x089ECBF8, 0x089ECC5C,
 * 0x089ECDC0, 0x089ECD54, 0x089ECAA0) and clear; state 2 slots stop theirs (0x089ECADC) and
 * clear. 32 slots. */
SFA_FUNC(089E5918, sas_slots_update) {
    ARG(0) = (int32_t)ARG(0) < 3;
    goto test2;
    for (;;) {
        ARG(0) = *W(c->r[18]);
        ARG(1) = (int32_t)ARG(0) < 2;
        if (ARG(1) == 0) {
            ARG(0) = (int32_t)ARG(0) < 3;
test2:
            if (ARG(0) != 0) {
                ARG(0) = *W(c->r[18] + 4);
                call(c, f_089ECADC, 0x089E592Cu);
                ARG(0) = c->r[18]; ARG(1) = 0; ARG(2) = 0x1C;
                call(c, f_089F3470, 0x089E593Cu);
            }
        } else if ((int32_t)ARG(0) > 0) {
            uint32_t s = c->r[18];
            ARG(0) = *W(s + 4); call(c, f_089ECADC, 0x089E5888u);
            ARG(0) = *W(s + 4); ARG(1) = *W(s + 8); ARG(2) = *W(s + 12); ARG(3) = 1;
            call(c, f_089ECCAC, 0x089E589Cu);
            ARG(0) = *W(s + 4); ARG(1) = *W(s + 16); ARG(2) = *W(s + 20); ARG(3) = 0; c->r[8] = 0;
            call(c, f_089ECBF8, 0x089E58B4u);
            ARG(0) = *W(s + 4); ARG(1) = *W(s + 24);
            call(c, f_089ECC5C, 0x089E58C0u);
            ARG(0) = *W(s + 4); ARG(1) = 0xF; ARG(2) = 0; ARG(3) = 5; c->r[8] = 5; c->r[9] = 1;
            call(c, f_089ECDC0, 0x089E58DCu);
            ARG(0) = *W(s + 4); ARG(1) = 0xF; ARG(2) = c->r[17]; ARG(3) = c->r[16]; c->r[8] = c->r[16]; c->r[9] = c->r[17];
            call(c, f_089ECD54, 0x089E58F8u);
            ARG(0) = *W(s + 4); call(c, f_089ECAA0, 0x089E5900u);
            ARG(0) = s; ARG(1) = 0; ARG(2) = 0x1C;
            call(c, f_089F3470, 0x089E5910u);
        }
        c->r[19]++;
        ARG(0) = (int32_t)c->r[19] < 32;
        c->r[18] += 0x1C;
        if (ARG(0) == 0) break;
    }
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[19] = *W(sp + 44);
    c->r[31] = *W(sp + 48);
    c->r[29] += 0x40;
}

