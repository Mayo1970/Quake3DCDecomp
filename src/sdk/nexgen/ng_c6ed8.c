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

extern char *flashCfgWork;
extern char *flashCfgData;
char segaNetDomain[] = "@sega.net";
char browserSignature[] = "PWBrowser";
char browserHeaderByte = 28;
void *(*flashCfgAlloc)(int size) = 0;
void (*flashCfgFree)(void *p) = 0;
int flashCfgReady = 0;
int flashCfgDirty = 0;
extern int fmMngExecServer(void);
extern int fmMngRead(int block, void *buf);
extern int fmMngWrite(int block, void *buf);
extern int fmMngInit(int mode, void *work);
extern void fmMngFinish(void);
extern char *Signup_CopyStr(char *dst, const char *src);
extern char *Signup_CopyStrN(char *dst, const char *src, int n);
extern int ngInetNTOA(unsigned long addr, char *buf, int len);
extern int ngInetATON(char *s, unsigned long *addr);
extern void *memset(void *, int, unsigned long);
extern unsigned long strlen(const char *);

#pragma inline(FlashCfg_GetAccounts, FlashCfg_GetBrowser)
NGflash *FlashCfg_GetAccounts(void);
char *FlashCfg_GetBrowser(void);

int FlashCfg_BytesDiffer(char *a, char *b, int n);
int FlashCfg_HasSuffix(char *s, char *suffix);

int FlashCfg_Wait(void)
{
    int r;

    do {
        r = fmMngExecServer();
        if (r == 3)
            return -1;
    } while (r != 1);
    return 0;
}

int FlashCfg_ReadBlocks(void)
{
    unsigned int i;
    unsigned int blk;
    char *p;

    p = flashCfgData;
    blk = 107;
    for (i = 0; i < blk; i++) {
        fmMngRead(blk + 21 + i, p);
        if (FlashCfg_Wait())
            return -1;
        p += 60;
    }
    return 0;
}

int FlashCfg_WriteBlocks(void)
{
    unsigned int i;
    unsigned int blk;
    char *p;

    p = flashCfgData;
    blk = 107;
    for (i = 0; i < blk; i++) {
        fmMngWrite(blk + 21 + i, p);
        if (FlashCfg_Wait())
            return -1;
        p += 60;
    }
    return 0;
}

NGflash *FlashCfg_GetAccounts(void)
{
    return (NGflash *)(flashCfgData + 0xf00);
}

char *FlashCfg_GetBrowser(void)
{
    return flashCfgData;
}

int FlashCfg_Init(NGmemfns *mf)
{
    int err;
    flashCfgAlloc = mf->alloc;
    flashCfgFree = mf->free;
    flashCfgWork = flashCfgAlloc(0x4000);
    flashCfgData = flashCfgAlloc(0x4000);
    err = fmMngInit(2, flashCfgWork);
    if (err == 0) {
        if (FlashCfg_ReadBlocks())
            return -10030;
    } else
        return -10030;
    flashCfgReady = 1;
    flashCfgDirty = 0;
    return 0;
}

int FlashCfg_GetDial(NGdialcfg *cfg)
{
    char *p;
    NGflash *fl;

    if (!flashCfgReady)
        return -10005;
    p = FlashCfg_GetBrowser();
    if (FlashCfg_BytesDiffer(p, browserSignature, 10))
        return -10011;
    Signup_CopyStr(cfg->user, p + 44);
    Signup_CopyStr(cfg->passwd, p + 12);
    Signup_CopyStr(cfg->dial, p + 0xd6);
    Signup_CopyStr(cfg->prefix, p + 0xb6);
    cfg->tone = p[11];
    fl = FlashCfg_GetAccounts();
    cfg->pulse = (fl->flags & 0x100) != 0;
    return 0;
}

int FlashCfg_SetDial(NGdialcfg *cfg)
{
    char *p;
    NGflash *fl;

    if (!flashCfgReady)
        return -10005;
    p = FlashCfg_GetBrowser();
    if (FlashCfg_BytesDiffer(p, browserSignature, 10)) {
        memset(p, 0, 0x109);
        Signup_CopyStr(p, browserSignature);
        p[10] = browserHeaderByte;
    }
    Signup_CopyStr(p + 44, cfg->user);
    Signup_CopyStr(p + 12, cfg->passwd);
    Signup_CopyStr(p + 0xd6, cfg->dial);
    Signup_CopyStr(p + 0xb6, cfg->prefix);
    p[11] = cfg->tone;
    fl = FlashCfg_GetAccounts();
    if (cfg->pulse)
        fl->flags |= 0x100;
    else
        fl->flags &= ~0x100;
    flashCfgDirty = 1;
    return 0;
}

int FlashCfg_GetAccount(int idx, NGacct *acct)
{
    NGfacct *a;
    NGflash *base;
    unsigned long ip;
    char *q;
    if (!flashCfgReady)
        return -10005;
    base = FlashCfg_GetAccounts();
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
    q = Signup_CopyStrN(acct->name, a->name, 27);
    *q = 0;
    q = Signup_CopyStrN(acct->user, a->user, 15);
    *q = 0;
    q = Signup_CopyStrN(acct->passwd, a->str[0], 39);
    *q = 0;
    q = Signup_CopyStrN(acct->phone1, a->str[1], 39);
    *q = 0;
    q = Signup_CopyStrN(acct->phone2, a->str[2], 39);
    *q = 0;
    ip = a->dns1;
    ngInetNTOA(ip, acct->dns1, 16);
    ip = a->dns2;
    ngInetNTOA(ip, acct->dns2, 16);
    if (a->magic != 0x41474553 || !a->name[0] || (a->str[0][0] == 0 && a->str[1][0] == 0 && a->str[2][0] == 0))
        return -10002;
    if (FlashCfg_HasSuffix(acct->name, segaNetDomain))
        return 10001;
    return 10000;
}

int FlashCfg_SetAccount(int idx, NGacct *acct)
{
    unsigned long dns2;
    unsigned long dns1;
    NGflash *base;
    NGfacct *a;
    char *q;
    int err;
    dns1 = 0;
    dns2 = 0;
    if (!flashCfgReady)
        return -10005;
    base = FlashCfg_GetAccounts();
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
    q = Signup_CopyStrN(a->name, acct->name, 27);
    *q = 0;
    q = Signup_CopyStrN(a->user, acct->user, 15);
    *q = 0;
    q = Signup_CopyStrN(a->str[0], acct->passwd, 39);
    *q = 0;
    q = Signup_CopyStrN(a->str[1], acct->phone1, 39);
    *q = 0;
    q = Signup_CopyStrN(a->str[2], acct->phone2, 39);
    *q = 0;
    a->dns1 = dns1;
    a->dns2 = dns2;
    flashCfgDirty = 1;
    return 0;
}

void FlashCfg_Reload(void)
{
    flashCfgDirty = 0;
    if (flashCfgReady)
        FlashCfg_ReadBlocks();
}

int FlashCfg_Save(void)
{
    int r = 0;

    if (flashCfgDirty) {
        r = FlashCfg_WriteBlocks();
        flashCfgDirty = 0;
    }
    return r;
}

void FlashCfg_Shutdown(void)
{
    FlashCfg_Save();
    fmMngFinish();
    flashCfgReady = 0;
    flashCfgFree(flashCfgData);
    flashCfgFree(flashCfgWork);
}

int FlashCfg_BytesDiffer(char *a, char *b, int n)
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

int FlashCfg_HasSuffix(char *s, char *suffix)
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
