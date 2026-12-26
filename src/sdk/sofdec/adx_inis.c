/* CRI ADXT 5.77: starts and ends the library, and runs its server in each vertical blank. */
#define NULL ((void *)0)
#define TRUE 1
#define PLAYERS 8
#define VBLANK_EVENT 0x900
#define SERVER_PRIORITY 112

typedef signed char Sint8;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Sint8 used;
    Sint8 state[3];
    Sint32 rest[40];
} Player;

void *memset(void *dst, int value, unsigned long size);
void *syChainAddHandler(Uint32 event, void (*func)(void *obj), Uint32 priority, void *obj);
void syChainDeleteHandler(void *handler);
void ADXCRS_Init(void);
void ADXCRS_Lock(void);
void ADXCRS_Unlock(void);
void SJUNI_Init(void);
void SJUNI_Finish(void);
void SJRBF_Init(void);
void SJRBF_Finish(void);
void SJMEM_Init(void);
void SJMEM_Finish(void);
void ADXERR_Init(void);
void ADXERR_Finish(void);
void ADXERR_CallErrFunc1(const char *text);
void ADXSTM_Init(void);
void ADXSTM_Finish(void);
void ADXSJD_Init(void);
void ADXSJD_Finish(void);
void ADXF_Init(void);
void ADXF_Finish(void);
void ADXRNA_Init(void);
void ADXRNA_Finish(void);
void mwRnaEntryErrFunc(void (*func)(void *obj, char *text), void *obj);
void LSC_Init(void);
void LSC_Finish(void);
void ADXT_ExecServer(void);

/* The text lets a person find the players in a memory dump. */
char adxt_obj_mark[16] = "MARK:adxt_obj";
Player adxt_obj[PLAYERS] = {{0}};
void *adxt_chain = NULL;
Sint32 adxt_init_cnt = 0;
Sint32 adxt_vsync_svr_flag = TRUE;
Sint32 adxt_vsync_cnt = 0;

void ADXT_ConfigVsyncSvr(Sint32 on)
{
    adxt_vsync_svr_flag = on;
}

void adxini_rnaerr_cbfn(void *obj, char *text)
{
    (void)obj;
    ADXERR_CallErrFunc1(text);
}

void ADXT_VsyncProc(void)
{
    adxt_vsync_cnt++;
    ADXT_ExecServer();
}

void ADXT_Init(void)
{
    if (adxt_init_cnt == 0) {
        ADXCRS_Init();
        ADXCRS_Lock();
        SJUNI_Init();
        SJRBF_Init();
        SJMEM_Init();
        ADXERR_Init();
        ADXSTM_Init();
        ADXSJD_Init();
        ADXF_Init();
        ADXRNA_Init();
        mwRnaEntryErrFunc(adxini_rnaerr_cbfn, NULL);
        memset(adxt_obj, 0, sizeof(adxt_obj));
        LSC_Init();
        if (adxt_vsync_svr_flag == TRUE) {
            adxt_chain =
                syChainAddHandler(VBLANK_EVENT, (void (*)(void *))ADXT_VsyncProc, SERVER_PRIORITY, NULL);
        }
        adxt_vsync_cnt = 0;
        ADXCRS_Unlock();
    }
    adxt_init_cnt++;
}

void ADXT_ResetLibrary(void)
{
    adxt_init_cnt = 0;
    ADXT_Init();
}

void ADXT_Finish(void)
{
    adxt_init_cnt--;
    if (adxt_init_cnt != 0)
        return;
    ADXCRS_Lock();
    if (adxt_chain != NULL) {
        syChainDeleteHandler(adxt_chain);
        adxt_chain = NULL;
    }
    LSC_Finish();
    ADXCRS_Unlock();
    ADXRNA_Finish();
    ADXCRS_Lock();
    ADXF_Finish();
    ADXSJD_Finish();
    ADXSTM_Finish();
    ADXERR_Finish();
    SJMEM_Finish();
    SJRBF_Finish();
    SJUNI_Finish();
    ADXCRS_Unlock();
}
