
/* System-side pieces of the library: the save dialog's answer, an event flag asked without waiting,
 * and a word set by an event.
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
#include "../guest_mem.h"

#define SAVE_DIALOG    0x08D5C7C0u   /* the save dialog's parameters: +48 its mode */
#define EVENT_WORD     0x08AD7CD4u

void f_089E3400(Cpu *c);   /* (dialog, mode): its answer */
void hle_sceKernelPollEventFlag(Cpu *c);

/* While the save dialog's mode is 0, 0x089E3400's answer for it; else 0xFFFF0000. */
SFA_FUNC(089E3838, save_answer_mode_0) {
    uint32_t mode = *W(SAVE_DIALOG + 48);
    RETURN(0xFFFF0000u);
    if (mode == 0) { ARG(0) = SAVE_DIALOG; ARG(1) = mode; f_089E3400(c); }
}

/* (-, v): EVENT_WORD set for 1 and cleared for 2. Gives 0. */
SFA_FUNC(089E3EB4, word_7cd4_by_event) {
    uint32_t v = ARG(1);
    if (v == 1) *W(EVENT_WORD) = 1;
    else if (v == 2) *W(EVENT_WORD) = 0;
    RETURN(0);
}

/* (flag, bits): 1 when any of the bits is set in the event flag, asked without waiting (the flag's
   bits come back through the frame, so it stays). */
SFA_FUNC(089E5B68, event_flag_poll) {
    c->r[29] -= 0x20;
    ARG(2) = 1; ARG(3) = c->r[29] + 0x10; hle_sceKernelPollEventFlag(c);
    c->r[29] += 0x20;
    RETURN(c->r[2] == 0 ? 1 : 0);
}

/* (-, -, -, fn): fn runs when there is one. Gives 0. */
SFA_FUNC(089E3A40, run_fourth) {
    uint32_t fn = ARG(3);
    ARG(0) = fn;
    if (fn != 0) {
        uint32_t back = c->r[31];
        c->r[29] -= 0x10;
        rt_call_indirect(c, fn);
        c->r[29] += 0x10;
        c->r[31] = back;
    }
    RETURN(0);
}

/* ---- the event flag's two doors ---- */

void hle_sceKernelSetEventFlag(Cpu *c); void hle_sceKernelClearEventFlag(Cpu *c);

/* (flag, bits): the bits set. */
SFA_FUNC(089E5B30, event_flag_set) { hle_sceKernelSetEventFlag(c); }

/* (flag, bits): the bits cleared (the others kept). */
SFA_FUNC(089E5B4C, event_flag_clear) { ARG(1) = ~ARG(1); hle_sceKernelClearEventFlag(c); }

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





/* The two callbacks the system calls back are made: the memory stick's (0x089E3EB4, named at
   0x08A01DD4, kept at 0x08D64DD4 and given to the stick's driver; deleted again when that fails)
   and the power switch's (0x089E3EE4, named at 0x08A01DDC, kept at 0x08D64DD8 and registered,
   the slot kept at 0x08AD7CD8; deleted again when that fails). A 0x30 frame keeping s0, s1. */
SFA_FUNC(089E3F00, callbacks_make) {
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 36) = s0; *W(sp + 40) = s1; *W(sp + 44) = ra;
    ARG(0) = 0x08A01DD4u; ARG(1) = 0x089E3EB4u; ARG(2) = 0; hle_sceKernelCreateCallback(c);
    c->r[17] = 0x08D60000u;
    c->r[16] = c->r[2];
    *W(0x08D64DD4u) = c->r[2];
    if ((int32_t)c->r[2] >= 0) {
        *W(sp + 32) = c->r[2];
        ARG(3) = 4; c->r[8] = 0; c->r[9] = 0;
        ARG(0) = 0x08A01DC0u; ARG(1) = 0x02415821u; ARG(2) = sp + 0x20; hle_sceIoDevctl(c);
        c->r[16] = 0x08D60000u;
        if ((int32_t)c->r[2] < 0) { ARG(0) = *W(0x08D64DD4u); hle_sceKernelDeleteCallback(c); }
        ARG(0) = 0x08A01DDCu; ARG(1) = 0x089E3EE4u; ARG(2) = 0; hle_sceKernelCreateCallback(c);
        uint32_t cb = c->r[2];
        *W(0x08D64DD8u) = cb;
        if ((int32_t)cb >= 0) {
            ARG(1) = cb;
            ARG(0) = 0xFFFFFFFFu; hle_scePowerRegisterCallback(c);
            *W(0x08AD7CD8u) = c->r[2];
            if ((int32_t)c->r[2] < 0) { ARG(0) = *W(0x08D64DD8u); hle_sceKernelDeleteCallback(c); }
        }
    }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x30;
}


