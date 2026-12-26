/* CRI ADXF 5.77: opens files of the disc or of an AFS archive and reads them through ADXSTM streams. */
#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1
#define FILE_OBJS 16
#define PARTITIONS 256
#define MAX_AFS_FILES 0x10000
#define NAME_SIZE 40
#define RECORDS 256
#define COMMANDS 16
#define NO_ARG (-1)
#define NO_PARTITION (-1)
#define SECTOR 2048
#define SECTOR_WORDS (SECTOR / 4)
#define DMA_ALIGN 32
#define SECTORS_PER_REQUEST 512
#define TRIES 3
#define SERVER_CALLS 10000
#define WAIT_LOOPS 50000
#define SECTORS(bytes) (((bytes) + SECTOR - 1) / SECTOR)

/* An AFS header: the magic, the file count, then an offset and a size for each file. */
#define AFS_COUNT 1
#define AFS_FIRST_OFFSET 2
#define AFS_FIRST_SIZE 3
#define AFS_ENTRY 2

/* The size of a table: 60 bytes before it, then one more than the files, as words. */
#define TABLE_OFFSET (5 * sizeof(Sint32) + NAME_SIZE)
#define LOADED_SIZE(files) \
    ((TABLE_OFFSET + ((files) + 1) * sizeof(Uint16) + sizeof(Uint16)) / sizeof(Sint32) * sizeof(Sint32))
#define ADDED_SIZE(files) (TABLE_OFFSET + (files) * sizeof(AddedFile))
#define ALIGNED_SECTOR ((Sint32 *)(((Uint32)sector_buf + DMA_ALIGN) & ~(DMA_ALIGN - 1)))

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;

enum { ADXF_OK, ADXF_FAILED = -1, ADXF_NO_JOINT = -2, ADXF_BAD_ARG = -3, ADXF_BAD_AFS = -4 };
enum { STOPPED = 1, READING, READ_DONE, READ_FAILED };
enum { SEEK_FROM_START, SEEK_FROM_POS, SEEK_FROM_END };
enum { CALL_START, CALL_END };
enum { OPEN = 1, OPEN_AFS, CLOSE, READ_NW, STOP, SEEK };
enum { LOADED, ADDED };

typedef struct Joint {
    struct JointFuncs *funcs;
} Joint;

typedef struct JointFuncs {
    void *base[3];
    void (*destroy)(Joint *sj);
} JointFuncs;

typedef struct {
    Sint8 used;
    Sint8 status;
    Sint8 is_callers_joint;
    void *stream;
    Joint *joint;
    Sint32 sectors;
    Sint32 bytes;
    Sint32 pos;
    Sint32 read_start;
    Sint32 read_sectors;
    Sint32 read_done;
    void *buf;
    Sint32 buf_size;
    Sint32 request_sectors;
    Sint32 first_sector;
    char name[NAME_SIZE];
    void *dir;
} FileObj;

/* A loaded table lists every file of one archive. Added tables come before it and replace files. */
typedef struct Partition {
    struct Partition *next;
    Sint32 size;
    Sint32 files;
    Uint16 entries;
    Sint8 type;
    Sint8 unused;
    char name[NAME_SIZE];
    void *dir;
    Sint32 table;
} Partition;

typedef struct {
    Uint16 id;
    Uint16 sectors;
    Sint32 offset;
} AddedFile;

typedef struct {
    Uint8 id;
    Uint8 phase;
    Uint16 calls;
    Sint32 args[3];
} CommandRecord;

extern FileObj adxf_obj[FILE_OBJS];
extern Partition *adxf_ptinfo[PARTITIONS];
extern Sint32 adxf_ocbi_fg;
extern CommandRecord adxf_cmd_hstry[RECORDS];
extern Uint16 adxf_cmd_ncall[COMMANDS];
extern Sint32 adxf_hstry_no;
extern Sint32 adxf_flno;
extern FileObj *adxf_ldptnw_hn;
extern Sint32 adxf_ldptnw_ptid;

void *memset(void *dst, int value, unsigned long size);
int memcmp(const void *a, const void *b, unsigned long size);
char *strncpy(char *dst, const char *src, unsigned long size);
void gdFsExecServer(void);
void ADXERR_CallErrFunc1(const char *text);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
Joint *SJRBF_Create(void *buf, Sint32 size, Sint32 extra);
void *ADXSTM_OpenFnameEx(const char *name, void *dir, Joint *sj);
void *ADXSTM_OpenFileRangeEx(const char *name, void *dir, Sint32 first, Sint32 sectors, Joint *sj);
void ADXSTM_Close(void *stream);
Sint32 ADXSTM_GetStat(void *stream);
void ADXSTM_Start(void *stream);
void ADXSTM_Stop(void *stream);
void ADXSTM_ExecServer(void);
void ADXSTM_GetCurOfst(void *stream, Sint32 *sectors);
void ADXSTM_SetReqRdSize(void *stream, Sint32 sectors);
Sint32 ADXSTM_GetFileLen(void *stream);
Sint32 ADXSTM_GetFsizeSct(const char *name, Sint32 *sectors);
Sint32 ADXSTM_GetFsizeByte(const char *name, Sint32 *bytes);
void ADXF_Ocbi(void *addr, Sint32 size);

