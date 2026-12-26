/* Shinobi gdFs 1.11: GD-ROM file system core, mount, handles, directory calls and CD-DA control. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef short Sint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef long Bool;

#define NULL ((void *)0)
#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define MASK_ALL 15

#define SECTOR 2048
#define FIRST_FAD 45150
#define FIRST_TRACK 3
#define APP_DA_TRACK 4 /* an app root's first audio track, as its callers number it */
#define PATH_BUF_OFS 64
#define PVD_SECTOR 16
#define FAD_BIAS 150
#define DA_VER_MIN 0x10001
#define BUSY_ERR (-13)

/* gd error codes */
#define E_OK 0
#define E_INIT (-1)
#define E_RESET (-2)
#define E_MOUNT (-4)
#define E_DISC (-5)
#define E_NOTFOUND (-8)
#define E_NOHNDL (-9)
#define E_NOTDIR (-11)
#define E_DIROVER (-12)
#define E_ALIGN (-14)
#define E_READ (-19)
#define E_TRAY (-23)
#define E_RECOVER (-28)
#define E_NOTREADY (-29)
#define E_ILLREQ (-32)
#define E_UNITATTENT (-33)
#define E_CHECKBUSY (-37)
#define E_TOC (-51)

/* request states and actions */
#define ST_IDLE 0
#define ST_DONE 1
#define ST_BUSY 4
#define ST_ERR 5
#define ST_FATAL 64
#define ST_CONT 65
#define ST_ABORT 67
#define ACT_NONE 0
#define ACT_READ 1
#define ACT_STOP 3
#define ACT_GDREAD 4
#define ACT_CMD 6
#define ACT_SUBCODE 7
#define ACT_DAPOS 8
#define ACT_DRVSTAT 10
#define TR_READY 0
#define TR_DONE 2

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
    Sint32 fad;
    Sint32 fsize;
    Uint8 flag;
    Uint8 sid;
    Sint8 name[32];
    Sint8 pad[2];
} DirEnt;

typedef struct {
    Sint32 count;
    Sint32 max;
    Sint32 fad;
    Sint32 pad;
    DirEnt ent[1];
} DirTbl, *GDFS_DIRREC;

typedef struct {
    Sint32 fad;
    Sint32 fsize;
    Uint8 flag;
    Uint8 pad[3];
} DirInfo;

typedef struct {
    Sint32 track, min, sec, frame, fad;
} DaInfo;

/* drive control functions supplied by the GDC layer */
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
    void (*reset)(void);
    Sint32 (*get_pos)(Sint32 *, Sint32 *, Sint32 *, Sint32 *);
    Sint32 (*get_ver)(char *);
} Dcf;

typedef struct Lif Lif;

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
    /* two sectors, with PATH_BUF_OFS bytes in front of them for path table lookups */
    Uint32 buf[(SECTOR * 2 + PATH_BUF_OFS) / 4];
    struct Hn list[1];
};

struct Lif {
    void *reserved[3];
    Sint32 (*init)(Sint32, void *, Sint32, void *, Lif *);
    Sint32 (*reinit)(void);
    void (*finish)(void);
    Sint32 (*set_err)(Sint32);
    Sint32 (*read_w)(Sint32, Sint32, void *);
    Sint32 (*load_dir)(const char *, GDFS_DIRREC);
    Sint32 (*load_dir_fast)(const char *, GDFS_DIRREC);
    Sint32 (*set_dir)(GDFS_DIRREC);
    Sint32 (*dir_info)(const char *, DirInfo *);
    GDFS (*work_hn)(void);
    GDFS (*sys_hn)(void);
    GDFS (*create_hn)(GDFS, Sint32, Sint32, Sint32);
    GDFS (*open)(const char *, GDFS_DIRREC);
    GDFS (*open_fast)(const char *, GDFS_DIRREC);
    GDFS (*open_range)(Sint32, Sint32);
    void (*server)(void);
    Sint32 (*get_err)(void);
    Sint32 (*get_toc)(Sint32, void *);
    Sint32 (*drv_stat)(void);
    Sint32 (*req_drv_stat)(void);
    Sint32 (*da_play)(Sint32, Sint32, Sint32);
    Sint32 (*da_play_sct)(Sint32, Sint32, Sint32);
    Sint32 (*da_stop)(void);
    Sint32 (*da_pause)(void);
    Sint32 (*da_release)(Sint32);
    Sint32 (*da_info)(DaInfo *);
    void (*err_func)(ErrFn, void *);
    Bool (*tray_open)(void);
};

