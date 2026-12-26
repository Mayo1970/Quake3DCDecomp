/* CRI SFD: reads the SFD file header, which comes in the private stream 2. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define READERS 32
#define CHANNEL_PRIVATE2 2
#define PRIVATE2_CODE 0x1bf
#define PACK_HEADER_BYTES 12
#define PACKET_HEADER_BYTES 6
#define UNKNOWN (-1)
#define NO_STREAM 0
#define VERSION(major, minor) (((major) * 100) + (minor))

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 state[4];
} Reader;

typedef struct {
    Sint32 elements;
    Sint32 audio;
    Sint32 video;
    Sint32 private_streams;
    Sint32 max_audio_length;
    Sint32 max_video_length;
    Sint32 max_frames;
} SystemHeader;

typedef struct {
    Sint32 codec;
    Sint32 layer;
    Sint32 channels;
    Sint32 sample_rate;
} AudioHeader;

typedef struct {
    Sint32 codec;
    Sint32 bit_rate;
    Sint32 width;
    Sint32 height;
    Sint32 picture_rate;
    Sint32 has_features;
    Sint32 color;
    Sint32 picture_type;
    Sint32 fixed;
    Sint32 fixed_shc;
    Sint32 expand;
    Sint32 group_n;
    Sint32 group_m;
} VideoHeader;

typedef struct {
    Bool valid;
    Sint32 major;
    Sint32 minor;
    Sint32 byte_rate;
    Sint32 header_size;
    Sint32 pack_type;
    Sint32 length_bytes;
    Sint32 pack_size;
    SystemHeader system;
    Sint32 private1_id;
    Sint32 private2_id;
    Sint32 audio_id;
    Sint32 video_id;
    AudioHeader audio;
    VideoHeader video;
    Sint32 raw_size;
    Uint8 raw[2048];
} FileHeader;

typedef struct {
    Sint32 state[3];
    FileHeader header;
} SeekInfo;

typedef struct {
    Uint8 params[0x4c];
    FileHeader header;
    Uint8 middle[0x4dd4];
    SeekInfo *seek;
} Sfd;

typedef Bool Query(Reader *reader, Sint32 *value);
typedef Bool StreamQuery(Reader *reader, Uint8 stream, Sint32 *value);

static struct {
    Reader readers[READERS];
    Uint32 reserved;
} sfh_work;

void UTY_MemcpyByte(Uint8 *dst, const Uint8 *src, Uint32 count);
Sint32 SFMPS_GetConcatCnt(Sfd *sfd);
void SFH_Init(Sint32 count, Reader *readers);
void SFH_Finish(void);
Reader *SFH_Create(const void *data, Sint32 size);
void SFH_Destroy(Reader *reader);
Bool SFH_IsSfdHeader(Reader *reader, Bool *yes);
Bool SFH_IsExistStmId(Reader *reader, Uint8 stream, Bool *yes);
Bool SFH_IsEffFtrInf(Reader *reader, Uint8 stream, Bool *yes);
Bool SFH_AnlyHdrToolVer(Reader *reader, Sint32 *major, Sint32 *minor);
Bool SFH_AnlyElemPicSz(Reader *reader, Uint8 stream, Sint32 *width, Sint32 *height);
Query SFH_AnlyHdrSiz, SFH_AnlyPackType, SFH_AnlyPketSizLen, SFH_AnlyPackSiz, SFH_AnlyByteRate;
Query SFH_AnlyNumElemTot, SFH_AnlyNumElemAud, SFH_AnlyNumElemVid, SFH_AnlyNumElemPrv;
Query SFH_AnlyMaxPlyLenAud, SFH_AnlyMaxPlyLenVid, SFH_AnlyMaxFrmNum;
StreamQuery SFH_AnlyElemCodecAud, SFH_AnlyElemLayer, SFH_AnlyElemChNum, SFH_AnlyElemSmpHz;
StreamQuery SFH_AnlyElemCodecVid, SFH_AnlyElemBitRate, SFH_AnlyElemPicRate;
StreamQuery SFH_AnlyFtrColType, SFH_AnlyFtrPicType, SFH_AnlyFtrFixFlg, SFH_AnlyFtrShcFixFlg;
StreamQuery SFH_AnlyFtrExpand, SFH_AnlyFtrGopN, SFH_AnlyFtrGopM;

static Bool is_private2(const Uint8 *data);
static Sint32 read_long(const Uint8 *data);
static Bool is_sfd_header(const Uint8 *data, Sint32 size);
static Bool store_header(Sfd *sfd, const Uint8 *data, Sint32 size);
static void save_for_seek(Sfd *sfd);
static void copy_header(FileHeader *dst, const FileHeader *src);
static FileHeader *saved_header(Sfd *sfd);
static void process_header(Sfd *sfd);
static void read_header(Reader *reader, FileHeader *header);
static void read_sizes(Reader *reader, FileHeader *header);
static void read_system(Reader *reader, SystemHeader *system);
static Sint32 first_stream(Reader *reader, Sint32 first, Sint32 last);
static void read_audio(Reader *reader, Sint32 stream, AudioHeader *audio);
static void read_video(Reader *reader, Sint32 stream, VideoHeader *video);
static Sint32 ask(Reader *reader, Query *query);
static Sint32 ask_stream(Reader *reader, Uint32 stream, StreamQuery *query);

void SFHDS_Init(void)
{
    SFH_Init(READERS, sfh_work.readers);
}

void SFHDS_Finish(void)
{
    SFH_Finish();
}

void SFHDS_InitFhd(FileHeader *header)
{
    header->valid = FALSE;
    header->major = 0;
    header->minor = 0;
    header->byte_rate = 0;
    header->raw_size = 0;
}

void SFHDS_FinishFhd(FileHeader *header)
{
    header->valid = FALSE;
    header->byte_rate = 0;
    header->raw_size = 0;
}

/* data is the payload. The packet header before it has 6 bytes, or 8 with a wide length field. */
Bool SFHDS_SetHdr(Sfd *sfd, Sint32 channel, const Uint8 *data, Sint32 size, Bool *stored)
{
    *stored = FALSE;
    if (channel != CHANNEL_PRIVATE2) {
        return FALSE;
    }
    data -= PACKET_HEADER_BYTES;
    size += PACKET_HEADER_BYTES;
    if (!is_private2(data)) {
        data -= 2;
        size += 2;
        if (!is_private2(data)) {
            return FALSE;
        }
    }
    size += PACK_HEADER_BYTES;
    data -= PACK_HEADER_BYTES;
    if (!is_sfd_header(data, size)) {
        return FALSE;
    }
    *stored = store_header(sfd, data, size);
    return TRUE;
}