FileObj *ADXF_Open(char *name, void *dir);
void ADXF_Close(FileObj *file);
Sint32 ADXF_ReadNw32(FileObj *file, Sint32 sectors, void *buf);
Sint32 ADXF_Stop(FileObj *file);
void ADXF_ExecServer(void);
Sint32 ADXF_GetNumReadSct(FileObj *file);
Sint32 ADXF_GetStat(FileObj *file);
Sint32 ADXF_GetFnameRangeEx(Sint32 id, Sint32 number, char *name, void **dir, Sint32 *first, Sint32 *sectors);

static Sint32 sector_buf[SECTOR + DMA_ALIGN];
static Sint32 *aligned_buf;
static Sint32 *sector;

void adxf_SetCmdHstry(Sint32 id, Sint32 phase, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    CommandRecord *record;

    adxf_hstry_no %= RECORDS;
    record = &adxf_cmd_hstry[adxf_hstry_no];
    if (phase == CALL_START) {
        adxf_cmd_ncall[id]++;
    }
    record->id = id;
    record->phase = phase;
    record->calls = adxf_cmd_ncall[id];
    record->args[0] = arg1;
    record->args[1] = arg2;
    record->args[2] = arg3;
    adxf_hstry_no++;
}

void adxf_wait_1ms(void)
{
    Sint32 i;

    for (i = 0; i < WAIT_LOOPS; i++) {
    }
}

Sint32 adxf_ChkPrmPt(Sint32 id, void *info)
{
    if (id < 0 || id >= PARTITIONS) {
        ADXERR_CallErrFunc1("E9040801:'ptid' is range outside.(adxf_ChkPrmPt)");
        return ADXF_BAD_ARG;
    }
    if (info == NULL) {
        ADXERR_CallErrFunc1("E9040802:'ptinfo' is NULL.(adxf_ChkPrmPt)");
        return ADXF_BAD_ARG;
    }
    return ADXF_OK;
}

/* Runs the servers itself until the read ends. */
Sint32 adxf_LoadData(FileObj *file, Sint32 sectors, void *buf)
{
    Sint32 i;
    Sint32 result;

    for (i = 0; i < SERVER_CALLS; i++) {
        result = ADXF_ReadNw32(file, sectors, buf);
        if (result > 0) {
            break;
        }
        gdFsExecServer();
        ADXSTM_ExecServer();
        ADXF_ExecServer();
        adxf_wait_1ms();
    }
    if (i == SERVER_CALLS) {
        return 0;
    }
    for (i = 0; i < SERVER_CALLS; i++) {
        gdFsExecServer();
        ADXSTM_ExecServer();
        ADXF_ExecServer();
        if (ADXF_GetStat(file) == READ_DONE) {
            break;
        }
        adxf_wait_1ms();
    }
    return ADXF_GetNumReadSct(file);
}

Sint32 ADXF_LoadPartition(Sint32 id, char *name, void *info, Sint32 max_files)
{
    Partition *part;
    FileObj *file;
    Sint32 result;
    Uint16 *first;
    Uint16 *sizes;
    Sint32 count;
    Sint32 i;
    Sint32 words;
    Sint32 tries;

    result = adxf_ChkPrmPt(id, info);
    if (result < 0) {
        return result;
    }
    if ((file = ADXF_Open(name, NULL)) == NULL) {
        ADXERR_CallErrFunc1("E9040804:can't open file.(ADXF_LoadPartition)");
        return ADXF_FAILED;
    }
    result = ADXF_FAILED;
    memset(info, 0, sizeof(Partition));
    part = info;
    adxf_ptinfo[id] = part;
    part->next = NULL;
    strncpy(part->name, name, NAME_SIZE);
    part->type = LOADED;
    first = (Uint16 *)&part->table;
    sizes = first + 1;
    aligned_buf = ALIGNED_SECTOR;
    sector = aligned_buf;
    count = 0;
    part->files = 0;
    tries = 0;
    while (tries < TRIES) {
        if (adxf_LoadData(file, 1, sector) > 0) {
            if (part->files == 0) {
                if (sector[AFS_COUNT] > MAX_AFS_FILES) {
                    sector[AFS_COUNT] = MAX_AFS_FILES;
                    result = ADXF_BAD_AFS;
                    goto end;
                }
                part->files = part->entries = (max_files < sector[AFS_COUNT]) ? max_files : sector[AFS_COUNT];
                part->size = LOADED_SIZE(part->files);
                *first = sector[AFS_FIRST_OFFSET] / SECTOR;
                i = AFS_FIRST_SIZE;
            } else {
                i = 1;
            }
            words = SECTOR_WORDS;
            for (; i < words; i += AFS_ENTRY) {
                sizes[count++] = SECTORS(sector[i]);
                if (count >= part->files) {
                    result = ADXF_OK;
                    goto end;
                }
            }
            tries = 0;
        } else {
            tries++;
        }
    }
    if (tries == TRIES) {
        ADXERR_CallErrFunc1("E9040805:read error.(ADXF_LoadPartition)");
    }
end:
    if (result == ADXF_BAD_AFS) {
        ADXERR_CallErrFunc1("E9040806:file is broken.(ADXF_LoadPartition)");
    }
    ADXF_Close(file);
    return result;
}

