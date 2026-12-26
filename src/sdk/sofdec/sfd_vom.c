/* CRI SFD: the video output stage for a program that takes the decoded frames itself. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define OPS 14
#define ERR_WRITE ((Sint32)0xff000701)

typedef unsigned char Uint8;
typedef long Sint32;
typedef Sint32 Bool;

enum { INPUT, SYSTEM, VIDEO, AUDIO, VIDEO_POST, AUDIO_POST, VIDEO_OUT, AUDIO_OUT, USER, STAGES };
enum { COND_VIDEO = 5, COND_SHOW_ALL = 14, COND_DELAY = 44, CONDITIONS = 64 };
enum { STANDBY = 3, RUNNING };

typedef struct {
    Uint8 head[20];
    Sint32 time;
    Sint32 unit;
} Frame;

typedef struct {
    Uint8 work[0x530];
    Sint32 input;
    Sint32 outputs[3];
} Stage;

typedef struct {
    Uint8 head[0x40];
    Sint32 status;
    Uint8 header[0x930];
    Sint32 conditions[CONDITIONS];
    Uint8 buffers[0x1d00];
    Stage stages[STAGES];
} Sfd;

typedef Sint32 (*Method)(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3);

typedef struct {
    Method methods[OPS];
} StageOps;

Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 error);
Sint32 SFSET_GetCond(Sfd *sfd, Sint32 id);
Bool SFTRN_GetTermFlg(Sfd *sfd, Sint32 stage);
void SFTRN_SetTermFlg(Sfd *sfd, Sint32 stage, Bool on);
Bool SFTRN_GetPrepFlg(Sfd *sfd, Sint32 stage);
void SFTRN_SetPrepFlg(Sfd *sfd, Sint32 stage, Bool on);
Bool SFBUF_GetTermFlg(Sfd *sfd, Sint32 buffer);
Bool SFBUF_GetPrepFlg(Sfd *sfd, Sint32 buffer);
Sint32 SFBUF_VfrmGetRead(Sfd *sfd, Sint32 buffer, Frame **frame);
Sint32 SFBUF_VfrmAddRead(Sfd *sfd, Sint32 buffer, Frame *frame);
Bool SFTIM_IsVideoTerm(Sfd *sfd);
void SFTIM_IsExecTime(Sfd *sfd, Sint32 time, Sint32 unit, Bool *due, Sint32 delay);

void sfvom_check_end(Sfd *sfd);
Bool sfvom_is_ended(Sfd *sfd);
void sfvom_check_prepared(Sfd *sfd);
Bool sfvom_is_prepared(Sfd *sfd);
Sint32 sfvom_output(Sfd *sfd);
Bool sfvom_is_due(Sfd *sfd, Frame *frame);

/* A step this stage does not need. It takes the same arguments as the others, so the table needs no casts. */
#define NOTHING(name) \
    Sint32 name(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3) \
    { \
        (void)sfd; \
        (void)arg1; \
        (void)arg2; \
        (void)arg3; \
        return 0; \
    }

NOTHING(SFVOM_Init)
NOTHING(SFVOM_Finish)

Sint32 SFVOM_ExecServer(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Sint32 result;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    if (SFSET_GetCond(sfd, COND_VIDEO) == 0)
        return 0;
    sfvom_check_end(sfd);
    result = sfvom_output(sfd);
    sfvom_check_prepared(sfd);
    return result;
}

void sfvom_check_end(Sfd *sfd)
{
    Stage *stage;
    Sint32 input;

    if (SFTRN_GetTermFlg(sfd, VIDEO_OUT) == TRUE)
        return;
    stage = &sfd->stages[VIDEO_OUT];
    input = stage->input;
    if (SFBUF_GetTermFlg(sfd, input) != TRUE)
        return;
    if (!sfvom_is_ended(sfd))
        return;
    SFTRN_SetTermFlg(sfd, VIDEO_OUT, TRUE);
}

Bool sfvom_is_ended(Sfd *sfd)
{
    if (!SFTIM_IsVideoTerm(sfd))
        return FALSE;
    return TRUE;
}

void sfvom_check_prepared(Sfd *sfd)
{
    Stage *stage;
    Sint32 input;

    if (SFTRN_GetPrepFlg(sfd, VIDEO_OUT) == TRUE)
        return;
    stage = &sfd->stages[VIDEO_OUT];
    input = stage->input;
    if (SFBUF_GetPrepFlg(sfd, input) != TRUE)
        return;
    if (!sfvom_is_prepared(sfd))
        return;
    SFTRN_SetPrepFlg(sfd, VIDEO_OUT, TRUE);
}

Bool sfvom_is_prepared(Sfd *sfd)
{
    (void)sfd;
    return TRUE;
}

Sint32 sfvom_output(Sfd *sfd)
{
    (void)sfd;
    return 0;
}

NOTHING(SFVOM_Create)
NOTHING(SFVOM_Destroy)
NOTHING(SFVOM_Standby)
NOTHING(SFVOM_Start)
NOTHING(SFVOM_Stop)
NOTHING(SFVOM_Pause)

Sint32 SFVOM_GetWrite(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_WRITE);
}

Sint32 SFVOM_AddWrite(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_WRITE);
}

Sint32 SFVOM_GetRead(register Sfd *sfd, Sint32 out, Sint32 arg2, Sint32 arg3)
{
    Frame **frame = (Frame **)out;
    Sint32 result;
    Stage *stage;
    Sint32 input;

    (void)arg2;
    (void)arg3;
    if (sfd->status == STANDBY || sfd->status == RUNNING) {
        stage = &sfd->stages[VIDEO_OUT];
        input = stage->input;
        if ((result = SFBUF_VfrmGetRead(sfd, input, frame)) != 0)
            return result;
        else if (sfvom_is_due(sfd, *frame))
            return 0;
    }
    *frame = NULL;
    return 0;
}

Bool sfvom_is_due(Sfd *sfd, Frame *frame)
{
    const Sint32 *conditions;
    Bool due;
    Sint32 time;
    Sint32 unit;

    if (frame == NULL)
        return FALSE;
    conditions = sfd->conditions;
    if (conditions[COND_SHOW_ALL] != 0)
        return TRUE;
    time = frame->time;
    unit = frame->unit;
    SFTIM_IsExecTime(sfd, time, unit, &due, conditions[COND_DELAY]);
    return due;
}

Sint32 SFVOM_AddRead(Sfd *sfd, Sint32 frame, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Sint32 input;

    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[VIDEO_OUT];
    input = stage->input;
    return SFBUF_VfrmAddRead(sfd, input, (Frame *)frame);
}

NOTHING(SFVOM_Seek)

const StageOps SFD_tr_vo_manu = {
    {SFVOM_Init, SFVOM_Finish, SFVOM_ExecServer, SFVOM_Create, SFVOM_Destroy,
     SFVOM_Standby, SFVOM_Start, SFVOM_Stop, SFVOM_Pause, SFVOM_GetWrite,
     SFVOM_AddWrite, SFVOM_GetRead, SFVOM_AddRead, SFVOM_Seek}};
