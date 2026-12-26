/* Shinobi syG2 1.02.00 member sy_g2_dma_open. */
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

Sint32 syG2DmaOpen(SYG2DMA *h, Sint32 type)
{
    Sint32 rc = G2_OK;
    Sint32 old;
    G2Chan *c;

    old = get_imask();
    set_imask(MASK_ALL);
    c = &sygG2WrkPtr->ch[type];
    if (c->open == 1) {
        rc = G2_ALREADY_OPEN;
    } else {
        /* the library looks up the channel again for every store here except open = 1 */
        sygG2WrkPtr->ch[c->type].type = c->type;
        sygG2WrkPtr->ch[c->type].open = 0;
        sygG2WrkPtr->ch[c->type].busy = 0;
        sygG2WrkPtr->ch[c->type].ended = 0;
        sygG2WrkPtr->ch[c->type].g2 = 0;
        sygG2WrkPtr->ch[c->type].root = 0;
        sygG2WrkPtr->ch[c->type].size = 0;
        sygG2WrkPtr->ch[c->type].dir = 0;
        sygG2WrkPtr->ch[c->type].mode = 0;
        sygG2WrkPtr->ch[c->type].burst = 3;
        sygG2WrkPtr->ch[c->type].done = NULL;
        sygG2WrkPtr->ch[c->type].done_arg = NULL;
        c->open = 1;
        *h = c;
    }
    set_imask(old);
    return rc;
}
