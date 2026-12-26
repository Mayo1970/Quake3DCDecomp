/* CRI SFD: buffers between the playback stages: byte rings, frame queues, sample rings and user outputs. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define NO_STAGE 9
#define OP_GET_READ 11
#define OP_ADD_READ 12
#define FRAMES 16
#define CHANNELS 3
/* Space behind a ring, so that an element that wraps can be read in one piece. */
#define VIDEO_MARGIN 0x28000
#define AUDIO_MARGIN 0x800
#define ERR_NO_MEMORY ((Sint32)0xff000401)
#define ERR_CLOSED ((Sint32)0xff000403)
#define ERR_OVERFLOW ((Sint32)0xff000404)
#define ERR_UNDERFLOW ((Sint32)0xff000405)
#define ERR_PCM_OVERFLOW ((Sint32)0xff000406)
#define ERR_PCM_UNDERFLOW ((Sint32)0xff000407)
#define SAMPLE(bits, base, i) ((bits) <= 8 ? (base) + (i) : (char *)((Sint16 *)(base) + (i)))
#define NO_SAMPLE(bits) ((bits) <= 8 ? (char *)0 : (char *)0)

typedef unsigned char Uint8;
typedef short Sint16;
typedef long Sint32;
typedef Sint32 Bool;

enum { RING, FRAME_QUEUE, PCM_RING, USER_OUTPUTS };
enum { SYSTEM_RING, VIDEO_RING, AUDIO_RING, VIDEO_FRAMES, AUDIO_PCM, POST_FRAMES, POST_PCM, USER, BUFFERS };

typedef struct Sfd Sfd;

typedef struct {
    char *data;
    Sint32 size;
} Span;

typedef struct {
    Span first;
    Span second;
    Bool closed;
    Sint32 written;
    Sint32 taken;
} RingInfo;

typedef struct {
    char *data;
    Sint32 size;
    char *end;
    Sint32 margin;
    char *write;
    char *read;
    char *delimiter;
    char *scan;
    char *margin_end;
    Sint32 copied;
    Sint32 written;
    Sint32 taken;
    Sint32 fill;
    Bool closed;
} Ring;

typedef struct {
    Sint32 held;
    Sint32 frame[12];
} FrameSlot;

typedef struct {
    char *data;
    Sint32 size;
    Sint32 reserved[2];
    FrameSlot slots[FRAMES];
} FrameQueue;

typedef struct {
    Sint32 rate;
    Sint32 bits;
    Sint32 channels;
    Sint32 count[2];
    char *first[2];
    char *second[2];
    Sint32 written;
    Sint32 taken;
} PcmInfo;

typedef struct {
    char *data;
    Sint32 size;
    Sint32 rate;
    Sint32 bits;
    Sint32 channels;
    char *left;
    char *right;
    Sint32 samples;
    Sint32 write;
    Sint32 read;
    Sint32 written;
    Sint32 taken;
} PcmRing;

typedef struct {
    void *sj;
    void (*notify)(Sfd *sfd, Sint32 arg);
} Output;

typedef struct {
    Output channels[CHANNELS];
} Outputs;

typedef struct {
    Sint32 kind;
    Bool has_memory;
    Bool prepared;
    Bool ended;
    union {
        Ring ring;
        FrameQueue frames;
        PcmRing pcm;
        Outputs outputs;
    } data;
    Sint32 writer;
    Sint32 reader;
} Buffer;

typedef struct {
    Buffer buffers[BUFFERS];
} BufferTable;

typedef struct {
    void *stages;
    char *work;
    Sint32 sizes[BUFFERS];
    Sint32 read_unit;
} CreateParams;

struct Sfd {
    Uint8 head[0xc34];
    BufferTable buffers;
};

Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
void SFLIB_LockCs(Sint32 *mask);
void SFLIB_UnlockCs(const Sint32 *mask);
Sint32 SFTRN_CallTrtTrif(Sfd *sfd, Sint32 stage, Sint32 op, Sint32 arg1, Sint32 arg2);
static void split_work(char **areas, const Sint32 *sizes, char *work);
static void init_ring(Buffer *buf, char **areas, const Sint32 *sizes, Sint32 index, Sint32 margin);
static void init_frames(Buffer *buf, char **areas, const Sint32 *sizes, Sint32 index);
static void init_pcm(Buffer *buf, char **areas, const Sint32 *sizes, Sint32 index);
static void init_user(Buffer *buf, char **areas, const Sint32 *sizes, Sint32 index);
static void init_outputs(Outputs *outputs);
static void ring_state(const Ring *ring, char **read, Sint32 *taken, char **write, Sint32 *written, Sint32 *fill);

