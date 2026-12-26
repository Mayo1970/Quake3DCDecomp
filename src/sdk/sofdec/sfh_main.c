/* CRI SFH: reads the header that the Sofdec tools put in the first private packet of a movie. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define ELEMENTS 26
#define VERSION(major, minor) ((major) * 100 + (minor))
#define OLD_VERSION VERSION(1, 7)
#define NEW_VERSION VERSION(1, 10)
#define MPEG_AUDIO 1
#define MAX_GROUP 63
#define UNKNOWN (-1)
#define DIGIT 4

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

enum { WRONG = -1, FREE, OPEN, CHECKED };
enum { ID_PRIVATE_1 = 0xbd, ID_PRIVATE_2 = 0xbf, ID_AUDIO = 0xc0, ID_AUDIO_LAST = 0xdf, ID_VIDEO, ID_VIDEO_LAST = 0xef };

typedef struct {
    char file_name[12];
    char time_stamp[12];
    Uint8 id;
    Uint8 codec;
    union {
        struct {
            Uint8 layer;
            Uint8 channels;
        } audio;
        Uint16 bit_rate;
    } format;
    union {
        Sint32 rate;
        struct {
            Uint8 size[3];
            Uint8 picture_rate;
        } video;
    } media;
    Uint8 feature_version;
    Uint8 color;
    Uint8 picture_type;
    struct {
        Uint8 fixed : 1;
        Uint8 reserved_1 : 3;
        Uint8 fixed_header : 1;
        Uint8 reserved_2 : 3;
    } flags;
    Uint8 expand;
    Uint8 group_n;
    Uint8 group_m;
    Uint8 reserved[25];
} Element;

typedef struct {
    char name[12];
    char time_stamp[12];
} FileInfo;

typedef struct {
    char text[32];
} ToolInfo;

typedef struct {
    char text[64];
} Comment;

typedef struct {
    Sint32 header_size;
    Uint8 pack_type;
    Uint8 reserved_1[3];
    Sint16 length_size;
    Uint8 reserved_2[2];
    Sint32 pack_size;
} MuxInfo;

typedef struct {
    Uint8 count;
    Uint8 audios;
    Uint8 videos;
    Uint8 privates;
    Sint32 byte_rate;
    Sint32 max_audio_length;
    Sint32 max_video_length;
    Sint32 max_frames;
} StreamInfo;

typedef struct {
    Uint8 reserved_1[32];
    char mark[24];
    Uint8 reserved_2[8];
    FileInfo file;
    Uint8 reserved_3[8];
    ToolInfo tool;
    MuxInfo mux;
    Uint8 reserved_4[32];
    StreamInfo streams;
    Uint8 reserved_5[28];
    Comment comment;
    Uint8 reserved_6[96];
    Element elements[ELEMENTS];
} Header;

typedef struct {
    Sint32 status;
    const Header *header;
    Uint32 size;
    Sint32 version;
} Sfh;

typedef struct {
    Sint32 count;
    Sint32 used;
    Sfh *handles;
} Pool;

int memcmp(const void *a, const void *b, unsigned long size);
void *memcpy(void *dst, const void *src, unsigned long size);
void *memset(void *dst, int value, unsigned long size);
char *strpbrk(const char *text, const char *accept);
extern unsigned char _ctype[];
Bool SFH_AnlyHdrToolVer(Sfh *sfh, Sint32 *major, Sint32 *minor);
static void clear_pool(Pool *pool);
static void init_pool(Pool *pool, Sint32 count, Sfh *handles);
static void clear_handle(Sfh *sfh);
static void open_handle(Sfh *sfh, const Header *header, Uint32 size);
static void clear_handles(Sint32 count, Sfh *handles);
static Bool is_free(const Sfh *sfh);
static Bool is_readable(const Sfh *sfh);
static Bool is_checked(const Sfh *sfh);
static const Element *find_element(const Header *header, Sint32 id);
static Bool parse_version(char *text, Sint32 *major, Sint32 *minor);
static char *parse_number(char *text, Sint32 *out);
static const Element *get_element(Sfh *sfh, Sint32 id);
static Sint32 get_picture_rate(Sint32 code);
static Bool has_audio_features(Sint32 id, const Element *element);
static Bool has_video_features(Sint32 id, const Element *element);
static Sint32 get_stream_kind(Sint32 id);

static const char version_text[] = "SFH Version 1.06 1999-10-08";
static const char copyright_text[] = "Copyright (c) 1999 CRI     ";
const char SFH_sbver_str[] = "\r\nCRI SFH  Ver.1.06 Build:Oct 08 1999 19:24:14\r\n";
static const char *build_text;
static Pool sfh_pool;

const char *SFH_GetSbverStr(void)
{
    return SFH_sbver_str;
}

void SFH_Init(Sint32 count, Sfh *handles)
{
    build_text = SFH_GetSbverStr();
    clear_handles(count, handles);
    init_pool(&sfh_pool, count, handles);
}

void SFH_Finish(void)
{
    clear_pool(&sfh_pool);
}

Sfh *SFH_Create(const void *data, Sint32 size)
{
    Sfh *handles;
    Sfh *sfh;
    Sint32 used;
    Sint32 count;
    Sint32 i;

    count = sfh_pool.count;
    used = sfh_pool.used;
    handles = sfh_pool.handles;
    if (used >= count) {
        return NULL;
    }
    for (i = 0; i < count; i++) {
        sfh = &handles[i];
        if (is_free(sfh)) {
            break;
        }
    }
    open_handle(sfh, data, size);
    sfh_pool.used++;
    return sfh;
}

void SFH_Destroy(Sfh *sfh)
{
    clear_handle(sfh);
    sfh_pool.used--;
}

static void clear_pool(Pool *pool)
{
    pool->count = 0;
    pool->used = 0;
    pool->handles = NULL;
}

static void init_pool(Pool *pool, Sint32 count, Sfh *handles)
{
    pool->count = count;
    pool->used = 0;
    pool->handles = handles;
}

static void clear_handle(Sfh *sfh)
{
    sfh->status = FREE;
    sfh->header = NULL;
    sfh->size = 0;
    sfh->version = 0;
}

static void open_handle(Sfh *sfh, const Header *header, Uint32 size)
{
    sfh->status = OPEN;
    sfh->header = header;
    sfh->size = size;
}

static void clear_handles(Sint32 count, Sfh *handles)
{
    Sint32 i;

    for (i = 0; i < count; i++) {
        clear_handle(&handles[i]);
    }
}

static Bool is_free(const Sfh *sfh)
{
    Bool result = sfh->status == FREE ? TRUE : FALSE;

    return result;
}

static Bool is_readable(const Sfh *sfh)
{
    if (!is_checked(sfh)) {
        return FALSE;
    }
    if (sfh->version != OLD_VERSION && sfh->version < NEW_VERSION) {
        return FALSE;
    }
    return TRUE;
}

static Bool is_checked(const Sfh *sfh)
{
    switch (sfh->status) {
    case WRONG:
    case FREE:
    case OPEN:
        return FALSE;
    }
    return TRUE;
}

Bool SFH_IsSfdHeader(Sfh *sfh, Bool *result)
{
    Sfh *self;
    Sint32 major;
    Sint32 minor;
    Bool ok;
    Sint32 version;
    const char *mark;

    *result = FALSE;
    self = sfh;
    mark = (const char *)self->header + sizeof(self->header->reserved_1);
    if (is_free(self) == TRUE) {
        return FALSE;
    }
    if (self->size < sizeof(Header)) {
        self->status = WRONG;
        return FALSE;
    }
    if (memcmp(mark, "SofdecStream            ", sizeof(self->header->mark)) != 0) {
        self->status = WRONG;
        return FALSE;
    }
    self->status = CHECKED;
    ok = SFH_AnlyHdrToolVer(sfh, &major, &minor);
    if (!ok) {
        return FALSE;
    }
    version = VERSION(major, minor);
    self->version = version;
    *result = TRUE;
    return TRUE;
}

Bool SFH_IsExistStmId(Sfh *sfh, Uint8 id, Bool *result)
{
    const Header *header;
    const Element *element;

    *result = FALSE;
    header = sfh->header;
    if (!is_readable(sfh)) {
        return FALSE;
    }
    element = find_element(header, id);
    if (element != NULL) {
        *result = TRUE;
    } else {
        *result = FALSE;
    }
    return TRUE;
}

Bool SFH_IsEffFtrInf(Sfh *sfh, Uint8 id, Bool *result)
{
    Sfh *self = sfh;
    const Element *element;
    Sint32 version = self->version;

    if (version < NEW_VERSION) {
        return FALSE;
    }
    switch (get_stream_kind(id)) {
    case ID_AUDIO:
        element = get_element(sfh, id);
        if (element == NULL) {
            return FALSE;
        }
        *result = has_audio_features(id, element);
        break;
    case ID_VIDEO:
        element = get_element(sfh, id);
        if (element == NULL) {
            return FALSE;
        }
        *result = has_video_features(id, element);
        break;
    default:
        return FALSE;
    }
    return TRUE;
}

static const Element *find_element(const Header *header, Sint32 id)
{
    const Element *element;
    const Element *found;
    Sint32 i;
    Uint8 element_id;

    for (i = 0; i < ELEMENTS; i++) {
        element = &header->elements[i];
        element_id = element->id;
        if (element_id == id) {
            found = element;
            break;
        }
    }
    if (i == ELEMENTS) {
        found = NULL;
    }
    return found;
}

/* The texts in the header have no terminator, so out needs room for one more character. */
#define GET_TEXT(name, type, part, field, check) \
Bool name(Sfh *sfh, char *out) \
{ \
    const Header *header = sfh->header; \
    const type *info = &header->part; \
 \
    if (!check(sfh)) { \
        return FALSE; \
    } \
    memset(out, 0, sizeof(info->field) + 1); \
    memcpy(out, info->field, sizeof(info->field)); \
    return TRUE; \
}

