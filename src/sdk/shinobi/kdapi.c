/* Shinobi kd 1.48: Kaede peripheral API over the Maple driver, frame send/receive and light gun. */
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;

#define NULL ((void *)0)
#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define tas(p) _builtin_tas(p)
#define MASK_ALL 15

/* Holly interrupt status, error status and level-4 mask */
#define ISTNRM (*(volatile Uint32 *)0xa05f6900)
#define ISTERR (*(volatile Uint32 *)0xa05f6908)
#define IML4NRM (*(volatile Uint32 *)0xa05f6920)
#define BIT_DMAEND 0x1000
#define BIT_VOVER 0x2000
#define ERR_ALL 0xf00
#define ERR_PORT(n) (0x800 >> (n))
#define BORDER (*(volatile Uint32 *)0xa05f8040)
#define GUNPOS (*(volatile Uint32 *)0xa05f80c4)
#define VBLANK_LINE (*(volatile Uint32 *)0xa05f80dc)
#define VCTRL (*(volatile Uint32 *)0xa05f80e8)
#define SCANLINE (*(volatile Uint32 *)0xa05f810c)
#define LINE_MASK 0x3ff

#define DEVICES 24
#define PORTS 4
#define SLOTS 2
#define HANDLERS 32
#define FUNC_CONTROLLER 0x001
#define FUNC_STORAGE 0x002
#define FUNC_LCD 0x004
#define FUNC_TIMER 0x008
#define FUNC_SOUNDINPUT 0x010
#define FUNC_ARGUN 0x020
#define FUNC_LIGHTGUN 0x080
#define FUNC_VIBRATION 0x100
#define RES_DATA 0x08
#define SEM_BUSY (-2)
#define CMD_GETCOND 9

typedef struct {
    Uint8 lmon, lmold, lmcon, lmremv;
    Uint32 playcount;
} KDS_PORT;

typedef struct {
    Uint8 on, old, connect, remove;
    Uint8 response, dst_ap, src_ap, datasize;
    void *recvdata;
    Sint32 errcode;
    Uint32 reserved[2];
} KDS_DEVICE;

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
} KDS_DEVICEINFO;

typedef struct { Uint32 button; } KDS_CONTROLLERINFO;
typedef struct { Uint16 partition, blocksize, writecount; Uint8 direction, normally; } KDS_LCDINFO;
typedef struct { Uint16 partition, blocksize, writecount, readcount, removal, reserved; } KDS_STORAGEINFO;
typedef struct { Uint8 write_timer, read_timer, button, alarm; } KDS_TIMERINFO;
typedef struct { Uint32 function; } KDS_SIPINFO;
typedef struct { Uint32 button; } KDS_GUNINFO;
typedef struct { Uint32 vn, se; } KDS_VIBRATIONINFO;

typedef struct {
    Uint32 send_count;
    Uint32 recv_count;
    Uint32 vbin_count;
    Uint32 dmaend_count;
    Uint32 cannot_send_count;
    Uint32 blocked_count;
    Uint32 total_vover_count;
    Uint32 error_count[4];
    Uint16 send_line[2];
    Uint16 recv_line[2];
    Uint16 vover_count[2];
} KDS_SYSTEMINFO;

typedef void (*KD_CALLBACK)(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *i);

/* Driver-side device record; kd copies the public part into kdgDevice. */
typedef struct {
    Uint8 on, old, connect, remove;
    Uint8 cmd[4];
    Uint8 response, dst_ap, src_ap, datasize;
    Uint8 flags[4];
    void *recvdata;
    Sint32 errcode;
    Sint32 seq[3];
    Uint32 retry;
    Uint8 pad[4];
} MpDev;

/* Layout of the Maple driver's context (_mp); only some fields are used here. */
typedef struct {
    Uint32 t0;
    KDS_PORT port[PORTS];
    Uint32 t1;
    MpDev dev[DEVICES];
    Uint32 t2;
    KDS_DEVICEINFO info[DEVICES];
    Uint32 t3;
    char enable[DEVICES];
    Uint32 t4;
    Sint32 gunmode;
    Sint32 gunmode_now;
    Uint8 pad0[8];
    Sint32 autoflash;
    Sint32 received;
    Uint32 sendbuf, recvbuf;
    Uint32 *last;
    Uint8 pad1[8];
    Sint32 last_words, send_size, next_seq;
    Uint32 t5;
    Uint32 *recv_data[2][DEVICES];
    Uint8 *frame[2];
    void *last_send;
    Sint32 recv_side, send_side;
    Uint32 t6;
    Sint32 timeout, swapmode, debugmode, nopcount, speed;
    Uint32 t7;
    Uint32 dreqcount, rootplay;
    Sint32 optimize, nops;
    Sint32 pending;
    Uint32 pad2;
    Uint32 t8;
    volatile Sint32 *reg;
    Uint32 t9;
} MpCtx;

