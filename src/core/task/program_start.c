/* The program's start and end: the module's entry that starts the main thread, the main thread (its
 * arguments split, its library state built, main called), the C library's exit and the clean-up of a
 * thread's library state, the heap asking the system for its block, the wait for the disc and the
 * first load.
 *
 * Three of these are entered part-way through a PSP function (tail_heap_block, main_thread_ready,
 * main_call): they read the registers their caller left (s0 - s5, k0), so they keep working on the
 * registers on purpose. The original also calls through addresses the linker left at 0 (hooks a
 * program may provide); each sits behind a test of that address, so those paths never run and are
 * left out, apart from the one call after exit that has no test.
 * Written by reading the translations; checked by the parity scenarios (every one starts here).
 */
#include "../object/step.h"
#include "../frames.h"
#include "../guest_mem.h"
#include "../select/slot_tables.h"

#define LIB_STATE      0x08AD84DCu   /* u32: the C library's state */
#define MAIN_THREAD_NAME 0x089FD028u
#define MAIN_THREAD_ENTRY 0x088040BCu
#define HEAP_NEXT      0x08AD8FC0u   /* u32: the heap's next free place */
#define HEAP_END       0x08AD8FC8u
#define HEAP_BLOCK     0x08AD8FCCu   /* u32: the system's block */
#define DISC_CALLBACK  0x089FDFC4u
#define FIRST_ARCHIVE  (0x08A03140u + 108)
#define FIRST_LIST     14
#define TILES_KEPT_B   0x08A056D4u   /* +4 x list */
#define LOADER_DONE_B  0x08E7606Cu   /* u8 */

void f_088D7EA0(Cpu *c);   /* (on): the loader's lock */
void f_088075F8(Cpu *c);   /* (archive, 0, 0): loaded */
void f_088054F0(Cpu *c);   /* (n): a frame waited */
void f_089F7310(Cpu *c);   /* (state, block): freed */
void f_089F351C(Cpu *c);   /* (text): strlen */
void f_089F3470(Cpu *c);   /* (to, value, n): memset */
void f_089F3224(Cpu *c);   /* (routine): noted for the program's end */
void f_089FAEB0(Cpu *c);   /* (): the library's start-up */
void f_08804AF8(Cpu *c);   /* (argc, argv): main */
void f_0880416C(Cpu *c); void f_088041A4(Cpu *c); void f_089F32C8(Cpu *c);
void hle_sceKernelSetCompiledSdkVersion(Cpu *c); void hle_sceKernelSetCompilerVersion(Cpu *c);
void hle_sceKernelCreateThread(Cpu *c); void hle_sceKernelStartThread(Cpu *c);
void hle_sceUmdCheckMedium(Cpu *c); void hle_sceUmdWaitDriveStat(Cpu *c); void hle_sceUmdActivate(Cpu *c);
void hle_sceKernelDelayThread(Cpu *c); void hle_sceKernelAllocPartitionMemory(Cpu *c);
void hle_sceKernelGetBlockHeadAddr(Cpu *c); void hle_sceKernelSelfStopUnloadModule(Cpu *c);

/* ---- the module's entry and the main thread ---- */

/* (argc, argp): the module's entry: the system told the versions the program was built with, and the
   main thread made (priority 0x20, a 0x40000 stack, the user attribute) and started with the arguments.
   The three settings a program can give for these are absent here, so the defaults stand. Gives 0. */
SFA_FUNC(08804000, module_start) {
    uint32_t argc = ARG(0), argp = ARG(1);
    ARG(0) = 0x02050010u; ARG(2) = 0x02050000u; hle_sceKernelSetCompiledSdkVersion(c);
    ARG(0) = 0x00030303u; ARG(1) = 0x00030000u; hle_sceKernelSetCompilerVersion(c);
    ARG(0) = MAIN_THREAD_NAME; ARG(1) = MAIN_THREAD_ENTRY; ARG(2) = 0x20; ARG(3) = 0x00040000u;
    set_reg(c, R_T0, 0x80000000u); set_reg(c, R_T1, 0); set_reg(c, R_V1, 0);
    hle_sceKernelCreateThread(c);
    ARG(0) = RESULT; ARG(1) = argc; ARG(2) = argp; hle_sceKernelStartThread(c);
    RETURN(0);
}

/* (size, arguments): the main thread: the arguments (strings one after another, `size` bytes of them,
   at most 20) listed at the bottom of a 0x3F0 frame with a 0 after the last; a library state for the
   thread built in the frame from +0x50 (its three files' records, its name, the random numbers' seed
   and multiplier, the rest cleared); then the rest of the start (which reads the count from s4 and the
   state from s5). The thread does not return. */
