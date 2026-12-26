/* Shinobi mpdrv: build Maple command frames and decode each port's and device's response. */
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
#define SYSTEM_BUS_REVISION (*(volatile Sint32 *)0xa05f689c & 0xff)
#define TOUT(n) ((Uint32)(n) << 16)
#define ERR_DMA (-1)
#define ERR_SEM (-2)
#define ERR_STATE (-3)
#define CMD_DREQ 1
#define RESP_STATUS 5
#define RESP_ERROR_MIN 0xe0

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

/* Driver-side device record. cmd is the command decoding chose; queued and sent hold command codes, or 0 for
   none. qSeq and sSeq are their sequence numbers, dSeq that of the last command decoded. */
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
/* Host build only: the decode helpers keep the library's unused arguments. */
#pragma GCC diagnostic ignored "-Wunused-parameter"
#endif
/* Body of a locking set call: run call under the bus semaphore and return its result. If the
   semaphore is already held, print semFail and return ERR_SEM without running call. */
#define LOCKED(call)                    \
    Sint32 rc;                          \
                                        \
    if (!tas(_mp_SemaphoreAddress)) {   \
        mpdrv_dpf(semFail);             \
        return ERR_SEM;                 \
    }                                   \
    rc = call;                          \
    *_mp_SemaphoreAddress = 0;          \
    return rc;

/* Fold four bytes, most significant first, into one word. */
#define WORD4(a, b, c, d) \
    ((((a) << 24) & 0xff000000) | (((b) << 16) & 0xff0000) | (((c) << 8) & 0xff00) | ((d) & 0xff))
#define BSWAP(x) \
    ((((x) << 24) & 0xff000000) | (((x) << 8) & 0xff0000) | (((x) >> 8) & 0xff00) | (((x) >> 24) & 0xff))
/* Either value in a reply's first word means no device answered. */
#define NOANS1 0xffffffff
#define NOANS2 0xffffff00

extern void mpdrv_dpf(const char *fmt, ...);
extern void mpdrv_swapmode(Sint32 v);
extern Sint32 mpdrv_swaplong(Uint32 *w, Sint32 n);

Sint32 mpdrv_hreset(Sint32 port);
Sint32 mpdrv_set_hreset_ns(Sint32 port);
Sint32 mpdrv_set_transagain_ns(Sint32 dv);
Sint32 mpdrv_set_end_ns(void);
Sint32 mpdrv_set_getcond_ns(Sint32 dv, Sint32 func);
Sint32 mpdrv_set_dreq_ns(Sint32 dv);
Sint32 mpdrv_set_dkill_ns(Sint32 dv);
Sint32 mpdrv_set_dreset_ns(Sint32 dv);
Sint32 mpdrv_set_allstatreq_ns(Sint32 dv);
Sint32 mpdrv_set_getminfo_ns(Sint32 dv, Sint32 func, Sint32 pt);
Sint32 mpdrv_set_bread_ns(Sint32 dv, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk);
Sint32 mpdrv_set_bwrite_ns(Sint32 dv, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk, const void *src,
                           Sint32 n);
Sint32 mpdrv_set_getlerr_ns(Sint32 dv, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk);
Sint32 mpdrv_set_arctrl_ns(Sint32 dv, const void *buf);
Sint32 mpdrv_set_ft4ctrl_ns(Sint32 dv, const void *buf);
Sint32 mpdrv_set_setcond_ns(Sint32 dv, Sint32 func, const void *buf, Sint32 n);
Sint32 mpdrv_insertnop(Sint32 n);
void *mpdrv_v2p(void *va);

static Sint32 rootUpdate(Sint32 port, DevInfo *di, Dev *d, Uint32 *rx);
static Sint32 expUpdate(Uint8 bit, Port *ps, DevInfo *di, Dev *d, Uint32 *rx);
static Sint32 infoRead(DevInfo *di, Dev *d, Uint32 *rx);
static Sint32 infoClear(DevInfo *di);
static Sint32 wfill(void *at, Sint32 v, Sint32 n);
static void regsBind(void);

