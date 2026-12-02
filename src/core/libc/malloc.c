/* The game's heap: Doug Lea's malloc as shipped in Newlib (mallocr.c, built with MALLOC_ALIGN 16),
 * linked into BOOT.BIN with the rest of the C library.
 *
 * The game's own allocation functions (0x089E04EC aligned + zeroed, 0x089E0540 free) sit on top of
 * memalign and free here, so every task, buffer and object the game creates comes from this code.
 *
 * Layout (all in .data):
 *   0x08AD8588  bin_at(0): the bins. A bin is a fake chunk 8 bytes apart from the next: its fd / bk
 *               (+8 / +12) head a circular list. bin_at(0)->fd is `top`, bin_at(0)->size the bin-block
 *               bitmap, bin_at(1) the last remainder. bin_at(0) itself is the initial top.
 *   0x08AD8990  trim threshold, top pad, sbrk base, max sbrked, max total, sbrked total
 * Chunks: prev_size +0, size +4 (bit 0: previous chunk in use), fd +8, bk +12; user memory at +8.
 *
 * Behaviour is Newlib's exactly, including its 16-byte variant's habit of skipping the odd small bins
 * when scanning, and the lack of a request-size overflow check.
 */
#include "../decomp.h"
#include "../psp_os.h"

/* ---------------------------------------------------------------- the lock (__malloc_lock) */
/* Nested: interrupts go off on the first lock and back on with the last unlock. */
#define LOCK_DEPTH  0x08E758D8u
#define LOCK_STATE  0x08E758DCu

static uint32_t heap_lock(Cpu *c) {
    COVERAGE(089F7BD4);
    uint32_t state = os_suspend_interrupts(c);
    uint32_t *depth = guest_ptr(LOCK_DEPTH);
    if (*depth == 0) *(uint32_t *)guest_ptr(LOCK_STATE) = state;
    (*depth)++;
    return state;
}

static void heap_unlock(Cpu *c) {
    COVERAGE(089F7C10);
    uint32_t *depth = guest_ptr(LOCK_DEPTH);
    if (--*depth == 0) os_resume_interrupts(c, *(uint32_t *)guest_ptr(LOCK_STATE));
}

/* ---------------------------------------------------------------- heap state */
#define BINS            0x08AD8588u
#define TRIM_THRESHOLD  0x08AD8990u
#define TOP_PAD         0x08AD8994u
#define SBRK_BASE       0x08AD8998u
#define MAX_SBRKED      0x08AD899Cu
#define MAX_TOTAL       0x08AD89A0u
#define SBRKED          0x08AD89A4u
#define IMPURE_PTR      0x08AD84DCu   /* struct _reent *_impure_ptr */
#define GLOBAL_ERRNO    0x09526410u   /* errno as _sbrk sets it */

#define MINSIZE          16u
#define PREV_INUSE       1u
#define SIZE_BITS        3u
#define SMALLBIN_LIMIT   504u   /* MAX_SMALLBIN_SIZE - SMALLBIN_WIDTH */
#define MAX_SMALLBIN     63
#define PAGE             0x1000u

typedef struct { uint32_t prev_size, size; gaddr fd, bk; } Chunk;
GUEST_STRUCT_SIZE(Chunk, 16);

static inline Chunk *C(gaddr p) { return guest_ptr(p); }
static inline uint32_t *G(gaddr p) { return guest_ptr(p); }
static inline gaddr bin_at(int32_t i) { return BINS + 8u * (uint32_t)i; }
#define LAST_REMAINDER  bin_at(1)
#define INITIAL_TOP     bin_at(0)
static inline gaddr top(void) { return C(BINS)->fd; }
static inline void set_top(gaddr p) { C(BINS)->fd = p; }
static inline uint32_t *binblocks(void) { return &C(BINS)->size; }
static inline uint32_t chunksize(gaddr p) { return C(p)->size & ~SIZE_BITS; }
static inline void set_inuse_at(gaddr p, uint32_t offset) { C(p + offset)->size |= PREV_INUSE; }
static inline uint32_t block_bit(int32_t idx) { return 1u << ((idx / 4) & 31); }

static void unlink_chunk(gaddr p) {
    gaddr fd = C(p)->fd, bk = C(p)->bk;
    C(fd)->bk = bk;
    C(bk)->fd = fd;
}

static int32_t bin_index(uint32_t size) {
    uint32_t s = size >> 9;
    if (s == 0) return (int32_t)(size >> 3);
    if (s < 5) return (int32_t)(size >> 6) + 56;
    if (s < 21) return (int32_t)s + 91;
    if (s < 85) return (int32_t)(size >> 12) + 110;
    if (s < 341) return (int32_t)(size >> 15) + 119;
    if (s < 1365) return (int32_t)(size >> 18) + 124;
    return 126;
}

/* Puts a free chunk in its bin: small bins are unsorted, large bins kept largest first. */
static void frontlink(gaddr p, uint32_t size) {
    gaddr bk, fd;
    if (size < 512) {
        int32_t idx = (int32_t)(size >> 3);
        *binblocks() |= block_bit(idx);
        bk = bin_at(idx);
        fd = C(bk)->fd;
    } else {
        int32_t idx = bin_index(size);
        bk = fd = bin_at(idx);
        fd = C(bk)->fd;
        if (fd == bk) {
            *binblocks() |= block_bit(idx);
        } else {
            while (fd != bk && size < chunksize(fd)) fd = C(fd)->fd;
            bk = C(fd)->bk;
        }
    }
    C(p)->bk = bk;
    C(p)->fd = fd;
    C(bk)->fd = p;
    C(fd)->bk = p;
}

static void set_last_remainder(gaddr p) {
    gaddr lr = LAST_REMAINDER;
    C(lr)->bk = p; C(lr)->fd = p;
    C(p)->bk = lr; C(p)->fd = lr;
}

/* ---------------------------------------------------------------- sbrk */
void f_08804618(Cpu *c);   /* the game's _sbrk (not decompiled yet) */

/* void *_sbrk_r(struct _reent *r, ptrdiff_t increment) */
static gaddr sbrk_r(Cpu *c, gaddr reent, int32_t increment) {
    COVERAGE(089F8E30);
    *G(GLOBAL_ERRNO) = 0;
    c->r[4] = (uint32_t)increment;
    f_08804618(c);
    gaddr result = c->r[2];
    if (result == 0xFFFFFFFFu && *G(GLOBAL_ERRNO) != 0) *G(reent) = *G(GLOBAL_ERRNO);   /* r->_errno */
    return result;
}

/* ---------------------------------------------------------------- free */
static void malloc_trim_r(Cpu *c, gaddr reent, uint32_t pad);

static void free_r(Cpu *c, gaddr reent, gaddr mem) {
    COVERAGE(089F7310);
    if (mem == 0) return;
    heap_lock(c);
    gaddr p = mem - 8;
    uint32_t hd = C(p)->size;
    uint32_t sz = hd & ~PREV_INUSE;
    gaddr next = p + sz;
    uint32_t nextsz = chunksize(next);

    if (next == top()) {                     /* merge into top */
        sz += nextsz;
        if (!(hd & PREV_INUSE)) {
            uint32_t prevsz = C(p)->prev_size;
            p -= prevsz;
            sz += prevsz;
            unlink_chunk(p);
        }
        C(p)->size = sz | PREV_INUSE;
        set_top(p);
        if (sz >= *G(TRIM_THRESHOLD)) malloc_trim_r(c, reent, *G(TOP_PAD));
        heap_unlock(c);
        return;
    }

    C(next)->size = nextsz;                  /* clear its in-use bit */
    int islr = 0;
    if (!(hd & PREV_INUSE)) {                /* merge backwards */
        uint32_t prevsz = C(p)->prev_size;
        p -= prevsz;
        sz += prevsz;
        if (C(p)->fd == LAST_REMAINDER) islr = 1;
        else unlink_chunk(p);
    }
    if (!(C(next + nextsz)->size & PREV_INUSE)) {   /* merge forwards */
        sz += nextsz;
        if (!islr && C(next)->fd == LAST_REMAINDER) {
            islr = 1;
            set_last_remainder(p);
        } else {
            unlink_chunk(next);
        }
    }
    C(p)->size = sz | PREV_INUSE;
    C(p + sz)->prev_size = sz;
    if (!islr) frontlink(p, sz);
    heap_unlock(c);
}

/* ---------------------------------------------------------------- trim */
/* Gives whole pages at the top back to the system, keeping `pad` bytes. Returns 1 if it released
   anything. */
static int32_t malloc_trim_impl(Cpu *c, gaddr reent, uint32_t pad) {
    COVERAGE(089F75BC);
    heap_lock(c);
    uint32_t top_size = chunksize(top());
    int32_t extra = (int32_t)(((top_size - pad + PAGE - 17) / PAGE - 1) * PAGE);
    if (extra < (int32_t)PAGE) { heap_unlock(c); return 0; }

    gaddr current_brk = sbrk_r(c, reent, 0);
    if (current_brk != top() + top_size) { heap_unlock(c); return 0; }   /* someone else moved it */

    if (sbrk_r(c, reent, -extra) == 0xFFFFFFFFu) {   /* failed: see where the break is now */
        current_brk = sbrk_r(c, reent, 0);
        int32_t top_left = (int32_t)(current_brk - top());
        if (top_left >= (int32_t)MINSIZE) {
            *G(SBRKED) = current_brk - *G(SBRK_BASE);
            C(top())->size = (uint32_t)top_left | PREV_INUSE;
        }
        heap_unlock(c);
        return 0;
    }
    C(top())->size = (top_size - (uint32_t)extra) | PREV_INUSE;
    *G(SBRKED) -= (uint32_t)extra;
    heap_unlock(c);
    return 1;
}
static void malloc_trim_r(Cpu *c, gaddr reent, uint32_t pad) { malloc_trim_impl(c, reent, pad); }

