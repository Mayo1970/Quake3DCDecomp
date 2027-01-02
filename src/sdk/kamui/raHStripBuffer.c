/* Kamui2 raHStripBuffer (0xcc1cc): splits pos into x and y by width, which must not be 0.
   Sets outside to 1 if x or y is beyond its inclusive bounds; otherwise leaves outside unchanged. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD pos;
    KMDWORD x;
    KMDWORD y;
    KMDWORD width;
    KMDWORD pad10;
    KMDWORD outside;
} KmyStripPos;

typedef struct {
    char pad[0x944];
    KMDWORD xmin;
    KMDWORD ymin;
    KMDWORD xmax;
    KMDWORD ymax;
} KmyStripState;

extern KmyStripState kmiExtension;

void kmiHolizontalStripBufferArray(KmyStripPos *p)
{
    KmyStripState *s;

    p->x = p->pos % p->width;
    p->y = p->pos / p->width;
    s = &kmiExtension;
    if (p->y > s->ymax || p->y < s->ymin || p->x > s->xmax || p->x < s->xmin) {
        p->outside = 1;
    }
}
