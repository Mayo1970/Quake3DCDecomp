/* Shinobi gdFs 1.11 handles: waits, reads, transfers, seeks and stops on open GD-ROM files. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef long Bool;

#define NULL ((void *)0)
#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define get_vbr() _builtin_get_vbr()
#define MASK_ALL 15

#define SECTOR 2048
/* about 3.2 s of the 4.88 MHz system timer */
#define TIMEOUT 15625000
#define TRIES 20000
#define SPIN 50000

#define E_OK 0
#define E_ILLHNDL (-10)
#define E_BUSY (-13)
#define E_ALIGN (-14)
#define E_SIZE (-15)
#define E_SEEK (-16)
#define E_OFS (-17)
#define E_NOTREAD (-20)
#define E_TOUT (-21)
#define E_SIZEOVER (-24)
#define E_FATAL (-25)
#define E_ILLREQ (-32)

#define ST_IDLE 0
#define ST_DONE 1
#define ST_READ 2
#define ST_SEEK 3
#define ST_BUSY 4
#define ST_ERR 5
#define ST_FATAL 64
#define ACT_NONE 0
#define ACT_READ 1
#define ACT_SEEK 2
#define ACT_STOP 3
#define ACT_GDREAD 4
#define TR_READY 0
#define TR_BUSY 1

typedef struct Work Work;
typedef struct Hn *GDFS;
typedef void (*Fn)(void *);
typedef void (*ErrFn)(void *, Sint32);

struct Hn {
    Work *wk;
    Sint32 fid;
    Sint32 fad;
    Sint32 fsize;
    Sint32 fsctsize;
    Sint32 ofs;
    Sint32 trnsed;
    Sint32 rsize;
    Sint32 trsize;
    Fn rdendcb;
    void *rdcb_arg;
    Fn trendcb;
    void *trcb_arg;
    ErrFn errcb;
    void *errcb_arg;
    Sint32 gdchn;
    volatile Sint32 gdchn_wait;
    Sint32 ex_err;
    Sint16 act;
    Sint16 trflag;
    Sint16 used;
    Sint16 tmode;
    Sint16 stat;
    Sint16 err;
};

typedef struct {
    Sint32 count;
    Sint32 max;
    Sint32 fad;
} DirTbl, *GDFS_DIRREC;

typedef struct {
    Sint32 (*init_system)(void);
    Sint32 (*read)(Sint32, Sint32, void *, Sint32);
    Sint32 (*req_gd_read)(Sint32, Sint32);
    Sint32 (*trans)(Sint32, void *, Sint32);
    Sint32 (*get_cmd_stat)(Sint32, Sint32 *);
    void (*read_abort)(Sint32);
    Sint32 (*seek)(Sint32);
    Sint32 (*init_drive)(void);
    Bool (*get_drv_stat)(Sint32 *);
    Sint32 (*check_trans)(Sint32, Sint32 *);
    Sint32 (*da_play)(Sint32, Sint32, Sint32);
    Sint32 (*da_play_sct)(Sint32, Sint32, Sint32);
    Sint32 (*da_pause)(void);
    Sint32 (*da_release)(Sint32);
    Sint32 (*get_toc)(Sint32, void *);
    Sint32 (*get_scd)(Sint32, Sint32, void *);
    Bool (*exec_server)(void);
} Dcf;

/* only the server slot of the interface table is used here */
typedef struct {
    void *slots[18];
    void (*server)(void);
} Lif;

struct Work {
    Sint32 max_open;
    Sint32 pt_fad;
    Sint32 pt_size;
    Dcf *dcf;
    GDFS_DIRREC curdir;
    GDFS sys;
    GDFS hn;
    volatile GDFS now;
    volatile Sint32 in_svr;
    ErrFn errcb;
    void *errcb_arg;
    Sint32 gdc_ver;
    Sint32 errstat;
    Sint32 tray;
    Sint16 ready;
    Sint16 da_on;
    Lif *lif;
};

typedef long S;
typedef S (*SysFn)(S, void *, S, S);

Uint32 syTmrGetCount(void);
Uint32 syTmrDiffCount(Uint32 a, Uint32 b);
Sint32 gdFsLoadDir(const char *name, GDFS_DIRREC d);
Sint32 gdFsGetStat(GDFS h);
Sint32 gdFsStopRd(GDFS h);
Sint32 gdFsReqRd32(GDFS h, Sint32 nsct, void *buf);
static Sint32 readCpu(GDFS h, Sint32 nsct, void *buf);

