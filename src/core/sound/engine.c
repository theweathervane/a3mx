/* The game's sound: its queue of requests served each frame, the sound's thread, and where a sound
 * file is read to by its kind.
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"

#define QUEUE    0x092D9EF0u /* 64 requests of 8 bytes: +0 what to do, +2 the sound, +4 and +6
                                what goes with it */
#define QUEUE_RD 0x092D9EECu /* the next one to serve */
#define QUEUE_WR 0x092D9EEDu /* where the next one goes */
#define SOUNDS   0x092DA0F0u

void f_08809EF0(Cpu *c); void f_089E2174(Cpu *c); void f_089E22E8(Cpu *c); void f_089E2340(Cpu *c);
void f_089E23A0(Cpu *c); void f_089E23E8(Cpu *c); void f_08809D78(Cpu *c); void f_089E203C(Cpu *c);

/* The request's sound looked up (0 for none), in r2 and r4. */
static uint32_t sound_of(Cpu *c, gaddr req, uint32_t back) {
    ARG(0) = (uint32_t)S16(req + 2);
    c->r[31] = back; f_08809EF0(c);
    ARG(0) = RESULT;
    return RESULT;
}

/* (request): one request of the first kind carried out, by the low byte of its first halfword:
   1 plays the sound (with the two bytes of +4 and the byte of +6), 2 stops it, 8 and 9 set one
   of two of its values (the byte of +4), 10 its pitch (+4). The sound engine's answer is
   returned; when it is 0 (done, or nothing to do) the queue moves on to the next request. Any
   other number, and 1, 8, 9 or 10 for a sound that is not there, answers 0x0A000001 and leaves
   the request where it is. A 0x20 frame keeping s0, s1. */
SFA_FUNC(08809C00, sound_request_do) {
    gaddr req = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 16) = s0;
    c->r[16] = req;
    uint32_t what = (uint32_t)S16(req) & 0xFF;
    *W(sp + 20) = s1;
    c->r[17] = 0x0A000001u;
    *W(sp + 24) = ra;
    if (what == 1) {
        if (sound_of(c, req, 0x08809C50u) != 0) {
            int32_t pair = S16(req + 4);
            ARG(1) = (uint32_t)(int8_t)(pair >> 8);
            ARG(2) = (uint32_t)(int8_t)(pair & 0xFF);
            ARG(3) = (uint32_t)(int8_t)S16(req + 6);
            call(c, f_089E2174, 0x08809C88u);
            c->r[17] = RESULT;
        }
    } else if (what == 2) {
        c->r[17] = 0;
        if (sound_of(c, req, 0x08809C9Cu) != 0) {
            call(c, f_089E22E8, 0x08809CB0u);
            c->r[17] = RESULT;
        }
    } else if (what == 8) {
        if (sound_of(c, req, 0x08809CC4u) != 0) {
            ARG(1) = (uint32_t)(int8_t)S16(req + 4); ARG(2) = 0;
            call(c, f_089E2340, 0x08809CE4u);
            c->r[17] = RESULT;
        }
    } else if (what == 9) {
        if (sound_of(c, req, 0x08809CF4u) != 0) {
            ARG(1) = (uint32_t)(int8_t)S16(req + 4); ARG(2) = 0;
            call(c, f_089E23A0, 0x08809D14u);
            c->r[17] = RESULT;
        }
    } else if (what == 10) {
        if (sound_of(c, req, 0x08809D24u) != 0) {
            ARG(1) = (uint32_t)S16(req + 4); ARG(2) = 0;
            call(c, f_089E23E8, 0x08809D3Cu);
            c->r[17] = RESULT;
        }
    }
    ARG(0) = 0x092E0000u;
    if (c->r[17] == 0) {
        *B(QUEUE_RD) = (uint8_t)(*B(QUEUE_RD) + 1);
        *B(QUEUE_RD) = (uint8_t)(*B(QUEUE_RD) & 0x3F);
    }
    RETURN(c->r[17]);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x20);
}

/* The queue is served: requests are carried out in turn until one cannot be yet or the queue is
   empty. By the kind in the first halfword's bits 8 to 11: 0 the first kind, 0x100 the second;
   0x400 is turned into the first kind where it stands (the sound 8 further on, and +4 moved by
   0x200 when its high byte is set, else by 0x100, 0x1EB or 0x1D9 for a low byte under 21,
   under 39, or above); a request of -1 ends the frame's serving and is passed over. Then the
   sound engine's state for the sounds' own number (their +28) is read, and one word of it kept
   at their +124. A 0x50 frame keeping s0..s6, with that state at +16. */
