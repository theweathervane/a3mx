/* The GPU's time for each frame on the SDL GPU renderer (ge_sdlgpu.c, 0.313.0, GitHub issue 24), as ge_gl.c's
 * timer queries give it on OpenGL: perf_gpu_time, the gpu_us column of --perf-log and gpu_ms in last_run.txt.
 * SDL_GPU has no timer queries, so they are made with the API's own objects, which the project's SDL patch
 * hands out (cmake/patches/sdl-gpu-native-handles.patch, as FILTER uses them):
 *   Vulkan       a query pool of timestamps: vkCmdWriteTimestamp, read with vkGetQueryPoolResults;
 *   Direct3D 12  a timestamp query heap: EndQuery, ResolveQueryData into a readback buffer;
 *   Metal        the command buffer's own GPUStartTime / GPUEndTime (gpu_timer_mtl.m), as it completes.
 *
 * Each command buffer of a frame gets a pair: a timestamp when ge_sdlgpu.c acquires it, before anything is
 * recorded, and one just before it is submitted. A frame mostly has one command buffer; FILTER makes it two
 * (shader_sdlgpu.c submits the filter chain's), and a readback (--dump) adds one. The frame's time is what
 * its pairs cover, a stretch two of them share counted once: so the CPU's wait for the swapchain between
 * FILTER's command buffer and the present's is not counted, as OpenGL's query leaves out the swap. As on
 * OpenGL, the frame's draw into the window is in it.
 *
 * Read back NFRAME - 1 frames later, once the fence of the frame's last command buffer has signalled: the
 * CPU never waits for the GPU (a frame whose results aren't there yet is skipped, as OpenGL's are). Without
 * the patch, or on a device that can't time (Vulkan: a queue with no timestamp bits), nothing is timed and
 * gpu_ms stays out of last_run.txt, as before. */
#include "rt.h"
#include "perf.h"
#include <string.h>

#ifdef A3MX_SDL
#include "vk_min/vulkan/vulkan.h"
#ifdef _WIN32
#define COBJMACROS
#include <windows.h>
#include <d3d12.h>
#endif
#include <SDL3/SDL.h>
#include <SDL3/SDL_vulkan.h>

#define NFRAME 4                /* frames in the ring: a frame's results are read when its slot comes round again */
#define NPAIR 4                 /* command buffers timed in one frame (more are left out) */
#define NQUERY (NFRAME * NPAIR * 2)

enum { T_NONE, T_VULKAN, T_D3D12, T_METAL };
static int api;
static SDL_GPUDevice *dev;
typedef void *(SDLCALL *NativeCbFn)(SDL_GPUCommandBuffer *);
static NativeCbFn native_cb;

typedef struct {
    int pairs;                  /* command buffers timed (each a begin and an end) */
    SDL_GPUFence *fence;        /* the frame's last timed submit */
    uint64_t gen;               /* which frame the slot holds (Metal's handlers check it) */
    volatile int metal_done;    /* Metal: command buffers whose handler has filled t[] */
    volatile uint64_t t[NPAIR][2];   /* Metal: GPUStartTime / GPUEndTime in ns */
} Slot;
static Slot slots[NFRAME];
static uint64_t frame;          /* this ring's own frame count */
static SDL_GPUCommandBuffer *open_cb;   /* the command buffer with a begin and no end yet */
static int open_pair;
static int waiting;             /* the next slot's frame is still with the GPU: frames go untimed until it is done */
static double ns_per_tick;

/* Vulkan */
static VkDevice vk_device;
static VkQueryPool vk_pool;
static uint64_t vk_mask;        /* the queue's timestamp bits */
static PFN_vkCmdResetQueryPool vk_reset;
static PFN_vkCmdWriteTimestamp vk_write;
static PFN_vkGetQueryPoolResults vk_results;

#ifdef _WIN32
/* Direct3D 12 (the IIDs as d3d12.h has them, so no dxguid library is needed) */
static const GUID iid_query_heap = { 0x0d9658ae, 0xed45, 0x469e, { 0xa6, 0x1d, 0x97, 0x0e, 0xc5, 0x83, 0xca, 0xb4 } };
static const GUID iid_resource = { 0x696442be, 0xa72e, 0x4059, { 0xbc, 0x79, 0x5b, 0x5c, 0x98, 0x04, 0x0f, 0xad } };
static ID3D12QueryHeap *d3d_heap;
static ID3D12Resource *d3d_readback;
#endif

#ifdef __APPLE__
void gpu_timer_mtl_pair(void *mtl_cmd, volatile uint64_t *start_end, volatile int *done, volatile uint64_t *gen, uint64_t want);   /* gpu_timer_mtl.m */
#endif

