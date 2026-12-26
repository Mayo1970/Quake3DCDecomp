/* Shinobi vmsphys: the VMU file system over cached system block, FAT and directory. */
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


#ifdef __GNUC__
/* Host build only: DC vsprintf's va_list is a char *; the library keeps unused arguments and stores. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#pragma GCC diagnostic ignored "-Wunused-parameter"
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#endif
/* SHC's stdarg.h is unavailable; this reproduces its va_start for one named argument. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)
#define BLK 512
#define GAP 32
/* FAT words: free, end of chain, bad block. */
#define FAT_FREE 0xfffc
#define FAT_END 0xfffa
#define FAT_BAD 0xffff
#define NONE 0xffff
/* Directory entry types. */
#define T_FILE 0x33
#define T_EXEC 0xcc
/* Byte offsets in the system block. */
#define S_VOL 16
#define S_TIME 48
#define S_LAST 64
#define S_PART 66
#define S_SYS 68
#define S_FAT 70
#define S_FATN 72
#define S_DIR 74
#define S_DIRN 76
#define S_ICON 78
#define S_SPARE 80
#define S_SPAREN 82
#define S_EXEC 84
#define S_EXECN 86
/* A formatted card has this byte in the FORMAT_MARK_LEN bytes at the start of the system block. */
#define FORMAT_MARK 0x55
#define FORMAT_MARK_LEN 16
/* Byte offsets in a 32-byte directory entry. */
#define D_COPY 1
#define D_FIRST 2
#define D_NAME 4
#define D_TIME 16
#define D_SIZE 24
#define D_HDR 26
#define ENTRY 32

typedef File *FILEP;

/* Directory entry as stored on the card. */
typedef struct {
    Uint8 type;
    Uint8 copy;
    Uint16 first;
    char name[12];
    Uint8 time[8];
    Uint16 blocks;
    Uint16 hdr;
    Uint8 rsv[4];
} Raw;

/* Directory entry unpacked to host order; name has room for 16 so time lands at offset 32. */
typedef struct {
    Sint32 rsv;
    Sint32 type;
    Uint16 hdr;
    Uint8 copy;
    Sint32 first;
    char name[16];
    Uint8 time[8];
    Sint32 blocks;
} Ent;

extern void *memset(void *d, int c, unsigned long n);
extern void *memcpy(void *d, const void *s, unsigned long n);
extern int vsprintf(char *buf, const char *fmt, char *ap);
extern Uint16 vmsfs_getword_big(void *buf, Sint32 ofs);
extern Uint16 vmsfs_getword_little(void *buf, Sint32 ofs);
extern void vmsfs_setword_big(void *buf, Sint32 ofs, Uint16 v);
extern void vmsfs_setword_little(void *buf, Sint32 ofs, Uint16 v);
extern Cmd buVmsCmd[DRIVES];
extern void vmsfs_c_progress(Sint32 drive, Sint32 op, Sint32 n, Sint32 max);
extern Sint32 vmsfs_setretry(Sint32 n);
extern Sint32 vmsfs_mediainfo_retry(Sint32 drive, Media *m);
extern Sint32 vmsfs_read_retry(Sint32 drive, Sint32 blk, void *buf);
extern Sint32 vmsfs_write_retry(Sint32 drive, Sint32 blk, const void *buf);
extern void vmsio_init(void);
extern void vmsio_exit(void);
extern Sint32 vmsio_block_read(Sint32 drive, Sint32 blk, void *buf);
extern Sint32 vmsio_isready(Sint32 drive);
extern Sint32 vmsio_ismount(Sint32 drive);
extern Sint32 vmsfs_memcmp(const void *a, const void *b);
extern Sint32 buIsFormat(Sint32 drive);

Sint32 vmsfs_init_work_new(Sint32 cap, Sint32 mask, Uint8 *work);
Sint32 vmsfs_init_work_normal(Sint32 cap, Sint32 mask, Uint8 *work);
Sint32 vmsfs_mount2(Sint32 drive);
Sint32 vmsfs_unmount(Sint32 drive);
Sint32 vmsfs_sysdiskfree(Sint32 drive);
Sint32 vmsfs_fclose(FILEP f, Sint32 report);
Sint32 vmsfs_fwrite1(FILEP f, const void *buf);
Sint32 vmsfs_xwrite1(FILEP f, const void *buf);
Sint32 vmsfs_fread1(FILEP f, void *buf);
Sint32 vmsfs_fcreate(Sint32 drive, const char *name, BuTime *t, FILEP *out);
Sint32 vmsfs_xcreate(Sint32 drive, const char *name, BuTime *t, FILEP *out);
Sint32 vmsfs_fopen(Sint32 drive, const char *name, FILEP *out);
Sint32 vmsfs_fsetparam(FILEP f, Uint16 hdr, Uint8 copy);
Sint32 vmsfs_diskfree(Sint32 drive, Sint32 type);
Sint32 vmsfs_save_file_verify(Sint32 drive, const char *name, const void *buf, Uint32 n, BuTime *t, Sint32 flag);
Sint32 vmsfs_save_exec_file_verify(Sint32 drive, const char *name, const void *buf, Uint32 n, BuTime *t,
                                   Sint32 flag);
Sint32 vmsfs_scanfile(Sint32 drive, const char *name, Uint16 *chain);

static Sint32 fatFindHigh(Sint32 drive, Uint16 w);
static Sint32 fatFindRange(Sint32 drive, Uint16 w, Sint32 lo, Sint32 hi);
static Sint32 dropFile(Sint32 drive, const char *name);
static Sint32 lowestUsed(Sint32 drive);
static Sint32 highestFree(Sint32 drive, Sint32 floor);
static Uint8 *entryAt(Sint32 drive, Sint32 blk);
static Sint32 linksOk(Sint32 drive);
static Sint32 dirLoad(Sint32 drive);
static Sint32 dirRechain(Sint32 drive);
static Sint32 dirFlush(Sint32 drive);
static Sint32 nameLen(const char *s);
static Sint32 nameEq(const char *a, const char *b);
static void entGet(Uint8 *raw, Ent *e);
static Sint32 findName(Sint32 drive, const char *name, Ent *e);
static Sint32 findExec(Sint32 drive, Ent *e);
static Sint32 freeSlot(Sint32 drive);
static Sint32 sysLoad(Sint32 drive);
static Sint32 sysSave(Sint32 drive);
static Sint32 fatLoad(Sint32 drive);
static Sint32 fatWriteAll(Sint32 drive);
static Sint32 fatRoom(Sint32 drive);
static Sint32 fatSave(Sint32 drive);
static Sint32 fatFindUser(Sint32 drive, Uint16 w);
static Sint32 claimHeads(Sint32 drive);
static Sint32 unowned(Sint32 drive, Uint16 blk);
static void fatPut(Sint32 drive, Sint32 blk, Uint16 w);
static Uint16 fatGet(Sint32 drive, Sint32 blk);
static Sint32 cachesLoad(Sint32 drive);
static Uint8 *slotAt(Sint32 drive, Sint32 slot);
static void slotDirty(Sint32 drive, Sint32 slot);
static FILEP fileNew(Sint32 drive);
static void fileFree(FILEP f);
static Sint32 nameCheck(Sint32 drive, const char *name);
static Sint32 chainCheck(Sint32 drive, const char *name);
static Uint8 bcdOf(Uint32 v);
static Uint32 bcdVal(Uint32 v);
static void timePack(Uint8 *bcd, const BuTime *t);
static void timeUnpack(BuTime *t, Uint8 *bcd);
static Sint32 mediaOk(Drive *dr);

void (*_vmsfs_dbg_out)(const char *s) = NULL;
/* FAT and directory blocks cached per drive, by card size index. */
Sint32 buCapsFats[4] = {1, 2, 4, 8};
Sint32 buCapsDirs[4] = {13, 30, 60, 113};
/* Progress maximum for vmsfs_c_progress, by card size index and operation code. */
Sint32 buProgMaxTbl[4][20] = {
    {0, 17, 0, 285, 2, 0, 0, 2, 2, 0, 2, 0, 2, 2, 0, 256, 256, 2, 0, 0},
    {0, 30, 0, 570, 3, 0, 0, 3, 2, 0, 2, 0, 3, 3, 0, 512, 512, 2, 0, 0},
    {0, 57, 0, 1140, 2, 0, 0, 5, 2, 0, 2, 0, 5, 5, 0, 1024, 1024, 2, 0, 0},
    {0, 124, 0, 2295, 9, 0, 0, 9, 2, 0, 9, 0, 9, 9, 0, 2048, 2048, 9, 0, 0},
};
/* Library switch, off: skip entry heads in free counts. */
const Sint32 buRealFree = 0;
/* Library switch, off: let setattr write hdr. */
const Sint32 buEnableHeaderOffset = 0;
/* Weekday maps: BuTime counts from Sunday, the card from Monday; index 7, no weekday, gives 0xff. */
static const Uint8 wdayToCard[8] = {6, 0, 1, 2, 3, 4, 5, 0xff};
static const Uint8 wdayFromCard[8] = {1, 2, 3, 4, 5, 6, 0, 0xff};

/* bss follows first declaration order, so these stay in this order. */
Ctx buVmsContext;
Ctx *_vm;
Drive buVmsDrive[DRIVES];
/* Set when the last cache load failed with a generic error; the card then reads as unformatted. */
Sint32 buIllegalFormat[DRIVES];
#define VERIFY_BYTES 2048
/* Read-back area for verified saves, VERIFY_BYTES per drive. */
Uint8 _vms_verify_buf[DRIVES * VERIFY_BYTES];
static Media mediaTab[DRIVES];
static File fileTab[8];
static Sint32 fileMax;
static Sint32 lastErr;
static Sint32 nDrives;
static Uint8 zeroBlk[DRIVES * BLK];
static char dpfBuf[512];
static Uint8 probeBlk[BLK];

void vmsfs_dpf(const char *fmt, ...)
{
    char *ap;

    VA_START(ap, fmt);
    vsprintf(dpfBuf, fmt, ap);
    if (_vmsfs_dbg_out != NULL) {
        _vmsfs_dbg_out(dpfBuf);
    }
}

void vmsfs_setdevicetype(Sint32 type)
{
    type &= 1;
    _vm->devType = type;
    if (type == 1) {
        _vm->getw = vmsfs_getword_big;
        _vm->setw = vmsfs_setword_big;
    } else {
        _vm->getw = vmsfs_getword_little;
        _vm->setw = vmsfs_setword_little;
    }
}

