/* Shinobi syExtInt: one chain handler dispatching the G2 expansion devices' interrupts. */
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef enum { W8 = 1, W16 = 2, W32 = 4 } Width;
typedef enum { FIX, ADD, SUB } AdrMode;

#define NULL ((void *)0)
#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define DEVS 32
/* device n's registers on the G2 bus */
#define DEV_REGS(n) (0xa1000000U + ((n) * 0x400U))
/* byte offsets from DEV_REGS(n); 0x14 reads as interrupt status and writes as the mask */
#define DEV_ID 0x10
#define DEV_IST 0x14
#define DEV_IMR 0x14
#define EV_EXTDEV 0x0b60

typedef struct {
    void (*fn)(void *);
    void *arg;
} Slot;

const unsigned char sygExtIntVer[4] = {2, 0, 0, 0};
const char *sygExtIntBuild = "\nsyExtInt Ver 2.00 Build:Sep 29 2000 10:25:30\n";

Sint32 syG2Read(void *g2, void *buf, Width w, Sint32 n, AdrMode src, AdrMode dst);
Sint32 syG2Write(void *buf, void *g2, Width w, Sint32 n, AdrMode src, AdrMode dst);
Uint32 syChainAddHandler(Sint16 ev, void (*fn)(void *), Uint32 prio, void *arg);
void syChainDeleteHandler(Uint32 id);
Uint32 syExtIntAddHandler(Sint16 ev, void (*fn)(void *), Uint32 prio, void *arg);
void syExtIntDeleteHandler(Uint32 dev);
void syExtIntMasterHandler(void *arg);

static Uint32 users;
static Slot slots[DEVS];
static Uint32 chainId;

Uint32 syExtIntGetDevId(Uint32 dev)
{
    Uint32 v;

    syG2Read((void *)(DEV_REGS(dev) + DEV_ID), &v, W32, 1, FIX, FIX);
    return v;
}

Uint32 syExtIntGetDevIst(Uint32 dev)
{
    Uint32 v;

    syG2Read((void *)(DEV_REGS(dev) + DEV_IST), &v, W32, 1, FIX, FIX);
    return v;
}

void syExtIntSetDevImr(Uint32 dev, Uint32 mask)
{
    syG2Write(&mask, (void *)(DEV_REGS(dev) + DEV_IMR), W32, 1, FIX, FIX);
}

void syExtIntInit(void)
{
    Uint16 old;
    Sint32 d;

    old = get_imask();
    set_imask(15);
    for (d = 1; d < DEVS; d++) {
        slots[d].fn = NULL;
        slots[d].arg = NULL;
    }
    set_imask(old);
}

Uint32 syExIntAddHandler(Sint16 ev, void (*fn)(void *), Uint32 prio, void *arg)
{
    return syExtIntAddHandler(ev, fn, prio, arg);
}

/* ev isn't range-checked. If the chain pool is full, chainId is 0, but the add still counts in users and returns ev. */
Uint32 syExtIntAddHandler(Sint16 ev, void (*fn)(void *), Uint32 prio, void *arg)
{
    Uint16 old;

    (void)prio;
    old = get_imask();
    set_imask(15);
    slots[ev].fn = fn;
    slots[ev].arg = arg;
    if (users == 0)
        chainId = syChainAddHandler(EV_EXTDEV, syExtIntMasterHandler, 16, NULL);
    syExtIntSetDevImr(ev, 1);
    users++;
    set_imask(old);
    return ev;
}

void syExtIntMasterHandler(void *arg)
{
    /* stepped alongside d, but its value is never used */
    volatile Uint32 regs;
    Uint32 d;

    (void)arg;
    for (regs = DEV_REGS(1), d = 1; d < DEVS; d++, regs += 0x400U) {
        if (slots[d].fn) {
            if (syExtIntGetDevIst(d) & 1)
                slots[d].fn(slots[d].arg);
        }
    }
}

void syExIntDeleteHandler(Uint32 dev)
{
    syExtIntDeleteHandler(dev);
}

void syExtIntDeleteHandler(Uint32 dev)
{
    Uint16 old;

    old = get_imask();
    set_imask(15);
    slots[dev].fn = NULL;
    slots[dev].arg = NULL;
    syExtIntSetDevImr(dev, 0);
    users--;
    if (users == 0)
        syChainDeleteHandler(chainId);
    set_imask(old);
}

void syExtIntFinish(void)
{
    Uint16 old;
    Sint32 d;

    old = get_imask();
    set_imask(15);
    for (d = 1; d < DEVS; d++) {
        slots[d].fn = NULL;
        slots[d].arg = NULL;
    }
    users = 0;
    syChainDeleteHandler(chainId);
    set_imask(old);
}