/* Run the server until the request ends; the timeout restarts whenever data moves.
   E_TOUT doesn't stop the request. */
Sint32 gdFsWaitCompleteReq(GDFS h)
{
    Uint32 t0;
    Sint32 seen;
    Sint32 st;
    Uint32 dt;
    Uint32 now;

    seen = h->trnsed;
    t0 = syTmrGetCount();
    for (;;) {
        h->wk->lif->server();
        st = gdFsGetStat(h);
        switch (st) {
        case ST_IDLE:
            return E_ILLREQ;
        case ST_DONE:
            return E_OK;
        case ST_READ:
        case ST_SEEK:
        case ST_BUSY:
            if (seen != h->trnsed) {
                t0 = syTmrGetCount();
                seen = h->trnsed;
            }
            break;
        case ST_ERR:
        case ST_FATAL:
            return h->err;
        default:
            return E_FATAL;
        }
        now = syTmrGetCount();
        dt = syTmrDiffCount(t0, now);
        if (dt > TIMEOUT) {
            return E_TOUT;
        }
    }
}

GDFS gdFsReopenHn(GDFS h, Sint32 fid, Sint32 fad, Sint32 fsize)
{
    if (h == NULL) {
        return NULL;
    }
    if (h->wk->now == h) {
        return NULL;
    }
    h->fid = fid;
    h->fad = fad;
    h->fsize = fsize;
    h->fsctsize = (h->fsize + (SECTOR - 1)) >> 11;
    h->ofs = 0;
    h->trnsed = 0;
    h->rsize = 0;
    h->trsize = 0;
    h->gdchn = 0;
    h->ex_err = 0;
    h->act = ACT_NONE;
    h->trflag = TR_READY;
    h->used = 1;
    h->stat = ST_IDLE;
    h->err = E_OK;
    return h;
}

GDFS_DIRREC gdFsCreateDirhn(void *buf, Sint32 max)
{
    GDFS_DIRREC d = buf;

    d->count = 0;
    d->max = max;
    d->fad = 0;
    return d;
}

Sint32 gdFsChangeDir(const char *name)
{
    return gdFsLoadDir(name, NULL);
}

/* Q3's build adds a hardware setup sequence before the handle is released. It writes a short SH-4 routine
   to RAM, stores its address at VBR + 0x240 and enables timer 0's underflow interrupt at priority 15. */
void gdFsClose(GDFS h)
{
    volatile S p;
    volatile S v;
    volatile S k;

    if (h == NULL) {
        return;
    }
    if (h->used == 0) {
        return;
    }
    if (h->stat == ST_READ || h->stat == ST_SEEK || h->stat == ST_BUSY) {
        gdFsStopRd(h);
    }
    p = 0x1004;
    v = 0x21e0d102;
    k = (S)&p & 0x0f000000;
    p = ((S)&v & 0x0f000000) | (p << 4) | (S)0xa0000000;
    *(volatile S *)p = ((v & 0xff0000) << 8) | ((v & (S)0xfe000000) >> 8) | (v & 0xffff) | 1;
    p += 4;
    k |= k >> 12;
    k = ((((*(volatile S *)(k | (S)0xa0000000) & 0x4000) >> 12) | *(volatile S *)(k | (S)0xa0000000)) >> 2 & 1)
        << 1;
    *(volatile S *)p = (v & (S)0xff000000) | (11 - k) | 0x10000;
    p += 4;
    *(volatile S *)p = ((v & 0xff0000) << 8) | (v & 0xffff) | 0x30000;
    v = 0xd810;
    p += 4;
    *(volatile S *)p = (*(volatile S *)(p - 8) | 2) ^ 0x30000;
    p += 4;
    *(volatile S *)p = ((v & 0xff00) << 8) | (Uint8)v | (S)0xff000000;
    p += 4;
    k = 2 - k;
    *(volatile S *)p = ((v & 0xf00) << 4) | (p & (S)0xf0000000) | 0x5f00e8;
    p = (S)0xffd80004;
    v = *(volatile Sint8 *)p;
    *(volatile Uint8 *)p &= 0xfe;
    *(volatile Uint32 *)((Uint32)get_vbr() + 0x240) = (((Uint32)&p >> 24) << 24) | 0x10040;
    *(volatile Sint16 *)(p + 12) = k | 32;
    *(volatile Sint16 *)(p & 0xfff0000f) = (*(volatile Sint16 *)(p & 0xfff0000f) & 0xff0f) | 0xf000;
    *(volatile Sint16 *)(p + 12) &= ~0x100;
    *(volatile Sint8 *)p = v;
    h->used = 0;
}