/* ---------------------------------------------------------------- growing the heap */
static void update_peaks(void) {
    uint32_t sbrked = *G(SBRKED);
    if (sbrked > *G(MAX_SBRKED)) *G(MAX_SBRKED) = sbrked;
    if (sbrked > *G(MAX_TOTAL)) *G(MAX_TOTAL) = sbrked;
}

static void malloc_extend_top(Cpu *c, gaddr reent, uint32_t nb) {
    COVERAGE(089F69F4);
    gaddr old_top = top();
    uint32_t old_top_size = chunksize(old_top);
    gaddr old_end = old_top + old_top_size;
    gaddr saved_sbrk_base = *G(SBRK_BASE);
    uint32_t sbrk_size = *G(TOP_PAD) + nb + MINSIZE;
    if (saved_sbrk_base != 0xFFFFFFFFu) sbrk_size = (sbrk_size + PAGE - 1) & ~(PAGE - 1);

    gaddr brk = sbrk_r(c, reent, (int32_t)sbrk_size);
    if (brk == 0xFFFFFFFFu) return;
    if (brk < old_end && old_top != INITIAL_TOP) return;   /* memory below us went elsewhere */

    *G(SBRKED) += sbrk_size;

    if (brk == old_end) {                    /* contiguous: just make top bigger */
        C(top())->size = (old_top_size + sbrk_size) | PREV_INUSE;
        update_peaks();
        return;
    }

    if (*G(SBRK_BASE) == 0xFFFFFFFFu) *G(SBRK_BASE) = brk;
    else *G(SBRKED) += brk - old_end;        /* count the foreign gap as ours */

    /* align the new space's first chunk, and end it on a page boundary */
    uint32_t front_misalign = (brk + 8) & 15u;
    uint32_t align_fix = front_misalign ? 16 - front_misalign : 0;
    brk += align_fix;
    uint32_t page_fix = PAGE - ((brk + sbrk_size) & (PAGE - 1));
    uint32_t correction = align_fix + page_fix;

    gaddr new_brk = sbrk_r(c, reent, (int32_t)correction);
    if (new_brk == 0xFFFFFFFFu) {            /* could not: undo, and leave the heap as it was */
        gaddr unaligned_brk = brk - align_fix;
        *G(SBRKED) -= unaligned_brk - old_end;
        sbrk_r(c, reent, -(int32_t)sbrk_size);
        *G(SBRK_BASE) = saved_sbrk_base;
        return;
    }
    *G(SBRKED) += correction;
    set_top(brk);
    C(brk)->size = (new_brk - brk + correction) | PREV_INUSE;

    if (old_top != INITIAL_TOP) {            /* fence off the old top and free what is left of it */
        if (old_top_size < MINSIZE) {
            C(top())->size = PREV_INUSE;
            return;
        }
        old_top_size = (old_top_size - 12) & ~15u;
        C(old_top)->size = (C(old_top)->size & PREV_INUSE) | old_top_size;
        C(old_top + old_top_size)->size = 4 | PREV_INUSE;
        C(old_top + old_top_size + 4)->size = 4 | PREV_INUSE;
        if (old_top_size >= MINSIZE) free_r(c, reent, old_top + 8);
    }
    update_peaks();
}

/* ---------------------------------------------------------------- malloc */
static uint32_t request_to_size(uint32_t bytes) {
    uint32_t padded = bytes + 4 + 15;
    return (int32_t)padded < (int32_t)(MINSIZE + 15) ? MINSIZE : (padded & ~15u);
}

/* Takes nb bytes off the front of free chunk `victim` (remainder_size left), putting the rest in the
   last-remainder bin. */
static gaddr split_off(gaddr victim, uint32_t nb, uint32_t remainder_size) {
    C(victim)->size = nb | PREV_INUSE;
    gaddr remainder = victim + nb;
    set_last_remainder(remainder);
    C(remainder)->size = remainder_size | PREV_INUSE;
    C(remainder + remainder_size)->prev_size = remainder_size;
    return victim;
}

static gaddr malloc_r(Cpu *c, gaddr reent, uint32_t bytes) {
    COVERAGE(089F6CDC);
    uint32_t nb = request_to_size(bytes);
    gaddr victim;
    int32_t remainder_size, idx;
    heap_lock(c);

    if (nb < SMALLBIN_LIMIT) {               /* small: an exact-fit bin, no searching */
        idx = (int32_t)(nb >> 3);
        gaddr q = bin_at(idx);
        victim = C(q)->bk;
        if (victim != q) {
            uint32_t victim_size = chunksize(victim);
            unlink_chunk(victim);
            set_inuse_at(victim, victim_size);
            heap_unlock(c);
            return victim + 8;
        }
        idx += 2;                            /* (16-byte alignment: the next bin cannot fit either) */
    } else {                                 /* large: best fit within the bin */
        idx = bin_index(nb);
        gaddr bin = bin_at(idx);
        for (victim = C(bin)->bk; victim != bin; victim = C(victim)->bk) {
            uint32_t victim_size = chunksize(victim);
            remainder_size = (int32_t)(victim_size - nb);
            if (remainder_size >= (int32_t)MINSIZE) { idx--; break; }   /* too big: split it later */
            if (remainder_size >= 0) {
                unlink_chunk(victim);
                set_inuse_at(victim, victim_size);
                heap_unlock(c);
                return victim + 8;
            }
        }
        idx++;
    }

    /* the last remainder: split it, use it, or put it back in its bin */
    victim = C(LAST_REMAINDER)->fd;
    if (victim != LAST_REMAINDER) {
        uint32_t victim_size = chunksize(victim);
        remainder_size = (int32_t)(victim_size - nb);
        if (remainder_size >= (int32_t)MINSIZE) {
            split_off(victim, nb, (uint32_t)remainder_size);
            heap_unlock(c);
            return victim + 8;
        }
        C(LAST_REMAINDER)->bk = LAST_REMAINDER;
        C(LAST_REMAINDER)->fd = LAST_REMAINDER;
        if (remainder_size >= 0) {
            set_inuse_at(victim, victim_size);
            heap_unlock(c);
            return victim + 8;
        }
        frontlink(victim, victim_size);
    }

    /* scan the bins with something in them, block by block of four */
    uint32_t block = block_bit(idx);
    if (block <= *binblocks()) {
        if ((block & *binblocks()) == 0) {
            idx = (idx & ~3) + 4;
            block <<= 1;
            while ((block & *binblocks()) == 0) { idx += 4; block <<= 1; }
        }
        for (;;) {
            int32_t start_idx = idx;
            gaddr q = bin_at(idx), bin = q;
            do {
                for (victim = C(bin)->bk; victim != bin; victim = C(victim)->bk) {
                    uint32_t victim_size = chunksize(victim);
                    remainder_size = (int32_t)(victim_size - nb);
                    if (remainder_size >= (int32_t)MINSIZE) {
                        C(victim)->size = nb | PREV_INUSE;
                        unlink_chunk(victim);
                        gaddr remainder = victim + nb;
                        set_last_remainder(remainder);
                        C(remainder)->size = (uint32_t)remainder_size | PREV_INUSE;
                        C(remainder + (uint32_t)remainder_size)->prev_size = (uint32_t)remainder_size;
                        heap_unlock(c);
                        return victim + 8;
                    }
                    if (remainder_size >= 0) {
                        set_inuse_at(victim, victim_size);
                        unlink_chunk(victim);
                        heap_unlock(c);
                        return victim + 8;
                    }
                }
                bin += 8;
                if (idx < MAX_SMALLBIN) { bin += 8; idx++; }   /* odd small bins are always empty */
            } while ((++idx & 3) != 0);

            /* clear the bits of blocks found empty */
            for (;;) {
                if ((start_idx & 3) == 0) { *binblocks() &= ~block; break; }
                q -= 8;
                start_idx--;
                if (C(q)->fd != q) break;
            }
            block <<= 1;
            if (block > *binblocks() || block == 0) break;
            while ((block & *binblocks()) == 0) { idx += 4; block <<= 1; }
        }
    }

    /* the top chunk, grown if need be */
    victim = top();
    remainder_size = (int32_t)(chunksize(victim) - nb);
    if (chunksize(victim) < nb || remainder_size < (int32_t)MINSIZE) {
        malloc_extend_top(c, reent, nb);
        victim = top();
        remainder_size = (int32_t)(chunksize(victim) - nb);
        if (chunksize(victim) < nb || remainder_size < (int32_t)MINSIZE) {
            heap_unlock(c);
            return 0;
        }
    }
    C(victim)->size = nb | PREV_INUSE;
    set_top(victim + nb);
    C(top())->size = (uint32_t)remainder_size | PREV_INUSE;
    heap_unlock(c);
    return victim + 8;
}

/* ---------------------------------------------------------------- memalign */
static gaddr memalign_r(Cpu *c, gaddr reent, uint32_t alignment, uint32_t bytes) {
    COVERAGE(089F776C);
    if (alignment <= 16) return malloc_r(c, reent, bytes);
    uint32_t nb = request_to_size(bytes);

    gaddr m = malloc_r(c, reent, nb + alignment + MINSIZE);   /* room to align and split */
    if (m == 0) return 0;
    heap_lock(c);
    gaddr p = m - 8;
    uint32_t newsize;

    if (m % alignment != 0) {                /* move to an aligned spot inside, give the front back */
        gaddr brk = ((m + alignment - 1) & (0u - alignment)) - 8;
        if ((int32_t)(brk - p) < (int32_t)MINSIZE) brk += alignment;
        uint32_t leadsize = brk - p;
        newsize = chunksize(p) - leadsize;
        C(brk)->size = newsize | PREV_INUSE;
        set_inuse_at(brk, newsize);
        C(p)->size = (C(p)->size & PREV_INUSE) | leadsize;
        free_r(c, reent, p + 8);
        p = brk;
    }

    uint32_t remainder_size = chunksize(p) - nb;   /* give back the tail too */
    if ((int32_t)remainder_size >= (int32_t)MINSIZE) {
        gaddr remainder = p + nb;
        C(remainder)->size = remainder_size | PREV_INUSE;
        C(p)->size = (C(p)->size & PREV_INUSE) | nb;
        free_r(c, reent, remainder + 8);
    }
    heap_unlock(c);
    return p + 8;
}