#include "../guest_mem.h"
#define SOUND  0x08E69200u /* the sound's state: it begins with the music file's path; +164 the
                              track's volume, +165 how far its loading is, +166 its number,
                              +167 its stream's state, +172 the thread reading it ahead */
#define TRACKS 0x08AD7F28u /* 8 bytes a track: its name, and a byte for +164 */
#define PATH_FORMAT 0x08AD7F00u

void f_0887C724(Cpu *c);
void f_089E5F54(Cpu *c);
void f_089E600C(Cpu *c);
void f_089E6244(Cpu *c);
void f_089E62F0(Cpu *c);
void f_089F31AC(Cpu *c);
void f_089F3470(Cpu *c);
void hle_sceIoClose(Cpu *c);
void hle_sceIoOpen(Cpu *c);
void hle_sceKernelCreateThread(Cpu *c);
void hle_sceKernelDelayThread(Cpu *c);
void hle_sceKernelLoadModuleByID(Cpu *c);
void hle_sceKernelStartModule(Cpu *c);
void hle_sceKernelStartThread(Cpu *c);
void hle_sceUmdGetDriveStat(Cpu *c);
void f_088082D0(Cpu *c); void f_0887C6E4(Cpu *c); void f_089E6050(Cpu *c); void f_089E63C8(Cpu *c);





/* (name, where): a module is loaded from the disc and started: its path is made from the name
   (the format at 0x08A03763), and once the disc is ready and the file opens (a millisecond
   between tries, and again from the start if the load fails) it is loaded with the options in
   the frame (+164: their size 0x14, `where` twice, and two bytes 0 and 1) and started. The word
   at 0x08A03788 is 1 while the file is open. Returns the module's number. A 0xE0 frame keeping
   s0..s6, with the path at +32 and the start's answer at +160. */
SFA_FUNC(088082D0, module_load_start) {
    uint32_t sv[7], ra = c->r[31];
    for (int i = 0; i < 7; i++) sv[i] = c->r[16 + i];
    c->r[29] -= 0xE0;
    gaddr sp = c->r[29];
    *W(sp + 184) = sv[0]; *W(sp + 188) = sv[1]; *W(sp + 204) = sv[5];
    c->r[16] = ARG(1);
    c->r[17] = ARG(0);
    c->r[21] = sp + 0xA4;
    *W(sp + 192) = sv[2];
    c->r[18] = 0x14;
    *W(sp + 196) = sv[3]; *W(sp + 200) = sv[4]; *W(sp + 208) = sv[6]; *W(sp + 212) = ra;
    ARG(0) = sp + 0xA4; ARG(1) = 0; ARG(2) = 0x14;
    f_089F3470(c);
    *W(sp + 164) = 0x14;
    *W(sp + 168) = c->r[16];
    *W(sp + 172) = c->r[16];
    c->r[20] = 1;
    *B(sp + 180) = 0;
    c->r[19] = sp + 0x20;
    *B(sp + 181) = 1;
    ARG(0) = sp + 0x20; ARG(2) = c->r[17]; ARG(1) = 0x08A03763u;
    f_089F31AC(c);
    c->r[18] = 0x02000001u;
    c->r[17] = 0x08A00000u;
    for (;;) {
        ARG(0) = 0x3E8; hle_sceKernelDelayThread(c);
        hle_sceUmdGetDriveStat(c);
        if ((c->r[2] & 0x20) == 0) continue;
        ARG(0) = c->r[19]; ARG(1) = c->r[18]; ARG(2) = 0;
        hle_sceIoOpen(c);
        c->r[22] = c->r[2];
        if ((int32_t)c->r[22] < 0) continue;
        *W(0x08A03788u) = 1;
        ARG(0) = c->r[22]; ARG(1) = 0; ARG(2) = c->r[21];
        hle_sceKernelLoadModuleByID(c);
        c->r[16] = c->r[2];
        c->r[7] = sp + 0xA0;
        if ((int32_t)c->r[16] >= 0) break;
        ARG(0) = c->r[22]; hle_sceIoClose(c);
        *W(0x08A03788u) = 0;
    }
    ARG(0) = c->r[16]; ARG(1) = 0; ARG(2) = 0; c->r[8] = 0;
    hle_sceKernelStartModule(c);
    ARG(0) = c->r[22]; hle_sceIoClose(c);
    *W(0x08A03788u) = 0;
    c->r[2] = c->r[16];
    for (int i = 0; i < 7; i++) c->r[16 + i] = sv[i];
    c->r[31] = ra; c->r[29] += 0xE0;
}