SFA_FUNC(088040BC, main_thread) {
    c->r[29] -= 0x3F0;
    gaddr sp = c->r[29], state = sp + 0x50, args = ARG(1);
    int32_t size = (int32_t)ARG(0);
    *W(sp + 996) = c->r[21]; *W(sp + 992) = c->r[20]; *W(sp + 988) = c->r[19]; *W(sp + 984) = c->r[18];
    *W(sp + 980) = c->r[17]; *W(sp + 976) = c->r[16]; *W(sp + 1000) = c->r[31];
    uint32_t count = 0;
    if (size > 0) {
        gaddr at = args;
        *W(sp) = args;
        for (;;) {
            ARG(0) = at; f_089F351C(c);
            count++;
            at += RESULT + 1;
            if ((int32_t)count >= 20 || (int32_t)(at - args) >= size) break;
            *W(sp + count * 4) = at;
        }
    }
    *W(sp + (count << 2)) = 0;
    *W(state + 8) = state + 0x2C4;
    *W(state + 12) = state + 0x320;
    *W(state) = 0;
    *W(state + 4) = state + 0x268;
    *W(state + 16) = 0;
    for (uint32_t i = 0; i < 25; i++) *B(state + 0x14 + i) = 0;
    *W(state + 52) = 0x089FD034u;
    *W(state + 48) = 0;
    for (uint32_t at = 56; at <= 92; at += 4) *W(state + at) = 0;
    *B(state + 96) = 0;
    for (uint32_t i = 0; i < 0x24; i++) *B(state + 0x7C + i) = 0;
    *W(state + 168) = 1;
    *W(state + 172) = 0;
    *H(state + 176) = 0x330E; *H(state + 178) = 0xABCD; *H(state + 180) = 0x1234;
    *H(state + 182) = 0xE66D; *H(state + 184) = 0xDEEC; *H(state + 186) = 5; *H(state + 188) = 0xB;
    *W(state + 160) = 0;
    for (uint32_t at = 192; at <= 212; at += 4) *W(state + at) = 0;
    for (uint32_t at = 252; at <= 288; at += 4) *W(state + at) = 0;
    *B(state + 216) = 0;
    *B(state + 224) = 0;
    *W(state + 248) = 0;
    for (uint32_t at = 328; at <= 340; at += 4) *W(state + at) = 0;
    *W(state + 596) = 0;
    *W(state + 468) = 0;
    for (uint32_t at = 600; at <= 612; at += 4) *W(state + at) = 0;
    ARG(0) = state + 0x268; ARG(1) = 0; ARG(2) = 0x114; f_089F3470(c);
    *W(state + 892) = 0;
    c->r[20] = count; c->r[21] = state;
    f_0880416C(c);
}

/* The main thread's middle part (s4 the count, s5 the thread's library state): the state put where the
   system keeps it for the thread (+4 of k0), 0x089FAEB8 noted for the program's end, the library's
   start-up run; then main is called. */
SFA_FUNC(0880416C, main_thread_ready) {
    *W(c->r[26] + 4) = get_s(c, 5);
    ARG(0) = 0x089FAEB8u; ARG(1) = 0x08A00000u; f_089F3224(c);
    f_089FAEB0(c);
    c->r[3] = 0; set_s(c, 5, 0); ARG(2) = 0;
    ARG(0) = get_s(c, 4);
    f_088041A4(c);
}

/* The main thread's last part (s4 the count, the frame's bottom the arguments): main called and exit
   given its answer. Exit does not come back; what follows it in the original (a routine noted, a call
   through an empty hook, and main again) is kept as it stands. */
SFA_FUNC(088041A4, main_call) {
    for (;;) {
        ARG(1) = c->r[29]; f_08804AF8(c);
        ARG(0) = RESULT; f_089F32C8(c);
        f_089F3224(c);
        rt_call_indirect(c, 0);
        ARG(0) = c->r[20];
    }
}

/* ---- the C library's exit and a thread's state taken down ---- */

/* (): the library's state. */
SFA_FUNC(089F2F1C, lib_state_get) { RETURN(*W(LIB_STATE)); }

/* (state, block): a chain of blocks freed, the last first. */
SFA_FUNC(089F2F44, lib_chain_free) {
    gaddr state = ARG(0), block = ARG(1);
    if (*W(block) != 0) { ARG(0) = state; ARG(1) = *W(block); f_089F2F44(c); }
    ARG(0) = state; ARG(1) = block; f_089F7310(c);
}

static void lib_free(Cpu *c, gaddr state, gaddr block) { ARG(0) = state; ARG(1) = block; f_089F7310(c); }

/* (state): a library state other than the program's own taken down: its fifteen lists of blocks and
   their table, its blocks of routines for the program's end (but not the one inside it), the block at
   +84, and, once it was set up, its clean-up routine and the chain at +472. */
SFA_FUNC(089F2F90, lib_state_reclaim) {
    gaddr r = ARG(0);
    if (r == *W(LIB_STATE)) return;
    if (*W(r + 76) != 0) {
        for (uint32_t list = 0; list < 15; list++)
            for (gaddr block = *W(*W(r + 76) + list * 4); block != 0; ) { gaddr next = *W(block); lib_free(c, r, block); block = next; }
        lib_free(c, r, *W(r + 76));
    }
    gaddr own = r + 0x14C;
    gaddr block = *W(r + 328);
    if (block != 0)
        while (block != own) { gaddr next = *W(block); lib_free(c, r, block); block = next; }
    if (*W(r + 84) != 0) lib_free(c, r, *W(r + 84));
    if (*W(r + 56) == 0) return;
    uint32_t back = return_address(c);
    frame_alloc(c, 0x30);
    ARG(0) = r; ARG(1) = *W(r + 60); rt_call_indirect(c, ARG(1));
    frame_free(c, 0x30);
    set_return_address(c, back);
    if (*W(r + 472) != 0) { ARG(0) = r; ARG(1) = *W(r + 472); f_089F2F44(c); }
}

