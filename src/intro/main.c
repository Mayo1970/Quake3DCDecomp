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

Player *intro_8c0669c0;
PlayerParams intro_8c0669c4;
int intro_8c0669e8;
int intro_8c0669ec;
int intro_8c0669f0;
int intro_8c0669f4;
int intro_8c0669f8;

void intro_8c0105ec(void);
void *intro_8c010642(Sint32 *mode, Sint32 *format, Sint32 *count, Sint32 *latency);
void intro_8c01075c(void);
void intro_8c010760(void (*fn)(void *));
void intro_8c01078c(void);
void intro_8c010820(void);
void intro_8c0109f8(void);
void intro_8c010a22(void);
void intro_8c010ae4(void);
void intro_8c010b44(const char *name, float seconds);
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
PDS_MOUSE *fn_8c11e164(Uint32 port);

void mwPlyPreInitSofdec(void);
void mwPlyInitSfdFx(PlayerInit *init);
void mwPlyFinishSfdFx(void);
void mwPlySetVertexBuffer(void *desc);
void mwPlyEntryErrFunc(void (*fn)(void *obj, char *msg), void *obj);
Sint32 mwPlyCalcWorkCprmSfd(PlayerParams *params);
Player *mwPlyCreateSofdec(PlayerParams *params);
void mwPlyExecTexSvr(void);
void mwPlyExecDrawSvr(void);

void intro_8c010080(void)
{
    intro_8c0105ec();
    syBtExit();
    for (;;) {
    }
}

void intro_8c010090(void *obj, char *msg)
{
    (void)obj;
    (void)msg;
    intro_8c010080();
}

void intro_8c0100a0(void *obj, Sint32 err)
{
    (void)obj;
    if (err == TRAY_OPEN || err == UNIT_ATTENTION) {
        intro_8c010080();
    }
}

void intro_8c0100c4(void *arg)
{
    Sint32 stat;

    (void)arg;
    intro_8c0669f0++;
    stat = gdFsGetDrvStat();
    if (stat == 6 || stat == 0 || stat == 8) {
        gdFsReqDrvStat();
    }
}

/* Buttons A, B, X, Y and Start, any mouse button or any key skip a movie. */
int intro_8c0100ee(void)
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
            mouse = fn_8c11e164(s_ports[i]);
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
    desc = intro_8c010642(&mode, &format, &count, &latency);
    intro_8c010a22();
    intro_8c010760(intro_8c0100c4);
    intro_8c010b44("LEGALS.PVR", 5.0f);
    intro_8c010b44("SFDLOGO.PVR", 2.0f);

    memset(&init, 0, sizeof(init));
    init.mode = mode;
    init.frame_format = format;
    init.frame_count = count;
    init.latency = latency;
    gdFsEntryErrFuncAll(intro_8c0100a0, NULL);
    mwPlyInitSfdFx(&init);
    mwPlySetVertexBuffer(desc);
    mwPlyEntryErrFunc(intro_8c010090, NULL);

    while (!intro_8c0669f8) {
        name = s_movies[intro_8c0669f4].name;
        if (name == NULL) {
            break;
        }
        memset(&intro_8c0669c4, 0, sizeof(intro_8c0669c4));
        intro_8c0669c4.dtype = 0;
        intro_8c0669c4.ftype = 1;
        intro_8c0669c4.compo_mode = 0;
        intro_8c0669c4.max_bps = 4096000;
        intro_8c0669c4.max_width = s_movies[intro_8c0669f4].width;
        intro_8c0669c4.max_height = s_movies[intro_8c0669f4].height;
        intro_8c0669c4.frames = 8;
        intro_8c0669c4.work_size = mwPlyCalcWorkCprmSfd(&intro_8c0669c4);
        intro_8c0669c4.work = syMalloc(intro_8c0669c4.work_size);
        intro_8c0669c0 = mwPlyCreateSofdec(&intro_8c0669c4);
        if (intro_8c0669c0 == NULL) {
            intro_8c010080();
        }
        intro_8c0669c0->vtbl->StartFname(intro_8c0669c0, name);

        while (!intro_8c0669e8) {
            mwPlyExecTexSvr();
            intro_8c01078c();
            mwPlyExecDrawSvr();
            stat = intro_8c0669c0->vtbl->GetStat(intro_8c0669c0);
            intro_8c010820();
            intro_8c0109f8();
            if (!intro_8c0669ec && (stat == 3 || stat == 4 || stat == 0)) {
                intro_8c0669ec = intro_8c0669f0;
            }
            if (!intro_8c0669ec && intro_8c0100ee()) {
                intro_8c0669ec = intro_8c0669f0;
            }
        }
        intro_8c0669c0->vtbl->Stop(intro_8c0669c0);
        intro_8c0669c0->vtbl->Destroy(intro_8c0669c0);
        syFree(intro_8c0669c4.work);
        intro_8c0669c0 = NULL;
        intro_8c0669c4.work = NULL;
        intro_8c0669e8 = 0;
        intro_8c0669ec = 0;
        intro_8c0669f4++;
    }

    mwPlyFinishSfdFx();
    intro_8c010ae4();
    intro_8c01075c();
    if (intro_8c0669f8) {
        intro_8c010080();
    }
    name = "\\QUAKE3\\Q3_USA.BIN";
    gsExitTo(name, "\\", 4);
}
