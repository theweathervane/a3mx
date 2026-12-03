/* The sound engine's voices: their settings set and read, a voice found for a new note and given its
 * settings, the voices sounding for a group, notes started on a bank's program, and the slots let go.
 *
 * The PSP code enters several of these routines part-way (their loops' ends, their tails), reading
 * what the first part left in the registers and the frame, so those stay close to the PSP code,
 * register for register; the rest reads as C.
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"


#define SEQ_READY    0x08AD80D0u /* -1 until the sequences are made ready */
#define VOICES_READY 0x08AD81ECu /* -1 until the voices are */
#define VOICES       0x08E74534u /* a voice's record, 0x68 bytes each */
#define VOICE_COUNT  0x08E74508u

void f_089F1E98(Cpu *c); void f_089F0244(Cpu *c); void f_089F0358(Cpu *c); void f_089ED808(Cpu *c);
void f_089F0930(Cpu *c); void f_089F1898(Cpu *c);
void hle___sceSasSetNoise(Cpu *c);

/* (voice, noise): the voice is made a noise of that kind: 0x80420100 before the sound core is
   started, else the core's answer. A 0x10 frame. */
SFA_FUNC(089ECD08, voice_noise_set) {
    uint32_t t0 = get_reg(c, R_T0);
    uint32_t ra = return_address(c);
    t0 = set_reg(c, R_T0, *W(0x08E73000u));
    ARG(3) = ARG(0);
    frame_alloc(c, 0x10);
    set_reg(c, R_V1, 0x80420000u);
    RETURN(0x08E70000u);
    ARG(2) = ARG(1);
    *W(frame_at(c, 0)) = ra;
    ARG(1) = ARG(3);
    ARG(0) = 0x08E73040u;
    ARG(3) = 0x80420100u;
    if (t0 != 0) {
        call(c, hle___sceSasSetNoise, 0x089ECD40u);
        ARG(3) = RESULT;
    }
    RETURN(ARG(3));
    set_return_address(c, ra); frame_free(c, 0x10);
}

/* The end of a routine: r4 is returned from a 0x30 frame that kept s0..s2. */
SFA_FUNC(089ED0F8, tail_ed0f8) {
    gaddr sp = c->r[29];
    c->r[31] = *W(sp + 44);
    c->r[18] = *W(sp + 40);
    c->r[17] = *W(sp + 36);
    c->r[16] = *W(sp + 32);
    RETURN(ARG(0));
    c->r[29] += 0x30;
}

/* One of the tables of slots (128 words) has the slot n let go: `not_ready` when `ready` says
   the engine is not started, `bad` for a number past `limit` or a slot that is empty, else 0. */
static void slot_release(Cpu *c, int ready, uint32_t not_ready, gaddr table, uint32_t limit, uint32_t bad) {
    uint32_t n = ARG(0);
    ARG(2) = n < limit;
    ARG(1) = not_ready;
    if (ready) {
        gaddr slot = table + (n << 2);
        c->r[3] = slot;
        ARG(1) = bad;
        if (n < limit && *W(slot) != 0) {
            *W(slot) = 0;
            ARG(1) = 0;
        }
    }
    RETURN(ARG(1));
}

/* (n): the bank in slot n (0 to 128) is let go. */
SFA_FUNC(089ED540, bank_slot_release) {
    slot_release(c, *W(SEQ_READY) != 0xFFFFFFFFu, 0x80450001u, 0x08E73E80u, 0x81, 0x80450002u);
}

/* (n): the sequence in slot n (0 to 127) is let go. */
SFA_FUNC(089EF304, sequence_slot_release) {
    slot_release(c, *W(0x08E74304u) != 0, 0x80450001u, 0x08E74308u, 0x80, 0x80540007u);
}

/* The routine at 0x089F1E98, or 0x80450001 before the sequences are ready. A 0x10 frame. */
SFA_FUNC(089ED9B0, voices_call_checked) {
    uint32_t ra = return_address(c);
    c->r[8] = *W(SEQ_READY);
    frame_alloc(c, 0x10);
    ARG(3) = 0xFFFFFFFFu;
    *W(frame_at(c, 0)) = ra;
    ARG(2) = 0x80450001u;
    if (c->r[8] != 0xFFFFFFFFu) {
        call(c, f_089F1E98, 0x089ED9D8u);
        ARG(2) = RESULT;
    }
    RETURN(ARG(2));
    set_return_address(c, ra); frame_free(c, 0x10);
}

/* (n): the word n of the table at 0x08E74084. */
SFA_FUNC(089EDC1C, channel_value_get) {
    ARG(1) = ARG(0) << 2;
    ARG(2) = 0x08E74084u;
    c->r[3] = ARG(1) + 0x08E74084u;
    RETURN(*W(c->r[3]));
}

/* Three ends of the sequence's event routine. */
SFA_FUNC(089F029C, tail_f029c) {
    *W(c->r[16] + 28) = RESULT;
    f_089F0244(c);
}
SFA_FUNC(089F0354, tail_f0354) {
    RETURN(ARG(1) + ARG(0));
    f_089F0358(c);
}
SFA_FUNC(089F0CB0, tail_f0cb0) {
    call(c, f_089ED808, 0x089F0CB8u);
    c->r[31] = *W(c->r[29] + 28);
    f_089F0930(c);
}

/* A part of a voice's start: two words copied from where r6 points to where r8 does. */
SFA_FUNC(089F1974, tail_f1974) {
    RETURN(*W(ARG(2)));
    c->r[3] = *W(ARG(2) + 4);
    *W(c->r[8]) = RESULT;
    *W(c->r[8] + 4) = c->r[3];
    ARG(2) = 0;
    f_089F1898(c);
}

/* A voice's byte at +`at` set (the value below 0x80): 0x80450001 before the voices are ready,
   0x80540011 for a voice that is not there, 0x8054000A for a value too large. */
static void voice_byte_set(Cpu *c, uint32_t at) {
    uint32_t voice = ARG(0), value = ARG(1);
    c->r[8] = *W(VOICES_READY);
    ARG(2) = 0x80450001u;
    if (c->r[8] != 0xFFFFFFFFu) {
        c->r[9] = *W(VOICE_COUNT);
        RETURN(value < 0x80);
        ARG(3) = voice < c->r[9];
        ARG(2) = 0x80540011u;
        if (ARG(3) != 0) {
            ARG(2) = 0x8054000Au;
            if (value < 0x80) {
                int64_t m = (int64_t)(int32_t)voice * 0x68;
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
                ARG(2) = 0;
                ARG(0) = c->lo + VOICES;
                *B(ARG(0) + at) = (uint8_t)value;
            }
        }
    }
    RETURN(ARG(2));
}

SFA_FUNC(089F25F4, voice_byte96_set) { voice_byte_set(c, 96); }
SFA_FUNC(089F265C, voice_byte97_set) { voice_byte_set(c, 97); }
SFA_FUNC(089F26C4, voice_byte98_set) { voice_byte_set(c, 98); }
SFA_FUNC(089F272C, voice_byte99_set) { voice_byte_set(c, 99); }

/* (voice, value): a voice's word at +100 set, with the same two first answers. */
SFA_FUNC(089F2794, voice_word100_set) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    uint32_t voice = ARG(0);
    t0 = set_reg(c, R_T0, *W(VOICES_READY));
    ARG(2) = 0x80450001u;
    if (t0 != 0xFFFFFFFFu) {
        t1 = set_reg(c, R_T1, *W(VOICE_COUNT));
        ARG(3) = voice < t1;
        ARG(2) = 0x80540011u;
        if (ARG(3) != 0) {
            int64_t m = (int64_t)(int32_t)voice * 0x68;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            ARG(2) = 0;
            ARG(0) = c->lo + VOICES;
            *W(ARG(0) + 100) = ARG(1);
        }
    }
    RETURN(ARG(2));
}

/* (voice, seven places): seven of a voice's settings read out, each as a word: its +80, +79,
   +93, +76 (signed), +77, +78 (signed) and +44. */
SFA_FUNC(089F27EC, voice_settings_get) {
    int64_t m = (int64_t)(int32_t)ARG(0) * 0x68;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    gaddr v = c->lo + VOICES;
    c->r[13] = v;
    c->r[14] = v + 0x40;
    *W(ARG(1)) = *B(v + 80);
    *W(ARG(2)) = *B(v + 79);
    *W(ARG(3)) = *B(v + 93);
    *W(c->r[8]) = (uint32_t)S8(v + 76);
    *W(c->r[9]) = *B(v + 77);
    RETURN((uint32_t)S8(v + 78));
    *W(c->r[10]) = RESULT;
    c->r[3] = *W(v + 44);
    *W(c->r[11]) = c->r[3];
}

/* The end of a routine with a 0x80 frame. */
SFA_FUNC(089F2E40, tail_f2e40) {
    c->r[29] += 0x80;
}


#define BANKS     0x08E73E80u /* the banks' slots */
#define VOICE_N   0x08E74080u /* how many voices the engine was started with */

void f_089F2794(Cpu *c); void f_089F25F4(Cpu *c); void f_089F265C(Cpu *c); void f_089F26C4(Cpu *c);
void f_089F272C(Cpu *c); void f_089EF304(Cpu *c); void f_089EE8E4(Cpu *c); void f_089F2188(Cpu *c);
void f_089ED9B0(Cpu *c); void f_089F1C68(Cpu *c); void f_089F1628(Cpu *c); void f_089F1808(Cpu *c);
void f_089EEF64(Cpu *c); void f_089EEEC4(Cpu *c); void f_089ED620(Cpu *c);

/* The routine given, or 0x80450001 before the sequences are ready. A 0x10 frame. */
static void when_ready(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    uint32_t ra = c->r[31];
    c->r[3] = 0x08AE0000u;
    c->r[8] = *W(SEQ_READY);
    c->r[29] -= 0x10;
    RETURN(0x80450000u);
    ARG(3) = 0xFFFFFFFFu;
    *W(c->r[29]) = ra;
    ARG(2) = 0x80450001u;
    if (c->r[8] != 0xFFFFFFFFu) {
        c->r[31] = back; fn(c);
        ARG(2) = RESULT;
    }
    RETURN(ARG(2));
    c->r[31] = ra; c->r[29] += 0x10;
}

SFA_FUNC(089EDF58, voice_word100_set_checked) { when_ready(c, f_089F2794, 0x089EDF80u); }
SFA_FUNC(089EDF94, voice_byte96_set_checked) { when_ready(c, f_089F25F4, 0x089EDFBCu); }
SFA_FUNC(089EDFD0, voice_byte97_set_checked) { when_ready(c, f_089F265C, 0x089EDFF8u); }
SFA_FUNC(089EE070, voice_byte98_set_checked) { when_ready(c, f_089F26C4, 0x089EE098u); }
SFA_FUNC(089EE0AC, voice_byte99_set_checked) { when_ready(c, f_089F272C, 0x089EE0D4u); }

/* (n): the sequence in slot n let go, with the same check; the answer travels in r5 here. */
SFA_FUNC(089EE210, sequence_slot_release_checked) {
    uint32_t ra = return_address(c);
    c->r[3] = 0x08AE0000u;
    ARG(3) = *W(SEQ_READY);
    frame_alloc(c, 0x10);
    RETURN(0x80450000u);
    ARG(2) = 0xFFFFFFFFu;
    *W(frame_at(c, 0)) = ra;
    ARG(1) = 0x80450001u;
    if (ARG(3) != 0xFFFFFFFFu) {
        call(c, f_089EF304, 0x089EE238u);
        ARG(1) = RESULT;
    }
    RETURN(ARG(1));
    set_return_address(c, ra); frame_free(c, 0x10);
}

/* A note's start, in three parts the original enters separately. The eight arguments are worked
   out into the note's settings (from +16 of the 0x80 frame; an error ends it). When the settings
   name a group (+84), every voice already sounding for it (the mask the routine at 0x089F2188
   gives) is stopped first. Then a voice is found (0x80540010 when there is none) and started
   with the settings: its number is returned, or the start's error. Keeps s0..s2.
   `from`: 0 the whole routine, 1 from the voice's finding (0x089EE730), 2 from the next voice
   of the stopping loop (0x089EE7B0). */
static void note_start(Cpu *c, int from) {
    gaddr sp;
    if (from == 0) {
        c->r[29] -= 0x80;
        sp = c->r[29];
        c->r[3] = sp + 0x10;
        *W(sp) = sp + 0x10;
        *W(sp + 124) = c->r[31];
        *W(sp + 120) = c->r[18]; *W(sp + 116) = c->r[17]; *W(sp + 112) = c->r[16];
        call(c, f_089EE8E4, 0x089EE71Cu);
        c->r[3] = RESULT;
        if (RESULT != 0) goto done;
        ARG(0) = *W(sp + 84);
        if (ARG(0) == 0) goto find;
        ARG(1) = *W(sp + 88);
        call(c, f_089F2188, 0x089EE780u);
        c->r[17] = RESULT;
        if (RESULT == 0) goto find;
        c->r[18] = 0x08E70000u;
        c->r[3] = *W(VOICE_N);
        c->r[16] = 0;
        if ((int32_t)c->r[3] <= 0) goto find;
        for (;;) {
            ARG(3) = c->r[17] >> (c->r[16] & 31);
            ARG(2) = ARG(3) & 1;
            ARG(0) = c->r[16];
            ARG(1) = 0;
            if (ARG(2) != 0) {
                call(c, f_089ED9B0, 0x089EE7D0u);
                ARG(0) = c->r[16];
                call(c, f_089F1C68, 0x089EE7D8u);
            }
            ARG(1) = *W(c->r[18] + 16512);
next_voice:
            c->r[16]++;
            ARG(0) = (int32_t)c->r[16] < (int32_t)ARG(1);
            if (ARG(0) == 0) break;
        }
        goto find;
    }
    sp = c->r[29];
    if (from == 2) goto next_voice;
find:
    ARG(0) = *W(sp + 88);
    call(c, f_089F1628, 0x089EE738u);
    c->r[16] = RESULT;
    RETURN(0x80540000u);
    c->r[3] = 0x80540010u;
    if ((int32_t)c->r[16] >= 0) {
        ARG(0) = c->r[16];
        ARG(1) = sp + 0x10;
        call(c, f_089F1808, 0x089EE754u);
        c->r[3] = RESULT;
        if (RESULT == 0) c->r[3] = c->r[16];
    }
done:
    c->r[31] = *W(sp + 124);
    c->r[18] = *W(sp + 120);
    c->r[17] = *W(sp + 116);
    c->r[16] = *W(sp + 112);
    RETURN(c->r[3]);
    c->r[29] += 0x80;
}

SFA_FUNC(089EE6FC, note_start_whole) { note_start(c, 0); }
SFA_FUNC(089EE730, note_start_find) { note_start(c, 1); }
SFA_FUNC(089EE7B0, note_start_next_voice) { note_start(c, 2); }

/* A note played on a bank's program, in two parts the original enters separately. (bank,
   program's place, -, note, -, three more settings): the bank in the slot (0 to 128) has the
   program looked up; each of the program's layers whose range of notes (+16 to +20 of the
   layer's record) takes the note starts a note of its own; the voices started come back as a
   mask (0 when the engine is not ready, the bank is not there or the program is not found).
   A 0x40 frame keeping s0..s8, with the program at +0, the layer at +4 and the slot at +8,
   which the routine's end closes. `from` 1 enters after a layer is done (0x089ED6DC). */
static void program_note(Cpu *c, int from) {
    gaddr sp;
    if (from == 0) {
        c->r[11] = *W(SEQ_READY);
        c->r[29] -= 0x40;
        sp = c->r[29];
        *W(sp + 16) = c->r[16];
        c->r[16] = ARG(0);
        *W(sp + 48) = c->r[30];
        c->r[30] = ARG(1);
        ARG(1) = ARG(2);
        *W(sp + 44) = c->r[23];
        ARG(2) = 0;
        c->r[23] = c->r[8];
        *W(sp + 40) = c->r[22];
        c->r[22] = c->r[9];
        *W(sp + 36) = c->r[21];
        c->r[21] = c->r[10];
        *W(sp + 32) = c->r[20];
        c->r[20] = 0;
        *W(sp + 24) = c->r[18];
        c->r[18] = ARG(3);
        *W(sp + 52) = c->r[31];
        *W(sp + 28) = c->r[19];
        *W(sp + 20) = c->r[17];
        if (c->r[11] == 0xFFFFFFFFu || c->r[16] >= 0x81) { f_089ED620(c); return; }
        c->r[17] = BANKS + (c->r[16] << 2);
        ARG(0) = *W(c->r[17]);
        if (ARG(0) == 0) { f_089ED620(c); return; }
        ARG(0) = *W(ARG(0));
        ARG(2) = sp;
        call(c, f_089EEF64, 0x089ED65Cu);
        ARG(2) = 0;
        if (RESULT != 0) { f_089ED620(c); return; }
        ARG(0) = *W(sp);
        c->r[19] = 0;
        if (*W(ARG(0)) == 0) { ARG(2) = c->r[20]; f_089ED620(c); return; }
        *W(sp + 8) = c->r[17];
    } else {
        sp = c->r[29];
        goto layer_done;
    }
    for (;;) {
        c->r[12] = *W(sp + 8);
        c->r[17] = c->r[19] << 2;
        c->r[10] = *W(c->r[12]);
        ARG(1) = *W(c->r[17] + *W(sp) + 16);
        ARG(2) = sp + 4;
        ARG(0) = *W(c->r[10]);
        c->r[19]++;
        call(c, f_089EEEC4, 0x089ED69Cu);
        c->r[3] = *W(sp + 4);
        if ((int32_t)RESULT >= 0 && c->r[18] >= *W(c->r[3] + 16)) {
            c->r[24] = *W(c->r[3] + 20);
            ARG(0) = c->r[16];
            ARG(2) = c->r[30];
            ARG(3) = c->r[18];
            c->r[8] = 0;
            c->r[9] = c->r[23];
            c->r[10] = c->r[21];
            c->r[11] = c->r[22];
            if (c->r[24] >= c->r[18]) {
                ARG(1) = *W(c->r[17] + *W(sp) + 16);
                c->r[17] = 1;
                call(c, f_089EE6FC, 0x089ED70Cu);
                if ((int32_t)RESULT >= 0) c->r[20] |= 1u << (RESULT & 31);
            }
        }
layer_done:
        ARG(0) = *W(sp);
        ARG(3) = *W(ARG(0));
        if (c->r[19] >= ARG(3)) break;
    }
    ARG(2) = c->r[20];
    f_089ED620(c);
}

