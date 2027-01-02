/* Serial stream driver (0xabb70): line, modem and baud settings, open and close; shares trisigState with the ring read and write. */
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

extern SerState trisigState;
typedef void (*NGfn)(void);
extern NGfn trisigDteCallbacks[5];
extern SerOps *dteGetApi(void);
extern Uint32 mdmOptInit(void);

#define SER_EVENT(bit, f) \
    if (trisigState.mask.bits.bit) { \
        trisigState.ev.bits.f = 1; \
        trisigState.ops->event(&trisigState.ev); \
        trisigState.ev.all = 0; \
    }

void Trisig_SetModemStatus(SerCfg *cfg)
{
    Uint16 old;
    Uint32 prev;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    trisigState.cfg = *cfg;
    prev = trisigState.port->ctl;
    trisigState.port->ctl &= ~0x78;
    if (trisigState.cfg.flags & 0x10) {
        trisigState.port->ctl |= 8;
    }
    if (trisigState.cfg.flags & 0x20) {
        trisigState.port->ctl |= 0x10;
    }
    if (trisigState.cfg.flags & 0x40) {
        trisigState.port->ctl |= 0x20;
    }
    if (trisigState.cfg.flags & 0x80) {
        trisigState.port->ctl |= 0x40;
    }
    prev ^= trisigState.port->ctl;
    if (prev) {
        trisigState.port->flags |= 8;
    }
    _builtin_set_imask(old);
}

Uint8 *Trisig_GetDteSettings(void)
{
    return &trisigState.modem;
}

void Trisig_SetEventMask(Uint32 *mask)
{
    trisigState.mask.all = *mask;
}

void Trisig_SetLineControl(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    trisigState.line = 0;
    switch (p->ctl & 0xc00) {
    case 0xc00:
        break;
    case 0x800:
        trisigState.line |= 1;
        break;
    case 0x400:
        trisigState.line |= 2;
        break;
    case 0:
        trisigState.line |= 3;
        break;
    }
    switch (p->ctl & 0x380) {
    case 0x80:
        trisigState.line |= 0x18;
        break;
    case 0x180:
        trisigState.line |= 8;
        break;
    case 0x280:
        trisigState.line |= 0x38;
        break;
    case 0x380:
        trisigState.line |= 0x28;
        break;
    }
    if (p->ctl & 0x1000) {
        trisigState.line |= 4;
    }
    SER_EVENT(line, line)
    _builtin_set_imask(old);
}

void Trisig_SetModemControl(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    trisigState.modem = 0;
    if (p->ctl & 2) {
        trisigState.modem |= 1;
    }
    if (p->ctl & 4) {
        trisigState.modem |= 2;
    }
    SER_EVENT(line, line)
    _builtin_set_imask(old);
}

void Trisig_SetBaudRate(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    switch (p->baud) {
    case 300:
        trisigState.speed = 1;
        break;
    case 1200:
        trisigState.speed = 2;
        break;
    case 2400:
        trisigState.speed = 3;
        break;
    case 4800:
        trisigState.speed = 4;
        break;
    case 9600:
        trisigState.speed = 6;
        break;
    case 14400:
        trisigState.speed = 8;
        break;
    case 19200:
        trisigState.speed = 10;
        break;
    case 38400:
        trisigState.speed = 27;
        break;
    case 57600:
        trisigState.speed = 46;
        break;
    case 115200:
        trisigState.speed = 51;
        break;
    case 230400:
        trisigState.speed = 53;
        break;
    case 460800:
        trisigState.speed = 54;
        break;
    }
    SER_EVENT(line, line)
    _builtin_set_imask(old);
}

void Trisig_UpdateDtrRts(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    if (p->mode & 1) {
        p->ctl |= 6;
    } else {
        p->ctl &= ~6;
    }
    Trisig_SetModemControl(p);
    _builtin_set_imask(old);
}

void Trisig_StartOutput(SerPort *p)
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

void Trisig_PostRingEvent(SerPort *p)
{
    Uint16 old;

    (void)p;
    old = _builtin_get_imask();
    _builtin_set_imask(15);
    SER_EVENT(ring, ring)
    _builtin_set_imask(old);
}

int Trisig_Open(SerPort *p)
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
    trisigState.port = port;
    if (!trisigState.ops) {
        if (!(trisigState.ops = dteGetApi())) {
            _builtin_set_imask(old);
            return -40;
        }
        zero = 0;
        req.a[0] = (Uint32)zero;
        req.a[1] = (Uint32)zero;
        req.a[2] = (Uint32)zero;
        req.a[3] = (Uint32)zero;
        req.a[4] = (Uint32)zero;
        req.table = (char *)trisigDteCallbacks;
        req.id = mdmOptInit();
        if (trisigState.ops->open(&req)) {
            trisigState.ops = zero;
            _builtin_set_imask(old);
            return -26;
        }
        trisigState.ev.bits.open = 1;
        trisigState.ops->event(&trisigState.ev);
        trisigState.ev.all = (Uint32)zero;
        Trisig_SetLineControl(port);
        Trisig_SetModemControl(port);
        Trisig_SetBaudRate(port);
    }
    _builtin_set_imask(old);
    return 0;
}

int Trisig_Close(SerPort *p)
{
    Uint16 old;

    old = _builtin_get_imask();
    _builtin_set_imask(15);
    if (!(p->mode & 0x40)) {
        _builtin_set_imask(old);
        return -7;
    }
    p->mode &= ~0x41;
    Trisig_UpdateDtrRts(p);
    _builtin_set_imask(old);
    return 0;
}

typedef struct {
    char *name;
    int type;
    int devd_flags;
    int devd_init_f;
    NGfn fn[10];
} NGserdrv;

extern int ngDevCntl();
extern Uint32 *Trisig_Read();
extern Uint32 *Trisig_Write();

const char nexgenVerModemBuild[] = "\nNexGenModem Ver.1.2 Build:Oct 12 2000 18:33:00\n";

const NGserdrv ngSerDrv_Trisignal = {
    "Trisignal", 1, 0, 0,
    {(NGfn)Trisig_Open, (NGfn)Trisig_Close, (NGfn)ngDevCntl, (NGfn)Trisig_UpdateDtrRts,
     (NGfn)Trisig_SetBaudRate, (NGfn)Trisig_SetLineControl, (NGfn)Trisig_SetModemControl, 0, (NGfn)Trisig_PostRingEvent,
     (NGfn)Trisig_StartOutput}
};

NGfn trisigDteCallbacks[5] = {
    (NGfn)Trisig_Read, (NGfn)Trisig_Write, (NGfn)Trisig_SetModemStatus, (NGfn)Trisig_GetDteSettings,
    (NGfn)Trisig_SetEventMask
};
