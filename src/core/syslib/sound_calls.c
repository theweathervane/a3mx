/* The game's own doors to the sound thread (the library's 0x089E6484 ... 0x089E6550): its flag's bits
 * and its tempo. Each passes straight through; what the library gives back is the answer.
 */
#include "../decomp.h"
#include "../guest_mem.h"

void f_089E6550(Cpu *c);   /* (n): the tempo's other way */
void f_089E6500(Cpu *c);   /* (): the flag's bit 0x10 set */
void f_089E6528(Cpu *c);   /* (): the flag's bit 0x10 cleared */
void f_089E6484(Cpu *c);   /* (): the flag's bit 8 set */

/* (n): the tempo's other way, with n cut to 16 bits. */
SFA_FUNC(08809BC8, sound_tempo_other_set) { ARG(0) &= 0xFFFF; f_089E6550(c); }

/* The sound thread's bit 0x10 set and cleared. */
SFA_FUNC(08809FE8, sound_flag_10_on) { f_089E6500(c); }
SFA_FUNC(0880A004, sound_flag_10_off) { f_089E6528(c); }

/* The sound thread's bit 8 set. Returns 0. */
SFA_FUNC(08809FC8, sound_flag_8_on) { f_089E6484(c); RETURN(0); }

/* ---- a sound request by its kind, the sound thread's restart --------------------------------------- */

void f_08809F48(Cpu *c);   /* (n): the entry n names, 0 for none */
void f_089E2480(Cpu *c);   /* (entry, a, b, priority): a record taken */
void f_089E2590(Cpu *c);   /* (entry): its callback entered again */
void f_089E25E8(Cpu *c); void f_089E2644(Cpu *c); void f_089E26A0(Cpu *c);   /* (entry, n, 0) */
void f_089E6458(Cpu *c);   /* the sound thread restarted */

#define SOUND_MISSING  0x0A000001u
#define SOUND_SERIAL   0x092D9EECu   /* u8, 0 - 0x3F: counted on each request done (CALLBACK_FLAGS) */

/* (request): four halves, carried out by the low byte of the first: 1 a record taken by the entry the
   second names, with the third's two bytes and the fourth (the priority); 2 the entry's callback
   entered again; 8, 9, 10 0x089E25E8, 0x089E2644, 0x089E26A0 with the third. SOUND_MISSING for other
   kinds and missing entries (0 for kind 2); done (0), the serial byte counts on. */
SFA_FUNC(08809D78, sound_request_run) {
    gaddr request = ARG(0);
    uint32_t kind = (uint32_t)(int32_t)S16(request) & 0xFF, answer = SOUND_MISSING;
    if (kind == 1 || kind == 2 || (kind >= 8 && kind <= 10)) {
        if (kind == 2) answer = 0;
        ARG(0) = (uint32_t)(int32_t)S16(request + 2); f_08809F48(c);
        gaddr entry = c->r[2];
        ARG(0) = entry;
        if (entry != 0) {
            int32_t third = S16(request + 4);
            if (kind == 1) {
                ARG(1) = (uint32_t)(int32_t)(int8_t)(third >> 8);
                ARG(2) = (uint32_t)(int32_t)(int8_t)third;
                ARG(3) = (uint32_t)(int32_t)(int8_t)S16(request + 6);
                f_089E2480(c);
            } else if (kind == 2) f_089E2590(c);
            else {
                ARG(1) = kind == 10 ? (uint32_t)third : (uint32_t)(int32_t)(int8_t)third; ARG(2) = 0;
                (kind == 8 ? f_089E25E8 : kind == 9 ? f_089E2644 : f_089E26A0)(c);
            }
            answer = c->r[2];
        }
    }
    if (answer == 0) *B(SOUND_SERIAL) = (uint8_t)((*B(SOUND_SERIAL) + 1) & 0x3F);
    RETURN(answer);
}

/* The sound thread's restart behind a 0x10 frame, as the PSP code calls it. */
SFA_FUNC(0887C708, sound_thread_restart_framed) {
    c->r[29] -= 0x10;
    f_089E6458(c);
    c->r[29] += 0x10;
}

/* ---- the sound driver's two bytes ---- */

#define SOUND_VOLUME_FX 0x08AD80C0u  /* u8: the effects' volume */
#define SOUND_BYTE_C1   0x08AD80C1u

/* (v): the effects' volume. */
SFA_FUNC(089E688C, sound_byte_80c0) { *B(SOUND_VOLUME_FX) = (uint8_t)ARG(0); }

/* (v): the byte after it. */
SFA_FUNC(089E6898, sound_byte_80c1) { *B(SOUND_BYTE_C1) = (uint8_t)ARG(0); }

/* ---- the sound thread's flag ---- */

#define SOUND_DRIVER   0x08E69200u   /* +148 its thread's flag, +156 / +160 the tempo, +166 */

void f_089E5B30(Cpu *c);   /* (flag, bits): set */
void f_089E5B4C(Cpu *c);   /* (flag, bits): cleared */

/* The thread's flag gets bit 8, and +166 = 0xFF. */
SFA_FUNC(089E6484, sound_flag_8) {
    ARG(0) = *W(SOUND_DRIVER + 148); ARG(1) = 8; f_089E5B30(c);
    *B(SOUND_DRIVER + 166) = 0xFF;
}

/* The thread's flag gets bit 0x10. */
SFA_FUNC(089E6500, sound_flag_10_set) { ARG(0) = *W(SOUND_DRIVER + 148); ARG(1) = 0x10; f_089E5B30(c); }

