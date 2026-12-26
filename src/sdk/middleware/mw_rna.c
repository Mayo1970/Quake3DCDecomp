/* CRI mwRna 1.33: plays the samples of stream joints through the ring buffers of the sound library. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define PLAYERS 8
#define CHANNELS 2
#define NEVER 0x7fffffff
#define DMA_BYTES 32
#define ADPCM_BITS 4
#define SILENCE_BYTES 2048
#define SILENCE_WORDS (SILENCE_BYTES / (Sint32)sizeof(Uint32))
#define DEFAULT_START 8192
#define MIN_VOLUME (-999)
#define MAX_PAN 15
#define MAX_FX_CHANNEL 16
#define MIN_LEVEL (-45)
#define POLLS 200
#define SPINS 5000
#define NO_HANDLE "E1205:Illigal parameter (MWRNA=NULL)"
#define SJ_NULL_MSG "E1212:mwlRnaStartTrans rna->sj=NULL"

#define SJ_COUNT(sj, side) (*(sj)->funcs->count)(sj, side)
#define SJ_GET(sj, side, bytes, chunk) (*(sj)->funcs->get_chunk)(sj, side, bytes, chunk)
#define SJ_UNGET(sj, side, chunk) (*(sj)->funcs->unget_chunk)(sj, side, chunk)
#define SJ_PUT(sj, side, chunk) (*(sj)->funcs->put_chunk)(sj, side, chunk)

/* Samples in one DMA block, and samples to bytes. */
#define BLOCK(rna) (DMA_BYTES / (rna)->bits * 8)
#define BYTES(rna, samples) ((samples) * (rna)->bits / 8)
#define SAMPLES(rna, bytes) ((bytes) / (rna)->bits * 8)
#define SMALLER(a, b) ((a) < (b) ? (a) : (b))

typedef unsigned char Uint8;
typedef signed char Sint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

enum { SJ_FREE, SJ_DATA };
enum { TRANSFER = 1, PLAY = 2, AUTO = 4 };
enum { EX_FX, EX_PITCH, EX_DIRECT_LEVEL, EX_FILTER, EX_HEADER };

typedef struct {
    char *data;
    Sint32 len;
} Chunk;

typedef struct Joint Joint;

typedef struct {
    void (*query)(void);
    void (*add_ref)(void);
    void (*release)(void);
    void (*destroy)(Joint *sj);
    void *(*uuid)(Joint *sj);
    void (*reset)(Joint *sj);
    void (*get_chunk)(Joint *sj, Sint32 side, Sint32 bytes, Chunk *chunk);
    void (*unget_chunk)(Joint *sj, Sint32 side, Chunk *chunk);
    void (*put_chunk)(Joint *sj, Sint32 side, Chunk *chunk);
    Sint32 (*count)(Joint *sj, Sint32 side);
} JointFuncs;

struct Joint {
    JointFuncs *funcs;
};

typedef struct Port Port;

typedef struct {
    void *unknown[3];
    void (*close)(Port *port);
    void (*play)(Port *port);
    void (*stop)(Port *port);
    Sint32 (*buffer_samples)(Port *port);
    void (*set_channels)(Port *port, Sint32 channels);
    Sint32 (*position)(Port *port, Sint32 channel);
    void (*set_rate)(Port *port, Sint32 rate);
    Sint32 (*rate)(Port *port);
    void (*set_bits)(Port *port, Sint32 bits);
    Sint32 (*bits)(Port *port);
    void (*set_volume)(Port *port, Sint32 volume);
    Sint32 (*volume)(Port *port);
    void (*set_pan)(Port *port, Sint32 channel, Sint32 pan);
    Sint32 (*pan)(Port *port, Sint32 channel);
    void (*set_extra)(Port *port, Sint32 kind, Sint32 a, Sint32 b);
    void (*get_extra)(Port *port, Sint32 kind, Sint32 *a, Sint32 *b);
    void (*transfer)(Port *port, Sint32 channel, Sint32 position, void *data, Sint32 samples);
    Bool (*transfer_done)(Port *port, Sint32 channel);
    Sint32 (*move_to_start)(Port *port, Sint32 position, Sint32 *moved);
} PortFuncs;

struct Port {
    PortFuncs *funcs;
};

typedef struct {
    void *unknown[3];
    void (*init)(void *arg);
    void (*finish)(void);
    Port *(*open_port)(Sint32 channels);
} SoundLib;

