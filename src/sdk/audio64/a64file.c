/* Audio64 a64File: gdFs file handles for bank loading. */
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;
typedef unsigned long size_t;
#define NULL 0
#define TRUE 1
#define FALSE 0
#define A64_FILE_MAX 8
extern void *memset(void *d, int c, size_t n);

typedef struct Hn *GDFS;
typedef struct DirTbl *GDFS_DIRREC;
extern GDFS gdFsOpen(const char *name, GDFS_DIRREC d);
extern void gdFsClose(GDFS h);
extern Sint32 gdFsRead(GDFS h, Sint32 nsct, void *buf);
extern Sint32 gdFsReqRd32(GDFS h, Sint32 nsct, void *buf);
extern Bool gdFsGetFileSize(GDFS h, Sint32 *out);
extern Sint32 gdFsSeek(GDFS h, Sint32 sct, Sint32 how);
extern Sint32 gdFsGetStat(GDFS h);
extern GDFS gdFsGetWorkHn(void);

extern void amErrorSet(Sint32 code, const char *msg);
extern void acErrorSet(Sint32 code, const char *msg);
extern Bool acSystemIsSoundMemory(void *address);
extern void *a64ChainAddHandler(Sint32 id, void (*func)(void *), Uint32 prio, void *arg);

static struct {
    GDFS handles[A64_FILE_MAX];
    void *chain;
    Sint32 ready;
} a64g_file;

Sint32 a64FileGetStatus(Sint32 fd);
static Bool a64FileAllocHandle(Sint32 *fd);
static void a64FileFreeHandle(Sint32 *fd);
static Bool a64FileIsValidFd(Uint32 fd);
static void a64FileVblankHandler(void *arg);

Bool a64FileInit(void)
{
    memset(&a64g_file, 0, sizeof(a64g_file));
    a64g_file.chain = a64ChainAddHandler(0x900, a64FileVblankHandler, 127, (void *)(Uint32)0xc0c0cafe);
    return a64g_file.chain != NULL;
}

Bool a64FileOpen(char *fileName, Sint32 *fd)
{
    Sint32 index;

    if (fileName == NULL || fd == NULL) {
        acErrorSet(101, "a64FileOpen - fileName/fd is NULL");
        return FALSE;
    }
    if (!a64FileAllocHandle(&index)) {
        acErrorSet(206, "a64FileOpen - No more free file handles");
        return FALSE;
    }
    a64g_file.handles[index] = gdFsOpen(fileName, NULL);
    if (a64g_file.handles[index] == NULL) {
        a64FileFreeHandle(&index);
        acErrorSet(205, "a64FileOpen - file not found");
        return FALSE;
    }
    *fd = index;
    return TRUE;
}

Bool a64FileClose(Sint32 *fd)
{
    Sint32 status;

    if (a64FileIsValidFd(*fd) && a64g_file.handles[*fd] != NULL) {
        while ((status = a64FileGetStatus(*fd)) != 3) {
            if (status == 5) {
                break;
            }
        }
        gdFsClose(a64g_file.handles[*fd]);
        a64FileFreeHandle(fd);
        return TRUE;
    } else {
        acErrorSet(207, "a64FileClose - fd is invalid");
    }
    return FALSE;
}

Bool a64FileRead(Sint32 fd, void *buffer, Uint32 size)
{
    if (buffer == NULL) {
        acErrorSet(101, "a64FileRead - buffer is NULL");
        return FALSE;
    }
    if ((Uint32)buffer & 31) {
        acErrorSet(501, "a64FileRead - buffer is not 32 byte aligned");
        return FALSE;
    }
    if (acSystemIsSoundMemory(buffer)) {
        amErrorSet(517, "a64FileRead - buffer must be in SH4 memory");
        return FALSE;
    }
    if (size == 0) {
        acErrorSet(103, "a64FileRead - size is 0");
        return FALSE;
    }
    if (a64FileIsValidFd(fd) && a64g_file.handles[fd] != NULL) {
        if (gdFsRead(a64g_file.handles[fd], size >> 11, buffer) != 0) {
            acErrorSet(202, "a64FileRead - gdFsRead failed");
            return FALSE;
        }
        return TRUE;
    }
    acErrorSet(207, "a64FileRead - fd is invalid");
    return FALSE;
}

