/* mwGsc: forwards the disc calls to the linked file system module. */
#define NULL 0
#define FALSE 0
#define ERR_NO_MODULE (-400)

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

extern FileSystem mwg_gsc_fsg_i;

void mwGscFsgEntryErrFunc(Gdfs fs, ErrorFunc func, void *obj);

static FileSystem *module = NULL;

Sint32 mwGscFsiInit(void)
{
    module = &mwg_gsc_fsg_i;
    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    return 0;
}

Sint32 mwGscFsiReinit(void)
{
    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    return 0;
}

void mwGscFsiFinish(void)
{
    if (module != NULL) {
        module = NULL;
    }
}

Dir mwGscFsiCreateDirhn(void *buf, Sint32 entries)
{
    Dir dir;

    if (module == NULL) {
        return NULL;
    }
    dir = module->CreateDirhn(buf, entries);
    return dir;
}

Sint32 mwGscFsiLoadDir(char *name, Dir dir)
{
    Sint32 err;

    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    err = module->LoadDir(name, dir);
    return err;
}

Sint32 mwGscFsiSetDir(Dir dir)
{
    Sint32 err;

    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    err = module->SetDir(dir);
    return err;
}

Sint32 mwGscFsiChangeDir(char *name)
{
    Sint32 err;

    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    err = module->ChangeDir(name);
    return err;
}

Gdfs mwGscFsiOpen(char *name, Dir dir)
{
    Gdfs fs;

    if (module == NULL) {
        return NULL;
    }
    fs = module->Open(name, dir);
    return fs;
}

Gdfs mwGscFsiOpenRange(Sint32 start, Sint32 sectors)
{
    Gdfs fs;

    if (module == NULL) {
        return NULL;
    }
    fs = module->OpenRange(start, sectors);
    return fs;
}

void mwGscFsiClose(Gdfs fs)
{
    if (module != NULL) {
        module->Close(fs);
    }
}

Sint32 mwGscFsiSeek(Gdfs fs, Sint32 sector, Sint32 origin)
{
    Sint32 err;

    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    err = module->Seek(fs, sector, origin);
    return err;
}

Sint32 mwGscFsiTell(Gdfs fs)
{
    Sint32 sector;

    if (module == NULL) {
        return 0;
    }
    sector = module->Tell(fs);
    return sector;
}

Sint32 mwGscFsiCheckEof(Gdfs fs, Bool *at_end)
{
    Sint32 err;

    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    err = module->CheckEof(fs, at_end);
    return err;
}

Bool mwGscFsiGetFileSize(Gdfs fs, Sint32 *size)
{
    Bool known;

    if (module == NULL) {
        return FALSE;
    }
    known = module->GetFileSize(fs, size);
    return known;
}

Bool mwGscFsiGetFileSctSize(Gdfs fs, Sint32 *sectors)
{
    Bool known;

    if (module == NULL) {
        return FALSE;
    }
    known = module->GetFileSctSize(fs, sectors);
    return known;
}

Sint32 mwGscFsiReqRd32(Gdfs fs, Sint32 sectors, void *buf)
{
    Sint32 requested;

    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    requested = module->ReqRd32(fs, sectors, buf);
    return requested;
}

Sint32 mwGscFsiGetStat(Gdfs fs)
{
    Sint32 stat;

    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    stat = module->GetStat(fs);
    return stat;
}

Sint32 mwGscFsiGetErrStat(Gdfs fs)
{
    Sint32 err;

    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    err = module->GetErrStat(fs);
    return err;
}

Sint32 mwGscFsiGetNumRd(Gdfs fs)
{
    Sint32 bytes;

    if (module == NULL) {
        return 0;
    }
    bytes = module->GetNumRd(fs);
    return bytes;
}

Sint32 mwGscFsiStopRd(Gdfs fs)
{
    Sint32 err;

    if (module == NULL) {
        return ERR_NO_MODULE;
    }
    err = module->StopRd(fs);
    return err;
}

void mwGscFsiEntryErrFunc(Gdfs fs, ErrorFunc func, void *obj)
{
    mwGscFsgEntryErrFunc(fs, func, obj);
}

void mwGscFsiExecServer(void)
{
    if (module != NULL) {
        module->ExecServer();
    }
}
