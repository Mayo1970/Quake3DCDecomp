/* Shinobi vmscmd: one pending command per VMU drive, run by that drive's fiber. */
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


typedef File *FILEP;

extern void *memset(void *d, int c, unsigned long n);
extern void *memcpy(void *d, const void *s, unsigned long n);
extern void *vmsfb_init(void);
extern Sint32 vmsfb_create(void (*entry)(void), void *stack, Sint32 bytes);
extern void vmsfb_exec(void);
extern void vmsfb_sleep(void);
extern Sint32 vmsfs_connect(Sint32 drive);
extern Sint32 vmsfs_mount(Sint32 drive);
extern Sint32 vmsfs_unmount(Sint32 drive);
extern Sint32 vmsfs_format(Sint32 drive, const Uint8 *vol, Sint32 icon, const BuTime *t, Sint32 erase);
extern Sint32 vmsfs_fclose(FILEP f, Sint32 report);
extern Sint32 vmsfs_fread(FILEP f, void *buf, Sint32 n);
extern Sint32 vmsfs_fwrite(FILEP f, const void *buf, Sint32 n);
extern Sint32 vmsfs_fdelete(Sint32 drive, const char *name);
extern Sint32 vmsfs_frename(Sint32 drive, const char *from, const char *to);
extern Sint32 vmsfs_fsetattr(Sint32 drive, const char *name, Uint16 hdr, Uint8 copy);
extern Sint32 vmsfs_xdefrag(Sint32 drive, void *buf);
extern Sint32 vmsfs_read_disk_image(Sint32 drive, void *buf);
extern Sint32 vmsfs_write_disk_image(Sint32 drive, const void *buf);
extern Sint32 vmsfs_load_file(Sint32 drive, const char *name, void *buf, Uint32 n);
extern Sint32 vmsfs_save_file(Sint32 drive, const char *name, const void *buf, Uint32 n, BuTime *t, Sint32 flag);
extern Sint32 vmsfs_save_exec_file(Sint32 drive, const char *name, const void *buf, Uint32 n, BuTime *t,
                                   Sint32 flag);
extern Sint32 vmsfs_load_file_ex(Sint32 drive, const char *name, void *buf, Uint32 first, Uint32 n);
extern Sint32 vmsfs_fdelete_ex(Sint32 drive, const char **names, Sint32 n);
extern Sint32 vmsfs_rewrite_exec_file(Sint32 drive, const char *name, const void *buf, Uint32 first,
                                      Uint32 n);

/* bss follows first declaration order, so these stay in this order. */
Sint32 buLastError[DRIVES];
Cmd buVmsCmd[DRIVES];
char vmsfs_stack0[1024];
char vmsfs_stack1[1024];
char vmsfs_stack2[1024];
char vmsfs_stack3[1024];
char vmsfs_stack4[1024];
char vmsfs_stack5[1024];
char vmsfs_stack6[1024];
char vmsfs_stack7[1024];

void vmsfs_c_dispatch(Sint32 drive);
void vmsfs_c_fiber0(void);
void vmsfs_c_fiber1(void);
void vmsfs_c_fiber2(void);
void vmsfs_c_fiber3(void);
void vmsfs_c_fiber4(void);
void vmsfs_c_fiber5(void);
void vmsfs_c_fiber6(void);
void vmsfs_c_fiber7(void);

