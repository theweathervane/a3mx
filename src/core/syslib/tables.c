/* Small system-side tables between the 2D library and the save data (0x089E1D3C - 0x089E31E0).
 *
 * Three tables of records whose word 0 is 1 while in use, handed out by address:
 *   TABLE_A  8 records of 20 bytes, cleared when taken
 *   TABLE_B 16 records of 20 bytes: +4 a value from -128..127 scaled to 0 - 0x1000 round 0x800,
 *           +8 an s8, +12 0x1000 when taken
 *   TABLE_C  8 records of 24 bytes: +4 a value from -128..127 plus 127, kept to 127 at most, +8 the
 *           same halved, +16 -1 when taken
 * Taking a record when all are in use answers 0x07000101 with no record.
 */
#include "../decomp.h"
#include "../frames.h"

#define TABLE_A 0x08ACCE10u
#define TABLE_B 0x08AD3AF8u
#define TABLE_C 0x08AD3C38u
#define ALL_IN_USE 0x07000101u

#define SAVE_NAMES 0x08AD3D8Cu   /* four 13-byte names: STFALPH3.SYS, .WTR, .NET, .DWN */

#include "../guest_mem.h"

/* The first record not in use, or 0. */
static gaddr free_record(gaddr table, int count, uint32_t size) {
    for (int i = 0; i < count; i++) if (*W(table + (uint32_t)i * size) == 0) return table + (uint32_t)i * size;
    return 0;
}

/* The record at this address, or 0 when it is none of the table's. */
static gaddr find_record(gaddr table, int count, uint32_t size, gaddr r) {
    for (int i = 0; i < count; i++) if (table + (uint32_t)i * size == r) return r;
    return 0;
}

/* (out): a record taken, its address in *out (0 when there is none). */
static void take(Cpu *c, gaddr table, int count, uint32_t size, const uint32_t *init, int words) {
    gaddr out = ARG(0), r = free_record(table, count, size);
    if (r == 0) { *W(out) = 0; RETURN(ALL_IN_USE); return; }
    *W(r) = 1;
    for (int i = 0; i < words; i++) W(r + 4)[i] = init[i];
    *W(out) = r;
    RETURN(0);
}

SFA_FUNC(089E1D3C, table_a_take) { static const uint32_t v[] = { 0, 0, 0, 0 };                take(c, TABLE_A, 8, 20, v, 4); }
SFA_FUNC(089E26D0, table_b_take) { static const uint32_t v[] = { 0x800, 0, 0x1000 };          take(c, TABLE_B, 16, 20, v, 3); }
SFA_FUNC(089E272C, table_c_take) { static const uint32_t v[] = { 0x40, 0x40, 0, 0xFFFFFFFFu }; take(c, TABLE_C, 8, 24, v, 4); }

/* (record, v): v (its low byte, signed) scaled to 0 - 0x1000 round 0x800 into +4. */
SFA_FUNC(089E2340, table_b_set_4) {
    gaddr r = find_record(TABLE_B, 16, 20, ARG(0));
    int32_t v = (int8_t)ARG(1);
    if (r != 0) {
        int32_t scaled = (v << 11) / 127;
        c->lo = (uint32_t)scaled; c->hi = (uint32_t)((v << 11) % 127);
        *W(r + 4) = (uint32_t)(scaled + 0x800);
    }
    RETURN(0);
}

/* (record, v): v (its low byte, signed) into +8. */
SFA_FUNC(089E23A0, table_b_set_8) {
    gaddr r = find_record(TABLE_B, 16, 20, ARG(0));
    if (r != 0) *W(r + 8) = (uint32_t)(int32_t)(int8_t)ARG(1);
    RETURN(0);
}

/* (record, v): v (its low byte, signed) plus 127 into +4, kept to 127 at most. */
SFA_FUNC(089E25E8, table_c_set_4) {
    gaddr r = find_record(TABLE_C, 8, 24, ARG(0));
    if (r != 0) {
        int32_t v = (int8_t)ARG(1) + 0x7F;
        *W(r + 4) = (uint32_t)(v < 128 ? v : 0x7F);
    }
    RETURN(0);
}

/* (record, v): v (its low byte, signed) plus 127, halved, into +8. */
SFA_FUNC(089E2644, table_c_set_8) {
    gaddr r = find_record(TABLE_C, 8, 24, ARG(0));
    if (r != 0) *W(r + 8) = (uint32_t)(((int8_t)ARG(1) + 0x7F) / 2);
    RETURN(0);
}

/* (record): looks the record up in TABLE_C and does nothing with it. */
SFA_FUNC(089E26A0, table_c_nothing) { RETURN(0); }

