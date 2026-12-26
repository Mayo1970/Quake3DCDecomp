/* NexGen flash configuration: dial settings and two accounts in flash blocks 128 to 234. The dead if (0) block is inferred. */
typedef struct {
    void *(*alloc)(int size);
    void (*free)(void *p);
} NGmemfns;

typedef struct {
    char user[16];
    char passwd[16];
    char dial[32];
    char prefix[32];
    char pulse;
    char tone;
} NGdialcfg;

typedef struct {
    char name[28];
    char user[16];
    char passwd[40];
    char phone1[40];
    char phone2[40];
    char dns1[16];
    char dns2[16];
} NGacct;

typedef struct {
    int magic;
    char name[28];
    char user[16];
    char str[3][40];
    unsigned long dns1;
    unsigned long dns2;
    char pad[180];
} NGfacct;

typedef struct {
    unsigned long flags;
    NGfacct acct0;
    NGfacct acct1;
} NGflash;

extern char *g_8c5292ec;
extern char *g_8c5292f0;
char g_8c117efc[] = "@sega.net";
char g_8c117f06[] = "PWBrowser";
char g_8c117f10 = 28;
void *(*g_8c117f14)(int size) = 0;
void (*g_8c117f18)(void *p) = 0;
int g_8c117f1c = 0;
int g_8c117f20 = 0;
extern int fmMngExecServer(void);
extern int fmMngRead(int block, void *buf);
extern int fmMngWrite(int block, void *buf);
extern int fmMngInit(int mode, void *work);
extern void fmMngFinish(void);
extern char *fn_8c0d8af0(char *dst, const char *src);
extern char *fn_8c0d8b06(char *dst, const char *src, int n);
extern int ngInetNTOA(unsigned long addr, char *buf, int len);
extern int ngInetATON(char *s, unsigned long *addr);
extern void *memset(void *, int, unsigned long);
extern unsigned long strlen(const char *);

#pragma inline(fn_8c0d6f8a, fn_8c0d6f94)
NGflash *fn_8c0d6f8a(void);
char *fn_8c0d6f94(void);

int fn_8c0d743c(char *a, char *b, int n);
int fn_8c0d7458(char *s, char *suffix);

int fn_8c0d6ed8(void)
{
    int r;

    do {
        r = fmMngExecServer();
        if (r == 3)
            return -1;
    } while (r != 1);
    return 0;
}

int fn_8c0d6efe(void)
{
    unsigned int i;
    unsigned int blk;
    char *p;

    p = g_8c5292f0;
    blk = 107;
    for (i = 0; i < blk; i++) {
        fmMngRead(blk + 21 + i, p);
        if (fn_8c0d6ed8())
            return -1;
        p += 60;
    }
    return 0;
}

int fn_8c0d6f44(void)
{
    unsigned int i;
    unsigned int blk;
    char *p;

    p = g_8c5292f0;
    blk = 107;
    for (i = 0; i < blk; i++) {
        fmMngWrite(blk + 21 + i, p);
        if (fn_8c0d6ed8())
            return -1;
        p += 60;
    }
    return 0;
}

NGflash *fn_8c0d6f8a(void)
{
    return (NGflash *)(g_8c5292f0 + 0xf00);
}

char *fn_8c0d6f94(void)
{
    return g_8c5292f0;
}

int fn_8c0d6f9a(NGmemfns *mf)
{
    int err;
    g_8c117f14 = mf->alloc;
    g_8c117f18 = mf->free;
    g_8c5292ec = g_8c117f14(0x4000);
    g_8c5292f0 = g_8c117f14(0x4000);
    err = fmMngInit(2, g_8c5292ec);
    if (err == 0) {
        if (fn_8c0d6efe())
            return -10030;
    } else
        return -10030;
    g_8c117f1c = 1;
    g_8c117f20 = 0;
    return 0;
}

int fn_8c0d701c(NGdialcfg *cfg)
{
    char *p;
    NGflash *fl;

    if (!g_8c117f1c)
        return -10005;
    p = fn_8c0d6f94();
    if (fn_8c0d743c(p, g_8c117f06, 10))
        return -10011;
    fn_8c0d8af0(cfg->user, p + 44);
    fn_8c0d8af0(cfg->passwd, p + 12);
    fn_8c0d8af0(cfg->dial, p + 0xd6);
    fn_8c0d8af0(cfg->prefix, p + 0xb6);
    cfg->tone = p[11];
    fl = fn_8c0d6f8a();
    cfg->pulse = (fl->flags & 0x100) != 0;
    return 0;
}