void SFBUF_Init(Sint32 *work)
{
    (void)work;
}

void SFBUF_Finish(Sint32 *work)
{
    (void)work;
}

void SFBUF_InitHn(Sfd *sfd, BufferTable *table, CreateParams *params)
{
    Buffer *buf;
    Sint32 *sizes;
    Sint32 margin;
    char *areas[BUFFERS];

    (void)sfd;
    buf = table->buffers;
    sizes = params->sizes;
    split_work(areas, sizes, params->work);
    margin = sizes[SYSTEM_RING] % params->read_unit;
    init_ring(buf, areas, sizes, SYSTEM_RING, margin);
    init_ring(buf, areas, sizes, VIDEO_RING, VIDEO_MARGIN);
    init_ring(buf, areas, sizes, AUDIO_RING, AUDIO_MARGIN);
    init_frames(buf, areas, sizes, VIDEO_FRAMES);
    init_pcm(buf, areas, sizes, AUDIO_PCM);
    init_frames(buf, areas, sizes, POST_FRAMES);
    init_pcm(buf, areas, sizes, POST_PCM);
    init_user(buf, areas, sizes, USER);
}

static void split_work(char **areas, const Sint32 *sizes, char *work)
{
    Sint32 i;
    char *p;

    p = work;
    for (i = 0; i < BUFFERS; i++) {
        areas[i] = p;
        p += sizes[i];
    }
}

static void init_ring(Buffer *buf, char **areas, const Sint32 *sizes, Sint32 index, Sint32 margin)
{
    Ring *ring;
    Bool has_memory;

    buf += index;
    areas += index;
    sizes += index;
    ring = &buf->data.ring;
    if (*sizes == 0) {
        margin = 0;
        has_memory = FALSE;
    } else {
        has_memory = TRUE;
    }
    buf->kind = RING;
    buf->has_memory = has_memory;
    buf->prepared = FALSE;
    buf->ended = FALSE;
    buf->writer = NO_STAGE;
    buf->reader = NO_STAGE;
    ring->data = *areas;
    ring->size = *sizes - margin;
    ring->end = ring->data + ring->size;
    ring->margin = margin;
    ring->write = ring->data;
    ring->read = ring->data;
    ring->delimiter = NULL;
    ring->scan = NULL;
    ring->margin_end = NULL;
    ring->copied = 0;
    ring->written = 0;
    ring->taken = 0;
    ring->fill = 0;
    ring->closed = FALSE;
}

static void init_frames(Buffer *buf, char **areas, const Sint32 *sizes, Sint32 index)
{
    FrameQueue *frames;
    Bool has_memory;
    Sint32 i;

    buf += index;
    areas += index;
    sizes += index;
    if (*sizes == 0) {
        has_memory = FALSE;
    } else {
        has_memory = TRUE;
    }
    frames = &buf->data.frames;
    buf->kind = FRAME_QUEUE;
    buf->has_memory = has_memory;
    buf->prepared = FALSE;
    buf->ended = FALSE;
    buf->writer = NO_STAGE;
    buf->reader = NO_STAGE;
    frames->data = *areas;
    frames->size = *sizes;
    frames->reserved[0] = 0;
    frames->reserved[1] = 0;
    i = 0;
    do {
        frames->slots[i].held = FALSE;
    } while (++i < FRAMES);
}