/* The thread's flag loses bit 0x10. */
SFA_FUNC(089E6528, sound_flag_10_clear) { ARG(0) = *W(SOUND_DRIVER + 148); ARG(1) = 0x10; f_089E5B4C(c); }

/* (n): the tempo's other way: the flag's bit 0x20 set and 0x40 cleared, +156 = 0 and +160 = 0x8000
   divided by a quarter of n. */
SFA_FUNC(089E6550, sound_tempo_other) {
    uint32_t n = ARG(0) & 0xFFFF;
    ARG(0) = *W(SOUND_DRIVER + 148); ARG(1) = 0x20; f_089E5B30(c);
    ARG(0) = *W(SOUND_DRIVER + 148); ARG(1) = 0x40; f_089E5B4C(c);
    uint32_t quarter = (uint32_t)((int32_t)(n + ((uint32_t)((int32_t)n >> 2) >> 30)) >> 2);
    DIV(c, 0x8000, quarter);
    *W(SOUND_DRIVER + 156) = 0;
    *W(SOUND_DRIVER + 160) = c->lo;
}

/* ---- the sound thread stopped, started and waited for ---- */

#define SOUND_STOPPING 0x08AD80C2u   /* u8 */
#define SOUND_THREAD_NAME 0x08A02090u
#define SOUND_THREAD_ENTRY 0x089E6288u

void hle_sceKernelWaitThreadEnd(Cpu *c); void hle_sceKernelDeleteThread(Cpu *c);
void hle_sceKernelCreateThread(Cpu *c); void hle_sceKernelStartThread(Cpu *c); void hle_sceKernelDelayThread(Cpu *c);
void f_089E600C(Cpu *c); void f_089E5F54(Cpu *c); void f_089E62F0(Cpu *c);

/* The sound thread asked to stop (its flag's bit 8) and, when there is one (+168), waited for with
   SOUND_STOPPING set meanwhile; then all the flag's bits cleared. It waits, so the frame and the
   caller's return address stay. */
SFA_FUNC(089E5F54, sound_thread_stop) {
    uint32_t back = c->r[31];
    c->r[29] -= 0x20;
    ARG(0) = *W(SOUND_DRIVER + 148); ARG(1) = 8; f_089E5B30(c);
    uint32_t thread = *W(SOUND_DRIVER + 168);
    if ((int32_t)thread > 0) { *B(SOUND_STOPPING) = 1; ARG(0) = thread; ARG(1) = 0; hle_sceKernelWaitThreadEnd(c); }
    uint32_t flag = *W(SOUND_DRIVER + 148);
    *B(SOUND_STOPPING) = 0;
    ARG(0) = flag; ARG(1) = 0xFFFFFFFFu; f_089E5B4C(c);
    c->r[29] += 0x20;
    c->r[31] = back;
}

/* The loader's thread (+172), when there is one, waited for and deleted. It waits, so the frame and
   the caller's return address stay. */
SFA_FUNC(089E600C, loader_thread_end) {
    uint32_t thread = *W(SOUND_DRIVER + 172);
    if (thread == 0) return;
    uint32_t back = c->r[31];
    c->r[29] -= 0x20;
    ARG(0) = thread; ARG(1) = 0; hle_sceKernelWaitThreadEnd(c);
    ARG(0) = *W(SOUND_DRIVER + 172); hle_sceKernelDeleteThread(c);
    *W(SOUND_DRIVER + 172) = 0;
    c->r[29] += 0x20;
    c->r[31] = back;
}

/* Waits a millisecond at a time until the driver's +167 is set. The frame and the caller's return
   address stay. */
SFA_FUNC(089E6244, sound_wait_167) {
    uint32_t back = c->r[31];
    c->r[29] -= 0x20;
    while (*B(SOUND_DRIVER + 167) == 0) { ARG(0) = 0x3E8; hle_sceKernelDelayThread(c); }
    c->r[29] += 0x20;
    c->r[31] = back;
}

/* The sound thread started: its state set up (0xC8000 bytes, the flag from +180, the tempo 0x8000),
   and the thread made (priority 0x11, 0x10000 of stack) and started. Gives 0, or -1 when either
   fails. */
SFA_FUNC(089E62F0, sound_thread_start) {
    *W(SOUND_DRIVER + 132) = 0xC8000;
    *W(SOUND_DRIVER + 136) = 0;
    *W(SOUND_DRIVER + 140) = 0;
    uint32_t flag = *W(SOUND_DRIVER + 180);
    *W(SOUND_DRIVER + 144) = 1;
    *W(SOUND_DRIVER + 148) = flag;
    *B(SOUND_DRIVER + 152) = 1;
    *W(SOUND_DRIVER + 156) = 0x8000;
    *W(SOUND_DRIVER + 160) = 0;
    ARG(0) = SOUND_THREAD_NAME; ARG(1) = SOUND_THREAD_ENTRY; ARG(2) = 0x11; ARG(3) = 0x10000; c->r[8] = 0; c->r[9] = 0;
    hle_sceKernelCreateThread(c);
    uint32_t thread = c->r[2];
    *W(SOUND_DRIVER + 168) = thread;
    if ((int32_t)thread < 0) { RETURN(0xFFFFFFFFu); return; }
    ARG(0) = thread; ARG(1) = 0; ARG(2) = 0; hle_sceKernelStartThread(c);
    RETURN(c->r[2] == 0 ? 0 : 0xFFFFFFFFu);
}

/* The sound thread from the start: the loader's thread ended, the sound thread stopped and started
   again. The frame and the caller's return address stay. */
