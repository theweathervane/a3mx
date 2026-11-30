/* The sound engine's voices: their settings set and read, a voice found for a new note and given its
 * settings, the voices sounding for a group, notes started on a bank's program, and the slots let go.
 *
 * The PSP code enters several of these routines part-way (their loops' ends, their tails), reading
 * what the first part left in the registers and the frame, so those stay close to the PSP code,
 * register for register; the rest reads as C.
 */
#include "../object/step.h"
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
    uint32_t ra = c->r[31];
    c->r[8] = *W(0x08E73000u);
    c->r[7] = ARG(0);
    c->r[29] -= 0x10;
    c->r[3] = 0x80420000u;
    c->r[2] = 0x08E70000u;
    c->r[6] = ARG(1);
    *W(c->r[29]) = ra;
    ARG(1) = c->r[7];
    ARG(0) = 0x08E73040u;
    c->r[7] = 0x80420100u;
    if (c->r[8] != 0) {
        c->r[31] = 0x089ECD40u; hle___sceSasSetNoise(c);
        c->r[7] = c->r[2];
    }
    c->r[2] = c->r[7];
    c->r[31] = ra; c->r[29] += 0x10;
}

/* The end of a routine: r4 is returned from a 0x30 frame that kept s0..s2. */
SFA_FUNC(089ED0F8, tail_ed0f8) {
    gaddr sp = c->r[29];
    c->r[31] = *W(sp + 44);
    c->r[18] = *W(sp + 40);
    c->r[17] = *W(sp + 36);
    c->r[16] = *W(sp + 32);
    c->r[2] = ARG(0);
    c->r[29] += 0x30;
}

/* One of the tables of slots (128 words) has the slot n let go: `not_ready` when `ready` says
   the engine is not started, `bad` for a number past `limit` or a slot that is empty, else 0. */
static void slot_release(Cpu *c, int ready, uint32_t not_ready, gaddr table, uint32_t limit, uint32_t bad) {
    uint32_t n = ARG(0);
    c->r[6] = n < limit;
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
    c->r[2] = ARG(1);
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
    uint32_t ra = c->r[31];
    c->r[8] = *W(SEQ_READY);
    c->r[29] -= 0x10;
    c->r[7] = 0xFFFFFFFFu;
    *W(c->r[29]) = ra;
    c->r[6] = 0x80450001u;
    if (c->r[8] != 0xFFFFFFFFu) {
        c->r[31] = 0x089ED9D8u; f_089F1E98(c);
        c->r[6] = c->r[2];
    }
    c->r[2] = c->r[6];
    c->r[31] = ra; c->r[29] += 0x10;
}

/* (n): the word n of the table at 0x08E74084. */
SFA_FUNC(089EDC1C, channel_value_get) {
    ARG(1) = ARG(0) << 2;
    c->r[6] = 0x08E74084u;
    c->r[3] = ARG(1) + 0x08E74084u;
    c->r[2] = *W(c->r[3]);
}

/* Three ends of the sequence's event routine. */
SFA_FUNC(089F029C, tail_f029c) {
    *W(c->r[16] + 28) = c->r[2];
    f_089F0244(c);
}
SFA_FUNC(089F0354, tail_f0354) {
    c->r[2] = ARG(1) + ARG(0);
    f_089F0358(c);
}
SFA_FUNC(089F0CB0, tail_f0cb0) {
    c->r[31] = 0x089F0CB8u; f_089ED808(c);
    c->r[31] = *W(c->r[29] + 28);
    f_089F0930(c);
}

/* A part of a voice's start: two words copied from where r6 points to where r8 does. */
SFA_FUNC(089F1974, tail_f1974) {
    c->r[2] = *W(c->r[6]);
    c->r[3] = *W(c->r[6] + 4);
    *W(c->r[8]) = c->r[2];
    *W(c->r[8] + 4) = c->r[3];
    c->r[6] = 0;
    f_089F1898(c);
}

/* A voice's byte at +`at` set (the value below 0x80): 0x80450001 before the voices are ready,
   0x80540011 for a voice that is not there, 0x8054000A for a value too large. */
