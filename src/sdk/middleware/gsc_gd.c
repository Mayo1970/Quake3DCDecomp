/* mwGsc: disc access of a stream, with an error code for each failed call. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define SECTOR 2048
#define SEEK_FROM_START 0
#define MASK_ALL 15

#define ERR_COUNT (-100)
#define ERR_INIT (-102)
#define ERR_RESET (-103)
#define ERR_OPEN (-104)
#define ERR_SIZE (-105)
#define ERR_OPEN_RANGE (-106)
#define ERR_NO_FILE (-107)
#define ERR_SEEK (-108)
#define ERR_REQUEST (-109)
#define ERR_STAT (-110)

typedef long Sint32;
typedef Sint32 Bool;
typedef void *Sj;
typedef void *Gdfs;

enum { STAT_IDLE, STAT_COMPLETE, STAT_READ, STAT_SEEK, STAT_BUSY, STAT_ERR };

typedef struct {
    Sint32 state[16];
    Gdfs fs;
} GscStream;

Sint32 mwGscSetErrCode(Sint32 code);
Bool mwGscIsHnNull(void *handle);
Sint32 mwGscFsiInit(void);
Sint32 mwGscFsiReinit(void);
void mwGscFsiFinish(void);
Gdfs mwGscFsiOpen(char *name, void *dir);
Gdfs mwGscFsiOpenRange(Sint32 start, Sint32 sectors);
void mwGscFsiClose(Gdfs fs);
Bool mwGscFsiGetFileSize(Gdfs fs, Sint32 *size);
Sint32 mwGscFsiReqRd32(Gdfs fs, Sint32 sectors, void *buf);
Sint32 mwGscFsiGetNumRd(Gdfs fs);
Sint32 mwGscFsiGetStat(Gdfs fs);
Sint32 mwGscFsiSeek(Gdfs fs, Sint32 sector, Sint32 origin);
void mwGscFsiExecServer(void);
Sint32 mwGscGdStop(GscStream *gsc);
Sint32 gscGdLock(void);
void gscGdUnlock(Sint32 mask);

Sint32 mwGscGdInit(void)
{
    Sint32 err;

    err = mwGscFsiInit();
    if (err != 0) {
        return mwGscSetErrCode(ERR_INIT);
    }
    return 0;
}

Sint32 mwGscGdReset(void)
{
    Sint32 err;

    err = mwGscFsiReinit();
    if (err != 0) {
        return mwGscSetErrCode(ERR_RESET);
    }
    return 0;
}

void mwGscGdFinish(void)
{
    mwGscFsiFinish();
}

Gdfs mwGscGdOpenFname(char *name, Sint32 *size)
{
    Gdfs fs;
    Bool found;

    fs = mwGscFsiOpen(name, NULL);
    if (fs == NULL) {
        mwGscSetErrCode(ERR_OPEN);
        return NULL;
    }
    found = mwGscFsiGetFileSize(fs, size);
    if (found != TRUE) {
        mwGscSetErrCode(ERR_SIZE);
        return NULL;
    }
    return fs;
}

Gdfs mwGscGdOpenRange(Sint32 start, Sint32 sectors, Sint32 *size)
{
    Gdfs fs;

    fs = mwGscFsiOpenRange(start, sectors);
    if (fs == NULL) {
        mwGscSetErrCode(ERR_OPEN_RANGE);
        return NULL;
    }
    *size = sectors * SECTOR;
    return fs;
}

Sint32 mwGscGdClose(GscStream *gsc)
{
    Gdfs fs;
    Sint32 err;

    fs = gsc->fs;
    if (mwGscIsHnNull(fs)) {
        return mwGscSetErrCode(ERR_NO_FILE);
    }
    err = mwGscGdStop(gsc);
    mwGscFsiClose(fs);
    return err;
}

Sint32 mwGscGdStop(GscStream *gsc)
{
    Gdfs fs;

    fs = gsc->fs;
    if (mwGscIsHnNull(fs)) {
        return mwGscSetErrCode(ERR_NO_FILE);
    }
    return 0;
}

Sint32 mwGscGdReqRd(GscStream *gsc, Sint32 sectors, void *buf, Sint32 *requested)
{
    Gdfs fs;
    Sint32 n;

    fs = gsc->fs;
    if (mwGscIsHnNull(fs)) {
        return mwGscSetErrCode(ERR_NO_FILE);
    }
    n = mwGscFsiReqRd32(fs, sectors, buf);
    if (n < 0) {
        return mwGscSetErrCode(ERR_REQUEST);
    }
    *requested = n;
    return 0;
}

Sint32 mwGscGdGetNumRd(GscStream *gsc, Sint32 *bytes)
{
    Gdfs fs;

    fs = gsc->fs;
    if (mwGscIsHnNull(fs)) {
        return mwGscSetErrCode(ERR_NO_FILE);
    }
    *bytes = mwGscFsiGetNumRd(fs);
    if (*bytes < 0) {
        return mwGscSetErrCode(ERR_COUNT);
    }
    return 0;
}

Sint32 mwGscGdGetFsiStat(GscStream *gsc, Sint32 *stat)
{
    Sint32 err;
    Gdfs fs;

    err = 0;
    fs = gsc->fs;
    if (mwGscIsHnNull(fs)) {
        return mwGscSetErrCode(ERR_NO_FILE);
    }
    *stat = mwGscFsiGetStat(fs);
    switch (*stat) {
    case STAT_IDLE:
    case STAT_COMPLETE:
    case STAT_READ:
    case STAT_SEEK:
    case STAT_BUSY:
    case STAT_ERR:
        break;
    default:
        err = mwGscSetErrCode(ERR_STAT);
        break;
    }
    return err;
}

Sint32 mwGscGdIsFsiStatErr(GscStream *gsc)
{
    Gdfs fs;
    Sint32 stat;
    Bool failed;

    fs = gsc->fs;
    if (mwGscIsHnNull(fs)) {
        return mwGscSetErrCode(ERR_NO_FILE);
    }
    stat = mwGscFsiGetStat(fs);
    switch (stat) {
    case STAT_ERR:
        failed = TRUE;
        break;
    default:
        failed = FALSE;
        break;
    }
    return failed;
}

Bool mwGscGdIsComplete(GscStream *gsc)
{
    Sint32 stat;
    Bool done;

    mwGscGdGetFsiStat(gsc, &stat);
    switch (stat) {
    case STAT_COMPLETE:
        done = TRUE;
        break;
    default:
        done = FALSE;
        break;
    }
    return done;
}

Sint32 mwGscGdSeek(GscStream *gsc, Sint32 sector)
{
    Gdfs fs;
    Sint32 err;

    fs = gsc->fs;
    if (mwGscIsHnNull(fs)) {
        return mwGscSetErrCode(ERR_NO_FILE);
    }
    err = mwGscFsiSeek(fs, sector, SEEK_FROM_START);
    if (err != 0) {
        return mwGscSetErrCode(ERR_SEEK);
    }
    return 0;
}

void mwGscGdExecServer(void)
{
    Sint32 mask;

    mask = gscGdLock();
    mwGscFsiExecServer();
    gscGdUnlock(mask);
    return;  /* Keeps SHC from making the call a jump. */
}

Sint32 gscGdLock(void)
{
    Sint32 mask;

    mask = _builtin_get_imask();
    _builtin_set_imask(MASK_ALL);
    return mask;
}

void gscGdUnlock(Sint32 mask)
{
    _builtin_set_imask(mask);
}
