/* The link's per-peer sender (177 instructions, called every frame for each peer): the peer's queued
   packets merged into one send, sent until the socket would block, and packets meant for several frames
   split back onto the resend queue. Offsets stay numbers until something shows what they are.
 */
#include "step.h"
#include "../guest_mem.h"

void f_088DC18C(Cpu *c); void f_088DC2C4(Cpu *c); void f_088DD124(Cpu *c); void f_088DD314(Cpu *c);
void f_088DF910(Cpu *c); void f_088DFC10(Cpu *c); void f_088E066C(Cpu *c); void f_088E0698(Cpu *c);
void hle_sceKernelWaitSema(Cpu *c); void hle_sceKernelSignalSema(Cpu *c);

/* (id): a peer's queued packets merged, sent and split back onto the resend queue, register
   for register (s0 the id, then the block; s3 the peer's state from 0x088DD314: +0 the bytes
   left, +2 the bytes in the packet, +6 a mark, +8 the packet, +16 its queue; s5 the lock
   0x08A3EB88, fp the link state 0x095236C0, s7 the resend queue). Nothing for the own id. A
   queue with work (or the mark) runs: a packet is gathered from the queue (0x088E0698, several
   merged into one block of 0x088DC18C when two or more wait, alike ones' payloads packed, the
   rest put back by 0x088E066C), sent (0x088DF910, a failure kept in the link state), and once
   all of it is gone either freed or, for a packet to be kept (+8), split back by four-byte
   pieces into 0x14-byte copies on the resend queue. The mark ends in 0x088DFC10. A 0x40 frame
   keeping s0..s7, fp and ra; a second entry at the split. */
