/* Shinobi syChain: per-event handler chains, run in ascending priority. */
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;

#define NULL ((void *)0)
#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define get_vbr() _builtin_get_vbr()
/* handler word for an exception code; one below 0x200 must be signed, or the subtraction wraps */
#define VECTOR(code) (*(Uint32 *)((Uint32)get_vbr() + 0x200 + (((code) - 0x200) >> 3)))

#define POOL 256
#define IN_USE 0x80000000
#define SLOT(ev) ((ev) >> 4)
#define CODE(slot) ((slot) << 4)
#define SLOTS 192
#define EV_VBLANK 0x900
#define EV_HBLANK 0x920
#define EV_NRM 0xa00
#define EV_EXT 0xb00
#define IRQ6 0x320
#define IRQ4 0x360
#define IRQ2 0x3a0
/* Holly interrupt status and level-4 enable words */
#define ISTNRM (*(Uint32 *)0xa05f6900)
#define ISTEXT (*(Uint32 *)0xa05f6904)
#define IML4NRM (*(Uint32 *)0xa05f6920)
#define IML4EXT (*(Uint32 *)0xa05f6924)
#define GROUP(ev) ((ev) >> 8)
#define BIT(ev) ((Uint8)(ev) >> 5)

typedef struct Link {
    void (*fn)(void *);
    struct Link *next;
    void *arg;
    Uint32 prio;
} SYS_CHAIN_ISR;

typedef Sint16 SY_CHAIN_EVENT;

Sint32 kmSetVSyncCallback(void (*cb)(void *), void *arg);
Sint32 kmSetHSyncCallback(void (*cb)(void *), void *arg);
void syIntBrkRteRte(void);

const char *const sygChainBuild = "\nsyChain Ver 1.50 Build:Sep 29 2000 10:23:05\n";
const Uint8 sygChainVer[4] = {1, 5, 0, 0};

SYS_CHAIN_ISR sygChainIsrPool[POOL];
SYS_CHAIN_ISR *sygChainKeyTbl[SLOTS];

void syChainMasterHandler(SY_CHAIN_EVENT ev);
void syChainMasterHandlerPVR_V(void *arg);
void syChainMasterHandlerPVR_H(void *arg);
void syChainClx1Handler(SY_CHAIN_EVENT ev);

void syChainInit(void)
{
    Uint16 old = get_imask();
    Uint32 k;

    set_imask(15);
    for (k = 0; k < POOL; k++)
        sygChainIsrPool[k].prio = 0;
    for (k = 0; k < SLOTS; k++)
        sygChainKeyTbl[k] = NULL;
    set_imask(old);
}

Uint32 syChainAddHandler(SY_CHAIN_EVENT ev, void (*fn)(void *), Uint32 prio, void *arg)
{
    Uint16 old = get_imask();
    SYS_CHAIN_ISR *at;
    SYS_CHAIN_ISR *prev;
    Uint32 k;
    Uint32 id;

    set_imask(15);
    at = sygChainKeyTbl[SLOT(ev)];
    prev = at;
    while (at != NULL && at->prio < (prio | IN_USE)) {
        prev = at;
        at = at->next;
    }
    for (k = 1; k < POOL; k++) {
        if (!(sygChainIsrPool[k].prio & IN_USE))
            break;
    }
    if (k < POOL) {
        if (at == NULL && prev == NULL) {
            if (ev < EV_VBLANK)
                VECTOR(ev) = (Uint32)syChainMasterHandler;
            else if (ev == EV_VBLANK)
                kmSetVSyncCallback(syChainMasterHandlerPVR_V, NULL);
            else if (ev == EV_HBLANK)
                kmSetHSyncCallback(syChainMasterHandlerPVR_H, NULL);
            else
                VECTOR(IRQ4) = (Uint32)syChainClx1Handler;
            sygChainKeyTbl[SLOT(ev)] = &sygChainIsrPool[k];
            sygChainIsrPool[k].next = NULL;
            sygChainIsrPool[k].fn = fn;
            sygChainIsrPool[k].arg = arg;
            sygChainIsrPool[k].prio = prio | IN_USE;
            if (GROUP(ev) == 0xa)
                IML4NRM |= 1 << (BIT(ev) + 12);
            else if (GROUP(ev) == 0xb)
                IML4EXT |= 1 << BIT(ev);
        } else if (at == sygChainKeyTbl[SLOT(ev)]) {
            sygChainIsrPool[k].next = at;
            sygChainKeyTbl[SLOT(ev)] = &sygChainIsrPool[k];
            sygChainIsrPool[k].fn = fn;
            sygChainIsrPool[k].arg = arg;
            sygChainIsrPool[k].prio = prio | IN_USE;
        } else {
            prev->next = &sygChainIsrPool[k];
            sygChainIsrPool[k].next = at;
            sygChainIsrPool[k].fn = fn;
            sygChainIsrPool[k].arg = arg;
            sygChainIsrPool[k].prio = prio | IN_USE;
        }
        id = k;
    } else {
        id = 0;
    }
    set_imask(old);
    return id;
}

