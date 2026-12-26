/* Shinobi syG2 1.02.00 member sy_g2_sys_init. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef long Bool;

#define NULL ((void *)0)
#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define MASK_ALL 15
#define CHANNELS 4
#define G2_OK 0
#define G2_ALREADY_OPEN 0x00090101
#define G2_NOT_OPEN 0x00090102
#define G2_BUSY 0x00090180
#define PHYS 0x1fffffff
#define AICA_LO 0x07000000
#define AICA_HI 0x08800000
#define FIFO_STAT (*(volatile Uint32 *)0xa05f688c)

typedef struct {
    Uint32 g2, root, size, dir, mode, enable, start, suspend;
} G2Regs;

typedef struct {
    G2Regs ch[CHANNELS];
} G2Bank;

typedef void (*G2Done)(void *arg);

typedef struct {
    Sint32 type;
    Uint32 g2;
    Uint32 root;
    Uint32 size;
    Uint32 dir;
    Uint32 mode;
    Sint32 burst;
    G2Done done;
    void *done_arg;
    Uint32 chain;
    Bool open;
    Bool busy;
    Bool ended;
} G2Chan;

typedef struct {
    volatile G2Bank *regs;
    G2Chan ch[CHANNELS];
    Bool lock;
    Uint32 reserved;
    Uint32 started[CHANNELS];
    Uint32 ended[CHANNELS];
    Uint32 spare[CHANNELS];
    Uint32 g2_waits;
    Uint32 aica_waits;
} G2Work;

typedef G2Chan *SYG2DMA;

extern G2Work *sygG2WrkPtr;
extern const char *sygG2Build;
extern Uint8 sygG2WrkImg[sizeof(G2Work) + 32];
extern Bool sygG2DmaSuspendAll;

Sint32 syG2FifoIsEmpty(Bool *flg);
Sint32 syG2AicaFifoIsEmpty(Bool *flg);
Sint32 syG2FifoWaitEmpty(void);
Sint32 syG2AicaFifoWaitEmpty(void);
Sint32 syG2DmaIsBusy(SYG2DMA h, Bool *flg);
Sint32 syG2DmaSuspend(SYG2DMA h);
Sint32 syG2DmaResume(SYG2DMA h);
Sint32 syG2DmaSuspendAll(void);
Sint32 syG2DmaResumeAll(void);
Sint32 syG2DmaReset(G2Chan *c);
Sint32 syG2DmaSetProtect(Uint32 first, Uint32 last);
void syG2DmaEndIntrruptHandler(void *arg);

Uint32 syChainAddHandler(Sint32 ev, void (*fn)(void *), Uint32 prio, void *arg);
void *memset(void *p, int c, unsigned long n);
unsigned long strlen(const char *s);

Sint32 syG2SysInit(void *prm)
{
    Sint32 old;
    Sint32 n;

    (void)prm;
    old = get_imask();
    set_imask(MASK_ALL);
    /* keeps the version string linked */
    strlen(sygG2Build);
    sygG2WrkPtr = (G2Work *)(((Uint32)sygG2WrkImg + 31) & ~31);
    memset(sygG2WrkPtr, 0xff, sizeof(G2Work));
    sygG2WrkPtr->regs = (volatile G2Bank *)0xa05f7800;
    sygG2WrkPtr->lock = 1;
    sygG2WrkPtr->reserved = 0;
    for (n = 0; n < CHANNELS; n++) {
        sygG2WrkPtr->ch[n].type = n;
        sygG2WrkPtr->ch[n].open = 0;
        sygG2WrkPtr->ch[n].busy = 0;
        sygG2WrkPtr->ch[n].ended = 0;
        sygG2WrkPtr->ch[n].g2 = 0;
        sygG2WrkPtr->ch[n].root = 0;
        sygG2WrkPtr->ch[n].size = 0;
        sygG2WrkPtr->ch[n].dir = 0;
        sygG2WrkPtr->ch[n].mode = 0;
        sygG2WrkPtr->ch[n].burst = 3;
        sygG2WrkPtr->ch[n].done = NULL;
        sygG2WrkPtr->ch[n].done_arg = NULL;
        syG2DmaReset(&sygG2WrkPtr->ch[n]);
        sygG2WrkPtr->started[n] = 0;
        sygG2WrkPtr->spare[n] = 0;
        sygG2WrkPtr->ended[n] = 0;
    }
    sygG2WrkPtr->g2_waits = 0;
    sygG2WrkPtr->aica_waits = 0;
    syG2DmaSetProtect(0x0c000000, 0x0cffffff);
    sygG2WrkPtr->lock = 1;
    sygG2WrkPtr->ch[0].chain = syChainAddHandler(0x0a60, syG2DmaEndIntrruptHandler, 16, &sygG2WrkPtr->ch[0]);
    sygG2WrkPtr->ch[1].chain = syChainAddHandler(0x0a80, syG2DmaEndIntrruptHandler, 16, &sygG2WrkPtr->ch[1]);
    sygG2WrkPtr->ch[2].chain = syChainAddHandler(0x0aa0, syG2DmaEndIntrruptHandler, 16, &sygG2WrkPtr->ch[2]);
    sygG2WrkPtr->ch[3].chain = syChainAddHandler(0x0ac0, syG2DmaEndIntrruptHandler, 16, &sygG2WrkPtr->ch[3]);
    sygG2DmaSuspendAll = 0;
    /* no goto uses this label, but it changes how SHC returns 0 */
exit:
    set_imask(old);
    return G2_OK;
}
