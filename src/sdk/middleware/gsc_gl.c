/* mwGsc: shares the disc drive between streams. Each server call moves one transfer forward. */
#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1
#define SECTOR 2048
#define TO_END 0x7fffffff
#define WORK_ALIGN 32
#define READ_SECTORS 100
#define TRANSFER_SECTORS 10
#define STALL_LIMIT 500000
#define DISC_COMPLETE 1
#define SECTORS(bytes) ((((bytes) - 1) / SECTOR) + 1)
#define POSITIVE(n) (((n) < 0) ? 0 : (n))
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

#define ERR_STATIC (-1)
#define ERR_STAT (-2)
#define ERR_RANGE (-3)
#define ERR_COUNT (-12)
#define ERR_FULL (-13)
#define ERR_STREAM (-14)
#define ERR_SHORT (-17)
#define ERR_STALL (-19)
#define ERR_PARTIAL (-20)

typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;
typedef void *Sj;
typedef void *Gdfs;
typedef void (*ErrorFunc)(void *obj, Sint32 code);

enum { STOPPED = 1, RUNNING, ENDED };
enum { FROM_START, FROM_CURRENT, FROM_END };

typedef struct {
    char *data;
    Sint32 size;
} Chunk;

typedef struct {
    Bool used;
    Sint32 stat;
    Sint32 buffer_size;
    Sint32 flow_low;
    Sint32 flow_high;
    Sint32 offset;
    Sint32 size;
    Sint32 read_sectors;
    Sint32 transfer_sectors;
    Sint32 range_start;
    Sint32 range_end;
    Sint32 unknown1;
    Bool paused;
    Sint32 unknown2[2];
    Sj sj;
    Gdfs fs;
} GscStream;

typedef struct {
    void *base[3];
    Sint32 (*Init)(Sint32 streams, void *work);
    Sint32 (*Finish)(void);
    void (*ExecServer)(void);
    GscStream *(*OpenFname)(char *name, Sj sj);
    GscStream *(*OpenRange)(Sint32 start, Sint32 sectors, Sj sj);
    Sint32 (*Close)(GscStream *gsc);
    void *extra;
} GscInterface;

typedef struct {
    Sint32 count;
    GscStream *streams;
    Bool reading;
    Sint32 chunk_sectors;
    Sint32 transfer_sectors;
    Sint32 filled;
    Sint32 received;
    Sint32 unknown[2];
    Sint32 current;
    Chunk chunk;
    ErrorFunc err_func;
    void *err_obj;
    Sint32 err_code;
} GscWork;

void *memset(void *dst, int c, unsigned long n);
Sint32 mwGscInitOvl(Sint32 streams, void *work);
Bool mwGscIsHnNull(void *handle);
Sint32 mwGscGetStat(GscStream *gsc, Sint32 *stat);
Sint32 mwGscSetOfstRange(GscStream *gsc, Sint32 start, Sint32 end);
Sint32 mwGscSetErrCode(Sint32 code);
Sint32 mwGscGdInit(void);
Sint32 mwGscGdReset(void);
void mwGscGdFinish(void);
Gdfs mwGscGdOpenFname(char *name, Sint32 *size);
Gdfs mwGscGdOpenRange(Sint32 start, Sint32 sectors, Sint32 *size);
Sint32 mwGscGdClose(GscStream *gsc);
Sint32 mwGscGdStop(GscStream *gsc);
Sint32 mwGscGdReqRd(GscStream *gsc, Sint32 sectors, void *buf, Sint32 *requested);
Sint32 mwGscGdGetNumRd(GscStream *gsc, Sint32 *bytes);
Sint32 mwGscGdGetFsiStat(GscStream *gsc, Sint32 *stat);
Sint32 mwGscGdIsFsiStatErr(GscStream *gsc);
Sint32 mwGscGdSeek(GscStream *gsc, Sint32 sector);
void mwGscGdExecServer(void);
Sint32 mwGscSjChkBuf(Sj sj);
Sint32 mwGscSjGetTotBufSize(Sj sj, Sint32 *bytes);
Sint32 mwGscSjGetDataBsize(Sj sj, Sint32 *bytes);
Bool mwGscSjIsGetFreeChunk(Sj sj, Sint32 sectors, Sint32 limit, Sint32 *available);
Bool mwGscSjGetFreeChunk(Sj sj, Sint32 sectors, Chunk *chunk);
void mwGscSjPutDataChunk(Sj sj, Sint32 bytes, Chunk *chunk);
void mwGscSjUngetFreeChunk(Sj sj, Chunk *chunk);
void mwGscSjReset(Sj sj);

