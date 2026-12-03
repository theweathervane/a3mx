
/* System-side pieces of the library: the save dialog's answer, an event flag asked without waiting,
 * and a word set by an event.
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
#include "../frames.h"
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
    frame_alloc(c, 0x20);
    ARG(2) = 1; ARG(3) = frame_at(c, 0x10); hle_sceKernelPollEventFlag(c);
    frame_free(c, 0x20);
    RETURN(RESULT == 0 ? 1 : 0);
}

/* (-, -, -, fn): fn runs when there is one. Gives 0. */
SFA_FUNC(089E3A40, run_fourth) {
    uint32_t fn = ARG(3);
    ARG(0) = fn;
    if (fn != 0) {
        uint32_t back = return_address(c);
        frame_alloc(c, 0x10);
        rt_call_indirect(c, fn);
        frame_free(c, 0x10);
        set_return_address(c, back);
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
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 36) = s0; *W(sp + 40) = s1; *W(sp + 44) = ra;
    ARG(0) = 0x08A01DD4u; ARG(1) = 0x089E3EB4u; ARG(2) = 0; hle_sceKernelCreateCallback(c);
    c->r[17] = 0x08D60000u;
    c->r[16] = RESULT;
    *W(0x08D64DD4u) = RESULT;
    if ((int32_t)RESULT >= 0) {
        *W(sp + 32) = RESULT;
        ARG(3) = 4; c->r[8] = 0; c->r[9] = 0;
        ARG(0) = 0x08A01DC0u; ARG(1) = 0x02415821u; ARG(2) = sp + 0x20; hle_sceIoDevctl(c);
        c->r[16] = 0x08D60000u;
        if ((int32_t)RESULT < 0) { ARG(0) = *W(0x08D64DD4u); hle_sceKernelDeleteCallback(c); }
        ARG(0) = 0x08A01DDCu; ARG(1) = 0x089E3EE4u; ARG(2) = 0; hle_sceKernelCreateCallback(c);
        uint32_t cb = RESULT;
        *W(0x08D64DD8u) = cb;
        if ((int32_t)cb >= 0) {
            ARG(1) = cb;
            ARG(0) = 0xFFFFFFFFu; hle_scePowerRegisterCallback(c);
            *W(0x08AD7CD8u) = RESULT;
            if ((int32_t)RESULT < 0) { ARG(0) = *W(0x08D64DD8u); hle_sceKernelDeleteCallback(c); }
        }
    }
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x30);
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
    gaddr s6 = get_s(c, 6);
    gaddr s5 = get_s(c, 5);
    gaddr s3 = get_s(c, 3);
    gaddr s2 = get_s(c, 2);
    gaddr s1 = get_s(c, 1);
    gaddr s0 = get_s(c, 0);
    uint32_t sv[7], ra = return_address(c);
    for (int i = 0; i < 7; i++) sv[i] = c->r[16 + i];
    gaddr sp = frame_alloc(c, 0xE0);
    *W(sp + 184) = sv[0]; *W(sp + 188) = sv[1]; *W(sp + 204) = sv[5];
    s0 = set_s(c, 0, ARG(1));
    s1 = set_s(c, 1, ARG(0));
    s5 = set_s(c, 5, sp + 0xA4);
    *W(sp + 192) = sv[2];
    s2 = set_s(c, 2, 0x14);
    *W(sp + 196) = sv[3]; *W(sp + 200) = sv[4]; *W(sp + 208) = sv[6]; *W(sp + 212) = ra;
    ARG(0) = sp + 0xA4; ARG(1) = 0; ARG(2) = 0x14;
    f_089F3470(c);
    *W(sp + 164) = 0x14;
    *W(sp + 168) = s0;
    *W(sp + 172) = s0;
    set_s(c, 4, 1);
    *B(sp + 180) = 0;
    s3 = set_s(c, 3, sp + 0x20);
    *B(sp + 181) = 1;
    ARG(0) = sp + 0x20; ARG(2) = s1; ARG(1) = 0x08A03763u;
    f_089F31AC(c);
    s2 = set_s(c, 2, 0x02000001u);
    s1 = set_s(c, 1, 0x08A00000u);
    for (;;) {
        ARG(0) = 0x3E8; hle_sceKernelDelayThread(c);
        hle_sceUmdGetDriveStat(c);
        if ((RESULT & 0x20) == 0) continue;
        ARG(0) = s3; ARG(1) = s2; ARG(2) = 0;
        hle_sceIoOpen(c);
        s6 = set_s(c, 6, RESULT);
        if ((int32_t)s6 < 0) continue;
        *W(0x08A03788u) = 1;
        ARG(0) = s6; ARG(1) = 0; ARG(2) = s5;
        hle_sceKernelLoadModuleByID(c);
        s0 = set_s(c, 0, RESULT);
        ARG(3) = sp + 0xA0;
        if ((int32_t)s0 >= 0) break;
        ARG(0) = s6; hle_sceIoClose(c);
        *W(0x08A03788u) = 0;
    }
    ARG(0) = s0; ARG(1) = 0; ARG(2) = 0; set_reg(c, R_T0, 0);
    hle_sceKernelStartModule(c);
    ARG(0) = s6; hle_sceIoClose(c);
    *W(0x08A03788u) = 0;
    RETURN(s0);
    for (int i = 0; i < 7; i++) c->r[16 + i] = sv[i];
    set_return_address(c, ra); frame_free(c, 0xE0);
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
    for (int i = 0; i < 8; i++) sv[i] = get_s(c, i);
    sv[8] = get_reg(c, R_S8); sv[9] = return_address(c);
    gaddr sp = frame_alloc(c, 0x50);
    *W(sp + 24) = ARG(0);
    *W(sp + 40) = sv[3]; *W(sp + 48) = sv[5];
    set_s(c, 5, *W(0x08AD80CCu));
    *W(sp + 32) = sv[1]; *W(sp + 36) = sv[2]; *W(sp + 44) = sv[4]; *W(sp + 52) = sv[6];
    *W(sp + 56) = sv[7]; *W(sp + 60) = sv[8];
    set_s(c, 1, sp + 0x10);
    set_s(c, 2, 1);
    set_reg(c, R_S8, ARG(1));
    set_s(c, 7, ARG(2));
    set_s(c, 3, 0x020F0001u);
    set_s(c, 4, *W(0x08AD80C8u));
    set_s(c, 6, 0x08AE0000u);
    *W(sp + 28) = sv[0]; *W(sp + 64) = sv[9];
    uint32_t answer;
    for (;;) {
        ARG(0) = 0; f_08808418(c);
        if (*B(0x08AD80C2u) != 0) { answer = get_s(c, 2); break; }
        ARG(0) = 0x3E8; hle_sceKernelDelayThread(c);
        hle_sceUmdGetDriveStat(c);
        if ((RESULT & 0x20) == 0) continue;
        ARG(2) = 0;
        ARG(0) = *W(sp + 24); ARG(1) = get_s(c, 3); hle_sceIoOpen(c);
        set_s(c, 0, RESULT);
        if ((int32_t)get_s(c, 0) < 0) continue;
        ARG(0) = 1; f_08808418(c);
        ARG(2) = get_s(c, 7);
        ARG(0) = get_s(c, 0); ARG(1) = get_reg(c, R_S8); hle_sceIoReadAsync(c);
        if (RESULT != 0) { ARG(0) = get_s(c, 0); hle_sceIoClose(c); continue; }
        for (;;) {
            ARG(0) = get_s(c, 0); ARG(1) = get_s(c, 1); hle_sceIoPollAsync(c);
            if (RESULT != get_s(c, 2)) break;
            ARG(0) = 0x3E8; hle_sceKernelDelayThread(c);
        }
        if (RESULT != 0) { ARG(0) = get_s(c, 0); hle_sceIoClose(c); continue; }
        uint32_t hi = *W(sp + 20), lo = *W(sp + 16);
        if ((hi == get_s(c, 5) && lo < get_s(c, 4)) || (int32_t)hi < (int32_t)get_s(c, 5)) {
            ARG(0) = get_s(c, 0); hle_sceIoClose(c);
            continue;
        }
        ARG(0) = get_reg(c, R_S8); ARG(1) = get_s(c, 7); hle_sceKernelDcacheWritebackRange(c);
        ARG(0) = get_s(c, 0); hle_sceIoClose(c);
        ARG(0) = 0; f_08808418(c);
        answer = 0;
        break;
    }
    RETURN(answer);
    for (int i = 0; i < 8; i++) set_s(c, i, sv[i]);
    set_reg(c, R_S8, sv[8]); set_return_address(c, sv[9]);
    frame_free(c, 0x50);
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
    gaddr sp = frame_alloc(c, 0xD0);
    gaddr err = sp + 0x10, style = sp + 0x14;
    *W(sp + 192) = s1; *W(sp + 188) = s0; *W(sp + 196) = s2; *W(sp + 200) = s3; *W(sp + 204) = ra;
    c->r[17] = err;
    ARG(0) = 0x08AD7ED0u; ARG(1) = err; hle_sceFontNewLib(c);
    c->r[16] = 0x08E60000u;
    *W(FONT_LIB) = RESULT;
    do {
        if (*W(err) != 0) break;
        ARG(0) = *W(FONT_LIB); ARG(1) = err; hle_sceFontGetNumFontList(c);
        if (*W(err) != 0) break;
        ARG(0) = *W(FONT_LIB); ARG(1) = 0x08E65C70u; ARG(2) = RESULT; hle_sceFontGetFontList(c);
        c->r[18] = style;
        if (*W(err) != 0) break;
        ARG(0) = style; ARG(1) = 0; ARG(2) = 0xA8; f_089F3470(c);
        *H(sp + 46) = 0;
        *H(sp + 40) = 0;
        *H(sp + 42) = 0;
        c->f[12] = 0x41200000u;
        *W(sp + 20) = 0x41200000u;
        ARG(0) = *W(FONT_LIB); ARG(1) = style; ARG(2) = err; hle_sceFontFindOptimumFont(c);
        uint32_t index = RESULT;
        c->r[19] = index;
        if (*W(err) != 0) break;
        ARG(3) = err;
        ARG(0) = *W(FONT_LIB); ARG(1) = index; ARG(2) = 0; hle_sceFontOpen(c);
        c->r[18] = 0x08E60000u;
        *W(FONT) = RESULT;
        if (*W(err) != 0) {
            *H(sp + 46) = 2;
            ARG(3) = err;
            ARG(0) = *W(FONT_LIB); ARG(1) = index; ARG(2) = 0; hle_sceFontOpen(c);
            *W(FONT) = RESULT;
            if (*W(err) != 0) break;
        }
        ARG(0) = *W(FONT); ARG(1) = 0x08E67020u; hle_sceFontGetFontInfo(c);
        *W(err) = RESULT;
        if (RESULT != 0) break;
        *W(0x08AD7EFCu) = 1;
    } while (0);
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[19] = s3; c->r[31] = ra; frame_free(c, 0xD0);
}



