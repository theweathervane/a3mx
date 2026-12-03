/* The sound engine's sequences: a note on, a pitch bend and the pitch it gives a voice, a track's events
 * and controller changes, the voices' and sequences' ticks, and the engine's tick.
 *
 * The PSP code enters several of these routines part-way (their loops' ends, their tails), reading
 * what the first part left in the registers and the frame, so those stay close to the PSP code,
 * register for register; the rest reads as C.
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"


void f_089F27EC(Cpu *c); void f_089ED0F8(Cpu *c); void f_089EEC08(Cpu *c); void f_089ED71C(Cpu *c);
void f_089F06CC(Cpu *c); void f_089ED598(Cpu *c); void f_089EDC04(Cpu *c); void f_089EDF58(Cpu *c);
void f_089EDE14(Cpu *c);

/* The divisions the original does by multiplying: a signed number by 100, and unsigned ones by
   8191, 127 and 44100. */
static int32_t div100(int32_t n) {
    return (int32_t)(((int64_t)n * 0x51EB851F) >> 32 >> 5) - (n >> 31);
}
static uint32_t div8191(uint32_t n) {
    uint32_t hi = (uint32_t)(((uint64_t)n * 0x00080041u) >> 32);
    return (hi + ((n - hi) >> 1)) >> 12;
}
static uint32_t div127(uint32_t n) {
    uint32_t hi = (uint32_t)(((uint64_t)n * 0x02040811u) >> 32);
    return (hi + ((n - hi) >> 1)) >> 6;
}
static uint32_t div44100(uint32_t n) {
    return (uint32_t)(((uint64_t)n * 0xBE37C63Bu) >> 32) >> 15;
}

/* The pitch of a note with a fine tuning, from the routine at 0x089EEC08. */
static uint32_t pitch_of(Cpu *c, uint32_t a, int32_t fine_a, uint32_t note, int32_t fine, uint32_t back) {
    ARG(0) = a; ARG(1) = (uint32_t)fine_a; ARG(2) = note; ARG(3) = (uint32_t)fine;
    c->r[31] = back; f_089EEC08(c);
    return RESULT;
}

/* (voice, bend): how far the bend moves the voice's pitch: the difference between its pitch as
   it is and with the bend, times the voice's rate (+44), over 44100. A bend above 0x2000 is
   scaled by the voice's range upward (+80) and one below by its range downward (+79); none, or
   a range of 0, gives 0. The voice's settings are read into the bottom of a 0x30 frame, which
   the end closes; keeps s0..s2. */
SFA_FUNC(089ED0A8, voice_bend_pitch) {
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 40) = c->r[18];
    uint32_t bend = ARG(1);
    c->r[18] = bend;
    ARG(2) = sp + 4; ARG(3) = sp + 8; ARG(1) = sp;
    c->r[8] = sp + 0xC; c->r[9] = sp + 0x10; c->r[10] = sp + 0x14; c->r[11] = sp + 0x18;
    *W(sp + 44) = c->r[31];
    *W(sp + 36) = c->r[17];
    *W(sp + 32) = c->r[16];
    call(c, f_089F27EC, 0x089ED0E0u);
    int32_t fine = div100((int32_t)(*W(sp + 12) * 127));
    int32_t fine_a = div100((int32_t)(*W(sp + 20) * 127));
    ARG(0) = 0;
    if (bend >= 0x2001) {
        uint32_t range = *W(sp);
        if (range == 0) { f_089ED0F8(c); return; }
        uint32_t moved = div8191(((bend - 0x2000) * range) << 7);
        c->r[16] = 0x51EB851Fu;
        c->r[17] = moved + (uint32_t)fine;
        c->r[18] = moved;
        uint32_t plain = pitch_of(c, *H(sp + 16), (int16_t)fine_a, *H(sp + 8), (int16_t)fine, 0x089ED1A4u);
        c->r[18] = plain;
        uint32_t bent = pitch_of(c, *H(sp + 16), (int16_t)div100((int32_t)(*W(sp + 20) * 127)), *H(sp + 8),
                                 (int16_t)c->r[17], 0x089ED1E4u);
        ARG(0) = div44100((bent - plain) * *W(sp + 24));
        f_089ED0F8(c);
        return;
    }
    if (bend >= 0x2000) { f_089ED0F8(c); return; }
    uint32_t range = *W(sp + 4);
    if (range == 0) { f_089ED0F8(c); return; }
    c->r[17] = 0x51EB851Fu;
    uint32_t moved = (((0x2000 - bend) * range) << 7) >> 13;
    c->r[18] = moved;
    int32_t lowered = (int32_t)(moved + (uint32_t)fine);
    c->r[16] = (uint32_t)lowered;
    uint32_t plain = pitch_of(c, *H(sp + 16), (int16_t)fine_a, *H(sp + 8), (int16_t)fine, 0x089ED298u);
    c->r[18] = plain;
    int32_t whole = (int32_t)((uint32_t)lowered + ((uint32_t)(lowered >> 31) >> 25)) >> 7;
    uint32_t bent = pitch_of(c, *H(sp + 16), (int16_t)div100((int32_t)(*W(sp + 20) * 127)),
                             (*H(sp + 8) - (uint32_t)whole) & 0xFFFF,
                             (int16_t)((uint32_t)whole * 128 - (uint32_t)lowered), 0x089ED2F4u);
    ARG(0) = 0 - div44100((plain - bent) * *W(sp + 24));
    f_089ED0F8(c);
}

/* The voices in the mask (s1) from the one in s0 on: each has `level` set by the routine at
   0x089EDC04 and, when the channel (s3) has a bend (other than s4, 0x2000), the bend's pitch. */
static void note_voices_from(Cpu *c) {
    for (; c->r[16] < 0x20; c->r[16]++) {
        c->r[15] = c->r[17] >> (c->r[16] & 31);
        c->r[14] = c->r[15] & 1;
        ARG(0) = c->r[16];
        ARG(1) = c->r[18];
        if (c->r[14] == 0) continue;
        call(c, f_089EDC04, 0x089F0884u);
        c->r[24] = *W(c->r[19] + 76);
        ARG(0) = c->r[16];
        ARG(1) = c->r[24];
        if (c->r[24] == c->r[20]) continue;
        call(c, f_089ED0A8, 0x089F089Cu);
        ARG(1) = RESULT;
        ARG(0) = c->r[16];
        call(c, f_089EDF58, 0x089F08A8u);
    }
    c->r[31] = *W(c->r[29] + 36);
    f_089F06CC(c);
}

/* The rest of a note on, entered where its loop over the voices goes on. */
SFA_FUNC(089F0868, note_on_voices_rest) {
    note_voices_from(c);
}

/* (channel, note, velocity, sequence): a note on. Velocity 0 is a note off for the channel's
   group. A channel not in use does nothing. Else the two sides' volumes (the sequence's level
   times the channel's volume over 127, times its expression over 127, times the velocity over
   127) and pans (the sequence's and the channel's, less 0x40, kept in 0 to 127) are put at the
   bottom of the 0x30 frame and the note is played on the channel's program; each voice it
   started then gets its level and the channel's bend. Keeps s0..s4; the end closes the frame. */
SFA_FUNC(089F0684, sequence_note_on) {
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 24) = c->r[18];
    uint32_t velocity = ARG(2) & 0xFF;
    c->r[18] = velocity;
    gaddr seq = ARG(3);
    c->r[14] = seq;
    *W(sp + 20) = c->r[17];
    uint32_t channel = ARG(0) & 0xF;
    c->r[15] = channel;
    uint32_t note = ARG(1) & 0xFF;
    c->r[17] = note;
    *W(sp + 36) = c->r[31];
    *W(sp + 32) = c->r[20];
    *W(sp + 28) = c->r[19];
    *W(sp + 16) = c->r[16];
    gaddr ch = seq + (channel << 4);
    if (velocity == 0) {
        ARG(2) = *W(ch + 72);
        ARG(0) = channel; ARG(1) = note;
        call(c, f_089ED71C, 0x089F08C8u);
        c->r[31] = *W(sp + 36);
        f_089F06CC(c);
        return;
    }
    c->r[19] = channel << 4;
    if (((*W(seq + 44) >> channel) & 1) == 0) {
        c->r[31] = *W(sp + 36);
        f_089F06CC(c);
        return;
    }
    c->r[16] = ch;
    c->r[19] = ch + 0x40;
    uint32_t volume = *B(ch + 65), expression = *B(ch + 66), pan = *B(ch + 67);
    uint32_t side_a = (uint32_t)((int32_t)(*B(seq + 40) * volume) / 127) * expression;
    uint32_t side_b = (uint32_t)((int32_t)(*B(seq + 42) * volume) / 127) * expression;
    *B(sp + 3) = (uint8_t)MIN(MAX((int32_t)(*B(seq + 43) + pan) - 0x40, 0), 0x7F);
    *B(sp + 1) = (uint8_t)MIN(MAX((int32_t)(*B(seq + 41) + pan) - 0x40, 0), 0x7F);
    *W(sp + 4) = 0;
    *B(sp) = (uint8_t)div127(div127(side_a) * velocity);
    *B(sp + 2) = (uint8_t)div127(div127(side_b) * velocity);
    ARG(0) = (uint32_t)S8(seq + 9);
    ARG(1) = channel;
    ARG(2) = *B(ch + 64);
    ARG(3) = note;
    c->r[8] = *B(ch + 68);
    c->r[9] = sp;
    c->r[10] = *W(ch + 72);
    call(c, f_089ED598, 0x089F083Cu);
    c->r[17] = RESULT;
    if (RESULT == 0) {
        c->r[31] = *W(sp + 36);
        f_089F06CC(c);
        return;
    }
    c->r[19] = c->r[16];
    c->r[20] = 0x2000;
    c->r[16] = 0;
    note_voices_from(c);
}

/* The voices in the mask (s2) from the one in s0 on take the bend's pitch (s1 the bend); then
   0 is returned from the 0x10 frame that kept s0..s2. */
static void bend_voices_from(Cpu *c) {
    for (; c->r[16] < 0x20; c->r[16]++) {
        c->r[10] = c->r[18] >> (c->r[16] & 31);
        ARG(2) = c->r[10] & 1;
        ARG(0) = c->r[16];
        ARG(1) = c->r[17];
        if (ARG(2) == 0) continue;
        call(c, f_089ED0A8, 0x089F0E14u);
        ARG(1) = RESULT;
        ARG(0) = c->r[16];
        call(c, f_089EDF58, 0x089F0E20u);
    }
    gaddr sp = c->r[29];
    c->r[31] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    RETURN(0);
    c->r[29] += 0x10;
}

SFA_FUNC(089F0DE4, pitch_bend_voices_rest) {
    bend_voices_from(c);
}

/* (channel, low, high, sequence): a pitch bend: the two seven-bit halves make the bend (kept to
   0x3FFF), which is kept for the channel and given to every voice sounding for its group.
   Returns 0. A 0x10 frame keeping s0..s2. */
SFA_FUNC(089F0D78, sequence_pitch_bend) {
    set_reg(c, R_T1, ARG(2) & 0xFF);
    gaddr sp = frame_alloc(c, 0x10);
    set_reg(c, R_T0, ARG(1) & 0xFF);
    set_reg(c, R_V1, get_reg(c, R_T1) << 7);
    ARG(0) &= 0xF;
    *W(sp + 8) = get_s(c, 2);
    gaddr ch = ARG(3) + (ARG(0) << 4);
    ARG(2) = ch;
    *W(sp + 4) = get_s(c, 1);
    set_s(c, 1, get_reg(c, R_V1) | get_reg(c, R_T0));
    ARG(3) = 0x3FFF;
    if (get_s(c, 1) >= 0x4000) set_s(c, 1, 0x3FFF);
    *W(sp + 12) = return_address(c);
    *W(sp) = get_s(c, 0);
    *W(ch + 76) = get_s(c, 1);
    ARG(1) = *W(ch + 72);
    call(c, f_089EDE14, 0x089F0DC0u);
    set_s(c, 2, RESULT);
    set_s(c, 0, 0);
    if (RESULT == 0) {
        set_return_address(c, *W(sp + 12));
        set_s(c, 2, *W(sp + 8));
        set_s(c, 1, *W(sp + 4));
        set_s(c, 0, *W(sp));
        RETURN(0);
        frame_free(c, 0x10);
        return;
    }
    bend_voices_from(c);
}


void f_089F0244(Cpu *c); void f_089F0248(Cpu *c); void f_089F029C(Cpu *c); void f_089F0354(Cpu *c);
void f_089F0358(Cpu *c); void f_089F035C(Cpu *c); void f_089ED71C(Cpu *c); void f_089F0684(Cpu *c);
void f_089F0D78(Cpu *c); void f_089F092C(Cpu *c); void f_089F0930(Cpu *c); void f_089EDE14(Cpu *c);
void f_089EDC1C(Cpu *c); void f_089EDF94(Cpu *c); void f_089EE070(Cpu *c); void f_089EDFD0(Cpu *c);
void f_089EE0AC(Cpu *c); void f_089F0CB0(Cpu *c); void f_089F08D0(Cpu *c);

/* The two data bytes of an event are read and the routine called with (status, first, second,
   track); the status is then kept. */
