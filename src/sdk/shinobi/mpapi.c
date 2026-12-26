/* Shinobi mpapi: Maple driver start/stop, frame send and receive, and its settings. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;

#define NULL ((void *)0)
#define tas(p) _builtin_tas(p)
#define DEVICES 24
#define PORTS 4
#define PER_PORT 6
#define RESP_BYTES 0x400
#define F_CONTROLLER 1
/* Maple register word indexes (base 0xa05f6c00). */
#define R_TABLE 1
#define R_TRIGGER 4
#define R_ENABLE 5
#define R_START 6
#define R_SYSTEM 32
#define R_RANGE 35
/* The bus counts its timeout in units of 20 ns. */
#define TIMEOUT_UNIT_NS 20
#define TOUT(n) ((Uint32)(n) << 16)
#define ERR_DMA (-1)
#define ERR_SEM (-2)
#define ERR_STATE (-3)

typedef struct {
    Uint8 lmon, lmold, lmcon, lmremv;
    Uint32 playcount;
} Port;

typedef struct {
    Uint32 function;
    Uint8 fd[3][4];
    Uint8 is_root;
    Uint8 area_code;
    Uint8 connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} DevInfo;

/* Driver-side device record. cmd is the standing command, which buildFrame uses when queued is 0.
   qSeq and sSeq are the sequence numbers of the queued and sent commands. */
typedef struct {
    Uint8 on, old, connect, remove;
    Uint8 cmd, oldCmd, queued, sent;
    Uint8 response, dst, src, words;
    Uint8 changed, seen, rsv0e[2];
    void *recv;
    Sint32 err;
    Sint32 qSeq, sSeq, dSeq;
    Uint32 retry;
    Uint8 rsv28[4];
} Dev;

/* The tN words are ASCII tags the library leaves between groups. */
typedef struct {
    Uint32 t0;
    Port port[PORTS];
    Uint32 t1;
    Dev dev[DEVICES];
    Uint32 t2;
    DevInfo info[DEVICES];
    Uint32 t3;
    char enable[DEVICES];
    Uint32 t4;
    Sint32 gun;
    Sint32 gunNow;
    Uint8 rsv0[8];
    Sint32 autoflash;
    Sint32 received;
    Uint32 sendbuf, recvbuf;
    Uint32 *last;
    Uint8 rsv1[8];
    Sint32 lastWords, sendSize, nextSeq;
    Uint32 t5;
    Uint32 *recvData[2][DEVICES];
    Uint8 *frame[2];
    void *lastSend;
    Sint32 recvSide, sendSide;
    Uint32 t6;
    Sint32 timeout, swapmode, debugmode, nopcount, speed;
    Uint32 t7;
    Uint32 dreqcount, rootplay;
    Sint32 optimize, nops;
    Sint32 pending;
    Uint32 rsv2;
    Uint32 t8;
    volatile Sint32 *reg;
    Uint32 t9;
} Ctx;

extern char *_mp_SemaphoreAddress;
extern Ctx _mp_Context;
extern Ctx *_mp;
extern const Uint8 _mp_Per2APTable[DEVICES];
extern const Sint32 _mp_RootDeviceNo[PORTS];
extern const Sint32 _mp_MajorVersion;
extern const Sint32 _mp_MinorVersion;

#ifdef __GNUC__
/* Host build only: the DC vsprintf takes a char * list; init ignores its size arguments. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#endif
/* SHC's stdarg.h is unavailable; this reproduces its va_start for a 4-byte last named argument. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)
#define P2 0xa0000000
/* DMA may reach all of main memory, 0x0c000000-0x0cffffff; 0x6155 is the write key. */
#define RANGE_ALL 0x6155404f

extern Uint32 syTmrGetCount(void);
extern Uint32 syTmrDiffCount(Uint32 a, Uint32 b);
extern int vsprintf(char *buf, const char *fmt, char *ap);
extern const Sint32 kdgGunModeTimeout;
extern void mpdrv_init_globals(void);
extern Sint32 mpdrv_insertnop(Sint32 n);
extern Sint32 mpdrv_set_end_ns(void);
extern Sint32 mpdrv_check_port(Sint32 port);
extern Sint32 mpdrv_make_devicedata(Sint32 dev, Sint32 port);
extern void *mpdrv_v2p(void *va);
extern Sint32 mpdrv_set_dreq_ns(Sint32 dev);
extern Sint32 mpdrv_set_allstatreq_ns(Sint32 dev);
extern Sint32 mpdrv_set_dreset_ns(Sint32 dev);
extern Sint32 mpdrv_set_dkill_ns(Sint32 dev);
extern Sint32 mpdrv_set_getcond_ns(Sint32 dev, Sint32 func);