typedef struct {
    Uint8 used;
    Uint8 status;
    Uint8 max_channels;
    Uint8 channels;
    Uint8 underrun;
    Uint8 copying;
    Uint8 flush;
    Uint8 paused;
    Sint32 bits;
    Sint32 rate;
    Joint *sj[CHANNELS];
    Chunk chunks[CHANNELS];
    Sint32 buffer_samples;
    Sint32 write_at;
    Sint32 read_at;
    Sint32 queued;
    Port *port;
    Sint32 copy_samples;
    Sint32 start_at;
    Sint32 start_samples;
    Sint32 played;
    Sint32 written;
    Sint32 silence_at;
    Sint32 silence_written;
    Sint32 silence_samples;
    Bool dma_active;
    Sint32 volume;
    Sint32 pan[CHANNELS];
    Sint32 fx_channel;
    Sint32 fx_level;
    Sint32 semitones;
    Sint32 cents;
    Sint32 cutoff;
    Sint32 resonance;
    Sint32 direct_level;
    Sint32 switches;
    Bool hold;
} Rna;

void *memset(void *dst, int value, unsigned long size);
SoundLib *mwSndGetLibHn(void);
void mwRnaInitCs(void);
void mwRnaFinishCs(void);
void mwRnaErrEntryFunc(void (*func)(void *obj, char *text), void *obj);
void mwRnaErrCallFunc(const char *format, ...);
void LSC_LockCrs(Sint32 *mask);
void LSC_UnlockCrs(Sint32 *mask);
void SJ_SplitChunk(Chunk *chunk, Sint32 len, Chunk *first, Chunk *second);

void mwRnaDestroy(Rna *rna);
void mwRnaStop(Rna *rna);
void mwRnaSetTransSw(Rna *rna, Sint32 on);
void mwRnaSetPlaySw(Rna *rna, Sint32 on);
void mwRnaAdjustBuf(Rna *rna);
Sint32 mwRnaGetTransSw(Rna *rna);
Sint32 mwRnaGetPlaySw(Rna *rna);
void mwRnaSetNumChan(Rna *rna, Sint32 channels);
void mwRnaSetBitPerSmpl(Rna *rna, Sint32 bits);
void mwRnaSetSfreq(Rna *rna, Sint32 rate);
void mwRnaSetOutPan(Rna *rna, Sint32 channel, Sint32 pan);
Sint32 mwRnaGetSfreq(Rna *rna);

const char *volatile mwg_rna_build = "\nmwRna Ver.1.33 Build:Mar 06 2000 20:49:50\n";
Sint32 mwg_rna_init = 0;
SoundLib *mwg_rna_lib = NULL;
void *mwg_rna_lib_arg = NULL;
Sint32 mwg_rna_wait = 0;
Sint32 mwg_rna_busy = 0;
Rna mwg_rna_obj[PLAYERS];
Uint32 mwg_rna_silence[(SILENCE_BYTES + DMA_BYTES) / sizeof(Uint32)];
Uint32 mwg_rna_adpcm_silence[(SILENCE_BYTES + DMA_BYTES) / sizeof(Uint32)];
Uint32 mwg_rna_times[2];

void mwlRnaSetSvrInt(void)
{
}

void mwRnaInit(void)
{
    Sint32 i;
    Uint32 *word;
    Sint32 words;

    (void)mwg_rna_build;
    if (mwg_rna_init == 0) {
        mwRnaInitCs();
        memset(mwg_rna_obj, 0, sizeof(mwg_rna_obj));
        memset(mwg_rna_silence, 0, sizeof(mwg_rna_silence));
        /* Original bug: the last 32 bytes stay zero, and a transfer can start up to 32 bytes into the buffer. */
        word = mwg_rna_adpcm_silence;
        words = SILENCE_WORDS;
        for (i = 0; i < words; i++)
            *word++ = 0x80808080UL;
        if (mwg_rna_lib == NULL)
            mwg_rna_lib = mwSndGetLibHn();
        (*mwg_rna_lib->init)(mwg_rna_lib_arg);
        mwlRnaSetSvrInt();
        mwRnaErrEntryFunc(NULL, NULL);
    }
    mwg_rna_init++;
}