static void two_byte_event(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    gaddr t = c->r[16];
    gaddr p = *W(t + 28);
    ARG(0) = c->r[17];
    ARG(3) = t;
    ARG(1) = *B(p);
    *W(t + 28) = p + 1;
    ARG(2) = *B(p + 1);
    *W(t + 28) = p + 2;
    c->r[31] = back; fn(c);
    *B(t + 8) = (uint8_t)c->r[17];
    f_089F0248(c);
}

/* (track): the track's next event is read (a byte below 0x80 means the status before is used
   again) and carried out: 0x80 note off, 0x90 note on, 0xB0 controller, 0xC0 program (kept for
   the channel), 0xE0 pitch bend; 0xA0 and 0xD0 are passed over; 0xF0 to 0xFE skip the length
   that follows (seven bits a byte); 0xFF is a meta event: 0x2F the track's end, 0x51 the tempo
   (three bytes, kept at +16), anything else skipped by its length. The ends keep the status and
   close the 0x10 frame that kept s0, s1. */
SFA_FUNC(089F01CC, track_event) {
    gaddr t = ARG(0);
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    *W(sp) = c->r[16];
    c->r[16] = t;
    c->r[8] = 0;
    *W(sp + 8) = c->r[31];
    *W(sp + 4) = c->r[17];
    gaddr p = *W(t + 28);
    c->r[17] = *B(p);
    *W(t + 28) = p + 1;
    ARG(2) = 0;
    if ((int8_t)c->r[17] >= 0) {
        *W(t + 28) = p;
        c->r[17] = *B(t + 8);
    }
    uint32_t status = c->r[17];
    uint32_t kind = status & 0xF0;
    c->r[3] = kind;
    if (kind == 0xB0) { two_byte_event(c, f_089F08D0, 0x089F04FCu); return; }
    if (kind == 0x90) { two_byte_event(c, f_089F0684, 0x089F02D0u); return; }
    if (kind == 0xE0) { two_byte_event(c, f_089F0D78, 0x089F04BCu); return; }
    if (kind == 0x80) {
        p = *W(t + 28);
        ARG(0) = status & 0xF;
        *W(t + 28) = p + 2;
        ARG(1) = *B(p);
        ARG(2) = *W(t + (ARG(0) << 4) + 72);
        call(c, f_089ED71C, 0x089F0284u);
        *B(t + 8) = (uint8_t)status;
        f_089F0248(c);
        return;
    }
    if (kind == 0xA0) { RETURN(*W(t + 28) + 2); f_089F029C(c); return; }
    if (kind == 0xD0) { RETURN(*W(t + 28) + 1); f_089F029C(c); return; }
    if (kind == 0xC0) {
        p = *W(t + 28);
        c->r[24] = *B(p);
        *W(t + 28) = p + 1;
        *B(t + ((status & 0xF) << 4) + 64) = (uint8_t)c->r[24];
        f_089F0244(c);
        return;
    }
    if (kind != 0xF0) {
        if (kind < 0x80) { f_089F0244(c); return; }
        *B(t + 8) = (uint8_t)status;
        f_089F0248(c);
        return;
    }
    if (status != 0xFF) {
        p = *W(t + 28);
        uint32_t b = *B(p);
        *W(t + 28) = p + 1;
        uint32_t length = b;
        if ((int8_t)b < 0) {
            length = b & 0x7F;
            do {
                p = *W(t + 28);
                b = *B(p);
                *W(t + 28) = p + 1;
                length = (length << 7) + (b & 0x7F);
            } while ((int8_t)b < 0);
        }
        ARG(0) = length;
        ARG(1) = *W(t + 28);
        f_089F0354(c);
        return;
    }
    p = *W(t + 28);
    uint32_t type = *B(p);
    c->r[8] = type;
    *W(t + 28) = p + 1;
    uint32_t length = *B(p + 1);
    ARG(2) = length;
    *W(t + 28) = p + 2;
    if (type == 0x51) {
        *W(t + 28) = p + 3;
        *W(t + 28) = p + 4;
        uint32_t tempo = ((uint32_t)*B(p + 2) << 16) | ((uint32_t)*B(p + 3) << 8) | *B(p + 4);
        *W(t + 28) = p + 5;
        *W(t + 16) = tempo;
        f_089F035C(c);
        return;
    }
    RETURN(*W(t + 28) + length);
    f_089F0358(c);
}

/* A number over 127 the way the original works it out, without and with the step that makes
   it right for numbers below 0. */
static uint32_t over127(int32_t n) {
    return (uint32_t)(((int32_t)(((int64_t)n * (int32_t)0x81020409u) >> 32) + n) >> 6);
}

/* A controller's change given to the voices of the channel's group (the mask in s3) from the
   one in s1 on. With `pan` each voice's two pans are set again from the sequence's and the
   channel's (s4 the channel); otherwise each voice's two levels: its own level (from the
   routine at 0x089EDC1C) times the sequence's, the channel's volume and its expression (s5 the
   channel), each over 127. Then the routine's end. */
static void controller_voices_from(Cpu *c, int pan, uint32_t back_level, uint32_t back_a, uint32_t back_b) {
    gaddr t = c->r[18];
    for (; c->r[17] < 0x20; c->r[17]++) {
        if (((c->r[19] >> (c->r[17] & 31)) & 1) == 0) continue;
        ARG(0) = c->r[17];
        uint32_t a, b;
        if (pan) {
            uint32_t ch_pan = *B(c->r[20] + 3);
            a = (uint32_t)MIN(MAX((int32_t)(*B(t + 41) + ch_pan) - 0x40, (int32_t)c->r[22]), (int32_t)c->r[21]);
            b = (uint32_t)MIN(MAX((int32_t)(*B(t + 43) + ch_pan) - 0x40, (int32_t)c->r[22]), (int32_t)c->r[21]);
            c->r[16] = b;
        } else {
            c->r[31] = back_level; f_089EDC1C(c);
            uint32_t level = RESULT & 0xFF;
            uint32_t volume = *B(c->r[21] + 1), expression = *B(c->r[21] + 2);
            int32_t xa = (int32_t)((over127((int32_t)(over127((int32_t)(level * *B(t + 40))) & 0xFF) * (int32_t)volume) & 0xFF) * expression);
            int32_t xb = (int32_t)((over127((int32_t)(over127((int32_t)(level * *B(t + 42))) & 0xFF) * (int32_t)volume) & 0xFF) * expression);
            a = (over127(xa) - (uint32_t)(xa >> 31)) & 0xFF;
            b = (over127(xb) - (uint32_t)(xb >> 31)) & 0xFF;
            c->r[22] = b;
            ARG(0) = c->r[17];
        }
        ARG(1) = a;
        c->r[31] = back_a;
        if (pan) f_089EDFD0(c); else f_089EDF94(c);
        ARG(0) = c->r[17];
        ARG(1) = b;
        c->r[31] = back_b;
        if (pan) f_089EE0AC(c); else f_089EE070(c);
    }
    c->r[31] = *W(c->r[29] + 28);
    f_089F0930(c);
}

SFA_FUNC(089F0998, controller_volume_rest) { controller_voices_from(c, 0, 0x089F09B4u, 0x089F0A88u, 0x089F0A94u); }
SFA_FUNC(089F0B14, controller_expression_rest) { controller_voices_from(c, 0, 0x089F0B30u, 0x089F0C04u, 0x089F0C10u); }
SFA_FUNC(089F0D20, controller_pan_rest) { controller_voices_from(c, 1, 0, 0x089F0D64u, 0x089F0D70u); }

/* (status, controller, value, track): a controller change for the status's channel:
     7 volume, 11 expression, 10 pan: kept for the channel and given to its group's voices.
     64 the channel's fifth setting (1 for a value of 127, else 0), passed to the routine at
       0x089ED808 with the group.
     99 the loop: value 0 marks its start here and makes the next data entry its count; value 1
       goes back to the start, a count of 0 always, a count of -1 with no start never, else once
       for each of the count (the start is forgotten when it runs out).
     6 data entry: the loop's count, when one is awaited.
   Returns 0. A 0x20 frame keeping s0..s6, which the ends close. */
SFA_FUNC(089F08D0, sequence_controller) {
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    uint32_t control = ARG(1) & 0xFF;
    ARG(1) = control;
    *W(sp + 8) = c->r[18];
    uint32_t value = ARG(2) & 0xFF;
    ARG(2) = value;
    gaddr t = ARG(3);
    c->r[18] = t;
    *W(sp + 28) = c->r[31];
    uint32_t channel = ARG(0) & 0xF;
    ARG(0) = channel;
    *W(sp + 24) = c->r[22]; *W(sp + 20) = c->r[21]; *W(sp + 16) = c->r[20]; *W(sp + 12) = c->r[19];
    *W(sp + 4) = c->r[17]; *W(sp) = c->r[16];
    gaddr ch = t + (channel << 4);
    if (control == 7 || control == 11 || control == 10) {
        c->r[16] = ch + 0x40;
        *B(ch + 0x40 + (control == 7 ? 1 : control == 11 ? 2 : 3)) = (uint8_t)value;
        ARG(1) = *W(ch + 72);
        c->r[31] = control == 7 ? 0x089F096Cu : control == 11 ? 0x089F0AE8u : 0x089F0CF4u;
        f_089EDE14(c);
        c->r[19] = RESULT;
        if (RESULT == 0) { f_089F092C(c); return; }
        c->r[17] = 0;
        if (control == 10) {
            c->r[20] = c->r[16];
            c->r[22] = 0;
            c->r[21] = 0x7F;
            controller_voices_from(c, 1, 0, 0x089F0D64u, 0x089F0D70u);
        } else {
            c->r[21] = c->r[16];
            c->r[20] = 0x81020409u;
            if (control == 7) controller_voices_from(c, 0, 0x089F09B4u, 0x089F0A88u, 0x089F0A94u);
            else controller_voices_from(c, 0, 0x089F0B30u, 0x089F0C04u, 0x089F0C10u);
        }
        return;
    }
    if (control == 6) {
        c->r[31] = *W(sp + 28);
        if (*B(t + 36) != 0) {
            *B(t + 37) = (uint8_t)value;
            *B(t + 36) = 0;
        }
        f_089F0930(c);
        return;
    }
    if (control == 0x40) {
        if (value == 0x7F) {
            c->r[18] = 1;
            ARG(1) = 1;
            *B(ch + 68) = 1;
        } else {
            *B(ch + 68) = 0;
            ARG(1) = 0;
        }
        ARG(2) = *W(ch + 72);
        f_089F0CB0(c);
        return;
    }
    if (control == 0x63) {
        c->r[31] = *W(sp + 28);
        if (value == 0) {
            *B(t + 36) = 1;
            *W(t + 32) = *W(t + 28);
            f_089F0930(c);
            return;
        }
        if (value == 1) {
            gaddr start = *W(t + 32);
            uint32_t count = *B(t + 37);
            if (start == 0 && (int8_t)count == -1) { f_089F0930(c); return; }
            if ((int8_t)count == 0) *W(t + 28) = start;
            else {
                *B(t + 37) = (uint8_t)(count - 1);
                if ((int8_t)(count - 1) == 0) {
                    *B(t + 37) = 0xFF;
                    *W(t + 32) = 0;
                } else *W(t + 28) = start;
            }
            f_089F092C(c);
            return;
        }
        f_089F0930(c);
        return;
    }
    if ((int32_t)control < 11) { f_089F092C(c); return; }
    c->r[31] = *W(sp + 28);
    f_089F0930(c);
}


#define SEQ_READY    0x08AD80D0u
#define VOICES_READY 0x08AD81ECu
#define SEQUENCES    0x08E74308u /* the 128 sequences' slots */
#define VOICES       0x08E74534u /* 0x68 bytes a voice: +0 its number, +1 its state, +4 its
                                    envelope's height */
#define VOICE_COUNT  0x08E74508u

void f_089ECD08(Cpu *c); void f_089ECCAC(Cpu *c); void f_089F29FC(Cpu *c); void f_089ECADC(Cpu *c);
void f_089F2BC8(Cpu *c); void f_089EC8E4(Cpu *c); void f_089ECECC(Cpu *c); void f_089ECF08(Cpu *c);
void f_089F2928(Cpu *c); void f_089F2898(Cpu *c); void f_089EF3F4(Cpu *c); void f_089F0504(Cpu *c);
void f_089F01CC(Cpu *c);

/* (voice's record): the voice's sound is set: a noise (its kind at +40) when +28 is set, else
   the sample at +32 of the size at +36. The routine's other part goes on from there. A 0x30
   frame keeping s0..s3. */
SFA_FUNC(089F29C0, voice_sound_set) {
    gaddr v = ARG(0);
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 32) = c->r[31];
    *W(sp + 28) = c->r[19]; *W(sp + 24) = c->r[18]; *W(sp + 20) = c->r[17];
    c->r[3] = *W(v + 28);
    c->r[16] = v;
    if (c->r[3] != 0) {
        ARG(0) = *B(v);
        ARG(1) = *B(v + 40);
        call(c, f_089ECD08, 0x089F2BC0u);
    } else {
        ARG(0) = *B(v);
        ARG(1) = *W(v + 32);
        ARG(2) = *W(v + 36);
        ARG(3) = 1;
        call(c, f_089ECCAC, 0x089F29F8u);
    }
    c->r[18] = *B(c->r[16]);
    f_089F29FC(c);
}

