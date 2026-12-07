/* Which GPU the SDL GPU renderer (Direct3D 12 / Vulkan) should ask SDL for (0.297.1, 0.297.3).
 *
 * A laptop with two GPUs (an NVIDIA or AMD one for games, the processor's own for the screens) often has
 * its monitors on the processor's GPU: the built-in panel, and on many laptops the USB-C / USB4 /
 * Thunderbolt ports and docks too. A game rendered on the other GPU then has every frame copied across to
 * the GPU that shows it. Windows' presentation of such a copied frame in a window can tear, VSYNC or not
 * (Microsoft KB 3158621), and both GPUs and the link between them must keep up for each frame: on Dan's
 * RTX 4070 laptop, with two 4K monitors on an HP Thunderbolt dock (the AMD 780M's USB4 port), DX12
 * showed the character select's ticker tape torn in a window. A3MX draws little (480x272 scaled), so the
 * processor's GPU easily keeps up: render where the frames are shown.
 *
 * That was 0.297.1's automatic choice. Since 0.297.3 automatic is the high-performance GPU again,
 * whatever the monitor is plugged into (Dan, 7 Dec 2026): the choice doesn't depend on FILTER, so any
 * downloaded filter can be switched to in the game, and libretro's heavier CRT filters at 4K need it (on
 * the same laptop, full screen with CRT ROYALE or CRT GUEST, the 780M spent about 15 ms of each 16.7 ms
 * frame on the filter and half the MODE MENU's frames missed their refresh). The cost is the copy between
 * GPUs above: where a window tears, --gpu saving (the launcher's GPU row) draws on the monitor's GPU.
 *
 * GPU (--gpu or the environment variable A3MX_GPU): auto (the default) and fast ask for the
 * high-performance GPU (as the NvOptimusEnablement export makes OpenGL do); saving asks for the
 * power-saving one. In auto the log also says when the window's monitor is on the other GPU. */
#include "rt.h"
#include <string.h>
#include <stdio.h>
#include <stdlib.h>
#ifdef _WIN32
#define COBJMACROS
#include <windows.h>
#include <dxgi1_6.h>
static const GUID iid_factory6 = { 0xc1b6694f, 0xff09, 0x44a9, { 0xb0, 0x3c, 0x77, 0x90, 0x0a, 0x0a, 0x1d, 0x17 } };   /* IDXGIFactory6 (not in every dxguid library) */
#endif

int rt_gpu_choice = -1;               /* main.c --gpu: 0 auto, 1 fast (high performance), 2 saving (low power); -1 not given */
static char why_buf[384];

#ifdef _WIN32
static int same_luid(LUID a, LUID b) { return a.LowPart == b.LowPart && a.HighPart == b.HighPart; }

/* the adapter Windows ranks first for this preference, as SDL's Direct3D 12 device asks for it */
static int adapter_for(IDXGIFactory6 *f6, DXGI_GPU_PREFERENCE pref, DXGI_ADAPTER_DESC1 *out) {
    IDXGIAdapter1 *a = NULL;
    for (UINT i = 0; SUCCEEDED(IDXGIFactory6_EnumAdapterByGpuPreference(f6, i, pref, &IID_IDXGIAdapter1, (void **)&a)); i++) {
        DXGI_ADAPTER_DESC1 d;
        int ok = SUCCEEDED(IDXGIAdapter1_GetDesc1(a, &d)) && !(d.Flags & DXGI_ADAPTER_FLAG_SOFTWARE);
        IDXGIAdapter1_Release(a); a = NULL;
        if (ok) { *out = d; return 1; }
    }
    return 0;
}

/* The PCI vendor and device of the GPU that drives monitor M, from Windows' display devices (GDI). Not
 * from DXGI's outputs: in a process that exports NvOptimusEnablement (main.c), NVIDIA's driver lists the
 * processor GPU's monitors under the NVIDIA adapter (seen on Dan's laptop, 7 Dec 2026). */
