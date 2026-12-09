/* The snapshot test: decompiled functions that no scenario reaches, checked against their
 * originals from a real game state.
 *
 *     a3mx --work work --headless --snaptest SNAP LIST [N]
 *
 * SNAP is user RAM saved by --snap FRAME:FILE during a run. LIST names the functions (hex
 * addresses, one per line; anything after '#' is ignored). Each is run N times (default 200): the
 * memory is put back to SNAP, the registers are random and the arguments are drawn from what the
 * snapshot holds (its pointers, sometimes with a small offset, small numbers, random words); the
 * translated original runs, then, from the same start, the hand-written function. User RAM, the
 * scratchpad and VRAM and the saved registers (s0..s8, sp, ra, f20..f31) must come out the same.
 * Differences in the result registers (v0, v1, f0: a function that returns nothing leaves scratch
 * there) and in the other registers are counted, not failed, and the first one in v0/v1/f0 is
 * logged as a "snaptest note" line, to be read against what the function returns.
 *
 * A case that stops the original (a call to an address that is no function, a switch to no
 * case, a call into the OS) is skipped, as is one whose original run does not repeat (run twice);
 * one that stops only the hand-written function fails.
 * Functions whose calls reach the OS (hle_) should be left out of LIST. A function that does not
 * come back within 10 seconds ends the run with exit code 3 and a "snaptest HANG" line, so a
 * script can go on with the rest; one that crashes the program, with exit code 4 and "snaptest
 * CRASH". Differences in the stack below sp (the frames of the function and its callees: leftover
 * values, saved registers) are counted, not failed: parity does not see them either. With
 * A3MX_SNAP_STRICT=1 in the environment they fail too ("the stack below sp differs"): what a routine
 * leaves there (a return address it set before a call, registers a callee saved) can be read later by
 * the code around it, and the readability pass's third part checks every rewrite this way.
 *
 * What it cannot see: writes outside the areas, and paths no random start takes. It is a
 * check by sampling, next to reading the code against the original.
 *
 * IGNORED below names the few functions for which one scratch register is left out of the
 * comparison (results and other registers), each with its reason; for every other function, and
 * for every other register of these, the test is as strict as above. Their "ok" line says so.
 */
#include "decomp.h"
#include "rt.h"
#include <setjmp.h>
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#include <time.h>
#ifdef _WIN32
#include <windows.h>
#else
#include <pthread.h>
#include <unistd.h>
#endif

typedef struct { uint32_t addr; const char *name; const char *file; uint64_t *calls; } DecompEntry;
extern const DecompEntry decomp_table[];
extern const unsigned decomp_count;
extern const FuncEntry rt_func_table[];
extern const unsigned rt_func_count;
void decomp_set_original_one(uint32_t addr);   /* decomp.c: 0 for none */
void rt_log_flush(void);                       /* platform/main.c */

jmp_buf *rt_fatal_trap;   /* platform/main.c: rt_fatal and calls into the OS jump here while set */

typedef struct { uint32_t lo, size; } Area;
static const Area AREAS[] = {
    { USER_LO, USER_HI - USER_LO },   /* user RAM */
    { 0x00000000u, 0x10000u },        /* below the scratchpad: where small bad pointers land */
    { 0x00010000u, 0x4000u },         /* scratchpad */
    { 0x04000000u, 0x200000u },       /* VRAM */
};
#define NAREAS (sizeof AREAS / sizeof AREAS[0])
static uint8_t *base[NAREAS], *after_orig[NAREAS];   /* the snapshot; the original's result (dirty pages only) */
#define PAGE 4096u
static uint8_t *dirty_orig[NAREAS], *dirty_now[NAREAS];   /* per page: changed by the original / this run */