/* Tail of the save start: the busy result 0xFFFFFF05. */
SFA_FUNC(089E3B64, save_start_busy) { RETURN(0xFFFFFF05u); }

/* The stub library calls after 089E403C: each returns 0 or nothing. */
SFA_FUNC(089E4044, stub_zero_1) { RETURN(0); }

SFA_FUNC(089E404C, stub_none_1) { (void)c; }

SFA_FUNC(089E4054, stub_zero_2) { RETURN(0); }

SFA_FUNC(089E405C, stub_none_2) { (void)c; }

SFA_FUNC(089E4064, stub_zero_3) { RETURN(0); }

SFA_FUNC(089E406C, stub_zero_4) { RETURN(0); }

SFA_FUNC(089E4074, stub_none_3) { (void)c; }

SFA_FUNC(089E407C, stub_zero_5) { RETURN(0); }

SFA_FUNC(089E4084, stub_zero_6) { RETURN(0); }

SFA_FUNC(089E408C, stub_zero_7) { RETURN(0); }

SFA_FUNC(089E4094, stub_zero_8) { RETURN(0); }

SFA_FUNC(089E409C, stub_zero_9) { RETURN(0); }

SFA_FUNC(089E40A4, stub_zero_10) { RETURN(0); }



/* Tail: with a1's top bit set the word at 0x08AD7CD4 cleared; 0. */
SFA_FUNC(089E3EE4, save_flag_clear) {
    if (ARG(1) & 0x80000000u) *W(0x08AD7CD4u) = 0;
    RETURN(0);
}



