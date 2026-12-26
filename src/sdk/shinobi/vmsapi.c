/* Shinobi bu 1.51 vmsapi: the backup API; card work is queued per drive and run by buExecServer. */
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
/* Host build only: buInterruptHandler ignores its argument. */
#pragma GCC diagnostic ignored "-Wunused-parameter"
#endif
#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define BUSY E_BUSY

typedef File *FILEP;

extern Sint32 buLastError[DRIVES];
extern void (*_vmsfs_dbg_out)(const char *s);
extern void kdSetHandler(Uint32 slot, void (*fn)(void));
extern Sint32 vmsfs_c_init(Sint32 mask);
extern Sint32 vmsfs_c_exit(void);
extern void vmsfs_c_synch(void);
extern Sint32 vmsfs_c_getstate(Sint32 drive);
extern void vmsfs_c_setfunc(Sint32 drive, Sint32 op);
extern void vmsfs_c_setparam(Sint32 drive, Sint32 a1, Sint32 a2, Sint32 a3, Sint32 a4, Sint32 a5, Sint32 a6);
extern void vmsfs_c_setvolume(Sint32 drive, const Uint8 *vol);
extern void vmsfs_c_setfname(Sint32 drive, const char *name, const char *name2);
extern void vmsfs_c_settime(Sint32 drive, const BuTime *t);
extern void vmsfs_c_execcallback(Sint32 drive, Sint32 op, Sint32 stat);
extern void vmsfs_c_setcompletecallback(DoneFn fn);
extern void vmsfs_c_setprogresscallback(StepFn fn);
extern void vmsfs_c_setcallbackparam(Uint32 arg);
extern Sint32 vmsfs_init(Sint32 cap, Sint32 mask, void *work);
extern Sint32 vmsfs_exit(void);
extern Uint32 vmsfs_isready(void);
extern Sint32 vmsfs_ismount(Sint32 drive);
extern Sint32 vmsfs_unmount(Sint32 drive);
extern Sint32 vmsfs_isformat(Sint32 drive);
extern Sint32 vmsfs_getinfo(Sint32 drive, BuDiskInfo *di);
extern Sint32 vmsfs_diskfree(Sint32 drive, Sint32 type);
extern Sint32 vmsfs_findfirst(Sint32 drive, char *name);
extern Sint32 vmsfs_findnext(Sint32 drive, char *name);
extern Sint32 vmsfs_findfirst_ex(Sint32 drive, char *name, BuFileInfo *fi);
extern Sint32 vmsfs_findnext_ex(Sint32 drive, char *name, BuFileInfo *fi);
extern Sint32 vmsfs_xfind(Sint32 drive, char *name);
extern Sint32 vmsfs_fopen(Sint32 drive, const char *name, FILEP *out);
extern Sint32 vmsfs_fcreate(Sint32 drive, const char *name, BuTime *t, FILEP *out);
extern Sint32 vmsfs_xcreate(Sint32 drive, const char *name, BuTime *t, FILEP *out);
extern Sint32 vmsfs_fsetparam(FILEP f, Uint16 hdr, Uint8 copy);
extern Sint32 vmsfs_fisexist(Sint32 drive, const char *name);
extern Sint32 vmsfs_fgetinfo(Sint32 drive, const char *name, BuFileInfo *fi);
extern Sint32 vmsfs_fgetsize(Sint32 drive, const char *name);
extern Sint32 vmsfs_setwork(Sint32 drive, void *mem, Sint32 bytes);
extern Sint32 vmsfs_setretry(Sint32 n);

void buExecServer(void);
Sint32 buMount(Sint32 drive);
Sint32 buConnect(Sint32 drive);
Sint32 buExitForce(void);
Sint32 buStat(Sint32 drive);

const char buBuild[] = "\nbu Ver 1.51 Build:Sep 29 2000 10:22:41\nVMS File System for Application(dynamic work alloc) ";
/* Kaede handler slot that runs buExecServer. */
const Uint32 buHandlerNo = 20;
/* 1.47 here, though the build string says 1.51. */
static Uint32 version = 0x10047;
Uint32 buInitializeFlag = 0;
/* Drive bit masks: cards seen on the previous and current server pass. */
static Uint32 wasIn;
static Uint32 isIn;
/* Arrivals and removals deferred until the drive's command finishes. */
static Uint32 pendIn;
static Uint32 pendOut;
/* Shared work area from buInit. If NULL, buExecServer only connects each new card; the caller gives it work and
   mounts it with buMountDisk. */
void *buWorkTop;
Uint32 buUseDrive;

/* Unused: buInit hands buExecServer to Kaede directly. */
void buInterruptHandler(void *arg)
{
    buExecServer();
}

