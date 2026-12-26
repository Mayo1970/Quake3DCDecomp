/* Kamui2 interrupt object (0xb9490): two dispatchers, handler table setup and the VBR vector install.
   The dead if (0) blocks are inferred; the match needs them. */
typedef struct {
    int (*fn)(unsigned long *ev, void *arg);
    unsigned long x4;
    unsigned long x8;
    void *arg;
} KmIntHandler;

typedef struct {
    long count;
    unsigned long cur;
    unsigned long imask;
    unsigned long xc;
    unsigned long x10;
    unsigned long x14;
    unsigned long mask0;
    unsigned long mask1;
    unsigned long x20;
    int (*dflt)(void);
    unsigned long oldvec;
    unsigned long newvec;
    KmIntHandler e[32];
    unsigned long x230;
    unsigned long x234;
} KmIntState;

typedef struct KmOwner KmOwner;

struct KmOwner {
    char p00[0x08];
    KmIntState *state;
    char p0c[0x14 - 0x0c];
    int (*reset)(KmOwner *o);
};

typedef struct {
    char pad00[0x0c];
    int (*init)(KmOwner *o);
} KmRegister;

typedef struct {
    char name[16];
    void (*term)(volatile void *a);
    int (*reg)(volatile void *a, volatile void *b, volatile void *c);
} KmDevice;

extern volatile KmDevice g_8c52ac48;
extern KmRegister g_8c527628;
extern KmIntState g_8c5273f0;
extern unsigned long g_8c527640;
extern volatile unsigned long g_8c52ac94;

void *memset(void *p, int c, unsigned long n);
int kmiExCallBackFunc(int (*fn)(unsigned long *ev, void *arg), unsigned long *ev, void *arg);

static const unsigned long s_normal[22] = {
    0, 0, 20, 29, 0, 30, 19, 25, 24, 23, 22, 17, 0, 0, 0, 0, 0, 0, 0, 18, 0, 21
};
static const unsigned long s_error[4] = {0, 26, 28, 27};

#define VECTOR (*(unsigned long *)((unsigned long)_builtin_get_vbr() + 0x224))

void fn_8c0c9702(int (*fn)(void));
void fn_8c0c97c0(void);

int fn_8c0c9490(void)
{
    unsigned long mm;
    KmIntState *s;
    KmIntHandler *h;
    volatile unsigned long *ev;
    volatile unsigned long old;
    volatile unsigned long st1;
    volatile unsigned long st0;
    long i;
    unsigned long bit;
    unsigned long id;
    long slot;

    s = &g_8c5273f0;
    old = s->cur;
    s->cur = 15;
    st1 = *(volatile unsigned long *)0xa05f6908 & s->mask1;
    ev = (volatile unsigned long *)&g_8c527640;
    if (st1 != 0) {
        for (i = 0; i < 4; i++) {
            bit = 1 << i;
            if (st1 & bit) {
                id = s_error[i];
                s->cur = id;
                *(volatile unsigned long *)0xa05f6908 = bit;
                *ev = id;
                h = (KmIntHandler *)id;
                h = &s->e[(unsigned long)h];
                (*h->fn)(&g_8c527640, h->arg);
                break;
            }
        }
    } else {
        st0 = *(volatile unsigned long *)0xa05f6900 & s->mask0;
        if (st0 != 0) {
            for (i = 0; i < 22; i = i + 1) {
                bit = 1 << i;
                if (st0 & bit) {
                    id = s_normal[i];
                    slot = id;
                    s->cur = slot;
                    if (slot == 18) {
                        mm = *(volatile unsigned long *)0xffa0002c & ~3;
                        *(volatile unsigned long *)0xffa0002c = mm;
                    } else if (slot == 20) {
                        bit |= 3;
                    }
                    *(volatile unsigned long *)0xa05f6900 = bit;
                    *ev = slot;
                    h = (KmIntHandler *)slot;
                    h = &s->e[(unsigned long)h];
                    (*h->fn)(&g_8c527640, h->arg);
                    break;
                }
            }
        }
    }
    s->cur = old;
    return 0;
}