static const char *init_vulkan(SDL_PropertiesID pr) {
    VkInstance inst = (VkInstance)SDL_GetPointerProperty(pr, "SDL.gpu.device.vulkan.instance", NULL);
    VkPhysicalDevice phys = (VkPhysicalDevice)SDL_GetPointerProperty(pr, "SDL.gpu.device.vulkan.physical_device", NULL);
    vk_device = (VkDevice)SDL_GetPointerProperty(pr, "SDL.gpu.device.vulkan.device", NULL);
    uint32_t family = (uint32_t)SDL_GetNumberProperty(pr, "SDL.gpu.device.vulkan.queue_family_index", 0);
    PFN_vkGetInstanceProcAddr gipa = (PFN_vkGetInstanceProcAddr)SDL_Vulkan_GetVkGetInstanceProcAddr();
    if (!inst || !phys || !vk_device || !gipa) return "SDL gave no Vulkan device";
    PFN_vkGetDeviceProcAddr gdpa = (PFN_vkGetDeviceProcAddr)gipa(inst, "vkGetDeviceProcAddr");
    PFN_vkGetPhysicalDeviceProperties props = (PFN_vkGetPhysicalDeviceProperties)gipa(inst, "vkGetPhysicalDeviceProperties");
    PFN_vkGetPhysicalDeviceQueueFamilyProperties families = (PFN_vkGetPhysicalDeviceQueueFamilyProperties)gipa(inst, "vkGetPhysicalDeviceQueueFamilyProperties");
    PFN_vkCreateQueryPool create = gdpa ? (PFN_vkCreateQueryPool)gdpa(vk_device, "vkCreateQueryPool") : NULL;
    if (gdpa) {
        vk_reset = (PFN_vkCmdResetQueryPool)gdpa(vk_device, "vkCmdResetQueryPool");
        vk_write = (PFN_vkCmdWriteTimestamp)gdpa(vk_device, "vkCmdWriteTimestamp");
        vk_results = (PFN_vkGetQueryPoolResults)gdpa(vk_device, "vkGetQueryPoolResults");
    }
    if (!props || !families || !create || !vk_reset || !vk_write || !vk_results) return "Vulkan's query functions were not found";
    uint32_t n = 0;
    families(phys, &n, NULL);
    VkQueueFamilyProperties fp[16];
    if (n > 16) n = 16;
    families(phys, &n, fp);
    if (family >= n || fp[family].timestampValidBits == 0) return "the queue has no timestamps";
    vk_mask = fp[family].timestampValidBits >= 64 ? ~0ull : (1ull << fp[family].timestampValidBits) - 1;
    VkPhysicalDeviceProperties dp;
    memset(&dp, 0, sizeof dp);
    props(phys, &dp);
    if (dp.limits.timestampPeriod <= 0.f) return "the device gives no timestamp period";
    ns_per_tick = (double)dp.limits.timestampPeriod;
    VkQueryPoolCreateInfo ci;
    memset(&ci, 0, sizeof ci);
    ci.sType = VK_STRUCTURE_TYPE_QUERY_POOL_CREATE_INFO; ci.queryType = VK_QUERY_TYPE_TIMESTAMP; ci.queryCount = NQUERY;
    if (create(vk_device, &ci, NULL, &vk_pool) != VK_SUCCESS) return "vkCreateQueryPool failed";
    return NULL;
}

#ifdef _WIN32
static const char *init_d3d12(SDL_PropertiesID pr) {
    ID3D12Device *d = (ID3D12Device *)SDL_GetPointerProperty(pr, "SDL.gpu.device.d3d12.device", NULL);
    ID3D12CommandQueue *q = (ID3D12CommandQueue *)SDL_GetPointerProperty(pr, "SDL.gpu.device.d3d12.command_queue", NULL);
    if (!d || !q) return "SDL gave no Direct3D 12 device";
    UINT64 hz = 0;
    if (FAILED(ID3D12CommandQueue_GetTimestampFrequency(q, &hz)) || !hz) return "the queue gives no timestamp frequency";
    ns_per_tick = 1e9 / (double)hz;
    D3D12_QUERY_HEAP_DESC hd;
    memset(&hd, 0, sizeof hd);
    hd.Type = D3D12_QUERY_HEAP_TYPE_TIMESTAMP; hd.Count = NQUERY;
    if (FAILED(ID3D12Device_CreateQueryHeap(d, &hd, &iid_query_heap, (void **)&d3d_heap))) return "CreateQueryHeap failed";
    D3D12_HEAP_PROPERTIES hp;
    memset(&hp, 0, sizeof hp);
    hp.Type = D3D12_HEAP_TYPE_READBACK;
    D3D12_RESOURCE_DESC rd;
    memset(&rd, 0, sizeof rd);
    rd.Dimension = D3D12_RESOURCE_DIMENSION_BUFFER; rd.Width = NQUERY * sizeof(uint64_t); rd.Height = 1; rd.DepthOrArraySize = 1;
    rd.MipLevels = 1; rd.Format = DXGI_FORMAT_UNKNOWN; rd.SampleDesc.Count = 1; rd.Layout = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
    if (FAILED(ID3D12Device_CreateCommittedResource(d, &hp, D3D12_HEAP_FLAG_NONE, &rd, D3D12_RESOURCE_STATE_COPY_DEST, NULL,
                                                    &iid_resource, (void **)&d3d_readback))) {
        ID3D12QueryHeap_Release(d3d_heap); d3d_heap = NULL;
        return "the readback buffer could not be made";
    }
    return NULL;
}
#endif