Sint32 ADXF_LoadPartitionEx(Sint32 id, char *name, void *dir, void *info)
{
    Partition *part;
    FileObj *file;
    Sint32 result;
    Uint16 *first;
    Uint16 *sizes;
    Sint32 count;
    Sint32 i;
    Sint32 words;
    Sint32 tries;

    result = adxf_ChkPrmPt(id, info);
    if (result < 0) {
        return result;
    }
    if ((file = ADXF_Open(name, dir)) == NULL) {
        ADXERR_CallErrFunc1("E9040804:can't open file.(ADXF_LoadPartition)");
        return ADXF_FAILED;
    }
    result = ADXF_FAILED;
    memset(info, 0, sizeof(Partition));
    part = adxf_ptinfo[id] = info;
    part->next = NULL;
    strncpy(part->name, name, NAME_SIZE);
    part->dir = dir;
    part->type = LOADED;
    first = (Uint16 *)&part->table;
    sizes = first + 1;
    aligned_buf = ALIGNED_SECTOR;
    sector = aligned_buf;
    count = 0;
    part->files = 0;
    tries = 0;
    while (tries < TRIES) {
        if (adxf_LoadData(file, 1, sector) > 0) {
            if (part->files == 0) {
                if (sector[AFS_COUNT] > MAX_AFS_FILES) {
                    sector[AFS_COUNT] = MAX_AFS_FILES;
                    result = ADXF_BAD_AFS;
                    ADXERR_CallErrFunc1("E9040806:file is broken.(ADXF_LoadPartition)");
                    goto end;
                }
                part->files = part->entries = sector[AFS_COUNT];
                part->size = LOADED_SIZE(part->files);
                *first = sector[AFS_FIRST_OFFSET] / SECTOR;
                i = AFS_FIRST_SIZE;
            } else {
                i = 1;
            }
            words = SECTOR_WORDS;
            for (; i < words; i += AFS_ENTRY) {
                sizes[count++] = SECTORS(sector[i]);
                if (count >= part->files) {
                    result = ADXF_OK;
                    goto end;
                }
            }
            tries = 0;
        } else {
            tries++;
        }
    }
    if (tries == TRIES) {
        ADXERR_CallErrFunc1("E9040805:read error.(ADXF_LoadPartition)");
    }
end:
    ADXF_Close(file);
    return result;
}

/* Starts the load only; ADXF_GetPtStat continues it. */
Sint32 ADXF_LoadPartitionNw(Sint32 id, char *name, void *dir, void *info)
{
    Partition *part;
    Sint32 result;
    Sint32 started;

    result = adxf_ChkPrmPt(id, info);
    if (result < 0) {
        return result;
    }
    if (adxf_ldptnw_ptid >= 0) {
        ADXERR_CallErrFunc1("E0042401:multi-load partition.(ADXF_LoadPartitionNw)");
        return ADXF_FAILED;
    }
    if ((adxf_ldptnw_hn = ADXF_Open(name, dir)) == NULL) {
        ADXERR_CallErrFunc1("E9040804:can't open file.(ADXF_LoaddPartitionNw)");
        return ADXF_FAILED;
    }
    adxf_ldptnw_ptid = id;
    adxf_flno = 0;
    memset(info, 0, sizeof(Partition));
    adxf_ptinfo[id] = info;
    part = info;
    part->next = NULL;
    strncpy(part->name, name, NAME_SIZE);
    part->dir = dir;
    part->type = LOADED;
    aligned_buf = ALIGNED_SECTOR;
    sector = aligned_buf;
    if ((started = ADXF_ReadNw32(adxf_ldptnw_hn, 1, sector)) < 0) {
        ADXF_Close(adxf_ldptnw_hn);
        return started;
    }
    part->files = 0;
    return ADXF_OK;
}