Sint32 mwGscInitG(Sint32 streams, void *work);
Sint32 mwGscFinishG(void);
void mwGscExecServerG(void);
GscStream *mwGscOpenFnameG(char *name, Sj sj);
GscStream *mwGscOpenRangeG(Sint32 start, Sint32 sectors, Sj sj);
Sint32 mwGscCloseG(GscStream *gsc);
Sint32 mwGscStop(GscStream *gsc);
Sint32 mwGscSeekSct(GscStream *gsc, Sint32 offset, Sint32 origin);
static void clear_streams(Sint32 count, GscStream *streams);
static void close_all(void);
static void begin_transfer(void);
static void begin_chunk(void);
static void resume_drained(void);
static Bool can_resume(Sint32 no);
static GscStream *next_reader(void);
static Bool wants_data(Sint32 no);
static void chunk_size(GscStream *gsc, Sint32 room, Sint32 *sectors, Sint32 *bytes);
static void request_transfer(void);
static Sint32 check_transfer(void);
static Sint32 poll_transfer(GscStream *gsc, Sint32 *bytes, Bool *done);
static Bool transfer_done(GscStream *gsc, Sint32 stat, Sint32 bytes);
static Bool chunk_full(void);
static Bool at_end(GscStream *gsc);
static void end_stream(GscStream *gsc);
static GscStream *set_up(GscStream *gsc, Gdfs fs, Sint32 size, Sj sj);
static GscStream *find_unused(void);
static void clear_stream(GscStream *gsc);
static Sint32 stop_read(GscStream *gsc);
static Sint32 wait_transfer(void);
static void stop_file(Sint32 no);
static void index_of(GscStream *gsc, Sint32 *no);
static Sint32 seek_target(GscStream *gsc, Sint32 offset, Sint32 origin, Sint32 *sector);
static Sint32 seek_file(GscStream *gsc, Sint32 sector);

const char mwg_gsc_copyright[32] = "Copyright (c) 1998 SEGA";
const char mwg_gsc_version[32] = "MWGSC Version 1.31 1999-03-09";
const char mwg_gsc_build[] = "\nmwGsc Ver.1.31 Build:Mar 07 2000 19:22:24\n";

GscInterface mwg_gsc_lif = {
    { NULL, NULL, NULL },
    mwGscInitG,
    mwGscFinishG,
    mwGscExecServerG,
    mwGscOpenFnameG,
    mwGscOpenRangeG,
    mwGscCloseG,
    NULL,
};
Sint32 mwg_gsc_prevcnt = 0;
Bool mwg_gsc_execstatic = FALSE;
static GscWork gsc_work;
volatile Uint32 mwg_gsc_svrcnt;
static char static_stream[sizeof(GscStream) + WORK_ALIGN];

Sint32 mwGscInit(Sint32 streams, void *work)
{
    Sint32 err;

    if (!mwg_gsc_execstatic) {
        err = mwGscGdInit();
        if (err == 0) {
            err = mwGscInitOvl(streams, work);
        }
    } else {
        err = ERR_STATIC;
    }
    return err;
}

Sint32 mwGscInitStatic(void)
{
    Sint32 err;

    err = 0;
    if (mwg_gsc_prevcnt == 0) {
        err = mwGscGdInit();
        if (err != 0) {
            return err;
        }
        err = mwGscInitOvl(1, static_stream);
        if (err == 0) {
            mwg_gsc_execstatic = TRUE;
        }
    }
    if (err == 0) {
        mwg_gsc_prevcnt++;
    }
    return err;
}

/* Original bug: the table is cleared before its start is aligned, so the end of the last stream can keep old data. */
Sint32 mwGscInitG(Sint32 streams, void *work)
{
    if (streams <= 0) {
        return ERR_COUNT;
    }
    clear_streams(streams, work);
    mwg_gsc_svrcnt = 0;
    work = (void *)(((Uint32)work + WORK_ALIGN - 1) & ~(WORK_ALIGN - 1));
    gsc_work.count = streams;
    gsc_work.streams = work;
    gsc_work.current = streams - 1;
    return 0;
}

