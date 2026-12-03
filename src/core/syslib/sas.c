/* The sound library's side of the system: the sound core's voices and reverb behind their guard, the
 * output channels, the sound driver's buffer and its thread's flag, and the ATRAC3 handle.
 *
 * Every call into the sound core (SAS) first checks it is started: while it is not, the answer is
 * SAS_DOWN.
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"

#define SOUND          0x08E69200u   /* the sound driver's state: +128 its buffer, +148 its thread's flag,
                                        +164 held, +166 */
#define SAS            0x08E73040u   /* the sound core the voices belong to */
#define SAS_UP         0x08E73000u   /* u32: set once the sound core is started */
#define SAS_DOWN       0x80420100u
#define SAS_NO_PITCH   0x80420012u
#define CHANNELS       0x08E72FB8u   /* four output channels' handles */
#define NO_CHANNEL     0x80440010u
#define SOUND_BUFFER   0x08AD7F24u   /* u32: the buffer, once taken */
#define SOUND_BUFFER_SIZE 0xC8002

void f_089F3470(Cpu *c); void f_089E04EC(Cpu *c); void f_089E5B30(Cpu *c); void f_089ECEF0(Cpu *c);
void hle_sceAudioGetChannelRestLength(Cpu *c); void hle___sceSasSetKeyOn(Cpu *c);
void hle___sceSasSetKeyOff(Cpu *c); void hle___sceSasSetPitch(Cpu *c); void hle___sceSasGetEndFlag(Cpu *c);
void hle___sceSasGetEnvelopeHeight(Cpu *c); void hle___sceSasRevVON(Cpu *c); void hle___sceSasRevEVOL(Cpu *c);
void hle___sceSasRevType(Cpu *c); void hle___sceSasRevParam(Cpu *c); void hle_sceAtracReleaseAtracID(Cpu *c);

/* (a): a call of the sound core with a, once it is started. */
static void sas_one(Cpu *c, GuestFunc fn) {
    uint32_t a = ARG(0);
    if (*W(SAS_UP) == 0) { RETURN(SAS_DOWN); return; }
    ARG(0) = SAS; ARG(1) = a; fn(c);
}

/* (a, b): the same with two. */
static void sas_two(Cpu *c, GuestFunc fn) {
    uint32_t a = ARG(0), b = ARG(1);
    if (*W(SAS_UP) == 0) { RETURN(SAS_DOWN); return; }
    ARG(0) = SAS; ARG(1) = a; ARG(2) = b; fn(c);
}

/* (voice): the voice starts. */
SFA_FUNC(089ECAA0, voice_key_on) { sas_one(c, hle___sceSasSetKeyOn); }

/* (voice): the voice stops. */
SFA_FUNC(089ECADC, voice_key_off) { sas_one(c, hle___sceSasSetKeyOff); }

/* (voice): the height of the voice's envelope. */
SFA_FUNC(089ECF08, voice_envelope) { sas_one(c, hle___sceSasGetEnvelopeHeight); }

/* (a, b): the reverb's two switches. */
SFA_FUNC(089ECF44, reverb_von) { sas_two(c, hle___sceSasRevVON); }

/* (a, b): the reverb's two volumes. */
SFA_FUNC(089ECF90, reverb_evol) { sas_two(c, hle___sceSasRevEVOL); }

/* (type): the reverb's kind. */
SFA_FUNC(089ECFDC, reverb_type) { sas_one(c, hle___sceSasRevType); }

/* (a, b): the reverb's delay and feedback. */
SFA_FUNC(089ED018, reverb_param) { sas_two(c, hle___sceSasRevParam); }

/* (voice, pitch): the voice's pitch; SAS_NO_PITCH for a pitch of 0. */
SFA_FUNC(089ECC5C, voice_pitch) {
    uint32_t voice = ARG(0), pitch = ARG(1);
    if (*W(SAS_UP) == 0) { RETURN(SAS_DOWN); return; }
    if (pitch == 0) { RETURN(SAS_NO_PITCH); return; }
    ARG(0) = SAS; ARG(1) = voice; ARG(2) = pitch; hle___sceSasSetPitch(c);
}

/* The voices that have ended, a bit each; 0 while the sound core is not started. The routine's end
   (0x089ECEF0) closes its 0x10 frame. */
SFA_FUNC(089ECECC, voices_ended) {
    uint32_t up = *W(SAS_UP);
    c->r[29] -= 0x10;
    *W(c->r[29]) = c->r[31];
    ARG(0) = SAS;
    RETURN(0);
    if (up != 0) hle___sceSasGetEndFlag(c);
    c->r[31] = *W(c->r[29]);
    f_089ECEF0(c);
}

/* (i): how much the i-th of the four output channels still has to play, or NO_CHANNEL past them. */
SFA_FUNC(089EB878, channel_rest) {
    uint32_t i = ARG(0);
    if (i >= 4) { RETURN(NO_CHANNEL); return; }
    ARG(0) = *W(CHANNELS + (i << 2)); hle_sceAudioGetChannelRestLength(c);
}

/* The sound driver's buffer taken the first time. */
SFA_FUNC(089E5ED0, buffer_c8002_once) {
    if (*W(SOUND_BUFFER) != 0) return;
    ARG(0) = SOUND_BUFFER_SIZE; f_089E04EC(c);
    *W(SOUND_BUFFER) = RESULT;
}

/* The sound driver's buffer taken and, when there is one, cleared and kept at SOUND +128. */
SFA_FUNC(089E5F04, sound_buffer_ready) {
    f_089E5ED0(c);
    gaddr buf = *W(SOUND_BUFFER);
    if (buf == 0) return;
    ARG(0) = buf; ARG(1) = 0; ARG(2) = SOUND_BUFFER_SIZE; f_089F3470(c);
    *W(SOUND + 128) = *W(SOUND_BUFFER);
}

/* Unless the driver is held (+164), its thread's flag gets bit 8 and +166 = 0xFF. */
SFA_FUNC(089E64BC, sound_flag_8_unless_164) {
    if (*B(SOUND + 164) != 0) return;
    ARG(0) = *W(SOUND + 148); ARG(1) = 8; f_089E5B30(c);
    *B(SOUND + 166) = 0xFF;
}

/* (place): the ATRAC3 handle kept at the place, when there is one, is given back. */
SFA_FUNC(089E5BC4, atrac_release) {
    ARG(0) = *W(ARG(0));
    if ((int32_t)ARG(0) >= 0) hle_sceAtracReleaseAtracID(c);
}

/* ---- the core run, a voice's data and envelope, a channel's output ---- */

#define SAS_BAD_BUFFER 0x80420005u
#define CHANNEL_LOUD   0x8044000Au

void hle_sceAudioOutputPannedBlocking(Cpu *c); void hle___sceSasCore(Cpu *c); void hle___sceSasSetVoice(Cpu *c);
void hle___sceSasSetSimpleADSR(Cpu *c);

/* (buffer): the sound core fills the buffer; SAS_BAD_BUFFER without one or for one not on a 64-byte
   boundary. */
SFA_FUNC(089EC8E4, sound_core_run) {
    uint32_t buf = ARG(0);
    if (*W(SAS_UP) == 0) { RETURN(SAS_DOWN); return; }
    if (buf == 0 || (buf & 0x3F) != 0) { RETURN(SAS_BAD_BUFFER); return; }
    ARG(0) = SAS; ARG(1) = buf; hle___sceSasCore(c);
}

/* (voice, data, size, loop): the voice's samples. */
SFA_FUNC(089ECCAC, voice_data) {
    uint32_t voice = ARG(0), data = ARG(1), size = ARG(2), loop = ARG(3);
    if (*W(SAS_UP) == 0) { RETURN(SAS_DOWN); return; }
    ARG(0) = SAS; ARG(1) = voice; ARG(2) = data; ARG(3) = size; ARG(4) = loop; hle___sceSasSetVoice(c);
}

/* (voice, a, b): the voice's envelope in its short form. */
SFA_FUNC(089ECE78, voice_simple_adsr) {
    uint32_t voice = ARG(0), a = ARG(1), b = ARG(2);
    if (*W(SAS_UP) == 0) { RETURN(SAS_DOWN); return; }
    ARG(0) = SAS; ARG(1) = voice; ARG(2) = a; ARG(3) = b; hle___sceSasSetSimpleADSR(c);
}

/* (i, left, right, samples): output channel i plays the samples at the two volumes; NO_CHANNEL past
   the four, CHANNEL_LOUD for a volume above 0x8000. Playing waits for the channel. */
SFA_FUNC(089EB528, channel_output) {
    uint32_t i = ARG(0), left = ARG(1), right = ARG(2);
    if (i >= 4) { RETURN(NO_CHANNEL); return; }
    if (left > 0x8000u || right > 0x8000u) { RETURN(CHANNEL_LOUD); return; }
    uint32_t back = return_address(c);
    frame_alloc(c, 0x10);
    ARG(0) = *W(CHANNELS + (i << 2)); hle_sceAudioOutputPannedBlocking(c);
    frame_free(c, 0x10);
    set_return_address(c, back);
}

void f_089EC9A0(Cpu *c);   /* (n): the sound core started */

/* The sound core started with 0x100. */
SFA_FUNC(089ED064, sound_core_start_100) { ARG(0) = 0x100; f_089EC9A0(c); }

void f_089ECA14(Cpu *c); void hle___sceSasInit(Cpu *c);

/* (a): the sound core started, once (0x80420101 the second time): 32 voices at 44100, then each voice
   made neutral by the loop's own routine (0x089ECA14, which goes on with what this leaves in s0 - s3
   and its frame, sets the started flag and returns 0). The core's own error is given as it is. */
SFA_FUNC(089EC9A0, sound_core_start) {
    uint32_t a = ARG(0);
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 4) = get_s(c, 1);
    set_s(c, 1, 0x08E70000u);
    ARG(2) = *W(SAS_UP);
    *W(sp + 16) = return_address(c);
    ARG(1) = a;
    set_reg(c, R_V1, 0x80420101u);
    *W(sp + 12) = get_s(c, 3); *W(sp + 8) = get_s(c, 2); *W(sp) = get_s(c, 0);
    if (ARG(2) == 0) {
        set_s(c, 2, 0x08E70000u);
        ARG(0) = SAS; ARG(2) = 0x20; ARG(3) = 0; ARG(4) = 0xAC44;
        hle___sceSasInit(c);
        set_reg(c, R_V1, RESULT);
        if (RESULT == 0) {
            set_s(c, 0, 0);
            set_s(c, 3, get_s(c, 1));
            ARG(0) = 1;
            f_089ECA14(c);
            return;
        }
    }
    set_return_address(c, *W(sp + 16));
    set_s(c, 3, *W(sp + 12));
    set_s(c, 2, *W(sp + 8));
    set_s(c, 1, *W(sp + 4));
    set_s(c, 0, *W(sp));
    RETURN(get_reg(c, R_V1));
    frame_free(c, 0x20);
}

/* ---- a channel's length, a voice's volumes and envelope ---- */

#define CHANNEL_BAD_LENGTH 0x80440011u

void hle_sceAudioSetChannelDataLen(Cpu *c); void hle___sceSasSetVolume(Cpu *c);
void hle___sceSasSetADSR(Cpu *c); void hle___sceSasSetADSRmode(Cpu *c);

/* (i, length): output channel i plays `length` samples at a time, a multiple of 64 from 64 to 0xFFC0
   (else CHANNEL_BAD_LENGTH; NO_CHANNEL past the four). */
SFA_FUNC(089EB3E8, channel_length_set) {
    uint32_t i = ARG(0), len = ARG(1);
    if (i >= 4) { RETURN(NO_CHANNEL); return; }
    if (len - 0x40 > 0xFF80u || (len & 0x3F) != 0) { RETURN(CHANNEL_BAD_LENGTH); return; }
    ARG(0) = *W(CHANNELS + (i << 2)); hle_sceAudioSetChannelDataLen(c);
}

/* (voice, left, right, a, b): the voice's volumes, with the two for its effect. */
SFA_FUNC(089ECBF8, voice_volume) {
    uint32_t voice = ARG(0), left = ARG(1), right = ARG(2), a = ARG(3), b = c->r[8];
    if (*W(SAS_UP) == 0) { RETURN(SAS_DOWN); return; }
    ARG(0) = SAS; ARG(1) = voice; ARG(2) = left; ARG(3) = right; ARG(4) = a; ARG(5) = b; hle___sceSasSetVolume(c);
}

/* (voice and five words): one of the two calls that set a voice's envelope. */
static void sas_six(Cpu *c, GuestFunc fn) {
    uint32_t voice = ARG(0), a = ARG(1), b = ARG(2), d = ARG(3), e = c->r[8], f = c->r[9];
    if (*W(SAS_UP) == 0) { RETURN(SAS_DOWN); return; }
    ARG(0) = SAS; ARG(1) = voice; ARG(2) = a; ARG(3) = b; c->r[8] = d; c->r[9] = e; c->r[10] = f; fn(c);
}

/* (voice, which, attack, decay, sustain, release): the voice's envelope. */
SFA_FUNC(089ECD54, voice_adsr) { sas_six(c, hle___sceSasSetADSR); }

/* (voice, which and four modes): how each part of the voice's envelope runs. */
SFA_FUNC(089ECDC0, voice_adsr_mode) { sas_six(c, hle___sceSasSetADSRmode); }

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





/* The end of the channels' reserving when one could not be had: the channel in r4 is let go, and
   0x80440001 returned. */
SFA_FUNC(089EAC88, tail_channel_release) {
    hle_sceAudioChRelease(c);
    c->r[15] = 0x80440000u;
    c->r[3] = 0x80440001u;
    f_089EAC54(c);
}

/* The output channels are reserved, once: the two buffers' places noted (0x08E72FB0 and
   0x08E72FB4), the two blocks of 0x260 bytes at 0x08E72AE4 and 0x08E72D44 cleared, and four
   channels reserved, the main one of 0x1C0 samples and three of 0x100. When one cannot be had
   those reserved so far are let go. 0, or 0x80440001. A 0x20 frame keeping s0..s3, which the
   end closes. */