static gaddr impure(void) { return *G(IMPURE_PTR); }

/* ---------------------------------------------------------------- the game's entry points */
/* __malloc_lock / __malloc_unlock (struct _reent *) */
SFA_FUNC(089F7BD4, game_malloc_lock)   { RETURN(heap_lock(c)); }
SFA_FUNC(089F7C10, game_malloc_unlock) { heap_unlock(c); }

/* void *_malloc_r(struct _reent *, size_t) */
SFA_FUNC(089F6CDC, game_malloc_r) { RETURN(malloc_r(c, ARG(0), ARG(1))); }
/* void _free_r(struct _reent *, void *) */
SFA_FUNC(089F7310, game_free_r) { free_r(c, ARG(0), ARG(1)); }
/* int _malloc_trim_r(struct _reent *, size_t pad) */
SFA_FUNC(089F75BC, game_malloc_trim_r) { RETURN(malloc_trim_impl(c, ARG(0), ARG(1))); }
/* static void malloc_extend_top(struct _reent *, size_t nb) */
SFA_FUNC(089F69F4, game_malloc_extend_top) { malloc_extend_top(c, ARG(0), ARG(1)); }
/* void *_memalign_r(struct _reent *, size_t alignment, size_t bytes) */
SFA_FUNC(089F776C, game_memalign_r) { RETURN(memalign_r(c, ARG(0), ARG(1), ARG(2))); }
/* void *_sbrk_r(struct _reent *, ptrdiff_t) */
SFA_FUNC(089F8E30, game_sbrk_r) { RETURN(sbrk_r(c, ARG(0), (int32_t)ARG(1))); }

/* free and memalign on _impure_ptr. (malloc 0x089F339C and the list free 0x089F2F44 wait for a test
   that runs them: nothing in the scenarios calls them yet.) */
SFA_FUNC(089F33C0, game_free)     { free_r(c, impure(), ARG(0)); }
SFA_FUNC(089F3374, game_memalign) { RETURN(memalign_r(c, impure(), ARG(0), ARG(1))); }

/* The game's own allocation (0.74.0): size rounded down to 64 bytes and 64 more, aligned to 64 and
   zeroed. The memset runs on whatever memalign answered, 0 included. */
void f_089F3374(Cpu *c);   /* memalign (above) */
void f_089F3470(Cpu *c);   /* memset */
SFA_FUNC(089E04EC, game_alloc_zeroed) {
    uint32_t size = (ARG(0) & ~0x3Fu) + 0x40;
    c->r[29] -= 0x20;
    gaddr p = CALL2(f_089F3374, 0x40, size);
    CALL3(f_089F3470, p, 0, size);
    c->r[29] += 0x20;
    RETURN(p);
}

#include "../guest_mem.h"
static inline gaddr bin_at(int32_t i);
static inline gaddr bin_at(int32_t i);
#define REENT 0x08AD84DCu /* points at the library's state: +328 the newest block of routines to
                             run at the end (+0 the block before, +4 how many, +8.. the routines),
                             the first block inside the state at +0x14C */

void f_089F6CDC(Cpu *c);
void f_089F3224(Cpu *c); void f_089F339C(Cpu *c);





/* (n): n bytes of memory, from the library's state. A 0x20 frame. */
SFA_FUNC(089F339C, lib_malloc) {
    uint32_t ra = c->r[31];
    c->r[29] -= 0x20;
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = ra;
    ARG(0) = *W(REENT);
    f_089F6CDC(c);
    c->r[31] = ra; c->r[29] += 0x20;
}



/* Tail of memalign: the arena 0x08AD89D4. */
SFA_FUNC(089F7B80, malloc_arena) { c->r[2] = 0x08AD89D4u; }

/* Tail of the malloc unlock: the pair at 0x08AD8A28 + 8 * (t4 < 0) returned in v0/v1, the 0x30
 * frame popped. */
SFA_FUNC(089F7F94, malloc_pair_return) {
    ARG(0) = (c->r[12] >> 31) << 3;
    ARG(1) = 0x08AD8A28u;
    ARG(0) += ARG(1);
    c->r[3] = *W(ARG(0) + 4);
    c->r[2] = *W(ARG(0));
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}



void f_089F7C10(Cpu *c);

static void t_call0(Cpu *c, void (*fn)(Cpu *), uint32_t back) { c->r[31] = back; fn(c); }

static void t_call1(Cpu *c, uint32_t a, void (*fn)(Cpu *), uint32_t back) { ARG(0) = a; c->r[31] = back; fn(c); }

/* Tail of malloc (t3 the chunk, v0 its size): the next chunk's in-use bit set, the chunk taken
 * off its bin list, the lock released and its memory returned. */
SFA_FUNC(089F7194, malloc_take_chunk) {
    uint32_t p = c->r[11];
    *W(c->r[29] + 20) = p;
    *W(p + c->r[2] + 4) |= 1;
    uint32_t bk = *W(p + 12), fd = *W(p + 8);
    *W(fd + 12) = bk;
    *W(bk + 8) = fd;
    t_call0(c, f_089F7C10, 0x089F71BCu);
    c->r[2] = *W(c->r[29] + 20) + 8;
    c->r[16] = *W(c->r[29] + 36);
    c->r[31] = *W(c->r[29] + 40);
    c->r[29] += 0x30;
}

/* Tail of malloc trim (s1 the arena, s2 the amount, s3 the top size): the top chunk's size
 * (s3 - s2) | 1, the arena's total at 0x08AD89A4 less s2, the lock released, 1 returned. */
SFA_FUNC(089F7684, malloc_trim_done) {
    *W(*W(c->r[17] + 8) + 4) = (c->r[19] - c->r[18]) | 1;
    *W(0x08AD89A4u) = *W(0x08AD89A4u) - c->r[18];
    t_call1(c, c->r[16], f_089F7C10, 0x089F76ACu);
    c->r[2] = 1;
    for (int k = 0; k < 5; k++) c->r[16 + k] = *W(c->r[29] + 16 + 4 * k);
    c->r[31] = *W(c->r[29] + 36);
    c->r[29] += 0x30;
}


void f_089F7B80(Cpu *c);

/* (): 0x089F7B80 on the reent at 0x08AD84DC. */
SFA_FUNC(089F7BB4, memalign_default) {
    c->r[29] -= 0x20;
    ARG(0) = 0x08AE0000u;
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = *W(0x08AD84DCu);
    f_089F7B80(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}


void f_089F34A4(Cpu *c);
void f_089F34D8(Cpu *c);
void f_089F351C(Cpu *c);

/* (state, category, name): a locale set (2 the full set, 0 the main category). No name asks:
 * the current name 0x08AD8A04 for the full set, else "C" (0x08A02D50). The names taken are the
 * 0x08A02D50 / 0x08A02D4C pair, and for the full set also 0x08A02D54 / 0x08A02D5C / 0x08A02D64
 * (anything else returns 0). Setting keeps the old name at 0x08AD8A0C, copies the new one in
 * (0x089F34D8) and sets the character width 0x08AD89D0 (1 for the main category; for the full
 * set 8 on the 0x08A02D54 group's own name, else 1 or 2 by the name's length 0x089F351C). The
 * state keeps the category (+48) and name (+52); the full set returns the old name, else "C".
 * A 0x30 frame keeping s0..s5. */
SFA_FUNC(089F7938, locale_set) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[17];
    *W(sp + 24) = c->r[18];
    *W(sp + 28) = c->r[19];
    c->r[19] = 2;
    uint32_t st = ARG(0), cat = c->r[5], name = c->r[6];
    c->r[18] = st; c->r[17] = cat;
    *W(sp + 16) = c->r[16];
    *W(sp + 32) = c->r[20];
    *W(sp + 36) = c->r[21];
    *W(sp + 40) = c->r[31];
    c->r[16] = name;
    const uint32_t cur = 0x08AD8A04u, old = 0x08AD8A0Cu, width = 0x08AD89D0u;
    if (name == 0) {
        c->r[2] = cat != 2 ? 0x08A02D50u : cur;
        goto out;
    }
    c->r[21] = 0x08A02D50u;
    if (cat != 2) {
        ARG(0) = name; c->r[5] = c->r[21]; f_089F34A4(c);
        c->r[5] = 0x08A00000u;
        if (c->r[2] != 0) {
            ARG(0) = name; c->r[5] = 0x08A02D4Cu; f_089F34A4(c);
            if (c->r[2] != 0) { c->r[2] = 0; goto out; }
        }
        ARG(0) = 0x08AE0000u;
        if (cat == 0) {
            c->r[20] = cur;
            ARG(0) = old; c->r[5] = cur; f_089F34D8(c);
            ARG(0) = cur; c->r[5] = name; f_089F34D8(c);
            ARG(0) = 1;
            c->r[5] = 0x08AE0000u;
            *W(width) = 1;
        }
    } else {
        ARG(0) = name; c->r[5] = c->r[21]; f_089F34A4(c);
        c->r[20] = 0x08A02D54u;
        int known = c->r[2] == 0;
        if (!known) {
            c->r[5] = 0x08A02D4Cu; ARG(0) = name; f_089F34A4(c);
            ARG(0) = name;
            known = c->r[2] == 0;
        }
        if (!known) {
            static const uint32_t more[4] = { 0x08A02D50u, 0x08A02D54u, 0x08A02D5Cu, 0x08A02D64u };
            static const uint32_t ra[4] = { 0x089F7A10u, 0x089F7A24u, 0x089F7A3Cu, 0x089F7A54u };
            for (int k = 0; k < 4 && !known; k++) {
                ARG(0) = name; c->r[5] = more[k]; c->r[31] = ra[k]; f_089F34A4(c);
                if (k < 3) c->r[21] = c->r[20];
                known = c->r[2] == 0;
            }
            if (!known) { c->r[2] = 0; goto out; }
        }
        c->r[21] = c->r[20];
        c->r[20] = cur;
        ARG(0) = old; c->r[5] = cur; f_089F34D8(c);
        ARG(0) = cur; c->r[5] = name; f_089F34D8(c);
        c->r[20] = 8;
        ARG(0) = name; c->r[5] = c->r[21]; f_089F34A4(c);
        if (c->r[2] != 0) {
            c->r[20] = 1;
            ARG(0) = name; f_089F351C(c);
            ARG(0) = c->r[2] < 2;
            if (ARG(0) == 0) c->r[20] = c->r[19];
        }
        ARG(0) = 0x08AE0000u;
        *W(width) = c->r[20];
    }
    *W(st + 48) = cat;
    *W(st + 52) = name;
    c->r[2] = cat != 2 ? 0x08A02D50u : old;
out:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[20] = *W(sp + 32);
    c->r[21] = *W(sp + 36);
    c->r[31] = *W(sp + 40);
    c->r[29] += 0x30;
}