/* boot-time app root record left by the loader */
typedef struct {
    char root[12];
    Sint8 mode;
    Sint8 track;
} BootRoot;
#define BOOT_ROOT ((BootRoot *)0x8c0080f0)

typedef struct {
    Sint16 mode;
    Sint16 track;
    Sint32 fad;
    char root[13];
} AppRoot;

typedef struct {
    Uint32 track, minute, second, frame, disc_frame, index;
} SubPos;

Uint32 syChainAddHandler(Sint32 ev, void (*fn)(void *), Uint32 prio, void *arg);
void syChainDeleteHandler(Uint32 id);
Sint32 gdDecSubcode(Sint8 *raw, SubPos *pos);
GDFS gdFsReopenHn(GDFS h, Sint32 fid, Sint32 fad, Sint32 fsize);
Sint32 gdFsRead(GDFS h, Sint32 nsct, void *buf);
void gdFsClose(GDFS h);
Sint32 gdFsWaitCompleteReq(GDFS h);
void gdGdcG1DmaEnd(Fn fn, void *arg);
Dcf *gdFsGetGdDcf(void);
GDFS_DIRREC gdFsCreateDirhn(void *buf, Sint32 max);
Sint32 gdFsInitOvl(Sint32 max_open, void *work, Sint32 max_dirent, void *dirbuf);
Sint32 gdFsGetDirEnt(Uint8 *buf, Sint32 fad, GDFS_DIRREC d, Sint32 size);
Sint32 gdFsSearchName(const char *name, GDFS_DIRREC d, Bool exact);
Sint32 gdFsSearchPath(Uint8 *buf, Sint32 fad, Sint32 size, const char *path);
Sint32 gdFsSearchPath_dds(Uint8 *buf, Sint32 fad, Sint32 size, const char *path, const char *first);
void gdFsMemcpy(const void *src, void *dst, Sint32 n);

Sint32 gdFsInitG(Sint32 max_open, void *work, Sint32 max_dirent, void *dirbuf, Lif *lif);
Sint32 gdFsReinitG(void);
void gdFsFinishG(void);
Sint32 gdFsSetGlobalErrG(Sint32 err);
Sint32 gdFsReadWG(Sint32 fad, Sint32 nsct, void *buf);
Sint32 gdFsLoadDirG(const char *name, GDFS_DIRREC d);
Sint32 gdFsLoadDirFastG(const char *name, GDFS_DIRREC d);
Sint32 gdFsSetDirG(GDFS_DIRREC d);
Sint32 gdFsGetDirInfoG(const char *name, DirInfo *out);
GDFS gdFsGetWorkHnG(void);
GDFS gdFsGetSysHnG(void);
GDFS gdFsCreateHnG(GDFS h, Sint32 fid, Sint32 fad, Sint32 fsize);
GDFS gdFsOpenG(const char *name, GDFS_DIRREC d);
GDFS gdFsOpenFastG(const char *name, GDFS_DIRREC d);
GDFS gdFsOpenRangeG(Sint32 first, Sint32 count);
void gdFsExecServerG(void);
Sint32 gdFsGetGlobalErrG(void);
Sint32 gdFsGetTocG(Sint32 type, void *buf);
Sint32 gdFsGetDrvStatG(void);
Sint32 gdFsReqDrvStatG(void);
Sint32 gdFsDaPlayG(Sint32 first, Sint32 last, Sint32 reps);
Sint32 gdFsDaPlaySctG(Sint32 first, Sint32 last, Sint32 reps);
Sint32 gdFsDaStopG(void);
Sint32 gdFsDaPauseG(void);
Sint32 gdFsDaReleaseG(Sint32 reps);
Sint32 gdFsDaGetInfoG(DaInfo *out);
void gdFsEntryErrFuncAllG(ErrFn fn, void *arg);
Bool gdFsIsTrayOpenG(void);
Sint32 gdFsGetStatG(void);

