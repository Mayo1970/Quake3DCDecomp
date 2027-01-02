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
void Com_Memcpy(void *dest, const void *src, int count);
void Q_strncpyz(char *dest, const char *src, int destsize);
int ngInetNTOA(int addr, char *out, int size);
int NET_ParseIP(const char *s, int *addr);
Sint32 fmMngInit(Sint32 bank, void *work);
Sint32 fmMngFormat(Sint32 type);
Sint32 fmMngRead(Sint32 ofs, void *buf);
Sint32 fmMngWrite(Sint32 ofs, void *buf);
Sint32 fmMngExecServer(void);
Sint32 fmMngGetErr(void);
void fmMngFinish(void);

#define IMF_SIZE sizeof(imfflash_t)
#define IMF_BLOCK 60

static imfflash_t *imfSettings;
static void *imfFlashWork;
static void *(*imfAlloc)(unsigned int size);
static void (*imfFree)(void *ptr);
static int imfSettingsDirty;

/* The empty if (0) is inferred, perhaps from a disabled debug macro. It changes one of the
   compiler's choices between r2 and r3. */
int IMF_FlashMount(void *work, int format)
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

int IMF_FlashWrite(char *data)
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
            Com_Memcpy(buf, data + i * IMF_BLOCK, IMF_SIZE % IMF_BLOCK);
        } else {
            Com_Memcpy(buf, data + i * IMF_BLOCK, IMF_BLOCK);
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

int IMF_FlashRead(char *data)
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
            Com_Memcpy(data + i * IMF_BLOCK, buf, IMF_SIZE % IMF_BLOCK);
        } else {
            Com_Memcpy(data + i * IMF_BLOCK, buf, IMF_BLOCK);
        }
    }
    return 0;
}

void IMF_FlashInit(imfmem_t *mem)
{
    if (!imfSettings) {
        imfAlloc = mem->alloc;
        imfFree = mem->free;
        imfSettings = imfAlloc(600);
        imfFlashWork = imfAlloc(8192);
        IMF_FlashMount(imfFlashWork, 0);
        IMF_FlashRead((char *)imfSettings);
        if (imfSettings->magic != 0x41474553) {
            memset(imfSettings, 0, 600);
            imfSettings->magic = 0x41474553;
        }
        imfSettingsDirty = 0;
    }
}

void IMF_FlashShutdown(void)
{
    if (imfSettings) {
        fmMngFinish();
        imfFree(imfSettings);
        imfFree(imfFlashWork);
        imfSettings = 0;
    }
}

void IMF_FlashGetDial(imfdial_t *out)
{
    imfflash_t f;

    if (imfSettings)
        Com_Memcpy(&f, imfSettings, 600);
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

void IMF_FlashSetDial(imfdial_t *in)
{
    int addr;
    imfflash_t f;
    char *a;
    char *b;
    int n;
    int ok;

    if (!imfSettings)
        return;
    Com_Memcpy(&f, imfSettings, 600);
    Q_strncpyz(f.name, in->name, 32);
    Q_strncpyz(f.user, in->user, 32);
    ok = NET_ParseIP(in->ip, &addr);
    if (ok)
        f.ip = addr;
    ok = NET_ParseIP(in->mask, &addr);
    if (ok)
        f.mask = addr;
    ok = NET_ParseIP(in->gateway, &addr);
    if (ok)
        f.gateway = addr;
    ok = NET_ParseIP(in->dns1, &addr);
    if (ok)
        f.dns1 = addr;
    ok = NET_ParseIP(in->dns2, &addr);
    if (ok)
        f.dns2 = addr;
    a = (char *)imfSettings;
    b = (char *)&f;
    n = 600;
    do {
        if (*b != *a)
            break;
        b++;
        a++;
    } while (--n > 0);
    if (n) {
        Com_Memcpy(imfSettings, &f, 600);
        imfSettingsDirty = 1;
    }
}

void IMF_FlashFlush(void)
{
    if (imfSettings && imfSettingsDirty) {
        IMF_FlashWrite((char *)imfSettings);
        imfSettingsDirty = 0;
    }
}