static void voice_byte_set(Cpu *c, uint32_t at) {
    uint32_t voice = ARG(0), value = ARG(1);
    c->r[8] = *W(VOICES_READY);
    c->r[6] = 0x80450001u;
    if (c->r[8] != 0xFFFFFFFFu) {
        c->r[9] = *W(VOICE_COUNT);
        c->r[2] = value < 0x80;
        c->r[7] = voice < c->r[9];
        c->r[6] = 0x80540011u;
        if (c->r[7] != 0) {
            c->r[6] = 0x8054000Au;
            if (value < 0x80) {
                int64_t m = (int64_t)(int32_t)voice * 0x68;
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
                c->r[6] = 0;
                ARG(0) = c->lo + VOICES;
                *B(ARG(0) + at) = (uint8_t)value;
            }
        }
    }
    c->r[2] = c->r[6];
}

SFA_FUNC(089F25F4, voice_byte96_set) { voice_byte_set(c, 96); }
SFA_FUNC(089F265C, voice_byte97_set) { voice_byte_set(c, 97); }
SFA_FUNC(089F26C4, voice_byte98_set) { voice_byte_set(c, 98); }
SFA_FUNC(089F272C, voice_byte99_set) { voice_byte_set(c, 99); }

/* (voice, value): a voice's word at +100 set, with the same two first answers. */
SFA_FUNC(089F2794, voice_word100_set) {
    uint32_t voice = ARG(0);
    c->r[8] = *W(VOICES_READY);
    c->r[6] = 0x80450001u;
    if (c->r[8] != 0xFFFFFFFFu) {
        c->r[9] = *W(VOICE_COUNT);
        c->r[7] = voice < c->r[9];
        c->r[6] = 0x80540011u;
        if (c->r[7] != 0) {
            int64_t m = (int64_t)(int32_t)voice * 0x68;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            c->r[6] = 0;
            ARG(0) = c->lo + VOICES;
            *W(ARG(0) + 100) = ARG(1);
        }
    }
    c->r[2] = c->r[6];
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
    c->r[2] = (uint32_t)S8(v + 78);
    *W(c->r[10]) = c->r[2];
    c->r[3] = *W(v + 44);
    *W(c->r[11]) = c->r[3];
}

/* The end of a routine with a 0x80 frame. */
SFA_FUNC(089F2E40, tail_f2e40) {
    c->r[29] += 0x80;
}


#define SEQ_READY 0x08AD80D0u /* -1 until the sequences are made ready */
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
    c->r[2] = 0x80450000u;
    c->r[7] = 0xFFFFFFFFu;
    *W(c->r[29]) = ra;
    c->r[6] = 0x80450001u;
    if (c->r[8] != 0xFFFFFFFFu) {
        c->r[31] = back; fn(c);
        c->r[6] = c->r[2];
    }
    c->r[2] = c->r[6];
    c->r[31] = ra; c->r[29] += 0x10;
}

SFA_FUNC(089EDF58, voice_word100_set_checked) { when_ready(c, f_089F2794, 0x089EDF80u); }
SFA_FUNC(089EDF94, voice_byte96_set_checked) { when_ready(c, f_089F25F4, 0x089EDFBCu); }
SFA_FUNC(089EDFD0, voice_byte97_set_checked) { when_ready(c, f_089F265C, 0x089EDFF8u); }
SFA_FUNC(089EE070, voice_byte98_set_checked) { when_ready(c, f_089F26C4, 0x089EE098u); }
SFA_FUNC(089EE0AC, voice_byte99_set_checked) { when_ready(c, f_089F272C, 0x089EE0D4u); }