Bool a64FileReadAsync(Sint32 fd, void *buffer, Uint32 size)
{
    Uint32 sectors;

    if (buffer == NULL) {
        acErrorSet(101, "a64FileReadAsync - buffer is NULL");
        return FALSE;
    }
    if ((Uint32)buffer & 31) {
        acErrorSet(501, "a64FileReadAsync - buffer is not 32 byte aligned");
        return FALSE;
    }
    if (acSystemIsSoundMemory(buffer)) {
        amErrorSet(517, "a64FileReadAsync - buffer must be in SH4 memory");
        return FALSE;
    }
    if (size == 0) {
        acErrorSet(103, "a64FileReadAsync - size is 0");
        return FALSE;
    }
    if (a64FileIsValidFd(fd) && a64g_file.handles[fd] != NULL) {
        if (a64g_file.ready != 0) {
            sectors = size >> 11;
            if ((Uint32)gdFsReqRd32(a64g_file.handles[fd], sectors, buffer) != sectors) {
                acErrorSet(202, "a64FileReadAsync - gdFsReqRd32 failed");
                return FALSE;
            }
            a64g_file.ready = 0;
            return TRUE;
        }
        return FALSE;
    }
    acErrorSet(207, "a64FileReadAsync - fd is invalid");
    return FALSE;
}

Bool a64FileGetSize(char *fileName, Uint32 *size)
{
    Sint32 fileSize = 0;
    GDFS h;

    if (fileName == NULL || size == NULL) {
        acErrorSet(101, "a64FileGetSize - fileName/size is NULL");
        return FALSE;
    }
    h = gdFsOpen(fileName, NULL);
    if (h == NULL) {
        acErrorSet(205, "a64FileGetSize - gdFsOpen fail (file not found)");
        return FALSE;
    }
    if (!gdFsGetFileSize(h, &fileSize)) {
        acErrorSet(203, "a64FileGetSize - gdFsGetFileSize fail");
        gdFsClose(h);
        return FALSE;
    }
    gdFsClose(h);
    *size = fileSize;
    return TRUE;
}

Bool a64FileRewind(Sint32 fd)
{
    if (a64FileIsValidFd(fd) && a64g_file.handles[fd] != NULL) {
        if (gdFsSeek(a64g_file.handles[fd], 0, 0) != 0) {
            acErrorSet(201, "a64FileRewind - gdFsSeek fail");
            return FALSE;
        }
        return TRUE;
    } else {
        acErrorSet(207, "a64FileRewind - fd is invalid");
    }
    return FALSE;
}

Bool a64FileLoad(char *fileName, void *buffer, Uint32 size)
{
    Sint32 fd = 0;

    if (fileName == NULL || buffer == NULL) {
        acErrorSet(101, "a64FileLoad - fileName/buffer is NULL");
        return FALSE;
    }
    if (a64FileOpen(fileName, &fd) && a64FileRead(fd, buffer, size) && a64FileClose(&fd)) {
        return TRUE;
    }
    a64FileClose(&fd);
    return FALSE;
}

Sint32 a64FileGetStatus(Sint32 fd)
{
    if (a64FileIsValidFd(fd) && a64g_file.handles[fd] != NULL) {
        if (a64g_file.ready != 0) {
            a64g_file.ready = 0;
            if (gdFsGetWorkHn() == NULL) {
                switch (gdFsGetStat(a64g_file.handles[fd])) {
                case 0:
                case 1:
                    return 3;
                case 2:
                    return 2;
                case 5:
                    return 5;
                default:
                    return 5;
                }
            }
        }
        return 4;
    } else {
        acErrorSet(207, "a64FileGetStatus - fd is invalid");
    }
    return 5;
}

static Bool a64FileAllocHandle(Sint32 *fd)
{
    Uint32 i;

    for (i = 0; i < A64_FILE_MAX; i++) {
        if (a64g_file.handles[i] == NULL) {
            *fd = i;
            return TRUE;
        }
    }
    return FALSE;
}

static void a64FileFreeHandle(Sint32 *fd)
{
    if (a64FileIsValidFd(*fd)) {
        a64g_file.handles[*fd] = NULL;
        *fd = -1;
    }
}

static Bool a64FileIsValidFd(Uint32 fd)
{
    return fd < A64_FILE_MAX;
}

static void a64FileVblankHandler(void *arg)
{
    if (arg == (void *)(Uint32)0xc0c0cafe) {
        a64g_file.ready = 1;
    }
}
