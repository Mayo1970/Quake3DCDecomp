/* CRI middleware mw_sdac (libsg_mwa64): the PCM players of the middleware on the Audio64 library. */
#define NULL 0

typedef unsigned long Uint32;
typedef long Sint32;
typedef unsigned char Uint8;
typedef Sint32 Bool;

#define MAX_PLAYERS 8
#define MAX_CHANNELS 2
#define RING_BYTES 0x4000
#define EXTRA_BYTES 32
#define BLOCK_BYTES 256
#define RING_BLOCKS (RING_BYTES / BLOCK_BYTES)
#define LEAST_VOLUME (-959)
#define TRIES 20
#define TRY_WAIT 3000
#define TRANSFER_DONE 802
#define STAT_DONE 1
#define STAT_BUSY 2

typedef struct MwSndRes MwSndRes;

/* The callers hold the players by this type of handle. */
typedef struct {
    struct MwAcCalls *calls;
} MwSnd;

typedef struct {
    Uint32 target;
    void *source;
    Uint32 size;
    Uint32 direction;
    Sint32 status;
    void *callback;
} AcTransfer;

typedef struct MwAc {
    struct MwAcCalls *calls;
    Bool used;
    Sint32 max_chan;
    Sint32 num_chan;
    Sint32 bits;
    Sint32 sfreq;
    MwSndRes *res[MAX_CHANNELS];
    Uint32 port[MAX_CHANNELS];
    Uint32 buf[MAX_CHANNELS];
    Sint32 bsize;
    AcTransfer trns[MAX_CHANNELS];
    AcTransfer trns_ex[MAX_CHANNELS];
    Sint32 to_bound;
    Sint32 vol;
    Sint32 pan[MAX_CHANNELS];
} MwAc;

typedef struct {
    void *base[3];
    void (*Init)(void *obj);
    void (*Finish)(void);
    MwSnd *(*OpenPort)(Sint32 nch);
} MwAcLib;

typedef struct MwAcCalls {
    void *base[3];
    void (*ClosePort)(MwSnd *snd);
    void (*Play)(MwSnd *snd);
    void (*Stop)(MwSnd *snd);
    Sint32 (*GetBufSize)(MwSnd *snd);
    void (*SetNumChan)(MwSnd *snd, Sint32 nch);
    Sint32 (*GetPlayPos)(MwSnd *snd, Sint32 ch);
    void (*SetSfreq)(MwSnd *snd, Sint32 sfreq);
    Sint32 (*GetSfreq)(MwSnd *snd);
    void (*SetBitPerSmpl)(MwSnd *snd, Sint32 bits);
    Sint32 (*GetBitPerSmpl)(MwSnd *snd);
    void (*SetVol)(MwSnd *snd, Sint32 vol);
    Sint32 (*GetVol)(MwSnd *snd);
    void (*SetPan)(MwSnd *snd, Sint32 ch, Sint32 pan);
    Sint32 (*GetPan)(MwSnd *snd, Sint32 ch);
    void (*SetExPrm)(MwSnd *snd, Sint32 kind, Sint32 a, Sint32 b);
    void (*GetExPrm)(MwSnd *snd, Sint32 kind, Sint32 *a, Sint32 *b);
    void (*Trns)(MwSnd *snd, Sint32 ch, Sint32 ofs, void *src, Sint32 nsmpl);
    Sint32 (*GetTrnsStat)(MwSnd *snd, Sint32 ch);
    Sint32 (*AdjstBufPause)(MwSnd *snd, Sint32 nsmpl, Sint32 *adjusted);
    Sint32 (*AdjstBufDscrd)(MwSnd *snd, Sint32 nsmpl);
} MwAcCalls;

