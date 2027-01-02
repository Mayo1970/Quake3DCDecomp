typedef long Sint32;
typedef unsigned long Uint32;
typedef unsigned char Uint8;
typedef Sint32 Bool;
#define NULL 0

typedef struct AC_TRANSFER {
    Uint32 target;
    Uint32 source;
    Uint32 size;
    Uint32 direction;
    Uint32 status;
    void (*callback)(struct AC_TRANSFER *);
} AC_TRANSFER;

typedef struct {
    Uint8 pad0[0x98];
    Sint32 mode;
    void *handler;
    void *handler1;
    void *handler2;
    void *handler3;
    Uint32 head;
    Uint32 tail;
    AC_TRANSFER *queue[64];
} AC_GLOBALS;

typedef struct {
    Uint32 target;
    Uint32 source;
    Uint32 size;
    Uint32 direction;
    Uint32 trigger;
    Uint32 enable;
    Uint32 start;
} G2_DMA;

#define G2_AICA_DMA ((volatile G2_DMA *)0xa05f7800)
#define SB_ISTNRM (*(volatile Uint32 *)0xa05f6900)

extern AC_GLOBALS gAcSystem;
extern void acErrorSet(Sint32 code, const char *msg);
extern void acErrorClear(void);
extern Sint32 acCkset_imask(Sint32 mask);
extern void acOCBI(Uint32 p, Uint32 n);
extern void acOCBWB(Uint32 p, Uint32 n);
extern Bool a64DmaSuspendAll(void);
extern Bool acSystemIsSoundMemory(Uint32 p);
extern Bool acG2Write(void *target, void *source, Uint32 sizeInBytes);
extern Bool acG2Read(void *target, void *source, Uint32 sizeInBytes);
extern void *a64ChainAddHandler(Sint32 event, void (*func)(Sint32), Sint32 prio, Sint32 arg);
extern void a64ChainDeleteHandler(void *handle);

void acTransferDmaHandler(Sint32 event);
void acTransferStartNext(void);
Bool acTransferQueueIsFull(void);
void acTransferQueueAdd(AC_TRANSFER *request);
AC_TRANSFER *acTransferQueueGetHead(Bool remove);
void *acTransferAddHandler(Sint32 event, void (*func)(Sint32), Sint32 prio);
void acTransferDeleteHandler(void **handle);

Bool acSetTransferMode(Sint32 mode)
{
    if (mode != 0 && mode != 1) {
        acErrorSet(102, "acSetTransferMode - mode is out of range");
        return 0;
    }
    if (gAcSystem.mode != mode) {
        if (mode == 1 && gAcSystem.handler == NULL) {
            gAcSystem.handler = acTransferAddHandler(0xa60, acTransferDmaHandler, 97);
            if (gAcSystem.handler == NULL) {
                acErrorSet(0x326, "acSetTransferMode - add handler failed");
                return 0;
            }
        }
        gAcSystem.mode = mode;
    }
    acErrorClear();
    return 1;
}

Bool acGetTransferMode(Sint32 *mode)
{
    *mode = gAcSystem.mode;
    acErrorClear();
    return 1;
}