SFA_FUNC(08809A4C, sound_queue_serve) {
    uint32_t sv[7], ra = return_address(c);
    for (int i = 0; i < 7; i++) sv[i] = get_s(c, i);
    gaddr sp = frame_alloc(c, 0x50);
    *W(sp + 44) = sv[0];
    set_s(c, 0, 0x092E0000u);
    *W(sp + 48) = sv[1]; *W(sp + 52) = sv[2]; *W(sp + 68) = sv[6];
    set_s(c, 1, 0x092E0000u);
    *W(sp + 56) = sv[3]; *W(sp + 60) = sv[4]; *W(sp + 64) = sv[5];
    set_s(c, 3, 0x100); set_s(c, 4, 0x400); set_s(c, 5, 0xFFFFFFFFu);
    set_s(c, 2, QUEUE);
    set_s(c, 6, SOUNDS);
    *W(sp + 72) = ra;
    for (;;) {
        uint32_t rd = *B(QUEUE_RD);
        if (rd == *B(QUEUE_WR)) break;
        gaddr req = QUEUE + (rd << 3);
        ARG(1) = req;
        int32_t first = S16(req);
        ARG(2) = (uint32_t)first;
        uint32_t kind = (uint32_t)first & 0xF00;
        ARG(3) = kind;
        if (kind == 0) {
            ARG(0) = req; call(c, f_08809C00, 0x08809AC0u);
            if (RESULT != 0) break;
        } else if (kind == 0x100) {
            ARG(0) = req; call(c, f_08809D78, 0x08809AE4u);
            if (RESULT != 0) break;
        } else if (kind == 0x400) {
            *H(req) = (uint16_t)((uint32_t)first & 0xF0FF);
            *H(req + 2) = (uint16_t)(S16(req + 2) + 8);
            int32_t with = S16(req + 4);
            if ((with & 0xFF00) != 0) *H(req + 4) = (uint16_t)(with + 0x200);
            else if ((with & 0xFF) < 21) *H(req + 4) = (uint16_t)(with + 0x100);
            else if ((with & 0xFF) < 39) *H(req + 4) = (uint16_t)(with + 0x1EB);
            else *H(req + 4) = (uint16_t)(with + 0x1D9);
        } else if (first == -1) {
            *B(QUEUE_RD) = (uint8_t)(rd + 1);
            *B(QUEUE_RD) = (uint8_t)(*B(QUEUE_RD) & 0x3F);
            break;
        }
    }
    set_s(c, 0, *W(SOUNDS + 28));
    ARG(1) = sp + 0x10; ARG(0) = get_s(c, 0);
    call(c, f_089E203C, 0x08809B90u);
    if (RESULT == 0) {
        ARG(0) = *W(sp + 40);
        *W(SOUNDS + 124) = ARG(0);
    }
    for (int i = 0; i < 7; i++) set_s(c, i, sv[i]);
    set_return_address(c, ra); frame_free(c, 0x50);
}

/* ---- the sound's thread and its memory ---- */

#define MUSIC_BANKS 0x08D52380u /* 0xA414 bytes a bank: +0 and +4 its two pieces, +8 its number
                                   in the engine, then 128 sequences of 0x148 bytes from +0,
                                   each with its data at +20 and its number at +24 */

void f_089E5838(Cpu *c); void f_089E5A2C(Cpu *c); void f_089EDC8C(Cpu *c); void f_089EB528(Cpu *c);
void f_089EB878(Cpu *c); void f_089EE210(Cpu *c); void f_089E0540(Cpu *c); void f_089E04EC(Cpu *c);
void f_089ED540(Cpu *c);
void hle_sceKernelDelayThread(Cpu *c); void hle_sceKernelExitDeleteThread(Cpu *c);

/* The sound's thread: while the sound runs (the word at 0x08E692B0), each turn the requests are
   carried out, the voices kept up, and one tick of the engine written to a quarter of one of
   the two output buffers (0x1000 bytes each from 0x08E67200); every fourth turn the buffer goes
   out at the effects' volume (the byte at 0x08AD80C0 as a part of 0x8000 over 15, both sides)
   and the other buffer is used. When the sound stops the output is waited for and the thread
   ends and is deleted. A 0x40 frame keeping s0..s7. */
