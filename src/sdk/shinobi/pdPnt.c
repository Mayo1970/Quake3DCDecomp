/* Shinobi pdPnt 2.02: Maple pointing devices (function 0x200) on the four root ports. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef unsigned long size_t;

#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define PORTS 4
#define HOOKS 16
#define FUNC_POINTER 0x200
#define RES_DATA 8

typedef struct {
    Uint8 on, old, connect, remove;
    Uint8 response, dst_ap, src_ap, datasize;
    void *recvdata;
} KDS_DEVICE;

typedef struct {
    Uint32 function;
} KDS_DEVICEINFO;

typedef struct {
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
    Uint32 old;
    Uint8 ready;
    Uint8 extra;
} Buttons;

typedef struct {
    Uint8 head;
    union {
        Uint16 axis[8];
        Uint8 bytes[16];
    } u;
} Axes;

typedef struct {
    Uint8 b[3];
} Ident;

void *memset(void *s, int c, size_t n);
const KDS_DEVICE *kdGetDevice(Sint32 dev);
const KDS_DEVICEINFO *kdGetDeviceInfo(Sint32 dev);
const Uint8 *kdDevGetFD(const KDS_DEVICEINFO *inf, Uint32 func);
void kdSetHandler(Uint32 no, void (*fn)(void));

#ifdef INTRO
#define BUILD "Sep 26 2000 21:51:15"
#else
#define BUILD "Sep 29 2000 10:25:32"
#endif
const char g_8c14ea94[] = "\npdPnt Ver 2.02 Build:" BUILD "\n";
const Sint32 g_8c14eac0 = 0x10;
const Uint8 g_8c14eac4[PORTS] = {0, 6, 12, 18};
/* device number to root port slot; 0xff for devices behind a root, which the lookups do not check */
const Uint8 g_8c14eac8[24] = {
    0, 0xff, 0xff, 0xff, 0xff, 0xff, 1, 0xff, 0xff, 0xff, 0xff, 0xff,
    2, 0xff, 0xff, 0xff, 0xff, 0xff, 3, 0xff, 0xff, 0xff, 0xff, 0xff,
};

static Buttons g_8c539440[PORTS];
static Axes g_8c5394a0[PORTS];
static Ident g_8c5394e8[PORTS];
static void (*g_8c5394f4[HOOKS])(void);
static void (*g_8c539534[HOOKS])(void);
static Buttons g_8c539574;
static Axes g_8c53958c;
static Ident g_8c53959e;

static void server(void);

void fn_8c127124(void)
{
    Sint32 m;

    m = get_imask();
    set_imask(15);
    memset(g_8c539440, 0, sizeof(g_8c539440));
    memset(g_8c5394a0, 0, sizeof(g_8c5394a0));
    memset(g_8c5394e8, 0, sizeof(g_8c5394e8));
    memset(g_8c5394f4, 0, sizeof(g_8c5394f4));
    memset(g_8c539534, 0, sizeof(g_8c539534));
    memset(&g_8c539574, 0, sizeof(g_8c539574));
    g_8c539574.off = 0xff;
    memset(&g_8c53958c, 0, sizeof(g_8c53958c));
    memset(&g_8c53959e, 0, sizeof(g_8c53959e));
    kdSetHandler(g_8c14eac0, server);
    set_imask(m);
}

void fn_8c1271aa(void)
{
    Sint32 m;

    m = get_imask();
    set_imask(15);
    kdSetHandler(g_8c14eac0, 0);
    memset(g_8c539440, 0, sizeof(g_8c539440));
    memset(g_8c5394a0, 0, sizeof(g_8c5394a0));
    memset(g_8c5394e8, 0, sizeof(g_8c5394e8));
    memset(g_8c5394f4, 0, sizeof(g_8c5394f4));
    memset(g_8c539534, 0, sizeof(g_8c539534));
    memset(&g_8c539574, 0, sizeof(g_8c539574));
    g_8c539574.off = 0xff;
    memset(&g_8c53958c, 0, sizeof(g_8c53958c));
    memset(&g_8c53959e, 0, sizeof(g_8c53959e));
    set_imask(m);
}

Buttons *fn_8c127230(Sint32 dev, Uint32 id)
{
    Uint32 n = g_8c14eac8[dev];
    Ident *x = &g_8c5394e8[n];

    if (x->b[0] != id) {
        return &g_8c539574;
    } else {
        return &g_8c539440[n];
    }
}