void f_089F3430(Cpu *c);

/* (a, f): 0x089F3430 (a, f's +88, f's +92); f's +92 in 512-byte blocks returned. */
SFA_FUNC(089E3A78, read_blocks) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 16, 0);
    gaddr s0 = set_s(c, 0, ARG(1));
    ARG(1) = *W(s0 + 88);
    frame_keep_ra(c, 20);
    ARG(2) = *W(s0 + 92);
    call(c, f_089F3430, 0x089E3A94u);
    ARG(0) = *W(s0 + 92);
    RETURN((ARG(0) + 0x1FF) >> 9);
    frame_take_s(c, 16, 0);
    frame_take_ra(c, 20);
    frame_free(c, 0x20);
}



void f_089E3868(Cpu *c);

/* (o): the memory an object set needs: the 0x8000-aligned sizes (0x089E3868) of the +124 block
 * and a 0x1330 header, plus each of the four optional parts (+1412.., +1428.., +1444.., +1460..)
 * whose two flag words are set, sized by its third word; then one 0x8000 page per 1024 parts
 * counted (the count starts at 3 and adds one per part present). A 0x30 frame keeping s0..s3. */
SFA_FUNC(089E3890, object_set_memory_size) {
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 16) = get_s(c, 0);
    *W(sp + 20) = get_s(c, 1);
    *W(sp + 24) = get_s(c, 2);
    *W(sp + 28) = get_s(c, 3);
    *W(sp + 32) = c->r[31];
    uint32_t o = ARG(0);
    ARG(0) = *W(o + 124); ARG(1) = 0x8000; call(c, f_089E3868, 0x089E38BCu);
    uint32_t total = RESULT;
    ARG(0) = 0x1330; ARG(1) = 0x8000; call(c, f_089E3868, 0x089E38CCu);
    total += RESULT;
    uint32_t count = 3;
    static const uint32_t part[4] = { 1412, 1428, 1444, 1460 };
    static const uint32_t ra[4] = { 0x089E38F4u, 0x089E3920u, 0x089E394Cu, 0x089E3978u };
    for (int k = 0; k < 4; k++) {
        if (*W(o + part[k]) == 0 || *W(o + part[k] + 4) == 0) continue;
        ARG(0) = *W(o + part[k] + 8); ARG(1) = 0x8000; call(c, f_089E3868, ra[k]);
        total += RESULT;
        count++;
    }
    DIVU(c, count, 0x400u);
    ARG(0) = (c->lo + 1) << 15;
    RETURN(total + ARG(0));

    c->r[31] = *W(sp + 32);
    frame_free(c, 0x30);
}



