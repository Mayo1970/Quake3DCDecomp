typedef long Sint32;
typedef unsigned long Uint32;
typedef short Sint16;
typedef unsigned char Uint8;
typedef Sint32 Bool;
typedef unsigned long size_t;
#define NULL 0
#define strcpy _builtin_strcpy
extern void *memset(void *d, int c, size_t n);

typedef struct {
    Uint32 control;
    Uint32 soundMemory;
    Uint32 soundMemorySize;
    Uint32 firstFree;
    Uint32 commandTable;
    Sint16 slot;
    Sint16 pad0;
    Uint32 commandFlag;
    Sint32 armChainId;
    Uint32 messageArray;
    volatile Uint32 messageBase;
    Uint8 messages[64];
    Uint32 armInterrupt;
    Uint32 armReset;
    Uint32 unused1;
    Uint32 intArrayLength;
    Uint32 nameSet;
    Sint32 driverType;
    char driverName[0x134];
    Uint32 unknown1b4;
    char errorText[256];
    Sint32 errorCode;
    Uint32 commandQueue;
} AC_SYSTEM_GLOBALS;

extern AC_SYSTEM_GLOBALS g_8c526c0c;
extern Sint32 g_8c526dc0;
extern volatile Uint32 g_8c526ecc;
extern Uint32 g_8c10f390;
extern void fn_8c0ce704(Sint32 code, const char *msg);
extern void fn_8c0ce76a(void);
extern void fn_8c0ce9ac(void);
extern void fn_8c0ce320(void);
extern void acIntShutdown(void);
extern Bool acIntSetMessagingMode(Uint32 messageMode);
extern void fn_8c0babf8(void);
extern Bool acG2ReadLong(volatile Uint32 *address, Uint32 *value);
extern Bool acG2WriteLong(volatile Uint32 *address, Uint32 value);
extern Bool acG2Write(void *target, void *source, Uint32 sizeInBytes);

static Bool acg_installed = 0;
static Uint8 acg_volumeTable[256] = {
    0xff, 0xfb, 0xf7, 0xf3, 0xef, 0xeb, 0xe7, 0xe3, 0xdf, 0xdb, 0xd7, 0xd1,
    0xcb, 0xc5, 0xc1, 0xbb, 0xb7, 0xb3, 0xb1, 0xad, 0xa9, 0xa5, 0xa3, 0x9f,
    0x9d, 0x99, 0x97, 0x95, 0x93, 0x91, 0x8f, 0x8d, 0x8b, 0x89, 0x87, 0x85,
    0x83, 0x81, 0x7f, 0x7d, 0x7b, 0x7a, 0x79, 0x77, 0x75, 0x74, 0x73, 0x71,
    0x6f, 0x6e, 0x6d, 0x6c, 0x6b, 0x69, 0x67, 0x66, 0x65, 0x64, 0x63, 0x62,
    0x61, 0x60, 0x5f, 0x5e, 0x5d, 0x5c, 0x5b, 0x5a, 0x59, 0x58, 0x57, 0x56,
    0x55, 0x54, 0x53, 0x52, 0x51, 0x50, 0x4f, 0x4e, 0x4d, 0x4d, 0x4c, 0x4c,
    0x4b, 0x4a, 0x49, 0x48, 0x47, 0x47, 0x46, 0x46, 0x45, 0x44, 0x43, 0x42,
    0x41, 0x41, 0x40, 0x40, 0x3f, 0x3e, 0x3d, 0x3d, 0x3c, 0x3c, 0x3b, 0x3b,
    0x3a, 0x3a, 0x39, 0x38, 0x37, 0x37, 0x36, 0x36, 0x35, 0x35, 0x34, 0x34,
    0x33, 0x33, 0x32, 0x32, 0x31, 0x31, 0x30, 0x30, 0x2f, 0x2f, 0x2e, 0x2e,
    0x2d, 0x2d, 0x2c, 0x2c, 0x2b, 0x2b, 0x2a, 0x2a, 0x29, 0x29, 0x28, 0x28,
    0x27, 0x27, 0x26, 0x26, 0x25, 0x25, 0x24, 0x24, 0x23, 0x23, 0x23, 0x22,
    0x22, 0x22, 0x21, 0x21, 0x20, 0x20, 0x1f, 0x1f, 0x1e, 0x1e, 0x1d, 0x1d,
    0x1d, 0x1c, 0x1c, 0x1c, 0x1b, 0x1b, 0x1b, 0x1a, 0x1a, 0x1a, 0x19, 0x19,
    0x18, 0x18, 0x17, 0x17, 0x17, 0x16, 0x16, 0x16, 0x15, 0x15, 0x15, 0x14,
    0x14, 0x14, 0x13, 0x13, 0x13, 0x12, 0x12, 0x12, 0x11, 0x11, 0x11, 0x10,
    0x10, 0x10, 0x0f, 0x0f, 0x0f, 0x0e, 0x0e, 0x0e, 0x0d, 0x0d, 0x0d, 0x0d,
    0x0c, 0x0c, 0x0c, 0x0c, 0x0b, 0x0b, 0x0b, 0x0a, 0x0a, 0x0a, 0x09, 0x09,
    0x09, 0x08, 0x08, 0x08, 0x07, 0x07, 0x07, 0x07, 0x06, 0x06, 0x06, 0x06,
    0x05, 0x05, 0x05, 0x05, 0x04, 0x04, 0x04, 0x04, 0x03, 0x03, 0x02, 0x02,
    0x01, 0x01, 0x00, 0x00
};

