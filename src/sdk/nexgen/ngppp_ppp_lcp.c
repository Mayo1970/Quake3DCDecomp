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

void fn_8c0d43fa(NGpppcp *cp)
{
    cp->state |= 0x20;
}

void fn_8c0d4406(NGpppcp *cp)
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

void fn_8c0d444c(NGpppcp *cp)
{
    (void)cp;
}

void fn_8c0d4450(NGpppcp *cp)
{
    cp->got = cp->want;
}

extern int fn_8c0d4494();
extern int fn_8c0d48a4();
extern void fn_8c0d4750();

NGfn lcp_pfuncs[10] = {
    (NGfn)fn_8c0d43fa, (NGfn)fn_8c0d4406, (NGfn)fn_8c0d444c, (NGfn)fn_8c0d4450,
    (NGfn)fn_8c0d4494, 0, (NGfn)fn_8c0d48a4, (NGfn)fn_8c0d48a4, (NGfn)fn_8c0d4750, 0
};