/* (code): the program's last step: the module stops and unloads itself. */
SFA_FUNC(08804558, program_end) {
    ARG(0) = 1; ARG(1) = 0; ARG(2) = 0; hle_sceKernelSelfStopUnloadModule(c);
}

/* (code): exit: the routines noted for the program's end run, the newest first, then the library's
   own clean-up, then the program's last step. */
SFA_FUNC(089F32C8, lib_exit) {
    uint32_t code = ARG(0), back = return_address(c);
    frame_alloc(c, 0x30);
    for (gaddr block = *W(*W(LIB_STATE) + 328); block != 0; block = *W(block))
        for (int32_t i = (int32_t)*W(block + 4) - 1; i >= 0; i--) { ARG(0) = *W(block + 8 + (uint32_t)i * 4); rt_call_indirect(c, ARG(0)); }
    ARG(0) = *W(LIB_STATE);
    ARG(1) = *W(ARG(0) + 60);
    if (ARG(1) != 0) rt_call_indirect(c, ARG(1));
    ARG(0) = code; f_08804558(c);
    frame_free(c, 0x30);
    set_return_address(c, back);
}

/* ---- the heap's block, the disc, the first load ---- */

/* A part of the heap's growing (s0 the page its state is on, s1 the size wanted of the system, s2 how
   much the caller asks for; r2 the page of the block's name): the system asked for a block of s1
   bytes; when it gives one, its start is both the heap's next free place and its start (s0 - 28732),
   its end the heap's end. Then the caller's piece taken from the next free place: -1 when there is no
   heap or it does not reach. The end of a 0x10 frame that kept s0 - s2. */
SFA_FUNC(08804660, tail_heap_block) {
    gaddr sp = c->r[29], heap_start = c->r[16] - 28732;
    ARG(0) = 2; ARG(1) = RESULT + 0xFFFFD070u; ARG(2) = 3; ARG(3) = c->r[17]; c->r[8] = 0x1000;
    hle_sceKernelAllocPartitionMemory(c);
    *W(HEAP_BLOCK) = RESULT;
    if ((int32_t)RESULT > 0) {
        ARG(0) = RESULT; hle_sceKernelGetBlockHeadAddr(c);
        *W(HEAP_END) = RESULT + c->r[17];
        *W(HEAP_NEXT) = RESULT;
        *W(heap_start) = RESULT;
    }
    c->r[3] = 0x08AE0000u;
    uint32_t start = *W(heap_start), next = *W(HEAP_NEXT), after = next + c->r[18];
    RETURN(0xFFFFFFFFu);
    if (start != 0 && after >= start && *W(HEAP_END) >= after) { RETURN(next); *W(HEAP_NEXT) = after; }
    c->r[31] = *W(sp + 12); c->r[18] = *W(sp + 8); c->r[17] = *W(sp + 4); c->r[16] = *W(sp);
    c->r[29] += 0x10;
}

/* (): the wait for the disc: until it can be made active (a millisecond between tries; with no disc
   in, the drive waited on first), and then until it is ready to read. It waits, so the frame and the
   caller's return address stay. */
SFA_FUNC(08807380, disc_wait_ready) {
    uint32_t back = return_address(c);
    frame_alloc(c, 0x20);
    for (;;) {
        hle_sceUmdCheckMedium(c);
        if (RESULT == 0) { ARG(0) = 2; hle_sceUmdWaitDriveStat(c); }
        ARG(0) = 1; ARG(1) = DISC_CALLBACK; hle_sceUmdActivate(c);
        if ((int32_t)RESULT >= 0) break;
        ARG(0) = 0x3E8; hle_sceKernelDelayThread(c);
    }
    ARG(0) = 0x20; hle_sceUmdWaitDriveStat(c);
    frame_free(c, 0x20);
    set_return_address(c, back);
}

/* (): the first load under the loader's lock: the record cleared, list 14's pictures, tiles and
   palettes put back, the first archive loaded and waited for a frame at a time, and the three slots
   loading. It waits, so the frame and the caller's return address stay. */
SFA_FUNC(08813C04, first_load_wait) {
    uint32_t back = return_address(c);
    frame_alloc(c, 0x20);
    ARG(0) = 1; f_088D7EA0(c);
    gaddr rec = 0x08E76088u + (uint32_t)*B(0x08E76084u) * 216;
    *B(rec + 202) = 0; *B(rec + 203) = 0; *H(rec + 208) = 0; *B(rec + 204) = 0;
    *W(list_pictures_at(FIRST_LIST)) = *W(list_pictures_kept_at(FIRST_LIST));
    *W(list_tiles_at(FIRST_LIST)) = *W(TILES_KEPT_B + 4 * FIRST_LIST);
    *W(list_palettes_at(FIRST_LIST)) = *W(list_palettes_kept_at(FIRST_LIST));
    ARG(0) = *W(FIRST_ARCHIVE); ARG(1) = 0; ARG(2) = 0; f_088075F8(c);
    while (*B(LOADER_DONE_B) == 0) { ARG(0) = 1; f_088054F0(c); }
    for (uint32_t slot = 0; slot < 3; slot++) *H(slot_character_live_at(slot)) = 0xFFFF;
    ARG(0) = 0; f_088D7EA0(c);
    frame_free(c, 0x20);
    set_return_address(c, back);
}

