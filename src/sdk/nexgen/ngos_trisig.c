/* Serial stream driver (0xabb70): line, modem and baud settings, open and close; shares g_8c526ed0 with the ring read and write. */
typedef unsigned long Uint32;
typedef unsigned short Uint16;
typedef unsigned char Uint8;

typedef struct {
    Uint8 flags;
    Uint8 b[3];
} SerCfg;

typedef union {
    Uint32 all;
    struct {
        unsigned int dsr : 1;
        unsigned int ring : 1;
        unsigned int line : 1;
        unsigned int b28 : 1;
        unsigned int b27 : 1;
        unsigned int b26 : 1;
        unsigned int b25 : 1;
        unsigned int open : 1;
        unsigned int rest : 24;
    } bits;
} SerEvent;

typedef struct {
    int (*open)(void *req);
    void *f4;
    void (*event)(SerEvent *ev);
} SerOps;

typedef struct {
    char pad00[0x0c];
    Uint32 mode;
    Uint32 ctl;
    char pad14[0x18 - 0x14];
    Uint32 stat;
    char pad1c[0x20 - 0x1c];
    Uint32 baud;
    char pad24[0x6c - 0x24];
    volatile Uint32 flags;
} SerPort;

typedef struct {
    SerPort *port;
    SerOps *ops;
    Uint8 modem;
    Uint8 line;
    Uint16 speed;
    SerCfg cfg;
    union {
        Uint32 all;
        struct {
            unsigned int dsr : 1;
            unsigned int ring : 1;
            unsigned int line : 1;
            unsigned int rest : 29;
        } bits;
    } mask;
    SerEvent ev;
} SerState;

typedef struct {
    Uint32 a[5];
    void *table;
    Uint32 id;
} SerReq;

extern SerState g_8c526ed0;
typedef void (*NGfn)(void);
extern NGfn g_8c10f4bc[5];
extern SerOps *dteGetApi(void);
extern Uint32 mdmOptInit(void);

#define SER_EVENT(bit, f) \
    if (g_8c526ed0.mask.bits.bit) { \
        g_8c526ed0.ev.bits.f = 1; \
        g_8c526ed0.ops->event(&g_8c526ed0.ev); \
        g_8c526ed0.ev.all = 0; \
    }

void fn_8c0bbb70(SerCfg *cfg)
{
    Uint16 old;
    Uint32 prev;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    g_8c526ed0.cfg = *cfg;
    prev = g_8c526ed0.port->ctl;
    g_8c526ed0.port->ctl &= ~0x78;
    if (g_8c526ed0.cfg.flags & 0x10) {
        g_8c526ed0.port->ctl |= 8;
    }
    if (g_8c526ed0.cfg.flags & 0x20) {
        g_8c526ed0.port->ctl |= 0x10;
    }
    if (g_8c526ed0.cfg.flags & 0x40) {
        g_8c526ed0.port->ctl |= 0x20;
    }
    if (g_8c526ed0.cfg.flags & 0x80) {
        g_8c526ed0.port->ctl |= 0x40;
    }
    prev ^= g_8c526ed0.port->ctl;
    if (prev) {
        g_8c526ed0.port->flags |= 8;
    }
    _builtin_set_imask(old);
}

Uint8 *fn_8c0bbc14(void)
{
    return &g_8c526ed0.modem;
}

void fn_8c0bbc1a(Uint32 *mask)
{
    g_8c526ed0.mask.all = *mask;
}

void fn_8c0bbc22(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    g_8c526ed0.line = 0;
    switch (p->ctl & 0xc00) {
    case 0xc00:
        break;
    case 0x800:
        g_8c526ed0.line |= 1;
        break;
    case 0x400:
        g_8c526ed0.line |= 2;
        break;
    case 0:
        g_8c526ed0.line |= 3;
        break;
    }
    switch (p->ctl & 0x380) {
    case 0x80:
        g_8c526ed0.line |= 0x18;
        break;
    case 0x180:
        g_8c526ed0.line |= 8;
        break;
    case 0x280:
        g_8c526ed0.line |= 0x38;
        break;
    case 0x380:
        g_8c526ed0.line |= 0x28;
        break;
    }
    if (p->ctl & 0x1000) {
        g_8c526ed0.line |= 4;
    }
    SER_EVENT(line, line)
    _builtin_set_imask(old);
}

void fn_8c0bbd12(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    g_8c526ed0.modem = 0;
    if (p->ctl & 2) {
        g_8c526ed0.modem |= 1;
    }
    if (p->ctl & 4) {
        g_8c526ed0.modem |= 2;
    }
    SER_EVENT(line, line)
    _builtin_set_imask(old);
}

