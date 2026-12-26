/* INTRO.BIN: hardware start-up and shutdown over Shinobi, after the SDK's sample start-up code. */
#define KEEP 32
#define ALIGNED(buf) ((void *)(((Uint32)(buf) & ~(KEEP - 1)) + KEEP))
#define HEAP_START ((((Uint32)_BSG_END | 0x80000000) & ~(KEEP - 1)) + KEEP)
#define HEAP_END (((Uint32)_BSG_END & 0xe0000000) | 0x0d000000)
#define TRAY_OPEN (-23)
#define UNIT_ATTENTION (-33)

typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;

extern Uint8 *_BSG_END;

Uint8 intro_8c0669fc[0xc020];
Uint8 intro_8c072a1c[0xc020];
Uint8 intro_8c07ea3c[0x1394];
Uint8 intro_8c07fdd0[0x2c30];

void intro_8c010080(void);

void syHwInit(void);
void syHwInit2(void);
void syHwFinish(void);
void syRtcInit(void);
void syRtcFinish(void);
void syMallocInit(void *mem, Uint32 size);
void syMallocFinish(void);
void syStartGlobalConstructor(void);
void syStartGlobalDestructor(void);
void pdInitPeripheral(Sint32 logic, void *recvbuf, void *sendbuf);
void pdExitPeripheral(void);
void pdKbdInit(void);
void fn_8c11e0e8(void);
Sint32 gdFsInit(Sint32 files, void *work, Sint32 entries, void *dir);
void gdFsFinish(void);
int fn_8c0b7c52(Uint32 mode);
int kmSetDisplayMode(int mode, int bpp, int dither, int aa);
int fn_8c0b8420(long n);

void intro_8c0104a8(Sint32 mode, Sint32 format, Sint32 count)
{
    void *work;
    void *dir;
    Sint32 err;
    int i;

    _builtin_set_imask(15);
    syHwInit();
    syMallocInit((void *)HEAP_START, HEAP_END - HEAP_START);
    syStartGlobalConstructor();
    fn_8c0b7c52(0);
    kmSetDisplayMode(mode, format, 0, 0);
    fn_8c0b8420(count);
    syHwInit2();
    pdInitPeripheral(0, intro_8c0669fc, intro_8c072a1c);
    syRtcInit();
    _builtin_set_imask(0);
    pdKbdInit();
    fn_8c11e0e8();

    work = ALIGNED(intro_8c07ea3c);
    dir = ALIGNED(intro_8c07fdd0);
    for (i = 8; i > 0; i--) {
        err = gdFsInit(8, work, 256, dir);
        if (err == TRAY_OPEN || err == UNIT_ATTENTION) {
            intro_8c010080();
        } else if (err == 0) {
            break;
        }
    }
    if (i == 0) {
        intro_8c010080();
    }
}

void intro_8c0105ec(void)
{
    gdFsFinish();
    syRtcFinish();
    pdExitPeripheral();
    syStartGlobalDestructor();
    syMallocFinish();
    syHwFinish();
    _builtin_set_imask(15);
}