void hle_sceFontClose(Cpu *c);
void hle_sceFontDoneLib(Cpu *c);
void hle_sceKernelWaitEventFlag(Cpu *c);

/* Closes the font (0x08E65C6C) and its library (0x08E65C68) when the font system is up
 * (0x08AD7EFC). */
SFA_FUNC(089E4D54, font_shutdown) {
    frame_ra_in(c);
    ARG(0) = *W(0x08AD7EFCu);
    int up = ARG(0) != 0;
    ARG(0) = 0x08E60000u;
    if (up) {
        ARG(0) = *W(0x08E65C6Cu);
        call(c, hle_sceFontClose, 0x089E4D74u);
        ARG(0) = *W(0x08E65C68u);
        call(c, hle_sceFontDoneLib, 0x089E4D80u);
    }
    frame_out(c);
}

/* (id, bits): waits for the bits (mode 1, the result on the stack, no timeout). */
SFA_FUNC(089E5BA0, event_flag_wait) {
    frame_alloc(c, 0x30);
    ARG(3) = frame_at(c, 0x20);
    ARG(2) = 1;
    frame_keep_ra(c, 36);
    c->r[8] = 0;
    call(c, hle_sceKernelWaitEventFlag, 0x089E5BB8u);
    frame_take_ra(c, 36);
    frame_free(c, 0x30);
}