typedef Sint32 SYCHAIN;
typedef void (*ErrFn)(Sint32 where, Sint32 code, Sint32 vbin, Sint32 detail);

extern char *_mp_SemaphoreAddress;
extern MpCtx *_mp;

SYCHAIN syChainAddHandler(Sint32 ev, void (*fn)(void *), Uint32 prio, void *arg);
void syChainDeleteHandler(SYCHAIN id);
void *memset(void *p, int c, unsigned long n);
Sint32 mpdrv_init(void *s, Sint32 ss, void *r, Sint32 rs);
Sint32 mpdrv_init_ex(Sint32 *map, void **r, void *s, Sint32 n);
Sint32 mpdrv_exit(void);
Sint32 mpdrv_frame_send(void);
Sint32 mpdrv_frame_recv_pre(void);
Sint32 mpdrv_frame_recv_main(void);
Sint32 mpdrv_frame_recv_post(void);
Sint32 mpdrv_setcmd_force(Sint32 d, Uint8 c, const void *p, Sint32 n, const void *x, Sint32 xn);
const KDS_DEVICEINFO *mpdrv_get_deviceinfo(Sint32 d);
const KDS_PORT *mpdrv_get_portstatus(Sint32 p);
Sint32 mpdrv_stat(Sint32 d, Sint32 s);
Sint32 mpdrv_ischanged(Sint32 d);
void mpdrv_recognize(Sint32 d);
void mpdrv_get_version(Sint32 *a, Sint32 *b);
void mpdrv_dpf(const char *fmt, ...);
void mpdrv_timeout(Sint32 v);
void mpdrv_nopcount(Sint32 v);
void mpdrv_speed(Sint32 v);
void mpdrv_debugmode(Sint32 v);
void mpdrv_dreqcount(Sint32 v);
void mpdrv_optimize(Sint32 v);
void mpdrv_rootplay(Sint32 v);
void mpdrv_gunmode(Sint32 v);
void mpdrv_autoflash(Sint32 v);
void mpdrv_swapmode(Sint32 v);
Sint32 mpdrv_get_timeout(void);
Sint32 mpdrv_get_swapmode(void);
Sint32 mpdrv_get_nopcount(void);
Sint32 mpdrv_get_speed(void);
Sint32 mpdrv_get_debugmode(void);
Sint32 mpdrv_get_dreqcount(void);
Sint32 mpdrv_get_optimize(void);
Sint32 mpdrv_get_rootplay(void);
Sint32 mpdrv_get_gunmode(void);
Sint32 mpdrv_get_autoflash(void);
Sint32 mpdrv_set_dreq(Sint32 d);
Sint32 mpdrv_set_allstatreq(Sint32 d);
Sint32 mpdrv_set_dreset(Sint32 d);
Sint32 mpdrv_set_dkill(Sint32 d);
Sint32 mpdrv_set_getcond(Sint32 d, Sint32 f);
Sint32 mpdrv_set_getminfo(Sint32 d, Sint32 f, Sint32 pt);
Sint32 mpdrv_set_bread(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b);
Sint32 mpdrv_set_bwrite(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b, const void *s, Sint32 n);
Sint32 mpdrv_set_getlerr(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b);
Sint32 mpdrv_set_arctrl(Sint32 d, const void *p);
Sint32 mpdrv_set_ft4ctrl(Sint32 d, const void *p);
Sint32 mpdrv_set_setcond(Sint32 d, Sint32 f, const void *p, Sint32 n);
Sint32 mpdrv_set_transagain(Sint32 d);
Sint32 mpdrv_set_hreset(Sint32 p);
Sint32 mpdrv_set_dreq_ns(Sint32 d);
Sint32 mpdrv_set_allstatreq_ns(Sint32 d);
Sint32 mpdrv_set_dreset_ns(Sint32 d);
Sint32 mpdrv_set_dkill_ns(Sint32 d);
Sint32 mpdrv_set_getcond_ns(Sint32 d, Sint32 f);
Sint32 mpdrv_set_getminfo_ns(Sint32 d, Sint32 f, Sint32 pt);
Sint32 mpdrv_set_bread_ns(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b);
Sint32 mpdrv_set_bwrite_ns(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b, const void *s, Sint32 n);
Sint32 mpdrv_set_getlerr_ns(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b);
Sint32 mpdrv_set_arctrl_ns(Sint32 d, const void *p);
Sint32 mpdrv_set_ft4ctrl_ns(Sint32 d, const void *p);
Sint32 mpdrv_set_setcond_ns(Sint32 d, Sint32 f, const void *p, Sint32 n);

