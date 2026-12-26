/* CRI SJ: stream joint over a ring buffer. extra bytes after the ring repeat its start. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define MASK_ALL 15
#define OBJECTS 64
#define ERR_PARAM (-3)
#define MIN(a, b) (((a) < (b)) ? (a) : (b))

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

typedef struct {
    Uint32 a;
    Uint16 b;
    Uint16 c;
    Uint8 d[8];
} Uuid;

typedef struct {
    char *data;
    Sint32 size;
} Chunk;

typedef struct Methods Methods;

typedef struct {
    Methods *methods;
} Joint;

typedef Joint *Sj;
typedef void (*ErrorFunc)(void *obj, Sint32 code);

struct Methods {
    void *base[3];
    void (*Destroy)(Sj sj);
    Uuid *(*GetUuid)(Sj sj);
    void (*Reset)(Sj sj);
    void (*GetChunk)(Sj sj, Sint32 line, Sint32 bytes, Chunk *chunk);
    void (*UngetChunk)(Sj sj, Sint32 line, Chunk *chunk);
    void (*PutChunk)(Sj sj, Sint32 line, Chunk *chunk);
    Sint32 (*GetNumData)(Sj sj, Sint32 line);
    Bool (*IsGetChunk)(Sj sj, Sint32 line, Sint32 bytes, Sint32 *available);
    void (*EntryErrFunc)(Sj sj, ErrorFunc func, void *obj);
};

enum { LINE_FREE, LINE_DATA };

typedef struct {
    Joint sj;
    Bool used;
    Uuid *uuid;
    Sint32 data_bytes;
    Sint32 free_bytes;
    Sint32 free_pos;
    Sint32 data_pos;
    char *buf;
    Sint32 size;
    Sint32 extra;
    ErrorFunc err_func;
    void *err_obj;
} Object;

void *memset(void *dst, int c, unsigned long n);
void *memcpy(void *dst, const void *src, unsigned long n);
void SJ_SplitChunk(Chunk *chunk, Sint32 bytes, Chunk *first, Chunk *rest);
void SJRBF_Destroy(Sj sj);
Uuid *SJRBF_GetUuid(Sj sj);
void SJRBF_Reset(Sj sj);
void SJRBF_GetChunk(Sj sj, Sint32 line, Sint32 bytes, Chunk *chunk);
void SJRBF_UngetChunk(Sj sj, Sint32 line, Chunk *chunk);
void SJRBF_PutChunk(Sj sj, Sint32 line, Chunk *chunk);
Sint32 SJRBF_GetNumData(Sj sj, Sint32 line);
Bool SJRBF_IsGetChunk(Sj sj, Sint32 line, Sint32 bytes, Sint32 *available);
void SJRBF_EntryErrFunc(Sj sj, ErrorFunc func, void *obj);

static const Uuid uuid = { 0x3b9a9e81, 0x0dbb, 0x11d2, { 0xa6, 0xbf, 0x44, 0x45, 0x53, 0x54, 0x00, 0x00 } };

const char *sj_build = "\nSJ Ver.5.53 Build:Feb 25 2000 10:11:30\n";

Methods sjrbf_vtbl = {
    { NULL, NULL, NULL },
    SJRBF_Destroy,
    SJRBF_GetUuid,
    SJRBF_Reset,
    SJRBF_GetChunk,
    SJRBF_UngetChunk,
    SJRBF_PutChunk,
    SJRBF_GetNumData,
    SJRBF_IsGetChunk,
    SJRBF_EntryErrFunc,
};
Sint32 sjrbf_init_cnt = 0;
Object sjrbf_obj[OBJECTS];

Sint32 SJRBF_Lock(Object *joint)
{
    Sint32 mask;

    (void)joint;
    mask = _builtin_get_imask();
    _builtin_set_imask(MASK_ALL);
    return mask;
}

void SJRBF_Unlock(Object *joint, Sint32 mask)
{
    (void)joint;
    _builtin_set_imask(mask);
}

/* The default error function stops the program here. */
void SJRBF_Error(void *obj, Sint32 code)
{
    (void)obj;
    (void)code;
    for (;;) {
    }
}

void SJRBF_Init(void)
{
    if (sjrbf_init_cnt == 0) {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }
    sjrbf_init_cnt++;
}

void SJRBF_Finish(void)
{
    sjrbf_init_cnt--;
    if (sjrbf_init_cnt == 0) {
        memset(sjrbf_obj, 0, sizeof(sjrbf_obj));
    }
}