void hle_sceIoDevctl(Cpu *c);
void hle_sceKernelDeleteCallback(Cpu *c);
void hle_scePowerUnregisterCallback(Cpu *c);

/* The system callbacks' removal at exit: the power callback (0x08AD7CD8), the exit callback
 * (0x08D64DD8), and the memory stick callback (0x08D64DD4, unregistered from the ms device
 * by devctl 0x02415822) deleted. A 0x30 frame keeping s0. */
SFA_FUNC(089E3FC8, system_callbacks_remove) {
    gaddr s0 = get_s(c, 0);
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 36) = s0;
    *W(sp + 40) = return_address(c);
    ARG(0) = *W(0x08AD7CD8u);
    call(c, hle_scePowerUnregisterCallback, 0x089E3FE0u);
    ARG(0) = *W(0x08D64DD8u);
    call(c, hle_sceKernelDeleteCallback, 0x089E3FECu);
    *W(sp + 32) = *W(0x08D64DD4u);
    ARG(0) = 0x08A01DC0u; ARG(1) = 0x02415822u; ARG(2) = sp + 0x20; ARG(3) = 4; c->r[8] = 0; c->r[9] = 0;
    call(c, hle_sceIoDevctl, 0x089E401Cu);
    ARG(0) = *W(0x08D64DD4u);
    call(c, hle_sceKernelDeleteCallback, 0x089E4024u);
    set_return_address(c, *W(sp + 40));
    frame_free(c, 0x30);
}



void f_089E4AE4(Cpu *c);
void f_089E4D8C(Cpu *c);
void f_089F3470(Cpu *c);
void hle_sceFontGetCharGlyphImage_Clip(Cpu *c);
void hle_sceFontGetCharInfo(Cpu *c);
void hle_sceKernelDcacheWritebackRange(Cpu *c);
void f_089E4AE4(Cpu *c); void f_089E4D8C(Cpu *c);

/* (buffer, words, w, h): the words drawn into a buffer of w by h, four bits a dot (half of w * h
   bytes, cleared first): each character's place comes from the font (the handle at 0x08E65C6C),
   from the left edge and the line whose height is the word at 0x08E67028 plus 0x80; a 0xD, 0xA
   pair starts a new line 0x578 lower. The buffer is flushed at the end; a failing font call
   leaves at once. A 0xB0 frame keeping s0..s7 and fp. */
