/* Shinobi syMalloc: next-fit heap (K&R style) behind a replaceable interface; also the C library's malloc family.
   The dead if (0) block is inferred; the match needs it. */
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef unsigned char Uint8;
typedef unsigned long size_t;

#define NULL ((void *)0)
#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define UNIT 32

typedef union Cell {
    struct {
        union Cell *next;
        Uint32 units; /* block size in cells, header included */
    } h;
    char raw[UNIT];
} Cell;

typedef struct {
    void *(*malloc)(Uint32 size);
    void (*free)(void *p);
    void *(*calloc)(Uint32 n, Uint32 size);
    void *(*realloc)(void *p, Uint32 size);
} SYS_MALLOC_IF;

void *syMalloc_default_malloc(Uint32 size);
void syMalloc_default_free(void *p);
void *syMalloc_default_calloc(Uint32 n, Uint32 size);
void *syMalloc_default_realloc(void *p, Uint32 size);
SYS_MALLOC_IF *syMallocChangeIF(SYS_MALLOC_IF *api);
void free(void *p);
void *malloc(size_t size);

const char *sygMallocBuild = "\nsyMalloc Ver 2.01 Build:Sep 29 2000 10:23:34\n";
const Uint8 sygMallocVer[4] = {2, 0, 1, 0};
const SYS_MALLOC_IF sygMallocIF = {
    syMalloc_default_malloc, syMalloc_default_free, syMalloc_default_calloc,
    syMalloc_default_realloc};

SYS_MALLOC_IF *sygMallocIFPtr;
/* zero-size anchor of the circular, address-ordered free list */
Cell sygMallocBase;
Cell *sygMallocFreep;
static char *heapStart;
static Uint32 heapBytes;
static char *heapLow;

/* the start is rounded up but the size only down, so the heap may run up to
 * 31 bytes past the buffer */
void syMallocInit(void *mem, Uint32 size)
{
    Cell *c;

    heapLow = heapStart = (char *)(((Uint32)mem + sizeof(Cell) - 1) & ~(sizeof(Cell) - 1));
    size &= ~(sizeof(Cell) - 1);
    heapBytes = size;
    sygMallocBase.h.next = sygMallocFreep = &sygMallocBase;
    sygMallocBase.h.units = 0;
    syMallocChangeIF(NULL);
    c = (Cell *)heapStart;
    c->h.units = size / sizeof(Cell);
    free(c + 1);
}

SYS_MALLOC_IF *syMallocChangeIF(SYS_MALLOC_IF *api)
{
    SYS_MALLOC_IF *prev = sygMallocIFPtr;

    if (api == NULL)
        sygMallocIFPtr = (SYS_MALLOC_IF *)&sygMallocIF;
    else
        sygMallocIFPtr = api;
    return prev;
}

void syMallocFinish(void)
{
}

void syMallocStat(Uint32 *total, Uint32 *largest)
{
    Uint32 big;
    Uint32 sum;
    Cell *c;
    Cell *prev;
    Uint16 old;

    old = get_imask();
    set_imask(15);
    prev = sygMallocFreep;
    sum = 0;
    big = 0;
    for (c = prev->h.next;; prev = c, c = c->h.next) {
        if (c->h.units > 0) {
            sum += c->h.units - 1;
            if (big < c->h.units - 1)
                big = c->h.units - 1;
        }
        if (c == sygMallocFreep)
            break;
    }
    *total = sum * sizeof(Cell);
    *largest = big * sizeof(Cell);
    set_imask(old);
}

void *syMalloc(Uint32 size)
{
    return sygMallocIFPtr->malloc(size);
}

void *malloc(size_t size)
{
    return sygMallocIFPtr->malloc(size);
}

void *syMalloc_default_malloc(Uint32 size)
{
    Cell *c;
    Cell *prev;
    Uint32 need;
    Uint16 old;

    old = get_imask();
    set_imask(15);
    need = ((size + sizeof(Cell) - 1) / sizeof(Cell)) + 1;
    prev = sygMallocFreep;
    for (c = prev->h.next;; prev = c, c = c->h.next) {
        if (c->h.units >= need) {
            if (c->h.units == need) {
                prev->h.next = c->h.next;
            } else {
                c->h.units -= need;
                c += c->h.units;
                c->h.units = need;
            }
            sygMallocFreep = prev;
            set_imask(old);
            return c + 1;
        }
        if (c == sygMallocFreep) {
            set_imask(old);
            return NULL;
        }
    }
    set_imask(old);
}

