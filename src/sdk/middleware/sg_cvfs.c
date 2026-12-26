/* CRI cvFs 1.02: file calls that go to the device named before the colon in the path, or to the default one. */
#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1
#define FILES 32
#define DEVICES 32
#define DEVICE_BYTES 9
#define NAME_BYTES 36
#define SCAN_LIMIT 297
#define STATUS_FAILED 3

typedef long Sint32;
typedef Sint32 Bool;
typedef void (*ErrorFunc)(void *obj, char *text, void *handle);

typedef struct {
    char device[DEVICE_BYTES];
    char name[33];
    Sint32 bytes;
} FileInfo;

typedef struct {
    void (*exec_server)(void);
    void (*entry_error_func)(ErrorFunc func, void *obj);
    Sint32 (*file_size)(const char *name);
    Sint32 (*free_size)(void);
    void *(*open)(const char *name, void *dir, Sint32 mode);
    void (*close)(void *handle);
    Sint32 (*seek)(void *handle, Sint32 sector, Sint32 origin);
    Sint32 (*tell)(void *handle);
    Sint32 (*request_read)(void *handle, Sint32 sectors, void *data);
    Sint32 (*request_write)(void *handle, Sint32 sectors, void *data);
    void (*stop)(void *handle);
    Sint32 (*status)(void *handle);
    Sint32 (*sector_bytes)(void *handle);
    void (*set_sector_bytes)(void *handle, Sint32 bytes);
    Sint32 (*transferred)(void *handle);
    Sint32 (*change_dir)(const char *name);
    Sint32 (*is_file)(const char *name);
    Sint32 (*file_count)(void);
    Sint32 (*load_dir)(FileInfo *info, Sint32 max);
    Sint32 (*max_byte_rate)(void *handle);
    Sint32 (*make_dir)(const char *name);
    Sint32 (*remove_dir)(const char *name);
    Sint32 (*delete_file)(const char *name);
    Sint32 (*option1)(void *handle);
    Sint32 (*option2)(void *handle);
    Sint32 (*option3)(void *handle);
} Device;

typedef struct {
    Device *device;
    void *handle;
} File;

typedef struct {
    Device *device;
    char name[DEVICE_BYTES];
} DeviceEntry;

void *memset(void *dst, int value, unsigned long size);
void *memcpy(void *dst, const void *src, unsigned long size);
unsigned long strlen(const char *text);
int strncmp(const char *a, const char *b, unsigned long size);

Device *cvfs_enter_device(char *name, Device *(*get_interface)(void));
Device *cvfs_find_device(const char *name);
void cvfs_to_upper(char *text);
Bool cvfs_has_device(const char *name, Sint32 len);
File *cvfs_find_free(void);
void cvfs_free(File *file);
void cvfs_split_path(char *device, char *name, const char *path);
void cvfs_copy_default(char *device);
Sint32 cvfs_count_all(void);
Sint32 cvfs_count_device(const char *name);
Sint32 cvfs_load_all(FileInfo *info, Sint32 max);
Sint32 cvfs_load_device(const char *name, FileInfo *info, Sint32 max);
void cvfs_set_device(FileInfo *info, Sint32 first, Sint32 count, const char *name);

const char *cvfs_build = "\ncvFs Ver.1.02 Build:Apr 12 2000 20:52:34\n";
ErrorFunc cvfs_err_func = NULL;
void *cvfs_err_obj = NULL;
Sint32 cvfs_init_cnt = 0;
File cvfs_files[FILES];
DeviceEntry cvfs_devices[DEVICES];
char cvfs_default[DEVICE_BYTES];

void cvFsCallUsrErrFn(void *obj, char *text, void *handle)
{
    (void)obj;
    if (cvfs_err_func != NULL)
        (*cvfs_err_func)(cvfs_err_obj, text, handle);
}

void cvFsError(char *text)
{
    cvFsCallUsrErrFn(&cvfs_err_obj, text, NULL);
    return;
}

void cvFsInit(void)
{
    Sint32 i;

    if (cvfs_init_cnt == 0) {
        for (i = 0; i < FILES; i++) {
            cvfs_files[i].device = NULL;
            cvfs_files[i].handle = NULL;
        }
        for (i = 0; i < DEVICES; i++)
            cvfs_devices[i].name[0] = '\0';
        memset(cvfs_default, 0, sizeof(cvfs_default));
        cvfs_default[0] = '\0';
    }
    cvfs_init_cnt++;
}

