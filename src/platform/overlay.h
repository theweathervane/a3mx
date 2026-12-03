/* The save / load overlay (0.280.0): a picture drawn over the frame as it is shown, not inside the game's
 * own drawing. It stays up through fades, black screens and held frames (rt_hold_display), so the
 * save / load icon reads as the activity it is, not as part of the screen under it.
 *
 * An extension hands over the picture once (rt_overlay_picture) and a function that says, each frame,
 * whether it shows and where (rt_overlay_source). main.c asks it as it presents a frame and draws it on
 * top; while the display is held it shows the last frame again with the picture over it. */
#ifndef A3MX_OVERLAY_H
#define A3MX_OVERLAY_H
#include <stdint.h>

typedef struct RtOverlay {
    float x, y;        /* the picture's centre, in the PSP's 480 x 272 screen */
    float size;        /* its height on that screen (the width follows) */
    float alpha;       /* 1 solid, 0 not seen */
} RtOverlay;

/* 1 and *o filled while the picture shows */
typedef int (*RtOverlayFn)(RtOverlay *o);

void rt_overlay_picture(const uint8_t *rgba, int w, int h);   /* copied; alpha under 128 is clear */
void rt_overlay_source(RtOverlayFn fn);
int  rt_overlay_has_picture(void);

/* main.c: 1 and *o when the picture shows this frame; then rt_overlay_draw onto a frame W x H (any
   multiple of 480 x 272: the scale follows) */
int  rt_overlay_now(RtOverlay *o);
void rt_overlay_draw(uint8_t *rgba, int w, int h, const RtOverlay *o);

#endif