const char *const gdgFsBuild = "\ngdFs Ver 1.11 Build:Sep 29 2000 10:23:17\n";
const Lif gdg_fs_lif_tbl = {
    {NULL, NULL, NULL}, gdFsInitG, gdFsReinitG, gdFsFinishG, gdFsSetGlobalErrG, gdFsReadWG,
    gdFsLoadDirG, gdFsLoadDirFastG, gdFsSetDirG, gdFsGetDirInfoG, gdFsGetWorkHnG, gdFsGetSysHnG,
    gdFsCreateHnG, gdFsOpenG, gdFsOpenFastG, gdFsOpenRangeG, gdFsExecServerG, gdFsGetGlobalErrG,
    gdFsGetTocG, gdFsGetDrvStatG, gdFsReqDrvStatG, gdFsDaPlayG, gdFsDaPlaySctG, gdFsDaStopG,
    gdFsDaPauseG, gdFsDaReleaseG, gdFsDaGetInfoG, gdFsEntryErrFuncAllG, gdFsIsTrayOpenG,
};
/* FAD of the primary volume descriptor, counted from the start of the high density area */
const Sint32 gdg_fs_pvd = FIRST_FAD + PVD_SECTOR;
const Sint32 gdg_fs_def_tmode = 1;
static const Uint8 isoId[] = "CD001";
static Work *wk = NULL;
static Uint32 vblChain = 0;
static Uint32 dmaChain = 0;
static char verText[32];
static AppRoot rootBuf;
static AppRoot *root;
static Sint32 daStat;
static Sint32 daTrack;
static Sint32 daIndex;
static Sint32 daMode;
static Sint32 daFirst;
static Sint32 daLast;
static Sint32 daReps;
static Sint32 daPlayFad;
static Sint32 daStopFad;

Sint32 gdFsGetLE4(const Uint8 *p)
{
    Sint32 v;

    v = p[0] | (p[1] << 8) | (p[2] << 16) | (p[3] << 24);
    return v;
}

static Bool isIso(const Uint8 *sct)
{
    const Uint8 *a = isoId;
    const Uint8 *b = sct + 1;
    Sint32 n;

    for (n = 0; n < 5; n++) {
        if (*a++ != *b++) {
            return 0;
        }
    }
    return 1;
}

Sint32 gdFsSetGlobalErrG(Sint32 err)
{
    wk->errstat = err;
    return 1;
}

/* Poll the drive and update the running request; a completed read calls rdendcb, an error the error callbacks.
   Returns the drive's status, which can differ from the handle's stat. */
Sint32 gdFsGetStatG(void)
{
    GDFS h;
    Sint32 st;
    Sint32 act;
    Sint32 info[3];
    SubPos pos;
    Sint32 size;
    Sint32 rc;
    Sint32 chn;

    wk->in_svr = 1;
    h = wk->now;
    chn = h == NULL ? 0 : h->gdchn;
    st = wk->dcf->get_cmd_stat(chn, info);
    if (h != NULL) {
        switch (st) {
        case ST_IDLE:
        case ST_DONE:
            act = h->act;
            wk->now = NULL;
            h->stat = st;
            h->gdchn = 0;
            h->act = ACT_NONE;
            if (st == ST_DONE) {
                if (act == ACT_READ) {
                    h->trnsed = info[0];
                    h->ofs += h->rsize;
                    h->trflag = TR_DONE;
                    if (h->rdendcb != NULL) {
                        h->rdendcb(h->rdcb_arg);
                    }
                } else if (act == ACT_STOP) {
                    h->trflag = TR_DONE;
                } else if (act == ACT_GDREAD) {
                    h->trnsed = h->trsize;
                    h->ofs += h->rsize;
                    h->trflag = TR_DONE;
                } else if (act == ACT_SUBCODE) {
                    rc = gdDecSubcode((Sint8 *)wk->buf, &pos);
                    if (rc != 0) {
                        h->stat = ST_ERR;
                        h->err = E_READ;
                        h->ex_err = 0;
                        goto fail;
                    } else {
                        /* fad holds the caller's DaInfo for a subcode request */
                        ((DaInfo *)h->fad)->track = pos.track;
                        ((DaInfo *)h->fad)->min = pos.minute;
                        ((DaInfo *)h->fad)->sec = pos.second;
                        ((DaInfo *)h->fad)->frame = pos.frame;
                        ((DaInfo *)h->fad)->fad = pos.disc_frame & 0xffffff;
                    }
                } else if (act == ACT_DAPOS) {
                    /* fid holds where to store the play position */
                    chn = wk->dcf->get_pos(&daStat, &daTrack, (Sint32 *)h->fid, &daIndex);
                    if (chn != 0) {
                        h->gdchn = chn;
                        h->stat = ST_BUSY;
                        h->act = ACT_CMD;
                        wk->now = h;
                    } else {
                        h->stat = ST_ERR;
                        h->err = E_RECOVER;
                        h->ex_err = 0;
                        *(Sint32 *)h->fid = 0;
                        goto fail;
                    }
                }
            }
            break;
        case ST_CONT:
            rc = wk->dcf->check_trans(h->gdchn, &size);
            if (rc == 0) {
                if (size > 0) {
                    h->trflag = TR_READY;
                } else {
                    h->trflag = TR_DONE;
                }
                h->trnsed = h->trsize;
            } else if (rc == 1) {
                h->trnsed = size;
            }
            break;
        case ST_BUSY:
            h->gdchn_wait = info[2];
            if (h->act == ACT_READ) {
                h->trnsed = info[0];
            }
            break;
        case ST_ABORT:
            break;
        case ST_ERR:
        case ST_FATAL:
            h->stat = st;
            h->err = info[0];
            h->ex_err = info[1];
            h->gdchn = 0;
            wk->now = NULL;
            if (h->err == E_NOTREADY) {
                if (h->ex_err == 0x3a) {
                    rc = gdFsGetDrvStatG();
                    if (rc == 6 || rc == 0) {
                        h->err = E_TRAY;
                    }
                } else if (h->ex_err == 0x104) {
                    h->err = E_CHECKBUSY;
                }
            }
        fail:
            if (h->err == E_TRAY || h->err == E_UNITATTENT) {
                wk->tray = 1;
            }
            if (wk->errcb != NULL) {
                wk->errcb(wk->errcb_arg, h->err);
            }
            if (h->errcb != NULL) {
                h->errcb(h->errcb_arg, h->err);
            }
            break;
        default:
            h->stat = (Uint8)st;
            h->gdchn = 0;
            wk->now = NULL;
            break;
        }
    }
    wk->in_svr = 0;
    return st;
}

