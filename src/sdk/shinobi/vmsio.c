/* Shinobi vmsio: VMU block and media-info calls over Kaede; each wait sleeps the drive fiber. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef unsigned short Uint16;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;

#define NULL ((void *)0)
#define DRIVES 8
#define E_OK 0
#define E_BUSY ((Sint32)0xffffffff)
#define E_PARAM ((Sint32)0xffffff00)
#define E_ILLEGAL ((Sint32)0xffffff81)
#define E_UNKNOWN ((Sint32)0xffffff83)
#define E_NODISK ((Sint32)0xffffff01)
#define E_UNFORMAT ((Sint32)0xffffff03)
#define E_FULL ((Sint32)0xffffff04)
#define E_NOTFOUND ((Sint32)0xffffff05)
#define E_EXIST ((Sint32)0xffffff06)
#define E_NOOPEN ((Sint32)0xffffff07)
#define E_NOCREATE ((Sint32)0xffffff08)
#define E_EXECEXIST ((Sint32)0xffffff09)
#define E_NODELETE ((Sint32)0xffffff0a)
#define E_DENIED ((Sint32)0xffffff0b)
#define E_VERIFY ((Sint32)0xffffff10)
#define E_WRITE ((Sint32)0xffffff40)
#define E_BROKEN ((Sint32)0xffffff41)
#define E_CRC ((Sint32)0xffffff20)
#define E_BADFILE ((Sint32)0xffffff21)
#define E_GENERIC ((Sint32)0xffff0000)
/* vmsio returns this when Kaede reports a card change during a call */
#define E_SWAPPED ((Sint32)0xffffff30)

typedef struct {
    Uint16 year;
    Uint8 month;
    Uint8 day;
    Uint8 hour;
    Uint8 minute;
    Uint8 second;
    Uint8 wday;
} BuTime;

typedef struct {
    Uint8 volume[32];
    Uint16 blocks;
    Uint16 userBlocks;
    Uint16 freeBlocks;
    Uint16 freeUser;
    Uint16 execBlocks;
    Uint16 freeExec;
    Uint16 blockSize;
    Uint16 icon;
    BuTime time;
} BuDiskInfo;

typedef struct {
    Uint32 bytes;
    Uint16 blocks;
    Uint8 type;
    Uint8 copy;
    Uint16 hdr;
    BuTime time;
} BuFileInfo;

typedef Sint32 (*DoneFn)(Sint32 drive, Sint32 op, Sint32 stat, Uint32 arg);
typedef Sint32 (*StepFn)(Sint32 drive, Sint32 op, Sint32 n, Sint32 max);

typedef struct {
    Sint32 lastBlock;
    Sint32 partition;
    Sint32 sysBlock;
    Sint32 fatBlock;
    Sint32 fatSize;
    Sint32 dirBlock;
    Sint32 dirSize;
    Sint32 spareBlock;
    Sint32 spareSize;
    Sint32 icon;
    Sint32 rsv28;
    Sint32 lastByte;
    Sint32 userBlocks;
    Sint32 execBlock;
    Sint32 execSize;
    Sint32 rdPhases;
    Sint32 wrPhases;
    Sint32 rdBytes;
    Sint32 wrBytes;
} Media;

typedef struct {
    Sint32 devType;
    Sint32 cap;
    Sint32 dynWork;
    Uint16 (*getw)(void *buf, Sint32 ofs);
    void (*setw)(void *buf, Sint32 ofs, Uint16 val);
} Ctx;

typedef struct {
    Sint16 no;
    char hasWork;
    Sint32 cap;
    char mounted;
    char ready;
    char sysOk;
    char fatOk;
    char dirOk;
    Sint16 sysN;
    Sint16 fatN;
    Sint16 dirN;
    Sint16 gap;
    Sint32 findAt;
    Media *media;
    Uint8 *sys;
    Uint8 *fat;
    Uint8 *dir;
    Uint8 *work;
    Sint32 step;
    Sint32 steps;
    char fatDirty[16];
    char dirDirty[256];
} Drive;

typedef struct {
    char open;
    Uint8 copy;
    Uint16 hdr;
    Sint32 mode;
    Sint32 type;
    Sint32 index;
    char name[16];
    Uint8 time[8];
    Sint32 drive;
    Sint32 slot;
    Sint32 done;
    Sint32 left;
    Sint32 first;
    Sint32 prev;
    Sint32 next;
    Sint32 rsv44;
} File;

typedef struct {
    Sint32 rsv00;
    Sint32 busy;
    Sint32 op;
    Sint32 rsv0c;
    Sint32 drive;
    Sint32 a1;
    Sint32 a2;
    Sint32 a3;
    Sint32 a4;
    Sint32 a5;
    Sint32 a6;
    char name[16];
    char name2[16];
    Uint8 volume[32];
    BuTime time;
    DoneFn done;
    StepFn stepFn;
    Uint32 arg;
} Cmd;


