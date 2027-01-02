/* Kamui2 hardware init (0xbb018): PVR id and revision checks, video cable type, core register setup.
   The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */
typedef struct {
    char pad00[0x14];
    unsigned long async_copy;
    unsigned long copy_handle;
} KmState;

typedef struct {
    unsigned long x0;
    unsigned long x4;
    KmState *state;
} KmOwner;

typedef struct {
    char pad00[0x0c];
    int (*init)(KmOwner *o);
} KmRegister;

typedef struct {
    char name[16];
    void (*term)(volatile void *a);
    int (*reg)(volatile void *a, volatile void *b, volatile void *c);
} KmDevice;

typedef struct {
    unsigned long rev;
    unsigned long cable;
    unsigned long pad08;
    unsigned long raw;
    unsigned long mode;
} KmHardware;

extern volatile KmDevice kmyDarknessObject;
extern volatile char kmyDarknessExtension[];
extern volatile KmRegister kmyDisplayDevice;
extern volatile char kmyDisplayExtension[];
extern volatile KmRegister kmyPVR2Device;
extern volatile KmHardware kmyPVR2Extension;

int kmyiInitializeDriverObject(volatile void *a, volatile void *b);
int kmiWriteRegister(unsigned long off, unsigned long val);
unsigned long kmiReadRegister(unsigned long off);
void *memset(void *p, int c, unsigned long n);
int kmiInitializeDisplayModule(KmOwner *o);
int kmyiInitializePVR2Hardware(KmOwner *o);

int kmyiUnloadPVR2Hardware(KmOwner *o)
{
    KmState *s;

    s = o->state;
    if (s != 0) {
        s->copy_handle = 0;
        s->async_copy = 0;
    }
    return 0;
}

int kmyiInitializePVR2Hardware(KmOwner *o)
{
    KmState *s;

    s = o->state;
    if (s != 0) {
        s->copy_handle = 0;
        s->async_copy = 0;
    }
    return 0;
}

int kmyInitializeDriver(void)
{
    kmyiInitializeDriverObject(&kmyDarknessObject, kmyDarknessExtension);
    kmyDisplayDevice.init = kmiInitializeDisplayModule;
    (*kmyDarknessObject.reg)(&kmyDarknessObject, &kmyDisplayDevice, kmyDisplayExtension);
    kmyPVR2Device.init = kmyiInitializePVR2Hardware;
    (*kmyDarknessObject.reg)(&kmyDarknessObject, &kmyPVR2Device, &kmyPVR2Extension);
    return 0;
}

int kmyUnloadDevice(void)
{
    if (kmyDarknessObject.term != 0) {
        (*kmyDarknessObject.term)(&kmyDarknessObject);
    }
    memset((void *)&kmyDarknessObject, 0, 24);
    return 0;
}

int kmyWaitScanlineZero(void)
{
    volatile unsigned long *tmu;
    unsigned long start;
    volatile int ok;
    unsigned long v;

    tmu = (volatile unsigned long *)0xffd8000c;
    start = *tmu;
    ok = 1;
    while (start - *tmu < 0x3d09) {
        v = kmiReadRegister(0x10c);
        if (v & 0x3ff) {
            ok = 0;
            break;
        }
    }
    if (!ok) {
        while (start - *tmu < 0x3d09) {
            v = kmiReadRegister(0x10c);
            if ((v & 0x3ff) == 0) {
                break;
            }
        }
    }
    return 0;
}

int kmyInitializeHardware(unsigned long mode)
{
    unsigned long hi;
    unsigned long rev;
    unsigned long sdram;
    unsigned long clk;
    unsigned long cable;
    unsigned long fb;
    unsigned long z;
    volatile unsigned long id;
    short n;

    clk = 0x0dd18957;
    hi = mode & 0xffff0000;
    sdram = 0;
    z = 0;
    if (0) { sdram += 1; }
    kmyPVR2Extension.mode = hi;
    id = kmiReadRegister(0);
    rev = kmiReadRegister(4);
    kmyPVR2Extension.rev = 5;
    if (id != 0x17fd11db || rev == 1) {
        kmyPVR2Extension.rev = 5;
    } else if (rev >= 17) {
        if (0.0f) { fb += 1; }
        if (0.0f) { kmyPVR2Extension.raw = kmyPVR2Extension.mode = n; }
        if (0.0f) { }
        kmyPVR2Extension.rev = 6;
        sdram = 0x800408;
        if (hi == 0) {
            clk = 0x15d1c951;
        } else {
            clk = 0x15d1c955;
        }
    }
    cable = *(unsigned long *)0xa05f689c;
    kmyPVR2Extension.raw = cable;
    switch (cable) {
    case 0:
        kmyPVR2Extension.cable = 0;
        fb = 0;
        break;
    case 1:
        kmyPVR2Extension.cable = 1;
        fb = 0;
        break;
    case 2:
        kmyPVR2Extension.cable = 3;
        fb = 0x101;
        break;
    case 4:
    case 5:
    case 6:
        kmyPVR2Extension.cable = 127;
        fb = 0x10101;
        break;
    case 8:
        kmyPVR2Extension.cable = 127;
        fb = 0x101;
        break;
    case 9:
        kmyPVR2Extension.cable = 111;
        fb = 0x101;
        break;
    default:
        kmyPVR2Extension.cable = 0xef;
        fb = 0x101;
        break;
    }
    kmiWriteRegister(0xa8, clk);
    kmiWriteRegister(0xa0, 0x20);
    kmiWriteRegister(0x08, 0);
    kmiWriteRegister(0xe4, 3);
    kmiWriteRegister(0x48, 9);
    kmyWaitScanlineZero();
    kmiWriteRegister(0x44, kmiReadRegister(0x44) & 0x800000);
    kmiWriteRegister(0x5c, 0);
    kmiWriteRegister(0x68, 0x2800000);
    kmiWriteRegister(0x6c, 0x1e00000);
    if (kmyPVR2Extension.rev == 6) {
        kmiWriteRegister(0x110, 0x93f39);
        kmiWriteRegister(0x98, sdram);
    } else {
        kmiWriteRegister(0x110, 0x92039);
    }
    kmiWriteRegister(0x4c, 0xa0);
    kmiWriteRegister(0x74, 0);
    kmiWriteRegister(0x78, 0x3f800000);
    kmiWriteRegister(0x84, 0);
    kmiWriteRegister(0x30, fb);
    kmiWriteRegister(0xb0, 0x7f7f7f);
    kmiWriteRegister(0xb4, 0x7f7f7f);
    kmiWriteRegister(0xc0, 0);
    kmiWriteRegister(0xbc, 0xffffffff);
    kmiWriteRegister(0x80, 7);
    kmiWriteRegister(0x88, 0x3727c5a0);
    kmiWriteRegister(0x8c, 0x1203000);
    kmiWriteRegister(0x74, 1);
    if (kmyPVR2Extension.rev != 6) {
        while (1) {
        }
    }
    if (kmyPVR2Extension.rev == 6) {
        kmiWriteRegister(0x7c, 0x27df77);
    } else {
        kmiWriteRegister(0x7c, 0x7df77);
    }
    return 0;
}

unsigned long kmyGetDeviceType(void)
{
    return kmyPVR2Extension.mode;
}

unsigned long kmyGetPVRCoreType(void)
{
    return kmyPVR2Extension.rev;
}

unsigned long kmyGetPVRCoreRevision(void)
{
    return kmyPVR2Extension.raw;
}