SFA_FUNC(089ED598, program_note_play) { program_note(c, 0); }
SFA_FUNC(089ED6DC, program_note_layer_done) { program_note(c, 1); }



void f_089F1670(Cpu *c); void f_089F2E40(Cpu *c);

/* (list, count, priority): of the voices in the list whose priority (+88) is not above the one
   given, the one that began first (+4): its number, or -1 when there is none. They are gathered
   at the bottom of a 0x80 frame, which the end closes. */
SFA_FUNC(089F2DB4, voice_oldest_in_list) {
    gaddr list = ARG(0);
    uint32_t count = ARG(1), priority = ARG(2);
    c->r[29] -= 0x80;
    gaddr sp = c->r[29];
    uint32_t kept = 0, oldest = 0xFFFFFFFFu;
    c->r[12] = 0; c->r[11] = 0xFFFFFFFFu; c->r[8] = 0;
    RETURN(0xFFFFFFFFu);
    if (count != 0) {
        for (uint32_t i = 0; i < count; i++) {
            gaddr v = *W(list + 4 * i);
            ARG(3) = v;
            if (priority < *W(v + 88)) continue;
            *W(sp + 4 * kept) = v;
            kept++;
            if (*W(v + 4) < oldest) oldest = *W(v + 4);
        }
        c->r[12] = kept; c->r[11] = oldest;
        for (uint32_t i = 0; i < kept; i++) {
            gaddr v = *W(sp + 4 * i);
            ARG(1) = v;
            if (*W(v + 4) == oldest) { RETURN(*B(v)); break; }
        }
    }
    f_089F2E40(c);
}

/* The lists a voice is looked for in when none is free, in the order they are tried: how many
   each holds, and where it is. */
static const struct { uint32_t count, list, back; } TRIED[8] = {
    { 0x08E74520u, 0x08E754B4u, 0x089F17F8u }, { 0x08E7451Cu, 0x08E75434u, 0x089F17D4u },
    { 0x08E74528u, 0x08E755B4u, 0x089F17B0u }, { 0x08E74518u, 0x08E753B4u, 0x089F178Cu },
    { 0x08E7452Cu, 0x08E75634u, 0x089F1768u }, { 0x08E74530u, 0x08E756B4u, 0x089F1744u },
    { 0x08E74514u, 0x08E75334u, 0x089F1720u }, { 0x08E74524u, 0x08E75534u, 0x089F16F8u },
};

/* The lists from the one numbered `from` on are tried for a voice whose priority is not above
   the one in s1: the first found is returned, or 0x80540010. The end closes the 0x10 frame. */
static void voice_take_from(Cpu *c, int from) {
    for (int i = from; i < 8; i++) {
        ARG(1) = *W(TRIED[i].count);
        if (ARG(1) == 0) continue;
        ARG(0) = TRIED[i].list;
        ARG(2) = c->r[17];
        c->r[31] = TRIED[i].back; f_089F2DB4(c);
        ARG(1) = RESULT;
        if (RESULT != 0xFFFFFFFFu) { f_089F1670(c); return; }
    }
    RETURN(0x80540000u);
    ARG(1) = 0x80540010u;
    f_089F1670(c);
}

/* (priority): a voice for a new note: 0x80450001 before the voices are ready; the first free
   one (the list at 0x08E752B4, its count at 0x08E74510) when there is one; else one taken from
   a voice that is sounding. A 0x10 frame keeping s0, s1. */
SFA_FUNC(089F1628, voice_find) {
    ARG(2) = *W(VOICES_READY);
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    *W(sp) = c->r[16];
    c->r[16] = 0xFFFFFFFFu;
    *W(sp + 4) = c->r[17];
    ARG(1) = 0x80450001u;
    c->r[17] = ARG(0);
    *W(sp + 8) = c->r[31];
    if (ARG(2) == 0xFFFFFFFFu) { f_089F1670(c); return; }
    ARG(0) = *W(0x08E74510u);
    if (ARG(0) != 0) {
        ARG(2) = *W(0x08E752B4u);
        ARG(1) = *B(ARG(2));
        f_089F1670(c);
        return;
    }
    voice_take_from(c, 0);
}

SFA_FUNC(089F1694, voice_find_from_1) { voice_take_from(c, 1); }
SFA_FUNC(089F16A0, voice_find_from_2) { voice_take_from(c, 2); }
SFA_FUNC(089F16AC, voice_find_from_3) { voice_take_from(c, 3); }
SFA_FUNC(089F16B8, voice_find_from_4) { voice_take_from(c, 4); }
SFA_FUNC(089F16C4, voice_find_from_5) { voice_take_from(c, 5); }
SFA_FUNC(089F16D0, voice_find_from_6) { voice_take_from(c, 6); }
SFA_FUNC(089F16DC, voice_find_from_7) { voice_take_from(c, 7); }

/* The voices sounding for a group, in two parts the original enters separately. (group, -): a
   mask of the voices in states 2, 3, 6, 7, 8 or 9 whose group (+84) is the one given (1 to
   127); 0 before the voices are ready. `from` 1 enters at the loop's end (0x089F221C), the
   registers holding the rest. */
static void group_voices(Cpu *c, int from) {
    if (from == 0) {
        uint32_t group = ARG(0);
        ARG(3) = *W(VOICES_READY);
        c->r[10] = 0;
        ARG(1) = 0;
        if (ARG(3) == 0xFFFFFFFFu || group == 0 || group >= 0x80) { RETURN(0); return; }
        RETURN(*W(VOICE_COUNT));
        c->r[8] = 0;
        if (RESULT == 0) { ARG(1) = 0; RETURN(0); return; }
        ARG(2) = VOICES;
        c->r[9] = RESULT;
        c->r[11] = 7; c->r[12] = 8; c->r[14] = 9; c->r[13] = 1;
    } else {
        goto next;
    }
    for (;;) {
        int32_t state = S8(ARG(2) + 1);
        ARG(1) = (uint32_t)state;
        c->r[8]++;
        ARG(3) = c->r[8] < c->r[9];
        if (state == 6 || state == 2 || state == 3 || state == 7 || state == 8 || state == 9) {
            c->r[3] = *W(ARG(2) + 84);
            if (c->r[3] == ARG(0)) c->r[10] |= 1u << (*B(ARG(2)) & 31);
        }
next:
        if (ARG(3) == 0) break;
        ARG(2) += 0x68;
    }
    ARG(1) = c->r[10];
    RETURN(c->r[10]);
}

SFA_FUNC(089F2188, group_voices_mask) { group_voices(c, 0); }
SFA_FUNC(089F221C, group_voices_next) { group_voices(c, 1); }



void f_089F1898(Cpu *c); void f_089F2928(Cpu *c); void f_089F1910(Cpu *c); void f_089F1974(Cpu *c);

/* The lists the voices are kept in by state: how many each holds, and where it is. */
#define LIST_FREE   0x08E74510u, 0x08E752B4u
#define LIST_NEW    0x08E74514u, 0x08E75334u
#define LIST_3      0x08E74518u, 0x08E753B4u
#define LIST_4      0x08E7451Cu, 0x08E75434u
#define LIST_5      0x08E74520u, 0x08E754B4u
#define LIST_AGAIN  0x08E74524u, 0x08E75534u
#define LIST_7      0x08E74528u, 0x08E755B4u
#define LIST_8      0x08E7452Cu, 0x08E75634u
#define LIST_9      0x08E74530u, 0x08E756B4u

/* (voice, settings): the voice takes the note's settings (0x58 bytes, to its +16). A free voice,
   or one that has ended (states 5 and 9), goes to the list of new notes in state 2; one still
   sounding (3, 4, 7, 8) to the list of notes begun again in state 6; one already waiting in
   either (2, 6) only has its settings replaced. 0x80450001 before the voices are ready,
   0x80540011 for a voice that is not there, 0x80540012 for one in state 0, else 0. A 0x10
   frame keeping s0, which the ends close after the last two words are copied. */
SFA_FUNC(089F1808, voice_note_set) {
    uint32_t voice = ARG(0);
    ARG(3) = *W(VOICES_READY);
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    c->r[8] = voice;
    *W(sp) = c->r[16];
    ARG(2) = 0x80450001u;
    gaddr from = ARG(1);
    c->r[16] = from;
    *W(sp + 4) = c->r[31];
    if (ARG(3) == 0xFFFFFFFFu) { f_089F1898(c); return; }
    ARG(2) = 0x80540011u;
    if (voice >= *W(VOICE_COUNT)) { f_089F1898(c); return; }
    int64_t m = (int64_t)(int32_t)voice * 0x68;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    uint32_t state = (uint32_t)S8(c->lo + VOICES + 1);
    RETURN(state);
    ARG(2) = 0;
    if (state >= 10) { f_089F1898(c); return; }
    static const struct { uint32_t from_n, from_list, to_n, to_list, back; uint8_t state; } MOVES[10] = {
        { 0 },
        { LIST_FREE, LIST_NEW, 0x089F18D0u, 2 },
        { 0 },
        { LIST_3, LIST_AGAIN, 0x089F19B0u, 6 },
        { LIST_4, LIST_AGAIN, 0x089F1A1Cu, 6 },
        { LIST_5, LIST_NEW, 0x089F1A88u, 2 },
        { 0 },
        { LIST_7, LIST_AGAIN, 0x089F1B48u, 6 },
        { LIST_8, LIST_AGAIN, 0x089F1BB4u, 6 },
        { LIST_9, LIST_NEW, 0x089F1C20u, 2 },
    };
    if (state == 0) { ARG(2) = 0x80540012u; f_089F1898(c); return; }
    gaddr to;
    if (state == 2 || state == 6) {
        to = c->lo + VOICES + 0x10;
    } else {
        ARG(0) = MOVES[state].from_n; ARG(1) = MOVES[state].from_list;
        ARG(2) = MOVES[state].to_n; ARG(3) = MOVES[state].to_list;
        call(c, f_089F2928, MOVES[state].back);
        *B(RESULT + 1) = MOVES[state].state;
        to = RESULT + 0x10;
    }
    for (uint32_t i = 0; i < 0x50; i += 4) *W(to + i) = *W(from + i);
    ARG(2) = from + 0x50;
    if (state == 2 || state == 6) {
        c->r[8] = to + 0x50;
        f_089F1974(c);
    } else {
        ARG(3) = to + 0x50;
        c->r[16] = *W(from + 0x4C);
        f_089F1910(c);
    }
}

/* ---- more ends of the engine's routines, and its tables ---- */

#define CHANNEL_TABLE  0x08E74104u   /* 16 bytes by channel */

void f_089F0248(Cpu *c); void f_089F1CE0(Cpu *c); void f_089F1F48(Cpu *c);

/* Returns r6 from a 0x40 frame that kept s0..s7 and fp at +16. */
SFA_FUNC(089ED620, tail_ed620) {
    gaddr sp = c->r[29];
    c->r[31] = *W(sp + 52);
    c->r[30] = *W(sp + 48);
    for (int i = 7; i >= 0; i--) c->r[16 + i] = *W(sp + 16 + 4 * (uint32_t)i);
    RETURN(ARG(2));
    c->r[29] += 0x40;
}

/* Returns r4 from a 0x30 frame that kept s0..s4 at +16. */
SFA_FUNC(089ED778, tail_ed778) {
    gaddr sp = c->r[29];
    c->r[31] = *W(sp + 36);
    for (int i = 4; i >= 0; i--) c->r[16 + i] = *W(sp + 16 + 4 * (uint32_t)i);
    RETURN(ARG(0));
    c->r[29] += 0x30;
}

/* Returns r6 from a 0x20 frame that kept s0..s5. */
SFA_FUNC(089ED860, tail_ed860) {
    gaddr sp = c->r[29];
    c->r[31] = *W(sp + 24);
    for (int i = 5; i >= 0; i--) c->r[16 + i] = *W(sp + 4 * (uint32_t)i);
    RETURN(ARG(2));
    c->r[29] += 0x20;
}

/* Returns 0 from a 0x30 frame that kept s0..s7 and fp. */
SFA_FUNC(089EF3F4, tail_ef3f4) {
    gaddr sp = c->r[29];
    c->r[30] = *W(sp + 32);
    for (int i = 7; i >= 0; i--) c->r[16 + i] = *W(sp + 4 * (uint32_t)i);
    RETURN(0);
    c->r[29] += 0x30;
}

/* Returns 0 from a 0x20 frame that kept s0..s6. */
SFA_FUNC(089F0930, tail_f0930) {
    gaddr sp = c->r[29];
    for (int i = 6; i >= 0; i--) c->r[16 + i] = *W(sp + 4 * (uint32_t)i);
    RETURN(0);
    c->r[29] += 0x20;
}

/* The end of a routine: s1 goes to +8 of the record in s0, then the frame's end. */
SFA_FUNC(089F0244, tail_f0244) {
    *B(c->r[16] + 8) = (uint8_t)c->r[17];
    f_089F0248(c);
}

/* The end of a 0x20 frame with its return address at +28. */
SFA_FUNC(089F092C, tail_f092c) {
    c->r[31] = *W(c->r[29] + 28);
    f_089F0930(c);
}

/* The end of a routine: two words copied from the place in r6 to the one in r7, and 0 returned. */
SFA_FUNC(089F1910, tail_copy_two_words) {
    RETURN(*W(ARG(2)));
    c->r[3] = *W(ARG(2) + 4);
    *W(ARG(3)) = RESULT;
    *W(ARG(3) + 4) = c->r[3];
    ARG(2) = 0;
    f_089F1898(c);
}

/* The end of a routine: r2 goes to +1 of the place in r3, and 0 is returned. */
SFA_FUNC(089F1D3C, tail_f1d3c) {
    *B(c->r[3] + 1) = (uint8_t)RESULT;
    f_089F1CE0(c);
}

/* The end of a routine that returns 0. */
SFA_FUNC(089F1F44, tail_f1f44) {
    ARG(2) = 0;
    f_089F1F48(c);
}

/* (i, a, b, d, e): channel i's four words. */
SFA_FUNC(089EDB58, table_4104_set) {
    gaddr e = CHANNEL_TABLE + (ARG(0) << 4);
    *W(e + 12) = c->r[8];
    *W(e) = ARG(1);
    *W(e + 4) = ARG(2);
    *W(e + 8) = ARG(3);
}

/* ---- a sequence started, a bank's entries, and more ends of the engine's routines ---- */

void f_089EF4E4(Cpu *c); void f_089EF040(Cpu *c); void f_089EF0C4(Cpu *c); void f_089EEF3C(Cpu *c);
void f_089EF148(Cpu *c); void f_089ECF90(Cpu *c); void f_089EDA3C(Cpu *c); void f_089EDA4C(Cpu *c);
void f_089F2928(Cpu *c); void f_089F2E78(Cpu *c); void f_089F2F0C(Cpu *c); void f_089EECF8(Cpu *c);

/* (i and five words): a sequence started (0x089EF4E4), or 0x80450001 before the engine is ready. */
SFA_FUNC(089EE24C, sequence_start_checked) {
    if (*W(SEQ_READY) == 0xFFFFFFFFu) { RETURN(0x80450001u); return; }
    f_089EF4E4(c);
}

/* (bank, i, out): the i-th entry (16 bytes each from +32 of the bank's chunk that 0x089EF040 finds,
   numbered from the chunk's +16 to its +20) goes to out. Gives 0, or -1 when it is not there or its
   first word is -1. The chunk comes back through the frame, so it stays. */
SFA_FUNC(089EEE44, bank_entry_16) {
    uint32_t i = ARG(1);
    gaddr out = ARG(2);
    frame_alloc(c, 0x20);
    gaddr found = frame_at(c, 0);
    ARG(1) = found; f_089EF040(c);
    uint32_t answer = 0xFFFFFFFFu;
    if ((int32_t)RESULT >= 0) {
        gaddr chunk = *W(found);
        uint32_t first = *W(chunk + 16);
        if (i >= first && i <= *W(chunk + 20)) {
            gaddr e = chunk + ((i - first) << 4) + 0x20;
            *W(out) = e;
            if (*W(e) != 0xFFFFFFFFu) answer = 0;
        }
    }
    frame_free(c, 0x20);
    RETURN(answer);
}