void syChainMasterHandler(SY_CHAIN_EVENT ev)
{
    SYS_CHAIN_ISR *p = sygChainKeyTbl[SLOT(ev)];

    while (p != NULL) {
        p->fn(p->arg);
        p = p->next;
    }
}

void syChainMasterHandlerPVR_V(void *arg)
{
    SYS_CHAIN_ISR *p;

    (void)arg;
    set_imask(6);
    p = sygChainKeyTbl[SLOT(EV_VBLANK)];
    while (p != NULL) {
        p->fn(p->arg);
        p = p->next;
    }
}

void syChainMasterHandlerPVR_H(void *arg)
{
    SYS_CHAIN_ISR *p;

    (void)arg;
    set_imask(6);
    p = sygChainKeyTbl[SLOT(EV_HBLANK)];
    while (p != NULL) {
        p->fn(p->arg);
        p = p->next;
    }
}

/* level-4 Holly interrupt: enabled normal sources from bit 12 up; external ones only when
   none of those is pending */
void syChainClx1Handler(SY_CHAIN_EVENT ev)
{
    Uint32 bits;
    int n;

    switch (SLOT(ev)) {
    case SLOT(IRQ6):
        break;
    case SLOT(IRQ4):
        set_imask(4);
        bits = (ISTNRM & IML4NRM) >> 12;
        if (bits != 0) {
            for (n = 0; (1 << n) != (1 << 7); n++) {
                if (bits & (1 << n))
                    syChainMasterHandler(EV_NRM + (n << 5));
            }
        } else {
            bits = ISTEXT & IML4EXT;
            for (n = 0; (1 << n) != (1 << 4); n++) {
                if (bits & (1 << n))
                    syChainMasterHandler(EV_EXT + (n << 5));
            }
        }
        break;
    case SLOT(IRQ2):
        break;
    }
}

void syChainDeleteHandler(Uint32 id)
{
    Uint16 old = get_imask();
    Uint32 k;

    set_imask(15);
    for (k = 1; k < POOL; k++) {
        if (sygChainIsrPool[k].next == &sygChainIsrPool[id] &&
            (sygChainIsrPool[k].prio & IN_USE))
            break;
    }
    if (k != POOL) {
        sygChainIsrPool[k].next = sygChainIsrPool[id].next;
        sygChainIsrPool[id].prio = 0;
    } else {
        /* slot 0 is never searched, as on the disc */
        for (k = 1; k < SLOTS; k++) {
            if (sygChainKeyTbl[k] == &sygChainIsrPool[id]) {
                sygChainKeyTbl[k] = sygChainIsrPool[id].next;
                sygChainIsrPool[id].prio = 0;
                if (sygChainKeyTbl[k] == NULL) {
                    if (k == SLOT(EV_VBLANK)) {
                        kmSetVSyncCallback(NULL, NULL);
                    } else if (k == SLOT(EV_HBLANK)) {
                        kmSetHSyncCallback(NULL, NULL);
                    } else {
                        SY_CHAIN_EVENT ev = CODE(k);

                        if (GROUP(ev) == 0xa)
                            IML4NRM &= ~(1 << (BIT(ev) + 12));
                        else if (GROUP(ev) == 0xb)
                            IML4EXT &= ~(1 << BIT(ev));
                        /* CODE(k) is unsigned here, so for codes below 0x200 VECTOR's
                           address is 0x20000000 too high, as on the disc */
                        VECTOR(CODE(k)) = (Uint32)syIntBrkRteRte;
                    }
                }
                break;
            }
        }
        if (k == SLOTS) {
        }
    }
    set_imask(old);
}