SFA_FUNC(089E6458, sound_thread_restart) {
    uint32_t back = c->r[31];
    c->r[29] -= 0x10;
    f_089E600C(c);
    f_089E5F54(c);
    f_089E62F0(c);
    c->r[29] += 0x10;
    c->r[31] = back;
}

/* ---- the tempo ---- */

void f_089E65BC(Cpu *c);

/* (n): the tempo: the flag's bit 0x40 set and 0x20 cleared, +156 = 0x8000 and +160 = 0x8000 divided by
   a quarter of n. */
SFA_FUNC(089E65BC, sound_tempo) {
    uint32_t n = ARG(0) & 0xFFFF;
    ARG(0) = *W(SOUND_DRIVER + 148); ARG(1) = 0x40; f_089E5B30(c);
    ARG(0) = *W(SOUND_DRIVER + 148); ARG(1) = 0x20; f_089E5B4C(c);
    uint32_t quarter = (uint32_t)((int32_t)(n + ((uint32_t)((int32_t)n >> 2) >> 30)) >> 2);
    DIV(c, 0x8000, quarter);
    *W(SOUND_DRIVER + 156) = 0x8000;
    *W(SOUND_DRIVER + 160) = c->lo;
}

/* (n): the tempo, from the game's side. */
SFA_FUNC(08809BE4, sound_tempo_framed) { ARG(0) &= 0xFFFF; f_089E65BC(c); }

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



/* The path of the track kept at +20 (or +36) of the frame is written at the sound's state. */
static gaddr track_path(Cpu *c, gaddr track_at, gaddr state_at, uint32_t back) {
    gaddr entry = TRACKS + ((uint32_t)*H(track_at) << 3);
    c->r[16] = entry;
    ARG(2) = *W(entry);
    ARG(0) = *W(state_at);
    ARG(1) = PATH_FORMAT;
    c->r[31] = back; f_089F31AC(c);
    return entry;
}

/* (track): the music changes to the track, unless it is the one playing: what plays is stopped,
   the track's path and volume set, and its stream started. A 0x20 frame keeping s0. */
SFA_FUNC(089E63C8, music_change) {
    uint32_t s0 = c->r[16], ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    uint32_t track = ARG(0) & 0xFFFF;
    ARG(1) = track;
    ARG(0) = SOUND;
    c->r[6] = *B(SOUND + 166);
    *W(sp + 24) = s0; *W(sp + 28) = ra;
    if (track != c->r[6]) {
        *H(sp + 20) = (uint16_t)track;
        *W(sp + 16) = SOUND;
        f_089E5F54(c);
        gaddr entry = track_path(c, sp + 20, sp + 16, 0x089E6420u);
        ARG(0) = *B(entry + 4);
        gaddr s = *W(sp + 16);
        ARG(1) = s;
        c->r[6] = *H(sp + 20);
        *B(s + 164) = (uint8_t)ARG(0);
        *B(s + 166) = (uint8_t)c->r[6];
        *B(s + 167) = 0;
        *B(s + 165) = 0;
        f_089E62F0(c);
        f_089E6244(c);
    }
    c->r[16] = s0; c->r[31] = ra; c->r[29] += 0x20;
}

/* (n): the music for the game's number n: the track it stands for, then the change. A 0x20
   frame. */
SFA_FUNC(0887C6E4, music_play_by_number) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = ra;
    ARG(0) &= 0xFFFF; f_0887C724(c);
    ARG(0) = c->r[2] & 0xFF; f_089E63C8(c);
    c->r[31] = ra; c->r[29] += 0x20;
}

/* (track): the track is read ahead while something else plays: for the one playing, +165 just
   becomes 2; else what was being read is given up, the track's path and volume set, and a
   thread (its routine at 0x089E5FB8, kept at +172) started to read the file. A 0x30 frame
   keeping s0. */
SFA_FUNC(089E6050, music_read_ahead) {
    uint32_t s0 = c->r[16], ra = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    uint32_t track = ARG(0) & 0xFFFF;
    ARG(1) = track;
    ARG(0) = SOUND;
    c->r[6] = *B(SOUND + 166);
    *W(sp + 40) = s0; *W(sp + 44) = ra;
    if (track == c->r[6]) {
        ARG(1) = 2;
        *B(SOUND + 165) = 2;
    } else {
        *H(sp + 36) = (uint16_t)track;
        *W(sp + 32) = SOUND;
        f_089E600C(c);
        f_089E5F54(c);
        gaddr entry = track_path(c, sp + 36, sp + 32, 0x089E60C4u);
        gaddr s = *W(sp + 32);
        *B(s + 164) = *B(entry + 4);
        *B(s + 166) = (uint8_t)*H(sp + 36);
        *B(s + 165) = 1;
        *B(s + 167) = 0;
        ARG(0) = 0x08A0207Cu; ARG(1) = 0x089E5FB8u; ARG(2) = 0x11; ARG(3) = 0x10000;
        c->r[8] = 0; c->r[9] = 0;
        hle_sceKernelCreateThread(c);
        ARG(1) = *W(sp + 32);
        ARG(0) = c->r[2];
        *W(ARG(1) + 172) = c->r[2];
        ARG(1) = 0; ARG(2) = 0;
        hle_sceKernelStartThread(c);
    }
    c->r[16] = s0; c->r[31] = ra; c->r[29] += 0x30;
}


#include "../guest_mem.h"
#define OUT_READY  0x08E71C5Cu /* 1 once the output channels are reserved */
#define OUT_MAIN   0x08E72FA8u /* the main output channel's number */
#define OUT_EXTRA  0x08E72FB8u /* three more channels' numbers */
#define SEQ_READY  0x08AD80D0u /* -1 until the sequences are made ready */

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