/* (bank, i): 0 when the i-th word (i below 0x80) from +32 of the bank's chunk that 0x089EF148 finds is
   not -1; -1 otherwise. The chunk comes back through the frame, so it stays. */
SFA_FUNC(089EEFE0, bank_word_there) {
    uint32_t i = ARG(1);
    frame_alloc(c, 0x20);
    gaddr found = frame_at(c, 0);
    *W(found) = 0;
    uint32_t answer = 0xFFFFFFFFu;
    if (i < 0x80) {
        ARG(1) = found; f_089EF148(c);
        if ((int32_t)RESULT >= 0 && *W((i << 2) + *W(found) + 32) != 0xFFFFFFFFu) answer = 0;
    }
    frame_free(c, 0x20);
    RETURN(answer);
}

/* (bank, i, out): the same for the chunk at the bank's +20 (0x089EF0C4) with entries of 96 bytes: -1
   when its first word and its +12 are both -1. The routine's end (0x089EEF3C) closes the frame. */
SFA_FUNC(089EEEC4, bank_entry_96) {
    uint32_t i = ARG(1);
    gaddr out = ARG(2);
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 16) = c->r[16];
    c->r[16] = i;
    ARG(1) = sp;
    *W(sp + 20) = c->r[17]; *W(sp + 24) = c->r[31];
    c->r[17] = out;
    f_089EF0C4(c);
    ARG(2) = 0xFFFFFFFFu;
    if ((int32_t)RESULT >= 0) {
        gaddr chunk = *W(sp);
        uint32_t first = *W(chunk + 16);
        if (!(i < first)) {
            ARG(3) = *W(chunk + 20);
            RETURN(chunk + (i - first) * 96);
            ARG(0) = RESULT + 0x20;
            if (!(ARG(3) < i)) {
                c->r[3] = *W(RESULT + 32);
                c->r[10] = 0xFFFFFFFFu;
                *W(out) = ARG(0);
                if (c->r[3] != 0xFFFFFFFFu) ARG(2) = 0;
                else {
                    c->r[11] = *W(ARG(0) + 12);
                    if (c->r[11] != c->r[3]) ARG(2) = 0;
                }
            }
        }
    }
    c->r[31] = *W(sp + 24);
    f_089EEF3C(c);
}

/* The end of a routine: with bit 4 of r3 set the reverb's volumes take the record's +16 and +20 (s0);
   a failure is the answer, and otherwise the record's first word says whether the switches follow. */
SFA_FUNC(089EDA30, tail_reverb_volumes) {
    ARG(3) = c->r[3] & 4;
    if (ARG(3) != 0) {
        ARG(1) = *W(c->r[16] + 20);
        ARG(0) = *W(c->r[16] + 16);
        f_089ECF90(c);
        ARG(1) = RESULT;
        if (RESULT != 0) { f_089EDA4C(c); return; }
        c->r[3] = *W(c->r[16]);
    }
    f_089EDA3C(c);
}

/* The end of a routine: the record with the key in r8 moved from the list counted at r4 to the one at
   0x08E75434 (its count at 0x08E7451C); it gets 4 at its +1 and 0 is returned. */
SFA_FUNC(089F1D20, tail_list_move_a) {
    set_reg(c, R_T3, 0x08E70000u); set_reg(c, R_T2, 0x08E70000u);
    ARG(2) = 0x08E7451Cu; ARG(3) = 0x08E75434u;
    f_089F2928(c);
    set_reg(c, R_V1, RESULT);
    RETURN(4);
    f_089F1D3C(c);
}

/* The end of a routine: the same to the list at 0x08E75234 (its count at 0x08E7450C), the record
   getting 0 at its +1; 0 returned from a 0x10 frame that kept s0. */
SFA_FUNC(089F2064, tail_list_move_b) {
    c->r[9] = 0x08E70000u; c->r[16] = 0x08E70000u;
    ARG(2) = 0x08E7450Cu; ARG(3) = 0x08E75234u;
    f_089F2928(c);
    *B(RESULT + 1) = 0;
    ARG(2) = 0;
    c->r[31] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    RETURN(0);
    c->r[29] += 0x10;
}

/* The end of a routine that splits a volume (r4) between left (the place in r8) and right (r9) by a
   pan: r6 + r7 - 0x40, kept between 0 and 0x7F. 0 is all left; below 64 the right gets the pan's
   share in 64ths; 64 is both in full; above it the left gets what is left of 0x7F. Both are then
   scaled. */
SFA_FUNC(089F2E50, tail_volume_pan) {
    uint32_t volume = ARG(0);
    RETURN(ARG(2) + ARG(3));
    int32_t pan = (int32_t)(RESULT - 0x40);
    c->r[10] = 0;
    if (pan < 0) pan = 0;
    c->r[3] = (uint32_t)pan;
    ARG(3) = 0x7F;
    if (pan > 0x7F) pan = 0x7F;
    ARG(2) = (uint32_t)pan;
    RETURN(pan < 64);
    if (pan == 0) {
        *W(c->r[8]) = volume;
        *W(c->r[9]) = 0;
        f_089F2E78(c);
    } else if (pan < 64) {
        int64_t m = (int64_t)(int32_t)volume * pan;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        *W(c->r[8]) = volume;
        ARG(2) = c->lo;
        c->r[3] = c->lo >> 6;
        *W(c->r[9]) = c->r[3];
        f_089F2E78(c);
    } else {
        c->r[3] = pan < 65;
        ARG(2) = 0x7F - (uint32_t)pan;
        if (pan < 65) *W(c->r[8]) = volume;
        else {
            int64_t m = (int64_t)(int32_t)volume * (int32_t)ARG(2);
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            c->r[12] = c->lo;
            c->r[11] = c->lo >> 6;
            *W(c->r[8]) = c->r[11];
        }
        f_089F2F0C(c);
    }
}

/* The end of a routine that fills a record (s1) from a pair of words (s3) and what it kept in s2, s6,
   s7 and r8, and returns 0 from a 0x30 frame that kept s0..s7. */
SFA_FUNC(089EEA60, tail_record_fill) {
    gaddr rec = c->r[17], pair = c->r[19];
    gaddr sp = c->r[29];
    *W(rec + 32) = c->r[8];
    c->r[12] = 0;
    c->r[25] = *W(pair);
    *W(rec + 80) = c->r[25];
    c->r[24] = *W(pair + 4);
    *W(rec + 8) = c->r[22];
    *W(rec + 84) = c->r[24];
    *W(rec) = c->r[23];
    *W(rec + 4) = c->r[18];
    c->r[31] = *W(sp + 32);
    for (int i = 7; i >= 0; i--) c->r[16 + i] = *W(sp + 4 * (uint32_t)i);
    RETURN(0);
    c->r[29] += 0x30;
}

/* The end of a routine that scales a volume: the two table entries (16 bits each, at 0x08AD80D4 by r6
   and 0x08AD80EC by r7) multiplied and the high half kept; with r8 negative it is rounded (1 << r10)
   and shifted down by r11. */
SFA_FUNC(089EECB8, tail_volume_scale) {
    c->r[3] = 0x08AE0000u; c->r[14] = 0x08AE0000u;
    c->r[15] = ARG(2) << 1;
    c->r[9] = ARG(3) << 1;
    c->r[24] = 1;
    ARG(0) = 0x08AD80D4u; ARG(1) = 0x08AD80ECu;
    RETURN(c->r[9] + 0x08AD80ECu);
    ARG(2) = 1u << (c->r[10] & 31);
    c->r[10] = c->r[15] + 0x08AD80D4u;
    c->r[25] = *H(RESULT);
    c->r[12] = *H(c->r[10]);
    int64_t m = (int64_t)(int32_t)c->r[12] * (int32_t)c->r[25];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    ARG(3) = c->lo;
    RETURN((uint32_t)((int32_t)ARG(3) >> 16));
    if ((int32_t)c->r[8] < 0) {
        c->r[8] = RESULT + ARG(2);
        RETURN(c->r[8] >> (c->r[11] & 31));
    }
    f_089EECF8(c);
}

/* The end of a routine that takes an entry out of one list of words and adds it to another: the words
   past the place r3 of the first (r5, r11 of them) move down one, its count (r4) drops, and r12 goes
   to the end of the second (r7, its count at r6). Returns r12. */
SFA_FUNC(089F295C, tail_list_move) {
    c->r[9] = c->r[11] - 1;
    c->r[8] = c->r[3];
    if (c->r[3] != c->r[9]) {
        c->r[3] = c->r[3] < c->r[9];
        c->r[13] = c->r[8] << 2;
        if (c->r[3] != 0) {
            ARG(1) = c->r[13] + ARG(1);
            do {
                c->r[15] = *W(ARG(1) + 4);
                c->r[8] = c->r[8] + 1;
                c->r[14] = c->r[8] < c->r[9];
                *W(ARG(1)) = c->r[15];
                ARG(1) += 4;
            } while (c->r[14] != 0);
        }
    }
    c->r[24] = c->r[11] - 1;
    *W(ARG(0)) = c->r[24];
    RETURN(c->r[12]);
    c->r[8] = *W(ARG(2));
    c->r[9] = c->r[8] << 2;
    ARG(1) = c->r[9] + ARG(3);
    ARG(3) = c->r[8] + 1;
    *W(ARG(2)) = ARG(3);
    *W(ARG(1)) = c->r[12];
}

/* One word scaled by r5 over 127, the way the original divides (a multiplication by 0x02040811 and
   two shifts). */
static uint32_t over_127(Cpu *c, uint32_t v, uint32_t *product, uint32_t *high) {
    int64_t m = (int64_t)(int32_t)v * (int32_t)ARG(1);
    *product = (uint32_t)m;
    uint64_t u = (uint64_t)*product * 0x02040811u;
    c->lo = (uint32_t)u; c->hi = (uint32_t)(u >> 32);
    *high = c->hi;
    return (*high + ((*product - *high) >> 1)) >> 6;
}

/* The end of a routine that scales two volumes: the words at the places r8 and r9 each multiplied by
   r5 and divided by 127. */
SFA_FUNC(089F2E78, tail_two_over_127) {
    gaddr first = c->r[8], second = c->r[9];
    uint32_t product, high;
    c->r[13] = *W(first);
    RETURN(0x02040000u);
    c->r[24] = 0x02040811u;
    ARG(3) = over_127(c, c->r[13], &product, &high);
    c->r[12] = product; ARG(2) = high;
    c->r[11] = product - high;
    c->r[3] = c->r[11] >> 1;
    c->r[10] = high + c->r[3];
    *W(first) = ARG(3);
    c->r[25] = *W(second);
    uint32_t scaled = over_127(c, c->r[25], &product, &high);
    c->r[15] = product; c->r[13] = high;
    c->r[14] = product - high;
    ARG(0) = c->r[14] >> 1;
    c->r[8] = high + ARG(0);
    ARG(1) = scaled;
    *W(second) = scaled;
}

/* ---- a bank's chunks, the voices' bit loops (entered part-way), and more ends ---- */

void f_089F035C(Cpu *c); void f_089ECF44(Cpu *c); void f_089F295C(Cpu *c);
void f_089EF08C(Cpu *c); void f_089EF110(Cpu *c); void f_089EF194(Cpu *c);

static uint32_t word_at(gaddr a) {
    return (uint32_t)*B(a) | ((uint32_t)*B(a + 1) << 8) | ((uint32_t)*B(a + 2) << 16) | ((uint32_t)*B(a + 3) << 24);
}

/* The end of a routine: with bit 8 of r3 set the reverb's switches take the record's +24 and
   +28 (s0), and the answer is theirs when they fail; 0 otherwise. */
SFA_FUNC(089EDA3C, tail_reverb_switches) {
    c->r[8] = c->r[3] & 8;
    if (c->r[8] != 0) {
        ARG(1) = *W(c->r[16] + 28);
        ARG(0) = *W(c->r[16] + 24);
        f_089ECF44(c);
        ARG(1) = RESULT;
        if (RESULT == 0) ARG(1) = 0;
    } else ARG(1) = 0;
    f_089EDA4C(c);
}

/* The end of a routine that reports a voice: thirteen fields of the voice in r7 go to the report
   in s0, and 0 is returned from a 0x20 frame that kept s0, s1 at +16. */
SFA_FUNC(089EEB70, tail_voice_report) {
    gaddr v = ARG(3), out = c->r[16];
    gaddr sp = c->r[29];
    c->r[17] = *W(v + 32);
    ARG(0) = 0;
    *W(out + 24) = c->r[17];
    c->r[15] = *B(v + 36); *B(out + 28) = (uint8_t)c->r[15];
    c->r[14] = *W(v + 40); *W(out + 32) = c->r[14];
    c->r[13] = *B(v + 44); *B(out + 36) = (uint8_t)c->r[13];
    c->r[12] = *W(v + 80); *W(out + 40) = c->r[12];
    c->r[11] = *W(v + 84); *W(out + 44) = c->r[11];
    c->r[10] = *B(v + 56); *B(out + 48) = (uint8_t)c->r[10];
    ARG(2) = *B(v + 48); *B(out + 49) = (uint8_t)ARG(2);
    ARG(1) = *B(v + 52); *B(out + 50) = (uint8_t)ARG(1);
    c->r[9] = *W(v + 8); *W(out + 56) = c->r[9];
    c->r[8] = *W(v + 4); *W(out + 60) = c->r[8];
    c->r[3] = *B(v + 64); *B(out + 51) = (uint8_t)c->r[3];
    RETURN(*B(v + 68)); *B(out + 52) = (uint8_t)RESULT;
    c->r[31] = *W(sp + 24);
    c->r[17] = *W(sp + 20);
    c->r[16] = *W(sp + 16);
    RETURN(0);
    c->r[29] += 0x20;
}

/* (bank, out): one chunk of a sound bank. The bank must start with the tag at 0x08A028C4; the
   chunk's place is the bank plus the word at `off`, unless that is -1, and goes to out. r7 is 0
   when the chunk starts with the tag at `tag`, else -1; the frame's end (`tail`) returns it. */
static void bank_chunk(Cpu *c, gaddr tag, uint32_t off, void (*tail)(Cpu *)) {
    gaddr bank = ARG(0), out = ARG(1);
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    c->r[9] = tag;
    c->r[3] = word_at(tag);
    *W(sp) = c->r[3];
    ARG(3) = 0xFFFFFFFFu;
    if (bank != 0) {
        c->r[9] = 0x08A028C4u;
        c->r[3] = word_at(0x08A028C4u);
        *W(sp + 16) = c->r[3];
        RETURN(*W(bank));
        ARG(2) = *W(sp + 16);
        if (RESULT == ARG(2)) {
            ARG(2) = 0xFFFFFFFFu;
            if (out != 0) {
                c->r[8] = *W(bank + off);
                ARG(0) = bank + c->r[8];
                if (c->r[8] != 0xFFFFFFFFu) {
                    *W(out) = ARG(0);
                    c->r[10] = *W(ARG(0));
                    ARG(1) = *W(sp);
                    ARG(0) = c->r[10] ^ ARG(1);
                    if (ARG(0) == 0) ARG(3) = 0;
                }
            }
        }
    }
    tail(c);
}

/* (bank, out): the bank's chunk at +24, with the tag at 0x08A028C0. */
SFA_FUNC(089EF040, bank_chunk_24) {
    bank_chunk(c, 0x08A028C0u, 24, f_089EF08C);
}

/* (bank, out): the bank's chunk at +20, with the tag at 0x08A028C8. */
SFA_FUNC(089EF0C4, bank_chunk_20) {
    bank_chunk(c, 0x08A028C8u, 20, f_089EF110);
}

/* (bank, out): the bank's chunk at +16, with the tag at 0x08A028CC. */
SFA_FUNC(089EF148, bank_chunk_16) {
    bank_chunk(c, 0x08A028CCu, 16, f_089EF194);
}

/* The end of a routine: r2 goes to +28 of the track in s0, then the event's end. */
SFA_FUNC(089F0358, tail_f0358) {
    *W(c->r[16] + 28) = RESULT;
    f_089F035C(c);
}

/* Whether a voice's state (its +1) is one the loops below take: 2, 3 or 6, or one of the three
   (four) the caller keeps in registers. */
static int state_taken(uint32_t state, uint32_t a, uint32_t b, uint32_t d) {
    return state - 2 < 2 || state == 6 || state == a || state == b || state == d;
}

/* The rest of a loop over the voices (0x68 bytes each, r7 the one before the next, r8 of r10
   done, r9 saying whether to go on): the bits (r15 shifted by the voice's number) of those in a
   taken state whose +92 and +93 are the two bytes at r4 and whose +16 is r5 are gathered in r11
   and returned. */