SFA_FUNC(089E5BEC, sound_thread) {
    uint32_t sv[8], ra = return_address(c);
    for (int i = 0; i < 8; i++) sv[i] = get_s(c, i);
    gaddr sp = frame_alloc(c, 0x40);
    *W(sp + 36) = sv[5];
    set_s(c, 5, 0x08E70000u);
    *W(sp + 44) = sv[7];
    set_s(c, 7, 0);
    *W(sp + 16) = sv[0]; *W(sp + 20) = sv[1]; *W(sp + 24) = sv[2]; *W(sp + 28) = sv[3];
    *W(sp + 32) = sv[4]; *W(sp + 40) = sv[6]; *W(sp + 48) = ra;
    set_s(c, 6, 0);
    if (*W(0x08E692B0u) != 0) {
        set_s(c, 3, 0x08E67200u);
        set_s(c, 2, 4);
        set_s(c, 0, 0xF);
        set_s(c, 1, 0x08AE0000u);
        do {
            call(c, f_089E5838, 0x089E5C44u);
            call(c, f_089E5A2C, 0x089E5C4Cu);
            set_s(c, 4, get_s(c, 6) << 12);
            call1(c, get_s(c, 4) + (get_s(c, 7) << 10) + get_s(c, 3), f_089EDC8C, 0x089E5C68u);
            set_s(c, 7, get_s(c, 7) + 1);
            if (get_s(c, 7) == get_s(c, 2)) {
                DIV(c, (uint32_t)*B(0x08AD80C0u) << 15, get_s(c, 0));
                set_s(c, 7, 0);
                ARG(3) = get_s(c, 4) + get_s(c, 3);
                ARG(0) = 0;
                ARG(1) = c->lo;
                ARG(2) = c->lo;
                call(c, f_089EB528, 0x089E5C9Cu);
                set_s(c, 6, get_s(c, 6) ^ (1));
            }
        } while (*W(0x08E692B0u) != 0);
    }
    for (;;) {
        call1(c, 0, f_089EB878, 0x089E5CB4u);
        if ((int32_t)RESULT <= 0) break;
        call1(c, 0x3E8, hle_sceKernelDelayThread, 0x089E5CC4u);
    }
    call1(c, 0, hle_sceKernelExitDeleteThread, 0x089E5CD4u);
    RETURN(0);
    for (int i = 0; i < 8; i++) set_s(c, i, sv[i]);
    set_return_address(c, ra); frame_free(c, 0x40);
}

/* (bank, sequence, size): memory for a sequence's file: the sequence's slot (0 to 127) in the
   music bank has what it held let go (its number in the engine, then its data), and memory of
   the size is taken for it. The memory is returned, or 0 for a sequence past 127. A 0x20 frame
   keeping s0, s1. */
SFA_FUNC(089E2AA0, sequence_memory_take) {
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 20) = s1;
    int32_t seq_n = (int8_t)ARG(1);
    int32_t bank_n = (int8_t)ARG(0);
    c->r[17] = (uint32_t)seq_n;
    *W(sp + 16) = s0; *W(sp + 24) = ra;
    c->r[16] = ARG(2);
    RETURN(0);
    if (seq_n < 128) {
        int64_t m = (int64_t)bank_n * 0xA414;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        gaddr seq = MUSIC_BANKS + c->lo + (uint32_t)seq_n * 0x148;
        c->r[17] = seq;
        if (*W(seq + 20) != 0) {
            call1(c, *W(seq + 24), f_089EE210, 0x089E2B30u);
            ARG(0) = *W(seq + 20);
            *W(seq + 24) = 0;
            call(c, f_089E0540, 0x089E2B3Cu);
            *W(seq + 20) = 0;
        }
        call1(c, c->r[16], f_089E04EC, 0x089E2B48u);
        *W(seq + 20) = RESULT;
    }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x20);
}

/* One of a music bank's two pieces is given new memory: when the piece is there already the
   whole bank is let go first (its number in the engine, both pieces, and every sequence's
   number). */
static void bank_piece_take(Cpu *c, uint32_t piece, uint32_t back) {
    int64_t m = (int64_t)(int32_t)c->r[19] * 0xA414;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[18] = MUSIC_BANKS;
    c->r[17] = c->lo;
    gaddr bank = c->lo + MUSIC_BANKS;
    c->r[19] = bank;
    if (*W(bank + piece) != 0) {
        c->r[20] = c->r[17];
        call1(c, *W(bank + 8), f_089ED540, back);
        ARG(0) = *W(bank);
        *W(bank + 8) = 0;
        c->r[31] = back + 0xC; f_089E0540(c);
        ARG(0) = *W(bank + 4);
        *W(bank) = 0;
        c->r[31] = back + 0x18; f_089E0540(c);
        *W(bank + 4) = 0;
        c->r[18] = bank;
        for (c->r[17] = 0; (int32_t)c->r[17] < 128; c->r[17]++, c->r[18] += 0x148) {
            if (*W(c->r[18] + 20) == 0) continue;
            call1(c, *W(c->r[18] + 24), f_089EE210, back + 0x38);
            *W(c->r[18] + 24) = 0;
        }
    }
    call1(c, c->r[16], f_089E04EC, back + 0x54);
    *W(bank + piece) = RESULT;
}

