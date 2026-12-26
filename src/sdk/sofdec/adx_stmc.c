/* CRI ADXT 5.77: reads files from the disc into stream joints, in requests that fit the free buffer. */
#define NULL ((void *)0)
#define FALSE 0
#define TRUE 1
#define STREAMS 32
#define DIRECT_STREAMS 8
#define SECTOR 2048
#define SECTORS(bytes) (((bytes) + SECTOR - 1) / SECTOR)
#define DEFAULT_REQUEST 512
#define NAME_BYTES 40
#define MAX_RETRIES 10

typedef signed char Sint8;
typedef long Sint32;

enum { SJ_FREE, SJ_DATA };
enum { STOPPED = 1, READING, READ_END, FAILED };
enum { DEVICE_IDLE, DEVICE_DONE, DEVICE_READS, DEVICE_FAILED };

typedef struct {
    char *data;
    Sint32 len;
} Chunk;

typedef struct Joint {
    struct JointFuncs *funcs;
} Joint;

typedef struct JointFuncs {
    void *base[3];
    void (*destroy)(Joint *sj);
    void *uuid;
    void (*reset)(Joint *sj);
    void (*get_chunk)(Joint *sj, Sint32 side, Sint32 bytes, Chunk *chunk);
    void (*unget_chunk)(Joint *sj, Sint32 side, Chunk *chunk);
    void (*put_chunk)(Joint *sj, Sint32 side, Chunk *chunk);
    Sint32 (*count)(Joint *sj, Sint32 side);
} JointFuncs;

typedef struct {
    Sint8 used;
    Sint8 status;
    Sint8 is_reading;
    Sint8 retries;
    Joint *sj;
    void *file;
    Sint32 start;
    Sint32 offset;
    Sint32 bytes;
    Sint32 read_bytes;
    Sint32 buffer_bytes;
    Sint32 request;
    Chunk chunk;
    Sint32 max_request;
    Sint32 end_sector;
    Sint32 total;
    void (*end_func)(void *obj);
    void *end_obj;
    char name[NAME_BYTES];
} Stream;

void *memset(void *dst, int value, unsigned long size);
char *strncpy(char *dst, const char *src, unsigned long size);
void SJ_SplitChunk(Chunk *chunk, Sint32 len, Chunk *first, Chunk *second);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void ADXERR_CallErrFunc1(const char *text);
void ADXERR_CallErrFunc2(const char *text1, const char *text2);
void *gdCiGetInterface(void);
void *gdFsOpen(const char *name, void *dir);
Sint32 gdFsGetFileSize(void *file, Sint32 *bytes);
void gdFsClose(void *file);
void cvFsInit(void);
void cvFsFinish(void);
void cvFsAddDev(const char *name, void *(*get_interface)(void), void *obj);
void cvFsSetDefDev(const char *name);
void *cvFsOpen(const char *name, void *dir, Sint32 mode);
void cvFsClose(void *file);
Sint32 cvFsSeek(void *file, Sint32 sector, Sint32 origin);
Sint32 cvFsTell(void *file);
Sint32 cvFsReqRd(void *file, Sint32 sectors, void *data);
void cvFsStopTr(void *file);
Sint32 cvFsGetStat(void *file);
Sint32 cvFsGetFileSize(const char *name);

Sint32 ADXSTM_Seek(Stream *stream, Sint32 sector);
Sint32 ADXSTM_Tell(Stream *stream);
void ADXSTM_Stop(Stream *stream);

Sint32 adxstmf_rtim_ofst = 0;
Sint32 adxstmf_rtim_num = DIRECT_STREAMS;
Sint32 adxstmf_nrml_ofst = DIRECT_STREAMS;
Sint32 adxstmf_nrml_num = STREAMS - DIRECT_STREAMS;
Sint32 adxstm_sj_internal_error_cnt = 0;
Stream adxstmf_obj[STREAMS];

void ADXT_SetupRtimeNumStm(Sint32 count)
{
    adxstmf_rtim_num = count;
}

void ADXT_SetupNrmlNumStm(Sint32 count)
{
    adxstmf_nrml_ofst = STREAMS - count;
    adxstmf_nrml_num = count;
}