void kdVbInHandler(void *arg);
void kdDmaEndHandler0(void *arg);
void kdExecGun(void);
void kdDmaEndHandler1(void *arg);
void kdVbOverHandler(void *arg);
Sint32 kdSendFrame(void);
Sint32 kdRecvFrame(void);
const KDS_DEVICE *kdGetDevice(Sint32 dev);
const KDS_DEVICEINFO *kdGetDeviceInfo(Sint32 dev);
Sint32 kdGetStatus(Sint32 dev, Sint32 seq);
Sint32 kdSetCallback(Sint32 dev, KD_CALLBACK fn, Sint32 seq);

typedef struct {
    Sint32 dev;
    Sint32 seq;
    KD_CALLBACK fn;
} Pending;

const Uint32 kdgChLevel[4] = {56, 1, 64, 1};
const Sint32 kdgGunModeTimeout = 300;
static const Uint8 rootOf[PORTS] = {0, 6, 12, 18};
static const char noSem[40] = "***FATAL ERROR:Cannot get semaphore!\n";
const char *kdgBuild = "\nkd Ver 1.48 Build:Sep 29 2000 10:22:23\n";

SYCHAIN kdgChID[4];
void (*kdgHandler[HANDLERS])(void);
KDS_DEVICE kdgDevice[DEVICES];
KDS_SYSTEMINFO kdgSystemInfo;
ErrFn kdgErrFunc;
Sint32 (*kdgGunCallback)(void);
Pending kdgCbTbl[SLOTS * DEVICES];
Uint32 kdgInitialized;
Uint32 kdgSurface;
Uint32 kdgBorder;
Uint32 kdgFlashFlag;
Uint32 kdgGunReadPort;
Sint32 kdgGunLatchedPort;
Sint32 kdgGunReqPort;
Sint32 kdgGunPosition[2];
Sint32 kdgGunFlashTime[2];
Uint32 kdgGunFlashCount;
Uint32 kdgDmaType;
Uint32 kdgSDCKBCount;
/* the gun-enable DMA table is placed at the next 32-byte boundary inside this buffer */
Uint32 kdgSDCKBEnableWork[16];
Uint8 kdgTriggerOld[PORTS];
Uint8 kdgTriggerNew[PORTS];

void kdVbInHandler(void *arg)
{
    (void)arg;
    kdgSystemInfo.vbin_count++;
    kdSendFrame();
}

void kdDmaEndHandler0(void *arg)
{
    Sint32 n;
    void (*fn)(void);

    (void)arg;
    set_imask(MASK_ALL);
    if (kdgDmaType == 0) {
        kdgSystemInfo.dmaend_count++;
        kdRecvFrame();
        kdExecGun();
        for (n = 0; n < HANDLERS; n++) {
            if (kdgHandler[n] != NULL) {
                fn = kdgHandler[n];
                fn();
            }
        }
    } else {
        kdgDmaType = 0;
        kdgSDCKBCount++;
    }
}

void kdExecGun(void)
{
    Sint32 port;
    Uint32 tbl;
    Uint32 *word;
    Uint32 func;

    if (kdgGunReadPort == 0) {
        return;
    }
    port = kdgGunReadPort - 1;
    tbl = ((Uint32)kdgSDCKBEnableWork & 0x1fffffff & ~31UL) + 32;
    word = (Uint32 *)(tbl | 0xa0000000);
    *word = 0x80000000 | 0x200 | (port << 16);
    kdgDmaType = 1;
    _mp->reg[1] = tbl;
    _mp->reg[6] = 1;
    func = FUNC_CONTROLLER;
    mpdrv_setcmd_force(port * 6, CMD_GETCOND, &func, 1, NULL, 0);
    kdgGunReqPort = kdgGunReadPort;
}