/* What the sound's start undoes when it fails after the sequences are ready. */
static void start_undo(Cpu *c, uint32_t back) {
    c->r[31] = back; f_089EDC34(c);
    c->r[31] = back + 8; f_089EB67C(c);
}

/* The sound system is started: its tables cleared, the output channels reserved (the main one
   set to 0x400), the sequences made ready for 32 voices, voices 0 to 15 and 24 to 31 set up, the
   core's settings given, and the music stream's event flag (kept at 0x08E692B4) and its thread
   made and started. 0, or -1 when something fails, with what was made undone. The word at
   0x08E692B0 is 1 while the sound runs. A 0x50 frame keeping s0..s2, with a block of eight words
   for the core at +32. */
SFA_FUNC(089E6628, sound_start) {
    uint32_t s0 = c->r[16], s1 = c->r[17], s2 = c->r[18], ra = c->r[31];
    c->r[29] -= 0x50;
    gaddr sp = c->r[29];
    *W(sp + 68) = s1;
    c->r[17] = 0x08E70000u;
    *W(0x08E692B0u) = 1;
    *W(sp + 64) = s0; *W(sp + 72) = s2; *W(sp + 76) = ra;
    ARG(0) = 0x08E67200u; ARG(1) = 0; ARG(2) = 0x2000; f_089F3470(c);
    f_089E575C(c);
    f_089E5968(c);
    ARG(0) = SOUND; ARG(1) = 0; ARG(2) = 0xB0; f_089F3470(c);
    ARG(0) = 0x08AD0000u;
    *W(0x08AD7F24u) = 0;
    f_089E5ED0(c);
    f_089EAB44(c);
    ARG(0) = 0; ARG(1) = 0x400; f_089EB3E8(c);
    ARG(0) = 0x20; f_089ED320(c);
    c->r[18] = 0;
    uint32_t answer = 0xFFFFFFFFu;
    if (c->r[2] == 0) {
        c->r[16] = 0x08E70000u;
        for (; (int32_t)c->r[18] < 16; c->r[18]++) { ARG(0) = c->r[18]; ARG(1) = 0; f_089EDF0C(c); }
        for (c->r[18] = 0x18; (int32_t)c->r[18] < 32; c->r[18]++) { ARG(0) = c->r[18]; ARG(1) = 0; f_089EDF0C(c); }
        ARG(0) = 4; f_089ECFDC(c);
        ARG(0) = 1; ARG(1) = 0; f_089ECF44(c);
        ARG(0) = 0xC00; ARG(1) = 0xC00; f_089ECF90(c);
        *W(sp + 32) = 0xFFFFFFFFu;
        *W(sp + 36) = 4;
        *W(sp + 40) = 0;
        *W(sp + 44) = 0;
        *W(sp + 48) = 0xC00;
        *W(sp + 52) = 0xC00;
        *W(sp + 56) = 1;
        *W(sp + 60) = 0;
        ARG(0) = sp + 0x20; f_089ED9EC(c);
        ARG(3) = 0;
        ARG(0) = 0x08A020A4u; ARG(1) = 0x200; ARG(2) = 0; hle_sceKernelCreateEventFlag(c);
        *W(0x08E692B4u) = c->r[2];
        if ((int32_t)c->r[2] < 0) {
            *W(0x08E692B0u) = 0;
            start_undo(c, 0x089E6840u);
        } else {
            c->r[8] = 0; c->r[9] = 0;
            ARG(3) = 0x10000;
            ARG(0) = 0x08A020B4u; ARG(1) = 0x089E5BECu; ARG(2) = 0x10; hle_sceKernelCreateThread(c);
            ARG(0) = c->r[2];
            ARG(1) = 0;
            if ((int32_t)ARG(0) < 0) {
                ARG(0) = *W(0x08E692B4u);
                *W(0x08E692B0u) = 0;
                hle_sceKernelDeleteEventFlag(c);
                start_undo(c, 0x089E6814u);
            } else {
                ARG(2) = 0;
                hle_sceKernelStartThread(c);
                if (c->r[2] == 0) answer = 0;
                else {
                    ARG(0) = *W(0x08E692B4u);
                    *W(0x08E692B0u) = 0;
                    hle_sceKernelDeleteEventFlag(c);
                    start_undo(c, 0x089E67DCu);
                }
            }
        }
    }
    c->r[2] = answer;
    c->r[16] = s0; c->r[17] = s1; c->r[18] = s2; c->r[31] = ra; c->r[29] += 0x50;
}

/* The thread that reads a music file ahead of time: the file named at the sound's start is read
   to the stream's buffer (+128, of +132 bytes), and +165 becomes 2 when it is there, else 0;
   then the thread ends. A 0x20 frame. */
SFA_FUNC(089E5FB8, music_preload_thread) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 20) = ra;
    f_089E5F04(c);
    *W(sp + 16) = SOUND;
    ARG(0) = SOUND; ARG(1) = *W(SOUND + 128); ARG(2) = *W(SOUND + 132); f_089E5D04(c);
    ARG(0) = *W(sp + 16);
    if ((int32_t)c->r[2] >= 0) { ARG(1) = 2; *B(ARG(0) + 165) = 2; }
    else *B(ARG(0) + 165) = 0;
    ARG(0) = 0; hle_sceKernelExitThread(c);
    c->r[31] = ra; c->r[29] += 0x20;
}

