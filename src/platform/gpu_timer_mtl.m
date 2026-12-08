/* The GPU timer's Metal part (gpu_timer_sdlgpu.c, 0.313.0, GitHub issue 24): a Metal command buffer keeps its
 * own GPUStartTime and GPUEndTime (seconds, one clock for all of them, macOS 10.15 on), so a pair needs no
 * query: a handler added before it is committed copies them when it completes. That runs on Metal's own
 * thread, so it writes only while the slot still holds the frame it was added in (GEN == WANT) and counts
 * itself done last. Built from the same code as Vulkan and Direct3D 12 but not yet run on a Mac. */
#if defined(__APPLE__) && defined(A3MX_SDL)
#import <Metal/Metal.h>
#include <stdint.h>

void gpu_timer_mtl_pair(void *mtl_cmd, volatile uint64_t *start_end, volatile int *done, volatile uint64_t *gen, uint64_t want) {
    id<MTLCommandBuffer> cb = (__bridge id<MTLCommandBuffer>)mtl_cmd;
    if (!cb) return;
    [cb addCompletedHandler:^(id<MTLCommandBuffer> b) {
        if (*gen != want || b.status != MTLCommandBufferStatusCompleted) return;
        start_end[0] = (uint64_t)(b.GPUStartTime * 1e9);
        start_end[1] = (uint64_t)(b.GPUEndTime * 1e9);
        __atomic_add_fetch(done, 1, __ATOMIC_RELEASE);
    }];
}
#else
typedef int gpu_timer_mtl_unused;
#endif