#include "../guest_mem.h"
#define SOUND 0x08E69200u /* the sound's state: +148 its event flag, +156 the stream's volume,
                             +160 the fade's step, +166 set when the stream is stopped */

void f_08808418(Cpu *c);
void f_089E5B4C(Cpu *c);
void f_089E5B68(Cpu *c);
void f_089E5BC4(Cpu *c);
void f_089EB3E8(Cpu *c);
void f_089EB528(Cpu *c);
void f_089EB878(Cpu *c);
void f_089F3430(Cpu *c);
void f_089F3470(Cpu *c);
void hle_sceAtracDecodeData(Cpu *c);
void hle_sceAtracGetInternalErrorInfo(Cpu *c);
void hle_sceAtracGetRemainFrame(Cpu *c);
void hle_sceIoClose(Cpu *c);
void hle_sceIoOpen(Cpu *c);
void hle_sceIoPollAsync(Cpu *c);
void hle_sceIoReadAsync(Cpu *c);
void hle_sceKernelDcacheWritebackRange(Cpu *c);
void hle_sceKernelDelayThread(Cpu *c);
void hle_sceUmdGetDriveStat(Cpu *c);
void f_089E5D04(Cpu *c); void f_089E68A4(Cpu *c);





/* (path, to, size): a file read whole, waiting for the disc as long as it takes: every failure
   (the disc not ready, the file not opening, the read not starting or failing, or fewer bytes
   read than the 64-bit count at 0x08AD80C8) starts again after a millisecond. 0 when read, the
   memory's cache written back; 1 when the byte at 0x08AD80C2 is set in the meantime. The
   routine at 0x08808418 is told 1 while a read is under way and 0 otherwise. A 0x50 frame
   keeping s0..s8, with the path at +24 and the read's result at +16. */