Sint32 vmsfs_init(Sint32 cap, Sint32 mask, void *work)
{
    Sint32 k;
    Sint32 bit;

    _vm = &buVmsContext;
    for (k = 0; k < DRIVES; k++) {
        buIllegalFormat[k] = 0;
    }
    memset(&buVmsContext, 0, sizeof(buVmsContext));
    memset(buVmsDrive, 0, sizeof(buVmsDrive));
    vmsfs_setdevicetype(0);
    nDrives = 0;
    for (k = 0, bit = 1; k < DRIVES; k++, bit <<= 1) {
        if (mask & bit) {
            nDrives++;
        }
    }
    if (work != NULL) {
        vmsfs_init_work_normal(cap, mask, work);
        _vm->dynWork = 0;
    } else {
        vmsfs_init_work_new(cap, mask, work);
        _vm->dynWork = 1;
    }
    fileMax = 8;
    lastErr = 0;
    vmsfs_setretry(10);
    memset(fileTab, 0, fileMax * sizeof(File));
    vmsio_init();
    return E_OK;
}

/* Capacity codes are the blocks a drive caches: 15, 33, 65 or 122. */
Sint32 vmsfs_init_work_new(Sint32 cap, Sint32 mask, Uint8 *work)
{
    switch (cap) {
    case 15:
        _vm->cap = 0;
        break;
    case 33:
        _vm->cap = 1;
        break;
    case 65:
        _vm->cap = 2;
        break;
    case 122:
        _vm->cap = 3;
        break;
    default:
        return E_PARAM;
    }
    return E_OK;
}

/* Split work into cap * BLK + GAP bytes per drive in mask: gap, system block, FAT, then directory. */
Sint32 vmsfs_init_work_normal(Sint32 cap, Sint32 mask, Uint8 *work)
{
    Sint32 k;
    Sint32 bit;
    Sint32 nFat;
    Sint32 nDir;
    Sint32 step;
    Sint32 dirAt;
    Drive *dr = buVmsDrive;
    Uint8 *at;

    switch (cap) {
    case 15:
        _vm->cap = 0;
        nFat = buCapsFats[0];
        nDir = buCapsDirs[0];
        break;
    case 33:
        _vm->cap = 1;
        nFat = buCapsFats[1];
        nDir = buCapsDirs[1];
        break;
    case 65:
        _vm->cap = 2;
        nFat = buCapsFats[2];
        nDir = buCapsDirs[2];
        break;
    case 122:
        _vm->cap = 3;
        nFat = buCapsFats[3];
        nDir = buCapsDirs[3];
        break;
    default:
        return E_PARAM;
    }
    at = work;
    step = cap * BLK + GAP;
    k = 0;
    bit = 1;
    for (dirAt = (nFat + 1) * BLK; k < DRIVES; k++, bit <<= 1, dr++) {
        if (!(mask & bit)) {
            continue;
        }
        dr->hasWork = 1;
        dr->no = k;
        dr->media = &mediaTab[k];
        dr->sysOk = 0;
        dr->fatOk = 0;
        dr->dirOk = 0;
        dr->work = at;
        dr->sys = at + GAP;
        dr->fat = at + GAP + BLK;
        dr->dir = at + dirAt + GAP;
        dr->mounted = 0;
        dr->ready = 0;
        dr->sysN = 1;
        dr->fatN = nFat;
        dr->dirN = nDir;
        dr->gap = GAP;
        memset(dr->fatDirty, 0, sizeof(dr->fatDirty));
        memset(dr->dirDirty, 0, sizeof(dr->dirDirty));
        /* Tag each region's head so a dump shows the layout. */
        memset(dr->work, 'G', GAP);
        memset(dr->sys, 'S', GAP);
        memset(dr->fat, 'F', GAP);
        memset(dr->dir, 'D', GAP);
        at += step;
    }
    return E_OK;
}

Sint32 vmsfs_resetwork(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];

    memset(dr, 0, sizeof(Drive));
    dr->media = &mediaTab[drive];
    return E_OK;
}

Sint32 vmsfs_setwork(Sint32 drive, void *mem, Sint32 bytes)
{
    Drive *dr;
    Sint32 nFat;
    Sint32 nDir;
    Sint32 need;
    Sint32 cap;

    if (_vm->dynWork == 0 || mem == NULL) {
        return E_PARAM;
    }
    dr = &buVmsDrive[drive];
    cap = dr->cap;
    switch (cap) {
    case 0:
        nFat = buCapsFats[0];
        nDir = buCapsDirs[0];
        break;
    case 1:
        nFat = buCapsFats[1];
        nDir = buCapsDirs[1];
        break;
    case 2:
        nFat = buCapsFats[2];
        nDir = buCapsDirs[2];
        break;
    case 3:
        nFat = buCapsFats[3];
        nDir = buCapsDirs[3];
        break;
    default:
        return E_PARAM;
    }
    need = (nFat + nDir + 1) * BLK + GAP;
    if (need > bytes) {
        return E_PARAM;
    }
    dr->hasWork = 1;
    dr->no = drive;
    dr->media = &mediaTab[drive];
    dr->sysOk = 0;
    dr->fatOk = 0;
    dr->dirOk = 0;
    dr->work = mem;
    dr->sys = (Uint8 *)mem + GAP;
    dr->fat = (Uint8 *)mem + GAP + BLK;
    dr->dir = (Uint8 *)mem + (nFat + 1) * BLK + GAP;
    dr->sysN = 1;
    dr->fatN = nFat;
    dr->dirN = nDir;
    dr->gap = GAP;
    memset(dr->fatDirty, 0, sizeof(dr->fatDirty));
    memset(dr->dirDirty, 0, sizeof(dr->dirDirty));
    memset(dr->work, 'G', GAP);
    memset(dr->sys, 'S', GAP);
    memset(dr->fat, 'F', GAP);
    memset(dr->dir, 'D', GAP);
    dr->media->userBlocks = dr->media->spareBlock;
    dr->mounted = 1;
    dr->ready = 1;
    return E_OK;
}

Sint32 vmsfs_exit(void)
{
    memset(buVmsDrive, 0, sizeof(buVmsDrive));
    vmsio_exit();
    return E_OK;
}

Uint32 vmsfs_isready(void)
{
    Sint32 k;
    Uint32 bit;
    Uint32 got;

    got = 0;
    for (k = 0, bit = 1; k < DRIVES; k++, bit <<= 1) {
        if (vmsio_isready(k)) {
            got |= bit;
        }
    }
    return got;
}

Sint32 vmsfs_ismount(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];

    if (vmsio_ismount(drive) && dr->mounted) {
        return 1;
    }
    return 0;
}

Sint32 vmsfs_mount(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Cmd *c;

    if (_vm->dynWork == 1) {
        return vmsfs_mount2(drive);
    }
    if (!buVmsDrive[drive].hasWork) {
        return E_NODISK;
    }
    dr->step = 1;
    dr->steps = buProgMaxTbl[dr->cap][1];
    c = &buVmsCmd[drive];
    vmsfs_c_progress(drive, c->op, dr->step++, dr->steps);
    if (vmsfs_mediainfo_retry(drive, dr->media) < 0) {
        dr->ready = 0;
        dr->mounted = 0;
        return E_NODISK;
    } else if (mediaOk(dr) < 0) {
        return E_UNKNOWN;
    }
    dr->media->userBlocks = dr->media->spareBlock;
    dr->ready = 1;
    dr->mounted = 1;
    dr->sysOk = 0;
    dr->fatOk = 0;
    dr->dirOk = 0;
    return cachesLoad(drive);
}

/* Identify the card and read block 0 without mounting; returns its capacity code or an E_ error. */
Sint32 vmsfs_connect(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Cmd *c;

    dr->media = &mediaTab[drive];
    dr->step = 1;
    dr->steps = buProgMaxTbl[dr->cap][0x12];
    c = &buVmsCmd[drive];
    vmsfs_c_progress(drive, c->op, dr->step++, dr->steps);
    if (vmsfs_mediainfo_retry(drive, dr->media) < 0) {
        dr->ready = 0;
        dr->mounted = 0;
        return E_NODISK;
    } else if (mediaOk(dr) < 0) {
        return E_UNKNOWN;
    }
    dr->media->userBlocks = dr->media->spareBlock;
    if (vmsio_block_read(drive, 0, probeBlk) < 0) {
        return E_NODISK;
    }
    dr->ready = 1;
    dr->sysOk = 0;
    dr->fatOk = 0;
    dr->dirOk = 0;
    switch (dr->cap) {
    case 0:
        return 15;
    case 1:
        return 33;
    case 2:
        return 65;
    case 3:
        return 122;
    }
    return E_UNKNOWN;
}

Sint32 vmsfs_mount2(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Cmd *c;

    if (!buVmsDrive[drive].hasWork) {
        return E_NODISK;
    }
    dr->step = 1;
    dr->steps = buProgMaxTbl[dr->cap][1];
    c = &buVmsCmd[drive];
    vmsfs_c_progress(drive, c->op, dr->step++, dr->steps);
    return cachesLoad(drive);
}

Sint32 vmsfs_unmount(Sint32 drive)
{
    if (!buVmsDrive[drive].hasWork) {
        return E_NODISK;
    }
    buVmsDrive[drive].ready = 0;
    buVmsDrive[drive].mounted = 0;
    buVmsDrive[drive].sysOk = 0;
    buVmsDrive[drive].fatOk = 0;
    buVmsDrive[drive].dirOk = 0;
    buVmsDrive[drive].cap = 0;
    return E_OK;
}

Sint32 vmsfs_fgetinfo(Sint32 drive, const char *name, BuFileInfo *fi)
{
    Drive *dr = &buVmsDrive[drive];
    Ent e;
    Sint32 rc;

    if (!buVmsDrive[drive].hasWork) {
        return E_NODISK;
    }
    if (!vmsio_isready(drive)) {
        vmsfs_unmount(drive);
        return E_NODISK;
    }
    if (!vmsio_ismount(drive)) {
        return E_NODISK;
    }
    if (!buVmsDrive[drive].mounted) {
        return E_NODISK;
    }
    if (buIsFormat(drive) < 0) {
        return E_UNFORMAT;
    }
    rc = findName(drive, name, &e);
    if (rc < 0) {
        return E_NOTFOUND;
    }
    fi->bytes = e.blocks * (dr->media->lastByte + 1);
    fi->blocks = e.blocks;
    fi->type = e.type;
    fi->copy = e.copy;
    fi->hdr = e.hdr;
    if (e.type == T_EXEC) {
        fi->type = 1;
    } else {
        fi->type = 0;
    }
    timeUnpack(&fi->time, e.time);
    return E_OK;
}