SFA_FUNC(089EAB44, output_channels_reserve) {
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 12) = c->r[19];
    c->r[19] = 0x08E70000u;
    RETURN(0x80440000u);
    ARG(0) = *W(OUT_READY);
    *W(sp + 16) = c->r[31];
    c->r[3] = 0x80440001u;
    *W(sp + 8) = c->r[18]; *W(sp + 4) = c->r[17]; *W(sp) = c->r[16];
    if (ARG(0) != 0) { f_089EAC54(c); return; }
    *W(0x08E72FB4u) = 0x08E71C64u;
    *W(0x08E72FB0u) = 0x08E71CD4u;
    for (uint32_t i = 0; i < 0x260; i++) *B(0x08E72AE4u + i) = 0;
    for (uint32_t i = 0; i < 0x260; i++) *B(0x08E72D44u + i) = 0;
    c->r[17] = OUT_MAIN - 4;
    ARG(0) = 0xFFFFFFFFu; ARG(1) = 0x1C0; ARG(2) = 0; hle_sceAudioChReserve(c);
    *W(OUT_MAIN) = RESULT;
    c->r[3] = 0x80440001u;
    if ((int32_t)RESULT < 0) { f_089EAC54(c); return; }
    c->r[16] = 0x08E70000u;
    ARG(0) = 0xFFFFFFFFu; ARG(1) = 0x100; ARG(2) = 0; hle_sceAudioChReserve(c);
    *W(OUT_EXTRA) = RESULT;
    c->r[18] = OUT_EXTRA;
    if ((int32_t)RESULT < 0) { ARG(0) = *W(OUT_MAIN); f_089EAC88(c); return; }
    ARG(0) = 0xFFFFFFFFu; ARG(1) = 0x100; ARG(2) = 0; hle_sceAudioChReserve(c);
    *W(OUT_EXTRA + 4) = RESULT;
    if ((int32_t)RESULT < 0) {
        ARG(0) = *W(OUT_MAIN); hle_sceAudioChRelease(c);
        ARG(0) = *W(OUT_EXTRA);
        f_089EAC88(c);
        return;
    }
    ARG(0) = 0xFFFFFFFFu; ARG(1) = 0x100; ARG(2) = 0; hle_sceAudioChReserve(c);
    *W(OUT_EXTRA + 8) = RESULT;
    if ((int32_t)RESULT < 0) {
        ARG(0) = *W(OUT_MAIN); hle_sceAudioChRelease(c);
        ARG(0) = *W(OUT_EXTRA); hle_sceAudioChRelease(c);
        ARG(0) = *W(OUT_EXTRA + 4);
        f_089EAC88(c);
        return;
    }
    c->r[16] = 1;
    *W(OUT_READY) = 1;
    c->r[3] = 0;
    f_089EAC54(c);
}

/* The output channels are let go: 0, or 0x80440002 when they are not reserved. A 0x10 frame
   keeping s0, s1. */
SFA_FUNC(089EB67C, output_channels_release) {
    uint32_t s0 = c->r[16], s1 = c->r[17], ra = c->r[31];
    gaddr sp = frame_alloc(c, 0x10);
    *W(sp + 4) = s1;
    c->r[17] = 0x08E70000u;
    c->r[3] = 0x80440000u;
    ARG(1) = 1;
    *W(sp + 8) = ra;
    ARG(0) = 0x80440002u;
    *W(sp) = s0;
    if (*W(OUT_READY) == 1) {
        ARG(0) = *W(OUT_MAIN); hle_sceAudioChRelease(c);
        c->r[16] = OUT_EXTRA;
        ARG(0) = *W(OUT_EXTRA); hle_sceAudioChRelease(c);
        ARG(0) = *W(OUT_EXTRA + 4); hle_sceAudioChRelease(c);
        ARG(0) = *W(OUT_EXTRA + 8); hle_sceAudioChRelease(c);
        *W(0x08E72FB4u) = 0;
        *W(OUT_READY) = 0;
        *W(0x08E72FB0u) = 0;
        ARG(0) = 0;
    }
    RETURN(ARG(0));
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; frame_free(c, 0x10);
}

/* The sound core's started flag is cleared: 0, or 0x80420100 when it was not started. */
SFA_FUNC(089ED080, sound_core_stop) {
    ARG(1) = 0x08E70000u;
    c->r[3] = 0x80420000u;
    ARG(2) = 1;
    ARG(0) = 0x80420100u;
    if (*W(0x08E73000u) == 1) {
        *W(0x08E73000u) = 0;
        ARG(0) = 0;
    }
    RETURN(ARG(0));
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





/* The rest of the sound core's start (s0 the voice, r4 saying whether to go on; s1 and s3 point
   at the page the started flag is on, s2 at the core's): each of the 32 voices gets the pitch
   0x1000, the short envelope (0xF, 0x5FC0) and silence, each call only while the flag is set;
   then the flag is set and 0 returned from a 0x20 frame that kept s0..s3. */
SFA_FUNC(089ECA14, sound_core_start_rest) {
    for (;;) {
        int more = ARG(0) != 0;
        c->r[3] = *W(c->r[17] + 12288);
        if (!more) break;
        ARG(1) = c->r[16];
        ARG(0) = c->r[18] + 0x3040;
        ARG(2) = 0x1000;
        if (c->r[3] != 0) {
            hle___sceSasSetPitch(c);
            c->r[8] = *W(c->r[17] + 12288);
            ARG(1) = c->r[16];
            ARG(0) = c->r[18] + 0x3040;
            ARG(2) = 0xF;
            ARG(3) = 0x5FC0;
            if (c->r[8] != 0) {
                hle___sceSasSetSimpleADSR(c);
                c->r[10] = *W(c->r[19] + 12288);
                ARG(1) = c->r[16];
                ARG(0) = c->r[18] + 0x3040;
                ARG(2) = 0; ARG(3) = 0; c->r[8] = 0;
                c->r[9] = 0;
                if (c->r[10] != 0) {
                    c->r[16] = c->r[16] + 1;
                    hle___sceSasSetVolume(c);
                    ARG(0) = (int32_t)c->r[16] < 32;
                    continue;
                }
            }
        }
        c->r[16] = c->r[16] + 1;
        ARG(0) = (int32_t)c->r[16] < 32;
    }
    gaddr sp = c->r[29];
    ARG(1) = 1;
    *W(c->r[17] + 12288) = 1;
    c->r[3] = 0;
    c->r[31] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    RETURN(0);
    c->r[29] += 0x20;
}


/* Tails of the channel release: 0. */
SFA_FUNC(089EAF58, channel_release_zero_a) { c->r[3] = 0; RETURN(0); }

SFA_FUNC(089EB208, channel_release_zero_b) { ARG(3) = 0; RETURN(0); }

SFA_FUNC(089EB328, channel_release_zero_c) { ARG(3) = 0; RETURN(0); }

SFA_FUNC(089EB3C4, channel_release_zero_d) { c->r[3] = 0; RETURN(0); }

/* Tails of the channel rest. */
SFA_FUNC(089EBE28, channel_rest_end) {
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[29] += 0x10;
}

SFA_FUNC(089EC0E0, channel_rest_32_v1) { *W(RESULT + 32) = c->r[3]; }

SFA_FUNC(089EC3F0, channel_rest_32_sum) {
    ARG(1) = c->r[9] + c->r[10];
    *W(ARG(0) + 32) = ARG(1);
}

/* Tail of the voice key-off: a 0x10 frame popped. */
SFA_FUNC(089ECBE0, voice_key_off_end) { c->r[29] += 0x10; }



/* Tail of the channel release: the channel v1's state cleared (+8 a0), 0 returned, s0..s3 and
 * ra restored and the 0x20 frame popped. */
SFA_FUNC(089EAD70, channel_release_clear) {
    static const uint8_t zero[] = { 32, 28, 48, 52, 40, 44, 36, 16, 20 };
    uint32_t ch = c->r[3];
    *W(ch + 8) = ARG(0);
    for (unsigned k = 0; k < sizeof zero; k++) *W(ch + zero[k]) = 0;
    c->r[3] = 0;
    c->r[31] = *W(c->r[29] + 16);
    for (int k = 0; k < 4; k++) c->r[16 + k] = *W(c->r[29] + 4 * k);
    RETURN(0);
    c->r[29] += 0x20;
}



/* Tail of the channel rest: entry t0 (of a1 bytes each) of the t2 + 0x2AE4 table has its +28 and
 * +32 cleared. */
SFA_FUNC(089EC14C, channel_entry_clear) {
    int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)ARG(1);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[12] = c->r[10] + 0x2AE4;
    c->r[11] = c->lo;
    c->r[10] = c->r[11] + c->r[12];
    *W(c->r[10] + 28) = 0;
    *W(c->r[10] + 32) = 0;
}



/* (ch): channel ch's (under 8) +28 word of the 0x08E72AE4 table (0x4C each), else 0x80440005. */
SFA_FUNC(089EB0C4, channel_word28) {
    uint32_t v1 = get_reg(c, R_V1);
    RETURN(0x80440000u);
    ARG(1) = ARG(0) < 8;
    v1 = set_reg(c, R_V1, 0x80440005u);
    if (ARG(1) != 0) {
        int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        v1 = set_reg(c, R_V1, 0x08E72AE4u);
        ARG(1) = c->lo;
        ARG(0) = ARG(1) + v1;
        v1 = set_reg(c, R_V1, *W(ARG(0) + 28));
    }
    RETURN(v1);
}



/* (ch): channel ch (under 8) of the 0x08E72AE4 table taken (+28 1) when free: 0, else
 * 0x80440005. */
SFA_FUNC(089EB7C0, channel_take) {
    uint32_t v1 = get_reg(c, R_V1);
    RETURN(0x80440000u);
    v1 = set_reg(c, R_V1, ARG(0) < 8);
    ARG(1) = 0x80440005u;
    if (v1 != 0) {
        v1 = set_reg(c, R_V1, 0x4C);
        int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        ARG(0) = 0x08E72AE4u;
        ARG(3) = c->lo;
        v1 = set_reg(c, R_V1, ARG(3) + ARG(0));
        ARG(2) = *W(v1 + 28);
        if (ARG(2) == 0) {
            ARG(1) = 0;
            *W(v1 + 28) = 1;
        }
    }
    RETURN(ARG(1));
}



/* The channel table at 0x08E72AE4 (0x4C each). */
static uint32_t channel_at(Cpu *c, uint32_t ch) {
    int64_t m = (int64_t)(int32_t)ch * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    return c->lo + 0x08E72AE4u;
}

/* (ch, a, b): channel ch's +8 / +12 set (each up to 0x1000): 0, 0x80440005 (bad channel) or
 * 0x8044000A. */
SFA_FUNC(089EAF9C, channel_range_set) {
    uint32_t r = 0x80440005u;
    if (ARG(0) < 8) {
        r = 0x8044000Au;
        if (ARG(1) < 0x1001 && ARG(2) < 0x1001) {
            uint32_t e = channel_at(c, ARG(0));
            r = 0;
            *W(e + 12) = ARG(2);
            *W(e + 8) = ARG(1);
        }
    }
    RETURN(r);
}

/* (ch, pa, pb): channel ch's +8 / +12 into *pa / *pb. */
SFA_FUNC(089EAFF8, channel_range_get) {
    uint32_t r = 0x80440005u;
    if (ARG(0) < 8) {
        r = 0x8044000Au;
        if (ARG(1) != 0 && ARG(2) != 0) {
            uint32_t e = channel_at(c, ARG(0));
            r = 0;
            *W(ARG(1)) = *W(e + 8);
            *W(ARG(2)) = *W(e + 12);
        }
    }
    RETURN(r);
}

/* (ch, m): channel ch's mode (1 or 2) in the low byte of +24. */
SFA_FUNC(089EB700, channel_mode_set) {
    uint32_t r = 0x80440005u;
    if (ARG(0) < 8) {
        r = 0x80440008u;
        if (ARG(1) - 1 < 2) {
            uint32_t e = channel_at(c, ARG(0));
            r = 0;
            *W(e + 24) = (*W(e + 24) & 0xFFFFFF00u) | ARG(1);
        }
    }
    RETURN(r);
}

/* (ch): a taken channel ch has its 0x08E72D44 twin's +28 cleared and +24's 0x140000 set. */
SFA_FUNC(089EB760, channel_release_mark) {
    uint32_t r = 0x80440005u;
    if (ARG(0) < 8) {
        uint32_t e = channel_at(c, ARG(0));
        r = 0;
        if (*W(e + 28) != 0) {
            *W(c->lo + 0x08E72D44u + 28) = 0;
            *W(e + 24) |= 0x140000;
        }
    }
    RETURN(r);
}



void f_089EB328(Cpu *c);
void f_089EBE28(Cpu *c);
void f_089EC0E0(Cpu *c);

/* Tail of the channel release (t1 the channel): taken (+28 1) with +8 a1, +12 a2 and the rest
 * cleared; then 0 (0x089EB328). */
SFA_FUNC(089EB334, channel_take_set) {
    c->r[3] = 1;
    *W(ARG(3) + 28) = 1;
    *W(ARG(3) + 8) = ARG(1);
    *W(ARG(3) + 12) = ARG(2);
    *W(ARG(3) + 44) = 0;
    *W(ARG(3) + 32) = 0;
    *W(ARG(3) + 48) = 0;
    *W(ARG(3) + 52) = 0;
    *W(ARG(3) + 40) = 0;
    f_089EB328(c);
}

/* Tail of the channel rest: ra from +8, then the end 0x089EBE28. */
SFA_FUNC(089EBE24, channel_rest_end_ra) {
    c->r[31] = *W(c->r[29] + 8);
    f_089EBE28(c);
}

/* Tails of the channel rest: entry t0 (of a0 bytes) of the t2 + 0x2AE4 table, its +32 plus
 * 0x38 / 0x70 into the next 0x089EC0E0; or the lo product plus a0 with v1 less t1. */
SFA_FUNC(089EC0C8, channel_rest_next_38) {
    int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)ARG(0);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[14] = c->r[10] + 0x2AE4;
    ARG(2) = c->lo;
    RETURN(ARG(2) + c->r[14]);
    c->r[8] = *W(RESULT + 32);
    c->r[3] = c->r[8] + 0x38;
    f_089EC0E0(c);
}

SFA_FUNC(089EC1A8, channel_rest_next_70) {
    int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)ARG(0);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[24] = c->r[10] + 0x2AE4;
    ARG(1) = c->lo;
    RETURN(ARG(1) + c->r[24]);
    c->r[8] = *W(RESULT + 32);
    c->r[3] = c->r[8] + 0x70;
    f_089EC0E0(c);
}

SFA_FUNC(089EC314, channel_rest_next_lo) {
    uint32_t v1 = get_reg(c, R_V1), t1 = get_reg(c, R_T1);
    RETURN(c->lo);
    v1 = set_reg(c, R_V1, v1 - t1);
    RETURN(RESULT + ARG(0));
    f_089EC0E0(c);
}



void f_089EAF58(Cpu *c);
void f_089EB208(Cpu *c);

/* Tail of the channel release (a0 the channel, t3 the table base): the channel's +12 in
 * 32-step units (rounded toward 0, 0 for none) into *a2, then 0 (0x089EAF58). */
SFA_FUNC(089EAF18, channel_steps_get) {
    c->r[3] = 0x4C;
    int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    RETURN(ARG(3) + 0x2AE4);
    ARG(1) = c->lo;
    ARG(0) = ARG(1) + RESULT;
    int32_t v = (int32_t)*W(ARG(0) + 12);
    c->r[3] = (uint32_t)v;
    ARG(3) = v < 128;
    if (v <= 0) *W(ARG(2)) = 0;
    else if (v < 128) *W(ARG(2)) = (uint32_t)((v + (int32_t)((uint32_t)(v >> 31) >> 27)) >> 5);
    else {
        int32_t w = v - 1;
        *W(ARG(2)) = (uint32_t)((w + (int32_t)((uint32_t)(w >> 31) >> 27)) >> 5);
    }
    f_089EAF58(c);
}

