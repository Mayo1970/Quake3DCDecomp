typedef long Sint32;
typedef unsigned long Uint32;
typedef unsigned short Uint16;
typedef unsigned char Uint8;
typedef short Sint16;
typedef Sint32 Bool;
typedef unsigned long size_t;
#define NULL 0
extern void *memset(void *d, int c, size_t n);

typedef struct {
    Uint32 w[4];
} AC_COMMAND;

typedef struct {
    Uint32 target;
    Uint32 source;
    Uint32 size;
    Uint32 unused;
    Uint32 status;
    void (*callback)(void *);
} AC_TRANSFER;

typedef struct {
    AC_TRANSFER request;
    Uint32 first;
    Uint32 count;
    AC_COMMAND *data;
    Uint8 area[0x220];
} AC_BUCKET;

typedef struct {
    Uint32 head;
    Uint32 tail;
    Uint32 buckets;
    Sint32 busy;
    Uint32 sent;
    Uint32 total;
    Uint32 histogram[32];
    AC_BUCKET bucket[1];
} AC_QUEUE;

typedef struct {
    Uint8 pad0[16];
    Uint32 *table;
    volatile Sint16 slot;
    Uint8 pad1[2];
    volatile Uint32 *flag;
    Uint8 pad2[0x2bc - 28];
    AC_QUEUE *queue;
} AC_GLOBALS;

extern AC_GLOBALS gAcSystem;
extern void acErrorSet(Sint32 code, const char *msg);
extern Sint32 acCkset_imask(Sint32 mask);
extern void acDebugBreak(void);
/* The ternary form matters: an if makes SHC share one load of acDebugBreak's address. */
#define AC_ASSERT(x) ((x) ? (void)0 : acDebugBreak())
extern Bool a64DmaResumeAll(void);
extern Bool a64DmaSuspendAll(void);
extern void acG2FifoCheck(void);
extern Bool acG2Fill(void *p, Uint32 v, Uint32 n);
extern Bool acG2WriteLong(Uint32 *p, Uint32 v);
extern Bool acGetTransferMode(Sint32 *mode);
extern Bool acSetTransferMode(Sint32 mode);
extern Bool acTransfer(AC_TRANSFER *request);

Uint32 acCmdQueueNextBucket(Uint32 i);
Uint32 acCmdQueuePrevBucket(Uint32 i);
void acCmdQueueSendBucket(Uint32 n);
void acCmdQueueTransferCallback(AC_TRANSFER *request);
Bool acCmdQueueAdd(AC_COMMAND *cmd);
Bool acCmdSendDirect(AC_COMMAND *cmd);

Uint32 acg_noQueueSent = 0;
Uint32 acg_noQueueTotal = 0;
Uint32 acg_noQueueHistogram[32] = {0};
void (*gAcCmdArmCallbackHandler)(Uint32) = NULL;
Bool (*gAcCmdQueueHandler)(AC_COMMAND *) = acCmdSendDirect;

Bool acCmdQueueInit(void *buffer, Uint32 size)
{
    if (gAcSystem.slot != -1) {
        acErrorSet(0x2bf, "acCmdQueueInit - must be called before issuing any commands");
        return 0;
    }
    if (buffer == NULL) {
        acErrorSet(0x2c0, "acCmdQueueInit - buffer is NULL");
        return 0;
    }
    if (size < 0x2dc) {
        acErrorSet(0x2c0, "acCmdQueueInit - minimum size is (AC_COMMAND_QUEUE_SIZE + AC_COMMAND_BUCKET_SIZE)");
        return 0;
    }
    memset(buffer, 0, size);
    gAcSystem.queue = (AC_QUEUE *)(((Uint32)buffer + 3) & ~3);
    gAcSystem.queue->buckets = (size - 156) / sizeof(AC_BUCKET);
    for (gAcSystem.queue->head = 0; gAcSystem.queue->head < gAcSystem.queue->buckets;
         gAcSystem.queue->head++) {
        AC_BUCKET *b = &gAcSystem.queue->bucket[gAcSystem.queue->head];
        b->data = (AC_COMMAND *)(((Uint32)b->area + 31) & ~31);
    }
    gAcSystem.queue->sent = gAcSystem.queue->total = 0;
    memset(gAcSystem.queue->histogram, 0, sizeof(gAcSystem.queue->histogram));
    gAcSystem.queue->head = acCmdQueuePrevBucket(0);
    gAcSystem.queue->tail = acCmdQueueNextBucket(gAcSystem.queue->head);
    gAcSystem.queue->bucket[gAcSystem.queue->head].count =
        gAcSystem.queue->bucket[gAcSystem.queue->tail].count = 0;
    gAcCmdArmCallbackHandler = acCmdQueueSendBucket;
    gAcCmdQueueHandler = acCmdQueueAdd;
    gAcSystem.queue->busy = 0;
}

void acCmdQueueGetStats(Uint32 *sent, Uint32 *total, Uint32 **histogram)
{
    if (sent != NULL) {
        *sent = gAcSystem.queue != NULL ? gAcSystem.queue->sent : acg_noQueueSent;
    }
    if (total != NULL) {
        *total = gAcSystem.queue != NULL ? gAcSystem.queue->total : acg_noQueueTotal;
    }
    if (histogram != NULL) {
        *histogram = gAcSystem.queue != NULL ? gAcSystem.queue->histogram : acg_noQueueHistogram;
    }
}

