/* Tells Blood's Windows title bar which parts take clicks; the rest of it drags the window.
 * Blood has no call for this in its own language yet. Other systems ignore it. */
#include <stdint.h>

#define MAX_SPOTS 16
static float spots[MAX_SPOTS * 4];
static uint32_t spot_count;

void bb_title_begin(void) { spot_count = 0; }

void bb_title_spot(int32_t x, int32_t y, int32_t w, int32_t h) {
    if (spot_count >= MAX_SPOTS || w <= 0 || h <= 0) return;
    float *s = spots + spot_count * 4;
    s[0] = (float)x; s[1] = (float)y; s[2] = (float)w; s[3] = (float)h;
    spot_count++;
}

#ifdef _WIN32
void *blood_win_hwnd_for_host(uint64_t host);
uint32_t blood_win_set_titlebar(void *hwnd, float height_pt, uint32_t flags, const float *rects, uint32_t count);
/* Programs that link this file without Blood's window code still have to link. */
void *bb_no_hwnd(uint64_t host) { (void)host; return 0; }
void *(*volatile bb_hwnd)(uint64_t) = blood_win_hwnd_for_host;
uint32_t bb_no_titlebar(void *h, float y, uint32_t f, const float *r, uint32_t n) { (void)h; (void)y; (void)f; (void)r; (void)n; return 0; }
#pragma comment(linker, "/alternatename:blood_win_hwnd_for_host=bb_no_hwnd")
#pragma comment(linker, "/alternatename:blood_win_set_titlebar=bb_no_titlebar")

/* 1 when it worked, 0 when Blood refused, -1 without a window, -2 when not linked with Blood. */
int32_t bb_title_apply(uint64_t host, int32_t height) {
    if (bb_hwnd == bb_no_hwnd) return -2;
    void *hwnd = bb_hwnd(host);
    if (!hwnd) return -1;
    return (int32_t)blood_win_set_titlebar(hwnd, (float)height, 0, spots, spot_count);
}
#else
int32_t bb_title_apply(uint64_t host, int32_t height) { (void)host; (void)height; return 0; }
#endif