/* Connector bit (one-hot in the low nibble) to direction number; anything else is 0. */
static Uint8 dirOfBit[16] = {0, 0, 1, 0, 2, 0, 0, 0, 3, 0, 0, 0, 0, 0, 0, 0};

void mpdrv_init_globals(void)
{
    Sint32 k;

    _mp->recvSide = 0;
    _mp->sendSide = 0;
    for (k = 0; k < DEVICES; k++) {
        _mp->recvData[0][k] = (Uint32 *)(_mp->recvbuf + k * RESP_BYTES);
        _mp->recvData[1][k] = (Uint32 *)(_mp->recvbuf + (k + DEVICES) * RESP_BYTES);
    }
    _mp->frame[0] = (Uint8 *)_mp->sendbuf;
    _mp->frame[1] = (Uint8 *)(_mp->sendbuf + 0x3000);
    _mp->last = (Uint32 *)_mp->frame[0];
    wfill(_mp->port, 0, sizeof(_mp->port) / 4);
    wfill(_mp->dev, 0, sizeof(_mp->dev) / 4);
    for (k = 0; k < DEVICES; k++) {
        infoClear(&_mp->info[k]);
    }
    for (k = 0; k < DEVICES; k++) {
        _mp->enable[k] = 0;
    }
    {
        char bitOf[PORTS] = {1, 2, 4, 8};
        char live;
        Sint32 p;
        Sint32 s;

        /* System bus revision 1 or older wires only ports A-C. */
        if (SYSTEM_BUS_REVISION <= 1) {
            live = 7;
        } else {
            live = 15;
        }
        for (p = 0; p < PORTS; p++) {
            if (bitOf[p] & live) {
                _mp->enable[p * PER_PORT] = 'R';
                for (s = 0; s < PER_PORT - 1; s++) {
                    _mp->enable[p * PER_PORT + 1 + s] = 'E';
                }
            }
        }
    }
    _mp->timeout = (Sint32)TOUT(50000);
    _mp->sendSize = 0;
    _mp->lastWords = 0;
    _mp->nextSeq = 1;
    _mp->debugmode = 0;
    _mp->rsv2 = 0;
    _mp->pending = 0;
    _mp->nopcount = 5;
    _mp->speed = 0;
    _mp->dreqcount = 10;
    _mp->rootplay = 5;
    _mp->optimize = 0;
    _mp->nops = 0;
    _mp->gun = 0;
    _mp->gunNow = 0;
    _mp->autoflash = 0;
    /* Each tag's bytes spell ASCII in memory: 'PORT', 'DEV ', 'INFO', ... 'END '. */
    _mp->t0 = 0x54524f50;
    _mp->t1 = 0x20564544;
    _mp->t2 = 0x4f464e49;
    _mp->t3 = 0x4c424e45;
    _mp->t4 = 0x54415453;
    _mp->t5 = 0x52444152;
    _mp->t6 = 0x54554f54;
    _mp->t7 = 0x43515244;
    _mp->t8 = 0x434e5546;
    _mp->t9 = 0x20444e45;
    mpdrv_swapmode(0);
    regsBind();
}

static const char semFail[] = "***FATAL ERROR:Cannot get semaphore!\n";

Sint32 mpdrv_insertnop(Sint32 n)
{
    Sint32 k;
    Uint32 *w;

    _mp->last += _mp->lastWords;
    w = _mp->last;
    for (k = 0; k < n; k++) {
        *w++ = 7 << 8;
    }
    _mp->lastWords = n;
    _mp->sendSize += n * 4;
    return 0;
}

/* Queue one command: header, reply address, command word, then n data words and next words of ext. Returns its
   sequence number, or -1 if dv already has a command queued. */
