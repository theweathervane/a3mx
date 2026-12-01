/* The sound library's side of the system: the sound core's voices and reverb behind their guard, the
 * output channels, the sound driver's buffer and its thread's flag, and the ATRAC3 handle.
 *
 * Every call into the sound core (SAS) first checks it is started: while it is not, the answer is
 * SAS_DOWN.
 * Written by reading the translations; checked against them by the snapshot test.
 */
#include "../object/step.h"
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
    c->r[2] = 0;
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
    *W(SOUND_BUFFER) = c->r[2];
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
    ARG(0) = SAS; ARG(1) = voice; ARG(2) = data; ARG(3) = size; c->r[8] = loop; hle___sceSasSetVoice(c);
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
    uint32_t back = c->r[31];
    c->r[29] -= 0x10;
    ARG(0) = *W(CHANNELS + (i << 2)); hle_sceAudioOutputPannedBlocking(c);
    c->r[29] += 0x10;
    c->r[31] = back;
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
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    *W(sp + 4) = c->r[17];
    c->r[17] = 0x08E70000u;
    ARG(2) = *W(SAS_UP);
    *W(sp + 16) = c->r[31];
    ARG(1) = a;
    c->r[3] = 0x80420101u;
    *W(sp + 12) = c->r[19]; *W(sp + 8) = c->r[18]; *W(sp) = c->r[16];
    if (ARG(2) == 0) {
        c->r[18] = 0x08E70000u;
        ARG(0) = SAS; ARG(2) = 0x20; ARG(3) = 0; c->r[8] = 0xAC44;
        hle___sceSasInit(c);
        c->r[3] = c->r[2];
        if (c->r[2] == 0) {
            c->r[16] = 0;
            c->r[19] = c->r[17];
            ARG(0) = 1;
            f_089ECA14(c);
            return;
        }
    }
    c->r[31] = *W(sp + 16);
    c->r[19] = *W(sp + 12);
    c->r[18] = *W(sp + 8);
    c->r[17] = *W(sp + 4);
    c->r[16] = *W(sp);
    c->r[2] = c->r[3];
    c->r[29] += 0x20;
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
    ARG(0) = SAS; ARG(1) = voice; ARG(2) = left; ARG(3) = right; c->r[8] = a; c->r[9] = b; hle___sceSasSetVolume(c);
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
    c->r[2] = 0x80440000u;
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
    *W(OUT_MAIN) = c->r[2];
    c->r[3] = 0x80440001u;
    if ((int32_t)c->r[2] < 0) { f_089EAC54(c); return; }
    c->r[16] = 0x08E70000u;
    ARG(0) = 0xFFFFFFFFu; ARG(1) = 0x100; ARG(2) = 0; hle_sceAudioChReserve(c);
    *W(OUT_EXTRA) = c->r[2];
    c->r[18] = OUT_EXTRA;
    if ((int32_t)c->r[2] < 0) { ARG(0) = *W(OUT_MAIN); f_089EAC88(c); return; }
    ARG(0) = 0xFFFFFFFFu; ARG(1) = 0x100; ARG(2) = 0; hle_sceAudioChReserve(c);
    *W(OUT_EXTRA + 4) = c->r[2];
    if ((int32_t)c->r[2] < 0) {
        ARG(0) = *W(OUT_MAIN); hle_sceAudioChRelease(c);
        ARG(0) = *W(OUT_EXTRA);
        f_089EAC88(c);
        return;
    }
    ARG(0) = 0xFFFFFFFFu; ARG(1) = 0x100; ARG(2) = 0; hle_sceAudioChReserve(c);
    *W(OUT_EXTRA + 8) = c->r[2];
    if ((int32_t)c->r[2] < 0) {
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
    c->r[29] -= 0x10;
    gaddr sp = c->r[29];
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
    c->r[2] = ARG(0);
    c->r[16] = s0; c->r[17] = s1; c->r[31] = ra; c->r[29] += 0x10;
}

