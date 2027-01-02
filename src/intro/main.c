/* INTRO.BIN: shows two legal screens, plays the opening movies and starts Q3_USA.BIN. */
#define NULL 0
#define PORTS 4
#define TRAY_OPEN (-23)
#define UNIT_ATTENTION (-33)

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Uint32 type;
} PeriphInfo;

typedef struct {
    Uint32 id;
    Uint32 support;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
    Uint32 analog[3];
    char *name;
    void *extend;
    Uint32 old;
    PeriphInfo *info;
} PDS_PERIPHERAL;

typedef struct {
    Uint8 ctrl;
    Uint8 led;
    Uint8 key[6];
} PDS_KEYBOARD;

typedef struct {
    Uint32 on;
    Uint32 off;
    Uint32 press;
} PDS_MOUSE;

typedef struct Player Player;

typedef struct {
    void *query[5];
    void (*Destroy)(Player *ply);
    void (*StartFname)(Player *ply, const char *name);
    void (*Stop)(Player *ply);
    Sint32 (*GetStat)(Player *ply);
    void (*GetTime)(Player *ply, Sint32 *count, Sint32 *scale);
    void (*Pause)(Player *ply, Sint32 sw);
    void (*SetOutVol)(Player *ply, Sint32 volume);
} PlayerVtbl;

struct Player {
    PlayerVtbl *vtbl;
};

typedef struct {
    Sint32 ftype;
    Sint32 max_bps;
    Sint32 max_width;
    Sint32 max_height;
    Sint32 frames;
    void *work;
    Sint32 work_size;
    Sint32 compo_mode;
    Sint32 dtype;
} PlayerParams;

typedef struct {
    Sint32 mode;
    Sint32 frame_format;
    Sint32 frame_count;
    Sint32 latency;
    Sint32 reserved[4];
} PlayerInit;

typedef struct {
    const char *name;
    Sint32 width;
    Sint32 height;
} Movie;

static Uint32 s_ports[PORTS] = { 0, 6, 12, 18 };

static Movie s_movies[] = {
    { "IDLOGO.SFD", 320, 240 },
    { "RASTER.SFD", 640, 480 },
    { "IDINTRO.SFD", 320, 240 },
    { NULL, 0, 0 },
};

Player *introPlayer;
PlayerParams introPlayerParams;
int introMovieDone;
int introFadeStart;
int introTicks;
int introMovieIndex;
int introQuit;

void Intro_ShutdownSystem(void);
void *Intro_InitVideo(Sint32 *mode, Sint32 *format, Sint32 *count, Sint32 *latency);
void Intro_ShutdownVideo(void);
void Intro_SetVBlankHandler(void (*fn)(void *));
void Intro_BeginFrame(void);
void Intro_EndFrame(void);
void Intro_WaitRender(void);
void Intro_InitAudio(void);
void Intro_ShutdownAudio(void);
void Intro_ShowScreen(const char *name, float seconds);
Sint32 gsInit(void);
Sint32 gsExitTo(const char *name, const char *dir, Sint32 tries);

void *memset(void *dst, int c, Uint32 n);
void syBtExit(void);
void *syMalloc(Uint32 size);
void syFree(void *p);
Sint32 gdFsGetDrvStat(void);
Sint32 gdFsReqDrvStat(void);
void gdFsEntryErrFuncAll(void (*fn)(void *obj, Sint32 err), void *obj);
const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port);
const PDS_KEYBOARD *pdKbdGetData(Uint32 port);
PDS_MOUSE *pdMouseGetButton(Uint32 port);

void mwPlyPreInitSofdec(void);
void mwPlyInitSfdFx(PlayerInit *init);
void mwPlyFinishSfdFx(void);
void mwPlySetVertexBuffer(void *desc);
void mwPlyEntryErrFunc(void (*fn)(void *obj, char *msg), void *obj);
Sint32 mwPlyCalcWorkCprmSfd(PlayerParams *params);
Player *mwPlyCreateSofdec(PlayerParams *params);
void mwPlyExecTexSvr(void);
void mwPlyExecDrawSvr(void);

void Intro_ExitToBoot(void)
{
    Intro_ShutdownSystem();
    syBtExit();
    for (;;) {
    }
}

void Intro_MovieErrorCallback(void *obj, char *msg)
{
    (void)obj;
    (void)msg;
    Intro_ExitToBoot();
}

void Intro_GDErrorCallback(void *obj, Sint32 err)
{
    (void)obj;
    if (err == TRAY_OPEN || err == UNIT_ATTENTION) {
        Intro_ExitToBoot();
    }
}

