/* mwMng: the middleware manager. It runs the server, vertical blank, frame and idle functions of the libraries. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define FUNCS 16
#define FIBERS 5
#define STACK_WORDS 0x1000
#define IDLE_STACK_SIZE 0x4000
#define MESSAGE_SIZE 256
#define NO_INTERRUPTS 15
#define CHAIN_VBLANK 0x900
#define PRIORITY 0x70

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;
typedef char *va_list;
#define va_start(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

typedef void (*Func)(void *obj);
typedef void (*ErrorFunc)(void *obj, char *message);

typedef struct {
    Func func;
    void *obj;
} Entry;

typedef struct {
    ErrorFunc func;
    void *obj;
} ErrorEntry;

typedef struct {
    void *reserved[2];
} FiberInfo;

extern char *mwg_lib_build;

void *memset(void *dst, int value, unsigned long size);
int vsprintf(char *out, const char *format, va_list args);
void *syChainAddHandler(Sint32 id, Func func, Sint32 priority, void *obj);
void syChainDeleteHandler(void *chain);
void syFbrPreInit(void *stack, Sint32 size);
void syFbrInit(FiberInfo *work, Sint32 count);
void *syFbrConvertThreadToFiber(void *obj);
void *syFbrCreateFiber(void *stack, Sint32 size, Func func, void *obj);
void syFbrSwitchToFiber(void *fiber);
void syFbrDelayedSwitchToFiber(void *fiber);
void kmSetWaitVsyncCallback(Func func, void *obj);
void mwMngVsync(void);
void mwMngIdleThread(void *obj);
void mwMngSwitchToIdle(void);
void mwMngDelayedSwitchToMain(void *obj);

char *mwg_mng_build = "\nmwMng Ver.2.05 Build:May 30 2000 12:04:31\n";
void *mwg_mng_chain = NULL;
Sint32 mwg_mng_init_level = 0;
Bool mwg_mng_preinit_flag = FALSE;
Bool mwg_mng_kmwaitcb_flag = TRUE;
Bool mwg_mng_mthrd_master_flag = TRUE;
Bool mwg_mng_mthrd = FALSE;
volatile Bool mwg_mng_thread_exec_flag = FALSE;
volatile Bool mwg_mng_thread_sleep_flag = FALSE;

static Entry servers[FUNCS];
static Entry vsyncs[FUNCS];
static Entry frame_starts[FUNCS];
static Entry idles[FUNCS];
static ErrorEntry on_error;
Sint32 mwg_mng_intStack[STACK_WORDS];
FiberInfo mwg_mng_fbrWork[FIBERS];
void *mwg_mng_fbrSub;
void *mwg_mng_fbrMain;
char mwg_mng_subStack[IDLE_STACK_SIZE];
static char message[MESSAGE_SIZE];
char *mwg_dummy;

void mwlMngLockCs(Sint32 *mask)
{
    *mask = _builtin_get_imask();
    _builtin_set_imask(NO_INTERRUPTS);
}

void mwlMngUnlockCs(const Sint32 *mask)
{
    _builtin_set_imask(*mask);
}

void mwMngEntryErrFn(ErrorFunc func, void *obj)
{
    Sint32 mask;

    mwlMngLockCs(&mask);
    on_error.func = func;
    on_error.obj = obj;
    mwlMngUnlockCs(&mask);
}

void mwMngError(const char *format, ...)
{
    va_list args;
    ErrorEntry *entry;

    memset(message, 0, sizeof(message));
    va_start(args, format);
    vsprintf(message, format, args);
    entry = &on_error;
    if (entry->func != NULL) {
        entry->func(entry->obj, message);
    }
}

/* Each list has the same three functions: add an entry, delete an entry and call all the entries. */
#define FUNCTION_LIST(list, add_name, delete_name, run_name) \
void add_name(Func func, void *obj) \
{ \
    Sint32 mask; \
    Sint32 i; \
    Entry *entry; \
 \
    mwlMngLockCs(&mask); \
    for (i = 0; i < FUNCS; i++) { \
        entry = &list[i]; \
        if (entry->func != NULL) { \
            continue; \
        } \
        entry->func = func; \
        entry->obj = obj; \
        break; \
    } \
    if (i == FUNCS) { \
        mwMngError("mwMng:too many libarary"); \
    } \
    mwlMngUnlockCs(&mask); \
} \
 \
void delete_name(Func func) \
{ \
    Sint32 mask; \
    Sint32 i; \
    Entry *entry; \
 \
    mwlMngLockCs(&mask); \
    for (i = 0; i < FUNCS; i++) { \
        entry = &list[i]; \
        if (entry->func != func) { \
            continue; \
        } \
        entry->func = NULL; \
        entry->obj = NULL; \
    } \
    mwlMngUnlockCs(&mask); \
} \
 \
