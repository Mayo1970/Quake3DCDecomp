/* CRI gdCi 1.02: the GD-ROM drive as a device of the CRI file system. */
#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1
#define FILES 8
#define SECTOR 2048
#define TEXT_BYTES 129
#define DEVICE_BYTES 9
#define NAME_BYTES 33
#define IS_DIRECTORY 2
#define MAX_BYTE_RATE 0x1ccccc
#define GD_NOT_FOUND (-8)
#define GD_BUSY (-13)

typedef unsigned char Uint8;
typedef long Sint32;

enum { GD_IDLE, GD_COMPLETE, GD_READ, GD_FAILED = 5 };
enum { IDLE, COMPLETE, READING, FAILED };
enum {
    NOT_FOUND,
    ILLEGAL_HANDLE,
    ILLEGAL_1,
    TABLE_EMPTY,
    SEEK_ERROR,
    READ_ERROR,
    ILLEGAL_DIRECTORY,
    CHANGE_FAILED,
    ILLEGAL_NAME,
    GDFS_ERROR,
    ILLEGAL_2
};

typedef void (*ErrorFunc)(void *obj, char *text, void *handle);

typedef struct {
    Sint32 sector;
    Sint32 bytes;
    Uint8 flags;
    Uint8 unit;
    char name[34];
} Entry;

typedef struct {
    Sint32 count;
    Sint32 max;
    Sint32 sector;
    Sint32 bytes;
    Entry entries[1];
} Directory;

typedef struct {
    Sint32 head[4];
    Directory *current;
} GdWork;

typedef struct {
    GdWork *work;
} GdFile;

typedef struct {
    Sint32 sector;
    Sint32 bytes;
    Sint32 flags;
} GdInfo;

typedef struct {
    Sint32 used;
    GdFile *gd;
    Sint32 status;
} File;

typedef struct {
    char device[DEVICE_BYTES];
    char name[NAME_BYTES];
    Sint32 bytes;
} FileInfo;

typedef struct {
    const char *code;
    const char *text;
} Error;

typedef struct {
    void (*exec_server)(void);
    void (*entry_error_func)(ErrorFunc func, void *obj);
    Sint32 (*file_size)(const char *name);
    Sint32 (*free_size)(void);
    File *(*open)(const char *name, void *dir, Sint32 mode);
    void (*close)(File *file);
    Sint32 (*seek)(File *file, Sint32 sector, Sint32 origin);
    Sint32 (*tell)(File *file);
    Sint32 (*request_read)(File *file, Sint32 sectors, void *data);
    Sint32 (*request_write)(File *file, Sint32 sectors, void *data);
    void (*stop)(File *file);
    Sint32 (*status)(File *file);
    Sint32 (*sector_bytes)(File *file);
    void (*set_sector_bytes)(File *file, Sint32 bytes);
    Sint32 (*transferred)(File *file);
    Sint32 (*change_dir)(const char *name);
    Sint32 (*is_file)(const char *name);
    Sint32 (*file_count)(void);
    Sint32 (*load_dir)(FileInfo *info, Sint32 max);
    Sint32 (*max_byte_rate)(File *file);
    void *none[6];
} Device;

void *memset(void *dst, int value, unsigned long size);
void *memcpy(void *dst, const void *src, unsigned long size);
unsigned long strlen(const char *text);
char *strcpy(char *dst, const char *src);
char *strcat(char *dst, const char *src);
GdFile *gdFsOpen(const char *name, void *dir);
void gdFsClose(GdFile *gd);
Sint32 gdFsGetDirInfo(const char *name, GdInfo *info);
Sint32 gdFsSeek(GdFile *gd, Sint32 sector, Sint32 origin);
Sint32 gdFsTell(GdFile *gd);
Sint32 gdFsReqRd32(GdFile *gd, Sint32 sectors, void *data);
Sint32 gdFsStopRd(GdFile *gd);
Sint32 gdFsGetStat(GdFile *gd);
Sint32 gdFsGetNumRd(GdFile *gd);
Sint32 gdFsChangeDir(const char *name);

void gdCiExecServer(void);
void gdCiEntryErrFunc(ErrorFunc func, void *obj);
Sint32 gdCiGetFileSize(const char *name);
File *gdCiOpen(const char *name, void *dir, Sint32 mode);
void gdCiClose(File *file);
Sint32 gdCiSeek(File *file, Sint32 sector, Sint32 origin);
Sint32 gdCiTell(File *file);
Sint32 gdCiReqRd(File *file, Sint32 sectors, void *data);
void gdCiStopTr();
Sint32 gdCiGetStat(File *file);
Sint32 gdCiGetSctLen(File *file);
Sint32 gdCiGetNumTr(File *file);
Sint32 gdCiChangeDir(const char *name);
Sint32 gdCiIsExistFile(const char *name);
Sint32 gdCiGetNumFiles(void);
Sint32 gdCiLoadDirInfo(FileInfo *info, Sint32 max);
Sint32 gdCiGetMaxByteRate(File *file);
File *gdci_find_free(void);
void gdci_free(File *file);
void gdci_call_error_func(void *handle);
void gdci_error(const char *caller, const Error *error, Sint32 step);