/* (stream): a music stream is opened: its decoder's number (+0, -1 until there is one), the
   sound's event flag (+4) and channel (+8). Unless the file was read ahead (+165 of the sound's
   state) it is read now. The data goes to the decoder, which must say it has no second buffer
   (0x80630022) and give the length in samples (to +12); it is then set to loop for ever. 0, or
   -1 with the decoder let go. A 0x30 frame keeping s0, s1. */
SFA_FUNC(089E6130, music_stream_open) {
    gaddr stream = ARG(0);
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 36) = s0;
    c->r[16] = stream;
    *W(sp + 40) = s1;
    c->r[17] = 0xFFFFFFFFu;
    *W(stream) = 0xFFFFFFFFu;
    *W(stream + 4) = *W(SOUND + 148);
    *W(stream + 8) = *W(SOUND + 144);
    ARG(1) = *B(SOUND + 165);
    *W(sp + 44) = ra;
    uint32_t answer = 0xFFFFFFFFu;
    do {
        ARG(0) = SOUND;
        if (ARG(1) == 0) {
            *W(sp + 32) = SOUND;
            f_089E5F04(c);
            gaddr s = *W(sp + 32);
            ARG(0) = s; ARG(1) = *W(s + 128); ARG(2) = *W(s + 132); f_089E5D04(c);
            ARG(0) = *W(sp + 32);
            if (c->r[2] != 0) break;
        }
        gaddr s = ARG(0);
        uint32_t data = *W(s + 128), size = *W(s + 132);
        ARG(2) = size;
        *B(s + 165) = 0;
        ARG(0) = data; ARG(1) = size; hle_sceAtracSetDataAndGetID(c);
        *W(stream) = c->r[2];
        ARG(0) = c->r[2]; ARG(1) = sp + 0x18; ARG(2) = sp + 0x1C; hle_sceAtracGetSecondBufferInfo(c);
        ARG(1) = 0x80630022u;
        ARG(0) = *W(stream);
        if (c->r[2] != 0x80630022u) {
            hle_sceAtracReleaseAtracID(c);
            break;
        }
        ARG(3) = sp + 0x14;
        ARG(0) = ARG(0); ARG(1) = stream + 0xC; ARG(2) = sp + 0x10; hle_sceAtracGetSoundSample(c);
        ARG(0) = *W(stream);
        if ((int32_t)c->r[2] < 0) {
            hle_sceAtracReleaseAtracID(c);
            break;
        }
        ARG(1) = 0xFFFFFFFFu;
        hle_sceAtracSetLoopNum(c);
        answer = 0;
    } while (0);
    c->r[2] = answer;
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x30;
}

#include "../guest_mem.h"

void f_0880A028(Cpu *c);
void f_0880A0B4(Cpu *c);
void f_089E6130(Cpu *c);
void f_089E6628(Cpu *c);
void f_089E68A4(Cpu *c);
void f_089F34A4(Cpu *c);
void f_089F351C(Cpu *c);
void hle_sceKernelExitDeleteThread(Cpu *c);
void f_0880986C(Cpu *c); void f_089E6288(Cpu *c); void f_089F8E84(Cpu *c);





/* The game's sound is started: its two routines of its own (the first with 0), then the sound
   system; the settings' +71 is set. Returns 0. A 0x20 frame. */
SFA_FUNC(0880986C, game_sound_start) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = ra;
    ARG(0) = 0; f_0880A0B4(c);
    f_0880A028(c);
    f_089E6628(c);
    ARG(0) = 1;
    ARG(1) = 0x08A058A0u;
    *B(0x08A058A0u + 71) = 1;
    c->r[2] = 0;
    c->r[31] = ra; c->r[29] += 0x20;
}

/* The music stream's thread: the stream (kept in the 0x30 frame at +16) is opened and, when that
   works, played to its end, with the sound's +167 set to 1 (or 0xFF when it does not open);
   then the sound's +168 is cleared and the thread ends and is deleted. Keeps s0, s1. */
