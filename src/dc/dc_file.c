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
#define DC_ASSERT(x) if (!(x)) DC_AssertFailed(__FILE__, __LINE__)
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

fileHandle_t fileHandles[MAX_HANDLES];
dirCache_t dirCache[MAX_DIRS];
int dirCacheCount;
dirCache_t *dirCacheCurrent;

extern char gdfsWork[];
extern char gdfsDirBuffer[];

void DC_AssertFailed(const char *file, int line);
void Sys_Error(const char *fmt, ...);
void DC_Printf(const char *fmt, ...);
void Sys_Quit(void);
char *Q_strupr(char *s);
void *Hunk_Alloc(int size, const char *name);
void Com_Memcpy(void *dest, const void *src, unsigned long count);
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

void DC_GDErrorCallback(void *obj, int err)
{
    (void)obj;
    if (err == -23 || err == -33) {
        Sys_Error("GD Error: %d", err);
    }
}

void DC_CacheTree(char *dir)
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
    rec = (dirrec_t *)gdfsDirBuffer;
    size = rec->count * sizeof(dirent_t) + 16;
    buf = Hunk_Alloc(size + 64, "dir");
    cache = &dirCache[dirCacheCount];
    cache->name = buf;
    cache->rec = (dirrec_t *)(buf + 64);
    dirCacheCount++;
    if (dirCacheCount >= MAX_DIRS) {
        Sys_Error("DC_CacheTree: excessive directories");
    }
    strcpy(cache->name, dir);
    Com_Memcpy(cache->rec, rec, size);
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
        DC_CacheTree(path);
    }
}

void DC_InitFileSystem(void)
{
    int tries;
    int stat;

    DC_Printf("DC_InitFileSystem: Start\n");
    for (tries = 8; tries > 0; tries--) {
        stat = gdFsInit(MAX_HANDLES, gdfsWork, 192, gdfsDirBuffer);
        if (stat == 0) {
            break;
        }
    }
    if (tries == 0) {
        Sys_Quit();
    }
    gdFsEntryErrFuncAll(DC_GDErrorCallback, NULL);
    DC_CacheTree("\\quake3\\baseq3");
    dirCacheCurrent = dirCache;
    DC_Printf("DC_InitFileSystem: End\n");
}

int DC_GDLookupFile(char *path, gdfsHandle_t **out)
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

    if (strcmp(dirCacheCurrent->name, dir)) {
        for (i = 0; i < dirCacheCount; i++) {
            if (!strcmp(dirCache[i].name, dir)) {
                break;
            }
        }
        if (i >= dirCacheCount) {
            if (out) {
                *out = NULL;
            }
            return -1;
        }
        dirCacheCurrent = &dirCache[i];
    }
    if (!out) {
        count = dirCacheCurrent->rec->count;
        e = dirCacheCurrent->rec->entries;
        for (i = 0; i < count; i++, e++) {
            if (!(e->flags & 2) && !strcmp(e->name, name)) {
                return e->size;
            }
        }
    } else {
        *out = gdFsOpen(name, dirCacheCurrent->rec);
    }
    return -1;
}

int DC_OpenMemFile(char *mem, int size)
{
    int i;

    for (i = 0; i < MAX_HANDLES; i++) {
        if (!fileHandles[i].gdfs && !fileHandles[i].writable && !fileHandles[i].mem) {
            fileHandles[i].mem = mem;
            fileHandles[i].size = size;
            goto done;
        }
    }
    i = -1;
done:
    return i;
}

int DC_IsGDFile(int h)
{
    if (fileHandles[h - 1].gdfs) {
        return 1;
    }
    return 0;
}

int DC_GDFileSize(char *name)
{
    int size;

    size = -1;
    if (name[0] == 'A' && name[1] == ':') {
        size = DC_GDLookupFile(name + 2, NULL);
        if (size > 0) {
        }
    }
    return size;
}

int DC_open(char *name, int mode)
{
    gdfsHandle_t *gdfs;
    int i;

    (void)mode; for (i = 0; i < MAX_HANDLES; i++) {
        if (!fileHandles[i].gdfs && !fileHandles[i].writable && !fileHandles[i].mem) {
            break;
        }
    }
    if (i >= MAX_HANDLES) {
        Sys_Error("DC_open: no more handles");
    }
    if (name[0] == 'A' && name[1] == ':') {
        DC_GDLookupFile(name + 2, &gdfs);
        if (gdfs) {
            fileHandles[i].gdfs = gdfs;
            fileHandles[i].size = gdfs->size;
            goto done;
        }
    }
    i = -1;
done:
    return i;
}