/* Every voice in one list goes to the end of another in a new state, after being let go
   (`off`) and given its sound (`sound`) as asked; the first list is then empty. The registers
   hold what the original's loops do. */
static void voices_move(Cpu *c, gaddr from_n, gaddr from, gaddr to_n, gaddr to, uint8_t state,
                        int off, int sound, uint32_t back_off, uint32_t back_sound) {
    c->r[17] = 0;
    if (*W(from_n) != 0) {
        c->r[21] = to;
        c->r[16] = from;
        c->r[20] = state;
        do {
            gaddr v = *W(c->r[16]);
            c->r[17]++;
            if (off) { ARG(0) = *B(v); c->r[31] = back_off; f_089ECADC(c); }
            if (sound) { ARG(0) = *W(c->r[16]); c->r[31] = back_sound; f_089F29C0(c); }
            uint32_t n = *W(to_n);
            v = *W(c->r[16]);
            *W(to + (n << 2)) = v;
            *W(to_n) = n + 1;
            *B(v + 1) = state;
            c->r[16] += 4;
        } while (c->r[17] < *W(from_n));
    }
    *W(from_n) = 0;
}

/* The voices' tick, in three parts the original enters separately. (output): the voices asked
   to stop are let go, those with a new note are let go and given their sound, and each moves to
   the list of its next state; the engine's own update runs, and the core produces the output
   (-1 if it fails). Then every voice has its envelope's height read, and the ones the core
   says have ended (those in states 3, 5 and 7) go back to the free list. Returns 0, or -1
   before the voices are ready. A 0x30 frame keeping s0..s8. `from`: 0 the whole routine, 1
   from the next voice (0x089F11D8), 2 from a voice's freeing with its list in r4 and r5
   (0x089F122C). */
static void voices_tick(Cpu *c, int from) {
    gaddr sp;
    if (from == 0) {
        ARG(2) = *W(VOICES_READY);
        c->r[29] -= 0x30;
        sp = c->r[29];
        *W(sp + 24) = c->r[22];
        c->r[22] = ARG(0);
        ARG(0) = 0xFFFFFFFFu;
        *W(sp + 36) = c->r[31]; *W(sp + 32) = c->r[30]; *W(sp + 28) = c->r[23];
        *W(sp + 20) = c->r[21]; *W(sp + 16) = c->r[20]; *W(sp + 12) = c->r[19];
        *W(sp + 8) = c->r[18]; *W(sp + 4) = c->r[17]; *W(sp) = c->r[16];
        if (ARG(2) == 0xFFFFFFFFu) goto done;
        voices_move(c, 0x08E7451Cu, 0x08E75434u, 0x08E74520u, 0x08E754B4u, 5, 1, 0, 0x089F0F68u, 0);
        voices_move(c, 0x08E74524u, 0x08E75534u, 0x08E74518u, 0x08E753B4u, 3, 1, 1, 0x089F0FD4u, 0x089F0FDCu);
        voices_move(c, 0x08E7452Cu, 0x08E75634u, 0x08E74528u, 0x08E755B4u, 7, 1, 1, 0x089F1048u, 0x089F1050u);
        voices_move(c, 0x08E74514u, 0x08E75334u, 0x08E74518u, 0x08E753B4u, 3, 0, 1, 0, 0x089F10B8u);
        voices_move(c, 0x08E74530u, 0x08E756B4u, 0x08E74528u, 0x08E755B4u, 7, 0, 1, 0, 0x089F1120u);
        call(c, f_089F2BC8, 0x089F1158u);
        ARG(0) = c->r[22];
        call(c, f_089EC8E4, 0x089F1160u);
        ARG(0) = 0xFFFFFFFFu;
        if ((int32_t)RESULT < 0) goto done;
        c->r[19] = 0x08E70000u;
        call(c, f_089ECECC, 0x089F1170u);
        c->r[22] = *W(VOICE_COUNT);
        c->r[18] = RESULT;
        c->r[17] = 0;
        ARG(0) = 0;
        if (c->r[22] == 0) goto done;
        c->r[16] = VOICES;
        c->r[23] = 0x08E70000u;
        c->r[20] = 5;
        c->r[22] = 0x08E70000u;
        c->r[21] = 1;
        c->r[30] = 7;
    } else {
        sp = c->r[29];
        if (from == 1) goto next;
        goto release;
    }
    for (;;) {
        ARG(0) = *B(c->r[16]);
        call(c, f_089ECF08, 0x089F11A4u);
        *W(c->r[16] + 4) = RESULT;
        if (((c->r[18] >> (*B(c->r[16]) & 31)) & 1) != 0) {
            int32_t state = S8(c->r[16] + 1);
            c->r[3] = (uint32_t)state;
            if (state == 5) { ARG(0) = 0x08E74520u; ARG(1) = 0x08E754B4u; goto release; }
            if (state == 3) { ARG(0) = 0x08E74518u; ARG(1) = 0x08E753B4u; goto release; }
            if (state == 7) { ARG(0) = 0x08E74528u; ARG(1) = 0x08E755B4u; goto release; }
        }
        c->r[11] = *W(c->r[19] + 17672);
        goto next;
release:
        ARG(2) = c->r[23] + 0x4510;
        ARG(3) = c->r[22] + 0x52B4;
        c->r[8] = c->r[17];
        call(c, f_089F2928, 0x089F123Cu);
        *B(RESULT + 1) = (uint8_t)c->r[21];
        ARG(0) = RESULT;
        call(c, f_089F2898, 0x089F1248u);
        c->r[11] = *W(c->r[19] + 17672);
next:
        c->r[17]++;
        ARG(0) = c->r[17] < c->r[11];
        if (ARG(0) == 0) break;
        c->r[16] += 0x68;
    }
    ARG(0) = 0;
done:
    c->r[31] = *W(sp + 36);
    c->r[30] = *W(sp + 32);
    c->r[23] = *W(sp + 28); c->r[22] = *W(sp + 24); c->r[21] = *W(sp + 20); c->r[20] = *W(sp + 16);
    c->r[19] = *W(sp + 12); c->r[18] = *W(sp + 8); c->r[17] = *W(sp + 4); c->r[16] = *W(sp);
    RETURN(ARG(0));
    c->r[29] += 0x30;
}

SFA_FUNC(089F0EEC, voices_tick_whole) { voices_tick(c, 0); }
SFA_FUNC(089F11D8, voices_tick_next) { voices_tick(c, 1); }
SFA_FUNC(089F122C, voices_tick_release) { voices_tick(c, 2); }

/* The sequences' tick, in three parts the original enters separately. The time one tick takes
   (the engine's samples a tick at 0x08E74304, as millionths of a second at 44100 a second) is
   taken off every playing sequence (its first byte at 1): one whose time to its next event
   (+48) is longer just waits; otherwise its events are carried out one after another, each
   followed by reading the time to the next (the track's delta, kept above 0, over the
   sequence's division at +10, times its tempo's step at +60), until one lies ahead, the
   sequence stops, or an event answers -1, which ends the tick. A 0x30 frame keeping s0..s8,
   which the end closes. `from`: 0 the whole routine, 1 from the next sequence (0x089EF3E0), 2
   from a sequence's next event (0x089EF448). */
static void sequences_tick(Cpu *c, int from) {
    gaddr sp;
    if (from == 0) {
        int64_t m = (int64_t)(int32_t)*W(0x08E74304u) * 1000000;
        c->r[29] -= 0x30;
        sp = c->r[29];
        *W(sp + 36) = c->r[31];
        uint64_t u = (uint64_t)(uint32_t)m * 0xBE37C63Bu;
        c->lo = (uint32_t)u; c->hi = (uint32_t)(u >> 32);
        *W(sp + 28) = c->r[23]; *W(sp + 24) = c->r[22]; *W(sp + 20) = c->r[21];
        *W(sp + 12) = c->r[19]; *W(sp + 4) = c->r[17]; *W(sp) = c->r[16];
        *W(sp + 32) = c->r[30];
        c->r[30] = SEQUENCES;
        *W(sp + 16) = c->r[20];
        c->r[20] = c->hi >> 15;
        *W(sp + 8) = c->r[18];
        c->r[18] = 0;
        c->r[16] = 0;
    } else {
        sp = c->r[29];
        if (from == 1) goto next;
        goto event;
    }
    for (;;) {
        c->r[10] = c->r[16] + c->r[30];
        RETURN(*W(c->r[10]));
        if (RESULT != 0 && *B(RESULT) == 1) {
            c->r[13] = 0x08E70000u;
            c->r[21] = SEQUENCES;
            c->r[19] = c->r[16] + SEQUENCES;
            c->r[23] = 1;
            c->r[22] = 0xFFFFFFFFu;
            c->r[15] = *W(c->r[19]);
            for (;;) {
                c->r[17] = c->r[16] + c->r[21];
                c->r[14] = *B(c->r[15] + 12);
                ARG(0) = c->r[15];
                if (c->r[14] != 0) {
                    call(c, f_089F0504, 0x089EF49Cu);
                    gaddr seq = *W(c->r[19]);
                    c->r[24] = seq;
                    ARG(3) = *H(seq + 10);
                    c->r[8] = (uint32_t)MAX((int32_t)(*W(seq + 16) + *W(seq + 20)), 0);
                    DIV(c, c->r[8], ARG(3));
                    if (ARG(3) == 0) rt_break(c, 0x089EF4C0u);
                    int64_t step = (int64_t)(int32_t)*W(seq + 60) * (int32_t)c->lo;
                    c->lo = (uint32_t)step; c->hi = (uint32_t)(step >> 32);
                    *W(seq + 48) = *W(seq + 48) + c->lo;
                }
event:
                c->r[3] = *W(c->r[17]);
                ARG(1) = *W(c->r[3] + 48);
                ARG(0) = c->r[3];
                if (ARG(1) >= c->r[20]) {
                    c->r[16] = ARG(1) - c->r[20];
                    *W(c->r[3] + 48) = c->r[16];
                    *B(c->r[3] + 12) = 0;
                    break;
                }
                call(c, f_089F01CC, 0x089EF464u);
                c->r[3] = *W(c->r[17]);
                c->r[17] = *B(c->r[3]);
                *B(c->r[3] + 12) = (uint8_t)c->r[23];
                if (c->r[17] == 0) break;
                if (RESULT == c->r[22]) {
                    c->r[31] = *W(sp + 36);
                    f_089EF3F4(c);
                    return;
                }
                c->r[15] = *W(c->r[19]);
            }
        }
next:
        c->r[18]++;
        c->r[19] = c->r[18] < 0x80;
        c->r[16] = c->r[18] << 2;
        if (c->r[19] == 0) break;
    }
    c->r[31] = *W(sp + 36);
    f_089EF3F4(c);
}

SFA_FUNC(089EF358, sequences_tick_whole) { sequences_tick(c, 0); }
SFA_FUNC(089EF3E0, sequences_tick_next) { sequences_tick(c, 1); }
SFA_FUNC(089EF448, sequences_tick_event) { sequences_tick(c, 2); }

/* (output): one tick of the sound engine: the sequences, then the voices into the output.
   0x80450001 before the sequences are ready, else 0. A 0x10 frame keeping s0. */
SFA_FUNC(089EDC8C, sound_engine_tick) {
    uint32_t s0 = get_s(c, 0), ra = return_address(c);
    ARG(2) = *W(SEQ_READY);
    frame_alloc(c, 0x10);
    frame_keep_s(c, 0, 0);
    set_s(c, 0, ARG(0));
    ARG(0) = 0xFFFFFFFFu;
    frame_keep_ra(c, 4);
    ARG(1) = 0x80450001u;
    if (ARG(2) != 0xFFFFFFFFu) {
        call(c, f_089EF358, 0x089EDCBCu);
        ARG(0) = get_s(c, 0);
        call(c, f_089F0EEC, 0x089EDCC4u);
        ARG(1) = 0;
    }
    RETURN(ARG(1));
    set_s(c, 0, s0); set_return_address(c, ra); frame_free(c, 0x10);
}

/* ---- the sequences' list ---- */

#define SEQUENCES_OWNER 0x08E74304u   /* u32 */

/* (i, v): sequence i gets v at +9 and its first byte cleared. Gives 0. */
SFA_FUNC(089EFED8, record_9_set) {
    gaddr seq = *W(SEQUENCES + (ARG(0) << 2));
    *B(seq + 9) = (uint8_t)ARG(1);
    *B(*W(SEQUENCES + (ARG(0) << 2))) = 0;
    RETURN(0);
}

/* (p): p kept as the sequences' owner and the 128 sequences' slots cleared. Gives 0, or -1 without p. */
SFA_FUNC(089EFE9C, records_list_start) {
    uint32_t p = ARG(0);
    if (p == 0) { RETURN(0xFFFFFFFFu); return; }
    *W(SEQUENCES_OWNER) = p;
    for (uint32_t i = 0; i < 0x80; i++) *W(SEQUENCES + 4 * i) = 0;
    RETURN(0);
}

/* ---- a track's variable-length number ---- */

/* (track): the track's next number in the sequence's variable-length form (seven bits a byte, the top
   bit saying another follows), read from its place (+28) into +60. Gives 0. */
