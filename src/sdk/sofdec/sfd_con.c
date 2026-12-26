/* CRI SFD: joined playback of several files, with the end time of the last 32 of them. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define COND_AUDIO 6
#define COND_CONCAT 49
#define FILES 32
#define UNIT_NONE 1
#define ERR_CONCAT ((Sint32)0xff000161)
#define ERR_FILE_TIME ((Sint32)0xff000162)

typedef unsigned char Uint8;
typedef long Sint32;
typedef Sint32 Bool;

typedef struct {
    Uint8 head[0xb8];
    Sint32 start[9];
    Sint32 start_unit;
    Uint8 middle[12];
    Sint32 supplied;
    Sint32 files;
    Sint32 end_times[FILES];
} Timer;

typedef struct {
    Uint8 head[0xa74];
    Timer timer;
} Sfd;

typedef struct {
    Sint32 valid[9];
    Sint32 unit;
} StampTime;

Sint32 SFLIB_CheckHn(Sfd *sfd);
Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 code);
void SFLIB_LockCs(Sint32 *mask);
void SFLIB_UnlockCs(Sint32 *mask);
void SFSET_SetCond(Sfd *sfd, Sint32 cond, Sint32 value);
Sint32 SFSET_GetCond(Sfd *sfd, Sint32 cond);
Sint32 SFTIM_GetTimeSub(Sfd *sfd, Sint32 *time, Sint32 *unit);
Sint32 UTY_MulAbDivC(Sint32 a, Sint32 b, Sint32 c);

Sint32 SFD_SetConcatPlay(Sfd *sfd)
{
    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_CONCAT);
    }
    SFSET_SetCond(sfd, COND_CONCAT, TRUE);
    return 0;
}

Bool SFCON_IsEndcodeSkip(Sfd *sfd)
{
    if (SFSET_GetCond(sfd, COND_AUDIO) == TRUE) {
        return FALSE;
    }
    if (SFSET_GetCond(sfd, COND_CONCAT) == 0) {
        return FALSE;
    }
    return TRUE;
}

void SFCON_UpdateConcatTime(Sfd *sfd, Sint32 length)
{
    Timer *timer = &sfd->timer;
    Sint32 file;
    Sint32 mask;

    SFLIB_LockCs(&mask);
    timer->supplied += length;
    file = timer->files + 1;
    timer->end_times[file % FILES] = timer->supplied;
    timer->files = file;
    SFLIB_UnlockCs(&mask);
}

/* Gives the time inside the current file: the newest file that starts at or before *time. */
Sint32 SFD_GetTimePerFile(Sfd *sfd, Sint32 *time, Sint32 *unit, Sint32 *file)
{
    Timer *timer;
    StampTime *start;
    Sint32 start_unit;
    Sint32 n;
    Sint32 end;
    Sint32 begin;
    Sint32 i;
    Sint32 mask;
    Sint32 result;

    if (SFLIB_CheckHn(sfd) != 0) {
        return SFLIB_SetErr(NULL, ERR_FILE_TIME);
    }
    timer = &sfd->timer;
    start = (StampTime *)timer->start;
    start_unit = start->unit;
    *file = 0;
    result = SFTIM_GetTimeSub(sfd, time, unit);
    if (timer->supplied == 0 || *unit == UNIT_NONE) {
        return result;
    }
    SFLIB_LockCs(&mask);
    n = timer->files;
    for (i = 0; i < FILES; i++, n--) {
        end = timer->end_times[n % FILES];
        begin = UTY_MulAbDivC(end, *unit, start_unit);
        if (begin <= *time) {
            break;
        }
    }
    *file = n;
    *time -= begin;
    if (*time < 0) {
        *time = 0;
    }
    SFLIB_UnlockCs(&mask);
    return result;
}