static void init_pcm(Buffer *buf, char **areas, const Sint32 *sizes, Sint32 index)
{
    PcmRing *pcm;
    Bool has_memory;

    buf += index;
    areas += index;
    sizes += index;
    if (*sizes == 0) {
        has_memory = FALSE;
    } else {
        has_memory = TRUE;
    }
    pcm = &buf->data.pcm;
    buf->kind = PCM_RING;
    buf->has_memory = has_memory;
    buf->prepared = FALSE;
    buf->ended = FALSE;
    buf->writer = NO_STAGE;
    buf->reader = NO_STAGE;
    pcm->data = *areas;
    pcm->size = *sizes;
    pcm->rate = 0;
    pcm->bits = 0;
    pcm->channels = 0;
    pcm->left = NULL;
    pcm->right = NULL;
    pcm->samples = 0;
    pcm->write = 0;
    pcm->read = 0;
    pcm->written = 0;
    pcm->taken = 0;
}

/* Splits the sample memory between the channels when the format is known. */
void SFBUF_FixAringBuf(Sfd *sfd, Sint32 index, Sint32 bits, Sint32 channels, Sint32 rate)
{
    BufferTable *table;
    Buffer *buf;
    PcmRing *pcm;
    char *data;
    Sint32 channel_bytes;
    Sint32 sample_bytes;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    pcm = &buf->data.pcm;
    data = pcm->data;
    channel_bytes = pcm->size;
    if (channels > 1) {
        channel_bytes /= channels;
    }
    sample_bytes = (bits + 7) / 8;
    pcm->bits = bits;
    pcm->channels = channels;
    pcm->rate = rate;
    pcm->left = data;
    pcm->right = data + channel_bytes;
    pcm->samples = channel_bytes / sample_bytes;
}

static void init_user(Buffer *buf, char **areas, const Sint32 *sizes, Sint32 index)
{
    Outputs *outputs;

    (void)areas;
    (void)sizes;
    buf += index;
    outputs = &buf->data.outputs;
    buf->kind = USER_OUTPUTS;
    buf->has_memory = TRUE;
    buf->prepared = FALSE;
    buf->ended = FALSE;
    buf->writer = NO_STAGE;
    buf->reader = NO_STAGE;
    init_outputs(outputs);
    return;  /* Keeps SHC from making the call a jump. */
}

static void init_outputs(Outputs *outputs)
{
    Sint32 i;
    Output *output;

    for (i = 0; i < CHANNELS; i++) {
        output = &outputs->channels[i];
        output->sj = NULL;
        output->notify = NULL;
    }
}

void SFBUF_SetUoch(Sfd *sfd, Sint32 index, Sint32 channel, const Output *source)
{
    BufferTable *table;
    Buffer *buf;
    Outputs *outputs;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    outputs = &buf->data.outputs;
    outputs->channels[channel] = *source;
}

void SFBUF_GetUoch(Sfd *sfd, Sint32 index, Sint32 channel, Output *out)
{
    BufferTable *table;
    Buffer *buf;
    Outputs *outputs;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    outputs = &buf->data.outputs;
    *out = outputs->channels[channel];
}

Sint32 SFBUF_RingGetWrite(Sfd *sfd, Sint32 index, RingInfo *out)
{
    BufferTable *table;
    Buffer *buf;
    Ring *ring;
    char *write;
    char *read;
    Sint32 taken;
    Sint32 written;
    Sint32 fill;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
        return SFLIB_SetErr(sfd, ERR_NO_MEMORY);
    }
    ring = &buf->data.ring;
    ring_state(ring, &read, &taken, &write, &written, &fill);
    if (fill >= ring->size) {
        out->first.data = write;
        out->first.size = 0;
        out->second.data = write;
        out->second.size = 0;
    } else if (write < read) {
        out->first.data = write;
        out->first.size = read - write;
        out->second.data = write;
        out->second.size = 0;
    } else {
        out->first.data = write;
        out->first.size = ring->end - write;
        out->second.data = ring->data;
        out->second.size = read - ring->data;
    }
    out->closed = ring->closed;
    out->written = written;
    out->taken = taken;
    return 0;
}