#ifdef __GNUC__
/* Host build only: vmsio_block_write sets p but never reads it, as in the original library. */
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
#define F_STORAGE 2
#define R_REPLY 0x07
#define R_DATA 0x08
#define R_AGAIN 0xfc
#define R_FILEERR 0xfb
/* Byte offsets into Dev.recv. A header of two 32-bit words comes first; a block read then echoes the block word. */
#define RECV_MEDIA 8
#define RECV_BLOCK 12

typedef struct {
    Uint8 on;
    Uint8 old;
    Uint8 connect;
    Uint8 remove;
    Uint8 response;
    Uint8 dst;
    Uint8 src;
    Uint8 words;
    void *recv;
    Sint32 err;
    Uint32 rsv[2];
} Dev;

typedef struct {
    Uint32 function;
} DevInfo;

typedef struct {
    Uint16 parts;
    Uint16 bytes;
    Uint16 writes;
    Uint16 reads;
    Uint16 removal;
    Uint16 rsv;
} StoreInfo;

extern Drive buVmsDrive[];
extern Ctx *_vm;
extern const Dev *kdGetDevice(Sint32 dev);
extern const DevInfo *kdGetDeviceInfo(Sint32 dev);
extern Sint32 kdGetStatus(Sint32 dev, Sint32 seq);
extern Sint32 kdIsChanged(Sint32 dev);
extern void kdRecognizeChanged(Sint32 dev);
extern Sint32 kdSetGetMediaInfo(Sint32 dev, Sint32 func, Sint32 pt);
extern Sint32 kdSetBlockRead(Sint32 dev, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk);
extern Sint32 kdSetBlockWrite(Sint32 dev, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk, const void *src,
                              Sint32 words);
extern Sint32 kdSetGetLastError(Sint32 dev, Sint32 func, Sint32 pt, Sint32 phase, Sint32 blk);
extern Sint32 kdDevGetStorageInfo(StoreInfo *si, const DevInfo *di);
extern void vmsfb_sleep(void);
extern void vmsfs_memcpyl(void *dst, const void *src, Sint32 bytes);

Sint32 vmsio_ismount(Sint32 drive);

/* Kaede device number of each drive: expansion sockets 1 and 2 of ports A-D. */
static const Sint32 devOf[DRIVES] = {1, 2, 7, 8, 13, 14, 19, 20};
/* Test hook for the last-error check after a write. Return nonzero after setting *res to replace the card's
   response, or 0 to keep it. *err is ignored. Nothing installs a hook. */
Sint32 (*vmsio_sim_error)(Sint32 drive, Sint32 blk, Uint8 *res, Sint32 *err) = NULL;

void vmsio_init(void)
{
    vmsio_sim_error = NULL;
}

void vmsio_exit(void)
{
}

Sint32 vmsio_get_media_info(Sint32 drive, Media *m)
{
    Sint32 dv;
    Sint32 seq;
    const Dev *d;
    const DevInfo *di;
    StoreInfo si;
    Uint8 *p;

    dv = devOf[drive];
    d = kdGetDevice(dv);
    di = kdGetDeviceInfo(dv);
    if (!d->on) {
        goto absent;
    }
    if (!(di->function & F_STORAGE)) {
        goto absent;
    }
    kdRecognizeChanged(dv);
resend:
    for (;;) {
        d = kdGetDevice(dv);
        seq = kdSetGetMediaInfo(dv, F_STORAGE, 0);
        if (seq >= 0) {
            break;
        }
        vmsfb_sleep();
    }
    for (;;) {
        if (kdGetStatus(dv, seq)) {
            break;
        }
        vmsfb_sleep();
    }
    d = kdGetDevice(dv);
    if (kdIsChanged(dv)) {
        vmsfb_sleep();
        return E_SWAPPED;
    }
    p = (Uint8 *)d->recv + RECV_MEDIA;
    switch (d->response) {
    case R_DATA:
        break;
    case R_AGAIN:
        goto resend;
    default:
        return E_NODISK;
    }
    m->lastBlock = _vm->getw(p, 0);
    m->partition = _vm->getw(p, 2);
    m->sysBlock = _vm->getw(p, 4);
    m->fatBlock = _vm->getw(p, 6);
    m->fatSize = _vm->getw(p, 8);
    m->dirBlock = _vm->getw(p, 10);
    m->dirSize = _vm->getw(p, 12);
    m->spareBlock = _vm->getw(p, 16);
    m->spareSize = _vm->getw(p, 18);
    m->execBlock = _vm->getw(p, 20);
    m->execSize = 128;
    m->icon = p[14];
    m->rsv28 = p[15];
    m->lastByte = 511;
    di = kdGetDeviceInfo(dv);
    if (kdDevGetStorageInfo(&si, di) < 0) {
        goto absent;
    }
    m->rdPhases = si.reads;
    m->wrPhases = si.writes;
    m->rdBytes = 512 / si.reads;
    m->wrBytes = 512 / si.writes;
    return E_OK;
absent:
    vmsfb_sleep();
    return E_NODISK;
}

