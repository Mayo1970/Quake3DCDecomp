/* GD-ROM file access: cached directory tree, four read handles and stdio wrappers. */
#ifdef __GNUC__
/* Host build only: the code casts between int and pointers, which are 32-bit on the
   target, and the original reads err and ret unset. */
#pragma GCC diagnostic ignored "-Wint-to-pointer-cast"
#pragma GCC diagnostic ignored "-Wpointer-to-int-cast"
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#pragma GCC diagnostic ignored "-Wuninitialized"
#endif
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)
#define DC_ASSERT(x) if (!(x)) fn_8c054f68(__FILE__, __LINE__)
#define NULL ((void *)0)
#define MAX_HANDLES 4
#define MAX_DIRS 200
#define SECTOR_SIZE 2048

typedef struct {
    int unknown0;
    int size;
    unsigned char flags;
    char pad9;
    char name[34];
} dirent_t;

typedef struct {
    int count;
    int pad4[3];
    dirent_t entries[1];
} dirrec_t;

typedef struct {
    int pad0[3];
    int size;
} gdfsHandle_t;

typedef struct {
    gdfsHandle_t *gdfs;
    int writable;
    char buf[SECTOR_SIZE];
    int seekSector;
    int bufPos;
    int size;
    int pos;
    char *mem;
} fileHandle_t;

typedef struct {
    char *name;
    dirrec_t *rec;
} dirCache_t;

typedef struct {
    int unused;
} FILE;

fileHandle_t g_8c2e2bc8[MAX_HANDLES];
dirCache_t g_8c2e4c38[MAX_DIRS];
int g_8c2e5278;
dirCache_t *g_8c2e527c;

extern char g_8c312d40[];
extern char g_8c313f80[];

void fn_8c054f68(const char *file, int line);
void fn_8c05597c(const char *fmt, ...);
void fn_8c057fa4(const char *fmt, ...);
void fn_8c054fb8(void);
char *Q_strupr(char *s);
void *Hunk_Alloc(int size, const char *name);
void fn_8c055d78(void *dest, const void *src, unsigned long count);
int sprintf(char *buf, const char *fmt, ...);
unsigned long strlen(const char *s);
char *strncpy(char *dst, const char *src, unsigned long n);
char *strstr(const char *s, const char *find);
void *memset(void *s, int c, unsigned long n);
int Q_vsnprintf(char *dest, const char *fmt, char *args, int size);
#define strcpy _builtin_strcpy
#define strcmp _builtin_strcmp

int gdFsLoadDir(const char *name, dirrec_t *rec);
int gdFsInit(int maxOpen, void *work, int maxDirent, void *dirbuf);
void gdFsEntryErrFuncAll(void (*fn)(void *obj, int err), void *obj);
gdfsHandle_t *gdFsOpen(const char *name, dirrec_t *rec);
void gdFsClose(gdfsHandle_t *gdfs);
int gdFsSeek(gdfsHandle_t *gdfs, int offset, int origin);
int gdFsRead(gdfsHandle_t *gdfs, int nsec, void *buf);

void fn_8c054600(void *obj, int err)
{
    (void)obj;
    if (err == -23 || err == -33) {
        fn_8c05597c("GD Error: %d", err);
    }
}

void fn_8c054624(char *dir)
{
    char path[64];
    dirCache_t *cache;
    dirent_t *e;
    int size;
    char *buf;
    dirrec_t *rec;
    int stat;
    int count;
    int i;

    Q_strupr(dir);
    stat = gdFsLoadDir(dir, NULL);
#line 71 "dc/dc_file.c"
    DC_ASSERT(stat == 0);
    rec = (dirrec_t *)g_8c313f80;
    size = rec->count * sizeof(dirent_t) + 16;
    buf = Hunk_Alloc(size + 64, "dir");
    cache = &g_8c2e4c38[g_8c2e5278];
    cache->name = buf;
    cache->rec = (dirrec_t *)(buf + 64);
    g_8c2e5278++;
    if (g_8c2e5278 >= MAX_DIRS) {
        fn_8c05597c("DC_CacheTree: excessive directories");
    }
    strcpy(cache->name, dir);
    fn_8c055d78(cache->rec, rec, size);
    count = cache->rec->count;
    e = cache->rec->entries;
    for (i = 0; i < count; i++, e++) {
        if (!(e->flags & 2)) {
            continue;
        }
        if (!strcmp(e->name, ".") || !strcmp(e->name, "..")) {
            continue;
        }
        sprintf(path, "%s\\%s", dir, e->name);
        fn_8c054624(path);
    }
}