void cvFsFinish(void)
{
    Sint32 i;

    cvfs_init_cnt--;
    if (cvfs_init_cnt == 0) {
        for (i = 0; i < FILES; i++) {
            if (cvfs_files[i].device != NULL)
                (*cvfs_files[i].device->close)(cvfs_files[i].handle);
            cvfs_files[i].device = NULL;
            cvfs_files[i].handle = NULL;
        }
        for (i = 0; i < DEVICES; i++)
            cvfs_devices[i].name[0] = '\0';
        memset(cvfs_default, 0, sizeof(cvfs_default));
        cvfs_default[0] = '\0';
    }
}

void cvFsAddDev(char *name, Device *(*get_interface)(void), void *unused)
{
    Device *device;

    (void)unused;
    if (name == NULL) {
        cvFsError("cvFsAddDev #1:illegal device name");
        return;
    }
    if (get_interface == NULL) {
        cvFsError("cvFsAddDev #2:illegal I/F func name");
        return;
    }
    device = cvfs_enter_device(name, get_interface);
    if (device->entry_error_func != NULL)
        (*device->entry_error_func)(cvFsCallUsrErrFn, NULL);
}

/* A full table is not an error here; the later calls then do not find the device. */
Device *cvfs_enter_device(char *name, Device *(*get_interface)(void))
{
    Device *device;
    Sint32 i;

    cvfs_to_upper(name);
    device = (*get_interface)();
    if (cvfs_find_device(name) == NULL) {
        for (i = 0; i < DEVICES; i++) {
            if (cvfs_devices[i].name[0] == '\0')
                break;
        }
        if (i != DEVICES) {
            cvfs_devices[i].device = device;
            memcpy(cvfs_devices[i].name, name, strlen(name) + 1);
        }
    }
    return device;
}

Device *cvfs_find_device(const char *name)
{
    Sint32 len;
    Sint32 i;

    len = strlen(name);
    for (i = 0; i < DEVICES; i++) {
        if (strncmp(name, cvfs_devices[i].name, len) == 0)
            return cvfs_devices[i].device;
    }
    return NULL;
}

void cvfs_to_upper(char *text)
{
    Sint32 len;
    Sint32 i;

    len = strlen(text);
    for (i = 0; i < len + 1; i++) {
        if (text[i] >= 'a' && text[i] <= 'z')
            text[i] -= 'a' - 'A';
    }
}

void cvFsDelDev(const char *name)
{
    Sint32 len;
    Sint32 i;

    if (name == NULL) {
        cvFsError("cvFsDelDev #1:illegal device name");
        return;
    }
    len = strlen(name);
    for (i = 0; i < DEVICES; i++) {
        if (strncmp(name, cvfs_devices[i].name, len) == 0) {
            cvfs_devices[i].name[0] = '\0';
            break;
        }
    }
}

void cvFsSetDefDev(char *name)
{
    Sint32 len;

    if (name == NULL) {
        cvFsError("cvFsSetDefDev #1:illegal device name");
        return;
    }
    len = strlen(name);
    if (len <= 0) {
        cvfs_default[0] = '\0';
        return;
    }
    cvfs_to_upper(name);
    if (cvfs_has_device(name, len) == TRUE)
        memcpy(cvfs_default, name, len + 1);
    else
        cvFsError("cvFsSetDefDev #2:unknown device name");
}

Bool cvfs_has_device(const char *name, Sint32 len)
{
    Sint32 i;

    for (i = 0; i < DEVICES; i++) {
        if (strncmp(name, cvfs_devices[i].name, len) == 0)
            return TRUE;
    }
    return FALSE;
}

char *cvFsGetDefDev(void)
{
    return cvfs_default;
}