SFA_FUNC(089E6288, music_thread_entry) {
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    c->r[29] -= 0x30;
    gaddr sp = c->r[29];
    *W(sp + 36) = s1;
    c->r[17] = sp + 0x10;
    *W(sp + 32) = s0; *W(sp + 40) = ra;
    ARG(0) = c->r[17]; f_089E6130(c);
    c->r[16] = SOUND;
    if ((int32_t)c->r[2] >= 0) {
        *B(SOUND + 167) = 1;
        ARG(0) = c->r[17]; f_089E68A4(c);
    } else {
        ARG(0) = 0xFF;
        *B(SOUND + 167) = 0xFF;
    }
    *W(SOUND + 168) = 0;
    ARG(0) = 0; hle_sceKernelExitDeleteThread(c);
    c->r[2] = 0;
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x30;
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



/* Whether one of the stream's requests (bits of the flag at +4 of the stream) is waiting. */
static int requested(Cpu *c, gaddr stream, uint32_t bits, uint32_t back) {
    ARG(0) = *W(stream + 4); ARG(1) = bits; f_089E5B68(c);
    return c->r[2] != 0;
}

/* The block at `from` (in samples from the buffer in s4) goes to the stream's output channel
   (+8 of the stream), n samples of it, at the stream's volume times the music volume (the byte
   at 0x08AD80C1) over 15, the same on both sides. */
static void send_block(Cpu *c, gaddr stream, uint32_t n, uint32_t divisor, uint32_t back, uint32_t back2) {
    ARG(0) = *W(stream + 8); ARG(1) = n; f_089EB3E8(c);
    int64_t m = (int64_t)(int32_t)*W(SOUND + 156) * (int32_t)*B(0x08AD80C1u);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    DIV(c, c->lo, divisor);
    c->r[7] = c->r[20] + (c->r[19] << 2);
    ARG(0) = *W(stream + 8);
    ARG(1) = c->lo;
    ARG(2) = ARG(1);
    c->r[31] = back2; f_089EB528(c);
}

/* (stream): the thread that plays a music stream (+0 its decoder, +4 its requests, +8 its
   channel). Each turn: a fade out (0x40) or in (0x20) moves the volume by the step, between 0
   and 0x8000, and lets go of its request at the end; unless paused (0x10, which waits 1667
   microseconds while no fade runs), more is decoded after what is waiting in the buffer, and
   once 0x800 samples or more wait, whole blocks of 64 are sent; past 0x1800 samples the rest
   moves back to the buffer's start. A stop (8) clears the volume and marks the stream stopped;
   otherwise the turns go on until the decoder says the stream has ended, when what is left is
   sent with silence after it up to 0x800 samples (unless the volume is 0). Then the channel is
   waited for, and the stream closed. A 0x9A20 frame keeping s0..s8, with the buffer inside it
   on a boundary of 64 bytes. */
SFA_FUNC(089E68A4, music_stream_thread) {
    gaddr stream = ARG(0);
    uint32_t sv[10];
    for (int i = 0; i < 8; i++) sv[i] = c->r[16 + i];
    sv[8] = c->r[30]; sv[9] = c->r[31];
    c->r[1] = 0x9A20;
    c->r[29] -= 0x9A20;
    gaddr sp = c->r[29];
    *W(sp + 40) = sv[1]; *W(sp + 52) = sv[4]; *W(sp + 64) = sv[7];
    c->r[17] = stream;
    gaddr buf = (sp + 0x1A1C) & 0xFFFFFFC0u;
    c->r[23] = 0xFFFFFFC0u;
    *W(sp + 44) = sv[2]; *W(sp + 48) = sv[3]; *W(sp + 60) = sv[6];
    gaddr remain = sp + 0x19D4;
    c->r[22] = remain;
    c->r[18] = 0; c->r[19] = 0;
    c->r[20] = buf;
    *W(sp + 36) = sv[0]; *W(sp + 56) = sv[5]; *W(sp + 68) = sv[8]; *W(sp + 72) = sv[9];
    ARG(0) = *W(stream); ARG(1) = remain; hle_sceAtracGetRemainFrame(c);
    c->r[16] = SOUND;
    c->r[30] = 0x80630023u;
    c->r[21] = 0x8000;
    uint32_t volume;
    for (;;) {
        if (requested(c, stream, 0x40, 0x089E691Cu)) {
            int32_t v = (int32_t)(*W(SOUND + 156) - *W(SOUND + 160));
            *W(SOUND + 156) = (uint32_t)v;
            if (v < 0) {
                *W(SOUND + 156) = 0;
                ARG(0) = *W(SOUND + 148); ARG(1) = 0x40; f_089E5B4C(c);
            }
        }
        if (requested(c, stream, 0x20, 0x089E6954u)) {
            int32_t v = (int32_t)(*W(SOUND + 156) + *W(SOUND + 160));
            *W(SOUND + 156) = (uint32_t)v;
            if (0x8000 < v) {
                *W(SOUND + 156) = 0x8000;
                ARG(0) = *W(SOUND + 148); ARG(1) = 0x20; f_089E5B4C(c);
            }
        }
        if (!requested(c, stream, 0x20, 0x089E6994u) && !requested(c, stream, 0x40, 0x089E69A8u)
            && requested(c, stream, 0x10, 0x089E69BCu)) {
            ARG(0) = 0x683; hle_sceKernelDelayThread(c);
        } else {
            ARG(0) = *W(stream);
            ARG(1) = buf + (c->r[18] << 2);
            ARG(2) = sp + 0x19D8;
            ARG(3) = sp + 0x19D0;
            c->r[8] = remain;
            hle_sceAtracDecodeData(c);
            if ((int32_t)c->r[2] < 0 && c->r[2] != c->r[30]) {
                ARG(0) = *W(stream); ARG(1) = sp + 0x19DC; hle_sceAtracGetInternalErrorInfo(c);
                volume = *W(SOUND + 156);
                break;
            }
            c->r[18] += *W(sp + 0x19D8);
            uint32_t waiting = c->r[18] - c->r[19];
            if (waiting >= 0x800) {
                *W(sp + 32) = c->r[30];
                c->r[30] = waiting & 0xFFFFFFC0u;
                send_block(c, stream, c->r[30], 0xF, 0x089E6A30u, 0x089E6A6Cu);
                c->r[19] += c->r[30];
                c->r[30] = *W(sp + 32);
            }
            if (c->r[18] >= 0x1800) {
                c->r[18] -= c->r[19];
                ARG(1) = buf + (c->r[19] << 2);
                ARG(2) = c->r[18] << 2;
                ARG(0) = buf;
                f_089F3430(c);
                c->r[19] = 0;
            }
        }
        if (requested(c, stream, 8, 0x089E6AB8u)) {
            *B(SOUND + 166) = 0xFF;
            *W(SOUND + 156) = 0;
            volume = 0;
            break;
        }
        if (*W(sp + 0x19D0) != 0) { volume = *W(SOUND + 156); break; }
    }
    if (volume != 0 && c->r[19] < c->r[18]) {
        uint32_t waiting = c->r[18] - c->r[19];
        c->r[21] = 0xF;
        ARG(0) = buf + (c->r[18] << 2);
        ARG(2) = (0x800 - waiting) << 2;
        ARG(1) = 0;
        f_089F3470(c);
        send_block(c, stream, 0x800, c->r[21], 0x089E6B1Cu, 0x089E6B54u);
    }
    for (;;) {
        ARG(0) = *W(stream + 8);
        f_089EB878(c);
        if ((int32_t)c->r[2] <= 0) break;
        ARG(0) = 0x3E8; hle_sceKernelDelayThread(c);
    }
    ARG(0) = stream; f_089E5BC4(c);
    for (int i = 0; i < 8; i++) c->r[16 + i] = sv[i];
    c->r[30] = sv[8]; c->r[31] = sv[9];
    c->r[1] = 0x9A20;
    c->r[29] += 0x9A20;
}



/* (n): n rounded up to a multiple of 2048 (2048 * ((n + 2047) / 2048), the division signed). */
SFA_FUNC(088098AC, round_up_2048) {
    int32_t n = (int32_t)(ARG(0) + 0x7FFu);
    ARG(1) = (uint32_t)(n >> 11) >> 21;           /* the sign's correction */
    int32_t q = (int32_t)((uint32_t)n + ARG(1)) >> 11;
    c->r[2] = (uint32_t)q << 11;
}



void f_089E1F68(Cpu *c);
void f_089E30E8(Cpu *c);

/* (on): 0x089E1F68 with the tag 0x4F4E4F4D when on, 0x4F525453 when off, then 0x089E30E8 (on). */
SFA_FUNC(088098E8, power_hold) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[16];
    *W(c->r[29] + 20) = c->r[31];
    if (ARG(0) != 0) { c->r[16] = 1; ARG(0) = 0x4F4E4F4Du; }
    else { c->r[16] = 0; ARG(0) = 0x4F525453u; }
    f_089E1F68(c);
    ARG(0) = c->r[16]; f_089E30E8(c);
    c->r[16] = *W(c->r[29] + 16);
    c->r[31] = *W(c->r[29] + 20);
    c->r[29] += 0x20;
}