/* Return an error from the enclosing function unless the card is present, still the mounted one,
   and formatted. An absent card is unmounted first. */
#define READY(drive)                          \
    if (!vmsio_isready(drive)) {              \
        vmsfs_unmount(drive);                 \
        return E_NODISK;                      \
    }                                         \
    if (!vmsio_ismount(drive)) {              \
        return E_NODISK;                      \
    }                                         \
    if (!buVmsDrive[drive].mounted) {         \
        return E_NODISK;                      \
    }                                         \
    if (buIsFormat(drive) < 0) {              \
        return E_UNFORMAT;                    \
    }

#define GUARD(drive)                          \
    if (!buVmsDrive[drive].hasWork) {         \
        return E_NODISK;                      \
    }                                         \
    READY(drive)

/* Zero the system block on the card first, then build the new layout in the caches. The FAT is
   saved next and the system block last; an error return in between leaves that block zeroed. */
Sint32 vmsfs_format(Sint32 drive, const Uint8 *vol, Sint32 icon, const BuTime *t, Sint32 erase)
{
    Sint32 k;
    Sint32 rc;
    Sint32 user;
    Sint32 dirN;
    Sint32 dirB;
    Sint32 fatB;
    Uint8 *zero;
    const Uint8 *src;
    Uint8 bcd[8];
    Drive *dr = &buVmsDrive[drive];

    if (!buVmsDrive[drive].hasWork) {
        return E_NODISK;
    }
    if (erase) {
        dr->step = 1;
        dr->steps = buProgMaxTbl[dr->cap][3];
    } else {
        dr->step = 1;
        dr->steps = buProgMaxTbl[dr->cap][3] / 10;
    }
    if (!vmsio_ismount(drive)) {
        return E_NODISK;
    }
    if (!buVmsDrive[drive].mounted) {
        return E_NODISK;
    }
    zero = zeroBlk + drive * BLK;
    memset(dr->sys, 0, BLK);
    rc = vmsfs_write_retry(drive, dr->media->sysBlock, dr->sys);
    if (rc < 0) {
        if (rc == E_WRITE) {
            return E_ILLEGAL;
        } else {
            return E_NODISK;
        }
    }
    if (vmsfs_mediainfo_retry(drive, dr->media) < 0) {
        return E_NODISK;
    } else if (mediaOk(dr) < 0) {
        return E_UNKNOWN;
    }
    dr->media->userBlocks = dr->media->spareBlock;
    memset(dr->sys, 0, BLK);
    memset(dr->sys + S_VOL, ' ', 32);
    src = vol;
    for (k = 0; k < 32; k++, src++) {
        dr->sys[k + S_VOL] = *src;
    }
    timePack(bcd, t);
    for (k = 0; k < 8; k++) {
        dr->sys[k + S_TIME] = bcd[k];
    }
    fatB = dr->media->fatBlock;
    dirB = dr->media->dirBlock;
    _vm->setw(dr->sys, S_PART, dr->media->partition);
    dr->sys[S_ICON] = icon;
    dr->sys[S_ICON + 1] = 0;
    _vm->setw(dr->sys, S_LAST, dr->media->lastBlock);
    _vm->setw(dr->sys, S_DIR, dirB);
    _vm->setw(dr->sys, S_FAT, fatB);
    _vm->setw(dr->sys, S_DIRN, dr->media->dirSize);
    _vm->setw(dr->sys, S_FATN, dr->media->fatSize);
    _vm->setw(dr->sys, S_SPARE, dr->media->spareBlock);
    _vm->setw(dr->sys, S_SPAREN, dr->media->spareSize);
    _vm->setw(dr->sys, S_EXEC, dr->media->execBlock);
    _vm->setw(dr->sys, S_EXECN, dr->media->execSize);
    _vm->setw(dr->sys, S_SYS, dr->media->lastBlock);
    memset(zero, 0, BLK);
    /* Erase writes zeros below the system block; failed writes become bad blocks. */
    for (k = 0; k < dr->media->lastBlock; k++) {
        if (erase) {
            rc = vmsfs_write_retry(drive, k, zero);
        } else {
            rc = E_OK;
        }
        switch (rc) {
        case E_NODISK:
            return E_NODISK;
        case E_WRITE:
            fatPut(drive, k, FAT_BAD);
            break;
        default:
            fatPut(drive, k, FAT_FREE);
        }
    }
    user = dr->media->userBlocks;
    dirN = dr->media->dirSize;
    memset(dr->dir, 0, dirN * BLK);
    dirRechain(drive);
    fatPut(drive, dr->media->sysBlock, FAT_END);
    for (k = 0; k < dr->media->fatSize; k++) {
        fatPut(drive, dr->media->fatBlock + k, FAT_END);
    }
    /* The library repeats the same marks once more as a goto loop. */
    fatPut(drive, dr->media->sysBlock, FAT_END);
    k = 0;
    goto again;
mark:
    fatPut(drive, dr->media->fatBlock + k, FAT_END);
    k++;
again:
    if (k < dr->media->fatSize) {
        goto mark;
    }
    fatSave(drive);
    /* The format mark is cleared from the cache after this write; the reload reads it from the card. */
    memset(dr->sys, FORMAT_MARK, FORMAT_MARK_LEN);
    sysSave(drive);
    memset(dr->sys, 0, 16);
    dr->fatOk = 0;
    dr->dirOk = 0;
    dr->sysOk = 0;
    return cachesLoad(drive);
}

/* Highest directory block with FAT word w, else highest such spare block, else -1. A match at
   block 0 doesn't count. */
static Sint32 fatFindHigh(Sint32 drive, Uint16 w)
{
    Sint32 lo;
    Sint32 hi;
    Sint32 hit;
    Drive *dr = &buVmsDrive[drive];

    lo = dr->media->sysBlock - dr->media->fatSize - dr->media->dirSize;
    hi = dr->media->sysBlock - dr->media->fatSize - 1;
    if ((hit = fatFindRange(drive, w, lo, hi)) > 0) {
        return hit;
    }
    lo = dr->media->spareBlock;
    hi = dr->media->spareBlock + dr->media->spareSize - 1;
    if ((hit = fatFindRange(drive, w, lo, hi)) > 0) {
        return hit;
    }
    return -1;
}

static Sint32 fatFindRange(Sint32 drive, Uint16 w, Sint32 lo, Sint32 hi)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 k;

    for (k = hi; k >= lo; k--) {
        if (_vm->getw(dr->fat, k * 2) == w) {
            return k;
        }
    }
    return -1;
}

Sint32 vmsfs_getinfo(Sint32 drive, BuDiskInfo *di)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 k;
    Sint32 n;
    Uint8 bcd[8];

    GUARD(drive)
    for (k = 0; k < 32; k++) {
        di->volume[k] = dr->sys[k + S_VOL];
    }
    n = k;
    for (k = 0; k < 8; k++) {
        bcd[k] = dr->sys[S_TIME + k];
    }
    timeUnpack(&di->time, bcd);
    di->blocks = dr->media->lastBlock + 1;
    di->userBlocks = dr->media->userBlocks;
    di->freeUser = vmsfs_diskfree(drive, 0);
    di->freeBlocks = di->freeUser;
    di->execBlocks = dr->media->execSize;
    di->freeExec = vmsfs_diskfree(drive, 1);
    di->blockSize = dr->media->lastByte + 1;
    di->icon = dr->sys[S_ICON];
    return E_OK;
}

/* Executable room is the free run from block 0; data room is every free user block, or only
   those unowned() accepts when buRealFree is set. */
Sint32 vmsfs_diskfree(Sint32 drive, Sint32 type)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 k;
    Sint32 n;

    GUARD(drive)
    n = 0;
    if (type == 1) {
        for (k = 0; k < dr->media->execSize; k++) {
            if (fatGet(drive, k) != FAT_FREE) {
                break;
            }
        }
        n = k;
    } else if (buRealFree) {
        for (k = 0; k < dr->media->userBlocks; k++) {
            if (fatGet(drive, k) == FAT_FREE && unowned(drive, k) >= 0) {
                n++;
            }
        }
    } else {
        for (k = 0; k < dr->media->userBlocks; k++) {
            if (fatGet(drive, k) == FAT_FREE) {
                n++;
            }
        }
    }
    return n;
}

/* Free words over the whole FAT, system area included. */
Sint32 vmsfs_sysdiskfree(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 k;
    Sint32 n;

    GUARD(drive)
    n = 0;
    for (k = 0; k < dr->media->fatSize * (dr->media->lastByte + 1) / 2; k++) {
        if (fatGet(drive, k) == FAT_FREE) {
            n++;
        }
    }
    return n;
}

/* A missing name also fails the chain check, so this reports E_BROKEN, never E_NOTFOUND. */
Sint32 vmsfs_fopen(Sint32 drive, const char *name, FILEP *out)
{
    FILEP f;
    Ent e;

    *out = NULL;
    GUARD(drive)
    if (nameCheck(drive, name) < 0) {
        return E_NOOPEN;
    }
    if (chainCheck(drive, name) < 0) {
        return E_BROKEN;
    }
    f = fileNew(drive);
    if (f == NULL) {
        return E_NOOPEN;
    }
    lastErr = findName(drive, name, &e);
    if (lastErr < 0) {
        fileFree(f);
        return E_NOTFOUND;
    }
    f->mode = 0;
    f->left = e.blocks;
    f->first = e.first;
    f->next = f->first;
    f->drive = drive;
    f->hdr = e.hdr;
    f->copy = e.copy;
    *out = f;
    return E_OK;
}

/* The executable must start at a free block 0; only one per card. */
Sint32 vmsfs_xcreate(Sint32 drive, const char *name, BuTime *t, FILEP *out)
{
    Drive *dr = &buVmsDrive[drive];
    FILEP f;
    Sint32 slot;
    char *d;
    Ent e;

    *out = NULL;
    GUARD(drive)
    if (dr->media->execSize == 0 || nameCheck(drive, name) < 0) {
        return E_NOCREATE;
    }
    if (findName(drive, name, &e) >= 0) {
        return E_EXIST;
    }
    if (findExec(drive, &e) >= 0) {
        return E_EXECEXIST;
    }
    if (fatGet(drive, 0) != FAT_FREE) {
        return E_NOCREATE;
    }
    slot = freeSlot(drive);
    if (slot < 0) {
        return E_NOCREATE;
    }
    (void)slotAt(drive, slot);
    f = fileNew(drive);
    if (f == NULL) {
        return E_NOOPEN;
    }
    f->type = 1;
    f->mode = 2;
    f->slot = slot;
    f->first = NONE;
    f->done = 0;
    f->drive = drive;
    f->hdr = 1;
    f->copy = 0;
    d = f->name;
    while (*name) {
        *d++ = *name++;
    }
    *d = 0;
    timePack(f->time, t);
    *out = f;
    return E_OK;
}