int fn_8c0d70a8(NGdialcfg *cfg)
{
    char *p;
    NGflash *fl;

    if (!g_8c117f1c)
        return -10005;
    p = fn_8c0d6f94();
    if (fn_8c0d743c(p, g_8c117f06, 10)) {
        memset(p, 0, 0x109);
        fn_8c0d8af0(p, g_8c117f06);
        p[10] = g_8c117f10;
    }
    fn_8c0d8af0(p + 44, cfg->user);
    fn_8c0d8af0(p + 12, cfg->passwd);
    fn_8c0d8af0(p + 0xd6, cfg->dial);
    fn_8c0d8af0(p + 0xb6, cfg->prefix);
    p[11] = cfg->tone;
    fl = fn_8c0d6f8a();
    if (cfg->pulse)
        fl->flags |= 0x100;
    else
        fl->flags &= ~0x100;
    g_8c117f20 = 1;
    return 0;
}

int fn_8c0d7172(int idx, NGacct *acct)
{
    NGfacct *a;
    NGflash *base;
    unsigned long ip;
    char *q;
    if (!g_8c117f1c)
        return -10005;
    base = fn_8c0d6f8a();
    switch (idx) {
    case 0:
        a = &base->acct0;
        break;
    case 1:
        a = &base->acct1;
        break;
    default:
        return -10001;
    }
    q = fn_8c0d8b06(acct->name, a->name, 27);
    *q = 0;
    q = fn_8c0d8b06(acct->user, a->user, 15);
    *q = 0;
    q = fn_8c0d8b06(acct->passwd, a->str[0], 39);
    *q = 0;
    q = fn_8c0d8b06(acct->phone1, a->str[1], 39);
    *q = 0;
    q = fn_8c0d8b06(acct->phone2, a->str[2], 39);
    *q = 0;
    ip = a->dns1;
    ngInetNTOA(ip, acct->dns1, 16);
    ip = a->dns2;
    ngInetNTOA(ip, acct->dns2, 16);
    if (a->magic != 0x41474553 || !a->name[0] || (a->str[0][0] == 0 && a->str[1][0] == 0 && a->str[2][0] == 0))
        return -10002;
    if (fn_8c0d7458(acct->name, g_8c117efc))
        return 10001;
    return 10000;
}

int fn_8c0d72a6(int idx, NGacct *acct)
{
    unsigned long dns2;
    unsigned long dns1;
    NGflash *base;
    NGfacct *a;
    char *q;
    int err;
    dns1 = 0;
    dns2 = 0;
    if (!g_8c117f1c)
        return -10005;
    base = fn_8c0d6f8a();
    switch (idx) {
    case 0:
        a = &base->acct0;
        break;
    case 1:
        a = &base->acct1;
        break;
    default:
        return -10001;
    }
    if (acct->dns1[0]) {
        int err1 = ngInetATON(acct->dns1, &dns1);
        if (err1)
            return err1;
    }
    if (acct->dns2[0]) {
        err = ngInetATON(acct->dns2, &dns2);
        if (err)
            return err;
    }
    if (a->magic != 0x41474553) {
        memset(a, 0, 0x164);
        a->magic = 0x41474553;
    }
    q = fn_8c0d8b06(a->name, acct->name, 27);
    *q = 0;
    q = fn_8c0d8b06(a->user, acct->user, 15);
    *q = 0;
    q = fn_8c0d8b06(a->str[0], acct->passwd, 39);
    *q = 0;
    q = fn_8c0d8b06(a->str[1], acct->phone1, 39);
    *q = 0;
    q = fn_8c0d8b06(a->str[2], acct->phone2, 39);
    *q = 0;
    a->dns1 = dns1;
    a->dns2 = dns2;
    g_8c117f20 = 1;
    return 0;
}

void fn_8c0d73e0(void)
{
    g_8c117f20 = 0;
    if (g_8c117f1c)
        fn_8c0d6efe();
}

int fn_8c0d73f6(void)
{
    int r = 0;

    if (g_8c117f20) {
        r = fn_8c0d6f44();
        g_8c117f20 = 0;
    }
    return r;
}

void fn_8c0d7414(void)
{
    fn_8c0d73f6();
    fmMngFinish();
    g_8c117f1c = 0;
    g_8c117f18(g_8c5292f0);
    g_8c117f18(g_8c5292ec);
}

int fn_8c0d743c(char *a, char *b, int n)
{
    char *q;

    q = b;
    if (0) {
        q = b;
    }
    if (n) {
        do {
            if (*a++ != *q++)
                return 1;
        } while (--n);
    }
    return 0;
}

int fn_8c0d7458(char *s, char *suffix)
{
    int ls;
    int lt;
    char *p;
    char *q;

    ls = strlen(s);
    lt = strlen(suffix);
    if (ls < lt)
        return 0;
    p = s + ls;
    q = suffix + lt;
    if (lt) {
        do {
            p--;
            q--;
            if (*p != *q) return 0;
        } while (--lt);
    }
    return 1;
}
