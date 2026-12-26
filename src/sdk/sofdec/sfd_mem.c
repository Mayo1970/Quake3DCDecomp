/* CRI SFD: the input stage that takes the stream from memory; the program writes into the ring buffer. */
#define TRUE 1
#define OPS 14
#define OUTPUT 0
#define ERR_READ ((Sint32)0xff000501)

typedef unsigned char Uint8;
typedef long Sint32;
typedef Sint32 Bool;

enum { INPUT, SYSTEM, VIDEO, AUDIO, VIDEO_POST, AUDIO_POST, VIDEO_OUT, AUDIO_OUT, USER, STAGES };

typedef struct {
    Uint8 work[0x530];
    Sint32 input;
    Sint32 outputs[3];
} Stage;

typedef struct {
    Uint8 head[0x2774];
    Stage stages[STAGES];
} Sfd;

typedef struct Ring Ring;
typedef Sint32 (*Method)(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3);

typedef struct {
    Method methods[OPS];
} StageOps;

Sint32 SFLIB_SetErr(Sfd *sfd, Sint32 error);
void SFBUF_SetPrepFlg(Sfd *sfd, Sint32 buffer, Bool on);
Sint32 SFBUF_RingGetWrite(Sfd *sfd, Sint32 buffer, Ring *ring);
Sint32 SFBUF_RingAddWrite(Sfd *sfd, Sint32 buffer, Sint32 bytes, Sint32 written);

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

NOTHING(SFMEM_Init)
NOTHING(SFMEM_Finish)

Sint32 SFMEM_ExecServer(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Sint32 output;

    (void)arg1;
    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[INPUT];
    output = stage->outputs[OUTPUT];
    SFBUF_SetPrepFlg(sfd, output, TRUE);
    return 0;
}

NOTHING(SFMEM_Create)
NOTHING(SFMEM_Destroy)
NOTHING(SFMEM_Standby)
NOTHING(SFMEM_Start)
NOTHING(SFMEM_Stop)
NOTHING(SFMEM_Pause)

Sint32 SFMEM_GetWrite(Sfd *sfd, Sint32 ring, Sint32 arg2, Sint32 arg3)
{
    Stage *stage;
    Sint32 output;

    (void)arg2;
    (void)arg3;
    stage = &sfd->stages[INPUT];
    output = stage->outputs[OUTPUT];
    return SFBUF_RingGetWrite(sfd, output, (Ring *)ring);
}

Sint32 SFMEM_AddWrite(Sfd *sfd, Sint32 bytes, Sint32 written, Sint32 arg3)
{
    Stage *stage;
    Sint32 output;

    (void)arg3;
    stage = &sfd->stages[INPUT];
    output = stage->outputs[OUTPUT];
    return SFBUF_RingAddWrite(sfd, output, bytes, written);
}

Sint32 SFMEM_GetRead(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_READ);
}

Sint32 SFMEM_AddRead(Sfd *sfd, Sint32 arg1, Sint32 arg2, Sint32 arg3)
{
    (void)arg1;
    (void)arg2;
    (void)arg3;
    return SFLIB_SetErr(sfd, ERR_READ);
}

NOTHING(SFMEM_Seek)

const StageOps SFD_tr_in_mem = {
    {
        SFMEM_Init, SFMEM_Finish, SFMEM_ExecServer, SFMEM_Create, SFMEM_Destroy,
        SFMEM_Standby, SFMEM_Start, SFMEM_Stop, SFMEM_Pause,
        SFMEM_GetWrite, SFMEM_AddWrite, SFMEM_GetRead, SFMEM_AddRead, SFMEM_Seek,
    },
};