void Intro_VBlankHandler(void *arg)
{
    Sint32 stat;

    (void)arg;
    introTicks++;
    stat = gdFsGetDrvStat();
    if (stat == 6 || stat == 0 || stat == 8) {
        gdFsReqDrvStat();
    }
}

/* Buttons A, B, X, Y and Start, any mouse button or any key skip a movie. */
int Intro_SkipPressed(void)
{
    const PDS_PERIPHERAL *per;
    PDS_MOUSE *mouse;
    const PDS_KEYBOARD *kbd;
    const Uint8 *key;
    int i;

    for (i = 0; i < PORTS; i++) {
        per = pdGetPeripheral(s_ports[i]);
        if (per && (per->info->type & 1)) {
            if (per->press & 0x60e) {
                return 1;
            }
        } else if (per && (per->info->type & 0x200)) {
            mouse = pdMouseGetButton(s_ports[i]);
            if (mouse->press) {
                return 1;
            }
        } else if (per && (per->info->type & 0x40)) {
            kbd = pdKbdGetData(s_ports[i]);
            if (kbd) {
                for (key = kbd->key; key < &kbd->key[4]; key++) {
                    if (*key) {
                        return 1;
                    }
                }
                if (kbd->ctrl) {
                    return 1;
                }
            }
        }
    }
    return 0;
}

void main(void)
{
    Sint32 mode;
    Sint32 format;
    Sint32 count;
    Sint32 latency;
    void *desc;
    PlayerInit init;
    const char *name;
    Sint32 stat;

    gsInit();
    mwPlyPreInitSofdec();
    desc = Intro_InitVideo(&mode, &format, &count, &latency);
    Intro_InitAudio();
    Intro_SetVBlankHandler(Intro_VBlankHandler);
    Intro_ShowScreen("LEGALS.PVR", 5.0f);
    Intro_ShowScreen("SFDLOGO.PVR", 2.0f);

    memset(&init, 0, sizeof(init));
    init.mode = mode;
    init.frame_format = format;
    init.frame_count = count;
    init.latency = latency;
    gdFsEntryErrFuncAll(Intro_GDErrorCallback, NULL);
    mwPlyInitSfdFx(&init);
    mwPlySetVertexBuffer(desc);
    mwPlyEntryErrFunc(Intro_MovieErrorCallback, NULL);

    while (!introQuit) {
        name = s_movies[introMovieIndex].name;
        if (name == NULL) {
            break;
        }
        memset(&introPlayerParams, 0, sizeof(introPlayerParams));
        introPlayerParams.dtype = 0;
        introPlayerParams.ftype = 1;
        introPlayerParams.compo_mode = 0;
        introPlayerParams.max_bps = 4096000;
        introPlayerParams.max_width = s_movies[introMovieIndex].width;
        introPlayerParams.max_height = s_movies[introMovieIndex].height;
        introPlayerParams.frames = 8;
        introPlayerParams.work_size = mwPlyCalcWorkCprmSfd(&introPlayerParams);
        introPlayerParams.work = syMalloc(introPlayerParams.work_size);
        introPlayer = mwPlyCreateSofdec(&introPlayerParams);
        if (introPlayer == NULL) {
            Intro_ExitToBoot();
        }
        introPlayer->vtbl->StartFname(introPlayer, name);

        while (!introMovieDone) {
            mwPlyExecTexSvr();
            Intro_BeginFrame();
            mwPlyExecDrawSvr();
            stat = introPlayer->vtbl->GetStat(introPlayer);
            Intro_EndFrame();
            Intro_WaitRender();
            if (!introFadeStart && (stat == 3 || stat == 4 || stat == 0)) {
                introFadeStart = introTicks;
            }
            if (!introFadeStart && Intro_SkipPressed()) {
                introFadeStart = introTicks;
            }
        }
        introPlayer->vtbl->Stop(introPlayer);
        introPlayer->vtbl->Destroy(introPlayer);
        syFree(introPlayerParams.work);
        introPlayer = NULL;
        introPlayerParams.work = NULL;
        introMovieDone = 0;
        introFadeStart = 0;
        introMovieIndex++;
    }

    mwPlyFinishSfdFx();
    Intro_ShutdownAudio();
    Intro_ShutdownVideo();
    if (introQuit) {
        Intro_ExitToBoot();
    }
    name = "\\QUAKE3\\Q3_USA.BIN";
    gsExitTo(name, "\\", 4);
}