void *memset(void *dst, int value, Uint32 size);
void mwRnaErrCallFunc(const char *msg, ...);
void mwSndResInit(void);
MwSndRes *mwSndResCreate(void);
void mwSndResDestroy(MwSndRes *res);
Uint32 mwSndResGetPno(MwSndRes *res);
Uint32 mwSndResGetBuf(MwSndRes *res);
Uint32 syTmrGetCount(void);
void acSystemDelay(Uint32 count);
Bool acGetTransferMode(Sint32 *mode);
Bool acSetTransferMode(Sint32 mode);
Bool acTransfer(AcTransfer *request);
Bool acG2Read(void *target, Uint32 source, Uint32 size);
Bool acDigiOpen(Uint32 port, Uint32 buf, Uint32 size, Sint32 type, Uint32 sfreq);
Bool acDigiClose(Uint32 port);
Bool acDigiSetLoopPoints(Uint32 port, Uint32 start, Uint32 end);
Bool acSetMultiPlayMask(Uint32 port, Uint32 *upper, Uint32 *lower);
Bool acDigiMultiPlay(Sint32 loop, Uint32 upper, Uint32 lower);
Bool acDigiMultiStop(Uint32 upper, Uint32 lower);
Bool acDigiGetCurrentReadPosition(Uint32 port, Uint32 *pos);
Bool acDigiSetSampleRate(Uint32 port, Uint32 sfreq);
Bool acDigiSetVolume(Uint32 port, Uint32 vol);
Bool acDigiSetPan(Uint32 port, Uint32 pan);

void mwAcInit(void *obj);
void mwAcFinish(void);
MwSnd *mwAcOpenPort(Sint32 nch);
void mwAcClosePort(MwSnd *snd);
void mwAcPlay(MwSnd *snd);
void mwAcStop(MwSnd *snd);
Sint32 mwAcGetBufSize(MwSnd *snd);
void mwAcSetNumChan(MwSnd *snd, Sint32 nch);
Sint32 mwAcGetPlayPos(MwSnd *snd, Sint32 ch);
void mwAcSetSfreq(MwSnd *snd, Sint32 sfreq);
Sint32 mwAcGetSfreq(MwSnd *snd);
void mwAcSetBitPerSmpl(MwSnd *snd, Sint32 bits);
Sint32 mwAcGetBitPerSmpl(MwSnd *snd);
void mwAcSetVol(MwSnd *snd, Sint32 vol);
Sint32 mwAcGetVol(MwSnd *snd);
void mwAcSetPan(MwSnd *snd, Sint32 ch, Sint32 pan);
Sint32 mwAcGetPan(MwSnd *snd, Sint32 ch);
void mwAcSetExPrm(MwSnd *snd, Sint32 kind, Sint32 a, Sint32 b);
void mwAcGetExPrm(MwSnd *snd, Sint32 kind, Sint32 *a, Sint32 *b);
void mwAcTrns(MwSnd *snd, Sint32 ch, Sint32 ofs, void *src, Sint32 nsmpl);
Sint32 mwAcGetTrnsStat(MwSnd *snd, Sint32 ch);
Sint32 mwAcAdjstBufPause(MwSnd *snd, Sint32 nsmpl, Sint32 *adjusted);
Sint32 mwAcAdjstBufDscrd(MwSnd *snd, Sint32 nsmpl);

const char *volatile mwg_ac_build = "\nmwAc Ver.1.33 Build:Mar 06 2000 20:49:53\n";

MwAcLib mwg_aclib_vtbl = { { NULL, NULL, NULL }, mwAcInit, mwAcFinish, mwAcOpenPort };

MwAcCalls mwg_ac_vtbl = {
    { NULL, NULL, NULL },
    mwAcClosePort,
    mwAcPlay,
    mwAcStop,
    mwAcGetBufSize,
    mwAcSetNumChan,
    mwAcGetPlayPos,
    mwAcSetSfreq,
    mwAcGetSfreq,
    mwAcSetBitPerSmpl,
    mwAcGetBitPerSmpl,
    mwAcSetVol,
    mwAcGetVol,
    mwAcSetPan,
    mwAcGetPan,
    mwAcSetExPrm,
    mwAcGetExPrm,
    mwAcTrns,
    mwAcGetTrnsStat,
    mwAcAdjstBufPause,
    mwAcAdjstBufDscrd,
};

MwAc mwg_ac_obj[MAX_PLAYERS];
Uint8 mwg_ac_pbuf[2 * BLOCK_BYTES];
Uint32 mwg_ac_tcnt[2];