Sint32 SFBUF_RingAddWrite(Sfd *sfd, Sint32 index, Sint32 bytes, Sint32 written)
{
    BufferTable *table;
    Buffer *buf;
    Ring *ring;
    Sint32 mask;
    Sint32 err;

    (void)written;
    err = 0;
    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
        return SFLIB_SetErr(sfd, ERR_NO_MEMORY);
    }
    ring = &buf->data.ring;
    if (ring->closed) {
        return SFLIB_SetErr(sfd, ERR_CLOSED);
    }
    SFLIB_LockCs(&mask);
    ring->write += bytes;
    if (ring->write >= ring->end) {
        ring->write -= ring->size;
    }
    ring->fill += bytes;
    if (ring->fill > ring->size) {
        err = SFLIB_SetErr(sfd, ERR_OVERFLOW);
    }
    ring->written += bytes;
    SFLIB_UnlockCs(&mask);
    return err;
}

Sint32 SFBUF_RingGetRead(Sfd *sfd, Sint32 index, RingInfo *out)
{
    BufferTable *table;
    Buffer *buf;
    Ring *ring;
    char *read;
    char *write;
    Sint32 taken;
    Sint32 written;
    Sint32 fill;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
        return SFLIB_SetErr(sfd, ERR_NO_MEMORY);
    }
    ring = &buf->data.ring;
    ring_state(ring, &read, &taken, &write, &written, &fill);
    if (fill <= 0) {
        out->first.data = read;
        out->first.size = 0;
        out->second.data = read;
        out->second.size = 0;
    } else if (read < write) {
        out->first.data = read;
        out->first.size = write - read;
        out->second.data = read;
        out->second.size = 0;
    } else {
        out->first.data = read;
        out->first.size = ring->end - read;
        out->second.data = ring->data;
        out->second.size = write - ring->data;
    }
    out->closed = ring->closed;
    out->written = written;
    out->taken = taken;
    return 0;
}

Sint32 SFBUF_RingAddRead(Sfd *sfd, Sint32 index, Sint32 bytes)
{
    BufferTable *table;
    Buffer *buf;
    Ring *ring;
    Sint32 mask;
    Sint32 err;

    err = 0;
    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
        return SFLIB_SetErr(sfd, ERR_NO_MEMORY);
    }
    ring = &buf->data.ring;
    SFLIB_LockCs(&mask);
    ring->read += bytes;
    if (ring->read >= ring->delimiter) {
        ring->delimiter = NULL;
        ring->scan = NULL;
    }
    if (ring->read >= ring->end) {
        ring->read -= ring->size;
        ring->margin_end = NULL;
        ring->copied = 0;
    }
    ring->fill -= bytes;
    if (ring->fill < 0) {
        err = SFLIB_SetErr(sfd, ERR_UNDERFLOW);
    }
    ring->taken += bytes;
    SFLIB_UnlockCs(&mask);
    return err;
}

static void ring_state(const Ring *ring, char **read, Sint32 *taken, char **write, Sint32 *written, Sint32 *fill)
{
    Sint32 mask;

    SFLIB_LockCs(&mask);
    *read = ring->read;
    *taken = ring->taken;
    *write = ring->write;
    *written = ring->written;
    *fill = ring->fill;
    SFLIB_UnlockCs(&mask);
}

void SFBUF_RingGetDlm(Sfd *sfd, Sint32 index, char **delimiter, char **scan, Sint32 *copied, char **margin_end, Sint32 *margin)
{
    BufferTable *table;
    Buffer *buf;
    Ring *ring;
    Sint32 mask;

    SFLIB_LockCs(&mask);
    table = &sfd->buffers;
    buf = &table->buffers[index];
    ring = &buf->data.ring;
    *delimiter = ring->delimiter;
    *scan = ring->scan;
    *margin_end = ring->margin_end;
    *copied = ring->copied;
    *margin = ring->margin;
    SFLIB_UnlockCs(&mask);
}

void SFBUF_RingSetDlm(Sfd *sfd, Sint32 index, char *delimiter, char *scan, Sint32 copied, char *margin_end)
{
    BufferTable *table;
    Buffer *buf;
    Ring *ring;
    Sint32 mask;

    SFLIB_LockCs(&mask);
    table = &sfd->buffers;
    buf = &table->buffers[index];
    ring = &buf->data.ring;
    ring->delimiter = delimiter;
    ring->scan = scan;
    ring->margin_end = margin_end;
    ring->copied = copied;
    SFLIB_UnlockCs(&mask);
}