int fn_8c0c9570(void)
{
    unsigned long mm;
    int (*cb)(int (*fn)(unsigned long *ev, void *arg), unsigned long *ev, void *arg);
    KmIntState *s;
    KmIntHandler *h;
    unsigned long *ev;
    volatile unsigned long old;
    volatile unsigned long st1;
    volatile unsigned long st0;
    long i;
    unsigned long bit;
    unsigned long id;

    s = &g_8c5273f0;
    old = s->cur;
    s->cur = 15;
    if (0) {
        s->cur = id;
    }
    st1 = *(volatile unsigned long *)0xa05f6908 & s->mask1;
    cb = kmiExCallBackFunc;
    ev = &g_8c527640;
    if (st1 != 0) {
        for (i = 0; i < 4; i++) {
            bit = 1 << i;
            if (st1 & bit) {
                id = s_error[i];
                s->cur = id;
                *(volatile unsigned long *)0xa05f6908 = bit;
                *ev = id;
                h = (KmIntHandler *)id;
                h = &s->e[(unsigned long)h];
                (*cb)(h->fn, &g_8c527640, h->arg);
                break;
            }
        }
    } else {
        st0 = *(volatile unsigned long *)0xa05f6900 & s->mask0;
        if (0) {
            ev = 0;
        }
        if (st0 != 0) {
            for (i = 0; i < 22; i++) {
                bit = 1 << i;
                if (st0 & bit) {
                    id = s_normal[i];
                    s->cur = id;
                    if (id == 18) {
                        mm = *(volatile unsigned long *)0xffa0002c & ~3;
                        *(volatile unsigned long *)0xffa0002c = mm;
                    } else if (id == 20) {
                        bit |= 3;
                    }
                    if (0) {
                        s->cur = id;
                    }
                    *(volatile unsigned long *)0xa05f6900 = bit;
                    *ev = id;
                    h = (KmIntHandler *)id;
                    h = &s->e[(unsigned long)h];
                    (*cb)(h->fn, &g_8c527640, h->arg);
                    break;
                }
            }
        }
    }
    s->cur = old;
    return 0;
}

int fn_8c0c963e(void)
{
    return 1;
}

int fn_8c0c9642(KmOwner *o)
{
    (void)o;
    fn_8c0c97c0();
    return 0;
}

int fn_8c0c9670(KmOwner *o)
{
    KmIntState *s;
    long i;

    o->reset = fn_8c0c9642;
    s = o->state;
    memset(s, 0, sizeof(KmIntState));
    s->dflt = fn_8c0c963e;
    s->count = 32;
    for (i = 0; i < s->count; i++) {
        s->e[i].fn = (int (*)(unsigned long *, void *))(void (*)(void))fn_8c0c963e;
        s->e[i].x4 = 0;
        s->e[i].x8 = 0;
        s->e[i].arg = 0;
    }
    if (g_8c52ac94 == 0x10000) {
        fn_8c0c9702(fn_8c0c9570);
    } else {
        fn_8c0c9702(fn_8c0c9490);
    }
    s->x230 = 14;
    s->x234 = 0;
    return 0;
}

int fn_8c0c96ee(void)
{
    g_8c527628.init = fn_8c0c9670;
    return (*g_8c52ac48.reg)(&g_8c52ac48, &g_8c527628, &g_8c5273f0);
}

void fn_8c0c9702(int (*fn)(void))
{
    KmIntState *s;
    unsigned long vec;

    s = &g_8c5273f0;
    s->imask = _builtin_get_imask();
    s->xc = *(volatile unsigned long *)0xa05f6930;
    s->x10 = *(volatile unsigned long *)0xa05f6938;
    _builtin_set_imask(15);
    vec = VECTOR;
    if ((unsigned long)fn != vec) {
        s->oldvec = vec;
        s->newvec = (unsigned long)fn;
        VECTOR = (unsigned long)fn;
    }
    *(volatile unsigned long *)0xa05f6930 = 0;
    *(volatile unsigned long *)0xa05f6938 = 0;
    *(volatile unsigned long *)0xa05f6900 = 0xffffffff;
    *(volatile unsigned long *)0xa05f6908 = 0xffffffff;
    s->mask0 = 0x280fec;
    s->mask1 = 14;
    *(volatile unsigned long *)0xa05f6930 = s->mask0;
    *(volatile unsigned long *)0xa05f6938 = s->mask1;
    _builtin_set_imask(s->imask);
}

void fn_8c0c97c0(void)
{
    KmIntState *s;
    unsigned long vec;

    s = &g_8c5273f0;
    s->imask = _builtin_get_imask();
    s->xc = *(volatile unsigned long *)0xa05f6930;
    s->x10 = *(volatile unsigned long *)0xa05f6938;
    _builtin_set_imask(15);
    vec = VECTOR;
    if (s->newvec != vec) {
        VECTOR = s->oldvec;
    }
    *(volatile unsigned long *)0xa05f6930 = 0;
    *(volatile unsigned long *)0xa05f6938 = 0;
    *(volatile unsigned long *)0xa05f6900 = 0xffffffff;
    *(volatile unsigned long *)0xa05f6908 = 0xffffffff;
    s->mask0 = 0;
    s->mask1 = 0;
    *(volatile unsigned long *)0xa05f6930 = s->mask0;
    *(volatile unsigned long *)0xa05f6938 = s->mask1;
    _builtin_set_imask(s->imask);
}
