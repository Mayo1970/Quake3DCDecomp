/* CRI SJ: stream joint over a fixed memory block. Data can only be read out. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define MASK_ALL 15
#define OBJECTS 32
#define ERR_PARAM (-3)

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
    Sint32 left;
    Sint32 pos;
    char *buf;
    Sint32 size;
    ErrorFunc err_func;
    void *err_obj;
} Object;

void *memset(void *dst, int c, unsigned long n);
void *memcpy(void *dst, const void *src, unsigned long n);
void SJ_SplitChunk(Chunk *chunk, Sint32 bytes, Chunk *first, Chunk *rest);
void SJMEM_Destroy(Sj sj);
Uuid *SJMEM_GetUuid(Sj sj);
void SJMEM_Reset(Sj sj);
void SJMEM_GetChunk(Sj sj, Sint32 line, Sint32 bytes, Chunk *chunk);
void SJMEM_UngetChunk(Sj sj, Sint32 line, Chunk *chunk);
void SJMEM_PutChunk(Sj sj, Sint32 line, Chunk *chunk);
Sint32 SJMEM_GetNumData(Sj sj, Sint32 line);
Bool SJMEM_IsGetChunk(Sj sj, Sint32 line, Sint32 bytes, Sint32 *available);
void SJMEM_EntryErrFunc(Sj sj, ErrorFunc func, void *obj);

static const Uuid uuid = { 0xdd9eee41, 0x1679, 0x11d2, { 0x93, 0x6c, 0x00, 0x60, 0x08, 0x94, 0x48, 0xbc } };

Methods sjmem_vtbl = {
    { NULL, NULL, NULL },
    SJMEM_Destroy,
    SJMEM_GetUuid,
    SJMEM_Reset,
    SJMEM_GetChunk,
    SJMEM_UngetChunk,
    SJMEM_PutChunk,
    SJMEM_GetNumData,
    SJMEM_IsGetChunk,
    SJMEM_EntryErrFunc,
};
Sint32 sjmem_init_cnt = 0;
Object sjmem_obj[OBJECTS];

Sint32 SJMEM_Lock(Object *joint)
{
    Sint32 mask;

    (void)joint;
    mask = _builtin_get_imask();
    _builtin_set_imask(MASK_ALL);
    return mask;
}

void SJMEM_Unlock(Object *joint, Sint32 mask)
{
    (void)joint;
    _builtin_set_imask(mask);
}

/* The default error function stops the program here. */
void SJMEM_Error(void *obj, Sint32 code)
{
    (void)obj;
    (void)code;
    for (;;) {
    }
}

void SJMEM_Init(void)
{
    if (sjmem_init_cnt == 0) {
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }
    sjmem_init_cnt++;
}

void SJMEM_Finish(void)
{
    sjmem_init_cnt--;
    if (sjmem_init_cnt == 0) {
        memset(sjmem_obj, 0, sizeof(sjmem_obj));
    }
}

Sj SJMEM_Create(char *data, Sint32 size)
{
    Object *joint;
    Sint32 i;

    for (i = 0; i < OBJECTS; i++) {
        if (sjmem_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == OBJECTS) {
        return NULL;
    }
    joint = &sjmem_obj[i];
    joint->used = TRUE;
    joint->sj.methods = &sjmem_vtbl;
    joint->buf = data;
    joint->size = size;
    joint->uuid = (Uuid *)&uuid;
    joint->err_func = SJMEM_Error;
    joint->err_obj = joint;
    SJMEM_Reset(&joint->sj);
    return &joint->sj;
}

void SJMEM_Destroy(Sj sj)
{
    Object *joint = (Object *)sj;

    if (joint != NULL) {
        memset(joint, 0, sizeof(Object));
        joint->used = FALSE;
    }
}

Uuid *SJMEM_GetUuid(Sj sj)
{
    Object *joint = (Object *)sj;

    return joint->uuid;
}

void SJMEM_EntryErrFunc(Sj sj, ErrorFunc func, void *obj)
{
    Object *joint = (Object *)sj;

    joint->err_func = func;
    joint->err_obj = obj;
}

void SJMEM_Reset(Sj sj)
{
    Object *joint = (Object *)sj;

    joint->left = joint->size;
    joint->pos = 0;
}

Sint32 SJMEM_GetNumData(Sj sj, Sint32 line)
{
    Object *joint = (Object *)sj;

    if (line == LINE_DATA) {
        return joint->left;
    }
    if (line == LINE_FREE) {
        return 0;
    }
    if (joint->err_func != NULL) {
        joint->err_func(joint->err_obj, ERR_PARAM);
    }
    return 0;
}

void SJMEM_GetChunk(Sj sj, Sint32 line, Sint32 bytes, Chunk *chunk)
{
    Object *joint = (Object *)sj;
    Sint32 left;
    Sint32 mask;

    mask = SJMEM_Lock(joint);
    if (line == LINE_FREE) {
        chunk->size = 0;
        chunk->data = NULL;
    } else if (line == LINE_DATA) {
        left = joint->left;
        chunk->size = left < bytes ? left : bytes;
        chunk->data = joint->buf + joint->pos;
        joint->pos += chunk->size;
        joint->left -= chunk->size;
    } else {
        chunk->size = 0;
        chunk->data = NULL;
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    }
    SJMEM_Unlock(joint, mask);
}

void SJMEM_PutChunk(Sj sj, Sint32 line, Chunk *chunk)
{
    Object *joint = (Object *)sj;
    Sint32 mask;

    if (chunk->size <= 0 || chunk->data == NULL) {
        return;
    }
    mask = SJMEM_Lock(joint);
    if (line == LINE_FREE) {
    } else if (line == LINE_DATA) {
    } else {
        chunk->size = 0;
        chunk->data = NULL;
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    }
    SJMEM_Unlock(joint, mask);
}

void SJMEM_UngetChunk(Sj sj, Sint32 line, Chunk *chunk)
{
    Object *joint = (Object *)sj;
    Sint32 mask;

    if (chunk->size <= 0 || chunk->data == NULL) {
        return;
    }
    mask = SJMEM_Lock(joint);
    if (line == LINE_FREE) {
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    } else if (line == LINE_DATA) {
        Sint32 offset;
        Sint32 pos = joint->pos - chunk->size;

        pos = pos <= 0 ? 0 : pos;
        joint->pos = pos;
        joint->left = joint->size < joint->left + chunk->size ? joint->size : joint->left + chunk->size;
        offset = chunk->data - joint->buf;
        if (pos != offset && joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    } else {
        chunk->size = 0;
        chunk->data = NULL;
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    }
    SJMEM_Unlock(joint, mask);
}

Bool SJMEM_IsGetChunk(Sj sj, Sint32 line, Sint32 bytes, Sint32 *available)
{
    Object *joint = (Object *)sj;
    Sint32 n;
    Sint32 mask = SJMEM_Lock(joint);

    if (line == LINE_FREE) {
        n = 0;
    } else if (line == LINE_DATA) {
        n = joint->left < bytes ? joint->left : bytes;
    } else {
        n = 0;
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
    }
    *available = n;
    SJMEM_Unlock(joint, mask);
    return n == bytes;
}

char *SJMEM_GetBufPtr(Sj sj)
{
    return ((Object *)sj)->buf;
}

Sint32 SJMEM_GetBufSize(Sj sj)
{
    return ((Object *)sj)->size;
}