Sint32 ADXSTM_Init(void)
{
    char *device;

    cvFsInit();
    cvFsAddDev(device = "GD", gdCiGetInterface, NULL);
    cvFsSetDefDev(device);
    memset(adxstmf_obj, 0, sizeof(adxstmf_obj));
    return 1;
}

void ADXSTM_Reset(void)
{
}

void ADXSTM_Finish(void)
{
    cvFsFinish();
}

void ADXSTMF_SetupHandleMember(Stream *stream, void *file, Sint32 offset, Sint32 bytes, Joint *sj)
{
    stream->status = STOPPED;
    stream->is_reading = FALSE;
    stream->sj = sj;
    stream->file = file;
    stream->start = 0;
    stream->offset = offset;
    stream->bytes = bytes;
    stream->max_request = DEFAULT_REQUEST;
    stream->end_sector = SECTORS(stream->bytes);
    stream->buffer_bytes = stream->read_bytes = (*sj->funcs->count)(sj, SJ_FREE);
    stream->used = TRUE;
}

Stream *ADXSTMF_CreateCvfsRt(void *file, Sint32 offset, Sint32 bytes, Joint *sj)
{
    Stream *stream;
    Sint32 i;

    for (i = 0; i < adxstmf_rtim_num; i++) {
        stream = &adxstmf_obj[adxstmf_rtim_ofst + i];
        if (stream->used == FALSE)
            break;
    }
    if (i == adxstmf_rtim_num)
        return NULL;
    ADXSTMF_SetupHandleMember(stream, file, offset, bytes, sj);
    return stream;
}

Stream *ADXSTMF_CreateCvfs(void *file, Sint32 offset, Sint32 bytes, Joint *sj)
{
    Stream *stream;
    Sint32 i;

    for (i = 0; i < adxstmf_nrml_num; i++) {
        stream = &adxstmf_obj[adxstmf_nrml_ofst + i];
        if (stream->used == FALSE)
            break;
    }
    if (i == adxstmf_nrml_num)
        return NULL;
    ADXSTMF_SetupHandleMember(stream, file, offset, bytes, sj);
    return stream;
}

void ADXSTMF_Destroy(Stream *stream)
{
    memset(stream, 0, sizeof(Stream));
}

Stream *ADXSTM_OpenFileRangeEx(char *name, void *dir, Sint32 offset, Sint32 sectors, Joint *sj)
{
    void *file;
    Stream *stream;

    if ((file = cvFsOpen(name, dir, 0)) == NULL) {
        ADXERR_CallErrFunc2("E0041206 ADXSTM_OpenFnameRang: can't open ", name);
        return NULL;
    }
    stream = ADXSTMF_CreateCvfs(file, offset, sectors * SECTOR, sj);
    if (stream != NULL) {
        strncpy(stream->name, name, NAME_BYTES - 1);
        ADXSTM_Seek(stream, 0);
    }
    return stream;
}

Stream *ADXSTM_OpenFileRangeExRt(char *name, void *dir, Sint32 offset, Sint32 sectors, Joint *sj)
{
    void *file;
    Stream *stream;

    if ((file = cvFsOpen(name, dir, 0)) == NULL) {
        ADXERR_CallErrFunc2("E00041205 ADXSTM_OpenFnameRangeExRt: can't open ", name);
        return NULL;
    }
    stream = ADXSTMF_CreateCvfsRt(file, offset, sectors * SECTOR, sj);
    if (stream != NULL) {
        strncpy(stream->name, name, NAME_BYTES - 1);
        ADXSTM_Seek(stream, 0);
    }
    return stream;
}