/* Drops any file of the same name from the caches first, and doesn't restore it if the create
   then fails; the new entry is written on close. */
Sint32 vmsfs_fcreate(Sint32 drive, const char *name, BuTime *t, FILEP *out)
{
    FILEP f;
    Sint32 slot;
    Sint32 rc;
    char *d;
    Ent e;

    *out = NULL;
    GUARD(drive)
    if (nameCheck(drive, name) < 0) {
        return E_NOCREATE;
    }
    if (findName(drive, name, &e) >= 0) {
        if ((rc = dropFile(drive, name)) < 0) {
            return rc;
        }
    }
    slot = freeSlot(drive);
    if (slot < 0) {
        return E_NOCREATE;
    }
    (void)slotAt(drive, slot);
    f = fileNew(drive);
    if (f == NULL) {
        return E_NOOPEN;
    }
    f->type = 0;
    f->mode = 1;
    f->slot = slot;
    f->first = NONE;
    f->done = 0;
    f->drive = drive;
    f->hdr = 0;
    f->copy = 0;
    d = f->name;
    while (*name) {
        *d++ = *name++;
    }
    *d = 0;
    timePack(f->time, t);
    *out = f;
    return E_OK;
}

Sint32 vmsfs_fsetparam(FILEP f, Uint16 hdr, Uint8 copy)
{
    if (f == NULL) {
        return E_PARAM;
    }
    GUARD(f->drive)
    f->hdr = hdr;
    f->copy = copy;
    return E_OK;
}

/* Frees f, even on error. If f was open for writing, first stores its directory entry, then
 * writes the directory and the FAT to the card. */
Sint32 vmsfs_fclose(FILEP f, Sint32 report)
{
    Drive *dr;
    Sint32 drive;
    Sint32 rc;
    Sint32 k;
    Raw *ent;
    Uint8 type;

    if (f == NULL) {
        return E_PARAM;
    }
    rc = E_OK;
    if (!buVmsDrive[f->drive].hasWork) {
        goto out;
    }
    if (!vmsio_ismount(f->drive)) {
        goto out;
    }
    if (!buVmsDrive[f->drive].mounted) {
        goto out;
    }
    if (!vmsio_isready(f->drive)) {
        vmsfs_unmount(f->drive);
        goto out;
    }
    if (buIsFormat(f->drive) < 0) {
        goto out;
    }
    drive = f->drive;
    if (f->mode != 0) {
        if (report) {
            dr = &buVmsDrive[drive];
            dr->step = 1;
            dr->steps = buProgMaxTbl[dr->cap][4];
        }
        ent = (Raw *)slotAt(drive, f->slot);
        if (f->type == 1) {
            type = T_EXEC;
        } else {
            type = T_FILE;
        }
        ent->type = type;
        ent->copy = f->copy;
        _vm->setw(ent, D_FIRST, f->first);
        _vm->setw(ent, D_SIZE, f->done);
        _vm->setw(ent, D_HDR, f->hdr);
        for (k = 0; k < 12; k++) {
            ((Uint8 *)ent)[k + D_NAME] = f->name[k];
        }
        for (k = 0; k < 8; k++) {
            ((Uint8 *)ent)[k + D_TIME] = f->time[k];
        }
        slotDirty(drive, f->slot);
        if ((rc = dirFlush(drive)) < 0) {
            goto out;
        }
        fatSave(drive);
    }
    rc = E_OK;
out:
    fileFree(f);
    return rc;
}

Sint32 vmsfs_fwrite(FILEP f, const void *buf, Sint32 n)
{
    Sint32 (*put)(FILEP, const void *);
    Drive *dr;
    const Uint8 *src;
    Sint32 k;
    Sint32 rc;

    if (f == NULL) {
        return E_PARAM;
    }
    if (!buVmsDrive[f->drive].hasWork) {
        return E_NODISK;
    }
    switch (f->mode) {
    case 1:
        put = vmsfs_fwrite1;
        break;
    case 2:
        put = vmsfs_xwrite1;
        break;
    default:
        return E_DENIED;
    }
    src = buf;
    dr = &buVmsDrive[f->drive];
    dr->step = 1;
    dr->steps = n;
    for (k = 0; k < n; k++) {
        rc = put(f, src);
        if (rc < 0) {
            return rc;
        }
        src += BLK;
    }
    return E_OK;
}

/* A failed write marks its block bad and tries another free one. The library checks only the
 * first failure for E_NODISK; a retry that finds no card marks its block bad too. */
Sint32 vmsfs_fwrite1(FILEP f, const void *buf)
{
    Sint32 drive;
    Sint32 blk;
    Sint32 rc;

    READY(f->drive)
    drive = f->drive;
    blk = claimHeads(drive);
    if (blk < 0) {
        return E_FULL;
    }
    rc = vmsfs_write_retry(drive, blk, buf);
    if (rc < 0) {
        if (rc == E_NODISK) {
            return rc;
        } else {
            do {
                fatPut(drive, blk, FAT_BAD);
                blk = fatFindUser(drive, FAT_FREE);
                if (blk < 0) {
                    return E_FULL;
                }
                rc = vmsfs_write_retry(drive, blk, buf);
            } while (rc != E_OK);
        }
    } else {
    }
    fatPut(drive, blk, FAT_END);
    if (f->first == NONE) {
        f->first = (Sint16)blk;
    } else {
        fatPut(drive, f->prev, blk);
    }
    f->prev = (Sint16)blk;
    f->done++;
    return E_OK;
}

/* Executable blocks are contiguous from 0: block n holds write n, also counted from 0. */
Sint32 vmsfs_xwrite1(FILEP f, const void *buf)
{
    Drive *dr = &buVmsDrive[f->drive];
    Sint32 drive;
    Sint32 blk;
    Sint32 rc;

    READY(f->drive)
    drive = f->drive;
    blk = f->done;
    if (fatGet(drive, blk) != FAT_FREE) {
        return E_FULL;
    }
    if (f->done >= dr->media->execSize) {
        return E_FULL;
    }
    rc = vmsfs_write_retry(drive, blk, buf);
    if (rc < 0) {
        return rc;
    }
    fatPut(drive, blk, FAT_END);
    if (f->first == NONE) {
        f->first = (Sint16)blk;
    } else {
        fatPut(drive, f->prev, blk);
    }
    f->prev = (Sint16)blk;
    f->done++;
    return E_OK;
}

/* n counts blocks of BLK bytes. Reading past the end leaves the rest of buf alone and still
 * returns E_OK. */
Sint32 vmsfs_fread(FILEP f, void *buf, Sint32 n)
{
    Drive *dr;
    Uint8 *dst;
    Sint32 k;
    Sint32 rc;

    if (f == NULL) {
        return E_PARAM;
    }
    if (!buVmsDrive[f->drive].hasWork) {
        return E_NODISK;
    }
    dst = buf;
    dr = &buVmsDrive[f->drive];
    dr->step = 1;
    dr->steps = n;
    for (k = 0; k < n; k++) {
        rc = vmsfs_fread1(f, dst);
        if (rc < 0) {
            return rc;
        }
        dst += BLK;
    }
    return E_OK;
}

/* Reads one block and returns how many are left; 0 also when none was left. A chain that ends early is
   E_GENERIC, or E_BROKEN at a free or bad block; a longer chain isn't reported. */
Sint32 vmsfs_fread1(FILEP f, void *buf)
{
    Sint32 drive;
    Sint32 blk;
    Sint32 rc;

    READY(f->drive)
    drive = f->drive;
    if (f->next == FAT_END) {
        if (f->left != 0) {
            return E_GENERIC;
        }
        return 0;
    }
    if (f->left == 0) {
        return 0;
    }
    if (f->next == FAT_FREE) {
        return E_BROKEN;
    }
    if (f->next == FAT_BAD) {
        return E_BROKEN;
    }
    blk = f->next;
    rc = vmsfs_read_retry(drive, blk, buf);
    if (rc < 0) {
        return rc;
    }
    f->next = fatGet(drive, blk);
    f->left--;
    return f->left;
}

Sint32 vmsfs_fisexist(Sint32 drive, const char *name)
{
    Ent e;

    GUARD(drive)
    if (findName(drive, name, &e) >= 0) {
        return E_OK;
    }
    return E_NOTFOUND;
}

/* Scans one directory slot per user block. name must hold 13 bytes: 12 from the entry and a NUL. */
Sint32 vmsfs_findfirst(Sint32 drive, char *name)
{
    Drive *dr = &buVmsDrive[drive];
    Raw *ent;
    Uint8 type;
    Sint32 hit;
    Sint32 k;

    if (!dr->hasWork) {
        return E_NODISK;
    }
    READY(drive)
    dr->findAt = 0;
    ent = (Raw *)slotAt(drive, 0);
    hit = 0;
    for (k = 0; k < dr->media->userBlocks; k++, ent++) {
        type = ent->type;
        if (type == T_FILE || type == T_EXEC) {
            hit = 1;
            break;
        }
        dr->findAt++;
    }
    if (!hit) {
        return E_NOTFOUND;
    }
    for (k = 0; k < 12; k++) {
        name[k] = ent->name[k];
    }
    name[12] = 0;
    dr->findAt++;
    return E_OK;
}

Sint32 vmsfs_findnext(Sint32 drive, char *name)
{
    Drive *dr = &buVmsDrive[drive];
    Raw *ent;
    Uint8 type;
    Sint32 hit;
    Sint32 k;

    GUARD(drive)
    ent = (Raw *)slotAt(drive, dr->findAt);
    hit = 0;
    for (k = dr->findAt; k < dr->media->userBlocks; k++, ent++) {
        dr->findAt++;
        type = ent->type;
        if (type == T_FILE || type == T_EXEC) {
            hit = 1;
            break;
        }
    }
    if (!hit) {
        return E_NOTFOUND;
    }
    for (k = 0; k < 12; k++) {
        name[k] = ent->name[k];
    }
    name[12] = 0;
    return E_OK;
}