#include "../guest_mem.h"
#define REENT 0x08AD84DCu /* points at the library's state: +328 the newest block of routines to
                             run at the end (+0 the block before, +4 how many, +8.. the routines),
                             the first block inside the state at +0x14C */

void f_089F6CDC(Cpu *c);
void f_089F3224(Cpu *c); void f_089F339C(Cpu *c);





/* (routine): the routine is noted to be run at the program's end: 0, or -1 when a new block of
   32 was needed and could not be had. A 0x20 frame. */
SFA_FUNC(089F3224, lib_atexit) {
    uint32_t routine = ARG(0);
    uint32_t ra = return_address(c);
    gaddr sp = frame_alloc(c, 0x20);
    ARG(3) = 0x08AE0000u;
    gaddr state = *W(REENT);
    gaddr block = *W(state + 328);
    *W(sp + 20) = ra;
    if (block == 0) {
        block = state + 0x14C;
        *W(state + 328) = block;
    }
    ARG(1) = block;
    ARG(2) = block + 4;
    if ((int32_t)*W(block + 4) >= 32) {
        *W(sp + 16) = routine;
        ARG(0) = 0x88; f_089F339C(c);
        block = RESULT;
        ARG(1) = block;
        ARG(0) = *W(sp + 16);
        ARG(3) = 0x08AE0000u;
        if (block == 0) {
            RETURN(0xFFFFFFFFu);
            set_return_address(c, ra); frame_free(c, 0x20);
            return;
        }
        *W(block + 4) = 0;
        *W(block) = *W(*W(REENT) + 328);
        *W(*W(REENT) + 328) = block;
        ARG(2) = block + 4;
    }
    uint32_t n = *W(block + 4);
    ARG(3) = n + 1;
    c->r[8] = n << 2;
    *W(block + 4) = n + 1;
    ARG(1) = block + (n << 2);
    *W(block + (n << 2) + 8) = routine;
    RETURN(0);
    set_return_address(c, ra); frame_free(c, 0x20);
}


/* The start-up's optional hook: the routine whose address is kept at 0x089FD06C is called (the
   original first tests the address of that word, which is never zero); 0 returned. 0x10 frame,
   the return address at +0. */
SFA_FUNC(08804360, startup_hook) {
    c->r[3] = 0x08A00000u;
    frame_alloc(c, 0x10);
    ARG(0) = 0x089FD06Cu;
    frame_keep_ra(c, 0);
    ARG(0) = *W(0x089FD06Cu);
    rt_call_indirect(c, ARG(0));
    set_return_address(c, *W(frame_at(c, 0)));
    RETURN(0);
    frame_free(c, 0x10);
}



void hle_sceIoLseek(Cpu *c);

/* (tail, v0 the file, a2 / s2 the offset, s1 the whence): the file's seek (sceIoLseek, the offset's
 * high word from s2's sign) and the 0x10 frame's s0..s2 and ra restored. */
SFA_FUNC(088044B0, io_lseek_tail) {
    ARG(3) = (uint32_t)((int32_t)c->r[18] >> 31);
    ARG(0) = RESULT;
    c->r[8] = c->r[17];
    call(c, hle_sceIoLseek, 0x088044C0u);
    c->r[31] = *W(c->r[29] + 12);
    c->r[18] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[29] += 0x10;
}



void hle_sceIoRead(Cpu *c);

/* (tail, v0 the file or an error, s0 the buffer, s1 the size): the file read (sceIoRead) and its
 * result returned, or -9 when it never opened (s0, s1 and ra restored from the 0x10 frame). */
SFA_FUNC(08804748, io_read_tail) {
    c->r[3] = 0xFFFFFFF7u;
    if ((int32_t)RESULT >= 0) {
        ARG(0) = RESULT; ARG(1) = c->r[16]; ARG(2) = c->r[17];
        call(c, hle_sceIoRead, 0x08804760u);
        c->r[3] = RESULT;
    }
    c->r[31] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    RETURN(c->r[3]);
    c->r[29] += 0x10;
}



void hle_sceIoOpen(Cpu *c);

/* (tail, t5 the C open flags, t4 the access bits): the PSP open flags built (append 8 -> 0x100,
 * create 0x200, truncate 0x400, exclusive 0x800, 0x4000 -> 0x4) and the file opened (sceIoOpen
 * (name, flags, 0644)); ra restored from the 0x30 frame. */