File *cvFsOpen(const char *path, void *dir, Sint32 mode)
{
    char name[NAME_BYTES];
    char device[NAME_BYTES];
    File *file;

    if (path == NULL) {
        cvFsError("cvFsOpen #1:illegal file name");
        return NULL;
    }
    cvfs_split_path(device, name, path);
    if (name[0] == '\0') {
        cvFsError("cvFsOpen #1:illegal file name");
        return NULL;
    }
    if (device[0] == '\0') {
        cvfs_copy_default(device);
        if (device[0] == '\0') {
            cvFsError("cvFsOpen #2:illegal device name");
            return NULL;
        }
    }
    file = cvfs_find_free();
    if (file == NULL) {
        cvFsError("cvFsOpen #3:failed handle alloced");
        return NULL;
    }
    file->device = cvfs_find_device(device);
    if (file->device == NULL) {
        cvfs_free(file);
        cvFsError("cvFsOpen #4:device not found");
        return NULL;
    }
    if (file->device->open != NULL) {
        file->handle = (*file->device->open)(name, dir, mode);
    } else {
        cvFsError("cvFsOpen #5:vtbl error");
        return NULL;
    }
    if (file->handle == NULL) {
        cvfs_free(file);
        cvFsError("cvFsOpen #6:open failed");
        return NULL;
    }
    return file;
}

File *cvfs_find_free(void)
{
    Sint32 i;

    for (i = 0; i < FILES; i++) {
        if (cvfs_files[i].handle == NULL)
            break;
    }
    if (i == FILES)
        return NULL;
    return &cvfs_files[i];
}

void cvfs_free(File *file)
{
    file->handle = NULL;
    file->device = NULL;
}

/* Original bug: the scan can write 297 characters, but the callers have room for 36. */
void cvfs_split_path(char *device, char *name, const char *path)
{
    Sint32 i;
    Sint32 j;

    for (i = 0; i < SCAN_LIMIT; i++) {
        if (path[i] == ':' || path[i] == '\0')
            break;
        device[i] = path[i];
    }
    if (path[i] == '\0') {
        device[i] = '\0';
        memcpy(name, device, strlen(device) + 1);
        device[0] = '\0';
        return;
    }
    device[i] = '\0';
    i++;
    for (j = i; j < SCAN_LIMIT; j++) {
        if (path[j] == ':' || path[j] == '\0')
            break;
        name[j - i] = path[j];
    }
    name[j - i] = '\0';
    cvfs_to_upper(device);
}

void cvfs_copy_default(char *device)
{
    Sint32 len;

    len = strlen(cvfs_default);
    if (cvfs_default[0] == '\0') {
        device[0] = '\0';
        return;
    } else {
        memcpy(device, cvfs_default, len + 1);
    }
}

void cvFsClose(File *file)
{
    if (file == NULL) {
        cvFsError("cvFsClose #1:handle error");
        return;
    }
    if (file->device->close != NULL) {
        (*file->device->close)(file->handle);
        cvfs_free(file);
    } else {
        cvFsError("cvFsClose #2:vtbl error");
    }
}

Sint32 cvFsTell(File *file)
{
    Sint32 pos;

    if (file == NULL) {
        cvFsError("cvFsTell #1:handle error");
        return 0;
    }
    if (file->device->tell != NULL) {
        pos = (*file->device->tell)(file->handle);
    } else {
        pos = 0;
        cvFsError("cvFsTell #2:vtbl error");
    }
    return pos;
}

Sint32 cvFsSeek(File *file, Sint32 sector, Sint32 origin)
{
    Sint32 pos;

    if (file == NULL) {
        cvFsError("cvFsSeek #1:handle error");
        return 0;
    }
    if (file->device->seek != NULL) {
        pos = (*file->device->seek)(file->handle, sector, origin);
    } else {
        pos = 0;
        cvFsError("cvFsSeek #2:vtbl error");
    }
    return pos;
}

Sint32 cvFsReqRd(File *file, Sint32 sectors, void *data)
{
    Sint32 count;

    if (file == NULL) {
        cvFsError("cvFsReqRd #1:handle error");
        return 0;
    }
    if (file->device->request_read != NULL) {
        count = (*file->device->request_read)(file->handle, sectors, data);
    } else {
        count = 0;
        cvFsError("cvFsReqRd #2:vtbl error");
    }
    return count;
}

/* Original bug: the result has no value when the device cannot write. */
Sint32 cvFsReqWr(File *file, Sint32 sectors, void *data)
{
    Sint32 count;

    if (file == NULL) {
        cvFsError("cvFsReqWr #1:handle error");
        return 0;
    }
    if (file->device->request_write != NULL)
        count = (*file->device->request_write)(file->handle, sectors, data);
    else
        cvFsError("cvFsReqWr #2:vtbl error");
    return count;
}