static uint8_t *page(size_t k, uint32_t i) { return HOST(AREAS[k].lo + i * PAGE); }
/* Which pages the last run changed (against the snapshot). */
static void scan(uint8_t **dirty) {
    for (size_t k = 0; k < NAREAS; k++)
        for (uint32_t i = 0; i < AREAS[k].size / PAGE; i++)
            dirty[k][i] = memcmp(page(k, i), base[k] + i * PAGE, PAGE) != 0;
}
/* Those pages back as in the snapshot. */
static void restore(uint8_t **dirty) {
    for (size_t k = 0; k < NAREAS; k++)
        for (uint32_t i = 0; i < AREAS[k].size / PAGE; i++)
            if (dirty[k][i]) memcpy(page(k, i), base[k] + i * PAGE, PAGE);
}
static void keep_orig(void) {
    for (size_t k = 0; k < NAREAS; k++)
        for (uint32_t i = 0; i < AREAS[k].size / PAGE; i++)
            if (dirty_orig[k][i]) memcpy(after_orig[k] + i * PAGE, page(k, i), PAGE);
}
/* The first byte that differs from what the original left, as a game address, or 0; the stack
   below `sp` (the frames of the function and its callees) is left to `stack`, set when it differs. */
static int strict;                              /* A3MX_SNAP_STRICT: the stack below sp must match too */
static uint32_t stack_at; static uint8_t stack_want;   /* its first difference */
static uint32_t areas_diff(uint32_t sp, int *stack, uint8_t *want_byte) {
    const uint32_t frames = sp - 0x10000u;
    *stack = 0;
    for (size_t k = 0; k < NAREAS; k++)
        for (uint32_t i = 0; i < AREAS[k].size / PAGE; i++) {
            if (!dirty_orig[k][i] && !dirty_now[k][i]) continue;
            const uint8_t *want = (dirty_orig[k][i] ? after_orig[k] : base[k]) + i * PAGE, *now = page(k, i);
            for (uint32_t j = 0; j < PAGE; j++) {
                if (now[j] == want[j]) continue;
                uint32_t addr = AREAS[k].lo + i * PAGE + j;
                if (addr - frames < 0x10000u) {
                    if (!*stack) { stack_at = addr; stack_want = want[j]; }
                    *stack = 1; continue;
                }
                *want_byte = want[j];
                return addr;
            }
        }
    return 0;
}

typedef struct { uint32_t s; } Rng;
static uint32_t rnd(Rng *r) { uint32_t x = r->s; x ^= x << 13; x ^= x >> 17; x ^= x << 5; return r->s = x; }

static uint32_t *pool; static uint32_t npool;   /* words of the snapshot that point into user RAM */

static uint32_t some_arg(Rng *r) {
    uint32_t k = rnd(r) % 100;
    if (k < 40 && npool) return pool[rnd(r) % npool];
    if (k < 55 && npool) return pool[rnd(r) % npool] + (rnd(r) % 0x100) * 4;
    if (k < 80) return rnd(r) % 32;
    if (k < 90) return (uint32_t)-(int32_t)(rnd(r) % 8 + 1);
    return rnd(r);
}

static GuestFn find_fn(uint32_t addr) {
    unsigned lo = 0, hi = rt_func_count;
    while (lo < hi) { unsigned mid = (lo + hi) / 2; if (rt_func_table[mid].addr < addr) lo = mid + 1; else hi = mid; }
    return lo < rt_func_count && rt_func_table[lo].addr == addr ? rt_func_table[lo].fn : NULL;
}
static const char *decomp_name(uint32_t addr) {
    for (unsigned i = 0; i < decomp_count; i++) if (decomp_table[i].addr == addr) return decomp_table[i].name;
    return NULL;
}

/* ---- the watchdog: a function that does not come back ends the run ---- */
static volatile uint32_t wd_tick, wd_addr; static volatile int wd_case;
#ifdef _WIN32
static DWORD WINAPI watchdog(LPVOID p)
#else
static void *watchdog(void *p)
#endif
{
    (void)p;
    uint32_t last = (uint32_t)-1; int still = 0;
    for (;;) {
#ifdef _WIN32
        Sleep(500);
#else
        usleep(500000);
#endif
        uint32_t t = wd_tick;
        if (t != last) { last = t; still = 0; continue; }
        if (++still >= 20) {
            rt_log("snaptest HANG %08X case %d", wd_addr, wd_case);
            rt_log_flush(); fflush(stdout);
            _exit(3);
        }
    }
#ifndef _WIN32
    return NULL;
#endif
}