SFA_FUNC(089F0504, track_number_read) {
    gaddr t = ARG(0);
    uint32_t b = *B(*W(t + 28));
    *W(t + 28) += 1;
    uint32_t v = b & 0x7F;
    while (b & 0x80) {
        b = *B(*W(t + 28));
        *W(t + 28) += 1;
        v = (v << 7) + (b & 0x7F);
    }
    *W(t + 60) = v;
    RETURN(0);
}

/* ---- a sequence's state ---- */

#define NO_SEQUENCE    0x80540007u

/* (i): sequence i's state (its first byte), or NO_SEQUENCE when there is none. */
SFA_FUNC(089F0040, record_state) {
    uint32_t i = ARG(0);
    gaddr seq = i < 0x81 ? *W(SEQUENCES + (i << 2)) : 0;
    RETURN(seq != 0 ? *B(seq) : NO_SEQUENCE);
}

/* (i): the same, or 0x80450001 before the engine is ready. */
SFA_FUNC(089EE594, record_state_checked) {
    if (*W(SEQ_READY) == 0xFFFFFFFFu) { RETURN(0x80450001u); return; }
    f_089F0040(c);
}

/* The end of a routine that reads a track's event (the record in s0, the event in s1, its kind
   in r8): the event is kept at +8; but the end of the track (0xFF, 0x2F) with r6 clear starts it
   again from 0x16 past its data (+4), counting its repeats (+56) down unless they are endless
   (+52 at -1), and stops it (+0) when none are left. */
SFA_FUNC(089F035C, tail_track_event) {
    gaddr t = c->r[16];
    c->r[9] = c->r[8] ^ 0x2F;
    c->r[3] = c->r[17] ^ 0xFF;
    ARG(0) = c->r[3] < 1;
    ARG(3) = c->r[9] < 1;
    c->r[8] = ARG(0) & ARG(3);
    if (c->r[8] == 0 || ARG(2) != 0) *B(t + 8) = (uint8_t)c->r[17];
    else {
        c->r[17] = *W(t + 52);
        ARG(0) = 0xFFFFFFFFu;
        if (c->r[17] != 0xFFFFFFFFu) {
            c->r[10] = *W(t + 56);
            ARG(2) = c->r[10] - 1;
            *W(t + 56) = ARG(2);
        }
        c->r[14] = *W(t + 4);
        c->r[11] = *W(t + 56);
        c->r[12] = 1;
        c->r[13] = c->r[14] + 0x16;
        *W(t + 28) = c->r[13];
        *B(t + 8) = 0xFF;
        *B(t + 12) = 1;
        *W(t + 48) = 0;
        *W(t + 60) = 0;
        if (c->r[11] == 0) *B(t) = 0;
    }
    f_089F0248(c);
}


#include "../guest_mem.h"
#define GE       0x08E69300u /* the drawing state */
#define VOICE_N  0x08E74080u /* how many voices the masks below go over */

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





/* (state, data): a sequence is loaded into the first free place of the 0x80 at 0x08E74308: its
   state is reset with the place's number and the file opened; a file that does not open leaves
   the state marked 3 and the place free. Returns the number; 0x80450001 before the list exists,
   0x80450003 without data, 0x80540004 without a state, 0x80540006 with no room, or the file's
   error. A 0x10 frame keeping s0..s2. */
SFA_FUNC(089EF238, sequence_load) {
    gaddr state = ARG(0), data = ARG(1);
    c->r[8] = *W(0x08E74304u);
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    *W(sp + 8) = c->r[18];
    ARG(3) = state;
    c->r[18] = data;
    *W(sp + 12) = c->r[31];
    *W(sp + 4) = c->r[17];
    *W(sp) = c->r[16];
    if (c->r[8] == 0) ARG(2) = 0x80450001u;
    else if (data == 0) ARG(2) = 0x80450003u;
    else if (state == 0) ARG(2) = 0x80540004u;
    else {
        gaddr slot = 0x08E74308u;
        uint32_t i = 0;
        while (i < 0x80 && *W(slot) != 0) { i++; slot += 4; }
        c->r[16] = slot; c->r[17] = i;
        if (i == 0x80) ARG(2) = 0x80540006u;
        else {
            *W(slot) = state;
            ARG(1) = i;
            ARG(0) = state; f_089F0104(c);
            ARG(1) = *W(slot);
            ARG(0) = data; f_089F0554(c);
            ARG(2) = i;
            if (RESULT != 0) {
                ARG(3) = *W(slot);
                ARG(2) = RESULT;
                *B(ARG(3)) = 3;
                *W(slot) = 0;
            }
        }
    }
    f_089EF2B0(c);
}

#include "../guest_mem.h"


void f_089E43FC(Cpu *c);
void f_089EECB8(Cpu *c);
void f_089E4408(Cpu *c); void f_089E8EE8(Cpu *c); void f_089EEC08(Cpu *c); void f_089EF4E4(Cpu *c); void f_089F0104(Cpu *c);





/* (pitch, a, key, b): the end of a routine that turns a pitch into what the volume table wants:
   the two fine values (a and b, 128 to a step) are added and carried into the key, the key less
   the pitch's base is split into an octave (twelve steps) and a step, and the three go on to the
   scaling in r6, r7 and r8 with the rounding in r10 and r11. */
SFA_FUNC(089EEC08, tail_pitch_split) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3), t4 = get_reg(c, R_T4), t5 = get_reg(c, R_T5), t6 = get_reg(c, R_T6), t7 = get_reg(c, R_T7), t8 = get_reg(c, R_T8), t9 = get_reg(c, R_T9);
    t8 = set_reg(c, R_T8, (uint32_t)(int32_t)(int16_t)ARG(1));
    t7 = set_reg(c, R_T7, (uint32_t)(int32_t)(int16_t)ARG(3));
    t5 = set_reg(c, R_T5, t7 + t8);
    t6 = set_reg(c, R_T6, (uint32_t)((int32_t)t5 >> 31));
    t1 = set_reg(c, R_T1, t6 >> 25);
    t3 = set_reg(c, R_T3, t5 + t1);
    t1 = set_reg(c, R_T1, (uint32_t)((int32_t)t3 >> 7));
    t2 = set_reg(c, R_T2, ARG(2) & 0xFFFF);
    t0 = set_reg(c, R_T0, ARG(0) & 0xFFFF);
    ARG(1) = t1 + t2;
    v1 = set_reg(c, R_V1, ARG(1) - t0);
    RETURN(0x2AAA0000u);
    t2 = set_reg(c, R_T2, (uint32_t)(int32_t)(int16_t)v1);
    t4 = set_reg(c, R_T4, 0x2AAAAAABu);
    int64_t m = (int64_t)(int32_t)t2 * (int32_t)t4;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    t9 = set_reg(c, R_T9, (uint32_t)((int32_t)t2 >> 31));
    ARG(0) = c->hi;
    t8 = set_reg(c, R_T8, (uint32_t)((int32_t)ARG(0) >> 1));
    ARG(1) = t8 - t9;
    t7 = set_reg(c, R_T7, ARG(1) << 1);
    t6 = set_reg(c, R_T6, t7 + ARG(1));
    t3 = set_reg(c, R_T3, t6 << 2);
    t0 = set_reg(c, R_T0, t2 - t3);
    t3 = set_reg(c, R_T3, t1 << 7);
    ARG(2) = (uint32_t)(int32_t)(int16_t)t0;
    RETURN(ARG(1) + 0xFFFFFFFEu);
    ARG(3) = t5 - t3;
    ARG(0) = ARG(2) < 1;
    t0 = set_reg(c, R_T0, (uint32_t)(int32_t)(int16_t)RESULT);
    t4 = set_reg(c, R_T4, ARG(3) >> 31);
    ARG(1) = ARG(0) & t4;
    t2 = set_reg(c, R_T2, ARG(2) + 0xC);
    v1 = set_reg(c, R_V1, t0 + 0xFFFFFFFFu);
    ARG(0) = ARG(3) + t3;
    int lower = (int32_t)ARG(2) < 0;
    if (!lower) {
        t3 = set_reg(c, R_T3, 0 - t0);
        if (ARG(1) != 0) lower = 1;
    }
    if (lower) {
        ARG(2) = (uint32_t)(int32_t)(int16_t)t2;
        t0 = set_reg(c, R_T0, (uint32_t)(int32_t)(int16_t)v1);
        t3 = set_reg(c, R_T3, 0 - t0);
    }
    t5 = set_reg(c, R_T5, ARG(2) + t1);
    t2 = set_reg(c, R_T2, t3 + 0xFFFFFFFFu);
    RETURN(t5 + 0xFFFFFFFFu);
    if ((int32_t)ARG(3) < 0) {
        ARG(2) = (uint32_t)(int32_t)(int16_t)RESULT;
        ARG(3) = ARG(0) + 0x80;
    }
    f_089EECB8(c);
}

/* (i, a, b, d, e, n): the i-th of the sequences listed at 0x08E74308 is started: its four bytes
   at +40 to +43 (each below 0x80), n repeats at +52 and +56, and 1 in its first byte. Returns 0;
   0x80450001 before the list exists, 0x80540007 without the sequence, 0x80540009 while it runs,
   0x80540008 for no repeats, and 0x8054000A for a byte out of range. */
SFA_FUNC(089EF4E4, sequence_start) {
    uint32_t i = ARG(0), a = ARG(1), b = ARG(2), d = ARG(3), e = c->r[8], n = c->r[9];
    uint32_t answer;
    if (*W(0x08E74304u) == 0) answer = 0x80450001u;
    else {
        gaddr slot = 0x08E74308u + (i << 2);
        ARG(0) = slot;
        gaddr p = i < 0x81 ? *W(slot) : 0;
        if (p == 0) answer = 0x80540007u;
        else if (*B(p) != 0) answer = 0x80540009u;
        else if (n == 0) answer = 0x80540008u;
        else if (!(a < 0x80) || !(b < 0x80) || !(d < 0x80) || !(e < 0x80)) answer = 0x8054000Au;
        else {
            *B(p + 40) = (uint8_t)a;
            *B(*W(slot) + 41) = (uint8_t)b;
            *B(*W(slot) + 42) = (uint8_t)d;
            *B(*W(slot) + 43) = (uint8_t)e;
            gaddr q = *W(slot);
            ARG(1) = q;
            *B(q) = 1;
            *W(q + 56) = n;
            *W(q + 52) = n;
            answer = 0;
        }
    }
    c->r[10] = answer;
    RETURN(answer);
}

/* (sequence, k): a sequence's state back to its start: stopped (4), a tempo of 1000000, its
   volumes at 0x7F and 0x40, and each of its sixteen channels (16 bytes each from +64) with the
   volume 0x7F, the pan 0x40, the bend 0x2000 and the word 0xFF000000 with k and its number.
   Returns 0. */