void mwRnaFinish(void)
{
    Sint32 i;
    Uint32 *word;
    Sint32 words;

    mwg_rna_init--;
    if (mwg_rna_init == 0) {
        for (i = 0; i < PLAYERS; i++) {
            if (mwg_rna_obj[i].used == TRUE)
                mwRnaStop(&mwg_rna_obj[i]);
        }
        for (i = 0; i < PLAYERS; i++) {
            if (mwg_rna_obj[i].used == TRUE)
                mwRnaDestroy(&mwg_rna_obj[i]);
        }
        memset(mwg_rna_obj, 0, sizeof(mwg_rna_obj));
        memset(mwg_rna_silence, 0, sizeof(mwg_rna_silence));
        word = mwg_rna_adpcm_silence;
        words = SILENCE_WORDS;
        for (i = 0; i < words; i++)
            *word++ = 0x80808080UL;
        (*mwg_rna_lib->finish)();
        mwRnaFinishCs();
    }
}

void mwRnaSetupSnd(SoundLib *lib, void *arg)
{
    mwg_rna_lib = lib;
    mwg_rna_lib_arg = arg;
}

void mwlRnaSetInitMember(Rna *rna)
{
    rna->status = 0;
    rna->underrun = FALSE;
    rna->copying = FALSE;
    rna->flush = FALSE;
    rna->queued = 0;
    rna->write_at = 0;
    rna->read_at = 0;
    rna->start_at = DEFAULT_START;
    rna->start_samples = DEFAULT_START;
    rna->played = 0;
    rna->volume = 0;
    rna->fx_channel = 0;
    rna->fx_level = MIN_LEVEL;
    rna->semitones = 0;
    rna->cents = 0;
    rna->cutoff = 0;
    rna->resonance = 0;
    rna->direct_level = 0;
    rna->hold = FALSE;
    rna->paused = FALSE;
    rna->switches = 0;
}

Rna *mwlRnaAlloc(void)
{
    Rna *rna = NULL;
    Sint32 i;

    for (i = 0; i < PLAYERS; i++) {
        if (!mwg_rna_obj[i].used) {
            rna = &mwg_rna_obj[i];
            break;
        }
    }
    return rna;
}

Rna *mwRnaCreate(Joint **sj, Sint32 channels)
{
    Rna *rna;
    Sint32 mask;
    Sint32 i;
    Joint **unused;

    if (channels < 1 || channels > CHANNELS) {
        mwRnaErrCallFunc("E1201:mwRnaCreate Illigal parameter (MAXNCH)");
        return NULL;
    }
    if (sj == NULL) {
        mwRnaErrCallFunc("E1202:mwRnaCreate Illigal parameter (SJ)");
        return NULL;
    }
    unused = sj;
    (void)unused;
    for (i = 0; i < channels; i++) {
        if (sj[i] == NULL) {
            mwRnaErrCallFunc("E1202:mwRnaCreate Illigal parameter (SJ)");
            return NULL;
        }
    }
    LSC_LockCrs(&mask);
    rna = mwlRnaAlloc();
    if (rna == NULL) {
        mwRnaErrCallFunc("E1203:mwRnaCreate Not enough instance (MWRNA)");
    } else {
        rna->channels = channels;
        rna->max_channels = channels;
        for (i = 0; i < channels; i++)
            rna->sj[i] = sj[i];
        rna->port = (*mwg_rna_lib->open_port)(channels);
        if (rna->port == NULL) {
            mwRnaErrCallFunc("E1204:mwRnaCreate Cannot open MWSND");
            rna = NULL;
        } else {
            mwlRnaSetInitMember(rna);
            mwRnaSetBitPerSmpl(rna, 16);
            mwRnaSetSfreq(rna, 44100);
            mwRnaSetNumChan(rna, rna->channels);
            rna->buffer_samples = (*rna->port->funcs->buffer_samples)(rna->port);
            rna->used = TRUE;
        }
    }
    LSC_UnlockCrs(&mask);
    return rna;
}

void mwRnaDestroy(Rna *rna)
{
    Sint32 mask;
    Sint32 i;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    LSC_LockCrs(&mask);
    if (rna->status != 0)
        mwRnaStop(rna);
    rna->used = FALSE;
    for (i = 0; i < rna->max_channels; i++)
        rna->sj[i] = NULL;
    (*rna->port->funcs->close)(rna->port);
    memset(rna, 0, sizeof(*rna));
    LSC_UnlockCrs(&mask);
}