static void clear_streams(Sint32 count, GscStream *streams)
{
    memset(streams, 0, count * sizeof(GscStream));
}

/* No call to this function was found. */
void gsc_exec_server_counted(void)
{
    mwg_gsc_svrcnt++;
    mwGscExecServerG();
}

Sint32 mwGscReset(void)
{
    Sint32 count;
    GscStream *streams;
    Sint32 err;

    count = gsc_work.count;
    streams = gsc_work.streams;
    err = mwGscStop(&streams[gsc_work.current]);
    if (err != 0) {
        return err;
    }
    close_all();
    clear_streams(count, streams);
    gsc_work.count = count;
    gsc_work.streams = streams;
    gsc_work.current = count - 1;
    err = mwGscGdReset();
    if (err != 0) {
        return err;
    }
    return 0;
}

static void close_all(void)
{
    Sint32 i;
    GscStream *streams;
    GscStream *gsc;

    streams = gsc_work.streams;
    for (i = 0; i < gsc_work.count; i++) {
        gsc = &streams[i];
        if (gsc->used) {
            mwGscSjReset(gsc->sj);
            mwGscCloseG(gsc);
        }
    }
}

Sint32 mwGscFinishG(void)
{
    Sint32 err;

    err = mwGscReset();
    if (err != 0) {
        return err;
    }
    mwGscGdFinish();
    return 0;
}

void mwGscExecServerG(void)
{
    if (!gsc_work.reading) {
        begin_transfer();
    } else {
        check_transfer();
    }
}

static void begin_transfer(void)
{
    if (chunk_full()) {
        begin_chunk();
    } else {
        request_transfer();
    }
}

static void begin_chunk(void)
{
    GscStream *gsc;
    Sint32 sectors;
    Sint32 room;
    Sint32 bytes;
    Chunk chunk;
    Bool got;

    resume_drained();
    gsc = next_reader();
    if (gsc == NULL) {
        return;
    }
    mwGscSjIsGetFreeChunk(gsc->sj, gsc->read_sectors, gsc->flow_high, &room);
    if (room <= 0) {
        gsc->paused = TRUE;
        return;
    }
    chunk_size(gsc, room, &sectors, &bytes);
    if (sectors <= 0 || bytes <= 0) {
        return;
    }
    got = mwGscSjGetFreeChunk(gsc->sj, sectors, &chunk);
    if (got == FALSE) {
        mwGscSetErrCode(ERR_STAT);
        return;
    }
    gsc_work.chunk = chunk;
    gsc_work.chunk_sectors = sectors;
    gsc_work.filled = 0;
    request_transfer();
}

static void resume_drained(void)
{
    Sint32 i;
    GscStream *streams;

    streams = gsc_work.streams;
    for (i = 0; i < gsc_work.count; i++) {
        if (can_resume(i)) {
            streams[i].paused = FALSE;
        }
    }
}

static Bool can_resume(Sint32 no)
{
    GscStream *streams;
    GscStream *gsc;
    Sint32 bytes;
    Sint32 err;

    streams = gsc_work.streams;
    gsc = &streams[no];
    if (!gsc->used) {
        return FALSE;
    }
    if (!gsc->paused) {
        return FALSE;
    }
    err = mwGscSjGetDataBsize(gsc->sj, &bytes);
    if (err != 0) {
        return FALSE;
    }
    if (bytes > gsc->flow_low) {
        return FALSE;
    }
    return TRUE;
}

static GscStream *next_reader(void)
{
    GscStream *found;
    GscStream *streams;
    Sint32 i;
    Sint32 no;

    found = NULL;
    streams = gsc_work.streams;
    no = (gsc_work.current + 1) % gsc_work.count;
    for (i = 0; i < gsc_work.count; i++) {
        if (wants_data(no)) {
            found = &streams[no];
            break;
        }
        no = (no + 1) % gsc_work.count;
    }
    gsc_work.current = no;
    return found;
}