/* ---- the save data ---- */

void f_089F3470(Cpu *c);   /* memset */
void f_089F34A4(Cpu *c);   /* strcmp */
void f_089F34D8(Cpu *c);   /* strcpy */

/* (name): which of the four save files a name is (0 - 3); 0 too for none of them. */
SFA_FUNC(089E3158, save_file_number) {
    gaddr name = ARG(0);
    int found = 0;
    for (int i = 0; i < 4; i++)
        if (CALL2(f_089F34A4, name, SAVE_NAMES + (uint32_t)i * 13u) == 0) { found = i; break; }
    RETURN(found);
}

/* (params): the 0x600-byte parameters of a system dialogue cleared, then the common part: its size,
   language 1, button swap 1, and the graphics, access, font and sound threads' priorities 0x11, 0x13,
   0x12, 0x10. */
SFA_FUNC(089E31E0, utility_params_init) {
    gaddr p = ARG(0);
    CALL3(f_089F3470, p, 0, 0x600);
    static const uint32_t common[] = { 0x600, 1, 1, 0x11, 0x13, 0x12, 0x10 };
    for (int i = 0; i < 7; i++) W(p)[i] = common[i];
}

#define GAME_NAME   0x08A01DC8u   /* "ULUS10062" */
#define SAVE_DIRS   0x08AD3D3Cu   /* four 20-byte names: "0000" - "0003" */

/* (params, n): save data parameters for save file n: the common part (above), then the game's name
   (+0x3C), the save's name (+0x4C) and the file's name (+0x64). */
SFA_FUNC(089E3248, save_params_init) {
    gaddr p = ARG(0);
    uint32_t n = ARG(1);
    gaddr s16 = c->r[16], s17 = c->r[17];
    c->r[16] = p; c->r[17] = n;
    ARG(0) = p; f_089E31E0(c);
    CALL2(f_089F34D8, p + 0x3C, GAME_NAME);
    CALL2(f_089F34D8, p + 0x4C, SAVE_DIRS + n * 20u);
    CALL2(f_089F34D8, p + 0x64, SAVE_NAMES + n * 13u);
    c->r[16] = s16; c->r[17] = s17;
}

/* ---- an entry of TABLE_C takes a music sequence ---- */

#define MUSIC_BANKS_T  0x08D52380u   /* 0xA414 bytes a bank: 128 sequences of 0x148 bytes */

void f_089EE594(Cpu *c); void f_089E59D4(Cpu *c);

/* (entry, bank, sequence, priority): one of TABLE_C's eight entries takes a bank's sequence (bank below
   6) when that has data (+20): unless the entry's own is still playing (state 1) under a priority that
   is not lower, the sequence's number (+24) is entered in the second callback table with the entry's
   +16, +4 and +8, and the entry keeps it and the priority. Gives 0. */
SFA_FUNC(089E2480, entry_takes_record) {
    gaddr entry = ARG(0);
    int32_t bank = (int8_t)ARG(1), seq_n = (int8_t)ARG(2), priority = (int8_t)ARG(3);
    gaddr e = TABLE_C;
    uint32_t idx = 0;
    while (idx < 8 && e != entry) { idx++; e += 0x18; }
    if (idx != 8 && bank < 6) {
        gaddr seq = MUSIC_BANKS_T + (uint32_t)(bank * 0xA414) + (uint32_t)seq_n * 0x148;
        if (*W(seq + 20) != 0) {
            ARG(0) = *W(e + 16); f_089EE594(c);
            int take = 1;
            if (RESULT == 1 && priority != 0) {
                int32_t held = (int32_t)*W(e + 20);
                if (held == 0 || priority < held) take = 0;
            }
            if (take) {
                ARG(0) = *W(seq + 24); ARG(1) = *W(e + 16); ARG(2) = *W(e + 4); ARG(3) = *W(e + 8); f_089E59D4(c);
                *W(e + 20) = (uint32_t)priority;
                *W(e + 16) = *W(seq + 24);
            }
        }
    }
    RETURN(0);
}

#include "../guest_mem.h"
#define GE 0x08E69300u /* the drawing state */