#define GET_VALUE(name, type, part, field) \
Bool name(Sfh *sfh, Sint32 *out) \
{ \
    const Header *header = sfh->header; \
    const type *info = &header->part; \
 \
    if (!is_readable(sfh)) { \
        return FALSE; \
    } \
    *out = info->field; \
    return TRUE; \
}

GET_TEXT(SFH_AnlySfdFname, FileInfo, file, name, is_readable)
GET_TEXT(SFH_AnlySfdTimStmp, FileInfo, file, time_stamp, is_readable)
GET_TEXT(SFH_AnlyHdrToolInf, ToolInfo, tool, text, is_checked)

Bool SFH_AnlyHdrToolVer(Sfh *sfh, Sint32 *major, Sint32 *minor)
{
    char text[sizeof(ToolInfo) + 1];
    Bool ok = SFH_AnlyHdrToolInf(sfh, text);

    if (!ok) {
        return FALSE;
    }
    ok = parse_version(text, major, minor);
    if (!ok) {
        return FALSE;
    }
    return TRUE;
}

GET_TEXT(SFH_AnalyHdrComment, Comment, comment, text, is_readable)
GET_VALUE(SFH_AnlyHdrSiz, MuxInfo, mux, header_size)
GET_VALUE(SFH_AnlyPackType, MuxInfo, mux, pack_type)
GET_VALUE(SFH_AnlyPketSizLen, MuxInfo, mux, length_size)
GET_VALUE(SFH_AnlyPackSiz, MuxInfo, mux, pack_size)