static Bool is_private2(const Uint8 *data)
{
    Sint32 code;

    code = read_long(data);
    return code == PRIVATE2_CODE ? TRUE : FALSE;
}

static Sint32 read_long(const Uint8 *data)
{
    const Uint8 *p;
    register Uint32 value;

    p = data;
    value = *p++;
    value = (value << 8) | *p++;
    value = (value << 8) | *p++;
    value = (value << 8) | *p;
    return value;
}

static Bool is_sfd_header(const Uint8 *data, Sint32 size)
{
    Reader *reader;
    Bool yes;

    reader = SFH_Create(data, size);
    if (reader == NULL) {
        return FALSE;
    }
    if (!SFH_IsSfdHeader(reader, &yes)) {
        yes = FALSE;
    }
    SFH_Destroy(reader);
    return yes;
}

static Bool store_header(Sfd *sfd, const Uint8 *data, Sint32 size)
{
    FileHeader *header;
    const Uint8 *src;

    header = &sfd->header;
    if (header->valid) {
        return FALSE;
    }
    size = size < (Sint32)sizeof(header->raw) ? size : (Sint32)sizeof(header->raw);
    src = data;
    UTY_MemcpyByte(header->raw, src, size);
    header->raw_size = size;
    process_header(sfd);
    save_for_seek(sfd);
    return TRUE;
}

static void save_for_seek(Sfd *sfd)
{
    FileHeader *saved;

    if ((saved = saved_header(sfd)) != NULL) {
        copy_header(saved, &sfd->header);
    }
}

static void copy_header(FileHeader *dst, const FileHeader *src)
{
    *dst = *src;
}

void SFHDS_ReprocessHdr(Sfd *sfd)
{
    FileHeader *saved;

    if ((saved = saved_header(sfd)) != NULL) {
        copy_header(&sfd->header, saved);
        process_header(sfd);
    }
}

/* Seek information describes only the first of the joined files. */
static FileHeader *saved_header(Sfd *sfd)
{
    if (sfd->seek == NULL) {
        return NULL;
    }
    if (SFMPS_GetConcatCnt(sfd) > 0) {
        return NULL;
    }
    return &sfd->seek->header;
}

static void process_header(Sfd *sfd)
{
    FileHeader *header;
    Reader *reader;

    header = &sfd->header;
    reader = SFH_Create(header->raw, header->raw_size);
    if (reader != NULL) {
        read_header(reader, header);
        SFH_Destroy(reader);
    }
}

static void read_header(Reader *reader, FileHeader *header)
{
    Sint32 rate;
    Sint32 major;
    Sint32 minor;
    Bool yes;
    Sint32 version;

    if (!SFH_IsSfdHeader(reader, &yes)) {
        yes = FALSE;
    }
    if (!yes) {
        return;
    }
    if (!SFH_AnlyHdrToolVer(reader, &major, &minor)) {
        major = 0;
        minor = 0;
    }
    header->major = major;
    header->minor = minor;
    version = VERSION(header->major, header->minor);
    if (!SFH_AnlyByteRate(reader, &rate)) {
        rate = 0;
    }
    /* The rate from older tools is marked as not exact by its sign. */
    if (version < VERSION(1, 10)) {
        rate = -rate;
    }
    header->byte_rate = rate;
    read_sizes(reader, header);
    read_system(reader, &header->system);
    header->private1_id = first_stream(reader, 0xbd, 0xbd);
    header->private2_id = first_stream(reader, 0xbf, 0xbf);
    header->audio_id = first_stream(reader, 0xc0, 0xdf);
    header->video_id = first_stream(reader, 0xe0, 0xef);
    read_audio(reader, header->audio_id, &header->audio);
    read_video(reader, header->video_id, &header->video);
    header->valid = TRUE;
}