/* (kind, number, size, piece): where a sound file's piece is to be read to, 0 for nowhere. For
   "SMPB" (a music bank's samples) piece 0 or 1 of the bank gets memory of the size. For "SOSB"
   (the effects) piece 0 is the effects bank's own record (0x1204 bytes each from 0x08ACCEE0)
   when the size is under 4096, and piece 1 the place the table at 0x08ACCEB0 gives, when the
   size is under what it allows. A 0x30 frame keeping s0..s4. */
SFA_FUNC(089E2E28, sound_file_place) {
    uint32_t sv[5], ra = return_address(c);
    for (int i = 0; i < 5; i++) sv[i] = c->r[16 + i];
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 28) = sv[3];
    int32_t tag = (int32_t)ARG(0);
    int32_t number = (int8_t)ARG(1);
    int32_t piece = (int8_t)ARG(3);
    set_s(c, 3, (uint32_t)number);
    ARG(1) = (uint32_t)tag;
    ARG(0) = (uint32_t)piece;
    RETURN(0);
    *W(sp + 16) = sv[0]; *W(sp + 20) = sv[1]; *W(sp + 24) = sv[2]; *W(sp + 32) = sv[4];
    *W(sp + 36) = ra;
    int32_t size = (int32_t)ARG(2);
    set_s(c, 0, (uint32_t)size);
    if (tag == 0x42504D53) {
        if (piece == 0) bank_piece_take(c, 0, 0x089E2F00u);
        else if (piece == 1) bank_piece_take(c, 4, 0x089E2F88u);
    } else if (tag == 0x42534F53) {
        if (piece == 0) {
            if (size < 4096) RETURN(0x08ACCEE0u + (uint32_t)number * 0x1204);
        } else if (piece == 1) {
            gaddr entry = 0x08ACCEB0u + ((uint32_t)number << 3);
            set_s(c, 3, entry);
            if (size < (int32_t)*W(entry + 4)) RETURN(*W(entry));
        }
    }
    for (int i = 0; i < 5; i++) c->r[16 + i] = sv[i];
    set_return_address(c, ra); frame_free(c, 0x30);
}

#include "../guest_mem.h"
#define TAG_SMPB 0x42504D53u /* the four letters as the code compares them, as one number */
#define TAG_RMPB 0x42504D52u
#define TAG_SOSB 0x42534F53u
#define TAG_PPHD 0x44485050u

void f_089ED490(Cpu *c);
void f_089EDAC0(Cpu *c);
void f_089E2B60(Cpu *c);



/* A music bank's record (0xA414 bytes at 0x08D52380 for each bank) with both its pieces (+0 and
   +4) there is entered (the number kept at +8), and each of its 128 sequences that has data
   (+20 of its 0x148 bytes) is loaded for it (the answer at +24). The two callers differ only in
   the registers they keep things in and the places they return to. */
static void music_bank_enter(Cpu *c, gaddr bank, uint32_t back_enter, uint32_t back_load, int list_in_s3) {
    ARG(0) = bank + 0xC; ARG(1) = *W(bank); ARG(2) = *W(bank + 4);
    c->r[31] = back_enter; f_089ED490(c);
    *W(bank + 8) = RESULT;
    gaddr seq = bank;
    for (uint32_t i = 0; i < 128; i++, seq += 0x148) {
        c->r[17] = i; c->r[18] = seq;
        if (list_in_s3) c->r[19] = seq + 0x1C; else c->r[20] = seq + 0x1C;
        uint32_t data = *W(seq + 20);
        if (data == 0) continue;
        ARG(0) = seq + 0x1C; ARG(1) = data; ARG(2) = *W(bank + 8);
        c->r[31] = back_load; f_089EDAC0(c);
        *W(seq + 24) = RESULT;
    }
}

/* (request, tag, bank): a piece of a bank has been read. For the tag "SMPB" (the samples), unless
   the piece itself starts with those letters, the music bank is entered once both its pieces are
   there. For "SOSB" with a piece that starts "PPHD" and a size (request + 8) below 4096, the
   effects bank (0x1204 bytes each from 0x08ACCEE0) gets its table: the count from the chunk the
   bank's +24 leads to (its +20 less +16, plus one) at +4096, and each effect's place (the chunk's
   +8 bytes apart, from its +32) from +4100. Last, the request's own routine (+12, unless it is 0
   or -1) is called with its +16. Returns 0. A 0x30 frame keeping s0..s5. */