Sint32 buInit(Sint32 cap, Sint32 mask, void *work, void (*done)(void))
{
    Sint32 rc;
    Sint32 old = get_imask();

    set_imask(15);
    buUseDrive = mask;
    buWorkTop = work;
    wasIn = 0;
    isIn = 0;
    pendIn = 0;
    pendOut = 0;
    vmsfs_c_init(mask);
    rc = vmsfs_init(cap, mask, work);
    kdSetHandler(buHandlerNo, buExecServer);
    if (rc == E_OK && done != NULL) {
        done();
    }
    buInitializeFlag = 1;
    set_imask(old);
    return rc;
}

void buDisableServer(void)
{
    Sint32 old = get_imask();

    set_imask(15);
    kdSetHandler(buHandlerNo, NULL);
    set_imask(old);
}

Sint32 buExitForce(void)
{
    buInitializeFlag = 0;
    kdSetHandler(buHandlerNo, NULL);
    vmsfs_c_exit();
    return vmsfs_exit();
}

Sint32 buExit(void)
{
    Sint32 d;

    for (d = 0; d < DRIVES; ++d) {
        if (vmsfs_c_getstate(d) != 0) {
            return BUSY;
        }
    }
    return buExitForce();
}

/* Run the drive fibers, then queue a mount or connect for each new card and report each removed one.
   Either is put off to a later pass while that card's drive is busy. */
void buExecServer(void)
{
    Sint32 d;
    Uint32 idle;
    volatile Uint32 delta;
    Sint32 bit;
    Sint32 (*attach)(Sint32 drive);
    volatile Uint32 port;
    /* Only to match SHC's output: with literal zeros in the two stores through port, SHC keeps 0 in r8
       for the whole function, and the library doesn't. */
    Uint32 zero = 0;

    if (!buInitializeFlag) {
        return;
    }
    if (buWorkTop != NULL) {
        attach = buMount;
    } else {
        attach = buConnect;
    }
    vmsfs_c_synch();
    wasIn = isIn;
    isIn = vmsfs_isready();
    isIn &= buUseDrive;
    idle = 0;
    for (d = 0, bit = 1; d < DRIVES; ++d, bit <<= 1) {
        idle |= buStat(d) == 0 ? bit : 0;
    }
    delta = (wasIn ^ isIn) & isIn;
    for (d = 0, bit = 1; d < DRIVES; ++d, bit <<= 1) {
        if (delta & bit) {
            if (idle & bit) {
                attach(d);
                pendIn &= ~bit;
            } else {
                pendIn |= bit;
            }
        }
        if (idle & bit) {
            if (pendIn & bit) {
                attach(d);
                pendIn &= ~bit;
            }
        }
    }
    delta = (isIn ^ wasIn) & wasIn;
    for (d = 0, bit = 1; d < DRIVES; ++d, bit <<= 1) {
        if (delta & bit) {
            if (idle & bit) {
                vmsfs_c_execcallback(d, 2, E_OK);
                pendOut &= ~bit;
            } else {
                pendOut |= bit;
            }
        }
        if (idle & bit) {
            if (pendOut & bit) {
                vmsfs_c_execcallback(d, 2, E_OK);
                pendOut &= ~bit;
            }
        }
    }
    /* Q3 addition: unless 'K' sits at 0x8c004020, clear 0xffe80004 and 0xffe00004, the SCIF and SCI bit rate
       registers; the first address assumes a stack at 0x8xxxxxxx. */
    port = 0xffe0;
    if (*(volatile Sint8 *)0x8c004020 != 'K') {
        port = (((Uint32)&port & 0xf0000000) >> 12) | (port << 16) | 4;
        *(volatile Uint8 *)port = zero;
        port &= 0xfff0ffff;
        *(volatile Uint8 *)port = zero;
    }
}

void buSetCompleteCallback(DoneFn fn)
{
    vmsfs_c_setcompletecallback(fn);
}

void buSetProgressCallback(StepFn fn)
{
    vmsfs_c_setprogresscallback(fn);
}

void buSetCallbackParam(Uint32 arg)
{
    vmsfs_c_setcallbackparam(arg);
}

Uint32 buGetVersion(void)
{
    return version;
}

Sint32 buIsReady(Sint32 drive)
{
    return vmsfs_ismount(drive);
}

/* Return BUSY from the calling function if the drive is busy; otherwise store the arguments.
   The caller queues the op last, with vmsfs_c_setfunc. */
#define QUEUE(drive, a1, a2, a3, a4, a5, a6)                 \
    if (vmsfs_c_getstate(drive)) {                           \
        return BUSY;                                         \
    }                                                        \
    vmsfs_c_setparam(drive, a1, a2, a3, a4, a5, a6);

