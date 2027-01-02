/* Shinobi pdVib: vibration pack control through Kaede's vibration function. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
enum bool { false, true };
typedef enum bool Bool;

#define NULL ((void *)0)
#define F_VIB 0x100
#define R_DATA 0x08
#define OK 0
#define BUSY (-1)
#define ABSENT (-2)
#define CONT 1
#define RAMP 0x88 /* exhalation | convergence flags */
#define MIN_FREQ 15
#define N 0
#define F 1
#define L 2
#define R 3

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
    Uint32 vn;
    Uint32 se;
} KDS_VIBRATIONINFO;

typedef struct {
    Uint8 unit;
    Uint8 flag;
    Sint8 power;
    Uint8 freq;
    Uint8 inc;
    Uint8 reserved[3];
} PDS_VIBPARAM;

typedef struct {
    Uint8 units;
    Uint8 se_units;
} PDS_VIBINFO;

typedef struct {
    Uint8 position;
    Uint8 axis;
    Uint8 pow_enable;
    Uint8 cont_enable;
    Uint8 dir_enable;
    Uint8 wave_enable;
    Uint8 min_freq;
    Uint8 max_freq;
} PDS_VIBUNITINFO;

typedef Sint32 (*InfoFn)(Sint32 stat, Uint32 param);
typedef Sint32 (*UnitFn)(Uint32 unit, Sint32 stat, PDS_VIBUNITINFO *info, Uint32 param);
typedef void (*KD_CALLBACK)(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *info);

/* recvdata of a media info response; desc describes one vibration unit */
typedef struct {
    Uint32 header;
    Uint32 function;
    Uint8 desc[4];
} MediaInfo;

typedef struct {
    Bool busy;
    PDS_VIBUNITINFO *out;
    Uint32 param;
    InfoFn infoFn;
    UnitFn unitFn;
    Uint32 unit;
    PDS_VIBINFO info;
} Port;

const KDS_DEVICEINFO *kdGetDeviceInfo(Uint32 port);
Sint32 kdSetBlockWrite(Sint32 dev, Sint32 func, Sint32 pt, Sint32 phase, Sint32 block,
                       const void *src, Sint32 size);
Sint32 kdSetSetCondition(Sint32 dev, Sint32 func, const void *buf, Sint32 size);
Sint32 kdDevGetVibrationInfo(KDS_VIBRATIONINFO *v, const KDS_DEVICEINFO *info);
Sint32 kdSetGetMediaInfoEx(Sint32 dev, Sint32 func, Sint32 pt, KD_CALLBACK cb);
Sint32 pdVibGetInfo(Uint32 port, PDS_VIBINFO *info);
Sint32 pdVibSetUnitInfo(Sint32 dev, Sint32 seq, const KDS_DEVICE *d, const KDS_DEVICEINFO *info,
                        PDS_VIBUNITINFO *out, Uint32 *unit);
void pdVibGetUnitInfoCallback(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *info);
void pdVibEnumUnitCallback(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *info);

const char pdVibVersion[] = "\npdVib Ver 2.01 Build:Sep 29 2000 10:23:49\n";
Port pdVibPorts[24];

static const Uint8 owner[24] = {
    0, 0, 0, 0, 0, 0, 6, 6, 6, 6, 6, 6,
    12, 12, 12, 12, 12, 12, 18, 18, 18, 18, 18, 18,
};
/* indexed by 4 * socket direction + pack direction */
static const Uint8 facing[16] = {
    F, N, L, R, N, F, R, L, R, L, F, N, L, R, N, F,
};

Sint32 pdVibIsReady(Uint32 port)
{
    const KDS_DEVICEINFO *info;
    volatile Uint32 p; /* dead stack copy, as on the disc */

    p = port;
    info = kdGetDeviceInfo(port);
    return (info->function & F_VIB) ? 1 : 0;
}
/* block: 16-bit unit mask (high byte first), then one time byte per unit */
Sint32 pdVibSetStopTime(Uint32 port, Uint8 *unit, Uint8 *time, Uint32 num)
{
    Uint32 blk[5];
    Uint8 *p;
    Uint16 mask;
    Uint32 k;
    Uint32 words;
    Sint32 rc;

    if (!pdVibIsReady(port))
        return ABSENT;
    blk[0] = blk[1] = blk[2] = blk[3] = blk[4] = 0;
    p = (Uint8 *)blk;
    mask = 0;
    for (k = 0; k < num; k++)
        mask |= 1 << *unit++;
    *p++ = mask >> 8;
    *p++ = mask;
    for (k = 0; k < num; k++)
        *p++ = *time++;
    words = num + 2;
    words = (words + 4 - 1) / 4;
    rc = kdSetBlockWrite(port, F_VIB, 0, 0, 0, blk, words);
    if (rc < 0)
        return BUSY;
    return OK;
}