void f_089F7938(Cpu *c);

/* (category, name): the locale set (0x089F7938) on the library's own state 0x08AD84DC. */
SFA_FUNC(089F7B8C, setlocale_global) {
    c->r[29] -= 0x20;
    ARG(2) = ARG(1);
    ARG(1) = ARG(0);
    *W(c->r[29] + 16) = c->r[31];
    ARG(0) = *W(0x08AD84DCu);
    f_089F7938(c);
    c->r[31] = *W(c->r[29] + 16);
    c->r[29] += 0x20;
}



#define INEXACT(ra1, ra2) do { \
        ARG(3) = *W(huge + 4); ARG(2) = *W(huge); ARG(1) = c->r[3]; ARG(0) = c->r[2]; \
        c->r[31] = ra1; f_089FB254(c); \
        ARG(3) = *W(zero + 4); ARG(2) = *W(zero); ARG(1) = c->r[3]; ARG(0) = c->r[2]; \
        c->r[31] = ra2; f_089FB8CC(c); \
    } while (0)

void f_089FB254(Cpu *c);
void f_089FB8CC(Cpu *c);

/* (x as lo, hi): fdlibm's floor. The exponent picks the case: under 0 it is 0 or -1 (when
 * huge + x > 0, the inexact flag's test, 0x089FB254 / 0x089FB8CC); under 20 the integer bits are
 * in the high word (negative values rounded down); 20..51 in the low word (a carry into the
 * high word); from 52 x is already whole (inf / NaN return x + x). The result in v0 (lo) /
 * v1 (hi). A 0x30 frame keeping s0..s3. */
SFA_FUNC(089F7C44, floor_d) {
    c->r[29] -= 0x30;
    uint32_t sp = c->r[29];
    *W(sp + 4) = c->r[5];
    *W(sp) = ARG(0);
    *W(sp + 16) = c->r[16];
    uint32_t hi = *W(sp + 4);
    c->r[16] = hi;
    *W(sp + 24) = c->r[18];
    int32_t j0 = (int32_t)(((uint32_t)((int32_t)hi >> 20) & 0x7FF) + 0xFFFFFC01u);
    c->r[6] = (uint32_t)((int32_t)hi >> 20);
    c->r[18] = (uint32_t)j0;
    *W(sp + 20) = c->r[17];
    uint32_t lo = *W(sp);
    c->r[17] = lo;
    c->r[3] = c->r[5];
    c->r[6] = j0 < 20;
    *W(sp + 28) = c->r[19];
    *W(sp + 32) = c->r[31];
    c->r[2] = ARG(0);
    const uint32_t huge = 0x08AD8A18u, zero = 0x08AD8A88u;
    /* huge + x > 0 */
#undef INEXACT   /* the one above is the same steps written with ARG(n) */
#define INEXACT(ra1, ra2) do { \
        c->r[7] = *W(huge + 4); c->r[6] = *W(huge); c->r[5] = c->r[3]; ARG(0) = c->r[2]; \
        c->r[31] = ra1; f_089FB254(c); \
        c->r[7] = *W(zero + 4); c->r[6] = *W(zero); c->r[5] = c->r[3]; ARG(0) = c->r[2]; \
        c->r[31] = ra2; f_089FB8CC(c); \
    } while (0)
    if (j0 < 20) {
        ARG(0) = 0x100000;
        if (j0 < 0) {
            INEXACT(0x089F7CA8u, 0x089F7CC0u);
            if ((int32_t)c->r[2] <= 0) { *W(sp + 12) = c->r[16]; goto store_lo; }
            ARG(0) = 0x80000000u;
            if ((int32_t)c->r[16] >= 0) { c->r[17] = 0; c->r[16] = 0; goto store; }
            ARG(0) = (c->r[16] & 0x7FFFFFFFu) | c->r[17];
            if (ARG(0) == 0) { *W(sp + 12) = c->r[16]; goto store_lo; }
            c->r[17] = 0; c->r[16] = 0xBFF00000u;
            goto store;
        }
        c->r[19] = (uint32_t)((int32_t)(0x100000 - 1) >> (j0 & 31));
        ARG(0) = (c->r[16] & c->r[19]) | c->r[17];
        if (ARG(0) == 0) { ARG(0) = 0x08AE0000u; goto whole; }
        INEXACT(0x089F7D28u, 0x089F7D40u);
        if ((int32_t)c->r[2] <= 0) { *W(sp + 12) = c->r[16]; goto store_lo; }
        uint32_t keep = ~c->r[19];
        if ((int32_t)c->r[16] < 0) { ARG(0) = (uint32_t)((int32_t)0x100000 >> (j0 & 31)); c->r[16] += ARG(0); }
        c->r[19] = keep;
        c->r[16] &= c->r[19];
        c->r[17] = 0;
        goto store;
    }
    ARG(0) = j0 < 52;
    c->r[19] = (uint32_t)j0 - 20;
    if (ARG(0) == 0) {
        c->r[5] = c->r[3];
        c->r[6] = 0x400;
        ARG(0) = c->r[2];
        if ((uint32_t)j0 == 0x400) {
            c->r[7] = c->r[3]; c->r[6] = c->r[2];
            f_089FB254(c);
            c->r[5] = c->r[3];
            ARG(0) = c->r[2];
        }
        c->r[3] = c->r[5];
        c->r[2] = ARG(0);
        goto restore;
    }
    c->r[19] = 0xFFFFFFFFu >> (c->r[19] & 31);
    ARG(0) = c->r[17] & c->r[19];
    if (ARG(0) == 0) { ARG(0) = 0x08AE0000u; goto whole; }
    INEXACT(0x089F7DECu, 0x089F7E04u);
    if ((int32_t)c->r[2] <= 0) { *W(sp + 12) = c->r[16]; goto store_lo; }
    c->r[19] = ~c->r[19];
    if ((int32_t)c->r[16] < 0) {
        ARG(0) = 0x34;
        if ((uint32_t)j0 == 20) c->r[16] += 1;
        else {
            c->r[5] = c->r[17];
            ARG(0) = ARG(0) - (uint32_t)j0;
            c->r[6] = 1;
            c->r[17] = c->r[5] + (c->r[6] << (ARG(0) & 31));
            ARG(0) = c->r[17] < c->r[5];
            if (ARG(0) != 0) c->r[16] += 1;
        }
    }
    c->r[17] &= c->r[19];
#undef INEXACT
store:
    *W(sp + 12) = c->r[16];
store_lo:
    *W(sp + 8) = c->r[17];
    c->r[3] = *W(sp + 12);
    c->r[2] = *W(sp + 8);
    goto restore;
whole:
    /* x is already whole: v0 / v1 still hold it. */
restore:
    c->r[16] = *W(sp + 16);
    c->r[17] = *W(sp + 20);
    c->r[18] = *W(sp + 24);
    c->r[19] = *W(sp + 28);
    c->r[31] = *W(sp + 32);
    c->r[29] += 0x30;
}


void f_089FB330(Cpu *c);
void f_089FB6A8(Cpu *c);

/* The C library's fmod (fdlibm's __ieee754_fmod) on doubles held as word pairs, kept to the
 * original's registers since its callers and the four places the original branches in read
 * them: t5:t2 the |x| words (hx, lx), t6:t3 |y| (hy, ly), t4 x's sign, a2 / a1 the exponents
 * ix / iy, a0 0x00100000. Zero[] is at 0x08AD8A28 (+0 and -0). A 0x30 frame keeping ra. */
enum { FM_START, FM_IX_LOOP, FM_IX_NORMAL, FM_IY_LOOP, FM_IY_NORMAL };

/* the signed zero of x's sign, from the Zero table, and out */
static void fmod_zero(Cpu *c) {
    ARG(0) = (c->r[12] >> 31) << 3;
    c->r[5] = 0x08AD8A28u;
    ARG(0) += c->r[5];
    c->r[3] = *W(ARG(0) + 4);
    c->r[2] = *W(ARG(0));
}