/* Fill the caller's fi from a raw directory entry; reads its dr and overwrites its e. */
#define INFO_FROM(ent)                                         \
    entGet((Uint8 *)(ent), &e);                                \
    fi->bytes = e.blocks * (dr->media->lastByte + 1);          \
    fi->blocks = e.blocks;                                     \
    fi->type = e.type;                                         \
    fi->copy = e.copy;                                         \
    fi->hdr = e.hdr;                                           \
    if (e.type == T_EXEC) {                                    \
        fi->type = 1;                                          \
    } else {                                                   \
        fi->type = 0;                                          \
    }                                                          \
    timeUnpack(&fi->time, e.time);

Sint32 vmsfs_findfirst_ex(Sint32 drive, char *name, BuFileInfo *fi)
{
    Drive *dr = &buVmsDrive[drive];
    Raw *ent;
    Uint8 type;
    Sint32 hit;
    Sint32 k;
    Ent e;

    if (!dr->hasWork) {
        return E_NODISK;
    }
    READY(drive)
    dr->findAt = 0;
    ent = (Raw *)slotAt(drive, 0);
    hit = 0;
    for (k = 0; k < dr->media->userBlocks; k++, ent++) {
        type = ent->type;
        if (type == T_FILE || type == T_EXEC) {
            hit = 1;
            break;
        }
        dr->findAt++;
    }
    if (!hit) {
        return E_NOTFOUND;
    }
    for (k = 0; k < 12; k++) {
        name[k] = ent->name[k];
    }
    name[12] = 0;
    dr->findAt++;
    INFO_FROM(ent)
    return E_OK;
}

Sint32 vmsfs_findnext_ex(Sint32 drive, char *name, BuFileInfo *fi)
{
    Drive *dr = &buVmsDrive[drive];
    Raw *ent;
    Uint8 type;
    Sint32 hit;
    Sint32 k;
    Ent e;

    GUARD(drive)
    ent = (Raw *)slotAt(drive, dr->findAt);
    hit = 0;
    for (k = dr->findAt; k < dr->media->userBlocks; k++, ent++) {
        dr->findAt++;
        type = ent->type;
        if (type == T_FILE || type == T_EXEC) {
            hit = 1;
            break;
        }
    }
    if (!hit) {
        return E_NOTFOUND;
    }
    for (k = 0; k < 12; k++) {
        name[k] = ent->name[k];
    }
    name[12] = 0;
    INFO_FROM(ent)
    return E_OK;
}

/* Clear the entry in the cache; blocks are freed only when the chain checks out. */
static Sint32 dropFile(Sint32 drive, const char *name)
{
    Sint32 slot;
    Uint8 *raw;
    Sint32 k;
    Sint32 blk;
    Sint32 nxt;
    Ent e;

    slot = findName(drive, name, &e);
    if (slot < 0) {
        return E_NOTFOUND;
    }
    raw = slotAt(drive, slot);
    if (chainCheck(drive, name) == E_OK) {
        blk = e.first;
        for (k = 0; k < e.blocks; k++) {
            nxt = fatGet(drive, blk);
            fatPut(drive, blk, FAT_FREE);
            blk = nxt;
        }
    }
    memset(raw, 0, ENTRY);
    slotDirty(drive, slot);
    return E_OK;
}

/* Set the caller's dr to step 1 of the total for operation op. */
#define STEPS(op)                               \
    dr->step = 1;                               \
    dr->steps = buProgMaxTbl[dr->cap][op];

Sint32 vmsfs_fdelete(Sint32 drive, const char *name)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 rc;

    STEPS(7)
    GUARD(drive)
    if (nameCheck(drive, name) < 0) {
        return E_DENIED;
    }
    if ((rc = dropFile(drive, name)) < 0) {
        return rc;
    }
    if ((rc = dirFlush(drive)) < 0) {
        return rc;
    }
    return fatSave(drive);
}

/* If nameCheck rejects any name, returns E_NODELETE and deletes nothing. Otherwise deletes the files
   it finds and returns E_NODELETE if any were missing; an error writing the card takes precedence. */
Sint32 vmsfs_fdelete_ex(Sint32 drive, const char **names, Sint32 n)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 rc;
    Sint32 k;
    Sint32 miss;

    STEPS(0x11)
    GUARD(drive)
    for (k = 0; k < n; k++) {
        if (nameCheck(drive, names[k]) < 0) {
            return E_NODELETE;
        }
    }
    miss = 0;
    for (k = 0; k < n; k++) {
        if ((rc = dropFile(drive, names[k])) < 0) {
            miss = 1;
        }
    }
    if ((rc = dirFlush(drive)) < 0) {
        return rc;
    }
    if ((rc = fatSave(drive)) < 0) {
        return rc;
    }
    if (miss) {
        return E_NODELETE;
    }
    return E_OK;
}

/* The new name takes all 12 bytes; callers pad shorter names with zeros. */
Sint32 vmsfs_frename(Sint32 drive, const char *from, const char *to)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 slot;
    Sint32 k;
    Raw *ent;
    Ent e;

    STEPS(8)
    GUARD(drive)
    if (nameCheck(drive, from) < 0) {
        return E_DENIED;
    }
    slot = findName(drive, from, &e);
    if (slot < 0) {
        return E_NOTFOUND;
    }
    if (findName(drive, to, &e) >= 0) {
        return E_EXIST;
    }
    ent = (Raw *)slotAt(drive, slot);
    for (k = 0; k < 12; k++) {
        ((Uint8 *)ent)[k + D_NAME] = to[k];
    }
    slotDirty(drive, slot);
    return dirFlush(drive);
}

Sint32 vmsfs_fsettime(Sint32 drive, const char *name, const BuTime *t)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 slot;
    Sint32 k;
    Uint8 *raw;
    Uint8 bcd[8];
    Ent e;

    STEPS(10)
    GUARD(drive)
    if (nameCheck(drive, name) < 0) {
        return E_DENIED;
    }
    slot = findName(drive, name, &e);
    if (slot < 0) {
        return E_NOTFOUND;
    }
    raw = slotAt(drive, slot);
    timePack(bcd, t);
    for (k = 0; k < 8; k++) {
        raw[D_TIME + k] = bcd[k];
    }
    slotDirty(drive, slot);
    return dirFlush(drive);
}

Sint32 vmsfs_fgettime(Sint32 drive, const char *name, BuTime *t)
{
    Sint32 slot;
    Sint32 k;
    Uint8 *raw;
    Ent e;
    Uint8 bcd[8];

    GUARD(drive)
    if (nameCheck(drive, name) < 0) {
        return E_DENIED;
    }
    slot = findName(drive, name, &e);
    if (slot < 0) {
        return E_NOTFOUND;
    }
    raw = slotAt(drive, slot);
    for (k = 0; k < 8; k++) {
        bcd[k] = raw[D_TIME + k];
    }
    timeUnpack(t, bcd);
    return E_OK;
}

/* With buEnableHeaderOffset off, only the copy flag changes. */
Sint32 vmsfs_fsetattr(Sint32 drive, const char *name, Uint16 hdr, Uint8 copy)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 slot;
    Uint8 *raw;
    Ent e;

    STEPS(10)
    GUARD(drive)
    if (nameCheck(drive, name) < 0) {
        return E_DENIED;
    }
    slot = findName(drive, name, &e);
    if (slot < 0) {
        return E_NOTFOUND;
    }
    raw = slotAt(drive, slot);
    if (buEnableHeaderOffset) {
        _vm->setw(raw, D_HDR, hdr);
    }
    raw[D_COPY] = copy;
    slotDirty(drive, slot);
    return dirFlush(drive);
}

Sint32 vmsfs_fgetsize(Sint32 drive, const char *name)
{
    Sint32 rc;
    Ent e;

    GUARD(drive)
    if (nameCheck(drive, name) < 0) {
        return E_DENIED;
    }
    rc = findName(drive, name, &e);
    if (rc < 0) {
        return E_NOTFOUND;
    }
    return e.blocks;
}

Sint32 vmsfs_xfind(Sint32 drive, char *name)
{
    Sint32 slot;
    Sint32 k;
    Ent e;

    GUARD(drive)
    slot = findExec(drive, &e);
    if (slot < 0) {
        return E_NOTFOUND;
    }
    for (k = 0; k < 12; k++) {
        name[k] = e.name[k];
    }
    name[12] = 0;
    return E_OK;
}

/* E_OK if the format mark is present and the last cache load flagged no bad format. A missing
   mark also invalidates the cached FAT and directory. */
Sint32 vmsfs_isformat(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 k;

    if (!buVmsDrive[drive].hasWork) {
        return E_NODISK;
    }
    if (!vmsio_isready(drive)) {
        vmsfs_unmount(drive);
        return E_NODISK;
    }
    if (!vmsio_ismount(drive)) {
        return E_NODISK;
    }
    if (!buVmsDrive[drive].mounted) {
        return E_NODISK;
    }
    for (k = 0; k < FORMAT_MARK_LEN; k++) {
        if (dr->sys[k] != FORMAT_MARK) {
            dr->fatOk = 0;
            dr->dirOk = 0;
            return E_UNFORMAT;
        }
    }
    if (buIllegalFormat[drive]) {
        return E_UNFORMAT;
    }
    return E_OK;
}

Sint32 vmsfs_getvolume(Sint32 drive, Uint8 *vol)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 k;

    GUARD(drive)
    for (k = 0; k < 32; k++) {
        *vol++ = dr->sys[k + S_VOL];
    }
    return E_OK;
}

Sint32 vmsfs_setvolume(Sint32 drive, const Uint8 *vol)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 k;

    GUARD(drive)
    for (k = 0; k < 32; k++) {
        dr->sys[k + S_VOL] = 0;
    }
    for (k = 0; k < 32; k++) {
        dr->sys[k + S_VOL] = *vol++;
    }
    return sysSave(drive);
}

Sint32 vmsfs_stat(void)
{
    return 0;
}

static Sint32 lowestUsed(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 k;
    Sint32 w;

    for (k = 0; k < dr->media->userBlocks; k++) {
        w = _vm->getw(dr->fat, k * 2);
        switch (w) {
        case FAT_FREE:
        case FAT_BAD:
            break;
        default:
            return k;
        }
    }
    return -1;
}

static Sint32 highestFree(Sint32 drive, Sint32 floor)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 k;

    for (k = dr->media->userBlocks - 1; k >= floor; k--) {
        if (_vm->getw(dr->fat, k * 2) == FAT_FREE) {
            return k;
        }
    }
    return -1;
}

