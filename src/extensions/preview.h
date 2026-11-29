/* PREVIEW: a fight shown from an OPTION MODE screen and back to it (preview.c) */
#pragma once
#include "rt.h"

enum { PREVIEW_SCREEN_SETTING, PREVIEW_PLAYER_CONFIG };
void preview_start(Cpu *c, int from, int pad);   /* from one of the above; pad: who plays (PLAYER CONFIG) */
int preview_on(void);                            /* from the Cross until the screen is back */
int preview_origin(void);                        /* the screen it came from, -1 if none */
int preview_back(int from);                      /* 1 once, as that screen comes back: its cursor to PREVIEW */
const char *preview_return_name(void);           /* that screen's name, for the pause menu's last row */
int preview_ready(void);                         /* PREVIEW can be chosen now (else greyed: a second after one, Cross let go) */
int preview_cross_pad(void);                     /* the pad that has just pressed Cross, or -1 */