Sint32 gdFsReadWG(Sint32 fad, Sint32 nsct, void *buf)
{
    GDFS h;
    Sint32 rc;

    h = gdFsReopenHn(wk->sys, 0, fad, nsct * SECTOR);
    if (h == NULL) {
        return BUSY_ERR;
    }
    rc = gdFsRead(h, nsct, buf);
    return rc;
}

static void onDmaEnd(void *arg)
{
    GDFS h = ((Work *)arg)->now;
    Fn fn = NULL;
    void *p = NULL;

    if (h != NULL && h->trendcb != NULL) {
        fn = h->trendcb;
        p = h->trcb_arg;
    }
    gdGdcG1DmaEnd(fn, p);
}

static void onVblank(void *arg)
{
    if (((Work *)arg)->in_svr != 1) {
        gdFsExecServerG();
    }
}

/* Under an app root, ".." of the root directory must point at the root itself. */
static void fixRoot(GDFS_DIRREC d)
{
    DirEnt *e;

    if (d != NULL && d->count >= 2) {
        e = d->ent;
        e[1].fad = e[0].fad;
    }
}

static Sint32 mount(void)
{
    Sint32 old;
    Sint32 err;
    Sint32 tocErr = 0;

    do {
        Sint32 rc;

        old = get_imask();
        set_imask(MASK_ALL);
        if (vblChain == 0) {
            vblChain = syChainAddHandler(0x0900, onVblank, 80, wk);
        }
        if (dmaChain == 0) {
            dmaChain = syChainAddHandler(0x0a40, onDmaEnd, 16, wk);
        }
        {
            Sint32 chn;
            Sint32 info[2];
            GDFS h;

            h = gdFsReopenHn(wk->sys, 0, 0, 0);
            if (h == NULL) {
                err = E_RESET;
                break;
            }
            chn = wk->dcf->init_drive();
            if (chn == 0) {
                err = E_RESET;
                break;
            }
            h->gdchn = chn;
            h->stat = ST_BUSY;
            h->wk->now = h;
            rc = gdFsWaitCompleteReq(h);
            if (wk->dcf->get_drv_stat(info) == 0) {
                err = E_RESET;
                break;
            }
            if (rc != E_OK) {
                if (rc == E_NOTREADY && *info == 6) {
                    err = E_TRAY;
                } else {
                    err = rc;
                }
                break;
            }
            if (info[1] != 0x80) {
                err = E_DISC;
                break;
            }
        }
        {
            Sint32 chn;
            GDFS h;

            h = gdFsReopenHn(wk->sys, 0, 0, 0);
            if (h == NULL) {
                err = E_RESET;
                break;
            }
            /* verText has "x.yz" at offset 12; gdc_ver packs it one digit per byte, 1.01 as 0x10001,
               and stays 0 if the version can't be read */
            wk->gdc_ver = 0;
            chn = wk->dcf->get_ver(verText);
            if (chn != 0) {
                h->gdchn = chn;
                h->stat = ST_BUSY;
                h->wk->now = h;
                rc = gdFsWaitCompleteReq(h);
                if (rc == E_OK) {
                    wk->gdc_ver |= (verText[12] - '0') << 16;
                    wk->gdc_ver |= (verText[14] - '0') << 8;
                    wk->gdc_ver |= verText[15] - '0';
                }
            }
        }
        /* gdFsGetTocG's result is ignored; only the third track's start is checked. A wrong start
           doesn't stop the mount, but mount then returns E_TOC whatever else happens */
        gdFsGetTocG(1, wk->buf);
        if ((wk->buf[FIRST_TRACK - 1] & 0xffffff) != FIRST_FAD) {
            tocErr = E_TOC;
        }
        rc = gdFsReadWG(gdg_fs_pvd, 1, wk->buf);
        if (rc != E_OK) {
            err = E_MOUNT;
            break;
        }
        if (!isIso((Uint8 *)wk->buf)) {
            err = E_DISC;
            break;
        }
        wk->pt_fad = gdFsGetLE4((Uint8 *)wk->buf + 0x8c);
        wk->pt_fad += FAD_BIAS;
        wk->pt_size = gdFsGetLE4((Uint8 *)wk->buf + 0x84);
        root = &rootBuf;
        root->mode = BOOT_ROOT->mode;
        if (root->mode == 1) {
            Sint32 n;
            char *s;
            char *d;

            root->track = BOOT_ROOT->track;
            root->fad = 0;
            d = root->root;
            s = BOOT_ROOT->root;
            for (n = 0; n < 12; n++) {
                if (*s == ' ') {
                    break;
                }
                *d++ = *s++;
            }
            *d = '\0';
        }
        {
            Sint32 fad;
            Sint32 size;

            fad = gdFsGetLE4((Uint8 *)wk->buf + 0x9e);
            fad += FAD_BIAS;
            size = gdFsGetLE4((Uint8 *)wk->buf + 0xa6);
            wk->curdir->fad = 0;
            rc = gdFsGetDirEnt((Uint8 *)wk->buf, fad, wk->curdir, size);
            if (rc == E_DIROVER) {
                err = rc;
                break;
            } else if (rc != E_OK) {
                err = E_MOUNT;
                break;
            }
        }
        if (wk->curdir->count == 0) {
            err = E_DISC;
            break;
        }
        if (root->mode == 1) {
            DirInfo di;
            Sint32 fad;

            if (gdFsGetDirInfoG(root->root, &di) != E_OK) {
                err = E_MOUNT;
                break;
            }
            fad = root->fad = di.fad;
            rc = gdFsGetDirEnt((Uint8 *)wk->buf, fad, wk->curdir, 1);
            if (rc == E_DIROVER) {
                err = rc;
                break;
            } else if (rc != E_OK) {
                err = E_MOUNT;
                break;
            }
            if (wk->curdir->count == 0) {
                err = E_DISC;
                break;
            }
            fixRoot(wk->curdir);
        }
        wk->ready = 1;
        err = E_OK;
    } while (0);
    set_imask(old);
    if (tocErr != 0) {
        return tocErr;
    }
    return err;
}

