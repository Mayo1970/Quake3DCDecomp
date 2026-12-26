/* CRI SFD: frame buffers of the video decoder, shared with the display side. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define FRAMES 16
#define STAGE_VIDEO 2
#define UNIT_NONE 1
#define NO_MORE_FRAMES (-1)
/* A picture in YUV 4:2:0. */
#define PICTURE_BYTES(w, h) ((w) * (h) * 3 / 2)

typedef unsigned char Uint8;
typedef short Sint16;
typedef long Sint32;
typedef Sint32 Bool;

enum { FREE, DECODING, READY };

typedef struct {
    Sint32 words[13];
} Picture;

typedef struct {
    Uint8 *cb;
    Uint8 *cr;
    Uint8 *luma;
    Sint16 chroma_pitch;
    Sint16 luma_pitch;
} Reference;

typedef struct {
    Sint32 state;
    Uint8 *pixels;
    Sint32 time;
    Sint32 unit;
    Sint32 sequence;
    Picture picture;
} Frame;

typedef struct {
    Sint32 chroma_width;
    Sint32 chroma_height;
    Sint32 luma_width;
    Sint32 luma_height;
    Uint8 *references;
    Sint32 output_width;
    Sint32 output_height;
    Sint32 frames;
    Uint8 *output;
} VideoParams;

typedef struct {
    void *decoder;
    VideoParams params;
    Frame *held;
    Sint32 defect;
    Sint32 resume_codes;
    Bool ended;
    Bool group_start;
    Sint32 late;
    Sint32 sequence_ends;
    Picture picture;
    Sint32 group;
    Sint32 first_reference;
    Sint32 second_reference;
    Reference references[2];
    Frame frames[FRAMES];
} VideoWork;

typedef struct {
    Bool prepared;
    Bool ended;
    VideoWork video;
    Sint32 links[5];
} Stage;

typedef struct {
    Uint8 head[0x2774];
    Stage stages[9];
} Sfd;

void SFLIB_LockCs(Sint32 *mask);
void SFLIB_UnlockCs(const Sint32 *mask);
static Bool is_earlier(const Frame *first, const Frame *frame);

void SFMPVF_InitRfb(Sfd *sfd)
{
    Sint32 mask;
    Stage *stage;
    VideoWork *video;
    VideoParams *params;
    Reference *references;
    Frame *frame;
    Uint8 *base;
    Uint8 *output;
    Sint32 count;
    Sint32 i;
    Sint32 chroma_width;
    Sint32 chroma_height;
    Sint32 luma_width;
    Sint32 luma_height;
    Sint32 output_width;
    Sint32 output_height;
    Sint32 chroma_size;
    Sint32 luma_size;
    Sint32 frame_size;
    Sint32 luma0;
    Sint32 luma1;
    Sint32 chroma1;

    SFLIB_LockCs(&mask);
    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->video;
    params = &video->params;
    count = params->frames;
    chroma_width = params->chroma_width;
    chroma_height = params->chroma_height;
    luma_width = params->luma_width;
    luma_height = params->luma_height;
    output_width = params->output_width;
    output_height = params->output_height;
    chroma_size = chroma_width * chroma_height;
    luma_size = luma_width * luma_height;
    frame_size = PICTURE_BYTES(output_width, output_height);
    base = params->references;
    references = &video->references[0];
    /* Memory order: Cb0 Cr0 Y0 Y1 Cb1 Cr1. */
    references[0].chroma_pitch = chroma_width;
    references[1].chroma_pitch = chroma_width;
    references[0].luma_pitch = luma_width;
    references[1].luma_pitch = luma_width;
    references[0].cb = base;
    references[0].cr = base + chroma_size;
    references[0].luma = (luma0 = chroma_size + chroma_size) + base;
    references[1].luma = (luma1 = luma0 + luma_size) + base;
    references[1].cb = (chroma1 = luma1 + luma_size) + base;
    references[1].cr = chroma1 + chroma_size + base;
    output = params->output;
    frame = video->frames;
    for (i = 0; i < count; i++, frame++) {
        frame->state = FREE;
        frame->pixels = output + (i * frame_size);
        frame->time = 0;
        frame->unit = UNIT_NONE;
        frame->sequence = 0;
    }
    video->first_reference = 0;
    video->second_reference = 1;
    video->ended = FALSE;
    video->group_start = FALSE;
    SFLIB_UnlockCs(&mask);
}

