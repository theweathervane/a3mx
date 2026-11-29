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