void kdDmaEndHandler1(void *arg)
{
    (void)arg;
    ISTNRM = BIT_DMAEND;
}

void kdVbOverHandler(void *arg)
{
    (void)arg;
    kdgSystemInfo.total_vover_count++;
    kdgSystemInfo.vover_count[kdgSurface]++;
    ISTNRM = BIT_VOVER;
}

static void copyDevices(void)
{
    Sint32 n;
    KDS_DEVICE *out = kdgDevice;
    const MpDev *in = _mp->dev;

    for (n = 0; n < DEVICES; n++, out++, in++) {
        out->on = in->on;
        out->old = in->old;
        out->connect = in->connect;
        out->remove = in->remove;
        out->recvdata = in->recvdata;
        out->response = in->response;
        out->dst_ap = in->dst_ap;
        out->src_ap = in->src_ap;
        out->datasize = in->datasize;
        out->errcode = in->errcode;
    }
}

static void resetState(void)
{
    kdgChID[0] = syChainAddHandler(0x0900, kdVbInHandler, kdgChLevel[0], NULL);
    kdgChID[1] = syChainAddHandler(0x0a00, kdDmaEndHandler0, kdgChLevel[1], NULL);
    kdgChID[2] = syChainAddHandler(0x0a00, kdDmaEndHandler1, kdgChLevel[2], NULL);
    kdgChID[3] = syChainAddHandler(0x0a20, kdVbOverHandler, kdgChLevel[3], NULL);
    kdgErrFunc = NULL;
    kdgSurface = 0;
    kdgBorder = 0;
    kdgFlashFlag = 0;
    kdgGunReadPort = 0;
    kdgGunReqPort = 0;
    kdgGunLatchedPort = -1;
    kdgGunFlashCount = 0;
    kdgDmaType = 0;
    kdgSDCKBCount = 0;
    memset(&kdgSystemInfo, 0, sizeof(kdgSystemInfo));
    memset(kdgDevice, 0, sizeof(kdgDevice));
    memset(kdgCbTbl, 0, sizeof(kdgCbTbl));
    memset(kdgHandler, 0, sizeof(kdgHandler));
}

Sint32 kdInitSystem(void *recvbuf, void *sendbuf)
{
    Uint32 old = get_imask();
    Sint32 rc;

    set_imask(MASK_ALL);
    _mp_SemaphoreAddress = (char *)((Uint32)_mp_SemaphoreAddress | 0xa0000000);
    resetState();
    rc = mpdrv_init(sendbuf, 0xc000, recvbuf, 0xc000);
    copyDevices();
    kdgInitialized = 1;
    set_imask(old);
    return rc;
}

Sint32 kdInitSystemEx(Sint32 *devmap, void **recvbuf, void *sendbuf, Sint32 num)
{
    Uint32 old = get_imask();
    Sint32 rc;

    set_imask(MASK_ALL);
    _mp_SemaphoreAddress = (char *)((Uint32)_mp_SemaphoreAddress | 0xa0000000);
    resetState();
    rc = mpdrv_init_ex(devmap, recvbuf, sendbuf, num);
    copyDevices();
    kdgInitialized = 1;
    set_imask(old);
    return rc;
}

/* Each error bit in ERR_ALL, highest first, has its own count and its own error code, -2..-5. */
#define REPORT_BUS(n) \
    if (ISTERR & ERR_PORT(n)) { \
        kdgSystemInfo.error_count[n]++; \
        if (kdgErrFunc != NULL) { \
            kdgErrFunc(1, -2 - (n), kdgSystemInfo.vbin_count, ISTERR); \
        } \
    }

