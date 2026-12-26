/* mwGsc: file system module for the GDFS library of Shinobi. */
#define NULL 0

typedef long Sint32;
typedef Sint32 Bool;
typedef void *Gdfs;
typedef void *Dir;
typedef void (*ErrorFunc)(void *obj, Sint32 err);

typedef struct {
    void *base[3];
    Sint32 (*Init)(void);
    Sint32 (*Reinit)(void);
    void (*Finish)(void);
    Dir (*CreateDirhn)(void *buf, Sint32 entries);
    Sint32 (*LoadDir)(char *name, Dir dir);
    Sint32 (*SetDir)(Dir dir);
    Sint32 (*ChangeDir)(char *name);
    Gdfs (*Open)(char *name, Dir dir);
    Gdfs (*OpenRange)(Sint32 start, Sint32 sectors);
    void (*Close)(Gdfs fs);
    Sint32 (*Seek)(Gdfs fs, Sint32 sector, Sint32 origin);
    Sint32 (*Tell)(Gdfs fs);
    Sint32 (*CheckEof)(Gdfs fs, Bool *at_end);
    Bool (*GetFileSize)(Gdfs fs, Sint32 *size);
    Bool (*GetFileSctSize)(Gdfs fs, Sint32 *sectors);
    Sint32 (*ReqRd32)(Gdfs fs, Sint32 sectors, void *buf);
    Sint32 (*GetStat)(Gdfs fs);
    Sint32 (*GetErrStat)(Gdfs fs);
    Sint32 (*GetNumRd)(Gdfs fs);
    Sint32 (*StopRd)(Gdfs fs);
    void (*ExecServer)(void);
} FileSystem;

Dir gdFsCreateDirhn(void *buf, Sint32 entries);
Sint32 gdFsLoadDir(char *name, Dir dir);
Sint32 gdFsSetDir(Dir dir);
Sint32 gdFsChangeDir(char *name);
Gdfs gdFsOpen(char *name, Dir dir);
Gdfs gdFsOpenRange(Sint32 start, Sint32 sectors);
void gdFsClose(Gdfs fs);
Sint32 gdFsSeek(Gdfs fs, Sint32 sector, Sint32 origin);
Sint32 gdFsTell(Gdfs fs);
Sint32 gdFsCheckEof(Gdfs fs, Bool *at_end);
Bool gdFsGetFileSize(Gdfs fs, Sint32 *size);
Bool gdFsGetFileSctSize(Gdfs fs, Sint32 *sectors);
Sint32 gdFsReqRd32(Gdfs fs, Sint32 sectors, void *buf);
Sint32 gdFsGetStat(Gdfs fs);
Sint32 gdFsGetErrStat(Gdfs fs);
Sint32 gdFsGetNumRd(Gdfs fs);
Sint32 gdFsStopRd(Gdfs fs);
void gdFsEntryErrFunc(Gdfs fs, ErrorFunc func, void *obj);
void gdFsExecServer(void);

Sint32 mwGscFsgInit(void);
Sint32 mwGscFsgReinit(void);
void mwGscFsgFinish(void);
Dir mwGscFsgCreateDirhn(void *buf, Sint32 entries);
Sint32 mwGscFsgLoadDir(char *name, Dir dir);
Sint32 mwGscFsgSetDir(Dir dir);
Sint32 mwGscFsgChangeDir(char *name);
Gdfs mwGscFsgOpen(char *name, Dir dir);
Gdfs mwGscFsgOpenRange(Sint32 start, Sint32 sectors);
void mwGscFsgClose(Gdfs fs);
Sint32 mwGscFsgSeek(Gdfs fs, Sint32 sector, Sint32 origin);
Sint32 mwGscFsgTell(Gdfs fs);
Sint32 mwGscFsgCheckEof(Gdfs fs, Bool *at_end);
Bool mwGscFsgGetFileSize(Gdfs fs, Sint32 *size);
Bool mwGscFsgGetFileSctSize(Gdfs fs, Sint32 *sectors);
Sint32 mwGscFsgReqRd32(Gdfs fs, Sint32 sectors, void *buf);
Sint32 mwGscFsgGetStat(Gdfs fs);
Sint32 mwGscFsgGetErrStat(Gdfs fs);
Sint32 mwGscFsgGetNumRd(Gdfs fs);
Sint32 mwGscFsgStopRd(Gdfs fs);
void mwGscFsgExecServer(void);

