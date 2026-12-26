/* CRI SFD: connects the playback stages with buffers, and calls their methods. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define OPS 14
#define OUTPUTS 3
#define LIST_LIMIT 15
#define NO_BUFFER 8
#define COND_VIDEO 5
#define COND_AUDIO 6
#define ERR_STAGES ((Sint32)0xff000302)

typedef unsigned char Uint8;
typedef long Sint32;
typedef Sint32 Bool;

enum { INPUT, SYSTEM, VIDEO, AUDIO, VIDEO_POST, AUDIO_POST, VIDEO_OUT, AUDIO_OUT, USER, STAGES };
enum { SYSTEM_RING, VIDEO_RING, AUDIO_RING, VIDEO_FRAMES, AUDIO_PCM, POST_FRAMES, POST_PCM, USER_DATA };
enum { OP_INIT, OP_FINISH };

typedef struct Sfd Sfd;
typedef Sint32 (*Method)(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3);

typedef struct {
    Method methods[OPS];
} StageOps;

typedef struct {
    const StageOps *entries[LIST_LIMIT];
} StageList;

typedef struct {
    const StageOps *entries[STAGES];
} Setup;

typedef struct {
    Setup *setup;
} CreateParams;

typedef struct {
    Sint32 state[216];
    Sint32 writer;
    Sint32 reader;
} Buffer;

typedef struct {
    Bool prepared;
    Bool ended;
    Uint8 work[0x524];
    const StageOps *ops;
    Sint32 input;
    Sint32 outputs[OUTPUTS];
} Stage;

struct Sfd {
    Uint8 head[0xc34];
    Buffer buffers[8];
    Stage stages[STAGES];
};

Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
static Sint32 call_list(const StageList *list, Sint32 op);
static void init_stage(Stage *stage, const StageOps *ops);
static Sint32 connect_all(Sfd *sfd, const StageOps *const *ops);
static void connect_system(Sfd *sfd, const StageOps *const *ops);
static void connect_video(Sfd *sfd, const StageOps *const *ops);
static void connect_audio(Sfd *sfd, const StageOps *const *ops);
static void connect_user(Sfd *sfd, const StageOps *const *ops);
static void set_output(Sfd *sfd, Sint32 stage, Sint32 buffer);
static void set_video_output(Sfd *sfd, Sint32 stage, Sint32 buffer);
static void set_audio_output(Sfd *sfd, Sint32 stage, Sint32 buffer);
static void set_user_output(Sfd *sfd, Sint32 stage, Sint32 buffer);
static void link_output(Sfd *sfd, Sint32 stage, Sint32 output, Sint32 buffer);
static void link_input(Sfd *sfd, Sint32 buffer, Sint32 stage);

Sint32 SFTRN_Init(StageList *list, const StageList *source)
{
    Sint32 result;

    *list = *source;
    result = call_list(source, OP_INIT);
    return result;
}

Sint32 SFTRN_Finish(StageList *list)
{
    Sint32 result;

    result = call_list(list, OP_FINISH);
    return result;
}

static Sint32 call_list(const StageList *list, Sint32 op)
{
    Sint32 result = 0;
    Sint32 i;
    const StageOps *const *entries;
    const Method *methods;

    entries = list->entries;
    for (i = 0; i < LIST_LIMIT; i++) {
        if (entries[i] == NULL) {
            break;
        }
        methods = entries[i]->methods;
        result = methods[op](NULL, 0, 0, 0);
        if (result != 0) {
            break;
        }
    }
    return result;
}

Sint32 SFTRN_InitHn(Sfd *sfd, Stage *stages, CreateParams *params, void *work)
{
    Sint32 i;
    Stage *first;
    const StageOps *const *ops;
    const Setup *setup;

    (void)work;
    first = stages;
    setup = params->setup;
    ops = setup->entries;
    for (i = 0; i < STAGES; i++) {
        init_stage(&first[i], ops[i]);
    }
    if (connect_all(sfd, ops) != 0) {
        return SFLIB_SetErr(sfd, ERR_STAGES);
    }
    return 0;
}

static void init_stage(Stage *stage, const StageOps *ops)
{
    Sint32 i;

    stage->ended = FALSE;
    stage->prepared = FALSE;
    stage->ops = ops;
    stage->input = NO_BUFFER;
    for (i = 0; i < OUTPUTS; i++) {
        stage->outputs[i] = NO_BUFFER;
    }
}

/* Without a system stage, the input goes to the first decoder found, and the other kinds are turned off. */
static Sint32 connect_all(Sfd *sfd, const StageOps *const *ops)
{
    if (ops[SYSTEM] != NULL) {
        set_output(sfd, INPUT, SYSTEM_RING);
        connect_system(sfd, ops);
    } else if (ops[VIDEO] != NULL) {
        set_output(sfd, INPUT, VIDEO_RING);
        connect_video(sfd, ops);
        SFSET_SetCond(sfd, COND_AUDIO, FALSE);
    } else if (ops[AUDIO] != NULL) {
        set_output(sfd, INPUT, AUDIO_RING);
        connect_audio(sfd, ops);
        SFSET_SetCond(sfd, COND_VIDEO, FALSE);
    } else if (ops[USER] != NULL) {
        set_output(sfd, INPUT, USER_DATA);
        connect_user(sfd, ops);
        SFSET_SetCond(sfd, COND_AUDIO, FALSE);
        SFSET_SetCond(sfd, COND_VIDEO, FALSE);
    } else {
        return -1;
    }
    return 0;
}