void acCmdShutdown(void)
{
    gAcCmdArmCallbackHandler = NULL;
    acG2Fill(gAcSystem.table, 0, 0x200);
}

Uint32 acCmdQueueNextBucket(Uint32 i)
{
    return (i + 1) & (gAcSystem.queue->buckets - 1);
}

Uint32 acCmdQueuePrevBucket(Uint32 i)
{
    return (i - 1) & (gAcSystem.queue->buckets - 1);
}

void acCmdQueueSendBucket(Uint32 n)
{
    Sint32 mode;
    Sint32 old;
    Uint32 i;
    AC_BUCKET *b;

    if (n < 127 - gAcSystem.queue->head) {
        return;
    }
    if (n > 127) {
        return;
    }
    old = acCkset_imask(15);
    i = acCmdQueueNextBucket(gAcSystem.queue->head);
    gAcSystem.queue->busy = gAcSystem.queue->bucket[i].count == 0 ? 0 : 1;
    if (gAcSystem.queue->busy == 1) {
        if (i == gAcSystem.queue->tail) {
            gAcSystem.queue->tail = acCmdQueueNextBucket(gAcSystem.queue->tail);
        }
        gAcSystem.queue->head = i;
    }
    _builtin_set_imask(old);
    if (gAcSystem.queue->busy != 1) {
        return;
    }
    b = &gAcSystem.queue->bucket[gAcSystem.queue->head];
    if (++gAcSystem.queue->sent == 0) {
        gAcSystem.queue->sent = 1;
        gAcSystem.queue->total = 0;
    }
    gAcSystem.queue->total += b->count;
    gAcSystem.queue->histogram[b->count]++;
    for (; b->count < 32; b->count++) {
        b->data[b->count].w[0] = 0x7f7fffff;
    }
    b->first = b->data[0].w[0];
    b->data[0].w[0] = 0;
    *(Uint16 *)&b->data[31] = 0x9e;
    ((Uint8 *)&b->data[31])[2] = 127 - gAcSystem.queue->head;
    b->request.target = (Uint32)gAcSystem.table;
    b->request.source = (Uint32)b->data;
    b->request.size = 0x200;
    b->request.unused = 0;
    b->request.status = 0;
    b->request.callback = (void (*)(void *))acCmdQueueTransferCallback;
    AC_ASSERT(acGetTransferMode(&mode));
    if (mode != 1) {
        AC_ASSERT(acSetTransferMode(1));
    }
    AC_ASSERT(acTransfer(&b->request));
    AC_ASSERT(acSetTransferMode(mode));
}

void acCmdQueueTransferCallback(AC_TRANSFER *request)
{
    Uint32 target;
    Uint32 status;
    AC_BUCKET *b;

    target = request->target;
    b = (AC_BUCKET *)request;
    AC_ASSERT((status = request->status) == 0x322 || status == 0x323);
    acG2WriteLong((Uint32 *)target, b->first);
    acG2WriteLong((Uint32 *)gAcSystem.flag, -1);
    b->first = 0;
    b->count = 0;
}

Bool acCmdQueueAdd(AC_COMMAND *cmd)
{
    Sint32 old = acCkset_imask(15);
    AC_BUCKET *b = &gAcSystem.queue->bucket[gAcSystem.queue->tail];
    Uint32 i;

    if (b->count >= 31) {
        i = acCmdQueueNextBucket(gAcSystem.queue->tail);
        if (i == gAcSystem.queue->head) {
            _builtin_set_imask(old);
            return 0;
        }
        gAcSystem.queue->tail = i;
        b = &gAcSystem.queue->bucket[gAcSystem.queue->tail];
    }
    b->data[b->count].w[0] = cmd->w[0];
    b->data[b->count].w[1] = cmd->w[1];
    b->data[b->count].w[2] = cmd->w[2];
    b->data[b->count].w[3] = cmd->w[3];
    b->count++;
    if (gAcSystem.queue->busy == 0) {
        acCmdQueueSendBucket(127);
    }
    _builtin_set_imask(old);
    return 1;
}

Bool acCmdSendDirect(AC_COMMAND *cmd)
{
    Bool ok;
    Sint32 old;
    Sint32 slot;

    old = acCkset_imask(15);
    a64DmaSuspendAll();
    acG2FifoCheck();
    slot = gAcSystem.slot;
    gAcSystem.slot = (gAcSystem.slot + 1) & 31;
    if ((gAcSystem.table[gAcSystem.slot * 4] & 0xffff) != 0) {
        gAcSystem.slot = slot;
        ok = 0;
    } else {
        volatile Uint32 *e = &gAcSystem.table[gAcSystem.slot << 2];
        e[3] = cmd->w[3];
        e[2] = cmd->w[2];
        e[1] = cmd->w[1];
        e[0] = cmd->w[0];
        *gAcSystem.flag = -1;
        ok = 1;
    }
    a64DmaResumeAll();
    _builtin_set_imask(old);
    return ok;
}