Sint32 kdSendFrame(void)
{
    Sint32 rc;

    if (kdgInitialized == 0) {
        return 0;
    }
    kdgGunLatchedPort = kdgGunReqPort - 1;
    kdgGunReqPort = 0;
    if (kdgGunReadPort != 0) {
        kdgGunPosition[0] = GUNPOS & LINE_MASK;
        kdgGunPosition[1] = (Sint16)(GUNPOS >> 16) & LINE_MASK;
    }
    kdgGunReadPort = 0;
    if (kdgFlashFlag != 0) {
        BORDER = kdgBorder;
        VCTRL &= ~8;
        kdgFlashFlag = 0;
    }
    if (ISTERR & ERR_ALL) {
        REPORT_BUS(0)
        REPORT_BUS(1)
        REPORT_BUS(2)
        REPORT_BUS(3)
        ISTERR = ERR_ALL;
        kdRecvFrame();
        rc = mpdrv_frame_send();
        if (rc >= 0) {
            copyDevices();
        } else if (kdgErrFunc != NULL) {
            kdgErrFunc(1, -6, kdgSystemInfo.vbin_count, rc);
        }
    } else {
        rc = mpdrv_frame_send();
        if (rc >= 0) {
            kdgDmaType = 0;
            kdgSystemInfo.vover_count[kdgSurface] = 0;
            kdgSystemInfo.send_line[kdgSurface] = SCANLINE & LINE_MASK;
            copyDevices();
            kdgSystemInfo.send_count++;
        } else {
            kdRecvFrame();
            kdgSystemInfo.cannot_send_count++;
            if (kdgErrFunc != NULL) {
                kdgErrFunc(1, -7, kdgSystemInfo.vbin_count, rc);
            }
        }
    }
    return rc;
}

/* Port + 1 of the first gun-mode port whose trigger was pressed this frame, else 0.
   The trigger's bit is 0 while it is held. */
static Sint32 triggerPort(void)
{
    Sint32 p;
    Uint8 now;
    Uint8 diff;
    Uint8 mask;
    const KDS_DEVICE *d;
    const KDS_DEVICEINFO *inf;
    const Uint8 *data;

    mask = _mp->gunmode_now;
    for (p = 0; p < PORTS; p++) {
        if (!(mask & (1 << p))) {
            continue;
        }
        d = kdGetDevice(rootOf[p]);
        inf = kdGetDeviceInfo(rootOf[p]);
        kdgTriggerOld[p] = kdgTriggerNew[p];
        if ((inf->function & FUNC_LIGHTGUN) && !d->connect && d->response == RES_DATA) {
            data = d->recvdata;
            data += 8;
            now = *data & 4;
            kdgTriggerNew[p] = now;
            diff = kdgTriggerOld[p] ^ now;
            if (!now && diff) {
                return p + 1;
            }
        }
    }
    return 0;
}

Sint32 kdRecvFrame(void)
{
    Uint32 old = get_imask();
    Sint32 rc;
    Sint32 n;
    Pending *cb;
    KD_CALLBACK fn;

    set_imask(MASK_ALL);
    rc = mpdrv_frame_recv_pre();
    if (rc == SEM_BUSY) {
        _mp->pending = 1;
    } else if (rc >= 0) {
        mpdrv_frame_recv_main();
        kdgSystemInfo.recv_line[kdgSurface] = (SCANLINE & LINE_MASK)
            + kdgSystemInfo.vover_count[kdgSurface] * (VBLANK_LINE & LINE_MASK);
        copyDevices();
        mpdrv_frame_recv_post();
        if (mpdrv_get_gunmode()) {
            if (kdgGunCallback != NULL) {
                if (kdgGunCallback()) {
                    kdgGunReadPort = triggerPort();
                }
            } else {
                kdgGunReadPort = triggerPort();
            }
            if (_mp->autoflash != 0) {
                if (kdgGunReadPort != 0) {
                    kdgBorder = BORDER;
                    BORDER = _mp->autoflash;
                    VCTRL |= 8;
                    kdgFlashFlag = 1;
                    kdgGunFlashCount++;
                }
            }
        }
        cb = kdgCbTbl;
        for (n = 0; n < SLOTS * DEVICES; n++, cb++) {
            if (cb->fn != NULL && kdGetStatus(cb->dev, cb->seq)) {
                fn = cb->fn;
                cb->fn = NULL;
                fn(cb->dev, cb->seq, (KDS_DEVICE *)kdGetDevice(cb->dev),
                   (KDS_DEVICEINFO *)kdGetDeviceInfo(cb->dev));
            }
        }
        _mp->pending = 0;
        kdgSurface ^= 1;
        kdgSystemInfo.recv_count++;
    } else if (kdgErrFunc != NULL) {
        kdgErrFunc(2, -8, kdgSystemInfo.vbin_count, rc);
    }
    set_imask(old);
    return rc;
}