Sint32 gdFsInit(Sint32 max_open, void *work, Sint32 max_dirent, void *dirbuf)
{
    return gdFsInitOvl(max_open, work, max_dirent, dirbuf);
}

Sint32 gdFsInitG(Sint32 max_open, void *work, Sint32 max_dirent, void *dirbuf, Lif *lif)
{
    Dcf *dcf;
    Sint32 old;
    GDFS h;
    Sint32 n;

    if (wk != NULL && wk->ready == 1) {
        return E_OK;
    }
    if (((Uint32)work & 31) != 0) {
        return E_ALIGN;
    }
    dcf = gdFsGetGdDcf();
    dcf->init_system();
    old = get_imask();
    set_imask(MASK_ALL);
    wk = work;
    wk->ready = 0;
    wk->in_svr = 0;
    wk->max_open = max_open;
    wk->curdir = gdFsCreateDirhn(dirbuf, max_dirent);
    wk->dcf = dcf;
    wk->now = NULL;
    wk->da_on = 0;
    wk->errcb = NULL;
    wk->tray = 0;
    wk->lif = lif;
    for (n = 0, h = wk->list; n < wk->max_open + 1; n++, h++) {
        h->used = 0;
        h->wk = wk;
    }
    wk->sys = &wk->list[0];
    wk->hn = &wk->list[1];
    gdFsCreateHnG(wk->sys, 0, 0, 0);
    set_imask(old);
    return mount();
}