const char mwg_gsc_fsi_mod[] = "FSI Module: FSG / SHINOBI(GDFS)";

FileSystem mwg_gsc_fsg_i = {
    { NULL, NULL, NULL },
    mwGscFsgInit,
    mwGscFsgReinit,
    mwGscFsgFinish,
    mwGscFsgCreateDirhn,
    mwGscFsgLoadDir,
    mwGscFsgSetDir,
    mwGscFsgChangeDir,
    mwGscFsgOpen,
    mwGscFsgOpenRange,
    mwGscFsgClose,
    mwGscFsgSeek,
    mwGscFsgTell,
    mwGscFsgCheckEof,
    mwGscFsgGetFileSize,
    mwGscFsgGetFileSctSize,
    mwGscFsgReqRd32,
    mwGscFsgGetStat,
    mwGscFsgGetErrStat,
    mwGscFsgGetNumRd,
    mwGscFsgStopRd,
    mwGscFsgExecServer,
};

/* Original bug: the result is never set. The caller gets whatever r0 holds. */
Sint32 mwGscFsgInit(void)
{
    Sint32 err;

    return err;
}

/* Original bug: the same. */
Sint32 mwGscFsgReinit(void)
{
    Sint32 err;

    return err;
}

void mwGscFsgFinish(void)
{
}

Dir mwGscFsgCreateDirhn(void *buf, Sint32 entries)
{
    Dir dir;

    dir = gdFsCreateDirhn(buf, entries);
    return dir;
}

Sint32 mwGscFsgLoadDir(char *name, Dir dir)
{
    Sint32 err;

    err = gdFsLoadDir(name, dir);
    return err;
}

Sint32 mwGscFsgSetDir(Dir dir)
{
    Sint32 err;

    err = gdFsSetDir(dir);
    return err;
}

Sint32 mwGscFsgChangeDir(char *name)
{
    Sint32 err;

    err = gdFsChangeDir(name);
    return err;
}

Gdfs mwGscFsgOpen(char *name, Dir dir)
{
    Gdfs opened;

    opened = gdFsOpen(name, dir);
    return opened;
}

Gdfs mwGscFsgOpenRange(Sint32 start, Sint32 sectors)
{
    Gdfs opened;

    opened = gdFsOpenRange(start, sectors);
    return opened;
}

void mwGscFsgClose(Gdfs fs)
{
    gdFsClose(fs);
}

Sint32 mwGscFsgSeek(Gdfs fs, Sint32 sector, Sint32 origin)
{
    Sint32 err;

    err = gdFsSeek(fs, sector, origin);
    return err;
}

Sint32 mwGscFsgTell(Gdfs fs)
{
    Sint32 sector;

    sector = gdFsTell(fs);
    return sector;
}

Sint32 mwGscFsgCheckEof(Gdfs fs, Bool *at_end)
{
    Sint32 err;

    err = gdFsCheckEof(fs, at_end);
    return err;
}

Bool mwGscFsgGetFileSize(Gdfs fs, Sint32 *size)
{
    Bool known;

    known = gdFsGetFileSize(fs, size);
    return known;
}

Bool mwGscFsgGetFileSctSize(Gdfs fs, Sint32 *sectors)
{
    Bool known;

    known = gdFsGetFileSctSize(fs, sectors);
    return known;
}

Sint32 mwGscFsgReqRd32(Gdfs fs, Sint32 sectors, void *buf)
{
    Sint32 requested;

    requested = gdFsReqRd32(fs, sectors, buf);
    return requested;
}

Sint32 mwGscFsgGetStat(Gdfs fs)
{
    Sint32 stat;

    stat = gdFsGetStat(fs);
    return stat;
}

Sint32 mwGscFsgGetErrStat(Gdfs fs)
{
    Sint32 err;

    err = gdFsGetErrStat(fs);
    return err;
}

Sint32 mwGscFsgGetNumRd(Gdfs fs)
{
    Sint32 bytes;

    bytes = gdFsGetNumRd(fs);
    return bytes;
}

Sint32 mwGscFsgStopRd(Gdfs fs)
{
    Sint32 err;

    err = gdFsStopRd(fs);
    return err;
}

void mwGscFsgEntryErrFunc(Gdfs fs, ErrorFunc func, void *obj)
{
    gdFsEntryErrFunc(fs, func, obj);
}

void mwGscFsgExecServer(void)
{
    gdFsExecServer();
}
