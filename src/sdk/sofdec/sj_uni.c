/* CRI SJ: stream joint made of chunk lists. In JOIN mode it merges and splits the chunks. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define MASK_ALL 15
#define OBJECTS 64
#define ERR_PARAM (-3)
#define LINES 4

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

enum { SEPARATE, JOIN };

typedef struct Link Link;

struct Link {
    Link *next;
    Sint32 unknown;
    Chunk chunk;
};

typedef struct {
    Joint sj;
    Sint8 used;
    Sint8 mode;
    Uuid *uuid;
    Link *work;
    Sint32 links;
    Link *pool;
    Link *lines[LINES];
    ErrorFunc err_func;
    void *err_obj;
} Object;

void *memset(void *dst, int c, unsigned long n);
void *memcpy(void *dst, const void *src, unsigned long n);
void SJ_SplitChunk(Chunk *chunk, Sint32 bytes, Chunk *first, Chunk *rest);
void SJUNI_Destroy(Sj sj);
Uuid *SJUNI_GetUuid(Sj sj);
void SJUNI_Reset(Sj sj);
void SJUNI_GetChunk(Sj sj, Sint32 line, Sint32 bytes, Chunk *chunk);
void SJUNI_UngetChunk(Sj sj, Sint32 line, Chunk *chunk);
void SJUNI_PutChunk(Sj sj, Sint32 line, Chunk *chunk);
Sint32 SJUNI_GetNumData(Sj sj, Sint32 line);
Bool SJUNI_IsGetChunk(Sj sj, Sint32 line, Sint32 bytes, Sint32 *available);
void SJUNI_EntryErrFunc(Sj sj, ErrorFunc func, void *obj);

static const Uuid uuid = { 0x2e534fa3, 0xaf97, 0x11d2, { 0xa5, 0x27, 0x00, 0x60, 0x08, 0x94, 0x48, 0xbc } };

Methods sjuni_vtbl = {
    { NULL, NULL, NULL },
    SJUNI_Destroy,
    SJUNI_GetUuid,
    SJUNI_Reset,
    SJUNI_GetChunk,
    SJUNI_UngetChunk,
    SJUNI_PutChunk,
    SJUNI_GetNumData,
    SJUNI_IsGetChunk,
    SJUNI_EntryErrFunc,
};
Sint32 sjuni_init_cnt = 0;
Object sjuni_obj[OBJECTS];

Sint32 SJUNI_Lock(Object *joint)
{
    Sint32 mask;

    (void)joint;
    mask = _builtin_get_imask();
    _builtin_set_imask(MASK_ALL);
    return mask;
}

void SJUNI_Unlock(Object *joint, Sint32 mask)
{
    (void)joint;
    _builtin_set_imask(mask);
}

/* The default error function stops the program here. */
void SJUNI_Error(void *obj, Sint32 code)
{
    (void)obj;
    (void)code;
    for (;;) {
    }
}

