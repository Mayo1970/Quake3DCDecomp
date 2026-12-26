/* Kamui2 (0xcc228): splits a linear position into column x and row y, where position 0 is in row h - 1.
   Sets out to 1 when the point is outside the clip window, whose bounds are inclusive; never clears out. */
typedef unsigned long KMDWORD;

typedef struct {
    char pad[0x944];
    KMDWORD ymin;
    KMDWORD xmin;
    KMDWORD ymax;
    KMDWORD xmax;
} KmyClipState;

typedef struct {
    KMDWORD pos;
    KMDWORD y;
    KMDWORD x;
    KMDWORD h;
    KMDWORD w;
    KMDWORD out;
} KmyPoint;

extern KmyClipState g_8c527644;

void fn_8c0dc228(KmyPoint *p)
{
    KMDWORD x;

    p->y = p->h - p->pos / p->w - 1;
    x = p->x = p->pos % p->w;
    if (x > g_8c527644.xmax || x < g_8c527644.xmin ||
        p->y > g_8c527644.ymax || p->y < g_8c527644.ymin) {
        p->out = 1;
    }
}