void cvFsStopTr(File *file)
{
    if (file == NULL) {
        cvFsError("cvFsStopTr #1:handle error");
        return;
    }
    if (file->device->stop != NULL)
        (*file->device->stop)(file->handle);
    else
        cvFsError("cvFsStopTr #2:vtbl error");
}

void cvFsExecServer(void)
{
    Device *device;
    Sint32 i;

    for (i = 0; i < DEVICES; i++) {
        device = cvfs_devices[i].device;
        if (device != NULL && device->exec_server != NULL)
            (*device->exec_server)();
    }
}

Sint32 cvFsGetStat(File *file)
{
    Sint32 status = STATUS_FAILED;

    if (file == NULL) {
        cvFsError("cvFsGetStat #1:handle error");
        return STATUS_FAILED;
    }
    if (file->device->status != NULL)
        status = (*file->device->status)(file->handle);
    else
        cvFsError("cvFsGetStat #2:vtbl error");
    return status;
}

/* Splits `path` and finds its device. On a failure it reports the step and leaves the calling function. */
#define RESOLVE(caller, kind, failure) \
    cvfs_split_path(device_name, name, path); \
    if (name[0] == '\0') { \
        cvFsError(caller " #1:illegal " kind " name"); \
        return failure; \
    } \
    if (device_name[0] == '\0') { \
        cvfs_copy_default(device_name); \
        if (device_name[0] == '\0') { \
            cvFsError(caller " #2:illegal device name"); \
            return failure; \
        } \
    } \
    device = cvfs_find_device(device_name); \
    if (device == NULL) { \
        cvFsError(caller " #3:device not found"); \
        return failure; \
    }

Sint32 cvFsGetFileSize(const char *path)
{
    char device_name[NAME_BYTES];
    char name[NAME_BYTES];
    Device *device;
    Sint32 bytes;

    if (path == NULL) {
        cvFsError("cvFsGetFileSize #1:illegal file name");
        return 0;
    }
    RESOLVE("cvFsGetFileSize", "file", 0)
    if (device->file_size != NULL) {
        bytes = (*device->file_size)(name);
    } else {
        cvFsError("cvFsGetFileSize #4:vtbl error");
        return 0;
    }
    return bytes;
}

/* Original bug: the result has no value when no device has this name. */
Sint32 cvFsGetFreeSize(const char *device_name)
{
    char name[NAME_BYTES];
    Device *device;
    Sint32 len;
    Sint32 bytes;
    Sint32 i;

    if (device_name == NULL || device_name[0] == '\0') {
        cvfs_copy_default(name);
        if (name[0] == '\0') {
            cvFsError("cvFsGetFreeSize #5:device not found");
            return 0;
        }
    } else {
        memcpy(name, device_name, strlen(device_name) + 1);
    }
    len = strlen(name);
    if (len <= 0) {
        cvFsError("cvFsGetFreeSize #5:device not found");
        return 0;
    }
    for (i = 0; i < DEVICES; i++) {
        if (strncmp(name, cvfs_devices[i].name, len) == 0) {
            device = cvfs_devices[i].device;
            if (device != NULL) {
                if (device->free_size != NULL)
                    bytes = (*device->free_size)();
            } else {
                cvFsError("cvFsGetFreeSize #6:vtbl error");
                return 0;
            }
        }
    }
    return bytes;
}

Sint32 cvFsGetSctLen(File *file)
{
    Sint32 bytes = 0;

    if (file == NULL) {
        cvFsError("cvFsGetSctLen #1:handle error");
        return 0;
    }
    if (file->device->sector_bytes != NULL)
        bytes = (*file->device->sector_bytes)(file->handle);
    else
        cvFsError("cvFsGetSctLen #2:vtbl error");
    return bytes;
}

void cvFsSetSctLen(File *file, Sint32 bytes)
{
    if (file == NULL) {
        cvFsError("cvFsSetSctLen #3:handle error");
        return;
    }
    if (file->device->set_sector_bytes != NULL)
        (*file->device->set_sector_bytes)(file->handle, bytes);
    else
        cvFsError("cvFsSetSctLen #4:vtbl error");
}