SFA_FUNC(089F22D4, voices_bits_by_pair) {
    for (;;) {
        int more = c->r[9] != 0;
        ARG(3) += 0x68;
        if (!more) break;
        gaddr v = ARG(3);
        ARG(2) = (uint32_t)(int32_t)S8(v + 1);
        c->r[8] = c->r[8] + 1;
        RETURN(ARG(2) - 2);
        c->r[24] = ARG(2) ^ 6;
        c->r[25] = RESULT < 2;
        RETURN(c->r[24] < 1);
        c->r[24] = c->r[25] | RESULT;
        c->r[9] = c->r[8] < c->r[10];
        if (!state_taken(ARG(2), c->r[12], c->r[13], c->r[14])) continue;
        c->r[25] = *B(v + 92);
        ARG(2) = *B(ARG(0));
        if (c->r[25] != ARG(2)) continue;
        RETURN(*B(v + 93));
        c->r[24] = *B(ARG(0) + 1);
        if (RESULT != c->r[24]) continue;
        c->r[3] = *W(v + 16);
        if (c->r[3] != ARG(1)) continue;
        c->r[25] = *B(v);
        ARG(2) = c->r[15] << (c->r[25] & 31);
        c->r[11] |= ARG(2);
    }
    ARG(2) = c->r[11];
    RETURN(c->r[11]);
}

/* The same over voices at r6 (r8 of r9 done, r7 saying whether to go on): the bits (r13 shifted)
   of those in a taken state whose +16 is r4 are gathered in r10 and returned. */
SFA_FUNC(089F23A4, voices_bits_by_owner) {
    for (;;) {
        int more = ARG(3) != 0;
        ARG(2) += 0x68;
        if (!more) break;
        gaddr v = ARG(2);
        ARG(1) = (uint32_t)(int32_t)S8(v + 1);
        c->r[8] = c->r[8] + 1;
        c->r[15] = ARG(1) ^ 6;
        RETURN(ARG(1) - 2);
        c->r[24] = RESULT < 2;
        c->r[25] = c->r[15] < 1;
        c->r[15] = c->r[24] | c->r[25];
        ARG(3) = c->r[8] < c->r[9];
        if (!state_taken(ARG(1), c->r[11], c->r[12], c->r[14])) continue;
        c->r[3] = *W(v + 16);
        if (c->r[3] != ARG(0)) continue;
        c->r[24] = *B(v);
        ARG(1) = c->r[13] << (c->r[24] & 31);
        c->r[10] |= ARG(1);
    }
    ARG(1) = c->r[10];
    RETURN(c->r[10]);
}

/* The same over voices at r7 (r9 of r10 done, r8 saying whether to go on): those whose +92 is r4
   and +16 is r5, gathered in r11 with r15 shifted. */
SFA_FUNC(089F2460, voices_bits_by_byte) {
    for (;;) {
        int more = c->r[8] != 0;
        ARG(3) += 0x68;
        if (!more) break;
        gaddr v = ARG(3);
        ARG(2) = (uint32_t)(int32_t)S8(v + 1);
        c->r[9] = c->r[9] + 1;
        RETURN(ARG(2) - 2);
        c->r[24] = ARG(2) ^ 6;
        c->r[25] = RESULT < 2;
        RETURN(c->r[24] < 1);
        c->r[24] = c->r[25] | RESULT;
        c->r[8] = c->r[9] < c->r[10];
        if (!state_taken(ARG(2), c->r[12], c->r[13], c->r[14])) continue;
        c->r[3] = *B(v + 92);
        if (c->r[3] != ARG(0)) continue;
        ARG(2) = *W(v + 16);
        if (ARG(2) != ARG(1)) continue;
        c->r[24] = *B(v);
        c->r[25] = c->r[15] << (c->r[24] & 31);
        c->r[11] |= c->r[25];
    }
    ARG(2) = c->r[11];
    RETURN(c->r[11]);
}

/* The same with a fourth state of the caller's (r15) taken as well, and r24 shifted. */
SFA_FUNC(089F2534, voices_bits_by_byte_4) {
    for (;;) {
        int more = c->r[8] != 0;
        ARG(3) += 0x68;
        if (!more) break;
        gaddr v = ARG(3);
        ARG(2) = (uint32_t)(int32_t)S8(v + 1);
        c->r[9] = c->r[9] + 1;
        RETURN(ARG(2) - 2);
        c->r[25] = ARG(2) ^ 6;
        c->r[3] = RESULT < 2;
        RETURN(c->r[25] < 1);
        c->r[25] = c->r[3] | RESULT;
        c->r[8] = c->r[9] < c->r[10];
        if (!state_taken(ARG(2), c->r[12], c->r[13], c->r[14]) && ARG(2) != c->r[15]) continue;
        c->r[3] = *B(v + 92);
        if (c->r[3] != ARG(0)) continue;
        ARG(2) = *W(v + 16);
        if (ARG(2) != ARG(1)) continue;
        c->r[3] = *B(v);
        c->r[25] = c->r[24] << (c->r[3] & 31);
        c->r[11] |= c->r[25];
    }
    ARG(2) = c->r[11];
    RETURN(c->r[11]);
}

/* (count place, list, .., .., key): the first of the list's entries (words pointing at records)
   whose record starts with the byte `key` is looked for, and the list's end takes it out (r3 its
   number, r12 the record, 0 when there is none). */
SFA_FUNC(089F2928, list_find_by_byte) {
    c->r[11] = *W(ARG(0));
    c->r[12] = 0;
    c->r[3] = 0;
    if (c->r[11] != 0) {
        c->r[9] = ARG(1);
        c->r[10] = *W(c->r[9]);
        for (;;) {
            c->r[13] = *B(c->r[10]);
            c->r[9] += 4;
            if (c->r[13] == c->r[8]) { c->r[12] = c->r[10]; break; }
            c->r[3] = c->r[3] + 1;
            c->r[10] = c->r[3] < c->r[11];
            if (c->r[10] == 0) break;
            c->r[10] = *W(c->r[9]);
        }
    }
    f_089F295C(c);
}

/* The end of a routine: r4 goes to the place in r9, then both volumes are scaled. */
SFA_FUNC(089F2F0C, tail_f2f0c) {
    *W(c->r[9]) = ARG(0);
    f_089F2E78(c);
}


void f_089EF6E0(Cpu *c);   /* (sequence): stopped */

/* (sequence): stopped, or 0x80450001 before the engine is ready. */
SFA_FUNC(089EE300, sequence_stop_checked) {
    if (*W(SEQ_READY) == 0xFFFFFFFFu) { RETURN(0x80450001u); return; }
    f_089EF6E0(c);
}

#include "../guest_mem.h"
#define GE       0x08E69300u /* the drawing state */

void f_089E6CA4(Cpu *c);
void f_089E6F70(Cpu *c);
void f_089EA600(Cpu *c);
void f_089EAAD4(Cpu *c);
void f_089ECBF8(Cpu *c);
void f_089ECC5C(Cpu *c);
void f_089ECFDC(Cpu *c);
void f_089ED778(Cpu *c);
void f_089ED860(Cpu *c);
void f_089EDA24(Cpu *c);
void f_089EDA4C(Cpu *c);
void f_089EDB58(Cpu *c);
void f_089EEC08(Cpu *c);
void f_089EF2B0(Cpu *c);
void f_089F0104(Cpu *c);
void f_089F0554(Cpu *c);
void f_089F1C68(Cpu *c);
void f_089F1E98(Cpu *c);
void f_089F2ABC(Cpu *c);
void f_089F2E50(Cpu *c);
void hle_sceGeDrawSync(Cpu *c);
void hle_sceGeEdramGetAddr(Cpu *c);
void hle_sceGeListEnQueue(Cpu *c);
void hle_sceGeListSync(Cpu *c);
void hle_sceGeSetCallback(Cpu *c);
void hle_sceGeUnsetCallback(Cpu *c);
void hle_sceKernelCreateEventFlag(Cpu *c);
void hle_sceKernelDeleteEventFlag(Cpu *c);
void f_089E6BB8(Cpu *c); void f_089E7894(Cpu *c); void f_089ED7D4(Cpu *c); void f_089ED8C0(Cpu *c); void f_089ED95C(Cpu *c); void f_089ED9EC(Cpu *c); void f_089EF238(Cpu *c); void f_089F29FC(Cpu *c); void f_089F2CA8(Cpu *c);



/* A voice's pitch when its bend (+100) has changed since it was last set (+12): worked out as at
   a note's start and set, and the bend remembered. */
static void voice_pitch_update(Cpu *c, gaddr v) {
    int32_t b = S8(v + 78) * 127, a = S8(v + 76) * 127;
    int64_t mb = (int64_t)b * (int32_t)c->r[18], ma = (int64_t)a * (int32_t)c->r[18];
    c->lo = (uint32_t)ma; c->hi = (uint32_t)(ma >> 32);
    ARG(0) = *B(v + 77);
    ARG(2) = *B(v + 93);
    ARG(1) = (uint32_t)(int32_t)(int16_t)(((int32_t)(mb >> 32) >> 5) - (b >> 31));
    ARG(3) = (uint32_t)(int32_t)(int16_t)(((int32_t)(ma >> 32) >> 5) - (a >> 31));
    f_089EEC08(c);
    int64_t m = (int64_t)(int32_t)*W(v + 44) * (int32_t)RESULT;
    uint64_t u = (uint64_t)(uint32_t)m * 0xBE37C63Bu;
    c->lo = (uint32_t)u; c->hi = (uint32_t)(u >> 32);
    int32_t pitch = (int32_t)((c->hi >> 15) + *W(v + 100));
    pitch = MIN(pitch, 0x4000);
    ARG(1) = (uint32_t)MAX(pitch, 1);
    ARG(0) = *B(v);
    f_089ECC5C(c);
    *W(v + 12) = *W(v + 100);
}

/* The rest of a loop over the voices (s0 the one before the next; the count in the word at
   s3 + 0x4080): each whose bit is set in s1 is let go, and the bits (s4 shifted) of those that
   answer 0 are gathered in s2; the frame's end returns them. */
SFA_FUNC(089ED7D4, voices_let_go_by_mask) {
    for (;;) {
        c->r[13] = *W(c->r[19] + 16512);
        c->r[16] = c->r[16] + 1;
        c->r[8] = c->r[16] < c->r[13];
        if (c->r[8] == 0) break;
        ARG(3) = c->r[17] >> (c->r[16] & 31);
        ARG(1) = ARG(3) & 1;
        ARG(0) = c->r[16];
        if (ARG(1) == 0) continue;
        f_089F1C68(c);
        c->r[3] = c->r[20] << (c->r[16] & 31);
        if (RESULT == 0) c->r[18] |= c->r[3];
    }
    ARG(0) = c->r[18];
    f_089ED778(c);
}

/* The same with the hold of each voice whose bit is set in s3 set to s1 (the count at
   s4 + 0x4080, the bit from s5). */
SFA_FUNC(089ED8C0, voices_hold_by_mask) {
    for (;;) {
        c->r[11] = *W(c->r[20] + 16512);
        c->r[16] = c->r[16] + 1;
        ARG(1) = c->r[16] < c->r[11];
        c->r[10] = c->r[19] >> (c->r[16] & 31);
        if (ARG(1) == 0) break;
        ARG(2) = c->r[10] & 1;
        ARG(0) = c->r[16];
        ARG(1) = c->r[17];
        if (ARG(2) == 0) continue;
        f_089F1E98(c);
        c->r[3] = c->r[21] << (c->r[16] & 31);
        if (RESULT == 0) c->r[18] |= c->r[3];
    }
    ARG(2) = c->r[18];
    f_089ED860(c);
}

/* The same as the first, with the frame's end its own: a 0x20 frame that kept s0..s4. */
SFA_FUNC(089ED95C, voices_let_go_by_mask_b) {
    for (;;) {
        c->r[9] = *W(c->r[19] + 16512);
        c->r[16] = c->r[16] + 1;
        c->r[8] = c->r[16] < c->r[9];
        ARG(2) = c->r[17] >> (c->r[16] & 31);
        if (c->r[8] == 0) break;
        ARG(1) = ARG(2) & 1;
        ARG(0) = c->r[16];
        if (ARG(1) == 0) continue;
        f_089F1C68(c);
        c->r[3] = c->r[20] << (c->r[16] & 31);
        if (RESULT == 0) c->r[18] |= c->r[3];
    }
    gaddr sp = c->r[29];
    ARG(1) = c->r[18];
    c->r[31] = *W(sp + 20);
    c->r[20] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    RETURN(ARG(1));
    c->r[29] += 0x20;
}

/* (record): the reverb set from a record by the bits of its first word: 1 the kind (+4), then
   the delay and feedback, the volumes and the switches in their own ends. 0x80450001 before the
   sound is started; a failing call is the answer. A 0x10 frame keeping s0. */
SFA_FUNC(089ED9EC, reverb_set) {
    gaddr rec = ARG(0);
    ARG(2) = *W(0x08AD80D0u);
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[16];
    c->r[16] = rec;
    *W(c->r[29] + 4) = c->r[31];
    ARG(1) = 0x80450001u;
    if (ARG(2) == 0xFFFFFFFFu) { f_089EDA4C(c); return; }
    c->r[3] = *W(rec);
    if (c->r[3] & 1) {
        ARG(0) = *W(rec + 4); f_089ECFDC(c);
        ARG(1) = RESULT;
        if (RESULT != 0) { f_089EDA4C(c); return; }
        c->r[3] = *W(rec);
    }
    f_089EDA24(c);
}

/* The end of a routine that starts a note (the track's note in s0, the voice's number in s2). A
   voice without an instrument (+93 at 0xFF) takes the note's own pitch (+48). Otherwise the
   pitch comes from the instrument's fine tunings (+76 and +78, as 127 hundredths) and its key
   (+77) through the pitch routine, is multiplied by the voice's +44 and scaled (a division by
   44100 in the original's way), has the voice's +100 added, and is kept between 1 and 0x4000.
   The note's start follows. */
SFA_FUNC(089F29FC, tail_note_pitch) {
    ARG(2) = 0x68;
    c->r[19] = 0x08E70000u;
    int64_t m = (int64_t)(int32_t)c->r[18] * 0x68;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    gaddr voice = c->lo + VOICES;
    c->r[17] = voice;
    c->r[3] = 0xFF;
    c->r[9] = *B(voice + 93);
    c->r[14] = voice + 0x40;
    if (c->r[9] == 0xFF) {
        ARG(1) = *W(c->r[16] + 48);
        ARG(0) = c->r[18];
        f_089F2ABC(c);
        return;
    }
    int32_t a = S8(voice + 76) * 127, b = S8(voice + 78) * 127;
    int64_t ma = (int64_t)a * 0x51EB851F, mb = (int64_t)b * 0x51EB851F;
    c->lo = (uint32_t)mb; c->hi = (uint32_t)(mb >> 32);
    int32_t fine_a = ((int32_t)(ma >> 32) >> 5) - (a >> 31);
    int32_t fine_b = ((int32_t)(mb >> 32) >> 5) - (b >> 31);
    ARG(0) = *B(voice + 77);
    ARG(2) = c->r[9];
    ARG(3) = (uint32_t)(int32_t)(int16_t)fine_a;
    ARG(1) = (uint32_t)(int32_t)(int16_t)fine_b;
    f_089EEC08(c);
    c->r[15] = *W(voice + 44);
    c->r[13] = 0xBE37C63Bu;
    m = (int64_t)(int32_t)c->r[15] * (int32_t)RESULT;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[11] = *W(voice + 100);
    c->r[9] = 0x4000;
    ARG(0) = *B(c->r[16]);
    RETURN(1);
    c->r[14] = c->lo;
    uint64_t u = (uint64_t)c->r[14] * 0xBE37C63Bu;
    c->lo = (uint32_t)u; c->hi = (uint32_t)(u >> 32);
    c->r[12] = c->hi;
    c->r[10] = c->r[12] >> 15;
    c->r[8] = c->r[10] + c->r[11];
    ARG(3) = (uint32_t)MIN((int32_t)c->r[8], 0x4000);
    ARG(1) = (uint32_t)MAX((int32_t)ARG(3), 1);
    f_089F2ABC(c);
}

/* The rest of a loop over the voices (s0 the voice, s1 its number, r4 the pitch it was last set
   to): each voice in use whose four pan bytes (+96 to +99) differ from the ones last used (+8 to
   +11) has its two pairs of volumes split again and set, and each whose bend has changed has its
   pitch set again. The frame's end is a 0x30 one that kept s0..s3 at +16, with the four volumes
   at its start. */
SFA_FUNC(089F2CA8, voices_update_rest) {
    gaddr sp = c->r[29];
    for (;;) {
        gaddr v = c->r[16];
        if (ARG(0) != *W(v + 100)) voice_pitch_update(c, v);
        for (;;) {
            c->r[17] = c->r[17] + 1;
            int more = c->r[17] < *W(c->r[19] + 17672);
            c->r[16] += 0x68;
            if (!more) {
                c->r[31] = *W(sp + 32);
                c->r[19] = *W(sp + 28);
                c->r[18] = *W(sp + 24);
                c->r[17] = *W(sp + 20);
                c->r[16] = *W(sp + 16);
                c->r[29] += 0x30;
                return;
            }
            if (S8(c->r[16] + 1) != 0) break;
        }
        v = c->r[16];
        if (*B(v + 8) != *B(v + 96) || *B(v + 9) != *B(v + 97) || *B(v + 10) != *B(v + 98)
            || *B(v + 11) != *B(v + 99)) {
            ARG(0) = *W(v + 52); ARG(1) = *B(v + 96); ARG(2) = *B(v + 56); ARG(3) = *B(v + 97);
            c->r[8] = sp; c->r[9] = sp + 4;
            f_089F2E50(c);
            ARG(0) = *W(v + 60); ARG(1) = *B(v + 98); ARG(2) = *B(v + 64); ARG(3) = *B(v + 99);
            c->r[9] = sp + 0xC; c->r[8] = sp + 8;
            f_089F2E50(c);
            ARG(0) = *B(v); ARG(1) = *W(sp); ARG(2) = *W(sp + 4); ARG(3) = *W(sp + 8); c->r[8] = *W(sp + 12);
            f_089ECBF8(c);
            ARG(1) = *W(sp); ARG(2) = *W(sp + 4); ARG(3) = *W(sp + 8); c->r[8] = *W(sp + 12);
            ARG(0) = c->r[17];
            f_089EDB58(c);
            *B(v + 8) = *B(v + 96);
            *B(v + 9) = *B(v + 97);
            *B(v + 10) = *B(v + 98);
            *B(v + 11) = *B(v + 99);
        }
        ARG(0) = *W(v + 12);
    }
}