void mwRnaStart(Rna *rna)
{
    Sint32 mask;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    LSC_LockCrs(&mask);
    if (rna->status != 0)
        mwRnaStop(rna);
    rna->status = AUTO;
    rna->start_at = rna->start_samples;
    mwRnaSetTransSw(rna, TRUE);
    LSC_UnlockCrs(&mask);
}

void mwlRnaClearBuf(Rna *rna)
{
    (void)rna;
}

void mwRnaStop(Rna *rna)
{
    Sint32 mask;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    if (rna->status != 0) {
        LSC_LockCrs(&mask);
        mwRnaSetPlaySw(rna, FALSE);
        mwRnaSetTransSw(rna, FALSE);
        mwlRnaClearBuf(rna);
        rna->paused = FALSE;
        rna->status = 0;
        LSC_UnlockCrs(&mask);
    }
}

void mwRnaFlush(Rna *rna)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    if (rna->flush != TRUE)
        rna->flush = TRUE;
}

Sint32 mwlRnaStartCopy(Rna *rna, Sint32 channel, Sint32 position, void *data, Sint32 samples)
{
    if (samples <= 0)
        return 0;
    (*rna->port->funcs->transfer)(rna->port, channel, position, data, samples);
    rna->dma_active = TRUE;
    return samples;
}

Bool mwlRnaIsCopyEnd(Rna *rna)
{
    Bool done[CHANNELS];
    Bool all;
    Sint32 status;
    Sint32 i;

    if (!rna->dma_active)
        return FALSE;
    all = TRUE;
    done[0] = done[1] = TRUE;
    for (i = 0; i < rna->channels; i++) {
        status = (*rna->port->funcs->transfer_done)(rna->port, i);
        if (status != TRUE)
            done[i] = FALSE;
    }
    if (!done[0] || !done[1])
        all = FALSE;
    if (all == TRUE)
        rna->dma_active = FALSE;
    return all;
}

void mwlRnaAddRdPos(Rna *rna)
{
    Sint32 mask;
    Sint32 before;
    Sint32 position;
    Sint32 block;
    Sint32 played;
    Sint32 left;

    LSC_LockCrs(&mask);
    before = rna->read_at;
    position = (*rna->port->funcs->position)(rna->port, 0);
    block = BLOCK(rna);
    rna->read_at = position / block * block;
    played = rna->read_at - before;
    if (played < 0)
        played += rna->buffer_samples;
    left = rna->queued - played;
    if (left < 0) {
        played = rna->write_at - before;
        left = 0;
        if (mwRnaGetTransSw(rna) == TRUE) {
            rna->write_at = rna->read_at;
            rna->underrun = TRUE;
        }
    }
    rna->queued = left;
    rna->played += played;
    LSC_UnlockCrs(&mask);
}

void mwlRnaAddWrPos(Rna *rna)
{
    Sint32 mask;
    Chunk chunk;
    Chunk used;
    Chunk rest;
    Sint32 i;

    LSC_LockCrs(&mask);
    for (i = 0; i < rna->channels; i++) {
        if (rna->sj[i] == NULL)
            mwRnaErrCallFunc("E1213:mwlRnaAddWrPos rna->sj=NULL");
    }
    for (i = 0; i < rna->channels; i++) {
        chunk.data = rna->chunks[i].data;
        chunk.len = rna->chunks[i].len;
        SJ_SplitChunk(&chunk, BYTES(rna, rna->copy_samples), &used, &rest);
        SJ_PUT(rna->sj[i], SJ_FREE, &used);
        SJ_UNGET(rna->sj[i], SJ_DATA, &rest);
    }
    rna->write_at = (rna->write_at + rna->copy_samples) % rna->buffer_samples;
    rna->queued += rna->copy_samples;
    rna->written += rna->copy_samples;
    rna->copy_samples = 0;
    LSC_UnlockCrs(&mask);
}

void mwlRnaAddFlshPos(Rna *rna)
{
    rna->silence_at = (rna->silence_at + rna->silence_samples) % rna->buffer_samples;
    rna->silence_written += rna->silence_samples;
    rna->silence_samples = 0;
}

void mwlRnaWaitTransEnd(Rna *rna)
{
    Sint32 poll;
    Sint32 spin;

    mwg_rna_wait = 0;
    for (poll = 0; poll < POLLS; poll++) {
        if (mwlRnaIsCopyEnd(rna) == TRUE)
            break;
        for (spin = 0; spin < SPINS; spin++) {
        }
        mwg_rna_wait++;
    }
    /* The test has no effect: the original does not report that the transfer did not end. */
    if (poll == POLLS) {
    }
}