static int gpu_showing(HMONITOR m, UINT *vendor, UINT *device) {
    MONITORINFOEXW mi; memset(&mi, 0, sizeof mi); mi.cbSize = sizeof mi;
    if (!GetMonitorInfoW(m, (MONITORINFO *)&mi)) return 0;
    DISPLAY_DEVICEW dd;
    for (DWORD i = 0; memset(&dd, 0, sizeof dd), dd.cb = sizeof dd, EnumDisplayDevicesW(NULL, i, &dd, 0); i++) {
        if (wcscmp(dd.DeviceName, mi.szDevice)) continue;
        const wchar_t *v = wcsstr(dd.DeviceID, L"VEN_"), *d = wcsstr(dd.DeviceID, L"DEV_");   /* PCI\VEN_1002&DEV_15BF&... */
        if (!v || !d) return 0;
        *vendor = (UINT)wcstoul(v + 4, NULL, 16); *device = (UINT)wcstoul(d + 4, NULL, 16);
        return 1;
    }
    return 0;
}
static int is_gpu(const DXGI_ADAPTER_DESC1 *a, UINT vendor, UINT device) { return a->VendorId == vendor && a->DeviceId == device; }

static void name_of(const DXGI_ADAPTER_DESC1 *d, char *buf, size_t n) {
    WideCharToMultiByte(CP_UTF8, 0, d->Description, -1, buf, (int)n, NULL, NULL);
}
#endif

/* 1: ask SDL for the power-saving GPU. HWND: the window (NULL if unknown). gpu_adapter_why() says why. */
int gpu_adapter_prefer_low_power(void *hwnd) {
    if (rt_gpu_choice < 0) {             /* no --gpu: A3MX_GPU, else auto */
        const char *e = getenv("A3MX_GPU");
        rt_gpu_choice = e && !strcmp(e, "fast") ? 1 : e && !strcmp(e, "saving") ? 2 : 0;
    }
    if (rt_gpu_choice == 1) { snprintf(why_buf, sizeof why_buf, "the high-performance GPU (--gpu fast)"); return 0; }
    if (rt_gpu_choice == 2) { snprintf(why_buf, sizeof why_buf, "the power-saving GPU (--gpu saving)"); return 1; }
    snprintf(why_buf, sizeof why_buf, "the high-performance GPU");
#ifdef _WIN32
    if (!hwnd) return 0;
    HMODULE dxgi = LoadLibraryA("dxgi.dll");
    if (!dxgi) return 0;
    typedef HRESULT (WINAPI *CreateFactory1)(REFIID, void **);
    CreateFactory1 create = (CreateFactory1)(void *)GetProcAddress(dxgi, "CreateDXGIFactory1");
    IDXGIFactory1 *f = NULL; IDXGIFactory6 *f6 = NULL;
    if (create && SUCCEEDED(create(&IID_IDXGIFactory1, (void **)&f)) &&
        SUCCEEDED(IDXGIFactory1_QueryInterface(f, &iid_factory6, (void **)&f6))) {
        DXGI_ADAPTER_DESC1 fast, saving;
        UINT ven = 0, dev = 0;
        HMONITOR m = MonitorFromWindow((HWND)hwnd, MONITOR_DEFAULTTONEAREST);
        if (adapter_for(f6, DXGI_GPU_PREFERENCE_HIGH_PERFORMANCE, &fast) &&
            adapter_for(f6, DXGI_GPU_PREFERENCE_MINIMUM_POWER, &saving) && !same_luid(fast.AdapterLuid, saving.AdapterLuid)) {
            char nf[128], ns[128];
            name_of(&fast, nf, sizeof nf); name_of(&saving, ns, sizeof ns);
            if (!gpu_showing(m, &ven, &dev) || (!is_gpu(&fast, ven, dev) && !is_gpu(&saving, ven, dev)) ||
                (fast.VendorId == saving.VendorId && fast.DeviceId == saving.DeviceId))
                snprintf(why_buf, sizeof why_buf, "%s (the high-performance GPU; which GPU shows the window's monitor can't be told)", nf);
            else if (is_gpu(&saving, ven, dev))
                snprintf(why_buf, sizeof why_buf, "%s (the high-performance GPU; the window's monitor is plugged into %s, so each frame is copied across: --gpu saving draws on that one)", nf, ns);
            else snprintf(why_buf, sizeof why_buf, "%s (the high-performance GPU, which the window's monitor is plugged into)", nf);
        }
    }
    if (f6) IDXGIFactory6_Release(f6);
    if (f) IDXGIFactory1_Release(f);
    FreeLibrary(dxgi);
    return 0;
#else
    (void)hwnd;
    return 0;
#endif
}
const char *gpu_adapter_why(void) { return why_buf; }