void fn_8c0bbd98(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    switch (p->baud) {
    case 300:
        g_8c526ed0.speed = 1;
        break;
    case 1200:
        g_8c526ed0.speed = 2;
        break;
    case 2400:
        g_8c526ed0.speed = 3;
        break;
    case 4800:
        g_8c526ed0.speed = 4;
        break;
    case 9600:
        g_8c526ed0.speed = 6;
        break;
    case 14400:
        g_8c526ed0.speed = 8;
        break;
    case 19200:
        g_8c526ed0.speed = 10;
        break;
    case 38400:
        g_8c526ed0.speed = 27;
        break;
    case 57600:
        g_8c526ed0.speed = 46;
        break;
    case 115200:
        g_8c526ed0.speed = 51;
        break;
    case 230400:
        g_8c526ed0.speed = 53;
        break;
    case 460800:
        g_8c526ed0.speed = 54;
        break;
    }
    SER_EVENT(line, line)
    _builtin_set_imask(old);
}

void fn_8c0bbe98(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    if (p->mode & 1) {
        p->ctl |= 6;
    } else {
        p->ctl &= ~6;
    }
    fn_8c0bbd12(p);
    _builtin_set_imask(old);
}

void fn_8c0bbee6(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    if ((p->mode & 0x441) == 0x41 && (p->stat & 10) != 10) {
        p->mode |= 0x400;
        SER_EVENT(dsr, dsr)
    }
    _builtin_set_imask(old);
}

void fn_8c0bbf58(SerPort *p)
{
    Uint16 old;

    (void)p;
    old = _builtin_get_imask();
    _builtin_set_imask(15);
    SER_EVENT(ring, ring)
    _builtin_set_imask(old);
}

int fn_8c0bbfc4(SerPort *p)
{
    SerPort *port = p;
    Uint16 old;
    SerReq req;
    void *zero;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    if (port->mode & 0x40) {
        _builtin_set_imask(old);
        return -7;
    }
    port->mode |= 0x40;
    g_8c526ed0.port = port;
    if (!g_8c526ed0.ops) {
        if (!(g_8c526ed0.ops = dteGetApi())) {
            _builtin_set_imask(old);
            return -40;
        }
        zero = 0;
        req.a[0] = (Uint32)zero;
        req.a[1] = (Uint32)zero;
        req.a[2] = (Uint32)zero;
        req.a[3] = (Uint32)zero;
        req.a[4] = (Uint32)zero;
        req.table = (char *)g_8c10f4bc;
        req.id = mdmOptInit();
        if (g_8c526ed0.ops->open(&req)) {
            g_8c526ed0.ops = zero;
            _builtin_set_imask(old);
            return -26;
        }
        g_8c526ed0.ev.bits.open = 1;
        g_8c526ed0.ops->event(&g_8c526ed0.ev);
        g_8c526ed0.ev.all = (Uint32)zero;
        fn_8c0bbc22(port);
        fn_8c0bbd12(port);
        fn_8c0bbd98(port);
    }
    _builtin_set_imask(old);
    return 0;
}

int fn_8c0bc0b2(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    if (!(p->mode & 0x40)) {
        _builtin_set_imask(old);
        return -7;
    }
    p->mode &= ~0x41;
    fn_8c0bbe98(p);
    _builtin_set_imask(old);
    return 0;
}

typedef struct {
    char *name;
    int type;
    int f8;
    int f12;
    NGfn fn[10];
} NGserdrv;

extern int ngDevCntl();
extern Uint32 *fn_8c0bb8f8();
extern Uint32 *fn_8c0bba38();

const char g_8c0fc518[] = "\nNexGenModem Ver.1.2 Build:Oct 12 2000 18:33:00\n";

const NGserdrv ngSerDrv_Trisignal = {
    "Trisignal", 1, 0, 0,
    {(NGfn)fn_8c0bbfc4, (NGfn)fn_8c0bc0b2, (NGfn)ngDevCntl, (NGfn)fn_8c0bbe98,
     (NGfn)fn_8c0bbd98, (NGfn)fn_8c0bbc22, (NGfn)fn_8c0bbd12, 0, (NGfn)fn_8c0bbf58,
     (NGfn)fn_8c0bbee6}
};

NGfn g_8c10f4bc[5] = {
    (NGfn)fn_8c0bb8f8, (NGfn)fn_8c0bba38, (NGfn)fn_8c0bbb70, (NGfn)fn_8c0bbc14,
    (NGfn)fn_8c0bbc1a
};