/* (n): the sequence in slot n let go, with the same check; the answer travels in r5 here. */
SFA_FUNC(089EE210, sequence_slot_release_checked) {
    uint32_t ra = c->r[31];
    c->r[3] = 0x08AE0000u;
    c->r[7] = *W(SEQ_READY);
    c->r[29] -= 0x10;
    c->r[2] = 0x80450000u;
    c->r[6] = 0xFFFFFFFFu;
    *W(c->r[29]) = ra;
    ARG(1) = 0x80450001u;
    if (c->r[7] != 0xFFFFFFFFu) {
        c->r[31] = 0x089EE238u; f_089EF304(c);
        ARG(1) = c->r[2];
    }
    c->r[2] = ARG(1);
    c->r[31] = ra; c->r[29] += 0x10;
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
        c->r[31] = 0x089EE71Cu; f_089EE8E4(c);
        c->r[3] = c->r[2];
        if (c->r[2] != 0) goto done;
        ARG(0) = *W(sp + 84);
        if (ARG(0) == 0) goto find;
        ARG(1) = *W(sp + 88);
        c->r[31] = 0x089EE780u; f_089F2188(c);
        c->r[17] = c->r[2];
        if (c->r[2] == 0) goto find;
        c->r[18] = 0x08E70000u;
        c->r[3] = *W(VOICE_N);
        c->r[16] = 0;
        if ((int32_t)c->r[3] <= 0) goto find;
        for (;;) {
            c->r[7] = c->r[17] >> (c->r[16] & 31);
            c->r[6] = c->r[7] & 1;
            ARG(0) = c->r[16];
            ARG(1) = 0;
            if (c->r[6] != 0) {
                c->r[31] = 0x089EE7D0u; f_089ED9B0(c);
                ARG(0) = c->r[16];
                c->r[31] = 0x089EE7D8u; f_089F1C68(c);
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
    c->r[31] = 0x089EE738u; f_089F1628(c);
    c->r[16] = c->r[2];
    c->r[2] = 0x80540000u;
    c->r[3] = 0x80540010u;
    if ((int32_t)c->r[16] >= 0) {
        ARG(0) = c->r[16];
        ARG(1) = sp + 0x10;
        c->r[31] = 0x089EE754u; f_089F1808(c);
        c->r[3] = c->r[2];
        if (c->r[2] == 0) c->r[3] = c->r[16];
    }
done:
    c->r[31] = *W(sp + 124);
    c->r[18] = *W(sp + 120);
    c->r[17] = *W(sp + 116);
    c->r[16] = *W(sp + 112);
    c->r[2] = c->r[3];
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
        c->r[6] = 0;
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
        c->r[6] = sp;
        c->r[31] = 0x089ED65Cu; f_089EEF64(c);
        c->r[6] = 0;
        if (c->r[2] != 0) { f_089ED620(c); return; }
        ARG(0) = *W(sp);
        c->r[19] = 0;
        if (*W(ARG(0)) == 0) { c->r[6] = c->r[20]; f_089ED620(c); return; }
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
        c->r[6] = sp + 4;
        ARG(0) = *W(c->r[10]);
        c->r[19]++;
        c->r[31] = 0x089ED69Cu; f_089EEEC4(c);
        c->r[3] = *W(sp + 4);
        if ((int32_t)c->r[2] >= 0 && c->r[18] >= *W(c->r[3] + 16)) {
            c->r[24] = *W(c->r[3] + 20);
            ARG(0) = c->r[16];
            c->r[6] = c->r[30];
            ARG(3) = c->r[18];
            c->r[8] = 0;
            c->r[9] = c->r[23];
            c->r[10] = c->r[21];
            c->r[11] = c->r[22];
            if (c->r[24] >= c->r[18]) {
                ARG(1) = *W(c->r[17] + *W(sp) + 16);
                c->r[17] = 1;
                c->r[31] = 0x089ED70Cu; f_089EE6FC(c);
                if ((int32_t)c->r[2] >= 0) c->r[20] |= 1u << (c->r[2] & 31);
            }
        }
layer_done:
        ARG(0) = *W(sp);
        c->r[7] = *W(ARG(0));
        if (c->r[19] >= c->r[7]) break;
    }
    c->r[6] = c->r[20];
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
    c->r[2] = 0xFFFFFFFFu;
    if (count != 0) {
        for (uint32_t i = 0; i < count; i++) {
            gaddr v = *W(list + 4 * i);
            c->r[7] = v;
            if (priority < *W(v + 88)) continue;
            *W(sp + 4 * kept) = v;
            kept++;
            if (*W(v + 4) < oldest) oldest = *W(v + 4);
        }
        c->r[12] = kept; c->r[11] = oldest;
        for (uint32_t i = 0; i < kept; i++) {
            gaddr v = *W(sp + 4 * i);
            ARG(1) = v;
            if (*W(v + 4) == oldest) { c->r[2] = *B(v); break; }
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
        ARG(1) = c->r[2];
        if (c->r[2] != 0xFFFFFFFFu) { f_089F1670(c); return; }
    }
    c->r[2] = 0x80540000u;
    ARG(1) = 0x80540010u;
    f_089F1670(c);
}

/* (priority): a voice for a new note: 0x80450001 before the voices are ready; the first free
   one (the list at 0x08E752B4, its count at 0x08E74510) when there is one; else one taken from
   a voice that is sounding. A 0x10 frame keeping s0, s1. */
SFA_FUNC(089F1628, voice_find) {
    c->r[6] = *W(VOICES_READY);
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    *W(sp) = c->r[16];
    c->r[16] = 0xFFFFFFFFu;
    *W(sp + 4) = c->r[17];
    ARG(1) = 0x80450001u;
    c->r[17] = ARG(0);
    *W(sp + 8) = c->r[31];
    if (c->r[6] == 0xFFFFFFFFu) { f_089F1670(c); return; }
    ARG(0) = *W(0x08E74510u);
    if (ARG(0) != 0) {
        c->r[6] = *W(0x08E752B4u);
        ARG(1) = *B(c->r[6]);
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
        c->r[7] = *W(VOICES_READY);
        c->r[10] = 0;
        ARG(1) = 0;
        if (c->r[7] == 0xFFFFFFFFu || group == 0 || group >= 0x80) { c->r[2] = 0; return; }
        c->r[2] = *W(VOICE_COUNT);
        c->r[8] = 0;
        if (c->r[2] == 0) { ARG(1) = 0; c->r[2] = 0; return; }
        c->r[6] = VOICES;
        c->r[9] = c->r[2];
        c->r[11] = 7; c->r[12] = 8; c->r[14] = 9; c->r[13] = 1;
    } else {
        goto next;
    }
    for (;;) {
        int32_t state = S8(c->r[6] + 1);
        ARG(1) = (uint32_t)state;
        c->r[8]++;
        c->r[7] = c->r[8] < c->r[9];
        if (state == 6 || state == 2 || state == 3 || state == 7 || state == 8 || state == 9) {
            c->r[3] = *W(c->r[6] + 84);
            if (c->r[3] == ARG(0)) c->r[10] |= 1u << (*B(c->r[6]) & 31);
        }
next:
        if (c->r[7] == 0) break;
        c->r[6] += 0x68;
    }
    ARG(1) = c->r[10];
    c->r[2] = c->r[10];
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
    c->r[7] = *W(VOICES_READY);
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    c->r[8] = voice;
    *W(sp) = c->r[16];
    c->r[6] = 0x80450001u;
    gaddr from = ARG(1);
    c->r[16] = from;
    *W(sp + 4) = c->r[31];
    if (c->r[7] == 0xFFFFFFFFu) { f_089F1898(c); return; }
    c->r[6] = 0x80540011u;
    if (voice >= *W(VOICE_COUNT)) { f_089F1898(c); return; }
    int64_t m = (int64_t)(int32_t)voice * 0x68;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    uint32_t state = (uint32_t)S8(c->lo + VOICES + 1);
    c->r[2] = state;
    c->r[6] = 0;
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
    if (state == 0) { c->r[6] = 0x80540012u; f_089F1898(c); return; }
    gaddr to;
    if (state == 2 || state == 6) {
        to = c->lo + VOICES + 0x10;
    } else {
        ARG(0) = MOVES[state].from_n; ARG(1) = MOVES[state].from_list;
        ARG(2) = MOVES[state].to_n; ARG(3) = MOVES[state].to_list;
        c->r[31] = MOVES[state].back; f_089F2928(c);
        *B(c->r[2] + 1) = MOVES[state].state;
        to = c->r[2] + 0x10;
    }
    for (uint32_t i = 0; i < 0x50; i += 4) *W(to + i) = *W(from + i);
    c->r[6] = from + 0x50;
    if (state == 2 || state == 6) {
        c->r[8] = to + 0x50;
        f_089F1974(c);
    } else {
        c->r[7] = to + 0x50;
        c->r[16] = *W(from + 0x4C);
        f_089F1910(c);
    }
}