void fn_8c054760(void)
{
    int tries;
    int stat;

    fn_8c057fa4("DC_InitFileSystem: Start\n");
    for (tries = 8; tries > 0; tries--) {
        stat = gdFsInit(MAX_HANDLES, g_8c312d40, 192, g_8c313f80);
        if (stat == 0) {
            break;
        }
    }
    if (tries == 0) {
        fn_8c054fb8();
    }
    gdFsEntryErrFuncAll(fn_8c054600, NULL);
    fn_8c054624("\\quake3\\baseq3");
    g_8c2e527c = g_8c2e4c38;
    fn_8c057fa4("DC_InitFileSystem: End\n");
}

int fn_8c0547cc(char *path, gdfsHandle_t **out)
{
    char dir[64];
    char name[64];
    char *p;
    char *d;
    char c;
    int n;
    int dot;
    int i;
    int count;
    dirent_t *e;

    p = path + strlen(path) - 1;
    while (p != path && p[-1] != '\\' && p[-1] != '/' && p[-1] != ':') {
        p--;
    }
    n = p - path - 1;
    strncpy(dir, path, n);
    dir[n] = 0;
    d = name;
    dot = 0;
    do {
        c = *p++;
        switch (c) {
        case '-':
            c = '_';
            break;
        case '.':
            if (!dot) {
                dot = 1;
            } else {
                c = '_';
            }
            break;
        }
        *d++ = c;
    } while (c);

    if (strcmp(g_8c2e527c->name, dir)) {
        for (i = 0; i < g_8c2e5278; i++) {
            if (!strcmp(g_8c2e4c38[i].name, dir)) {
                break;
            }
        }
        if (i >= g_8c2e5278) {
            if (out) {
                *out = NULL;
            }
            return -1;
        }
        g_8c2e527c = &g_8c2e4c38[i];
    }
    if (!out) {
        count = g_8c2e527c->rec->count;
        e = g_8c2e527c->rec->entries;
        for (i = 0; i < count; i++, e++) {
            if (!(e->flags & 2) && !strcmp(e->name, name)) {
                return e->size;
            }
        }
    } else {
        *out = gdFsOpen(name, g_8c2e527c->rec);
    }
    return -1;
}

int fn_8c05497c(char *mem, int size)
{
    int i;

    for (i = 0; i < MAX_HANDLES; i++) {
        if (!g_8c2e2bc8[i].gdfs && !g_8c2e2bc8[i].writable && !g_8c2e2bc8[i].mem) {
            g_8c2e2bc8[i].mem = mem;
            g_8c2e2bc8[i].size = size;
            goto done;
        }
    }
    i = -1;
done:
    return i;
}

int fn_8c0549c0(int h)
{
    if (g_8c2e2bc8[h - 1].gdfs) {
        return 1;
    }
    return 0;
}

int fn_8c0549da(char *name)
{
    int size;

    size = -1;
    if (name[0] == 'A' && name[1] == ':') {
        size = fn_8c0547cc(name + 2, NULL);
        if (size > 0) {
        }
    }
    return size;
}

int fn_8c054a02(char *name, int mode)
{
    gdfsHandle_t *gdfs;
    int i;

    (void)mode; for (i = 0; i < MAX_HANDLES; i++) {
        if (!g_8c2e2bc8[i].gdfs && !g_8c2e2bc8[i].writable && !g_8c2e2bc8[i].mem) {
            break;
        }
    }
    if (i >= MAX_HANDLES) {
        fn_8c05597c("DC_open: no more handles");
    }
    if (name[0] == 'A' && name[1] == ':') {
        fn_8c0547cc(name + 2, &gdfs);
        if (gdfs) {
            g_8c2e2bc8[i].gdfs = gdfs;
            g_8c2e2bc8[i].size = gdfs->size;
            goto done;
        }
    }
    i = -1;
done:
    return i;
}

int fn_8c054a9a(int h)
{
    if (h < 0 || h > 3) {
        fn_8c05597c("DC_close: bad handle");
    }
    if (g_8c2e2bc8[h].gdfs) {
        gdFsClose(g_8c2e2bc8[h].gdfs);
    }
    memset(&g_8c2e2bc8[h], 0, sizeof(fileHandle_t));
    return 0;
}