Bool acTransfer(AC_TRANSFER *request)
{
    Sint32 mode;
    Bool ok;
    Uint32 x;

    if (request == NULL) {
        acErrorSet(102, "acTransfer - request is NULL");
        return 0;
    }
    if (request->direction == 0) {
        if (!acSystemIsSoundMemory(request->target)) {
            request->status = 0x1fa;
            acErrorSet(0x1fa, "acTransfer - target must be in AICA memory");
            return 0;
        }
        if (acSystemIsSoundMemory(request->source)) {
            request->status = 0x1fb;
            acErrorSet(0x1fb, "acTransfer - source must be in SH4 memory");
            return 0;
        }
        acOCBWB(request->source, request->size);
    } else {
        if (!acSystemIsSoundMemory(request->target)) {
            request->status = 0x1fa;
            acErrorSet(0x1fa, "acTransfer - target must be in AICA memory");
            return 0;
        }
        if (acSystemIsSoundMemory(request->source)) {
            request->status = 0x1fb;
            acErrorSet(0x1fb, "acTransfer - source must be in SH4 memory");
            return 0;
        }
        acOCBI(request->source, request->size);
    }
    mode = gAcSystem.mode;
    if (mode == 1) {
        x = request->target | request->source | request->size;
        if (x & 31) {
            request->status = 0x1f5;
            acErrorSet(0x1f5, "acTransfer - target/source/size must be 32-byte aligned");
            return 0;
        }
    } else {
        x = request->target | request->source | request->size;
        if (x & 3) {
            request->status = 0x1f6;
            acErrorSet(0x1f6, "acTransfer - target/source/size must be dword aligned");
            return 0;
        }
    }
    if (mode == 1) {
        if (acTransferQueueIsFull()) {
            request->status = 0x325;
            acErrorSet(0x325, "acTransfer - transfer queue is full");
            return 0;
        }
        request->status = 0x321;
        acTransferQueueAdd(request);
        acTransferStartNext();
        acErrorClear();
        return 1;
    } else {
        acErrorClear();
        ok = request->direction == 0 ? acG2Write((void *)request->target, (void *)request->source, request->size)
                                     : acG2Read((void *)request->target, (void *)request->source, request->size);
        request->status = ok ? 0x322 : 0x324;
    }
    return ok;
}

void acTransferShutdown(void)
{
    AC_TRANSFER *request;
    void (*callback)(AC_TRANSFER *);

    a64DmaSuspendAll();
    acSetTransferMode(0);
    acTransferDeleteHandler(&gAcSystem.handler);
    acTransferDeleteHandler(&gAcSystem.handler1);
    acTransferDeleteHandler(&gAcSystem.handler2);
    acTransferDeleteHandler(&gAcSystem.handler3);
    while ((request = acTransferQueueGetHead(1)) != NULL) {
        callback = request->callback;
        request->status = 0x323;
        if (callback != NULL) {
            callback(request);
        }
    }
}

void acTransferDmaHandler(Sint32 event)
{
    AC_TRANSFER *request;
    void (*callback)(AC_TRANSFER *);

    if (event == 0xa60) {
        request = acTransferQueueGetHead(1);
        callback = request->callback;
        request->status = 0x322;
        SB_ISTNRM = 0x8000;
        if (callback != NULL) {
            callback(request);
        }
        acTransferStartNext();
    }
}

void acTransferStartNext(void)
{
    Sint32 old = acCkset_imask(15);
    volatile G2_DMA *dma = G2_AICA_DMA;
    AC_TRANSFER *request;

    if (dma->start == 0) {
        request = acTransferQueueGetHead(0);
        if (request != NULL) {
            dma->enable = 0;
            dma->target = request->target & 0x0fffffff;
            dma->source = request->source & 0x0fffffff;
            dma->size = request->size;
            dma->direction = request->direction;
            dma->trigger = 5;
            dma->enable = 1;
            dma->start = 1;
        }
    }
    _builtin_set_imask(old);
}

Bool acTransferQueueIsFull(void)
{
    return gAcSystem.queue[(gAcSystem.tail + 1) & 63] != NULL;
}

void acTransferQueueAdd(AC_TRANSFER *request)
{
    Sint32 old = acCkset_imask(15);

    gAcSystem.queue[gAcSystem.tail] = request;
    gAcSystem.tail = (gAcSystem.tail + 1) & 63;
    _builtin_set_imask(old);
}

AC_TRANSFER *acTransferQueueGetHead(Bool remove)
{
    Sint32 old = acCkset_imask(15);
    AC_TRANSFER *request = gAcSystem.queue[gAcSystem.head];

    if (remove) {
        gAcSystem.queue[gAcSystem.head] = NULL;
        gAcSystem.head = (gAcSystem.head + 1) & 63;
    }
    _builtin_set_imask(old);
    return request;
}

void *acTransferAddHandler(Sint32 event, void (*func)(Sint32), Sint32 prio)
{
    void *h = a64ChainAddHandler(event, func, prio, event);
    return h;
}

void acTransferDeleteHandler(void **handle)
{
    a64ChainDeleteHandler(*handle);
    *handle = NULL;
}