#ifdef _WIN32
/* A bad guest address (a random pointer past guest RAM) stops that run as a stop would: the
   exception handler sends the thread here, out of the handler, and it jumps back to the test. */
static volatile int crashed;
__attribute__((force_align_arg_pointer)) static void crash_back(void) { crashed = 1; longjmp(*rt_fatal_trap, 1); }
static LONG WINAPI on_crash(EXCEPTION_POINTERS *e) {
    DWORD code = e->ExceptionRecord->ExceptionCode;
    if (code != EXCEPTION_ACCESS_VIOLATION && code != EXCEPTION_STACK_OVERFLOW && code != EXCEPTION_INT_DIVIDE_BY_ZERO
        && code != EXCEPTION_ILLEGAL_INSTRUCTION) return EXCEPTION_CONTINUE_SEARCH;
    if (rt_fatal_trap && code != EXCEPTION_STACK_OVERFLOW) {
        /* as if the faulting instruction had called crash_back: its return address the faulting one, so
           longjmp's unwinding finds the faulting function's frame where it is (crash_back aligns its own) */
        e->ContextRecord->Rsp -= 8;
        *(DWORD64 *)(uintptr_t)e->ContextRecord->Rsp = e->ContextRecord->Rip;
        e->ContextRecord->Rip = (DWORD64)(uintptr_t)crash_back;
        return EXCEPTION_CONTINUE_EXECUTION;
    }
    rt_log("snaptest CRASH %08X case %d (exception %08lX)", wd_addr, wd_case, (unsigned long)e->ExceptionRecord->ExceptionCode);
    rt_log_flush(); fflush(stdout);
    _exit(4);
}
#endif

static const int SAVED[] = { 16, 17, 18, 19, 20, 21, 22, 23, 29, 30, 31 };

/* Scratch registers not compared for these functions (the readability pass). Each group says why; a
   function goes on only when the rest of its snapshot (memory, saved registers, results and every
   other register) is unchanged against the build before it. */