SFA_FUNC(088043D8, io_open_tail) {
    c->r[24] = c->r[13] & 8;
    c->r[15] = c->r[12] | 0x100;
    c->r[14] = c->r[13] & 0x200;
    if (c->r[24] != 0) c->r[12] = c->r[15];
    c->r[11] = c->r[13] & 0x400;
    c->r[8] = c->r[14] | c->r[12];
    c->r[9] = c->r[13] & 0x800;
    RETURN(c->r[11] | c->r[8]);
    c->r[3] = c->r[9] | RESULT;
    c->r[10] = c->r[13] & 0x4000;
    ARG(3) = c->r[3] | 4;
    if (c->r[10] != 0) c->r[3] = ARG(3);
    ARG(2) = 0x1A4;
    ARG(1) = c->r[3];
    call(c, hle_sceIoOpen, 0x08804414u);
    c->r[31] = *W(c->r[29]);
    c->r[29] += 0x30;
}



/* An empty stub. */
SFA_FUNC(089F2F3C, stub_none_5) { (void)c; }



void f_088043D8(Cpu *c);

/* Tail of the io open: on with t4 2. */
SFA_FUNC(08804420, io_open_mode2) { c->r[12] = 2; f_088043D8(c); }



void f_089F2F3C(Cpu *c);

/* (): the word at 4, or the 0x08AD84DC one when it is clear (on through 0x089F2F3C). */
SFA_FUNC(089F2F24, lib_state_or_default) {
    RETURN(*W(4));
    if (RESULT != 0) { f_089F2F3C(c); return; }
    RETURN(*W(0x08AD84DCu));
}



void f_088043D8(Cpu *c);
void f_08804420(Cpu *c);

/* (path, flags, ...): the io open's 0x30 frame with a2..t3 kept at +24..+44 and the mode t4 by
 * the flags' low bits (0: 1, 1: 2 through 0x08804420, 2: 3, else 0), then on into 0x088043D8. */
SFA_FUNC(08804390, io_open_args) {
    c->r[29] -= 0x30;
    c->r[13] = ARG(1);
    c->r[3] = ARG(1) & 3;
    ARG(1) = 1;
    *W(c->r[29]) = c->r[31];
    c->r[12] = 0;
    for (int k = 0; k < 6; k++) *W(c->r[29] + 24 + 4 * k) = c->r[6 + k];
    if (c->r[3] == 1) { f_08804420(c); return; }
    if (c->r[3] == 0) c->r[12] = 1;
    else {
        ARG(1) = 2;
        if (c->r[3] == 2) c->r[12] = 3;
    }
    f_088043D8(c);
}



void f_089F3FF0(Cpu *c);

/* (reent, buf, fmt, ...): sprintf: a string FILE (+20 / +36 the buffer, flags 0x208, size
 * 0x7FFFFFFF) at sp + 20 for 0x089F3FF0 (reent, the FILE, fmt, the varargs at sp + 124), then
 * the end 0 written. A 0x90 frame. */
SFA_FUNC(089F313C, sprintf_r) {
    uint32_t t0 = get_reg(c, R_T0), t1 = get_reg(c, R_T1), t2 = get_reg(c, R_T2), t3 = get_reg(c, R_T3);
    frame_alloc(c, 0x90);
    uint32_t sp = frame_at(c, 0);
    *W(sp + 124) = ARG(3);
    *W(sp + 128) = t0;
    *W(sp + 132) = t1;
    *W(sp + 136) = t2;
    *W(sp + 140) = t3;
    *W(sp + 20) = ARG(1);
    *W(sp + 36) = ARG(1);
    ARG(3) = 0x208;
    ARG(1) = 0x7FFFFFFFu;
    *H(sp + 32) = 0x208;
    *W(sp + 28) = 0x7FFFFFFFu;
    ARG(3) = 0x70;
    *W(sp + 104) = ARG(0);
    *W(sp + 40) = 0x7FFFFFFFu;
    ARG(0) = sp + 0x70;
    ARG(1) = ARG(2);
    ARG(2) = ARG(0) + 0xC;
    *W(sp + 108) = return_address(c);
    ARG(0) = sp + 0x14;
    call(c, f_089F3FF0, 0x089F3198u);
    ARG(0) = *W(frame_at(c, 20));
    *B(ARG(0)) = 0;
    frame_take_ra(c, 108);
    frame_free(c, 0x90);
}


void f_08804460(Cpu *c);
void f_08804538(Cpu *c);

/* Branch pieces of the boot code's thread start: a0 set goes on at 0x08804460, else 0x08804538. */
SFA_FUNC(08804530, boot_branch_a0) {
    if (ARG(0) != 0) { f_08804460(c); return; }
    f_08804538(c);
}

/* The boot code's result (v0) as the argument of 0x08804460. */
SFA_FUNC(08804540, boot_result_on_a) { ARG(0) = RESULT; f_08804460(c); }

SFA_FUNC(08804550, boot_result_on_b) { ARG(0) = RESULT; f_08804460(c); }



void f_0880448C(Cpu *c);

/* The boot code's thread start, in its 0x10 frame (s0 the count): a negative a0 fails (-9);
 * else s1 takes the count (the compare chain of the original keeps it as it is) and it goes
 * on at 0x0880448C. */