/* 4 bytes per unit: unit|continuous, power|ramp flags, frequency, increment */
Sint32 pdVibStart(Uint32 port, const PDS_VIBPARAM *prm, Uint32 count)
{
    Uint8 cmd[64];
    Uint8 *p;
    Uint32 k;
    Sint8 pw;
    Uint8 lv;
    Uint8 fl;
    Sint32 rc;

    if (!pdVibIsReady(port))
        return ABSENT;
    p = cmd;
    for (k = 0; k < count; k++, prm++) {
        fl = prm->flag;
        *p++ = (prm->unit << 4) | (fl & CONT);
        pw = prm->power;
        if (!(fl & RAMP)) {
            if (pw == 1)
                pw = 2;
            if (pw == -1)
                pw = -2;
        }
        if (pw > 0)
            lv = (pw << 4) & 0x70;
        else if (pw < 0)
            lv = -pw & 0x07;
        else
            lv = 0;
        lv |= fl & RAMP;
        *p++ = lv;
        if (prm->freq < MIN_FREQ)
            *p++ = MIN_FREQ;
        else
            *p++ = prm->freq;
        *p++ = (fl & RAMP) ? prm->inc : 0;
    }
    rc = kdSetSetCondition(port, F_VIB, cmd, count);
    if (rc < 0)
        return BUSY;
    return OK;
}

Sint32 pdVibGetInfo(Uint32 port, PDS_VIBINFO *info)
{
    KDS_VIBRATIONINFO v;
    Sint32 rc;

    rc = kdDevGetVibrationInfo(&v, kdGetDeviceInfo(port));
    if (rc < 0)
        return ABSENT;
    info->units = v.vn;
    info->se_units = v.se;
    return OK;
}

Sint32 pdVibSetUnitInfo(Sint32 dev, Sint32 seq, const KDS_DEVICE *d, const KDS_DEVICEINFO *info,
                        PDS_VIBUNITINFO *out, Uint32 *unit)
{
    const Uint8 *b;
    Uint8 caps;
    Sint32 rc;

    (void)dev;
    (void)seq;
    if (!(info->function & F_VIB) || d->response != R_DATA) {
        rc = ABSENT;
    } else {
        b = ((const MediaInfo *)d->recvdata)->desc;
        if (unit != NULL)
            *unit = (b[0] >> 4) & 15;
        caps = b[1];
        out->position = (b[0] >> 2) & 3;
        out->axis = b[0] & 3;
        out->pow_enable = (caps & 0x80) ? 1 : 0;
        out->cont_enable = (caps & 0x40) ? 1 : 0;
        out->dir_enable = (caps & 0x20) ? 1 : 0;
        out->wave_enable = (caps & 0x10) ? 1 : 0;
        switch (caps & 0x0f) {
        case 0:
            if (b[2] < MIN_FREQ)
                out->min_freq = MIN_FREQ;
            else
                out->min_freq = b[2];
            out->max_freq = b[3];
            break;
        case 1:
            if (b[2] < MIN_FREQ)
                out->min_freq = MIN_FREQ;
            else
                out->min_freq = b[2];
            out->max_freq = b[2];
            break;
        case 15:
            out->min_freq = 0;
            out->max_freq = 0;
            break;
        default:
            out->min_freq = 0xff;
            out->max_freq = 0xff;
            break;
        }
        rc = OK;
    }
    return rc;
}

void pdVibGetUnitInfoCallback(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *info)
{
    Port *v = &pdVibPorts[dev];
    Sint32 rc;

    if (v->infoFn != NULL) {
        rc = pdVibSetUnitInfo(dev, seq, d, info, v->out, NULL);
        v->infoFn(rc, v->param);
    }
}

/* The first answer clears busy, even if more units are still to be queried.
 * With no unitFn, rc is read unset (as on the disc). */
void pdVibEnumUnitCallback(Sint32 dev, Sint32 seq, KDS_DEVICE *d, KDS_DEVICEINFO *info)
{
    Port *v = &pdVibPorts[dev];
    Uint32 unit;
    PDS_VIBUNITINFO ui;
    Sint32 rc;

    v->busy = false;
    if (v->unitFn != NULL) {
        rc = pdVibSetUnitInfo(dev, seq, d, info, &ui, &unit);
        v->unitFn(unit, rc, &ui, v->param);
    }
    if (rc == OK && v->info.units > v->unit) {
        v->unit++;
        kdSetGetMediaInfoEx(dev, F_VIB, v->unit, pdVibEnumUnitCallback);
    }
}

Sint32 pdVibEnumerateUnit(Uint32 port, UnitFn fn, Uint32 param)
{
    Port *v = &pdVibPorts[port];
    Sint32 rc;

    if (v->busy) {
        rc = BUSY;
    } else {
        v->busy = true;
        v->out = NULL;
        v->param = param;
        v->infoFn = NULL;
        v->unitFn = fn;
        v->unit = 1;
        rc = pdVibGetInfo(port, &v->info);
        /* with no pack, busy stays set: later calls return BUSY until pdVibEnumUnitCallback runs */
        if (rc >= 0) {
            rc = kdSetGetMediaInfoEx(port, F_VIB, 1, pdVibEnumUnitCallback);
            if (rc < 0) {
                v->busy = false;
                rc = BUSY;
            } else {
                rc = OK;
            }
        }
    }
    return rc;
}

Sint32 pdVibGetDirection(Uint32 port)
{
    const KDS_DEVICEINFO *pad;
    const KDS_DEVICEINFO *pack;
    Sint32 slot;

    pad = kdGetDeviceInfo(owner[port]);
    pack = kdGetDeviceInfo(port);
    switch (port) {
    case 2:
    case 8:
    case 14:
    case 20:
        slot = 1;
        break;
    default:
        slot = 0;
        break;
    }
    return facing[(4 * pad->connector_dir[slot]) + pack->connector_dir[0]];
}