SFA_FUNC(089E2B60, bank_piece_loaded) {
    gaddr req = ARG(0);
    int32_t tag = (int32_t)ARG(1);
    int32_t bank_n = (int8_t)ARG(2);
    uint32_t sv[7];
    for (int i = 0; i < 6; i++) sv[i] = c->r[16 + i];
    sv[6] = return_address(c);
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 16) = sv[0]; *W(sp + 32) = sv[4]; *W(sp + 20) = sv[1]; *W(sp + 24) = sv[2];
    *W(sp + 28) = sv[3]; *W(sp + 36) = sv[5]; *W(sp + 40) = sv[6];
    set_s(c, 0, req);
    set_s(c, 4, (uint32_t)bank_n);
    if (tag == (int32_t)TAG_SMPB) {
        int32_t head = (int32_t)*W(*W(req + 4));
        if (head != (int32_t)TAG_SMPB) {
            int64_t m = (int64_t)bank_n * 0xA414;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            gaddr bank = 0x08D52380u + c->lo;
            if (head == (int32_t)TAG_PPHD) {
                set_s(c, 4, bank);
                if (*W(bank) != 0 && *W(bank + 4) != 0) music_bank_enter(c, bank, 0x089E2C58u, 0x089E2C84u, 1);
            } else {
                set_s(c, 3, bank);
                set_s(c, 4, *W(bank + 4));
                if (*W(bank + 4) != 0 && *W(bank) != 0) {
                    set_s(c, 5, c->lo);
                    music_bank_enter(c, bank, 0x089E2CE8u, 0x089E2D14u, 0);
                }
            }
        }
    } else if (tag == (int32_t)TAG_SOSB) {
        int32_t head = (int32_t)*W(*W(req + 4));
        if (head == (int32_t)TAG_PPHD && (int32_t)*W(req + 8) < 4096) {
            gaddr bank = 0x08ACCEE0u + (uint32_t)bank_n * 0x1204;
            gaddr chunk = bank + *W(bank + 24);
            int32_t count = (int32_t)(*W(chunk + 20) - *W(chunk + 16) + 1);
            *W(bank + 4096) = (uint32_t)count;
            for (int32_t i = 0; i < count; i++) {
                int64_t m = (int64_t)(int32_t)*W(chunk + 8) * i;
                c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
                *W(bank + 4 * (uint32_t)i + 4100) = chunk + 0x20 + c->lo;
            }
        }
    }
    uint32_t fn = *W(req + 12);
    if (fn != 0 && fn != 0xFFFFFFFFu) {
        ARG(1) = fn;
        ARG(0) = *W(req + 16); set_return_address(c, 0x089E2E00u);
        rt_call_indirect(c, fn);
    }
    RETURN(0);
    for (int i = 0; i < 6; i++) c->r[16 + i] = sv[i];
    set_return_address(c, sv[6]); frame_free(c, 0x30);
}


/* The end of a routine (s0..s4 kept, 0x30 frame): for s0 below 4096, the s3-th record (4612 bytes
 * each) at 0x08ACCEE0 returned; else v0 as it is. */
