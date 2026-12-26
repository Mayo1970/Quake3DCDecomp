/* mwGsc: forwards the stream calls to the interface of the linked file system. */
#define NULL 0
#define ERR_STATIC (-1)
#define ERR_NO_INTERFACE (-11)

typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Uint32 a;
    Uint16 b;
    Uint16 c;
    Uint8 d[8];
} Uuid;

typedef struct GscStream GscStream;

typedef struct {
    void *base[3];
    Sint32 (*Init)(Sint32 streams, void *work);
    Sint32 (*Finish)(void);
    void (*ExecServer)(void);
    GscStream *(*OpenFname)(char *name, void *sj);
    GscStream *(*OpenRange)(Sint32 start, Sint32 sectors, void *sj);
    Sint32 (*Close)(GscStream *gsc);
    void *extra;
} GscInterface;

Uuid mwg_gsc_lid = { 0x6c6af8c0, 0x01f9, 0x11d2, { 0xa5, 0xa0, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };
GscInterface *mwg_gsc_i = NULL;

extern GscInterface mwg_gsc_lif;
extern Sint32 mwg_gsc_prevcnt;
extern Sint32 mwg_gsc_execstatic;

Sint32 mwGscInitOvl(Sint32 streams, void *work)
{
    Sint32 err;

    mwg_gsc_i = &mwg_gsc_lif;
    err = mwg_gsc_i->Init(streams, work);
    return err;
}

Sint32 mwGscFinish(void)
{
    Sint32 err;

    if (!mwg_gsc_execstatic) {
        err = mwg_gsc_i->Finish();
        if (err != 0) {
            return err;
        }
        if (!mwg_gsc_execstatic) {
            mwg_gsc_i = NULL;
        } else {
            err = ERR_STATIC;
        }
    } else {
        err = ERR_STATIC;
    }
    return err;
}

Sint32 mwGscFinishStatic(void)
{
    Sint32 err = 0;

    mwg_gsc_prevcnt--;
    if (mwg_gsc_prevcnt < 0) {
        mwg_gsc_prevcnt = 0;
    }
    if (mwg_gsc_prevcnt == 0) {
        err = mwg_gsc_i->Finish();
        if (err != 0) {
            return err;
        }
        mwg_gsc_i = NULL;
    }
    return err;
}

void mwGscExecServer(void)
{
    if (mwg_gsc_i != NULL) {
        mwg_gsc_i->ExecServer();
    }
}

GscStream *mwGscOpenFname(char *name, void *sj)
{
    GscStream *gsc;

    if (mwg_gsc_i == NULL) {
        return NULL;
    }
    gsc = mwg_gsc_i->OpenFname(name, sj);
    return gsc;
}

GscStream *mwGscOpenRange(Sint32 start, Sint32 sectors, void *sj)
{
    GscStream *gsc;

    if (mwg_gsc_i == NULL) {
        return NULL;
    }
    gsc = mwg_gsc_i->OpenRange(start, sectors, sj);
    return gsc;
}

Sint32 mwGscClose(GscStream *gsc)
{
    Sint32 err;

    if (mwg_gsc_i == NULL) {
        return ERR_NO_INTERFACE;
    }
    err = mwg_gsc_i->Close(gsc);
    return err;
}
