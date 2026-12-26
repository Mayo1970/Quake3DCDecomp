/* Kamui2 (0xca238): advances a native handle to its next pair of register values,
   writes them to the tile accelerator and continues its list. */
typedef unsigned long KMDWORD;
typedef struct {
    KMDWORD a;
    KMDWORD b;
} KmyPair;
typedef struct { KMDWORD pad[12]; KmyPair pair[8]; } KmySub;
typedef struct { KMDWORD pad[4]; KMDWORD index; KMDWORD pad20; KmySub sub; } KmyHandle;
int kmyiCheckNativeHandle(KmyHandle *h);
int fn_8c0d9e50(KMDWORD off, KMDWORD val);
KMDWORD fn_8c0d9e5a(KMDWORD off);

KMDWORD fn_8c0da238(KmyHandle *h)
{
    KmyHandle *p;
    KmySub *s;
    KMDWORD n;
    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    p = h;
    s = &p->sub;
    n = ++p->index;
    fn_8c0d9e50(0x140, s->pair[n].a);
    fn_8c0d9e50(0x124, s->pair[n].b);
    fn_8c0d9e50(0x160, 0x80000000);
    return fn_8c0d9e5a(0x144);
}