static Uint8 *entryAt(Sint32 drive, Sint32 blk)
{
    Drive *dr = &buVmsDrive[drive];
    Uint8 *raw;
    Uint8 type;
    Sint32 k;

    raw = dr->dir;
    for (k = 0; k < dr->media->userBlocks; k++, raw += ENTRY) {
        type = *raw;
        if (type != 0) {
            if (_vm->getw(raw, D_FIRST) == blk) {
                return raw;
            }
        }
    }
    return NULL;
}

/* 0 if links from user blocks stay in the user area and all others on the card, else -1. */
static Sint32 linksOk(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 k;
    Sint32 w;

    for (k = 0; k < dr->media->lastBlock + 1; k++) {
        w = fatGet(drive, k);
        switch (w) {
        case FAT_FREE:
        case FAT_BAD:
        case FAT_END:
            break;
        default:
            if (k < dr->media->userBlocks) {
                if (w >= dr->media->userBlocks) {
                    return -1;
                }
            } else {
                if (w >= dr->media->lastBlock + 1) {
                    return -1;
                }
            }
            break;
        }
    }
    return 0;
}

/* Move the lowest used block to the highest free one until no free block lies above it. After a read or write
   error, the moves so far are only in the cached FAT and directory. */
Sint32 vmsfs_xdefrag(Sint32 drive, void *buf)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 src;
    Sint32 dst;
    Sint32 prev;
    Sint32 rc;
    Sint32 k;
    Uint8 *raw;
    char name[13];

    GUARD(drive)
    if (dr->media->execSize == 0) {
        return E_DENIED;
    }
    rc = vmsfs_xfind(drive, name);
    if (rc == E_OK) {
        return E_DENIED;
    }
    if (linksOk(drive) < 0) {
        return E_DENIED;
    }
    for (;;) {
        src = lowestUsed(drive);
        if (src < 0) {
            break;
        }
        dst = highestFree(drive, src + 1);
        if (dst < 0) {
            break;
        }
        rc = vmsfs_read_retry(drive, src, buf);
        if (rc < 0) {
            return rc;
        }
        rc = vmsfs_write_retry(drive, dst, buf);
        if (rc < 0) {
            return rc;
        }
        prev = fatFindUser(drive, src);
        if (prev > 0) {
            fatPut(drive, prev, dst);
        } else {
            /* No predecessor: assume a file starts here; the library does not check for NULL. */
            raw = entryAt(drive, src);
            _vm->setw(raw, D_FIRST, dst);
        }
        fatPut(drive, dst, fatGet(drive, src));
        fatPut(drive, src, FAT_FREE);
    }
    for (k = 0; k < (Sint32)sizeof(dr->dirDirty); k++) {
        dr->dirDirty[k] = 1;
    }
    if ((rc = dirFlush(drive)) >= 0) {
        rc = fatSave(drive);
    }
    return rc;
}

/* Follow the directory chain from dirBlock, at most dirSize blocks. */
static Sint32 dirLoad(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Uint16 blk;
    Uint16 nxt;
    Sint32 n;
    Sint32 k;
    Sint32 rc;

    n = dr->media->dirSize;
    blk = dr->media->dirBlock;
    for (k = 0; k < n; k++) {
        rc = vmsfs_read_retry(drive, blk, dr->dir + k * BLK);
        if (rc < 0) {
            return rc;
        }
        nxt = fatGet(drive, blk);
        if (nxt == FAT_END) {
            break;
        }
        blk = nxt;
    }
    return E_OK;
}

/* Rewrite the whole directory as a fresh chain. A replacement for the first block becomes the head; one for a
   later block is never linked. */
static Sint32 dirRechain(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Uint16 blk;
    Uint16 nxt;
    Uint16 head;
    Sint32 n;
    Sint32 k;
    Sint32 rc;

    head = dr->media->dirBlock;
    n = dr->media->dirSize;
    blk = head;
    /* Release the old chain; after format it is already free, so this stops early. */
    for (k = 0; k < n; k++) {
        nxt = fatGet(drive, blk);
        fatPut(drive, blk, FAT_FREE);
        if (nxt == FAT_END) {
            break;
        }
        if (nxt == FAT_FREE) {
            break;
        }
        blk = nxt;
    }
    blk = head;
    for (k = 0; k < n; k++) {
        for (;;) {
            rc = vmsfs_write_retry(drive, blk, dr->dir + k * BLK);
            if (rc == E_OK) {
                break;
            }
            if (rc == E_NODISK) {
                return rc;
            }
            fatPut(drive, blk, FAT_BAD);
            blk = fatFindHigh(drive, FAT_FREE);
        }
        if (k == 0) {
            head = blk;
        }
        fatPut(drive, blk, FAT_END);
        if (k != n - 1) {
            nxt = fatFindHigh(drive, FAT_FREE);
            fatPut(drive, blk, nxt);
            blk = nxt;
        }
    }
    /* A moved head goes to the system block only; media->dirBlock keeps the old one. */
    if (head != dr->media->dirBlock) {
        _vm->setw(dr->sys, S_DIR, head);
        fatSave(drive);
        sysSave(drive);
    }
    return E_OK;
}

/* Write dirty directory blocks, splicing in a spare for each failed one. */
static Sint32 dirFlush(Sint32 drive)
{
    Sint32 blk;
    Sint32 nxt;
    Sint32 prev;
    Sint32 sub;
    Uint16 head;
    Sint32 k;
    Sint32 rc;
    Sint32 n;
    Sint32 moved;
    Drive *dr = &buVmsDrive[drive];

    head = dr->media->dirBlock;
    n = dr->media->dirSize;
    blk = head;
    moved = 0;
    for (k = 0; k < n; k++) {
        if (dr->dirDirty[k]) {
            while (1) {
                rc = vmsfs_write_retry(drive, blk, dr->dir + k * BLK);
                if (rc == E_OK) {
                    nxt = fatGet(drive, blk);
                    break;
                }
                if (rc == E_NODISK) {
                    return rc;
                }
                moved = 1;
                nxt = fatGet(drive, blk);
                fatPut(drive, blk, FAT_BAD);
                sub = fatFindHigh(drive, FAT_FREE);
                if (sub < 0) {
                    return E_FULL;
                }
                fatPut(drive, sub, nxt);
                if (k == 0) {
                    _vm->setw(dr->sys, S_DIR, sub);
                } else {
                    fatPut(drive, prev, sub);
                }
                /* If sub fails, the library links the next sub from blk, not blk's predecessor. */
                prev = blk;
                blk = sub;
            }
            prev = blk;
            blk = nxt;
            dr->dirDirty[k] = 0;
        } else {
            nxt = fatGet(drive, blk);
            prev = blk;
            blk = nxt;
        }
    }
    if (moved) {
        rc = fatSave(drive);
        if (rc < 0) {
            return rc;
        }
        rc = sysSave(drive);
        if (rc < 0) {
            return rc;
        }
    }
    return E_OK;
}

static Sint32 nameLen(const char *s)
{
    Sint32 n;
    Sint32 k;

    n = 0;
    for (k = 0; k < 12; k++, s++) {
        if (*s == 0) {
            break;
        }
        n++;
    }
    return n;
}

static Sint32 nameEq(const char *a, const char *b)
{
    Sint32 na;
    Sint32 nb;
    Sint32 k;

    na = nameLen(a);
    nb = nameLen(b);
    if (na != nb) {
        return 0;
    }
    for (k = 0; k < na; k++) {
        if (a[k] != b[k]) {
            return 0;
        }
    }
    return 1;
}

static void entGet(Uint8 *raw, Ent *e)
{
    Sint32 k;

    e->type = raw[0];
    for (k = 0; k < 12; k++) {
        e->name[k] = *(raw + D_NAME + k);
    }
    e->name[12] = 0;
    for (k = 0; k < 8; k++) {
        e->time[k] = raw[k + D_TIME];
    }
    e->first = _vm->getw(raw, D_FIRST);
    e->blocks = _vm->getw(raw, D_SIZE);
    e->copy = raw[D_COPY];
    e->hdr = _vm->getw(raw, D_HDR);
}

/* Slot of the named file, or -1; e is filled only on a hit. */
static Sint32 findName(Sint32 drive, const char *name, Ent *e)
{
    Drive *dr = &buVmsDrive[drive];
    Uint8 *raw;
    Uint8 type;
    Sint32 k;

    raw = dr->dir;
    for (k = 0; k < dr->media->userBlocks; k++, raw += ENTRY) {
        type = *raw;
        switch (type) {
        case T_FILE:
        case T_EXEC:
            if (nameEq(name, (char *)raw + D_NAME)) {
                entGet(raw, e);
                return k;
            }
            break;
        case 0:
            break;
        default:
            break;
        }
    }
    return -1;
}

static Sint32 findExec(Sint32 drive, Ent *e)
{
    Drive *dr = &buVmsDrive[drive];
    Uint8 *raw;
    Uint8 type;
    Sint32 k;

    raw = dr->dir;
    for (k = 0; k < dr->media->userBlocks; k++, raw += ENTRY) {
        type = *raw;
        if (type == T_EXEC) {
            entGet(raw, e);
            return k;
        }
    }
    return -1;
}

static Sint32 freeSlot(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Uint8 *raw;
    Uint8 type;
    Sint32 k;

    raw = dr->dir;
    for (k = 0; k < dr->media->userBlocks; k++, raw += ENTRY) {
        type = *raw;
        if (type == 0) {
            return k;
        }
    }
    return -1;
}

static Sint32 sysLoad(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];

    return vmsfs_read_retry(drive, dr->media->sysBlock, dr->sys);
}

static Sint32 sysSave(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];

    return vmsfs_write_retry(drive, dr->media->sysBlock, dr->sys);
}

static Sint32 fatLoad(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 n;
    Sint32 k;
    Sint32 rc;

    n = dr->media->fatSize;
    for (k = 0; k < n; k++) {
        rc = vmsfs_read_retry(drive, dr->media->fatBlock + k, dr->fat + k * BLK);
        if (rc < 0) {
            return rc;
        }
    }
    return E_OK;
}

static Sint32 fatWriteAll(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 n;
    Sint32 k;
    Sint32 rc;

    n = dr->media->fatSize;
    for (k = 0; k < n; k++) {
        rc = vmsfs_write_retry(drive, dr->media->fatBlock + k, dr->fat + k * BLK);
        if (rc < 0) {
            fatPut(drive, dr->media->fatBlock + k, FAT_BAD);
            return rc;
        }
        fatPut(drive, dr->media->fatBlock + k, FAT_END);
    }
    return E_OK;
}