void adxf_CloseLdptnwHn(void)
{
    ADXF_Close(adxf_ldptnw_hn);
    adxf_ldptnw_hn = NULL;
    adxf_ldptnw_ptid = NO_PARTITION;
    adxf_flno = 0;
}

Sint32 ADXF_GetPtStat(Sint32 id)
{
    Partition *part;
    Sint32 status;
    Uint16 *first;
    Uint16 *sizes;
    Sint32 i;

    /* Dead, but SHC then loads the address of sector before the first test, as on the disc. */
    if (0) {
        *sector /= SECTOR;
    }
    if (id != adxf_ldptnw_ptid) {
        ADXERR_CallErrFunc1("E0041303:illigal parameter 'ptid'.(ADXF_GetPtStat)");
        return ADXF_BAD_ARG;
    }
    status = ADXF_GetStat(adxf_ldptnw_hn);
    if (status != READ_DONE) {
        return status;
    }
    part = adxf_ptinfo[id];
    first = (Uint16 *)&part->table;
    sizes = first + 1;
    i = 0;
    if (part->files == 0) {
        if (memcmp(sector, "AFS", 3) != 0) {
            ADXERR_CallErrFunc1("E0040701:Illigal format(not AFS).(ADXF_GetPtStat)");
            adxf_CloseLdptnwHn();
            return READ_FAILED;
        }
        i++;
        if (sector[i] > MAX_AFS_FILES) {
            ADXERR_CallErrFunc1("E0040702:Illigal number of file.(ADXF_GetPtStat)");
            adxf_CloseLdptnwHn();
            return READ_FAILED;
        }
        part->files = part->entries = sector[i];
        part->size = LOADED_SIZE(part->files);
        i++;
        *first = sector[i] / SECTOR;
    }
    for (i = i + 1; i < SECTOR_WORDS; i = i + AFS_ENTRY) {
        sizes[adxf_flno++] = SECTORS(sector[i]);
        if (adxf_flno >= part->files) {
            status = READ_DONE;
            adxf_CloseLdptnwHn();
            break;
        }
    }
    if (i >= SECTOR_WORDS) {
        if (ADXF_ReadNw32(adxf_ldptnw_hn, 1, sector) < 0) {
            status = READ_FAILED;
            adxf_CloseLdptnwHn();
        } else {
            status = adxf_ldptnw_hn->status;
        }
    }
    return status;
}

Sint32 ADXF_AddPartition(Sint32 id, char *name, void *info, Sint32 max_files)
{
    Partition *part = info;
    FileObj *file;
    Sint32 result;
    AddedFile *table;
    AddedFile *entry;
    Sint32 entries;
    Sint32 number;
    Sint32 i;
    Sint32 words;
    Sint32 tries;

    result = adxf_ChkPrmPt(id, info);
    if (result < 0) {
        return result;
    }
    if ((file = ADXF_Open(name, NULL)) == NULL) {
        ADXERR_CallErrFunc1("E9040808:can't open.(ADXF_AddPartition)");
        return ADXF_FAILED;
    }
    part->next = adxf_ptinfo[id];
    adxf_ptinfo[id] = info;
    result = ADXF_FAILED;
    strncpy(part->name, name, NAME_SIZE);
    part->type = ADDED;
    table = (AddedFile *)&part->table;
    aligned_buf = ALIGNED_SECTOR;
    sector = aligned_buf;
    number = 0;
    entries = 0;
    part->files = 0;
    tries = 0;
    while (tries < TRIES) {
        if (adxf_LoadData(file, 1, sector) > 0) {
            i = 0;
            if (part->files == 0) {
                if (sector[AFS_COUNT] > MAX_AFS_FILES) {
                    sector[AFS_COUNT] = MAX_AFS_FILES;
                    result = ADXF_BAD_AFS;
                    ADXERR_CallErrFunc1("E9040810:file is broken.(ADXF_LoadPartition)");
                    goto end;
                }
                part->files = (max_files < sector[AFS_COUNT]) ? max_files : sector[AFS_COUNT];
                i = AFS_FIRST_OFFSET;
            }
            words = SECTOR_WORDS;
            while (i < words) {
                if (sector[i] == 0) {
                    i += AFS_ENTRY;
                } else {
                    entry = &table[entries++];
                    entry->id = number;
                    entry->offset = SECTORS(sector[i++]);
                    entry->sectors = SECTORS(sector[i++]);
                }
                number++;
                if (number >= part->files) {
                    result = ADXF_OK;
                    goto end;
                }
            }
            tries = 0;
        } else {
            tries++;
        }
    }
    if (tries == TRIES) {
        ADXERR_CallErrFunc1("E9040809:read error.(ADXF_LoadPartition)");
    }
end:
    part->entries = entries;
    part->size = part->next->size + ADDED_SIZE(part->entries);
    ADXF_Close(file);
    return result;
}