Sint32 cvFsGetNumTr(File *file)
{
    Sint32 count = 0;

    if (file == NULL) {
        cvFsError("cvFsGetNumTr #1:handle error");
        return 0;
    }
    if (file->device->transferred != NULL)
        count = (*file->device->transferred)(file->handle);
    else
        cvFsError("cvFsGetNumTr #2:vtbl error");
    return count;
}

Sint32 cvFsChangeDir(const char *path)
{
    char device_name[NAME_BYTES];
    char name[NAME_BYTES];
    Device *device;
    Sint32 result;

    if (path == NULL) {
        cvFsError("cvFsChangeDir #1:illegal directory name");
        return -1;
    }
    RESOLVE("cvFsChangeDir", "directory", -1)
    if (device->change_dir != NULL) {
        result = (*device->change_dir)(name);
    } else {
        cvFsError("cvFsChangeDir #4:vtbl error");
        return -1;
    }
    return result;
}

Bool cvFsIsExistFile(const char *path)
{
    char device_name[NAME_BYTES];
    char name[NAME_BYTES];
    Device *device;
    Bool exists;

    RESOLVE("cvFsIsExistFile", "file", FALSE)
    if (device->is_file != NULL) {
        exists = (*device->is_file)(name);
    } else {
        cvFsError("cvFsIsExistFile #4:vtbl error");
        return FALSE;
    }
    return exists;
}

Sint32 cvFsGetNumFiles(const char *name)
{
    Sint32 count;

    if (name == NULL)
        count = cvfs_count_all();
    else
        count = cvfs_count_device(name);
    if (count == 0)
        cvFsError("cvFsGetNumFiles #1:file info error");
    return count;
}

Sint32 cvfs_count_all(void)
{
    Device *device;
    Sint32 count;
    Sint32 i;

    count = 0;
    for (i = 0; i < DEVICES; i++) {
        device = cvfs_devices[i].device;
        if (device != NULL && device->file_count != NULL)
            count += (*device->file_count)();
    }
    return count;
}

Sint32 cvfs_count_device(const char *name)
{
    Device *device;
    Sint32 len;
    Sint32 count;
    Sint32 i;

    count = 0;
    len = strlen(name);
    for (i = 0; i < DEVICES; i++) {
        if (strncmp(name, cvfs_devices[i].name, len) == 0) {
            device = cvfs_devices[i].device;
            if (device != NULL && device->file_count != NULL) {
                count = (*device->file_count)();
                break;
            }
        }
    }
    return count;
}

Sint32 cvFsLoadDirInfo(const char *name, FileInfo *info, Sint32 max)
{
    Sint32 count;

    if (info == NULL) {
        cvFsError("cvFsLoadDirInfo #1:file info error");
        return 0;
    }
    if (max < 0) {
        cvFsError("cvFsLoadDirInfo #2:number error");
        return 0;
    }
    if (max == 0)
        return 0;
    if (name == NULL)
        count = cvfs_load_all(info, max);
    else
        count = cvfs_load_device(name, info, max);
    if (count == 0)
        cvFsError("cvFsLoadDirInfo #3:device not found");
    return count;
}

/* Original bug: each device writes at the start of the list, and `max` entries get its name, not `loaded`. */
Sint32 cvfs_load_all(FileInfo *info, Sint32 max)
{
    Device *device;
    Sint32 count;
    Sint32 loaded;
    Sint32 i;

    count = 0;
    for (i = 0; i < DEVICES; i++) {
        device = cvfs_devices[i].device;
        if (device != NULL && device->load_dir != NULL) {
            loaded = (*device->load_dir)(info, max);
            cvfs_set_device(info, count, max, cvfs_devices[i].name);
            count += loaded;
            max -= loaded;
        }
        if (max <= 0)
            break;
    }
    return count;
}

Sint32 cvfs_load_device(const char *name, FileInfo *info, Sint32 max)
{
    Device *device;
    Sint32 len;
    Sint32 count;
    Sint32 i;

    count = 0;
    len = strlen(name);
    for (i = 0; i < DEVICES; i++) {
        if (strncmp(name, cvfs_devices[i].name, len) == 0) {
            device = cvfs_devices[i].device;
            if (device != NULL && device->load_dir != NULL) {
                count = (*device->load_dir)(info, max);
                cvfs_set_device(info, 0, count, cvfs_devices[i].name);
                break;
            }
        }
    }
    return count;
}