SFA_FUNC(089F0104, sequence_reset) {
    gaddr p = ARG(0);
    uint32_t k = ARG(1) << 8;
    *B(p + 12) = 1;
    *B(p + 42) = 0x7F;
    *B(p + 43) = 0x40;
    *B(p + 37) = 0xFF;
    *W(p + 44) = 0xFFFFFFFFu;
    *W(p + 4) = 0; *W(p + 28) = 0; *W(p + 20) = 0;
    *B(p + 9) = 0xFF;
    *W(p + 60) = 0; *W(p + 48) = 0;
    *B(p + 8) = 0xFF;
    *W(p + 52) = 0; *W(p + 56) = 0;
    *B(p + 40) = 0x7F;
    *B(p + 41) = 0x40;
    *W(p + 32) = 0;
    *B(p + 36) = 0;
    *B(p) = 4;
    *W(p + 16) = 0x000F4240u;
    ARG(1) = k;
    set_reg(c, R_T3, 0x7F); set_reg(c, R_T6, 0x40); set_reg(c, R_T5, 0x2000); set_reg(c, R_T4, 0xFF000000u);
    gaddr ch = p;
    for (uint32_t i = 0; i < 0x10; i++, ch += 0x10) {
        *W(ch + 72) = k | i | 0xFF000000u;
        *B(ch + 64) = 0;
        *B(ch + 65) = 0x7F;
        *B(ch + 66) = 0x7F;
        *B(ch + 67) = 0x40;
        *W(ch + 76) = 0x2000;
        *B(ch + 68) = 0;
    }
    set_reg(c, R_T1, ch); set_reg(c, R_T2, 0x10);
    RETURN(0);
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





/* (n): the sound's sequences are made ready: the voices, a buffer of 0x100, and the sequencer for
   n; then the 128 words at 0x08E73E80 are cleared, the 32 at 0x08E74084 set to 127, n kept at
   0x08E74080, the word at 0x08AD80D0 cleared and the 32 records of 16 bytes at 0x08E74104
   cleared. The first error is returned, or 0. A 0x10 frame keeping s0. */
SFA_FUNC(089ED320, sequences_init) {
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    *W(sp) = c->r[16];
    *W(sp + 4) = c->r[31];
    c->r[16] = ARG(0);
    f_089ED064(c);
    c->r[3] = RESULT;
    if (RESULT != 0) { f_089ED33C(c); return; }
    ARG(0) = 0x100; f_089EFE9C(c);
    ARG(0) = c->r[16]; f_089F0E28(c);
    c->r[3] = RESULT;
    if (RESULT != 0) { f_089ED33C(c); return; }
    for (uint32_t i = 0; i < 128; i++) *W(0x08E73E80u + 4 * i) = 0;
    for (uint32_t i = 0; i < 32; i++) *W(0x08E74084u + 4 * i) = 0x7F;
    ARG(1) = 0x08E70000u; ARG(0) = 0x08AE0000u;
    *W(0x08E74080u) = c->r[16];
    *W(0x08AD80D0u) = 0;
    gaddr rec = 0x08E74104u;
    for (uint32_t i = 0; i < 32; i++, rec += 0x10) {
        *W(rec + 4) = 0; *W(rec) = 0; *W(rec + 12) = 0; *W(rec + 8) = 0;
    }
    RETURN(0xFFFFFFFFu);
    c->r[3] = 0;
    f_089ED33C(c);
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



/* The two or four bytes at a, most significant first. */
static uint32_t be16(gaddr a) { return ((uint32_t)*B(a) << 8) | *B(a + 1); }

static uint32_t be32(gaddr a) { return (be16(a) << 16) | be16(a + 2); }

/* The four bytes at a as they stand, for comparing with a tag. */
static uint32_t le32(gaddr a) {
    return (uint32_t)*B(a) | ((uint32_t)*B(a + 1) << 8) | ((uint32_t)*B(a + 2) << 16) | ((uint32_t)*B(a + 3) << 24);
}

/* (data, track): a standard sequence file of one track is taken in: "MThd" with the format 0, its
   time division to the track's +10, then "MTrk" with its length to +24 and the place of its first
   event (0x16 past the start) to +28; the file itself is kept at +4. Returns 0, or 0x80540005
   for anything else. A 0x40 frame the bytes are turned round in. */
SFA_FUNC(089F0554, sequence_file_open) {
    gaddr data = ARG(0), t = ARG(1);
    gaddr sp = frame_alloc(c, 0x40);
    uint32_t answer = 0x80540005u;
    c->r[9] = t; ARG(3) = data;
    *W(sp + 48) = le32(data);
    if (*W(sp + 48) == *W(0x08A028D0u)) {
        *H(sp) = (uint16_t)be16(data + 8);
        if (*H(sp) == 0) {
            *H(sp + 16) = (uint16_t)be16(data + 12);
            *W(sp + 48) = le32(data + 14);
            if (*W(sp + 48) == *W(0x08A028D8u)) {
                *W(sp + 32) = be32(data + 18);
                *W(t + 28) = data + 0x16;
                *H(t + 10) = *H(sp + 16);
                *W(t + 24) = *W(sp + 32);
                *W(t + 4) = data;
                answer = 0;
            }
        }
    }
    c->r[8] = answer;
    RETURN(answer);
    frame_free(c, 0x40);
}


#include "../guest_mem.h"


void f_089E9C2C(Cpu *c);
void f_089E9C8C(Cpu *c);
void f_089ED808(Cpu *c);
void f_089ED8F4(Cpu *c);
void f_089EDAC0(Cpu *c);
void f_089F1FB8(Cpu *c);
void f_089E1DB4(Cpu *c); void f_089E9BFC(Cpu *c); void f_089EDF0C(Cpu *c); void f_089EF6E0(Cpu *c);





/* (i): the i-th sequence, playing or paused (1 or 2), is stopped: each of its sixteen channels
   has its holds cleared and its voices let go (by the channel's word at +72), and its state goes
   back to the start of its data, stopped. Returns 0; 0x80540007 without the sequence and
   0x8054000D for one in another state. A 0x10 frame keeping s0..s2. */
SFA_FUNC(089EF6E0, sequence_stop) {
    uint32_t i = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x10);
    *W(sp + 12) = ra; *W(sp + 8) = s2; *W(sp + 4) = s1; *W(sp) = s0;
    uint32_t answer = 0x80540007u;
    if (i < 0x81) {
        gaddr slot = 0x08E74308u + (i << 2);
        gaddr p = *W(slot);
        if (p != 0) {
            answer = 0x8054000Du;
            if ((((uint32_t)*B(p) - 1) & 0xFF) < 2) {
                c->r[18] = slot;
                for (uint32_t ch = 0; ch < 0x10; ch++) {
                    c->r[16] = ch << 4;
                    c->r[17] = ch + 1;
                    ARG(0) = ch; ARG(1) = 0; ARG(2) = *W(*W(slot) + (ch << 4) + 72);
                    f_089ED808(c);
                    ARG(0) = *W(*W(slot) + (ch << 4) + 72);
                    f_089ED8F4(c);
                }
                gaddr q = *W(slot);
                *B(q + 8) = 0xFF;
                gaddr q2 = *W(slot);
                uint32_t start = *W(q + 4);
                *B(q2 + 12) = 1;
                gaddr q3 = *W(slot);
                *W(q + 28) = start + 0x16;
                *B(q3) = 0;
                *W(q2 + 48) = 0;
                *W(q2 + 60) = 0;
                answer = 0;
            }
        }
    }
    RETURN(answer);
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; frame_free(c, 0x10);
}

#include "../guest_mem.h"
#define SOUND      0x08E69200u /* the sound's state; it begins with the music file's path */
#define OUT_READY  0x08E71C5Cu /* 1 once the output channels are reserved */
#define OUT_MAIN   0x08E72FA8u /* the main output channel's number */
#define OUT_EXTRA  0x08E72FB8u /* three more channels' numbers */

void f_089E575C(Cpu *c);
void f_089E5968(Cpu *c);
void f_089E5D04(Cpu *c);
void f_089E5ED0(Cpu *c);
void f_089E5F04(Cpu *c);
void f_089EAC54(Cpu *c);
void f_089EB3E8(Cpu *c);
void f_089ECF44(Cpu *c);
void f_089ECF90(Cpu *c);
void f_089ECFDC(Cpu *c);
void f_089ED320(Cpu *c);
void f_089ED9EC(Cpu *c);
void f_089EDF0C(Cpu *c);
void f_089F3470(Cpu *c);
void hle_sceAtracGetSecondBufferInfo(Cpu *c);
void hle_sceAtracGetSoundSample(Cpu *c);
void hle_sceAtracReleaseAtracID(Cpu *c);
void hle_sceAtracSetDataAndGetID(Cpu *c);
void hle_sceAtracSetLoopNum(Cpu *c);
void hle_sceAudioChRelease(Cpu *c);
void hle_sceAudioChReserve(Cpu *c);
void hle_sceKernelCreateEventFlag(Cpu *c);
void hle_sceKernelCreateThread(Cpu *c);
void hle_sceKernelDeleteEventFlag(Cpu *c);
void hle_sceKernelExitThread(Cpu *c);
void hle_sceKernelStartThread(Cpu *c);
void f_089E5FB8(Cpu *c); void f_089E6130(Cpu *c); void f_089E6628(Cpu *c); void f_089EAB44(Cpu *c); void f_089EAC88(Cpu *c); void f_089EB67C(Cpu *c); void f_089ED080(Cpu *c); void f_089EDC34(Cpu *c);





/* The sequences are shut down: 0x80450001 when they were never made ready, else the sound core
   is stopped (its error returned), and they are marked not ready. A 0x10 frame keeping s0,
   s1. */
SFA_FUNC(089EDC34, sequences_shutdown) {
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x10);
    *W(sp + 4) = s1;
    c->r[17] = 0x08AE0000u;
    ARG(0) = *W(SEQ_READY);
    *W(sp) = s0;
    c->r[16] = 0xFFFFFFFFu;
    c->r[3] = 0x80450001u;
    *W(sp + 8) = ra;
    if (ARG(0) != 0xFFFFFFFFu) {
        f_089ED080(c);
        c->r[3] = RESULT;
        if (RESULT == 0) {
            *W(SEQ_READY) = 0xFFFFFFFFu;
            c->r[3] = 0;
        }
    }
    RETURN(c->r[3]);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x10);
}



/* A return of v0 through register `via` (the original's move), popping a 0x10 frame with ra at
 * +0: the shared end of the checked sound and sequence calls. */
static void pop16_return(Cpu *c, int via) {
    c->r[via] = RESULT;
    c->r[31] = *W(c->r[29]);
    RETURN(c->r[via]);
    c->r[29] += 0x10;
}

/* Tail: v1 returned, s0/s1 and ra restored, the 0x10 frame popped. */
SFA_FUNC(089ED40C, tail_ed33c_end) {
    c->r[31] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    RETURN(c->r[3]);
    c->r[29] += 0x10;
}

SFA_FUNC(089EE634, record_state_end_a) { pop16_return(c, 5); }

SFA_FUNC(089EE670, record_state_end_b) { pop16_return(c, 6); }

SFA_FUNC(089EE6AC, record_state_end_c) { pop16_return(c, 6); }

SFA_FUNC(089EE6E8, record_state_end_d) { pop16_return(c, 5); }



void f_089EE6FC(Cpu *c);

/* A 0x10 frame with ra at +0 around one call. */
static void ra10_call(Cpu *c, void (*fn)(Cpu *), uint32_t back) {
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    c->r[31] = back; fn(c);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x10;
}

/* (a, b, d, e, f): 0x089EE6FC (a, b, 0xFF, d, 0, 0, e, f) / (a, b, 0xFF, 0xFF, d, 0, e, f). */
SFA_FUNC(089EDD4C, ee6fc_d) {
    uint32_t t0 = get_reg(c, R_T0);
    set_reg(c, R_T2, ARG(3));
    set_reg(c, R_T3, t0);
    ARG(3) = ARG(2);
    t0 = set_reg(c, R_T0, 0);
    ARG(2) = 0xFF;
    set_reg(c, R_T1, 0);
    ra10_call(c, f_089EE6FC, 0x089EDD70u);
}

SFA_FUNC(089EDD7C, ee6fc_ff_d) {
    uint32_t t0 = get_reg(c, R_T0);
    set_reg(c, R_T3, t0);
    set_reg(c, R_T2, ARG(3));
    t0 = set_reg(c, R_T0, ARG(2));
    ARG(3) = 0xFF;
    ARG(2) = 0xFF;
    set_reg(c, R_T1, 0);
    ra10_call(c, f_089EE6FC, 0x089EDDA0u);
}



/* The sequence slots at 0x08E74308 (129): slot n's entry, or 0 (v0 0x80540007) for a bad or
 * empty slot. */
static uint32_t seq_slot(Cpu *c, uint32_t n) {
    c->r[3] = 0x08E74308u + (n << 2);
    ARG(2) = 0x80540000u;
    RETURN(0x80540007u);
    if (!(n < 0x81)) return 0;
    c->r[3] = *W(c->r[3]);
    ARG(0) = 0x80540000u;
    return c->r[3];
}

/* (n): slot n's byte +40 / +41 / +42 / +43. */
SFA_FUNC(089EF97C, seq_slot_byte40) { uint32_t s = seq_slot(c, ARG(0)); if (s) RETURN(*B(s + 40)); }

SFA_FUNC(089EFFC8, seq_slot_byte41) { uint32_t s = seq_slot(c, ARG(0)); if (s) RETURN(*B(s + 41)); }

SFA_FUNC(089EFF8C, seq_slot_byte42) { uint32_t s = seq_slot(c, ARG(0)); if (s) RETURN(*B(s + 42)); }

SFA_FUNC(089F0004, seq_slot_byte43) { uint32_t s = seq_slot(c, ARG(0)); if (s) RETURN(*B(s + 43)); }

/* (n, v): slot n's +20 set to v; 0. */
SFA_FUNC(089EFF00, seq_slot_set20) {
    uint32_t s = seq_slot(c, ARG(0));
    if (s) { *W(s + 20) = ARG(1); RETURN(0); }
}


/* The sequence slots at 0x08E74308 (129): slot n's entry, or 0 (v0 0x80540007). */
static uint32_t seq_slot_tails539(Cpu *c, uint32_t n) {
    c->r[3] = 0x08E74308u + (n << 2);
    ARG(2) = 0x80540000u;
    RETURN(0x80540007u);
    if (!(n < 0x81)) return 0;
    c->r[3] = *W(c->r[3]);
    ARG(0) = 0x80540000u;
    return c->r[3];
}

/* (n): slot n's +16 + +20, at least 0. */
SFA_FUNC(089EFF40, seq_slot_sum) {
    uint32_t t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    uint32_t s = seq_slot_tails539(c, ARG(0));
    t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3);
    if (s) {
        t3 = set_reg(c, R_T3, *W(s + 20));
        t2 = set_reg(c, R_T2, *W(s + 16));
        t1 = set_reg(c, R_T1, t2 + t3);
        RETURN((uint32_t)((int32_t)t1 > 0 ? (int32_t)t1 : 0));
    }
}

/* (n): slot n's +44 set to -1; 0. */
SFA_FUNC(089F007C, seq_slot_44_reset) {
    uint32_t s = seq_slot_tails539(c, ARG(0));
    if (s) { *W(s + 44) = 0xFFFFFFFFu; RETURN(0); }
}

/* (n, p): slot n's half +44 into *p; 0 or 0x80540007. */
SFA_FUNC(089F00C0, seq_slot_44_get) {
    uint32_t v1 = get_reg(c, R_V1);
    uint32_t n = ARG(0);
    v1 = set_reg(c, R_V1, 0x08E74308u + (n << 2));
    RETURN(n < 0x81);
    ARG(2) = 0x80540007u;
    if (RESULT != 0) {
        v1 = set_reg(c, R_V1, *W(v1));
        RETURN(0x80540000u);
        if (v1 != 0) {
            ARG(0) = *H(v1 + 44);
            ARG(2) = 0;
            *W(ARG(1)) = ARG(0);
        }
    }
    RETURN(ARG(2));
}