void mwRnaSetTransSw(Rna *rna, Sint32 on)
{
    Sint32 mask;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    rna->hold = TRUE;
    if (rna->copying == TRUE) {
        mwlRnaWaitTransEnd(rna);
        if (mwRnaGetTransSw(rna) == TRUE)
            mwlRnaAddWrPos(rna);
        else
            mwlRnaAddFlshPos(rna);
        rna->copying = FALSE;
    }
    LSC_LockCrs(&mask);
    rna->hold = FALSE;
    if (on == FALSE) {
        if (mwRnaGetTransSw(rna) != FALSE) {
            rna->silence_at = rna->write_at;
            rna->silence_written = 0;
            rna->silence_samples = 0;
            rna->status &= PLAY | AUTO;
        }
    } else if (on == TRUE) {
        if (mwRnaGetTransSw(rna) != TRUE) {
            rna->write_at = 0;
            rna->read_at = 0;
            rna->queued = 0;
            rna->flush = FALSE;
            rna->dma_active = FALSE;
            rna->played = 0;
            rna->written = 0;
            rna->copy_samples = 0;
            rna->underrun = FALSE;
            rna->silence_at = rna->write_at;
            rna->silence_written = 0;
            rna->status |= TRANSFER;
        }
    }
    LSC_UnlockCrs(&mask);
}

void mwRnaSetPlaySw(Rna *rna, Sint32 on)
{
    Sint32 mask;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    LSC_LockCrs(&mask);
    if (on == FALSE) {
        if (mwRnaGetPlaySw(rna) != FALSE) {
            (*rna->port->funcs->stop)(rna->port);
            rna->status &= TRANSFER | AUTO;
        }
    } else if (on == TRUE) {
        if (mwRnaGetPlaySw(rna) != TRUE) {
            (*rna->port->funcs->play)(rna->port);
            rna->status |= PLAY;
        }
    }
    LSC_UnlockCrs(&mask);
}

Sint32 mwlRnaStartTrans(Rna *rna)
{
    Sint32 block;
    Sint32 room;
    Sint32 samples;
    Sint32 to_end;
    Sint32 copied;
    Sint32 i;
    Sint32 position;
    char *data;

    block = BLOCK(rna);
    room = rna->buffer_samples - rna->queued;
    room = room / block * block;
    for (i = 0; i < rna->channels; i++) {
        if (rna->sj[i] == NULL)
            mwRnaErrCallFunc(SJ_NULL_MSG);
        SJ_GET(rna->sj[i], SJ_DATA, BYTES(rna, room), &rna->chunks[i]);
    }
    if (rna->channels == 1)
        samples = SAMPLES(rna, rna->chunks[0].len);
    else
        samples = SAMPLES(rna, SMALLER(rna->chunks[0].len, rna->chunks[1].len));
    samples = SMALLER(samples, room);
    samples = samples < (to_end = rna->buffer_samples - rna->write_at) ? samples : to_end;
    samples = samples / block * block;
    if (samples <= 0) {
        for (i = 0; i < rna->channels; i++) {
            if (rna->sj[i] == NULL)
                mwRnaErrCallFunc(SJ_NULL_MSG);
            SJ_UNGET(rna->sj[i], SJ_DATA, &rna->chunks[i]);
        }
        return 0;
    }
    for (i = 0; i < rna->channels; i++) {
        data = rna->chunks[i].data;
        position = rna->write_at;
        mwg_rna_times[0] = 0;
        copied = mwlRnaStartCopy(rna, i, position, data, samples);
        mwg_rna_times[1] = 0;
    }
    rna->copy_samples = copied;
    return rna->copy_samples;
}

Sint32 mwlRnaInsrtSlntDat(Rna *rna)
{
    Sint32 bits;
    Sint32 size;
    Sint32 room;
    Sint32 block;
    Sint32 to_end;
    Sint32 samples;
    Sint32 position;
    Sint32 copied;
    Uint32 *silence;
    Sint32 i;

    size = rna->buffer_samples;
    room = size - rna->queued - rna->silence_written;
    bits = rna->bits;
    block = DMA_BYTES / bits * 8;
    room = room / block * block;
    samples = room < (to_end = size - rna->silence_at) ? room : to_end;
    samples = SMALLER(samples, SILENCE_BYTES / bits * 8);
    samples = samples / block * block;
    if (samples <= 0)
        return 0;
    if (rna->bits == ADPCM_BITS)
        silence = mwg_rna_adpcm_silence;
    else
        silence = mwg_rna_silence;
    silence = (Uint32 *)(((Uint32)silence + DMA_BYTES) & ~(DMA_BYTES - 1));
    for (i = 0; i < rna->channels; i++) {
        position = rna->silence_at;
        copied = mwlRnaStartCopy(rna, i, position, silence, samples);
    }
    rna->silence_samples = copied;
    return copied;
}