/* Tail of the channel take (t0 the channel): +8 / +12 from the scaled t3 / t2 ((t * t5)'s high
 * word + t, >> 6, less a1 / t8), the rest cleared, taken (+28 1); then 0 (0x089EB208). */
SFA_FUNC(089EB214, channel_take_scaled) {
    int64_t m = (int64_t)(int32_t)c->r[10] * (int32_t)c->r[13];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    RETURN(1);
    *W(c->r[8] + 28) = 1;
    c->r[25] = c->hi;
    m = (int64_t)(int32_t)c->r[11] * (int32_t)c->r[13];
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[13] = c->r[25] + c->r[10];
    c->r[15] = (uint32_t)((int32_t)c->r[13] >> 6);
    c->r[14] = c->r[15] - c->r[24];
    *W(c->r[8] + 44) = 0;
    c->r[12] = c->hi;
    c->r[9] = c->r[12] + c->r[11];
    ARG(2) = (uint32_t)((int32_t)c->r[9] >> 6);
    ARG(3) = ARG(2) - ARG(1);
    *W(c->r[8] + 32) = 0;
    *W(c->r[8] + 48) = 0;
    *W(c->r[8] + 52) = 0;
    *W(c->r[8] + 40) = 0;
    *W(c->r[8] + 8) = ARG(3);
    *W(c->r[8] + 12) = c->r[14];
    f_089EB208(c);
}


void f_089EAF18(Cpu *c);
void f_089EB328(Cpu *c);
void f_089EB334(Cpu *c);

/* Tails of the channel steps: (v1 + (t3 >> 27)) >> 5, or 0, into *a1; on through 0x089EAF18. */
SFA_FUNC(089EAF80, channel_steps_store) {
    c->r[10] = c->r[11] >> 27;
    c->r[9] = c->r[3] + c->r[10];
    c->r[8] = (uint32_t)((int32_t)c->r[9] >> 5);
    *W(ARG(1)) = c->r[8];
    f_089EAF18(c);
}

SFA_FUNC(089EAF94, channel_steps_zero) {
    *W(ARG(1)) = 0;
    f_089EAF18(c);
}

/* (ch, p): channel ch's played length (+4 less +32; 0 when free or stopped by +24's 0x400) into
 * *p: 0, 0x80440005 or 0x8044000C. */
SFA_FUNC(089EB058, channel_played_get) {
    uint32_t r = 0x80440005u;
    if (ARG(0) < 8) {
        r = 0x8044000Cu;
        if (ARG(1) != 0) {
            int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
            c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
            uint32_t e = c->lo + 0x08E72AE4u;
            if (*W(e + 28) == 0 || (*W(e + 24) & 0x400)) *W(ARG(1)) = 0;
            else *W(ARG(1)) = *W(e + 4) - *W(e + 32);
            r = 0;
        }
    }
    c->r[3] = r;
    RETURN(r);
}

/* Tail of the channel take (a0 the channel, t0 the table): a free channel is taken through
 * 0x089EB334; a taken one sets its 0x08E72D44 twin (+8 a1, +12 a2, taken, the rest cleared) and
 * its own +24's 0x110000; then 0 (0x089EB328). */
SFA_FUNC(089EB2D0, channel_take_twin) {
    uint32_t t0 = get_reg(c, R_T0), t2 = get_reg(c, R_T2), t7 = get_reg(c, R_T7), t8 = get_reg(c, R_T8);
    set_reg(c, R_T1, 0x4C);
    int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    set_reg(c, R_T9, 0x08E70000u);
    ARG(0) = 0x08E72D44u;
    t8 = set_reg(c, R_T8, c->lo);
    ARG(3) = t8 + t0;
    t7 = set_reg(c, R_T7, *W(ARG(3) + 28));
    t0 = set_reg(c, R_T0, t8 + ARG(0));
    if (t7 == 0) { f_089EB334(c); return; }
    t0 = get_reg(c, R_T0); t2 = get_reg(c, R_T2);
    uint32_t t = t0, e = ARG(3);
    t2 = set_reg(c, R_T2, *W(e + 24));
    RETURN(0x110000);
    set_reg(c, R_T3, 1);
    *W(t + 8) = ARG(1);
    ARG(1) = t2 | 0x110000;
    *W(t + 28) = 1;
    *W(t + 12) = ARG(2);
    *W(t + 44) = 0;
    *W(e + 24) = ARG(1);
    *W(t + 32) = 0;
    *W(t + 48) = 0;
    *W(t + 52) = 0;
    *W(t + 40) = 0;
    f_089EB328(c);
}



void f_089EB2D0(Cpu *c);

/* (ch, a, b): a channel take: ch under 8, a and b up to 0x1000 (0x80440005 / 0x8044000A); a
 * channel already open (+0) or stopped (+24's 0x400) is taken through 0x089EB2D0, else
 * 0x80440006. */
SFA_FUNC(089EB264, channel_take_checked) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3), t5 = get_reg(c, R_T5), t6 = get_reg(c, R_T6);
    RETURN(0x80440000u);
    t0 = set_reg(c, R_T0, ARG(0) < 8);
    v1 = set_reg(c, R_V1, ARG(1) < 0x1001);
    ARG(3) = 0x80440005u;
    if (t0 == 0) { RETURN(ARG(3)); return; }
    set_reg(c, R_T1, 0x80440000u);
    t0 = set_reg(c, R_T0, ARG(2) < 0x1001);
    ARG(3) = 0x8044000Au;
    if (v1 == 0) { RETURN(ARG(3)); return; }
    v1 = set_reg(c, R_V1, 0x80440000u);
    RETURN(0x08E72AE4u);
    if (t0 == 0) { RETURN(ARG(3)); return; }
    t0 = set_reg(c, R_T0, 0x4C);
    int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    set_reg(c, R_T4, 0x80440000u);
    t0 = set_reg(c, R_T0, RESULT);
    t3 = set_reg(c, R_T3, c->lo);
    v1 = set_reg(c, R_V1, t3 + RESULT);
    t2 = set_reg(c, R_T2, *W(v1));
    ARG(3) = 0x80440006u;
    if (t2 != 0) { f_089EB2D0(c); return; }
    v1 = get_reg(c, R_V1); t5 = get_reg(c, R_T5); t6 = get_reg(c, R_T6);
    t6 = set_reg(c, R_T6, *W(v1 + 24));
    t5 = set_reg(c, R_T5, t6 & 0x400);
    if (t5 == 0) { RETURN(ARG(3)); return; }
    f_089EB2D0(c);
}



void f_089EAF18(Cpu *c);
void f_089EAF80(Cpu *c);
void f_089EAF94(Cpu *c);

/* (ch, pa, pb): channel ch's +8 / +12 in 32-step units into *pa / *pb (0x089EAF80 / 0x089EAF94
 * / 0x089EAF18): 0, 0x80440005 or 0x8044000A. */
SFA_FUNC(089EAEAC, channel_steps_pair) {
    uint32_t v1 = get_reg(c, R_V1), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    RETURN(0x80440000u);
    v1 = set_reg(c, R_V1, 0x80440005u);
    if (!(ARG(0) < 8)) { RETURN(v1); return; }
    v1 = set_reg(c, R_V1, 0x8044000Au);
    if (ARG(1) == 0 || ARG(2) == 0) { RETURN(v1); return; }
    int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    ARG(3) = 0x08E70000u;
    t3 = set_reg(c, R_T3, 0x08E72AE4u);
    t2 = set_reg(c, R_T2, c->lo);
    t1 = set_reg(c, R_T1, t2 + t3);
    int32_t v = (int32_t)*W(t1 + 8);
    v1 = set_reg(c, R_V1, (uint32_t)v);
    set_reg(c, R_T4, v < 128);
    if (v <= 0) { f_089EAF94(c); return; }
    t3 = set_reg(c, R_T3, (uint32_t)(v >> 31));
    if (v < 128) { f_089EAF80(c); return; }
    int32_t w = v - 1;
    *W(ARG(1)) = (uint32_t)((w + (int32_t)((uint32_t)(w >> 31) >> 27)) >> 5);
    f_089EAF18(c);
}


void f_089EC3F0(Cpu *c);

/* Tail of the channel rest's ring copy (a0 the ring, a1 the offset, t2 the length, t3 the
 * buffer, t4 the source): while the ring's +4 piece is shorter than what is left, that many
 * bytes are copied from t4 to t3 + a1 and the offset / length move on; then the last t2 bytes;
 * on into 0x089EC3F0 with the ring's +32 in t1. */
SFA_FUNC(089EC378, channel_ring_copy) {
    for (;;) {
        c->r[9] = *W(ARG(0) + 4);
        c->r[13] = (int32_t)c->r[9] < (int32_t)c->r[10];
        ARG(3) = c->r[11] + ARG(1);
        if (c->r[13] == 0) break;
        ARG(2) = c->r[12];
        c->r[8] = 0;
        if (c->r[9] != 0) {
            do {
                c->r[3] = *B(ARG(2));
                c->r[8] += 1;
                c->r[14] = c->r[8] < c->r[9];
                *B(ARG(3)) = (uint8_t)c->r[3];
                ARG(2) += 1;
                ARG(3) += 1;
            } while (c->r[14] != 0);
        }
        ARG(3) = *W(ARG(0) + 4);
        c->r[10] -= ARG(3);
        ARG(1) += ARG(3);
    }
    ARG(1) = c->r[11] + ARG(1);
    ARG(2) = c->r[12];
    ARG(3) = 0;
    if (c->r[10] != 0) {
        do {
            c->r[12] = *B(ARG(2));
            ARG(3) += 1;
            c->r[11] = ARG(3) < c->r[10];
            *B(ARG(1)) = (uint8_t)c->r[12];
            ARG(2) += 1;
            ARG(1) += 1;
        } while (c->r[11] != 0);
    }
    c->r[9] = *W(ARG(0) + 32);
    f_089EC3F0(c);
}


void f_089EB3C4(Cpu *c);

/* (ch): a taken channel ch has its 0x08E72D44 twin's state cleared and +24's 0x120000 set; a free
 * one its own state cleared; then 0 (0x089EB3C4); 0x80440005 for a bad channel. */
SFA_FUNC(089EB35C, channel_stop) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    ARG(1) = ARG(0);
    RETURN(0x80440000u);
    v1 = set_reg(c, R_V1, 0x80440005u);
    if (!(ARG(0) < 8)) { RETURN(v1); return; }
    int64_t m = (int64_t)(int32_t)ARG(1) * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    t0 = set_reg(c, R_T0, 0x08E72AE4u);
    ARG(3) = 0x08E72D44u;
    ARG(2) = c->lo;
    ARG(1) = ARG(2) + t0;
    v1 = set_reg(c, R_V1, *W(ARG(1) + 28));
    ARG(0) = ARG(2) + ARG(3);
    uint32_t e = ARG(1), t = ARG(0);
    if (v1 == 0) {
        *W(e + 44) = 0;
        *W(e + 32) = 0;
        *W(e + 48) = 0;
        *W(e + 52) = 0;
        *W(e + 40) = 0;
    } else {
        t3 = set_reg(c, R_T3, *W(e + 24));
        set_reg(c, R_T4, 0x120000);
        *W(t + 44) = 0;
        t2 = set_reg(c, R_T2, t3 | 0x120000);
        *W(t + 28) = 0;
        *W(t + 32) = 0;
        *W(e + 24) = t2;
        *W(t + 48) = 0;
        *W(t + 52) = 0;
        *W(t + 40) = 0;
    }
    f_089EB3C4(c);
}



void f_089EB35C(Cpu *c);

/* (ch, a, b): channel ch's +8 / +12 set from a / b (each under 0x80) scaled by 0x1000 / 127:
 * 0, 0x80440005 or 0x8044000A. */
SFA_FUNC(089EAE0C, channel_range_scaled) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3), t4 = get_reg(c, R_T4), t6 = get_reg(c, R_T6), t7 = get_reg(c, R_T7), t8 = get_reg(c, R_T8), t9 = get_reg(c, R_T9);
    t1 = set_reg(c, R_T1, ARG(0));
    RETURN(0x80440000u);
    ARG(0) = ARG(0) < 8;
    v1 = set_reg(c, R_V1, ARG(1) < 0x80);
    ARG(3) = 0x80440005u;
    if (ARG(0) == 0) { RETURN(ARG(3)); return; }
    t0 = set_reg(c, R_T0, 0x80440000u);
    ARG(0) = ARG(2) < 0x80;
    ARG(3) = 0x8044000Au;
    if (v1 == 0) { RETURN(ARG(3)); return; }
    RETURN(ARG(1) << 12);
    ARG(2) <<= 12;
    t2 = set_reg(c, R_T2, 0x80440000u);
    v1 = set_reg(c, R_V1, 0x81020409u);
    t0 = set_reg(c, R_T0, (uint32_t)((int32_t)RESULT >> 31));
    ARG(1) = (uint32_t)((int32_t)ARG(2) >> 31);
    if (ARG(0) == 0) { RETURN(ARG(3)); return; }
    int64_t m = (int64_t)(int32_t)ARG(2) * (int32_t)v1;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    set_reg(c, R_T5, 0x08E70000u);
    ARG(3) = 0;
    t3 = set_reg(c, R_T3, c->hi);
    m = (int64_t)(int32_t)RESULT * (int32_t)v1;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    v1 = set_reg(c, R_V1, 0x4C);
    t2 = set_reg(c, R_T2, t3 + ARG(2));
    t9 = set_reg(c, R_T9, (uint32_t)((int32_t)t2 >> 6));
    t3 = set_reg(c, R_T3, t9 - ARG(1));
    t8 = set_reg(c, R_T8, c->hi);
    m = (int64_t)(int32_t)t1 * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    t7 = set_reg(c, R_T7, t8 + RESULT);
    t6 = set_reg(c, R_T6, (uint32_t)((int32_t)t7 >> 6));
    ARG(1) = 0x08E72AE4u;
    t1 = set_reg(c, R_T1, t6 - t0);
    t4 = set_reg(c, R_T4, c->lo);
    ARG(2) = t4 + ARG(1);
    *W(ARG(2) + 12) = t3;
    *W(ARG(2) + 8) = t1;
    RETURN(ARG(3));
}

/* (): all eight channels stopped (0x089EB35C). */
SFA_FUNC(089EB804, channels_stop_all) {
    gaddr s0 = get_s(c, 0);
    frame_alloc(c, 0x10);
    frame_keep_ra(c, 4);
    *W(frame_at(c, 0)) = s0;
    for (s0 = set_s(c, 0, 0); ; ) {
        ARG(0) = s0;
        s0 = set_s(c, 0, s0 + (1));
        call(c, f_089EB35C, 0x089EB820u);
        RETURN((int32_t)s0 < 8);
        if (RESULT == 0) break;
    }
    ARG(0) = s0;
    frame_take_ra(c, 4);
    s0 = set_s(c, 0, *W(frame_at(c, 0)));
    frame_free(c, 0x10);
}


void f_089EB208(Cpu *c);
void f_089EB214(Cpu *c);