Sint32 mpdrv_setcmd(Sint32 dv, Uint8 cmd, const void *data, Sint32 n, const void *ext, Sint32 next)
{
    Sint32 k;
    Sint32 cnt;
    Sint32 len;
    Sint32 port;
    Sint32 prev;
    Uint32 words;
    Uint8 ap;
    Uint8 from;
    Uint32 *w;
    const Sint32 *s;
    const char *b;
    Ctx *m;

    if (_mp->dev[dv].queued) {
        return -1;
    }
    _mp->dev[dv].queued = cmd;
    cnt = n + next;
    words = cnt + (Uint32)3;
    len = words;
    ap = _mp_Per2APTable[dv];
    from = ap & 0xc0;
    port = from >> 6 & 3;
    m = _mp;
    /* Back-to-back commands to one port need NOP padding between them. */
    if (_mp->nopcount > 0 && m->lastWords > 0) {
        prev = (Sint16)(*m->last >> 16) & 3;
        if (port == prev) {
            mpdrv_insertnop(m->nopcount);
        }
    }
    _mp->last += _mp->lastWords;
    w = _mp->last;
    *w++ = (port << 16) | (Uint8)cnt;
    *w++ = (Uint32)mpdrv_v2p(_mp->recvData[_mp->recvSide][dv]);
    s = data;
    if (_mp->swapmode == 1) {
        *w++ = WORD4(cmd, ap, from, cnt);
        for (k = 0; k < n; k++) {
            *w++ = *s++;
        }
    } else {
        *w++ = WORD4(cnt, from, ap, cmd);
        for (k = 0; k < n; k++) {
            *w = BSWAP(*s);
            w++;
            s++;
        }
    }
    if (_mp->swapmode == 1) {
        b = ext;
        for (k = 0; k < next; k++) {
            *w++ = WORD4(b[0], b[1], b[2], b[3]);
            b += 4;
        }
    } else {
        s = ext;
        for (k = 0; k < next; k++) {
            *w++ = *s++;
        }
    }
    _mp->lastWords = len;
    _mp->sendSize += len * 4;
    _mp->dev[dv].qSeq = _mp->nextSeq++;
    /* Sequence numbers stay positive: 0 in sSeq means none, and a negative return is an error. */
    _mp->nextSeq &= 0x7fffffff;
    if (_mp->nextSeq == 0) {
        _mp->nextSeq = 1;
    }
    return _mp->dev[dv].qSeq;
}

/* Like mpdrv_setcmd, but neither checks nor sets queued, assigns no sequence number and always returns 0. */
Sint32 mpdrv_setcmd_force(Sint32 dv, Uint8 cmd, const void *data, Sint32 n, const void *ext, Sint32 next)
{
    Sint32 k;
    Sint32 cnt;
    Sint32 len;
    Sint32 port;
    Sint32 prev;
    Uint32 words;
    Uint8 ap;
    Uint8 from;
    Uint32 *w;
    const Sint32 *s;
    const char *b;

    cnt = n + next;
    words = cnt + (Uint32)3;
    len = words;
    ap = _mp_Per2APTable[dv];
    from = ap & 0xc0;
    port = from >> 6 & 3;
    if (_mp->nopcount > 0 && _mp->lastWords > 0) {
        prev = (Sint16)(*_mp->last >> 16) & 3;
        if (port == prev) {
            mpdrv_insertnop(_mp->nopcount);
        }
    }
    _mp->last += _mp->lastWords;
    w = _mp->last;
    *w++ = (port << 16) | (Uint8)cnt;
    *w++ = (Uint32)mpdrv_v2p(_mp->recvData[_mp->recvSide][dv]);
    s = data;
    if (_mp->swapmode == 1) {
        *w++ = WORD4(cmd, ap, from, cnt);
        for (k = 0; k < n; k++) {
            *w++ = *s++;
        }
    } else {
        *w++ = WORD4(cnt, from, ap, cmd);
        for (k = 0; k < n; k++) {
            *w = BSWAP(*s);
            w++;
            s++;
        }
    }
    if (_mp->swapmode == 1) {
        b = ext;
        for (k = 0; k < next; k++) {
            *w++ = WORD4(b[0], b[1], b[2], b[3]);
            b += 4;
        }
    } else {
        s = ext;
        for (k = 0; k < next; k++) {
            *w++ = *s++;
        }
    }
    _mp->lastWords = len;
    _mp->sendSize += len * 4;
    return 0;
}