int DC_close(int h)
{
    if (h < 0 || h > 3) {
        Sys_Error("DC_close: bad handle");
    }
    if (fileHandles[h].gdfs) {
        gdFsClose(fileHandles[h].gdfs);
    }
    memset(&fileHandles[h], 0, sizeof(fileHandle_t));
    return 0;
}

int DC_read(int h, char *buf, int len)
{
    int stat;
    int err;
    int total;
    long n;
    fileHandle_t *fh;

    if (h < 0 || h > 3) {
        Sys_Error("DC_read: bad handle");
    }
    total = len;
    if ((fh = &fileHandles[h])->gdfs) {
        if (fh->seekSector) {
            gdFsSeek(fh->gdfs, fh->seekSector - 1, 0);
            if (fh->bufPos) {
                stat = gdFsRead(fh->gdfs, 1, fh->buf);
                if (stat) {
                    Sys_Error("DC_read (GD): Failure, err: %d", err);
                }
            }
            fh->seekSector = 0;
        }
        if (fh->bufPos) {
            n = len;
            if (n > SECTOR_SIZE - fh->bufPos) {
                n = SECTOR_SIZE - fh->bufPos;
            }
            Com_Memcpy(buf, fh->buf + fh->bufPos, n);
            len -= n;
            buf += n;
            fh->bufPos += n;
            fh->bufPos &= SECTOR_SIZE - 1;
        }
        n = len / SECTOR_SIZE;
        if (n) {
            stat = gdFsRead(fh->gdfs, n, buf);
            if (stat) {
                Sys_Error("DC_read (GD): Failure, err: %d", err);
            }
            buf += n * SECTOR_SIZE;
            len -= n * SECTOR_SIZE;
        }
        n = len & (SECTOR_SIZE - 1);
        if (n) {
            stat = gdFsRead(fh->gdfs, 1, fh->buf);
            if (stat) {
                Sys_Error("DC_read (GD): Failure, err: %d", err);
            }
            Com_Memcpy(buf, fh->buf, n);
            fh->bufPos = n;
        }
        fh->pos += total;
    } else {
        Com_Memcpy(buf, fh->mem + fh->pos, len);
        fh->pos += len;
    }
    return total;
}

int DC_write(int h, char *buf, int len)
{
    int ret;

    (void)len; (void)buf; if (h < 0 || h > 3) {
        Sys_Error("DC_write: bad handle");
    }
    if (!fileHandles[h].writable) {
        Sys_Error("DC_write: file write not available");
    }
    return ret;
}

int DC_lseek(int h, int offset, int whence)
{
    int ret;

    if (h < 0 || h > 3) {
        Sys_Error("DC_lseek: bad handle");
    }
    if (fileHandles[h].gdfs) {
        switch (whence) {
        case 0:
            fileHandles[h].pos = offset;
            break;
        case 1:
            fileHandles[h].pos += offset;
            break;
        case 2:
            fileHandles[h].pos = fileHandles[h].size;
            break;
        }
        fileHandles[h].seekSector = fileHandles[h].pos / SECTOR_SIZE + 1;
        fileHandles[h].bufPos = fileHandles[h].pos % SECTOR_SIZE;
        ret = fileHandles[h].pos;
    } else {
    switch (whence) {
    case 0:
        fileHandles[h].pos = offset;
        break;
    case 1:
        fileHandles[h].pos += offset;
        break;
    case 2:
        fileHandles[h].pos = fileHandles[h].size;
        break;
    }
    ret = fileHandles[h].pos;
    }
    return ret;
}

FILE *DC_fopen(char *name, char *mode)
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
    fp = (FILE *)(DC_open(name, flags) + 1);
    return fp;
}

int DC_fclose(FILE *fp)
{
    DC_close((int)fp - 1);
    return 0;
}

int DC_fflush(FILE *fp)
{
    (void)fp; return 0;
}

int DC_fprintf(FILE *fp, char *fmt, ...)
{
    char *argptr;
    char text[128];

    VA_START(argptr, fmt);
    Q_vsnprintf(text, fmt, argptr, sizeof(text));
    return DC_write((int)fp - 1, text, strlen(text));
}

int DC_fread(void *buf, int size, int count, FILE *fp)
{
    int len;

    len = size * count;
    if (len) {
        DC_read((int)fp - 1, buf, len);
        return count;
    }
    return 0;
}

int DC_fseek(FILE *fp, int offset, int whence)
{
    DC_lseek((int)fp - 1, offset, whence);
    return 0;
}

int DC_ftell(FILE *fp)
{
    return DC_lseek((int)fp - 1, 0, 1);
}

unsigned DC_fwrite(void *buf, int size, int count, FILE *fp)
{
    return DC_write((int)fp - 1, buf, size * count);
}