Sint32 gdFsReinitG(void)
{
    Sint32 old;
    GDFS h;
    Sint32 n;

    if (wk == NULL) {
        return E_INIT;
    }
    for (n = 0, h = wk->list; n < wk->max_open + 1; h++, n++) {
        gdFsClose(h);
    }
    old = get_imask();
    set_imask(MASK_ALL);
    wk->dcf->init_system();
    wk->ready = 0;
    wk->in_svr = 0;
    wk->now = NULL;
    wk->da_on = 0;
    wk->tray = 0;
    for (n = 0, h = wk->list; n < wk->max_open + 1; n++, h++) {
        h->used = 0;
        h->wk = wk;
    }
    wk->sys = &wk->list[0];
    wk->hn = &wk->list[1];
    gdFsCreateHnG(wk->sys, 0, 0, 0);
    set_imask(old);
    return mount();
}

void gdFsFinishG(void)
{
    GDFS h;
    Sint32 n;

    if (vblChain != 0) {
        syChainDeleteHandler(vblChain);
    }
    if (dmaChain != 0) {
        syChainDeleteHandler(dmaChain);
    }
    vblChain = 0;
    dmaChain = 0;
    for (n = 0, h = wk->list; n < wk->max_open + 1; h++, n++) {
        gdFsClose(h);
    }
    wk = NULL;
}

Sint32 gdFsLoadDirG(const char *name, GDFS_DIRREC d)
{
    DirEnt *e;
    AppRoot *r;
    Sint32 fad;
    Sint32 size;
    Sint32 sct;
    Sint32 no;
    Sint32 rc;

    if (d == NULL) {
        d = wk->curdir;
    }
    r = root;
    if (*name == '/' || *name == '\\') {
        if (r->mode == 1) {
            sct = gdFsSearchPath_dds((Uint8 *)wk->buf + PATH_BUF_OFS, wk->pt_fad, wk->pt_size, name, r->root);
        } else {
            sct = gdFsSearchPath((Uint8 *)wk->buf + PATH_BUF_OFS, wk->pt_fad, wk->pt_size, name);
        }
        if (sct == 0) {
            return E_NOTFOUND;
        }
        fad = sct + FAD_BIAS;
        size = SECTOR;
    } else {
        no = gdFsSearchName(name, wk->curdir, 0);
        if (no == 0) {
            return E_NOTFOUND;
        }
        e = wk->curdir->ent;
        e += no - 1;
        if ((e->flag & 2) == 0) {
            return E_NOTDIR;
        }
        fad = e->fad + FAD_BIAS;
        size = e->fsize;
    }
    rc = gdFsGetDirEnt((Uint8 *)wk->buf, fad, d, size);
    if (root->mode == 1 && root->fad == fad && (rc == E_OK || rc == E_DIROVER)) {
        fixRoot(d);
    }
    return rc;
}

Sint32 gdFsLoadDirFastG(const char *name, GDFS_DIRREC d)
{
    return gdFsLoadDirG(name, d);
}

Sint32 gdFsSetDirG(GDFS_DIRREC d)
{
    GDFS_DIRREC cur = wk->curdir;
    Sint32 max = cur->max;
    Sint32 have = d->count;
    Sint32 k;
    Sint32 n;
    DirEnt *s;
    DirEnt *t;

    k = max > have ? have : max;
    cur->fad = d->fad;
    for (n = 0, s = d->ent, t = cur->ent; n < k; n++) {
        gdFsMemcpy(s++, t++, sizeof(DirEnt));
    }
    cur->count = n;
    if (max < have) {
        return E_DIROVER;
    }
    return E_OK;
}

Sint32 gdFsGetDirInfoG(const char *name, DirInfo *out)
{
    DirEnt *e;
    Sint32 no;

    no = gdFsSearchName(name, wk->curdir, 0);
    if (no == 0) {
        return E_NOTFOUND;
    }
    e = wk->curdir->ent;
    e += no - 1;
    out->fad = e->fad + FAD_BIAS;
    out->fsize = e->fsize;
    out->flag = e->flag;
    return E_OK;
}