void kdExitSystem(void)
{
    Uint32 old = get_imask();

    set_imask(MASK_ALL);
    IML4NRM &= ~(BIT_DMAEND | BIT_VOVER);
    syChainDeleteHandler(kdgChID[3]);
    /* Library bug, kept for the match: this passes the word past the end of kdgChID, not
       kdgChID[0], so kdVbInHandler is not removed by its ID. */
    syChainDeleteHandler(kdgChID[4]);
    syChainDeleteHandler(kdgChID[2]);
    syChainDeleteHandler(kdgChID[1]);
    mpdrv_exit();
    memset(kdgDevice, 0, sizeof(kdgDevice));
    set_imask(old);
}

const KDS_DEVICE *kdGetDevice(Sint32 dev)
{
    return &kdgDevice[dev];
}

const KDS_DEVICEINFO *kdGetDeviceInfo(Sint32 dev)
{
    const KDS_DEVICEINFO *p = mpdrv_get_deviceinfo(dev);

    return p;
}

const KDS_PORT *kdGetPortStatus(Sint32 port)
{
    const KDS_PORT *p = mpdrv_get_portstatus(port);

    return p;
}

Sint32 kdGetStatus(Sint32 dev, Sint32 seq)
{
    return mpdrv_stat(dev, seq);
}

/* Queue a command, then run a receive that an earlier semaphore clash deferred. */
#define QUEUE(call) \
    Sint32 seq = call; \
    if (_mp->pending) { \
        kdRecvFrame(); \
    } \
    return seq;

Sint32 kdSetDeviceRequest(Sint32 d) { QUEUE(mpdrv_set_dreq(d)) }
Sint32 kdSetAllStatusRequest(Sint32 d) { QUEUE(mpdrv_set_allstatreq(d)) }
Sint32 kdSetDeviceReset(Sint32 d) { QUEUE(mpdrv_set_dreset(d)) }
Sint32 kdSetDeviceKill(Sint32 d) { QUEUE(mpdrv_set_dkill(d)) }
Sint32 kdSetGetCondition(Sint32 d, Sint32 f) { QUEUE(mpdrv_set_getcond(d, f)) }
Sint32 kdSetGetMediaInfo(Sint32 d, Sint32 f, Sint32 pt) { QUEUE(mpdrv_set_getminfo(d, f, pt)) }

Sint32 kdSetBlockRead(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b)
{
    QUEUE(mpdrv_set_bread(d, f, pt, ph, b))
}

Sint32 kdSetBlockWrite(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b, const void *src, Sint32 n)
{
    QUEUE(mpdrv_set_bwrite(d, f, pt, ph, b, src, n))
}

Sint32 kdSetGetLastError(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b)
{
    QUEUE(mpdrv_set_getlerr(d, f, pt, ph, b))
}

Sint32 kdSetARControl(Sint32 d, const void *p) { QUEUE(mpdrv_set_arctrl(d, p)) }
Sint32 kdSetFT4Control(Sint32 d, const void *p) { QUEUE(mpdrv_set_ft4ctrl(d, p)) }
Sint32 kdSetSetCondition(Sint32 d, Sint32 f, const void *p, Sint32 n) { QUEUE(mpdrv_set_setcond(d, f, p, n)) }
Sint32 kdSetTransmitAgain(Sint32 d) { QUEUE(mpdrv_set_transagain(d)) }
Sint32 kdSetResetPattern(Sint32 port) { QUEUE(mpdrv_set_hreset(port)) }

void kdGetVersion(Sint32 *major, Sint32 *minor)
{
    mpdrv_get_version(major, minor);
}

Sint32 kdIsChanged(Sint32 dev)
{
    return mpdrv_ischanged(dev);
}

void kdRecognizeChanged(Sint32 dev)
{
    mpdrv_recognize(dev);
}

/* Function descriptors are stored in order of the set function bits, highest first. */
const Uint8 *kdDevGetFD(const KDS_DEVICEINFO *inf, Uint32 func)
{
    Sint32 k = 0;
    Uint32 bit;
    Sint32 n;
    const Uint8 *fd = inf->fd[0];
    Uint32 have = inf->function;

    for (n = 0, bit = 0x80000000; n < 32; n++, bit >>= 1) {
        if (have & bit) {
            if (func == bit) {
                return fd;
            }
            k++;
            fd = inf->fd[k];
        }
    }
    return NULL;
}