SFA_FUNC(089E5D04, file_read_blocking) {
    uint32_t sv[10];
    for (int i = 0; i < 8; i++) sv[i] = c->r[16 + i];
    sv[8] = c->r[30]; sv[9] = c->r[31];
    c->r[29] -= 0x50;
    gaddr sp = c->r[29];
    *W(sp + 24) = ARG(0);
    *W(sp + 40) = sv[3]; *W(sp + 48) = sv[5];
    c->r[21] = *W(0x08AD80CCu);
    *W(sp + 32) = sv[1]; *W(sp + 36) = sv[2]; *W(sp + 44) = sv[4]; *W(sp + 52) = sv[6];
    *W(sp + 56) = sv[7]; *W(sp + 60) = sv[8];
    c->r[17] = sp + 0x10;
    c->r[18] = 1;
    c->r[30] = ARG(1);
    c->r[23] = ARG(2);
    c->r[19] = 0x020F0001u;
    c->r[20] = *W(0x08AD80C8u);
    c->r[22] = 0x08AE0000u;
    *W(sp + 28) = sv[0]; *W(sp + 64) = sv[9];
    uint32_t answer;
    for (;;) {
        ARG(0) = 0; f_08808418(c);
        if (*B(0x08AD80C2u) != 0) { answer = c->r[18]; break; }
        ARG(0) = 0x3E8; hle_sceKernelDelayThread(c);
        hle_sceUmdGetDriveStat(c);
        if ((c->r[2] & 0x20) == 0) continue;
        ARG(2) = 0;
        ARG(0) = *W(sp + 24); ARG(1) = c->r[19]; hle_sceIoOpen(c);
        c->r[16] = c->r[2];
        if ((int32_t)c->r[16] < 0) continue;
        ARG(0) = 1; f_08808418(c);
        ARG(2) = c->r[23];
        ARG(0) = c->r[16]; ARG(1) = c->r[30]; hle_sceIoReadAsync(c);
        if (c->r[2] != 0) { ARG(0) = c->r[16]; hle_sceIoClose(c); continue; }
        for (;;) {
            ARG(0) = c->r[16]; ARG(1) = c->r[17]; hle_sceIoPollAsync(c);
            if (c->r[2] != c->r[18]) break;
            ARG(0) = 0x3E8; hle_sceKernelDelayThread(c);
        }
        if (c->r[2] != 0) { ARG(0) = c->r[16]; hle_sceIoClose(c); continue; }
        uint32_t hi = *W(sp + 20), lo = *W(sp + 16);
        if ((hi == c->r[21] && lo < c->r[20]) || (int32_t)hi < (int32_t)c->r[21]) {
            ARG(0) = c->r[16]; hle_sceIoClose(c);
            continue;
        }
        ARG(0) = c->r[30]; ARG(1) = c->r[23]; hle_sceKernelDcacheWritebackRange(c);
        ARG(0) = c->r[16]; hle_sceIoClose(c);
        ARG(0) = 0; f_08808418(c);
        answer = 0;
        break;
    }
    c->r[2] = answer;
    for (int i = 0; i < 8; i++) c->r[16 + i] = sv[i];
    c->r[30] = sv[8]; c->r[31] = sv[9];
    c->r[29] += 0x50;
}

#include "../guest_mem.h"
#define FONT_LIB 0x08E65C68u /* the font library's handle */
#define FONT     0x08E65C6Cu /* the open font's handle */

void f_089F3470(Cpu *c);
void hle___sceSasSetPitch(Cpu *c);
void hle___sceSasSetSimpleADSR(Cpu *c);
void hle___sceSasSetVolume(Cpu *c);
void hle_sceFontFindOptimumFont(Cpu *c);
void hle_sceFontGetFontInfo(Cpu *c);
void hle_sceFontGetFontList(Cpu *c);
void hle_sceFontGetNumFontList(Cpu *c);
void hle_sceFontNewLib(Cpu *c);
void hle_sceFontOpen(Cpu *c);
void f_089E4C0C(Cpu *c); void f_089ECA14(Cpu *c);





/* The system's font is opened: a font library (its parameters at 0x08AD7ED0), the list of fonts
   (to 0x08E65C70), the font that best fits a height of 10.0, opened (once more with 2 at the
   style's +26 when the first try fails), and its information read to 0x08E67020; the word at
   0x08AD7EFC is then set. Any failure leaves it clear. A 0xD0 frame keeping s0..s3, with the
   error word at +16 and the style wanted from +20. */