/* (ch, a, b): a channel (0..7) of the 0x08E72AE4 table (0x4C each) takes the levels a and b
 * (both under 0x80, each scaled to (v << 12) / 127). A channel neither set up (+0) nor marked
 * (+24 bit 0x400) fails with 0x80440006; bad arguments 0x80440005 / 0x8044000A. With +28 clear
 * the twin entry's tail 0x089EB214 takes them; else the twin (0x08E72D44) is taken (+28 1, +8 a,
 * +12 b, the rest cleared), +24 gains 0x110000, and 0 is returned by 0x089EB208. */
SFA_FUNC(089EB0F8, channel_set_levels) {
    uint32_t v1 = get_reg(c, R_V1), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3), t4 = get_reg(c, R_T4), t5 = get_reg(c, R_T5), t6 = get_reg(c, R_T6), t8 = get_reg(c, R_T8), t9 = get_reg(c, R_T9);
    uint32_t ch = ARG(0), a = ARG(1), b = ARG(2);
    RETURN(0x80440000u);
    set_reg(c, R_T0, ch < 8);
    v1 = set_reg(c, R_V1, a < 0x80);
    ARG(3) = 0x80440005u;
    if (ch >= 8) { RETURN(ARG(3)); return; }
    t1 = set_reg(c, R_T1, 0x80440000u);
    set_reg(c, R_T0, b < 0x80);
    ARG(3) = 0x8044000Au;
    if (a >= 0x80) { RETURN(ARG(3)); return; }
    v1 = set_reg(c, R_V1, 0x80440000u);
    RETURN(0x08E72AE4u);
    if (b >= 0x80) { RETURN(ARG(3)); return; }
    uint32_t off = ch * 0x4C;
    c->lo = off; c->hi = 0;
    t4 = set_reg(c, R_T4, 0x80440000u);
    set_reg(c, R_T0, 0x08E72AE4u);
    t3 = set_reg(c, R_T3, off);
    uint32_t entry = 0x08E72AE4u + off;
    v1 = set_reg(c, R_V1, entry);
    t2 = set_reg(c, R_T2, *W(entry));
    ARG(3) = 0x80440006u;
    if (t2 == 0) {
        t6 = set_reg(c, R_T6, *W(entry + 24));
        t5 = set_reg(c, R_T5, t6 & 0x400);
        if (t5 == 0) { RETURN(ARG(3)); return; }
    }
    uint32_t a12 = a << 12, b12 = b << 12;
    uint32_t sa = (uint32_t)((int32_t)a12 >> 31), sb = (uint32_t)((int32_t)b12 >> 31);
    const uint32_t magic = 0x81020409u;             /* 1/127 as a high-word multiply */
    uint32_t twin = 0x08E72D44u + off;
    t3 = set_reg(c, R_T3, a12); t2 = set_reg(c, R_T2, b12);
    ARG(1) = sa; RETURN(off); set_reg(c, R_T0, entry);
    t9 = set_reg(c, R_T9, *W(entry + 28));
    t8 = set_reg(c, R_T8, sb); ARG(0) = 0x08E72D44u; t5 = set_reg(c, R_T5, magic);
    ARG(2) = b12; t6 = set_reg(c, R_T6, sa); set_reg(c, R_T7, sb);
    ARG(3) = twin;
    if (t9 == 0) { f_089EB214(c); return; }
    v1 = get_reg(c, R_V1); t1 = get_reg(c, R_T1); t2 = get_reg(c, R_T2); t3 = get_reg(c, R_T3); t4 = get_reg(c, R_T4); t5 = get_reg(c, R_T5); t8 = get_reg(c, R_T8); t9 = get_reg(c, R_T9);
    int64_t m = (int64_t)(int32_t)b12 * (int32_t)magic;
    uint32_t hb = (uint32_t)(m >> 32);
    t2 = set_reg(c, R_T2, *W(entry + 24));
    ARG(0) = 1;
    *W(twin + 28) = 1;
    ARG(1) = hb;
    m = (int64_t)(int32_t)a12 * (int32_t)magic;
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    v1 = set_reg(c, R_V1, hb + b12);
    RETURN((uint32_t)((int32_t)v1 >> 6));
    ARG(2) = RESULT - sb;                         /* b scaled */
    *W(twin + 44) = 0;
    t9 = set_reg(c, R_T9, c->hi);
    t5 = set_reg(c, R_T5, t9 + a12);
    t4 = set_reg(c, R_T4, (uint32_t)((int32_t)t5 >> 6));
    t3 = set_reg(c, R_T3, 0x110000);
    t8 = set_reg(c, R_T8, t4 - sa);                       /* a scaled */
    t1 = set_reg(c, R_T1, t2 | t3);
    *W(twin + 32) = 0;
    *W(twin + 48) = 0;
    *W(twin + 52) = 0;
    *W(entry + 24) = t1;
    *W(twin + 8) = t8;
    *W(twin + 12) = ARG(2);
    *W(twin + 40) = 0;
    f_089EB208(c);
}


/* (out, in, hist1, hist2): one 16-byte ADPCM block decoded to 28 samples. The header byte gives
 * the shift (low nibble) and the filter (high nibble; coefficients at 0x08A02878 +f and +f + 5),
 * the flag byte is returned; flag 7 (end) decodes nothing. Each sample is the nibble scaled by
 * the shift plus the filtered history, >> 6 and clamped to 16 bits. A 0x20 frame keeping
 * s0..s4. */
SFA_FUNC(089EBC5C, adpcm_decode_block) {
    gaddr sp = frame_alloc(c, 0x20);
    *W(sp + 16) = get_s(c, 4);
    *W(sp + 12) = get_s(c, 3);
    *W(sp + 8) = get_s(c, 2);
    *W(sp + 4) = get_s(c, 1);
    *W(sp) = get_s(c, 0);
    uint32_t out = ARG(0), in = ARG(1), h1p = ARG(2), h2p = ARG(3);
    set_reg(c, R_T7, in); set_s(c, 3, h1p); set_s(c, 4, h2p);
    RETURN(0x08A02878u);
    set_reg(c, R_T4, 2);
    uint32_t head = *B(in);
    set_s(c, 1, *B(in + 1));
    set_reg(c, R_T2, *W(h2p));
    set_reg(c, R_T1, *W(h1p));
    set_reg(c, R_T0, (uint32_t)((int32_t)head >> 4) + 0x08A02878u);
    ARG(2) = 7;
    ARG(1) = head & 0xF;
    set_reg(c, R_T6, (uint32_t)S8(get_reg(c, R_T0) + 5));
    set_reg(c, R_T5, (uint32_t)S8(get_reg(c, R_T0)));
    set_reg(c, R_V1, 7);
    if (get_s(c, 1) != 7) {
        uint32_t shift = ARG(1);
        int32_t k0 = (int32_t)get_reg(c, R_T5), k1 = (int32_t)get_reg(c, R_T6);
        set_s(c, 0, 14 - shift);
        set_reg(c, R_T8, shift + 10);
        set_reg(c, R_T9, 0x7FFF);
        set_s(c, 2, 0xFFFFFFF0u);
        int32_t h1 = (int32_t)get_reg(c, R_T1), h2 = (int32_t)get_reg(c, R_T2);
        int64_t last = 0;
        uint32_t o = out;
        for (int k = 0; k < 14; k++) {
            int32_t b = S8(in + 2 + k);
            int32_t lo = (int32_t)((uint32_t)b << 28) >> (get_reg(c, R_T8) & 31);
            int32_t hi = (int32_t)((uint32_t)(b & -16) << (get_s(c, 0) & 31));
            int32_t s1 = (int32_t)((uint32_t)lo + (uint32_t)(h1 * k0) + (uint32_t)(h2 * k1)) >> 6;
            if (s1 > 0x7FFF) s1 = 0x7FFF;
            if (s1 < -32768) s1 = -32768;
            *H(o) = (uint16_t)s1;
            last = (int64_t)s1 * k0;
            int32_t s2 = (int32_t)((uint32_t)hi + (uint32_t)last + (uint32_t)(h1 * k1)) >> 6;
            if (s2 > 0x7FFF) s2 = 0x7FFF;
            if (s2 < -32768) s2 = -32768;
            *H(o + 2) = (uint16_t)s2;
            o += 4;
            h2 = s1;
            h1 = s2;
        }
        c->lo = (uint32_t)last; c->hi = (uint32_t)(last >> 32);
        ARG(0) = (uint32_t)h1; set_reg(c, R_T1, (uint32_t)h1);
        ARG(1) = (uint32_t)h2; set_reg(c, R_T2, (uint32_t)h2);
        ARG(2) = 0x7FFF; ARG(3) = 0xFFFF8000u;
        set_reg(c, R_T0, o); set_reg(c, R_T3, 0xFFFFFFFFu); set_reg(c, R_T4, 16);
        *W(h1p) = (uint32_t)h1;
        set_reg(c, R_V1, get_s(c, 1));
        *W(h2p) = (uint32_t)h2;
    }
    set_s(c, 4, *W(sp + 16));
    set_s(c, 3, *W(sp + 12));
    set_s(c, 2, *W(sp + 8));
    set_s(c, 1, *W(sp + 4));
    set_s(c, 0, *W(sp));
    RETURN(get_reg(c, R_V1));
    frame_free(c, 0x20);
}


void f_089EBC5C(Cpu *c);
void f_089EBE24(Cpu *c);

/* Fragment of a voice's decode in its parent's frame (a3 the voice, a1 0x30, t2 the output, t3
 * the voice block): the next ADPCM block is decoded (0x089EBC5C) into the voice's history pair
 * at 0x08E72B14; then by its flag the read position (+32 of the voice's 0x08E72AE4 entry) moves
 * on 16 bytes, or 6 marks the loop start (+16 the old position) and 3 jumps back to it (+20 the
 * end). The parent goes on at 0x089EBE24. */
SFA_FUNC(089EBE88, voice_decode_next_block) {
    int64_t m = (int64_t)(int32_t)ARG(3) * (int32_t)ARG(1);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[17] = 0x08E72B14u;
    ARG(1) = *W(c->r[11] + 12208);
    RETURN(c->r[17] + 4);
    c->r[16] = c->lo;
    ARG(0) = c->r[10];
    ARG(3) = c->r[16] + RESULT;
    ARG(2) = c->r[16] + c->r[17];
    call(c, f_089EBC5C, 0x089EBEB0u);
    c->r[10] = 3;
    c->r[14] = 6;
    if (RESULT == 3) {
        c->r[3] = c->r[17] - 0x30;
        c->r[25] = c->r[16] + c->r[3];
        c->r[8] = *W(c->r[25] + 32);
        c->r[9] = *W(c->r[25] + 16);
        *W(c->r[25] + 20) = c->r[8];
        *W(c->r[25] + 32) = c->r[9];
    } else if (RESULT == 6) {
        c->r[12] = c->r[17] - 0x30;
        c->r[24] = c->r[17] - 0x30;
        c->r[15] = c->r[16] + c->r[24];
        c->r[16] = *W(c->r[15] + 32);
        c->r[17] = c->r[16] + 0x10;
        *W(c->r[15] + 32) = c->r[17];
        *W(c->r[15] + 16) = c->r[16];
    } else {
        c->r[12] = c->r[17] - 0x30;
        ARG(0) = c->r[16] + c->r[12];
        ARG(2) = *W(ARG(0) + 32);
        c->r[11] = ARG(2) + 0x10;
        *W(ARG(0) + 32) = c->r[11];
    }
    f_089EBE24(c);
}



void f_089EBC5C(Cpu *c);
void f_089EBE24(Cpu *c);
void f_089EBE28(Cpu *c);
void f_089EBE88(Cpu *c);

/* lo / hi of ch * 0x4C, the voice table's stride. */
static uint32_t voice_off(Cpu *c, uint32_t ch) {
    int64_t m = (int64_t)(int32_t)ch * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    return c->lo;
}

/* 16 bytes of the voice's sample data into the block buffer; the copy's registers left as the
 * original's loop leaves them (count, flag, source, dest). */
static void voice_copy16(Cpu *c, uint32_t src, uint32_t dst, int rn, int rflag, int rbyte, int rsrc, int rdst) {
    for (int i = 0; i < 16; i++) { c->r[rbyte] = *B(src + i); *B(dst + i) = (uint8_t)c->r[rbyte]; }
    c->r[rn] = 16; c->r[rflag] = 0; c->r[rsrc] = src + 16; c->r[rdst] = dst + 16;
}

/* (ch, out): a voice's next 16-byte ADPCM block. The 0x70-byte output clears, then by the
 * voice's mode (+24 of its 0x08E72AE4 entry; +0 the data, +4 the length, +32 the read position,
 * +16 the loop start): mode 2 / 1 copy the block at the position into the buffer 0x08E72FB0 (1
 * loops back to +16 at the end) for the decode 0x089EBE88; mode 0 decodes it here
 * (0x089EBC5C into the history pair at 0x08E72B14) and moves on 16. Past the end the voice
 * stops (+28 / +32 0, 0x089EBE24). Opens the 0x10 frame (s0, s1, ra) its tails pop. */