#define WORD32(p) (((Uint32)(p)[0] << 24) | ((Uint32)(p)[1] << 16) | ((Uint32)(p)[2] << 8) | (p)[3])

Sint32 kdDevGetControllerInfo(KDS_CONTROLLERINFO *out, const KDS_DEVICEINFO *inf)
{
    const Uint8 *fd = kdDevGetFD(inf, FUNC_CONTROLLER);

    if (fd == NULL) {
        return -1;
    }
    out->button = WORD32(fd);
    return 0;
}

Sint32 kdDevGetStorageInfo(KDS_STORAGEINFO *out, const KDS_DEVICEINFO *inf)
{
    const Uint8 *fd = kdDevGetFD(inf, FUNC_STORAGE);

    if (fd == NULL) {
        return -1;
    }
    out->partition = fd[0] + 1;
    out->blocksize = (fd[1] + 1) * 32;
    out->writecount = (fd[2] >> 4) & 15;
    out->readcount = fd[2] & 15;
    out->removal = (fd[3] >> 7) & 1;
    return 0;
}

Sint32 kdDevGetSIPInfo(KDS_SIPINFO *out, const KDS_DEVICEINFO *inf)
{
    const Uint8 *fd = kdDevGetFD(inf, FUNC_SOUNDINPUT);

    if (fd == NULL) {
        return -1;
    }
    out->function = WORD32(fd);
    return 0;
}

Sint32 kdDevGetLCDInfo(KDS_LCDINFO *out, const KDS_DEVICEINFO *inf)
{
    const Uint8 *fd = kdDevGetFD(inf, FUNC_LCD);

    if (fd == NULL) {
        return -1;
    }
    out->partition = fd[0] + 1;
    out->blocksize = (fd[1] + 1) * 32;
    out->writecount = (fd[2] >> 4) & 15;
    out->direction = (fd[3] >> 6) & 3;
    out->normally = (fd[3] >> 5) & 1;
    return 0;
}

Sint32 kdDevGetTimerInfo(KDS_TIMERINFO *out, const KDS_DEVICEINFO *inf)
{
    const Uint8 *fd = kdDevGetFD(inf, FUNC_TIMER);

    if (fd == NULL) {
        return -1;
    }
    out->write_timer = fd[0];
    out->read_timer = fd[1];
    out->button = fd[2];
    out->alarm = fd[3];
    return 0;
}

Sint32 kdDevGetGunInfo(KDS_GUNINFO *out, const KDS_DEVICEINFO *inf)
{
    const Uint8 *fd = kdDevGetFD(inf, FUNC_ARGUN);

    if (fd == NULL) {
        return -1;
    }
    out->button = WORD32(fd);
    return 0;
}

Sint32 kdDevGetVibrationInfo(KDS_VIBRATIONINFO *out, const KDS_DEVICEINFO *inf)
{
    const Uint8 *fd = kdDevGetFD(inf, FUNC_VIBRATION);

    if (fd == NULL) {
        return -1;
    }
    out->vn = fd[0];
    out->se = fd[1];
    return 0;
}

Sint32 kdSetDriverMode(Sint32 type, Sint32 mode)
{
    switch (type) {
    case 1: mpdrv_nopcount(mode); break;
    case 2: mpdrv_timeout(mode); break;
    case 4: mpdrv_dreqcount(mode); break;
    case 3: mpdrv_speed(mode); break;
    case 6: mpdrv_debugmode(mode); break;
    case 5: mpdrv_swapmode(mode); break;
    case 0: mpdrv_optimize(mode); break;
    case 7: mpdrv_rootplay(mode); break;
    case 8: mpdrv_gunmode(mode); break;
    case 9: mpdrv_autoflash(mode); break;
    default: return -1;
    }
    return 0;
}

Sint32 kdGetDriverMode(Sint32 type)
{
    switch (type) {
    case 1: return mpdrv_get_nopcount();
    case 2: return mpdrv_get_timeout();
    case 4: return mpdrv_get_dreqcount();
    case 3: return mpdrv_get_speed();
    case 6: return mpdrv_get_debugmode();
    case 5: return mpdrv_get_swapmode();
    case 0: return mpdrv_get_optimize();
    case 7: return mpdrv_get_rootplay();
    case 8: return mpdrv_get_gunmode();
    case 9: return mpdrv_get_autoflash();
    default: return -1;
    }
}