Sint32 ADXF_GetPtinfoSize(Sint32 id)
{
    Partition *part;

    part = adxf_ptinfo[id];
    return part->size;
}

FileObj *adxf_AllocAdxFs(void)
{
    FileObj *file = NULL;
    Sint32 i;

    for (i = 0; i < FILE_OBJS; i++) {
        if (adxf_obj[i].used == FALSE) {
            file = &adxf_obj[i];
            break;
        }
    }
    return file;
}

FileObj *adxf_CreateAdxFs(void)
{
    FileObj *file;

    file = adxf_AllocAdxFs();
    if (file == NULL) {
        return NULL;
    }
    file->status = STOPPED;
    file->stream = NULL;
    file->read_start = 0;
    file->read_sectors = 0;
    file->read_done = 0;
    file->request_sectors = SECTORS_PER_REQUEST;
    file->is_callers_joint = FALSE;
    file->joint = NULL;
    file->used = TRUE;
    return file;
}

Sint32 adxf_SetFileInfo(FileObj *file, char *name)
{
    Sint32 bytes;
    Sint32 sectors;
    Sint32 result;

    if (name == NULL) {
        ADXERR_CallErrFunc1("E9081901:illigal parameter fname=null.(ADXF_Open)");
        return ADXF_FAILED;
    }
    result = ADXSTM_GetFsizeSct(name, &sectors);
    if (result < 0) {
        ADXERR_CallErrFunc1("E9040902:can't get file size(sct).(ADXF_Open)");
        return result;
    }
    result = ADXSTM_GetFsizeByte(name, &bytes);
    if (result < 0) {
        ADXERR_CallErrFunc1("E9040903:can't get file size(byte).(ADXF_Open)");
        return result;
    }
    strncpy(file->name, name, NAME_SIZE);
    file->sectors = sectors;
    file->bytes = bytes;
    return ADXF_OK;
}

/* Opens a stream only to get the length of the file. */
Sint32 adxf_SetFileInfoEx(FileObj *file, char *name, void *dir)
{
    Joint *sj;
    void *stream;
    Sint32 bytes;
    Sint32 sectors;
    char buf[32];

    if (name == NULL) {
        ADXERR_CallErrFunc1("E9081901:illigal parameter fname=null.(ADXF_Open)");
        return ADXF_FAILED;
    }
    if ((sj = SJRBF_Create(buf, sizeof(buf), 0)) == NULL) {
        ADXERR_CallErrFunc1("E0041301:can't create SJ.(ADXF_Open)");
        return ADXF_FAILED;
    }
    if ((stream = ADXSTM_OpenFnameEx(name, dir, sj)) == NULL) {
        ADXERR_CallErrFunc1("E0041201:can't open file.(ADXF_Open)");
        sj->funcs->destroy(sj);
        return ADXF_FAILED;
    }
    bytes = ADXSTM_GetFileLen(stream);
    ADXSTM_Close(stream);
    sj->funcs->destroy(sj);
    sectors = SECTORS(bytes);
    strncpy(file->name, name, NAME_SIZE);
    file->dir = dir;
    file->sectors = sectors;
    file->bytes = bytes;
    return ADXF_OK;
}

FileObj *ADXF_Open(char *name, void *dir)
{
    FileObj *file;
    Sint32 result;

    adxf_SetCmdHstry(OPEN, CALL_START, (Sint32)name, (Sint32)dir, NO_ARG);
    ADXCRS_Lock();
    file = adxf_CreateAdxFs();
    if (file != NULL) {
        result = adxf_SetFileInfoEx(file, name, dir);
        if (result < 0) {
            ADXF_Close(file);
            file = NULL;
        }
    }
    ADXCRS_Unlock();
    adxf_SetCmdHstry(OPEN, CALL_END, (Sint32)name, (Sint32)dir, NO_ARG);
    return file;
}

Sint32 adxf_SetAfsFileInfo(FileObj *file, Sint32 id, Sint32 number)
{
    Sint32 result;
    Sint32 sectors;
    void *dir;
    Sint32 first;
    char name[NAME_SIZE];

    result = ADXF_GetFnameRangeEx(id, number, name, &dir, &first, &sectors);
    if (result < 0) {
        return ADXF_BAD_ARG;
    }
    strncpy(file->name, name, NAME_SIZE);
    file->dir = dir;
    file->first_sector = first;
    file->sectors = sectors;
    file->bytes = sectors * SECTOR;
    return ADXF_OK;
}

