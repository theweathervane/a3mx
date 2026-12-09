/* The host platform layer: window, input and sound. SDL3 on desktop; a null version for headless tests. */
#pragma once
#include <stdint.h>

int  host_init(int headless, int want_gl);                     /* 0 on failure; want_gl 2: a window for SDL's GPU API (no OpenGL) */
void *host_window(void);                                       /* the SDL_Window (SDL GPU backend), or NULL */
int  host_reopen_gl(void);                                     /* the window again, with OpenGL (SDL GPU wasn't to be had); 0 on failure */
extern void (*host_gpu_vsync)(int on);                         /* SDL GPU backend: VSYNC changed (its present mode) */
extern int host_start_fullscreen;                              /* 1 (default): the window opens full screen; --windowed: 0 */
typedef void *(*HostGetProc)(const char *);
HostGetProc host_gl_getproc(void);                             /* OpenGL 3.3 core context's loader, or NULL */
HostGetProc host_headless_gl(void);                            /* headless test context (A3MX_EGL builds), or NULL */
void host_gl_swap(void);
double host_refresh_hz(void);                                  /* the window's monitor (0 if unknown) */
void host_set_swap_interval(int n);                            /* refreshes per frame (1 - 8), adaptive where offered; 0 if VSYNC is off */
void host_audio_ratio(double r);                               /* play sound r times as fast (pacing.c: SMOOTH) */
void host_set_vsync(int on);                                   /* 1: wait for the monitor; applies at once */
int  host_vsync_available(void);                               /* 0: the display can't wait for the monitor (VSYNC greyed out) */
void host_window_size(int *w, int *h);                         /* drawable size in pixels */
int  host_display_height(void);                                /* the monitor's height in pixels (0 if unknown) */
void host_present(const uint8_t *rgba, int w, int h);          /* one finished frame (RGBA8) */
#define HOST_PADS 8                                            /* pads 1 - 8 (0.332.0; 4 before) */
void host_poll(uint32_t pads[HOST_PADS], uint8_t sticks[HOST_PADS][2]);   /* PSP button bits per player */
int  host_quit_requested(void);
int  host_menu_requested(void);                 /* F2 pressed since the last call: back to the MODE MENU */
int  host_pad_connected(int i);                                /* gamepad i (0-7) present */
void host_audio(int ch, const int16_t *samples, int frames, int stereo, int lvol, int rvol);
void host_shutdown(void);

/* PSP button bits */
#define PSP_SELECT   0x0001u
#define PSP_START    0x0008u
#define PSP_UP       0x0010u
#define PSP_RIGHT    0x0020u
#define PSP_DOWN     0x0040u
#define PSP_LEFT     0x0080u
#define PSP_L        0x0100u
#define PSP_R        0x0200u
#define PSP_TRIANGLE 0x1000u
#define PSP_CIRCLE   0x2000u
#define PSP_CROSS    0x4000u
#define PSP_SQUARE   0x8000u
/* buttons a PSP does not have (modern pads): turned into PSP buttons by the player's config (playercfg.c) */
#define PAD_L2       0x40000000u
#define PAD_R2       0x80000000u