/* Append a one-word port pattern (reset, gun on, gun off) to the frame. */
#define PATTERN(pat)                          \
    Uint32 *w;                                \
                                              \
    _mp->last += _mp->lastWords;              \
    w = _mp->last;                            \
    *w = (port << 16) | ((pat) << 8);         \
    _mp->lastWords = 1;                       \
    _mp->sendSize += 4;                       \
    return 0;

Sint32 mpdrv_hreset(Sint32 port)
{
    PATTERN(3)
}

Sint32 mpdrv_sdckbenable(Sint32 port)
{
    PATTERN(2)
}

Sint32 mpdrv_sdckbdisable(Sint32 port)
{
    PATTERN(4)
}

/* lmon is the source address in the root's reply; its low five bits are the expansion-socket mask. The first
   rootplay silent polls in a row change no mask and return 0; each one after that clears lmon and returns -1. */
Sint32 mpdrv_check_port(Sint32 port)
{
    Port *ps = &_mp->port[port];
    Uint32 *rx;
    Uint32 hdr;
    Sint32 rc;
    Uint8 mask;
    Uint8 *b;

    rx = _mp->recvData[1 - _mp->recvSide][_mp_RootDeviceNo[port]];
    hdr = *rx;
    switch (hdr) {
    case NOANS1:
    case NOANS2:
        ps->playcount++;
        if (ps->playcount > _mp->rootplay) {
            mask = 0;
            rc = -1;
        } else {
            return 0;
        }
        break;
    default:
        if (_mp->swapmode == 1) {
            b = (Uint8 *)&hdr + 1;
        } else {
            b = (Uint8 *)&hdr + 2;
        }
        mask = *b;
        ps->playcount = 0;
        rc = 0;
        break;
    }
    ps->lmold = ps->lmon;
    ps->lmon = mask;
    ps->lmcon = (ps->lmold ^ ps->lmon) & ps->lmon;
    ps->lmremv = ~ps->lmon & (ps->lmold ^ ps->lmon);
    return rc;
}

Sint32 mpdrv_make_devicedata(Sint32 dv, Sint32 port)
{
    Port *ps = &_mp->port[port];
    Dev *d = &_mp->dev[dv];
    DevInfo *di = &_mp->info[dv];
    Uint32 *rx = _mp->recvData[1 - _mp->recvSide][dv];
    Uint8 bit;
    Sint32 rc;

    d->old = d->on;
    d->oldCmd = d->cmd;
    if (d->sSeq) {
        d->dSeq = d->sSeq;
        d->sSeq = 0;
    }
    bit = _mp_Per2APTable[dv] & 0x1f;
    if (bit) {
        rc = expUpdate(bit, ps, di, d, rx);
    } else {
        rc = rootUpdate(port, di, d, rx);
    }
    if (d->sent != 0) {
        d->recv = _mp->recvData[1 - _mp->recvSide][dv];
    }
    /* changed latches until the caller acknowledges it. */
    if (d->seen) {
        d->changed = 0;
        d->seen = 0;
    }
    d->changed |= d->connect;
    d->changed |= d->remove;
    return rc;
}

/* After a DREQ only a status reply sets on; otherwise any response does but 0 and 0xff, which mean no reply. */
static Sint32 presence(Dev *d, Uint32 *rx)
{
    if (d->sent == CMD_DREQ) {
        if (d->response == RESP_STATUS) {
            d->on = 1;
        } else {
            d->on = 0;
        }
    } else {
        switch (d->response) {
        case 0xff:
        case 0:
            d->on = 0;
            break;
        default:
            d->on = 1;
            break;
        }
    }
    return 0;
}