FileObj *ADXF_OpenAfs(Sint32 id, Sint32 number)
{
    FileObj *file;
    Sint32 result;

    adxf_SetCmdHstry(OPEN_AFS, CALL_START, id, number, NO_ARG);
    ADXCRS_Lock();
    file = adxf_CreateAdxFs();
    if (file != NULL) {
        result = adxf_SetAfsFileInfo(file, id, number);
        if (result < 0) {
            ADXF_Close(file);
            file = NULL;
        }
    }
    ADXCRS_Unlock();
    adxf_SetCmdHstry(OPEN_AFS, CALL_END, id, number, NO_ARG);
    return file;
}

/* The object owns the joint only when ADXF_ReadNw32 made it. */
void adxf_CloseSjStm(FileObj *file)
{
    if (file->stream != NULL) {
        ADXSTM_Close(file->stream);
        file->stream = NULL;
    }
    if (file->joint != NULL && file->is_callers_joint == FALSE) {
        if (adxf_ocbi_fg == TRUE) {
            ADXF_Ocbi(file->buf, file->buf_size);
        }
        file->joint->funcs->destroy(file->joint);
        file->joint = NULL;
    }
}

void ADXF_Close(FileObj *file)
{
    adxf_SetCmdHstry(CLOSE, CALL_START, (Sint32)file, NO_ARG, NO_ARG);
    if (file == NULL) {
        return;
    }
    ADXCRS_Lock();
    if (file->status == READING) {
        ADXF_Stop(file);
    }
    memset(file, 0, sizeof(FileObj));
    ADXCRS_Unlock();
    adxf_SetCmdHstry(CLOSE, CALL_END, (Sint32)file, NO_ARG, NO_ARG);
}

void ADXF_CloseAll(void)
{
    Sint32 i;

    for (i = 0; i < FILE_OBJS; i++) {
        if (adxf_obj[i].used == TRUE) {
            ADXF_Close(&adxf_obj[i]);
        }
    }
}

Sint32 adxf_read_sj32(FileObj *file, Sint32 sectors, Joint *sj)
{
    void *stream;
    Sint32 result;

    if (file->stream != NULL) {
        ADXERR_CallErrFunc1("E9040815:'adxf->stm' isn't NULL.(adxf_read_sj32)");
        return ADXF_FAILED;
    }
    ADXCRS_Lock();
    file->read_start = file->first_sector + file->pos;
    file->read_sectors = (sectors < file->sectors - file->pos) ? sectors : file->sectors - file->pos;
    file->read_done = 0;
    stream = ADXSTM_OpenFileRangeEx(file->name, file->dir, file->read_start, file->read_sectors, sj);
    if (stream == NULL) {
        ADXERR_CallErrFunc1("E0041302:can't open file.(adxf_read_sj32)");
        result = ADXF_FAILED;
    } else {
        file->stream = stream;
        ADXSTM_SetReqRdSize(stream, file->request_sectors);
        file->status = READING;
        ADXSTM_Start(file->stream);
        result = file->read_sectors;
    }
    ADXCRS_Unlock();
    return result;
}

Sint32 ADXF_ReadSj32(FileObj *file, Sint32 sectors, Joint *sj)
{
    Sint32 result;

    if (file == NULL) {
        ADXERR_CallErrFunc1("E9040811:'adxf' is NULL.(ADXF_ReadSj32)");
        return ADXF_BAD_ARG;
    }
    if (sectors < 0) {
        ADXERR_CallErrFunc1("E9040812:'nsct'is negative.(ADXF_ReadSj32)");
        return ADXF_BAD_ARG;
    }
    if (sj == NULL) {
        ADXERR_CallErrFunc1("E9040813:'sj'is NULL.(ADXF_ReadSj32)");
        return ADXF_BAD_ARG;
    }
    if (file->status == READING) {
        return 0;
    }
    ADXCRS_Lock();
    result = adxf_read_sj32(file, sectors, sj);
    file->is_callers_joint = TRUE;
    ADXCRS_Unlock();
    return result;
}

