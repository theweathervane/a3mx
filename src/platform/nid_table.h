/* The OS functions the game imports, by NID (nid_table.c, written by tools/recomp/nid_table.py). */
#pragma once
#include "cpu.h"

typedef struct { uint32_t nid; const char *name; GuestFn fn; } NidEntry;

extern const NidEntry nid_table[];        /* sorted by NID */
extern const unsigned nid_count;