void mwlRnaExecSvrHndl(Rna *rna)
{
    if (rna->hold == TRUE)
        return;
    if (mwRnaGetTransSw(rna) == TRUE && rna->copying == TRUE) {
        if (mwlRnaIsCopyEnd(rna) == TRUE) {
            mwlRnaAddWrPos(rna);
            rna->copying = FALSE;
            mwg_rna_busy = 0;
        } else {
            mwg_rna_busy++;
        }
    }
    if (rna->flush == TRUE && rna->copying == FALSE) {
        if (SJ_COUNT(rna->sj[0], SJ_DATA) < DMA_BYTES) {
            mwRnaSetTransSw(rna, FALSE);
            rna->flush = FALSE;
        }
    }
    if (mwRnaGetPlaySw(rna) == TRUE)
        mwlRnaAddRdPos(rna);
    if (mwRnaGetTransSw(rna) == TRUE) {
        if (rna->copying == FALSE && mwlRnaStartTrans(rna) > 0)
            rna->copying = TRUE;
    } else if (mwRnaGetPlaySw(rna) == TRUE && rna->silence_written < rna->buffer_samples) {
        if (rna->copying == TRUE && mwlRnaIsCopyEnd(rna) == TRUE) {
            mwlRnaAddFlshPos(rna);
            rna->copying = FALSE;
        }
        if (rna->copying == FALSE && mwlRnaInsrtSlntDat(rna) > 0)
            rna->copying = TRUE;
    }
    if (rna->status == (AUTO | TRANSFER) && rna->queued >= rna->start_at && rna->paused == 0) {
        mwRnaSetPlaySw(rna, TRUE);
        rna->start_at = NEVER;
    }
    if (rna->status == (AUTO | PLAY) && rna->queued == 0) {
        mwRnaSetPlaySw(rna, FALSE);
        mwlRnaClearBuf(rna);
    }
}

void mwRnaExecServer(void)
{
    Sint32 mask;
    Sint32 i;

    LSC_LockCrs(&mask);
    for (i = 0; i < PLAYERS; i++) {
        if (mwg_rna_obj[i].used == TRUE)
            mwlRnaExecSvrHndl(&mwg_rna_obj[i]);
    }
    LSC_UnlockCrs(&mask);
}

void mwRnaPause(Rna *rna)
{
    Sint32 mask;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    LSC_LockCrs(&mask);
    if (rna->paused == 0) {
        rna->switches = (mwRnaGetPlaySw(rna) << 1) | mwRnaGetTransSw(rna);
        mwlRnaAddRdPos(rna);
        mwRnaSetPlaySw(rna, FALSE);
        rna->paused = TRUE;
        if (rna->copying == TRUE) {
            rna->hold = TRUE;
            LSC_UnlockCrs(&mask);
            mwlRnaWaitTransEnd(rna);
            LSC_LockCrs(&mask);
            rna->hold = FALSE;
        }
        mwRnaAdjustBuf(rna);
    }
    LSC_UnlockCrs(&mask);
}

void mwRnaContinue(Rna *rna)
{
    Sint32 mask;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    LSC_LockCrs(&mask);
    if (rna->paused == TRUE) {
        if (rna->switches != 0 && rna->switches != TRANSFER)
            mwRnaSetPlaySw(rna, TRUE);
        rna->paused = FALSE;
    }
    LSC_UnlockCrs(&mask);
}

Sint32 mwRnaIsPause(Rna *rna)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return FALSE;
    }
    return rna->paused;
}

