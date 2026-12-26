/* CRI SFD: conditions and information of a handle. A null handle means the library defaults. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define CONDITIONS 64
#define COND_VIDEO 5
#define COND_AUDIO 6
#define STAGE_VIDEO 2
#define STAGE_AUDIO 3
#define ERR_STATUS ((Sint32)0xff000111)
#define ERR_SET_COND ((Sint32)0xff000112)
#define ERR_GET_COND ((Sint32)0xff000113)
#define ERR_INFO ((Sint32)0xff000114)
#define ERR_TRANSFER ((Sint32)0xff000117)

typedef unsigned char Uint8;
typedef long Sint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 words[16];
} MovieInfo;

typedef struct {
    Sint32 words[16];
} PlayInfo;

typedef struct {
    Bool prepared;
    Bool ended;
    void *handle;
    Uint8 work[0x534];
} Stage;

typedef struct {
    Uint8 params[0x40];
    Sint32 status;
    Uint8 header[0x89c];
    MovieInfo movie;
    PlayInfo play;
    Uint8 err[0x14];
    Sint32 conditions[CONDITIONS];
    Uint8 timer_and_buffers[0x1d00];
    Stage stages[9];
    Sint32 seek[4];
} Sfd;

typedef struct {
    char text[64];
    Sint32 conditions[CONDITIONS];
    Uint8 middle[0x74];
    Sint32 count;
    Sfd *handles;
} Library;

extern Library SFLIB_libwork;

Sint32 SFLIB_CheckHn(Sfd *sfd);
Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
Sint32 SFPLY_DecideSvrStat(void);
Bool SFTRN_IsSetup(Sfd *sfd, Sint32 stage);
Sint32 SFSET_GetCond(Sfd *sfd, Sint32 cond);
void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
void SFSET_GetTrHn(Sfd *sfd, Sint32 stage, void **out);
static void set_all(Sint32 cond, Sint32 value);
static Bool is_valid(Sfd *sfd, Sint32 cond, Sint32 value);

Sint32 SFD_GetSvrStat(void)
{
    Sint32 status;

    status = SFPLY_DecideSvrStat();
    return status;
}

Sint32 SFD_GetHnStat(Sfd *sfd)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_STATUS);
    }
    return sfd->status;
}

Sint32 SFD_SetCond(Sfd *sfd, Sint32 cond, Sint32 value)
{
    if (sfd == NULL) {
        set_all(cond, value);
        SFLIB_libwork.conditions[cond] = value;
    } else {
        if (SFLIB_CheckHn(sfd) != 0) {
            return SFLIB_SetErr(NULL, ERR_SET_COND);
        }
        SFSET_SetCond(sfd, cond, value);
    }
    return 0;
}

/* Original bug: the pointer never moves, so only the first handle gets the value, once per handle. */
static void set_all(Sint32 cond, Sint32 value)
{
    Sint32 count;
    Sfd *sfd;
    Sint32 i;

    count = SFLIB_libwork.count;
    sfd = SFLIB_libwork.handles;
    for (i = 0; i < count; i++) {
        if (sfd->status > 0) {
            SFSET_SetCond(sfd, cond, value);
        }
    }
}

void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value)
{
    if (is_valid(sfd, cond, value)) {
        sfd->conditions[cond] = value;
    }
}

/* Audio and video can only be on when the handle has their decoder. */
static Bool is_valid(Sfd *sfd, Sint32 cond, Sint32 value)
{
    if (cond == COND_AUDIO && value == TRUE && SFTRN_IsSetup(sfd, STAGE_AUDIO) == 0) {
        return FALSE;
    }
    if (cond == COND_VIDEO && value == TRUE && SFTRN_IsSetup(sfd, STAGE_VIDEO) == 0) {
        return FALSE;
    }
    return TRUE;
}

Sint32 SFD_GetCond(Sfd *sfd, Sint32 cond, Sint32 *value)
{
    if (sfd == NULL) {
        *value = SFLIB_libwork.conditions[cond];
    } else {
        if (SFLIB_CheckHn(sfd) != 0) {
            return SFLIB_SetErr(NULL, ERR_GET_COND);
        }
        *value = SFSET_GetCond(sfd, cond);
    }
    return 0;
}

Sint32 SFSET_GetCond(Sfd *sfd, Sint32 cond)
{
    return sfd->conditions[cond];
}

Sint32 SFD_GetMvInf(Sfd *sfd, MovieInfo *info)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_INFO);
    }
    *info = sfd->movie;
    return 0;
}

Sint32 SFD_GetPlyInf(Sfd *sfd, PlayInfo *info)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_INFO);
    }
    *info = sfd->play;
    return 0;
}

Sint32 SFD_GetTrHn(Sfd *sfd, Sint32 stage, void **out)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_TRANSFER);
    }
    SFSET_GetTrHn(sfd, stage, out);
    return 0;
}

void SFSET_GetTrHn(Sfd *sfd, Sint32 stage, void **out)
{
    *out = sfd->stages[stage].handle;
}