void mpdrv_dpf(const char *fmt, ...);
const Dev *mpdrv_get_device(Sint32 dev);

/* Debug print sink for mpdrv_dpf; nothing sets it. */
void (*_mpdrv_dbg_out)(const char *s) = NULL;

static const char semFail[] = "***FATAL ERROR:Cannot get semaphore!\n";
static char dpfBuf[256];

/* Round the address in v up to a multiple of 32. */
#define ALIGN32(v)               \
    if ((v) & 31) {              \
        (v) += 32;               \
        (v) &= ~31;              \
    }

Sint32 mpdrv_init(void *sbuf, Sint32 sbytes, void *rbuf, Sint32 rbytes)
{
    Sint32 p;

    _mp = &_mp_Context;
    _mp->sendbuf = (Uint32)sbuf;
    _mp->recvbuf = (Uint32)rbuf;
    ALIGN32(_mp->sendbuf)
    ALIGN32(_mp->recvbuf)
    _mp->sendbuf |= P2;
    _mp->recvbuf |= P2;
    mpdrv_init_globals();
    for (p = 0; p < PORTS; p++) {
        if (_mp->enable[_mp_RootDeviceNo[p]]) {
            mpdrv_set_dreq_ns(_mp_RootDeviceNo[p]);
        }
    }
    mpdrv_set_end_ns();
    _mp->received = 1;
    _mp->reg[R_RANGE] = RANGE_ALL;
    _mp->reg[R_TRIGGER] = 0;
    _mp->reg[R_SYSTEM] = _mp->timeout | _mp->speed;
    _mp->reg[R_ENABLE] = 1;
    return 0;
}

/* rbufs[k] is the buffer for device map[k]: room for two responses of RESP_BYTES after rounding up to 32 bytes.
   init_globals first lays rbufs out as one buffer; the loops after it replace that. */
Sint32 mpdrv_init_ex(Sint32 *map, void **rbufs, void *sbuf, Sint32 n)
{
    Sint32 k;
    Sint32 dv;
    Uint32 at;

    _mp = &_mp_Context;
    _mp->sendbuf = (Uint32)sbuf;
    _mp->recvbuf = (Uint32)rbufs;
    ALIGN32(_mp->sendbuf)
    ALIGN32(_mp->recvbuf)
    _mp->sendbuf |= P2;
    _mp->recvbuf |= P2;
    mpdrv_init_globals();
    for (k = 0; k < DEVICES; k++) {
        _mp->recvData[0][k] = NULL;
        _mp->recvData[1][k] = NULL;
    }
    for (k = 0; k < n; k++) {
        at = (Uint32)rbufs[k];
        ALIGN32(at)
        at |= P2;
        dv = map[k];
        _mp->recvData[0][dv] = (Uint32 *)at;
        _mp->recvData[1][dv] = (Uint32 *)(at + RESP_BYTES);
    }
    _mp->frame[0] = (Uint8 *)_mp->sendbuf;
    _mp->frame[1] = (Uint8 *)(_mp->sendbuf + n * RESP_BYTES);
    _mp->last = (Uint32 *)_mp->frame[0];
    for (k = 0; k < DEVICES; k++) {
        _mp->enable[k] = 0;
    }
    for (k = 0; k < n; k++) {
        dv = map[k];
        switch (dv) {
        case 0:
        case 6:
        case 12:
        case 18:
            _mp->enable[dv] = 'r';
            break;
        default:
            _mp->enable[dv] = 'e';
            break;
        }
    }
    for (k = 0; k < PORTS; k++) {
        if (_mp->enable[_mp_RootDeviceNo[k]]) {
            mpdrv_set_dreq_ns(_mp_RootDeviceNo[k]);
        }
    }
    mpdrv_set_end_ns();
    _mp->received = 1;
    _mp->reg[R_RANGE] = RANGE_ALL;
    _mp->reg[R_TRIGGER] = 0;
    _mp->reg[R_SYSTEM] = _mp->timeout | _mp->speed;
    _mp->reg[R_ENABLE] = 1;
    return 0;
}