static void fmod_run(Cpu *c, int entry) {
    switch (entry) {
    case FM_IX_LOOP:   c->r[5] = c->r[13] << 11; goto ix_subnormal_hi;
    case FM_IX_NORMAL: c->r[6] = (uint32_t)((int32_t)c->r[13] >> 20); goto ix_normal;
    case FM_IY_LOOP:   c->r[7] = c->r[14] << 11; goto iy_subnormal_hi;
    case FM_IY_NORMAL: c->r[5] = (uint32_t)((int32_t)c->r[14] >> 20); goto iy_normal;
    default: break;
    }
    c->r[29] -= 0x30;
    *W(c->r[29] + 4) = c->r[5];
    *W(c->r[29]) = ARG(0);
    c->r[13] = *W(c->r[29] + 4);
    *W(c->r[29] + 12) = c->r[7];
    *W(c->r[29] + 8) = c->r[6];
    c->r[10] = *W(c->r[29]);
    c->r[14] = *W(c->r[29] + 12);
    c->r[8] = 0x7FFFFFFFu;
    c->r[11] = *W(c->r[29] + 8);
    c->r[12] = c->r[13] & 0x80000000u;        /* sx */
    c->r[14] &= c->r[8];                      /* hy = |hy| */
    c->r[13] ^= c->r[12];                     /* hx = |hx| */
    c->r[3] = c->r[5];
    c->r[15] = c->r[14] | c->r[11];
    c->r[9] = c->r[7];
    c->r[2] = ARG(0);
    *W(c->r[29] + 32) = c->r[31];
    c->r[8] = c->r[6];
    /* y 0, x not finite, or y NaN: (x * y) / (x * y) */
    if (c->r[15] == 0) goto invalid;
    ARG(0) = (int32_t)c->r[13] < 0x7FF00000;
    {
        int bad = ARG(0) == 0;
        ARG(0) = 0 - c->r[11];
        if (bad) goto invalid;
    }
    ARG(0) = ((c->r[11] | ARG(0)) >> 31) | c->r[14];
    c->r[5] = 0x7FF00000u;
    ARG(0) = c->r[5] < ARG(0);
    {
        int bad = ARG(0) != 0;
        ARG(0) = (int32_t)c->r[14] < (int32_t)c->r[13];
        if (bad) goto invalid;
    }
    /* |x| <= |y| */
    {
        int bigger = ARG(0) != 0;
        ARG(0) = (int32_t)c->r[13] < (int32_t)c->r[14];
        if (bigger) { ARG(0) = 0x100000; goto ix_test; }
    }
    {
        int smaller = ARG(0) != 0;
        ARG(0) = c->r[10] < c->r[11];
        if (smaller || ARG(0) != 0) goto out;      /* |x| < |y|: x */
    }
    {
        int same = c->r[10] == c->r[11];
        ARG(0) = c->r[12] >> 31;
        if (same) { fmod_zero(c); goto out; }      /* |x| == |y| */
    }
    ARG(0) = 0x100000;
ix_test:
    /* ix = ilogb(x) */
    c->r[5] = (int32_t)c->r[13] < (int32_t)ARG(0);
    if (c->r[5] == 0) { c->r[6] = (uint32_t)((int32_t)c->r[13] >> 20); goto ix_normal; }
    {
        int hi = c->r[13] != 0;
        c->r[5] = c->r[13] << 11;
        if (hi) goto ix_subnormal_hi;
    }
    c->r[5] = c->r[10];
    {
        int none = (int32_t)c->r[5] <= 0;
        c->r[6] = 0xFFFFFBEDu;                     /* -1043 */
        if (none) goto ix_done;
    }
    do {
        c->r[5] <<= 1;
        c->r[6] -= 1;
    } while ((int32_t)c->r[5] > 0);
    c->r[5] = (int32_t)c->r[14] < (int32_t)ARG(0);
    goto iy_test;
ix_subnormal_hi:
    {
        int none = (int32_t)c->r[5] <= 0;
        c->r[6] = 0xFFFFFC02u;                     /* -1022 */
        if (none) goto ix_done;
    }
    do {
        c->r[5] <<= 1;
        c->r[6] -= 1;
    } while ((int32_t)c->r[5] > 0);
    c->r[5] = (int32_t)c->r[14] < (int32_t)ARG(0);
    goto iy_test;
ix_normal:
    c->r[6] += 0xFFFFFC01u;                        /* - 1023 */
ix_done:
    c->r[5] = (int32_t)c->r[14] < (int32_t)ARG(0);
iy_test:
    /* iy = ilogb(y) */
    {
        int normal = c->r[5] == 0;
        c->r[5] = (uint32_t)((int32_t)c->r[14] >> 20);
        if (normal) goto iy_normal;
    }
    {
        int hi = c->r[14] != 0;
        c->r[7] = c->r[14] << 11;
        if (hi) goto iy_subnormal_hi;
    }
    c->r[7] = c->r[11];
    {
        int none = (int32_t)c->r[7] <= 0;
        c->r[5] = 0xFFFFFBEDu;
        if (none) goto iy_done;
    }
    do {
        c->r[7] <<= 1;
        c->r[5] -= 1;
    } while ((int32_t)c->r[7] > 0);
    c->r[8] = (int32_t)c->r[6] < -1022;
    goto align;
iy_subnormal_hi:
    {
        int none = (int32_t)c->r[7] <= 0;
        c->r[5] = 0xFFFFFC02u;
        if (none) goto iy_done;
    }
    do {
        c->r[7] <<= 1;
        c->r[5] -= 1;
    } while ((int32_t)c->r[7] > 0);
    c->r[8] = (int32_t)c->r[6] < -1022;
    goto align;
iy_normal:
    c->r[5] += 0xFFFFFC01u;
iy_done:
    c->r[8] = (int32_t)c->r[6] < -1022;
align:
    /* x's and y's significands to fixed point (the hidden bit set, or shifted up) */
    {
        int sub = c->r[8] != 0;
        c->r[7] = (int32_t)c->r[5] < -1022;
        if (!sub) {
            c->r[8] = 0x000FFFFFu;
            c->r[13] = (c->r[13] & c->r[8]) | ARG(0);
        } else {
            c->r[8] = 0xFFFFFC02u - c->r[6];
            c->r[9] = (int32_t)c->r[8] < 32;
            int big = c->r[9] == 0;
            c->r[9] = 0x20;
            if (!big) {
                c->r[9] -= c->r[8];
                c->r[13] <<= c->r[8] & 31;
                c->r[9] = c->r[10] >> (c->r[9] & 31);
                c->r[13] |= c->r[9];
                c->r[10] <<= c->r[8] & 31;
            } else {
                c->r[13] = c->r[8] - 32;
                c->r[13] = c->r[10] << (c->r[13] & 31);
                c->r[10] = 0;
            }
        }
    }
    {
        int sub = c->r[7] != 0;
        c->r[8] = 0xFFFFFC02u;
        if (!sub) {
            c->r[8] = 0x000FFFFFu;
            c->r[14] = (c->r[14] & c->r[8]) | ARG(0);
            c->r[8] = c->r[10] < c->r[11];
            c->r[9] = c->r[13] - c->r[14];
            c->r[2] = c->r[10] - c->r[11];
        } else {
            c->r[8] -= c->r[5];
            c->r[9] = (int32_t)c->r[8] < 32;
            int big = c->r[9] == 0;
            c->r[9] = 0x20;
            if (!big) {
                c->r[9] -= c->r[8];
                c->r[14] <<= c->r[8] & 31;
                c->r[9] = c->r[11] >> (c->r[9] & 31);
                c->r[14] |= c->r[9];
                c->r[11] <<= c->r[8] & 31;
                c->r[8] = c->r[10] < c->r[11];
                c->r[9] = c->r[13] - c->r[14];
                c->r[2] = c->r[10] - c->r[11];
            } else {
                c->r[14] = c->r[8] - 32;
                c->r[14] = c->r[11] << (c->r[14] & 31);
                c->r[11] = 0;
                c->r[8] = 0;
                c->r[9] = c->r[13] - c->r[14];
                c->r[2] = c->r[10];
            }
        }
    }
    /* fixed point fmod: n = ix - iy subtract-and-shift steps (t1:v0 the difference, t0 its
       borrow) */
    c->r[3] = c->r[6] - c->r[5];
    {
        int none = c->r[3] == 0;
        c->r[6] = c->r[3] - 1;
        if (none) goto last;
    }
    for (;;) {
        c->r[3] = c->r[8];
        c->r[8] = c->r[9];
        if (c->r[3] != 0) c->r[8] = c->r[9] - 1;
        {
            int pos = (int32_t)c->r[8] >= 0;
            c->r[9] = c->r[8] | c->r[2];
            if (!pos) {
                /* hz < 0: hx = hx + hx + (lx >> 31); lx += lx */
                c->r[13] += c->r[13];
                c->r[8] = c->r[10] >> 31;
                c->r[13] += c->r[8];
                c->r[10] += c->r[10];
            } else {
                int zero = c->r[9] == 0;
                c->r[13] = c->r[8] + c->r[8];
                if (zero) { fmod_zero(c); goto out; }   /* exact: a signed zero */
                c->r[8] = c->r[2] >> 31;
                c->r[13] += c->r[8];
                c->r[10] = c->r[2] + c->r[2];
            }
        }
        c->r[8] = c->r[10] < c->r[11];
        c->r[3] = c->r[6] - 1;
        c->r[9] = c->r[13] - c->r[14];
        c->r[2] = c->r[10] - c->r[11];
        c->r[15] = c->r[6];
        c->r[6] = c->r[3];
        if (c->r[15] == 0) break;
    }
last:
    c->r[6] = c->r[9];
    if (c->r[8] != 0) c->r[6] = c->r[9] - 1;
    if ((int32_t)c->r[6] < 0) c->r[6] = c->r[13] | c->r[10];
    else {
        c->r[13] = c->r[6];
        c->r[10] = c->r[2];
        c->r[6] = c->r[13] | c->r[10];
    }
    {
        int zero = c->r[6] == 0;
        c->r[6] = (int32_t)c->r[13] < (int32_t)ARG(0);
        if (zero) { fmod_zero(c); goto out; }
    }
    if (c->r[6] != 0) {
        /* normalise: shift up until the hidden bit, iy down with it */
        c->r[13] += c->r[13];
        for (;;) {
            c->r[6] = c->r[10] >> 31;
            c->r[13] += c->r[6];
            c->r[10] += c->r[10];
            c->r[6] = (int32_t)c->r[13] < (int32_t)ARG(0);
            c->r[5] -= 1;
            if (c->r[6] == 0) break;
            c->r[13] += c->r[13];
        }
        c->r[7] = (int32_t)c->r[5] < -1022;
    }
    if (c->r[7] == 0) {
        /* a normal result */
        c->r[5] += 0x3FF;
        ARG(0) = c->r[13] - ARG(0);
        c->r[5] <<= 20;
        ARG(0) = (ARG(0) | c->r[5]) | c->r[12];
        *W(c->r[29] + 20) = ARG(0);
        *W(c->r[29] + 16) = c->r[10];
        c->r[3] = *W(c->r[29] + 20);
        c->r[2] = *W(c->r[29] + 16);
        goto out;
    }
    /* a subnormal result: shifted down by -1022 - iy */
    ARG(0) = 0xFFFFFC02u;
    c->r[5] = ARG(0) - c->r[5];
    ARG(0) = (int32_t)c->r[5] < 21;
    {
        int far = ARG(0) == 0;
        ARG(0) = (int32_t)c->r[5] < 32;
        if (!far) {
            ARG(0) = 0x20 - c->r[5];
            ARG(0) = c->r[13] << (ARG(0) & 31);
            c->r[10] >>= c->r[5] & 31;
            c->r[13] = (uint32_t)((int32_t)c->r[13] >> (c->r[5] & 31));
            c->r[10] |= ARG(0);
            c->r[13] |= c->r[12];
        } else if (ARG(0) != 0) {
            ARG(0) = 0x20 - c->r[5];
            ARG(0) = c->r[13] << (ARG(0) & 31);
            c->r[10] >>= c->r[5] & 31;
            c->r[10] = ARG(0) | c->r[10];
            c->r[13] = c->r[12];
        } else {
            ARG(0) = 0x20;
            c->r[10] = c->r[5] - 32;
            c->r[10] = (uint32_t)((int32_t)c->r[13] >> (c->r[10] & 31));
            c->r[13] = c->r[12];
        }
    }
    *W(c->r[29] + 28) = c->r[13];
    *W(c->r[29] + 24) = c->r[10];
    c->r[3] = *W(c->r[29] + 28);
    c->r[2] = *W(c->r[29] + 24);
    goto out;
invalid:
    c->r[5] = c->r[3]; c->r[7] = c->r[9]; ARG(0) = c->r[2]; c->r[6] = c->r[8];
    f_089FB330(c);                 /* x * y */
    c->r[5] = c->r[3]; c->r[7] = c->r[3]; ARG(0) = c->r[2]; c->r[6] = c->r[2];
    f_089FB6A8(c);                 /* / itself */
out:
    c->r[31] = *W(c->r[29] + 32);
    c->r[29] += 0x30;
}