int fn_8c054b00(int h, char *buf, int len)
{
    int stat;
    int err;
    int total;
    long n;
    fileHandle_t *fh;

    if (h < 0 || h > 3) {
        fn_8c05597c("DC_read: bad handle");
    }
    total = len;
    if ((fh = &g_8c2e2bc8[h])->gdfs) {
        if (fh->seekSector) {
            gdFsSeek(fh->gdfs, fh->seekSector - 1, 0);
            if (fh->bufPos) {
                stat = gdFsRead(fh->gdfs, 1, fh->buf);
                if (stat) {
                    fn_8c05597c("DC_read (GD): Failure, err: %d", err);
                }
            }
            fh->seekSector = 0;
        }
        if (fh->bufPos) {
            n = len;
            if (n > SECTOR_SIZE - fh->bufPos) {
                n = SECTOR_SIZE - fh->bufPos;
            }
            fn_8c055d78(buf, fh->buf + fh->bufPos, n);
            len -= n;
            buf += n;
            fh->bufPos += n;
            fh->bufPos &= SECTOR_SIZE - 1;
        }
        n = len / SECTOR_SIZE;
        if (n) {
            stat = gdFsRead(fh->gdfs, n, buf);
            if (stat) {
                fn_8c05597c("DC_read (GD): Failure, err: %d", err);
            }
            buf += n * SECTOR_SIZE;
            len -= n * SECTOR_SIZE;
        }
        n = len & (SECTOR_SIZE - 1);
        if (n) {
            stat = gdFsRead(fh->gdfs, 1, fh->buf);
            if (stat) {
                fn_8c05597c("DC_read (GD): Failure, err: %d", err);
            }
            fn_8c055d78(buf, fh->buf, n);
            fh->bufPos = n;
        }
        fh->pos += total;
    } else {
        fn_8c055d78(buf, fh->mem + fh->pos, len);
        fh->pos += len;
    }
    return total;
}

int fn_8c054c8a(int h, char *buf, int len)
{
    int ret;

    (void)len; (void)buf; if (h < 0 || h > 3) {
        fn_8c05597c("DC_write: bad handle");
    }
    if (!g_8c2e2bc8[h].writable) {
        fn_8c05597c("DC_write: file write not available");
    }
    return ret;
}

int fn_8c054cc4(int h, int offset, int whence)
{
    int ret;

    if (h < 0 || h > 3) {
        fn_8c05597c("DC_lseek: bad handle");
    }
    if (g_8c2e2bc8[h].gdfs) {
        switch (whence) {
        case 0:
            g_8c2e2bc8[h].pos = offset;
            break;
        case 1:
            g_8c2e2bc8[h].pos += offset;
            break;
        case 2:
            g_8c2e2bc8[h].pos = g_8c2e2bc8[h].size;
            break;
        }
        g_8c2e2bc8[h].seekSector = g_8c2e2bc8[h].pos / SECTOR_SIZE + 1;
        g_8c2e2bc8[h].bufPos = g_8c2e2bc8[h].pos % SECTOR_SIZE;
        ret = g_8c2e2bc8[h].pos;
    } else {
    switch (whence) {
    case 0:
        g_8c2e2bc8[h].pos = offset;
        break;
    case 1:
        g_8c2e2bc8[h].pos += offset;
        break;
    case 2:
        g_8c2e2bc8[h].pos = g_8c2e2bc8[h].size;
        break;
    }
    ret = g_8c2e2bc8[h].pos;
    }
    return ret;
}

FILE *fn_8c054db8(char *name, char *mode)
{
    int flags;
    FILE *fp;

    flags = 0;
    if (strstr(mode, "a+")) {
        flags = 50;
    } else if (strstr(mode, "a")) {
        flags = 49;
    }
    if (strstr(mode, "r+")) {
        flags = 2;
    } else if (strstr(mode, "r")) {
        flags = 0;
    }
    if (strstr(mode, "w+")) {
        flags = 98;
    } else if (strstr(mode, "w")) {
        flags = 97;
    }
    if (strstr(mode, "t")) {
        flags |= 256;
    } else {
        flags |= 512;
    }
    fp = (FILE *)(fn_8c054a02(name, flags) + 1);
    return fp;
}

int fn_8c054e70(FILE *fp)
{
    fn_8c054a9a((int)fp - 1);
    return 0;
}

int fn_8c054e82(FILE *fp)
{
    (void)fp; return 0;
}

int fn_8c054e86(FILE *fp, char *fmt, ...)
{
    char *argptr;
    char text[128];

    VA_START(argptr, fmt);
    Q_vsnprintf(text, fmt, argptr, sizeof(text));
    return fn_8c054c8a((int)fp - 1, text, strlen(text));
}

int fn_8c054ed6(void *buf, int size, int count, FILE *fp)
{
    int len;

    len = size * count;
    if (len) {
        fn_8c054b00((int)fp - 1, buf, len);
        return count;
    }
    return 0;
}

int fn_8c054f06(FILE *fp, int offset, int whence)
{
    fn_8c054cc4((int)fp - 1, offset, whence);
    return 0;
}

int fn_8c054f18(FILE *fp)
{
    return fn_8c054cc4((int)fp - 1, 0, 1);
}

unsigned fn_8c054f26(void *buf, int size, int count, FILE *fp)
{
    return fn_8c054c8a((int)fp - 1, buf, size * count);
}