Sint32 SFBUF_AringGetWrite(Sfd *sfd, Sint32 index, PcmInfo *out)
{
    BufferTable *table;
    Buffer *buf;
    PcmRing *pcm;
    Sint32 mask;
    Sint32 rate;
    Sint32 bits;
    Sint32 channels;
    char *left;
    char *right;
    Sint32 samples;
    Sint32 write;
    Sint32 read;
    Sint32 written;
    Sint32 taken;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
        return SFLIB_SetErr(sfd, ERR_NO_MEMORY);
    }
    pcm = &buf->data.pcm;
    SFLIB_LockCs(&mask);
    rate = pcm->rate;
    bits = pcm->bits;
    channels = pcm->channels;
    left = pcm->left;
    right = pcm->right;
    samples = pcm->samples;
    write = pcm->write;
    read = pcm->read;
    written = pcm->written;
    taken = pcm->taken;
    SFLIB_UnlockCs(&mask);
    out->rate = rate;
    out->bits = bits;
    out->channels = channels;
    out->written = written;
    out->taken = taken;
    if (written >= taken + samples) {
        out->count[0] = 0;
        out->first[0] = NO_SAMPLE(bits);
        out->first[1] = NO_SAMPLE(bits);
        out->count[1] = 0;
        out->second[0] = NO_SAMPLE(bits);
        out->second[1] = NO_SAMPLE(bits);
    } else if (write < read) {
        out->count[0] = read - write;
        out->first[0] = SAMPLE(bits, left, write);
        out->first[1] = SAMPLE(bits, right, write);
        out->count[1] = 0;
        out->second[0] = NO_SAMPLE(bits);
        out->second[1] = NO_SAMPLE(bits);
    } else {
        out->count[0] = samples - write;
        out->first[0] = SAMPLE(bits, left, write);
        out->first[1] = SAMPLE(bits, right, write);
        out->count[1] = read;
        out->second[0] = SAMPLE(bits, left, 0);
        out->second[1] = SAMPLE(bits, right, 0);
    }
    return 0;
}

Sint32 SFBUF_AringAddWrite(Sfd *sfd, Sint32 index, Sint32 samples)
{
    BufferTable *table;
    Buffer *buf;
    PcmRing *pcm;
    Sint32 mask;
    Sint32 err;

    err = 0;
    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
        return SFLIB_SetErr(sfd, ERR_NO_MEMORY);
    }
    pcm = &buf->data.pcm;
    SFLIB_LockCs(&mask);
    pcm->write += samples;
    if (pcm->write >= pcm->samples) {
        pcm->write -= pcm->samples;
    }
    pcm->written += samples;
    if (pcm->written > pcm->taken + pcm->samples) {
        err = SFLIB_SetErr(sfd, ERR_PCM_OVERFLOW);
    }
    SFLIB_UnlockCs(&mask);
    return err;
}

Sint32 SFBUF_AringGetRead(Sfd *sfd, Sint32 index, PcmInfo *out)
{
    BufferTable *table;
    Buffer *buf;
    PcmRing *pcm;
    Sint32 mask;
    Sint32 rate;
    Sint32 bits;
    Sint32 channels;
    char *left;
    char *right;
    Sint32 samples;
    Sint32 write;
    Sint32 read;
    Sint32 written;
    Sint32 taken;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
        return SFLIB_SetErr(sfd, ERR_NO_MEMORY);
    }
    pcm = &buf->data.pcm;
    SFLIB_LockCs(&mask);
    rate = pcm->rate;
    bits = pcm->bits;
    channels = pcm->channels;
    left = pcm->left;
    right = pcm->right;
    samples = pcm->samples;
    write = pcm->write;
    read = pcm->read;
    written = pcm->written;
    taken = pcm->taken;
    SFLIB_UnlockCs(&mask);
    out->rate = rate;
    out->bits = bits;
    out->channels = channels;
    out->written = written;
    out->taken = taken;
    if (written <= taken) {
        out->count[0] = 0;
        out->first[0] = NO_SAMPLE(bits);
        out->first[1] = NO_SAMPLE(bits);
        out->count[1] = 0;
        out->second[0] = NO_SAMPLE(bits);
        out->second[1] = NO_SAMPLE(bits);
    } else if (read < write) {
        out->count[0] = write - read;
        out->first[0] = SAMPLE(bits, left, read);
        out->first[1] = SAMPLE(bits, right, read);
        out->count[1] = 0;
        out->second[0] = NO_SAMPLE(bits);
        out->second[1] = NO_SAMPLE(bits);
    } else {
        out->count[0] = samples - read;
        out->first[0] = SAMPLE(bits, left, read);
        out->first[1] = SAMPLE(bits, right, read);
        out->count[1] = write;
        out->second[0] = SAMPLE(bits, left, 0);
        out->second[1] = SAMPLE(bits, right, 0);
    }
    return 0;
}

