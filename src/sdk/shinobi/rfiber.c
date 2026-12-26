/* rfiber.obj: fiber servers. setjmp and longjmp switch between a server and its fibers. */
typedef int jmp_buf[38];
typedef int Context[64];

typedef struct {
    unsigned long *stack;
    long words;
    long unused1;
    long state;
    long level;
    unsigned long wake;
    Context context;
    void (*onFree)(void);
    void *unused2;
    void *unused3;
} Fiber;

typedef struct {
    long used;
    Context scheduler;
    Context initial;
    unsigned long tick;
    long slots;
    long live;
    Fiber fibers[10];
    Fiber *running;
} FiberServer;

/* rfCreateFiber copies more than its jmp_buf holds, as the disc does */
#pragma GCC diagnostic ignored "-Wstringop-overread"
#define NULL ((void *)0)

enum { FREE, READY, KILLED, ENDED };

extern void *memset(void *to, int c, unsigned long n);
extern void *memcpy(void *to, const void *from, unsigned long n);
extern int setjmp(jmp_buf env);
extern void longjmp(jmp_buf env, int value);
extern int _builtin_get_fpscr(void);
extern void _builtin_set_fpscr(int value);

void rfDestroyServer(FiberServer *server);
void rfWakeupFiber(FiberServer *server, long index);
void rfSleepFiber(long ticks);

static FiberServer servers[2];
static FiberServer *current;
static FiberServer *previous;
static long serverCount;

void rfInitSystem(void)
{
    memset(servers, 0, sizeof(servers));
    current = NULL;
    previous = NULL;
    serverCount = 0;
}

FiberServer *rfCreateServer(long slots)
{
    int i;
    int mask;
    FiberServer *server;

    mask = _builtin_get_imask();
    _builtin_set_imask(15);
    server = servers;
    for (i = 0; i < 2; i++, server++)
        if (!server->used)
            break;
    if (i == 2) {
        server = NULL;
    } else {
        server->slots = slots;
        server->live = 0;
        server->tick = 0;
        memset(server->fibers, 0, sizeof(server->fibers));
        memset(server->initial, 0, sizeof(server->initial));
        setjmp(server->initial);
        server->used = 1;
        serverCount++;
    }
    _builtin_set_imask(mask);
    return server;
}

/* live never rises, so a full server is not refused: the search for a free fiber runs past
   slots, and past fibers[] once all ten are in use. The last copy reads past env. */
long rfCreateFiber(FiberServer *server, void (*entry)(void), unsigned long *stack, unsigned long bytes)
{
    int i;
    Fiber *fiber;
    jmp_buf env;

    memset(env, 0, sizeof(env));
    if (server->live == server->slots)
        return -1;
    for (i = 0, fiber = server->fibers; fiber->state; fiber++, i++)
        ;
    fiber->unused1 = 0;
    bytes /= sizeof(*stack);
    fiber->state = READY;
    fiber->wake = server->tick;
    fiber->stack = stack;
    fiber->words = bytes;
    fiber->onFree = NULL;
    fiber->level = 0;
    fiber->unused2 = NULL;
    memcpy(fiber->context, server->initial, sizeof(fiber->context));
    setjmp(env);
    memcpy(fiber->context, env, sizeof(fiber->context));
    fiber->context[0] = (int)(unsigned long)&stack[bytes - 1];
    fiber->context[2] = (int)(unsigned long)entry;
    return i;
}

static void freeFiber(FiberServer *server, Fiber *fiber)
{
    server->live--;
    fiber->state = FREE;
    if (fiber->onFree)
        fiber->onFree();
}

void rfExitSystem(void)
{
    FiberServer *server;
    int i;

    for (server = servers, i = 0; i < 2; i++, server++)
        if (server->used)
            rfDestroyServer(server);
}

void rfDestroyServer(FiberServer *server)
{
    Fiber *fiber;
    int i;

    for (i = 0, fiber = server->fibers; i < server->slots; i++, fiber++)
        if (fiber->state)
            freeFiber(server, fiber);
    memset(server, 0, sizeof(*server));
}

void rfEndFiber(void)
{
    current->running->state = ENDED;
    rfSleepFiber(0);
}

long rfKillFiber(FiberServer *server, long index)
{
    Fiber *fiber = &server->fibers[index];

    if (fiber->state == READY) {
        rfWakeupFiber(server, index);
        fiber->state = KILLED;
        return 0;
    }
    return -1;
}

void rfKillFiberLevel(FiberServer *server, long level)
{
    int i;
    Fiber *fiber;

    for (i = 0, fiber = server->fibers; i < server->slots; i++, fiber++) {
        if (!fiber->state)
            continue;
        if (fiber->level <= level)
            rfKillFiber(server, i);
    }
}

void rfWakeupFiber(FiberServer *server, long index)
{
    Fiber *fiber = &server->fibers[index];

    if (fiber->state)
        fiber->wake = server->tick;
}

void rfSleepFiber(long ticks)
{
    current->running->wake = ticks >= 0 ? current->tick + ticks : 0x7fffffff;
    if (setjmp(current->running->context) == 0)
        longjmp(current->scheduler, 1);
}

void rfSleepVFiber(void)
{
    rfSleepFiber(1);
}

void rfExecFiberServer(FiberServer *server)
{
    int i;
    int fpscr;
    Fiber *fiber;

    previous = current;
    current = server;
    fiber = server->fibers;
    i = 0;
    fpscr = _builtin_get_fpscr();
    _builtin_set_fpscr(0x40000);
    /* rfSleepFiber jumps back here when a fiber sleeps or ends. C doesn't guarantee
       i and fiber after the jump, because the loop changes them after setjmp. */
    setjmp(server->scheduler);
    for (; i < server->slots; i++, fiber++) {
        server->running = fiber;
        switch (fiber->state) {
        case FREE:
            break;
        case ENDED:
            freeFiber(server, fiber);
            break;
        case READY:
            if (fiber->wake > server->tick)
                break;
            longjmp(fiber->context, 1);
            break;
        case KILLED:
            fiber->state = ENDED;
            fiber->context[2] = (int)(unsigned long)rfEndFiber;
            break;
        default:
            break;
        }
    }
    server->tick++;
    current = previous;
    _builtin_set_fpscr(fpscr);
}