SFA_FUNC(089E4D8C, words_draw) {
    gaddr buf = ARG(0), text = ARG(1);
    uint32_t w = ARG(2), h = ARG(3);
    uint32_t sv[10];
    for (int i = 0; i < 8; i++) sv[i] = get_s(c, i);
    sv[8] = get_reg(c, R_S8); sv[9] = return_address(c);
    gaddr sp = frame_alloc(c, 0xB0);
    int64_t m = (int64_t)(int32_t)h * (int32_t)w;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    uint32_t half = (uint32_t)((int32_t)c->lo / 2);
    for (int i = 0; i < 8; i++) *W(sp + 124 + 4 * i) = sv[i];
    *W(sp + 116) = buf;
    *W(sp + 120) = half;
    *W(sp + 156) = sv[8]; *W(sp + 160) = sv[9];
    set_s(c, 4, h); set_s(c, 3, w); set_s(c, 0, text); set_s(c, 1, buf);
    ARG(0) = buf; ARG(1) = 0; ARG(2) = half; f_089F3470(c);
    *W(sp + 32) = 0;
    *H(sp + 44) = (uint16_t)w;
    *H(sp + 46) = (uint16_t)h;
    *H(sp + 48) = (uint16_t)((int32_t)w / 2);
    *H(sp + 50) = 0;
    *W(sp + 52) = buf;
    uint32_t line = *W(0x08E67020u + 8) + 0x80;
    uint32_t x = 0;
    uint32_t ch = *H(text);
    int failed = 0;
    set_s(c, 2, line); set_s(c, 1, 0);
    if (ch != 0) {
        set_s(c, 5, w - 2); set_reg(c, R_S8, 0xA); set_s(c, 7, sp + 0x38); set_s(c, 6, sp + 0x20);
        set_s(c, 4, h - 2); set_s(c, 3, 0x08E60000u);
        while (ch != 0) {
            if (ch == 0xD && *H(text + 2) == 0xA) {
                text += 4;
                x = 0;
                line += 0x578;
            } else {
                set_s(c, 0, text); set_s(c, 1, x); set_s(c, 2, line);
                ARG(0) = *W(0x08E65C6Cu); ARG(1) = ch; ARG(2) = sp + 0x38; hle_sceFontGetCharInfo(c);
                if (RESULT != 0) { failed = 1; break; }
                *W(sp + 36) = x + (*W(sp + 64) << 6);
                *W(sp + 40) = line - (*W(sp + 68) << 6);
                ARG(3) = 0; set_reg(c, R_T0, 0); set_reg(c, R_T1, w - 2); set_reg(c, R_T2, h - 2);
                ARG(0) = *W(0x08E65C6Cu); ARG(1) = *H(text); ARG(2) = sp + 0x20; hle_sceFontGetCharGlyphImage_Clip(c);
                if (RESULT != 0) { failed = 1; break; }
                text += 2;
                x += *W(sp + 104);
            }
            ch = *H(text);
        }
    }
    if (!failed) { ARG(0) = *W(sp + 116); ARG(1) = *W(sp + 120); hle_sceKernelDcacheWritebackRange(c); }
    for (int i = 0; i < 8; i++) set_s(c, i, sv[i]);
    set_reg(c, R_S8, sv[8]); set_return_address(c, sv[9]); frame_free(c, 0xB0);
}

/* (buffer, text): the text's name drawn into the buffer as a strip of 256 by 32. Nothing without
   a buffer. A 0x220 frame keeping s0..s2, with the name's words at sp + 16. */
SFA_FUNC(089E4F28, name_draw) {
    gaddr buf = ARG(0), text = ARG(1);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x220);
    *W(sp + 532) = s1; c->r[17] = buf;
    *W(sp + 528) = s0; *W(sp + 536) = s2; *W(sp + 540) = ra;
    c->r[16] = text;
    if (buf != 0) {
        c->r[18] = sp + 0x10;
        ARG(0) = sp + 0x10; ARG(1) = 0; ARG(2) = 0x200; f_089F3470(c);
        ARG(0) = sp + 0x10; ARG(1) = text; f_089E4AE4(c);
        ARG(3) = 0x20;
        ARG(0) = buf; ARG(1) = sp + 0x10; ARG(2) = 0x100; f_089E4D8C(c);
    }
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; frame_free(c, 0x220);
}