SFA_FUNC(08804460, boot_thread_count) {
    RETURN(0xFFFFFFF7u);
    if ((int32_t)ARG(0) < 0) {
        uint32_t sp = c->r[29];
        c->r[31] = *W(sp + 12);
        c->r[18] = *W(sp + 8);
        c->r[17] = *W(sp + 4);
        c->r[16] = *W(sp);
        c->r[29] += 0x10;
        return;
    }
    int32_t n = (int32_t)c->r[16];
    ARG(2) = 1;
    c->r[17] = 1;
    if (n != 1) {
        ARG(3) = n < 2;
        c->r[8] = 2;
        c->r[17] = n < 2 ? 0 : 2;
        if (n != 0 && n != 2) c->r[17] = (uint32_t)n;
    }
    f_0880448C(c);
}



void f_08804460(Cpu *c);
void f_08804540(Cpu *c);
void f_08804748(Cpu *c);
void hle_sceKernelStderr(Cpu *c);
void hle_sceKernelStdin(Cpu *c);

/* The boot code's standard handles: stderr's id on to 0x08804460 (a0). */
SFA_FUNC(08804520, boot_stderr_on) {
    call(c, hle_sceKernelStderr, 0x08804528u);
    ARG(0) = RESULT;
    f_08804460(c);
}

/* stdin's id, then 0x08804540 passes it on. */
SFA_FUNC(08804538, boot_stdin_on) {
    call(c, hle_sceKernelStdin, 0x08804540u);
    f_08804540(c);
}

/* stderr's id for the print paths at 0x08804748 / 0x08804880. */
SFA_FUNC(0880477C, print_stderr_a) {
    call(c, hle_sceKernelStderr, 0x08804784u);
    f_08804748(c);
}



void f_08804460(Cpu *c);
void f_088044B0(Cpu *c);
void f_08804520(Cpu *c);
void f_08804530(Cpu *c);
void f_08804550(Cpu *c);
void hle_sceKernelStderr(Cpu *c);
void hle_sceKernelStdin(Cpu *c);
void hle_sceKernelStdout(Cpu *c);

/* (fd, a1, a2): the boot code's file write by descriptor: 1 is stdout (then 0x08804550), 0 /
 * negative 0x08804530, 2 stderr (0x08804520), others 0x08804460. A 0x10 frame (s0..s2, ra)
 * the paths pop. */
SFA_FUNC(08804428, boot_write_fd) {
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    int32_t fd = (int32_t)ARG(0);
    c->r[3] = 1;
    *W(sp + 8) = c->r[18];
    *W(sp) = c->r[16];
    *W(sp + 12) = c->r[31];
    *W(sp + 4) = c->r[17];
    if (fd == 1) { call(c, hle_sceKernelStdout, 0x08804550u); f_08804550(c); return; }
    c->r[3] = fd < 2;
    ARG(1) = 2;
    if (fd < 2) { f_08804530(c); return; }
    if (fd == 2) { f_08804520(c); return; }
    f_08804460(c);
}

/* (fd): a descriptor mapped to its handle (0 stdin, 1 stdout, 2 stderr, others as they are)
 * for the write at 0x088044B0 (a2 = s2). */
SFA_FUNC(0880448C, boot_fd_handle) {
    int32_t fd = (int32_t)ARG(0);
    set_reg(c, R_T1, 1);
    set_reg(c, R_T2, fd < 2);
    if (fd == 1) { call(c, hle_sceKernelStdout, 0x08804508u); }
    else {
        set_reg(c, R_T3, 2);
        if (fd < 2) {
            if (fd != 0) RETURN((uint32_t)fd);
            else { call(c, hle_sceKernelStdin, 0x088044F8u); }
        } else if (fd == 2) { call(c, hle_sceKernelStderr, 0x088044E0u); }
        else RETURN((uint32_t)fd);
    }
    ARG(2) = get_s(c, 2);
    f_088044B0(c);
}



void f_08804748(Cpu *c);
void f_0880477C(Cpu *c);
void hle_sceKernelStdin(Cpu *c);
void hle_sceKernelStdout(Cpu *c);

/* (fd, a1, a2): a file read's descriptor to handle (0 stdin, 1 stdout, 2 stderr by
 * 0x0880477C, others as they are), then the read at 0x08804748. A 0x10 frame (s0, s1, ra). */
SFA_FUNC(08804710, read_fd_handle) {
    c->r[29] -= 0x10;
    uint32_t sp = c->r[29];
    int32_t fd = (int32_t)ARG(0);
    c->r[3] = 1;
    *W(sp + 4) = c->r[17];
    *W(sp) = c->r[16];
    *W(sp + 8) = c->r[31];
    if (fd == 1) { call(c, hle_sceKernelStdout, 0x088047ACu); f_08804748(c); return; }
    c->r[3] = fd < 2;
    ARG(1) = 2;
    if (fd < 2) {
        if (fd != 0) RETURN((uint32_t)fd);
        else { call(c, hle_sceKernelStdin, 0x0880479Cu); }
        f_08804748(c);
        return;
    }
    if (fd == 2) { f_0880477C(c); return; }
    RETURN((uint32_t)fd);
    f_08804748(c);
}



void f_08807574(Cpu *c);
void f_08807EF8(Cpu *c);
void f_088080D8(Cpu *c);
void f_08808144(Cpu *c);
void f_089E0DC4(Cpu *c);
void hle_sceIoLseek(Cpu *c);

