/* CRI SFD: the audio output stage for a sound middleware that plays by itself; it passes the controls on. */
#define TRUE 1
#define OPS 14
#define ERR_NO_BUFFER ((Sint32)0xff000a01)

typedef unsigned char Uint8;
typedef long Sint32;
typedef Sint32 Bool;

enum { INPUT, SYSTEM, VIDEO, AUDIO, VIDEO_POST, AUDIO_POST, VIDEO_OUT, AUDIO_OUT, USER, STAGES };
enum { OP_INIT, OP_FINISH, OP_SERVE, OP_CREATE, OP_DESTROY, OP_STANDBY, OP_START, OP_STOP, OP_PAUSE };
enum { COND_AUDIO = 6 };

typedef struct {
    Uint8 work[0x530];
    Sint32 input;
    Sint32 outputs[3];
} Stage;

typedef struct {
    Uint8 head[0x2774];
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
Sint32 SFTRN_CallTrtTrif(Sfd *sfd, Sint32 stage, Sint32 op, Sint32 arg1, Sint32 arg2);
Bool SFBUF_GetTermFlg(Sfd *sfd, Sint32 buffer);
Bool SFBUF_GetPrepFlg(Sfd *sfd, Sint32 buffer);

Sint32 sfaoap_serve(Sfd *sfd);
void sfaoap_check_prepared(Sfd *sfd);
void sfaoap_check_end(Sfd *sfd);

#define UNUSED_ARGS() \
    (void)arg1; \
    (void)arg2; \
    (void)arg3

/* A step this stage does not need. It takes the same arguments as the others, so the table needs no casts. */
#define NOTHING(name) \
    Sint32 name(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3) \
    { \
        (void)sfd; \
        UNUSED_ARGS(); \
        return 0; \
    }

NOTHING(SFAOAP_Init)
NOTHING(SFAOAP_Finish)

Sint32 SFAOAP_ExecServer(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Sint32 result;

    UNUSED_ARGS();
    if (SFSET_GetCond(sfd, COND_AUDIO) == 0)
        return 0;
    result = sfaoap_serve(sfd);
    return result;
}

Sint32 sfaoap_serve(Sfd *sfd)
{
    sfaoap_check_prepared(sfd);
    sfaoap_check_end(sfd);
    return 0;
}

void sfaoap_check_prepared(Sfd *sfd)
{
    Stage *stage;
    Sint32 input;

    if (SFTRN_GetPrepFlg(sfd, AUDIO_OUT) != TRUE) {
        stage = &sfd->stages[AUDIO_OUT];
        input = stage->input;
        if (SFBUF_GetPrepFlg(sfd, input) == TRUE)
            SFTRN_SetPrepFlg(sfd, AUDIO_OUT, TRUE);
    }
}

void sfaoap_check_end(Sfd *sfd)
{
    Stage *stage;
    Sint32 input;

    if (SFTRN_GetTermFlg(sfd, AUDIO_OUT) != TRUE) {
        stage = &sfd->stages[AUDIO_OUT];
        input = stage->input;
        if (SFBUF_GetTermFlg(sfd, input) == TRUE)
            SFTRN_SetTermFlg(sfd, AUDIO_OUT, TRUE);
    }
}

Sint32 SFAOAP_Create(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    UNUSED_ARGS();
    if (SFSET_GetCond(sfd, COND_AUDIO) == 0)
        return 0;
    return 0;
}

NOTHING(SFAOAP_Destroy)

/* The decoder stage owns the player, so each control goes to it. */
#define PASS_ON(name, op, argument) \
    Sint32 name(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3) \
    { \
        Sint32 result; \
        UNUSED_ARGS(); \
        if (SFSET_GetCond(sfd, COND_AUDIO) == 0) \
            return 0; \
        if ((result = SFTRN_CallTrtTrif(sfd, AUDIO, op, argument, 0)) != 0) \
            return result; \
        return 0; \
    }

PASS_ON(SFAOAP_Standby, OP_STANDBY, 0)
PASS_ON(SFAOAP_Start, OP_START, 0)
PASS_ON(SFAOAP_Stop, OP_STOP, 0)
PASS_ON(SFAOAP_Pause, OP_PAUSE, arg1)

#define REFUSE(name) \
    Sint32 name(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3) \
    { \
        UNUSED_ARGS(); \
        return SFLIB_SetErr(sfd, ERR_NO_BUFFER); \
    }

REFUSE(SFAOAP_GetWrite)
REFUSE(SFAOAP_AddWrite)
REFUSE(SFAOAP_GetRead)
REFUSE(SFAOAP_AddRead)

NOTHING(SFAOAP_Seek)

const StageOps SFD_tr_ao_auto_p = {
    {
        SFAOAP_Init, SFAOAP_Finish, SFAOAP_ExecServer, SFAOAP_Create, SFAOAP_Destroy,
        SFAOAP_Standby, SFAOAP_Start, SFAOAP_Stop, SFAOAP_Pause,
        SFAOAP_GetWrite, SFAOAP_AddWrite, SFAOAP_GetRead, SFAOAP_AddRead, SFAOAP_Seek,
    },
};