/* Close the frame: devices with nothing queued get their standing command. */
static Sint32 buildFrame(void)
{
    Sint32 dv;
    Sint32 fn;
    Dev *d = _mp->dev;
    DevInfo *di = _mp->info;

    if (_mp->nops > 0) {
        mpdrv_insertnop(_mp->nops);
    }
    for (dv = 0; dv < DEVICES; dv++, d++, di++) {
        if (!_mp->enable[dv]) {
            continue;
        }
        if (d->queued) {
            continue;
        }
        switch (d->cmd) {
        case 1:
            mpdrv_set_dreq_ns(dv);
            break;
        case 2:
            mpdrv_set_allstatreq_ns(dv);
            break;
        case 3:
            mpdrv_set_dreset_ns(dv);
            break;
        case 4:
            mpdrv_set_dkill_ns(dv);
            break;
        case 9:
            /* Controllers are polled for the controller function alone. */
            fn = di->function;
            if (fn & F_CONTROLLER) {
                fn = F_CONTROLLER;
            }
            mpdrv_set_getcond_ns(dv, fn);
            break;
        case 10:
        case 11:
        case 12:
        case 13:
        case 0:
        case 0xff:
            break;
        default:
            break;
        }
    }
    mpdrv_set_end_ns();
    return 0;
}

Sint32 mpdrv_frame_send(void)
{
    Sint32 dv;
    Dev *d;

    if (_mp->received != 1) {
        return ERR_STATE;
    }
    if (_mp->reg[R_START] & 1) {
        return ERR_DMA;
    }
    if (!tas(_mp_SemaphoreAddress)) {
        mpdrv_dpf(semFail);
        return ERR_SEM;
    }
    if (_mp->gunNow != _mp->gun) {
        _mp->gunNow = _mp->gun;
        if (_mp->gun) {
            /* kdgGunModeTimeout is in microseconds. */
            _mp->timeout = TOUT((kdgGunModeTimeout * 1000) / TIMEOUT_UNIT_NS);
            _mp->reg[R_ENABLE] = 0;
            _mp->reg[R_SYSTEM] = _mp->timeout | _mp->speed;
            _mp->reg[R_ENABLE] = 1;
        } else {
            _mp->timeout = TOUT(50000);
            _mp->reg[R_ENABLE] = 0;
            _mp->reg[R_SYSTEM] = _mp->timeout | _mp->speed;
            _mp->reg[R_ENABLE] = 1;
        }
    }
    buildFrame();
    _mp->lastSend = _mp->frame[_mp->sendSide];
    _mp->reg[R_TABLE] = (Sint32)mpdrv_v2p(_mp->frame[_mp->sendSide]);
    _mp->reg[R_START] = 1;
    _mp->lastWords = 0;
    _mp->sendSide ^= 1;
    _mp->last = (Uint32 *)_mp->frame[_mp->sendSide];
    _mp->recvSide ^= 1;
    _mp->sendSize = 0;
    d = _mp->dev;
    for (dv = 0; dv < DEVICES; dv++, d++) {
        if (_mp->enable[dv]) {
            d->sent = d->queued;
            d->queued = 0;
            d->sSeq = d->qSeq;
            d->qSeq = 0;
        }
    }
    _mp->received = 0;
    *_mp_SemaphoreAddress = 0;
    return 0;
}

Sint32 mpdrv_frame_recv_pre(void)
{
    if (_mp->received) {
        return ERR_STATE;
    }
    if (_mp->reg[R_START] & 1) {
        return ERR_DMA;
    }
    if (!tas(_mp_SemaphoreAddress)) {
        mpdrv_dpf(semFail);
        return ERR_SEM;
    }
    return 0;
}

Sint32 mpdrv_frame_recv_post(void)
{
    _mp->received = 1;
    *_mp_SemaphoreAddress = 0;
    return 0;
}

Sint32 mpdrv_frame_recv_main(void)
{
    Sint32 p;
    Sint32 k;

    for (p = 0; p < PORTS; p++) {
        if (!_mp->enable[_mp_RootDeviceNo[p]]) {
            continue;
        }
        mpdrv_check_port(p);
        for (k = 0; k < PER_PORT; k++) {
            if (_mp->enable[p * PER_PORT + k]) {
                mpdrv_make_devicedata(p * PER_PORT + k, p);
            }
        }
    }
    return 0;
}