const char *const gdci_build = "\ngdCi Ver.1.02 Build:Apr 12 2000 20:52:35\n";
ErrorFunc gdci_err_func = NULL;
void *gdci_err_obj = NULL;
GdWork *gdci_gdfs_work = NULL;
Device gdci_device = {
    gdCiExecServer,
    gdCiEntryErrFunc,
    gdCiGetFileSize,
    NULL,
    gdCiOpen,
    gdCiClose,
    gdCiSeek,
    gdCiTell,
    gdCiReqRd,
    NULL,
    gdCiStopTr,
    gdCiGetStat,
    gdCiGetSctLen,
    NULL,
    gdCiGetNumTr,
    gdCiChangeDir,
    gdCiIsExistFile,
    gdCiGetNumFiles,
    gdCiLoadDirInfo,
    gdCiGetMaxByteRate,
    {NULL, NULL, NULL, NULL, NULL, NULL},
};
Error gdci_errors[] = {
    {"E00000001:", "File not Found"},
    {"E00000002:", "Gdfs Illegal Handle"},
    {"E00000003:", "Illegal Parameter1"},
    {"E00000004:", "Gdci Table Empty"},
    {"E00000005:", "Gdfs Seek Error"},
    {"E00000006:", "Gdfs Read Request Error"},
    {"E00000007:", "Illegal Directory Name"},
    {"E00000008:", "Change Directory Failed"},
    {"E00000009:", "Illegal File Name"},
    {"E00000010:", "GDFS Error"},
    {"E00000011:", "Illegal Parameter2"},
};
File gdci_files[FILES];
char gdci_text[TEXT_BYTES];

void *gdCiGetInterface(void)
{
    return &gdci_device;
}

/* The work area has no function that returns it, so this takes it from a file that is open for a moment. */
GdWork *gdCiGetGdfsWork(void)
{
    GdFile *gd;

    gd = gdFsOpen(".", NULL);
    gdci_gdfs_work = gd->work;
    gdFsClose(gd);
    return gdci_gdfs_work;
}

void gdCiExecServer(void)
{
    File *file;
    Sint32 i;

    for (i = 0; i < FILES; i++) {
        file = &gdci_files[i];
        if (file->used != TRUE)
            continue;
    }
}

void gdCiEntryErrFunc(ErrorFunc func, void *obj)
{
    if (func != NULL)
        gdci_err_func = func;
    if (obj != NULL)
        gdci_err_obj = obj;
}

Sint32 gdCiGetFileSize(const char *name)
{
    GdInfo info;
    Sint32 result;

    if (name == NULL) {
        gdci_error("gdCiGetFileSize ", &gdci_errors[ILLEGAL_NAME], 1);
        gdci_call_error_func(NULL);
        return 0;
    }
    result = gdFsGetDirInfo(name, &info);
    if (result != 0) {
        if (result != GD_BUSY) {
            if (result == GD_NOT_FOUND)
                gdci_error("gdCiGetFileSize ", &gdci_errors[NOT_FOUND], 2);
            else
                gdci_error("gdCiGetFileSize ", &gdci_errors[GDFS_ERROR], 3);
            gdci_call_error_func(NULL);
        }
        return 0;
    }
    return info.bytes;
}

File *gdCiOpen(const char *name, void *dir, Sint32 mode)
{
    File *file;
    GdFile *gd;

    if (name == NULL) {
        gdci_error("gdCiOpen ", &gdci_errors[ILLEGAL_NAME], 1);
        gdci_call_error_func(NULL);
        return NULL;
    }
    if (mode != 0) {
        gdci_error("gdCiOpen ", &gdci_errors[ILLEGAL_1], 2);
        gdci_call_error_func(NULL);
        return NULL;
    }
    file = gdci_find_free();
    if (file == NULL) {
        gdci_error("gdCiOpen ", &gdci_errors[TABLE_EMPTY], 3);
        gdci_call_error_func(NULL);
        return NULL;
    }
    gd = gdFsOpen(name, dir);
    if (gd == NULL) {
        gdci_free(file);
        gdci_error("gdCiOpen ", &gdci_errors[NOT_FOUND], 4);
        gdci_call_error_func(NULL);
        return NULL;
    }
    file->used = TRUE;
    file->gd = gd;
    file->status = IDLE;
    return file;
}

void gdCiClose(File *file)
{
    /* Original bug: the call has no argument. It works because the file is still in the first register. */
    if (file->status != IDLE)
        gdCiStopTr();
    gdFsClose(file->gd);
    gdci_free(file);
}

Sint32 gdCiSeek(File *file, Sint32 sector, Sint32 origin)
{
    File *open = file;
    Sint32 result;

    result = gdFsSeek(open->gd, sector, origin);
    if (result != 0 && result != GD_BUSY) {
        gdci_error("gdCiSeek ", &gdci_errors[SEEK_ERROR], 1);
        gdci_call_error_func(open);
    }
    return gdCiTell(file);
}

Sint32 gdCiTell(File *file)
{
    return gdFsTell(file->gd);
}