#include "../guest_mem.h"

void f_089ECAA0(Cpu *c);
void f_089ECBF8(Cpu *c);
void f_089ECC5C(Cpu *c);
void f_089ECE78(Cpu *c);
void f_089ED018(Cpu *c);
void f_089EDA30(Cpu *c);
void f_089EDA4C(Cpu *c);
void f_089EDB58(Cpu *c);
void f_089EDE3C(Cpu *c);
void f_089EEB70(Cpu *c);
void f_089EEE44(Cpu *c);
void f_089EEEC4(Cpu *c);
void f_089EEFE0(Cpu *c);
void f_089EF148(Cpu *c);
void f_089F1F44(Cpu *c);
void f_089F1F48(Cpu *c);
void f_089F249C(Cpu *c);
void f_089F2928(Cpu *c);
void f_089F2E50(Cpu *c);
void f_089FBDEC(Cpu *c);
void f_089EA600(Cpu *c); void f_089EDA24(Cpu *c); void f_089EDE14(Cpu *c); void f_089EEAD0(Cpu *c); void f_089EEF64(Cpu *c); void f_089F1E98(Cpu *c); void f_089F2ABC(Cpu *c); void f_089FBEF8(Cpu *c);





/* The end of a routine: with bit 2 of r3 set the reverb's delay and feedback take the record's +8
   and +12 (s0); a failure is the answer, and otherwise the record's first word says whether the
   volumes follow. */
SFA_FUNC(089EDA24, tail_reverb_params) {
    ARG(1) = c->r[3] & 2;
    if (ARG(1) != 0) {
        ARG(1) = *W(c->r[16] + 12);
        ARG(0) = *W(c->r[16] + 8);
        f_089ED018(c);
        ARG(1) = RESULT;
        if (RESULT != 0) { f_089EDA4C(c); return; }
        c->r[3] = *W(c->r[16]);
    }
    f_089EDA30(c);
}

/* (channel, owner): the voices playing on the channel (below 16), with the state 5 taken as
   well; 0 before the sound is started. A 0x10 frame. */
SFA_FUNC(089EDE14, voices_on_channel) {
    c->r[9] = *W(0x08AD80D0u);
    c->r[29] -= 0x10;
    c->r[8] = 0xFFFFFFFFu;
    *W(c->r[29]) = c->r[31];
    c->r[3] = ARG(0) < 0x10;
    ARG(3) = 0;
    if (c->r[9] != 0xFFFFFFFFu && c->r[3] != 0) {
        f_089F249C(c);
        ARG(3) = RESULT;
    }
    f_089EDE3C(c);
}

/* (n, i, out): the i-th instrument of the n-th sound bank (listed at 0x08E73E80) is reported at
   out. One without a sample (its first word -1) reports 1 and its +12; the others report 0, the
   sample's place in the bank's data (+4 of the bank's record), its size and its +4; the voice's
   fields follow from the instrument. 0x80540005 when the bank has no such entry. A frame keeping
   s0, s1, with the two places found at its start. */
SFA_FUNC(089EEAD0, bank_instrument_report) {
    uint32_t n = ARG(0);
    gaddr out = ARG(2);
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 20) = get_s(c, 1);
    gaddr slot = 0x08E73E80u + (n << 2);
    *W(sp + 16) = get_s(c, 0);
    set_s(c, 1, slot);
    *W(sp + 24) = return_address(c);
    set_s(c, 0, out);
    ARG(2) = sp;
    ARG(0) = *W(*W(slot));
    f_089EEEC4(c);
    int failed = (int32_t)RESULT < 0;
    if (!failed) {
        gaddr inst = *W(sp);
        ARG(3) = inst;
        uint32_t sample = *W(inst);
        set_reg(c, R_T1, sample);
        if (sample == 0xFFFFFFFFu) {
            *W(out) = 1;
            *B(out + 12) = *B(inst + 12);
            f_089EEB70(c);
            return;
        }
        ARG(1) = sample; ARG(2) = sp + 4;
        ARG(0) = *W(*W(slot));
        f_089EEE44(c);
        failed = (int32_t)RESULT < 0;
        if (!failed) {
            *W(out) = 0;
            gaddr entry = *W(sp + 4);
            set_reg(c, R_T6, entry);
            set_reg(c, R_T9, *W(slot));
            ARG(3) = *W(sp);
            set_reg(c, R_T8, *W(entry + 8));
            set_s(c, 1, *W(entry));
            set_reg(c, R_T7, *W(get_reg(c, R_T9) + 4));
            *W(out + 8) = get_reg(c, R_T8);
            set_reg(c, R_T5, get_reg(c, R_T7) + get_s(c, 1));
            set_reg(c, R_T4, *W(entry + 4));
            *W(out + 4) = get_reg(c, R_T5);
            *W(out + 16) = get_reg(c, R_T4);
            f_089EEB70(c);
            return;
        }
    }
    set_return_address(c, *W(sp + 24));
    set_s(c, 1, *W(sp + 20));
    set_s(c, 0, *W(sp + 16));
    RETURN(0x80540005u);
    frame_free(c, 0x20);
}

/* (bank, i, out): the place of the bank's i-th word (0x089EEFE0 says whether it is there): the
   bank plus the word at +32 of the chunk at its +16. Returns 0, or -1. A frame keeping s0..s2. */
SFA_FUNC(089EEF64, bank_word_place) {
    gaddr bank = ARG(0);
    uint32_t i = ARG(1);
    gaddr out = ARG(2);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 24) = s2; *W(sp + 20) = s1; *W(sp + 16) = s0; *W(sp + 28) = ra;
    c->r[18] = out; c->r[17] = bank; c->r[16] = i;
    f_089EEFE0(c);
    uint32_t answer = 0xFFFFFFFFu;
    if ((int32_t)RESULT >= 0) {
        ARG(0) = bank; ARG(1) = sp;
        f_089EF148(c);
        if ((int32_t)RESULT >= 0) {
            answer = 0;
            *W(out) = bank + *W((i << 2) + *W(sp) + 32);
        }
    }
    RETURN(answer);
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; frame_free(c, 0x20);
}

/* (voice, mode): a voice's hold (+24). Mode 0 lets go: one in the state 7 moves to the list at
   0x08E75434 with the state 4, one in the state 2, 3 or 6 has its hold cleared. Mode 1 sets the
   hold of one in the state 2, 3 or 6. Returns 0; 0x80450001 before the voices are set up,
   0x80540011 past them, 0x8054000A for another mode, and 0x80540012 for a voice not in use. */
SFA_FUNC(089F1E98, voice_hold) {
    uint32_t v = ARG(0), mode = ARG(1);
    ARG(3) = *W(VOICES_READY);
    c->r[29] -= 0x10;
    c->r[8] = v;
    *W(c->r[29]) = c->r[31];
    ARG(2) = 0x80450001u;
    if (ARG(3) == 0xFFFFFFFFu) { f_089F1F48(c); return; }
    ARG(2) = 0x80540011u;
    if (!(v < *W(VOICE_COUNT))) { f_089F1F48(c); return; }
    ARG(2) = 0x8054000Au;
    if (!(mode < 2)) { f_089F1F48(c); return; }
    int64_t m = (int64_t)(int32_t)v * 0x68;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    gaddr voice = VOICES + c->lo;
    ARG(3) = voice;
    int32_t state = S8(voice + 1);
    ARG(0) = (uint32_t)state;
    ARG(2) = 0x80540012u;
    if (state == 0) { f_089F1F48(c); return; }
    if (mode != 0) {
        if (state == 3 || state == 2 || state == 6) { *W(voice + 24) = mode; f_089F1F44(c); }
        else { ARG(2) = 0; f_089F1F48(c); }
    } else if (state == 7) {
        ARG(0) = 0x08E74528u; ARG(1) = 0x08E755B4u; ARG(2) = 0x08E7451Cu; ARG(3) = 0x08E75434u;
        f_089F2928(c);
        *B(RESULT + 1) = 4;
        *W(RESULT + 24) = 0;
        f_089F1F44(c);
    } else if (state == 3 || state == 2 || state == 6) {
        *W(voice + 24) = 0;
        f_089F1F44(c);
    } else { ARG(2) = 0; f_089F1F48(c); }
}

/* The end of a routine that starts a note on a voice (s0, number s2): its pitch is set, the
   voice's own hold copied (+100 to +12), its two pairs of volumes split by their pans and set,
   its envelope and the four volumes recorded, the four pan bytes kept, and the voice started.
   Returns 0, or -1 when the start fails, from a 0x30 frame that kept s0..s3 at +16. */
SFA_FUNC(089F2ABC, tail_note_start) {
    gaddr sp = c->r[29];
    gaddr t = c->r[16];
    f_089ECC5C(c);
    int64_t m = (int64_t)(int32_t)c->r[18] * 0x68;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    gaddr voice = c->lo + c->r[19] + 0x4534;
    c->r[11] = voice;
    c->r[12] = *W(voice + 100);
    *W(voice + 12) = c->r[12];
    ARG(0) = *W(t + 52); ARG(1) = *B(t + 96); ARG(2) = *B(t + 56); ARG(3) = *B(t + 97);
    c->r[8] = sp; c->r[9] = sp + 4;
    f_089F2E50(c);
    ARG(0) = *W(t + 60); ARG(1) = *B(t + 98); ARG(2) = *B(t + 64); ARG(3) = *B(t + 99);
    c->r[9] = sp + 0xC; c->r[8] = sp + 8;
    f_089F2E50(c);
    ARG(3) = *W(sp + 8); c->r[8] = *W(sp + 12);
    ARG(0) = *B(t); ARG(1) = *W(sp); ARG(2) = *W(sp + 4);
    f_089ECBF8(c);
    ARG(0) = *B(t); ARG(1) = *W(t + 68); ARG(2) = *W(t + 72);
    f_089ECE78(c);
    ARG(0) = *B(t); ARG(1) = *W(sp); ARG(2) = *W(sp + 4); ARG(3) = *W(sp + 8); c->r[8] = *W(sp + 12);
    f_089EDB58(c);
    c->r[3] = *B(t + 96);
    c->r[10] = *B(t + 97);
    c->r[19] = *B(t + 98);
    c->r[18] = *B(t + 99);
    ARG(0) = *B(t);
    *B(t + 8) = (uint8_t)c->r[3];
    *B(t + 9) = (uint8_t)c->r[10];
    *B(t + 10) = (uint8_t)c->r[19];
    *B(t + 11) = (uint8_t)c->r[18];
    f_089ECAA0(c);
    RETURN((int32_t)RESULT < 0 ? 0xFFFFFFFFu : 0);
    c->r[31] = *W(sp + 32);
    c->r[19] = *W(sp + 28);
    c->r[18] = *W(sp + 24);
    c->r[17] = *W(sp + 20);
    c->r[16] = *W(sp + 16);
    c->r[29] += 0x30;
}


#include "../guest_mem.h"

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



/* Whether the voices are set up. The four loops below hand the states 7, 8 and 9 to the
   loop's own routine as the caller's three. */
static int voices_ready(Cpu *c) {
    (void)c;
    if (*W(VOICES_READY) == 0xFFFFFFFFu) return 0;
    return 1;
}

/* (n): the sound's voices are set up, n of them (1 to 32, else 0x8054000A): each is reset with
   its number in its first byte, 1 at +1 and its place in the list at 0x08E752B4; the count goes
   to 0x08E74508 and 0x08E74510 and the word at 0x08AD81EC to 0. Returns 0. A 0x20 frame keeping
   s0..s4. */
SFA_FUNC(089F0E28, voices_setup) {
    uint32_t n = ARG(0);
    uint32_t sv[6];
    for (int i = 0; i < 5; i++) sv[i] = c->r[16 + i];
    sv[5] = return_address(c);
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 20) = sv[5];
    for (int i = 4; i >= 0; i--) *W(sp + 4 * (uint32_t)i) = sv[i];
    uint32_t answer = 0x8054000Au;
    if (n - 1 < 0x20) {
        set_s(c, 3, 0x08E70000u);
        *W(VOICE_COUNT) = n;
        set_s(c, 4, 1);
        gaddr v = VOICES, slot = 0x08E752B4u;
        uint32_t i = 0;
        do {
            set_s(c, 0, v); set_s(c, 1, i); set_s(c, 2, slot);
            *B(v + 1) = 1;
            *W(v + 24) = 0;
            *W(v + 4) = 0;
            ARG(0) = v; f_089F2898(c);
            *B(v) = (uint8_t)i;
            i++;
            *W(slot) = v;
            v += 0x68; slot += 4;
        } while (i < *W(VOICE_COUNT));
        *W(0x08E74510u) = *W(VOICE_COUNT);
        *W(VOICES_READY) = 0;
        answer = 0;
    }
    set_reg(c, R_V1, answer);
    RETURN(answer);
    for (int i = 0; i < 5; i++) c->r[16 + i] = sv[i];
    set_return_address(c, sv[5]); frame_free(c, 0x20);
}

/* (pair, owner): the bits of the voices in a taken state that play the two bytes at `pair` for
   the owner. 0 before the voices are set up or without a pair. */
SFA_FUNC(089F224C, voices_playing_pair) {
    set_reg(c, R_T3, 0);
    ARG(2) = 0;
    if (!voices_ready(c) || ARG(0) == 0 || *W(VOICE_COUNT) == 0) { RETURN(0); return; }
    set_reg(c, R_T2, *W(VOICE_COUNT));
    ARG(3) = VOICES - 0x68;
    set_reg(c, R_T0, 0); set_reg(c, R_T1, 1);
    set_reg(c, R_T4, 7); set_reg(c, R_T5, 8); set_reg(c, R_T6, 9); set_reg(c, R_T7, 1);
    f_089F22D4(c);
}

/* (owner): the bits of the voices in a taken state that play for the owner. */
SFA_FUNC(089F2324, voices_playing_for) {
    set_reg(c, R_T2, 0);
    ARG(1) = 0;
    if (!voices_ready(c) || *W(VOICE_COUNT) == 0) { RETURN(0); return; }
    set_reg(c, R_T1, *W(VOICE_COUNT));
    ARG(2) = VOICES - 0x68;
    set_reg(c, R_T0, 0); ARG(3) = 1;
    set_reg(c, R_T3, 7); set_reg(c, R_T4, 8); set_reg(c, R_T6, 9); set_reg(c, R_T5, 1);
    f_089F23A4(c);
}

/* (channel, owner): the bits of the voices in a taken state that play on the channel (below 16)
   for the owner. */
SFA_FUNC(089F23D4, voices_playing_on) {
    set_reg(c, R_T3, 0);
    ARG(2) = 0;
    if (!voices_ready(c) || !(ARG(0) < 0x10) || *W(VOICE_COUNT) == 0) { RETURN(0); return; }
    set_reg(c, R_T2, *W(VOICE_COUNT));
    ARG(3) = VOICES - 0x68;
    set_reg(c, R_T1, 0); set_reg(c, R_T0, 1);
    set_reg(c, R_T4, 7); set_reg(c, R_T5, 8); set_reg(c, R_T6, 9); set_reg(c, R_T7, 1);
    f_089F2460(c);
}

/* (channel, owner): the same with the state 5 taken as well. */
SFA_FUNC(089F249C, voices_playing_on_5) {
    set_reg(c, R_T3, 0);
    ARG(2) = 0;
    if (!voices_ready(c) || !(ARG(0) < 0x10) || *W(VOICE_COUNT) == 0) { RETURN(0); return; }
    set_reg(c, R_T2, *W(VOICE_COUNT));
    ARG(3) = VOICES - 0x68;
    set_reg(c, R_T1, 0); set_reg(c, R_T0, 1);
    set_reg(c, R_T4, 7); set_reg(c, R_T5, 8); set_reg(c, R_T6, 9); set_reg(c, R_T7, 5); set_reg(c, R_T8, 1);
    f_089F2534(c);
}

#include "../guest_mem.h"

void f_089ED778(Cpu *c);
void f_089ED7D4(Cpu *c);
void f_089ED860(Cpu *c);
void f_089ED8C0(Cpu *c);
void f_089ED95C(Cpu *c);
void f_089EEA60(Cpu *c);
void f_089EEAD0(Cpu *c);
void f_089EEC08(Cpu *c);
void f_089EF238(Cpu *c);
void f_089EFED8(Cpu *c);
void f_089F2064(Cpu *c);
void f_089F224C(Cpu *c);
void f_089F2324(Cpu *c);
void f_089F23D4(Cpu *c);
void f_089F2928(Cpu *c);
void f_089F2CA8(Cpu *c);
void f_089ED71C(Cpu *c); void f_089ED808(Cpu *c); void f_089ED8F4(Cpu *c); void f_089EDAC0(Cpu *c); void f_089EE8E4(Cpu *c); void f_089F1FB8(Cpu *c); void f_089F2BC8(Cpu *c);