/* The sequence slots at 0x08E74308 (129): slot n's entry, or 0 for a bad or empty slot. */
static uint32_t seq_slot_at(uint32_t n) {
    if (!(n < 0x81)) return 0;
    return *W(0x08E74308u + (n << 2));
}

/* (n): a slot in state 2 moved to 1: 0, 0x80540007 or 0x8054000C. */
SFA_FUNC(089EF688, seq_slot_state_1) {
    uint32_t s = seq_slot_at(ARG(0)), r = 0x80540007u;
    if (s) {
        r = 0x8054000Cu;
        if (*B(s) == 2) { *B(s) = 1; r = 0; }
    }
    RETURN(r);
}

/* (n, bit): bit (under 16) of slot n's +44 cleared. */
SFA_FUNC(089EFDE4, seq_slot_bit_clear) {
    uint32_t s = seq_slot_at(ARG(0)), r = 0x80540007u;
    if (s) {
        r = 0x8054000Au;
        if (ARG(1) < 16) { *W(s + 44) &= ~(1u << ARG(1)); r = 0; }
    }
    RETURN(r);
}

/* (n, v): the low half of slot n's +44 set to v. */
SFA_FUNC(089EFE48, seq_slot_44_low) {
    uint32_t s = seq_slot_at(ARG(0)), r = 0x80540007u;
    if (s) { *W(s + 44) = (*W(s + 44) & 0xFFFF0000u) | (ARG(1) & 0xFFFF); r = 0; }
    RETURN(r);
}


#define VOICE_STATE 0x08AD80D0u

void f_089EE634(Cpu *c);
void f_089EE670(Cpu *c);
void f_089EE6AC(Cpu *c);
void f_089EE6E8(Cpu *c);
void f_089EFDE4(Cpu *c);
void f_089EFE48(Cpu *c);
void f_089F007C(Cpu *c);
void f_089F00C0(Cpu *c);
void f_089F2844(Cpu *c);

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

SFA_FUNC(089EE60C, checked_seq_44_reset) { checked_then(c, 5, f_089F007C, 0x089EE634u, f_089EE634); }

SFA_FUNC(089EE648, checked_seq_44_low) { checked_then(c, 6, f_089EFE48, 0x089EE670u, f_089EE670); }

SFA_FUNC(089EE684, checked_seq_44_get) { checked_then(c, 6, f_089F00C0, 0x089EE6ACu, f_089EE6AC); }

SFA_FUNC(089EE6C0, checked_bank_byte1) { checked_then(c, 5, f_089F2844, 0x089EE6E8u, f_089EE6E8); }

SFA_FUNC(089EE5D0, checked_seq_bit_clear) { checked_inline(c, 6, f_089EFDE4, 0x089EE5F8u); }



void f_089ED40C(Cpu *c);
void f_089EFE9C(Cpu *c);
void f_089F0E28(Cpu *c);

/* Tail of the voice start (s0, s1 the voice data): 0x089EFE9C (s0), 0x089F0E28 (s1); with that
 * done the voice tables cleared (0x08E73E80, 128 words; 0x08E74084, 32 words of 0x7F), s1 kept at
 * 0x08E74080 and the voice state 0x08AD80D0 0; the end 0x089ED40C returns 0 or the error. */
SFA_FUNC(089ED424, voice_tables_reset) {
    /* a piece: s0 and s1 come from the code before it */
    ARG(0) = get_s(c, 0); call(c, f_089EFE9C, 0x089ED42Cu);
    ARG(0) = get_s(c, 1); call(c, f_089F0E28, 0x089ED434u);
    uint32_t v1 = set_reg(c, R_V1, RESULT);
    if (RESULT != 0) { f_089ED40C(c); return; }
    RETURN(0x08E73E80u);
    for (v1 = set_reg(c, R_V1, 0x7F); ; ) {
        v1 = set_reg(c, R_V1, v1 - 1);
        *W(RESULT) = 0;
        RESULT += 4;
        if ((int32_t)v1 < 0) break;
    }
    RETURN(0x08E74084u);
    ARG(0) = 0x7F;
    for (v1 = set_reg(c, R_V1, 0x1F); ; ) {
        v1 = set_reg(c, R_V1, v1 - 1);
        *W(RESULT) = 0x7F;
        RESULT += 4;
        if ((int32_t)v1 < 0) break;
    }
    ARG(1) = 0x08E70000u;
    ARG(0) = 0x08AE0000u;
    *W(0x08E74080u) = get_s(c, 1);
    set_reg(c, R_V1, 0);
    *W(0x08AD80D0u) = 0;
    f_089ED40C(c);
}



void f_089EC9A0(Cpu *c);
void f_089ED40C(Cpu *c);
void f_089ED424(Cpu *c);

/* (s0 data, s1 data): the voice start: 0x089EC9A0 (s1), on into the table reset 0x089ED424
 * when it succeeds, else the end 0x089ED40C with its error. A 0x10 frame keeping s0, s1. */
SFA_FUNC(089ED3E4, voice_start) {
    c->r[29] -= 0x10;
    *W(c->r[29] + 4) = c->r[17];
    ARG(0) = ARG(1);
    *W(c->r[29]) = c->r[16];
    *W(c->r[29] + 8) = c->r[31];
    call(c, f_089EC9A0, 0x089ED404u);
    c->r[3] = RESULT;
    if (RESULT == 0) { f_089ED424(c); return; }
    f_089ED40C(c);
}



void f_089ED808(Cpu *c);
void f_089ED8F4(Cpu *c);

/* (n): sequence slot n in state 1 has its 16 tracks' voices (+72) released (0x089ED808 (k, 0,
 * voice), 0x089ED8F4 (voice)) and moves to state 2: 0, 0x80540007 or 0x8054000B. A 0x10 frame
 * keeping s0..s2. */
SFA_FUNC(089EF5C0, seq_slot_release) {
    frame_alloc(c, 0x10);
    RETURN(0x80540000u);
    set_reg(c, R_V1, ARG(0) < 0x81);
    frame_keep_ra(c, 12);
    ARG(1) = 0x80540007u;
    frame_keep_s(c, 8, 2);
    frame_keep_s(c, 4, 1);
    frame_keep_s(c, 0, 0);
    if (get_reg(c, R_V1) != 0) {
        uint32_t ent = 0x08E74308u + (ARG(0) << 2);
        RETURN(*W(ent));
        if (RESULT != 0) {
            ARG(1) = 0x8054000Bu;
            if (*B(RESULT) == 1) {
                set_reg(c, R_T6, *W(get_s(c, 2)));
                for (;;) {
                    ARG(0) = get_s(c, 1);
                    set_reg(c, R_T5, get_s(c, 0) + get_reg(c, R_T6));
                    ARG(2) = *W(get_reg(c, R_T5) + 72);
                    ARG(1) = 0;
                    set_s(c, 1, get_s(c, 1) + (1));
                    call(c, f_089ED808, 0x089EF640u);
                    set_reg(c, R_T4, *W(get_s(c, 2)));
                    set_reg(c, R_T3, get_s(c, 0) + get_reg(c, R_T4));
                    ARG(0) = *W(get_reg(c, R_T3) + 72);
                    call(c, f_089ED8F4, 0x089EF650u);
                    set_reg(c, R_T2, get_s(c, 1) < 16);
                    if (get_reg(c, R_T2) == 0) break;
                    set_reg(c, R_T6, *W(get_s(c, 2)));
                }
                set_reg(c, R_T7, *W(get_s(c, 2)));
                ARG(1) = 0;
                *B(get_reg(c, R_T7)) = 2;
            }
        }
    }
    frame_take_ra(c, 12);
    RETURN(ARG(1));
    frame_free(c, 0x10);
}


void f_089EE7E0(Cpu *c);
void f_089F1584(Cpu *c);
void f_089F2898(Cpu *c);
void f_089F2928(Cpu *c);

/* A file loop's body: 0x089F2928 (with the s7 + 0x4510 / s6 + 0x52B4 tables and s1), the
 * result's +1 byte set to s5, 0x089F2898 on it, t5 the s3 +17672 word, then the loop
 * 0x089F1584. */
SFA_FUNC(089F15D8, file_loop_body) {
    ARG(2) = c->r[23] + 0x4510;
    ARG(3) = c->r[22] + 0x52B4;
    c->r[8] = c->r[17];
    call(c, f_089F2928, 0x089F15E8u);
    *B(RESULT + 1) = (uint8_t)c->r[21];
    ARG(0) = RESULT;
    call(c, f_089F2898, 0x089F15F4u);
    c->r[13] = *W(c->r[19] + 17672);
    f_089F1584(c);
}

/* (a0..a3, t0, t1): the image draw 0x089EE7E0 with the alpha pair (0xFF, a3) and t1 stacked:
 * the fixed-colour variants of two callers. A 0x20 frame keeping ra. */
SFA_FUNC(089EDDAC, image_draw_alpha_a) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    frame_alloc(c, 0x20);
    v1 = set_reg(c, R_V1, t1);
    set_reg(c, R_T3, t0);
    t1 = set_reg(c, R_T1, 0);
    t0 = set_reg(c, R_T0, ARG(3));
    set_reg(c, R_T2, 0);
    ARG(3) = 0xFF;
    frame_keep_ra(c, 16);
    *W(frame_at(c, 0)) = v1;
    call(c, f_089EE7E0, 0x089EDDD4u);
    frame_take_ra(c, 16);
    frame_free(c, 0x20);
}

SFA_FUNC(089EDDE0, image_draw_alpha_b) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    frame_alloc(c, 0x20);
    v1 = set_reg(c, R_V1, t1);
    set_reg(c, R_T3, t0);
    t1 = set_reg(c, R_T1, ARG(3));
    t0 = set_reg(c, R_T0, 0xFF);
    ARG(3) = 0xFF;
    set_reg(c, R_T2, 0);
    frame_keep_ra(c, 16);
    *W(frame_at(c, 0)) = v1;
    call(c, f_089EE7E0, 0x089EDE08u);
    frame_take_ra(c, 16);
    frame_free(c, 0x20);
}



void f_089EF358(Cpu *c);
void f_089F1280(Cpu *c);

/* (a, b, c): the sound library's 0x089F1280 after 0x089EF358 (-1, b, c); 0x80450001 before
 * the library starts, else 0. A 0x10 frame keeping s0..s2. */
SFA_FUNC(089EDCDC, sound_guarded_1280) {
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t t0 = get_reg(c, R_T0);
    set_reg(c, R_V1, 0x08AE0000u);
    t0 = set_reg(c, R_T0, *W(0x08AD80D0u));
    gaddr sp = frame_alloc(c, 0x10);
    t0 = get_reg(c, R_T0);
    *W(sp) = s0;
    RETURN(0x80450000u);
    s0 = set_s(c, 0, ARG(0));
    ARG(0) = 0xFFFFFFFFu;
    *W(sp + 8) = s2;
    ARG(3) = 0x80450001u;
    s2 = set_s(c, 2, ARG(2));
    *W(sp + 4) = s1;
    s1 = set_s(c, 1, ARG(1));
    *W(sp + 12) = return_address(c);
    if (t0 != ARG(0)) {
        call(c, f_089EF358, 0x089EDD1Cu);
        ARG(0) = s0; ARG(1) = s1; ARG(2) = s2;
        call(c, f_089F1280, 0x089EDD2Cu);
        ARG(3) = 0;
    }
    set_return_address(c, *W(sp + 12));
    s2 = set_s(c, 2, *W(sp + 8));
    s1 = set_s(c, 1, *W(sp + 4));
    s0 = set_s(c, 0, *W(sp));
    RETURN(ARG(3));
    frame_free(c, 0x10);
}



void f_089ECF08(Cpu *c);
void f_089F15D8(Cpu *c);

/* The sequence slot loop (its frame: s0 the 0x68-byte slot, s1 the index, s2 the mask, s3 the
 * base, s4 / fp the kinds, t5 the slot count): each later slot's id refreshed (+4 from
 * 0x089ECF08 of its +0); the masked ones of kind s4, 3 or fp go to the loop body 0x089F15D8
 * with their table pair (0x08E74520 / 0x08E754B4, 0x08E74518 / 0x08E753B4, 0x08E74528 /
 * 0x08E755B4). The end returns 0. */
