/* The sound engine's sequences: a note on, a pitch bend and the pitch it gives a voice, a track's events
 * and controller changes, the voices' and sequences' ticks, and the engine's tick.
 *
 * The PSP code enters several of these routines part-way (their loops' ends, their tails), reading
 * what the first part left in the registers and the frame, so those stay close to the PSP code,
 * register for register; the rest reads as C.
 */
#include "../object/step.h"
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
    return c->r[2];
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
    c->r[31] = 0x089ED0E0u; f_089F27EC(c);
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
        c->r[31] = 0x089F0884u; f_089EDC04(c);
        c->r[24] = *W(c->r[19] + 76);
        ARG(0) = c->r[16];
        ARG(1) = c->r[24];
        if (c->r[24] == c->r[20]) continue;
        c->r[31] = 0x089F089Cu; f_089ED0A8(c);
        ARG(1) = c->r[2];
        ARG(0) = c->r[16];
        c->r[31] = 0x089F08A8u; f_089EDF58(c);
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
        c->r[31] = 0x089F08C8u; f_089ED71C(c);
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
    c->r[31] = 0x089F083Cu; f_089ED598(c);
    c->r[17] = c->r[2];
    if (c->r[2] == 0) {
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
        c->r[6] = c->r[10] & 1;
        ARG(0) = c->r[16];
        ARG(1) = c->r[17];
        if (c->r[6] == 0) continue;
        c->r[31] = 0x089F0E14u; f_089ED0A8(c);
        ARG(1) = c->r[2];
        ARG(0) = c->r[16];
        c->r[31] = 0x089F0E20u; f_089EDF58(c);
    }
    gaddr sp = c->r[29];
    c->r[31] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[2] = 0;
    c->r[29] += 0x10;
}

SFA_FUNC(089F0DE4, pitch_bend_voices_rest) {
    bend_voices_from(c);
}

/* (channel, low, high, sequence): a pitch bend: the two seven-bit halves make the bend (kept to
   0x3FFF), which is kept for the channel and given to every voice sounding for its group.
   Returns 0. A 0x10 frame keeping s0..s2. */
