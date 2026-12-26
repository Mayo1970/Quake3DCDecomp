/* Audio64 a64File: gdFs file handles for bank loading; helper names are unknown, so fn_ names are used. */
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
extern void fn_8c0ce704(Sint32 code, const char *msg);
extern Bool fn_8c0bb32a(void *address);
extern void *fn_8c0ce14c(Sint32 id, void (*func)(void *), Uint32 prio, void *arg);

static struct {
    GDFS handles[A64_FILE_MAX];
    void *chain;
    Sint32 ready;
} a64g_file;

Sint32 a64FileGetStatus(Sint32 fd);
static Bool fn_8c0e32bc(Sint32 *fd);
static void fn_8c0e32e2(Sint32 *fd);
static Bool fn_8c0e3304(Uint32 fd);
static void fn_8c0e330e(void *arg);

Bool fn_8c0e2df8(void)
{
    memset(&a64g_file, 0, sizeof(a64g_file));
    a64g_file.chain = fn_8c0ce14c(0x900, fn_8c0e330e, 127, (void *)(Uint32)0xc0c0cafe);
    return a64g_file.chain != NULL;
}

Bool a64FileOpen(char *fileName, Sint32 *fd)
{
    Sint32 index;

    if (fileName == NULL || fd == NULL) {
        fn_8c0ce704(101, "a64FileOpen - fileName/fd is NULL");
        return FALSE;
    }
    if (!fn_8c0e32bc(&index)) {
        fn_8c0ce704(206, "a64FileOpen - No more free file handles");
        return FALSE;
    }
    a64g_file.handles[index] = gdFsOpen(fileName, NULL);
    if (a64g_file.handles[index] == NULL) {
        fn_8c0e32e2(&index);
        fn_8c0ce704(205, "a64FileOpen - file not found");
        return FALSE;
    }
    *fd = index;
    return TRUE;
}

Bool a64FileClose(Sint32 *fd)
{
    Sint32 status;

    if (fn_8c0e3304(*fd) && a64g_file.handles[*fd] != NULL) {
        while ((status = a64FileGetStatus(*fd)) != 3) {
            if (status == 5) {
                break;
            }
        }
        gdFsClose(a64g_file.handles[*fd]);
        fn_8c0e32e2(fd);
        return TRUE;
    } else {
        fn_8c0ce704(207, "a64FileClose - fd is invalid");
    }
    return FALSE;
}

Bool a64FileRead(Sint32 fd, void *buffer, Uint32 size)
{
    if (buffer == NULL) {
        fn_8c0ce704(101, "a64FileRead - buffer is NULL");
        return FALSE;
    }
    if ((Uint32)buffer & 31) {
        fn_8c0ce704(501, "a64FileRead - buffer is not 32 byte aligned");
        return FALSE;
    }
    if (fn_8c0bb32a(buffer)) {
        amErrorSet(517, "a64FileRead - buffer must be in SH4 memory");
        return FALSE;
    }
    if (size == 0) {
        fn_8c0ce704(103, "a64FileRead - size is 0");
        return FALSE;
    }
    if (fn_8c0e3304(fd) && a64g_file.handles[fd] != NULL) {
        if (gdFsRead(a64g_file.handles[fd], size >> 11, buffer) != 0) {
            fn_8c0ce704(202, "a64FileRead - gdFsRead failed");
            return FALSE;
        }
        return TRUE;
    }
    fn_8c0ce704(207, "a64FileRead - fd is invalid");
    return FALSE;
}

Bool a64FileReadAsync(Sint32 fd, void *buffer, Uint32 size)
{
    Uint32 sectors;

    if (buffer == NULL) {
        fn_8c0ce704(101, "a64FileReadAsync - buffer is NULL");
        return FALSE;
    }
    if ((Uint32)buffer & 31) {
        fn_8c0ce704(501, "a64FileReadAsync - buffer is not 32 byte aligned");
        return FALSE;
    }
    if (fn_8c0bb32a(buffer)) {
        amErrorSet(517, "a64FileReadAsync - buffer must be in SH4 memory");
        return FALSE;
    }
    if (size == 0) {
        fn_8c0ce704(103, "a64FileReadAsync - size is 0");
        return FALSE;
    }
    if (fn_8c0e3304(fd) && a64g_file.handles[fd] != NULL) {
        if (a64g_file.ready != 0) {
            sectors = size >> 11;
            if ((Uint32)gdFsReqRd32(a64g_file.handles[fd], sectors, buffer) != sectors) {
                fn_8c0ce704(202, "a64FileReadAsync - gdFsReqRd32 failed");
                return FALSE;
            }
            a64g_file.ready = 0;
            return TRUE;
        }
        return FALSE;
    }
    fn_8c0ce704(207, "a64FileReadAsync - fd is invalid");
    return FALSE;
}

Bool a64FileGetSize(char *fileName, Uint32 *size)
{
    Sint32 fileSize = 0;
    GDFS h;

    if (fileName == NULL || size == NULL) {
        fn_8c0ce704(101, "a64FileGetSize - fileName/size is NULL");
        return FALSE;
    }
    h = gdFsOpen(fileName, NULL);
    if (h == NULL) {
        fn_8c0ce704(205, "a64FileGetSize - gdFsOpen fail (file not found)");
        return FALSE;
    }
    if (!gdFsGetFileSize(h, &fileSize)) {
        fn_8c0ce704(203, "a64FileGetSize - gdFsGetFileSize fail");
        gdFsClose(h);
        return FALSE;
    }
    gdFsClose(h);
    *size = fileSize;
    return TRUE;
}

Bool a64FileRewind(Sint32 fd)
{
    if (fn_8c0e3304(fd) && a64g_file.handles[fd] != NULL) {
        if (gdFsSeek(a64g_file.handles[fd], 0, 0) != 0) {
            fn_8c0ce704(201, "a64FileRewind - gdFsSeek fail");
            return FALSE;
        }
        return TRUE;
    } else {
        fn_8c0ce704(207, "a64FileRewind - fd is invalid");
    }
    return FALSE;
}

Bool a64FileLoad(char *fileName, void *buffer, Uint32 size)
{
    Sint32 fd = 0;

    if (fileName == NULL || buffer == NULL) {
        fn_8c0ce704(101, "a64FileLoad - fileName/buffer is NULL");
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
    if (fn_8c0e3304(fd) && a64g_file.handles[fd] != NULL) {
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
        fn_8c0ce704(207, "a64FileGetStatus - fd is invalid");
    }
    return 5;
}

static Bool fn_8c0e32bc(Sint32 *fd)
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

static void fn_8c0e32e2(Sint32 *fd)
{
    if (fn_8c0e3304(*fd)) {
        a64g_file.handles[*fd] = NULL;
        *fd = -1;
    }
}

static Bool fn_8c0e3304(Uint32 fd)
{
    return fd < A64_FILE_MAX;
}

static void fn_8c0e330e(void *arg)
{
    if (arg == (void *)(Uint32)0xc0c0cafe) {
        a64g_file.ready = 1;
    }
}