/* Original bug: strpbrk finds the first of the characters V, e, r and period, not the text "Ver.". */
static Bool parse_version(char *text, Sint32 *major, Sint32 *minor)
{
    char *number;

    number = strpbrk(text, "Ver.");
    if (number == NULL) {
        return FALSE;
    }
    number += 4;
    number = parse_number(number, major);
    number++;
    parse_number(number, minor);
    return TRUE;
}

static char *parse_number(char *text, Sint32 *out)
{
    Sint32 value;
    Sint32 c;
    char *p = text;

    for (value = 0;; value = (value * 10) + c - '0', p++) {
        c = *p;
        if (c == '.' || c == ' ' || c == '\0') {
            break;
        }
        if (!(_ctype[(Uint8)c] & DIGIT)) {
            break;
        }
    }
    *out = value;
    return p;
}

GET_VALUE(SFH_AnlyNumElemTot, StreamInfo, streams, count)
GET_VALUE(SFH_AnlyNumElemAud, StreamInfo, streams, audios)
GET_VALUE(SFH_AnlyNumElemVid, StreamInfo, streams, videos)
GET_VALUE(SFH_AnlyNumElemPrv, StreamInfo, streams, privates)

Bool SFH_AnlyByteRate(Sfh *sfh, Sint32 *out)
{
    const Header *header = sfh->header;
    const StreamInfo *info = &header->streams;
    Sint32 version;

    if (!is_readable(sfh)) {
        return FALSE;
    }
    version = sfh->version;
    if (version < NEW_VERSION) {
        return FALSE;
    }
    *out = info->byte_rate;
    return TRUE;
}

GET_VALUE(SFH_AnlyMaxPlyLenAud, StreamInfo, streams, max_audio_length)
GET_VALUE(SFH_AnlyMaxPlyLenVid, StreamInfo, streams, max_video_length)
GET_VALUE(SFH_AnlyMaxFrmNum, StreamInfo, streams, max_frames)

#define GET_ELEMENT_TEXT(name, field) \
Bool name(Sfh *sfh, Uint8 id, char *out) \
{ \
    const Element *element = get_element(sfh, id); \
 \
    if (element == NULL) { \
        return FALSE; \
    } \
    memset(out, 0, sizeof(element->field) + 1); \
    memcpy(out, element->field, sizeof(element->field)); \
    return TRUE; \
}

#define GET_ELEMENT_VALUE(name, check, value) \
Bool name(Sfh *sfh, Uint8 id, Sint32 *out) \
{ \
    const Element *element = get_element(sfh, id); \
 \
    if (element == NULL || !(check)) { \
        return FALSE; \
    } \
    *out = value; \
    return TRUE; \
}

#define IS_AUDIO (get_stream_kind(id) == ID_AUDIO)
#define IS_VIDEO (get_stream_kind(id) == ID_VIDEO)
#define HAS_FEATURES has_video_features(id, element)

