/* Shinobi vms_rw: card calls of vmsio wrapped in a retry loop with progress reports. */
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
/* vmsio's answer when the card was swapped under a call */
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


extern Sint32 vmsio_get_media_info(Sint32 drive, Media *m);
extern Sint32 vmsio_block_read(Sint32 drive, Sint32 blk, void *buf);
extern Sint32 vmsio_block_write(Sint32 drive, Sint32 blk, const void *buf);
extern Drive buVmsDrive[];
extern Cmd buVmsCmd[DRIVES];
extern void vmsfs_c_progress(Sint32 drive, Sint32 op, Sint32 n, Sint32 max);

/* Nonzero: a swapped card ends the call at once. */
const Sint32 _vmsfs_strictCheck = 1;
/* Extra tries after the first; -1 retries forever. */
Sint32 _vmsfs_retryCount;

/* Each failed try widens the progress range by one step. */
#define TRY_LOOP(call)                                                       \
    n = _vmsfs_retryCount;                                                   \
    do {                                                                     \
        rc = call;                                                           \
        if (rc == E_OK) {                                                    \
            break;                                                           \
        }                                                                    \
        if (_vmsfs_strictCheck) {                                            \
            if (rc == E_SWAPPED) {                                           \
                return E_NODISK;                                             \
            }                                                                \
        }                                                                    \
        d = &buVmsDrive[drive];                                              \
        d->steps++;                                                          \
    } while (n-- != 0 || _vmsfs_retryCount == -1);                           \
    d = &buVmsDrive[drive];                                                  \
    c = &buVmsCmd[drive];                                                    \
    vmsfs_c_progress(drive, c->op, d->step++, d->steps);

Sint32 vmsfs_setretry(Sint32 count)
{
    return _vmsfs_retryCount = count;
}

Sint32 vmsfs_mediainfo_retry(Sint32 drive, Media *m)
{
    Sint32 rc;
    Sint32 n;
    Drive *d;
    Cmd *c;

    TRY_LOOP(vmsio_get_media_info(drive, m))
    switch (rc) {
    case E_OK:
        return E_OK;
    case E_NODISK:
        return E_NODISK;
    default:
        return E_GENERIC;
    }
}

Sint32 vmsfs_read_retry(Sint32 drive, Sint32 blk, void *buf)
{
    Sint32 rc;
    Sint32 n;
    Drive *d;
    Cmd *c;

    TRY_LOOP(vmsio_block_read(drive, blk, buf))
    switch (rc) {
    case E_OK:
        return E_OK;
    case E_NODISK:
        return E_NODISK;
    default:
        return E_GENERIC;
    }
}

Sint32 vmsfs_write_retry(Sint32 drive, Sint32 blk, const void *buf)
{
    Sint32 rc;
    Sint32 n;
    Drive *d;
    Cmd *c;

    TRY_LOOP(vmsio_block_write(drive, blk, buf))
    switch (rc) {
    case E_OK:
        return E_OK;
    case E_NODISK:
        return E_NODISK;
    case E_WRITE:
        return E_WRITE;
    default:
        return E_GENERIC;
    }
}
