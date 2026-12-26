/* Kamui2 (0xca700): builds the default background plane and installs it in a native handle. The vertices are
   (2, 260), (150, 2) and (560, 260) at depth 1e-5; x, y and z hold float bits. */
#define BG_DEPTH_BITS 0x3727c5ac /* 1e-5 */

typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD x;
    KMDWORD y;
    union {
        KMDWORD u;
        float f;
    } z;
    KMDWORD color;
} KmyBGVertex;

typedef struct {
    KMDWORD pad;
    KMDWORD size;
    KMDWORD isp;
    KMDWORD tsp;
    KMDWORD tcw;
    KmyBGVertex v[3];
} KmyBGPlane;

extern KmyBGPlane g_8c52aca0;

int kmySetBackGroundDepth(void *h, float depth);
int fn_8c0da3c0(void *h, KMDWORD *out);
int kmyCopyToFrameBuffer(KMDWORD offset, void *src, KMDWORD size);
int fn_8c0da368(void *h, KMDWORD flags);

void fn_8c0da700(void *h)
{
    KMDWORD offset;

    g_8c52aca0.isp = 0x80800000;
    g_8c52aca0.tsp = 0x20800000;
    g_8c52aca0.tcw = 0;
    g_8c52aca0.v[0].x = 0x40000000;
    g_8c52aca0.v[0].y = 0x43820000;
    g_8c52aca0.v[0].z.u = BG_DEPTH_BITS;
    g_8c52aca0.v[0].color = 0xff000000;
    g_8c52aca0.v[1].x = 0x43160000;
    g_8c52aca0.v[1].y = 0x40000000;
    g_8c52aca0.v[1].z.u = BG_DEPTH_BITS;
    g_8c52aca0.v[1].color = 0xff000000;
    g_8c52aca0.v[2].x = 0x440c0000;
    g_8c52aca0.v[2].y = 0x43820000;
    g_8c52aca0.v[2].z.u = BG_DEPTH_BITS;
    g_8c52aca0.v[2].color = 0xff000000;
    g_8c52aca0.size = 60;
    kmySetBackGroundDepth(h, g_8c52aca0.v[0].z.f);
    fn_8c0da3c0(h, &offset);
    kmyCopyToFrameBuffer(offset, &g_8c52aca0.isp, g_8c52aca0.size);
    fn_8c0da368(h, g_8c52aca0.isp);
}