Sint32 fn_8c0bb30c(Uint32 v)
{
    Uint8 volume;

    if (g_8c526dc0 == 1) {
        volume = v;
        return acg_volumeTable[volume] ^ 0xff;
    }
    return v;
}

Bool fn_8c0bb32a(Uint32 address)
{
    return address >= 0xa0800000 && address < 0xa0a00000;
}

void fn_8c0bb340(void)
{
    fn_8c0ce9ac();
    fn_8c0ce320();
    acIntShutdown();
    fn_8c0babf8();
    acg_installed = 0;
}

Bool acSystemGetIntArrayStartOffset(Uint32 *interruptArrayStartOffset)
{
    if (interruptArrayStartOffset == NULL) {
        fn_8c0ce704(101, "acSystemGetIntArrayStartOffset - interruptArrayStartOffset is NULL");
        return 0;
    }
    if (!acg_installed) {
        fn_8c0ce704(303, "acSystemGetIntArrayStartOffset - Driver not installed");
        return 0;
    }
    *interruptArrayStartOffset = g_8c526c0c.messageBase;
    return 1;
}

Bool fn_8c0bb396(Uint32 *intArrayStartPointer)
{
    if (intArrayStartPointer == NULL || *intArrayStartPointer == 0) {
        fn_8c0ce704(101, "acSystemGetIntArrayStartOffset - intArrayStartPointer is NULL");
        return 0;
    }
    if (!acg_installed) {
        fn_8c0ce704(303, "acSystemGetIntArrayStartOffset - Driver not installed");
        return 0;
    }
    *intArrayStartPointer = g_8c526c0c.messageArray;
    return 1;
}

Bool fn_8c0bb3ce(Uint32 *baseOfSoundMemory)
{
    if (baseOfSoundMemory == NULL) {
        fn_8c0ce704(101, "acSystemGetIntArrayStartOffset - baseOfSoundMemory is NULL");
        return 0;
    }
    if (!acg_installed) {
        fn_8c0ce704(303, "acSystemGetIntArrayStartOffset - Driver not installed");
        return 0;
    }
    *baseOfSoundMemory = g_8c526c0c.soundMemory;
    return 1;
}