/* A whole-file read in the loader's 0x40 frame (s0 the file object, s1 the destination): the
 * size by two lseeks (to the end, back to 0, the offset pair at 0x08A03790) into +180, then
 * chunks of up to 0x8000 bytes (+164 sectors, +152 bytes) read into 0x08E76E20 by 0x088080D8
 * (a failed read goes to 0x08807574), finished by 0x08807EF8 and copied on (0x089E0DC4,
 * +140 the destination, +144 left). Then 0x08808144 and the size. */
SFA_FUNC(08807490, file_read_whole) {
    uint32_t f = c->r[16];
    ARG(0) = *W(f);
    ARG(1) = 0x08A00000u;
    c->r[19] = *W(0x08A03794u);
    c->r[18] = *W(0x08A03790u);
    c->r[8] = 2;
    ARG(3) = c->r[19];
    ARG(2) = c->r[18];
    call(c, hle_sceIoLseek, 0x088074B0u);
    ARG(0) = RESULT;
    ARG(1) = *W(f);
    *W(f + 180) = ARG(0);
    ARG(3) = c->r[19]; ARG(2) = c->r[18]; ARG(0) = ARG(1); c->r[8] = 0;
    call(c, hle_sceIoLseek, 0x088074D0u);
    ARG(0) = *W(f + 180);
    *W(f + 140) = c->r[17];
    *W(f + 144) = ARG(0);
    *W(f + 148) = (uint32_t)((int32_t)(ARG(0) + 0x7FF) >> 11);
    *W(f + 156) = 0;
    *W(f + 152) = 0;
    *W(f + 184) = 0;
    *W(f + 164) = 0;
    *W(f + 192) = 0;
    ARG(0) = *W(f + 144);
    *H(f + 210) = 0;
    if ((int32_t)ARG(0) > 0) {
        const uint32_t buf = 0x08E76E20u;
        c->r[17] = 0x8000;
        c->r[18] = 0x10;
        c->r[19] = buf;
        do {
            if ((int32_t)ARG(0) < 0x8000) {
                ARG(0) = *W(f + 148);
                ARG(1) = *W(f + 144);
                *W(f + 164) = ARG(0);
                *W(f + 152) = ARG(1);
            } else {
                *W(f + 164) = 0x10;
                *W(f + 152) = 0x8000;
            }
            ARG(0) = *W(f + 164) << 11;
            RETURN(*W(f));
            ARG(2) = ARG(0);
            ARG(0) = RESULT;
            ARG(1) = buf;
            call(c, f_088080D8, 0x0880756Cu);
            if (RESULT == 0) { f_08807574(c); return; }
            ARG(0) = RESULT; call(c, f_08807EF8, 0x08807590u);
            *W(f + 136) = buf;
            ARG(2) = *W(f + 152);
            ARG(0) = *W(f + 140);
            ARG(1) = *W(f + 136);
            *W(f + 156) = ARG(2);
            call(c, f_089E0DC4, 0x088075A8u);
            ARG(0) = *W(f + 140);
            ARG(1) = *W(f + 156);
            ARG(2) = *W(f + 144);
            ARG(0) += ARG(1);
            ARG(1) = *W(f + 156);
            *W(f + 140) = ARG(0);
            ARG(0) = ARG(2) - ARG(1);
            *W(f + 144) = ARG(0);
        } while ((int32_t)ARG(0) > 0);
    }
    ARG(0) = f; call(c, f_08808144, 0x088075D4u);
    c->r[16] = *W(f + 180);
    RETURN(c->r[16]);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[19] = *W(sp + 44);
    c->r[31] = *W(sp + 48);
    c->r[29] += 0x40;
}



void f_08807490(Cpu *c);
void f_08807EF8(Cpu *c);
void f_08807F18(Cpu *c);

/* (name, dest): a whole file into dest through the current loader slot (0x08E76084, 216-byte
 * objects from 0x08E76088): -1 while the loader is busy (0x08E76070); 0x08807F18 opens it
 * (0x08807EF8 on a failure), then the read 0x08807490 returns its size. Opens the 0x40 frame
 * (s0..s3, ra) the read keeps. */
SFA_FUNC(0880741C, file_load_whole) {
    gaddr sp = frame_alloc(c, 0x40);
    ARG(2) = *H(0x08E76068u + 8);
    *W(sp + 32) = get_s(c, 0);
    set_s(c, 0, 0xFFFFFFFFu);
    *W(sp + 36) = get_s(c, 1);
    *W(sp + 40) = get_s(c, 2);
    *W(sp + 44) = get_s(c, 3);
    *W(sp + 48) = c->r[31];
    set_s(c, 1, ARG(1));
    if (ARG(2) != 0) {
        RETURN(get_s(c, 0));
        set_s(c, 0, *W(sp + 32));
        set_s(c, 1, *W(sp + 36));
        set_s(c, 2, *W(sp + 40));
        set_s(c, 3, *W(sp + 44));
        c->r[31] = *W(sp + 48);
        frame_free(c, 0x40);
        return;
    }
    ARG(1) = ARG(0);
    uint32_t slot = *B(0x08E76084u);
    ARG(2) = slot << 5;
    set_s(c, 0, (((slot << 5) - slot) << 3) - ARG(2) + 0x08E76088u);   /* slot * 216 */
    ARG(0) = get_s(c, 0);
    call(c, f_08807F18, 0x0880747Cu);
    ARG(0) = RESULT;
    if (ARG(0) != 0) { call(c, f_08807EF8, 0x08807490u); }
    f_08807490(c);
}



