/* mwSfd: setup and shutdown of the movie player and the libraries it needs. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define PLAYERS 32
#define FILE_SFD 1
#define ERR_FILE_INIT (-101)

/* Both caches on, with copy-back in P1. The index mode of the operand cache is on only while the player exists. */
#define CACHE_ON 0x105
#define CACHE_INDEX 0x80
/* The code that changes the caches runs through the uncached mirror of the memory. */
#define UNCACHED 0xa0000000

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

typedef struct {
    Sint32 mode;
    Sint32 frame;
    Sint32 count;
    Sint32 latency;
    Sint32 reserved[4];
} DisplayParams;

typedef struct {
    void *funcs;
    Bool used;
    Uint8 rest[0x1b4];
} Player;

typedef struct {
    Sint32 reserved;
    Player players[PLAYERS];
    Sint32 err[3];
} Library;

typedef void (*ServerFunc)(void *obj);

extern Library mwg_ply_work;
extern Bool mwg_sfd_init_flag;
extern Bool mwg_sleep_enable_flag;
extern Sint32 mwg_vsync_mhz;
extern volatile Sint32 mwg_vcnt;

void *memset(void *dst, int value, unsigned long size);
void syCacheInit_P2_(Uint32 mode);
void ADXT_Init(void);
void ADXT_Finish(void);
void SFA_Init(void);
void SJRBF_Init(void);
void SJRBF_Finish(void);
void SJMEM_Init(void);
void SJMEM_Finish(void);
void SJUNI_Init(void);
void SJUNI_Finish(void);
void LSC_Init(void);
void LSC_Finish(void);
void LSC_EntryErrFunc(void (*func)(void *obj, char *message), void *obj);
Sint32 SFD_Finish(void);
void mwMngInit(void);
void mwMngFinish(void);
void mwMngError(const char *format, ...);
void mwMngEntryIdleFunc(ServerFunc func, void *obj);
void mwMngDeleteIdleFunc(ServerFunc func);
void mwMngEntryServerFunc(ServerFunc func, void *obj);
void mwMngDeleteServerFunc(ServerFunc func);
void mwMngEntryVsyncFunc(ServerFunc func, void *obj);
void mwMngDeleteVsyncFunc(ServerFunc func);
void mwMngEntryStartFrameFunc(ServerFunc func, void *obj);
void mwMngDeleteStartFrameFunc(ServerFunc func);
void mwRnv2Init(void);
void mwRnv2Finish(void);
Sint32 mwGscInitStatic(void);
void mwGscFinishStatic(void);
Sint32 mwPlyLock(void);
void mwPlyUnlock(Sint32 mask);
void mwPlySetDispMode(Sint32 mode, Sint32 frame, Sint32 count, Sint32 latency);
Sint32 mwPlySfdInit(void *player, Sint32 file_type, Sint32 vsync_rate);
Sint32 mwSfdSetErrCode(Sint32 code);
void mwSfdDestroy(void *ply);
void mwSfdExecDecServer(void *obj);
void mwSfdExecServer(void *obj);
void mwSfdVsync(void *obj);
void mwSfdStartFrame(void *obj);

Sint32 mwg_sfd_init_cnt = 0;

static void on_link_error(void *obj, char *message)
{
    (void)obj;
    mwMngError(message);
}

/* Original bug: display is read before the check for NULL. */
void mwPlyInitSfdFx(DisplayParams *display)
{
    Sint32 mask;
    Sint32 err;

    display->latency -= 2;
    if (display->latency < 0) {
        display->latency = 0;
    }
    if (mwg_sfd_init_cnt == 0) {
        mwMngInit();
        ADXT_Init();
        SFA_Init();
        mwRnv2Init();
        SJRBF_Init();
        SJMEM_Init();
        SJUNI_Init();
        err = mwGscInitStatic();
        if (err != 0) {
            mwSfdSetErrCode(ERR_FILE_INIT);
            mwMngError("E2005 mwPlyInitSofdec: can't init GSC");
        }
        mask = mwPlyLock();
        memset(&mwg_ply_work, 0, sizeof(mwg_ply_work));
        ((void (*)(Uint32))((Uint32)syCacheInit_P2_ | UNCACHED))(CACHE_ON | CACHE_INDEX);
        mwMngEntryIdleFunc(mwSfdExecDecServer, NULL);
        if (display != NULL) {
            mwPlySetDispMode(display->mode, display->frame, display->count, display->latency);
        }
        mwg_vcnt = 0;
        mwMngEntryServerFunc(mwSfdExecServer, NULL);
        mwMngEntryVsyncFunc(mwSfdVsync, NULL);
        mwMngEntryStartFrameFunc(mwSfdStartFrame, NULL);
        err = mwPlySfdInit(NULL, FILE_SFD, mwg_vsync_mhz);
        if (err != 0) {
            for (;;) {
            }
        }
        mwg_sfd_init_flag = TRUE;
        mwg_sleep_enable_flag = TRUE;
        LSC_Init();
        LSC_EntryErrFunc(on_link_error, NULL);
        mwPlyUnlock(mask);
    }
    mwg_sfd_init_cnt++;
}

void mwPlyResetSfdFx(DisplayParams *display)
{
    if (mwg_sfd_init_cnt != 0) {
        mwg_sfd_init_cnt = 0;
        mwPlyInitSfdFx(display);
    }
}

void mwPlyFinishSfdFx(void)
{
    Sint32 mask;
    Sint32 i;
    Player *player;

    mwg_sfd_init_cnt--;
    if (mwg_sfd_init_cnt == 0) {
        mask = mwPlyLock();
        mwg_sleep_enable_flag = FALSE;
        for (i = 0; i < PLAYERS; i++) {
            player = &mwg_ply_work.players[i];
            if (player->used == TRUE) {
                mwSfdDestroy(player);
            }
        }
        LSC_Finish();
        SFD_Finish();
        mwMngDeleteIdleFunc(mwSfdExecDecServer);
        mwMngDeleteStartFrameFunc(mwSfdStartFrame);
        mwMngDeleteVsyncFunc(mwSfdVsync);
        mwMngDeleteServerFunc(mwSfdExecServer);
        ADXT_Finish();
        mwRnv2Finish();
        mwGscFinishStatic();
        SJUNI_Finish();
        SJMEM_Finish();
        SJRBF_Finish();
        ((void (*)(Uint32))((Uint32)syCacheInit_P2_ | UNCACHED))(CACHE_ON);
        mwMngFinish();
        mwPlyUnlock(mask);
    }
}