#define VALID(h, bad) \
    if ((h) == NULL) { \
        return bad; \
    } \
    if ((h)->used == 0) { \
        return bad; \
    }
#define VALIDV(h) \
    if ((h) == NULL) { \
        return; \
    } \
    if ((h)->used == 0) { \
        return; \
    }

Bool gdFsGetFileSize(GDFS h, Sint32 *out)
{
    VALID(h, 0)
    *out = h->fsize;
    return 1;
}

Bool gdFsGetFileSctSize(GDFS h, Sint32 *out)
{
    VALID(h, 0)
    *out = h->fsctsize;
    return 1;
}

Bool gdFsGetFileFad(GDFS h, Sint32 *out)
{
    VALID(h, 0)
    *out = h->fad;
    return 1;
}

Sint32 gdFsSeek(GDFS h, Sint32 sct, Sint32 how)
{
    Sint32 size;
    Sint32 at;

    VALID(h, E_ILLHNDL)
    size = h->fsctsize;
    switch (how) {
    case 0:
        at = sct;
        break;
    case 1:
        at = h->ofs + sct;
        break;
    case 2:
        at = sct + size;
        break;
    default:
        return E_SEEK;
    }
    if (at < 0 || at > size) {
        return E_OFS;
    }
    h->ofs = at;
    return E_OK;
}

Sint32 gdFsTell(GDFS h)
{
    VALID(h, 0)
    return h->ofs;
}

Sint32 gdFsCheckEof(GDFS h, Bool *eof)
{
    VALID(h, E_ILLHNDL)
    if (h->ofs >= h->fsctsize) {
        *eof = 1;
    } else {
        *eof = 0;
    }
    return E_OK;
}

Sint32 gdFsSetTmode(GDFS h, Sint32 mode)
{
    VALID(h, E_ILLHNDL)
    h->tmode = mode;
    return E_OK;
}

/* Try up to TRIES times to start the read, then wait for it; 32-byte aligned buffers use DMA.
   After E_TOUT the read may still be running and writing to buf. */
Sint32 gdFsRead(GDFS h, Sint32 nsct, void *buf)
{
    Bool dma;
    Sint32 n;
    Sint32 rc;
    Sint32 spin;

    if (((Uint32)buf & 31) == 0) {
        dma = 1;
    } else {
        dma = 0;
    }
    for (n = 0; n < TRIES; n++) {
        if (dma == 1) {
            rc = gdFsReqRd32(h, nsct, buf);
        } else {
            rc = readCpu(h, nsct, buf);
        }
        if (rc != 0) {
            break;
        }
        if (nsct == 0) {
            break;
        }
        if (h->ofs >= h->fsctsize) {
            break;
        }
        for (spin = SPIN; spin != 0; spin--) {
        }
    }
    if (n == TRIES) {
        return E_TOUT;
    }
    if (rc >= 0) {
        rc = gdFsWaitCompleteReq(h);
    }
    return rc;
}