Stream *ADXSTM_OpenFnameEx(char *name, void *dir, Joint *sj)
{
    void *file;
    Sint32 bytes;
    Stream *stream;
    void *gd_file;

    if (dir == NULL) {
        bytes = cvFsGetFileSize(name);
    } else {
        /* Original bug: a file that does not open gives a null handle to the next calls. */
        gd_file = gdFsOpen(name, dir);
        if (gdFsGetFileSize(gd_file, &bytes) == FALSE) {
            ADXERR_CallErrFunc1("E8101211 ADXSTM_OpenFname: can't GetFileSize");
            bytes = 0;
        }
        gdFsClose(gd_file);
    }
    if ((file = cvFsOpen(name, dir, 0)) == NULL) {
        ADXERR_CallErrFunc2("E00041205 ADXSTM_OpenFnameEx: can't open ", name);
        return NULL;
    }
    stream = ADXSTMF_CreateCvfs(file, 0, bytes, sj);
    if (stream != NULL) {
        strncpy(stream->name, name, NAME_BYTES - 1);
        ADXSTM_Seek(stream, 0);
    }
    return stream;
}

Stream *ADXSTM_OpenFname(char *name, Joint *sj)
{
    void *file;
    Sint32 bytes;
    Stream *stream;

    bytes = cvFsGetFileSize(name);
    if ((file = cvFsOpen(name, NULL, 0)) == NULL) {
        ADXERR_CallErrFunc2("E00041205 ADXSTM_OpenFnameEx: can't open ", name);
        return NULL;
    }
    stream = ADXSTMF_CreateCvfsRt(file, 0, bytes, sj);
    if (stream != NULL) {
        strncpy(stream->name, name, NAME_BYTES - 1);
        ADXSTM_Seek(stream, 0);
    }
    return stream;
}

Stream *ADXSTM_OpenFileRange(char *name, Sint32 offset, Sint32 sectors, Joint *sj)
{
    return ADXSTM_OpenFileRangeExRt(name, NULL, offset, sectors, sj);
}

void ADXSTM_Close(Stream *stream)
{
    Stream *open = stream;

    if (open != NULL) {
        ADXSTM_Stop(stream);
        if (open->file != NULL)
            cvFsClose(open->file);
        ADXSTMF_Destroy(open);
    }
}

Sint32 ADXSTM_GetStat(Stream *stream)
{
    return stream->status;
}

Sint32 ADXSTM_Seek(Stream *stream, Sint32 sector)
{
    Stream *open = stream;

    cvFsSeek(open->file, open->offset + sector, 0);
    return cvFsTell(open->file) - open->offset;
}

Sint32 ADXSTM_Tell(Stream *stream)
{
    if (stream->file != NULL)
        return cvFsTell(stream->file) - stream->offset;
    return 0;
}

Sint32 ADXSTM_Start(Stream *stream)
{
    if (stream->bytes == 0) {
        stream->total = 0;
        stream->start = 0;
        stream->status = READ_END;
    } else {
        stream->status = READING;
        stream->total = 0;
        stream->start = ADXSTM_Tell(stream);
        stream->retries = 0;
    }
    return 1;
}

void ADXSTM_Stop(Stream *stream)
{
    ADXCRS_Lock();
    if (stream->is_reading == TRUE && stream->file != NULL) {
        cvFsStopTr(stream->file);
        stream->is_reading = FALSE;
    }
    ADXCRS_Unlock();
    stream->status = STOPPED;
}

void ADXSTM_EntryEosFunc(Stream *stream, void (*func)(void *obj), void *obj)
{
    stream->end_func = func;
    stream->end_obj = obj;
}

void ADXSTM_SetEos(Stream *stream, Sint32 sector)
{
    if (sector >= 0)
        stream->end_sector = sector;
    else
        stream->end_sector = SECTORS(stream->bytes);
}

void adxstm_sj_internal_error(void)
{
    adxstm_sj_internal_error_cnt++;
}