SFA_FUNC(089E4C0C, font_open) {
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], s3 = c->r[19], ra = c->r[31];
    c->r[29] -= 0xD0;
    gaddr sp = c->r[29];
    gaddr err = sp + 0x10, style = sp + 0x14;
    *W(sp + 192) = s1; *W(sp + 188) = s0; *W(sp + 196) = s2; *W(sp + 200) = s3; *W(sp + 204) = ra;
    c->r[17] = err;
    ARG(0) = 0x08AD7ED0u; ARG(1) = err; hle_sceFontNewLib(c);
    c->r[16] = 0x08E60000u;
    *W(FONT_LIB) = c->r[2];
    do {
        if (*W(err) != 0) break;
        ARG(0) = *W(FONT_LIB); ARG(1) = err; hle_sceFontGetNumFontList(c);
        if (*W(err) != 0) break;
        ARG(0) = *W(FONT_LIB); ARG(1) = 0x08E65C70u; ARG(2) = c->r[2]; hle_sceFontGetFontList(c);
        c->r[18] = style;
        if (*W(err) != 0) break;
        ARG(0) = style; ARG(1) = 0; ARG(2) = 0xA8; f_089F3470(c);
        *H(sp + 46) = 0;
        *H(sp + 40) = 0;
        *H(sp + 42) = 0;
        c->f[12] = 0x41200000u;
        *W(sp + 20) = 0x41200000u;
        ARG(0) = *W(FONT_LIB); ARG(1) = style; ARG(2) = err; hle_sceFontFindOptimumFont(c);
        uint32_t index = c->r[2];
        c->r[19] = index;
        if (*W(err) != 0) break;
        ARG(3) = err;
        ARG(0) = *W(FONT_LIB); ARG(1) = index; ARG(2) = 0; hle_sceFontOpen(c);
        c->r[18] = 0x08E60000u;
        *W(FONT) = c->r[2];
        if (*W(err) != 0) {
            *H(sp + 46) = 2;
            ARG(3) = err;
            ARG(0) = *W(FONT_LIB); ARG(1) = index; ARG(2) = 0; hle_sceFontOpen(c);
            *W(FONT) = c->r[2];
            if (*W(err) != 0) break;
        }
        ARG(0) = *W(FONT); ARG(1) = 0x08E67020u; hle_sceFontGetFontInfo(c);
        *W(err) = c->r[2];
        if (c->r[2] != 0) break;
        *W(0x08AD7EFCu) = 1;
    } while (0);
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[19] = s3; c->r[31] = ra; c->r[29] += 0xD0;
}



/* Tail of the save start: the busy result 0xFFFFFF05. */
SFA_FUNC(089E3B64, save_start_busy) { c->r[2] = 0xFFFFFF05u; }

/* The stub library calls after 089E403C: each returns 0 or nothing. */
SFA_FUNC(089E4044, stub_zero_1) { c->r[2] = 0; }

SFA_FUNC(089E404C, stub_none_1) { (void)c; }

SFA_FUNC(089E4054, stub_zero_2) { c->r[2] = 0; }

SFA_FUNC(089E405C, stub_none_2) { (void)c; }

SFA_FUNC(089E4064, stub_zero_3) { c->r[2] = 0; }

SFA_FUNC(089E406C, stub_zero_4) { c->r[2] = 0; }

SFA_FUNC(089E4074, stub_none_3) { (void)c; }

SFA_FUNC(089E407C, stub_zero_5) { c->r[2] = 0; }

SFA_FUNC(089E4084, stub_zero_6) { c->r[2] = 0; }

SFA_FUNC(089E408C, stub_zero_7) { c->r[2] = 0; }

SFA_FUNC(089E4094, stub_zero_8) { c->r[2] = 0; }

SFA_FUNC(089E409C, stub_zero_9) { c->r[2] = 0; }

SFA_FUNC(089E40A4, stub_zero_10) { c->r[2] = 0; }



/* Tail: with a1's top bit set the word at 0x08AD7CD4 cleared; 0. */
SFA_FUNC(089E3EE4, save_flag_clear) {
    if (ARG(1) & 0x80000000u) *W(0x08AD7CD4u) = 0;
    c->r[2] = 0;
}



void f_089F3430(Cpu *c);

/* (a, f): 0x089F3430 (a, f's +88, f's +92); f's +92 in 512-byte blocks returned. */
SFA_FUNC(089E3A78, read_blocks) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    c->r[16] = c->r[5];
    c->r[5] = *W(c->r[16] + 88);
    *W(c->r[29] + 20) = c->r[31];
    c->r[6] = *W(c->r[16] + 92);
    f_089F3430(c);
    ARG(0) = *W(c->r[16] + 92);
    c->r[2] = (ARG(0) + 0x1FF) >> 9;
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



void f_089E3868(Cpu *c);