/* ge_sdlgpu.c, once the device is made: DRIVER is SDL's name for its API */
void gpu_timer_init(SDL_GPUDevice *device, const char *driver) {
    dev = device;
    api = T_NONE;
    SDL_PropertiesID pr = SDL_GetGPUDeviceProperties(dev);
    native_cb = (NativeCbFn)SDL_GetPointerProperty(pr, "SDL.gpu.device.native_command_buffer_function", NULL);
    const char *no = "no timer for this API";
    int want = T_NONE;
    if (!native_cb) no = "this SDL hasn't the project's patch";
    else if (driver && !strcmp(driver, "vulkan")) { no = init_vulkan(pr); want = T_VULKAN; }
#ifdef _WIN32
    else if (driver && !strcmp(driver, "direct3d12")) { no = init_d3d12(pr); want = T_D3D12; }
#endif
#ifdef __APPLE__
    else if (driver && !strcmp(driver, "metal")) { no = NULL; want = T_METAL; ns_per_tick = 1.0; }
#endif
    if (no) { rt_log("SDL GPU: no GPU time in the frame log: %s", no); return; }
    api = want;
    rt_log("SDL GPU: GPU time from %s timestamps", driver);
}

/* ge_sdlgpu.c, when it acquires a command buffer (nothing recorded in it yet) */
void gpu_timer_begin(SDL_GPUCommandBuffer *cmd) {
    open_cb = NULL;
    if (!api || !cmd || waiting) return;
    Slot *s = &slots[frame % NFRAME];
    if (s->pairs >= NPAIR) return;
    void *n = native_cb(cmd);
    if (!n) return;
    uint32_t q = (uint32_t)((frame % NFRAME) * NPAIR * 2 + s->pairs * 2);
    if (api == T_VULKAN) {
        if (s->pairs == 0) vk_reset((VkCommandBuffer)n, vk_pool, q, NPAIR * 2);   /* the frame's queries, before the first is written */
        vk_write((VkCommandBuffer)n, VK_PIPELINE_STAGE_TOP_OF_PIPE_BIT, vk_pool, q);
    }
#ifdef _WIN32
    else if (api == T_D3D12) ID3D12GraphicsCommandList_EndQuery((ID3D12GraphicsCommandList *)n, d3d_heap, D3D12_QUERY_TYPE_TIMESTAMP, q);
#endif
    open_cb = cmd; open_pair = s->pairs;
}

/* before CMD is submitted (outside any pass): its end */
void gpu_timer_end(SDL_GPUCommandBuffer *cmd) {
    if (!api || !cmd || cmd != open_cb) return;
    open_cb = NULL;
    Slot *s = &slots[frame % NFRAME];
    void *n = native_cb(cmd);
    if (!n) return;
    uint32_t q = (uint32_t)((frame % NFRAME) * NPAIR * 2 + open_pair * 2);
    if (api == T_VULKAN) vk_write((VkCommandBuffer)n, VK_PIPELINE_STAGE_BOTTOM_OF_PIPE_BIT, vk_pool, q + 1);
#ifdef _WIN32
    else if (api == T_D3D12) {
        ID3D12GraphicsCommandList *cl = (ID3D12GraphicsCommandList *)n;
        ID3D12GraphicsCommandList_EndQuery(cl, d3d_heap, D3D12_QUERY_TYPE_TIMESTAMP, q + 1);
        ID3D12GraphicsCommandList_ResolveQueryData(cl, d3d_heap, D3D12_QUERY_TYPE_TIMESTAMP, q, 2, d3d_readback, (UINT64)q * sizeof(uint64_t));
    }
#endif
#ifdef __APPLE__
    else if (api == T_METAL) gpu_timer_mtl_pair(n, &s->t[open_pair][0], &s->metal_done, &s->gen, frame);
#endif
    s->gen = frame;
    s->pairs = open_pair + 1;
}