SFA_FUNC(089F7E9C, lib_fmod) { fmod_run(c, FM_START); }

/* Where the original branches into the ilogb loops. */
SFA_FUNC(089F7FE4, lib_fmod_at_ix_loop) { fmod_run(c, FM_IX_LOOP); }

SFA_FUNC(089F8004, lib_fmod_at_ix_normal) { fmod_run(c, FM_IX_NORMAL); }

SFA_FUNC(089F8040, lib_fmod_at_iy_loop) { fmod_run(c, FM_IY_LOOP); }

SFA_FUNC(089F8060, lib_fmod_at_iy_normal) { fmod_run(c, FM_IY_NORMAL); }


#define LK(off) (0x08AE0000u - (off))
#define K_TWO54   30136u   /* 2^54 */
#define K_ZERO    30072u
#define K_MTWO54  30032u   /* -2^54 */
#define K_ONE     30176u
#define K_LN2HI   30152u
#define K_LN2LO   30144u
#define K_THIRD   30024u   /* 0.33333333333333333 */
#define K_HALF    30016u
#define K_TWO     30008u
#define K_LG1     30128u
#define K_LG2     30120u
#define K_LG3     30112u
#define K_LG4     30104u
#define K_LG5     30096u
#define K_LG6     30088u
#define K_LG7     30080u
#define DADD f_089FB254
#define DSUB f_089FB2BC
#define DMUL f_089FB330
#define DDIV f_089FB6A8

void f_089FB254(Cpu *c);
void f_089FB2BC(Cpu *c);
void f_089FB330(Cpu *c);
void f_089FB6A8(Cpu *c);
void f_089FB8CC(Cpu *c);
void f_089FB928(Cpu *c);

/* A soft-float call on two doubles held as word pairs: a0:a1 and a2:a3 (lo, hi), the result
 * in v0:v1. fn is one of the library's double add / sub / mul / div. */
static void dcall(Cpu *c, void (*fn)(Cpu *), uint32_t back, uint32_t alo, uint32_t ahi,
                  uint32_t blo, uint32_t bhi) {
    ARG(0) = alo; c->r[5] = ahi; c->r[6] = blo; c->r[7] = bhi;
    c->r[31] = back; fn(c);
}

/* the constant at LK(off) as the second operand */
static void dcall_k(Cpu *c, void (*fn)(Cpu *), uint32_t back, uint32_t alo, uint32_t ahi, uint32_t off) {
    dcall(c, fn, back, alo, ahi, *W(LK(off)), *W(LK(off) + 4));
}

static void log_out(Cpu *c) {
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 56);
    c->r[17] = *W(sp + 60);
    c->r[18] = *W(sp + 64);
    c->r[19] = *W(sp + 68);
    c->r[20] = *W(sp + 72);
    c->r[21] = *W(sp + 76);
    c->r[22] = *W(sp + 80);
    c->r[23] = *W(sp + 84);
    c->r[30] = *W(sp + 88);
    c->r[31] = *W(sp + 92);
    c->r[29] += 0x60;
}

/* (x as a0:a1): the C library's log (fdlibm's __ieee754_log) on a word-pair double through the
 * library's soft-float calls (0x089FB254 add, 0x089FB2BC sub, 0x089FB330 mul, 0x089FB6A8
 * div, 0x089FB8CC compare, 0x089FB928 int to double), kept to the original's call order and
 * saved registers. log(0) = -2^54 / 0, log(x < 0) = 0 / 0, log(inf or NaN) = x + x; x is split
 * as 2^k (1 + f) with sqrt(2)/2 < 1 + f < sqrt(2); a tiny f uses the short series, else
 * s = f / (2 + f) and the Lg1..Lg7 polynomial. A 0x60 frame keeping s0..s7, fp and ra. */
