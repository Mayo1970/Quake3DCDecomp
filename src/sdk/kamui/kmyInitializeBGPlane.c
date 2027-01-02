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

extern KmyBGPlane kmyBGPlaneExtension;

int kmySetBackGroundDepth(void *h, float depth);
int kmyGetBGPlaneBase(void *h, KMDWORD *out);
int kmyCopyToFrameBuffer(KMDWORD offset, void *src, KMDWORD size);
int kmySetSkipCount(void *h, KMDWORD flags);

void kmyInitializeBGPlane(void *h)
{
    KMDWORD offset;

    kmyBGPlaneExtension.isp = 0x80800000;
    kmyBGPlaneExtension.tsp = 0x20800000;
    kmyBGPlaneExtension.tcw = 0;
    kmyBGPlaneExtension.v[0].x = 0x40000000;
    kmyBGPlaneExtension.v[0].y = 0x43820000;
    kmyBGPlaneExtension.v[0].z.u = BG_DEPTH_BITS;
    kmyBGPlaneExtension.v[0].color = 0xff000000;
    kmyBGPlaneExtension.v[1].x = 0x43160000;
    kmyBGPlaneExtension.v[1].y = 0x40000000;
    kmyBGPlaneExtension.v[1].z.u = BG_DEPTH_BITS;
    kmyBGPlaneExtension.v[1].color = 0xff000000;
    kmyBGPlaneExtension.v[2].x = 0x440c0000;
    kmyBGPlaneExtension.v[2].y = 0x43820000;
    kmyBGPlaneExtension.v[2].z.u = BG_DEPTH_BITS;
    kmyBGPlaneExtension.v[2].color = 0xff000000;
    kmyBGPlaneExtension.size = 60;
    kmySetBackGroundDepth(h, kmyBGPlaneExtension.v[0].z.f);
    kmyGetBGPlaneBase(h, &offset);
    kmyCopyToFrameBuffer(offset, &kmyBGPlaneExtension.isp, kmyBGPlaneExtension.size);
    kmySetSkipCount(h, kmyBGPlaneExtension.isp);
}
