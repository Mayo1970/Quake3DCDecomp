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

extern AC_GLOBALS g_8c526c0c;
extern void fn_8c0ce704(Sint32 code, const char *msg);
extern Sint32 acCkset_imask(Sint32 mask);
extern void acDebugBreak(void);
/* The ternary form matters: an if makes SHC share one load of acDebugBreak's address. */
#define AC_ASSERT(x) ((x) ? (void)0 : acDebugBreak())
extern Bool a64DmaResumeAll(void);
extern Bool a64DmaSuspendAll(void);
extern void fn_8c0bac72(void);
extern Bool acG2Fill(void *p, Uint32 v, Uint32 n);
extern Bool acG2WriteLong(Uint32 *p, Uint32 v);
extern Bool fn_8c0ce80c(Sint32 *mode);
extern Bool acSetTransferMode(Sint32 mode);
extern Bool acTransfer(AC_TRANSFER *request);

Uint32 fn_8c0ce332(Uint32 i);
Uint32 fn_8c0ce342(Uint32 i);
void fn_8c0ce352(Uint32 n);
void fn_8c0ce510(AC_TRANSFER *request);
Bool fn_8c0ce584(AC_COMMAND *cmd);
Bool fn_8c0ce660(AC_COMMAND *cmd);

Uint32 g_8c10f964 = 0;
Uint32 g_8c10f968 = 0;
Uint32 g_8c10f96c[32] = {0};
void (*g_8c10f9ec)(Uint32) = NULL;
Bool (*g_8c10f9f0)(AC_COMMAND *) = fn_8c0ce660;

Bool acCmdQueueInit(void *buffer, Uint32 size)
{
    if (g_8c526c0c.slot != -1) {
        fn_8c0ce704(0x2bf, "acCmdQueueInit - must be called before issuing any commands");
        return 0;
    }
    if (buffer == NULL) {
        fn_8c0ce704(0x2c0, "acCmdQueueInit - buffer is NULL");
        return 0;
    }
    if (size < 0x2dc) {
        fn_8c0ce704(0x2c0, "acCmdQueueInit - minimum size is (AC_COMMAND_QUEUE_SIZE + AC_COMMAND_BUCKET_SIZE)");
        return 0;
    }
    memset(buffer, 0, size);
    g_8c526c0c.queue = (AC_QUEUE *)(((Uint32)buffer + 3) & ~3);
    g_8c526c0c.queue->buckets = (size - 156) / sizeof(AC_BUCKET);
    for (g_8c526c0c.queue->head = 0; g_8c526c0c.queue->head < g_8c526c0c.queue->buckets;
         g_8c526c0c.queue->head++) {
        AC_BUCKET *b = &g_8c526c0c.queue->bucket[g_8c526c0c.queue->head];
        b->data = (AC_COMMAND *)(((Uint32)b->area + 31) & ~31);
    }
    g_8c526c0c.queue->sent = g_8c526c0c.queue->total = 0;
    memset(g_8c526c0c.queue->histogram, 0, sizeof(g_8c526c0c.queue->histogram));
    g_8c526c0c.queue->head = fn_8c0ce342(0);
    g_8c526c0c.queue->tail = fn_8c0ce332(g_8c526c0c.queue->head);
    g_8c526c0c.queue->bucket[g_8c526c0c.queue->head].count =
        g_8c526c0c.queue->bucket[g_8c526c0c.queue->tail].count = 0;
    g_8c10f9ec = fn_8c0ce352;
    g_8c10f9f0 = fn_8c0ce584;
    g_8c526c0c.queue->busy = 0;
}

void fn_8c0ce2d0(Uint32 *sent, Uint32 *total, Uint32 **histogram)
{
    if (sent != NULL) {
        *sent = g_8c526c0c.queue != NULL ? g_8c526c0c.queue->sent : g_8c10f964;
    }
    if (total != NULL) {
        *total = g_8c526c0c.queue != NULL ? g_8c526c0c.queue->total : g_8c10f968;
    }
    if (histogram != NULL) {
        *histogram = g_8c526c0c.queue != NULL ? g_8c526c0c.queue->histogram : g_8c10f96c;
    }
}

void fn_8c0ce320(void)
{
    g_8c10f9ec = NULL;
    acG2Fill(g_8c526c0c.table, 0, 0x200);
}

Uint32 fn_8c0ce332(Uint32 i)
{
    return (i + 1) & (g_8c526c0c.queue->buckets - 1);
}

Uint32 fn_8c0ce342(Uint32 i)
{
    return (i - 1) & (g_8c526c0c.queue->buckets - 1);
}