SFA_FUNC(089F8308, lib_log) {
    c->r[29] -= 0x60;
    uint32_t sp = c->r[29];
    *W(sp + 4) = c->r[5];
    *W(sp) = ARG(0);
    c->r[8] = *W(sp + 4);                   /* hx */
    *W(sp + 64) = c->r[18];
    c->r[18] = 0x100000;
    *W(sp + 56) = c->r[16];
    c->r[9] = *W(sp);                       /* lx */
    c->r[16] = 0;                           /* k */
    c->r[7] = c->r[5];
    c->r[10] = (int32_t)c->r[8] < 0x100000;
    *W(sp + 60) = c->r[17];
    *W(sp + 68) = c->r[19];
    *W(sp + 72) = c->r[20];
    *W(sp + 76) = c->r[21];
    *W(sp + 80) = c->r[22];
    *W(sp + 84) = c->r[23];
    *W(sp + 88) = c->r[30];
    *W(sp + 92) = c->r[31];
    c->r[6] = ARG(0);
    if (c->r[10] != 0) {
        /* x < 2^-1022 */
        ARG(0) = (c->r[8] & 0x7FFFFFFFu) | c->r[9];
        {
            int nonzero = ARG(0) != 0;
            ARG(0) = 0x08AE0000u;
            if (!nonzero) {
                c->r[6] = 0x08AE0000u;
                dcall(c, DDIV, 0x089F838Cu, *W(LK(K_MTWO54)), *W(LK(K_MTWO54) + 4),
                      *W(LK(K_ZERO)), *W(LK(K_ZERO) + 4));
                log_out(c);
                return;
            }
        }
        if ((int32_t)c->r[8] < 0) {
            c->r[9] = *W(LK(K_ZERO) + 4);
            c->r[8] = *W(LK(K_ZERO));
            dcall(c, DDIV, 0x089F841Cu, c->r[8], c->r[9], c->r[8], c->r[9]);
            log_out(c);
            return;
        }
        /* subnormal: scaled up by 2^54 */
        c->r[9] = *W(LK(K_TWO54) + 4);
        c->r[8] = *W(LK(K_TWO54));
        c->r[16] = 0xFFFFFFCAu;             /* k = -54 */
        dcall(c, DMUL, 0x089F83E8u, c->r[6], c->r[7], c->r[8], c->r[9]);
        c->r[7] = c->r[3];
        c->r[6] = c->r[2];
        *W(sp + 12) = c->r[7];
        *W(sp + 8) = c->r[6];
        c->r[8] = *W(sp + 12);
    }
    ARG(0) = (int32_t)c->r[8] < 0x7FF00000;
    c->r[5] = 0x100000;
    if (ARG(0) == 0) {
        /* inf or NaN: x + x */
        dcall(c, DADD, 0x089F84F4u, c->r[6], c->r[7], c->r[6], c->r[7]);
        log_out(c);
        return;
    }
    ARG(0) = (uint32_t)((int32_t)c->r[8] >> 20);
    c->r[17] = 0x000FFFFFu;
    ARG(0) = c->r[16] + ARG(0);
    c->r[16] = c->r[8] & c->r[17];          /* hx & 0xfffff */
    c->r[5] = (c->r[16] + 0x95F64) & c->r[18];
    c->r[18] = ARG(0) - 1023;
    *W(sp + 20) = c->r[7];
    ARG(0) = c->r[5] ^ 0x3FF00000u;
    *W(sp + 16) = c->r[6];
    ARG(0) = c->r[16] | ARG(0);
    *W(sp + 20) = ARG(0);                   /* x normalised to [sqrt(2)/2, sqrt(2)) */
    ARG(0) = (uint32_t)((int32_t)c->r[5] >> 20);
    c->r[7] = *W(sp + 20);
    c->r[18] += ARG(0);                     /* k */
    c->r[6] = *W(sp + 16);
    c->r[9] = *W(LK(K_ONE) + 4);
    c->r[8] = *W(LK(K_ONE));
    dcall(c, DSUB, 0x089F84C8u, c->r[6], c->r[7], c->r[8], c->r[9]);   /* f = x - 1 */
    ARG(0) = (c->r[16] + 2) & c->r[17];
    c->r[21] = c->r[3];
    ARG(0) = (int32_t)ARG(0) < 3;
    c->r[20] = c->r[2];
    if (ARG(0) != 0) {
        /* |f| < 2^-20 */
        c->r[17] = *W(LK(K_ZERO) + 4);
        c->r[16] = *W(LK(K_ZERO));
        dcall(c, f_089FB8CC, 0x089F8544u, c->r[20], c->r[21], c->r[16], c->r[17]);
        if (c->r[2] == 0) {
            /* f == 0: k * ln2 (0 for k 0) */
            if (c->r[18] == 0) {
                c->r[3] = c->r[17];
                c->r[2] = c->r[16];
                log_out(c);
                return;
            }
            ARG(0) = c->r[18]; f_089FB928(c);
            c->r[17] = c->r[3];
            c->r[16] = c->r[2];
            dcall_k(c, DMUL, 0x089F857Cu, c->r[16], c->r[17], K_LN2HI);
            c->r[19] = c->r[3];
            c->r[18] = c->r[2];
            dcall_k(c, DMUL, 0x089F859Cu, c->r[16], c->r[17], K_LN2LO);
            dcall(c, DADD, 0x089F85B0u, c->r[18], c->r[19], c->r[2], c->r[3]);
            log_out(c);
            return;
        }
        /* R = f * f * (0.5 - f / 3) */
        c->r[5] = c->r[21];
        dcall(c, DMUL, 0x089F8624u, c->r[20], c->r[21], c->r[20], c->r[21]);
        c->r[17] = c->r[3];
        c->r[16] = c->r[2];
        dcall_k(c, DMUL, 0x089F8644u, c->r[20], c->r[21], K_THIRD);
        dcall(c, DSUB, 0x089F865Cu, *W(LK(K_HALF)), *W(LK(K_HALF) + 4), c->r[2], c->r[3]);
        dcall(c, DMUL, 0x089F8670u, c->r[16], c->r[17], c->r[2], c->r[3]);
        c->r[17] = c->r[3];
        c->r[16] = c->r[2];
        if (c->r[18] == 0) {
            dcall(c, DSUB, 0x089F8690u, c->r[20], c->r[21], c->r[16], c->r[17]);   /* f - R */
            log_out(c);
            return;
        }
        /* dk * ln2_hi - ((R - dk * ln2_lo) - f) */
        ARG(0) = c->r[18]; f_089FB928(c);
        c->r[19] = c->r[3];
        c->r[18] = c->r[2];
        dcall_k(c, DMUL, 0x089F86E8u, c->r[18], c->r[19], K_LN2HI);
        c->r[23] = c->r[3];
        c->r[22] = c->r[2];
        dcall_k(c, DMUL, 0x089F8708u, c->r[18], c->r[19], K_LN2LO);
        dcall(c, DSUB, 0x089F871Cu, c->r[16], c->r[17], c->r[2], c->r[3]);
        dcall(c, DSUB, 0x089F8730u, c->r[2], c->r[3], c->r[20], c->r[21]);
        dcall(c, DSUB, 0x089F8744u, c->r[22], c->r[23], c->r[2], c->r[3]);
        log_out(c);
        return;
    }
    /* s = f / (2 + f), z = s * s, w = z * z */
    ARG(0) = 0x08AE0000u;
    c->r[19] = c->r[16];                    /* i = hx & 0xfffff */
    dcall_k(c, DADD, 0x089F878Cu, c->r[20], c->r[21], K_TWO);
    *W(sp + 52) = c->r[21];
    *W(sp + 48) = c->r[20];
    dcall(c, DDIV, 0x089F87A8u, c->r[20], c->r[21], c->r[2], c->r[3]);
    c->r[17] = c->r[3];
    c->r[16] = c->r[2];
    ARG(0) = c->r[18]; f_089FB928(c);   /* dk */
    *W(sp + 44) = c->r[17];
    *W(sp + 40) = c->r[16];
    *W(sp + 36) = c->r[3];
    *W(sp + 32) = c->r[2];
    dcall(c, DMUL, 0x089F87DCu, c->r[16], c->r[17], c->r[16], c->r[17]);
    c->r[23] = c->r[3];
    c->r[22] = c->r[2];
    c->r[30] = c->r[19] - 0x6147A;
    dcall(c, DMUL, 0x089F8804u, c->r[22], c->r[23], c->r[22], c->r[23]);
    ARG(0) = 0x6B851;
    c->r[19] = 0x6B851 - c->r[19];
    c->r[17] = c->r[3];
    c->r[16] = c->r[2];
    /* t1 = w * (Lg2 + w * (Lg4 + w * Lg6)) */
    dcall_k(c, DMUL, 0x089F8830u, c->r[16], c->r[17], K_LG6);
    dcall_k(c, DADD, 0x089F8848u, c->r[2], c->r[3], K_LG4);
    dcall(c, DMUL, 0x089F885Cu, c->r[16], c->r[17], c->r[2], c->r[3]);
    dcall_k(c, DADD, 0x089F8874u, c->r[2], c->r[3], K_LG2);
    dcall(c, DMUL, 0x089F8888u, c->r[16], c->r[17], c->r[2], c->r[3]);
    c->r[21] = c->r[3];
    c->r[20] = c->r[2];
    /* t2 = z * (Lg1 + w * (Lg3 + w * (Lg5 + w * Lg7))) */
    dcall_k(c, DMUL, 0x089F88A8u, c->r[16], c->r[17], K_LG7);
    dcall_k(c, DADD, 0x089F88C0u, c->r[2], c->r[3], K_LG5);
    dcall(c, DMUL, 0x089F88D4u, c->r[16], c->r[17], c->r[2], c->r[3]);
    dcall_k(c, DADD, 0x089F88ECu, c->r[2], c->r[3], K_LG3);
    dcall(c, DMUL, 0x089F8900u, c->r[16], c->r[17], c->r[2], c->r[3]);
    dcall_k(c, DADD, 0x089F8918u, c->r[2], c->r[3], K_LG1);
    dcall(c, DMUL, 0x089F892Cu, c->r[22], c->r[23], c->r[2], c->r[3]);
    c->r[19] = c->r[30] | c->r[19];         /* i */
    dcall(c, DADD, 0x089F8944u, c->r[20], c->r[21], c->r[2], c->r[3]);   /* R = t2 + t1 */
    c->r[5] = c->r[3];
    ARG(0) = c->r[2];
    *W(sp + 28) = c->r[5];
    *W(sp + 24) = ARG(0);
    c->r[17] = *W(sp + 44);
    c->r[16] = *W(sp + 40);
    c->r[21] = *W(sp + 52);
    c->r[20] = *W(sp + 48);
    if ((int32_t)c->r[19] > 0) {
        /* hfsq = 0.5 * f * f */
        c->r[30] = c->r[18];
        dcall_k(c, DMUL, 0x089F8984u, c->r[20], c->r[21], K_HALF);
        dcall(c, DMUL, 0x089F8998u, c->r[2], c->r[3], c->r[20], c->r[21]);
        c->r[19] = c->r[3];
        c->r[18] = c->r[2];
        dcall(c, DADD, 0x089F89B4u, *W(sp + 24), *W(sp + 28), c->r[18], c->r[19]);
        dcall(c, DMUL, 0x089F89C8u, c->r[16], c->r[17], c->r[2], c->r[3]);   /* s * (hfsq + R) */
        c->r[23] = c->r[3];
        c->r[22] = c->r[2];
        if (c->r[30] == 0) {
            /* f - (hfsq - s * (hfsq + R)) */
            dcall(c, DSUB, 0x089F89E8u, c->r[18], c->r[19], c->r[22], c->r[23]);
            dcall(c, DSUB, 0x089F89FCu, c->r[20], c->r[21], c->r[2], c->r[3]);
            log_out(c);
            return;
        }
        /* dk * ln2_hi - ((hfsq - (s * (hfsq + R) + dk * ln2_lo)) - f) */
        *W(sp + 52) = c->r[21];
        *W(sp + 48) = c->r[20];
        c->r[17] = *W(sp + 36);
        c->r[16] = *W(sp + 32);
        dcall_k(c, DMUL, 0x089F8A2Cu, c->r[16], c->r[17], K_LN2HI);
        c->r[21] = c->r[3];
        c->r[20] = c->r[2];
        dcall_k(c, DMUL, 0x089F8A4Cu, c->r[16], c->r[17], K_LN2LO);
        dcall(c, DADD, 0x089F8A60u, c->r[22], c->r[23], c->r[2], c->r[3]);
        dcall(c, DSUB, 0x089F8A74u, c->r[18], c->r[19], c->r[2], c->r[3]);
        dcall(c, DSUB, 0x089F8A88u, c->r[2], c->r[3], *W(sp + 48), *W(sp + 52));
        dcall(c, DSUB, 0x089F8A9Cu, c->r[20], c->r[21], c->r[2], c->r[3]);
        log_out(c);
        return;
    }
    /* s * (f - R) */
    c->r[22] = c->r[18];
    dcall(c, DSUB, 0x089F8AE4u, c->r[20], c->r[21], ARG(0), c->r[5]);
    dcall(c, DMUL, 0x089F8AF8u, c->r[16], c->r[17], c->r[2], c->r[3]);
    c->r[19] = c->r[3];
    c->r[18] = c->r[2];
    if (c->r[22] == 0) {
        dcall(c, DSUB, 0x089F8B18u, c->r[20], c->r[21], c->r[18], c->r[19]);   /* f - s * (f - R) */
        log_out(c);
        return;
    }
    /* dk * ln2_hi - ((s * (f - R) - dk * ln2_lo) - f) */
    c->r[17] = *W(sp + 36);
    c->r[16] = *W(sp + 32);
    dcall_k(c, DMUL, 0x089F8B40u, c->r[16], c->r[17], K_LN2HI);
    c->r[23] = c->r[3];
    c->r[22] = c->r[2];
    dcall_k(c, DMUL, 0x089F8B60u, c->r[16], c->r[17], K_LN2LO);
    dcall(c, DSUB, 0x089F8B74u, c->r[18], c->r[19], c->r[2], c->r[3]);
    dcall(c, DSUB, 0x089F8B88u, c->r[2], c->r[3], c->r[20], c->r[21]);
    dcall(c, DSUB, 0x089F8B9Cu, c->r[22], c->r[23], c->r[2], c->r[3]);
    log_out(c);
}