/* 0xff means no reply and sets err to -1. For other codes from RESP_ERROR_MIN up, err is the word after the header. */
static Sint32 header(Dev *d, Uint32 *rx)
{
    Uint32 hdr = *rx++;
    Uint8 *b;

    if (_mp->swapmode == 1) {
        b = (Uint8 *)&hdr;
        d->words = *b++;
        d->src = *b++;
        d->dst = *b++;
        d->response = *b;
    } else {
        b = (Uint8 *)&hdr;
        d->response = *b++;
        d->dst = *b++;
        d->src = *b++;
        d->words = *b;
    }
    if (d->response == 0xff) {
        d->err = -1;
    } else if (d->response < RESP_ERROR_MIN) {
        d->err = 0;
    } else {
        d->err = *rx;
    }
    return 0;
}

static Sint32 rootUpdate(Sint32 port, DevInfo *di, Dev *d, Uint32 *rx)
{
    header(d, rx);
    presence(d, rx);
    d->connect = (d->old ^ d->on) & d->on;
    d->remove = ~d->on & (d->old ^ d->on);
    if (_mp->swapmode == 1) {
        if (d->response != 0xff && d->response != 0) {
            mpdrv_swaplong(rx, (Uint8)*rx + 1);
        }
    }
    if (d->on) {
        d->cmd = 9;
    } else {
        d->cmd = 1;
    }
    if (d->remove) {
    }
    if (d->connect) {
        di->is_root = 1;
        infoRead(di, d, rx);
    }
    if (d->remove) {
        infoClear(di);
    }
    return 0;
}

/* Update an expansion device's state from the root's socket bits and the reply to its last command. */
static Sint32 expUpdate(Uint8 bit, Port *ps, DevInfo *di, Dev *d, Uint32 *rx)
{
    header(d, rx);
    d->connect = 0;
    d->remove = 0;
    if (ps->lmcon & bit) {
        d->cmd = 1;
        d->on = 0;
        d->retry++;
    }
    if (ps->lmremv & bit) {
        d->cmd = 4;
        d->on = 0;
        d->remove = 1;
        d->retry = 0;
    } else {
    }
    if (ps->lmon & bit) {
        if (d->sent == 0) {
            if (d->on) {
                d->cmd = 0;
            }
        } else if (d->sent == CMD_DREQ) {
            if (d->response == RESP_STATUS) {
                d->connect = 1;
                d->on = 1;
                d->cmd = 0;
            } else {
                d->retry++;
                if (d->retry > _mp->dreqcount) {
                    d->on = 0;
                    d->cmd = 0xff;
                    d->retry = 0;
                } else {
                    d->cmd = 1;
                }
            }
        } else if (d->sent == 4) {
            d->remove = 1;
            d->on = 0;
            d->cmd = 0xff;
            d->retry = 0;
        } else if (d->sent) {
            d->cmd = 0;
        }
    } else {
        d->cmd = 0xff;
        d->on = 0;
    }
    if (d->on && d->sent) {
        if (_mp->swapmode == 1) {
            if (*rx != NOANS1 && *rx != NOANS2) {
                mpdrv_swaplong(rx, (Uint8)*rx + 1);
            }
        }
    }
    if (d->connect) {
        di->is_root = 0;
        infoRead(di, d, rx);
    }
    if (d->remove) {
        di->is_root = 0;
        infoClear(di);
    }
    return 0;
}