/* (state): the C library's exit: the exit handler blocks (+328, each a count at +4 and the
 * handlers from +8) called last first, then the state's +60 cleanup with the state; a null
 * state is the library's own 0x08AD84DC. A 0x30 frame keeping s0..s3. */
SFA_FUNC(089F30A0, libc_run_exit_handlers) {
    gaddr sp = frame_alloc(c, 0x30);
    *W(sp + 16) = get_s(c, 0);
    *W(sp + 20) = get_s(c, 1);
    *W(sp + 24) = get_s(c, 2);
    *W(sp + 28) = get_s(c, 3);
    *W(sp + 32) = return_address(c);
    set_s(c, 0, ARG(0));
    if (ARG(0) == 0) { ARG(0) = 0x08AE0000u; set_s(c, 0, *W(0x08AD84DCu)); }
    uint32_t st = get_s(c, 0);
    for (set_s(c, 3, *W(st + 328)); get_s(c, 3) != 0; set_s(c, 3, *W(get_s(c, 3)))) {
        set_s(c, 2, *W(get_s(c, 3) + 4));
        set_s(c, 2, get_s(c, 2) - 1);
        set_s(c, 1, get_s(c, 2) << 2);
        if ((int32_t)get_s(c, 2) < 0) continue;
        set_s(c, 1, get_s(c, 1) + (get_s(c, 3)));
        do {
            ARG(0) = *W(get_s(c, 1) + 8);
            rt_call_indirect(c, ARG(0));
            set_s(c, 2, get_s(c, 2) - 1);
            set_s(c, 1, get_s(c, 1) - (4));
        } while ((int32_t)get_s(c, 2) >= 0);
    }
    ARG(0) = *W(st + 60);
    ARG(1) = ARG(0);
    if (ARG(0) != 0) { ARG(0) = st; rt_call_indirect(c, ARG(1)); }
    set_s(c, 0, *W(sp + 16));
    set_s(c, 1, *W(sp + 20));
    set_s(c, 2, *W(sp + 24));
    set_s(c, 3, *W(sp + 28));
    set_return_address(c, *W(sp + 32));
    frame_free(c, 0x30);
}


void f_08807EF8(Cpu *c);
void f_088080D8(Cpu *c);
void f_08808144(Cpu *c);
void f_089E0DC4(Cpu *c);

/* The whole-file read's loop after a direct read (its 0x40 frame: s0 the file object, s1
 * 0x8000, s2 16, s3 the buffer 0x08E76E20): +148 the sectors left less the chunk, then each
 * chunk copied on (0x089E0DC4) and the next read (0x088080D8, finished by 0x08807EF8 when it
 * hands back a wait) until +144 is used up; then 0x08808144 and the size (+180). */
SFA_FUNC(08807574, file_read_rest) {
    uint32_t f = c->r[16];
    goto direct;
    for (;;) {
        if ((int32_t)ARG(0) < (int32_t)c->r[17]) {
            ARG(0) = *W(f + 148);
            ARG(1) = *W(f + 144);
            *W(f + 164) = ARG(0);
            *W(f + 152) = ARG(1);
        } else {
            *W(f + 164) = c->r[18];
            *W(f + 152) = c->r[17];
        }
        ARG(0) = *W(f + 164) << 11;
        RETURN(*W(f));
        ARG(2) = ARG(0);
        ARG(0) = RESULT;
        ARG(1) = c->r[19];
        call(c, f_088080D8, 0x0880756Cu);
        if (RESULT != 0) { ARG(0) = RESULT; call(c, f_08807EF8, 0x08807590u); }
        else {
direct:
            ARG(0) = *W(f + 148);
            ARG(1) = *W(f + 164);
            ARG(0) -= ARG(1);
            *W(f + 148) = ARG(0);
        }
        *W(f + 136) = c->r[19];
        ARG(2) = *W(f + 152);
        ARG(0) = *W(f + 140);
        ARG(1) = *W(f + 136);
        *W(f + 156) = ARG(2);
        call(c, f_089E0DC4, 0x088075A8u);
        ARG(0) = *W(f + 140);
        ARG(1) = *W(f + 156);
        ARG(2) = *W(f + 144);
        ARG(0) += ARG(1);
        ARG(1) = *W(f + 156);
        *W(f + 140) = ARG(0);
        ARG(0) = ARG(2) - ARG(1);
        *W(f + 144) = ARG(0);
        if ((int32_t)ARG(0) <= 0) break;
    }
    ARG(0) = f; call(c, f_08808144, 0x088075D4u);
    c->r[16] = *W(f + 180);
    RETURN(c->r[16]);
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 32);
    c->r[17] = *W(sp + 36);
    c->r[18] = *W(sp + 40);
    c->r[19] = *W(sp + 44);
    c->r[31] = *W(sp + 48);
    c->r[29] += 0x40;
}