/* Every voice in use has its volumes and pitch brought up to date (the loop's own routine does
   each; it is entered the way the original falls into it, a voice before the first). A 0x30
   frame keeping s0..s3. */
SFA_FUNC(089F2BC8, voices_update) {
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 28) = get_s(c, 3);
    set_s(c, 3, 0x08E70000u);
    uint32_t n = *W(0x08E74508u);
    *W(sp + 20) = get_s(c, 1);
    set_s(c, 1, 0);
    *W(sp + 32) = c->r[31];
    *W(sp + 24) = get_s(c, 2);
    *W(sp + 16) = get_s(c, 0);
    if (n == 0) {
        c->r[31] = *W(sp + 32);
        set_s(c, 3, *W(sp + 28));
        set_s(c, 2, *W(sp + 24));
        set_s(c, 1, *W(sp + 20));
        set_s(c, 0, *W(sp + 16));
        frame_free(c, 0x30);
        return;
    }
    set_s(c, 2, 0x51EB851Fu);
    set_s(c, 0, VOICES - 0x68);
    set_s(c, 1, 0xFFFFFFFFu);
    ARG(0) = *W(VOICES - 0x68 + 100);
    f_089F2CA8(c);
}

/* (channel, note, owner): the voices playing the note on the channel for the owner are let go;
   the bits of those that were come back. 0 before the sound is started, for a channel past 15 or
   a note past 0x7F. A 0x30 frame keeping s0..s4, with the two bytes at its start. */
SFA_FUNC(089ED71C, note_off) {
    uint32_t ch = ARG(0), note = ARG(1), owner = ARG(2);
    c->r[9] = *W(0x08AD80D0u);
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    c->r[8] = note; ARG(3) = ch;
    ARG(1) = owner;
    *W(sp + 24) = c->r[18];
    c->r[18] = 0;
    *W(sp + 36) = c->r[31];
    ARG(0) = 0;
    *W(sp + 32) = c->r[20]; *W(sp + 28) = c->r[19]; *W(sp + 20) = c->r[17]; *W(sp + 16) = c->r[16];
    if (c->r[9] == 0xFFFFFFFFu || !(ch < 0x10) || !(note < 0x80)) { f_089ED778(c); return; }
    *B(sp) = (uint8_t)ch;
    *B(sp + 1) = (uint8_t)note;
    ARG(0) = sp;
    f_089F224C(c);
    c->r[17] = RESULT;
    if (RESULT != 0) {
        c->r[19] = 0x08E70000u;
        if (*W(0x08E74080u) != 0) {
            c->r[20] = 1;
            c->r[16] = 0xFFFFFFFFu;
            f_089ED7D4(c);
            return;
        }
        c->r[16] = 0;
    }
    ARG(0) = c->r[18];
    f_089ED778(c);
}

/* (channel, mode, owner): the hold of the voices playing on the channel for the owner is set to
   the mode (0 or 1); the bits of those it was set for come back. A 0x20 frame keeping s0..s5. */
SFA_FUNC(089ED808, channel_hold) {
    uint32_t ch = ARG(0), mode = ARG(1), owner = ARG(2);
    c->r[9] = *W(0x08AD80D0u);
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 8) = c->r[18];
    c->r[18] = 0;
    *W(sp + 4) = c->r[17];
    c->r[17] = mode;
    ARG(1) = owner;
    *W(sp + 24) = c->r[31];
    ARG(2) = 0;
    *W(sp + 20) = c->r[21]; *W(sp + 16) = c->r[20]; *W(sp + 12) = c->r[19]; *W(sp) = c->r[16];
    if (c->r[9] == 0xFFFFFFFFu || !(ch < 0x10) || !(mode < 2)) { f_089ED860(c); return; }
    f_089F23D4(c);
    c->r[19] = RESULT;
    if (RESULT != 0) {
        c->r[20] = 0x08E70000u;
        if (*W(0x08E74080u) != 0) {
            c->r[21] = 1;
            c->r[16] = 0xFFFFFFFFu;
            f_089ED8C0(c);
            return;
        }
        c->r[16] = 0;
    }
    ARG(2) = c->r[18];
    f_089ED860(c);
}

/* (owner): every voice playing for the owner is let go; the bits of those that were come back.
   A 0x20 frame keeping s0..s4. */
SFA_FUNC(089ED8F4, owner_all_off) {
    ARG(3) = *W(0x08AD80D0u);
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 8) = get_s(c, 2);
    ARG(1) = 0;
    set_s(c, 2, 0);
    *W(sp + 20) = c->r[31];
    *W(sp + 16) = get_s(c, 4); *W(sp + 12) = get_s(c, 3); *W(sp + 4) = get_s(c, 1); *W(sp) = get_s(c, 0);
    if (ARG(3) != 0xFFFFFFFFu) {
        f_089F2324(c);
        set_s(c, 1, RESULT);
        if (RESULT != 0) {
            set_s(c, 3, 0x08E70000u);
            if (*W(0x08E74080u) != 0) {
                set_s(c, 4, 1);
                set_s(c, 0, 0xFFFFFFFFu);
                f_089ED95C(c);
                return;
            }
        }
    }
    c->r[31] = *W(sp + 20);
    set_s(c, 4, *W(sp + 16));
    set_s(c, 3, *W(sp + 12));
    set_s(c, 2, *W(sp + 8));
    set_s(c, 1, *W(sp + 4));
    set_s(c, 0, *W(sp));
    RETURN(0);
    frame_free(c, 0x20);
}

/* (state, data, n): a sequence is loaded for the n-th sound bank (it must be entered; else
   0x80450002) and tied to it. Returns the sequence's number, or the loader's error; 0x80450001
   before the sound is started. A 0x10 frame keeping s0, s1. */
SFA_FUNC(089EDAC0, sequence_load_for_bank) {
    uint32_t n = ARG(2);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[9] = *W(0x08AD80D0u);
    gaddr sp = frame_alloc(c, 0x10);
    *W(sp + 4) = s1;
    c->r[17] = n;
    *W(sp + 8) = ra;
    *W(sp) = s0;
    uint32_t answer = 0x80450001u;
    if (c->r[9] != 0xFFFFFFFFu) {
        answer = 0x80450002u;
        if (n < 0x81 && *W(0x08E73E80u + (n << 2)) != 0) {
            f_089EF238(c);
            answer = RESULT;
            c->r[16] = answer;
            if ((int32_t)answer >= 0) {
                ARG(0) = answer; ARG(1) = n;
                f_089EFED8(c);
            }
        }
    }
    ARG(3) = answer;
    RETURN(answer);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x10);
}

/* (voice, on): a voice is taken or given back. Taking (1) one that is free moves it from the
   free list (0x08E75234) to the list of the state 1 and marks it so; giving back one in a state
   1 to 9 moves it from that state's list (counts from 0x08E7450C, 0x80 bytes of words each from
   0x08E75234) to the free list. Returns 0; 0x80450001 before the voices are set up, 0x80540011
   past them, and 0x8054000E for a voice that is not free (taking) or is (giving back). A 0x10
   frame keeping s0. */
SFA_FUNC(089F1FB8, voice_take_or_free) {
    uint32_t v = ARG(0), on = ARG(1);
    ARG(3) = *W(0x08AD81ECu);
    frame_alloc(c, 0x10);
    set_reg(c, R_T0, v);
    frame_keep_s(c, 0, 0);
    set_s(c, 0, on);
    frame_keep_ra(c, 4);
    uint32_t answer;
    if (ARG(3) == 0xFFFFFFFFu) answer = 0x80450001u;
    else if (!(v < *W(0x08E74508u))) answer = 0x80540011u;
    else {
        int64_t m = (int64_t)(int32_t)v * 0x68;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        gaddr voice = VOICES + c->lo;
        int32_t state = S8(voice + 1);
        if (on == 1) {
            if (state != 0) answer = 0x8054000Eu;
            else {
                ARG(0) = 0x08E7450Cu; ARG(1) = 0x08E75234u; ARG(2) = 0x08E74510u; ARG(3) = 0x08E752B4u;
                f_089F2928(c);
                *B(RESULT + 1) = (uint8_t)get_s(c, 0);
                answer = 0;
            }
        } else {
            set_s(c, 0, voice);
            if (state == 0) answer = 0x8054000Eu;
            else if (!((uint32_t)state < 10)) answer = 0;
            else {
                ARG(0) = 0x08E7450Cu + 4 * (uint32_t)state;
                ARG(1) = 0x08E75234u + 0x80 * (uint32_t)state;
                f_089F2064(c);
                return;
            }
        }
    }
    frame_take_ra(c, 4);
    frame_take_s(c, 0, 0);
    RETURN(answer);
    frame_free(c, 0x10);
}

/* (bank, i, a, key, pitch, mode, d, pair, and a record on the stack): a note is made ready for a
   voice: the bank's i-th instrument is reported into the record's +12 on, a and the key are kept
   at its +76 and +77, and its pitch is worked out: the one given (plus the pair's +4) for the key
   0xFF, else the instrument's as at a note's start. The record's end fills the rest. 0x80450001
   before the sound is started, 0x8054000A for a key past 0x7F or a mode past 1, 0x80450002 for a
   bank that is not entered, or the report's error. A 0x30 frame keeping s0..s7. */
SFA_FUNC(089EE8E4, note_ready) {
    uint32_t n = ARG(0), key = ARG(3);
    set_reg(c, R_T5, *W(0x08AD80D0u));
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 8) = get_s(c, 2); *W(sp + 28) = get_s(c, 7); *W(sp + 24) = get_s(c, 6); *W(sp + 20) = get_s(c, 5);
    *W(sp + 16) = get_s(c, 4); *W(sp + 12) = get_s(c, 3); *W(sp + 4) = get_s(c, 1); *W(sp) = get_s(c, 0);
    *W(sp + 32) = return_address(c);
    set_s(c, 2, n); set_s(c, 7, get_reg(c, R_T2)); set_s(c, 6, get_reg(c, R_T1)); set_s(c, 5, get_reg(c, R_T0));
    set_s(c, 4, ARG(2)); set_s(c, 3, get_reg(c, R_T3)); set_s(c, 0, key);
    gaddr rec = *W(sp + 48);
    set_s(c, 1, rec);
    uint32_t error = 0;
    if (get_reg(c, R_T5) == 0xFFFFFFFFu) error = 0x80450001u;
    else if (!(key < 0x80) && key != 0xFF) error = 0x8054000Au;
    else if (!(get_s(c, 6) < 2)) error = 0x8054000Au;
    else if (!(n < 0x81) || *W(0x08E73E80u + (n << 2)) == 0) error = 0x80450002u;
    else {
        ARG(2) = rec + 0xC;
        ARG(0) = n;
        f_089EEAD0(c);
        error = RESULT;
    }
    if (error != 0) {
        set_return_address(c, *W(sp + 32));
        for (int i = 7; i >= 0; i--) set_s(c, i, *W(sp + 4 * (uint32_t)i));
        RETURN(error);
        frame_free(c, 0x30);
        return;
    }
    set_reg(c, R_T1, key & 0xFF);
    *B(rec + 76) = (uint8_t)get_s(c, 4);
    *B(rec + 77) = (uint8_t)key;
    int32_t pitch;
    if (get_reg(c, R_T1) == 0xFF) pitch = (int32_t)(get_s(c, 5) + *W(get_s(c, 3) + 4));
    else {
        int32_t a = S8(rec + 60) * 127, b = S8(rec + 62) * 127;
        set_s(c, 5, 0x51EB851Fu);
        int64_t ma = (int64_t)a * 0x51EB851F, mb = (int64_t)b * 0x51EB851F;
        c->lo = (uint32_t)mb; c->hi = (uint32_t)(mb >> 32);
        ARG(0) = *B(rec + 61);
        ARG(2) = get_reg(c, R_T1);
        ARG(3) = (uint32_t)(int32_t)(int16_t)(((int32_t)(ma >> 32) >> 5) - (a >> 31));
        ARG(1) = (uint32_t)(int32_t)(int16_t)(((int32_t)(mb >> 32) >> 5) - (b >> 31));
        f_089EEC08(c);
        int64_t m = (int64_t)(int32_t)*W(rec + 28) * (int32_t)RESULT;
        uint64_t u = (uint64_t)(uint32_t)m * 0xBE37C63Bu;
        c->lo = (uint32_t)u; c->hi = (uint32_t)(u >> 32);
        pitch = (int32_t)((c->hi >> 15) + *W(get_s(c, 3) + 4));
    }
    pitch = MIN(pitch, 0x4000);
    ARG(4) = (uint32_t)MAX(pitch, 1);
    f_089EEA60(c);
}

#include "../guest_mem.h"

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





/* (bank, a, b): a sound bank is entered in the first free place of the 0x80 at 0x08E73E80, with
   a and b kept in its first two words. Returns the place's number; 0x80450001 before the sound
   is started, 0x8054000A without any of the three, and 0x8054000F when there is no room, the 32
   entries at 0x08E74104 being cleared then. */
SFA_FUNC(089ED490, bank_enter) {
    gaddr bank = ARG(0);
    uint32_t a = ARG(1), b = ARG(2);
    c->r[9] = *W(0x08AD80D0u);
    ARG(3) = 0x80450001u;
    if (c->r[9] != 0xFFFFFFFFu) {
        if (bank == 0 || a == 0 || b == 0) ARG(3) = 0x8054000Au;
        else {
            gaddr slot = 0x08E73E80u;
            uint32_t i = 0;
            int found = 0;
            for (; i < 0x80; i++, slot += 4) {
                if (*W(slot) == 0) { found = 1; break; }
            }
            set_reg(c, R_T0, slot);
            ARG(3) = i;
            if (found) {
                *W(bank + 4) = b;
                *W(slot) = bank;
                *W(bank) = a;
            } else {
                gaddr e = 0x08E74104u;
                for (int k = 0; k < 32; k++, e += 0x10) {
                    *W(e + 4) = 0; *W(e) = 0; *W(e + 12) = 0; *W(e + 8) = 0;
                }
                RETURN(e);
                ARG(3) = 0x8054000Fu;
            }
        }
    }
    f_089ED51C(c);
}

/* (voice): a sound voice of 0x68 bytes back to its start: 1 at +28, -1 at +16, +20, +44, +84,
   +88 and the byte +92, 0x40 at the bytes +9, +11, +56, +64, +97 and +99, and the rest 0. */
SFA_FUNC(089F2898, voice_reset) {
    gaddr v = ARG(0);
    ARG(2) = 0x40; ARG(1) = 0xFFFFFFFFu; c->r[3] = 1;
    *W(v + 28) = 1;
    *B(v + 92) = 0xFF;
    *B(v + 99) = 0x40;
    *W(v + 100) = 0;
    *B(v + 8) = 0; *B(v + 9) = 0x40; *B(v + 10) = 0; *B(v + 11) = 0x40;
    *W(v + 12) = 0;
    *W(v + 16) = 0xFFFFFFFFu;
    *W(v + 20) = 0xFFFFFFFFu;
    *W(v + 32) = 0; *W(v + 36) = 0;
    *B(v + 40) = 0;
    *W(v + 44) = 0xFFFFFFFFu;
    *W(v + 52) = 0;
    *B(v + 56) = 0x40;
    *W(v + 60) = 0;
    *B(v + 64) = 0x40;
    *W(v + 68) = 0; *W(v + 72) = 0;
    *B(v + 76) = 0; *B(v + 77) = 0; *B(v + 78) = 0; *B(v + 79) = 0; *B(v + 80) = 0;
    *W(v + 84) = 0xFFFFFFFFu;
    *W(v + 88) = 0xFFFFFFFFu;
    *B(v + 93) = 0;
    *B(v + 96) = 0;
    *B(v + 97) = 0x40;
    *B(v + 98) = 0;
}

#include "../guest_mem.h"
#define LIST 0x08E69348u /* points at the drawing list being written; its +8 is the next place */

void f_089E57D0(Cpu *c);
void f_089E7008(Cpu *c);
void f_089EA70C(Cpu *c);
void f_089F1CE0(Cpu *c);
void f_089F1D20(Cpu *c);
void f_089F1D3C(Cpu *c);
void f_089F2928(Cpu *c);
void f_089E2174(Cpu *c); void f_089E6F70(Cpu *c); void f_089E75A4(Cpu *c); void f_089F0554(Cpu *c); void f_089F1C68(Cpu *c);



/* A voice moves from the list (count, words) to another and takes the state given. */
static void voice_move(Cpu *c, gaddr count, gaddr words, gaddr to_count, gaddr to_words, uint32_t state, uint32_t back) {
    ARG(0) = count; ARG(1) = words; ARG(2) = to_count; ARG(3) = to_words;
    c->r[31] = back; f_089F2928(c);
    c->r[3] = RESULT;
    RETURN(state);
    f_089F1D3C(c);
}

/* (voice): a voice is let go, by its state (+1) and whether it is held (+24): 2 goes to the state
   1 (9 when held), 3 to 4 (7 when held), 6 to 4 (8 when held), each moving to that state's list;
   the others stay. Returns 0; 0x80450001 before the voices are set up, 0x80540011 past them, and
   0x80540012 for one not in use. A 0x10 frame. */