void f_088098CC(Cpu *c);
void f_0880A020(Cpu *c);
void f_089E0BF4(Cpu *c);
void f_089E0BFC(Cpu *c);
void f_089E3138(Cpu *c);
void f_089E4034(Cpu *c);
void f_089E403C(Cpu *c);
void f_089E73B8(Cpu *c);
void f_089EAB14(Cpu *c);
void f_089ECECC(Cpu *c);
void f_089ED51C(Cpu *c);
void f_089F3470(Cpu *c);
void hle_sceDisplaySetFrameBuf(Cpu *c);
void hle_sceDisplaySetMode(Cpu *c);
void hle_sceIoDevctl(Cpu *c);
void hle_sceKernelCreateCallback(Cpu *c);
void hle_sceKernelDeleteCallback(Cpu *c);
void hle_scePowerRegisterCallback(Cpu *c);
void f_088059E8(Cpu *c); void f_089E203C(Cpu *c); void f_089E3F00(Cpu *c); void f_089E732C(Cpu *c); void f_089EA1E8(Cpu *c); void f_089ED490(Cpu *c); void f_089F2898(Cpu *c);





/* (entry, out): the 0x1C bytes at out are cleared, and for one of the sixteen entries of
   0x08AD3AF8 whose voice has not ended out's +24 is set. Returns 0. A frame keeping s0..s2. */
SFA_FUNC(089E203C, entry_report) {
    gaddr entry = ARG(0), out = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 16) = s0; *W(sp + 20) = s1;
    c->r[16] = out; c->r[17] = entry;
    *W(sp + 24) = s2; *W(sp + 28) = ra;
    ARG(0) = out; ARG(1) = 0; ARG(2) = 0x1C; f_089F3470(c);
    uint32_t i = 0;
    while (i < 16 && 0x08AD3AF8u + i * 0x14 != entry) i++;
    c->r[18] = i;
    if (i != 16) {
        f_089ECECC(c);
        if (((~RESULT) >> (i & 31)) & 1) *W(out + 24) = 1;
    }
    RETURN(0);
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; frame_free(c, 0x20);
}


#include "../guest_mem.h"
#define LIST 0x08E69348u /* points at the drawing list being written; its +8 is the next place */
#define VOICES   0x08E74534u /* the sound's voices, 0x68 bytes each */
#define VOICE_COUNT  0x08E74508u /* how many there are */
#define VOICES_READY 0x08AD81ECu /* -1 until they are set up */

void f_089E57D0(Cpu *c);
void f_089E7008(Cpu *c);
void f_089EA70C(Cpu *c);
void f_089F1CE0(Cpu *c);
void f_089F1D20(Cpu *c);
void f_089F1D3C(Cpu *c);
void f_089F2928(Cpu *c);
void f_089E2174(Cpu *c); void f_089E6F70(Cpu *c); void f_089E75A4(Cpu *c); void f_089F0554(Cpu *c); void f_089F1C68(Cpu *c);





/* (entry, bank, n, priority): one of the sixteen sound entries at 0x08AD3AF8 plays the n-th effect
   of a bank (below 6, or 2X's seventh, twox_effect_bank; 0x1204 bytes each from 0x08ACCEE0, the count at +4096 and the effects from
   +4100): a request of kind 1 goes to the first callback table with the entry's number, the
   effect's samples (in the bank's data, listed at 0x08ACCEB0) and size, the entry's volume (+4)
   split left and right by its pan (+8, -0x7F to 0x7F), and the effect's pitch scaled by the
   entry's (+12) over 44100. The entry keeps the priority. Returns 0. A 0x30 frame keeping s0,
   s1. */
uint32_t twox_effect_bank(int bank, uint32_t *samples);   /* extensions/twox.c: 2X's seventh bank, the fourth fighter's voices */
SFA_FUNC(089E2174, entry_effect_play) {
    gaddr entry = ARG(0);
    int32_t bank = (int8_t)ARG(1), n = (int8_t)ARG(2), pr = (int8_t)ARG(3);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 36) = s1; *W(sp + 32) = s0; *W(sp + 40) = ra;
    c->r[17] = (uint32_t)pr;
    gaddr e = 0x08AD3AF8u;
    uint32_t idx = 0;
    while (idx < 16 && e != entry) { idx++; e += 0x14; }
    c->r[16] = e;
    uint32_t samples = 0;
    gaddr b = bank >= 0 && bank < 6 ? 0x08ACCEE0u + (uint32_t)bank * 0x1204 : bank >= 6 ? twox_effect_bank(bank, &samples) : 0;
    if (bank >= 0 && bank < 6) samples = *W(0x08ACCEB0u + ((uint32_t)bank << 3));
    if (idx != 16 && b != 0) {
        if (n < (int32_t)*W(b + 4096)) {
            gaddr effect = *W(b + ((uint32_t)n << 2) + 4100);
            uint32_t place = *W(effect);
            if (place != 0xFFFFFFFFu) {
                int32_t pan = (int32_t)*W(e + 8), volume = (int32_t)*W(e + 4);
                uint32_t left_n = (uint32_t)(volume * (0x7F - pan));
                uint32_t right_n = (uint32_t)(volume * (pan + 0x7F));
                uint32_t pitch_n = *W(effect + 4) * *W(e + 12);
                uint32_t data = samples + place;
                uint32_t size = *W(effect + 8);
                DIV(c, left_n, 0x7F);
                uint32_t left = c->lo;
                DIV(c, right_n, 0x7F);
                uint32_t right = c->lo;
                DIVU(c, pitch_n, 0xAC44);
                ARG(0) = idx; ARG(1) = data; ARG(2) = size; ARG(3) = left;
                ARG(4) = right; ARG(5) = c->lo;
                f_089E57D0(c);
                *W(e + 16) = (uint32_t)pr;
            }
        }
    }
    RETURN(0);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x30);
}