void mwRnaAdjustBuf(Rna *rna)
{
    Sint32 moved;
    Sint32 mask;
    Sint32 dropped;
    Sint32 position;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    LSC_LockCrs(&mask);
    if (rna->copying == TRUE) {
        if (mwRnaGetTransSw(rna) == TRUE)
            mwlRnaAddWrPos(rna);
        else
            mwlRnaAddFlshPos(rna);
        rna->copying = FALSE;
    }
    if (rna->read_at == 0) {
    } else if (rna->queued > 0) {
        position = rna->read_at;
        dropped = (*rna->port->funcs->move_to_start)(rna->port, position, &moved);
        if (rna->switches == PLAY)
            rna->silence_at = (rna->silence_at + rna->buffer_samples - moved) % rna->buffer_samples;
        rna->write_at = (rna->write_at + rna->buffer_samples - moved) % rna->buffer_samples;
        rna->read_at = rna->read_at + dropped - moved;
        rna->queued -= dropped;
    }
    LSC_UnlockCrs(&mask);
}

/* This version does not drop samples. */
Sint32 mwRnaDiscardData(Rna *rna, Sint32 samples)
{
    (void)rna;
    (void)samples;
    return 0;
}

void mwRnaGetTime(Rna *rna, Sint32 *count, Sint32 *scale)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    mwlRnaAddRdPos(rna);
    *count = rna->written - rna->queued;
    *scale = mwRnaGetSfreq(rna);
}

Sint32 mwRnaGetStat(Rna *rna)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    return rna->status;
}

Sint32 mwRnaGetTransSw(Rna *rna)
{
    Sint32 on;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    on = rna->status & TRANSFER;
    return on;
}

Sint32 mwRnaGetPlaySw(Rna *rna)
{
    Sint32 on;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    on = rna->status & PLAY;
    on >>= 1;
    return on;
}

Sint32 mwRnaGetAutoSw(Rna *rna)
{
    Sint32 on;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    on = rna->status & AUTO;
    on >>= 2;
    return on;
}

Sint32 mwRnaGetNumData(Rna *rna)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    return rna->queued;
}

Sint32 mwRnaGetNumRoom(Rna *rna)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    return rna->buffer_samples - rna->queued;
}

void mwRnaSetNumChan(Rna *rna, Sint32 channels)
{
    Sint32 i;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    if (channels > rna->max_channels) {
        mwRnaErrCallFunc("E1211:mwRnaSetNumChan Illigal parameter(NCH>MAXNCH)");
        return;
    }
    rna->channels = channels;
    (*rna->port->funcs->set_channels)(rna->port, (Sint8)channels);
    if (channels == 1) {
        rna->pan[0] = 0;
        rna->pan[1] = 0;
    } else {
        rna->pan[0] = -MAX_PAN;
        rna->pan[1] = MAX_PAN;
    }
    for (i = 0; i < rna->channels; i++)
        mwRnaSetOutPan(rna, i, rna->pan[i]);
}

void mwRnaSetStartSmpl(Rna *rna, Sint32 samples)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    rna->start_samples = samples;
}

void mwRnaSetBitPerSmpl(Rna *rna, Sint32 bits)
{
    Sint32 bytes;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    bytes = BYTES(rna, rna->buffer_samples);
    rna->buffer_samples = bytes / bits * 8;
    (*rna->port->funcs->set_bits)(rna->port, bits);
    rna->bits = bits;
}

void mwRnaSetSfreq(Rna *rna, Sint32 rate)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    (*rna->port->funcs->set_rate)(rna->port, rate);
    rna->rate = rate;
}

void mwRnaSetOutVol(Rna *rna, Sint32 volume)
{
    Sint32 value;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    if (volume >= 0)
        value = 0;
    else if (volume <= MIN_VOLUME)
        value = MIN_VOLUME;
    else
        value = volume;
    (*rna->port->funcs->set_volume)(rna->port, value);
    rna->volume = value;
}

void mwRnaSetOutPan(Rna *rna, Sint32 channel, Sint32 pan)
{
    Sint32 value;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    if (pan < -MAX_PAN)
        value = -MAX_PAN;
    else if (pan > MAX_PAN)
        value = MAX_PAN;
    else
        value = pan;
    (*rna->port->funcs->set_pan)(rna->port, channel, value);
    rna->pan[channel] = value;
}

void mwRnaSetFx(Rna *rna, Sint32 channel, Sint32 level)
{
    Sint32 value;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    if (channel < 0 || channel > MAX_FX_CHANNEL) {
        mwRnaErrCallFunc("E1207:mwRnaSetFx Illigal parameter (FXCH)");
        return;
    }
    if (level < MIN_LEVEL)
        value = MIN_LEVEL;
    else if (level > 0)
        value = 0;
    else
        value = level;
    (*rna->port->funcs->set_extra)(rna->port, EX_FX, channel, value);
    rna->fx_channel = channel;
    rna->fx_level = value;
}