void syFree(void *p)
{
    sygMallocIFPtr->free(p);
}

void free(void *p)
{
    sygMallocIFPtr->free(p);
}

void syMalloc_default_free(void *p)
{
    Cell *c;
    Cell *prev;
    Uint16 old;

    old = get_imask();
    set_imask(15);
    if (p != NULL) {
        c = (Cell *)p - 1;
        for (prev = sygMallocFreep; !(c > prev && c < prev->h.next); prev = prev->h.next) {
            if (prev >= prev->h.next && (c > prev || c < prev->h.next))
                break;
        }
        if (c + c->h.units == prev->h.next) {
            c->h.units += prev->h.next->h.units;
            c->h.next = prev->h.next->h.next;
        } else {
            c->h.next = prev->h.next;
        }
        if (prev + prev->h.units == c) {
            prev->h.units += c->h.units;
            prev->h.next = c->h.next;
        } else {
            prev->h.next = c;
        }
        sygMallocFreep = prev;
    }
    set_imask(old);
}

void *syRealloc(void *p, Uint32 size)
{
    return sygMallocIFPtr->realloc(p, size);
}

void *realloc(void *p, size_t size)
{
    return sygMallocIFPtr->realloc(p, size);
}

/* frees p, then retakes a block and moves the data; as on the disc, the room check skips the block at
   sygMallocFreep and accepts one that starts at the heap end */
void *syMalloc_default_realloc(void *p, Uint32 size)
{
    Cell *dst;
    Cell *src;
    Cell *prev;
    Cell *c;
    Cell *blk;
    Uint32 need;
    Uint32 keep;
    Uint32 avail;
    Uint16 old;

    blk = (Cell *)p;
    old = get_imask();
    set_imask(15);
    need = ((size + sizeof(Cell) - 1) / sizeof(Cell)) + 1;
    dst = blk - 1;
    prev = sygMallocFreep;
    if (need <= dst->h.units) {
        keep = need;
        if (0) {
            Cell *tail = dst + need;

            tail->h.units = keep - need;
            dst->h.units = need;
            free(tail + 1);
            return blk;
        }
    } else {
        keep = dst->h.units;
        avail = dst->h.units;
        for (c = prev->h.next;; c = c->h.next) {
            if (c == prev) {
                set_imask(old);
                return NULL;
            }
            if (!(((char *)c >= heapLow && heapLow + heapBytes >= (char *)c) ||
                  c == &sygMallocBase)) {
                set_imask(old);
                return NULL;
            }
            if (c->h.units >= need)
                break;
            if (c + c->h.units == dst)
                avail += c->h.units;
            if (dst + dst->h.units == c)
                avail += c->h.units;
            if (avail >= need)
                break;
        }
    }
    src = blk;
    free(blk);
    prev = sygMallocFreep;
    for (c = prev->h.next;; prev = c, c = c->h.next) {
        if (c->h.units >= need) {
            if (c->h.units == need) {
                prev->h.next = c->h.next;
            } else {
                c->h.units -= need;
                c += c->h.units;
            }
            if (src != c + 1) {
                if (src < c + 1) {
                    src += keep - 2;
                    for (dst = c + keep - 1; dst >= c + 1;)
                        *dst-- = *src--;
                } else if (src > c + 1) {
                    for (dst = c + 1; dst < c + keep;)
                        *dst++ = *src++;
                }
            }
            c->h.units = need;
            sygMallocFreep = prev;
            set_imask(old);
            return c + 1;
        }
        if (c == sygMallocFreep) {
            set_imask(old);
            return NULL;
        }
    }
}

void *syCalloc(Uint32 n, Uint32 size)
{
    return sygMallocIFPtr->calloc(n, size);
}

void *calloc(size_t n, size_t size)
{
    return sygMallocIFPtr->calloc(n, size);
}

void *syMalloc_default_calloc(Uint32 n, Uint32 size)
{
    Uint8 *p;
    Uint32 i;
    Uint16 old;

    old = get_imask();
    set_imask(15);
    size *= n;
    if ((p = malloc(size)) != NULL) {
        for (i = 0; i < size; i += sizeof(Uint32))
            *(Uint32 *)(p + i) = 0;
        /* a no-op: the word loop already cleared these bytes */
        for (i -= sizeof(Uint32); i < (size & (sizeof(Uint32) - 1)); i++)
            p[i] = 0;
        set_imask(old);
        return p;
    } else {
        set_imask(old);
        return NULL;
    }
}
