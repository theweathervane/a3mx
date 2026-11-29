/* Functions many others wait on: the fighters' handicap levels, the combo counts shown to each side, the
   six queued pictures of the fight, the fight's tune, and the score and stage numbers of the round's
   display. Offsets stay numbers until something shows what they are.
 */
#include "step.h"
#include "../guest_mem.h"

#define GAME      0x08E75910u
#define BATTLE    0x092E1228u
#define FIGHTER_1 0x092E3EA0u
#define FIGHTER_2 0x092E4338u
#define FIGHTER_3 0x092E47D0u
#define FIGHTER_4 0x092E4C68u

void f_0880C308(Cpu *c); void f_088D5E44(Cpu *c); void f_08821368(Cpu *c); void f_0880A6CC(Cpu *c);
void f_088D7CE0(Cpu *c); void f_088D5E7C(Cpu *c); void f_0888722C(Cpu *c);
void f_08837238(Cpu *c); void f_08836A3C(Cpu *c); void f_08836E90(Cpu *c); void f_088369AC(Cpu *c);
void f_08837688(Cpu *c); void f_0883680C(Cpu *c); void f_088366D8(Cpu *c); void f_08836AA8(Cpu *c);
void f_08836C80(Cpu *c); void f_08836C3C(Cpu *c); void f_088872FC(Cpu *c); void f_088873DC(Cpu *c);
void f_088874C8(Cpu *c);



/* (): draws the fight's six queued pictures, last first (0x0880C308): the flags at 0x092E29A8 and the
   pictures 8 further, or the second set 40 on while GAME + 145. A frame keeping s0..s2. */
SFA_FUNC(0880BEEC, queued_six_draw) {
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    c->r[29] -= 0x20;
    int alt = S8(GAME + 145) != 0;
    *W(c->r[29] + 16) = s0; *W(c->r[29] + 20) = s1; *W(c->r[29] + 24) = s2; *W(c->r[29] + 28) = ra;
    gaddr flags = alt ? 0x092E29D0u : 0x092E29A8u;
    uint32_t back = alt ? 0x0880BF84u : 0x0880BF40u;
    c->r[18] = flags;
    for (int32_t i = 5; i >= 0; i--) {
        c->r[16] = (uint32_t)i; c->r[17] = flags + 8 + (uint32_t)i * 4;
        if (*B(flags + (uint32_t)i) != 0) { ARG(0) = *W(c->r[17]); c->r[31] = back; f_0880C308(c); }
    }
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; c->r[29] += 0x20;
}





/* (cue): the fight's tune: a cue above 255 as it is; else the tune table 0x08A22D60 by a number picked
   from the mode (GAME + 114), the stage (BATTLE + 0) and the first fighter's character (+338; 41 takes
   the stage's): the stage's own tune with stages 37 - 40 as 44, 41 as 29 and stage 6 as 20 one time in
   two; the final fights' 42 (+430); two tunes that alternate (0x08A22DBC); 23 / 43 / 36 for the boss
   stages of the arcade's ninth and eighth fights. A 0x10 frame keeping s0. */
