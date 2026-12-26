/* CRI SFD: pause, standby, speed and channel requests. */
#define NULL 0
#define STAGE_AUDIO_OUT 7
#define OP_PAUSE 8
#define COND_VIDEO_CHANNEL 29
#define COND_AUDIO_CHANNEL 30
#define ERR_GET_PAUSE ((Sint32)0xff000141)
#define ERR_PAUSE ((Sint32)0xff000142)
#define ERR_STANDBY ((Sint32)0xff000143)
#define ERR_SPEED ((Sint32)0xff000144)
#define ERR_AUDIO_CHANNEL ((Sint32)0xff000145)
#define ERR_VIDEO_CHANNEL ((Sint32)0xff000146)
#define ERR_AUDIO_RUNS ((Sint32)0xff000211)
#define ERR_VIDEO_RUNS ((Sint32)0xff000212)

typedef long Sint32;

enum { FREE, STOPPED, PREPARING, STANDBY, PLAYING };
enum { RESUME, PAUSE, STEP };

typedef struct {
    Sint32 params[16];
    Sint32 status;
    Sint32 request;
    Sint32 pause;
} Sfd;

Sint32 SFLIB_CheckHn(Sfd *sfd);
Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
void SFTIM_Pause(Sfd *sfd, Sint32 mode);
void SFTIM_SetSpeed(Sfd *sfd, Sint32 speed);
void SFRNA_SetSpeed(Sfd *sfd, Sint32 speed);
Sint32 SFTRN_CallTrtTrif(Sfd *sfd, Sint32 stage, Sint32 op, Sint32 arg1, Sint32 arg2);
Sint32 SFPL2_Standby(Sfd *sfd);
static Sint32 pause_play(Sfd *sfd, Sint32 mode);
static Sint32 pause_output(Sfd *sfd, Sint32 mode);

Sint32 SFD_GetPaStat(Sfd *sfd)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_GET_PAUSE);
    }
    return sfd->pause;
}

/* A second pause request steps one frame. */
Sint32 SFD_Pause(Sfd *sfd, Sint32 on)
{
    Sint32 old;
    Sint32 mode;
    Sint32 result;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_PAUSE);
    }
    old = sfd->pause;
    if (on == 0) {
        mode = RESUME;
    } else if (old == 0) {
        mode = PAUSE;
    } else {
        mode = STEP;
    }
    sfd->pause = on;
    result = pause_play(sfd, mode);
    return result;
}

static Sint32 pause_play(Sfd *sfd, Sint32 mode)
{
    Sint32 request;
    Sint32 result;

    request = sfd->request;
    if ((mode == STEP && sfd->status != PLAYING) || (request != STANDBY && request != PLAYING)) {
        return 0;
    } else {
        SFTIM_Pause(sfd, mode);
        result = pause_output(sfd, mode);
        return result;
    }
}

static Sint32 pause_output(Sfd *sfd, Sint32 mode)
{
    Sint32 err;

    if ((err = SFTRN_CallTrtTrif(sfd, STAGE_AUDIO_OUT, OP_PAUSE, mode, 0)) != 0) {
        return err;
    }
    return 0;
}

Sint32 SFD_Standby(Sfd *sfd)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_STANDBY);
    }
    return SFPL2_Standby(sfd);
}

Sint32 SFPL2_Standby(Sfd *sfd)
{
    sfd->request = STANDBY;
    return 0;
}

Sint32 SFD_SetSpeed(Sfd *sfd, Sint32 speed)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_SPEED);
    }
    SFTIM_SetSpeed(sfd, speed);
    SFRNA_SetSpeed(sfd, speed);
    return 0;
}

/* Original bug: a handle that is not stopped gets an error report, but the channel changes anyway. */
Sint32 SFD_SetAudioCh(Sfd *sfd, Sint32 channel)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_AUDIO_CHANNEL);
    }
    if (sfd->status != STOPPED) {
        SFLIB_SetErr(NULL, ERR_AUDIO_RUNS);
    }
    SFSET_SetCond(sfd, COND_AUDIO_CHANNEL, channel);
    return 0;
}

/* Original bug: the same. */
Sint32 SFD_SetVideoCh(Sfd *sfd, Sint32 channel)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_VIDEO_CHANNEL);
    }
    if (sfd->status != STOPPED) {
        SFLIB_SetErr(NULL, ERR_VIDEO_RUNS);
    }
    SFSET_SetCond(sfd, COND_VIDEO_CHANNEL, channel);
    return 0;
}
