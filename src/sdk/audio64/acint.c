/* Audio64 acint: ARM interrupt and polled message dispatch for the ac layer. */
typedef long Sint32;
typedef unsigned long Uint32;
typedef unsigned char Uint8;
typedef Sint32 Bool;
#define NULL 0

typedef void (*AC_CALLBACK)(Uint32 message);
typedef void (*AC_ARM_HANDLER)(Uint32 magic);

typedef struct {
    Uint32 unused0;
    Uint32 soundMemory;
    Uint32 unused1[5];
    Sint32 armChainId;
    Uint32 messageArray;
    volatile Uint32 messageBase;
    Uint8 messages[64];
    Uint32 armInterrupt;
} AC_INT_GLOBALS;

extern AC_INT_GLOBALS g_8c526c0c;
extern AC_CALLBACK g_8c10f9ec;
extern void fn_8c0ce704(Sint32 code, const char *msg);
extern void amErrorSet(Sint32 code, const char *msg);
extern Sint32 fn_8c0ce14c(Sint32 event, AC_ARM_HANDLER func, Sint32 priority, Uint32 magic);
extern void fn_8c0ce152(Sint32 id);
extern Bool acG2Read(void *target, void *source, Uint32 sizeInBytes);
extern Bool acG2ReadLong(volatile Uint32 *address, Uint32 *value);
extern Bool acG2WriteLong(volatile Uint32 *address, Uint32 value);
extern void acSystemResetArmInterrupt(void);

static AC_CALLBACK acg_callback = 0;
static AC_CALLBACK amg_callback = 0;
static AC_ARM_HANDLER acg_armHandler = 0;
static Sint32 acg_vblankId = 0;
static volatile Uint32 acg_readIndex = 0;
static volatile Uint32 acg_writeIndex = 0;
static Uint32 acg_messageMode = 0;
static volatile Uint32 acg_pollingRate = 1;
static volatile Uint32 acg_pollCount = 0;

Bool acIntSetPollingRate(Uint32 rate)
{
    acg_pollingRate = rate;
    return 1;
}

Bool acIntSetMessagingMode(Uint32 messageMode)
{
    if (messageMode != 0 && messageMode != 1) {
        fn_8c0ce704(102, "acIntSetMessagingMode - messageMode is out of range");
        return 0;
    }
    acg_messageMode = messageMode;
    return 1;
}

Bool acIntInstallCallbackHandler(AC_CALLBACK handler)
{
    if (acg_callback != NULL) {
        fn_8c0ce704(0, "");
        return 0;
    }
    acg_callback = handler;
    return 1;
}

Bool amIntInstallCallbackHandler(AC_CALLBACK handler)
{
    if (amg_callback != NULL) {
        amErrorSet(0, "");
        return 0;
    }
    amg_callback = acg_callback;
    acg_callback = handler;
    return 1;
}

Bool acIntInstallArmInterruptHandler(AC_ARM_HANDLER handler)
{
    if (acg_armHandler != NULL) {
        fn_8c0ce704(0, "");
        return 0;
    }
    acg_armHandler = handler;
    return 1;
}

void _acIntDefaultCallbackHandler(Uint32 message)
{
    (void)message;
}

void _acIntPollingArmInterruptHandler(Uint32 magic)
{
    if (magic == 0x67676767) {
        acSystemResetArmInterrupt();
    }
}

void acIntShutdown(void)
{
    fn_8c0ce152(g_8c526c0c.armChainId);
    if (acg_messageMode == 1) {
        fn_8c0ce152(acg_vblankId);
        acg_vblankId = 0;
    }
    acg_callback = NULL;
    acg_armHandler = NULL;
    acg_readIndex = 0;
    acg_writeIndex = 0;
    acg_messageMode = 0;
    acg_pollingRate = 1;
    acg_pollCount = 0;
}

void _acIntPolledMessageHandler(void);
void _acIntDefaultArmInterruptHandler(Uint32 magic);

Bool acIntInit(void)
{
    acIntInstallArmInterruptHandler(acg_messageMode == 0 ? _acIntDefaultArmInterruptHandler : _acIntPollingArmInterruptHandler);
    g_8c526c0c.armChainId = fn_8c0ce14c(0xb20, acg_armHandler, 0, 0x67676767);
    if (g_8c526c0c.armChainId == 0) {
        fn_8c0ce704(1201, "acIntInit - failed to add the ARM interrupt handler to the chain");
        return 0;
    }
    if (acg_messageMode == 1) {
        acg_vblankId = fn_8c0ce14c(0x900, (AC_ARM_HANDLER)_acIntPolledMessageHandler, 112, 0x64646464);
        if (acg_vblankId == 0) {
            fn_8c0ce704(1202, "acIntInit - failed to add the polled message handler to the vblank taks list");
            return 0;
        }
    }
    acg_readIndex = 0;
    acg_writeIndex = 0;
    acg_pollingRate = 1;
    acg_pollCount = 0;
    return 1;
}

void _acIntPolledMessageHandler(void)
{
    _acIntDefaultArmInterruptHandler(0x64646464);
}

void _acIntDefaultArmInterruptHandler(Uint32 magic)
{
    Uint32 position;
    AC_CALLBACK cb;

    if (magic != 0x67676767 && magic != 0x64646464) {
        return;
    }
    if (acg_messageMode == 1) {
        if (acg_pollCount > acg_pollingRate) {
            acg_pollCount = 0;
        } else {
            acg_pollCount++;
            return;
        }
    }
    if (magic == 0x67676767) {
        acG2WriteLong((volatile Uint32 *)g_8c526c0c.armInterrupt, 32);
    }
    acG2ReadLong((volatile Uint32 *)(g_8c526c0c.soundMemory + 0xe4), &position);
    acg_writeIndex = position - g_8c526c0c.messageBase;
    if (magic == 0x64646464 && acg_readIndex == acg_writeIndex) {
        return;
    }
    acG2Read(g_8c526c0c.messages, (void *)g_8c526c0c.messageArray, 64);
    while (acg_readIndex != acg_writeIndex) {
        cb = g_8c10f9ec;
        if (cb != NULL) {
            cb(g_8c526c0c.messages[acg_readIndex]);
        }
        cb = acg_callback;
        if (cb != NULL) {
            cb(g_8c526c0c.messages[acg_readIndex]);
        }
        acg_readIndex = (acg_readIndex + 1) & 63;
    }
}