/* Copy the device description after the header; in swap mode the name copy starts one byte early. */
static Sint32 infoRead(DevInfo *di, Dev *d, Uint32 *rx)
{
    Uint8 *s;
    char nul = 0;
    Uint8 *t;

    rx++;
    s = (Uint8 *)rx;
    di->function = WORD4(s[0], s[1], s[2], s[3]);
    s += 4;
    for (t = di->fd[0]; t < &di->fd[0][4]; t++) {
        *t = *s++;
    }
    for (t = di->fd[1]; t < &di->fd[1][4]; t++) {
        *t = *s++;
    }
    for (t = di->fd[2]; t < &di->fd[2][4]; t++) {
        *t = *s++;
    }
    di->area_code = *s++;
    if (di->is_root) {
        di->connector_dir[0] = *s & 3;
        di->connector_dir[1] = *s >> 2 & 3;
    } else {
        di->connector_dir[0] = dirOfBit[*s & 15];
        ((char *)di->connector_dir)[1] = nul;
    }
    if (_mp->swapmode == 1) {
        for (t = (Uint8 *)di->product_name; t < (Uint8 *)&di->product_name[31]; t++) {
            *t = *s++;
        }
    } else {
        s++;
        for (t = (Uint8 *)di->product_name; t < (Uint8 *)&di->product_name[30]; t++) {
            *t = *s++;
        }
        di->product_name[30] = nul;
    }
    di->product_name[31] = nul;
    for (t = (Uint8 *)di->license; t < (Uint8 *)&di->license[60]; t++) {
        *t = *s++;
    }
    di->license[60] = nul;
    di->stdby_pow = s[0] | s[1] << 8;
    di->max_pow = s[2] | s[3] << 8;
    return 0;
}

/* Empty record: all zero, name "(none)" padded with spaces. */
static Sint32 infoClear(DevInfo *di)
{
    Sint32 k;

    wfill(di, 0, sizeof(*di) / 4);
    di->product_name[0] = '(';
    di->product_name[1] = 'n';
    di->product_name[2] = 'o';
    di->product_name[3] = 'n';
    di->product_name[4] = 'e';
    di->product_name[5] = ')';
    for (k = 6; k < 31; k++) {
        di->product_name[k] = ' ';
    }
    di->product_name[31] = 0;
    return 0;
}

Sint32 mpdrv_set_getcond(Sint32 dv, Sint32 func)
{
    LOCKED(mpdrv_set_getcond_ns(dv, func))
}

Sint32 mpdrv_set_getcond_ns(Sint32 dv, Sint32 func)
{
    Sint32 fw = func;

    return mpdrv_setcmd(dv, 9, &fw, 1, NULL, 0);
}

Sint32 mpdrv_set_dreq(Sint32 dv)
{
    LOCKED(mpdrv_set_dreq_ns(dv))
}

Sint32 mpdrv_set_dreq_ns(Sint32 dv)
{
    return mpdrv_setcmd(dv, CMD_DREQ, NULL, 0, NULL, 0);
}

Sint32 mpdrv_set_dkill(Sint32 dv)
{
    LOCKED(mpdrv_set_dkill_ns(dv))
}

Sint32 mpdrv_set_dkill_ns(Sint32 dv)
{
    return mpdrv_setcmd(dv, 4, NULL, 0, NULL, 0);
}

Sint32 mpdrv_set_dreset(Sint32 dv)
{
    LOCKED(mpdrv_set_dreset_ns(dv))
}

Sint32 mpdrv_set_dreset_ns(Sint32 dv)
{
    return mpdrv_setcmd(dv, 3, NULL, 0, NULL, 0);
}

Sint32 mpdrv_set_allstatreq(Sint32 dv)
{
    LOCKED(mpdrv_set_allstatreq_ns(dv))
}

Sint32 mpdrv_set_allstatreq_ns(Sint32 dv)
{
    return mpdrv_setcmd(dv, 2, NULL, 0, NULL, 0);
}

Sint32 mpdrv_set_getminfo(Sint32 dv, Sint32 func, Sint32 pt)
{
    LOCKED(mpdrv_set_getminfo_ns(dv, func, pt))
}

/* arg[1] here and in the block commands below: partition in bits 24-31, phase in 16-23, block number in 0-15. */
Sint32 mpdrv_set_getminfo_ns(Sint32 dv, Sint32 func, Sint32 pt)
{
    Sint32 arg[2];

    arg[0] = func;
    arg[1] = pt << 24;
    return mpdrv_setcmd(dv, 10, arg, 2, NULL, 0);
}

Sint32 mpdrv_set_bread(Sint32 dv, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk)
{
    LOCKED(mpdrv_set_bread_ns(dv, func, pt, phase, blk))
}

