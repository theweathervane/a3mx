/* The save / load overlay: overlay.h. */
#include "overlay.h"
#include <stdlib.h>
#include <string.h>

static uint8_t *pic;
static int pic_w, pic_h;
static RtOverlayFn source;

void rt_overlay_picture(const uint8_t *rgba, int w, int h) {
    free(pic); pic = NULL; pic_w = pic_h = 0;
    if (!rgba || w <= 0 || h <= 0) return;
    pic = (uint8_t *)malloc((size_t)w * (size_t)h * 4);
    if (!pic) return;
    memcpy(pic, rgba, (size_t)w * (size_t)h * 4);
    pic_w = w; pic_h = h;
}
void rt_overlay_source(RtOverlayFn fn) { source = fn; }
int rt_overlay_has_picture(void) { return pic != NULL; }

int rt_overlay_now(RtOverlay *o) { o->alpha = 1.0f; return pic && source && source(o) && o->size > 0 && o->alpha > 0.0f; }

/* nearest texel, so the pixel art stays sharp at any size */
void rt_overlay_draw(uint8_t *rgba, int w, int h, const RtOverlay *o) {
    if (!pic || !rgba || w <= 0 || h <= 0) return;
    float k = (float)h / 272.0f;                       /* frame pixels per PSP pixel */
    float dh = o->size * k, dw = dh * (float)pic_w / (float)pic_h;
    int x0 = (int)(o->x * k - dw / 2 + 0.5f), y0 = (int)(o->y * k - dh / 2 + 0.5f);
    int x1 = x0 + (int)(dw + 0.5f), y1 = y0 + (int)(dh + 0.5f);
    for (int y = y0 < 0 ? 0 : y0; y < y1 && y < h; y++) {
        int v = (int)((float)(y - y0) * (float)pic_h / (float)(y1 - y0));
        if (v >= pic_h) v = pic_h - 1;
        for (int x = x0 < 0 ? 0 : x0; x < x1 && x < w; x++) {
            int u = (int)((float)(x - x0) * (float)pic_w / (float)(x1 - x0));
            if (u >= pic_w) u = pic_w - 1;
            const uint8_t *s = pic + ((size_t)v * (size_t)pic_w + (size_t)u) * 4;
            if (s[3] < 128) continue;
            uint8_t *d = rgba + ((size_t)y * (size_t)w + (size_t)x) * 4;
            if (o->alpha >= 1.0f) { d[0] = s[0]; d[1] = s[1]; d[2] = s[2]; }
            else for (int ch = 0; ch < 3; ch++) d[ch] = (uint8_t)(d[ch] + (s[ch] - d[ch]) * o->alpha);
            d[3] = 255;
        }
    }
}
