/* NexGen PPP (0xc437c): LCP option defaults and state hooks. */
typedef struct {
    unsigned long flags;
    unsigned short mru;
    unsigned short pad;
    unsigned long accm;
} NGopts;

typedef struct {
    char pad00[0x34];
    unsigned long mtu;
    char pad38[0xa8 - 0x38];
    unsigned long state;
    unsigned long cfg;
    unsigned long padb0;
    unsigned short proto;
    unsigned short padb6;
    unsigned long nopts;
    unsigned long mask;
    char padc0[0xd8 - 0xc0];
    void *cb;
    char paddc[0x13c - 0xdc];
    NGopts want;
    NGopts got;
    NGopts allow;
    NGopts his;
} NGpppcp;

typedef void (*NGfn)(void);
extern NGfn lcp_pfuncs[10];

void ngOnaInit(NGpppcp *cp);
void ngOnaOpen(NGpppcp *cp);
void ngOnaUp(NGpppcp *cp);

void ngLcpRestore(NGpppcp *cp)
{
    cp->proto = 0x21c0;
    cp->cb = lcp_pfuncs;
    cp->nopts = 9;
    cp->mask = 0;
    if (cp->cfg & 1) {
        cp->mask |= 1;
    }
    if (cp->cfg & 4) {
        cp->mask |= 2;
    }
    if (cp->cfg & 2) {
        cp->mask |= 4;
    }
}

void ngLcpInit(NGpppcp *cp)
{
    ngLcpRestore(cp);
    cp->got = cp->want;
    ngOnaInit(cp);
    ngOnaOpen(cp);
    ngOnaUp(cp);
}

void NG_LcpFinished(NGpppcp *cp)
{
    cp->state |= 0x20;
}

void NG_LcpUp(NGpppcp *cp)
{
    cp->his = cp->allow;
    if (!(cp->got.flags & 8)) {
        cp->got.flags &= ~0x3000;
    }
    if (cp->his.flags & 2) {
        cp->mtu = cp->his.mru;
    } else {
        cp->mtu = 1500;
    }
    cp->state |= 2;
}

void NG_LcpDown(NGpppcp *cp)
{
    (void)cp;
}

void NG_LcpResetCI(NGpppcp *cp)
{
    cp->got = cp->want;
}

extern int NG_LcpReqCI();
extern int NG_LcpNakRejCI();
extern void NG_LcpAddCI();

NGfn lcp_pfuncs[10] = {
    (NGfn)NG_LcpFinished, (NGfn)NG_LcpUp, (NGfn)NG_LcpDown, (NGfn)NG_LcpResetCI,
    (NGfn)NG_LcpReqCI, 0, (NGfn)NG_LcpNakRejCI, (NGfn)NG_LcpNakRejCI, (NGfn)NG_LcpAddCI, 0
};