/* Return from the calling function: BUSY if the drive is busy, otherwise the value of call,
   which is evaluated at once rather than queued. */
#define DIRECT(drive, call)                                  \
    if (vmsfs_c_getstate(drive)) {                           \
        return BUSY;                                         \
    }                                                        \
    return call;

Sint32 buMount(Sint32 drive)
{
    QUEUE(drive, drive, 0, 0, 0, 0, 0)
    vmsfs_c_setfunc(drive, 1);
    return E_OK;
}

/* Queue a read of the card's capacity alone. buMountDisk needs the capacity before it can give the
   drive its work area. */
Sint32 buConnect(Sint32 drive)
{
    QUEUE(drive, drive, 0, 0, 0, 0, 0)
    vmsfs_c_setfunc(drive, 0x12);
    return E_OK;
}

Sint32 buRemount(Sint32 drive)
{
    return buMount(drive);
}

Sint32 buUnmount(Sint32 drive)
{
    DIRECT(drive, vmsfs_unmount(drive))
}

Sint32 buIsFormat(Sint32 drive)
{
    return vmsfs_isformat(drive);
}

Sint32 buFormatDisk(Sint32 drive, const Uint8 *vol, Sint32 icon, const BuTime *t, Uint32 flag)
{
    QUEUE(drive, drive, (Sint32)vol, icon, (Sint32)t, flag, 0)
    vmsfs_c_setvolume(drive, vol);
    vmsfs_c_settime(drive, t);
    vmsfs_c_setfunc(drive, 3);
    return E_OK;
}

Sint32 buGetDiskInfo(Sint32 drive, BuDiskInfo *di)
{
    DIRECT(drive, vmsfs_getinfo(drive, di))
}

Sint32 buGetDiskFree(Sint32 drive, Sint32 type)
{
    DIRECT(drive, vmsfs_diskfree(drive, type))
}

Sint32 buFindFirstFile(Sint32 drive, char *name)
{
    DIRECT(drive, vmsfs_findfirst(drive, name))
}

Sint32 buFindNextFile(Sint32 drive, char *name)
{
    DIRECT(drive, vmsfs_findnext(drive, name))
}

Sint32 buFindFirstFileEx(Sint32 drive, char *name, BuFileInfo *fi)
{
    DIRECT(drive, vmsfs_findfirst_ex(drive, name, fi))
}

Sint32 buFindNextFileEx(Sint32 drive, char *name, BuFileInfo *fi)
{
    DIRECT(drive, vmsfs_findnext_ex(drive, name, fi))
}

Sint32 buFindExecFile(Sint32 drive, char *name)
{
    DIRECT(drive, vmsfs_xfind(drive, name))
}

Sint32 buOpenFile(Sint32 drive, const char *name, FILEP *out)
{
    DIRECT(drive, vmsfs_fopen(drive, name, out))
}

Sint32 buCreateFile(Sint32 drive, const char *name, BuTime *t, FILEP *out)
{
    DIRECT(drive, vmsfs_fcreate(drive, name, t, out))
}

Sint32 buCreateExecFile(Sint32 drive, const char *name, BuTime *t, FILEP *out)
{
    DIRECT(drive, vmsfs_xcreate(drive, name, t, out))
}

Sint32 buSetFileParam(FILEP f, Uint16 hdr, Uint8 copy)
{
    DIRECT(f->drive, vmsfs_fsetparam(f, hdr, copy))
}

Sint32 buCloseFile(FILEP f)
{
    Sint32 drive = f->drive;

    QUEUE(drive, (Sint32)f, 1, 0, 0, 0, 0)
    vmsfs_c_setfunc(drive, 4);
    return E_OK;
}

Sint32 buReadFile(FILEP f, void *buf, Uint32 n)
{
    Sint32 drive = f->drive;

    QUEUE(drive, (Sint32)f, (Sint32)buf, n, 0, 0, 0)
    vmsfs_c_setfunc(drive, 5);
    return E_OK;
}

Sint32 buWriteFile(FILEP f, const void *buf, Uint32 n)
{
    Sint32 drive = f->drive;

    QUEUE(drive, (Sint32)f, (Sint32)buf, n, 0, 0, 0)
    vmsfs_c_setfunc(drive, 6);
    return E_OK;
}

Sint32 buDeleteFile(Sint32 drive, const char *name)
{
    QUEUE(drive, drive, (Sint32)name, 0, 0, 0, 0)
    vmsfs_c_setfname(drive, name, name);
    vmsfs_c_setfunc(drive, 7);
    return E_OK;
}

Sint32 buDeleteFileEx(Sint32 drive, const char **names, Sint32 n)
{
    QUEUE(drive, drive, (Sint32)names, n, 0, 0, 0)
    vmsfs_c_setfunc(drive, 0x11);
    return E_OK;
}