void run_name(void) \
{ \
    Sint32 i; \
    Entry *entry; \
 \
    for (i = 0; i < FUNCS; i++) { \
        entry = &list[i]; \
        if (entry->func == NULL) { \
            continue; \
        } \
        entry->func(entry->obj); \
    } \
}

FUNCTION_LIST(servers, mwMngEntryServerFunc, mwMngDeleteServerFunc, mwMngExecServer)
FUNCTION_LIST(vsyncs, mwMngEntryVsyncFunc, mwMngDeleteVsyncFunc, mwMngVsync)
FUNCTION_LIST(frame_starts, mwMngEntryStartFrameFunc, mwMngDeleteStartFrameFunc, mwMngStartFrame)

/* Waits until the idle fiber is outside its functions. */
void mwMngSleepIdle(void)
{
    if (mwg_mng_mthrd == TRUE) {
        mwg_mng_thread_sleep_flag = TRUE;
        while (mwg_mng_thread_exec_flag == TRUE) {
            syFbrSwitchToFiber(mwg_mng_fbrSub);
        }
        mwg_mng_thread_sleep_flag = FALSE;
    }
}

FUNCTION_LIST(idles, mwMngEntryIdleFunc, mwMngDeleteIdleFunc, mwMngIdle)

void mwMngIdleThread(void *obj)
{
    (void)obj;
    for (;;) {
        if (mwg_mng_thread_sleep_flag == TRUE) {
            syFbrSwitchToFiber(mwg_mng_fbrMain);
        } else {
            mwg_mng_thread_exec_flag = TRUE;
            mwMngIdle();
            mwg_mng_thread_exec_flag = FALSE;
        }
    }
}

void mwMngSwitchToIdle(void)
{
    syFbrSwitchToFiber(mwg_mng_fbrSub);
}

void mwMngDelayedSwitchToMain(void *obj)
{
    (void)obj;
    syFbrDelayedSwitchToFiber(mwg_mng_fbrMain);
}

void mwMngConfigUsingKmWaitVsyncCb(Bool on)
{
    mwg_mng_kmwaitcb_flag = on;
}

/* The idle fiber runs while the graphics library waits for the vertical blank, which switches back. */
void mwMngInit(void)
{
    if (mwg_mng_init_level == 0) {
        mwg_mng_thread_exec_flag = FALSE;
        mwg_mng_thread_sleep_flag = FALSE;
        memset(servers, 0, sizeof(servers));
        memset(vsyncs, 0, sizeof(vsyncs));
        memset(frame_starts, 0, sizeof(frame_starts));
        memset(idles, 0, sizeof(idles));
        memset(&on_error, 0, sizeof(on_error));
        mwg_mng_chain = syChainAddHandler(CHAIN_VBLANK, (Func)mwMngVsync, PRIORITY, NULL);
        if (mwg_mng_mthrd) {
            syFbrInit(mwg_mng_fbrWork, FIBERS);
            mwg_mng_fbrMain = syFbrConvertThreadToFiber(NULL);
            mwg_mng_fbrSub = syFbrCreateFiber(mwg_mng_subStack, sizeof(mwg_mng_subStack), mwMngIdleThread, NULL);
            if (mwg_mng_kmwaitcb_flag) {
                kmSetWaitVsyncCallback((Func)mwMngSwitchToIdle, NULL);
            }
            mwMngEntryVsyncFunc(mwMngDelayedSwitchToMain, NULL);
        }
    }
    mwg_mng_init_level++;
}

void mwMngFinish(void)
{
    mwg_mng_init_level--;
    if (mwg_mng_init_level == 0) {
        if (mwg_mng_chain != NULL) {
            syChainDeleteHandler(mwg_mng_chain);
            mwg_mng_chain = NULL;
        }
        if (mwg_mng_mthrd && mwg_mng_kmwaitcb_flag) {
            kmSetWaitVsyncCallback(NULL, NULL);
        }
    }
}

void mwMngPreInit(void)
{
    if (!mwg_mng_preinit_flag) {
        mwg_mng_preinit_flag = TRUE;
        if (mwg_mng_mthrd_master_flag) {
            syFbrPreInit(mwg_mng_intStack, STACK_WORDS);
            mwg_mng_mthrd = TRUE;
        }
    }
}

void mwExecMainServer(void)
{
    mwMngExecServer();
    mwg_dummy = mwg_lib_build;
}

void mwStartFrame(void)
{
    mwMngStartFrame();
}

void mwEntryErrFunc(ErrorFunc func, void *obj)
{
    mwMngEntryErrFn(func, obj);
}

void mwInitSystem(void)
{
    mwMngInit();
}

void mwExitSystem(void)
{
    mwMngFinish();
}

void mwExecIdleSvr(void)
{
    mwMngSwitchToIdle();
}

void mwReturnToMain(void)
{
    syFbrSwitchToFiber(mwg_mng_fbrMain);
}

void mwReturnToMainFromIntr(void)
{
    syFbrDelayedSwitchToFiber(mwg_mng_fbrMain);
}
