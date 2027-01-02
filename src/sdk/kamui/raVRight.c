/* Kamui2 (0xcc228): splits a linear position into x and y for a screen on its side: it runs down
   the columns, from x = w - 1 to the left. Sets out to 1 outside the inclusive clip window; never clears it. */
typedef unsigned long KMDWORD;

typedef struct {
    char pad[0x944];
    KMDWORD xmin;
    KMDWORD ymin;
    KMDWORD xmax;
    KMDWORD ymax;
} KmyClipState;

typedef struct {
    KMDWORD pos;
    KMDWORD x;
    KMDWORD y;
    KMDWORD w;
    KMDWORD h;
    KMDWORD out;
} KmyPoint;

extern KmyClipState kmiExtension;

void kmiVRightArray(KmyPoint *p)
{
    KMDWORD y;

    p->x = p->w - p->pos / p->h - 1;
    y = p->y = p->pos % p->h;
    if (y > kmiExtension.ymax || y < kmiExtension.ymin ||
        p->x > kmiExtension.xmax || p->x < kmiExtension.xmin) {
        p->out = 1;
    }
}