/* submits CMD, with its end; the fence of the frame's last one tells when its times can be read */
void gpu_timer_submit(SDL_GPUCommandBuffer *cmd) {
    if (!cmd) return;
    int timed = api && cmd == open_cb;
    gpu_timer_end(cmd);
    if (!timed) { SDL_SubmitGPUCommandBuffer(cmd); return; }
    SDL_GPUFence *f = SDL_SubmitGPUCommandBufferAndAcquireFence(cmd);
    Slot *s = &slots[frame % NFRAME];
    if (f) { if (s->fence) SDL_ReleaseGPUFence(dev, s->fence); s->fence = f; }
}

/* the time the pairs cover, a stretch two share counted once (they ran in this order on one queue) */
static uint64_t covered(uint64_t t[][2], int n) {
    uint64_t total = 0, reach = 0;
    for (int i = 0; i < n; i++) {
        uint64_t b = t[i][0], e = t[i][1];
        if (e <= b) continue;                    /* (a counter that wrapped: left out) */
        if (b < reach) b = reach;
        if (e > b) total += e - b;
        if (e > reach) reach = e;
    }
    return total;
}

/* ge_sdlgpu.c, at the frame's end (its command buffers submitted): the next slot's frame, NFRAME - 1 ago, is read */
void gpu_timer_frame(void) {
    open_cb = NULL;
    if (!api) { frame++; return; }
    int k = (int)((frame + 1) % NFRAME);
    Slot *s = &slots[k];
    int n = s->pairs;
    /* The slot's frame, NFRAME - 1 ago, not done yet: its queries are left alone and the frames from here go
       untimed until it is. Frames can be sent far faster than the GPU draws them: a load off screen runs
       its frames at full speed (rt_hold_display), some 200 in a few milliseconds on the way back to the MODE
       MENU from a VS screen (F2). Until 0.333.0 the slot was taken over regardless, its queries written again
       while the earlier frame's were still to run, and Direct3D 12 and Vulkan both lost the device
       ("Failed to map buffer pool", 0x887A0006: Dan, 9 Dec). */
    waiting = n > 0 && s->fence && !SDL_QueryGPUFence(dev, s->fence);
    if (waiting) return;
    frame++;
    if (n > 0 && s->fence && SDL_QueryGPUFence(dev, s->fence)) {
        uint64_t t[NPAIR][2];
        int ok = 0;
        if (api == T_VULKAN) {
            ok = vk_results(vk_device, vk_pool, (uint32_t)(k * NPAIR * 2), (uint32_t)(n * 2), sizeof t, t, sizeof t[0][0],
                            VK_QUERY_RESULT_64_BIT) == VK_SUCCESS;
            for (int i = 0; ok && i < n; i++) { t[i][0] &= vk_mask; t[i][1] &= vk_mask; }
        }
#ifdef _WIN32
        else if (api == T_D3D12) {
            D3D12_RANGE r = { (SIZE_T)k * NPAIR * 2 * sizeof(uint64_t), (SIZE_T)(k * NPAIR * 2 + n * 2) * sizeof(uint64_t) };
            void *p = NULL;
            if (SUCCEEDED(ID3D12Resource_Map(d3d_readback, 0, &r, &p)) && p) {
                memcpy(t, (const uint8_t *)p + r.Begin, (size_t)n * 2 * sizeof(uint64_t));
                D3D12_RANGE none = { 0, 0 };
                ID3D12Resource_Unmap(d3d_readback, 0, &none);
                ok = 1;
            }
        }
#endif
#ifdef __APPLE__
        else if (api == T_METAL && __atomic_load_n(&s->metal_done, __ATOMIC_ACQUIRE) >= n) {
            for (int i = 0; i < n; i++) { t[i][0] = s->t[i][0]; t[i][1] = s->t[i][1]; }
            ok = 1;
        }
#endif
        if (ok) { uint64_t ticks = covered(t, n); if (ticks) perf_gpu_time((uint64_t)((double)ticks * ns_per_tick + 0.5)); }
    }
    if (s->fence) { SDL_ReleaseGPUFence(dev, s->fence); s->fence = NULL; }
    s->pairs = 0;
    s->gen = ~0ull;
#ifdef __APPLE__
    __atomic_store_n(&s->metal_done, 0, __ATOMIC_RELEASE);
#endif
}
#endif
typedef int gpu_timer_sdlgpu_unused;     /* (a build without SDL: nothing above) */