/* Start of the highest free run of fatSize blocks whose top is a spare block, or -1. */
static Sint32 fatRoom(Sint32 drive)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 lo;
    Sint32 hi;
    Sint32 n;
    Sint32 top;
    Sint32 k;

    lo = dr->media->spareBlock;
    hi = dr->media->spareBlock + dr->media->spareSize - 1;
    n = dr->media->fatSize;
    for (;;) {
        top = fatFindRange(drive, FAT_FREE, lo, hi);
        if (top < 0) {
            return -1;
        }
        for (k = 0; k < n; k++) {
            if (fatGet(drive, top - k) != FAT_FREE) {
                hi = top - k - 1;
                break;
            }
        }
        if (k == n) {
            return top - n + 1;
        }
    }
}

/* On a write error the FAT relocates to a spare run and is written again. */
static Sint32 fatSave(Sint32 drive)
{
    Sint32 k;
    Sint32 rc;
    Sint32 blk;
    Sint32 moved;
    Drive *dr = &buVmsDrive[drive];

    moved = 0;
    for (;;) {
        rc = fatWriteAll(drive);
        switch (rc) {
        case E_NODISK:
            return E_NODISK;
        case E_WRITE:
            blk = fatRoom(drive);
            if (blk < 0) {
                return E_WRITE;
            }
            dr->media->fatBlock = blk;
            _vm->setw(dr->sys, S_FAT, blk);
            for (k = 0; k < dr->media->fatSize; k++) {
                fatPut(drive, dr->media->fatBlock + k, FAT_END);
            }
            moved = 1;
            break;
        case E_OK:
        default:
            if (moved) {
                sysSave(drive);
            }
            return E_OK;
        }
    }
}

static Sint32 fatFindUser(Sint32 drive, Uint16 w)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 n;
    Sint32 k;

    n = dr->media->userBlocks;
    for (k = n - 1; k >= 0; k--) {
        if (_vm->getw(dr->fat, k * 2) == w) {
            return k;
        }
    }
    return -1;
}

/* Highest free user block no entry starts at, or -1. Free blocks passed over get FAT_END: an entry starts there. */
static Sint32 claimHeads(Sint32 drive)
{
    Sint32 blk;

    for (;;) {
        blk = fatFindUser(drive, FAT_FREE);
        if (blk < 0) {
            return -1;
        }
        if (unowned(drive, blk) >= 0) {
            break;
        }
        fatPut(drive, blk, FAT_END);
    }
    return blk;
}

/* blk itself, or -1 when some entry starts at it. */
static Sint32 unowned(Sint32 drive, Uint16 blk)
{
    Drive *dr = &buVmsDrive[drive];
    Uint8 *raw;
    Sint32 head;
    Sint32 k;

    for (k = 0; k < dr->media->userBlocks; k++) {
        raw = slotAt(drive, k);
        if (*raw == T_FILE || *raw == T_EXEC) {
            head = _vm->getw(raw, D_FIRST);
            if (blk == head) {
                return -1;
            }
        }
    }
    return blk;
}

/* Writes past the card's last block are dropped silently. */
static void fatPut(Sint32 drive, Sint32 blk, Uint16 w)
{
    Drive *dr = &buVmsDrive[drive];

    if (blk > dr->media->lastBlock) {
        return;
    }
    _vm->setw(dr->fat, blk * 2, w);
}

static Uint16 fatGet(Sint32 drive, Sint32 blk)
{
    Drive *dr = &buVmsDrive[drive];

    return _vm->getw(dr->fat, blk * 2);
}

/* Load what is not cached. E_GENERIC from the FAT or directory only sets buIllegalFormat, and an unformatted
   card stops after the system block; both return E_OK. */
static Sint32 cachesLoad(Sint32 drive)
{
    Sint32 rc;
    Drive *dr = &buVmsDrive[drive];

    buIllegalFormat[drive] = 0;
    if (!dr->sysOk) {
        if ((rc = sysLoad(drive)) < 0) {
            return rc;
        }
    }
    if (vmsfs_isformat(drive) < 0) {
        return E_OK;
    }
    if (!dr->fatOk) {
        if ((rc = fatLoad(drive)) < 0) {
            if (rc == E_GENERIC) {
                buIllegalFormat[drive] = 1;
                return E_OK;
            }
            return rc;
        }
    }
    if (!dr->dirOk) {
        if ((rc = dirLoad(drive)) < 0) {
            if (rc == E_GENERIC) {
                buIllegalFormat[drive] = 1;
                return E_OK;
            }
            return rc;
        }
    }
    dr->sysOk = 1;
    dr->fatOk = 1;
    dr->dirOk = 1;
    return E_OK;
}

static Uint8 *slotAt(Sint32 drive, Sint32 slot)
{
    Drive *dr = &buVmsDrive[drive];

    return dr->dir + slot * ENTRY;
}

/* log2 of the entries in one directory block. */
#define SLOT_SHIFT 4

static void slotDirty(Sint32 drive, Sint32 slot)
{
    Drive *dr = &buVmsDrive[drive];

    dr->dirDirty[slot >> SLOT_SHIFT] = 1;
}

static FILEP fileNew(Sint32 drive)
{
    FILEP f;
    Sint32 k;

    f = fileTab;
    for (k = 0; k < fileMax; k++, f++) {
        if (!f->open) {
            f->open = 1;
            f->index = k;
            return f;
        }
    }
    lastErr = E_NOOPEN;
    return NULL;
}

static void fileFree(FILEP f)
{
    memset(f, 0, sizeof(File));
}

static Sint32 nameCheck(Sint32 drive, const char *name)
{
    return 0;
}

/* E_OK if the chain has exactly the entry's block count and ends with FAT_END. A count of 0 always passes. */
static Sint32 chainCheck(Sint32 drive, const char *name)
{
    Drive *dr = &buVmsDrive[drive];
    Sint32 slot;
    Sint32 blk;
    Sint32 k;
    Sint32 nxt;
    Ent e;

    slot = findName(drive, name, &e);
    if (slot < 0) {
        return E_NOTFOUND;
    }
    (void)slotAt(drive, slot);
    blk = e.first;
    if (blk >= dr->media->userBlocks) {
        return E_BROKEN;
    }
    for (k = 0; k < e.blocks; k++) {
        nxt = fatGet(drive, blk);
        if (k == e.blocks - 1) {
            if (nxt != FAT_END) {
                return E_BROKEN;
            }
        } else {
            if (nxt == blk) {
                return E_BROKEN;
            }
            if (nxt == FAT_END) {
                return E_BROKEN;
            }
            if (nxt == FAT_FREE) {
                return E_BROKEN;
            }
            if (nxt == FAT_BAD) {
                return E_BROKEN;
            }
            if (nxt >= dr->media->userBlocks) {
                return E_BROKEN;
            }
        }
        blk = nxt;
    }
    return E_OK;
}

static Uint8 bcdOf(Uint32 v)
{
    Uint32 hi;
    Uint32 lo;

    hi = v / 10;
    lo = v % 10;
    return hi * 16 + lo;
}

static Uint32 bcdVal(Uint32 v)
{
    Uint32 hi;
    Uint32 lo;

    hi = v >> 4;
    lo = v & 0x0f;
    return hi * 10 + lo;
}

/* Card time: century, year, month, day, hour, minute, second in BCD, then weekday. */
static void timePack(Uint8 *bcd, const BuTime *t)
{
    *bcd++ = bcdOf(t->year / 100);
    *bcd++ = bcdOf(t->year % 100);
    *bcd++ = bcdOf(t->month);
    *bcd++ = bcdOf(t->day);
    *bcd++ = bcdOf(t->hour);
    *bcd++ = bcdOf(t->minute);
    *bcd++ = bcdOf(t->second);
    *bcd = wdayToCard[t->wday & 7];
}

static void timeUnpack(BuTime *t, Uint8 *bcd)
{
    t->year = bcdVal(bcd[0]) * 100 + bcdVal(bcd[1]);
    t->month = bcdVal(bcd[2]);
    t->day = bcdVal(bcd[3]);
    t->hour = bcdVal(bcd[4]);
    t->minute = bcdVal(bcd[5]);
    t->second = bcdVal(bcd[6]);
    t->wday = wdayFromCard[bcd[7] & 7];
}

/* 0 with the size index dr->cap set, or -1 with it unchanged if the layout is invalid or outgrows a shared work
   area. */
static Sint32 mediaOk(Drive *dr)
{
    Media *m;

    m = dr->media;
    if (m->lastBlock < 1 || m->lastBlock > 0x7ff) {
        return -1;
    }
    if (m->lastBlock != m->sysBlock) {
        return -1;
    }
    if (m->fatBlock < 0 || m->fatBlock >= m->lastBlock) {
        return -1;
    }
    if (m->dirBlock < 0 || m->dirBlock >= m->lastBlock) {
        return -1;
    }
    if (m->execBlock < 0 || m->execBlock > m->lastBlock) {
        return -1;
    }
    if (m->execSize < 0 || m->execSize > m->lastBlock) {
        return -1;
    }
    /* Only a shared work area has fixed room to check. */
    if (_vm->dynWork == 0) {
        if (dr->fatN < m->fatSize) {
            return -1;
        }
        if (dr->dirN < m->dirSize) {
            return -1;
        }
    }
    switch (m->lastBlock) {
    case 0xff:
        dr->cap = 0;
        break;
    case 0x1ff:
        dr->cap = 1;
        break;
    case 0x3ff:
        dr->cap = 2;
        break;
    case 0x7ff:
        dr->cap = 3;
        break;
    default:
        return -1;
    }
    return 0;
}

Sint32 vmsfs_read_disk_image(Sint32 drive, void *buf)
{
    Sint32 k;
    Sint32 rc;
    Uint8 *dst;
    Drive *dr = &buVmsDrive[drive];
    Drive *pd;

    dst = buf;
    pd = &buVmsDrive[drive];
    pd->step = 1;
    pd->steps = buProgMaxTbl[pd->cap][0x0f];
    for (k = 0; k < dr->media->lastBlock + 1; k++) {
        rc = vmsfs_read_retry(drive, k, dst);
        if (rc < 0) {
            return rc;
        }
        dst += BLK;
    }
    return E_OK;
}