Sint32 mpdrv_set_bread_ns(Sint32 dv, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk)
{
    Sint32 arg[2];

    arg[0] = func;
    arg[1] = pt << 24 | phase << 16 | blk;
    return mpdrv_setcmd(dv, 11, arg, 2, NULL, 0);
}

Sint32 mpdrv_set_bwrite(Sint32 dv, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk, const void *src,
                        Sint32 n)
{
    LOCKED(mpdrv_set_bwrite_ns(dv, func, pt, phase, blk, src, n))
}

Sint32 mpdrv_set_bwrite_ns(Sint32 dv, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk, const void *src,
                           Sint32 n)
{
    Sint32 arg[2];

    arg[0] = func;
    arg[1] = pt << 24 | phase << 16 | blk;
    return mpdrv_setcmd(dv, 12, arg, 2, src, n);
}

Sint32 mpdrv_set_getlerr(Sint32 dv, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk)
{
    LOCKED(mpdrv_set_getlerr_ns(dv, func, pt, phase, blk))
}

Sint32 mpdrv_set_getlerr_ns(Sint32 dv, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk)
{
    Sint32 arg[2];

    arg[0] = func;
    arg[1] = pt << 24 | phase << 16 | blk;
    return mpdrv_setcmd(dv, 13, arg, 2, NULL, 0);
}

Sint32 mpdrv_set_transagain(Sint32 dv)
{
    LOCKED(mpdrv_set_transagain_ns(dv))
}

Sint32 mpdrv_set_transagain_ns(Sint32 dv)
{
    return mpdrv_setcmd(dv, 0xfc, NULL, 0, NULL, 0);
}

Sint32 mpdrv_set_arctrl(Sint32 dv, const void *buf)
{
    LOCKED(mpdrv_set_arctrl_ns(dv, buf))
}

Sint32 mpdrv_set_arctrl_ns(Sint32 dv, const void *buf)
{
    Sint32 fw = 0x20;

    return mpdrv_setcmd(dv, 16, &fw, 1, buf, 1);
}

Sint32 mpdrv_set_ft4ctrl(Sint32 dv, const void *buf)
{
    LOCKED(mpdrv_set_ft4ctrl_ns(dv, buf))
}

Sint32 mpdrv_set_ft4ctrl_ns(Sint32 dv, const void *buf)
{
    Sint32 fw = 0x10;

    return mpdrv_setcmd(dv, 15, &fw, 1, buf, 1);
}

Sint32 mpdrv_set_setcond(Sint32 dv, Sint32 func, const void *buf, Sint32 n)
{
    LOCKED(mpdrv_set_setcond_ns(dv, func, buf, n))
}

Sint32 mpdrv_set_setcond_ns(Sint32 dv, Sint32 func, const void *buf, Sint32 n)
{
    Sint32 fw = func;

    return mpdrv_setcmd(dv, 14, &fw, 1, buf, n);
}

Sint32 mpdrv_set_hreset(Sint32 port)
{
    return mpdrv_set_hreset_ns(port);
}

Sint32 mpdrv_set_hreset_ns(Sint32 port)
{
    return mpdrv_hreset(port);
}

Sint32 mpdrv_set_end(void)
{
    LOCKED(mpdrv_set_end_ns())
}

#define FRAME_END 0x80000000

/* Flag the last queued command as the frame's end. */
Sint32 mpdrv_set_end_ns(void)
{
    Uint32 *w = _mp->last;

    *w |= FRAME_END;
    return 0;
}

static Sint32 wfill(void *at, Sint32 v, Sint32 n)
{
    Sint32 k;
    Sint32 *p;

    for (k = 0, p = at; k < n; k++) {
        *p++ = v;
    }
    return n;
}

/* The low 28 bits of a main RAM address are its physical address. */
void *mpdrv_v2p(void *va)
{
    return (void *)((Uint32)va & 0x0fffffff);
}

void *mpdrv_p2v(void *pa)
{
    return pa;
}

static void regsBind(void)
{
    _mp->reg = (volatile Sint32 *)0xa05f6c00;
}