/* The sound core's started flag is cleared: 0, or 0x80420100 when it was not started. */
SFA_FUNC(089ED080, sound_core_stop) {
    ARG(1) = 0x08E70000u;
    c->r[3] = 0x80420000u;
    c->r[6] = 1;
    ARG(0) = 0x80420100u;
    if (*W(0x08E73000u) == 1) {
        *W(0x08E73000u) = 0;
        ARG(0) = 0;
    }
    c->r[2] = ARG(0);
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
    c->r[2] = 0;
    c->r[29] += 0x20;
}


/* Tails of the channel release: 0. */
SFA_FUNC(089EAF58, channel_release_zero_a) { c->r[3] = 0; c->r[2] = 0; }

SFA_FUNC(089EB208, channel_release_zero_b) { ARG(3) = 0; c->r[2] = 0; }

SFA_FUNC(089EB328, channel_release_zero_c) { ARG(3) = 0; c->r[2] = 0; }

SFA_FUNC(089EB3C4, channel_release_zero_d) { c->r[3] = 0; c->r[2] = 0; }

/* Tails of the channel rest. */
SFA_FUNC(089EBE28, channel_rest_end) {
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[29] += 0x10;
}

SFA_FUNC(089EC0E0, channel_rest_32_v1) { *W(c->r[2] + 32) = c->r[3]; }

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
    c->r[2] = 0;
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
    c->r[2] = 0x80440000u;
    ARG(1) = ARG(0) < 8;
    c->r[3] = 0x80440005u;
    if (ARG(1) != 0) {
        int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        c->r[3] = 0x08E72AE4u;
        ARG(1) = c->lo;
        ARG(0) = ARG(1) + c->r[3];
        c->r[3] = *W(ARG(0) + 28);
    }
    c->r[2] = c->r[3];
}



/* (ch): channel ch (under 8) of the 0x08E72AE4 table taken (+28 1) when free: 0, else
 * 0x80440005. */
SFA_FUNC(089EB7C0, channel_take) {
    c->r[2] = 0x80440000u;
    c->r[3] = ARG(0) < 8;
    ARG(1) = 0x80440005u;
    if (c->r[3] != 0) {
        c->r[3] = 0x4C;
        int64_t m = (int64_t)(int32_t)ARG(0) * 0x4C;
        c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
        ARG(0) = 0x08E72AE4u;
        ARG(3) = c->lo;
        c->r[3] = ARG(3) + ARG(0);
        ARG(2) = *W(c->r[3] + 28);
        if (ARG(2) == 0) {
            ARG(1) = 0;
            *W(c->r[3] + 28) = 1;
        }
    }
    c->r[2] = ARG(1);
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
    c->r[2] = r;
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
    c->r[2] = r;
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
    c->r[2] = r;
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
    c->r[2] = r;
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
    c->r[2] = ARG(2) + c->r[14];
    c->r[8] = *W(c->r[2] + 32);
    c->r[3] = c->r[8] + 0x38;
    f_089EC0E0(c);
}

SFA_FUNC(089EC1A8, channel_rest_next_70) {
    int64_t m = (int64_t)(int32_t)c->r[8] * (int32_t)ARG(0);
    c->lo = (uint32_t)m; c->hi = (uint32_t)(m >> 32);
    c->r[24] = c->r[10] + 0x2AE4;
    ARG(1) = c->lo;
    c->r[2] = ARG(1) + c->r[24];
    c->r[8] = *W(c->r[2] + 32);
    c->r[3] = c->r[8] + 0x70;
    f_089EC0E0(c);
}

SFA_FUNC(089EC314, channel_rest_next_lo) {
    c->r[2] = c->lo;
    c->r[3] = c->r[3] - c->r[9];
    c->r[2] = c->r[2] + ARG(0);
    f_089EC0E0(c);
}