Bool fn_8c0bb446(Uint8 **interruptArray)
{
    if (interruptArray == NULL || *interruptArray == NULL) {
        fn_8c0ce704(101, "acSystemGetIntArrayStartOffset - interruptArray is NULL");
        return 0;
    }
    if (!acg_installed) {
        fn_8c0ce704(303, "acSystemGetIntArrayStartOffset - Driver not installed");
        return 0;
    }
    *interruptArray = g_8c526c0c.messages;
    return 1;
}

Bool fn_8c0bb47c(Uint32 *interruptArrayLength)
{
    if (interruptArrayLength == NULL) {
        fn_8c0ce704(101, "acSystemGetIntArrayStartOffset - interruptArrayLength is NULL");
        return 0;
    }
    if (!acg_installed) {
        fn_8c0ce704(303, "acSystemGetIntArrayStartOffset - Driver not installed");
        return 0;
    }
    *interruptArrayLength = 64;
    return 1;
}

Bool acSystemGetDriverRevision(Uint8 *driver, Uint8 *major, Uint8 *minor, Uint8 *local);

Bool acSystemCheckDriverRevision(Uint8 *driver, Uint8 major, Uint8 minor, Uint8 local)
{
    Uint8 dMajor;
    Uint8 dMinor;
    Uint8 dLocal;

    if (driver == NULL) {
        fn_8c0ce704(101, "acSystemCheckDriverRevision - driver is NULL");
        return 0;
    }
    if (fn_8c0bb32a((Uint32)driver)) {
        fn_8c0ce704(507, "acSystemCheckDriverRevision - driver in AICA memory, must be in SH4 memory");
        return 0;
    }
    acSystemGetDriverRevision(driver, &dMajor, &dMinor, &dLocal);
    return dMajor == major && dMinor == minor && dLocal == local;
}

Bool acSystemGetDriverRevision(Uint8 *driver, Uint8 *major, Uint8 *minor, Uint8 *local)
{
    Uint8 *rev;

    if (driver == NULL) {
        fn_8c0ce704(101, "acSystemGetDriverRevision - driver is NULL");
        return 0;
    }
    if (fn_8c0bb32a((Uint32)driver)) {
        fn_8c0ce704(507, "acSystemGetDriverRevision - driver in AICA memory, must be in SH4 memory");
        return 0;
    }
    rev = driver + 32;
    *major = rev[0];
    *minor = rev[1];
    *local = rev[2];
    return 1;
}

Uint32 fn_8c0bb5a8(void)
{
    return g_8c10f390;
}

void fn_8c0bb5ae(Uint32 count)
{
    while (count--) {
        g_8c526ecc++;
    }
}

Bool fn_8c0bb5c4(void)
{
    return acG2WriteLong((volatile Uint32 *)g_8c526c0c.armReset, 32);
}

Bool fn_8c0bb5ce(void)
{
    return acG2WriteLong((volatile Uint32 *)g_8c526c0c.armReset, 0);
}

Bool acSystemInstallDriver(void *driverImage, Uint32 driverSize, Uint32 intArrayLength);

Bool acSystemInit(Sint32 driverType, void *driverImage, Uint32 driverSize, Bool messaging)
{
    if (driverType != 1 && driverType != 2) {
        fn_8c0ce704(303, "acSystemInit - driverType is invalid");
        return 0;
    }
    if (acg_installed) {
        fn_8c0ce704(302, "acSystemInit - Driver already installed");
        return 0;
    }
    fn_8c0ce76a();
    memset(&g_8c526c0c, 0, 0x2c0);
    g_8c526c0c.driverType = driverType;
    if (driverType == 1) {
        strcpy(g_8c526c0c.driverName, "audio64.drv");
        g_8c526c0c.nameSet = 0;
    } else if (driverType == 2) {
        strcpy(g_8c526c0c.driverName, "midida.drv");
        g_8c526c0c.nameSet = 0;
    }
    if (!acSystemInstallDriver(driverImage, driverSize, 64)) {
        fn_8c0ce704(303, "acSystemInit - driver could be installed");
        return 0;
    }
    fn_8c0babf8();
    g_8c526c0c.slot = -1;
    return acIntSetMessagingMode(messaging ? 1 : 0);
}