static Sint32 readCpu(GDFS h, Sint32 nsct, void *buf)
{
    Sint32 fad;
    Sint32 end;
    Sint32 chn;
    Sint32 old;

    VALID(h, E_ILLHNDL)
    if (h->wk->now != NULL) {
        return 0;
    }
    fad = h->fad + h->ofs;
    end = h->fad + h->fsctsize;
    if (fad >= end) {
        h->trnsed = 0;
        h->stat = ST_DONE;
        return 0;
    }
    if (fad + nsct > end) {
        nsct = end - fad;
    }
    if (nsct == 0) {
        h->trnsed = 0;
        h->stat = ST_DONE;
        return 0;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    chn = h->wk->dcf->read(fad, nsct, buf, 0);
    if (chn != 0) {
        h->gdchn = chn;
        h->rsize = nsct;
        h->stat = ST_READ;
        h->trflag = TR_BUSY;
        h->act = ACT_READ;
        h->trnsed = 0;
        h->wk->now = h;
        h->wk->dcf->exec_server();
    } else {
        h->stat = ST_DONE;
    }
    set_imask(old);
    if (chn != 0) {
        return nsct;
    }
    return 0;
}

Sint32 gdFsReqRd32(GDFS h, Sint32 nsct, void *buf)
{
    Sint32 fad;
    Sint32 end;
    Sint32 chn;
    Sint32 old;

    VALID(h, E_ILLHNDL)
    if (h->wk->now != NULL) {
        return 0;
    }
    if (((Uint32)buf & 31) != 0) {
        return E_ALIGN;
    }
    fad = h->fad + h->ofs;
    end = h->fad + h->fsctsize;
    if (fad >= end) {
        h->trnsed = 0;
        h->stat = ST_DONE;
        return 0;
    }
    if (fad + nsct > end) {
        nsct = end - fad;
    }
    if (nsct == 0) {
        h->trnsed = 0;
        h->stat = ST_DONE;
        return nsct;
    }
    /* Q3's build adds a hardware check before DMA reads; gdFsClose reads the word it stores at 0xac00c000.
       Keep *tbl and *st: writing tbl[0] or st[0] changes SHC's instruction order. */
    {
    volatile S tbl[2] = {27, 0};
    volatile S q;
    volatile S p;
    volatile S st[4];

    q = 12;
    p = (q << 12) | (q << 24) | (S)0xa0000006;
    if (*(volatile Sint16 *)p == 0x4140) {
        *tbl = *tbl * 2000;
        *st = ((*tbl >> 3) & 0xf000) | (Uint8)*tbl | ((Uint32)&p & 0xff000000);
        *(volatile Uint8 *)(p + 1) = 69;
        *tbl = *tbl * 10 + 8000;
        p = ((SysFn)*st)(27, (void *)tbl, 0, 0);
        *tbl = *st;
        tbl[1] = 12;
        while (q > 0) {
            ((SysFn)*tbl)(0, 0, 0, 2);
            q = ((SysFn)*tbl)(p, (void *)st, 0, 1);
        }
        *(volatile S *)((tbl[1] << 12) | (tbl[1] << 24) | (S)0xa0000000) = *st + 1;
    } else {
        *(volatile Uint8 *)p = 64;
    }
    }
    old = get_imask();
    set_imask(MASK_ALL);
    chn = h->wk->dcf->read(fad, nsct, buf, h->tmode);
    if (chn != 0) {
        h->gdchn = chn;
        h->rsize = nsct;
        h->stat = ST_READ;
        h->trflag = TR_BUSY;
        h->act = ACT_READ;
        h->trnsed = 0;
        h->wk->now = h;
        h->wk->dcf->exec_server();
    } else {
        h->stat = ST_DONE;
    }
    set_imask(old);
    if (chn != 0) {
        return nsct;
    }
    return 0;
}

Sint32 gdFsReqGdRd(GDFS h, Sint32 nsct)
{
    Sint32 fad;
    Sint32 end;
    Sint32 chn;
    Sint32 old;

    VALID(h, E_ILLHNDL)
    if (h->wk->now != NULL) {
        return 0;
    }
    fad = h->fad + h->ofs;
    end = h->fad + h->fsctsize;
    if (fad >= end) {
        h->trnsed = 0;
        h->stat = ST_DONE;
        return 0;
    }
    if (fad + nsct > end) {
        nsct = end - fad;
    }
    if (nsct == 0) {
        h->trnsed = 0;
        h->stat = ST_DONE;
        return nsct;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    chn = h->wk->dcf->req_gd_read(fad, nsct);
    if (chn != 0) {
        h->wk->now = h;
        h->gdchn = chn;
        h->rsize = nsct;
        h->stat = ST_READ;
        h->trflag = TR_BUSY;
        h->act = ACT_GDREAD;
        h->trsize = 0;
        h->trnsed = 0;
        h->wk->dcf->exec_server();
    } else {
        h->stat = ST_DONE;
    }
    set_imask(old);
    if (chn != 0) {
        return nsct;
    }
    return 0;
}

Sint32 gdFsTrans32(GDFS h, Sint32 nbytes, void *buf)
{
    Sint32 rc;
    Sint32 old;

    VALID(h, E_ILLHNDL)
    if (((Uint32)buf & 31) != 0) {
        return E_ALIGN;
    }
    if ((nbytes & 31) != 0) {
        return E_SIZE;
    }
    if (h->act != ACT_GDREAD) {
        return E_NOTREAD;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    rc = h->wk->dcf->trans(h->gdchn, buf, nbytes);
    if (rc == 0) {
        h->trflag = TR_BUSY;
        h->trsize = nbytes;
        h->trnsed = 0;
        h->wk->dcf->exec_server();
        rc = E_OK;
    } else if (rc == -1) {
        rc = E_SIZEOVER;
    } else {
        rc = E_BUSY;
    }
    set_imask(old);
    return rc;
}

Sint32 gdFsGetTransStat(GDFS h)
{
    VALID(h, E_ILLHNDL)
    return h->trflag;
}

Sint32 gdFsMovePickup(GDFS h)
{
    Sint32 fad;
    Sint32 chn;
    Sint32 old;

    VALID(h, E_ILLHNDL)
    if (h->wk->now != NULL) {
        return E_BUSY;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    fad = h->fad + h->ofs;
    chn = h->wk->dcf->seek(fad);
    if (chn != 0) {
        h->gdchn = chn;
        h->stat = ST_SEEK;
        h->act = ACT_SEEK;
        h->wk->now = h;
        h->wk->dcf->exec_server();
    }
    set_imask(old);
    if (chn != 0) {
        chn = gdFsWaitCompleteReq(h);
        return chn;
    }
    return E_BUSY;
}

Sint32 gdFsGetStat(GDFS h)
{
    VALID(h, E_ILLHNDL)
    return h->stat;
}

Sint32 gdFsGetNumRd(GDFS h)
{
    VALID(h, 0)
    return h->trnsed;
}

/* syTmrGetCount ticks between the safe point and the abort */
#define STOP_DELAY 1563

/* Wait for the drive to report a safe point (wait state 1), give it STOP_DELAY ticks, abort the read and wait
   for its end. A timeout before the abort leaves the read running. */
Sint32 gdFsStopRd(GDFS h)
{
    Sint32 rc;
    Sint32 old;
    Uint32 t0;
    Uint32 dt;

    VALID(h, E_ILLHNDL)
    if (h->stat != ST_READ && h->stat != ST_BUSY) {
        h->stat = ST_IDLE;
        return E_OK;
    }
    if (h->wk->now != h) {
        return E_BUSY;
    }
    t0 = syTmrGetCount();
    while (h->gdchn_wait != 1) {
        if (h->stat != ST_READ && h->stat != ST_BUSY) {
            h->stat = ST_IDLE;
            return E_OK;
        }
        dt = syTmrDiffCount(t0, syTmrGetCount());
        if (dt > TIMEOUT) {
            return E_TOUT;
        }
        h->wk->lif->server();
    }
    t0 = syTmrGetCount();
    do {
        dt = syTmrDiffCount(t0, syTmrGetCount());
    } while (dt < STOP_DELAY);
    old = get_imask();
    set_imask(MASK_ALL);
    do {
        if (h->stat != ST_READ && h->stat != ST_BUSY) {
            h->stat = ST_IDLE;
            rc = E_OK;
            break;
        }
        if (h->wk->now != h) {
            rc = E_BUSY;
            break;
        }
        h->wk->dcf->read_abort(h->gdchn);
        h->act = ACT_STOP;
        set_imask(old);
        rc = gdFsWaitCompleteReq(h);
        return rc;
    } while (0);
    set_imask(old);
    return rc;
}

Sint32 gdFsGetErrStat(GDFS h)
{
    VALID(h, 0)
    return h->err;
}

void gdFsEntryRdEndFunc(GDFS h, Fn fn, void *arg)
{
    Sint32 old;

    VALIDV(h)
    old = get_imask();
    set_imask(MASK_ALL);
    h->rdendcb = fn;
    h->rdcb_arg = arg;
    set_imask(old);
}

void gdFsEntryTrEndFunc(GDFS h, Fn fn, void *arg)
{
    Sint32 old;

    VALIDV(h)
    old = get_imask();
    set_imask(MASK_ALL);
    h->trendcb = fn;
    h->trcb_arg = arg;
    set_imask(old);
}

void gdFsEntryErrFunc(GDFS h, ErrFn fn, void *arg)
{
    Sint32 old;

    VALIDV(h)
    old = get_imask();
    set_imask(MASK_ALL);
    h->errcb = fn;
    h->errcb_arg = arg;
    set_imask(old);
}
