/* Shinobi syG2 1.02.00 member sy_g2_read. */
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

/* PIO read of count units of width 1, 2 or 4 bytes. srcMode and dstMode: 0 fixed, 1 ascending, 2 descending.
   All G2 DMA is suspended for the copy. */
Sint32 syG2Read(void *g2, void *buf, Sint32 width, Sint32 count, Sint32 srcMode, Sint32 dstMode)
{
    Sint32 old;
    Sint32 ds;
    Sint32 dd;
    Uint32 a;
    Sint32 n;
    Uint8 *d8;
    Uint8 *s8;
    Uint16 *d16;
    Uint16 *s16;
    Uint32 *d32;
    Uint32 *s32;

    if (sygG2WrkPtr->lock == 1) {
        old = get_imask();
        set_imask(MASK_ALL);
    }
    switch (srcMode) {
    case 0: ds = 0; break;
    case 1: ds = 1; break;
    case 2: ds = -1; break;
    }
    switch (dstMode) {
    case 0: dd = 0; break;
    case 1: dd = 1; break;
    case 2: dd = -1; break;
    }
    syG2DmaSuspendAll();
    syG2FifoWaitEmpty();
    a = (Uint32)g2 & PHYS;
    if (a >= AICA_LO && a <= AICA_HI) {
        syG2AicaFifoWaitEmpty();
    }
    switch (width) {
    case 1:
        d8 = buf;
        s8 = g2;
        for (n = 0; n < count; n++) {
            *d8 = *s8;
            s8 += ds;
            d8 += dd;
        }
        break;
    case 2:
        d16 = buf;
        s16 = g2;
        for (n = 0; n < count; n++) {
            *d16 = *s16;
            s16 += ds;
            d16 += dd;
        }
        break;
    case 4:
        d32 = buf;
        s32 = g2;
        for (n = 0; n < count; n++) {
            *d32 = *s32;
            s32 += ds;
            d32 += dd;
        }
        break;
    }
    syG2DmaResumeAll();
    if (sygG2WrkPtr->lock == 1) {
        set_imask(old);
    }
    return G2_OK;
}