SFA_FUNC(089E3010, tail_record_by_s3) {
    ARG(0) = (int32_t)c->r[16] < 4096;
    int small = ARG(0) != 0;
    ARG(0) = c->r[19] << 2;
    if (small) {
        ARG(1) = ARG(0);
        ARG(0) <<= 7;
        ARG(1) += ARG(0);
        ARG(0) <<= 3;
        RETURN(ARG(1) + ARG(0));
        ARG(0) = 0x08ACCEE0u;
        c->r[2] += ARG(0);
    }
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



/* The end of a lookup (s0..s4 kept, 0x30 frame): when a0 is below 2 and s0 is below the limit of
 * entry s3 of the table of pairs at 0x08ACCEB0, the answer (v0) is that entry's value. */
SFA_FUNC(089E2FFC, tail_pair_ceb0) {
    ARG(0) = (int32_t)ARG(0) < 2;
    int low = ARG(0) != 0;
    ARG(0) = 0x08AD0000u;
    if (low) {
        c->r[19] <<= 3;
        ARG(0) = 0x08ACCEB0u;
        c->r[19] += ARG(0);
        ARG(0) = *W(c->r[19] + 4);
        ARG(0) = (int32_t)c->r[16] < (int32_t)ARG(0);
        if (ARG(0) != 0) RETURN(*W(c->r[19]));
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_089ED490(Cpu *c);
void f_089EDAC0(Cpu *c);

/* (tail, s0 a request, s4 a bank number): bank s4 of the 0xA414-byte banks at 0x08D52380, with both its
 * data (+0) and size (+4) set, opened by 0x089ED490 (bank + 0xC, data, size) into +8 and each of its 128
 * 0x148-byte entries with a name (+20 of the entry) found in it by 0x089EDAC0 (entry + 0x1C, name, +8)
 * into the entry's +24; then the request's callback (+12, not 0 or -1) with its +16; r2 = 0 and the
 * caller's s0..s5 and ra back and its 0x30 frame gone. */
SFA_FUNC(089E2CA4, open_bank_a414_then_callback) {
    ARG(0) = 0xA414;
    { int64_t m = (int64_t)(int32_t)c->r[20] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[18] = 0x08D52380u;
    c->r[17] = c->lo;
    c->r[19] = c->r[17] + c->r[18];
    c->r[20] = *W(c->r[19] + 4);
    if (c->r[20] != 0) {
        ARG(0) = *W(c->r[19]);
        ARG(1) = ARG(0);
        if (ARG(0) != 0) {
            c->r[21] = c->r[17];
            ARG(0) = c->r[21] + c->r[18] + 0xC;
            ARG(2) = c->r[20]; call(c, f_089ED490, 0x089E2CE8u);
            c->r[20] = c->r[18] + 0x1C;
            *W(c->r[19] + 8) = RESULT;
            c->r[17] = 0;
            c->r[18] = c->r[21] + c->r[18];
            c->r[20] = c->r[21] + c->r[20];
            do {
                ARG(0) = *W(c->r[18] + 20);
                ARG(1) = ARG(0);
                if (ARG(0) != 0) {
                    ARG(2) = *W(c->r[19] + 8);
                    ARG(0) = c->r[20]; call(c, f_089EDAC0, 0x089E2D14u);
                    *W(c->r[18] + 24) = RESULT;
                }
                c->r[17] += 1;
                c->r[18] += 0x148;
                ARG(0) = (int32_t)c->r[17] < 128;
                c->r[20] += 0x148;
            } while (ARG(0) != 0);
        }
    }
    ARG(0) = *W(c->r[16] + 12);
    ARG(1) = 0xFFFFFFFFu;
    if (ARG(0) != 0) {
        int none = ARG(0) == ARG(1);
        ARG(1) = ARG(0);
        if (!none) {
            ARG(0) = *W(c->r[16] + 16);
            rt_call_indirect(c, ARG(1));
        }
    }
    RETURN(0);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



/* (tail, a0 a count, s0 the request, s4 a bank number): with a count below the header word (the
 * request's +4) and the header 'PPHD' (0x44485050) with a size (+8) below 4096, bank s4 of the 0x1204-byte
 * banks at 0x08ACCEE0 gets its entry count (+20 - +16 + 1 of its +24 header) in +4096 and the offset of
 * each entry (its +8 stride from +0x20) from +4100; then the request's callback (+12, not 0 or -1) with
 * its +16; r2 = 0 and the caller's s0..s5 and ra back and its 0x30 frame gone. */
SFA_FUNC(089E2D34, bank_index_pphd_then_callback) {
    ARG(1) = *W(c->r[16] + 4);
    ARG(2) = ARG(0);
    ARG(0) = *W(ARG(1));
    ARG(1) = (int32_t)ARG(2) < (int32_t)ARG(0);
    int below = ARG(1) != 0;
    ARG(1) = 0x44480000u;
    if (below) {
        ARG(1) += 0x5050;
        if (ARG(0) == ARG(1)) {
            ARG(0) = (int32_t)*W(c->r[16] + 8) < 4096;
            int fits = ARG(0) != 0;
            ARG(0) = c->r[20] << 2;
            if (fits) {
                ARG(1) = ARG(0);
                ARG(0) <<= 7;
                c->r[20] = ARG(1) + ARG(0);
                ARG(0) <<= 3;
                c->r[20] += ARG(0);
                ARG(0) = 0x08ACCEE0u;
                c->r[8] = c->r[20] + ARG(0);
                ARG(1) = *W(c->r[8] + 24);
                ARG(1) = c->r[20] + ARG(1) + ARG(0);
                ARG(2) = *W(ARG(1) + 20);
                c->r[9] = *W(ARG(1) + 16);
                ARG(3) = 0;
                ARG(2) = ARG(2) - c->r[9] + 1;
                *W(c->r[8] + 4096) = ARG(2);
                c->r[8] = (int32_t)ARG(3) < (int32_t)ARG(2);
                int any = c->r[8] != 0;
                c->r[8] = ARG(0);
                if (any) {
                    ARG(0) = ARG(1) + 0x20;
                    c->r[20] += c->r[8];
                    do {
                        c->r[8] = *W(ARG(1) + 8);
                        { int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)ARG(3); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
                        ARG(3) += 1;
                        c->r[8] = (int32_t)ARG(3) < (int32_t)ARG(2);
                        c->r[9] = ARG(0) + c->lo;
                        *W(c->r[20] + 4100) = c->r[9];
                        c->r[20] += 4;
                    } while (c->r[8] != 0);
                }
            }
        }
    }
    ARG(0) = *W(c->r[16] + 12);
    ARG(1) = 0xFFFFFFFFu;
    if (ARG(0) != 0) {
        int none = ARG(0) == ARG(1);
        ARG(1) = ARG(0);
        if (!none) {
            ARG(0) = *W(c->r[16] + 16);
            rt_call_indirect(c, ARG(1));
        }
    }
    RETURN(0);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_089ED490(Cpu *c);
void f_089EDAC0(Cpu *c);

/* The bank entry's set-up after its two words were checked (r5 / r6 its first and second word): the
 * entry at 0x08D52380 + s1 opened by 0x089ED490 (its +0x0C, into +8) and its 128 0x148-byte tracks
 * (from +0x1C) each with a +20 word started by 0x089EDAC0 (into +24); rk keeps the offset, rcur walks
 * the tracks, re is the entry. */
static void bank_entry_open(Cpu *c, int re, int rk, int rcur, uint32_t ra_open, uint32_t ra_track) {
    c->r[rk] = c->r[17];
    ARG(0) = c->r[18] + 0xC + c->r[rk];
    c->r[31] = ra_open; f_089ED490(c);
    uint32_t base = c->r[18], k = c->r[rk];
    ARG(0) = base + 0x1C;
    *W(c->r[re] + 8) = RESULT;
    c->r[17] = 0;
    c->r[18] = k + base;
    c->r[rcur] = k + base + 0x1C;
    do {
        ARG(0) = *W(c->r[18] + 20);
        ARG(1) = ARG(0);
        if (ARG(0) != 0) {
            ARG(2) = *W(c->r[re] + 8);
            ARG(0) = c->r[rcur];
            c->r[31] = ra_track; f_089EDAC0(c);
            *W(c->r[18] + 24) = RESULT;
        }
        c->r[17] += 1;
        c->r[18] += 0x148;
        ARG(0) = (int32_t)c->r[17] < 128;
        c->r[rcur] += 0x148;
    } while (ARG(0) != 0);
}

/* (tail, s0 the request, s4 the bank, a0 / r5 the two versions): a bank whose version (+4 word's
 * first) is past r5 and is 'DHPP'-tagged (0x44485050), or not past a0, gets its 0xA414-byte entry
 * opened (bank_entry_open) when both its words are set; then the request's +12 callback (not 0 / -1)
 * runs with its +16; r2 0 (s0..s5 and ra back from +16, 0x30 frame). */
SFA_FUNC(089E2BDC, bank_open_then_callback) {
    ARG(2) = *W(c->r[16] + 4);
    ARG(3) = ARG(1);
    ARG(1) = *W(ARG(2));
    ARG(2) = (int32_t)ARG(3) < (int32_t)ARG(1);
    int past = ARG(2) != 0;
    ARG(0) = (int32_t)ARG(0) < (int32_t)ARG(1);
    int open_second = 0;
    if (!past) {
        if (ARG(0) == 0) { ARG(0) = 0xA414; open_second = 1; }
        else goto callback;
    } else {
        int tagged = ARG(1) == 0x44485050u;
        ARG(0) = 0xA414;
        if (!tagged) open_second = 1;
        else {
            { int64_t m = (int64_t)(int32_t)c->r[20] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
            c->r[18] = 0x08D52380u;
            c->r[17] = c->lo;
            c->r[20] = c->r[17] + c->r[18];
            ARG(0) = *W(c->r[20]);
            if (ARG(0) == 0) goto callback;
            ARG(1) = *W(c->r[20] + 4);
            ARG(2) = ARG(1);
            if (ARG(1) == 0) goto callback;
            ARG(1) = ARG(0);
            bank_entry_open(c, 20, 19, 19, 0x089E2C58u, 0x089E2C84u);
            goto callback;
        }
    }
    if (open_second) {
        { int64_t m = (int64_t)(int32_t)c->r[20] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
        c->r[18] = 0x08D52380u;
        c->r[17] = c->lo;
        c->r[19] = c->r[17] + c->r[18];
        c->r[20] = *W(c->r[19] + 4);
        if (c->r[20] == 0) goto callback;
        ARG(0) = *W(c->r[19]);
        ARG(1) = ARG(0);
        if (ARG(0) == 0) goto callback;
        ARG(2) = c->r[20];
        bank_entry_open(c, 19, 21, 20, 0x089E2CE8u, 0x089E2D14u);
    }
callback:
    ARG(0) = *W(c->r[16] + 12);
    ARG(1) = 0xFFFFFFFFu;
    if (ARG(0) != 0 && ARG(0) != ARG(1)) {
        ARG(1) = ARG(0);
        uint32_t t = ARG(1);
        ARG(0) = *W(c->r[16] + 16);
        rt_call_indirect(c, t);
    }
    RETURN(0);
    for (int k = 0; k < 6; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}



void f_089E04EC(Cpu *c);
void f_089E0540(Cpu *c);
void f_089ED540(Cpu *c);
void f_089EE210(Cpu *c);

/* (tail, s1 the index, s0 the arg, frame 0x30): the 0x08D52380 slot (0xA414 apart) is released
 * (0x089ED540, 0x089E0540 twice, its 128 0x148 entries' +24 through 0x089EE210) and reopened by
 * 0x089E04EC; s0..s4 and ra restored. */
SFA_FUNC(089E2ED0, slot_release_tail) {
    ARG(0) = 0xA414;
    { int64_t m = (int64_t)(int32_t)c->r[19] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
    c->r[18] = 0x08D52380u;
    c->r[17] = c->lo;
    c->r[19] = c->r[17] + c->r[18];
    ARG(0) = *W(c->r[19]);
    if (ARG(0) != 0) {
        ARG(0) = *W(c->r[19] + 8);
        c->r[20] = c->r[17];
        call(c, f_089ED540, 0x089E2F00u);
        ARG(0) = *W(c->r[19]);
        *W(c->r[19] + 8) = 0;
        call(c, f_089E0540, 0x089E2F0Cu);
        ARG(0) = *W(c->r[19] + 4);
        *W(c->r[19]) = 0;
        call(c, f_089E0540, 0x089E2F18u);
        *W(c->r[19] + 4) = 0;
        c->r[17] = 0;
        c->r[18] = c->r[20] + c->r[18];
        do {
            ARG(0) = *W(c->r[18] + 20);
            if (ARG(0) != 0) {
                ARG(0) = *W(c->r[18] + 24);
                call(c, f_089EE210, 0x089E2F38u);
                *W(c->r[18] + 24) = 0;
            }
            c->r[17] += 1;
            ARG(0) = (int32_t)c->r[17] < 128;
            c->r[18] += 0x148;
        } while (ARG(0) != 0);
    }
    ARG(0) = c->r[16]; call(c, f_089E04EC, 0x089E2F54u);
    *W(c->r[19]) = RESULT;
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void f_089E04EC(Cpu *c);
void f_089E0540(Cpu *c);
void f_089ED540(Cpu *c);
void f_089EE210(Cpu *c);

/* (tail, a0 the kind, s1 the index, s0 the arg, frame 0x30): kinds below 2 release the 0x08D52380
 * slot's second handle (0x089ED540, 0x089E0540 twice, its 128 entries through 0x089EE210) and reopen
 * it with 0x089E04EC; s0..s4 and ra restored. */
SFA_FUNC(089E2EBC, slot_release_tail_b) {
    ARG(0) = (int32_t)ARG(0) < 2;
    int low = ARG(0) != 0;
    ARG(0) = 0xA414;
    if (low) {
        { int64_t m = (int64_t)(int32_t)c->r[19] * (int32_t)ARG(0); c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32); }
        c->r[18] = 0x08D52380u;
        c->r[17] = c->lo;
        c->r[19] = c->r[17] + c->r[18];
        ARG(0) = *W(c->r[19] + 4);
        if (ARG(0) != 0) {
            ARG(0) = *W(c->r[19] + 8);
            c->r[20] = c->r[17];
            call(c, f_089ED540, 0x089E2F88u);
            ARG(0) = *W(c->r[19]);
            *W(c->r[19] + 8) = 0;
            call(c, f_089E0540, 0x089E2F94u);
            ARG(0) = *W(c->r[19] + 4);
            *W(c->r[19]) = 0;
            call(c, f_089E0540, 0x089E2FA0u);
            *W(c->r[19] + 4) = 0;
            c->r[17] = 0;
            c->r[18] = c->r[20] + c->r[18];
            do {
                ARG(0) = *W(c->r[18] + 20);
                if (ARG(0) != 0) {
                    ARG(0) = *W(c->r[18] + 24);
                    call(c, f_089EE210, 0x089E2FC0u);
                    *W(c->r[18] + 24) = 0;
                }
                c->r[17] += 1;
                ARG(0) = (int32_t)c->r[17] < 128;
                c->r[18] += 0x148;
            } while (ARG(0) != 0);
        }
        ARG(0) = c->r[16]; call(c, f_089E04EC, 0x089E2FDCu);
        *W(c->r[19] + 4) = RESULT;
    }
    c->r[16] = *W(c->r[29] + 16);
    c->r[17] = *W(c->r[29] + 20);
    c->r[18] = *W(c->r[29] + 24);
    c->r[19] = *W(c->r[29] + 28);
    c->r[20] = *W(c->r[29] + 32);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



SFA_FUNC(089E30F0, answer_0_089E30F0) { RETURN(0); }