/* Wait for any DMA, disable the bus, point it at a table at the top of RAM, then wait again. Each wait gives up
   after a fixed count, so DMA may still run when this returns 0. */
Sint32 mpdrv_exit(void)
{
    Uint32 t0 = syTmrGetCount();

    while (_mp->reg[R_START] & 1) {
        if ((Sint32)syTmrDiffCount(t0, syTmrGetCount()) > 100000) {
            break;
        }
    }
    _mp->reg[R_START] = 0;
    _mp->reg[R_ENABLE] = 0;
    _mp->reg[R_TRIGGER] = 0;
    _mp->reg[R_RANGE] = RANGE_ALL;
    _mp->reg[R_SYSTEM] = TOUT(50000);
    _mp->reg[R_TABLE] = 0x0cff0000;
    t0 = syTmrGetCount();
    while (_mp->reg[R_START] & 1) {
        if ((Sint32)syTmrDiffCount(t0, syTmrGetCount()) > 17000) {
            break;
        }
    }
    return 0;
}

void mpdrv_dpf(const char *fmt, ...)
{
    char *ap;

    if (_mp->debugmode) {
        VA_START(ap, fmt);
        vsprintf(dpfBuf, fmt, ap);
        if (_mpdrv_dbg_out != NULL) {
            _mpdrv_dbg_out(dpfBuf);
        }
    }
}

const Dev *mpdrv_get_device(Sint32 dv)
{
    return &_mp->dev[dv];
}

const DevInfo *mpdrv_get_deviceinfo(Sint32 dv)
{
    return &_mp->info[dv];
}

const Port *mpdrv_get_portstatus(Sint32 p)
{
    return &_mp->port[p];
}

Sint32 mpdrv_stat(Sint32 dv, Sint32 seq)
{
    const Dev *d = mpdrv_get_device(dv);

    if (d->dSeq == seq) {
        return 1;
    }
    return 0;
}

Sint32 mpdrv_ischanged(Sint32 dv)
{
    const Dev *d = mpdrv_get_device(dv);

    return d->changed;
}

void mpdrv_recognize(Sint32 dv)
{
    Dev *d = (Dev *)mpdrv_get_device(dv);

    d->seen = 1;
}

void mpdrv_timeout(Sint32 v)
{
    _mp->timeout = TOUT(v);
}

Sint32 mpdrv_get_timeout(void)
{
    return (Uint16)(_mp->timeout >> 16);
}

void mpdrv_swapmode(Sint32 v)
{
    _mp->swapmode = v & 1;
}

Sint32 mpdrv_get_swapmode(void)
{
    return _mp->swapmode;
}

void mpdrv_nopcount(Sint32 v)
{
    _mp->nopcount = v;
}

Sint32 mpdrv_get_nopcount(void)
{
    return _mp->nopcount;
}

void mpdrv_speed(Sint32 v)
{
    _mp->speed = v;
}

Sint32 mpdrv_get_speed(void)
{
    return _mp->speed;
}

void mpdrv_get_version(Sint32 *major, Sint32 *minor)
{
    if (major != NULL) {
        *major = _mp_MajorVersion;
    }
    if (minor != NULL) {
        *minor = _mp_MinorVersion;
    }
}

void mpdrv_debugmode(Sint32 v)
{
    _mp->debugmode = v;
}

Sint32 mpdrv_get_debugmode(void)
{
    return _mp->debugmode;
}

void mpdrv_dreqcount(Sint32 v)
{
    _mp->dreqcount = v;
}

Sint32 mpdrv_get_dreqcount(void)
{
    return _mp->dreqcount;
}

void mpdrv_optimize(Sint32 v)
{
    _mp->optimize = v;
    _mp->nops = v;
}

Sint32 mpdrv_get_optimize(void)
{
    return _mp->nops;
}

void *mpdrv_get_lastsendaddr(void)
{
    return _mp->lastSend;
}

void mpdrv_rootplay(Sint32 v)
{
    _mp->rootplay = v;
}

Sint32 mpdrv_get_rootplay(void)
{
    return _mp->rootplay;
}

void mpdrv_gunmode(Sint32 v)
{
    _mp->gun = v;
}

Sint32 mpdrv_get_gunmode(void)
{
    return _mp->gunNow;
}

void mpdrv_autoflash(Sint32 v)
{
    _mp->autoflash = v;
}

Sint32 mpdrv_get_autoflash(void)
{
    return _mp->autoflash;
}