void mwAcInit(void *obj)
{
    (void)obj;
    (void)mwg_ac_build;
    memset(mwg_ac_obj, 0, sizeof mwg_ac_obj);
    mwSndResInit();
}

void mwAcFinish(void)
{
    memset(mwg_ac_obj, 0, sizeof mwg_ac_obj);
}

MwAc *mwlAcAlloc(void)
{
    Sint32 i;
    MwAc *ac = NULL;

    for (i = 0; i < MAX_PLAYERS; i++) {
        if (!mwg_ac_obj[i].used) {
            ac = &mwg_ac_obj[i];
            break;
        }
    }
    return ac;
}

MwSnd *mwAcOpenPort(Sint32 nch)
{
    Sint32 try;
    Sint32 i;
    MwAc *ac;
    Sint32 j;
    Bool ok;

    if (nch < 1 || nch > MAX_CHANNELS) {
        mwRnaErrCallFunc("E1221:Illigal parameter(NCH) in mwSndOpenPort");
        return NULL;
    }
    ac = mwlAcAlloc();
    if (ac == NULL) {
        mwRnaErrCallFunc("E1222:Not enough instance(MWSND) in mwSndOpenPort");
        return NULL;
    }
    ac->calls = &mwg_ac_vtbl;
    for (i = 0; i < nch; i++) {
        ac->res[i] = mwSndResCreate();
        if (!ac->res[i]) {
            mwRnaErrCallFunc("E1223:Cannot create MWSBUF in mwSndOpenPort");
            for (j = 0; j < i; j++) {
                mwSndResDestroy(ac->res[j]);
            }
            return NULL;
        }
        ac->port[i] = mwSndResGetPno(ac->res[i]);
        ac->buf[i] = mwSndResGetBuf(ac->res[i]);
    }
    ac->bsize = RING_BYTES;
    for (i = 0; i < nch; i++) {
        for (try = 0; try < TRIES; try++) {
            ok = acDigiOpen(ac->port[i], ac->buf[i], ac->bsize, 0, 44100);
            if (ok == 1) {
                break;
            }
            acSystemDelay(TRY_WAIT);
        }
        if (try == TRIES) {
            mwRnaErrCallFunc("E1227:acDigiOpen fail in mwSndOpenPort");
            mwSndResDestroy(ac->res[i]);
            return NULL;
        }
        for (try = 0; try < TRIES; try++) {
            ok = acDigiSetLoopPoints(ac->port[i], 0, ac->bsize / 16 * 8);
            if (ok == 1) {
                break;
            }
            acSystemDelay(TRY_WAIT);
        }
        if (try == TRIES) {
            mwRnaErrCallFunc("E1227:acDigiOpen fail in mwSndOpenPort");
            mwSndResDestroy(ac->res[i]);
            return NULL;
        }
    }
    ac->max_chan = ac->num_chan = nch;
    ac->sfreq = 44100;
    ac->bits = 16;
    ac->to_bound = 0;
    ac->vol = 0;
    ac->used = 1;
    return (MwSnd *)ac;
}

void mwAcClosePort(MwSnd *snd)
{
    MwAc *ac = (MwAc *)snd;
    Sint32 i;
    Sint32 try;
    Bool ok;

    if (ac != NULL) {
        for (i = 0; i < ac->max_chan; i++) {
            mwSndResDestroy(ac->res[i]);
        }
        for (i = 0; i < ac->max_chan; i++) {
            for (try = 0; try < TRIES; try++) {
                ok = acDigiClose(ac->port[i]);
                if (ok == 1) {
                    break;
                }
                acSystemDelay(TRY_WAIT);
            }
            if (try == TRIES) {
                mwRnaErrCallFunc("E1226:acDigiClose fail in mwSndOpenPort");
            }
        }
        ac->max_chan = 0;
        ac->num_chan = 0;
        memset(ac, 0, sizeof *ac);
        ac->used = 0;
    }
}