const KDS_SYSTEMINFO *kdGetSystemInfo(void)
{
    return &kdgSystemInfo;
}

void kdGetGunPosition(Sint32 *x, Sint32 *y)
{
    *x = kdgGunPosition[0];
    *y = kdgGunPosition[1];
}

Sint32 kdGetGunLatchedPort(void)
{
    return kdgGunLatchedPort;
}

void kdSetGunTrigger(Uint32 port)
{
    kdgGunReadPort = port + 1;
}

void kdSetGunCallback(Sint32 (*fn)(void))
{
    kdgGunCallback = fn;
}

void kdSetHandler(Uint32 no, void (*fn)(void))
{
    if (no <= HANDLERS - 1) {
        kdgHandler[no] = fn;
    }
}

/* Slot 0 takes callbacks set between a frame's send and its receive; slot 1 takes the rest. */
Sint32 kdSetCallback(Sint32 dev, KD_CALLBACK fn, Sint32 seq)
{
    Pending *cb = &kdgCbTbl[dev * SLOTS + _mp->received];

    cb->fn = fn;
    cb->seq = seq;
    cb->dev = dev;
    return 0;
}

/* Callback variants: hold the driver semaphore while queuing the command and registering its callback,
   so no receive can run between the two. */
#define QUEUE_CB(call) \
    Sint32 seq; \
    if (!tas(_mp_SemaphoreAddress)) { \
        mpdrv_dpf(noSem); \
        return SEM_BUSY; \
    } \
    seq = call; \
    if (seq > 0) { \
        kdSetCallback(d, cb, seq); \
    } \
    *_mp_SemaphoreAddress = 0; \
    if (_mp->pending) { \
        kdRecvFrame(); \
    } \
    return seq;

Sint32 kdSetDeviceRequestEx(Sint32 d, KD_CALLBACK cb) { QUEUE_CB(mpdrv_set_dreq_ns(d)) }
Sint32 kdSetAllStatusRequestEx(Sint32 d, KD_CALLBACK cb) { QUEUE_CB(mpdrv_set_allstatreq_ns(d)) }
Sint32 kdSetDeviceResetEx(Sint32 d, KD_CALLBACK cb) { QUEUE_CB(mpdrv_set_dreset_ns(d)) }
Sint32 kdSetDeviceKillEx(Sint32 d, KD_CALLBACK cb) { QUEUE_CB(mpdrv_set_dkill_ns(d)) }
Sint32 kdSetGetConditionEx(Sint32 d, Sint32 f, KD_CALLBACK cb) { QUEUE_CB(mpdrv_set_getcond_ns(d, f)) }

Sint32 kdSetGetMediaInfoEx(Sint32 d, Sint32 f, Sint32 pt, KD_CALLBACK cb)
{
    QUEUE_CB(mpdrv_set_getminfo_ns(d, f, pt))
}

Sint32 kdSetBlockReadEx(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b, KD_CALLBACK cb)
{
    QUEUE_CB(mpdrv_set_bread_ns(d, f, pt, ph, b))
}

Sint32 kdSetBlockWriteEx(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b, const void *src, Sint32 n,
                         KD_CALLBACK cb)
{
    QUEUE_CB(mpdrv_set_bwrite_ns(d, f, pt, ph, b, src, n))
}

Sint32 kdSetGetLastErrorEx(Sint32 d, Sint32 f, Sint32 pt, Sint32 ph, Sint32 b, KD_CALLBACK cb)
{
    QUEUE_CB(mpdrv_set_getlerr_ns(d, f, pt, ph, b))
}

Sint32 kdSetARControlEx(Sint32 d, const void *p, KD_CALLBACK cb) { QUEUE_CB(mpdrv_set_arctrl_ns(d, p)) }
Sint32 kdSetFT4ControlEx(Sint32 d, const void *p, KD_CALLBACK cb) { QUEUE_CB(mpdrv_set_ft4ctrl_ns(d, p)) }

Sint32 kdSetSetConditionEx(Sint32 d, Sint32 f, const void *p, Sint32 n, KD_CALLBACK cb)
{
    QUEUE_CB(mpdrv_set_setcond_ns(d, f, p, n))
}