SFA_FUNC(089F1C68, voice_let_go) {
    uint32_t v = ARG(0);
    ARG(2) = *W(VOICES_READY);
    frame_alloc(c, 0x10);
    c->r[8] = v;
    frame_keep_ra(c, 0);
    uint32_t error = 0;
    int32_t state = 0;
    gaddr voice = 0;
    if (ARG(2) == 0xFFFFFFFFu) error = 0x80450001u;
    else if (!(v < *W(VOICE_COUNT))) error = 0x80540011u;
    else {
        int64_t m = (int64_t)(int32_t)v * 0x68;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        voice = VOICES + c->lo;
        state = S8(voice + 1);
        if (state == 0) error = 0x80540012u;
    }
    if (error != 0 || (state != 2 && state != 3 && state != 6 && !(state < 3))) {
        set_return_address(c, *W(frame_at(c, 0)));
        RETURN(error);
        frame_free(c, 0x10);
        return;
    }
    uint32_t held = state == 2 || state == 3 || state == 6 ? *W(voice + 24) : 0;
    if (state == 2) {
        if (held == 0) voice_move(c, 0x08E74514u, 0x08E75334u, 0x08E74510u, 0x08E752B4u, 1, 0x089F1DECu);
        else voice_move(c, 0x08E74514u, 0x08E75334u, 0x08E74530u, 0x08E756B4u, 9, 0x089F1E18u);
    } else if (state == 3) {
        if (held == 0) { ARG(0) = 0x08E74518u; ARG(1) = 0x08E753B4u; f_089F1D20(c); }
        else voice_move(c, 0x08E74518u, 0x08E753B4u, 0x08E74528u, 0x08E755B4u, 7, 0x089F1DB0u);
    } else if (state == 6) {
        if (held == 0) { ARG(0) = 0x08E74524u; ARG(1) = 0x08E75534u; f_089F1D20(c); }
        else voice_move(c, 0x08E74524u, 0x08E75534u, 0x08E7452Cu, 0x08E75634u, 8, 0x089F1D64u);
    } else f_089F1CE0(c);
}

#include "../guest_mem.h"


void f_089E9C2C(Cpu *c);
void f_089E9C8C(Cpu *c);
void f_089ED808(Cpu *c);
void f_089ED8F4(Cpu *c);
void f_089EDAC0(Cpu *c);
void f_089F1FB8(Cpu *c);
void f_089E1DB4(Cpu *c); void f_089E9BFC(Cpu *c); void f_089EDF0C(Cpu *c); void f_089EF6E0(Cpu *c);





/* (voice, on): a voice taken (1) or given back (0) from outside the sound's own code; 0x80450001
   before the sound is started and 0x8054000A for another value. A 0x10 frame. */
SFA_FUNC(089EDF0C, voice_take_or_free_checked) {
    uint32_t v1 = get_reg(c, R_V1), t1 = get_reg(c, R_T1);
    uint32_t ra = return_address(c);
    t1 = set_reg(c, R_T1, *W(0x08AD80D0u));
    frame_alloc(c, 0x10);
    set_reg(c, R_T0, 0xFFFFFFFFu);
    ARG(3) = 0x80450001u;
    *W(frame_at(c, 0)) = ra;
    v1 = set_reg(c, R_V1, ARG(1) < 2);
    if (t1 != 0xFFFFFFFFu) {
        ARG(3) = 0x8054000Au;
        if (v1 != 0) {
            f_089F1FB8(c);
            ARG(3) = RESULT;
        }
    }
    RETURN(ARG(3));
    set_return_address(c, ra); frame_free(c, 0x10);
}



/* A return of v0 through register `via` (the original's move), popping a 0x10 frame with ra at
 * +0: the shared end of the checked sound and sequence calls. */
static void pop16_return(Cpu *c, int via) {
    c->r[via] = RESULT;
    c->r[31] = *W(c->r[29]);
    RETURN(c->r[via]);
    c->r[29] += 0x10;
}

SFA_FUNC(089EDEBC, tail_ede3c_end_a) { pop16_return(c, 5); }

SFA_FUNC(089EDEF8, tail_ede3c_end_b) { pop16_return(c, 6); }

/* Tail of the voice byte set: bit s0 of v0 returned, s0 and ra restored. */
SFA_FUNC(089EE17C, voice_bit_return) {
    ARG(0) = RESULT >> (c->r[16] & 31);
    ARG(1) = ARG(0) & 1;
    c->r[31] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    RETURN(ARG(1));
    c->r[29] += 0x10;
}

SFA_FUNC(089EE1C0, voice_byte99_end_a) { pop16_return(c, 5); }

SFA_FUNC(089EE1FC, voice_byte99_end_b) { pop16_return(c, 7); }

SFA_FUNC(089EE2EC, sequence_start_end) { pop16_return(c, 5); }

SFA_FUNC(089EE3A0, sequence_stop_end_a) { pop16_return(c, 5); }

SFA_FUNC(089EE3DC, sequence_stop_end_b) { pop16_return(c, 6); }

SFA_FUNC(089EE418, sequence_stop_end_c) { pop16_return(c, 5); }

SFA_FUNC(089EE454, sequence_stop_end_d) { pop16_return(c, 6); }

SFA_FUNC(089EE490, sequence_stop_end_e) { pop16_return(c, 5); }

SFA_FUNC(089EE4CC, sequence_stop_end_f) { pop16_return(c, 6); }

SFA_FUNC(089EE508, sequence_stop_end_g) { pop16_return(c, 5); }

SFA_FUNC(089EE544, sequence_stop_end_h) { pop16_return(c, 6); }

SFA_FUNC(089EE580, sequence_stop_end_i) { pop16_return(c, 5); }

/* (a, b, d, v): v returned. */
SFA_FUNC(089EF228, tail_ef194_return_a3) { RETURN(ARG(3)); }



/* Tail of a pitch step: the 16-bit pitch ((t2 + t1 * 12 + t4 - 0x90) + (t3 + a1 + 1) / 128) << 8
 * plus the fine part ((t3 + a1 + 1) & 0x7E). */
SFA_FUNC(089EEDEC, pitch_from_note) {
    uint32_t fine = (c->r[11] + ARG(1) + 1) & 0xFFFF;
    uint32_t note = (c->r[10] + c->r[9] * 12 + c->r[12] - 0x90) & 0xFFFF;
    c->r[3] = note;
    RETURN(((((note + (fine >> 7)) & 0xFFFF) << 8) + (fine & 0x7E)) & 0xFFFF);
}


void f_089F1808(Cpu *c);

/* Tail of the next-voice start: 0x089F1808 (a0, sp + 16); its result, or s0 when it is not
 * negative, returned; s0..s2 and ra restored, the 0x80 frame popped. */
SFA_FUNC(089EE850, next_voice_result) {
    ARG(1) = c->r[29] + 0x10;
    call(c, f_089F1808, 0x089EE858u);
    int32_t r = (int32_t)RESULT;
    c->r[10] = r < 0;
    c->r[12] = r < 0 ? RESULT : c->r[16];
    c->r[31] = *W(c->r[29] + 124);
    c->r[18] = *W(c->r[29] + 120);
    c->r[17] = *W(c->r[29] + 116);
    c->r[16] = *W(c->r[29] + 112);
    RETURN(c->r[12]);
    c->r[29] += 0x80;
}


/* (n, pa, pb): voice n's pair of words (+0/+4 or +8/+12 of the 0x08E74104 table, 16 each) into
 * *pa and *pb: 0, or 0x80450001 while the voice state at 0x08AD80D0 is -1. */
static void voice_pair(Cpu *c, uint32_t off) {
    c->r[11] = 0x08AE0000u;
    c->r[10] = 0x08E70000u;
    c->r[9] = *W(0x08AD80D0u);
    ARG(3) = ARG(0) << 4;
    c->r[8] = 0x08E74104u;
    ARG(0) = ARG(3) + c->r[8];
    c->r[3] = 0x80450000u;
    c->r[8] = 0xFFFFFFFFu;
    ARG(3) = 0x80450001u;
    if (c->r[9] != 0xFFFFFFFFu) {
        RETURN(*W(ARG(0) + off));
        ARG(3) = 0;
        *W(ARG(1)) = RESULT;
        ARG(1) = *W(ARG(0) + off + 4);
        *W(ARG(2)) = ARG(1);
    }
    RETURN(ARG(3));
}

SFA_FUNC(089EDB7C, voice_pair_0) { voice_pair(c, 0); }

SFA_FUNC(089EDBC0, voice_pair_8) { voice_pair(c, 8); }



void f_089ED0A8(Cpu *c);
void f_089ED9B0(Cpu *c);
void f_089F1C68(Cpu *c);
void f_089F2794(Cpu *c);

/* (a, n): while the voice state at 0x08AD80D0 is set and n is under 0x4000, 0x089F2794 (a,
 * 0x089ED0A8 (a, n)); else 0x80450001 / 0x8054000A. */
SFA_FUNC(089EE00C, voice_size_call) {
    frame_alloc(c, 0x10);
    frame_keep_s(c, 0, 0);
    frame_keep_ra(c, 4);
    set_s(c, 0, ARG(0));
    ARG(2) = 0x80450001u;
    if (*W(0x08AD80D0u) != 0xFFFFFFFFu) {
        ARG(2) = 0x8054000Au;
        if (ARG(1) < 0x4000) {
            call(c, f_089ED0A8, 0x089EE04Cu);
            ARG(1) = RESULT;
            ARG(0) = get_s(c, 0); call(c, f_089F2794, 0x089EE058u);
            ARG(2) = RESULT;
        }
    }
    frame_take_ra(c, 4);
    frame_take_s(c, 0, 0);
    RETURN(ARG(2));
    frame_free(c, 0x10);
}

/* (): every one of the 32 voices stopped (0x089ED9B0 (v, 0), 0x089F1C68 (v)): 0, or 0x80450001
 * while the voice state at 0x08AD80D0 is unset. */
SFA_FUNC(089EE0E8, voices_stop_all) {
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    frame_keep_ra(c, 4);
    *W(frame_at(c, 0)) = s0;
    ARG(0) = 0x80450001u;
    if (*W(0x08AD80D0u) != 0xFFFFFFFFu) {
        for (s0 = set_s(c, 0, 0); s0 < 0x20;) {
            ARG(0) = s0; ARG(1) = 0;
            call(c, f_089ED9B0, 0x089EE11Cu);
            ARG(0) = s0; s0 = set_s(c, 0, s0 + (1));
            call(c, f_089F1C68, 0x089EE128u);
        }
        ARG(0) = 0;
    }
    frame_take_ra(c, 4);
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    RETURN(ARG(0));
    frame_free(c, 0x10);
}

/* (n): the +1 byte of sound bank n (0x08E74534, 0x68 each, under the 0x08E74508 count), or
 * 0x80450001 (no sound state at 0x08AD81EC) / 0x80540011. */
SFA_FUNC(089F2844, bank_byte1) {
    uint32_t r = 0x80450001u;
    if (*W(0x08AD81ECu) != 0xFFFFFFFFu) {
        r = 0x80540011u;
        if (ARG(0) < *W(0x08E74508u)) {
            int64_t m = (int64_t)(int32_t)ARG(0) * 0x68;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            r = (uint32_t)S8(c->lo + 0x08E74534u + 1);
        }
    }
    RETURN(r);
}



#define VOICE_STATE 0x08AD80D0u

void f_089ECECC(Cpu *c);
void f_089ECF08(Cpu *c);
void f_089EDEBC(Cpu *c);
void f_089EE17C(Cpu *c);
void f_089EE1C0(Cpu *c);
void f_089EE2EC(Cpu *c);
void f_089EE3A0(Cpu *c);
void f_089EE418(Cpu *c);
void f_089EE490(Cpu *c);
void f_089EE508(Cpu *c);
void f_089EE580(Cpu *c);
void f_089EF688(Cpu *c);
void f_089EF97C(Cpu *c);
void f_089EFF00(Cpu *c);
void f_089EFF40(Cpu *c);
void f_089EFF8C(Cpu *c);
void f_089EFFC8(Cpu *c);
void f_089F0004(Cpu *c);
void f_089F1C68(Cpu *c);

/* A checked library call: 0x80450001 (in register `err`) while the voice library is not
 * started; else fn in a 0x10 frame with ra at +0, its end `then` returning its result. */
static void checked_then(Cpu *c, int err, void (*fn)(Cpu *), uint32_t back, void (*then)(Cpu *)) {
    c->r[3] = 0x08AE0000u;
    uint32_t st = *W(VOICE_STATE);
    c->r[29] -= 0x10;
    RETURN(0x80450000u);
    *W(c->r[29]) = c->r[31];
    c->r[err] = 0x80450001u;
    if (st == 0xFFFFFFFFu) {
        c->r[31] = *W(c->r[29]);
        RETURN(c->r[err]);
        c->r[29] += 0x10;
        return;
    }
    c->r[31] = back; fn(c);
    then(c);
}

/* The same with the end inline: the result kept in `err`. */
static void checked_inline(Cpu *c, int err, void (*fn)(Cpu *), uint32_t back) {
    c->r[3] = 0x08AE0000u;
    uint32_t st = *W(VOICE_STATE);
    c->r[29] -= 0x10;
    RETURN(0x80450000u);
    *W(c->r[29]) = c->r[31];
    c->r[err] = 0x80450001u;
    if (st != 0xFFFFFFFFu) { c->r[31] = back; fn(c); c->r[err] = RESULT; }
    c->r[31] = *W(c->r[29]);
    RETURN(c->r[err]);
    c->r[29] += 0x10;
}

/* The checked calls of the voice and sequence library. */
SFA_FUNC(089EDE94, checked_voice_1c68) { checked_then(c, 5, f_089F1C68, 0x089EDEBCu, f_089EDEBC); }

SFA_FUNC(089EE198, checked_voice_cf08) { checked_then(c, 5, f_089ECF08, 0x089EE1C0u, f_089EE1C0); }

SFA_FUNC(089EE2C4, checked_seq_state1) { checked_then(c, 5, f_089EF688, 0x089EE2ECu, f_089EE2EC); }

SFA_FUNC(089EE378, checked_seq_sum) { checked_then(c, 5, f_089EFF40, 0x089EE3A0u, f_089EE3A0); }

SFA_FUNC(089EE3F0, checked_seq_byte40) { checked_then(c, 5, f_089EF97C, 0x089EE418u, f_089EE418); }

SFA_FUNC(089EE468, checked_seq_byte42) { checked_then(c, 5, f_089EFF8C, 0x089EE490u, f_089EE490); }

SFA_FUNC(089EE4E0, checked_seq_byte41) { checked_then(c, 5, f_089EFFC8, 0x089EE508u, f_089EE508); }

SFA_FUNC(089EE558, checked_seq_byte43) { checked_then(c, 5, f_089F0004, 0x089EE580u, f_089EE580); }

SFA_FUNC(089EE33C, checked_seq_set20) { checked_inline(c, 6, f_089EFF00, 0x089EE364u); }

/* (v): a checked voice call keeping v in s0: 0x089ECECC (-1), then its end 0x089EE17C. */
SFA_FUNC(089EE14C, checked_voice_cecc) {
    set_reg(c, R_V1, 0x08AE0000u);
    uint32_t st = *W(VOICE_STATE);
    frame_alloc(c, 0x10);
    frame_keep_s(c, 0, 0);
    RETURN(0x80450000u);
    set_s(c, 0, ARG(0));
    ARG(0) = 0xFFFFFFFFu;
    frame_keep_ra(c, 4);
    ARG(1) = 0x80450001u;
    if (st == 0xFFFFFFFFu) {
        frame_take_ra(c, 4);
        frame_take_s(c, 0, 0);
        RETURN(ARG(1));
        frame_free(c, 0x10);
        return;
    }
    call(c, f_089ECECC, 0x089EE17Cu);
    f_089EE17C(c);
}



void f_089EEDEC(Cpu *c);
void f_089EF228(Cpu *c);

/* Tail of the pitch to note (a0 the bank, t2 the note, a2 the pitch): the ratio a2 << 15 /
 * (a0 - 0x7F2C)[t2] searched down the 128-entry 0x08AD80EC table; on into 0x089EEDEC with the step
 * a1 where it fits. */
SFA_FUNC(089EED98, pitch_note_search) {
    c->r[14] = ARG(0) - 0x7F2C;
    c->r[13] = c->r[10] << 1;
    ARG(3) = c->r[13] + c->r[14];
    c->r[8] = *H(ARG(3));
    RETURN(ARG(2) << 15);
    ARG(0) = 0x08AE0000u;
    DIVU(c, RESULT, c->r[8]);
    c->r[3] = 0x08AD80ECu;
    if (c->r[8] == 0) rt_break(c, 0x089EEDBCu);
    ARG(3) = 0x7F;
    c->r[8] = c->r[3] + 0xFE;
    ARG(2) = c->lo;
    c->r[3] = ARG(2) & 0xFFFF;
    c->r[24] = *H(c->r[8]);
    for (;;) {
        c->r[15] = c->r[3] < c->r[24];
        c->r[8] -= 2;
        if (c->r[15] == 0) { ARG(1) = ARG(3) & 0xFFFF; break; }
        ARG(3) -= 1;
        if ((int32_t)ARG(3) < 0) break;
        c->r[24] = *H(c->r[8]);
    }
    f_089EEDEC(c);
}

