typedef long Sint32;

typedef struct {
    void *(*alloc)(unsigned int size);
    void (*free)(void *ptr);
} imfmem_t;

typedef struct {
    char name[32];
    char user[32];
    char dns1[16];
    char dns2[16];
    char ip[16];
    char mask[16];
    char gateway[16];
} imfdial_t;

typedef struct {
    int magic;
    int pad0;
    int ip;
    int mask;
    int pad1;
    int dns1;
    int dns2;
    int gateway;
    char pad2[368];
    char name[32];
    char user[32];
    char pad3[136];
} imfflash_t;

void *memset(void *dest, int c, unsigned long count);
void fn_8c055d78(void *dest, const void *src, int count);
void Q_strncpyz(char *dest, const char *src, int destsize);
int ngInetNTOA(int addr, char *out, int size);
int fn_8c0520e6(const char *s, int *addr);
Sint32 fmMngInit(Sint32 bank, void *work);
Sint32 fmMngFormat(Sint32 type);
Sint32 fmMngRead(Sint32 ofs, void *buf);
Sint32 fmMngWrite(Sint32 ofs, void *buf);
Sint32 fmMngExecServer(void);
Sint32 fmMngGetErr(void);
void fmMngFinish(void);

#define IMF_SIZE sizeof(imfflash_t)
#define IMF_BLOCK 60

static imfflash_t *g_8c2e24e8;
static void *g_8c2e24ec;
static void *(*g_8c2e24f0)(unsigned int size);
static void (*g_8c2e24f4)(void *ptr);
static int g_8c2e24f8;

/* The empty if (0) is inferred, perhaps from a disabled debug macro. It changes one of the
   compiler's choices between r2 and r3. */
int fn_8c052b00(void *work, int format)
{
    int rc;

    switch (rc = fmMngInit(2, work)) {
    case 0:
        break;
    case -8:
        if (format) {
            break;
        }
    /* fall through */
    default:
        return rc;
    }
    if (0) {
    }
    if (format) {
        rc = fmMngFormat(0);
        if (rc == 1) {
            do {
                rc = fmMngExecServer();
            } while (rc == 2);
            rc = fmMngGetErr();
        }
    }
    return rc;
}

int fn_8c052b52(char *data)
{
    char buf[IMF_BLOCK];
    unsigned int i;
    unsigned int n;
    int rc;

    n = IMF_SIZE / IMF_BLOCK;
    if (IMF_SIZE % IMF_BLOCK) {
        n++;
    }
    for (i = 0; i < n; i++) {
        if (i == n) {
            fmMngRead(i + 96, buf);
            do {
                rc = fmMngExecServer();
            } while (rc == 2);
            rc = fmMngGetErr();
            if (rc)
                return rc;
            fn_8c055d78(buf, data + i * IMF_BLOCK, IMF_SIZE % IMF_BLOCK);
        } else {
            fn_8c055d78(buf, data + i * IMF_BLOCK, IMF_BLOCK);
        }
        fmMngWrite(i + 96, buf);
        do {
            rc = fmMngExecServer();
        } while (rc == 2);
        rc = fmMngGetErr();
        if (rc)
            return rc;
    }
    return 0;
}

int fn_8c052bf6(char *data)
{
    char buf[IMF_BLOCK];
    unsigned int i;
    unsigned int n;
    int rc;

    n = IMF_SIZE / IMF_BLOCK;
    if (IMF_SIZE % IMF_BLOCK) {
        n++;
    }
    for (i = 0; i < n; i++) {
        fmMngRead(i + 96, buf);
        do {
            rc = fmMngExecServer();
        } while (rc == 2);
        rc = fmMngGetErr();
        if (rc)
            return rc;
        if (i == n) {
            fn_8c055d78(data + i * IMF_BLOCK, buf, IMF_SIZE % IMF_BLOCK);
        } else {
            fn_8c055d78(data + i * IMF_BLOCK, buf, IMF_BLOCK);
        }
    }
    return 0;
}

void fn_8c052c90(imfmem_t *mem)
{
    if (!g_8c2e24e8) {
        g_8c2e24f0 = mem->alloc;
        g_8c2e24f4 = mem->free;
        g_8c2e24e8 = g_8c2e24f0(600);
        g_8c2e24ec = g_8c2e24f0(8192);
        fn_8c052b00(g_8c2e24ec, 0);
        fn_8c052bf6((char *)g_8c2e24e8);
        if (g_8c2e24e8->magic != 0x41474553) {
            memset(g_8c2e24e8, 0, 600);
            g_8c2e24e8->magic = 0x41474553;
        }
        g_8c2e24f8 = 0;
    }
}

void fn_8c052cf2(void)
{
    if (g_8c2e24e8) {
        fmMngFinish();
        g_8c2e24f4(g_8c2e24e8);
        g_8c2e24f4(g_8c2e24ec);
        g_8c2e24e8 = 0;
    }
}

void fn_8c052d20(imfdial_t *out)
{
    imfflash_t f;

    if (g_8c2e24e8)
        fn_8c055d78(&f, g_8c2e24e8, 600);
    else
        memset(&f, 0, 600);
    Q_strncpyz(out->name, f.name, 32);
    Q_strncpyz(out->user, f.user, 32);
    ngInetNTOA(f.ip, out->ip, 16);
    ngInetNTOA(f.mask, out->mask, 16);
    ngInetNTOA(f.gateway, out->gateway, 16);
    ngInetNTOA(f.dns1, out->dns1, 16);
    ngInetNTOA(f.dns2, out->dns2, 16);
}

void fn_8c052ddc(imfdial_t *in)
{
    int addr;
    imfflash_t f;
    char *a;
    char *b;
    int n;
    int ok;

    if (!g_8c2e24e8)
        return;
    fn_8c055d78(&f, g_8c2e24e8, 600);
    Q_strncpyz(f.name, in->name, 32);
    Q_strncpyz(f.user, in->user, 32);
    ok = fn_8c0520e6(in->ip, &addr);
    if (ok)
        f.ip = addr;
    ok = fn_8c0520e6(in->mask, &addr);
    if (ok)
        f.mask = addr;
    ok = fn_8c0520e6(in->gateway, &addr);
    if (ok)
        f.gateway = addr;
    ok = fn_8c0520e6(in->dns1, &addr);
    if (ok)
        f.dns1 = addr;
    ok = fn_8c0520e6(in->dns2, &addr);
    if (ok)
        f.dns2 = addr;
    a = (char *)g_8c2e24e8;
    b = (char *)&f;
    n = 600;
    do {
        if (*b != *a)
            break;
        b++;
        a++;
    } while (--n > 0);
    if (n) {
        fn_8c055d78(g_8c2e24e8, &f, 600);
        g_8c2e24f8 = 1;
    }
}

void fn_8c052eb4(void)
{
    if (g_8c2e24e8 && g_8c2e24f8) {
        fn_8c052b52((char *)g_8c2e24e8);
        g_8c2e24f8 = 0;
    }
}
