/* Shinobi gdFs 1.11 interface: public gdFs calls forwarded through the installed function table. */
typedef unsigned char Uint8;
typedef unsigned long Uint32;
typedef long Sint32;
typedef long Bool;

#define NULL ((void *)0)

typedef struct Hn *GDFS;
typedef struct DirTbl *GDFS_DIRREC;
typedef struct DirInfo DirInfo;
typedef struct DaInfo DaInfo;
typedef void (*ErrFn)(void *, Sint32);
typedef struct Lif Lif;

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

extern const Lif gdg_fs_lif_tbl;
static Lif *lif = NULL;

/* Forward to the table, or return the fallback while no file system is installed. */
#define FWD(fallback, call) \
    if (lif != NULL) { \
        return lif->call; \
    } \
    return fallback;

Sint32 gdFsReadW(Sint32 fad, Sint32 n, void *buf) { FWD(0, read_w(fad, n, buf)) }
Sint32 gdFsSetGlobalErr(Sint32 err) { FWD(0, set_err(err)) }
Sint32 gdFsGetGlobalErr(void) { FWD(0, get_err()) }

Sint32 gdFsInitOvl(Sint32 max_open, void *work, Sint32 max_dirent, void *dirbuf)
{
    Sint32 rc;

    lif = (Lif *)&gdg_fs_lif_tbl;
    rc = lif->init(max_open, work, max_dirent, dirbuf, lif);
    return rc;
}

Sint32 gdFsReinit(void) { FWD(-1, reinit()) }

void gdFsFinish(void)
{
    if (lif != NULL) {
        lif->finish();
        lif = NULL;
    }
}

GDFS gdFsCreateHn(GDFS h, Sint32 fid, Sint32 fad, Sint32 size) { FWD(NULL, create_hn(h, fid, fad, size)) }
Sint32 gdFsLoadDir(const char *name, GDFS_DIRREC d) { FWD(0, load_dir(name, d)) }
Sint32 gdFsLoadDirFast(const char *name, GDFS_DIRREC d) { FWD(0, load_dir_fast(name, d)) }
Sint32 gdFsSetDir(GDFS_DIRREC d) { FWD(0, set_dir(d)) }
Sint32 gdFsGetDirInfo(const char *name, DirInfo *out) { FWD(0, dir_info(name, out)) }
GDFS gdFsOpen(const char *name, GDFS_DIRREC d) { FWD(NULL, open(name, d)) }
GDFS gdFsOpenFast(const char *name, GDFS_DIRREC d) { FWD(NULL, open_fast(name, d)) }
GDFS gdFsOpenRange(Sint32 first, Sint32 n) { FWD(NULL, open_range(first, n)) }
GDFS gdFsGetWorkHn(void) { FWD(NULL, work_hn()) }
GDFS gdFsGetSysHn(void) { FWD(NULL, sys_hn()) }

void gdFsExecServer(void)
{
    if (lif != NULL) {
        lif->server();
    }
}

void gdFsEntryErrFuncAll(ErrFn fn, void *arg)
{
    if (lif != NULL) {
        lif->err_func(fn, arg);
    }
}

Sint32 gdFsGetToc(Sint32 type, void *buf) { FWD(0, get_toc(type, buf)) }
Sint32 gdFsGetDrvStat(void) { FWD(0, drv_stat()) }
Sint32 gdFsReqDrvStat(void) { FWD(0, req_drv_stat()) }
Sint32 gdFsDaPlay(Sint32 first, Sint32 last, Sint32 reps) { FWD(0, da_play(first, last, reps)) }
Sint32 gdFsDaPlaySct(Sint32 first, Sint32 last, Sint32 reps) { FWD(0, da_play_sct(first, last, reps)) }
Sint32 gdFsDaStop(void) { FWD(0, da_stop()) }
Sint32 gdFsDaPause(void) { FWD(0, da_pause()) }
Sint32 gdFsDaRelease(Sint32 reps) { FWD(0, da_release(reps)) }
Sint32 gdFsDaGetInfo(DaInfo *out) { FWD(0, da_info(out)) }
Bool gdFsIsTrayOpen(void) { FWD(0, tray_open()) }
