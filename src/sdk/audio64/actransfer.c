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

extern AC_GLOBALS g_8c526c0c;
extern void fn_8c0ce704(Sint32 code, const char *msg);
extern void fn_8c0ce76a(void);
extern Sint32 acCkset_imask(Sint32 mask);
extern void acOCBI(Uint32 p, Uint32 n);
extern void acOCBWB(Uint32 p, Uint32 n);
extern Bool a64DmaSuspendAll(void);
extern Bool fn_8c0bb32a(Uint32 p);
extern Bool acG2Write(void *target, void *source, Uint32 sizeInBytes);
extern Bool acG2Read(void *target, void *source, Uint32 sizeInBytes);
extern void *fn_8c0ce14c(Sint32 event, void (*func)(Sint32), Sint32 prio, Sint32 arg);
extern void fn_8c0ce152(void *handle);

void fn_8c0ce9fa(Sint32 event);
void fn_8c0cea2a(void);
Bool fn_8c0cea88(void);
void fn_8c0cead4(AC_TRANSFER *request);
AC_TRANSFER *fn_8c0ceb1c(Bool remove);
void *fn_8c0ceb76(Sint32 event, void (*func)(Sint32), Sint32 prio);
void fn_8c0ceb8a(void **handle);

Bool acSetTransferMode(Sint32 mode)
{
    if (mode != 0 && mode != 1) {
        fn_8c0ce704(102, "acSetTransferMode - mode is out of range");
        return 0;
    }
    if (g_8c526c0c.mode != mode) {
        if (mode == 1 && g_8c526c0c.handler == NULL) {
            g_8c526c0c.handler = fn_8c0ceb76(0xa60, fn_8c0ce9fa, 97);
            if (g_8c526c0c.handler == NULL) {
                fn_8c0ce704(0x326, "acSetTransferMode - add handler failed");
                return 0;
            }
        }
        g_8c526c0c.mode = mode;
    }
    fn_8c0ce76a();
    return 1;
}

Bool fn_8c0ce80c(Sint32 *mode)
{
    *mode = g_8c526c0c.mode;
    fn_8c0ce76a();
    return 1;
}

Bool acTransfer(AC_TRANSFER *request)
{
    Sint32 mode;
    Bool ok;
    Uint32 x;

    if (request == NULL) {
        fn_8c0ce704(102, "acTransfer - request is NULL");
        return 0;
    }
    if (request->direction == 0) {
        if (!fn_8c0bb32a(request->target)) {
            request->status = 0x1fa;
            fn_8c0ce704(0x1fa, "acTransfer - target must be in AICA memory");
            return 0;
        }
        if (fn_8c0bb32a(request->source)) {
            request->status = 0x1fb;
            fn_8c0ce704(0x1fb, "acTransfer - source must be in SH4 memory");
            return 0;
        }
        acOCBWB(request->source, request->size);
    } else {
        if (!fn_8c0bb32a(request->target)) {
            request->status = 0x1fa;
            fn_8c0ce704(0x1fa, "acTransfer - target must be in AICA memory");
            return 0;
        }
        if (fn_8c0bb32a(request->source)) {
            request->status = 0x1fb;
            fn_8c0ce704(0x1fb, "acTransfer - source must be in SH4 memory");
            return 0;
        }
        acOCBI(request->source, request->size);
    }
    mode = g_8c526c0c.mode;
    if (mode == 1) {
        x = request->target | request->source | request->size;
        if (x & 31) {
            request->status = 0x1f5;
            fn_8c0ce704(0x1f5, "acTransfer - target/source/size must be 32-byte aligned");
            return 0;
        }
    } else {
        x = request->target | request->source | request->size;
        if (x & 3) {
            request->status = 0x1f6;
            fn_8c0ce704(0x1f6, "acTransfer - target/source/size must be dword aligned");
            return 0;
        }
    }
    if (mode == 1) {
        if (fn_8c0cea88()) {
            request->status = 0x325;
            fn_8c0ce704(0x325, "acTransfer - transfer queue is full");
            return 0;
        }
        request->status = 0x321;
        fn_8c0cead4(request);
        fn_8c0cea2a();
        fn_8c0ce76a();
        return 1;
    } else {
        fn_8c0ce76a();
        ok = request->direction == 0 ? acG2Write((void *)request->target, (void *)request->source, request->size)
                                     : acG2Read((void *)request->target, (void *)request->source, request->size);
        request->status = ok ? 0x322 : 0x324;
    }
    return ok;
}

void fn_8c0ce9ac(void)
{
    AC_TRANSFER *request;
    void (*callback)(AC_TRANSFER *);

    a64DmaSuspendAll();
    acSetTransferMode(0);
    fn_8c0ceb8a(&g_8c526c0c.handler);
    fn_8c0ceb8a(&g_8c526c0c.handler1);
    fn_8c0ceb8a(&g_8c526c0c.handler2);
    fn_8c0ceb8a(&g_8c526c0c.handler3);
    while ((request = fn_8c0ceb1c(1)) != NULL) {
        callback = request->callback;
        request->status = 0x323;
        if (callback != NULL) {
            callback(request);
        }
    }
}

void fn_8c0ce9fa(Sint32 event)
{
    AC_TRANSFER *request;
    void (*callback)(AC_TRANSFER *);

    if (event == 0xa60) {
        request = fn_8c0ceb1c(1);
        callback = request->callback;
        request->status = 0x322;
        SB_ISTNRM = 0x8000;
        if (callback != NULL) {
            callback(request);
        }
        fn_8c0cea2a();
    }
}

void fn_8c0cea2a(void)
{
    Sint32 old = acCkset_imask(15);
    volatile G2_DMA *dma = G2_AICA_DMA;
    AC_TRANSFER *request;

    if (dma->start == 0) {
        request = fn_8c0ceb1c(0);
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

Bool fn_8c0cea88(void)
{
    return g_8c526c0c.queue[(g_8c526c0c.tail + 1) & 63] != NULL;
}

void fn_8c0cead4(AC_TRANSFER *request)
{
    Sint32 old = acCkset_imask(15);

    g_8c526c0c.queue[g_8c526c0c.tail] = request;
    g_8c526c0c.tail = (g_8c526c0c.tail + 1) & 63;
    _builtin_set_imask(old);
}

AC_TRANSFER *fn_8c0ceb1c(Bool remove)
{
    Sint32 old = acCkset_imask(15);
    AC_TRANSFER *request = g_8c526c0c.queue[g_8c526c0c.head];

    if (remove) {
        g_8c526c0c.queue[g_8c526c0c.head] = NULL;
        g_8c526c0c.head = (g_8c526c0c.head + 1) & 63;
    }
    _builtin_set_imask(old);
    return request;
}

void *fn_8c0ceb76(Sint32 event, void (*func)(Sint32), Sint32 prio)
{
    void *h = fn_8c0ce14c(event, func, prio, event);
    return h;
}

void fn_8c0ceb8a(void **handle)
{
    fn_8c0ce152(*handle);
    *handle = NULL;
}