void mwRnaSetPitch(Rna *rna, Sint32 semitones, Sint32 cents)
{
    Sint32 real_semitones;
    Sint32 real_cents;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    (*rna->port->funcs->set_extra)(rna->port, EX_PITCH, semitones, cents);
    (*rna->port->funcs->get_extra)(rna->port, EX_PITCH, &real_semitones, &real_cents);
    rna->semitones = real_semitones;
    rna->cents = real_cents;
}

void mwRnaSetDrctLvl(Rna *rna, Sint32 level)
{
    Sint32 value;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    if (level < MIN_LEVEL)
        value = MIN_LEVEL;
    else if (level > 0)
        value = 0;
    else
        value = level;
    (*rna->port->funcs->set_extra)(rna->port, EX_DIRECT_LEVEL, value, 0);
    rna->direct_level = value;
}

Sint32 mwRnaGetBitPerSmpl(Rna *rna)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    return rna->bits;
}

Sint32 mwRnaGetSfreq(Rna *rna)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    return rna->rate;
}

Sint32 mwRnaGetOutVol(Rna *rna)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    return rna->volume;
}

Sint32 mwRnaGetOutPan(Rna *rna, Sint32 channel)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    return rna->pan[channel];
}

void mwRnaGetFx(Rna *rna, Sint32 *channel, Sint32 *level)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        *channel = -1;
        *level = -1;
        return;
    }
    *channel = rna->fx_channel;
    *level = rna->fx_level;
}

void mwRnaGetPitch(Rna *rna, Sint32 *semitones, Sint32 *cents)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        *semitones = -1;
        *cents = -1;
        return;
    }
    *semitones = rna->semitones;
    *cents = rna->cents;
}

Sint32 mwRnaGetDrctLvl(Rna *rna)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return -1;
    }
    return rna->direct_level;
}

void mwRnaEntryErrFunc(void (*func)(void *obj, char *text), void *obj)
{
    mwRnaErrEntryFunc(func, obj);
}

Sint32 mwRnaIsOvrflw(Rna *rna)
{
    return rna->underrun;
}

void mwRnaClearOvrflwFlg(Rna *rna)
{
    rna->underrun = FALSE;
}

void mwRnaSetFilter(Rna *rna, Sint32 cutoff, Sint32 resonance)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    rna->cutoff = cutoff;
    rna->resonance = resonance;
    (*rna->port->funcs->set_extra)(rna->port, EX_FILTER, cutoff, resonance);
}

void mwRnaGetFilter(Rna *rna, Sint32 *cutoff, Sint32 *resonance)
{
    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    *cutoff = rna->cutoff;
    *resonance = rna->resonance;
}

void mwRnaSetStmHdInfo(Rna *rna, char *header, Sint32 *used)
{
    Sint32 unused;
    Sint32 bits;
    Sint32 rate;
    Sint32 volume;
    Sint32 pan[CHANNELS];
    Sint32 fx_channel;
    Sint32 fx_level;
    Sint32 cutoff;
    Sint32 resonance;

    if (rna == NULL) {
        mwRnaErrCallFunc(NO_HANDLE);
        return;
    }
    (*rna->port->funcs->set_extra)(rna->port, EX_HEADER, (Sint32)header, 0);
    (*rna->port->funcs->get_extra)(rna->port, EX_HEADER, used, &unused);
    if (*used > 0) {
        bits = (*rna->port->funcs->bits)(rna->port);
        rate = (*rna->port->funcs->rate)(rna->port);
        volume = (*rna->port->funcs->volume)(rna->port);
        pan[0] = (*rna->port->funcs->pan)(rna->port, 0);
        pan[1] = (*rna->port->funcs->pan)(rna->port, 1);
        (*rna->port->funcs->get_extra)(rna->port, EX_FX, &fx_channel, &fx_level);
        (*rna->port->funcs->get_extra)(rna->port, EX_FILTER, &cutoff, &resonance);
        mwRnaSetBitPerSmpl(rna, bits);
        mwRnaSetSfreq(rna, rate);
        rna->volume = volume;
        rna->pan[0] = pan[0];
        rna->pan[1] = pan[1];
        rna->fx_channel = fx_channel;
        rna->fx_level = fx_level;
        rna->cutoff = cutoff;
        rna->resonance = resonance;
    }
}