#define SAVE 0x08D5C7C0u /* the save dialog's parameters */

void f_089E3158(Cpu *c);
void f_089E3618(Cpu *c);
void f_089E3620(Cpu *c);
void f_089E3868(Cpu *c);
void hle_sceKernelPowerLock(Cpu *c);
void hle_sceUtilitySavedataInitStart(Cpu *c);
void f_089E3618(Cpu *c); void f_089E3620(Cpu *c); void f_089E3868(Cpu *c);

/* (n, unit): n rounded up to a multiple of unit. */
SFA_FUNC(089E3868, round_up_to_unit) {
    uint32_t unit = ARG(1);
    DIVU(c, ARG(0) + unit - 1, unit);
    ARG(0) = c->lo;
    int64_t m = (int64_t)(int32_t)ARG(0) * (int32_t)unit;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    RETURN(c->lo);
}

/* (n): the room a save of n bytes needs, in the stick's units (the word at 0x08D5CDC0): n, the
   0x1330 bytes of its header and the 0x2AFD of its picture each rounded up, and one unit more
   than four divided by a thirty-second of the unit. A frame keeping s0..s2. */
SFA_FUNC(089E39B8, save_room_needed) {
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    ARG(1) = 0x08D60000u;
    *W(sp + 16) = s0; *W(sp + 20) = s1;
    uint32_t unit = *W(0x08D5CDC0u);
    c->r[17] = unit; c->r[16] = 0x2AFD;
    *W(sp + 24) = s2; *W(sp + 28) = ra;
    ARG(1) = unit; f_089E3868(c);
    c->r[18] = RESULT;
    ARG(0) = 0x1330; ARG(1) = unit; f_089E3868(c);
    c->r[18] += RESULT;
    ARG(0) = 0x2AFD; ARG(1) = unit; f_089E3868(c);
    ARG(1) = (uint32_t)((int32_t)unit >> 5);
    DIVU(c, 4, ARG(1));
    RETURN(c->r[18] + RESULT);
    int64_t m = (int64_t)(int32_t)(c->lo + 1) * (int32_t)unit;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[2] += c->lo;
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; frame_free(c, 0x20);
}

/* (.., a, d, n): a save of d: 0x089E3158's answer for a, the parameters with n blocks of 512
   bytes, the byte at 0x08AD7CCD set, the power switch held, and the dialog. Returns -1 when the
   dialog refuses; else the word at 0x08AD3D38 goes to 0x100 and 0 comes back. A frame keeping
   s0..s2. */
SFA_FUNC(089E3AB0, save_start) {
    uint32_t a = ARG(1), d = ARG(2), n = ARG(3);
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 16) = s0; *W(sp + 20) = s1;
    c->r[16] = n; c->r[17] = d;
    *W(sp + 24) = s2; *W(sp + 28) = ra;
    c->r[18] = SAVE;
    ARG(0) = a; ARG(1) = 0x08D60000u; f_089E3158(c);
    ARG(3) = n << 9; ARG(2) = d;
    ARG(0) = SAVE; ARG(1) = RESULT; f_089E3620(c);
    *B(0x08AD7CCDu) = 1;
    ARG(0) = 0; hle_sceKernelPowerLock(c);
    ARG(0) = SAVE; hle_sceUtilitySavedataInitStart(c);
    if (RESULT & 0x80000000u) {
        f_089E3618(c);
        RETURN(0xFFFFFFFFu);
    } else {
        *W(0x08AD0000u + 15672) = 0x100;
        RETURN(0);
    }
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; frame_free(c, 0x20);
}


/* (v): the word at 0x08A03788 = v. */
SFA_FUNC(08808418, set_08A03788) { *W(0x08A03788u) = ARG(0); }

