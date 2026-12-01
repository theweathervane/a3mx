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
    c->r[8] = 0x80000000u; c->r[9] = 0; c->r[3] = 0;
    hle_sceKernelCreateThread(c);
    ARG(0) = c->r[2]; ARG(1) = argc; ARG(2) = argp; hle_sceKernelStartThread(c);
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
            at += c->r[2] + 1;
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
    *W(c->r[26] + 4) = c->r[21];
    ARG(0) = 0x089FAEB8u; ARG(1) = 0x08A00000u; f_089F3224(c);
    f_089FAEB0(c);
    c->r[3] = 0; c->r[21] = 0; c->r[6] = 0;
    ARG(0) = c->r[20];
    f_088041A4(c);
}

/* The main thread's last part (s4 the count, the frame's bottom the arguments): main called and exit
   given its answer. Exit does not come back; what follows it in the original (a routine noted, a call
   through an empty hook, and main again) is kept as it stands. */
SFA_FUNC(088041A4, main_call) {
    for (;;) {
        ARG(1) = c->r[29]; f_08804AF8(c);
        ARG(0) = c->r[2]; f_089F32C8(c);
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
    uint32_t back = c->r[31];
    c->r[29] -= 0x30;
    ARG(0) = r; ARG(1) = *W(r + 60); rt_call_indirect(c, ARG(1));
    c->r[29] += 0x30;
    c->r[31] = back;
    if (*W(r + 472) != 0) { ARG(0) = r; ARG(1) = *W(r + 472); f_089F2F44(c); }
}

/* (code): the program's last step: the module stops and unloads itself. */
SFA_FUNC(08804558, program_end) {
    ARG(0) = 1; ARG(1) = 0; ARG(2) = 0; hle_sceKernelSelfStopUnloadModule(c);
}

/* (code): exit: the routines noted for the program's end run, the newest first, then the library's
   own clean-up, then the program's last step. */
SFA_FUNC(089F32C8, lib_exit) {
    uint32_t code = ARG(0), back = c->r[31];
    c->r[29] -= 0x30;
    for (gaddr block = *W(*W(LIB_STATE) + 328); block != 0; block = *W(block))
        for (int32_t i = (int32_t)*W(block + 4) - 1; i >= 0; i--) { ARG(0) = *W(block + 8 + (uint32_t)i * 4); rt_call_indirect(c, ARG(0)); }
    ARG(0) = *W(LIB_STATE);
    ARG(1) = *W(ARG(0) + 60);
    if (ARG(1) != 0) rt_call_indirect(c, ARG(1));
    ARG(0) = code; f_08804558(c);
    c->r[29] += 0x30;
    c->r[31] = back;
}

/* ---- the heap's block, the disc, the first load ---- */

/* A part of the heap's growing (s0 the page its state is on, s1 the size wanted of the system, s2 how
   much the caller asks for; r2 the page of the block's name): the system asked for a block of s1
   bytes; when it gives one, its start is both the heap's next free place and its start (s0 - 28732),
   its end the heap's end. Then the caller's piece taken from the next free place: -1 when there is no
   heap or it does not reach. The end of a 0x10 frame that kept s0 - s2. */
SFA_FUNC(08804660, tail_heap_block) {
    gaddr sp = c->r[29], heap_start = c->r[16] - 28732;
    ARG(0) = 2; ARG(1) = c->r[2] + 0xFFFFD070u; ARG(2) = 3; ARG(3) = c->r[17]; c->r[8] = 0x1000;
    hle_sceKernelAllocPartitionMemory(c);
    *W(HEAP_BLOCK) = c->r[2];
    if ((int32_t)c->r[2] > 0) {
        ARG(0) = c->r[2]; hle_sceKernelGetBlockHeadAddr(c);
        *W(HEAP_END) = c->r[2] + c->r[17];
        *W(HEAP_NEXT) = c->r[2];
        *W(heap_start) = c->r[2];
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
    uint32_t back = c->r[31];
    c->r[29] -= 0x20;
    for (;;) {
        hle_sceUmdCheckMedium(c);
        if (c->r[2] == 0) { ARG(0) = 2; hle_sceUmdWaitDriveStat(c); }
        ARG(0) = 1; ARG(1) = DISC_CALLBACK; hle_sceUmdActivate(c);
        if ((int32_t)c->r[2] >= 0) break;
        ARG(0) = 0x3E8; hle_sceKernelDelayThread(c);
    }
    ARG(0) = 0x20; hle_sceUmdWaitDriveStat(c);
    c->r[29] += 0x20;
    c->r[31] = back;
}

/* (): the first load under the loader's lock: the record cleared, list 14's pictures, tiles and
   palettes put back, the first archive loaded and waited for a frame at a time, and the three slots
   loading. It waits, so the frame and the caller's return address stay. */
SFA_FUNC(08813C04, first_load_wait) {
    uint32_t back = c->r[31];
    c->r[29] -= 0x20;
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
    c->r[29] += 0x20;
    c->r[31] = back;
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
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    gaddr sp = c->r[29];
    c->r[7] = 0x08AE0000u;
    gaddr state = *W(REENT);
    gaddr block = *W(state + 328);
    *W(sp + 20) = ra;
    if (block == 0) {
        block = state + 0x14C;
        *W(state + 328) = block;
    }
    ARG(1) = block;
    c->r[6] = block + 4;
    if ((int32_t)*W(block + 4) >= 32) {
        *W(sp + 16) = routine;
        ARG(0) = 0x88; f_089F339C(c);
        block = c->r[2];
        ARG(1) = block;
        ARG(0) = *W(sp + 16);
        c->r[7] = 0x08AE0000u;
        if (block == 0) {
            c->r[2] = 0xFFFFFFFFu;
            c->r[31] = ra; c->r[29] += 0x20;
            return;
        }
        *W(block + 4) = 0;
        *W(block) = *W(*W(REENT) + 328);
        *W(*W(REENT) + 328) = block;
        c->r[6] = block + 4;
    }
    uint32_t n = *W(block + 4);
    c->r[7] = n + 1;
    c->r[8] = n << 2;
    *W(block + 4) = n + 1;
    ARG(1) = block + (n << 2);
    *W(block + (n << 2) + 8) = routine;
    c->r[2] = 0;
    c->r[31] = ra; c->r[29] += 0x20;
}


/* The start-up's optional hook: the routine whose address is kept at 0x089FD06C is called (the
   original first tests the address of that word, which is never zero); 0 returned. 0x10 frame,
   the return address at +0. */
SFA_FUNC(08804360, startup_hook) {
    c->r[3] = 0x08A00000u;
    c->r[29] -= 0x10;
    ARG(0) = 0x089FD06Cu;
    *W(c->r[29]) = c->r[31];
    ARG(0) = *W(0x089FD06Cu);
    rt_call_indirect(c, ARG(0));
    c->r[31] = *W(c->r[29]);
    c->r[2] = 0;
    c->r[29] += 0x10;
}



void hle_sceIoLseek(Cpu *c);

/* (tail, v0 the file, a2 / s2 the offset, s1 the whence): the file's seek (sceIoLseek, the offset's
 * high word from s2's sign) and the 0x10 frame's s0..s2 and ra restored. */
SFA_FUNC(088044B0, io_lseek_tail) {
    c->r[7] = (uint32_t)((int32_t)c->r[18] >> 31);
    ARG(0) = c->r[2];
    c->r[8] = c->r[17];
    hle_sceIoLseek(c);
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
    if ((int32_t)c->r[2] >= 0) {
        ARG(0) = c->r[2]; c->r[5] = c->r[16]; c->r[6] = c->r[17];
        hle_sceIoRead(c);
        c->r[3] = c->r[2];
    }
    c->r[31] = *W(c->r[29] + 8);
    c->r[17] = *W(c->r[29] + 4);
    c->r[16] = *W(c->r[29]);
    c->r[2] = c->r[3];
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
    c->r[2] = c->r[11] | c->r[8];
    c->r[3] = c->r[9] | c->r[2];
    c->r[10] = c->r[13] & 0x4000;
    c->r[7] = c->r[3] | 4;
    if (c->r[10] != 0) c->r[3] = c->r[7];
    c->r[6] = 0x1A4;
    c->r[5] = c->r[3];
    hle_sceIoOpen(c);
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
    c->r[2] = *W(4);
    if (c->r[2] != 0) { f_089F2F3C(c); return; }
    c->r[2] = *W(0x08AD84DCu);
}