Sint32 gdCiReqRd(File *file, Sint32 sectors, void *data)
{
    Sint32 result;

    result = gdFsReqRd32(file->gd, sectors, data);
    if (result < 0) {
        if (result != GD_BUSY) {
            gdci_error("gdCiReqRd ", &gdci_errors[READ_ERROR], 1);
            gdci_call_error_func(file);
        }
        return 0;
    }
    file->status = READING;
    return result;
}

void gdCiStopTr(File *file)
{
    File *open = file;

    gdFsStopRd(open->gd);
    open->status = IDLE;
}

Sint32 gdCiGetStat(File *file)
{
    Sint32 status;

    status = gdFsGetStat(file->gd);
    if (status == GD_READ) {
    } else if (status == GD_COMPLETE) {
        file->status = COMPLETE;
    } else if (status == GD_IDLE) {
    } else if (status == GD_FAILED) {
        file->status = FAILED;
    }
    return file->status;
}

Sint32 gdCiGetSctLen(File *file)
{
    (void)file;
    return SECTOR;
}

Sint32 gdCiGetNumTr(File *file)
{
    return gdFsGetNumRd(file->gd);
}

Sint32 gdCiChangeDir(const char *name)
{
    Sint32 result;

    if (name == NULL) {
        gdci_error("gdCiChangeDir ", &gdci_errors[ILLEGAL_DIRECTORY], 1);
        gdci_call_error_func(NULL);
        return -1;
    }
    result = gdFsChangeDir(name);
    if (result != 0) {
        gdci_error("gdCiChangeDir ", &gdci_errors[CHANGE_FAILED], 2);
        gdci_call_error_func(NULL);
        return -1;
    }
    return 0;
}

Sint32 gdCiGetNumFiles(void)
{
    GdWork *work;
    Directory *dir;
    Entry *entries;
    Sint32 i;
    Sint32 count;

    work = gdCiGetGdfsWork();
    dir = work->current;
    entries = dir->entries;
    count = 0;
    for (i = 0; i < dir->count; i++) {
        if ((entries[i].flags & IS_DIRECTORY) == 0)
            count++;
    }
    return count;
}

Sint32 gdCiIsExistFile(const char *name)
{
    GdInfo info;
    Sint32 result;

    if (name == NULL) {
        gdci_error("gdCiIsExistFile ", &gdci_errors[ILLEGAL_NAME], 1);
        gdci_call_error_func(NULL);
        return FALSE;
    }
    result = gdFsGetDirInfo(name, &info);
    if (result != 0) {
        if (result != GD_BUSY) {
            if (result == GD_NOT_FOUND)
                gdci_error("gdCiIsExistFile ", &gdci_errors[NOT_FOUND], 2);
            else
                gdci_error("gdCiIsExistFile ", &gdci_errors[GDFS_ERROR], 3);
            gdci_call_error_func(NULL);
        }
        return FALSE;
    }
    return TRUE;
}

Sint32 gdCiLoadDirInfo(FileInfo *info, Sint32 max)
{
    GdWork *work;
    Directory *dir;
    Entry *entries;
    Sint32 i;
    Sint32 count;

    if (info == NULL) {
        gdci_error("gdCiLoadDirInfo ", &gdci_errors[ILLEGAL_1], 1);
        gdci_call_error_func(NULL);
        return 0;
    }
    if (max == 0) {
        gdci_error("gdCiLoadDirInfo ", &gdci_errors[ILLEGAL_2], 2);
        gdci_call_error_func(NULL);
        return 0;
    }
    work = gdCiGetGdfsWork();
    dir = work->current;
    entries = dir->entries;
    count = 0;
    for (i = 0; i < dir->count; i++) {
        if ((entries[i].flags & IS_DIRECTORY) == 0) {
            memset(info[count].name, 0, NAME_BYTES);
            memcpy(info[count].name, entries[i].name, strlen(entries[i].name));
            info[count].bytes = entries[i].bytes;
            count++;
            if (count >= max)
                break;
        }
    }
    return count;
}

Sint32 gdCiGetMaxByteRate(File *file)
{
    (void)file;
    return MAX_BYTE_RATE;
}

File *gdci_find_free(void)
{
    File *file;
    Sint32 i;

    for (i = 0; i < FILES; i++) {
        file = &gdci_files[i];
        if (file->used != FALSE)
            continue;
        return file;
    }
    return NULL;
}

void gdci_free(File *file)
{
    file->used = FALSE;
    file->gd = NULL;
    file->status = IDLE;
}

void gdci_call_error_func(void *handle)
{
    if (gdci_err_func != NULL)
        (*gdci_err_func)(gdci_err_obj, gdci_text, handle);
}

/* The text is the caller, the number of the check that failed, and the reason. */
void gdci_error(const char *caller, const Error *error, Sint32 step)
{
    const char *digits[10] = {"0", "1", "2", "3", "4", "5", "6", "7", "8", "9"};

    memset(gdci_text, 0, sizeof(gdci_text));
    strcpy(gdci_text, caller);
    strcat(gdci_text, "#");
    strcat(gdci_text, digits[step]);
    strcat(gdci_text, ":");
    strcat(gdci_text, error->text);
}