#include "../guest_mem.h"


void f_089E9C2C(Cpu *c);
void f_089E9C8C(Cpu *c);
void f_089ED808(Cpu *c);
void f_089ED8F4(Cpu *c);
void f_089EDAC0(Cpu *c);
void f_089F1FB8(Cpu *c);
void f_089E1DB4(Cpu *c); void f_089E9BFC(Cpu *c); void f_089EDF0C(Cpu *c); void f_089EF6E0(Cpu *c);





/* (.., bank, n): the record (bank, n) of 0x08D52380 with data (+20) has its sequence loaded, with
   the state at its +28 and the bank's own number (+8 of the bank's first record), and keeps the
   answer at +24. Returns 0. */
SFA_FUNC(089E1DB4, record_sequence_load) {
    int32_t bank = (int8_t)ARG(1), n = (int8_t)ARG(2);
    uint32_t s0 = get_s(c, 0), ra = return_address(c);
    frame_alloc(c, 0x20);
    int64_t m = (int64_t)bank * 0xA414;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    gaddr first = 0x08D52380u + c->lo;
    gaddr rec = first + (uint32_t)n * 0x148;
    *W(frame_at(c, 16)) = s0;
    set_s(c, 0, rec);
    uint32_t data = *W(rec + 20);
    *W(frame_at(c, 20)) = ra;
    ARG(4) = data;
    if (data != 0) {
        ARG(0) = rec + 0x1C; ARG(1) = data; ARG(2) = *W(first + 8);
        f_089EDAC0(c);
        *W(rec + 24) = RESULT;
    }
    RETURN(0);
    set_s(c, 0, s0); set_return_address(c, ra); frame_free(c, 0x20);
}


#include "../guest_mem.h"
#define LIB_VERSION 0x08AD8E58u /* how errors are reported: -1 not at all, 0, 1, or 2 by errno only */
#define D_ONE       0x08AD8E30u /* doubles: 1 */
#define D_ZERO      0x08AD8E38u /* 0 */
#define D_HUGE      0x08AD8E40u /* the largest float */
#define D_HALF      0x08AD8E48u /* 0.5 */
#define D_NEG_HUGE  0x08AD8E50u /* minus the largest float */
#define D_INFINITY  0x08AD8F00u /* infinity */
#define ONE         0x3F800000u

void f_089F9CC0(Cpu *c);
void f_089F9F64(Cpu *c);
void f_089FAB48(Cpu *c);
void f_089FAC88(Cpu *c);
void f_089FACA0(Cpu *c);
void f_089FACCC(Cpu *c);
void f_089FAEC0(Cpu *c);
void f_089FB330(Cpu *c);
void f_089FB6A8(Cpu *c);
void f_089FB8CC(Cpu *c);
void f_089FBAD8(Cpu *c);
void f_089FBB50(Cpu *c);
void f_089FC348(Cpu *c);
void f_089E23E8(Cpu *c); void f_089F94CC(Cpu *c); void f_089F9CB8(Cpu *c); void f_089F9F84(Cpu *c); void f_089FACC0(Cpu *c);





/* (voice, bend): the voice among the sixteen at 0x08AD3AF8 (0x14 bytes each) has its pitch
   factor (+12) set from a bend: 2 to the power (bend + 49152) / 4096, as a whole number.
   Another address does nothing. A 0x20 frame keeping s0. */