#define IGNORE_V1 (1u << 3)
#define IGNORE_T0_T3 (0xFu << 8)   /* t0 - t3, r8 - r11 */
typedef struct { uint32_t addr; uint32_t regs; } Ignored;
static const Ignored IGNORED[] = {
    /* 0.315.0: v1, the second result register, is left set as scratch by these PSP routines, and
       nothing reads it: no caller after the return, no callee or tail (liveness over the whole
       original program, fifth readable pass check6.py with live9.pkl). The C keeps that value in a
       local or drops it, so the v1 it leaves differs from the original's. */
    { 0x0882EBB0u, IGNORE_V1 },   /* opponents_list */
    { 0x0883296Cu, IGNORE_V1 },   /* time_text */
    { 0x089E8290u, IGNORE_V1 },   /* record_72_set_24 */
    { 0x089EA17Cu, IGNORE_V1 },   /* list_material */
    { 0x089EAB00u, IGNORE_V1 },   /* word_8e69c38_flip */
    { 0x089EAB14u, IGNORE_V1 },   /* three_words_1c48 */
    { 0x089EAB30u, IGNORE_V1 },   /* two_words_1c4c */
    { 0x089EAF18u, IGNORE_V1 },   /* channel_steps_get */
    { 0x089EAF58u, IGNORE_V1 },   /* channel_release_zero_a */
    { 0x089EB3C4u, IGNORE_V1 },   /* channel_release_zero_d */
    { 0x089ED080u, IGNORE_V1 },   /* sound_core_stop */
    { 0x089EDC04u, IGNORE_V1 },   /* table_4084_set */
    { 0x089EDC1Cu, IGNORE_V1 },   /* channel_value_get */
    { 0x089F1910u, IGNORE_V1 },   /* tail_copy_two_words */
    { 0x089F1974u, IGNORE_V1 },   /* tail_f1974 */
    { 0x089F2898u, IGNORE_V1 },   /* voice_reset */
    { 0x089FBBC8u, IGNORE_V1 },   /* float_unpack */
    { 0x089FBF64u, IGNORE_V1 },   /* double_unpack */
    { 0x089FC1E4u, IGNORE_V1 },   /* float_pack */
    { 0x089FC208u, IGNORE_V1 },   /* tail_float_pack */
    { 0x089FC2A0u, IGNORE_V1 },   /* tail_float_small_round */
    { 0x089FC2B8u, IGNORE_V1 },   /* tail_float_small_exponent */
    /* 0.316.0: t0 - t3 (r8 - r11, the PSP ABI's fifth to eighth arguments) are left set as scratch by
       these PSP routines, and nothing reads them: no caller after the return and no callee, with the
       calls through pointers whose targets are unknown read as the ABI has them (a callee reads only
       the t-registers its caller set for that call, none after it returns: fifth readable pass
       live4.py, then check6.py). The C keeps the values in locals, so the t0 - t3 it leaves differ. */
    { 0x0883465Cu, IGNORE_T0_T3 },   /* player_joins */
    { 0x08888CC0u, IGNORE_T0_T3 },   /* config_green_bar */
    { 0x088A2AF4u, IGNORE_T0_T3 },   /* round_colour_pick */
    { 0x088CF630u, IGNORE_T0_T3 },   /* bar_colours_by_slot */
    { 0x088D32F4u, IGNORE_T0_T3 },   /* grab_check_3bf0_aae8 */
    { 0x088D6688u, IGNORE_T0_T3 },   /* store_record_slot */
    { 0x088EAAD4u, IGNORE_T0_T3 },   /* cell_glow_set */
    { 0x0893C88Cu, IGNORE_T0_T3 },   /* pick_move_40 */
    { 0x0894A830u, IGNORE_T0_T3 },   /* dodge_or_jump_back */
    { 0x0894BC80u, IGNORE_T0_T3 },   /* jump_arc_pick */
    { 0x0894BED0u, IGNORE_T0_T3 },   /* hop_arc_pick */
    { 0x08951D28u, IGNORE_T0_T3 },   /* script_next_175c */
    { 0x08986CE0u, IGNORE_T0_T3 },   /* home_to_owner */
    /* 0.317.0, the 9 Dec extension: the same reading of t0 - t3, with the pointer tables resolved since
       (live9.pkl: object_draw's table, the object-list loops, the fighter routine table), frees these. */
    { 0x08923F70u, IGNORE_T0_T3 },   /* order_four_sides */
    { 0x08928D8Cu, IGNORE_T0_T3 },   /* launch_steps */
    { 0x0893B830u, IGNORE_T0_T3 },   /* child_shot_start */
    { 0x089AF268u, IGNORE_T0_T3 },   /* child_launch_start */
    { 0x089D8D40u, IGNORE_T0_T3 },   /* effect_on_parent_frame */
    { 0x089DB494u, IGNORE_T0_T3 },   /* move_in_bounds */
};
static uint32_t ignored_regs(uint32_t addr) {
    for (size_t k = 0; k < sizeof IGNORED / sizeof IGNORED[0]; k++) if (IGNORED[k].addr == addr) return IGNORED[k].regs;
    return 0;
}

/* One run from `start`: 0 when it came back, 1 when it stopped (rt_fatal or the OS). */
static int run(GuestFn fn, const Cpu *start, Cpu *out) {
    jmp_buf jb; jmp_buf *volatile was = rt_fatal_trap;
    *out = *start;
    if (setjmp(jb)) { rt_fatal_trap = was; return 1; }
    rt_fatal_trap = &jb;
    fn(out);
    rt_fatal_trap = was;
    return 0;
}