static Bool wants_data(Sint32 no)
{
    GscStream *streams;
    GscStream *gsc;
    Bool yes;

    streams = gsc_work.streams;
    yes = FALSE;
    if (!(gsc = &streams[no])->used) {
        return FALSE;
    }
    if (gsc->paused) {
        return FALSE;
    }
    switch (gsc->stat) {
    case STOPPED:
        break;
    case RUNNING:
        yes = TRUE;
        break;
    case ENDED:
        break;
    default:
        mwGscSetErrCode(ERR_STAT);
        break;
    }
    return yes;
}

static void chunk_size(GscStream *gsc, Sint32 room, Sint32 *sectors, Sint32 *bytes)
{
    Sint32 rest;
    Sint32 rest_sectors;

    *sectors = 0;
    *bytes = 0;
    if (at_end(gsc)) {
        end_stream(gsc);
    }
    rest = gsc->range_end - gsc->offset;
    rest_sectors = SECTORS(rest);
    if (room > 0 && rest_sectors > 0) {
        if (rest_sectors < room) {
            *sectors = rest_sectors;
            *bytes = rest;
        } else {
            *sectors = room;
            *bytes = *sectors * SECTOR;
        }
    }
}

static void request_transfer(void)
{
    Chunk chunk;
    GscStream *streams;
    GscStream *gsc;
    Sint32 current;
    Sint32 done;
    Sint32 sectors;
    Sint32 requested;
    Sint32 err;

    chunk = gsc_work.chunk;
    current = gsc_work.current;
    streams = gsc_work.streams;
    gsc = &streams[current];
    done = gsc_work.filled / SECTOR;
    sectors = MIN(gsc->transfer_sectors, gsc_work.chunk_sectors - done);
    err = mwGscGdReqRd(gsc, sectors, chunk.data, &requested);
    if (err != 0 || requested == 0) {
        return;
    }
    if (requested != sectors) {
        mwGscGdStop(gsc);
        mwGscSetErrCode(ERR_PARTIAL);
        return;
    }
    gsc_work.transfer_sectors = sectors;
    gsc_work.received = 0;
    gsc_work.reading = TRUE;
}

static Sint32 check_transfer(void)
{
    GscStream *streams;
    GscStream *gsc;
    Sint32 current;
    Sint32 bytes;
    Bool done;
    Chunk chunk;
    Sint32 err;

    current = gsc_work.current;
    streams = gsc_work.streams;
    gsc = &streams[current];
    chunk = gsc_work.chunk;
    err = poll_transfer(gsc, &bytes, &done);
    if (err != 0) {
        return err;
    }
    if (done) {
        mwGscSjPutDataChunk(gsc->sj, bytes, &chunk);
        gsc_work.chunk = chunk;
        gsc_work.filled += bytes;
        gsc_work.reading = FALSE;
        gsc->offset += bytes;
        if (chunk_full() && at_end(gsc)) {
            end_stream(gsc);
        }
    }
    return 0;
}

static Sint32 poll_transfer(GscStream *gsc, Sint32 *bytes, Bool *done)
{
    Sint32 stat;
    Sint32 err;

    err = mwGscGdGetFsiStat(gsc, &stat);
    if (err != 0) {
        return err;
    }
    err = mwGscGdGetNumRd(gsc, bytes);
    if (err != 0) {
        return err;
    }
    gsc_work.received = *bytes;
    if (!transfer_done(gsc, stat, *bytes)) {
        *done = FALSE;
        return 0;
    }
    /* A short read is reported, but counts as complete. */
    if (*bytes < gsc_work.transfer_sectors * SECTOR) {
        mwGscSetErrCode(ERR_SHORT);
        *bytes = gsc_work.transfer_sectors * SECTOR;
    }
    *done = TRUE;
    return 0;
}

static Bool transfer_done(GscStream *gsc, Sint32 stat, Sint32 bytes)
{
    (void)gsc;
    if (stat != DISC_COMPLETE && bytes < gsc_work.transfer_sectors * SECTOR) {
        return FALSE;
    }
    return TRUE;
}

static Bool chunk_full(void)
{
    if (gsc_work.filled / SECTOR >= gsc_work.chunk_sectors) {
        return TRUE;
    }
    return FALSE;
}