SFA_FUNC(089EBDA0, voice_next_block) {
    uint32_t ch = ARG(0), out = ARG(1);
    c->r[3] = 0x4C;
    uint32_t off = voice_off(c, ch);
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    *W(sp + 8) = c->r[31];
    ARG(3) = ch;
    ARG(0) = 0x08E70000u;
    *W(sp + 4) = c->r[17];
    const uint32_t vt = 0x08E72AE4u, buf_p = 0x08E72FB0u;
    RETURN(vt);
    *W(sp) = c->r[16];
    uint32_t e = off + vt;
    c->r[10] = out;
    uint32_t base = *W(e);
    c->r[8] = base;
    for (uint32_t i = 0; i < 0x70; i++) *B(out + i) = 0;
    c->r[3] = 0x70; ARG(2) = 0;
    ARG(1) = 0x4C;
    off = voice_off(c, ch);
    c->r[11] = vt;
    c->r[9] = 1;
    c->r[12] = off;
    ARG(1) = e;
    uint32_t mode = *B(e + 24);
    c->r[3] = mode;
    c->r[13] = (int32_t)mode < 2;
    if (mode == 2) {
        ARG(0) = 2;
        int32_t len = (int32_t)*W(e + 4);
        c->r[3] = (uint32_t)len;
        ARG(0) = len < 16;
        c->r[31] = *W(sp + 8);
        if (ARG(0) != 0) { f_089EBE28(c); return; }
        uint32_t pos = *W(e + 32);
        ARG(0) = pos;
        ARG(2) = pos + 0x10;
        c->r[11] = len < (int32_t)ARG(2);
        if (c->r[11] != 0) { *W(e + 28) = 0; *W(e + 32) = 0; f_089EBE24(c); return; }
        c->r[11] = 0x08E70000u;
        voice_copy16(c, base + pos, *W(buf_p), 6, 12, 13, 4, 5);
        ARG(1) = 0x4C;
        f_089EBE88(c);
        return;
    }
    if (mode > 2) { ARG(0) = 2; f_089EBE24(c); return; }
    if (mode == 0) {
        c->r[31] = *W(sp + 8);
        uint32_t pos = *W(e + 32);
        c->r[9] = pos;
        c->r[15] = *W(e + 4);
        c->r[16] = pos + 0x10;
        c->r[14] = (int32_t)c->r[15] < (int32_t)c->r[16];
        if (c->r[14] != 0) { *W(e + 28) = 0; *W(e + 32) = 0; f_089EBE24(c); return; }
        c->r[11] = 0x08E70000u;
        voice_copy16(c, base + pos, *W(buf_p), 8, 17, 24, 5, 6);
        RETURN(0x4C);
        off = voice_off(c, ch);
        ARG(1) = *W(buf_p);
        c->r[3] = off;
        c->r[25] = off + vt;
        c->r[9] = *W(c->r[25] + 32);
        ARG(3) = off + vt + 0x34;
        ARG(0) = out;
        c->r[8] = c->r[9] + 0x10;
        *W(c->r[25] + 32) = c->r[8];
        c->r[11] = vt + 0x30;
        ARG(2) = off + vt + 0x30;
        call(c, f_089EBC5C, 0x089EBFA0u);
        c->r[31] = *W(c->r[29] + 8);
        f_089EBE28(c);
        return;
    }
    /* mode 1: a looping voice */
    int32_t len = (int32_t)*W(e + 4);
    c->r[3] = (uint32_t)len;
    c->r[12] = len < 16;
    c->r[31] = *W(sp + 8);
    if (c->r[12] != 0) { f_089EBE28(c); return; }
    uint32_t pos = *W(e + 32);
    c->r[13] = pos + 0x10;
    ARG(1) = len < (int32_t)c->r[13];
    c->r[9] = 0x4C;
    if (ARG(1) == 0) {
        c->r[11] = 0x08E70000u;
        voice_copy16(c, base + pos, *W(buf_p), 6, 14, 15, 4, 5);
    } else {
        off = voice_off(c, ch);
        c->r[25] = vt;
        c->r[11] = 0x08E70000u;
        c->r[24] = off;
        c->r[17] = e;
        c->r[16] = *W(e + 16);
        *W(e + 32) = c->r[16];
        voice_copy16(c, base + c->r[16], *W(buf_p), 6, 8, 3, 4, 5);
    }
    ARG(1) = 0x4C;
    f_089EBE88(c);
}



void f_089EBAF0(Cpu *c);
void f_089EC5BC(Cpu *c);

/* A voice loop's body: 0x089EC5BC (s1, s5, the voice's +12212 word), s1 on, then the loop
 * test 0x089EBAF0. */
SFA_FUNC(089EBB5C, voice_loop_body) {
    /* a piece of a loop: v1, s1 (the count) and s5 come from the code before it */
    ARG(2) = *W(get_reg(c, R_V1) + 12212);
    ARG(0) = get_s(c, 1);
    ARG(1) = get_s(c, 5);
    call(c, f_089EC5BC, 0x089EBB6Cu);
    set_s(c, 1, get_s(c, 1) + 1);
    f_089EBAF0(c);
}



void f_089EB8B4(Cpu *c);

/* (n): a channel call 0x089EB8B4 for n in 8..0x77 once the library is up (0x08E71C5C 1):
 * 0x80440003 before, 0x80440012 for a bad n. */
SFA_FUNC(089EB590, channel_call_checked) {
    uint32_t v1 = get_reg(c, R_V1);
    ARG(2) = 0x08E70000u;
    v1 = set_reg(c, R_V1, *W(0x08E71C5Cu));
    RETURN(0x80440000u);
    frame_alloc(c, 0x10);
    ARG(1) = ARG(0) - 8;
    ARG(3) = 1;
    ARG(2) = 0x80440003u;
    frame_keep_ra(c, 0);
    RETURN(ARG(1) < 0x70);
    if (v1 == ARG(3)) {
        set_reg(c, R_T0, 0x80440000u);
        ARG(2) = 0x80440012u;
        if (RESULT != 0) {
            call(c, f_089EB8B4, 0x089EB5CCu);
            ARG(2) = RESULT;
        }
    }
    set_return_address(c, *W(frame_at(c, 0)));
    RETURN(ARG(2));
    frame_free(c, 0x10);
}


void f_089EC648(Cpu *c);
void f_089EC6C8(Cpu *c);

/* (ch, a1, a2): a voice's volume step begins (the 0x08E72AE4 entry, its twin at 0x08E72D44): a
 * voice without the +24 0x100000 ramp takes the full 0x7F (+56) and goes on at 0x089EC6C8;
 * else +56 is the ramp's (+60 - +64) * 127 / +60, not below 0, for 0x089EC648. Opens the 0x10
 * frame (s0..s2) its tails pop. */
SFA_FUNC(089EC5BC, voice_volume_begin) {
    uint32_t ch = ARG(0);
    ARG(3) = 0x4C;
    int64_t m = (int64_t)(int32_t)ch * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
    c->r[29] -= 0x10;
    c->r[3] = 0x08E70000u;
    *W(c->r[29]) = c->r[16];
    c->r[16] = ARG(1);
    ARG(1) = 0x08E70000u;
    uint32_t off = c->lo;
    c->r[25] = off;
    *W(c->r[29] + 4) = c->r[17];
    ARG(0) = 0x08E72D44u;
    c->r[17] = 0x08E72AE4u;
    c->r[3] = 0x81020000u;
    *W(c->r[29] + 8) = c->r[18];
    c->r[13] = off + ARG(0);
    c->r[18] = ARG(2);
    c->r[15] = 0;
    uint32_t e = off + c->r[17];
    c->r[11] = e;
    c->r[24] = 0x81020409u;
    c->r[14] = ARG(2);
    ARG(2) = *W(e + 24);
    c->r[9] = 0x100000;
    c->r[8] = ARG(2) & c->r[9];
    c->r[12] = 0x7F;
    if (c->r[8] == 0) { *W(e + 56) = 0x7F; f_089EC6C8(c); return; }
    ARG(0) = *W(e + 60);
    ARG(1) = *W(e + 64);
    if (ARG(0) == 0) rt_break(c, 0x089EC628u);
    c->r[3] = ARG(0) - ARG(1);
    c->r[12] = c->r[3] << 7;
    c->r[10] = c->r[12] - c->r[3];
    DIV(c, c->r[10], ARG(0));
    RETURN(c->lo);
    *W(e + 56) = RESULT;
    if ((int32_t)RESULT < 0) *W(e + 56) = 0;
    f_089EC648(c);
}


void f_089EAD70(Cpu *c);
void f_089EC3F0(Cpu *c);

/* The channel set-up's last checks in its 0x20 frame (s1 the channel, s3 its mode word, t7 the
 * error base): s2 set fails with t7 | 6, s0 set with 0x80440007; else the 0x08E72AE4 entry
 * starts (+24 the mode, +12 0x1000, +60 0x70, +64 / +0 / +4 0) and 0x089EAD70 goes on. */
SFA_FUNC(089EADBC, channel_setup_last) {
    c->r[3] = c->r[15] | 6;
    if (c->r[18] == 0) {
        c->r[18] = 0x80440000u;
        c->r[3] = 0x80440007u;
        if (c->r[16] == 0) {
            RETURN(0x4C);
            int64_t m = (int64_t)(int32_t)c->r[17] * 0x4C;
            c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
            c->r[25] = 0x08E70000u;
            c->r[24] = 0x08E72AE4u;
            ARG(0) = 0x1000;
            c->r[16] = 0x70;
            c->r[17] = c->lo;
            uint32_t e = c->r[17] + c->r[24];
            c->r[3] = e;
            *W(e + 24) = c->r[19];
            *W(e + 12) = 0x1000;
            *W(e + 60) = 0x70;
            *W(e + 64) = 0;
            *W(e) = 0;
            *W(e + 4) = 0;
            f_089EAD70(c);
            return;
        }
    }
    uint32_t sp = c->r[29];
    c->r[31] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    RETURN(c->r[3]);
    c->r[29] += 0x20;
}

/* A voice's sample fill loop (a0 the voice: +4 the loop length, +32 on to 0x089EC3F0; t4 the
 * loop source, t3 + a1 the destination, t2 the bytes left): whole loops are copied while they
 * fit, then the remaining t2 bytes. */
SFA_FUNC(089EC540, voice_fill_loop) {
    for (;;) {
        c->r[9] = *W(ARG(0) + 4);
        ARG(3) = (int32_t)c->r[9] < (int32_t)c->r[10];
        int whole = ARG(3) != 0;
        ARG(3) = c->r[11] + ARG(1);
        if (!whole) break;
        ARG(2) = c->r[12];
        c->r[8] = 0;
        if (c->r[9] != 0) {
            do {
                c->r[25] = *B(ARG(2));
                c->r[8]++;
                c->r[24] = c->r[8] < c->r[9];
                *B(ARG(3)) = (uint8_t)c->r[25];
                ARG(2)++;
                ARG(3)++;
            } while (c->r[24] != 0);
        }
        ARG(2) = *W(ARG(0) + 4);
        c->r[10] -= ARG(2);
        ARG(1) += ARG(2);
    }
    ARG(1) = c->r[11] + ARG(1);
    ARG(2) = c->r[12];
    ARG(3) = 0;
    if (c->r[10] != 0) {
        do {
            c->r[12] = *B(ARG(2));
            ARG(3)++;
            c->r[11] = ARG(3) < c->r[10];
            *B(ARG(1)) = (uint8_t)c->r[12];
            ARG(2)++;
            ARG(1)++;
        } while (c->r[11] != 0);
    }
    c->r[9] = *W(ARG(0) + 32);
    f_089EC3F0(c);
}


void hle_sceAudioChangeChannelConfig(Cpu *c);

/* (mode): the audio output's channel set-up for mode 0..3 (the 0x08E72FB8 table); 0x80440010
 * for another. */
SFA_FUNC(089EB83C, audio_channel_mode) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0);
    uint32_t mode = ARG(0);
    v1 = set_reg(c, R_V1, 0x08E70000u);
    ARG(2) = mode << 2;
    t0 = set_reg(c, R_T0, 0x08E72FB8u);
    frame_alloc(c, 0x10);
    v1 = set_reg(c, R_V1, ARG(2) + t0);
    ARG(3) = 0x80440000u;
    ARG(2) = mode < 4;
    frame_keep_ra(c, 0);
    RETURN(0x80440010u);
    if (ARG(2) != 0) {
        ARG(0) = *W(v1);
        call(c, hle_sceAudioChangeChannelConfig, 0x089EB86Cu);
    }
    set_return_address(c, *W(frame_at(c, 0)));
    frame_free(c, 0x10);
}


void f_089ECBE0(Cpu *c);
void hle___sceSasGetPauseFlag(Cpu *c);
void hle___sceSasSetPause(Cpu *c);
void hle___sceSasSetSL(Cpu *c);

/* (voice, pause): one voice (0..31) paused or resumed; 0x80420010 for a bad voice. */
SFA_FUNC(089ECB18, sas_pause_voice) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    ARG(2) = 0x08E70000u;
    t1 = set_reg(c, R_T1, *W(0x08E73000u));
    frame_alloc(c, 0x10);
    set_reg(c, R_V1, 0x80420000u);
    frame_keep_ra(c, 0);
    ARG(3) = ARG(0);
    t0 = set_reg(c, R_T0, ARG(0) < 32);
    ARG(2) = ARG(1);
    RETURN(0x80420100u);
    if (t1 != 0) {
        ARG(1) = 0x08E70000u;
        RETURN(1);
        ARG(0) = 0x08E73040u;
        ARG(1) = RESULT << (ARG(3) & 31);
        ARG(3) = 0x80420000u;
        RETURN(0x80420010u);
        if (t0 != 0) { call(c, hle___sceSasSetPause, 0x089ECB64u); }
    }
    set_return_address(c, *W(frame_at(c, 0)));
    frame_free(c, 0x10);
}

/* (mask, pause): the voices of the mask paused or resumed. */
SFA_FUNC(089ECB70, sas_pause_mask) {
    uint32_t t0 = get_reg(c, R_T0);
    ARG(2) = 0x08E70000u;
    t0 = set_reg(c, R_T0, *W(0x08E73000u));
    ARG(3) = ARG(0);
    frame_alloc(c, 0x10);
    set_reg(c, R_V1, 0x80420000u);
    RETURN(0x08E70000u);
    ARG(2) = ARG(1);
    frame_keep_ra(c, 0);
    ARG(1) = ARG(3);
    ARG(0) = 0x08E73040u;
    ARG(3) = 0x80420100u;
    if (t0 != 0) {
        call(c, hle___sceSasSetPause, 0x089ECBA8u);
        ARG(3) = RESULT;
    }
    set_return_address(c, *W(frame_at(c, 0)));
    RETURN(ARG(3));
    frame_free(c, 0x10);
}

/* (): the paused voices (0 before the core is up); 0x089ECBE0 pops the frame. */
SFA_FUNC(089ECBBC, sas_pause_flags) {
    c->r[3] = 0x08E70000u;
    ARG(1) = *W(0x08E73000u);
    RETURN(0x08E70000u);
    c->r[29] -= 0x10;
    ARG(0) = 0x08E73040u;
    *W(c->r[29]) = c->r[31];
    RETURN(0);
    if (ARG(1) != 0) { call(c, hle___sceSasGetPauseFlag, 0x089ECBF0u); }
    c->r[31] = *W(c->r[29]);
    f_089ECBE0(c);
}

/* (voice, level): a voice's sustain level. */
SFA_FUNC(089ECE2C, sas_set_sustain) {
    uint32_t t0 = get_reg(c, R_T0);
    ARG(2) = 0x08E70000u;
    t0 = set_reg(c, R_T0, *W(0x08E73000u));
    ARG(3) = ARG(0);
    frame_alloc(c, 0x10);
    set_reg(c, R_V1, 0x80420000u);
    RETURN(0x08E70000u);
    ARG(2) = ARG(1);
    frame_keep_ra(c, 0);
    ARG(1) = ARG(3);
    ARG(0) = 0x08E73040u;
    ARG(3) = 0x80420100u;
    if (t0 != 0) {
        call(c, hle___sceSasSetSL, 0x089ECE64u);
        ARG(3) = RESULT;
    }
    set_return_address(c, *W(frame_at(c, 0)));
    RETURN(ARG(3));
    frame_free(c, 0x10);
}


void hle___sceSasCoreWithMix(Cpu *c);
void hle_sceAudioChangeChannelVolume(Cpu *c);
void hle_sceAudioOutputPanned(Cpu *c);

/* (ch, left, right): an audio channel's (0..3, the 0x08E72FB8 table) volumes, each up to
 * 0x8000; 0x80440010 / 0x8044000A for bad arguments. */