static void connect_system(Sfd *sfd, const StageOps *const *ops)
{
    link_input(sfd, SYSTEM_RING, SYSTEM);
    if (ops[VIDEO] != NULL) {
        set_video_output(sfd, SYSTEM, VIDEO_RING);
        connect_video(sfd, ops);
    }
    if (ops[AUDIO] != NULL) {
        set_audio_output(sfd, SYSTEM, AUDIO_RING);
        connect_audio(sfd, ops);
    }
    if (ops[USER] != NULL) {
        set_user_output(sfd, SYSTEM, USER_DATA);
        connect_user(sfd, ops);
    }
}

static void connect_video(Sfd *sfd, const StageOps *const *ops)
{
    link_input(sfd, VIDEO_RING, VIDEO);
    set_output(sfd, VIDEO, VIDEO_FRAMES);
    if (ops[VIDEO_POST] != NULL) {
        link_input(sfd, VIDEO_FRAMES, VIDEO_POST);
        set_output(sfd, VIDEO_POST, POST_FRAMES);
        link_input(sfd, POST_FRAMES, VIDEO_OUT);
    } else {
        link_input(sfd, VIDEO_FRAMES, VIDEO_OUT);
    }
}

static void connect_audio(Sfd *sfd, const StageOps *const *ops)
{
    link_input(sfd, AUDIO_RING, AUDIO);
    set_output(sfd, AUDIO, AUDIO_PCM);
    if (ops[AUDIO_POST] != NULL) {
        link_input(sfd, AUDIO_PCM, AUDIO_POST);
        set_output(sfd, AUDIO_POST, POST_PCM);
        link_input(sfd, POST_PCM, AUDIO_OUT);
    } else {
        link_input(sfd, AUDIO_PCM, AUDIO_OUT);
    }
}

static void connect_user(Sfd *sfd, const StageOps *const *ops)
{
    (void)ops;
    link_input(sfd, USER_DATA, USER);
}

/* The return statements keep SHC from making the calls jumps. */
static void set_output(Sfd *sfd, Sint32 stage, Sint32 buffer)
{
    link_output(sfd, stage, 0, buffer);
    return;
}

static void set_video_output(Sfd *sfd, Sint32 stage, Sint32 buffer)
{
    link_output(sfd, stage, 0, buffer);
    return;
}

static void set_audio_output(Sfd *sfd, Sint32 stage, Sint32 buffer)
{
    link_output(sfd, stage, 1, buffer);
    return;
}

static void set_user_output(Sfd *sfd, Sint32 stage, Sint32 buffer)
{
    link_output(sfd, stage, 2, buffer);
    return;
}

static void link_output(Sfd *sfd, Sint32 stage, Sint32 output, Sint32 buffer)
{
    Stage *stages;
    Stage *writer;
    Buffer *target;

    stages = &sfd->stages[0];
    writer = &stages[stage];
    writer->outputs[output] = buffer;
    target = sfd->buffers;
    target += buffer;
    target->writer = stage;
}

static void link_input(Sfd *sfd, Sint32 buffer, Sint32 stage)
{
    Buffer *source;
    Stage *reader;

    source = sfd->buffers;
    source += buffer;
    source->reader = stage;
    reader = sfd->stages;
    reader += stage;
    reader->input = buffer;
}

Sint32 SFTRN_CallTrSetup(Sfd *sfd, Sint32 op)
{
    Sint32 result = 0;
    Sint32 i;
    Stage *first;
    Stage *stage;
    const StageOps *ops;
    const Method *methods;

    first = &sfd->stages[0];
    stage = first;
    for (i = 0; i < STAGES; i++, stage++) {
        ops = stage->ops;
        if (ops == NULL) {
            continue;
        }
        methods = ops->methods;
        result = methods[op](sfd, 0, 0, 0);
        if (result != 0) {
            break;
        }
    }
    return result;
}

Sint32 SFTRN_CallTrtTrif(Sfd *sfd, Sint32 stage, Sint32 op, Sint32 arg1, Sint32 arg2)
{
    const StageOps *ops;
    const Method *methods;
    Sint32 result;
    Stage (*stages)[STAGES];

    stages = &sfd->stages;
    ops = ((Stage *)((char *)&(*stages)[0] + (stage * sizeof(Stage))))->ops;
    if (ops == NULL) {
        return 0;
    }
    methods = ops->methods;
    result = methods[op](sfd, arg1, arg2, 0);
    return result;
}

void SFTRN_SetPrepFlg(Sfd *sfd, Sint32 no, Bool prepared)
{
    Stage *stage;

    stage = sfd->stages;
    stage += no;
    stage->prepared = prepared;
}

Bool SFTRN_GetPrepFlg(Sfd *sfd, Sint32 no)
{
    Stage *stage;

    stage = sfd->stages;
    stage += no;
    return stage->prepared;
}

void SFTRN_SetTermFlg(Sfd *sfd, Sint32 no, Bool ended)
{
    Stage *stage;

    stage = sfd->stages;
    stage += no;
    stage->ended = ended;
}

Bool SFTRN_GetTermFlg(Sfd *sfd, Sint32 no)
{
    Stage *stage;

    stage = sfd->stages;
    stage += no;
    return stage->ended;
}

Bool SFTRN_IsSetup(Sfd *sfd, Sint32 no)
{
    Stage *stage;

    stage = sfd->stages;
    stage += no;
    if (stage->ops == NULL) {
        return FALSE;
    }
    return TRUE;
}