SFA_FUNC(089E23E8, voice_bend_factor_set) {
    gaddr voice = ARG(0);
    uint32_t s0 = c->r[16], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    ARG(3) = 0x08AD3AF8u;
    *W(sp + 16) = s0;
    ARG(2) = (uint32_t)(int16_t)ARG(1);
    ARG(1) = 0;
    c->r[16] = 0x08AD3AF8u;
    *W(sp + 20) = ra;
    while (c->r[16] != voice) {
        ARG(1)++;
        ARG(3) = (int32_t)ARG(1) < 16;
        c->r[16] += 0x14;
        if (ARG(3) == 0) break;
    }
    ARG(0) = 0x10;
    if (ARG(1) != 0x10) {
        c->f[12] = ARG(2);
        FSET(c, 13, (float)(int32_t)c->f[12]);
        c->f[14] = 0x47400000u;
        c->f[15] = 0x39800000u;
        FSET(c, 13, FS(c, 13) + FS(c, 14));
        ARG(0) = 0x40000000u;
        c->f[12] = 0x40000000u;
        FSET(c, 13, FS(c, 13) * FS(c, 15));
        f_089F94CC(c);
        c->f[12] = (uint32_t)CVT_TRUNC(c, FS(c, 0));
        ARG(0) = c->f[12];
        *W(c->r[16] + 12) = ARG(0);
    }
    RETURN(0);
    c->r[16] = s0; c->r[31] = ra; frame_free(c, 0x20);
}


/* Two ways out of a library routine with s0..s7, fp kept in a 0xD0 frame: -1 returned. */
static void lib_fail_frame_d0(Cpu *c) {
    RETURN(0xFFFFFFFFu);
    for (int k = 0; k < 8; k++) c->r[16 + k] = *W(c->r[29] + 168 + 4u * (uint32_t)k);
    c->r[30] = *W(c->r[29] + 200);
    c->r[31] = *W(c->r[29] + 204);
    c->r[29] += 0xD0;
}

/* A library routine that takes its arguments and does nothing with them: they are put in its 0x20
   frame (the first as a byte) and 0 is returned. */
SFA_FUNC(089E2794, lib_ignore_args) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    gaddr sp = frame_at(c, 0) - 0x20;
    *B(sp + 4) = (uint8_t)ARG(1);
    *W(sp + 8) = ARG(2); *W(sp + 12) = ARG(3);
    *W(sp + 16) = t0; *W(sp + 20) = t1; *W(sp + 24) = t2; *W(sp + 28) = t3;
    RETURN(0);
}

SFA_FUNC(089E298C, lib_fail_frame_d0_a) { lib_fail_frame_d0(c); }

SFA_FUNC(089E29C0, lib_fail_frame_d0_b) { lib_fail_frame_d0(c); }



void f_089EE594(Cpu *c);
void f_089F3470(Cpu *c);

/* (entry, out): 0x089F3470 (out, 0, 0x1C); when the entry is one of the eight 0x18-byte slots at
 * 0x08AD3C38, out's +24 = 1 if 0x089EE594 (the slot's +16) answers 1; v0 = 0. */
SFA_FUNC(089E20DC, slot_check_ee594) {
    gaddr s0 = ARG(1);
    gaddr s1 = ARG(0);
    ARG(0) = s0;
    ARG(1) = 0;
    ARG(2) = 0x1C; run_at(c, f_089F3470, 0x089E2104u);
    ARG(2) = 0x08AD3C38u;
    ARG(0) = 0;
    ARG(1) = 0;
    ARG(0) += ARG(2);
    for (;;) {
        int found = ARG(0) == s1;
        ARG(2) = 8;
        if (found) break;
        ARG(1) += 1;
        ARG(2) = (int32_t)ARG(1) < 8;
        int more = ARG(2) != 0;
        ARG(0) += 0x18;
        if (!more) { ARG(2) = 8; break; }
    }
    if (ARG(1) != ARG(2)) {
        ARG(0) = *W(ARG(0) + 16); run_at(c, f_089EE594, 0x089E2144u);
        ARG(0) = 1;
        if (RESULT == ARG(0)) *W(s0 + 24) = 1;
    }
    RETURN(0);
}



void hle_sceIoClose(Cpu *c);
void hle_sceIoRead(Cpu *c);

/* (tail, s0 the file, s1 the size, s7 the record, frame 0xD0): the file read and closed, the
 * record's entry count (+4096) and its entry offsets (+4100..) set from the loaded header; 0
 * returned; s0..s7, fp and ra restored. */