void SJUNI_Init(void)
{
    if (sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
    sjuni_init_cnt++;
}

void SJUNI_Finish(void)
{
    sjuni_init_cnt--;
    if (sjuni_init_cnt == 0) {
        memset(sjuni_obj, 0, sizeof(sjuni_obj));
    }
}

Sj SJUNI_Create(Sint32 mode, char *work, Sint32 bytes)
{
    Object *joint;
    Sint32 i;

    for (i = 0; i < OBJECTS; i++) {
        if (sjuni_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == OBJECTS) {
        return NULL;
    }
    joint = &sjuni_obj[i];
    joint->used = TRUE;
    joint->mode = mode;
    joint->sj.methods = &sjuni_vtbl;
    joint->mode = mode;
    joint->uuid = (Uuid *)&uuid;
    joint->work = (Link *)work;
    joint->links = bytes / sizeof(Link);
    joint->err_func = SJUNI_Error;
    joint->err_obj = joint;
    SJUNI_Reset(&joint->sj);
    return &joint->sj;
}

void SJUNI_Destroy(Sj sj)
{
    Object *joint = (Object *)sj;

    if (joint != NULL) {
        memset(joint, 0, sizeof(Object));
        joint->used = FALSE;
    }
}

Uuid *SJUNI_GetUuid(Sj sj)
{
    Object *joint = (Object *)sj;

    return joint->uuid;
}

void SJUNI_EntryErrFunc(Sj sj, ErrorFunc func, void *obj)
{
    Object *joint = (Object *)sj;

    joint->err_func = func;
    joint->err_obj = obj;
}

void SJUNI_Reset(Sj sj)
{
    Object *joint = (Object *)sj;
    Link *work;
    Sint32 i;

    work = joint->work;
    joint->pool = work;
    for (i = 0; i < joint->links - 1; i++) {
        work[i].next = &work[i + 1];
        work[i].chunk.data = NULL;
        work[i].chunk.size = 0;
    }
    work[i].next = NULL;
    work[i].chunk.data = NULL;
    work[i].chunk.size = 0;
    for (i = 0; i < LINES; i++) {
        joint->lines[i] = NULL;
    }
}

Sint32 SJUNI_GetNumData(Sj sj, Sint32 line)
{
    Object *joint = (Object *)sj;
    Link *link;
    Sint32 bytes;

    if (line < 0 || line >= LINES) {
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
        return 0;
    }
    bytes = 0;
    for (link = joint->lines[line]; link != NULL; link = link->next) {
        bytes += link->chunk.size;
    }
    return bytes;
}

void SJUNI_GetChunk(Sj sj, Sint32 line, Sint32 bytes, Chunk *chunk)
{
    Object *joint = (Object *)sj;
    Link *link;
    Sint32 mask;
    Chunk first;
    Chunk rest;

    if (line < 0 || line >= LINES) {
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
        chunk->data = NULL;
        chunk->size = 0;
        return;
    }
    mask = SJUNI_Lock(joint);
    link = joint->lines[line];
    if (link == NULL) {
        chunk->data = NULL;
        chunk->size = 0;
    } else {
        first = link->chunk;
        if (first.size <= bytes) {
            *chunk = first;
            joint->lines[line] = link->next;
            link->next = joint->pool;
            joint->pool = link;
        } else if (joint->mode == JOIN) {
            SJ_SplitChunk(&first, bytes, &first, &rest);
            *chunk = first;
            link->chunk = rest;
        } else {
            chunk->data = NULL;
            chunk->size = 0;
        }
    }
    SJUNI_Unlock(joint, mask);
}

void SJUNI_PutChunk(Sj sj, Sint32 line, Chunk *chunk)
{
    Object *joint = (Object *)sj;
    Link **end;
    Link *last;
    Link *link;
    Sint32 mask;

    if (line < 0 || line >= LINES) {
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
        return;
    }
    if (chunk->size <= 0 || chunk->data == NULL) {
        return;
    }
    mask = SJUNI_Lock(joint);
    last = NULL;
    for (end = &joint->lines[line]; *end != NULL; end = &(*end)->next) {
        last = *end;
    }
    if (joint->mode == JOIN && last != NULL && last->chunk.data + last->chunk.size == chunk->data) {
        last->chunk.size += chunk->size;
    } else {
        link = joint->pool;
        if (link == NULL) {
            if (joint->err_func != NULL) {
                joint->err_func(joint->err_obj, ERR_PARAM);
            }
        } else {
            joint->pool = link->next;
            link->next = NULL;
            link->chunk = *chunk;
            *end = link;
        }
    }
    SJUNI_Unlock(joint, mask);
}

void SJUNI_UngetChunk(Sj sj, Sint32 line, Chunk *chunk)
{
    Object *joint = (Object *)sj;
    Link *link;
    Sint32 mask;

    if (line < 0 || line >= LINES) {
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
        return;
    }
    if (chunk->size <= 0 || chunk->data == NULL) {
        return;
    }
    mask = SJUNI_Lock(joint);
    link = joint->lines[line];
    if (joint->mode == JOIN && link != NULL && chunk->data + chunk->size == link->chunk.data) {
        link->chunk.data = chunk->data;
        link->chunk.size += chunk->size;
    } else {
        link = joint->pool;
        if (link == NULL) {
            if (joint->err_func != NULL) {
                joint->err_func(joint->err_obj, ERR_PARAM);
            }
        } else {
            joint->pool = link->next;
            link->next = NULL;
            link->chunk = *chunk;
            link->next = joint->lines[line];
            joint->lines[line] = link;
        }
    }
    SJUNI_Unlock(joint, mask);
}

Bool SJUNI_IsGetChunk(Sj sj, Sint32 line, Sint32 bytes, Sint32 *available)
{
    Object *joint = (Object *)sj;
    Link *link;
    Chunk first;

    *available = 0;
    if (line < 0 || line >= LINES) {
        if (joint->err_func != NULL) {
            joint->err_func(joint->err_obj, ERR_PARAM);
        }
        return FALSE;
    }
    link = joint->lines[line];
    if (link == NULL) {
        return FALSE;
    }
    first = link->chunk;
    *available = first.size;
    if (joint->mode == JOIN) {
        if (first.size >= bytes) {
            return TRUE;
        }
    } else if (first.size == bytes) {
        return TRUE;
    }
    return FALSE;
}

Sint32 SJUNI_GetNumChunk(Sj sj, Sint32 line)
{
    Object *joint = (Object *)sj;
    Link *link;
    Sint32 n;

    for (link = joint->lines[line], n = 0; link != NULL; link = link->next) {
        n++;
    }
    return n;
}

Sint32 SJUNI_GetNumChainPool(Sj sj)
{
    Object *joint = (Object *)sj;
    Link *link;
    Sint32 n;

    for (link = joint->pool, n = 0; link != NULL; link = link->next) {
        n++;
    }
    return n;
}