void SFMPVF_TermDec(Sfd *sfd)
{
    Stage *stage = &sfd->stages[STAGE_VIDEO];
    VideoWork *video = &stage->video;

    video->ended = TRUE;
}

Bool SFMPVF_IsTermDec(Sfd *sfd)
{
    Stage *stage = &sfd->stages[STAGE_VIDEO];
    VideoWork *video = &stage->video;

    return video->ended;
}

void SFMPVF_SetGopStat(Sfd *sfd, Bool group_start)
{
    Stage *stage = &sfd->stages[STAGE_VIDEO];
    VideoWork *video = &stage->video;

    video->group_start = group_start;
}

Sint32 SFMPVF_GetNumFrm(Sfd *sfd)
{
    Sint32 mask;
    Stage *stage;
    VideoWork *video;
    VideoParams *params;
    Frame *frame;
    Sint32 count;
    Sint32 ready;
    Sint32 unused;
    Sint32 i;

    SFLIB_LockCs(&mask);
    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->video;
    params = &video->params;
    count = params->frames;
    ready = unused = 0;
    frame = video->frames;
    for (i = 0; i < count; i++, frame++) {
        if (frame->state == READY) {
            ready++;
        }
        if (frame->state == FREE) {
            unused++;
        }
    }
    if (video->ended == TRUE && unused == count) {
        ready = NO_MORE_FRAMES;
    }
    SFLIB_UnlockCs(&mask);
    return ready;
}

Frame *SFMPVF_AllocFrm(Sfd *sfd)
{
    Sint32 mask;
    Stage *stage;
    VideoWork *video;
    VideoParams *params;
    Frame *frame;
    Sint32 count;
    Sint32 i;

    SFLIB_LockCs(&mask);
    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->video;
    params = &video->params;
    count = params->frames;
    frame = video->frames;
    for (i = 0; i < count; i++, frame++) {
        if (frame->state == FREE) {
            frame->state = DECODING;
            break;
        }
    }
    if (i == count) {
        frame = NULL;
    }
    SFLIB_UnlockCs(&mask);
    return frame;
}

void SFMPVF_FreeFrm(Frame *frame)
{
    frame->state = FREE;
}

void SFMPVF_StbyFrm(Frame *frame)
{
    frame->state = READY;
}

/* The ready frame with the earliest time. A lone frame waits, because an earlier one can still come. */
Frame *SFMPVF_HoldFrm(Sfd *sfd, Bool *last)
{
    Sint32 mask;
    Stage *stage;
    VideoWork *video;
    VideoParams *params;
    Frame *frame;
    Frame *held;
    Sint32 count;
    Sint32 ready;
    Sint32 i;

    SFLIB_LockCs(&mask);
    stage = &sfd->stages[STAGE_VIDEO];
    video = &stage->video;
    params = &video->params;
    count = params->frames;
    *last = FALSE;
    frame = video->frames;
    ready = 0;
    held = NULL;
    for (i = 0; i < count; i++, frame++) {
        if (frame->state != READY) {
            continue;
        }
        ready++;
        if (is_earlier(held, frame)) {
            held = frame;
        }
    }
    if (ready == 1) {
        if (video->ended != 0) {
            *last = TRUE;
        } else if (!video->group_start) {
            held = NULL;
        }
    }
    SFLIB_UnlockCs(&mask);
    return held;
}

static Bool is_earlier(const Frame *first, const Frame *frame)
{
    if (first == NULL) {
        return TRUE;
    }
    if (first->time > frame->time) {
        return TRUE;
    }
    return FALSE;
}
