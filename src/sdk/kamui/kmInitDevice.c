/* Kamui2 init object (0xa7c24): five callbacks and the device setup that fills the global at 0x8c527644. */
typedef struct {
    unsigned long type;
    const char *copyright;
    const char *version;
    char pad0c[0x7d4 - 0x0c];
    char ta_pool[0x7f8 - 0x7d4];
    unsigned long vram_size;
    char pad7fc[0x940 - 0x7fc];
    unsigned long vblank_count;
    unsigned long xmin;
    unsigned long ymin;
    unsigned long xmax;
    unsigned long ymax;
    char pad954[0x95c - 0x954];
    char dwReason[0x964 - 0x95c];
    char nDisplayMode[0x970 - 0x964];
    unsigned long no_vsync_wait_at_mode_change;
} KmGlobal;

typedef struct {
    unsigned long nDisplayMode;
    unsigned long nPALExtMode;
} KmArg;

extern KmGlobal kmiExtension;
extern unsigned long g_8c527fb0;

int kmyInitializeDriver(void);
int kmyInitializeCallback(void);
void kmyRegisterCallback(int n, void (*f)(KmArg *), void *arg);
int kmyRequestCallback(int n);
void kmyRegisterPALEXTCallback(void (*f)(KmArg *));
int kmyInitializeHardware(unsigned long mode);
int kmyInitializeFog(void);
int kmyInitializeInterrupt(void);
void kmyConnectInterrupt(int n, int (*f)(void), void *arg);
int kmyInitDMADevice(void);
int kmyEnableInterrupt(void);
int kmyInitializeTA(void *p);

int kmyIntHandler30(void)
{
    kmyRequestCallback(2);
    return 1;
}

int kmyIntHandler26(void)
{
    kmyRequestCallback(4);
    return 1;
}

void kmyDefaultCallback8(KmArg *a)
{
    (void)a;
}

void kmyDefaultCallback11(KmArg *a)
{
    a->nPALExtMode = 1;
}

void kmyStoredValueCallback(KmArg *a)
{
    a->nPALExtMode = g_8c527fb0;
}

int kmInitDevice(unsigned long mode)
{
    KmGlobal *g = &kmiExtension;

    g->type = mode & 0xffff0000;
    g->copyright = "KAMUI2 Copyright (C) NEC Corporation 1999 \nkamui2 Ver 16,5,4,1 Build:Sep 26 2000 22:14:19\n";
    g->version = "16,5,4,1";
    if (g->type == 0x10000) {
        g->vram_size = 0x1000000;
    } else {
        g->vram_size = 0x800000;
    }
    kmyInitializeDriver();
    kmyInitializeCallback();
    kmyRegisterCallback(8, kmyDefaultCallback8, g->dwReason);
    kmyRegisterCallback(11, kmyDefaultCallback11, g->nDisplayMode);
    kmyRegisterPALEXTCallback(kmyStoredValueCallback);
    kmyInitializeHardware(mode);
    kmyInitializeFog();
    g->ymax = 15;
    g->xmax = 40;
    g->ymin = 0;
    g->xmin = 0;
    kmyInitializeInterrupt();
    kmyConnectInterrupt(30, kmyIntHandler30, 0);
    kmyConnectInterrupt(26, kmyIntHandler26, 0);
    kmyInitDMADevice();
    kmyEnableInterrupt();
    kmyInitializeTA(g->ta_pool);
    g->vblank_count = 0;
    g->no_vsync_wait_at_mode_change = 0;
    return 0;
}