void fn_8c0ce352(Uint32 n)
{
    Sint32 mode;
    Sint32 old;
    Uint32 i;
    AC_BUCKET *b;

    if (n < 127 - g_8c526c0c.queue->head) {
        return;
    }
    if (n > 127) {
        return;
    }
    old = acCkset_imask(15);
    i = fn_8c0ce332(g_8c526c0c.queue->head);
    g_8c526c0c.queue->busy = g_8c526c0c.queue->bucket[i].count == 0 ? 0 : 1;
    if (g_8c526c0c.queue->busy == 1) {
        if (i == g_8c526c0c.queue->tail) {
            g_8c526c0c.queue->tail = fn_8c0ce332(g_8c526c0c.queue->tail);
        }
        g_8c526c0c.queue->head = i;
    }
    _builtin_set_imask(old);
    if (g_8c526c0c.queue->busy != 1) {
        return;
    }
    b = &g_8c526c0c.queue->bucket[g_8c526c0c.queue->head];
    if (++g_8c526c0c.queue->sent == 0) {
        g_8c526c0c.queue->sent = 1;
        g_8c526c0c.queue->total = 0;
    }
    g_8c526c0c.queue->total += b->count;
    g_8c526c0c.queue->histogram[b->count]++;
    for (; b->count < 32; b->count++) {
        b->data[b->count].w[0] = 0x7f7fffff;
    }
    b->first = b->data[0].w[0];
    b->data[0].w[0] = 0;
    *(Uint16 *)&b->data[31] = 0x9e;
    ((Uint8 *)&b->data[31])[2] = 127 - g_8c526c0c.queue->head;
    b->request.target = (Uint32)g_8c526c0c.table;
    b->request.source = (Uint32)b->data;
    b->request.size = 0x200;
    b->request.unused = 0;
    b->request.status = 0;
    b->request.callback = (void (*)(void *))fn_8c0ce510;
    AC_ASSERT(fn_8c0ce80c(&mode));
    if (mode != 1) {
        AC_ASSERT(acSetTransferMode(1));
    }
    AC_ASSERT(acTransfer(&b->request));
    AC_ASSERT(acSetTransferMode(mode));
}

void fn_8c0ce510(AC_TRANSFER *request)
{
    Uint32 target;
    Uint32 status;
    AC_BUCKET *b;

    target = request->target;
    b = (AC_BUCKET *)request;
    AC_ASSERT((status = request->status) == 0x322 || status == 0x323);
    acG2WriteLong((Uint32 *)target, b->first);
    acG2WriteLong((Uint32 *)g_8c526c0c.flag, -1);
    b->first = 0;
    b->count = 0;
}

Bool fn_8c0ce584(AC_COMMAND *cmd)
{
    Sint32 old = acCkset_imask(15);
    AC_BUCKET *b = &g_8c526c0c.queue->bucket[g_8c526c0c.queue->tail];
    Uint32 i;

    if (b->count >= 31) {
        i = fn_8c0ce332(g_8c526c0c.queue->tail);
        if (i == g_8c526c0c.queue->head) {
            _builtin_set_imask(old);
            return 0;
        }
        g_8c526c0c.queue->tail = i;
        b = &g_8c526c0c.queue->bucket[g_8c526c0c.queue->tail];
    }
    b->data[b->count].w[0] = cmd->w[0];
    b->data[b->count].w[1] = cmd->w[1];
    b->data[b->count].w[2] = cmd->w[2];
    b->data[b->count].w[3] = cmd->w[3];
    b->count++;
    if (g_8c526c0c.queue->busy == 0) {
        fn_8c0ce352(127);
    }
    _builtin_set_imask(old);
    return 1;
}

Bool fn_8c0ce660(AC_COMMAND *cmd)
{
    Bool ok;
    Sint32 old;
    Sint32 slot;

    old = acCkset_imask(15);
    a64DmaSuspendAll();
    fn_8c0bac72();
    slot = g_8c526c0c.slot;
    g_8c526c0c.slot = (g_8c526c0c.slot + 1) & 31;
    if ((g_8c526c0c.table[g_8c526c0c.slot * 4] & 0xffff) != 0) {
        g_8c526c0c.slot = slot;
        ok = 0;
    } else {
        volatile Uint32 *e = &g_8c526c0c.table[g_8c526c0c.slot << 2];
        e[3] = cmd->w[3];
        e[2] = cmd->w[2];
        e[1] = cmd->w[1];
        e[0] = cmd->w[0];
        *g_8c526c0c.flag = -1;
        ok = 1;
    }
    a64DmaResumeAll();
    _builtin_set_imask(old);
    return ok;
}