/* (o): the memory an object set needs: the 0x8000-aligned sizes (0x089E3868) of the +124 block
 * and a 0x1330 header, plus each of the four optional parts (+1412.., +1428.., +1444.., +1460..)
 * whose two flag words are set, sized by its third word; then one 0x8000 page per 1024 parts
 * counted (the count starts at 3 and adds one per part present). A 0x30 frame keeping s0..s3. */
SFA_FUNC(089E3890, object_set_memory_size) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 16) = c->r[16];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[19];
    *W(sp + 32) = c->r[31];
    uint32_t o = ARG(0);
    ARG(0) = *W(o + 124); ARG(1) = 0x8000; f_089E3868(c);
    uint32_t total = c->r[2];
    ARG(0) = 0x1330; ARG(1) = 0x8000; f_089E3868(c);
    total += c->r[2];
    uint32_t count = 3;
    static const uint32_t part[4] = { 1412, 1428, 1444, 1460 };
    static const uint32_t ra[4] = { 0x089E38F4u, 0x089E3920u, 0x089E394Cu, 0x089E3978u };
    for (int k = 0; k < 4; k++) {
        if (*W(o + part[k]) == 0 || *W(o + part[k] + 4) == 0) continue;
        ARG(0) = *W(o + part[k] + 8); ARG(1) = 0x8000; c->r[31] = ra[k]; f_089E3868(c);
        total += c->r[2];
        count++;
    }
    DIVU(c, count, 0x400u);
    ARG(0) = (c->lo + 1) << 15;
    c->r[2] = total + ARG(0);

    c->r[31] = *W(sp + 32);
    c->r[29] += 0x30;
}



void hle_sceFontClose(Cpu *c);
void hle_sceFontDoneLib(Cpu *c);
void hle_sceKernelWaitEventFlag(Cpu *c);

/* Closes the font (0x08E65C6C) and its library (0x08E65C68) when the font system is up
 * (0x08AD7EFC). */
SFA_FUNC(089E4D54, font_shutdown) {
    c->r[29] -= 0x20;
    ARG(0) = *W(0x08AD7EFCu);
    *W(c->r[29] + 16) = c->r[31];
    int up = ARG(0) != 0;
    ARG(0) = 0x08E60000u;
    if (up) {
        ARG(0) = *W(0x08E65C6Cu);
        hle_sceFontClose(c);
        ARG(0) = *W(0x08E65C68u);
        hle_sceFontDoneLib(c);
    }
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}

/* (id, bits): waits for the bits (mode 1, the result on the stack, no timeout). */
SFA_FUNC(089E5BA0, event_flag_wait) {
    c->r[29] -= 0x30;
    ARG(3) = c->r[29] + 0x20;
    ARG(2) = 1;
    *W(c->r[29] + 36) = c->r[31];
    c->r[8] = 0;
    hle_sceKernelWaitEventFlag(c);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}



void hle_sceIoDevctl(Cpu *c);
void hle_sceKernelDeleteCallback(Cpu *c);
void hle_scePowerUnregisterCallback(Cpu *c);

/* The system callbacks' removal at exit: the power callback (0x08AD7CD8), the exit callback
 * (0x08D64DD8), and the memory stick callback (0x08D64DD4, unregistered from the ms device
 * by devctl 0x02415822) deleted. A 0x30 frame keeping s0. */
SFA_FUNC(089E3FC8, system_callbacks_remove) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 36) = c->r[16];
    *W(sp + 40) = c->r[31];
    ARG(0) = *W(0x08AD7CD8u);
    hle_scePowerUnregisterCallback(c);
    ARG(0) = *W(0x08D64DD8u);
    hle_sceKernelDeleteCallback(c);
    *W(sp + 32) = *W(0x08D64DD4u);
    ARG(0) = 0x08A01DC0u; ARG(1) = 0x02415822u; ARG(2) = sp + 0x20; ARG(3) = 4; c->r[8] = 0; c->r[9] = 0;
    hle_sceIoDevctl(c);
    ARG(0) = *W(0x08D64DD4u);
    hle_sceKernelDeleteCallback(c);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}