static Bool at_end(GscStream *gsc)
{
    if (gsc->range_end > gsc->offset) {
        return FALSE;
    }
    return TRUE;
}

static void end_stream(GscStream *gsc)
{
    gsc->stat = ENDED;
}

GscStream *mwGscOpenFnameG(char *name, Sj sj)
{
    GscStream *gsc;
    Gdfs fs;
    Sint32 size;
    Sint32 err;

    err = mwGscSjChkBuf(sj);
    if (err != 0) {
        return NULL;
    }
    gsc = find_unused();
    if (gsc == NULL) {
        mwGscSetErrCode(ERR_FULL);
        return NULL;
    }
    fs = mwGscGdOpenFname(name, &size);
    if (fs == NULL) {
        return NULL;
    }
    return set_up(gsc, fs, size, sj);
}

static GscStream *set_up(GscStream *gsc, Gdfs fs, Sint32 size, Sj sj)
{
    Sint32 buffer_size;
    Sint32 err;

    err = mwGscSjGetTotBufSize(sj, &buffer_size);
    if (err != 0) {
        return NULL;
    }
    gsc->used = TRUE;
    gsc->stat = STOPPED;
    gsc->buffer_size = buffer_size;
    gsc->flow_low = buffer_size;
    gsc->flow_high = buffer_size;
    gsc->offset = 0;
    gsc->size = size;
    gsc->read_sectors = READ_SECTORS;
    gsc->transfer_sectors = TRANSFER_SECTORS;
    gsc->paused = FALSE;
    gsc->sj = sj;
    gsc->fs = fs;
    err = mwGscSetOfstRange(gsc, 0, TO_END);
    if (err != 0) {
        return NULL;
    }
    err = mwGscSeekSct(gsc, 0, FROM_START);
    if (err != 0) {
        return NULL;
    }
    return gsc;
}

static GscStream *find_unused(void)
{
    GscStream *found;
    GscStream *streams;
    GscStream *gsc;
    Sint32 i;

    found = NULL;
    streams = gsc_work.streams;
    for (i = 0; i < gsc_work.count; i++) {
        gsc = &streams[i];
        if (!gsc->used) {
            found = gsc;
            break;
        }
    }
    return found;
}

GscStream *mwGscOpenRangeG(Sint32 start, Sint32 sectors, Sj sj)
{
    GscStream *gsc;
    Gdfs fs;
    Sint32 size;
    Sint32 err;

    err = mwGscSjChkBuf(sj);
    if (err != 0) {
        return NULL;
    }
    gsc = find_unused();
    if (gsc == NULL) {
        mwGscSetErrCode(ERR_FULL);
        return NULL;
    }
    fs = mwGscGdOpenRange(start, sectors, &size);
    if (fs == NULL) {
        return NULL;
    }
    return set_up(gsc, fs, size, sj);
}

Sint32 mwGscCloseG(GscStream *gsc)
{
    Sint32 err;

    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    mwGscStop(gsc);
    err = mwGscGdClose(gsc);
    clear_stream(gsc);
    return err;
}

static void clear_stream(GscStream *gsc)
{
    memset(gsc, 0, sizeof(GscStream));
}

Sint32 mwGscStart(GscStream *gsc)
{
    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    switch (gsc->stat) {
    case STOPPED:
        break;
    case RUNNING:
        return 0;
    case ENDED:
        break;
    default:
        return mwGscSetErrCode(ERR_STAT);
    }
    gsc->stat = RUNNING;
    return 0;
}

Sint32 mwGscStop(GscStream *gsc)
{
    Sint32 err;

    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    if (gsc->stat == RUNNING) {
        err = stop_read(gsc);
        if (err != 0) {
            return err;
        } else {
            gsc->stat = STOPPED;
        }
    }
    return 0;
}

/* Finishes the running transfer and gives back the unused part of the chunk. */
static Sint32 stop_read(GscStream *gsc)
{
    Sint32 no;
    Sj sj;
    Sint32 err;

    sj = gsc->sj;
    index_of(gsc, &no);
    if (gsc_work.current != no) {
        return 0;
    }
    err = wait_transfer();
    if (!chunk_full()) {
        mwGscSjUngetFreeChunk(sj, &gsc_work.chunk);
        gsc_work.filled = gsc_work.chunk_sectors * SECTOR;
    }
    stop_file(no);
    gsc_work.reading = FALSE;
    return err;
}

