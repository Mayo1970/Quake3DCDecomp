/* Shinobi syFbr: fibers, threads that change only when a program asks for it. */
#define NULL ((void *)0)
#define NO_FIBER ((Fiber *)-1)
#define STACK_UNSAVED ((void *)-1)
#define LEAST_FIBERS 2
#define MODE_OWN_STACK 0x80000000
#define ALL_INTERRUPTS 15

typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    void *stack;
    void *data;
} Fiber;

typedef void (*FiberFunc)(void *data);

extern Uint32 sygIntMode;
extern void *sygIntStack;

void *memset(void *dst, int value, unsigned long size);
void *syFbrCreateFiberMain(void *stack, Uint32 size, FiberFunc func, void *data);

Fiber *syFbrGetTblPtr(int index);
Sint32 syFbrGetMaxFiber(void);
void *syFbrGetData(Fiber *fiber);
void syFbrSetSp(Fiber *fiber, void *stack);
void syFbrSetData(Fiber *fiber, void *data);
void *syFbrGet_fib_sp(int index);
Sint32 syFbrSetIntStack(void *stack);
Sint32 syfbr_find_free(void);
void syfbr_lock(Sint32 *mask);
void syfbr_unlock(const Sint32 *mask);

const char *const sygFbrBuild = "\nsyFbr Ver 1.13 Build:Sep 29 2000 10:23:07\n";

static Sint32 fiber_count = 0;
Fiber *sygFbrCurrent = NO_FIBER;
void *sygFbrISRstack = NULL;
static Fiber *fibers;

Sint32 syFbrInit(void *work, Sint32 count)
{
    if (!work || count < LEAST_FIBERS)
        return -1;
    fibers = work;
    fiber_count = count;
    memset(syFbrGetTblPtr(0), 0, syFbrGetMaxFiber() * sizeof(Fiber));
    sygFbrCurrent = NO_FIBER;
    return 0;
}

/* The interrupt handlers get their own stack, because a fiber's stack can be small. */
Sint32 syFbrPreInit(Sint32 *stack, int words)
{
    void *top;

    if (!stack)
        return -1;
    sygIntMode = MODE_OWN_STACK;
    sygIntStack = top = stack + words;
    syFbrSetIntStack(top);
    return 0;
}

Sint32 syFbrFishin(void)
{
    return 0;
}

Fiber *syFbrCreateFiber(void *stack, Uint32 size, FiberFunc func, void *data)
{
    Fiber *fiber = NULL;
    volatile Sint32 top = size;
    Sint32 mask;
    void *volatile object = data;
    Sint32 index;

    if (!top || !stack || !func)
        return NULL;
    top = (Sint32)syFbrCreateFiberMain(stack, top, func, object);
    /* This never runs. It puts mask between top and object on the stack, as in the disc's code. */
    if (0)
        mask = 0;
    syfbr_lock(&mask);
    index = syfbr_find_free();
    if (index >= 0) {
        fiber = syFbrGetTblPtr(index);
        syFbrSetSp(fiber, (void *)top);
        syFbrSetData(fiber, object);
    }
    syfbr_unlock(&mask);
    return fiber;
}

Fiber *syFbrConvertThreadToFiber(void *data)
{
    Fiber *fiber = NULL;
    Sint32 mask;
    Sint32 index;

    if (sygFbrCurrent != NO_FIBER)
        return NULL;
    syfbr_lock(&mask);
    index = syfbr_find_free();
    if (index >= 0) {
        fiber = syFbrGetTblPtr(index);
        syFbrSetSp(fiber, STACK_UNSAVED);
        syFbrSetData(fiber, data);
        sygFbrCurrent = fiber;
    }
    syfbr_unlock(&mask);
    return fiber;
}

Sint32 syfbr_find_free(void)
{
    Sint32 count = syFbrGetMaxFiber();
    Sint32 index;

    for (index = 0; index < count; index++) {
        if (!syFbrGet_fib_sp(index))
            return index;
    }
    return -1;
}

Sint32 syFbrDeleteFiber(Fiber *fiber)
{
    Sint32 mask;

    if (fiber && fiber != sygFbrCurrent) {
        syfbr_lock(&mask);
        syFbrSetSp(fiber, NULL);
        syFbrSetData(fiber, NULL);
        syfbr_unlock(&mask);
        return 0;
    }
    return -1;
}

Fiber *syFbrGetCurrentFiber(void)
{
    return sygFbrCurrent;
}

void *syFbrGetFiberData(void)
{
    return syFbrGetData(sygFbrCurrent);
}

Sint32 syFbrSetIntStack(void *stack)
{
    if (!stack)
        return -1;
    sygFbrISRstack = stack;
    return 0;
}

Fiber *syFbrGetTblPtr(int index)
{
    return &fibers[index];
}

Sint32 syFbrGetMaxFiber(void)
{
    return fiber_count;
}

void *syFbrGetSp(Fiber *fiber)
{
    return fiber->stack;
}

void *syFbrGetData(Fiber *fiber)
{
    return fiber->data;
}

void syFbrSetSp(Fiber *fiber, void *stack)
{
    fiber->stack = stack;
}

void syFbrSetData(Fiber *fiber, void *data)
{
    fiber->data = data;
}

void *syFbrGet_fib_sp(int index)
{
    return syFbrGetTblPtr(index)->stack;
}

void syfbr_lock(Sint32 *mask)
{
    *mask = _builtin_get_imask();
    _builtin_set_imask(ALL_INTERRUPTS);
}

void syfbr_unlock(const Sint32 *mask)
{
    _builtin_set_imask(*mask);
}

void syFbrDumpTable(void)
{
}