SFA_FUNC(089F0D78, sequence_pitch_bend) {
    c->r[9] = ARG(2) & 0xFF;
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
    c->r[8] = ARG(1) & 0xFF;
    c->r[3] = c->r[9] << 7;
    ARG(0) &= 0xF;
    *W(sp + 8) = c->r[18];
    gaddr ch = ARG(3) + (ARG(0) << 4);
    c->r[6] = ch;
    *W(sp + 4) = c->r[17];
    c->r[17] = c->r[3] | c->r[8];
    c->r[7] = 0x3FFF;
    if (c->r[17] >= 0x4000) c->r[17] = 0x3FFF;
    *W(sp + 12) = c->r[31];
    *W(sp) = c->r[16];
    *W(ch + 76) = c->r[17];
    ARG(1) = *W(ch + 72);
    c->r[31] = 0x089F0DC0u; f_089EDE14(c);
    c->r[18] = c->r[2];
    c->r[16] = 0;
    if (c->r[2] == 0) {
        c->r[31] = *W(sp + 12);
        c->r[18] = *W(sp + 8);
        c->r[17] = *W(sp + 4);
        c->r[16] = *W(sp);
        c->r[2] = 0;
        c->r[29] += 0x10;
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
    c->r[6] = 0;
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
        c->r[31] = 0x089F0284u; f_089ED71C(c);
        *B(t + 8) = (uint8_t)status;
        f_089F0248(c);
        return;
    }
    if (kind == 0xA0) { c->r[2] = *W(t + 28) + 2; f_089F029C(c); return; }
    if (kind == 0xD0) { c->r[2] = *W(t + 28) + 1; f_089F029C(c); return; }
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
    c->r[6] = length;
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
    c->r[2] = *W(t + 28) + length;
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
            uint32_t level = c->r[2] & 0xFF;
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
    c->r[6] = value;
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
        c->r[19] = c->r[2];
        if (c->r[2] == 0) { f_089F092C(c); return; }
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
        c->r[6] = *W(ch + 72);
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
        c->r[31] = 0x089F2BC0u; f_089ECD08(c);
    } else {
        ARG(0) = *B(v);
        ARG(1) = *W(v + 32);
        ARG(2) = *W(v + 36);
        ARG(3) = 1;
        c->r[31] = 0x089F29F8u; f_089ECCAC(c);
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
        c->r[6] = *W(VOICES_READY);
        c->r[29] -= 0x30;
        sp = c->r[29];
        *W(sp + 24) = c->r[22];
        c->r[22] = ARG(0);
        ARG(0) = 0xFFFFFFFFu;
        *W(sp + 36) = c->r[31]; *W(sp + 32) = c->r[30]; *W(sp + 28) = c->r[23];
        *W(sp + 20) = c->r[21]; *W(sp + 16) = c->r[20]; *W(sp + 12) = c->r[19];
        *W(sp + 8) = c->r[18]; *W(sp + 4) = c->r[17]; *W(sp) = c->r[16];
        if (c->r[6] == 0xFFFFFFFFu) goto done;
        voices_move(c, 0x08E7451Cu, 0x08E75434u, 0x08E74520u, 0x08E754B4u, 5, 1, 0, 0x089F0F68u, 0);
        voices_move(c, 0x08E74524u, 0x08E75534u, 0x08E74518u, 0x08E753B4u, 3, 1, 1, 0x089F0FD4u, 0x089F0FDCu);
        voices_move(c, 0x08E7452Cu, 0x08E75634u, 0x08E74528u, 0x08E755B4u, 7, 1, 1, 0x089F1048u, 0x089F1050u);
        voices_move(c, 0x08E74514u, 0x08E75334u, 0x08E74518u, 0x08E753B4u, 3, 0, 1, 0, 0x089F10B8u);
        voices_move(c, 0x08E74530u, 0x08E756B4u, 0x08E74528u, 0x08E755B4u, 7, 0, 1, 0, 0x089F1120u);
        c->r[31] = 0x089F1158u; f_089F2BC8(c);
        ARG(0) = c->r[22];
        c->r[31] = 0x089F1160u; f_089EC8E4(c);
        ARG(0) = 0xFFFFFFFFu;
        if ((int32_t)c->r[2] < 0) goto done;
        c->r[19] = 0x08E70000u;
        c->r[31] = 0x089F1170u; f_089ECECC(c);
        c->r[22] = *W(VOICE_COUNT);
        c->r[18] = c->r[2];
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
        c->r[31] = 0x089F11A4u; f_089ECF08(c);
        *W(c->r[16] + 4) = c->r[2];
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
        c->r[6] = c->r[23] + 0x4510;
        c->r[7] = c->r[22] + 0x52B4;
        c->r[8] = c->r[17];
        c->r[31] = 0x089F123Cu; f_089F2928(c);
        *B(c->r[2] + 1) = (uint8_t)c->r[21];
        ARG(0) = c->r[2];
        c->r[31] = 0x089F1248u; f_089F2898(c);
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
    c->r[2] = ARG(0);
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
        c->r[2] = *W(c->r[10]);
        if (c->r[2] != 0 && *B(c->r[2]) == 1) {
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
                    c->r[31] = 0x089EF49Cu; f_089F0504(c);
                    gaddr seq = *W(c->r[19]);
                    c->r[24] = seq;
                    c->r[7] = *H(seq + 10);
                    c->r[8] = (uint32_t)MAX((int32_t)(*W(seq + 16) + *W(seq + 20)), 0);
                    DIV(c, c->r[8], c->r[7]);
                    if (c->r[7] == 0) rt_break(c, 0x089EF4C0u);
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
                c->r[31] = 0x089EF464u; f_089F01CC(c);
                c->r[3] = *W(c->r[17]);
                c->r[17] = *B(c->r[3]);
                *B(c->r[3] + 12) = (uint8_t)c->r[23];
                if (c->r[17] == 0) break;
                if (c->r[2] == c->r[22]) {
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
    uint32_t s0 = c->r[16], ra = c->r[31];
    c->r[6] = *W(SEQ_READY);
    c->r[29] -= 0x10;
    *W(c->r[29]) = s0;
    c->r[16] = ARG(0);
    ARG(0) = 0xFFFFFFFFu;
    *W(c->r[29] + 4) = ra;
    ARG(1) = 0x80450001u;
    if (c->r[6] != 0xFFFFFFFFu) {
        c->r[31] = 0x089EDCBCu; f_089EF358(c);
        ARG(0) = c->r[16];
        c->r[31] = 0x089EDCC4u; f_089F0EEC(c);
        ARG(1) = 0;
    }
    c->r[2] = ARG(1);
    c->r[16] = s0; c->r[31] = ra; c->r[29] += 0x10;
}