SFA_FUNC(089F1584, sequence_slot_loop) {
    for (;;) {
        c->r[17]++;
        c->r[12] = c->r[17] < c->r[13];
        c->r[16] += 0x68;
        if (c->r[12] == 0) break;
        ARG(0) = *B(c->r[16]);
        call(c, f_089ECF08, 0x089F1548u);
        ARG(3) = *B(c->r[16]);
        *W(c->r[16] + 4) = RESULT;
        RETURN(c->r[18] >> (ARG(3) & 31));
        c->r[25] = RESULT & 1;
        c->r[13] = *W(c->r[19] + 17672);
        if (c->r[25] == 0) continue;
        c->r[3] = (uint32_t)S8(c->r[16] + 1);
        if (c->r[3] == c->r[20]) {
            c->r[3] = 0x08E70000u;
            c->r[9] = 0x08E70000u;
            ARG(0) = 0x08E74520u; ARG(1) = 0x08E754B4u;
            f_089F15D8(c);
            return;
        }
        ARG(0) = (int32_t)c->r[3] < 6;
        ARG(1) = 3;
        if (ARG(0) == 0) {
            if (c->r[3] != c->r[30]) { c->r[13] = *W(c->r[19] + 17672); continue; }
            c->r[11] = 0x08E70000u;
            c->r[10] = 0x08E70000u;
            ARG(0) = 0x08E74528u; ARG(1) = 0x08E755B4u;
            f_089F15D8(c);
            return;
        }
        c->r[8] = 0x08E70000u;
        if (c->r[3] == ARG(1)) {
            ARG(2) = 0x08E70000u;
            ARG(0) = 0x08E74518u; ARG(1) = 0x08E753B4u;
            f_089F15D8(c);
            return;
        }
        c->r[13] = *W(c->r[19] + 17672);
    }
    ARG(0) = 0;
    uint32_t sp = c->r[29];
    c->r[31] = *W(sp + 36);
    c->r[30] = *W(sp + 32);
    c->r[23] = *W(sp + 28);
    c->r[22] = *W(sp + 24);
    c->r[21] = *W(sp + 20);
    c->r[20] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    RETURN(0);
    c->r[29] += 0x30;
}


void f_089EDE14(Cpu *c);
void f_089EDFD0(Cpu *c);
void f_089EE0AC(Cpu *c);

/* A sequence's level (volume or pan) set for all its voices: the level kept at the sequence's
 * +off, then for each of the 16 tracks (+72 of their 16-byte entries) the voices 0x089EDE14
 * names get the track's +67 + the level - 64, clamped to 0..0x7F, through `apply`. 0, or
 * 0x80540007 for a bad / empty sequence slot (0x08E74308, 129 of them), 0x8054000A for a
 * level of 0x80 or more. A 0x30 frame keeping s0..s7 and fp; `entry` enters at the voice
 * loop's test. */
struct seq_level { uint32_t off; void (*apply)(Cpu *); uint32_t ra_tracks, ra_apply; };

static const struct seq_level seq_volume = { 41, f_089EDFD0, 0x089EFBECu, 0x089EFC98u };

static const struct seq_level seq_pan = { 43, f_089EE0AC, 0x089EFD30u, 0x089EFDDCu };

static void seq_level_run(Cpu *c, const struct seq_level *k, int entry) {
    uint32_t sp;
    if (entry) goto e_test;
    c->r[29] -= 0x30;
    sp = c->r[29];
    RETURN(0x80540000u);
    ARG(2) = ARG(0) < 0x81;
    *W(sp + 36) = c->r[31];
    c->r[3] = 0x80540007u;
    *W(sp + 32) = c->r[30];
    for (int r = 23; r >= 16; r--) *W(sp + 4 * (r - 16)) = c->r[r];
    if (ARG(2) == 0) goto out;
    ARG(2) = 0x08E70000u;
    c->r[3] = 0x08E74308u;
    c->r[30] = ARG(0) << 2;
    ARG(2) = c->r[30] + c->r[3];
    ARG(0) = *W(ARG(2));
    ARG(3) = 0x80540000u;
    c->r[3] = 0x80540007u;
    if (ARG(0) == 0) goto out;
    c->r[9] = 0x80540000u;
    c->r[8] = ARG(1) < 0x80;
    c->r[3] = 0x8054000Au;
    if (c->r[8] == 0) goto out;
    *B(ARG(0) + k->off) = (uint8_t)ARG(1);
    c->r[23] = ARG(2);
    c->r[20] = 0;
    ARG(1) = *W(c->r[23]);
    for (;;) {
        c->r[19] = c->r[20] << 4;
        ARG(0) = c->r[20];
        c->r[10] = c->r[19] + ARG(1);
        ARG(1) = *W(c->r[10] + 72);
        c->r[31] = k->ra_tracks; f_089EDE14(c);
        c->r[17] = RESULT;
        if (RESULT != 0) {
            c->r[11] = 0x08E70000u;
            ARG(0) = 0x08E74308u;
            c->r[16] = 0;
            c->r[18] = c->r[30] + ARG(0);
            c->r[22] = 0;
            c->r[21] = 0x7F;
            c->r[13] = c->r[17] >> (c->r[16] & 31);
            do {
                c->r[12] = c->r[13] & 1;
                ARG(0) = c->r[16];
                c->r[16]++;
                if (c->r[12] != 0) {
                    ARG(2) = *W(c->r[18]);
                    c->r[3] = c->r[19] + ARG(2);
                    ARG(3) = *B(c->r[3] + 67);
                    c->r[25] = *B(ARG(2) + k->off);
                    c->r[24] = c->r[25] + ARG(3);
                    c->r[15] = c->r[24] - 64;
                    c->r[14] = (uint32_t)MAX((int32_t)c->r[15], (int32_t)c->r[22]);
                    ARG(1) = (uint32_t)MIN((int32_t)c->r[14], (int32_t)c->r[21]);
                    c->r[31] = k->ra_apply; k->apply(c);
                }
                c->r[8] = c->r[16] < 32;
e_test:
                c->r[13] = c->r[17] >> (c->r[16] & 31);
            } while (c->r[8] != 0);
        }
        c->r[20]++;
        c->r[16] = c->r[20] < 16;
        if (c->r[16] == 0) break;
        ARG(1) = *W(c->r[23]);
    }
    c->r[3] = 0;
out:
    sp = c->r[29];
    c->r[31] = *W(sp + 36);
    c->r[30] = *W(sp + 32);
    for (int r = 23; r >= 16; r--) c->r[r] = *W(sp + 4 * (r - 16));
    RETURN(c->r[3]);
    c->r[29] += 0x30;
}

SFA_FUNC(089EFB5C, sequence_set_volume) { seq_level_run(c, &seq_volume, 0); }

SFA_FUNC(089EFC24, sequence_volume_voices) { seq_level_run(c, &seq_volume, 1); }

SFA_FUNC(089EFCA0, sequence_set_pan) { seq_level_run(c, &seq_pan, 0); }

SFA_FUNC(089EFD68, sequence_pan_voices) { seq_level_run(c, &seq_pan, 1); }


void f_089EDC1C(Cpu *c);
void f_089EDE14(Cpu *c);
void f_089EDF94(Cpu *c);
void f_089EE070(Cpu *c);

/* A sequence's scale (expression +40 or velocity +42) set for all its voices: the scale kept
 * at the sequence's +off, then for each of the 16 tracks the voices 0x089EDE14 names get their
 * own level (0x089EDC1C) * the scale / 127 * the track's +65 / 127 * its +66 / 127 through
 * `apply`. 0, or 0x80540007 / 0x8054000A as for the levels. A 0x30 frame keeping s0..s7 and fp;
 * `entry` enters at the voice loop's test. */
struct seq_scale { uint32_t off; void (*apply)(Cpu *); uint32_t ra_tracks, ra_level, ra_apply; };

static const struct seq_scale seq_expression = { 40, f_089EDF94, 0x089EF86Cu, 0x089EF8F4u, 0x089EF974u };

static const struct seq_scale seq_velocity = { 42, f_089EE070, 0x089EFA4Cu, 0x089EFAD4u, 0x089EFB54u };

/* x * y / 127 the way the original takes it: the high word of x * 0x81020409 plus x, >> 6 (lo /
 * hi left as that multiply leaves them). */
static int32_t div127_tails598(Cpu *c, int32_t x, uint32_t magic) {
    int64_t m = (int64_t)x * (int32_t)magic;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    return (int32_t)(c->hi + (uint32_t)x) >> 6;
}

static int32_t mul_lo(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    return (int32_t)c->lo;
}

static void seq_scale_run(Cpu *c, const struct seq_scale *k, int entry) {
    uint32_t sp;
    if (entry) goto e_test;
    c->r[29] -= 0x30;
    sp = c->r[29];
    RETURN(0x80540000u);
    ARG(2) = ARG(0) < 0x81;
    *W(sp + 36) = c->r[31];
    c->r[3] = 0x80540007u;
    *W(sp + 32) = c->r[30];
    for (int r = 23; r >= 16; r--) *W(sp + 4 * (r - 16)) = c->r[r];
    if (ARG(2) == 0) goto out;
    c->r[3] = 0x08E70000u;
    ARG(3) = 0x08E74308u;
    c->r[23] = ARG(0) << 2;
    ARG(2) = c->r[23] + ARG(3);
    ARG(0) = *W(ARG(2));
    c->r[8] = 0x80540000u;
    c->r[3] = 0x80540007u;
    if (ARG(0) == 0) goto out;
    c->r[10] = 0x80540000u;
    c->r[9] = ARG(1) < 0x80;
    c->r[3] = 0x8054000Au;
    if (c->r[9] == 0) goto out;
    *B(ARG(0) + k->off) = (uint8_t)ARG(1);
    c->r[22] = ARG(2);
    c->r[30] = ARG(3);
    c->r[21] = 0;
    ARG(1) = *W(c->r[22]);
    for (;;) {
        c->r[20] = c->r[21] << 4;
        ARG(0) = c->r[21];
        ARG(2) = c->r[20] + ARG(1);
        ARG(1) = *W(ARG(2) + 72);
        c->r[31] = k->ra_tracks; f_089EDE14(c);
        c->r[17] = RESULT;
        if (RESULT != 0) {
            ARG(0) = 0x81020000u;
            c->r[16] = 0;
            c->r[19] = c->r[23] + c->r[30];
            c->r[18] = 0x81020409u;
            c->r[11] = c->r[17] >> (c->r[16] & 31);
            do {
                ARG(3) = c->r[11] & 1;
                ARG(0) = c->r[16];
                if (ARG(3) != 0) {
                    c->r[31] = k->ra_level; f_089EDC1C(c);
                    uint32_t seq = *W(c->r[19]);
                    c->r[3] = seq;
                    c->r[25] = RESULT & 0xFF;
                    ARG(0) = c->r[16];
                    c->r[24] = *B(seq + k->off);
                    c->r[8] = c->r[20] + seq;
                    c->r[15] = c->r[8] + 0x40;
                    c->r[14] = (uint32_t)mul_lo(c, c->r[25], c->r[24]);
                    ARG(3) = *B(c->r[15] + 1);
                    c->r[8] = *B(c->r[15] + 2);
                    c->r[11] = (uint32_t)div127_tails598(c, (int32_t)c->r[14], c->r[18]);
                    c->r[13] = c->hi;
                    c->r[12] = c->r[13] + c->r[14];
                    ARG(2) = c->r[11] & 0xFF;
                    RETURN((uint32_t)mul_lo(c, ARG(2), ARG(3)));
                    c->r[9] = (uint32_t)div127_tails598(c, (int32_t)RESULT, c->r[18]);
                    ARG(1) = c->hi;
                    c->r[10] = ARG(1) + RESULT;
                    c->r[3] = c->r[9] & 0xFF;
                    c->r[25] = (uint32_t)mul_lo(c, c->r[3], c->r[8]);
                    c->r[13] = (uint32_t)div127_tails598(c, (int32_t)c->r[25], c->r[18]);
                    c->r[14] = (uint32_t)((int32_t)c->r[25] >> 31);
                    c->r[24] = c->hi;
                    c->r[15] = c->r[24] + c->r[25];
                    c->r[12] = c->r[13] - c->r[14];
                    ARG(1) = c->r[12] & 0xFF;
                    c->r[31] = k->ra_apply; k->apply(c);
                }
                c->r[16]++;
e_test:
                ARG(0) = c->r[16] < 32;
                c->r[11] = c->r[17] >> (c->r[16] & 31);
            } while (ARG(0) != 0);
        }
        c->r[21]++;
        c->r[16] = c->r[21] < 16;
        if (c->r[16] == 0) break;
        ARG(1) = *W(c->r[22]);
    }
    c->r[3] = 0;
out:
    sp = c->r[29];
    c->r[31] = *W(sp + 36);
    c->r[30] = *W(sp + 32);
    for (int r = 23; r >= 16; r--) c->r[r] = *W(sp + 4 * (r - 16));
    RETURN(c->r[3]);
    c->r[29] += 0x30;
}

SFA_FUNC(089EF7D8, sequence_set_expression) { seq_scale_run(c, &seq_expression, 0); }

SFA_FUNC(089EF898, sequence_expression_voices) { seq_scale_run(c, &seq_expression, 1); }

SFA_FUNC(089EF9B8, sequence_set_velocity) { seq_scale_run(c, &seq_velocity, 0); }

SFA_FUNC(089EFA78, sequence_velocity_voices) { seq_scale_run(c, &seq_velocity, 1); }


#define VBASE 0x08E70000u

void f_089EC93C(Cpu *c);
void f_089ECADC(Cpu *c);
void f_089ECECC(Cpu *c);
void f_089ECF08(Cpu *c);
void f_089F1584(Cpu *c);
void f_089F15D8(Cpu *c);
void f_089F29C0(Cpu *c);
void f_089F2BC8(Cpu *c);