Bool fn_8c0bb6c4(void)
{
    return acg_installed;
}

Uint32 acSystemGetFirstFreeSoundMemory(void)
{
    if (!acg_installed) {
        fn_8c0ce704(303, "acSystemGetFirstFreeSoundMemory - Driver not installed");
        return 0;
    }
    return g_8c526c0c.firstFree;
}

Uint32 acSystemGetCommandFlag(void)
{
    if (!acg_installed) {
        fn_8c0ce704(303, "acSystemGetCommandFlag - Driver not installed");
        return 0;
    }
    return g_8c526c0c.commandFlag;
}

void acSystemResetArmInterrupt(void)
{
    if (!acg_installed) {
        fn_8c0ce704(303, "acSystemResetArmInterrupt - Driver not installed");
        return;
    }
    acG2WriteLong((volatile Uint32 *)g_8c526c0c.armInterrupt, 32);
}

Bool acSystemInstallDriver(void *driverImage, Uint32 driverSize, Uint32 intArrayLength)
{
    Uint32 control;

    if (driverImage == NULL) {
        fn_8c0ce704(101, "acSystemInstallDriver - driverImage is NULL");
        return 0;
    }
    if (driverSize == 0) {
        fn_8c0ce704(103, "acSystemInstallDriver - driverSize is 0");
        return 0;
    }
    if (intArrayLength != 64) {
        fn_8c0ce704(102, "acSystemInstallDriver - int array length must be 32 or 64");
        return 0;
    }
    if (!acSystemCheckDriverRevision((Uint8 *)driverImage, 1, 90, 104)) {
        fn_8c0ce704(304, "acSystemInstallDriver - driver and lib revisions are not in sync.");
        return 0;
    }
    g_8c526c0c.soundMemory = 0xa0800000;
    g_8c526c0c.soundMemorySize = 0x200000;
    g_8c526c0c.control = 0xa0702c00;
    g_8c526c0c.armInterrupt = 0xa07028bc;
    acG2ReadLong((volatile Uint32 *)g_8c526c0c.control, &control);
    control |= 1;
    acG2WriteLong((volatile Uint32 *)g_8c526c0c.control, control);
    acG2Write((void *)g_8c526c0c.soundMemory, driverImage, driverSize);
    acG2ReadLong((volatile Uint32 *)g_8c526c0c.control, &control);
    control &= ~1;
    acG2WriteLong((volatile Uint32 *)g_8c526c0c.control, control);
    fn_8c0bb5ae(10000000);
    acG2ReadLong((volatile Uint32 *)(g_8c526c0c.soundMemory + 0xec), &g_8c526c0c.firstFree);
    g_8c526c0c.firstFree += g_8c526c0c.soundMemory;
    acG2WriteLong((volatile Uint32 *)g_8c526c0c.firstFree, 0);
    acG2ReadLong((volatile Uint32 *)(g_8c526c0c.soundMemory + 0xd0), &g_8c526c0c.commandTable);
    g_8c526c0c.commandTable += g_8c526c0c.soundMemory;
    acG2ReadLong((volatile Uint32 *)(g_8c526c0c.soundMemory + 0xc8), &g_8c526c0c.commandFlag);
    g_8c526c0c.commandFlag += g_8c526c0c.soundMemory;
    acG2ReadLong((volatile Uint32 *)(g_8c526c0c.soundMemory + 0xe4), (Uint32 *)&g_8c526c0c.messageBase);
    g_8c526c0c.messageArray = g_8c526c0c.soundMemory + g_8c526c0c.messageBase;
    g_8c526c0c.intArrayLength = intArrayLength;
    g_8c526c0c.armReset = 0xa07028b4;
    g_8c526c0c.unknown1b4 = 0;
    fn_8c0bb5c4();
    acg_installed = 1;
    return 1;
}