void adxstmf_stat_exec(Stream *stream)
{
    Joint *sj;
    Sint32 status;
    Sint32 bytes;
    Chunk read;
    Chunk left;
    Sint32 pos;
    Sint32 end;
    Sint32 buffered;
    Sint32 sectors;
    Sint32 end_sector;
    Sint32 rest;
    Sint32 request;

    sj = stream->sj;
    if (stream->is_reading == TRUE) {
        status = cvFsGetStat(stream->file);
        if (status == DEVICE_DONE) {
            bytes = stream->request * SECTOR;
            SJ_SplitChunk(&stream->chunk, bytes, &read, &left);
            (*sj->funcs->put_chunk)(sj, SJ_DATA, &read);
            (*sj->funcs->unget_chunk)(sj, SJ_FREE, &left);
            if (ADXSTM_Tell(stream) == stream->end_sector && stream->end_func != NULL)
                (*stream->end_func)(stream->end_obj);
            stream->total += bytes;
            stream->is_reading = FALSE;
            pos = ADXSTM_Tell(stream);
            end = stream->bytes + SECTOR - 1;
            end /= SECTOR;
            if (pos >= end)
                stream->status = READ_END;
            stream->retries = 0;
        } else if (status == DEVICE_FAILED) {
            (*sj->funcs->unget_chunk)(sj, SJ_FREE, &stream->chunk);
            if (stream->retries > MAX_RETRIES)
                stream->status = FAILED;
            else
                stream->retries++;
            stream->is_reading = FALSE;
        }
    }
    if (stream->is_reading == FALSE) {
        if (sj == NULL || sj->funcs == NULL) {
            adxstm_sj_internal_error();
        } else {
            buffered = (*sj->funcs->count)(sj, SJ_DATA);
            if (buffered < stream->buffer_bytes) {
                (*sj->funcs->get_chunk)(sj, SJ_FREE, stream->read_bytes, &stream->chunk);
                sectors = stream->chunk.len / SECTOR;
                end_sector = stream->end_sector;
                pos = ADXSTM_Tell(stream);
                rest = end_sector;
                rest -= pos;
                if (sectors < rest)
                    rest = sectors;
                request = stream->max_request;
                if (rest < request)
                    request = rest;
                if (request == 0) {
                    (*sj->funcs->unget_chunk)(sj, SJ_FREE, &stream->chunk);
                    return;
                }
                stream->request = cvFsReqRd(stream->file, request, stream->chunk.data);
                if (stream->request <= 0)
                    (*sj->funcs->unget_chunk)(sj, SJ_FREE, &stream->chunk);
                else
                    stream->is_reading = TRUE;
            }
        }
    }
}

void ADXSTMF_ExecHndl(Stream *stream)
{
    if (stream->status == READING)
        adxstmf_stat_exec(stream);
}

void ADXSTM_ExecServer(void)
{
    Sint32 i;
    Stream *stream;

    for (i = 0; i < STREAMS; i++) {
        stream = &adxstmf_obj[i];
        if (stream->used == TRUE)
            ADXSTMF_ExecHndl(stream);
    }
}

Sint32 ADXSTM_GetCurOfst(Stream *stream, Sint32 *offset)
{
    Stream *open = stream;

    *offset = ADXSTM_Tell(open) - open->start;
    return 1;
}

Sint32 ADXSTM_GetBufSize(Stream *stream, Sint32 *buffer_bytes, Sint32 *read_bytes)
{
    *buffer_bytes = stream->buffer_bytes;
    *read_bytes = stream->read_bytes;
    return 1;
}

Joint *ADXSTM_GetSj(Stream *stream)
{
    return stream->sj;
}

Sint32 ADXSTM_SetBufSize(Stream *stream, Sint32 buffer_bytes, Sint32 read_bytes)
{
    stream->buffer_bytes = buffer_bytes;
    stream->read_bytes = read_bytes;
    return 1;
}

Sint32 ADXSTM_SetReqRdSize(Stream *stream, Sint32 sectors)
{
    stream->max_request = sectors;
    return 1;
}

void ADXSTM_EntryErrFunc(void)
{
}

Sint32 ADXSTM_GetFileLen(Stream *stream)
{
    return stream->bytes;
}

void ADXSTM_GetCvdfsStat(Stream *stream, Sint32 *status)
{
    Stream *open = stream;

    *status = cvFsGetStat(open->file);
}

Sint32 ADXSTM_GetFad(void *stream, Sint32 *sector)
{
    (void)stream;
    *sector = 0;
    return 1;
}

Sint32 ADXSTM_GetFsizeSct(char *name, Sint32 *sectors)
{
    Sint32 bytes;

    bytes = cvFsGetFileSize(name);
    *sectors = SECTORS(bytes);
    return 1;
}

Sint32 ADXSTM_GetFsizeByte(char *name, Sint32 *bytes)
{
    *bytes = cvFsGetFileSize(name);
    return 1;
}