GET_ELEMENT_TEXT(SFH_AnlyElemFname, file_name)
GET_ELEMENT_TEXT(SFH_AnlyElemTimStmp, time_stamp)

static const Element *get_element(Sfh *sfh, Sint32 id)
{
    const Header *header = sfh->header;
    const Element *element;

    if (!is_readable(sfh)) {
        return NULL;
    }
    element = find_element(header, id);
    return element;
}

GET_ELEMENT_VALUE(SFH_AnlyElemCodecAud, IS_AUDIO, element->codec)
GET_ELEMENT_VALUE(SFH_AnlyElemLayer, IS_AUDIO && element->codec == MPEG_AUDIO, element->format.audio.layer)
GET_ELEMENT_VALUE(SFH_AnlyElemChNum, IS_AUDIO, element->format.audio.channels)
GET_ELEMENT_VALUE(SFH_AnlyElemSmpHz, IS_AUDIO, element->media.rate)
GET_ELEMENT_VALUE(SFH_AnlyElemCodecVid, IS_VIDEO, element->codec)
GET_ELEMENT_VALUE(SFH_AnlyElemBitRate, IS_VIDEO, (element->format.bit_rate * 400))

/* The width and the height have 12 bits each. */
Bool SFH_AnlyElemPicSz(Sfh *sfh, Uint8 id, Sint32 *width, Sint32 *height)
{
    const Element *element = get_element(sfh, id);
    const Uint8 *size;

    if (element == NULL || !IS_VIDEO) {
        return FALSE;
    }
    size = element->media.video.size;
    *width = size[0];
    *width = (*width << 4) | ((size[1] >> 4) & 15);
    *width = *width & 0xfff;
    *height = size[1];
    *height = (*height << 8) | size[2];
    *height = *height & 0xfff;
    return TRUE;
}

GET_ELEMENT_VALUE(SFH_AnlyElemPicRate, IS_VIDEO, get_picture_rate(element->media.video.picture_rate))
GET_ELEMENT_VALUE(SFH_AnlyFtrColType, HAS_FEATURES, element->color)
GET_ELEMENT_VALUE(SFH_AnlyFtrPicType, HAS_FEATURES, element->picture_type)
GET_ELEMENT_VALUE(SFH_AnlyFtrFixFlg, HAS_FEATURES, element->flags.fixed)
GET_ELEMENT_VALUE(SFH_AnlyFtrShcFixFlg, HAS_FEATURES, element->flags.fixed_header)
GET_ELEMENT_VALUE(SFH_AnlyFtrExpand, HAS_FEATURES, element->expand)

#define GET_GROUP(name, field) \
Bool name(Sfh *sfh, Uint8 id, Sint32 *out) \
{ \
    const Element *element = get_element(sfh, id); \
 \
    if (element == NULL || !HAS_FEATURES) { \
        return FALSE; \
    } \
    *out = element->field; \
    if (*out > MAX_GROUP) { \
        *out = UNKNOWN; \
    } \
    return TRUE; \
}

GET_GROUP(SFH_AnlyFtrGopN, group_n)
GET_GROUP(SFH_AnlyFtrGopM, group_m)

/* By the picture rate code of MPEG-1, in pictures for 1000 seconds. */
static Sint32 get_picture_rate(Sint32 code)
{
    Sint32 rate;

    switch (code) {
    case 1:
        rate = 23976;
        break;
    case 2:
        rate = 24000;
        break;
    case 3:
        rate = 25000;
        break;
    case 4:
        rate = 29970;
        break;
    case 5:
        rate = 30000;
        break;
    case 6:
        rate = 50000;
        break;
    case 7:
        rate = 59940;
        break;
    case 8:
        rate = 60000;
        break;
    default:
        rate = 0;
        break;
    }
    return rate;
}

#define HAS_KIND_FEATURES(name, kind) \
static Bool name(Sint32 id, const Element *element) \
{ \
    if (get_stream_kind(id) != kind) { \
        return FALSE; \
    } \
    if (element->feature_version > 1) { \
        return FALSE; \
    } \
    if (element->feature_version == 0) { \
        return FALSE; \
    } \
    return TRUE; \
}

HAS_KIND_FEATURES(has_audio_features, ID_AUDIO)
HAS_KIND_FEATURES(has_video_features, ID_VIDEO)

static Sint32 get_stream_kind(Sint32 id)
{
    if (id >= ID_AUDIO && id <= ID_AUDIO_LAST) {
        return ID_AUDIO;
    }
    if (id >= ID_VIDEO && id <= ID_VIDEO_LAST) {
        return ID_VIDEO;
    }
    if (id == ID_PRIVATE_1 || id == ID_PRIVATE_2) {
        return ID_PRIVATE_1;
    }
    return 0;
}
