/* EX. DISPLAY > FPS COUNTER (Dan, 7 Dec 2026): the frames that reached the screen in the last second, as a
 * small number at the top centre of the screen, above the fight's clock.
 *
 * It counts what the monitor was given (platform/perf.c perf_fps: a frame counts once its swap has come
 * back), not the frames the game ran: a game that runs every frame but is shown late or slow reads under
 * 60 (0.297.3's fault, a steady 56, would have read 56). The number is taken twice a second so it can be
 * read.
 *
 * Drawn as the game's own text: font 0 (the small one, as the copyright line), asked for through the
 * game's text queue (0x0880A6CC) just before each text pass draws it, so it is on every screen that draws
 * text and takes NORMAL, WIDE and WIDE NATIVE's placing as the rest of the game's text does. Frames the
 * platform holds (a load or a save) keep the last picture and so the last number. */
#include "rt.h"
#include <stdio.h>
#include <string.h>

void f_0880A6CC(Cpu *c);                    /* the game's text: string, font, x, y, colour (text/queue.c) */
int perf_fps(void);                         /* platform/perf.c */
extern int rt_fps_counter;                  /* settings.c: [ex setting] fps_counter */

#define FONT       0                        /* the small font, 8 a letter */
#define COLOUR     9                        /* font 0's white, in its dark red outline */
#define MID_X      192                      /* the 2D library's 384 x 224: the middle, */
#define TOP_Y      1                        /*   the top row but one */
#define TAKEN_EVERY 30                      /* frames between two readings */

static uint32_t str;                        /* the number's text, in the game's memory */
static int shown = -1;
static uint64_t taken_at;

/* selectscreen.c, before each text pass */
void fpscounter_text(Cpu *c) {
    if (!rt_fps_counter) return;
    if (!str && !(str = rt_alloc(8, 1, 16, "fps counter"))) return;
    uint64_t now = rt_vblank_count();
    if (shown < 0 || now - taken_at >= TAKEN_EVERY) { shown = perf_fps(); taken_at = now; }
    char text[8];
    int len = snprintf(text, sizeof text, "%d", shown > 999 ? 999 : shown);
    memcpy(HOST(str), text, (size_t)len + 1);
    uint32_t keep[32]; memcpy(keep, c->r, sizeof keep);
    c->r[4] = str; c->r[5] = FONT; c->r[6] = (uint32_t)(MID_X - 4 * len); c->r[7] = TOP_Y; c->r[8] = COLOUR;
    f_0880A6CC(c);
    memcpy(c->r, keep, sizeof keep);
}