/* (n, k, p): sequence slot n's track k (under 16) +72 word into *p (0 for a bad slot): 0,
 * 0x80450001 (no sequence state at 0x08E74304), 0x80540007 or 0x8054000A; on through
 * 0x089EF228. */
SFA_FUNC(089EF1CC, seq_track_word72) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t4 = get_reg(c, R_T4), t5 = get_reg(c, R_T5);
    ARG(3) = 0x08E70000u;
    t0 = set_reg(c, R_T0, *W(0x08E74304u));
    set_reg(c, R_V1, 0x80450000u);
    RETURN(ARG(0) < 0x80);
    ARG(3) = 0x80450001u;
    if (t0 != 0) {
        t0 = set_reg(c, R_T0, 0x80540000u);
        ARG(3) = 0x80540007u;
        int bad = RESULT == 0;
        t0 = set_reg(c, R_T0, ARG(1) < 16);
        if (bad) { *W(ARG(2)) = 0; f_089EF228(c); return; }
        t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t4 = get_reg(c, R_T4); t5 = get_reg(c, R_T5);
        set_reg(c, R_T3, 0x08E70000u);
        t2 = set_reg(c, R_T2, ARG(0) << 2);
        t1 = set_reg(c, R_T1, 0x08E74308u);
        ARG(0) = 0x80540000u;
        RETURN(t2 + t1);
        ARG(1) <<= 4;
        ARG(3) = 0x8054000Au;
        if (t0 != 0) {
            t5 = set_reg(c, R_T5, *W(RESULT));
            ARG(3) = 0;
            t4 = set_reg(c, R_T4, ARG(1) + t5);
            ARG(1) = *W(t4 + 72);
            *W(ARG(2)) = ARG(1);
        }
    }
    f_089EF228(c);
}


void f_089EE1FC(Cpu *c);
void f_089EED98(Cpu *c);
void f_089EF1CC(Cpu *c);

/* A checked sequence call: 0x089EF1CC, its end 0x089EE1FC; 0x80450001 before the voice library
 * starts. */
SFA_FUNC(089EE1D4, checked_seq_track_word) {
    c->r[3] = 0x08AE0000u;
    uint32_t st = *W(0x08AD80D0u);
    frame_alloc(c, 0x10);
    RETURN(0x80450000u);
    frame_keep_ra(c, 0);
    ARG(3) = 0x80450001u;
    if (st == 0xFFFFFFFFu) {
        set_return_address(c, *W(frame_at(c, 0)));
        RETURN(ARG(3));
        frame_free(c, 0x10);
        return;
    }
    call(c, f_089EF1CC, 0x089EE1FCu);
    f_089EE1FC(c);
}

/* The pitch to note with the note t2 from a3's low half (0x089EED98). */
SFA_FUNC(089EEE3C, pitch_note_from_a3) {
    c->r[10] = ARG(3) & 0xFFFF;
    f_089EED98(c);
}



void f_089EED98(Cpu *c);
void f_089EEE3C(Cpu *c);

/* (bank, note, pitch): the pitch (under 0x4000) normalised by its top bit and searched down the
 * 12-entry 0x08AD80D4 (bank) table; on into 0x089EED98 / 0x089EEE3C. */
SFA_FUNC(089EED18, pitch_octave_search) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t5 = get_reg(c, R_T5), t6 = get_reg(c, R_T6), t7 = get_reg(c, R_T7), t8 = get_reg(c, R_T8), t9 = get_reg(c, R_T9);
    ARG(2) &= 0xFFFF;
    ARG(3) = 0x3FFF;
    RETURN(ARG(2) < 0x4000);
    if (RESULT == 0) ARG(2) = ARG(3);
    set_reg(c, R_T3, (uint32_t)(int32_t)(int16_t)ARG(1));
    set_reg(c, R_T4, ARG(0) & 0xFFFF);
    t1 = set_reg(c, R_T1, 0);
    set_reg(c, R_T2, 0);
    ARG(1) = 0;
    ARG(3) = 0;
    t0 = set_reg(c, R_T0, (uint32_t)((int32_t)ARG(2) >> 0));
    for (;;) {
        ARG(0) = t0 & 1;
        if (ARG(0) != 0) t1 = set_reg(c, R_T1, ARG(3));
        ARG(3) += 1;
        v1 = set_reg(c, R_V1, (int32_t)ARG(3) < 14);
        t0 = set_reg(c, R_T0, (uint32_t)((int32_t)ARG(2) >> (ARG(3) & 31)));
        if (v1 == 0) break;
    }
    t7 = set_reg(c, R_T7, 0xF);
    t6 = set_reg(c, R_T6, t7 - t1);
    ARG(0) = 0x08AE0000u;
    ARG(3) = 0x08AD80D4u;
    t5 = set_reg(c, R_T5, ARG(2) << (t6 & 31));
    v1 = set_reg(c, R_V1, ARG(3) + 0x16);
    ARG(2) = t5 & 0xFFFF;
    ARG(3) = 0xB;
    t9 = set_reg(c, R_T9, *H(v1));
    for (;;) {
        t8 = set_reg(c, R_T8, ARG(2) < t9);
        v1 = set_reg(c, R_V1, v1 - 2);
        if (t8 == 0) { f_089EEE3C(c); return; }
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t5 = get_reg(c, R_T5); t6 = get_reg(c, R_T6); t7 = get_reg(c, R_T7); t8 = get_reg(c, R_T8); t9 = get_reg(c, R_T9);
        ARG(3) -= 1;
        if ((int32_t)ARG(3) < 0) break;
        t9 = set_reg(c, R_T9, *H(v1));
    }
    f_089EED98(c);
    v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t5 = get_reg(c, R_T5); t6 = get_reg(c, R_T6); t7 = get_reg(c, R_T7); t8 = get_reg(c, R_T8); t9 = get_reg(c, R_T9);
}


void f_089EF5C0(Cpu *c);

/* (n): a checked sequence slot release (0x089EF5C0): 0x80450001 before the voice library
 * starts. */
SFA_FUNC(089EE288, checked_seq_release) {
    c->r[3] = 0x08AE0000u;
    uint32_t st = *W(0x08AD80D0u);
    frame_alloc(c, 0x10);
    RETURN(0x80450000u);
    frame_keep_ra(c, 0);
    ARG(1) = 0x80450001u;
    if (st != 0xFFFFFFFFu) { call(c, f_089EF5C0, 0x089EE2B0u); ARG(1) = RESULT; }
    set_return_address(c, *W(frame_at(c, 0)));
    RETURN(ARG(1));
    frame_free(c, 0x10);
}


void f_089F2570(Cpu *c);

/* (): the voice state (0x08AD80D0, -1 before the sound library starts): 0 when not started,
 * else 0x089F2570's answer. */
SFA_FUNC(089EDE5C, voice_state_query) {
    c->r[3] = 0x08AE0000u;
    ARG(2) = *W(0x08AD80D0u);
    frame_alloc(c, 0x10);
    ARG(1) = 0xFFFFFFFFu;
    frame_keep_ra(c, 0);
    ARG(0) = 0;
    if (ARG(2) != ARG(1)) {
        call(c, f_089F2570, 0x089EDE80u);
        ARG(0) = RESULT;
    }
    set_return_address(c, *W(frame_at(c, 0)));
    RETURN(ARG(0));
    frame_free(c, 0x10);
}


void f_089EDEF8(Cpu *c);
void f_089EE3DC(Cpu *c);
void f_089EE454(Cpu *c);
void f_089EE4CC(Cpu *c);
void f_089EE544(Cpu *c);
void f_089EF7D8(Cpu *c);
void f_089EF9B8(Cpu *c);
void f_089EFB5C(Cpu *c);
void f_089EFCA0(Cpu *c);
void f_089F1E24(Cpu *c);

/* A sound library entry: before the library starts (voice state 0x08AD80D0 -1) it fails with
 * 0x80450001; else the worker runs in a 0x10 frame that its tail pops. */
static void sound_guarded(Cpu *c, void (*work)(Cpu *), uint32_t ra, void (*tail)(Cpu *)) {
    c->r[3] = 0x08AE0000u;
    c->r[8] = *W(0x08AD80D0u);
    c->r[29] -= 0x10;
    RETURN(0x80450000u);
    ARG(3) = 0xFFFFFFFFu;
    *W(c->r[29]) = c->r[31];
    ARG(2) = 0x80450001u;
    if (c->r[8] == ARG(3)) {
        c->r[31] = *W(c->r[29]);
        RETURN(ARG(2));
        c->r[29] += 0x10;
        return;
    }
    c->r[31] = ra; work(c);
    tail(c);
}

SFA_FUNC(089EDED0, sound_guarded_1e24) { sound_guarded(c, f_089F1E24, 0x089EDEF8u, f_089EDEF8); }

SFA_FUNC(089EE3B4, sound_guarded_f7d8) { sound_guarded(c, f_089EF7D8, 0x089EE3DCu, f_089EE3DC); }

SFA_FUNC(089EE42C, sound_guarded_f9b8) { sound_guarded(c, f_089EF9B8, 0x089EE454u, f_089EE454); }

SFA_FUNC(089EE4A4, sound_guarded_fb5c) { sound_guarded(c, f_089EFB5C, 0x089EE4CCu, f_089EE4CC); }

SFA_FUNC(089EE51C, sound_guarded_fca0) { sound_guarded(c, f_089EFCA0, 0x089EE544u, f_089EE544); }



void f_089ECB18(Cpu *c);

/* (slot, mode): a sequence slot's call 0x089ECB18 (mode 0 / 1) for a slot in use (+1 of its
 * 0x68-byte entry at 0x08E74534): 0x80540011 past the slot count 0x08E74508, 0x8054000A for a
 * bad mode, 0x80540012 for an empty slot. */
SFA_FUNC(089F1E24, sequence_slot_call) {
    uint32_t t0 = get_reg(c, R_T0), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3), t4 = get_reg(c, R_T4);
    set_reg(c, R_V1, 0x08E70000u);
    ARG(3) = *W(0x08E74508u);
    RETURN(0x80540000u);
    frame_alloc(c, 0x10);
    t0 = set_reg(c, R_T0, ARG(0) < ARG(3));
    frame_keep_ra(c, 0);
    ARG(3) = 0x80540011u;
    RETURN(ARG(1) < 2);
    if (t0 != 0) {
        t0 = set_reg(c, R_T0, 0x80540000u);
        ARG(3) = 0x8054000Au;
        if (RESULT != 0) {
            set_reg(c, R_T7, 0x68);
            int64_t m = (int64_t)(int32_t)ARG(0) * 0x68;
            c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
            set_reg(c, R_T5, 0x08E70000u);
            t4 = set_reg(c, R_T4, 0x08E74534u);
            set_reg(c, R_T6, 0x80540000u);
            t3 = set_reg(c, R_T3, c->lo);
            ARG(2) = t3 + t4;
            t2 = set_reg(c, R_T2, (uint32_t)S8(ARG(2) + 1));
            ARG(3) = 0x80540012u;
            if (t2 != 0) {
                call(c, f_089ECB18, 0x089F1E84u);
                ARG(3) = RESULT;
            }
        }
    }
    set_return_address(c, *W(frame_at(c, 0)));
    RETURN(ARG(3));
    frame_free(c, 0x10);
}


void f_089ECBBC(Cpu *c);

/* (): the sequence slots in use: 0x089ECBBC's mask without the bits (+0) of the empty slots
 * (+1 clear) among the 0x08E74508 slots of 0x08E74534; 0 before the library starts
 * (0x08AD81EC -1). */
SFA_FUNC(089F2570, sequence_busy_mask) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3), t4 = get_reg(c, R_T4);
    v1 = set_reg(c, R_V1, 0x08AE0000u);
    ARG(2) = *W(0x08AD81ECu);
    frame_alloc(c, 0x10);
    ARG(1) = 0xFFFFFFFFu;
    frame_keep_ra(c, 0);
    ARG(0) = 0;
    if (ARG(2) != ARG(1)) {
        call(c, f_089ECBBC, 0x089F2594u);
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3); t4 = get_reg(c, R_T4);
        ARG(0) = 0x08E70000u;
        ARG(2) = RESULT;
        RETURN(*W(0x08E74508u));
        v1 = get_reg(c, R_V1); t0 = get_reg(c, R_T0); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3); t4 = get_reg(c, R_T4);
        ARG(1) = 0;
        if (RESULT != 0) {
            t0 = set_reg(c, R_T0, 0x08E70000u);
            v1 = set_reg(c, R_V1, 0x08E74534u);
            ARG(3) = RESULT;
            t0 = set_reg(c, R_T0, 1);
            do {
                t1 = set_reg(c, R_T1, (uint32_t)S8(v1 + 1));
                ARG(1)++;
                ARG(0) = ARG(1) < ARG(3);
                if (t1 == 0) {
                    t4 = set_reg(c, R_T4, *B(v1));
                    t3 = set_reg(c, R_T3, t0 << (t4 & 31));
                    t2 = set_reg(c, R_T2, ~t3);
                    ARG(2) &= t2;
                }
                v1 = set_reg(c, R_V1, v1 + 0x68);
            } while (ARG(0) != 0);
        }
        ARG(0) = ARG(2);
    }
    set_return_address(c, *W(frame_at(c, 0)));
    RETURN(ARG(0));
    frame_free(c, 0x10);
}


void f_089ED9B0(Cpu *c);
void f_089EE850(Cpu *c);
void f_089F1C68(Cpu *c);

/* The voice stop loop (s0 the voice, s2 the mask, s1 the library base, t1 the count at
 * +16512): every later voice whose mask bit is set stops (0x089ED9B0, then 0x089F1C68); the
 * end goes on at 0x089EE850 with a0 the voice. */
SFA_FUNC(089EE8B4, voice_stop_loop) {
    for (;;) {
        c->r[16]++;
        c->r[8] = c->r[16] < c->r[9];
        ARG(3) = c->r[18] >> (c->r[16] & 31);
        if (c->r[8] == 0) break;
        ARG(2) = ARG(3) & 1;
        ARG(0) = c->r[16];
        ARG(1) = 0;
        if (ARG(2) != 0) {
            call(c, f_089ED9B0, 0x089EE8D4u);
            ARG(0) = c->r[16];
            call(c, f_089F1C68, 0x089EE8DCu);
        }
        c->r[9] = *W(c->r[17] + 16512);
    }
    ARG(0) = c->r[16];
    f_089EE850(c);
}


void f_089ED9B0(Cpu *c);
void f_089EE850(Cpu *c);
void f_089EE8B4(Cpu *c);
void f_089EE8E4(Cpu *c);
void f_089F1C68(Cpu *c);
void f_089F2188(Cpu *c);

/* (a0, voice, ...): a voice's sound start: 0x80540011 past the voice count 0x08E74080; else
 * 0x089EE8E4 sets it up (its error returned; the stack block at +16); when it asks for a stop
 * group (+84), 0x089F2188 gives the voices to stop, the stop loop 0x089EE8B4 runs from voice 0;
 * the end goes on at 0x089EE850. A 0x80 frame keeping s0..s2. */
SFA_FUNC(089EE7E0, voice_sound_start) {
    gaddr sp = frame_alloc(c, 0x80);
    *W(sp + 116) = get_s(c, 1);
    set_reg(c, R_T5, 0x80540000u);
    set_reg(c, R_T4, *W(0x08E74080u));
    *W(sp + 112) = get_s(c, 0);
    set_reg(c, R_V1, ARG(1) < get_reg(c, R_T4));
    *W(sp + 124) = return_address(c);
    ARG(1) = ARG(2);
    set_reg(c, R_T4, 0x80540011u);
    ARG(2) = ARG(3);
    *W(sp + 120) = get_s(c, 2);
    ARG(3) = get_reg(c, R_T0);
    set_reg(c, R_T0, get_reg(c, R_T1));
    set_reg(c, R_T1, get_reg(c, R_T2));
    set_reg(c, R_T2, get_reg(c, R_T3));
    if (get_reg(c, R_V1) == 0) goto fail;
    set_reg(c, R_T3, *W(sp + 128));
    set_reg(c, R_V1, sp + 0x10);
    *W(sp) = get_reg(c, R_V1);
    call(c, f_089EE8E4, 0x089EE838u);
    set_reg(c, R_T4, RESULT);
    if (RESULT != 0) goto fail;
    ARG(0) = *W(sp + 84);
    if (ARG(0) != 0) {
        ARG(1) = *W(sp + 88);
        call(c, f_089F2188, 0x089EE888u);
        if (RESULT != 0) {
            ARG(1) = *W(0x08E74080u);
            if (ARG(1) != 0) {
                ARG(3) = get_s(c, 2);
                ARG(2) = ARG(3) & 1;
                ARG(0) = 0;
                ARG(1) = 0;
                if (ARG(2) != 0) {
                    call(c, f_089ED9B0, 0x089EE8D4u);
                    ARG(0) = get_s(c, 0);
                    call(c, f_089F1C68, 0x089EE8DCu);
                }
                ARG(5) = *W(0x08E74080u);
                f_089EE8B4(c);
                return;
            }
        }
    }
    ARG(0) = get_s(c, 0);
    f_089EE850(c);
    return;
fail:
    set_return_address(c, *W(sp + 124));
    RETURN(get_reg(c, R_T4));
    frame_free(c, 0x80);
}
