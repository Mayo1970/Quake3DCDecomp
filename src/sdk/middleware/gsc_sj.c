/* mwGsc: sector-sized access to the stream joint that receives the data. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define SECTOR 2048
#define BUFFER_ALIGN 32

#define ERR_NO_JOINT (-15)
#define ERR_SIZE (-16)
#define ERR_SECTORS (-200)
#define ERR_ALIGN (-201)
#define ERR_COUNT (-202)
#define ERR_NULL (-203)
#define ERR_CHUNK (-204)

typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

enum { LINE_FREE, LINE_DATA };

typedef struct {
    char *data;
    Sint32 size;
} Chunk;

typedef struct SjMethods SjMethods;

typedef struct {
    SjMethods *methods;
} *Sj;

struct SjMethods {
    void *base[5];
    void (*Reset)(Sj sj);
    void (*GetChunk)(Sj sj, Sint32 line, Sint32 bytes, Chunk *chunk);
    void (*UngetChunk)(Sj sj, Sint32 line, Chunk *chunk);
    void (*PutChunk)(Sj sj, Sint32 line, Chunk *chunk);
    Sint32 (*GetNumData)(Sj sj, Sint32 line);
    Bool (*IsGetChunk)(Sj sj, Sint32 line, Sint32 bytes, Sint32 *available);
};

Sint32 mwGscSetErrCode(Sint32 code);
Bool mwGscIsHnNull(void *handle);
void SJ_SplitChunk(Chunk *chunk, Sint32 bytes, Chunk *first, Chunk *rest);
Sint32 mwGscSjGetTotBufSize(Sj sj, Sint32 *bytes);
Sint32 mwGscSjGetFreeBsize(Sj sj, Sint32 *bytes);
Sint32 mwGscSjGetDataBsize(Sj sj, Sint32 *bytes);
static Sint32 line_bytes(Sj sj, Sint32 line, Sint32 *bytes);
static Bool line_has(Sj sj, Sint32 line, Sint32 sectors, Sint32 *available);

/* The disc reads need whole sectors and a 32-byte aligned buffer. */
Sint32 mwGscSjChkBuf(Sj sj)
{
    Sint32 size;
    char *buf;
    Chunk chunk;
    Sint32 err;

    if (mwGscIsHnNull(sj)) {
        return mwGscSetErrCode(ERR_NO_JOINT);
    }
    err = mwGscSjGetTotBufSize(sj, &size);
    if (err != 0) {
        return err;
    }
    if (size % SECTOR != 0) {
        return mwGscSetErrCode(ERR_SECTORS);
    }
    (*sj->methods->GetChunk)(sj, LINE_FREE, size, &chunk);
    buf = chunk.data;
    (*sj->methods->UngetChunk)(sj, LINE_FREE, &chunk);
    if ((Uint32)buf % BUFFER_ALIGN != 0) {
        return mwGscSetErrCode(ERR_ALIGN);
    }
    return 0;
}

Sint32 mwGscSjGetTotBufSize(Sj sj, Sint32 *bytes)
{
    Sint32 free;
    Sint32 used;
    Sint32 err;

    err = mwGscSjGetFreeBsize(sj, &free);
    if (err != 0) {
        return err;
    }
    err = mwGscSjGetDataBsize(sj, &used);
    if (err != 0) {
        return err;
    }
    if (free < 0 || used < 0) {
        return mwGscSetErrCode(ERR_SIZE);
    }
    *bytes = free + used;
    return 0;
}

Sint32 mwGscSjGetFreeBsize(Sj sj, Sint32 *bytes)
{
    Sint32 err;

    err = line_bytes(sj, LINE_FREE, bytes);
    return err;
}

static Sint32 line_bytes(Sj sj, Sint32 line, Sint32 *bytes)
{
    Sint32 n;

    if (mwGscIsHnNull(sj)) {
        return mwGscSetErrCode(ERR_NULL);
    }
    n = (*sj->methods->GetNumData)(sj, line);
    if (n < 0) {
        return mwGscSetErrCode(ERR_COUNT);
    }
    *bytes = n;
    return 0;
}

Sint32 mwGscSjGetDataBsize(Sj sj, Sint32 *bytes)
{
    Sint32 err;

    err = line_bytes(sj, LINE_DATA, bytes);
    return err;
}

/* Room for up to sectors more, while the buffered data stays below limit bytes. */
Bool mwGscSjIsGetFreeChunk(Sj sj, Sint32 sectors, Sint32 limit, Sint32 *available)
{
    Sint32 used;
    Sint32 fit;
    Sint32 want;
    Sint32 err;

    *available = 0;
    err = mwGscSjGetDataBsize(sj, &used);
    if (err != 0) {
        return FALSE;
    }
    fit = (limit - used) / SECTOR;
    if (fit <= 0) {
        return FALSE;
    }
    want = fit < sectors ? fit : sectors;
    return line_has(sj, LINE_FREE, want, available);
}

static Bool line_has(Sj sj, Sint32 line, Sint32 sectors, Sint32 *available)
{
    Sint32 got;
    Sint32 want;
    Bool whole;

    want = sectors * SECTOR;
    *available = sectors;
    whole = sj->methods->IsGetChunk(sj, line, want, &got);
    if (whole == TRUE) {
        return TRUE;
    }
    *available = got / SECTOR;
    return FALSE;
}

Bool mwGscSjGetFreeChunk(Sj sj, Sint32 sectors, Chunk *chunk)
{
    Sint32 bytes;
    Chunk got;

    bytes = sectors * SECTOR;
    (*sj->methods->GetChunk)(sj, LINE_FREE, bytes, &got);
    if (bytes == got.size) {
        *chunk = got;
        return TRUE;
    }
    mwGscSetErrCode(ERR_CHUNK);
    return FALSE;
}

/* Hands over the first bytes of the chunk and leaves the rest in it. */
void mwGscSjPutDataChunk(Sj sj, Sint32 bytes, Chunk *chunk)
{
    Chunk full;
    Chunk rest;

    SJ_SplitChunk(chunk, bytes, &full, &rest);
    (*sj->methods->PutChunk)(sj, LINE_DATA, &full);
    *chunk = rest;
}

void mwGscSjUngetFreeChunk(Sj sj, Chunk *chunk)
{
    if (chunk->size > 0) {
        (*sj->methods->UngetChunk)(sj, LINE_FREE, chunk);
        chunk->data = NULL;
        chunk->size = 0;
    }
}

void mwGscSjReset(Sj sj)
{
    (*sj->methods->Reset)(sj);
    return;  /* Keeps SHC from making the call a jump. */
}