void cvfs_set_device(FileInfo *info, Sint32 first, Sint32 count, const char *name)
{
    Sint32 len;
    Sint32 i;

    len = strlen(name);
    for (i = 0; i < count; i++)
        memcpy(info[first + i].device, name, len + 1);
}

Sint32 cvFsGetMaxByteRate(File *file)
{
    Sint32 rate;

    if (file == NULL) {
        cvFsError("cvFsGetMaxByteRate #1:handle error");
        return 0;
    }
    if (file->device->max_byte_rate != NULL) {
        rate = (*file->device->max_byte_rate)(file->handle);
    } else {
        cvFsError("cvFsGetMaxByteRate #2:vtbl error");
        rate = 0;
    }
    return rate;
}

Sint32 cvFsMakeDir(const char *path)
{
    char device_name[NAME_BYTES];
    char name[NAME_BYTES];
    Device *device;
    Sint32 result;

    if (path == NULL) {
        cvFsError("cvFsMakeDir #1:illegal directory name");
        return -1;
    }
    RESOLVE("cvFsMakeDir", "directory", -1)
    if (device->make_dir != NULL) {
        result = (*device->make_dir)(name);
    } else {
        cvFsError("cvFsMakeDir #4:vtbl error");
        return -1;
    }
    return result;
}

Sint32 cvFsRemoveDir(const char *path)
{
    char device_name[NAME_BYTES];
    char name[NAME_BYTES];
    Device *device;
    Sint32 result;

    if (path == NULL) {
        cvFsError("cvFsRemoveDir #1:illegal directory name");
        return -1;
    }
    RESOLVE("cvFsRemoveDir", "directory", -1)
    if (device->remove_dir != NULL) {
        result = (*device->remove_dir)(name);
    } else {
        cvFsError("cvFsRemoveDir #4:vtbl error");
        return -1;
    }
    return result;
}

Sint32 cvFsDeleteFile(const char *path)
{
    char device_name[NAME_BYTES];
    char name[NAME_BYTES];
    Device *device;
    Sint32 result;

    if (path == NULL) {
        cvFsError("cvFsDeleteFile #1:illegal file name");
        return -1;
    }
    RESOLVE("cvFsDeleteFile", "file", -1)
    if (device->delete_file != NULL) {
        result = (*device->delete_file)(name);
    } else {
        cvFsError("cvFsDeleteFile #4:vtbl error");
        return -1;
    }
    return result;
}

/* Original bug: for a file with an unknown device, this returns an address after the table. */
char *cvFsGetDevName(File *file)
{
    Sint32 i;

    if (file == NULL) {
        cvFsError("cvFsGetDevName #1:vtbl error");
        return NULL;
    }
    for (i = 0; i < DEVICES; i++) {
        if (cvfs_devices[i].device == file->device)
            break;
    }
    return cvfs_devices[i].name;
}

void cvFsEntryErrFunc(ErrorFunc func, void *obj)
{
    if (func == NULL) {
        cvfs_err_func = NULL;
        cvfs_err_obj = NULL;
        return;
    }
    cvfs_err_func = func;
    cvfs_err_obj = obj;
}

Sint32 cvFsOptFn1(File *file)
{
    Sint32 result = 0;

    if (file == NULL) {
        cvFsError("cvFsOptFn1 #1:handle error");
        return 0;
    }
    if (file->device->option1 != NULL)
        result = (*file->device->option1)(file->handle);
    else
        cvFsError("cvFsOptFn1 #2:vtbl error");
    return result;
}

Sint32 cvFsOptFn2(File *file)
{
    Sint32 result = 0;

    if (file == NULL) {
        cvFsError("cvFsOptFn2 #1:handle error");
        return 0;
    }
    if (file->device->option2 != NULL)
        result = (*file->device->option2)(file->handle);
    else
        cvFsError("cvFsOptFn2 #2:vtbl error");
    return result;
}

Sint32 cvFsOptFn3(File *file)
{
    Sint32 result = 0;

    if (file == NULL) {
        cvFsError("cvFsOptFn3 #1:handle error");
        return 0;
    }
    if (file->device->option3 != NULL)
        result = (*file->device->option3)(file->handle);
    else
        cvFsError("cvFsOptFn3 #2:vtbl error");
    return result;
}