SFA_FUNC(089EB458, audio_channel_volume) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2);
    uint32_t ch = ARG(0);
    frame_alloc(c, 0x10);
    t1 = set_reg(c, R_T1, 0x8000);
    RETURN(0x80440000u);
    t2 = set_reg(c, R_T2, ch < 4);
    frame_keep_ra(c, 0);
    ARG(3) = 0x80440010u;
    t0 = set_reg(c, R_T0, t1 < ARG(1));
    if (t2 != 0) {
        t2 = set_reg(c, R_T2, 0x80440000u);
        t1 = set_reg(c, R_T1, t1 < ARG(2));
        ARG(3) = 0x8044000Au;
        if (t0 == 0) {
            set_reg(c, R_T3, 0x08E70000u);
            ARG(3) = ch << 2;
            t0 = set_reg(c, R_T0, 0x08E72FB8u);
            ARG(0) = 0x80440000u;
            v1 = set_reg(c, R_V1, ARG(3) + t0);
            ARG(3) = 0x8044000Au;
            if (t1 == 0) {
                ARG(0) = *W(v1);
                call(c, hle_sceAudioChangeChannelVolume, 0x089EB4ACu);
                ARG(3) = RESULT;
            }
        }
    }
    set_return_address(c, *W(frame_at(c, 0)));
    RETURN(ARG(3));
    frame_free(c, 0x10);
}

/* (ch, left, right, buffer): an audio channel's panned output, the same checks. */
SFA_FUNC(089EB4C0, audio_output_panned) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    uint32_t ch = ARG(0);
    frame_alloc(c, 0x10);
    t2 = set_reg(c, R_T2, 0x8000);
    RETURN(0x80440000u);
    t3 = set_reg(c, R_T3, ch < 4);
    frame_keep_ra(c, 0);
    t0 = set_reg(c, R_T0, 0x80440010u);
    t1 = set_reg(c, R_T1, t2 < ARG(1));
    if (t3 != 0) {
        t3 = set_reg(c, R_T3, 0x80440000u);
        t2 = set_reg(c, R_T2, t2 < ARG(2));
        t0 = set_reg(c, R_T0, 0x8044000Au);
        if (t1 == 0) {
            set_reg(c, R_T4, 0x08E70000u);
            t0 = set_reg(c, R_T0, ch << 2);
            t1 = set_reg(c, R_T1, 0x08E72FB8u);
            ARG(0) = 0x80440000u;
            v1 = set_reg(c, R_V1, t0 + t1);
            t0 = set_reg(c, R_T0, 0x8044000Au);
            if (t2 == 0) {
                ARG(0) = *W(v1);
                call(c, hle_sceAudioOutputPanned, 0x089EB514u);
                t0 = get_reg(c, R_T0);
                t0 = set_reg(c, R_T0, RESULT);
            }
        }
    }
    set_return_address(c, *W(frame_at(c, 0)));
    RETURN(t0);
    frame_free(c, 0x10);
}

/* (samples, buffer, volume): the SAS core mixes `samples` (a non-zero multiple of 64) into the
 * buffer; 0x80420100 before the core is up, 0x80420005 for a bad count. */
SFA_FUNC(089EC93C, sas_core_mix) {
    uint32_t v1 = get_reg(c, R_V1), t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1);
    uint32_t n = ARG(0);
    ARG(3) = 0x08E70000u;
    t1 = set_reg(c, R_T1, *W(0x08E73000u));
    frame_alloc(c, 0x10);
    v1 = set_reg(c, R_V1, 0x80420000u);
    frame_keep_ra(c, 0);
    t0 = set_reg(c, R_T0, ARG(1));
    ARG(3) = ARG(2);
    RETURN(0x80420100u);
    if (t1 != 0) {
        ARG(1) = 0x80420000u;
        v1 = set_reg(c, R_V1, n & 0x3F);
        RETURN(0x80420005u);
        if (n != 0) {
            RETURN(0x08E70000u);
            ARG(2) = t0;
            t0 = set_reg(c, R_T0, 0x80420000u);
            ARG(1) = n;
            ARG(0) = 0x08E73040u;
            RETURN(0x80420005u);
            if (v1 == 0) { call(c, hle___sceSasCoreWithMix, 0x089EC994u); }
        }
    }
    set_return_address(c, *W(frame_at(c, 0)));
    frame_free(c, 0x10);
}


void f_089EB35C(Cpu *c);
void hle_sceKernelCreateThread(Cpu *c);
void hle_sceKernelDelayThread(Cpu *c);
void hle_sceKernelDeleteThread(Cpu *c);
void hle_sceKernelStartThread(Cpu *c);
void hle_sceKernelWaitThreadEnd(Cpu *c);

/* The sound thread's stop (state 0x08E71C5C 3): the eight channels released (0x089EB35C),
 * the thread told to end (0x08E71C60 1), waited for and deleted, the state back to 1; 0, or
 * 0x80440004 when it was not running. A 0x20 frame keeping s0..s3. */
SFA_FUNC(089EB5E0, sound_thread_stop) {
    frame_alloc(c, 0x20);
    frame_keep_s(c, 12, 3);
    set_reg(c, R_V1, 0x80440000u);
    RETURN(*W(0x08E71C5Cu));
    ARG(1) = 3;
    frame_keep_ra(c, 16);
    ARG(0) = 0x80440004u;
    frame_keep_s(c, 8, 2);
    frame_keep_s(c, 4, 1);
    frame_keep_s(c, 0, 0);
    if (RESULT == ARG(1)) {
        ARG(0) = 0;
        do {
            set_s(c, 0, get_s(c, 0) + 1);   /* s0: the thread counted, as the code before left it */
            call(c, f_089EB35C, 0x089EB620u);
            ARG(0) = (int32_t)get_s(c, 0) < 8;
            if (ARG(0) != 0) ARG(0) = get_s(c, 0);
        } while ((int32_t)get_s(c, 0) < 8);
        ARG(0) = *W(0x08E72FA4u);
        ARG(1) = 0;
        *W(0x08E71C60u) = 1;
        call(c, hle_sceKernelWaitThreadEnd, 0x089EB648u);
        ARG(0) = *W(0x08E72FA4u);
        call(c, hle_sceKernelDeleteThread, 0x089EB650u);
        *W(0x08E71C60u) = 0;
        ARG(0) = 0;
        *W(0x08E71C5Cu) = get_s(c, 2);
    }
    frame_take_ra(c, 16);

    RETURN(ARG(0));
    frame_free(c, 0x20);
}

/* (priority): the sound thread's start: created (0x08A02884, entry 0x089EB958, 0x1000 stack)
 * with its id at 0x08E72FA4 and the priority at +8, started with the 12-byte block, a 10 ms
 * wait and the state 0x08E71C5C 3; 0, or 0x80440003 when it fails. A 0x10 frame keeping s0. */
SFA_FUNC(089EB8B4, sound_thread_start) {
    gaddr s0 = get_s(c, 0);
    uint32_t v1 = get_reg(c, R_V1);
    frame_alloc(c, 0x10);
    *W(frame_at(c, 0)) = s0;
    uint32_t prio = ARG(0);
    ARG(1) = 0x08A00000u;
    RETURN(0x089F0000u);
    ARG(0) = 0x08A02884u;
    ARG(3) = 0x1000;
    ARG(1) = 0x089EB958u;
    ARG(2) = prio;
    set_reg(c, R_T2, 0x08E70000u);
    set_reg(c, R_T0, 0);
    set_reg(c, R_T1, 0);
    frame_keep_ra(c, 4);
    *W(0x08E71C60u) = 0;
    call(c, hle_sceKernelCreateThread, 0x089EB8F0u);
    v1 = get_reg(c, R_V1);
    const uint32_t blk = 0x08E72FA4u;
    ARG(2) = 0x08E70000u;
    v1 = set_reg(c, R_V1, 0x80440000u);
    ARG(3) = 0x80440003u;
    v1 = set_reg(c, R_V1, blk);
    *W(blk) = RESULT;
    ARG(0) = RESULT;
    ARG(1) = 0xC;
    ARG(2) = v1;
    if ((int32_t)RESULT >= 0) {
        *W(blk + 8) = s0;
        call(c, hle_sceKernelStartThread, 0x089EB91Cu);
        ARG(2) = 0x80440000u;
        ARG(0) = 0x2710;
        ARG(3) = 0x80440003u;
        if (RESULT == 0) {
            call(c, hle_sceKernelDelayThread, 0x089EB934u);
            ARG(3) = 3;
            *W(0x08E71C5Cu) = 3;
            ARG(3) = 0;
        }
    }
    frame_take_ra(c, 4);
    RETURN(ARG(3));
    frame_free(c, 0x10);
}


void f_089EBA0C(Cpu *c);
void f_089EBA74(Cpu *c);
void hle_sceAudioOutputBlocking(Cpu *c);
void hle_sceKernelDelayThread(Cpu *c);
void hle_sceKernelExitThread(Cpu *c);

/* (argc, argp): one pass of the sound thread. With the quit flag (0x08E71C60) the output is
 * flushed (sceAudioOutputBlocking with no samples) and the thread exits. Else the next of
 * the two 0x700-byte mix buffers at 0x08E71CE4 is filled: 0x089EBA74 on its first 0x70 block
 * (nothing to play: a 10 ms wait), then on its 15 others, the buffer played (volume 0x8000 on
 * argp's +4 channel) and the buffer index flipped; the loop goes on at 0x089EBA0C. Opens the
 * 0x30 frame (s0..s7, fp, ra) the loop keeps. */
SFA_FUNC(089EB958, sound_thread_pass) {
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 28) = get_s(c, 7);
    set_reg(c, R_V1, *W(0x08E71C60u));
    *W(sp + 20) = get_s(c, 5);
    *W(sp + 12) = get_s(c, 3);
    *W(sp + 36) = return_address(c);
    *W(sp + 32) = c->r[30];
    *W(sp + 24) = get_s(c, 6);
    *W(sp + 16) = get_s(c, 4);
    *W(sp + 8) = get_s(c, 2);
    *W(sp + 4) = get_s(c, 1);
    *W(sp) = get_s(c, 0);
    if (get_reg(c, R_V1) != 0) {
        ARG(0) = *W(get_s(c, 5) + 4); ARG(1) = 0; ARG(2) = 0;
        call(c, hle_sceAudioOutputBlocking, 0x089EBA28u);
        ARG(0) = 0; call(c, hle_sceKernelExitThread, 0x089EBA30u);
        set_return_address(c, *W(sp + 36));

        RETURN(0);
        frame_free(c, 0x30);
        return;
    }
    const uint32_t bufs = 0x08E71CE4u;
    set_reg(c, R_V1, 0x08E70000u);
    ARG(1) = get_s(c, 3) << 3;
    ARG(0) = ARG(1) - get_s(c, 3);
    /* the buffer's offset, 0x700 each */
    ARG(0) = get_s(c, 0) + get_s(c, 6);
    call(c, f_089EBA74, 0x089EB9B8u);
    if (RESULT == 0) {
        ARG(0) = 0x2710; call(c, hle_sceKernelDelayThread, 0x089EBA6Cu);
        f_089EBA0C(c);
        return;
    }
    ARG(2) = get_s(c, 0) + get_s(c, 4);
    do {
        ARG(0) = get_s(c, 0);
        set_s(c, 1, get_s(c, 1) - 1);
        call(c, f_089EBA74, 0x089EB9DCu);
        set_s(c, 0, get_s(c, 0) + (0x70));
    } while ((int32_t)get_s(c, 1) >= 0);
    ARG(0) = *W(get_s(c, 5) + 4);
    ARG(2) = get_s(c, 2) + get_s(c, 4);
    ARG(1) = 0x8000;
    call(c, hle_sceAudioOutputBlocking, 0x089EB9F4u);
    ARG(3) = get_s(c, 3) + 1;
    set_reg(c, R_T2, ARG(3) >> 31);
    set_reg(c, R_T1, ARG(3) + get_reg(c, R_T2));
    set_reg(c, R_T0, (uint32_t)((int32_t)get_reg(c, R_T1) >> 1));
    RETURN(get_reg(c, R_T0) << 1);
    /* the other buffer next */
    f_089EBA0C(c);
}



void f_089EAD70(Cpu *c);
void f_089EADBC(Cpu *c);
void f_089EB0C4(Cpu *c);

/* (ch, data, length, mode): a channel set-up: ch 0..7 (0x80440005), length up to 0x1800000
 * (0x80440007), the channel free (0x089EB0C4, 0x80440009). A mode with bit 0x400 goes on at
 * 0x089EADBC; else the data and length must be set (0x80440006 / 0x80440007) and the
 * 0x08E72AE4 entry starts (+0 data, +4 length, +24 mode, +12 0x1000, +60 0x70, +64 0), on
 * at 0x089EAD70. A 0x20 frame keeping s0..s3. */
SFA_FUNC(089EACB4, channel_setup) {
    gaddr sp = frame_alloc(c, 0x20);
    RETURN(0x80440000u);
    uint32_t ch = ARG(0);
    set_reg(c, R_T0, ch < 8);
    *W(sp + 12) = get_s(c, 3);
    set_reg(c, R_V1, 0x80440005u);
    set_s(c, 3, ARG(3));
    *W(sp + 8) = get_s(c, 2);
    set_s(c, 2, ARG(1));
    *W(sp + 4) = get_s(c, 1);
    set_s(c, 1, ch);
    *W(sp) = get_s(c, 0);
    set_s(c, 0, ARG(2));
    *W(sp + 16) = return_address(c);
    if (get_reg(c, R_T0) == 0) goto fail;
    set_reg(c, R_V1, 0x01800000u);
    ARG(1) = get_reg(c, R_V1) < ARG(2);
    ARG(2) = 0x80440000u;
    set_reg(c, R_V1, 0x80440007u);
    if (ARG(1) != 0) goto fail;
    call(c, f_089EB0C4, 0x089EAD08u);
    ARG(0) = 0x80440000u;
    set_reg(c, R_V1, 0x80440009u);
    if (RESULT != 0) goto fail;
    ARG(3) = get_s(c, 3) & 0x400;
    set_reg(c, R_T7, 0x80440000u);
    if (ARG(3) != 0) { f_089EADBC(c); return; }
    set_reg(c, R_T0, 0x80440000u);
    set_reg(c, R_V1, 0x80440006u);
    if (get_s(c, 2) == 0) goto fail;
    set_reg(c, R_T1, 0x80440000u);
    set_reg(c, R_V1, 0x80440007u);
    if (get_s(c, 0) == 0) goto fail;
    {
        set_reg(c, R_T6, 0x4C);
        int64_t m = (int64_t)(int32_t)get_s(c, 1) * 0x4C;
        c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
        set_reg(c, R_T5, 0x08E70000u);
        set_reg(c, R_T4, 0x08E72AE4u);
        ARG(0) = 0x1000;
        set_reg(c, R_T2, 0x70);
        set_reg(c, R_T3, c->lo);
        uint32_t e = get_reg(c, R_T3) + get_reg(c, R_T4);
        set_reg(c, R_V1, e);
        *W(e) = get_s(c, 2);
        *W(e + 4) = get_s(c, 0);
        *W(e + 24) = get_s(c, 3);
        *W(e + 12) = 0x1000;
        *W(e + 60) = 0x70;
        *W(e + 64) = 0;
        f_089EAD70(c);
        return;
    }
fail:
    set_return_address(c, *W(sp + 16));
    set_s(c, 3, *W(sp + 12));
    set_s(c, 2, *W(sp + 8));
    set_s(c, 1, *W(sp + 4));
    set_s(c, 0, *W(sp));
    RETURN(get_reg(c, R_V1));
    frame_free(c, 0x20);
}