SFA_FUNC(089E29F4, load_index_tail) {
    ARG(0) = c->r[16];
    ARG(2) = c->r[17]; call(c, hle_sceIoRead, 0x089E2A00u);
    ARG(0) = c->r[16]; call(c, hle_sceIoClose, 0x089E2A08u);
    ARG(4) = *W(c->r[29] + 164);
    ARG(0) = *W(c->r[23] + 24);
    ARG(3) = *W(c->r[29] + 160);
    c->r[16] = ARG(4) + ARG(0);
    c->r[16] += ARG(3);
    ARG(1) = *W(c->r[16] + 20);
    ARG(2) = *W(c->r[16] + 16);
    ARG(0) = 0;
    ARG(1) = ARG(1) - ARG(2) + 1;
    *W(c->r[23] + 4096) = ARG(1);
    c->r[23] = ARG(1);
    ARG(1) = (int32_t)ARG(0) < (int32_t)c->r[23];
    int any = ARG(1) != 0;
    ARG(1) = c->r[16] + 0x20;
    if (any) {
        ARG(2) = ARG(4) + ARG(3);
        do {
            ARG(3) = *W(c->r[16] + 8);
            { int64_t m = (int64_t)(int32_t)ARG(3) * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
            ARG(0) += 1;
            ARG(3) = (int32_t)ARG(0) < (int32_t)c->r[23];
            ARG(4) = c->lo;
            ARG(4) = ARG(1) + ARG(4);
            *W(ARG(2) + 4100) = ARG(4);
            ARG(2) += 4;
        } while (ARG(3) != 0);
    }
    RETURN(0);
    c->r[16] = *W(c->r[29] + 168);
    c->r[17] = *W(c->r[29] + 172);
    c->r[18] = *W(c->r[29] + 176);
    c->r[19] = *W(c->r[29] + 180);
    c->r[20] = *W(c->r[29] + 184);
    c->r[21] = *W(c->r[29] + 188);
    c->r[22] = *W(c->r[29] + 192);
    c->r[23] = *W(c->r[29] + 196);
    c->r[30] = *W(c->r[29] + 200);
    c->r[31] = *W(c->r[29] + 204);
    c->r[29] += 0xD0;
}



void f_089E298C(Cpu *c);
void f_089E29C0(Cpu *c);
void f_089E29F4(Cpu *c);
void f_089F31AC(Cpu *c);
void f_089F351C(Cpu *c);
void hle_sceIoClose(Cpu *c);
void hle_sceIoLseek(Cpu *c);
void hle_sceIoOpen(Cpu *c);
void hle_sceIoRead(Cpu *c);

/* (name, magic, slot): a sound bank's two files for one of the seven slots (4612 bytes each
 * from 0x08ACCEE0): the name formatted (0x089F31AC with 0x08AD3CF8) and, for the 'BSOS'
 * magic, the header (+".0x08A01DB0" name) read into the slot when under 4096 bytes, then the
 * data file (0x08A01DB8) checked against the slot's buffer (0x08ACCEB0 pairs: a fitting one
 * goes on at 0x089E29F4, a missing one at 0x089E298C, a missing header at 0x089E29C0); one
 * that does not fit gets its entry table (+4100.., the header's +24 entry: (+20 - +16 + 1)
 * entries of +8 bytes from +0x20) and the count at +4096. Returns 0. A 0xD0 frame keeping
 * s0..s7 and fp. */
SFA_FUNC(089E27E0, sound_bank_load) {
    gaddr sp = frame_alloc(c, 0xD0);
    *W(sp + 200) = get_reg(c, R_S8);
    int32_t slot = (int32_t)(int8_t)ARG(2);
    set_reg(c, R_S8, (uint32_t)slot);
    *W(sp + 168) = get_s(c, 0);
    *W(sp + 184) = get_s(c, 4);
    uint32_t magic = ARG(1);
    set_s(c, 0, magic);
    ARG(2) = ARG(0);
    uint32_t path = sp + 0x20;
    set_s(c, 4, path);
    ARG(0) = path; ARG(1) = 0x08AD3CF8u;
    *W(sp + 172) = get_s(c, 1);
    *W(sp + 176) = get_s(c, 2);
    *W(sp + 180) = get_s(c, 3);
    *W(sp + 188) = get_s(c, 5);
    *W(sp + 192) = get_s(c, 6);
    *W(sp + 196) = get_s(c, 7);
    *W(sp + 204) = return_address(c);
    call(c, f_089F31AC, 0x089E2830u);
    ARG(0) = path; call(c, f_089F351C, 0x089E2838u);
    ARG(0) = 0x42534F53u;
    set_s(c, 6, RESULT);
    if (magic != 0x42534F53u) goto out;
    uint32_t off = (uint32_t)slot * 4612;
    ARG(0) = off;
    ARG(1) = 0x08ACCEE0u;
    uint32_t sb = off + 0x08ACCEE0u;
    set_s(c, 7, sb);
    *W(sp + 164) = off;
    *W(sb + 4096) = 0;
    ARG(0) = slot < 7;
    *W(sp + 160) = ARG(1);
    if (ARG(0) == 0) goto out;
    set_s(c, 6, sp + get_s(c, 6) + 0x20);            /* the name's end */
    ARG(0) = get_s(c, 6); ARG(1) = 0x08A01DB0u;
    call(c, f_089F31AC, 0x089E2898u);
    set_s(c, 5, 0x020F0001u);
    ARG(0) = path; ARG(1) = get_s(c, 5); ARG(2) = 0;
    call(c, hle_sceIoOpen, 0x089E28B0u);
    set_s(c, 0, RESULT);
    ARG(0) = 0x08AD0000u;
    if ((int32_t)get_s(c, 0) < 0) { f_089E29C0(c); return; }
    set_s(c, 3, *W(0x08AD3D24u));
    set_s(c, 2, *W(0x08AD3D20u));
    ARG(0) = get_s(c, 0); ARG(3) = get_s(c, 3); ARG(2) = get_s(c, 2); ARG(4) = 2;
    call(c, hle_sceIoLseek, 0x089E28D8u);
    set_s(c, 1, RESULT);
    ARG(3) = get_s(c, 3); ARG(2) = get_s(c, 2); ARG(0) = get_s(c, 0); ARG(4) = 0;
    call(c, hle_sceIoLseek, 0x089E28F0u);
    ARG(0) = (int32_t)get_s(c, 1) < 4096;
    int fits = ARG(0) != 0;
    ARG(0) = get_s(c, 0);
    if (fits) {
        ARG(1) = get_s(c, 7); ARG(2) = get_s(c, 1);
        call(c, hle_sceIoRead, 0x089E2908u);
    }
    ARG(0) = get_s(c, 0); call(c, hle_sceIoClose, 0x089E2910u);
    ARG(1) = 0x08A01DB8u;
    ARG(0) = get_s(c, 6);
    call(c, f_089F31AC, 0x089E2920u);
    ARG(0) = path; ARG(1) = get_s(c, 5); ARG(2) = 0;
    call(c, hle_sceIoOpen, 0x089E2930u);
    set_s(c, 0, RESULT);
    ARG(3) = get_s(c, 3);
    if ((int32_t)get_s(c, 0) < 0) { f_089E298C(c); return; }
    ARG(0) = get_s(c, 0); ARG(2) = get_s(c, 2); ARG(4) = 2;
    call(c, hle_sceIoLseek, 0x089E294Cu);
    set_s(c, 1, RESULT);
    ARG(3) = get_s(c, 3); ARG(0) = get_s(c, 0); ARG(2) = get_s(c, 2); ARG(4) = 0;
    call(c, hle_sceIoLseek, 0x089E2964u);
    ARG(0) = 0x08ACCEB0u;
    set_reg(c, R_S8, ((uint32_t)slot << 3) + 0x08ACCEB0u);
    ARG(0) = *W(get_reg(c, R_S8) + 4);
    ARG(0) = (int32_t)get_s(c, 1) < (int32_t)ARG(0);
    if (ARG(0) != 0) { ARG(1) = *W(get_reg(c, R_S8)); f_089E29F4(c); return; }
    ARG(0) = get_s(c, 0); call(c, hle_sceIoClose, 0x089E2A08u);
    set_reg(c, R_T0, *W(sp + 164));
    ARG(0) = *W(get_s(c, 7) + 24);
    ARG(3) = *W(sp + 160);
    set_s(c, 0, get_reg(c, R_T0) + ARG(0) + ARG(3));
    ARG(1) = *W(get_s(c, 0) + 20);
    ARG(2) = *W(get_s(c, 0) + 16);
    ARG(0) = 0;
    ARG(1) = ARG(1) - ARG(2) + 1;
    *W(get_s(c, 7) + 4096) = ARG(1);
    set_s(c, 7, ARG(1));
    ARG(1) = (int32_t)ARG(0) < (int32_t)get_s(c, 7);
    int any = ARG(1) != 0;
    ARG(1) = get_s(c, 0) + 0x20;
    if (any) {
        ARG(2) = get_reg(c, R_T0) + ARG(3);
        do {
            ARG(3) = *W(get_s(c, 0) + 8);
            int64_t m = (int64_t)(int32_t)ARG(3) * (int32_t)ARG(0);
            c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
            ARG(0)++;
            ARG(3) = (int32_t)ARG(0) < (int32_t)get_s(c, 7);
            set_reg(c, R_T0, ARG(1) + c->lo);
            *W(ARG(2) + 4100) = get_reg(c, R_T0);
            ARG(2) += 4;
        } while (ARG(3) != 0);
    }
out:
    RETURN(0);
    set_s(c, 0, *W(sp + 168));
    set_s(c, 1, *W(sp + 172));
    set_s(c, 2, *W(sp + 176));
    set_s(c, 3, *W(sp + 180));
    set_s(c, 4, *W(sp + 184));
    set_s(c, 5, *W(sp + 188));
    set_s(c, 6, *W(sp + 192));
    set_s(c, 7, *W(sp + 196));
    set_reg(c, R_S8, *W(sp + 200));
    set_return_address(c, *W(sp + 204));
    frame_free(c, 0xD0);
}


void f_089E0540(Cpu *c);
void f_089ED540(Cpu *c);
void f_089EE210(Cpu *c);

/* The sound banks' release (one bank of 0xA414 bytes at 0x08D52380: 128 voices of 0x148 bytes
 * and the bank's buffers): each voice's data freed (+24 by 0x089EE210, +20 by 0x089E0540),
 * then the bank's (+8 by 0x089ED540, +0 / +4 by 0x089E0540). Returns 0. A 0x30 frame keeping
 * s0..s6; 0x089E1F14 enters at the bank's +4 clear. */
static void bank_release_run(Cpu *c, int entry) {
    if (entry) goto e_089E1F14;
    c->r[29] -= 0x30;
    {
        uint32_t sp = c->r[29];
        *W(sp + 20) = c->r[17];
        c->r[17] = 0x08D52380u;
        *W(sp + 16) = c->r[16];
        *W(sp + 24) = c->r[18];
        *W(sp + 28) = c->r[19];
        *W(sp + 32) = c->r[20];
        c->r[20] = 0;
        c->r[19] = 0xA414;
        c->r[18] = 0;
        c->r[16] = c->r[17];
        *W(sp + 36) = c->r[21];
        *W(sp + 40) = c->r[22];
        *W(sp + 44) = c->r[31];
    }
    for (;;) {
        c->r[22] = 0;
        c->r[21] = c->r[18] + c->r[17];
        do {
            ARG(0) = *W(c->r[21] + 20);
            if (ARG(0) != 0) {
                ARG(0) = *W(c->r[21] + 24);
                f_089EE210(c);
                ARG(0) = *W(c->r[21] + 20);
                *W(c->r[21] + 24) = 0;
                f_089E0540(c);
                *W(c->r[21] + 20) = 0;
            }
            c->r[22]++;
            ARG(0) = (int32_t)c->r[22] < 128;
            c->r[21] += 0x148;
        } while (ARG(0) != 0);
        ARG(0) = *W(c->r[16]);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[16] + 8);
            f_089ED540(c);
            ARG(0) = *W(c->r[16]);
            *W(c->r[16] + 8) = 0;
            f_089E0540(c);
            *W(c->r[16]) = 0;
        }
        ARG(0) = *W(c->r[16] + 4);
        if (ARG(0) != 0) {
            f_089E0540(c);
e_089E1F14:
            *W(c->r[16] + 4) = 0;
        }
        c->r[20]++;
        c->r[18] += c->r[19];
        ARG(0) = (int32_t)c->r[20] < 1;
        c->r[16] += c->r[19];
        if (ARG(0) == 0) break;
    }
    RETURN(0);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[20] = *W(sp + 32);
    c->r[21] = *W(sp + 36);
    c->r[22] = *W(sp + 40);
    c->r[31] = *W(sp + 44);
    c->r[29] += 0x30;
}

SFA_FUNC(089E1E64, sound_banks_release) { bank_release_run(c, 0); }

SFA_FUNC(089E1F14, bank_release_loop) { bank_release_run(c, 1); }



SFA_FUNC(089E1D94, answer_0_089E1D94) { RETURN(0); }

SFA_FUNC(089E1F70, answer_0_089E1F70) { RETURN(0); }

/* (record): +0 = 0, 0 back. */
SFA_FUNC(089E1E40, clear_word_answer_0) { *W(ARG(0)) = 0; RETURN(0); }

/* (record, a, b, c, d): +4 / +8 / +12 / +16 = a / b / c / d, 0 back. */
SFA_FUNC(089E1D9C, set_4_to_16) {
    gaddr r = ARG(0);
    *W(r + 4) = ARG(1); *W(r + 8) = ARG(2); *W(r + 12) = ARG(3); *W(r + 16) = ARG(4);
    RETURN(0);
}