/* (a0, a1, a2): the sound frame's voice update. Unless 0x08AD81EC is -1 (returns -1): voices
 * waiting to stop are keyed off (0x089ECADC) and those finished let go (0x089F29C0), each moved
 * on: list 2 to list 3 (state 5, key off only), list 4 to list 1 (state 3), list 6 to list 5
 * (state 7), list 0 to list 1 (state 3, let go only), list 7 to list 5 (state 7, let go only);
 * the lists left empty. Then 0x089F2BC8 and the mixer's set-up 0x089EC93C (a0, a1, a2; below 0
 * returns -1); with the playing mask (0x089ECECC) the voices of 0x08E74534 (count 0x08E74508)
 * are walked from the first (0x089ECF08 its position into +4), a voice whose bit is set and in
 * state 5 / 3 / 7 moving to its list's end (0x089F15D8), the rest on to the next (0x089F1584).
 * With no voices it returns 0. A 0x30 frame keeping s0..s7, fp and ra. */
SFA_FUNC(089F1280, voices_update) {
    set_reg(c, R_V1, 0x08AE0000u);
    ARG(3) = *W(0x08AD81ECu);
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 28) = get_s(c, 7);
    set_s(c, 7, ARG(1));
    ARG(1) = 0xFFFFFFFFu;
    *W(sp + 32) = get_reg(c, R_S8);
    set_reg(c, R_S8, ARG(2));
    *W(sp + 24) = get_s(c, 6);
    set_s(c, 6, ARG(0));
    ARG(0) = 0xFFFFFFFFu;
    *W(sp + 36) = return_address(c);
    *W(sp + 20) = get_s(c, 5);
    *W(sp + 16) = get_s(c, 4);
    *W(sp + 12) = get_s(c, 3);
    *W(sp + 8) = get_s(c, 2);
    *W(sp + 4) = get_s(c, 1);
    *W(sp) = get_s(c, 0);
    if (ARG(3) == ARG(1)) goto out;

    /* list 2 -> list 3, keyed off */
    set_s(c, 3, VBASE);
    ARG(0) = *W(VBASE + 17692);
    set_s(c, 1, 0);
    if (ARG(0) != 0) {
        ARG(1) = VBASE; RETURN(VBASE);
        set_s(c, 5, VBASE + 0x54B4);
        set_s(c, 0, VBASE + 0x5434);
        set_s(c, 2, VBASE);
        set_s(c, 4, 5);
        do {
            set_reg(c, R_T6, *W(get_s(c, 0)));
            set_s(c, 1, get_s(c, 1) + 1);
            ARG(0) = *B(get_reg(c, R_T6)); call(c, f_089ECADC, 0x089F1304u);
            set_reg(c, R_T4, *W(get_s(c, 2) + 17696));
            set_reg(c, R_T1, *W(get_s(c, 0)));
            set_reg(c, R_T5, get_reg(c, R_T4) << 2);
            set_reg(c, R_T3, get_reg(c, R_T5) + get_s(c, 5));
            set_reg(c, R_T2, get_reg(c, R_T4) + 1);
            *W(get_reg(c, R_T3)) = get_reg(c, R_T1);
            *W(get_s(c, 2) + 17696) = get_reg(c, R_T2);
            *B(get_reg(c, R_T1) + 1) = (uint8_t)get_s(c, 4);
            set_reg(c, R_T0, *W(get_s(c, 3) + 17692));
            ARG(2) = get_s(c, 1) < get_reg(c, R_T0);
            set_s(c, 0, get_s(c, 0) + (4));
        } while (ARG(2) != 0);
    }
    /* list 4 -> list 1, keyed off and let go */
    set_s(c, 4, VBASE);
    set_reg(c, R_T7, *W(VBASE + 17700));
    *W(get_s(c, 3) + 17692) = 0;
    set_s(c, 1, 0);
    if (get_reg(c, R_T7) != 0) {
        set_s(c, 0, VBASE); set_s(c, 2, VBASE);
        set_s(c, 5, VBASE + 0x53B4);
        set_s(c, 3, 3);
        set_s(c, 0, VBASE + 0x5534);
        do {
            set_reg(c, R_T0, *W(get_s(c, 0)));
            set_s(c, 1, get_s(c, 1) + 1);
            ARG(0) = *B(get_reg(c, R_T0)); call(c, f_089ECADC, 0x089F1370u);
            ARG(0) = *W(get_s(c, 0)); call(c, f_089F29C0, 0x089F1378u);
            ARG(2) = *W(get_s(c, 2) + 17688);
            ARG(3) = *W(get_s(c, 0));
            set_reg(c, R_V1, ARG(2) << 2);
            ARG(1) = get_reg(c, R_V1) + get_s(c, 5);
            ARG(0) = ARG(2) + 1;
            *W(ARG(1)) = ARG(3);
            *W(get_s(c, 2) + 17688) = ARG(0);
            *B(ARG(3) + 1) = (uint8_t)get_s(c, 3);
            set_reg(c, R_T9, *W(get_s(c, 4) + 17700));
            set_reg(c, R_T8, get_s(c, 1) < get_reg(c, R_T9));
            set_s(c, 0, get_s(c, 0) + (4));
        } while (get_reg(c, R_T8) != 0);
    }
    /* list 6 -> list 5, keyed off and let go */
    set_s(c, 2, VBASE);
    set_s(c, 3, *W(VBASE + 17708));
    *W(get_s(c, 4) + 17700) = 0;
    set_s(c, 1, 0);
    if (get_s(c, 3) != 0) {
        set_s(c, 4, VBASE); set_reg(c, R_T1, VBASE);
        set_s(c, 0, VBASE + 0x5634);
        set_s(c, 5, VBASE + 0x55B4);
        set_s(c, 3, VBASE);
        set_s(c, 4, 7);
        do {
            set_reg(c, R_T9, *W(get_s(c, 0)));
            set_s(c, 1, get_s(c, 1) + 1);
            ARG(0) = *B(get_reg(c, R_T9)); call(c, f_089ECADC, 0x089F13E4u);
            ARG(0) = *W(get_s(c, 0)); call(c, f_089F29C0, 0x089F13ECu);
            set_reg(c, R_T7, *W(get_s(c, 3) + 17704));
            set_reg(c, R_T4, *W(get_s(c, 0)));
            set_reg(c, R_T8, get_reg(c, R_T7) << 2);
            set_reg(c, R_T6, get_reg(c, R_T8) + get_s(c, 5));
            set_reg(c, R_T5, get_reg(c, R_T7) + 1);
            *W(get_reg(c, R_T6)) = get_reg(c, R_T4);
            *W(get_s(c, 3) + 17704) = get_reg(c, R_T5);
            *B(get_reg(c, R_T4) + 1) = (uint8_t)get_s(c, 4);
            set_reg(c, R_T3, *W(get_s(c, 2) + 17708));
            set_reg(c, R_T2, get_s(c, 1) < get_reg(c, R_T3));
            set_s(c, 0, get_s(c, 0) + (4));
        } while (get_reg(c, R_T2) != 0);
    }
    /* list 0 -> list 1, let go */
    set_s(c, 3, VBASE);
    set_s(c, 5, *W(VBASE + 17684));
    *W(get_s(c, 2) + 17708) = 0;
    set_s(c, 1, 0);
    if (get_s(c, 5) != 0) {
        set_s(c, 2, VBASE); RETURN(VBASE);
        set_s(c, 5, VBASE + 0x53B4);
        set_s(c, 0, VBASE + 0x5334);
        set_s(c, 4, 3);
        do {
            ARG(0) = *W(get_s(c, 0));
            set_s(c, 1, get_s(c, 1) + 1);
            call(c, f_089F29C0, 0x089F1454u);
            set_reg(c, R_T1, *W(get_s(c, 2) + 17688));
            ARG(1) = *W(get_s(c, 0));
            set_reg(c, R_V1, get_reg(c, R_T1) << 2);
            set_reg(c, R_T0, get_reg(c, R_V1) + get_s(c, 5));
            ARG(2) = get_reg(c, R_T1) + 1;
            *W(get_reg(c, R_T0)) = ARG(1);
            *W(get_s(c, 2) + 17688) = ARG(2);
            *B(ARG(1) + 1) = (uint8_t)get_s(c, 4);
            ARG(0) = *W(get_s(c, 3) + 17684);
            ARG(3) = get_s(c, 1) < ARG(0);
            set_s(c, 0, get_s(c, 0) + (4));
        } while (ARG(3) != 0);
    }
    /* list 7 -> list 5, let go */
    set_s(c, 2, VBASE);
    set_s(c, 0, *W(VBASE + 17712));
    *W(get_s(c, 3) + 17684) = 0;
    set_s(c, 1, 0);
    if (get_s(c, 0) != 0) {
        set_s(c, 4, VBASE);
        set_s(c, 5, VBASE + 0x55B4);
        set_s(c, 0, VBASE + 0x56B4);
        set_s(c, 4, 7);
        set_s(c, 3, VBASE);
        do {
            ARG(0) = *W(get_s(c, 0));
            set_s(c, 1, get_s(c, 1) + 1);
            call(c, f_089F29C0, 0x089F14BCu);
            set_reg(c, R_T7, *W(get_s(c, 3) + 17704));
            set_reg(c, R_T4, *W(get_s(c, 0)));
            set_reg(c, R_T8, get_reg(c, R_T7) << 2);
            set_reg(c, R_T6, get_reg(c, R_T8) + get_s(c, 5));
            set_reg(c, R_T5, get_reg(c, R_T7) + 1);
            *W(get_reg(c, R_T6)) = get_reg(c, R_T4);
            *W(get_s(c, 3) + 17704) = get_reg(c, R_T5);
            *B(get_reg(c, R_T4) + 1) = (uint8_t)get_s(c, 4);
            set_reg(c, R_T3, *W(get_s(c, 2) + 17712));
            set_reg(c, R_T2, get_s(c, 1) < get_reg(c, R_T3));
            set_s(c, 0, get_s(c, 0) + (4));
        } while (get_reg(c, R_T2) != 0);
    }
    *W(get_s(c, 2) + 17712) = 0;
    call(c, f_089F2BC8, 0x089F14F4u);
    ARG(0) = get_s(c, 6); ARG(1) = get_s(c, 7); ARG(2) = get_reg(c, R_S8);
    call(c, f_089EC93C, 0x089F1504u);
    {
        int failed = (int32_t)RESULT < 0;
        ARG(0) = 0xFFFFFFFFu;
        if (failed) goto out;
    }
    set_s(c, 3, VBASE);
    call(c, f_089ECECC, 0x089F1514u);
    set_s(c, 6, *W(VBASE + 17672));
    set_s(c, 2, RESULT);
    set_s(c, 1, 0);
    if (get_s(c, 6) == 0) { ARG(0) = 0; goto out; }

    /* the first playing voice, the rest in 0x089F1584's loop */
    set_s(c, 7, VBASE);
    set_s(c, 0, VBASE + 0x4534);
    set_s(c, 4, 5);
    set_s(c, 7, VBASE);
    set_s(c, 6, VBASE);
    set_s(c, 5, 1);
    set_reg(c, R_S8, 7);
    ARG(0) = *B(get_s(c, 0)); call(c, f_089ECF08, 0x089F1548u);
    ARG(3) = *B(get_s(c, 0));
    *W(get_s(c, 0) + 4) = RESULT;
    RETURN(get_s(c, 2) >> (ARG(3) & 31));
    set_reg(c, R_T9, RESULT & 1);
    set_reg(c, R_T5, *W(get_s(c, 3) + 17672));
    if (get_reg(c, R_T9) == 0) { f_089F1584(c); return; }
    set_reg(c, R_V1, (uint32_t)S8(get_s(c, 0) + 1));
    if (get_reg(c, R_V1) == get_s(c, 4)) {
        /* state 5: to list 3 */
        set_reg(c, R_V1, VBASE);
        set_reg(c, R_T1, VBASE);
        ARG(0) = VBASE + 0x4520; ARG(1) = VBASE + 0x54B4;
        f_089F15D8(c); return;
    }
    ARG(0) = (int32_t)get_reg(c, R_V1) < 6;
    ARG(1) = 3;
    if (ARG(0) == 0) {
        if (get_reg(c, R_V1) != get_reg(c, R_S8)) { set_reg(c, R_T5, *W(get_s(c, 3) + 17672)); f_089F1584(c); return; }
        /* state 7: to list 5 */
        set_reg(c, R_T3, VBASE); set_reg(c, R_T2, VBASE);
        ARG(0) = VBASE + 0x4528; ARG(1) = VBASE + 0x55B4;
        f_089F15D8(c); return;
    }
    set_reg(c, R_T0, VBASE);
    if (get_reg(c, R_V1) == ARG(1)) {
        /* state 3: to list 1 */
        ARG(2) = VBASE;
        ARG(0) = VBASE + 0x4518; ARG(1) = VBASE + 0x53B4;
        f_089F15D8(c); return;
    }
    set_reg(c, R_T5, *W(get_s(c, 3) + 17672));
    f_089F1584(c);
    return;
out:
    set_return_address(c, *W(sp + 36));
    set_reg(c, R_S8, *W(sp + 32));
    set_s(c, 7, *W(sp + 28));
    set_s(c, 6, *W(sp + 24));
    set_s(c, 5, *W(sp + 20));
    set_s(c, 4, *W(sp + 16));
    set_s(c, 3, *W(sp + 12));
    set_s(c, 2, *W(sp + 8));
    set_s(c, 1, *W(sp + 4));
    set_s(c, 0, *W(sp));
    RETURN(ARG(0));
    frame_free(c, 0x30);
}