void f_089EBA74(Cpu *c);
void f_089EC648(Cpu *c);
void f_089EC6C8(Cpu *c);
void hle_sceAudioOutputBlocking(Cpu *c);
void hle_sceKernelDelayThread(Cpu *c);
void hle_sceKernelExitThread(Cpu *c);

/* The sound thread's loop test (its frame from 0x089EB958: s3 the buffer, s5 the argument,
 * s6 / s4 the buffers, s7 the base): until the quit flag (0x08E71C60) the mix passes go on
 * (fill 16 blocks by 0x089EBA74, play, flip; a 10 ms wait when there is nothing); then the
 * output is flushed and the thread exits. */
SFA_FUNC(089EBA0C, sound_thread_loop) {
    for (;;) {
        c->r[11] = *W(c->r[23] + 7264);
        ARG(1) = c->r[19] << 3;
        if (c->r[11] != 0) break;
        ARG(0) = ARG(1) - c->r[19];
        ARG(0) = c->r[16] + c->r[22];
        call(c, f_089EBA74, 0x089EB9B8u);
        if (RESULT == 0) {
            ARG(0) = 0x2710; call(c, hle_sceKernelDelayThread, 0x089EBA6Cu);
            continue;
        }
        ARG(2) = c->r[16] + c->r[20];
        do {
            ARG(0) = c->r[16];
            c->r[17]--;
            call(c, f_089EBA74, 0x089EB9DCu);
            c->r[16] += 0x70;
        } while ((int32_t)c->r[17] >= 0);
        ARG(0) = *W(c->r[21] + 4);
        ARG(2) = c->r[18] + c->r[20];
        ARG(1) = 0x8000;
        call(c, hle_sceAudioOutputBlocking, 0x089EB9F4u);
        ARG(3) = c->r[19] + 1;
        c->r[10] = ARG(3) >> 31;
        c->r[9] = ARG(3) + c->r[10];
        c->r[8] = (uint32_t)((int32_t)c->r[9] >> 1);
        RETURN(c->r[8] << 1);
    }
    ARG(0) = *W(c->r[21] + 4); ARG(1) = 0; ARG(2) = 0;
    call(c, hle_sceAudioOutputBlocking, 0x089EBA28u);
    ARG(0) = 0; call(c, hle_sceKernelExitThread, 0x089EBA30u);
    uint32_t sp = c->r[29];
    c->r[31] = *W(sp + 36);

    RETURN(0);
    c->r[29] += 0x30;
}

/* The volume ramp's mix step (its frame from 0x089EC5BC: s0 the stereo samples, t4 / t6 the
 * position, t7 the count, t2 / t0 the two channel values, t3 the voice): the pair added in
 * and clamped to 16 bits; after 28 samples the frame pops, else the next volume (+56: 0x7F
 * without the ramp bit, then 0x089EC6C8; else the ramp's (+60 - +64) * 127 / +60, then
 * 0x089EC648). */
SFA_FUNC(089EC76C, volume_mix_step) {
    ARG(1) = c->r[12] + c->r[16];
    RETURN((uint32_t)S16(ARG(1)));
    ARG(2) = 0x7FFF;
    c->r[3] = 0xFFFF8000u;
    ARG(0) = RESULT + c->r[10];
    c->r[10] = (uint32_t)S16(ARG(1) + 2);
    c->r[9] = (uint32_t)MIN((int32_t)ARG(2), (int32_t)ARG(0));
    c->r[12] = (int32_t)c->r[9] < -32768;
    RETURN(c->r[10] + c->r[8]);
    c->r[8] = (uint32_t)MIN((int32_t)ARG(2), (int32_t)RESULT);
    c->r[15]++;
    ARG(0) = (int32_t)c->r[8] < -32768;
    if (c->r[12] != 0) c->r[9] = c->r[3];
    if (ARG(0) != 0) c->r[8] = c->r[3];
    c->r[12] = (int32_t)c->r[15] < 28;
    *H(ARG(1)) = (uint16_t)c->r[9];
    c->r[14] += 2;
    *H(ARG(1) + 2) = (uint16_t)c->r[8];
    if (c->r[12] == 0) {
        c->r[18] = *W(c->r[29] + 8);
        c->r[17] = *W(c->r[29] + 4);
        c->r[16] = *W(c->r[29]);
        c->r[29] += 0x10;
        return;
    }
    uint32_t v = c->r[11];
    ARG(2) = *W(v + 24);
    c->r[9] = 0x100000;
    c->r[8] = ARG(2) & c->r[9];
    c->r[12] = 0x7F;
    if (c->r[8] == 0) { *W(v + 56) = 0x7F; f_089EC6C8(c); return; }
    ARG(0) = *W(v + 60);
    ARG(1) = *W(v + 64);
    if (ARG(0) == 0) rt_break(c, 0x089EC628u);
    c->r[3] = ARG(0) - ARG(1);
    c->r[12] = c->r[3] << 7;
    c->r[10] = c->r[12] - c->r[3];
    DIV(c, c->r[10], ARG(0));
    RETURN(c->lo);
    *W(v + 56) = RESULT;
    if ((int32_t)RESULT < 0) *W(v + 56) = 0;
    f_089EC648(c);
}



#define SRA(v, n) ((uint32_t)((int32_t)(v) >> (n)))

void f_089EBAF0(Cpu *c);
void f_089EBB5C(Cpu *c);
void f_089EBC5C(Cpu *c);
void f_089EBDA0(Cpu *c);
void f_089EC04C(Cpu *c);
void f_089EC76C(Cpu *c);
void f_089EBAF0(Cpu *c);

/* One voice of the mixer (s0 the voice's 0x08E72AE4 entry, s1 its number, s3 its offset, s7
 * the table, fp the history pairs; the mix in s5): a streamed voice (+24 bit 0x400) fills the
 * block buffer 0x08E72FB4 through its callback (+68 with +72: 0x70 raw bytes, or 0x10 ADPCM
 * bytes decoded by 0x089EBC5C), stopping (+28 0) when it says so; a looped one (bit 0x100)
 * mixes by 0x089EC04C, a plain one by 0x089EBDA0. The voice's volume and mix follow at
 * 0x089EBB5C (and the loop goes on from there). */
static void voice_mix_body(Cpu *c, uint32_t mode) {
    const uint32_t blk = 0x08E72FB4u, adp = 0x08E72FB0u;
    c->r[3] = mode;
    ARG(2) = mode & 0x400;
    c->r[20]++;
    if (ARG(2) != 0) {
        c->r[11] = *W(c->r[16] + 68);
        if (c->r[11] != 0) {
            c->r[12] = 0x08E70000u;
            uint32_t b = *W(blk);
            for (uint32_t i = 0; i < 0x70; i++) *B(b + i) = 0;
            ARG(0) = 0x70; c->r[13] = 0; c->r[3] = b + 0x70;
            uint32_t e = c->r[19] + c->r[23];
            c->r[18] = e;
            c->r[15] = *W(e + 24);
            c->r[14] = c->r[15] & 0x100;
            c->r[25] = 0x08E70000u;
            if (c->r[14] == 0) {
                c->r[22] = 0x08E70000u;
                RETURN(*W(e + 68));
                ARG(1) = *W(adp);
                ARG(3) = *W(e + 72);
                ARG(0) = c->r[17];
                ARG(2) = 0x10;
                rt_call_indirect(c, RESULT);
                if (RESULT != 0) *W(c->r[18] + 28) = 0;
                c->r[24] = 0x08E70000u;
                ARG(1) = *W(adp);
                ARG(0) = *W(blk);
                c->r[22] = 0x08E70000u;
                c->r[18] = 0x08E72B18u;
                ARG(2) = c->r[19] + c->r[30];
                ARG(3) = c->r[19] + c->r[18];
                f_089EBC5C(c);
            } else {
                c->r[22] = *W(e + 68);
                ARG(1) = *W(blk);
                ARG(3) = *W(e + 72);
                ARG(0) = c->r[17];
                ARG(2) = 0x70;
                rt_call_indirect(c, c->r[22]);
                if (RESULT != 0) *W(c->r[18] + 28) = 0;
            }
        }
    } else if ((ARG(3) = mode & 0x100) != 0) {
        c->r[10] = *W(c->r[16]);
        if (c->r[10] != 0) {
            RETURN(0x08E70000u);
            ARG(1) = *W(blk);
            ARG(0) = c->r[17];
            f_089EC04C(c);
        }
    } else {
        c->r[8] = *W(c->r[16]);
        c->r[9] = 0x08E70000u;
        if (c->r[8] != 0) {
            ARG(1) = *W(blk);
            ARG(0) = c->r[17];
            f_089EBDA0(c);
        }
    }
    c->r[3] = 0x08E70000u;
    f_089EBB5C(c);
}

/* mult: lo / hi of a * b (signed). */
static void mult(Cpu *c, uint32_t a, uint32_t b) {
    int64_t m = (int64_t)(int32_t)a * (int32_t)b;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
}

SFA_FUNC(089EBA74, voice_mix_first) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 36) = c->r[31];
    c->r[3] = ARG(0);
    *W(sp + 32) = c->r[30];
    *W(sp + 28) = c->r[23];
    *W(sp + 24) = c->r[22];
    *W(sp + 12) = c->r[19];
    *W(sp + 8) = c->r[18];
    *W(sp + 4) = c->r[17];
    *W(sp) = c->r[16];
    *W(sp + 20) = c->r[21];
    c->r[21] = ARG(0);
    ARG(0) = 0;
    *W(sp + 16) = c->r[20];
    c->r[20] = 0;
    for (uint32_t i = 0; i < 0x70; i++) *B(c->r[21] + i) = 0;
    ARG(0) = 0x70; ARG(1) = 0; c->r[3] = c->r[21] + 0x70;
    const uint32_t vt = 0x08E72AE4u;
    ARG(0) = 0x08E70000u;
    c->r[3] = vt;
    c->r[16] = vt;
    c->r[17] = 0;
    c->r[30] = vt + 0x30;
    c->r[19] = 0;
    c->r[23] = vt;
    ARG(1) = *W(c->r[16] + 28);
    if (ARG(1) != 0) { voice_mix_body(c, *W(c->r[16] + 24)); return; }
    c->r[17]++;
    f_089EBAF0(c);
}

SFA_FUNC(089EBAF0, voice_mix_next) {
    for (;;) {
        ARG(0) = (int32_t)c->r[17] < 8;
        c->r[16] += 0x4C;
        c->r[19] += 0x4C;
        if (ARG(0) == 0) break;
        ARG(1) = *W(c->r[16] + 28);
        if (ARG(1) != 0) { voice_mix_body(c, *W(c->r[16] + 24)); return; }
        c->r[17]++;
    }
    RETURN(c->r[20]);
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
    c->r[29] += 0x30;
}

/* The volume ramp's sample pair (t9 + s1 the voice, t6 / s2 the samples, t7 the count; t8 the
 * 1/127 factor 0x81020409): the voice's volume (+56) times its levels (+8 / +12) / 127 gives
 * the two gains, which times the mono sample (or each of the stereo pair for +24 bits 0x100 |
 * 0x200), / 4096 rounded toward zero, go into t2 (left) / t0 (right) for the mix step
 * 0x089EC76C. The multiplies follow the original's order, hi / lo included. */
SFA_FUNC(089EC6C8, volume_sample_pair) {
    uint32_t e = c->r[25] + c->r[17];
    ARG(0) = e;
    c->r[3] = *W(e + 24);
    c->r[10] = c->r[3] & 0x100;
    if (c->r[10] != 0) {
        c->r[9] = c->r[3] & 0x200;
        if (c->r[9] != 0) {
            /* stereo */
            c->r[10] = *W(e + 56);
            ARG(3) = *W(e + 12);
            c->r[3] = *W(e + 8);
            c->r[12] = c->r[15] << 2;
            mult(c, ARG(3), c->r[10]);
            c->r[9] = c->r[12] + c->r[18];
            ARG(1) = (uint32_t)S16(c->r[9]);
            ARG(3) = (uint32_t)S16(c->r[9] + 2);
            ARG(2) = c->lo;
            mult(c, c->r[3], c->r[10]);
            c->r[10] = SRA(ARG(2), 31);
            ARG(0) = c->lo;
            mult(c, ARG(0), c->r[24]);
            c->r[9] = SRA(ARG(0), 31);
            c->r[8] = c->hi;
            mult(c, ARG(2), c->r[24]);
            RETURN(c->r[8] + ARG(0));
            c->r[8] = SRA(RESULT, 6);
            ARG(0) = c->r[8] - c->r[9];             /* left gain */
            c->r[3] = c->hi;
            mult(c, ARG(0), ARG(1));
            c->r[9] = c->r[3] + ARG(2);
            ARG(2) = SRA(c->r[9], 6);
            RETURN(ARG(2) - c->r[10]);           /* right gain */
            c->r[3] = c->lo;
            mult(c, RESULT, ARG(3));
            c->r[10] = SRA(c->r[3], 31);
            ARG(1) = c->r[10] >> 20;
            ARG(3) = c->r[3] + ARG(1);
            c->r[10] = SRA(ARG(3), 12);            /* left */
            c->r[9] = c->lo;
            ARG(0) = SRA(c->r[9], 31);
            c->r[8] = ARG(0) >> 20;
            ARG(2) = c->r[9] + c->r[8];
            c->r[8] = SRA(ARG(2), 12);             /* right */
            f_089EC76C(c);
            return;
        }
    }
    /* mono */
    c->r[3] = *W(e + 56);
    c->r[12] = *W(e + 12);
    c->r[10] = *W(e + 8);
    c->r[9] = (uint32_t)S16(c->r[14]);
    mult(c, c->r[12], c->r[3]);
    c->r[12] = c->r[15] << 2;
    ARG(2) = c->lo;
    mult(c, c->r[10], c->r[3]);
    c->r[10] = SRA(ARG(2), 31);
    RETURN(c->lo);
    mult(c, RESULT, c->r[24]);
    c->r[8] = SRA(RESULT, 31);
    ARG(3) = c->hi;
    mult(c, ARG(2), c->r[24]);
    ARG(1) = ARG(3) + RESULT;
    ARG(0) = SRA(ARG(1), 6);
    ARG(1) = ARG(0) - c->r[8];                     /* left gain */
    c->r[3] = c->hi;
    c->r[8] = c->r[3] + ARG(2);
    ARG(3) = SRA(c->r[8], 6);
    RETURN(ARG(3) - c->r[10]);                   /* right gain */
    mult(c, RESULT, c->r[9]);
    c->r[8] = c->lo;
    mult(c, ARG(1), c->r[9]);
    c->r[9] = SRA(c->r[8], 31);
    ARG(0) = c->r[9] >> 20;
    c->r[10] = c->r[8] + ARG(0);
    c->r[8] = SRA(c->r[10], 12);                    /* right */
    ARG(3) = c->lo;
    ARG(1) = SRA(ARG(3), 31);
    ARG(2) = ARG(1) >> 20;
    c->r[3] = ARG(3) + ARG(2);
    c->r[10] = SRA(c->r[3], 12);                    /* left */
    f_089EC76C(c);
}