/* Tail of the sound thread start: nothing more. */
SFA_FUNC(089E63C0, sound_thread_started) { (void)c; }

/* Tail of the sound start: the word at 0x08E692B0 cleared. */
SFA_FUNC(089E6880, sound_start_clear) {
    *W(0x08E692B0u) = 0;
}



void f_089E63C0(Cpu *c);

/* (v): 0x089E63C0 (v & 0xFFFF); 0. */
SFA_FUNC(08809FA8, sound_thread_start_call) {
    c->r[29] -= 0x20;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) &= 0xFFFF;
    f_089E63C0(c);
    c->r[2] = 0;
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}


#include "../object/step.h"

#define CUE_TABLES 0x092DA0F0u   /* +160: a cue list per (group + bank) */

void f_08809A08(Cpu *c);

/* (bank, volume offset, cue id, pan): ids with any of bits 12 - 15 do nothing. Each entry (+0 command,
   +2 volume, +4 / +6 / +8 / +12 values, +10 pan, +14 next) gives a volume (+2 plus the offset, at most
   7) and a pan (+10, or when that is -0x8000 the caller's pan / 6 - 32 held to -31 .. 31, kept for the
   next entries). By the command's low byte: 0 a full start (commands 2, 8 with +8, 9 with the pan, 10
   with +12, then 1 with +4, whose high byte is offset by the bank for group 3 or for a non-zero high
   byte in command group 4, and +6); 8 with +8; 9 with the pan; anything else (and -1 as a command, then
   skipped) on its own. The next entry (+14, low byte in the same group) follows until it is 0 or -1.
   Three more entries start inside the loop. */
enum { CUE_START, CUE_AT_KIND, CUE_AT_FULL, CUE_AT_OTHER };

static void put(Cpu *c, uint32_t cmd, uint32_t vol, uint32_t a, uint32_t b, uint32_t back) {
    ARG(0) = cmd; ARG(1) = vol; ARG(2) = a; ARG(3) = b;
    c->r[31] = back; f_08809A08(c);
}

static gaddr cue_entry(uint32_t tables, uint32_t bank, uint32_t id) {
    return *W(tables + ((((id & 0xF00) >> 8) + bank) << 2) + 160) + ((id & 0xFF) << 4);
}