SFA_FUNC(0887C724, fight_tune) {
    uint32_t s0 = c->r[16], ra = c->r[31];
    uint32_t cue = ARG(0) & 0xFFFF;
    c->r[29] -= 0x10;
    *W(c->r[29]) = s0; *W(c->r[29] + 4) = ra;
    if (cue & 0xFF00) goto out;
    gaddr f = FIGHTER_3;
    int32_t mode = S8(GAME + 114);
    if (S16(BATTLE + 56) == 0) f = S8(BATTLE + 48) != 0 ? FIGHTER_1 : FIGHTER_2;
    int32_t who = S8(f + 338);
    uint32_t own = who == 0x29 ? (uint16_t)S16(BATTLE) : (uint16_t)who;
    cue = own;
    enum { STAGE, FIXED45, PRESENT, PLAIN, LOOKUP, SEVENTH, FINAL, NETWORK } kind;
    static const uint8_t kinds[18] = {
        STAGE, FIXED45, PRESENT, PLAIN, PLAIN, LOOKUP, SEVENTH, FINAL, PLAIN,
        PLAIN, PLAIN, NETWORK, STAGE, PLAIN, FINAL, STAGE, FINAL, STAGE,
    };
    kind = (uint32_t)(mode - 1) < 18u ? kinds[mode - 1] : PLAIN;
    if (kind == NETWORK) kind = S8(GAME + 146) != 0 ? STAGE : PLAIN;
    if (kind == STAGE) {
        cue = (uint16_t)S16(BATTLE);
        if (cue >= 37 && cue < 41) cue = 0x2C;
        else if (cue == 0x29) cue = 0x1D;
        else if (cue == 6) {
            c->r[16] = cue; ARG(0) = 6;
            c->r[31] = 0x0887C80Cu; f_08821368(c);
            if (c->r[2] & 1) cue = 0x14;
        }
    } else if (kind == FIXED45) cue = 0x2D;
    else if (kind == PRESENT) {
        gaddr p = (S8(GAME + 53) & 1) ? FIGHTER_2 : FIGHTER_1;
        if (S8(p + 430) != 0) cue = 0x2A;
    } else if (kind == FINAL || kind == SEVENTH) {
        int turn = kind == FINAL ? S8(f + 430) == 0 : S8(BATTLE + 79) == 7;
        if (turn) {
            uint32_t t = *W(0x08A22DBCu);
            cue = (t + 0x2B) & 0xFFFF;
            *W(0x08A22DBCu) = t ^ 1;
        } else if (S8(f + 430) != 0) cue = 0x2A;
    } else if (kind == PLAIN) {
        if (S8(BATTLE + 61) != 0) { }
        else if (S8(f + 430) != 0) cue = 0x2A;
        else if (mode != 3 && S8(BATTLE + 79) == 0) {
            int32_t fight = S16(BATTLE + 20);
            if (fight == 9 && own == 0) cue = 0x17;
            else if (fight == 8) {
                int32_t stage = S16(BATTLE);
                if (stage == 10) cue = 0x2B;
                else if (stage == 2) cue = 0x24;
            }
        }
    }
    cue = *H(0x08A22D60u + 2 * cue);
out:
    c->r[2] = cue;
    c->r[16] = s0; c->r[31] = ra; c->r[29] += 0x10;
}

void f_08876F44(Cpu *c); void f_08830384(Cpu *c);

/* (list): moves six scrolling entries (16 bytes each, from +0x20) by their signed step (+10 the sign,
   +11 the size): the first three along +4, wrapped into 0..240, the next three along +2, wrapped down
   by 400 from 64; entries with +1 set are not wrapped; ten bits kept. No frame. */
SFA_FUNC(08886454, scroll_six) {
    gaddr p = ARG(0) + 0x20;
    for (int i = 0; i < 3; i++, p += 0x10) {
        int32_t d = S8(p + 10) >= 0 ? *B(p + 11) : (int16_t)-(int32_t)*B(p + 11);
        int32_t v = (int16_t)(d + S16(p + 4));
        if (*B(p + 1) == 0) {
            if (v < 0) v = (int16_t)(v + 0xF0);
            if (!(v < 241)) v = (int16_t)(v - 0xF0);
        }
        *H(p + 4) = (uint16_t)(v & 0x3FF);
    }
    for (int i = 0; i < 3; i++, p += 0x10) {
        int32_t d = S8(p + 10) >= 0 ? *B(p + 11) : (int16_t)-(int32_t)*B(p + 11);
        int32_t v = (int16_t)(d + S16(p + 2));
        if (*B(p + 1) == 0 && !(v < 64)) v = (int16_t)(v - 0x190);
        *H(p + 2) = (uint16_t)(v & 0x3FF);
    }
}

/* (object): two colours of the table 0x08A2B058 by the object's place (+18, +22, low four bits) into
   the list at 0x08A28324 / 0x08A2832A; and, when its count (+74) runs out, the next pair of colours
   (+77 counts them) from 0x08A2B080 into 0x08A2830C / 0x08A28312, with the next wait from 0x08A2B078.
   No frame. */
SFA_FUNC(0889E318, colours_by_place) {
    gaddr o = ARG(0);
    *H(0x08A28324u) = *H(0x08A2B058u + 2 * (uint32_t)(S16(o + 18) & 0xF));
    *H(0x08A2832Au) = *H(0x08A2B058u + 2 * (uint32_t)(S16(o + 22) & 0xF));
    int32_t t = S8(o + 74);
    if (t < 0) return;
    *B(o + 74) = (uint8_t)(t - 1);
    if ((int8_t)(t - 1) != 0) return;
    int32_t i = S8(o + 77);
    *B(o + 77) = (uint8_t)(i + 1);
    *B(o + 74) = (uint8_t)S8(0x08A2B078u + (uint32_t)i);
    int32_t k = (int16_t)(i + i);
    *H(0x08A2830Cu) = *H(0x08A2B080u + 2 * (uint32_t)k);
    *H(0x08A28312u) = *H(0x08A2B080u + 2 * (uint32_t)(int32_t)(int16_t)(k + 1));
}