void mwAcPlay(MwSnd *snd)
{
    MwAc *ac = (MwAc *)snd;
    Uint32 upper;
    Uint32 lower;
    Sint32 i;
    Sint32 try;
    Bool ok;

    upper = lower = 0;
    for (i = 0; i < ac->num_chan; i++) {
        ok = acSetMultiPlayMask(ac->port[i], &upper, &lower);
        if (ok == 0) {
            mwRnaErrCallFunc("E1230:acDigiMultiSetMask fail in mwSndSetNumChan");
        }
    }
    for (try = 0; try < TRIES; try++) {
        ok = acDigiMultiPlay(255, upper, lower);
        if (ok == 1) {
            break;
        }
        acSystemDelay(TRY_WAIT);
    }
    if (try == TRIES) {
        mwRnaErrCallFunc("E1228:acDigiMultiPlay fail in mwSndPlay");
    }
}

void mwAcStop(MwSnd *snd)
{
    MwAc *ac = (MwAc *)snd;
    Uint32 upper;
    Uint32 lower;
    Sint32 i;
    Sint32 try;
    Bool ok;

    upper = lower = 0;
    for (i = 0; i < ac->num_chan; i++) {
        ok = acSetMultiPlayMask(ac->port[i], &upper, &lower);
        if (ok == 0) {
            mwRnaErrCallFunc("E1230:acDigiMultiSetMask fail in mwSndSetNumChan");
        }
    }
    for (try = 0; try < TRIES; try++) {
        ok = acDigiMultiStop(upper, lower);
        if (ok == 1) {
            break;
        }
        acSystemDelay(TRY_WAIT);
    }
    if (try == TRIES) {
        mwRnaErrCallFunc("E1229:acDigiMultiStop fail in mwSndStop");
    }
}

Sint32 mwAcGetBufSize(MwSnd *snd)
{
    MwAc *ac = (MwAc *)snd;
    return ac->bsize / ac->bits * 8;
}

void mwAcSetNumChan(MwSnd *snd, Sint32 nch)
{
    MwAc *ac = (MwAc *)snd;
    ac->num_chan = nch;
}

Sint32 mwAcGetPlayPos(MwSnd *snd, Sint32 ch)
{
    MwAc *ac = (MwAc *)snd;
    Uint32 pos = -1;
    Sint32 try;
    Bool ok;

    for (try = 0; try < TRIES; try++) {
        ok = acDigiGetCurrentReadPosition(ac->port[ch], &pos);
        if (ok == 1) {
            break;
        }
        acSystemDelay(TRY_WAIT);
    }
    if (try == TRIES) {
        mwRnaErrCallFunc("E1231:acDigiGetCurrentReadPosition fail in mwSndGetPlayPos");
    }
    return pos;
}

void mwAcSetSfreq(MwSnd *snd, Sint32 sfreq)
{
    MwAc *ac = (MwAc *)snd;
    Sint32 i;
    Sint32 try;
    Bool ok;

    ac->sfreq = sfreq;
    for (i = 0; i < ac->max_chan; i++) {
        for (try = 0; try < TRIES; try++) {
            ok = acDigiSetSampleRate(ac->port[i], ac->sfreq);
            if (ok == 1) {
                break;
            }
            acSystemDelay(TRY_WAIT);
        }
        if (try == TRIES) {
            mwRnaErrCallFunc("E1231:acDigiGetCurrentReadPosition fail in mwSndGetPlayPos");
        }
    }
}

Sint32 mwAcGetSfreq(MwSnd *snd)
{
    MwAc *ac = (MwAc *)snd;
    return ac->sfreq;
}