Sint32 ADXF_ReadNw32(FileObj *file, Sint32 sectors, void *buf)
{
    Joint *sj;
    Sint32 result;
    Uint32 addr;

    adxf_SetCmdHstry(READ_NW, CALL_START, (Sint32)file, sectors, (Sint32)buf);
    if (file == NULL) {
        ADXERR_CallErrFunc1("E9040816:'adxf' is NULL.(ADXF_ReadNw32)");
        return ADXF_BAD_ARG;
    }
    if (sectors < 0) {
        ADXERR_CallErrFunc1("E9040817:'nsct' is negative.(ADXF_ReadNw32)");
        return ADXF_BAD_ARG;
    }
    if (buf == NULL) {
        ADXERR_CallErrFunc1("E9040818:'buf' is NULL.(ADXF_ReadNw32)");
        return ADXF_BAD_ARG;
    }
    addr = (Uint32)buf;
    if ((addr & (DMA_ALIGN - 1)) != 0) {
        ADXERR_CallErrFunc1("E9040819:'buf' isn't 32byte alignment.(ADXF_ReadNw32)");
        return ADXF_BAD_ARG;
    }
    if (file->status == READING) {
        return 0;
    }
    if (file->joint != NULL) {
        ADXERR_CallErrFunc1("E9040821:'sj' is NULL.(ADXF_ReadNw32)");
        return ADXF_FAILED;
    }
    sj = SJRBF_Create(buf, sectors * SECTOR, 0);
    if (sj == NULL) {
        return ADXF_NO_JOINT;
    }
    file->buf = buf;
    file->buf_size = sectors * SECTOR;
    ADXCRS_Lock();
    if (adxf_ocbi_fg == TRUE) {
        ADXF_Ocbi(file->buf, file->buf_size);
    }
    if ((result = adxf_read_sj32(file, sectors, sj)) <= 0) {
        sj->funcs->destroy(sj);
    } else {
        file->joint = sj;
    }
    file->is_callers_joint = FALSE;
    ADXCRS_Unlock();
    adxf_SetCmdHstry(READ_NW, CALL_END, (Sint32)file, sectors, (Sint32)buf);
    return result;
}

Sint32 ADXF_Stop(FileObj *file)
{
    Sint32 done;

    adxf_SetCmdHstry(STOP, CALL_START, (Sint32)file, NO_ARG, NO_ARG);
    if (file == NULL) {
        ADXERR_CallErrFunc1("E9040822:'adxf' is NULL.(ADXF_Stop)");
        return ADXF_BAD_ARG;
    }
    if (file->status != STOPPED) {
        if (file->status == READ_DONE) {
            file->status = STOPPED;
        } else {
            if (file->stream == NULL) {
                ADXERR_CallErrFunc1("E9040823:'adxf->stm' is NULL.(ADXF_Stop)");
                return ADXF_FAILED;
            }
            ADXCRS_Lock();
            ADXSTM_Stop(file->stream);
            ADXSTM_GetCurOfst(file->stream, &done);
            file->read_done = done;
            adxf_CloseSjStm(file);
            file->status = STOPPED;
            ADXCRS_Unlock();
            adxf_SetCmdHstry(STOP, CALL_END, (Sint32)file, NO_ARG, NO_ARG);
        }
    }
    return file->pos;
}

void adxf_ExecOne(FileObj *file)
{
    Sint32 done;

    if (file->status != READING) {
        return;
    }
    file->status = ADXSTM_GetStat(file->stream);
    ADXSTM_GetCurOfst(file->stream, &done);
    file->read_done = done;
    if (file->status == READ_DONE || file->status == READ_FAILED) {
        file->pos += file->read_done;
        adxf_CloseSjStm(file);
    }
}

void ADXF_ExecServer(void)
{
    Sint32 i;
    FileObj *file;

    ADXCRS_Lock();
    for (i = 0; i < FILE_OBJS; i++) {
        file = &adxf_obj[i];
        if (file->used == TRUE) {
            adxf_ExecOne(file);
        }
    }
    ADXCRS_Unlock();
}

Sint32 ADXF_Seek(FileObj *file, Sint32 pos, Sint32 origin)
{
    adxf_SetCmdHstry(SEEK, CALL_START, (Sint32)file, pos, origin);
    if (file == NULL) {
        ADXERR_CallErrFunc1("E9040825:'adxf' is NULL.(ADXF_Seek)");
        return ADXF_BAD_ARG;
    }
    if (file->status == READING) {
        ADXF_Stop(file);
    }
    if (origin == SEEK_FROM_START) {
        file->pos = pos;
    } else if (origin == SEEK_FROM_POS) {
        file->pos += pos;
    } else if (origin == SEEK_FROM_END) {
        file->pos = file->sectors + pos;
    } else {
        ADXERR_CallErrFunc1("E9040826:'type' is illigal.(ADXF_Seek)");
        return ADXF_BAD_ARG;
    }
    if (file->pos < 0) {
        file->pos = 0;
    } else if (file->pos > file->sectors) {
        file->pos = file->sectors;
    }
    adxf_SetCmdHstry(SEEK, CALL_END, (Sint32)file, pos, origin);
    return file->pos;
}

Sint32 ADXF_Tell(FileObj *file)
{
    if (file == NULL) {
        ADXERR_CallErrFunc1("E9040827:'adxf' is NULL.(ADXF_Tell)");
        return ADXF_BAD_ARG;
    }
    return file->pos;
}

Sint32 ADXF_GetFsizeSct(FileObj *file)
{
    if (file == NULL) {
        ADXERR_CallErrFunc1("E9040828:'adxf' is NULL.(ADXF_GetFsizeSct)");
        return ADXF_BAD_ARG;
    }
    return file->sectors;
}