void f_089EC6C8(Cpu *c);

/* The volume ramp's step (t3 the voice's state, t5 the target levels, a1 the count, a0 the
 * ramp's length, a2 the flags): the count + 1 goes into +64, and until it reaches the length
 * the ramp goes on to the sample pair (0x089EC6C8). At the end +64 clears and the flags lose
 * 0x00100000 (+24); then the first pending change of the target is taken over and its flag
 * cleared: 0x10000 every level (+8 / +12, +28 / +32, +40 / +44, +48 / +52), 0x20000 all but
 * +8 / +12, 0x40000 only +28. On to the sample pair either way. */
SFA_FUNC(089EC648, volume_ramp_step) {
    uint32_t v = c->r[11], t = c->r[13];
    ARG(3) = ARG(1) + 1;
    ARG(1) = (int32_t)ARG(3) < (int32_t)ARG(0);
    *W(v + 64) = ARG(3);
    if (ARG(1) == 0) {
        c->r[9] = 0xFFEF0000u;
        c->r[8] = 0xFFEFFFFFu;
        uint32_t fl = ARG(2) & c->r[8];
        c->r[12] = fl;
        ARG(0) = 0x10000;
        ARG(2) = fl & 0x10000;
        *W(v + 24) = fl;
        *W(v + 64) = 0;
        if (ARG(2) != 0) {
            RETURN(0xFFFEFFFFu);
            c->r[3] = *W(t + 28);
            ARG(0) = *W(t + 32);
            ARG(1) = *W(t + 8);
            ARG(2) = *W(t + 12);
            ARG(3) = *W(t + 48);
            c->r[8] = *W(t + 52);
            c->r[9] = *W(t + 40);
            c->r[10] = *W(t + 44);
            c->r[2] &= fl;
            *W(v + 24) = RESULT;
            *W(v + 28) = c->r[3];
            *W(v + 32) = ARG(0);
            *W(v + 8) = ARG(1);
            *W(v + 12) = ARG(2);
            *W(v + 48) = ARG(3);
            *W(v + 52) = c->r[8];
            *W(v + 40) = c->r[9];
            *W(v + 44) = c->r[10];
        } else {
            c->r[3] = 0x20000;
            c->r[10] = fl & 0x20000;
            c->r[8] = 0x40000;
            if (c->r[10] != 0) {
                c->r[10] = 0xFFFD0000u;
                ARG(0) = *W(t + 28);
                ARG(1) = *W(t + 32);
                ARG(2) = *W(t + 48);
                ARG(3) = *W(t + 52);
                c->r[8] = *W(t + 40);
                c->r[9] = *W(t + 44);
                c->r[3] = 0xFFFDFFFFu;
                c->r[10] = fl & c->r[3];
                *W(v + 24) = c->r[10];
                *W(v + 28) = ARG(0);
                *W(v + 32) = ARG(1);
                *W(v + 48) = ARG(2);
                *W(v + 52) = ARG(3);
                *W(v + 40) = c->r[8];
                *W(v + 44) = c->r[9];
            } else {
                c->r[9] = fl & c->r[8];
                if (c->r[9] != 0) {
                    ARG(0) = 0xFFFB0000u;
                    ARG(3) = *W(t + 28);
                    ARG(1) = 0xFFFBFFFFu;
                    ARG(2) = fl & ARG(1);
                    *W(v + 24) = ARG(2);
                    *W(v + 28) = ARG(3);
                }
            }
        }
    }
    f_089EC6C8(c);
}


#define STREAMS 0x08E72AE4u   /* 0x4C-byte voice streams: +0 data, +4 its size, +24 flags, +32 read position */

void f_089EC0C8(Cpu *c);
void f_089EC14C(Cpu *c);
void f_089EC1A8(Cpu *c);
void f_089EC314(Cpu *c);
void f_089EC378(Cpu *c);
void f_089EC540(Cpu *c);

/* The original's byte copy loop, register for register: from r[s] to r[d] with r[cnt] the count
 * so far, r[f] whether there is more and r[t] the byte, until the count reaches n (unsigned).
 * s and d move on, the flag ends 0. It runs at least once. */
static void byte_loop(Cpu *c, int s, int d, int cnt, int f, int t, uint32_t n) {
    do {
        c->r[t] = *B(c->r[s]);
        c->r[cnt] += 1;
        c->r[f] = c->r[cnt] < n;
        *B(c->r[d]) = (uint8_t)c->r[t];
        c->r[s] += 1;
        c->r[d] += 1;
    } while (c->r[f] != 0);
}

/* The same, clearing: n zero bytes from r[d]. */
static void zero_loop(Cpu *c, int d, int cnt, int f, uint32_t n) {
    do {
        c->r[cnt] += 1;
        c->r[f] = c->r[cnt] < n;
        *B(c->r[d]) = 0;
        c->r[d] += 1;
    } while (c->r[f] != 0);
}

/* lo / hi: the stream's offset (t0 the stream number) times 0x4C. */
static void stream_offset(Cpu *c) {
    int64_t m = (int64_t)(int32_t)c->r[8] * 0x4C;
    c->lo = (uint32_t)m; c->hi = (uint32_t)((uint64_t)m >> 32);
}

/* (n, dst): the next block of voice stream n (0x38 bytes, or 0x70 for flag 0x200) is copied
 * to dst from its read position, then the step that moves the position on (0x089EC0C8 /
 * 0x089EC1A8 for a whole block, 0x089EC14C after a stream's tail). A stream that is not
 * looping (flag 1) and has less than a block left gives its tail after a block of zeroes; a
 * looping one wraps: what is left, then the rest from its start (position 0; 0x089EC314),
 * or for a stream shorter than a block what there is (0x089EC378 / 0x089EC540 fill the rest).
 * The copies keep the original's registers, the next steps read them. */
SFA_FUNC(089EC04C, stream_block_fetch) {
    set_reg(c, R_T0, ARG(0));
    ARG(0) = 0x4C;
    stream_offset(c);
    set_reg(c, R_T2, 0x08E70000u);
    ARG(2) = STREAMS;
    set_reg(c, R_T3, ARG(1));
    set_reg(c, R_V1, c->lo);
    uint32_t s = get_reg(c, R_V1) + STREAMS;
    ARG(0) = s;
    set_reg(c, R_V1, *W(s + 24));
    ARG(1) = get_reg(c, R_V1) & 1;
    set_reg(c, R_T4, *W(s));
    if (ARG(1) == 0) {
        /* a stream played once */
        ARG(1) = get_reg(c, R_V1) & 0x200;
        int wide = ARG(1) != 0;
        ARG(1) = *W(s + 32);
        uint32_t block = wide ? 0x70 : 0x38;
        set_reg(c, wide ? 14 : 9, *W(s + 4));
        ARG(2) = 0;
        set_reg(c, wide ? 15 : 13, ARG(1) + block);
        ARG(3) = (int32_t)get_reg(c, wide ? 14 : 9) < (int32_t)get_reg(c, wide ? 15 : 13);
        ARG(0) = get_reg(c, R_T3);
        if (ARG(3) == 0) {
            /* a whole block */
            ARG(0) = get_reg(c, R_T4) + ARG(1);
            ARG(1) = get_reg(c, R_T3);
            byte_loop(c, 4, 5, 6, 11, 12, block);
            ARG(0) = 0x4C;
            if (wide) f_089EC1A8(c); else f_089EC0C8(c);
            return;
        }
        /* the tail: zeroes first, then what is left */
        zero_loop(c, 4, 6, wide ? 25 : 14, 0x70);
        if (wide) ARG(3) = 0x4C; else set_reg(c, R_V1, 0x4C);
        stream_offset(c);
        RETURN(STREAMS);
        ARG(1) = get_reg(c, R_T3);
        ARG(3) = 0;
        uint32_t s2 = (wide ? (set_reg(c, R_V1, c->lo)) : (ARG(2) = c->lo)) + STREAMS;
        int pr = wide ? 13 : 24, sz = wide ? 9 : 15;
        if (wide) ARG(2) = s2; else set_reg(c, R_T9, s2);
        set_reg(c, pr, *W(s2 + 32));
        set_reg(c, sz, *W(s2 + 4));
        ARG(0) = get_reg(c, sz) - get_reg(c, pr);
        ARG(2) = get_reg(c, R_T4) + get_reg(c, pr);
        if (ARG(0) != 0) byte_loop(c, 6, 5, 7, wide ? 14 : 9, wide ? 15 : 13, ARG(0));
        ARG(1) = 0x4C;
        f_089EC14C(c);
        return;
    }
    /* a looping stream */
    set_reg(c, R_T8, get_reg(c, R_V1) & 0x200);
    ARG(2) = 0x4C;
    if (get_reg(c, R_T8) == 0) {
        set_reg(c, R_V1, *W(s + 4));
        set_reg(c, R_T9, (int32_t)get_reg(c, R_V1) < 56);
        if (get_reg(c, R_T9) != 0) {
            /* shorter than a block: all of it */
            set_reg(c, R_T1, *W(s + 32));
            ARG(2) = get_reg(c, R_T3);
            ARG(3) = 0;
            ARG(1) = get_reg(c, R_V1) - get_reg(c, R_T1);
            ARG(0) = get_reg(c, R_T4) + get_reg(c, R_T1);
            if (ARG(1) != 0) byte_loop(c, 4, 6, 7, 14, 15, ARG(1));
            set_reg(c, R_T9, 0x4C);
            stream_offset(c);
            set_reg(c, R_T8, STREAMS);
            ARG(0) = 0x38;
            set_reg(c, R_T2, ARG(0) - ARG(1));
            ARG(2) = c->lo;
            set_reg(c, R_T0, ARG(2) + STREAMS);
            *W(get_reg(c, R_T0) + 32) = 0;
            ARG(0) = get_reg(c, R_T0);
            f_089EC378(c);
            return;
        }
        ARG(0) = *W(s + 32);
        set_reg(c, R_T5, ARG(0) + 0x38);
        set_reg(c, R_T1, (int32_t)get_reg(c, R_T5) < (int32_t)get_reg(c, R_V1));
        int whole = get_reg(c, R_T1) != 0;
        set_reg(c, R_T1, get_reg(c, R_V1) - ARG(0));
        if (whole) {
            ARG(0) = get_reg(c, R_T4) + ARG(0);
            ARG(1) = get_reg(c, R_T3);
            ARG(2) = 0;
            byte_loop(c, 4, 5, 6, 7, 3, 0x38);
            ARG(0) = 0x4C;
            f_089EC0C8(c);
            return;
        }
        /* the wrap: what is left, then from the start */
        ARG(2) = get_reg(c, R_T4) + ARG(0);
        ARG(3) = 0;
        ARG(0) = get_reg(c, R_T3);
        if (get_reg(c, R_T1) != 0) byte_loop(c, 6, 4, 7, 15, 5, get_reg(c, R_T1));
        set_reg(c, R_T5, 0x4C);
        stream_offset(c);
        RETURN(STREAMS);
        set_reg(c, R_T9, 0x38);
        ARG(1) = get_reg(c, R_T3) + get_reg(c, R_T1);
        ARG(3) = get_reg(c, R_T9) - get_reg(c, R_T1);
        set_reg(c, R_T8, c->lo);
        set_reg(c, R_T3, get_reg(c, R_T8) + STREAMS);
        *W(get_reg(c, R_T3) + 32) = 0;
        ARG(0) = get_reg(c, R_T4);
        ARG(2) = 0;
        if (ARG(3) != 0) byte_loop(c, 4, 5, 6, 12, 3, ARG(3));
        ARG(3) = 0x4C;
        stream_offset(c);
        ARG(0) = STREAMS;
        set_reg(c, R_V1, 0x38);
        f_089EC314(c);
        return;
    }
    /* a looping stream of 0x70-byte blocks */
    stream_offset(c);
    set_reg(c, R_T1, STREAMS);
    set_reg(c, R_T7, c->lo);
    set_reg(c, R_V1, get_reg(c, R_T7) + STREAMS);
    ARG(0) = *W(get_reg(c, R_V1) + 4);
    ARG(1) = (int32_t)ARG(0) < 112;
    if (ARG(1) != 0) {
        set_reg(c, R_T1, *W(get_reg(c, R_V1) + 32));
        ARG(2) = get_reg(c, R_T3);
        ARG(3) = 0;
        ARG(1) = ARG(0) - get_reg(c, R_T1);
        ARG(0) = get_reg(c, R_T4) + get_reg(c, R_T1);
        if (ARG(1) != 0) byte_loop(c, 4, 6, 7, 25, 13, ARG(1));
        set_reg(c, R_V1, 0x4C);
        stream_offset(c);
        set_reg(c, R_T7, STREAMS);
        RETURN(0x70);
        set_reg(c, R_T2, RESULT - ARG(1));
        set_reg(c, R_T6, c->lo);
        set_reg(c, R_T0, get_reg(c, R_T6) + STREAMS);
        *W(get_reg(c, R_T0) + 32) = 0;
        ARG(0) = get_reg(c, R_T0);
        f_089EC540(c);
        return;
    }
    set_reg(c, R_V1, *W(get_reg(c, R_V1) + 32));
    set_reg(c, R_T9, get_reg(c, R_V1) + 0x70);
    set_reg(c, R_T8, (int32_t)get_reg(c, R_T9) < (int32_t)ARG(0));
    set_reg(c, R_T1, ARG(0) - get_reg(c, R_V1));
    if (get_reg(c, R_T8) != 0) {
        ARG(0) = get_reg(c, R_T4) + get_reg(c, R_V1);
        ARG(1) = get_reg(c, R_T3);
        ARG(2) = 0;
        byte_loop(c, 4, 5, 6, 13, 14, 0x70);
        ARG(0) = 0x4C;
        f_089EC1A8(c);
        return;
    }
    ARG(2) = get_reg(c, R_T4) + get_reg(c, R_V1);
    ARG(0) = get_reg(c, R_T3);
    ARG(3) = 0;
    if (get_reg(c, R_T1) != 0) byte_loop(c, 6, 4, 7, 5, 3, get_reg(c, R_T1));
    ARG(3) = 0x4C;
    stream_offset(c);
    ARG(0) = 0x70;
    RETURN(STREAMS);
    ARG(3) = ARG(0) - get_reg(c, R_T1);
    ARG(1) = get_reg(c, R_T3) + get_reg(c, R_T1);
    set_reg(c, R_T7, c->lo);
    set_reg(c, R_T3, get_reg(c, R_T7) + STREAMS);
    *W(get_reg(c, R_T3) + 32) = 0;
    ARG(0) = get_reg(c, R_T4);
    ARG(2) = 0;
    if (ARG(3) != 0) byte_loop(c, 4, 5, 6, 12, 24, ARG(3));
    ARG(2) = 0x4C;
    stream_offset(c);
    ARG(0) = STREAMS;
    set_reg(c, R_V1, 0x70);
    f_089EC314(c);
}
