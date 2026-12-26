/* Shinobi syHw: system start-up (register defaults, interrupts, caches, timers) and shutdown. */
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;

#define NULL ((void *)0)
#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define P2_BASE 0xa0000000
#define CCR (*(volatile Uint32 *)0xff00001c)
#define CCR_OCACHE_ON 0x001
#define CCR_P1_COPY_BACK 0x004
#define CCR_ICACHE_ON 0x100
#define OC_TAG(n) (*(volatile Uint32 *)(0xf4000000 + ((n) << 5)))
#define ICR (*(volatile Uint16 *)0xffd00000)
#define IPRA (*(volatile Uint16 *)0xffd00004)
#define IPRB (*(volatile Uint16 *)0xffd00008)
#define IPRC (*(volatile Uint16 *)0xffd0000c)
#define SCSPTR2 (*(volatile Uint16 *)0xffe80020)

typedef struct {
    Uint32 reg;
    Uint32 val;
} RegInit;

void syIntInit(Uint32 mode, void *stack);
void sySqInit(void);
void syCacheInit_P2_(Uint32 form);
void syTmrInit(void);
void syChainInit(void);
Sint32 syG2SysInit(void *prm);
Sint32 syExtChkInit(void);
Sint32 syExtChkExit(void);
void sySqFinish(void);
void syHwCacheFinish(void);

static void cachesOff(void);
static void loadRegs(void);

const char sygHwBuild[] = "\nsyHw Ver 1.08 Build:Sep 29 2000 10:24:06\n";
const Uint32 sygCacheForm = CCR_ICACHE_ON | CCR_P1_COPY_BACK | CCR_OCACHE_ON;
const Uint32 sygIntMode = 0;
void *sygIntStack = NULL;
/* Holly system bus defaults. loadRegs writes them in order and stops at the
   first entry whose reg is 0. */
const RegInit sygHwRegs[] = {
    {0xa05f6800, 0x11ff0000},
    {0xa05f6804, 0x20},
    {0xa05f6810, 0xcff0000},
    {0xa05f6814, 0xcff0000},
    {0xa05f6818, 0x0},
    {0xa05f681c, 0x0},
    {0xa05f6840, 0x0},
    {0xa05f6844, 0x0},
    {0xa05f6848, 0x0},
    {0xa05f684c, 0x0},
    {0xa05f6884, 0x0},
    {0xa05f6888, 0x0},
    {0xa05f68a0, 0x80000000},
    {0xa05f68a4, 0x0},
    {0xa05f68ac, 0x0},
    {0xa05f6910, 0x0},
    {0xa05f6914, 0x0},
    {0xa05f6918, 0x0},
    {0xa05f6920, 0x0},
    {0xa05f6924, 0x0},
    {0xa05f6928, 0x0},
    {0xa05f6930, 0x0},
    {0xa05f6934, 0x0},
    {0xa05f6938, 0x0},
    {0xa05f6940, 0x0},
    {0xa05f6944, 0x0},
    {0xa05f6950, 0x0},
    {0xa05f6954, 0x0},
    {0xa05f6c04, 0xcff0000},
    {0xa05f6c10, 0x0},
    {0xa05f6c14, 0x0},
    {0xa05f6c80, 0xc3500000},
    {0xa05f6c8c, 0x61557f00},
    {0xa05f6ce8, 0x1},
    {0xa05f7800, 0x9f0000},
    {0xa05f7804, 0xcff0000},
    {0xa05f7808, 0x20},
    {0xa05f780c, 0x0},
    {0xa05f7810, 0x5},
    {0xa05f7814, 0x0},
    {0xa05f781c, 0x0},
    {0xa05f7820, 0x9f0000},
    {0xa05f7824, 0xcff0000},
    {0xa05f7828, 0x20},
    {0xa05f782c, 0x0},
    {0xa05f7830, 0x5},
    {0xa05f7834, 0x0},
    {0xa05f783c, 0x0},
    {0xa05f7840, 0x9f0000},
    {0xa05f7844, 0xcff0000},
    {0xa05f7848, 0x20},
    {0xa05f784c, 0x0},
    {0xa05f7850, 0x5},
    {0xa05f7854, 0x0},
    {0xa05f785c, 0x0},
    {0xa05f7890, 0x1b},
    {0xa05f7894, 0x271},
    {0xa05f7898, 0x0},
    {0xa05f789c, 0x1},
    {0xa05f78a0, 0x0},
    {0xa05f78a4, 0x0},
    {0xa05f78a8, 0x0},
    {0xa05f78ac, 0x0},
    {0xa05f78b0, 0x0},
    {0xa05f78b4, 0x0},
    {0xa05f78b8, 0x0},
    {0xa05f78bc, 0x46597f00},
    {0xa05f7c00, 0x4ff0000},
    {0xa05f7c04, 0xcff0000},
    {0xa05f7c08, 0x20},
    {0xa05f7c0c, 0x0},
    {0xa05f7c10, 0x0},
    {0xa05f7c14, 0x0},
    {0xa05f7c80, 0x67027f00},
    {0xa05f6808, 0x0},
    {0xa05f6820, 0x0},
    {0xa05f6c18, 0x0},
    {0xa05f7418, 0x0},
    {0xa05f7818, 0x0},
    {0xa05f7838, 0x0},
    {0xa05f7858, 0x0},
    {0xa05f7c18, 0x0},
    {0xa05f6900, 0xffffffff},
    {0xa05f6908, 0xffffffff},
    {0x00000000, 0x0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
    {0, 0},
};

void syHwInit(void)
{
    loadRegs();
    syIntInit(sygIntMode, sygIntStack);
    sySqInit();
    /* the cache set-up must run uncached, through its P2 alias */
    ((void (*)(Uint32))(P2_BASE | (Uint32)syCacheInit_P2_))(sygCacheForm);
    syTmrInit();
}

void syHwInit2(void)
{
    syChainInit();
    syG2SysInit(NULL);
    syExtChkInit();
}

void syHwFinish(void)
{
    Sint32 old;

    old = get_imask();
    set_imask(15);
    syExtChkExit();
    sySqFinish();
    syHwCacheFinish();
    set_imask(old);
}

void syHwCacheFinish(void)
{
    void (*fn)(void) = cachesOff;
    void (*p2)(void) = (void (*)(void))((Uint32)fn | P2_BASE);

    p2();
}

static void cachesOff(void)
{
    Sint32 n;

    CCR = 0;
    for (n = 0; n < 512; n++)
        OC_TAG(n) = 0;
    CCR = 0x800;
    CCR = 0;
}

static void loadRegs(void)
{
    const RegInit *r;

    ICR = 0;
    IPRA = 0;
    IPRB = 0;
    IPRC = 0;
    SCSPTR2 = 0xc0;
    for (r = sygHwRegs;; r++) {
        if (r->reg == 0)
            break;
        *(volatile Uint32 *)r->reg = r->val;
    }
}