Sint32 SFBUF_AringAddRead(Sfd *sfd, Sint32 index, Sint32 samples)
{
    BufferTable *table;
    Buffer *buf;
    PcmRing *pcm;
    Sint32 mask;
    Sint32 err;

    err = 0;
    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
        return SFLIB_SetErr(sfd, ERR_NO_MEMORY);
    }
    pcm = &buf->data.pcm;
    SFLIB_LockCs(&mask);
    pcm->read += samples;
    if (pcm->read >= pcm->samples) {
        pcm->read -= pcm->samples;
    }
    pcm->taken += samples;
    if (pcm->taken > pcm->written) {
        err = SFLIB_SetErr(sfd, ERR_PCM_UNDERFLOW);
    }
    SFLIB_UnlockCs(&mask);
    return err;
}

/* The write side of a frame queue is not implemented. */
Sint32 SFBUF_VfrmGetWrite(Sfd *sfd, Sint32 index, void **out)
{
    BufferTable *table;
    Buffer *buf;

    (void)out;
    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
    }
    return 0;
}

Sint32 SFBUF_VfrmAddWrite(Sfd *sfd, Sint32 index, void *frame)
{
    BufferTable *table;
    Buffer *buf;

    (void)frame;
    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
    }
    return 0;
}

/* The stage that writes the frames also gives them out. */
Sint32 SFBUF_VfrmGetRead(Sfd *sfd, Sint32 index, void **out)
{
    BufferTable *table;
    Buffer *buf;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
        return SFTRN_CallTrtTrif(sfd, buf->writer, OP_GET_READ, (Sint32)out, 0);
    }
    return 0;
}

Sint32 SFBUF_VfrmAddRead(Sfd *sfd, Sint32 index, void *frame)
{
    BufferTable *table;
    Buffer *buf;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    if (!buf->has_memory) {
        return SFTRN_CallTrtTrif(sfd, buf->writer, OP_ADD_READ, (Sint32)frame, 0);
    }
    return 0;
}

/* Gives the memory of a buffer to its stage. */
void SFBUF_TakeBuf(Sfd *sfd, Sint32 index, char **data, Sint32 *size)
{
    BufferTable *table;
    Buffer *buf;
    Ring *ring;
    FrameQueue *frames;
    PcmRing *pcm;
    Sint32 kind;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    buf->has_memory = FALSE;
    kind = buf->kind;
    switch (kind) {
    case RING:
        ring = &buf->data.ring;
        *data = ring->data;
        *size = ring->size + ring->margin;
        break;
    case FRAME_QUEUE:
        frames = &buf->data.frames;
        *data = frames->data;
        *size = frames->size;
        break;
    case PCM_RING:
        pcm = &buf->data.pcm;
        *data = pcm->data;
        *size = pcm->size;
        break;
    }
    return;
}

void SFBUF_SetPrepFlg(Sfd *sfd, Sint32 index, Bool prepared)
{
    BufferTable *table;
    Buffer *buf;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    buf->prepared = prepared;
}

Bool SFBUF_GetPrepFlg(Sfd *sfd, Sint32 index)
{
    BufferTable *table;
    Buffer *buf;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    return buf->prepared;
}

void SFBUF_SetTermFlg(Sfd *sfd, Sint32 index, Bool ended)
{
    BufferTable *table;
    Buffer *buf;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    buf->ended = ended;
}

Bool SFBUF_GetTermFlg(Sfd *sfd, Sint32 index)
{
    BufferTable *table;
    Buffer *buf;

    table = &sfd->buffers;
    buf = &table->buffers[index];
    return buf->ended;
}