static void read_sizes(Reader *reader, FileHeader *header)
{
    header->header_size = ask(reader, SFH_AnlyHdrSiz);
    header->pack_type = ask(reader, SFH_AnlyPackType);
    header->length_bytes = ask(reader, SFH_AnlyPketSizLen);
    if (header->length_bytes == UNKNOWN) {
        header->length_bytes = 2;
    }
    header->pack_size = ask(reader, SFH_AnlyPackSiz);
}

static void read_system(Reader *reader, SystemHeader *system)
{
    system->elements = ask(reader, SFH_AnlyNumElemTot);
    system->audio = ask(reader, SFH_AnlyNumElemAud);
    system->video = ask(reader, SFH_AnlyNumElemVid);
    system->private_streams = ask(reader, SFH_AnlyNumElemPrv);
    system->max_audio_length = ask(reader, SFH_AnlyMaxPlyLenAud);
    system->max_video_length = ask(reader, SFH_AnlyMaxPlyLenVid);
    system->max_frames = ask(reader, SFH_AnlyMaxFrmNum);
}

static Sint32 first_stream(Reader *reader, Sint32 first, Sint32 last)
{
    Sint32 stream;
    Bool yes;

    for (stream = first; stream <= last; stream++) {
        if (!SFH_IsExistStmId(reader, stream, &yes)) {
            continue;
        }
        if (yes) {
            return stream;
        }
    }
    return NO_STREAM;
}

static void read_audio(Reader *reader, Sint32 stream, AudioHeader *audio)
{
    if (stream == NO_STREAM) {
        return;
    }
    audio->codec = ask_stream(reader, stream, SFH_AnlyElemCodecAud);
    audio->layer = ask_stream(reader, stream, SFH_AnlyElemLayer);
    audio->channels = ask_stream(reader, stream, SFH_AnlyElemChNum);
    audio->sample_rate = ask_stream(reader, stream, SFH_AnlyElemSmpHz);
}

static void read_video(Reader *reader, Sint32 stream, VideoHeader *video)
{
    Bool yes;

    video->codec = ask_stream(reader, stream, SFH_AnlyElemCodecVid);
    video->bit_rate = ask_stream(reader, stream, SFH_AnlyElemBitRate);
    if (!SFH_AnlyElemPicSz(reader, stream, &video->width, &video->height)) {
        video->width = UNKNOWN;
        video->height = UNKNOWN;
    }
    video->picture_rate = ask_stream(reader, stream, SFH_AnlyElemPicRate);
    if (!SFH_IsEffFtrInf(reader, stream, &yes)) {
        yes = FALSE;
    }
    video->has_features = yes != 0 ? TRUE : FALSE;
    if (yes != 0) {
        video->color = ask_stream(reader, stream, SFH_AnlyFtrColType);
        video->picture_type = ask_stream(reader, stream, SFH_AnlyFtrPicType);
        video->fixed = ask_stream(reader, stream, SFH_AnlyFtrFixFlg);
        video->fixed_shc = ask_stream(reader, stream, SFH_AnlyFtrShcFixFlg);
        video->expand = ask_stream(reader, stream, SFH_AnlyFtrExpand);
        video->group_n = ask_stream(reader, stream, SFH_AnlyFtrGopN);
        video->group_m = ask_stream(reader, stream, SFH_AnlyFtrGopM);
    }
}

static Sint32 ask(Reader *reader, Query *query)
{
    Sint32 value;

    if (!query(reader, &value)) {
        return UNKNOWN;
    }
    return value;
}

static Sint32 ask_stream(Reader *reader, Uint32 stream, StreamQuery *query)
{
    Sint32 value;

    if (!query(reader, stream, &value)) {
        return UNKNOWN;
    }
    return value;
}

Sint32 SFHDS_GetPketLenField(void)
{
    return 2;
}

Sint32 SFHDS_GetMuxVerNum(Sfd *sfd)
{
    FileHeader *header;

    header = &sfd->header;
    if (!header->valid) {
        return 0;
    }
    return VERSION(header->major, header->minor);
}

Sint32 SFHDS_GetColType(Sfd *sfd)
{
    FileHeader *header;
    VideoHeader *video;

    header = &sfd->header;
    video = &header->video;
    if (!header->valid) {
        return UNKNOWN;
    }
    if (!video->has_features) {
        return UNKNOWN;
    }
    return video->color;
}