Axes *fn_8c1272a0(Sint32 dev, Uint32 id)
{
    Uint32 n = g_8c14eac8[dev];
    Ident *x = &g_8c5394e8[n];

    if (x->b[0] != id) {
        return &g_8c53958c;
    } else {
        return &g_8c5394a0[n];
    }
}

Ident *fn_8c1272d4(Sint32 dev, Uint32 id)
{
    Uint32 n = g_8c14eac8[dev];
    Ident *x = &g_8c5394e8[n];

    if (x->b[0] != id) {
        return &g_8c53959e;
    }
    return x;
}

void fn_8c1272f8(void (*fn)(void), Uint32 no)
{
    g_8c5394f4[no & (HOOKS - 1)] = fn;
}

void fn_8c127304(void (*fn)(void), Uint32 no)
{
    g_8c539534[no & (HOOKS - 1)] = fn;
}

static void read_buttons(Sint32 dev, const KDS_DEVICE *d, const KDS_DEVICEINFO *i, Buttons *b, Axes *a)
{
    const Uint8 *p = (const Uint8 *)d->recvdata + 8;
    Uint32 changed;

    (void)dev;
    (void)i;
    b->old = b->on;
    b->on = *p++ ^ 0xff;
    if ((Sint32)a->u.axis[2] - 0x200 < 0) {
        b->on |= 0x20000;
    }
    if ((Sint32)a->u.axis[2] - 0x200 > 0) {
        b->on |= 0x10000;
    }
    b->off = ~b->on;
    b->extra = *p;
    changed = b->old ^ b->on;
    b->press = b->on & changed;
    b->release = b->off & changed;
    b->ready = 1;
}

static void clear_buttons(Buttons *b)
{
    b->old = 0;
    b->on = 0;
    b->off = 0xff;
    b->extra = 0;
    b->press = 0;
    b->release = 0;
    b->ready = 0;
}

static void read_axes(Sint32 dev, const KDS_DEVICE *d, const KDS_DEVICEINFO *i, Axes *a)
{
    const Uint8 *p = (const Uint8 *)d->recvdata + 8;
    const Uint16 *w;
    Uint32 k;
    Uint8 h;

    (void)dev;
    (void)i;
    h = p[2];
    p += 4;
    w = (const Uint16 *)p;
    a->head = h;
    for (k = 0; k < 8; k++) {
        a->u.axis[k] = *w++;
    }
}

static void clear_axes(Axes *a)
{
    Uint32 k;

    a->head = 0;
    for (k = 0; k < 8; k++) {
        a->u.axis[k] = 0;
    }
}

static void read_ident(const Uint8 *fd, Ident *x)
{
    if (fd) {
        x->b[0] = fd[0];
        x->b[1] = fd[1];
        x->b[2] = fd[2];
    }
}

static void clear_ident(Ident *x)
{
    x->b[0] = 0;
    x->b[1] = 0;
    x->b[2] = 0;
}

void fn_8c127410(void)
{
    Sint32 n;
    Sint32 dev;
    const KDS_DEVICE *d;
    const KDS_DEVICEINFO *i;
    Buttons *b;
    Axes *a;

    b = g_8c539440;
    a = g_8c5394a0;
    for (n = 0; n < PORTS; n++, b++, a++) {
        dev = g_8c14eac4[n];
        d = kdGetDevice(dev);
        i = kdGetDeviceInfo(dev);
        kdDevGetFD(i, FUNC_POINTER);
        if ((i->function & FUNC_POINTER) && d->connect == 0 && d->response == RES_DATA) {
            read_buttons(dev, d, i, b, a);
        } else {
            clear_buttons(b);
        }
    }
    for (n = 0; n < HOOKS; n++) {
        if (g_8c5394f4[n]) {
            g_8c5394f4[n]();
        }
    }
}

static void server(void)
{
    Sint32 n;
    Sint32 dev;
    const KDS_DEVICE *d;
    const KDS_DEVICEINFO *i;
    const Uint8 *fd;
    Axes *a;
    Ident *x;

    a = g_8c5394a0;
    x = g_8c5394e8;
    for (n = 0; n < PORTS; n++, a++, x++) {
        dev = g_8c14eac4[n];
        d = kdGetDevice(dev);
        i = kdGetDeviceInfo(dev);
        fd = kdDevGetFD(i, FUNC_POINTER);
        if ((i->function & FUNC_POINTER) && d->connect == 0 && d->response == RES_DATA) {
            read_axes(dev, d, i, a);
            read_ident(fd, x);
        } else {
            clear_axes(a);
            clear_ident(x);
        }
    }
    for (n = 0; n < HOOKS; n++) {
        if (g_8c539534[n]) {
            g_8c539534[n]();
        }
    }
}