Sint32 buSetFileAttr(Sint32 drive, const char *name, Uint16 hdr, Uint8 copy)
{
    QUEUE(drive, drive, (Sint32)name, hdr, copy, 0, 0)
    vmsfs_c_setfname(drive, name, name);
    vmsfs_c_setfunc(drive, 0x0a);
    return E_OK;
}

Sint32 buIsExistFile(Sint32 drive, const char *name)
{
    DIRECT(drive, vmsfs_fisexist(drive, name))
}

Sint32 buGetFileInfo(Sint32 drive, const char *name, BuFileInfo *fi)
{
    DIRECT(drive, vmsfs_fgetinfo(drive, name, fi))
}

Sint32 buStat(Sint32 drive)
{
    if (vmsfs_c_getstate(drive)) {
        return -1;
    }
    return 0;
}

Sint32 buGetLastError(Sint32 drive)
{
    DIRECT(drive, buLastError[drive])
}

Sint32 buRenameFile(Sint32 drive, const char *from, const char *to)
{
    QUEUE(drive, drive, (Sint32)from, (Sint32)to, 0, 0, 0)
    vmsfs_c_setfname(drive, from, to);
    vmsfs_c_setfunc(drive, 8);
    return E_OK;
}

Sint32 buGetFileSize(Sint32 drive, const char *name)
{
    DIRECT(drive, vmsfs_fgetsize(drive, name))
}

Sint32 buDefragDisk(Sint32 drive, void *work)
{
    QUEUE(drive, drive, (Sint32)work, 0, 0, 0, 0)
    vmsfs_c_setfunc(drive, 9);
    return E_OK;
}

Sint32 buLoadFile(Sint32 drive, const char *name, void *buf, Uint32 n)
{
    QUEUE(drive, drive, (Sint32)name, (Sint32)buf, n, 0, 0)
    vmsfs_c_setfname(drive, name, name);
    vmsfs_c_setfunc(drive, 0x0b);
    return E_OK;
}

Sint32 buSaveFile(Sint32 drive, const char *name, const void *buf, Uint32 n, BuTime *t, Uint32 flag)
{
    QUEUE(drive, drive, (Sint32)name, (Sint32)buf, n, (Sint32)t, flag)
    vmsfs_c_setfname(drive, name, name);
    vmsfs_c_settime(drive, t);
    vmsfs_c_setfunc(drive, 0x0c);
    return E_OK;
}

Sint32 buSaveExecFile(Sint32 drive, const char *name, const void *buf, Uint32 n, BuTime *t, Uint32 flag)
{
    QUEUE(drive, drive, (Sint32)name, (Sint32)buf, n, (Sint32)t, flag)
    vmsfs_c_setfname(drive, name, name);
    vmsfs_c_settime(drive, t);
    vmsfs_c_setfunc(drive, 0x0d);
    return E_OK;
}

Sint32 buLoadFileEx(Sint32 drive, const char *name, void *buf, Uint32 first, Uint32 n)
{
    QUEUE(drive, drive, (Sint32)name, (Sint32)buf, first, n, 0)
    vmsfs_c_setfname(drive, name, name);
    vmsfs_c_setfunc(drive, 0x0e);
    return E_OK;
}

Sint32 buRewriteExecFile(Sint32 drive, const char *name, const void *buf, Uint32 first, Uint32 n)
{
    QUEUE(drive, drive, (Sint32)name, (Sint32)buf, first, n, 0)
    vmsfs_c_setfname(drive, name, name);
    vmsfs_c_setfunc(drive, 0x14);
    return E_OK;
}

Sint32 buReadDiskImage(Sint32 drive, void *buf)
{
    QUEUE(drive, drive, (Sint32)buf, 0, 0, 0, 0)
    vmsfs_c_setfunc(drive, 0x0f);
    return E_OK;
}

Sint32 buWriteDiskImage(Sint32 drive, const void *buf)
{
    QUEUE(drive, drive, (Sint32)buf, 0, 0, 0, 0)
    vmsfs_c_setfunc(drive, 0x10);
    return E_OK;
}

void buSetPrintFunc(void (*fn)(const char *s))
{
    _vmsfs_dbg_out = fn;
}

void buSetRetryCount(Sint32 n)
{
    vmsfs_setretry(n);
}

/* No return statement: the result is whatever r0 holds, vmsfs_setwork's error or buMount's result. */
Sint32 buMountDisk(Sint32 drive, void *mem, Sint32 bytes)
{
    Sint32 rc = vmsfs_setwork(drive, mem, bytes);

    if (rc == E_OK) {
        buMount(drive);
    }
}

Sint32 buUnmountDisk(Sint32 drive)
{
    return buUnmount(drive);
}
