/* DC network IMF glue: ISP settings get/set and a zone allocator for the IMF library. */
typedef struct memzone_s memzone_t;

typedef struct {
    char user[98];
    char isp[196];
    char dial[144];
} imfcfg_t;

typedef struct {
    void *(*alloc)(unsigned int size);
    void (*free)(void *ptr);
} imfmem_t;

void *memset(void *dest, int c, unsigned long count);
unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
#define strcpy _builtin_strcpy
void fn_8c05597c(const char *fmt, ...);
void Zone_Check(memzone_t *zone);
void *fn_8c06c816(memzone_t *zone, int size);
void fn_8c06c86c(memzone_t *zone, void *ptr);
memzone_t *fn_8c06cac2(void *buf, int size, const char *name);
void *Hunk_AllocateTempMemory(int size);
void Hunk_FreeTempMemory(void *buf);
int fn_8c0c51e2(int mode, char *out);
int fn_8c0c51d6(char *out);
int fn_8c0c51e8(int mode, char *in);
int fn_8c0c51dc(char *in);
int fn_8c0c51f4(void);
int fn_8c0c506c(imfmem_t *mem);
void fn_8c0c51ee(void);
void fn_8c0c51b0(void);
void fn_8c0c5194(void);
void fn_8c052c90(imfmem_t *mem);
void fn_8c052cf2(void);
void fn_8c052d20(char *out);
void fn_8c052ddc(char *in);
void fn_8c052eb4(void);
extern int g_8c2e1324;

static void *g_8c2e24fc;
static memzone_t *g_8c2e2500;

int fn_8c052ef8(int mode)
{
    char buf[196];
    int r;

    if (mode == 0 || mode == 1) {
        r = fn_8c0c51e2(mode, buf);
        if (r == 10001)
            return 1;
        else if (r == 10000)
            return 2;
    }
    return 0;
}

int fn_8c052f3c(int mode, imfcfg_t *p)
{
    char buf[196];
    int ok;
    int r;

    (void)buf;
    memset(p, 0, sizeof(*p));
    ok = 0;
    if (mode == 0 || mode == 1) {
        r = fn_8c0c51d6(p->user);
        if (r != 0)
            goto done;
        r = fn_8c0c51e2(mode, p->isp);
        if (r != -10002 && r != 10001 && r != 10000)
            goto done;
        ok = 1;
    } else if (mode == 99) {
        fn_8c052d20(p->dial);
        ok = 1;
    }
done:
    if (!ok)
        memset(p, 0, sizeof(*p));
    return ok;
}

int fn_8c052fdc(int mode, imfcfg_t *p)
{
    int ok;
    int r;

    ok = 0;
    if (mode == 0 || mode == 1) {
        r = fn_8c0c51e8(mode, p->isp);
        if (r != 0)
            goto done;
        r = fn_8c0c51dc(p->user);
        if (r != 0)
            goto done;
        fn_8c0c51f4();
        ok = 1;
    } else if (mode == 99) {
        fn_8c052ddc(p->dial);
        fn_8c052eb4();
        ok = 1;
    }
done:
    return ok;
}

void *fn_8c053032(unsigned int size)
{
    void *p;

    Zone_Check(g_8c2e2500);
    if (size <= 0)
        size = 8;
    p = fn_8c06c816(g_8c2e2500, size);
    if (!p)
        fn_8c05597c("IMF_Malloc: failed on %d bytes", size);
    memset(p, 0, size);
    return p;
}

void fn_8c05307a(void *ptr)
{
    fn_8c06c86c(g_8c2e2500, ptr);
}

char *fn_8c053088(const char *s)
{
    char *d;

    d = fn_8c053032(strlen(s) + 1);
    strcpy(d, s);
    return d;
}

void fn_8c0530e4(void)
{
    imfmem_t mem;

    if (!g_8c2e24fc) {
        g_8c2e24fc = Hunk_AllocateTempMemory(0x20000);
        g_8c2e2500 = fn_8c06cac2(g_8c2e24fc, 0x20000, "imf");
        mem.alloc = fn_8c053032;
        mem.free = fn_8c05307a;
        if (!g_8c2e1324)
            fn_8c0c506c(&mem);
        else
            fn_8c052c90(&mem);
    }
}

void fn_8c053132(void)
{
    if (g_8c2e24fc) {
        if (!g_8c2e1324) {
            fn_8c0c51ee();
            fn_8c0c51b0();
        } else {
            fn_8c052cf2();
        }
        Hunk_FreeTempMemory(g_8c2e24fc);
        g_8c2e24fc = 0;
    }
}

void fn_8c05316c(void)
{
    imfmem_t mem;

    fn_8c0c5194();
    fn_8c0c51ee();
    fn_8c0c51b0();
    mem.alloc = fn_8c053032;
    mem.free = fn_8c05307a;
    fn_8c0c506c(&mem);
}