Sj SJRBF_Create(char *buf, Sint32 size, Sint32 extra)
{
    Object *joint;
    Sint32 i;

    for (i = 0; i < OBJECTS; i++) {
        if (sjrbf_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == OBJECTS) {
        return NULL;
    }
    joint = &sjrbf_obj[i];
    joint->used = TRUE;
    joint->sj.methods = &sjrbf_vtbl;
    joint->buf = buf;
    joint->size = size;
    joint->extra = extra;
    joint->uuid = (Uuid *)&uuid;
    joint->err_func = SJRBF_Error;
    joint->err_obj = joint;
    SJRBF_Reset(&joint->sj);
    return &joint->sj;
}

void SJRBF_Destroy(Sj sj)
{
    Object *joint = (Object *)sj;

    if (joint != NULL) {
        memset(joint, 0, sizeof(Object));
        joint->used = FALSE;
    }
}

Uuid *SJRBF_GetUuid(Sj sj)
{
    Object *joint = (Object *)sj;

    return joint->uuid;
}

void SJRBF_EntryErrFunc(Sj sj, ErrorFunc func, void *obj)
{
    Object *joint = (Object *)sj;

    joint->err_func = func;
    joint->err_obj = obj;
}

void SJRBF_Reset(Sj sj)
{
    Object *joint = (Object *)sj;

    joint->data_bytes = 0;
    joint->free_bytes = joint->size;
    joint->free_pos = 0;
    joint->data_pos = 0;
}

Sint32 SJRBF_GetNumData(Sj sj, Sint32 line)
{
    Object *joint = (Object *)sj;

    if (line == LINE_DATA) {
        return joint->data_bytes;
    }
    if (line == LINE_FREE) {
        return joint->free_bytes;
    }
    if (joint->err_func != NULL) {
        joint->err_func(joint->err_obj, ERR_PARAM);
    }
    return 0;
}

void SJRBF_GetChunk(Sj sj, Sint32 line, Sint32 bytes, Chunk *chunk)
{
    Object *joint = (Object *)sj;
    Sint32 mask;

    mask = SJRBF_Lock(joint);
    if (line == LINE_FREE) {
        chunk->size = MIN(joint->free_bytes, joint->size - joint->free_pos + joint->extra);
        chunk->size = MIN(chunk->size, bytes);
        chunk->data = joint->buf + joint->free_pos;
        joint->free_pos = (joint->free_pos + chunk->size) % joint->size;
        joint->free_bytes -= chunk->size;
    } else if (line == LINE_DATA) {
        chunk->size = MIN(joint->data_bytes, joint->size - joint->data_pos + joint->extra);
        chunk->size = MIN(chunk->size, bytes);
        chunk->data = joint->buf + joint->data_pos;
        joint->data_pos = (joint->data_pos + chunk->size) % joint->size;
        joint->data_bytes -= chunk->size;
    } else {
        chunk->size = 0;
        chunk->data = NULL;
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    }
    SJRBF_Unlock(joint, mask);
}

/* New data near the start is also copied behind the ring, and data written behind it to the start. */
void SJRBF_PutChunk(Sj sj, Sint32 line, Chunk *chunk)
{
    Object *joint = (Object *)sj;
    Sint32 mask;
    Sint32 start;
    Sint32 end;
    Sint32 n;

    if (chunk->size <= 0 || chunk->data == NULL) {
        return;
    }
    mask = SJRBF_Lock(joint);
    if (line == LINE_DATA) {
        joint->data_bytes += chunk->size;
        start = chunk->data - joint->buf;
        if (start < joint->extra) {
            n = MIN(chunk->size, joint->extra - start);
            memcpy(&joint->buf[joint->size + start], chunk->data, n);
        }
        end = chunk->data - joint->buf + chunk->size;
        if (end > joint->size) {
            n = MIN(chunk->size, end - joint->size);
            memcpy(joint->buf, &joint->buf[end - n], n);
        }
    } else if (line == LINE_FREE) {
        joint->free_bytes += chunk->size;
    } else {
        chunk->size = 0;
        chunk->data = NULL;
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    }
    SJRBF_Unlock(joint, mask);
}

void SJRBF_UngetChunk(Sj sj, Sint32 line, Chunk *chunk)
{
    Object *joint = (Object *)sj;
    Sint32 mask;
    Sint32 front;
    Sint32 start;

    if (chunk->size <= 0 || chunk->data == NULL) {
        return;
    }
    mask = SJRBF_Lock(joint);
    if (line == LINE_FREE) {
        front = (joint->free_pos + joint->size - chunk->size) % joint->size;
        start = (chunk->data - joint->buf) % joint->size;
        if (front == start) {
            joint->free_pos = front;
            joint->free_bytes += chunk->size;
        } else if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    } else if (line == LINE_DATA) {
        front = (joint->data_pos + joint->size - chunk->size) % joint->size;
        start = (chunk->data - joint->buf) % joint->size;
        if (front == start) {
            joint->data_pos = front;
            joint->data_bytes += chunk->size;
        } else if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    } else {
        chunk->size = 0;
        chunk->data = NULL;
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    }
    SJRBF_Unlock(joint, mask);
}

Bool SJRBF_IsGetChunk(Sj sj, Sint32 line, Sint32 bytes, Sint32 *available)
{
    Object *joint = (Object *)sj;
    Sint32 mask;
    Sint32 n;

    mask = SJRBF_Lock(joint);
    if (line == LINE_FREE) {
        n = MIN(joint->free_bytes, joint->size - joint->free_pos + joint->extra);
        n = MIN(n, bytes);
    } else if (line == LINE_DATA) {
        n = MIN(joint->data_bytes, joint->size - joint->data_pos + joint->extra);
        n = MIN(n, bytes);
    } else {
        n = 0;
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    }
    *available = n;
    SJRBF_Unlock(joint, mask);
    return n == bytes;
}

char *SJRBF_GetBufPtr(Sj sj)
{
    Object *joint = (Object *)sj;

    return joint->buf;
}

Sint32 SJRBF_GetBufSize(Sj sj)
{
    Object *joint = (Object *)sj;

    return joint->size;
}

Sint32 SJRBF_GetXtrSize(Sj sj)
{
    Object *joint = (Object *)sj;

    return joint->extra;
}
