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
int kmiWriteRegister(KMDWORD off, KMDWORD val);
KMDWORD kmiReadRegister(KMDWORD off);

KMDWORD kmyContinueTA(KmyHandle *h)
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
    kmiWriteRegister(0x140, s->pair[n].a);
    kmiWriteRegister(0x124, s->pair[n].b);
    kmiWriteRegister(0x160, 0x80000000);
    return kmiReadRegister(0x144);
}