void mwAcSetBitPerSmpl(MwSnd *snd, Sint32 bits)
{
    MwAc *ac = (MwAc *)snd;
    Sint32 type;
    Sint32 i;
    Sint32 try;
    Bool ok;

    mwAcStop(snd);
    if (bits == 16) {
        type = 0;
    } else if (bits == 8) {
        type = 1;
    } else if (bits == 4) {
        type = 3;
    } else {
        type = 0;
    }
    for (i = 0; i < ac->max_chan; i++) {
        for (try = 0; try < TRIES; try++) {
            ok = acDigiOpen(ac->port[i], ac->buf[i], ac->bsize, type, ac->sfreq);
            if (ok == 1) {
                break;
            }
            acSystemDelay(TRY_WAIT);
        }
        if (try == TRIES) {
            mwRnaErrCallFunc("E1238:acDigiOpen fail in mwSndSetBitPerSmpl");
        }
        for (try = 0; try < TRIES; try++) {
            ok = acDigiSetLoopPoints(ac->port[i], 0, ac->bsize / bits * 8);
            if (ok == 1) {
                break;
            }
            acSystemDelay(TRY_WAIT);
        }
        if (try == TRIES) {
            mwRnaErrCallFunc("E1238:acDigiOpen fail in mwSndSetBitPerSmpl");
        }
    }
    mwAcSetVol(snd, ac->vol);
    for (i = 0; i < ac->num_chan; i++) {
        mwAcSetPan(snd, i, ac->pan[i]);
    }
    ac->bits = bits;
}

Sint32 mwAcGetBitPerSmpl(MwSnd *snd)
{
    MwAc *ac = (MwAc *)snd;
    return ac->bits;
}

void mwAcSetVol(MwSnd *snd, Sint32 vol)
{
    MwAc *ac = (MwAc *)snd;
    Sint32 i;
    Sint32 try;
    Bool ok;
    Uint32 level;

    if (vol <= LEAST_VOLUME) {
        level = 0;
    } else if (vol >= 0) {
        level = 255;
    } else {
        level = (vol * 255 - 128) / LEAST_VOLUME;
        level = 255 - level;
    }
    ac->vol = vol;
    for (i = 0; i < ac->max_chan; i++) {
        for (try = 0; try < TRIES; try++) {
            ok = acDigiSetVolume(ac->port[i], level);
            if (ok == 1) {
                break;
            }
            acSystemDelay(TRY_WAIT);
        }
        if (try == TRIES) {
            mwRnaErrCallFunc("E1232:acDigiSetVolume fail in mwSndSetVol");
            break;
        }
    }
}

Sint32 mwAcGetVol(MwSnd *snd)
{
    MwAc *ac = (MwAc *)snd;
    return ac->vol;
}

void mwAcSetPan(MwSnd *snd, Sint32 ch, Sint32 pan)
{
    MwAc *ac = (MwAc *)snd;
    Sint32 aica_pan;
    Sint32 try;
    Bool ok;

    if (pan < 0) {
        aica_pan = 16 - pan;
    } else {
        aica_pan = 15 - pan;
    }
    ac->pan[ch] = pan;
    for (try = 0; try < TRIES; try++) {
        ok = acDigiSetPan(ac->port[ch], aica_pan);
        if (ok == 1) {
            break;
        }
        acSystemDelay(TRY_WAIT);
    }
    if (try == TRIES) {
        mwRnaErrCallFunc("E1233:acDigiSetPan fail in mwSndSetPan");
    }
}

Sint32 mwAcGetPan(MwSnd *snd, Sint32 ch)
{
    MwAc *ac = (MwAc *)snd;
    return ac->pan[ch];
}

void mwlAcSetFx(MwAc *ac, Sint32 a, Sint32 b)
{
    (void)ac;
    (void)a;
    (void)b;
}

void mwlAcGetFx(MwAc *ac, Sint32 *a, Sint32 *b)
{
    (void)ac;
    *a = 0;
    *b = 0;
}

void mwlAcSetPitch(MwAc *ac, Sint32 a, Sint32 b)
{
    (void)ac;
    (void)a;
    (void)b;
}

void mwlAcGetPitch(MwAc *ac, Sint32 *a, Sint32 *b)
{
    (void)ac;
    *a = 0;
    *b = 0;
}

void mwlAcSetDrctLvl(MwAc *ac, Sint32 a)
{
    (void)ac;
    (void)a;
}

Sint32 mwlAcGetDrctLvl(MwAc *ac)
{
    (void)ac;
    return 0;
}

void mwAcSetExPrm(MwSnd *snd, Sint32 kind, Sint32 a, Sint32 b)
{
    if (kind == 0) {
        mwlAcSetFx((MwAc *)snd, a, b);
    } else if (kind == 1) {
        mwlAcSetPitch((MwAc *)snd, a, b);
    } else if (kind == 2) {
        mwlAcSetDrctLvl((MwAc *)snd, a);
    }
}