Sint32 vmsio_block_read(Sint32 drive, Sint32 blk, void *buf)
{
    Sint32 n;
    Sint32 dv;
    Sint32 seq;
    Sint32 phase;
    Uint8 *out;
    const Dev *d;
    Uint8 *p;
    Drive *dr;

    dr = &buVmsDrive[drive];
    if (!vmsio_ismount(drive)) {
        vmsfb_sleep();
        return E_NODISK;
    }
    dv = devOf[drive];
    (void)kdGetDevice(dv);
    out = buf;
    for (n = 0, phase = 0; n < dr->media->rdPhases; n++, phase++) {
    resend:
        for (;;) {
            if (kdIsChanged(dv)) {
                return E_SWAPPED;
            }
            seq = kdSetBlockRead(dv, F_STORAGE, 0, phase, blk);
            if (seq >= 0) {
                break;
            }
            vmsfb_sleep();
        }
        while (1) {
            if (kdGetStatus(dv, seq)) {
                break;
            }
            vmsfb_sleep();
        }
        d = kdGetDevice(dv);
        if (kdIsChanged(dv)) {
            return E_SWAPPED;
        }
        p = d->recv;
        switch (d->response) {
        case R_DATA:
            break;
        case R_AGAIN:
            goto resend;
        case R_FILEERR:
            return E_GENERIC;
        default:
            return E_NODISK;
        }
        vmsfs_memcpyl(out, p + RECV_BLOCK, dr->media->rdBytes);
        out += dr->media->rdBytes;
    }
    return E_OK;
}

Sint32 vmsio_block_write(Sint32 drive, Sint32 blk, const void *buf)
{
    Sint32 n;
    Sint32 dv;
    Sint32 seq;
    Sint32 phase;
    const Uint8 *in;
    const Dev *d;
    Uint8 *p;
    Drive *dr;
    Uint8 res;
    Sint32 err;
    Sint32 chunk;

    dr = &buVmsDrive[drive];
    if (!vmsio_ismount(drive)) {
        vmsfb_sleep();
        return E_NODISK;
    }
    dv = devOf[drive];
    (void)kdGetDevice(dv);
    in = buf;
    chunk = dr->media->wrBytes;
    for (n = 0, phase = 0; n < dr->media->wrPhases; n++, phase++) {
    resend:
        for (;;) {
            if (kdIsChanged(dv)) {
                return E_SWAPPED;
            }
            seq = kdSetBlockWrite(dv, F_STORAGE, 0, phase, blk, in, chunk / 4);
            if (seq >= 0) {
                break;
            }
            vmsfb_sleep();
        }
        for (;;) {
            if (kdGetStatus(dv, seq)) {
                break;
            }
            vmsfb_sleep();
        }
        d = kdGetDevice(dv);
        if (kdIsChanged(dv)) {
            return E_SWAPPED;
        }
        p = d->recv;
        switch (d->response) {
        case R_REPLY:
            break;
        case R_AGAIN:
            goto resend;
        default:
            return E_NODISK;
        }
        in += chunk;
    }
    /* Ask the card whether the whole block was committed. */
verify:
    for (;;) {
        if (kdIsChanged(dv)) {
            return E_SWAPPED;
        }
        seq = kdSetGetLastError(dv, F_STORAGE, 0, phase, blk);
        if (seq >= 0) {
            break;
        }
        vmsfb_sleep();
    }
    do {
        if (kdGetStatus(dv, seq)) {
            break;
        }
        vmsfb_sleep();
    } while (1);
    d = kdGetDevice(dv);
    if (kdIsChanged(dv)) {
        return E_SWAPPED;
    }
    if (vmsio_sim_error) {
        if (!vmsio_sim_error(drive, blk, &res, &err)) {
            res = d->response;
            err = d->err;
        }
    } else {
        res = d->response;
        err = d->err;
    }
    switch (res) {
    case R_REPLY:
        return E_OK;
    case R_AGAIN:
        goto verify;
    case R_FILEERR:
        return E_WRITE;
    default:
        return E_NODISK;
    }
}

/* Compares two 512-byte buffers: 0 if they are equal, -1 if they differ. */
Sint32 vmsfs_memcmp(const void *a, const void *b)
{
    int k;
    int diff;

    diff = 0;
    for (k = 0; k < 512; k++, a = (const Uint8 *)a + 1, b = (const Uint8 *)b + 1) {
        if (*(const Uint8 *)a != *(const Uint8 *)b) {
            diff = -1;
        }
    }
    return diff;
}

Sint32 vmsio_isready(Sint32 drive)
{
    Sint32 dv = devOf[drive];
    const Dev *d = kdGetDevice(dv);
    const DevInfo *di = kdGetDeviceInfo(dv);

    if (!d->on || !(di->function & F_STORAGE)) {
        return 0;
    }
    return 1;
}

/* True while the card seen by the last media-info call is still in place. */
Sint32 vmsio_ismount(Sint32 drive)
{
    Sint32 dv;
    const Dev *d;
    const DevInfo *di;

    dv = devOf[drive];
    d = kdGetDevice(dv);
    di = kdGetDeviceInfo(dv);
    if (!d->on) {
        return 0;
    }
    if (kdIsChanged(dv)) {
        return 0;
    }
    if (!(di->function & F_STORAGE)) {
        return 0;
    }
    return 1;
}