Sint32 vmsfs_write_disk_image(Sint32 drive, const void *buf)
{
    const Uint8 *src;
    Drive *dr;
    Sint32 k;
    Sint32 rc;

    src = buf;
    dr = &buVmsDrive[drive];
    dr->step = 1;
    dr->steps = buProgMaxTbl[dr->cap][0x10];
    for (k = 0; k < dr->media->lastBlock + 1; src += BLK, k++) {
        rc = vmsfs_write_retry(drive, k, src);
        if (rc < 0) {
            return rc;
        }
    }
    return E_OK;
}

/* n counts blocks, and 0 loads the whole file; reading past the end still returns E_OK. */
Sint32 vmsfs_load_file(Sint32 drive, const char *name, void *buf, Uint32 n)
{
    FILEP f;
    Drive *dr;
    Uint8 *dst;
    Uint32 k;
    Sint32 size;
    Sint32 rc;

    if (n == 0) {
        size = vmsfs_fgetsize(drive, name);
        if (size < 0) {
            return size;
        }
        n = size;
    }
    rc = vmsfs_fopen(drive, name, &f);
    if (rc < 0) {
        return rc;
    }
    dst = buf;
    dr = &buVmsDrive[drive];
    dr->step = 1;
    dr->steps = n;
    for (k = 0; k < n; k++, dst += BLK) {
        rc = vmsfs_fread1(f, dst);
        if (rc < 0) {
            goto out;
        }
    }
    rc = E_OK;
out:
    vmsfs_fclose(f, 0);
    return rc;
}

#define VERIFY 0x80000000

/* Room counts free user blocks plus the blocks of the file being replaced. */
Sint32 vmsfs_save_file(Sint32 drive, const char *name, const void *buf, Uint32 n, BuTime *t, Sint32 flag)
{
    FILEP f;
    Drive *dr;
    const Uint8 *src;
    Uint32 k;
    Sint32 room;
    Sint32 size;
    Sint32 rc;

    room = vmsfs_diskfree(drive, 0);
    size = vmsfs_fgetsize(drive, name);
    if (size > 0) {
        room += size;
    }
    if (room < 0) {
        return room;
    }
    if ((Uint32)room < n) {
        return E_FULL;
    }
    rc = flag & VERIFY;
    if (rc) {
        return vmsfs_save_file_verify(drive, name, buf, n, t, flag);
    }
    rc = vmsfs_fcreate(drive, name, t, &f);
    if (rc < 0) {
        return rc;
    }
    f->copy = flag;
    src = buf;
    dr = &buVmsDrive[drive];
    dr->step = 1;
    dr->steps = buProgMaxTbl[dr->cap][0x0c] + n;
    for (k = 0; k < n; k++, src += BLK) {
        rc = vmsfs_fwrite1(f, src);
        if (rc < 0) {
            goto out;
        }
    }
    rc = E_OK;
out:
    vmsfs_fclose(f, 0);
    return rc;
}

/* Returns E_VERIFY at the first block that reads back different, without deleting the file it wrote. */
Sint32 vmsfs_save_file_verify(Sint32 drive, const char *name, const void *buf, Uint32 n, BuTime *t, Sint32 flag)
{
    FILEP f;
    Drive *dr;
    const Uint8 *src;
    Uint32 k;
    Sint32 rc;

    rc = vmsfs_fcreate(drive, name, t, &f);
    if (rc < 0) {
        return rc;
    }
    f->copy = flag;
    src = buf;
    dr = &buVmsDrive[drive];
    dr->step = 1;
    dr->steps = n * 2 + buProgMaxTbl[dr->cap][0x0c];
    for (k = 0; k < n; k++, src += BLK) {
        rc = vmsfs_fwrite1(f, src);
        if (rc < 0) {
            goto out;
        }
    }
    vmsfs_fclose(f, 0);
    rc = vmsfs_fopen(drive, name, &f);
    if (rc < 0) {
        return rc;
    }
    src = buf;
    for (k = 0; k < n; k++, src += BLK) {
        rc = vmsfs_fread1(f, &_vms_verify_buf[drive * VERIFY_BYTES]);
        if (rc < 0) {
            goto out;
        }
        if (vmsfs_memcmp(&_vms_verify_buf[drive * VERIFY_BYTES], src)) {
            rc = E_VERIFY;
            goto out;
        }
    }
    rc = E_OK;
out:
    vmsfs_fclose(f, 0);
    return rc;
}

Sint32 vmsfs_save_exec_file(Sint32 drive, const char *name, const void *buf, Uint32 n, BuTime *t, Sint32 flag)
{
    FILEP f;
    Drive *dr;
    const Uint8 *src;
    Uint32 k;
    Sint32 room;
    Sint32 rc;

    room = vmsfs_diskfree(drive, 1);
    if (room < 0) {
        return room;
    }
    if ((Uint32)room < n) {
        return E_FULL;
    }
    rc = flag & VERIFY;
    if (rc) {
        return vmsfs_save_exec_file_verify(drive, name, buf, n, t, flag);
    }
    rc = vmsfs_xcreate(drive, name, t, &f);
    if (rc < 0) {
        return rc;
    }
    f->copy = flag;
    src = buf;
    dr = &buVmsDrive[drive];
    dr->step = 1;
    dr->steps = buProgMaxTbl[dr->cap][0x0c] + n;
    for (k = 0; k < n; k++, src += BLK) {
        rc = vmsfs_xwrite1(f, src);
        if (rc < 0) {
            goto out;
        }
    }
    rc = E_OK;
out:
    vmsfs_fclose(f, 0);
    return rc;
}

Sint32 vmsfs_save_exec_file_verify(Sint32 drive, const char *name, const void *buf, Uint32 n, BuTime *t,
                                   Sint32 flag)
{
    FILEP f;
    Drive *dr;
    const Uint8 *src;
    Uint32 k;
    Sint32 rc;

    rc = vmsfs_xcreate(drive, name, t, &f);
    if (rc < 0) {
        return rc;
    }
    f->copy = flag;
    src = buf;
    dr = &buVmsDrive[drive];
    dr->step = 1;
    dr->steps = n * 2 + buProgMaxTbl[dr->cap][0x0c];
    for (k = 0; k < n; k++, src += BLK) {
        rc = vmsfs_xwrite1(f, src);
        if (rc < 0) {
            goto out;
        }
    }
    vmsfs_fclose(f, 0);
    rc = vmsfs_fopen(drive, name, &f);
    if (rc < 0) {
        return rc;
    }
    src = buf;
    for (k = 0; k < n; k++, src += BLK) {
        rc = vmsfs_fread1(f, &_vms_verify_buf[drive * VERIFY_BYTES]);
        if (rc < 0) {
            goto out;
        }
        if (vmsfs_memcmp(&_vms_verify_buf[drive * VERIFY_BYTES], src)) {
            rc = E_VERIFY;
            goto out;
        }
    }
    rc = E_OK;
out:
    vmsfs_fclose(f, 0);
    return rc;
}

/* Always seeks from the start of the file; origin is ignored. Rewinds f->next but not f->left, so after
   an earlier seek f->left is too low and a valid seek can fail with E_GENERIC. */
Sint32 vmsfs_fseek(FILEP f, Uint32 blk, Sint32 origin)
{
    Sint32 drive;
    Uint32 k;

    drive = f->drive;
    f->next = f->first;
    for (k = 0; k < blk; k++) {
        if (f->next == FAT_END) {
            if (f->left != 0) {
                return E_GENERIC;
            }
            return 0;
        }
        if (f->left == 0) {
            return E_GENERIC;
        }
        f->next = fatGet(drive, f->next);
        f->left--;
    }
    return f->left;
}

/* n == 0 loads from block first to the end. As in the library, the seek result is ignored and first isn't
   checked against the file's size: with n == 0, a first past the end wraps n to a huge count. */
Sint32 vmsfs_load_file_ex(Sint32 drive, const char *name, void *buf, Uint32 first, Uint32 n)
{
    FILEP f;
    Drive *dr;
    Uint8 *dst;
    Uint32 k;
    Sint32 size;
    Sint32 rc;

    if (n == 0) {
        size = vmsfs_fgetsize(drive, name);
        if (size < 0) {
            return size;
        }
        n = size - first;
    }
    rc = vmsfs_fopen(drive, name, &f);
    if (rc < 0) {
        return rc;
    }
    dst = buf;
    dr = &buVmsDrive[drive];
    dr->step = 1;
    dr->steps = n;
    vmsfs_fseek(f, first, 0);
    for (k = 0; k < n; k++, dst += BLK) {
        rc = vmsfs_fread1(f, dst);
        if (rc < 0) {
            goto out;
        }
    }
    rc = E_OK;
out:
    vmsfs_fclose(f, 0);
    return rc;
}

/* Returns the slot. chain needs room for the entry's block count plus one: its blocks, then the final FAT
   word. The chain is checked only after it is stored, so E_BROKEN leaves chain filled. */
Sint32 vmsfs_scanfile(Sint32 drive, const char *name, Uint16 *chain)
{
    Sint32 slot;
    Sint32 k;
    Sint32 blk;
    Sint32 nxt;
    Sint32 rc;
    Ent e;

    slot = findName(drive, name, &e);
    if (slot < 0) {
        return E_NOTFOUND;
    }
    (void)slotAt(drive, slot);
    blk = e.first;
    *chain++ = blk;
    for (k = 0; k < e.blocks; k++) {
        nxt = fatGet(drive, blk);
        blk = nxt;
        *chain++ = blk;
    }
    if ((rc = chainCheck(drive, name)) < 0) {
        return rc;
    }
    return slot;
}

/* Assumes the executable fills consecutive card blocks from 0, so file block i is card block i. */
Sint32 vmsfs_rewrite_exec_file(Sint32 drive, const char *name, const void *buf, Uint32 first, Uint32 n)
{
    Uint32 k;
    Sint32 rc;
    const Uint8 *src;
    Drive *dr;
    BuFileInfo fi;

    dr = &buVmsDrive[drive];
    src = buf;
    dr = &buVmsDrive[drive];
    dr->step = 1;
    dr->steps = n;
    rc = vmsfs_fgetinfo(drive, name, &fi);
    if (rc < 0) {
        return rc;
    }
    if (fi.type != 1) {
        return E_DENIED;
    }
    if (first >= fi.blocks) {
        return E_PARAM;
    }
    if (n > fi.blocks) {
        return E_PARAM;
    }
    if (first + n > fi.blocks) {
        return E_PARAM;
    }
    if ((rc = chainCheck(drive, name)) < 0) {
        return rc;
    }
    for (k = 0; k < n; k++) {
        rc = vmsfs_write_retry(drive, first + k, src);
        if (rc < 0) {
            return rc;
        }
        src += BLK;
    }
    return E_OK;
}
