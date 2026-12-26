/* Shinobi pdTmr: clock of a Maple device with the timer function, via block read/write. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;

#define NULL ((void *)0)
#define F_LCD 4
#define F_TIMER 8
#define R_REPLY 0x07
#define R_DATA 0x08
#define R_NONE 0xff
#define R_AGAIN 0xfc
#define E_OK 0
#define E_BUSY (-1)
#define E_ABSENT (-2)
#define E_INVALID (-3)
#define X 255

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

typedef struct {
    Uint8 on;
    Uint8 old;
    Uint8 connect;
    Uint8 remove;
    Uint8 response;
    Uint8 dst_ap;
    Uint8 src_ap;
    Uint8 datasize;
    void *recvdata;
    Sint32 errcode;
    Uint32 reserved[2];
} KDS_DEVICE;

typedef struct {
    Uint8 write_timer;
    Uint8 read_timer;
    Uint8 button;
    Uint8 alarm;
} KDS_TIMERINFO;

typedef struct {
    Uint16 year;
    Uint8 month;
    Uint8 day;
    Uint8 hour;
    Uint8 minute;
    Uint8 second;
    Uint8 dayofweek;
} PDS_TIME;

typedef void (*PD_TIMERCALLBACK)(Sint32 stat, Uint32 param);
typedef void (*KD_CALLBACK)(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *info);

typedef struct {
    PDS_TIME *time;
    Uint32 param;
    PD_TIMERCALLBACK fn;
} Request;

const KDS_DEVICEINFO *kdGetDeviceInfo(Uint32 port);
Sint32 kdDevGetTimerInfo(KDS_TIMERINFO *t, const KDS_DEVICEINFO *info);
Sint32 kdSetBlockReadEx(Sint32 dev, Sint32 func, Sint32 pt, Sint32 phase, Sint32 block,
                        KD_CALLBACK cb);
Sint32 kdSetBlockWriteEx(Sint32 dev, Sint32 func, Sint32 pt, Sint32 phase, Sint32 block,
                         const void *src, Sint32 size, KD_CALLBACK cb);

const char pdgTmrBuild[] = "\npdTmr Ver 1.06 Build:Sep 29 2000 10:23:45\n";
const Uint8 pdgTmrNo[24] = {
    X, 0, 1, X, X, X, X, 2, 3, X, X, X,
    X, 4, 5, X, X, X, X, 6, 7, X, X, X,
};
/* weekday maps between PDS_TIME (0 = Sunday) and the device (0 = Monday) */
const Uint8 pdgWeekTblSet[8] = { 6, 0, 1, 2, 3, 4, 5, 0 };
const Uint8 pdgWeekTblGet[8] = { 1, 2, 3, 4, 5, 6, 0, 0 };
Request pdgTmr[8];

void pdTmrSetTimeCallback(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *info);
void pdTmrGetTimeCallback(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *info);

Sint32 pdTmrIsReady(Uint32 port)
{
    KDS_TIMERINFO ti;
    Sint32 rc;

    rc = kdDevGetTimerInfo(&ti, kdGetDeviceInfo(port));
    if (rc < 0)
        return 0;
    return 1;
}

/* tests the LCD bit, not the timer bit, as on the disc */
void pdTmrSetTimeCallback(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *info)
{
    Request *rq;
    Sint32 rc;

    (void)seq;
    if (!(info->function & F_LCD)) {
        rc = E_ABSENT;
    } else {
        switch (d->response) {
        case R_REPLY:
            rc = E_OK;
            break;
        case R_AGAIN:
            rc = E_INVALID;
            break;
        case 0:
        case R_NONE:
        default:
            rc = E_ABSENT;
            break;
        }
    }
    rq = &pdgTmr[pdgTmrNo[dev]];
    if (rq->fn != NULL)
        rq->fn(rc, rq->param);
}

Sint32 pdTmrSetTime(Uint32 port, const PDS_TIME *t, PD_TIMERCALLBACK fn, Uint32 param)
{
    Request *rq = &pdgTmr[pdgTmrNo[port]];
    Uint8 raw[8];
    Uint8 *p;
    Sint32 rc;

    /* stored before any check; a library bug: a port without a timer writes to slot 255 of 8 */
    rq->time = (PDS_TIME *)t;
    rq->param = param;
    rq->fn = fn;
    if (!pdTmrIsReady(port)) {
        rc = E_ABSENT;
    } else {
        p = raw;
        *p++ = t->year;
        *p++ = t->year >> 8;
        *p++ = t->month;
        *p++ = t->day;
        *p++ = t->hour;
        *p++ = t->minute;
        *p++ = t->second;
        *p = pdgWeekTblSet[t->dayofweek & 7];
        rc = kdSetBlockWriteEx(port, F_TIMER, 0, 0, 0, raw, 2, pdTmrSetTimeCallback);
        if (rc < 0)
            rc = E_BUSY;
        else
            rc = E_OK;
    }
    if (rc < 0 && fn != NULL)
        fn(rc, param);
    return E_OK;
}

void pdTmrGetTimeCallback(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *info)
{
    Request *rq = &pdgTmr[pdgTmrNo[dev]];
    Uint8 *b;
    Sint32 rc;

    (void)seq;
    if (!(info->function & F_LCD)) {
        rc = E_ABSENT;
        goto out;
    }
    if (d->response != R_DATA) {
        rc = E_ABSENT;
        goto out;
    }
    b = (Uint8 *)d->recvdata + 8;
    rq->time->year = (b[1] * 256) + b[0];
    rq->time->month = b[2];
    rq->time->day = b[3];
    rq->time->hour = b[4];
    rq->time->minute = b[5];
    rq->time->second = b[6];
    if (rq->time->month == 2) {
        if (rq->time->day > 29)
            rq->time->day = 29;
    }
    rq->time->dayofweek = pdgWeekTblGet[b[7] & 7];
    rc = E_OK;
out:
    if (rq->fn != NULL)
        rq->fn(rc, rq->param);
}

Sint32 pdTmrGetTime(Uint32 port, PDS_TIME *t, PD_TIMERCALLBACK fn, Uint32 param)
{
    Request *rq = &pdgTmr[pdgTmrNo[port]];
    Sint32 rc;

    rq->time = t;
    rq->param = param;
    rq->fn = fn;
    if (!pdTmrIsReady(port)) {
        rc = E_ABSENT;
    } else {
        rc = kdSetBlockReadEx(port, F_TIMER, 0, 0, 0, pdTmrGetTimeCallback);
        if (rc < 0)
            rc = E_BUSY;
        else
            rc = E_OK;
    }
    if (rc < 0 && fn != NULL)
        fn(rc, param);
    return E_OK;
}
