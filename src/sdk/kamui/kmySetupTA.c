/* Kamui2 (0xcb49c): resets a native handle to its first buffer, resets the TA and programs its registers. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD a;
    KMDWORD b;
} KmyPair;

typedef struct {
    KMDWORD w[12];
    KmyPair pair[8];
} KmySub;

typedef struct {
    KMDWORD pad[4];
    KMDWORD index;
    KMDWORD pad20;
    KmySub sub;
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);
int kmiWriteRegister(KMDWORD off, KMDWORD val);
KMDWORD kmiReadRegister(KMDWORD off);

int kmySetupTA(KmyHandle *h)
{
    KmyHandle *p;
    KmySub *s;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    }
    p = h;
    s = &p->sub;
    p->index = 0;
    kmiWriteRegister(8, 1);
    kmiWriteRegister(8, 0);
    kmiWriteRegister(0x13c, s->w[8]);
    kmiWriteRegister(0x140, s->pair[0].a);
    kmiWriteRegister(0x124, s->w[4]);
    kmiWriteRegister(0x128, s->w[2]);
    kmiWriteRegister(0x12c, s->w[6]);
    kmiWriteRegister(0x130, s->w[5]);
    kmiWriteRegister(0x164, s->w[7]);
    kmiWriteRegister(0x144, 0x80000000);
    kmiReadRegister(0x144);
    return 0;
}