int decomp_snaptest(const char *snap, const char *list, int iterations) {
    const char *st = getenv("A3MX_SNAP_STRICT");
    strict = st && *st && *st != '0';
    if (strict) rt_log("snaptest: strict (the stack below sp must match too)");
    FILE *f = fopen(snap, "rb");
    if (!f) { rt_log("snaptest: cannot read %s", snap); return 1; }
    size_t got = fread(HOST(USER_LO), 1, USER_HI - USER_LO, f);
    fclose(f);
    if (got != USER_HI - USER_LO) { rt_log("snaptest: %s is not a user RAM snapshot", snap); return 1; }
    for (size_t k = 0; k < NAREAS; k++) {
        base[k] = malloc(AREAS[k].size); after_orig[k] = malloc(AREAS[k].size);
        dirty_orig[k] = calloc(AREAS[k].size / PAGE, 1); dirty_now[k] = calloc(AREAS[k].size / PAGE, 1);
        if (!base[k] || !after_orig[k] || !dirty_orig[k] || !dirty_now[k]) { rt_log("snaptest: out of memory"); return 1; }
        memcpy(base[k], HOST(AREAS[k].lo), AREAS[k].size);
    }
    pool = malloc(sizeof *pool * 65536);
    for (uint32_t a = USER_LO; a < USER_HI && npool < 65536; a += 4) {
        uint32_t w = RW(a);
        if (w >= 0x08804000u && w < USER_HI && (w & 3) == 0 && w != a) {
            if (npool == 0 || pool[npool - 1] != w) pool[npool++] = w;
            a += 60;   /* spread over the whole of RAM */
        }
    }
    rt_log("snaptest: %s, %u pointers to draw arguments from", snap, npool);

    FILE *l = fopen(list, "r");
    if (!l) { rt_log("snaptest: cannot read %s", list); return 1; }
#ifdef _WIN32
    CreateThread(NULL, 0, watchdog, NULL, 0, NULL);
    AddVectoredExceptionHandler(1, on_crash);
#else
    { pthread_t t; pthread_create(&t, NULL, watchdog, NULL); }
#endif
    char line[256]; int failed = 0, tested = 0;
    while (fgets(line, sizeof line, l)) {
        char *hash = strchr(line, '#'); if (hash) *hash = 0;
        char *end; unsigned long v = strtoul(line, &end, 16);
        if (end == line) continue;
        uint32_t addr = (uint32_t)v;
        const char *name = decomp_name(addr);
        GuestFn fn = find_fn(addr);
        if (!name || !fn) { rt_log("snaptest skip %08X: not a decompiled function", addr); continue; }
        Rng r = { 0x2545F491u ^ addr };
        const uint32_t skip = ignored_regs(addr);   /* scratch registers not compared (IGNORED) */
        int skipped = 0, scratch = 0, frames = 0, results = 0, bad = 0, unsteady = 0, i;
        clock_t t0 = clock();   /* a slow function gets the cases 5 seconds allow */
        for (i = 0; i < iterations && !bad && (clock() - t0) < 5 * CLOCKS_PER_SEC; i++) {
            Cpu c0; memset(&c0, 0, sizeof c0);
            for (int k = 1; k < 32; k++) c0.r[k] = rnd(&r);
            for (int k = 0; k < 4; k++) c0.r[4 + k] = some_arg(&r);
            for (int k = 8; k < 12; k++) c0.r[k] = some_arg(&r);
            for (int k = 0; k < 32; k++) { float x = (float)((int32_t)(rnd(&r) % 2001) - 1000) / 8.0f; memcpy(&c0.f[k], &x, 4); }
            c0.r[0] = 0; c0.r[29] = 0x09FF8000u - (rnd(&r) % 64) * 16; c0.r[31] = 0x08804000u;
            c0.hi = rnd(&r); c0.lo = rnd(&r);
            wd_addr = addr; wd_case = i; wd_tick++;

            Cpu a, b;
            decomp_set_original_one(addr);
            int stop_a = run(fn, &c0, &a);
            decomp_set_original_one(0);
            wd_tick++;
            scan(dirty_orig);
            if (stop_a) { restore(dirty_orig); skipped++; continue; }
            keep_orig();
            restore(dirty_orig);
            int stop_b = run(fn, &c0, &b);
            wd_tick++;
            scan(dirty_now);
            int stack = 0; uint8_t want = 0;
            uint32_t where = stop_b ? 0 : areas_diff(c0.r[29], &stack, &want);
            restore(dirty_now);
            int reg = -1;
            if (!stop_b) {
                for (size_t k = 0; reg < 0 && k < sizeof SAVED / sizeof SAVED[0]; k++) if (a.r[SAVED[k]] != b.r[SAVED[k]]) reg = SAVED[k];
                for (int k = 20; reg < 0 && k < 32; k++) if (a.f[k] != b.f[k]) reg = 32 + k;
            }
            if (stop_b || where || reg >= 0 || (strict && stack)) {
                /* The original once more: a start whose run depends on more than these areas (the OS's
                   state, which the first run changed; writes past guest RAM) is not a fair test. */
                {
                    Cpu a2;
                    decomp_set_original_one(addr);
                    int stop_a2 = run(fn, &c0, &a2);
                    decomp_set_original_one(0);
                    wd_tick++;
                    scan(dirty_now);
                    int st = 0; uint8_t wb = 0;
                    uint32_t w2 = stop_a2 ? 1 : areas_diff(c0.r[29], &st, &wb);
                    restore(dirty_now);
                    int same = !w2 && !(strict && st);
                    for (size_t k = 0; same && k < sizeof SAVED / sizeof SAVED[0]; k++) same = a.r[SAVED[k]] == a2.r[SAVED[k]];
                    same = same && a.r[2] == a2.r[2] && a.r[3] == a2.r[3];
                    if (!same) { unsteady++; continue; }
                }
                char why[160];
                if (stop_b) snprintf(why, sizeof why, "the hand-written function stopped, the original did not");
                else if (where) why[0] = 0;   /* below */
                else snprintf(why, sizeof why, "%s%d differs: %08X vs %08X", reg >= 32 ? "f" : "r", reg >= 32 ? reg - 32 : reg,
                              reg >= 32 ? a.f[reg - 32] : a.r[reg], reg >= 32 ? b.f[reg - 32] : b.r[reg]);
                if (where) snprintf(why, sizeof why, "memory differs at %08X (%02X in the original), sp %08X", where, want, c0.r[29]);
                else if (!stop_b && reg < 0) snprintf(why, sizeof why, "the stack below sp differs at %08X (%02X in the original), sp %08X",
                                                      stack_at, stack_want, c0.r[29]);
                rt_log("snaptest FAIL %08X %-28s case %d: args %08X %08X %08X %08X: %s", addr, name, i,
                       c0.r[4], c0.r[5], c0.r[6], c0.r[7], why);
                bad = 1;
                continue;
            }
            if (stack) frames++;
            if (a.r[2] != b.r[2] || (a.r[3] != b.r[3] && !(skip & IGNORE_V1)) || a.f[0] != b.f[0]) {
                if (!results) rt_log("snaptest note %08X case %d: v0 v1 f0 %08X %08X %08X vs %08X %08X %08X", addr, i,
                                     a.r[2], a.r[3], a.f[0], b.r[2], b.r[3], b.f[0]);
                results++;
            }
            for (int k = 1; k < 32; k++) if (!(skip >> k & 1) && a.r[k] != b.r[k]) { scratch++; break; }
        }
        tested++;
        if (bad) failed++;
        else rt_log("snaptest ok   %08X %-28s %d cases, %d stopped in the original, %d unsteady; different: %d results (v0 v1 f0), %d other registers, %d stack below sp%s",
                    addr, name, i, skipped, unsteady, results, scratch, frames, skip == IGNORE_V1 ? " (v1 not compared: IGNORED)" : skip == IGNORE_T0_T3 ? " (t0 - t3 not compared: IGNORED)" : skip ? " (some registers not compared: IGNORED)" : "");
        rt_log_flush();
    }
    fclose(l);
    rt_log("snaptest: %d of %d functions failed", failed, tested);
    return failed;
}