/* Original bug: a stalled round counts twice, so the limit is half of STALL_LIMIT. */
static Sint32 wait_transfer(void)
{
    Sint32 err;
    Sint32 stalled;
    Sint32 before;

    err = 0;
    stalled = 0;
    for (;;) {
        if (!gsc_work.reading) {
            break;
        }
        before = gsc_work.received;
        err = check_transfer();
        if (err != 0) {
            break;
        }
        if (before == gsc_work.received) {
            stalled++;
        } else {
            stalled = 0;
        }
        if (stalled++ > STALL_LIMIT) {
            err = mwGscSetErrCode(ERR_STALL);
            break;
        }
        mwGscGdExecServer();
    }
    return err;
}

static void stop_file(Sint32 no)
{
    GscStream *streams;
    GscStream *gsc;

    streams = gsc_work.streams;
    gsc = &streams[no];
    mwGscGdStop(gsc);
}

static void index_of(GscStream *gsc, Sint32 *no)
{
    Sint32 i;
    GscStream *streams;

    streams = gsc_work.streams;
    for (i = 0; i < gsc_work.count; i++) {
        if (gsc == &streams[i]) {
            *no = i;
            return;
        }
    }
    *no = -1;
}

/* Original bug: the size is read before the null check. */
Sint32 mwGscSeekSct(GscStream *gsc, Sint32 offset, Sint32 origin)
{
    Sint32 sector;
    Sint32 sectors;
    Sint32 err;

    sectors = POSITIVE(SECTORS(gsc->size));
    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    err = stop_read(gsc);
    if (err != 0) {
        return err;
    }
    err = seek_target(gsc, offset, origin, &sector);
    if (err != 0) {
        return err;
    }
    if (sector < 0 || sector > sectors) {
        return mwGscSetErrCode(ERR_RANGE);
    }
    err = seek_file(gsc, sector);
    if (err != 0) {
        return err;
    }
    gsc->offset = sector * SECTOR;
    return 0;
}

static Sint32 seek_target(GscStream *gsc, Sint32 offset, Sint32 origin, Sint32 *sector)
{
    Sint32 sectors;
    Sint32 current;

    sectors = POSITIVE(SECTORS(gsc->size));
    current = POSITIVE(gsc->offset / SECTOR);
    *sector = 0;
    switch (origin) {
    case FROM_START:
        *sector = offset;
        break;
    case FROM_CURRENT:
        *sector = offset + current;
        break;
    case FROM_END:
        *sector = offset + sectors;
        break;
    default:
        return mwGscSetErrCode(ERR_RANGE);
    }
    return 0;
}

static Sint32 seek_file(GscStream *gsc, Sint32 sector)
{
    Sint32 stat;
    Sint32 err;

    if (mwGscIsHnNull(gsc)) {
        return mwGscSetErrCode(ERR_STREAM);
    }
    err = mwGscGetStat(gsc, &stat);
    if (err != 0) {
        return err;
    }
    err = mwGscGdSeek(gsc, sector);
    if (err != 0) {
        return err;
    }
    switch (stat) {
    case STOPPED:
        break;
    case RUNNING:
        err = mwGscStart(gsc);
        break;
    case ENDED:
        break;
    default:
        mwGscSetErrCode(ERR_STAT);
        break;
    }
    return err;
}

Sint32 mwGscIsFsStatErr(GscStream *gsc)
{
    return mwGscGdIsFsiStatErr(gsc);
}

void mwGscEntryErrFunc(ErrorFunc func, void *obj)
{
    if (func == NULL) {
        gsc_work.err_func = NULL;
        gsc_work.err_obj = NULL;
        return;
    }
    gsc_work.err_func = func;
    gsc_work.err_obj = obj;
}

Sint32 mwGscSetErrCode(Sint32 code)
{
    gsc_work.err_code = code;
    if (code == 0) {
        return 0;
    }
    if (gsc_work.err_func != NULL) {
        gsc_work.err_func(gsc_work.err_obj, code);
    }
    return code;
}
