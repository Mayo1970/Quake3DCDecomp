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

extern AC_INT_GLOBALS gAcSystem;
extern AC_CALLBACK gAcCmdArmCallbackHandler;
extern void acErrorSet(Sint32 code, const char *msg);
extern void amErrorSet(Sint32 code, const char *msg);
extern Sint32 a64ChainAddHandler(Sint32 event, AC_ARM_HANDLER func, Sint32 priority, Uint32 magic);
extern void a64ChainDeleteHandler(Sint32 id);
extern Bool acG2Read(void *target, void *source, Uint32 sizeInBytes);
extern Bool acG2ReadLong(volatile Uint32 *address, Uint32 *value);
extern Bool acG2WriteLong(volatile Uint32 *address, Uint32 value);
extern void acSystemResetArmInterrupt(void);

static AC_CALLBACK acg_callback = 0;
static AC_CALLBACK gAmCallbackHandler = 0;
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
        acErrorSet(102, "acIntSetMessagingMode - messageMode is out of range");
        return 0;
    }
    acg_messageMode = messageMode;
    return 1;
}

Bool acIntInstallCallbackHandler(AC_CALLBACK handler)
{
    if (acg_callback != NULL) {
        acErrorSet(0, "");
        return 0;
    }
    acg_callback = handler;
    return 1;
}

Bool amIntInstallCallbackHandler(AC_CALLBACK handler)
{
    if (gAmCallbackHandler != NULL) {
        amErrorSet(0, "");
        return 0;
    }
    gAmCallbackHandler = acg_callback;
    acg_callback = handler;
    return 1;
}

Bool acIntInstallArmInterruptHandler(AC_ARM_HANDLER handler)
{
    if (acg_armHandler != NULL) {
        acErrorSet(0, "");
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
    a64ChainDeleteHandler(gAcSystem.armChainId);
    if (acg_messageMode == 1) {
        a64ChainDeleteHandler(acg_vblankId);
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
    gAcSystem.armChainId = a64ChainAddHandler(0xb20, acg_armHandler, 0, 0x67676767);
    if (gAcSystem.armChainId == 0) {
        acErrorSet(1201, "acIntInit - failed to add the ARM interrupt handler to the chain");
        return 0;
    }
    if (acg_messageMode == 1) {
        acg_vblankId = a64ChainAddHandler(0x900, (AC_ARM_HANDLER)_acIntPolledMessageHandler, 112, 0x64646464);
        if (acg_vblankId == 0) {
            acErrorSet(1202, "acIntInit - failed to add the polled message handler to the vblank taks list");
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
        acG2WriteLong((volatile Uint32 *)gAcSystem.armInterrupt, 32);
    }
    acG2ReadLong((volatile Uint32 *)(gAcSystem.soundMemory + 0xe4), &position);
    acg_writeIndex = position - gAcSystem.messageBase;
    if (magic == 0x64646464 && acg_readIndex == acg_writeIndex) {
        return;
    }
    acG2Read(gAcSystem.messages, (void *)gAcSystem.messageArray, 64);
    while (acg_readIndex != acg_writeIndex) {
        cb = gAcCmdArmCallbackHandler;
        if (cb != NULL) {
            cb(gAcSystem.messages[acg_readIndex]);
        }
        cb = acg_callback;
        if (cb != NULL) {
            cb(gAcSystem.messages[acg_readIndex]);
        }
        acg_readIndex = (acg_readIndex + 1) & 63;
    }
}