#define K_L10_2LO   30048u   /* log10(2) low part */
#define K_IVLN10    30064u   /* 1 / ln(10) */
#define K_L10_2HI   30056u   /* log10(2) high part */

void f_089F8308(Cpu *c);
void f_089FB254(Cpu *c);
void f_089FB330(Cpu *c);
void f_089FB6A8(Cpu *c);
void f_089FB928(Cpu *c);

/* A soft-float call on two word-pair doubles (a0:a1, a2:a3), the result in v0:v1. */
static void dcall2(Cpu *c, void (*fn)(Cpu *), uint32_t back, uint32_t alo, uint32_t ahi,
                   uint32_t blo, uint32_t bhi) {
    ARG(0) = alo; c->r[5] = ahi; c->r[6] = blo; c->r[7] = bhi;
    c->r[31] = back; fn(c);
}

static void dcall2_k(Cpu *c, void (*fn)(Cpu *), uint32_t back, uint32_t alo, uint32_t ahi, uint32_t off) {
    dcall2(c, fn, back, alo, ahi, *W(LK(off)), *W(LK(off) + 4));
}

static void log10_out(Cpu *c) {
    uint32_t sp = c->r[29];
    c->r[16] = *W(sp + 40);
    c->r[17] = *W(sp + 44);
    c->r[18] = *W(sp + 48);
    c->r[19] = *W(sp + 52);
    c->r[20] = *W(sp + 56);
    c->r[21] = *W(sp + 60);
    c->r[31] = *W(sp + 64);
    c->r[29] += 0x50;
}

/* (x as a0:a1): the C library's log10 (fdlibm's __ieee754_log10) on a word-pair double:
 * log10(0) = -2^54 / 0, below 0 0 / 0, inf or NaN x + x; else with x = 2^n m (n = k + i, m's
 * exponent made 0 or -1 by the sign of n), y = n: y log10_2lo + ivln10 log(m) (0x089F8308)
 * + y log10_2hi. A 0x50 frame keeping s0..s5 and ra. */
SFA_FUNC(089F8BCC, lib_log10) {
    c->r[29] -= 0x50;
    uint32_t sp = c->r[29];
    *W(sp + 20) = c->r[5];
    *W(sp + 16) = ARG(0);
    c->r[7] = *W(sp + 20);                  /* hx */
    c->r[8] = 0x100000;
    *W(sp + 44) = c->r[17];
    *W(sp + 48) = c->r[18];
    c->r[6] = *W(sp + 16);                  /* lx */
    c->r[18] = 0;                           /* k */
    c->r[17] = c->r[5];
    c->r[8] = (int32_t)c->r[7] < (int32_t)c->r[8];
    *W(sp + 40) = c->r[16];
    *W(sp + 52) = c->r[19];
    *W(sp + 56) = c->r[20];
    *W(sp + 60) = c->r[21];
    *W(sp + 64) = c->r[31];
    c->r[16] = ARG(0);
    if (c->r[8] != 0) {
        /* x < 2^-1022 */
        ARG(0) = (c->r[7] & 0x7FFFFFFFu) | c->r[6];
        {
            int nonzero = ARG(0) != 0;
            ARG(0) = 0x08AE0000u;
            if (!nonzero) {
                c->r[6] = 0x08AE0000u;
                dcall2(c, f_089FB6A8, 0x089F8C44u, *W(LK(K_MTWO54)), *W(LK(K_MTWO54) + 4),
                       *W(LK(K_ZERO)), *W(LK(K_ZERO) + 4));
                log10_out(c);
                return;
            }
        }
        if ((int32_t)c->r[7] < 0) {
            c->r[9] = *W(LK(K_ZERO) + 4);
            c->r[8] = *W(LK(K_ZERO));
            dcall2(c, f_089FB6A8, 0x089F8CC0u, c->r[8], c->r[9], c->r[8], c->r[9]);
            log10_out(c);
            return;
        }
        /* subnormal: scaled up by 2^54 */
        c->r[18] = 0xFFFFFFCAu;
        dcall2_k(c, f_089FB330, 0x089F8C8Cu, c->r[16], c->r[17], K_TWO54);
        c->r[17] = c->r[3];
        c->r[16] = c->r[2];
        *W(sp + 28) = c->r[17];
        *W(sp + 24) = c->r[16];
        c->r[7] = *W(sp + 28);
    }
    ARG(0) = (int32_t)c->r[7] < 0x7FF00000;
    {
        int finite = ARG(0) != 0;
        ARG(0) = (uint32_t)((int32_t)c->r[7] >> 20);
        if (!finite) {
            dcall2(c, f_089FB254, 0x089F8D08u, c->r[16], c->r[17], c->r[16], c->r[17]);
            log10_out(c);
            return;
        }
    }
    ARG(0) = c->r[18] + ARG(0) - 1023;
    c->r[5] = (ARG(0) & 0x80000000u) >> 31;          /* i: 1 for a negative exponent */
    c->r[6] = 0x000FFFFFu;
    c->r[8] = 0x3FF;
    c->r[6] = c->r[7] & c->r[6];
    c->r[7] = (c->r[8] - c->r[5]) << 20;
    c->r[18] = c->r[6] | c->r[7];                    /* m's high word */
    ARG(0) = c->r[5] + ARG(0);
    f_089FB928(c);           /* y = n */
    *W(sp + 36) = c->r[17];
    *W(sp + 32) = c->r[16];
    *W(sp + 36) = c->r[18];
    c->r[17] = *W(sp + 36);
    c->r[16] = *W(sp + 32);
    c->r[21] = c->r[3];
    c->r[20] = c->r[2];
    dcall2_k(c, f_089FB330, 0x089F8D98u, c->r[20], c->r[21], K_L10_2LO);
    c->r[19] = c->r[3];
    c->r[18] = c->r[2];
    ARG(0) = c->r[16]; c->r[5] = c->r[17];
    f_089F8308(c);           /* log(m) */
    dcall2_k(c, f_089FB330, 0x089F8DC4u, c->r[2], c->r[3], K_IVLN10);
    dcall2(c, f_089FB254, 0x089F8DD8u, c->r[18], c->r[19], c->r[2], c->r[3]);
    c->r[17] = c->r[3];
    c->r[16] = c->r[2];
    dcall2_k(c, f_089FB330, 0x089F8DF8u, c->r[20], c->r[21], K_L10_2HI);
    dcall2(c, f_089FB254, 0x089F8E0Cu, c->r[16], c->r[17], c->r[2], c->r[3]);
    log10_out(c);
}


#define WRAP20(back, fn) wrap(c, 0x20, 16, back, fn)

void f_089F33C0(Cpu *c);

/* One call inside a frame of `frame` bytes with the return address kept at `slot` (+16 in a 0x20
   frame, +0 in a 0x10 one), as the original wrappers do; the callee gets every argument register as
   it came in, and `back` as its return address. */
static void wrap(Cpu *c, uint32_t frame, uint32_t slot, uint32_t back, void (*fn)(Cpu *)) {
    uint32_t ra = c->r[31];
    c->r[29] -= frame;
    *W(c->r[29] + slot) = ra;
    c->r[31] = back;
    fn(c);
    c->r[31] = ra;
    c->r[29] += frame;
}

SFA_FUNC(089E0540, call_089F33C0) { WRAP20(0x089E0550u, f_089F33C0); }