static void sound_cue_run(Cpu *c, int entry) {
    gaddr sp, e;
    uint32_t bank, id, v, grp;
    int32_t pan;
    if (entry != CUE_START) {
        /* the original's branches in: the frame and the loop's registers as they stand
           (s0 the entry, s1 the volume, s2 the pan, s3 the id, s5 the bank, a1 the command) */
        sp = c->r[29];
        e = c->r[16]; v = c->r[17]; pan = (int32_t)c->r[18]; id = c->r[19]; bank = c->r[21];
        if (entry == CUE_AT_FULL) { grp = c->r[5] & 0xFF00; goto full_start; }
        if (entry == CUE_AT_OTHER) goto other;
        /* CUE_AT_KIND: a0 the command's low byte, already 8 or more */
        if ((int32_t)ARG(0) < 9) goto kind8;
        if ((int32_t)ARG(0) < 10) goto kind9;
        goto other;
    }
    bank = ARG(0);
    {
        uint32_t ra = c->r[31];
        uint32_t sv[9] = { c->r[16], c->r[17], c->r[18], c->r[19], c->r[20], c->r[21], c->r[22], c->r[23], c->r[30] };
        c->r[29] -= 0x40;
        sp = c->r[29];
        *W(sp + 28) = sv[2]; *W(sp + 32) = sv[3];
        *W(sp + 40) = sv[5];
        *W(sp + 20) = sv[0]; *W(sp + 24) = sv[1]; *W(sp + 36) = sv[4];
        *W(sp + 44) = sv[6]; *W(sp + 48) = sv[7]; *W(sp + 52) = sv[8]; *W(sp + 56) = ra;
    }
    id = ARG(2) & 0xFFFF;
    pan = (int16_t)ARG(3);
    *W(sp + 16) = ARG(1);
    c->r[21] = bank; c->r[19] = id; c->r[18] = (uint32_t)pan;
    ARG(2) = id & 0xF000;
    if ((id & 0xF000) != 0) goto done;
    c->r[22] = CUE_TABLES; c->r[20] = 0xFFFFFFFFu; c->r[30] = 3; c->r[23] = 0x400;
    e = cue_entry(c->r[22], bank, id);
    for (;;) {
        c->r[16] = e;
        {
            int32_t vol = (int16_t)(S16(e + 2) + *W(sp + 16));
            if (vol >= 8) vol = 7;
            c->r[17] = (uint32_t)vol;
            v = (uint32_t)vol;
        }
        {
            int32_t p10 = S16(e + 10);
            if (p10 != -0x8000) pan = p10;
            else {
                DIV(c, (uint32_t)pan, 6);
                pan = (int16_t)((int32_t)c->lo - 32);
                if (pan >= 32) pan = 31;
                if (pan < -31) pan = -31;
            }
        }
        c->r[18] = (uint32_t)pan;
        {
            int32_t cmd = S16(e);
            uint32_t kind = (uint32_t)cmd & 0xFF;
            c->r[5] = (uint32_t)cmd;
            if ((uint32_t)cmd == c->r[20]) {             /* s4: -1, skipped */
                c->r[6] = 0xFFFF8000u;                   /* as the pan test left them */
                ARG(0) = kind;
                goto next;
            }
            if (kind == 8) goto kind8;
            if (kind == 9) goto kind9;
            if (kind != 0) goto other;
            grp = (uint32_t)cmd & 0xFF00;
        }
full_start:
        put(c, (grp | 2) & 0xFFFF, v, 0, 0, 0x0880A218u);
        put(c, (((uint32_t)S16(e) & 0xFF00) | 8) & 0xFFFF, v, (uint32_t)S16(e + 8), 0, 0x0880A238u);
        put(c, (((uint32_t)S16(e) & 0xFF00) | 9) & 0xFFFF, v, (uint32_t)pan, 0, 0x0880A258u);
        put(c, (((uint32_t)S16(e) & 0xFF00) | 0xA) & 0xFFFF, v, (uint32_t)S16(e + 12), 0, 0x0880A278u);
        {
            uint32_t w4 = (uint32_t)S16(e + 4);
            int32_t hi = (int16_t)((w4 & 0xFF00) >> 8);
            uint32_t c0 = (uint32_t)S16(e);
            int32_t shifted;
            /* fp 3 and s7 0x400 */
            if ((uint32_t)hi == c->r[30] || ((c0 & 0xF00) == c->r[23] && hi != 0)) shifted = (int16_t)((uint32_t)(hi + (int32_t)bank) << 8);
            else shifted = (int16_t)((uint32_t)hi << 8);
            put(c, ((c0 & 0xFF00) | 1) & 0xFFFF, v, (uint32_t)(int32_t)(int16_t)((w4 & 0xFF) | (uint32_t)shifted),
                (uint32_t)S16(e + 6), 0x0880A2F0u);
        }
        goto next;
kind8:
        put(c, c->r[5] & 0xFFFF, v, (uint32_t)S16(e + 8), 0, 0x0880A30Cu);
        goto next;
kind9:
        put(c, c->r[5] & 0xFFFF, v, (uint32_t)pan, 0, 0x0880A1F4u);
        goto next;
other:
        put(c, c->r[5] & 0xFFFF, v, 0, 0, 0x0880A328u);
next:
        {
            int32_t nx = S16(e + 14);
            c->r[16] = (uint32_t)nx;
            if ((uint32_t)nx == c->r[20]) break;
            ARG(0) = id & 0xFF00;
            if (nx == 0) break;
            id = ((id & 0xFF00) | (uint32_t)nx) & 0xFFFF;
            c->r[19] = id;
            e = cue_entry(c->r[22], bank, id);
        }
    }
done:
    c->r[16] = *W(sp + 20); c->r[17] = *W(sp + 24); c->r[18] = *W(sp + 28); c->r[19] = *W(sp + 32);
    c->r[20] = *W(sp + 36); c->r[21] = *W(sp + 40); c->r[22] = *W(sp + 44); c->r[23] = *W(sp + 48);
    c->r[30] = *W(sp + 52); c->r[31] = *W(sp + 56);
    c->r[29] += 0x40;
}

SFA_FUNC(0880A0BC, sound_cue_queue) { sound_cue_run(c, CUE_START); }

/* Where the original branches into the entry loop: the command's kind test (8 / 9 / other),
   a full start, and a command on its own. */
SFA_FUNC(0880A1CC, sound_cue_at_kind) { sound_cue_run(c, CUE_AT_KIND); }

SFA_FUNC(0880A1FC, sound_cue_at_full_start) { sound_cue_run(c, CUE_AT_FULL); }

SFA_FUNC(0880A314, sound_cue_at_other) { sound_cue_run(c, CUE_AT_OTHER); }


#define WRAP10(back, fn) wrap(c, 0x10, 0, back, fn)

void f_089E1F70(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot`, as the originals do;
   the callee gets the argument registers as they are, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

/* ---------------------------------------------------------------- wrappers */
SFA_FUNC(088098CC, call_089E1F70) { WRAP10(0x088098DCu, f_089E1F70); }