#define SPAWN(n)                                                             \
    if (mask & (1 << n)) {                                                   \
        vmsfb_create(vmsfs_c_fiber##n, vmsfs_stack##n, sizeof(vmsfs_stack##n)); \
    }

Sint32 vmsfs_c_init(Sint32 mask)
{
    buLastError[0] = E_OK;
    buLastError[1] = E_OK;
    buLastError[2] = E_OK;
    buLastError[3] = E_OK;
    buLastError[4] = E_OK;
    buLastError[5] = E_OK;
    buLastError[6] = E_OK;
    buLastError[7] = E_OK;
    memset(buVmsCmd, 0, sizeof(buVmsCmd));
    /* Fill each stack with its drive digit so a dump shows how much of it was used. */
    memset(vmsfs_stack0, '0', sizeof(vmsfs_stack0));
    memset(vmsfs_stack1, '1', sizeof(vmsfs_stack1));
    memset(vmsfs_stack2, '2', sizeof(vmsfs_stack2));
    memset(vmsfs_stack3, '3', sizeof(vmsfs_stack3));
    memset(vmsfs_stack4, '4', sizeof(vmsfs_stack4));
    memset(vmsfs_stack5, '5', sizeof(vmsfs_stack5));
    memset(vmsfs_stack6, '6', sizeof(vmsfs_stack6));
    memset(vmsfs_stack7, '7', sizeof(vmsfs_stack7));
    if (!vmsfb_init()) {
        return -1;
    }
    SPAWN(0)
    SPAWN(1)
    SPAWN(2)
    SPAWN(3)
    SPAWN(4)
    SPAWN(5)
    SPAWN(6)
    SPAWN(7)
    return 0;
}

Sint32 vmsfs_c_exit(void)
{
    memset(buVmsCmd, 0, sizeof(buVmsCmd));
    return 0;
}

void vmsfs_c_synch(void)
{
    vmsfb_exec();
}

/* Fibers take no argument, so each drive gets its own entry. */
void vmsfs_c_fiber0(void)
{
    vmsfs_c_dispatch(0);
}

void vmsfs_c_fiber1(void)
{
    vmsfs_c_dispatch(1);
}

void vmsfs_c_fiber2(void)
{
    vmsfs_c_dispatch(2);
}

void vmsfs_c_fiber3(void)
{
    vmsfs_c_dispatch(3);
}

void vmsfs_c_fiber4(void)
{
    vmsfs_c_dispatch(4);
}

void vmsfs_c_fiber5(void)
{
    vmsfs_c_dispatch(5);
}

void vmsfs_c_fiber6(void)
{
    vmsfs_c_dispatch(6);
}

void vmsfs_c_fiber7(void)
{
    vmsfs_c_dispatch(7);
}

/* Never returns. With no command pending, the fiber sleeps until the next synch.
   A command that returns E_NODISK unmounts its drive. */
void vmsfs_c_dispatch(Sint32 drive)
{
    Cmd *c = &buVmsCmd[drive];
    Sint32 rc;
    Sint32 op;
    Uint32 arg;

    for (;;) {
        switch (c->op) {
        case 0x12:
            c->drive = c->a1;
            rc = vmsfs_connect(c->a1);
            break;
        case 1:
            c->drive = c->a1;
            rc = vmsfs_mount(c->a1);
            break;
        case 3:
            c->drive = c->a1;
            rc = vmsfs_format(c->a1, c->volume, c->a3, &c->time, c->a5);
            break;
        case 4:
            c->drive = ((FILEP)c->a1)->drive;
            rc = vmsfs_fclose((FILEP)c->a1, c->a2);
            break;
        case 5:
            c->drive = ((FILEP)c->a1)->drive;
            rc = vmsfs_fread((FILEP)c->a1, (void *)c->a2, c->a3);
            break;
        case 6:
            c->drive = ((FILEP)c->a1)->drive;
            rc = vmsfs_fwrite((FILEP)c->a1, (const void *)c->a2, c->a3);
            break;
        case 7:
            c->drive = c->a1;
            rc = vmsfs_fdelete(c->a1, c->name);
            break;
        case 8:
            c->drive = c->a1;
            rc = vmsfs_frename(c->a1, c->name, c->name2);
            break;
        case 0x0a:
            c->drive = c->a1;
            rc = vmsfs_fsetattr(c->a1, c->name, c->a3, c->a4);
            break;
        case 9:
            c->drive = c->a1;
            rc = vmsfs_xdefrag(c->a1, (void *)c->a2);
            break;
        case 0x0f:
            c->drive = c->a1;
            rc = vmsfs_read_disk_image(c->a1, (void *)c->a2);
            break;
        case 0x10:
            c->drive = c->a1;
            rc = vmsfs_write_disk_image(c->a1, (const void *)c->a2);
            break;
        case 0x0b:
            c->drive = c->a1;
            rc = vmsfs_load_file(c->a1, c->name, (void *)c->a3, c->a4);
            break;
        case 0x0c:
            c->drive = c->a1;
            rc = vmsfs_save_file(c->a1, c->name, (const void *)c->a3, c->a4, &c->time, c->a6);
            break;
        case 0x0d:
            c->drive = c->a1;
            rc = vmsfs_save_exec_file(c->a1, c->name, (const void *)c->a3, c->a4, &c->time, c->a6);
            break;
        case 0x0e:
            c->drive = c->a1;
            rc = vmsfs_load_file_ex(c->a1, c->name, (void *)c->a3, c->a4, c->a5);
            break;
        case 0x11:
            c->drive = c->a1;
            rc = vmsfs_fdelete_ex(c->a1, (const char **)c->a2, c->a3);
            break;
        case 0x14:
            c->drive = c->a1;
            rc = vmsfs_rewrite_exec_file(c->a1, c->name, (const void *)c->a3, c->a4, c->a5);
            break;
        case 0:
        default:
            vmsfb_sleep();
            continue;
        }
        if (rc == E_NODISK) {
            vmsfs_unmount(c->drive);
        }
        buLastError[drive] = rc;
        op = c->op;
        arg = c->arg;
        c->rsv00 = 0;
        c->busy = 0;
        c->op = 0;
        c->rsv0c = 0;
        c->drive = 0;
        c->a1 = 0;
        c->a2 = 0;
        c->a3 = 0;
        c->a4 = 0;
        c->a5 = 0;
        c->a6 = 0;
        if (c->done) {
            c->done(drive, op, rc, arg);
        }
    }
}

void vmsfs_c_execcallback(Sint32 drive, Sint32 op, Sint32 stat)
{
    Cmd *c = &buVmsCmd[drive];

    if (c->done) {
        c->done(drive, op, stat, c->arg);
    }
}

void vmsfs_c_progress(Sint32 drive, Sint32 op, Sint32 n, Sint32 max)
{
    Cmd *c = &buVmsCmd[drive];

    if (c->stepFn) {
        c->stepFn(drive, op, n, max);
    }
}

void vmsfs_c_setcompletecallback(DoneFn fn)
{
    Sint32 i;

    for (i = 0; i < DRIVES; i++) {
        buVmsCmd[i].done = fn;
    }
}

void vmsfs_c_setprogresscallback(StepFn fn)
{
    Sint32 i;

    for (i = 0; i < DRIVES; i++) {
        buVmsCmd[i].stepFn = fn;
    }
}

void vmsfs_c_setcallbackparam(Uint32 arg)
{
    Sint32 i;

    for (i = 0; i < DRIVES; i++) {
        buVmsCmd[i].arg = arg;
    }
}

Sint32 vmsfs_c_getstate(Sint32 drive)
{
    Cmd *c = &buVmsCmd[drive];

    return c->busy;
}

/* If a synch runs between this call and setparam, the fiber can start op before
   its arguments are stored; the library has this race. */
void vmsfs_c_setfunc(Sint32 drive, Sint32 op)
{
    Cmd *c = &buVmsCmd[drive];

    c->op = op;
}

void vmsfs_c_setparam(Sint32 drive, Sint32 a1, Sint32 a2, Sint32 a3, Sint32 a4, Sint32 a5, Sint32 a6)
{
    Cmd *c = &buVmsCmd[drive];

    c->a1 = a1;
    c->a2 = a2;
    c->a3 = a3;
    c->a4 = a4;
    c->a5 = a5;
    c->a6 = a6;
    c->busy = 1;
}

void vmsfs_c_setvolume(Sint32 drive, const Uint8 *vol)
{
    Cmd *c = &buVmsCmd[drive];
    Sint32 k;

    for (k = 0; k < 32; k++) {
        c->volume[k] = vol[k];
    }
}

/* Names are cut at 12 bytes and always end in a NUL. */
void vmsfs_c_setfname(Sint32 drive, const char *name, const char *name2)
{
    Cmd *c = &buVmsCmd[drive];
    Sint32 k;

    for (k = 0; k < 13; k++) {
        c->name[k] = 0;
    }
    for (k = 0; k < 13; k++) {
        c->name2[k] = 0;
    }
    for (k = 0; k < 12; k++) {
        if (name[k] == 0) {
            break;
        }
        c->name[k] = name[k];
    }
    for (k = 0; k < 12; k++) {
        if (name2[k] == 0) {
            break;
        }
        c->name2[k] = name2[k];
    }
}

void vmsfs_c_settime(Sint32 drive, const BuTime *t)
{
    Cmd *c = &buVmsCmd[drive];

    memcpy(&c->time, t, sizeof(BuTime));
}