void mwAcGetExPrm(MwSnd *snd, Sint32 kind, Sint32 *a, Sint32 *b)
{
    if (kind == 0) {
        mwlAcGetFx((MwAc *)snd, a, b);
    } else if (kind == 1) {
        mwlAcGetPitch((MwAc *)snd, a, b);
    } else if (kind == 2) {
        *a = mwlAcGetDrctLvl((MwAc *)snd);
        *b = 0;
    } else {
        *a = 0;
        *b = 0;
    }
}

void mwlAcTrnsDat(MwAc *ac, Sint32 ch, Sint32 ofs, void *src, Sint32 nsmpl)
{
    Sint32 size;
    Uint32 adr;
    Bool ok;

    size = nsmpl * ac->bits / 8;
    mwg_ac_tcnt[0] = syTmrGetCount();
    adr = ac->buf[ch] + ofs * ac->bits / 8;
    ac->trns[ch].target = adr;
    ac->trns[ch].source = src;
    ac->trns[ch].size = size;
    ac->trns[ch].direction = 0;
    ac->trns[ch].callback = NULL;
    ok = acTransfer(&ac->trns[ch]);
    if (ok == 0) {
        mwRnaErrCallFunc("E1234:acG2Write fail in mwSndTransDat");
        return;
    }
    mwg_ac_tcnt[1] = syTmrGetCount();
}

void mwlAcTrnsEx(MwAc *ac, Sint32 ch, Sint32 ofs, void *src)
{
    Uint32 adr;
    Bool ok;

    adr = ac->buf[ch] + ofs * ac->bits / 8;
    ac->trns_ex[ch].target = adr;
    ac->trns_ex[ch].source = src;
    ac->trns_ex[ch].size = EXTRA_BYTES;
    ac->trns_ex[ch].direction = 0;
    ac->trns_ex[ch].callback = NULL;
    ok = acTransfer(&ac->trns_ex[ch]);
    if (ok == 0) {
        mwRnaErrCallFunc("E1235:acG2Write fail in mwSndTransEx");
    }
}

void mwAcTrns(MwSnd *snd, Sint32 ch, Sint32 ofs, void *src, Sint32 nsmpl)
{
    MwAc *ac = (MwAc *)snd;
    mwlAcTrnsDat(ac, ch, ofs, src, nsmpl);
    if (ofs == 0) {
        Sint32 end = ofs + ac->bsize / ac->bits * 8;

        mwlAcTrnsEx(ac, ch, end, src);
    }
}

Sint32 mwAcGetTrnsStat(MwSnd *snd, Sint32 ch)
{
    MwAc *ac = (MwAc *)snd;
    Sint32 stat;

    if (ac->trns[ch].status == TRANSFER_DONE) {
        stat = STAT_DONE;
    } else {
        stat = STAT_BUSY;
    }
    return stat;
}

void mwlAcCopySndToWrk(MwAc *ac, Sint32 ch, void *dst, Sint32 ofs, Sint32 nsmpl)
{
    void *adr;
    Sint32 size;
    Bool ok;

    adr = (void *)(ofs * ac->bits / 8 + ac->buf[ch]);
    size = nsmpl * ac->bits / 8;
    ok = acG2Read(dst, (Uint32)adr, size);
    if (ok == 0) {
        mwRnaErrCallFunc("E1236:acG2Read fail in mwlAcCopySndToWrk");
    }
}

void mwlAcAlign256(MwAc *ac, Sint32 ch, Sint32 nsmpl)
{
    Sint32 block = BLOCK_BYTES / ac->bits * 8;
    Sint32 rest;
    Sint32 read;
    Sint32 write;
    Sint32 i;
    Sint32 num;
    Uint8 *buf[2];

    rest = nsmpl % block;
    if (rest > 0) {
        Uint8 *work;

        buf[0] = work = mwg_ac_pbuf;
        read = write = 0;
        mwlAcCopySndToWrk(ac, ch, buf[0], read, rest);
        read += rest;
        buf[1] = work + block;
        for (i = 0; i < RING_BLOCKS; i++) {
            if (i == RING_BLOCKS - 1) {
                num = block - rest;
            } else {
                num = block;
            }
            mwlAcCopySndToWrk(ac, ch, buf[1], read, num);
            mwlAcTrnsDat(ac, ch, write, buf[1], num);
            read += num;
            write += num;
        }
        mwlAcTrnsDat(ac, ch, write, buf[0], rest);
    }
}