/* (texture): the bytes a texture's pixels take: its width (+16) times height (+20), which (with the
   format at +4) are read from the picture's header (+0) when not yet known, a GBIX or a PVRT one; by
   the format's high half: 0x500 half a byte a pixel, 0x700 one, else two. No frame. */
SFA_FUNC(089E05A4, texture_bytes) {
    gaddr t = ARG(0), p = t + 4;
    uint32_t n = *W(p + 12) * *W(p + 16);
    if (n == 0) {
        gaddr head = *W(t);
        uint32_t magic = *W(head);
        if (magic == 0x58494247u || magic == 0x54525650u) {
            uint32_t at = magic == 0x58494247u ? 24 : 8;
            *W(p) = ((uint32_t)*H(head + at) << 16) + *H(head + at + 2);
            *W(p + 12) = *H(*W(t) + at + 4);
            uint32_t high = *H(*W(t) + at + 6);
            n = *W(p + 12) * high;
            *W(p + 16) = high;
        }
    }
    uint32_t format = *W(p) >> 16;
    if (format == 0x500) c->r[2] = (n << 2) >> 3;
    else if (format == 0x700) c->r[2] = (n << 3) >> 3;
    else c->r[2] = (n << 4) >> 3;
}

/* Three layers' places from three scroll records 0x30 apart (a 16.16 value's whole part at +0 / +4,
   plus an offset at +16 / +18) into the objects at 0x092E8800, 0x092E88A0 and 0x092E8940. */
static void layers_place(gaddr rec) {
    gaddr o = 0x092E8800u;
    *H(o + 18) = (uint16_t)((*W(rec) >> 16) + (uint32_t)S16(rec + 16));
    uint32_t y = *W(rec + 4) >> 16;
    *H(o + 22) = (uint16_t)y;
    *H(o + 98) = (uint16_t)(y + (uint32_t)S16(rec + 18));
    for (int i = 1; i < 3; i++) {
        rec += 0x30; o += 0xA0;
        uint32_t x = *W(rec) >> 16;
        *H(o + 18) = (uint16_t)x;
        *W(o + 16) = (x + (uint32_t)S16(rec + 16)) << 16;
        y = *W(rec + 4) >> 16;
        *H(o + 22) = (uint16_t)y;
        *W(o + 96) = (y + (uint32_t)S16(rec + 18)) << 16;
    }
}

/* (): the three layer objects placed from the scroll records at 0x08B027B0. No frame. */
SFA_FUNC(088A9794, layers_place_first) { (void)c; layers_place(0x08B027B0u); }

/* (): the same from the second set at 0x08B027C8. No frame. */
SFA_FUNC(088A9880, layers_place_second) { (void)c; layers_place(0x08B027C8u); }


/* (fighter, other): whether the other's coming attack would reach the fighter: from the other's
   animation frame (+28) on to the first frame with an attack box (the box list +416's +16, 12 bytes
   each, +1 the box number); a frame flagged 0xC0 (+1) before one, or a box (+224, 32 bytes each, its
   reach turned by +11) more than 96 away, hands over to 0x08876F44; within reach: whether the other's
   +551 is clear. */
SFA_FUNC(08876F78, attack_reach_check) {
    gaddr a = ARG(0), b = ARG(1);
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr frame = *W(b + 28), boxes = *W(*W(b + 416) + 16);
    *W(c->r[29] + 16) = ra;
    for (;;) {
        uint32_t box = *B(boxes + *H(frame + 8) * 12u + 1);
        if (box != 0) {
            int32_t reach = S16(*W(b + 224) + (box << 5));
            if (*B(b + 11) != 0) reach = -reach;
            uint32_t gap = (((uint32_t)reach + (uint32_t)S16(b + 18) - (uint32_t)S16(a + 18)) + 0x60) & 0xFFFF;
            if (gap < 193) c->r[2] = S8(b + 551) == 0;
            else { c->r[6] = b; ARG(0) = a; ARG(1) = b; c->r[31] = 0x08877020u; f_08876F44(c); }
            break;
        }
        if (S8(frame + 1) & 0xC0) {
            c->r[6] = b; ARG(0) = a; ARG(1) = b; c->r[31] = 0x08877090u; f_08876F44(c);
            break;
        }
        frame += (uint32_t)(S16(frame + 6) * 10);
    }
    c->r[31] = ra; c->r[29] += 0x20;
}