Sint32 ADXF_GetFsizeByte(FileObj *file)
{
    if (file == NULL) {
        ADXERR_CallErrFunc1("E9040829:'adxf' is NULL.(ADXF_GetFsizeByte)");
        return ADXF_BAD_ARG;
    }
    return file->bytes;
}

Sint32 ADXF_GetNumReqSct(FileObj *file, Sint32 *start)
{
    if (file == NULL) {
        ADXERR_CallErrFunc1("E9040830:'adxf' is NULL.(ADXF_GetNumReqSct)");
        *start = 0;
        return ADXF_BAD_ARG;
    }
    *start = file->read_start;
    return file->read_sectors;
}

Sint32 ADXF_GetNumReadSct(FileObj *file)
{
    if (file == NULL) {
        ADXERR_CallErrFunc1("E9040831:'adxf' is NULL.(ADXF_GetNumReadSct)");
        return ADXF_BAD_ARG;
    }
    return file->read_done;
}

Sint32 ADXF_GetStat(FileObj *file)
{
    if (file == NULL) {
        ADXERR_CallErrFunc1("E9040832:'adxf' is NULL.(ADXF_GetStat)");
        return ADXF_BAD_ARG;
    }
    return file->status;
}

Sint32 adxf_ChkPrmGfr(Sint32 id, Sint32 number)
{
    Partition *part;

    if (id < 0 || id >= PARTITIONS) {
        ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
        return ADXF_BAD_ARG;
    }
    part = adxf_ptinfo[id];
    if (part == NULL) {
        ADXERR_CallErrFunc1("E9040828:'ptid' is range outside.");
        return ADXF_BAD_ARG;
    }
    if (number < 0 || number >= part->files) {
        ADXERR_CallErrFunc1("E9040828:'flid' is range outside.");
        return ADXF_BAD_ARG;
    }
    return ADXF_OK;
}

Sint32 ADXF_GetFnameRange(Sint32 id, Sint32 number, char *name, Sint32 *first, Sint32 *sectors)
{
    Partition *part;
    AddedFile *table;
    AddedFile *entry;
    Uint16 *start;
    Uint16 *sizes;
    Sint32 pos;
    Sint32 result;
    Sint32 i;

    result = adxf_ChkPrmGfr(id, number);
    if (result < 0) {
        *first = -1;
        *sectors = -1;
        return result;
    }
    for (part = adxf_ptinfo[id]; part->next != NULL; part = part->next) {
        table = (AddedFile *)&part->table;
        for (i = 0; i < part->entries; i++) {
            entry = &table[i];
            if (entry->id == number) {
                strncpy(name, part->name, NAME_SIZE);
                *first = entry->offset;
                *sectors = entry->sectors;
                return result;
            }
        }
    }
    start = (Uint16 *)&part->table;
    pos = *start;
    sizes = start + 1;
    for (i = 0; i < number; i++) {
        pos += sizes[i];
    }
    strncpy(name, part->name, NAME_SIZE);
    *first = pos;
    *sectors = sizes[number];
    return result;
}

Sint32 ADXF_GetFnameRangeEx(Sint32 id, Sint32 number, char *name, void **dir, Sint32 *first, Sint32 *sectors)
{
    Partition *part;
    AddedFile *table;
    AddedFile *entry;
    Uint16 *start;
    Uint16 *sizes;
    Sint32 pos;
    Sint32 result;
    Sint32 i;

    result = adxf_ChkPrmGfr(id, number);
    if (result < 0) {
        *dir = NULL;
        *first = -1;
        *sectors = -1;
        return result;
    }
    for (part = adxf_ptinfo[id]; part->next != NULL; part = part->next) {
        table = (AddedFile *)&part->table;
        for (i = 0; i < part->entries; i++) {
            entry = &table[i];
            if (entry->id == number) {
                strncpy(name, part->name, NAME_SIZE);
                *dir = part->dir;
                *first = entry->offset;
                *sectors = entry->sectors;
                return result;
            }
        }
    }
    start = (Uint16 *)&part->table;
    pos = *start;
    sizes = start + 1;
    for (i = 0; i < number; i++) {
        pos += sizes[i];
    }
    strncpy(name, part->name, NAME_SIZE);
    *dir = part->dir;
    *first = pos;
    *sectors = sizes[number];
    return result;
}

void ADXF_SetOcbiSw(Sint32 on)
{
    adxf_ocbi_fg = on;
}

void ADXF_SetReqRdSct(FileObj *file, Sint32 sectors)
{
    if (file->status == READING) {
        ADXERR_CallErrFunc1("E0041201:state is reading(ADXF_SetReqRdSct)");
        return;
    }
    file->request_sectors = sectors;
}