GDFS gdFsCreateHnG(GDFS h, Sint32 fid, Sint32 fad, Sint32 fsize)
{
    if (h->used != 0) {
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
    h->rdendcb = NULL;
    h->trendcb = NULL;
    h->errcb = NULL;
    h->gdchn = 0;
    h->gdchn_wait = 0;
    h->ex_err = 0;
    h->act = ACT_NONE;
    h->trflag = TR_READY;
    h->used = 1;
    h->tmode = gdg_fs_def_tmode;
    h->stat = ST_IDLE;
    h->err = E_OK;
    return h;
}

GDFS gdFsOpenG(const char *name, GDFS_DIRREC d)
{
    GDFS h;
    DirEnt *e;
    Sint32 no;
    Sint32 n;

    if (d == NULL) {
        d = wk->curdir;
    }
    no = gdFsSearchName(name, d, 0);
    if (no == 0) {
        gdFsSetGlobalErrG(E_NOTFOUND);
        return NULL;
    }
    for (n = 0, h = wk->hn; n < wk->max_open; n++, h++) {
        if (h->used == 0) {
            e = &d->ent[no - 1];
            gdFsCreateHnG(h, no, e->fad + FAD_BIAS, e->fsize);
            gdFsSetGlobalErrG(E_OK);
            return h;
        }
    }
    gdFsSetGlobalErrG(E_NOHNDL);
    return NULL;
}

GDFS gdFsOpenFastG(const char *name, GDFS_DIRREC d)
{
    return gdFsOpenG(name, d);
}

GDFS gdFsOpenRangeG(Sint32 first, Sint32 count)
{
    GDFS h;
    Sint32 n;

    if (first < FIRST_FAD) {
        gdFsSetGlobalErrG(E_ILLREQ);
        return NULL;
    }
    for (n = 0, h = wk->hn; n < wk->max_open; n++, h++) {
        if (h->used == 0) {
            gdFsCreateHnG(h, 0, first, count * SECTOR);
            gdFsSetGlobalErrG(E_OK);
            return h;
        }
    }
    gdFsSetGlobalErrG(E_NOHNDL);
    return NULL;
}

void gdFsExecServerG(void)
{
    wk->dcf->exec_server();
    if (wk->now != NULL) {
        gdFsGetStatG();
    }
}

Sint32 gdFsGetGlobalErrG(void)
{
    return wk->errstat;
}

GDFS gdFsGetWorkHnG(void)
{
    return wk->now;
}

GDFS gdFsGetSysHnG(void)
{
    return wk->sys;
}

Sint32 gdFsGetTocG(Sint32 type, void *buf)
{
    GDFS h;
    Sint32 old;
    Sint32 chn;
    Sint32 rc;

    h = gdFsReopenHn(wk->sys, 0, 0, 0);
    if (h == NULL) {
        return BUSY_ERR;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    chn = wk->dcf->get_toc(type, buf);
    if (chn != 0) {
        h->gdchn = chn;
        h->stat = ST_BUSY;
        h->wk->now = h;
    }
    set_imask(old);
    if (chn == 0) {
        rc = BUSY_ERR;
    } else {
        rc = gdFsWaitCompleteReq(h);
    }
    return rc;
}

Sint32 gdFsGetDrvStatG(void)
{
    Sint32 info[2];
    Bool ok;

    ok = wk->dcf->get_drv_stat(info);
    if (ok == 0) {
        return -1;
    }
    return info[0];
}

/* Start a request on the caller's h with interrupts masked and kick the server once. The caller's chn gets
   call's channel; 0 means it didn't start, and h is unchanged. */
#define SUBMIT(call, setup) \
    chn = call; \
    if (chn != 0) { \
        h->gdchn = chn; \
        h->stat = ST_BUSY; \
        setup \
        h->wk->now = h; \
        wk->dcf->exec_server(); \
    }

Sint32 gdFsReqDrvStatG(void)
{
    GDFS h;
    Sint32 old;
    Sint32 chn;

    h = gdFsReopenHn(wk->sys, 0, 0, 0);
    if (h == NULL) {
        return BUSY_ERR;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    SUBMIT(wk->dcf->get_scd(1, 14, wk->buf), h->act = ACT_DRVSTAT;)
    set_imask(old);
    if (chn == 0) {
        return BUSY_ERR;
    }
    return E_OK;
}

void gdFsEntryErrFuncAllG(ErrFn fn, void *arg)
{
    Sint32 old;

    old = get_imask();
    set_imask(MASK_ALL);
    wk->errcb = fn;
    wk->errcb_arg = arg;
    set_imask(old);
}

Sint32 gdFsDaPlayG(Sint32 first, Sint32 last, Sint32 reps)
{
    GDFS h;
    Sint32 old;
    Sint32 chn;

    /* under an app root, the caller's track APP_DA_TRACK is disc track root->track */
    if (root->mode == 1) {
        first += root->track - APP_DA_TRACK;
        last += root->track - APP_DA_TRACK;
    }
    if (first < FIRST_TRACK) {
        return BUSY_ERR;
    }
    h = gdFsReopenHn(wk->sys, 0, 0, 0);
    if (h == NULL) {
        return BUSY_ERR;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    SUBMIT(wk->dcf->da_play(first, last, reps),
           if (wk->gdc_ver >= DA_VER_MIN) {
               wk->da_on = 1;
               daMode = 1;
               daFirst = first;
               daLast = last;
               daReps = reps;
               h->fid = (Sint32)&daPlayFad;
               h->act = ACT_DAPOS;
           } else {
               h->act = ACT_CMD;
           })
    set_imask(old);
    if (chn == 0) {
        return BUSY_ERR;
    }
    return E_OK;
}

Sint32 gdFsDaPlaySctG(Sint32 first, Sint32 last, Sint32 reps)
{
    GDFS h;
    Sint32 old;
    Sint32 chn;

    if (first < FIRST_FAD) {
        return BUSY_ERR;
    }
    h = gdFsReopenHn(wk->sys, 0, 0, 0);
    if (h == NULL) {
        return BUSY_ERR;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    SUBMIT(wk->dcf->da_play_sct(first, last, reps),
           if (wk->gdc_ver >= DA_VER_MIN) {
               wk->da_on = 1;
               daMode = 2;
               daFirst = first;
               daLast = last;
               daReps = reps;
               h->fid = (Sint32)&daPlayFad;
               h->act = ACT_DAPOS;
           } else {
               h->act = ACT_CMD;
           })
    set_imask(old);
    if (chn == 0) {
        return BUSY_ERR;
    }
    return E_OK;
}

Sint32 gdFsDaStopG(void)
{
    GDFS h;
    Sint32 old;
    Sint32 chn;

    h = gdFsReopenHn(wk->sys, 0, 0, 0);
    if (h == NULL) {
        return BUSY_ERR;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    SUBMIT(wk->dcf->da_pause(),
           if (wk->da_on && wk->gdc_ver >= DA_VER_MIN) {
               h->fid = (Sint32)&daStopFad;
               h->act = ACT_DAPOS;
           } else {
               h->act = ACT_CMD;
           })
    set_imask(old);
    if (chn == 0) {
        return BUSY_ERR;
    }
    return E_OK;
}

Sint32 gdFsDaPauseG(void)
{
    GDFS h;
    Sint32 old;
    Sint32 chn;

    h = gdFsReopenHn(wk->sys, 0, 0, 0);
    if (h == NULL) {
        return BUSY_ERR;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    SUBMIT(wk->dcf->da_pause(),
           if (wk->da_on && wk->gdc_ver >= DA_VER_MIN) {
               h->fid = (Sint32)&daStopFad;
               h->act = ACT_DAPOS;
           } else {
               h->act = ACT_CMD;
           })
    set_imask(old);
    if (chn == 0) {
        return BUSY_ERR;
    }
    return E_OK;
}

/* Resume. If da_on is set and play and pause stored the same position, play the stored range
   again from its start with its stored repeat count, ignoring reps. Otherwise release with reps. */
Sint32 gdFsDaReleaseG(Sint32 reps)
{
    GDFS h;
    Sint32 old;
    Sint32 chn;

    h = gdFsReopenHn(wk->sys, 0, 0, 0);
    if (h == NULL) {
        return BUSY_ERR;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    if (wk->da_on && daPlayFad != daStopFad) {
        wk->da_on = 0;
    }
    if (wk->da_on && wk->gdc_ver >= DA_VER_MIN) {
        if (daMode == 1) {
            chn = wk->dcf->da_play(daFirst, daLast, daReps);
        } else {
            chn = wk->dcf->da_play_sct(daFirst, daLast, daReps);
        }
        if (chn != 0) {
            h->gdchn = chn;
            h->stat = ST_BUSY;
            h->fid = (Sint32)&daPlayFad;
            h->act = ACT_DAPOS;
            h->wk->now = h;
            wk->dcf->exec_server();
        }
    } else {
        SUBMIT(wk->dcf->da_release(reps), h->act = ACT_CMD;)
    }
    set_imask(old);
    if (chn == 0) {
        return BUSY_ERR;
    }
    return E_OK;
}

Sint32 gdFsDaGetInfoG(DaInfo *out)
{
    GDFS h;
    Sint32 old;
    Sint32 chn;

    h = gdFsReopenHn(wk->sys, 0, 0, 0);
    if (h == NULL) {
        return BUSY_ERR;
    }
    old = get_imask();
    set_imask(MASK_ALL);
    SUBMIT(wk->dcf->get_scd(0, 100, wk->buf),
           h->act = ACT_SUBCODE;
           h->fad = (Sint32)out;)
    set_imask(old);
    if (chn == 0) {
        return BUSY_ERR;
    }
    return E_OK;
}

Bool gdFsIsTrayOpenG(void)
{
    Sint32 st;

    if (wk->tray == 1) {
        return 1;
    }
    st = gdFsGetDrvStatG();
    if (st == 6) {
        wk->tray = 1;
        return 1;
    }
    if (st == 0) {
        gdFsReqDrvStatG();
    }
    return 0;
}
