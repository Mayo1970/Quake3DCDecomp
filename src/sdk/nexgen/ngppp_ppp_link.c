typedef struct PPPCtx PPPCtx;

typedef struct {
    unsigned long flags;
    unsigned short mru;
    unsigned long accm;
} LcpOpts;

struct PPPCtx {
    char pad0[12];
    unsigned long flags;
    char pad1[148];
    int state;
    unsigned long lcpstate;
    unsigned long cfg;
    unsigned long ipcpstate;
    char pad3[136];
    LcpOpts want;
    LcpOpts cur;
    LcpOpts hiswant;
    LcpOpts his;
    char pad4[68];
    void (*down_cb)(PPPCtx *);
};

void ngLcpRestore(PPPCtx *);
void ngLcpInit(PPPCtx *);
void ngIpcpInit(PPPCtx *);
void ngOnaClose(PPPCtx *);
void ngChapInit(PPPCtx *);
void ngPapInit(PPPCtx *);

static void NG_PppLinkTerminate(PPPCtx *pp);
static void NG_PppLinkNetwork(PPPCtx *pp);
static void NG_PppLinkDead(PPPCtx *pp);

void ngPppLinkProgress(PPPCtx *pp, unsigned long ev)
{
    if (!ev)
        return;
    pp->flags &= ~1;
    pp->ipcpstate = 0;
    pp->lcpstate = 0;
    if (ev & 0x100) {
        if (pp->state != 1 && pp->down_cb)
            pp->down_cb(pp);
        NG_PppLinkDead(pp);
        return;
    }
    if (ev & 0x18) {
        NG_PppLinkTerminate(pp);
        return;
    }
    if (ev & 0x20) {
        if (pp->down_cb)
            pp->down_cb(pp);
        if (!(pp->cfg & 4)) {
            pp->state = 1;
            return;
        }
        ev = 1;
    }
    if (ev & 1) {
        pp->state = 2;
        ngLcpInit(pp);
        return;
    }
    if (ev & 2) {
        if ((pp->want.flags & 8) && !(pp->cur.flags & 8)) {
            NG_PppLinkTerminate(pp);
            return;
        } else if ((pp->cur.flags & 8) || (pp->his.flags & 8)) {
            if ((pp->cur.flags & 0x2000) || (pp->his.flags & 0x2000))
                ngChapInit(pp);
            else
                ngPapInit(pp);
            pp->state = 8;
            return;
        }
        NG_PppLinkNetwork(pp);
    } else if (ev & 4)
        NG_PppLinkNetwork(pp);
}

static void NG_PppLinkTerminate(PPPCtx *pp)
{
    ngLcpRestore(pp);
    ngOnaClose(pp);
    pp->state = 16;
}

static void NG_PppLinkNetwork(PPPCtx *pp)
{
    ngIpcpInit(pp);
    pp->state = 4;
}

static void NG_PppLinkDead(PPPCtx *pp)
{
    pp->state = 1;
}