void mwlAcCalcNumTrans(Sint32 nsmpl, Sint32 shift, Sint32 *num)
{
    Sint32 divisor;

    (void)nsmpl;
    if (shift == 0) {
        *num = 0;
        return;
    } else {
        for (*num = 1, divisor = 2; *num <= RING_BLOCKS; divisor *= 2) {
            if (shift % divisor != 0) {
                break;
            }
            *num *= 2;
        }
    }
}

void mwlAcReplaceDat(MwAc *ac, Sint32 ch, Sint32 shift, Sint32 num)
{
    Sint32 block = BLOCK_BYTES / ac->bits * 8;
    Uint8 *work;
    Sint32 at[2];
    Uint8 *buf[2];
    Uint8 *swap;
    Sint32 i;
    Sint32 j;
    Sint32 moves;
    Sint32 ofs;

    buf[0] = work = mwg_ac_pbuf;
    buf[1] = work + BLOCK_BYTES;
    for (i = 0; i < num; i++) {
        at[0] = (shift + i) % RING_BLOCKS;
        ofs = at[0] * block;
        mwlAcCopySndToWrk(ac, ch, buf[0], ofs, block);
        moves = RING_BLOCKS / num;
        for (j = 0; j < moves; j++) {
            at[1] = (at[0] - shift + RING_BLOCKS) % RING_BLOCKS;
            ofs = at[1] * block;
            mwlAcCopySndToWrk(ac, ch, buf[1], ofs, block);
            mwlAcTrnsDat(ac, ch, ofs, buf[0], block);
            at[0] = at[1];
            swap = buf[0];
            buf[0] = buf[1];
            buf[1] = swap;
        }
    }
}

Sint32 mwAcAdjstBufPause(MwSnd *snd, Sint32 nsmpl, Sint32 *adjusted)
{
    MwAc *ac = (MwAc *)snd;
    Sint32 mode;
    Sint32 block;
    Sint32 nblock;
    Sint32 rest;
    Sint32 i;
    Sint32 num;
    Sint32 shift;

    acGetTransferMode(&mode);
    acSetTransferMode(0);
    block = BLOCK_BYTES / ac->bits * 8;
    i = 0;
    nblock = nsmpl / block;
    rest = (block - nsmpl % block) % block;
    for (; i < ac->num_chan; i++) {
        shift = nblock;
        ac->to_bound = rest;
        if (ac->to_bound > 0) {
            shift++;
        }
        mwlAcCalcNumTrans(nsmpl, shift, &num);
        mwlAcReplaceDat(ac, i, shift, num);
    }
    *adjusted = nsmpl + ac->to_bound;
    acSetTransferMode(mode);
    return ac->to_bound;
}

Sint32 mwAcAdjstBufDscrd(MwSnd *snd, Sint32 nsmpl)
{
    MwAc *ac = (MwAc *)snd;
    Sint32 nblock;
    Sint32 block = BLOCK_BYTES / ac->bits * 8;
    Sint32 num;
    Sint32 i;
    Sint32 result;
    Sint32 mode;

    nblock = nsmpl / block;
    if (nblock <= 0) {
        return 0;
    }
    ac->to_bound = block - nsmpl % block;
    mwlAcCalcNumTrans(nsmpl, nblock, &num);
    acGetTransferMode(&mode);
    acSetTransferMode(0);
    for (i = 0; i < ac->num_chan; i++) {
        mwlAcReplaceDat(ac, i, nblock, num);
    }
    acSetTransferMode(mode);
    result = nblock * block;
    return result;
}

MwAcLib *mwSndGetLibHn(void)
{
    return &mwg_aclib_vtbl;
}