static void peer_send_run(Cpu *c, int at_split) {
    gaddr sp = c->r[29];
    if (at_split) { c->r[18] = 0; goto split; }
    c->r[29] -= 0x40;
    sp = c->r[29];
    *W(sp + 24) = c->r[16]; *W(sp + 28) = c->r[17]; *W(sp + 32) = c->r[18]; *W(sp + 36) = c->r[19];
    *W(sp + 40) = c->r[20]; *W(sp + 44) = c->r[21]; *W(sp + 48) = c->r[22]; *W(sp + 52) = c->r[23];
    *W(sp + 56) = c->r[30]; *W(sp + 60) = c->r[31];
    c->r[16] = ARG(0);
    c->r[31] = 0x088E1F2Cu; f_088DD124(c);
    c->r[5] = c->r[16];
    c->r[30] = 0x09520000u;
    if (c->r[5] == c->r[2]) goto out;
    *W(sp + 16) = c->r[5];
    ARG(0) = c->r[5];
    c->r[30] = 0x095236C0u;
    c->r[31] = 0x088E1F48u; f_088DD314(c);
    c->r[19] = c->r[2];
    ARG(0) = 0x81000000u;
    if (c->r[19] == 0) { ARG(0) += 0x1003; *W(c->r[30]) = ARG(0); goto out; }
    ARG(0) = (uint32_t)S8(c->r[19] + 6);
    c->r[5] = *W(c->r[19] + 8);
    c->r[22] = c->r[19] + 0x10;
    c->r[5] |= ARG(0);
    *B(sp + 20) = (uint8_t)ARG(0);
    if (c->r[5] == 0) {
        ARG(0) = *W(c->r[22] + 8);
        c->r[5] = (uint32_t)S8(c->r[30] + 15);
        ARG(0) = (int32_t)ARG(0) < (int32_t)c->r[5];
        if (ARG(0) != 0) { ARG(0) = (uint32_t)S8(sp + 20); goto mark; }
    }
    c->r[23] = c->r[30] + 0x14;
    c->r[21] = 0x08A40000u;
    ARG(0) = *W(c->r[19] + 8);
    for (;;) {
        if (ARG(0) == 0) {
            /* a packet gathered from the queue */
            *H(c->r[19]) = 0;
            ARG(0) = *W(c->r[21] - 5240);
            c->r[5] = 1;
            if (ARG(0) != 0) { c->r[6] = 0; c->r[31] = 0x088E1FACu; hle_sceKernelWaitSema(c); }
            ARG(0) = *W(c->r[22] + 8);
            c->r[5] = (int32_t)ARG(0) < 2;
            ARG(0) <<= 2;
            if (c->r[5] != 0) {
                ARG(0) = c->r[22]; c->r[31] = 0x088E20A8u; f_088E0698(c);
                *W(c->r[19] + 8) = c->r[2];
                if (c->r[2] != 0) { ARG(0) = 4; *H(c->r[19]) = 4; }
                ARG(0) = *W(c->r[21] - 5240);
            } else {
                ARG(0) += 0x10; c->r[31] = 0x088E1FC4u; f_088DC18C(c);
                *W(c->r[19] + 8) = c->r[2];
                if (c->r[2] == 0) ARG(0) = *W(c->r[21] - 5240);
                else {
                    c->r[18] = *W(c->r[22] + 8);
                    c->r[16] = 0;
                    ARG(0) = (int32_t)c->r[16] < (int32_t)c->r[18];
                    c->r[17] = 0;
                    if (ARG(0) == 0) ARG(0) = *W(c->r[21] - 5240);
                    else for (;;) {
                        ARG(0) = c->r[22]; c->r[31] = 0x088E1FE8u; f_088E0698(c);
                        ARG(0) = c->r[2];
                        if (ARG(0) == 0) { ARG(0) = *W(c->r[21] - 5240); break; }
                        c->r[5] = *W(c->r[19] + 8);
                        if (c->r[16] == 0) {
                            /* the first: the whole head copied */
                            c->r[6] = *W(ARG(0));
                            c->r[7] = *W(ARG(0) + 4);
                            c->r[8] = *W(ARG(0) + 8);
                            *W(c->r[5]) = c->r[6];
                            c->r[6] = *W(ARG(0) + 12);
                            *W(c->r[5] + 4) = c->r[7];
                            *W(c->r[5] + 8) = c->r[8];
                            *W(c->r[5] + 12) = c->r[6];
                            c->r[31] = 0x088E207Cu; f_088DC2C4(c);
                            ARG(0) = (uint32_t)S16(c->r[19]) + 4;
                            *H(c->r[19]) = (uint16_t)ARG(0);
                            c->r[16] += 1;
                        } else {
                            c->r[6] = *W(c->r[5] + 4);
                            c->r[7] = *W(ARG(0) + 4);
                            int alike = c->r[6] == c->r[7];
                            if (alike) {
                                c->r[6] = *B(c->r[5] + 8);
                                c->r[7] = *B(ARG(0) + 8);
                                alike = c->r[6] == c->r[7];
                                c->r[6] = ARG(0) + 0xC;
                            }
                            if (alike) {
                                /* alike: its payload word packed on */
                                c->r[5] += c->r[17];
                                c->r[6] = *W(c->r[6]);
                                c->r[5] += 0xC;
                                *W(c->r[5]) = c->r[6];
                                c->r[5] = (uint32_t)S16(c->r[19]) + 4;
                                *H(c->r[19]) = (uint16_t)c->r[5];
                                c->r[31] = 0x088E203Cu; f_088DC2C4(c);
                                c->r[16] += 1;
                            } else {
                                c->r[5] = ARG(0);
                                ARG(0) = c->r[22]; c->r[31] = 0x088E2050u; f_088E066C(c);
                                c->r[16] += 1;
                            }
                        }
                        ARG(0) = (int32_t)c->r[16] < (int32_t)c->r[18];
                        c->r[17] += 4;
                        if (ARG(0) == 0) { ARG(0) = *W(c->r[21] - 5240); break; }
                    }
                }
            }
            if (ARG(0) != 0) {
                c->r[5] = 1; c->r[31] = 0x088E20CCu; hle_sceKernelSignalSema(c);
                c->r[5] = *W(c->r[19] + 8);
            } else c->r[5] = *W(c->r[19] + 8);
            if (c->r[5] == 0) { *H(c->r[19]) = 0; *H(c->r[19] + 2) = 0; goto done; }
            ARG(0) = (uint32_t)S16(c->r[19]);
            if (ARG(0) == 0) {
                ARG(0) = c->r[5]; c->r[31] = 0x088E20ECu; f_088DC2C4(c);
                *W(c->r[19] + 8) = 0;
                *H(c->r[19] + 2) = 0;
                goto done;
            }
            *H(c->r[19] + 2) = (uint16_t)ARG(0);
            ARG(0) = *W(c->r[19] + 8);
            c->r[5] = (uint32_t)S16(c->r[19] + 2);
        } else c->r[5] = (uint32_t)S16(c->r[19] + 2);
        /* the rest of the packet sent */
        c->r[6] = (uint32_t)S16(c->r[19]);
        c->r[7] = ARG(0) + 0xC;
        c->r[5] -= c->r[6];
        c->r[5] = c->r[7] + c->r[5];
        c->r[7] = *W(ARG(0) + 4);
        ARG(0) = *W(sp + 16);
        c->r[31] = 0x088E2128u; f_088DF910(c);
        ARG(0) = c->r[2];
        if ((int32_t)ARG(0) <= 0) {
            if ((int32_t)ARG(0) >= 0) { ARG(0) = (uint32_t)S8(sp + 20); goto mark; }
            *W(c->r[30]) = ARG(0);
            goto done;
        }
        c->r[5] = (uint32_t)S16(c->r[19]);
        ARG(0) = c->r[5] - ARG(0);
        *H(c->r[19]) = (uint16_t)ARG(0);
        ARG(0) = (uint32_t)S16(c->r[19]);
        if (ARG(0) != 0) { ARG(0) = *W(c->r[30]); goto again; }
        ARG(0) = *W(c->r[19] + 8);
        c->r[5] = *B(ARG(0) + 8);
        if (c->r[5] == 0) {
            if (ARG(0) == 0) { ARG(0) = *W(c->r[30]); goto again; }
            c->r[31] = 0x088E228Cu; f_088DC2C4(c);
            *W(c->r[19] + 8) = 0;
            ARG(0) = *W(c->r[30]);
            goto again;
        }
        c->r[20] = (uint32_t)S16(c->r[19] + 2) >> 2;
        c->r[5] = (int32_t)c->r[20] < 2;
        c->r[18] = 0;
        if (c->r[5] != 0) {
            /* one piece: the packet itself back on the resend queue */
            c->r[5] = *W(c->r[21] - 5240);
            if (c->r[5] == 0) c->r[5] = ARG(0);
            else {
                ARG(0) = c->r[5]; c->r[5] = 1; c->r[6] = 0;
                c->r[31] = 0x088E218Cu; hle_sceKernelWaitSema(c);
                ARG(0) = *W(c->r[19] + 8);
                c->r[5] = ARG(0);
            }
            ARG(0) = c->r[23]; c->r[31] = 0x088E219Cu; f_088E066C(c);
            *W(c->r[19] + 8) = 0;
            ARG(0) = *W(c->r[21] - 5240);
            if (ARG(0) != 0) { c->r[5] = 1; c->r[31] = 0x088E21B4u; hle_sceKernelSignalSema(c); }
            ARG(0) = *W(c->r[30]);
            goto again;
        }
split:
        /* several pieces: each four bytes in a 0x14-byte copy of the head */
        c->r[5] = (int32_t)c->r[18] < (int32_t)c->r[20];
        c->r[17] = 0;
        if (c->r[5] != 0) {
            do {
                ARG(0) = 0x14; c->r[31] = 0x088E21D4u; f_088DC18C(c);
                c->r[16] = c->r[2];
                if (c->r[16] != 0) {
                    ARG(0) = *W(c->r[19] + 8);
                    c->r[5] = *W(ARG(0));
                    c->r[6] = *W(ARG(0) + 4);
                    c->r[7] = *W(ARG(0) + 8);
                    *W(c->r[16]) = c->r[5];
                    ARG(0) = *W(ARG(0) + 12);
                    *W(c->r[16] + 4) = c->r[6];
                    *W(c->r[16] + 8) = c->r[7];
                    *W(c->r[16] + 12) = ARG(0);
                    ARG(0) = *W(c->r[19] + 8);
                    c->r[5] = c->r[16] + 0xC;
                    ARG(0) = *W(ARG(0) + c->r[17] + 0xC);
                    *W(c->r[5]) = ARG(0);
                    ARG(0) = *W(c->r[21] - 5240);
                    c->r[5] = 1;
                    if (ARG(0) != 0) { c->r[6] = 0; c->r[31] = 0x088E2230u; hle_sceKernelWaitSema(c); }
                    ARG(0) = c->r[23]; c->r[5] = c->r[16];
                    c->r[31] = 0x088E223Cu; f_088E066C(c);
                    c->r[16] = *W(c->r[21] - 5240);
                    ARG(0) = c->r[16];
                    if (c->r[16] != 0) { c->r[5] = 1; c->r[31] = 0x088E2250u; hle_sceKernelSignalSema(c); }
                }
                c->r[18] += 1;
                ARG(0) = (int32_t)c->r[18] < (int32_t)c->r[20];
                c->r[17] += 4;
            } while (ARG(0) != 0);
            ARG(0) = *W(c->r[19] + 8);
        }
        if (ARG(0) == 0) { ARG(0) = *W(c->r[30]); goto again; }
        c->r[31] = 0x088E2274u; f_088DC2C4(c);
        *W(c->r[19] + 8) = 0;
        ARG(0) = *W(c->r[30]);
again:
        if (ARG(0) != 0) goto done;
        ARG(0) = *W(c->r[19] + 8);
    }
done:
    ARG(0) = (uint32_t)S8(sp + 20);
mark:
    if (ARG(0) != 0) {
        ARG(0) = *W(sp + 16); c->r[31] = 0x088E22C4u; f_088DFC10(c);
        *B(c->r[19] + 6) = 0;
    }
out:
    c->r[16] = *W(sp + 24); c->r[17] = *W(sp + 28); c->r[18] = *W(sp + 32); c->r[19] = *W(sp + 36);
    c->r[20] = *W(sp + 40); c->r[21] = *W(sp + 44); c->r[22] = *W(sp + 48); c->r[23] = *W(sp + 52);
    c->r[30] = *W(sp + 56); c->r[31] = *W(sp + 60);
    c->r[29] += 0x40;
}
SFA_FUNC(088E1EF8, link_peer_send) { peer_send_run(c, 0); }
/* Where the original branches in at the split (s3 the peer, s4 the pieces). */
SFA_FUNC(088E21BC, link_peer_send_at_split) { peer_send_run(c, 1); }
