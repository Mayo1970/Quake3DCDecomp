/* Audio64 amHeap (0xcf27c): sound memory heap, fixed blocks from the top and purgable blocks from the bottom. */
typedef long Sint32;
typedef short Sint16;
typedef unsigned long Uint32;
typedef Sint32 Bool;
typedef unsigned long size_t;
#define NULL 0
#define TRUE 1
#define FALSE 0
extern void *memset(void *d, int c, size_t n);
extern void amErrorSet(Sint32 code, const char *msg);
extern Sint32 acSystemGetSystemFlag(void);
extern Uint32 acSystemGetFirstFreeSoundMemory(void);
extern Bool acG2WriteLong(Uint32 *address, Uint32 value);

#define AM_HEAP_BLOCKS 100
#define AM_HEAP_FINGERPRINT 0x54544352
#define AM_FIXED_MEMORY 1
#define AM_PURGABLE_MEMORY 2

typedef void (*AM_HEAP_CALLBACK)(void *start);

typedef struct {
    Uint32 start;
    Uint32 *fingerprint;
    Uint32 size;
    Sint32 inUse;
    AM_HEAP_CALLBACK callback;
} AM_HEAP_BLOCK;

typedef struct {
    Sint32 initialized;
    Uint32 freeMemory;
    Uint32 size;
    Uint32 pool;
    Uint32 bottom;
    Uint32 top;
    AM_HEAP_BLOCK purgable[AM_HEAP_BLOCKS];
    AM_HEAP_BLOCK fixed[AM_HEAP_BLOCKS];
} AM_HEAP;

typedef struct {
    char error[0x108];
    AM_HEAP heap;
} AM_GLOBALS;
extern AM_GLOBALS gAmSystem;

Bool _amHeapAllocFromTop(void **buffer, Uint32 size, Uint32 alignment, AM_HEAP_CALLBACK callback);
Bool _amHeapAllocFromBottom(void **buffer, Uint32 size, Uint32 alignment, AM_HEAP_CALLBACK callback);

void amHeapShutdown(void)
{
    memset(&gAmSystem.heap, 0, sizeof(gAmSystem.heap));
}

Bool amHeapGetInfo(Uint32 *freeSoundMemory, Uint32 *size)
{
    Uint32 first;

    if (freeSoundMemory == NULL) {
        amErrorSet(101, "amHeapGetInfo - freeSoundMemory is NULL");
        return FALSE;
    }
    if (size == NULL) {
        amErrorSet(101, "amHeapGetInfo - size is NULL");
        return FALSE;
    }
    if (acSystemGetSystemFlag() != 1) {
        amErrorSet(0x12e, "amHeapGetInfo - the sound driver has not been installed");
        return FALSE;
    }
    first = acSystemGetFirstFreeSoundMemory();
    *freeSoundMemory = first;
    first += 0x5f800000;
    first = 0x200000 - first;
    *size = first;
    return TRUE;
}

Bool amHeapGetFree(Uint32 *freeMemory)
{
    if (!gAmSystem.heap.initialized) {
        amErrorSet(0x1f7, "amHeapGetFree - audio heap not initialized");
        return FALSE;
    }
    if (freeMemory == NULL) {
        amErrorSet(101, "amHeapGetFree - freeMemory is NULL");
        return FALSE;
    }
    *freeMemory = gAmSystem.heap.freeMemory;
    return TRUE;
}

Bool amHeapAlloc(void **buffer, Uint32 size, Uint32 alignment, Sint32 memoryType, AM_HEAP_CALLBACK callback)
{
    if (!gAmSystem.heap.initialized) {
        amErrorSet(0x1f7, "amHeapAlloc - audio heap not initialized");
        return FALSE;
    }
    if (buffer == NULL) {
        amErrorSet(101, "amHeapAlloc - buffer is NULL");
        return FALSE;
    }
    if (size == 0) {
        amErrorSet(103, "amHeapAlloc - size is 0");
        return FALSE;
    }
    if (alignment != 4 && alignment != 32) {
        amErrorSet(102, "amHeapAlloc - alignment must be 4 or 32");
        return FALSE;
    }
    if (memoryType < 1 || memoryType > 2) {
        amErrorSet(0x1f8, "amHeapAlloc - memory type must be AM_FIXED_MEMORY or AM_PURGABLE_MEMORY");
        return FALSE;
    }
    if (memoryType & AM_FIXED_MEMORY) {
        if (!_amHeapAllocFromTop(buffer, size, alignment, callback)) {
            return FALSE;
        }
    } else if (memoryType & AM_PURGABLE_MEMORY) {
        if (!_amHeapAllocFromBottom(buffer, size, alignment, callback)) {
            return FALSE;
        }
    } else {
        amErrorSet(0x321, "amHeapAlloc - memory type must be AM_FIXED_MEMORY or AM_PURGABLE_MEMORY");
        return FALSE;
    }
    return TRUE;
}

Bool amHeapGetMaxPurgable(Uint32 *maxPurgable)
{
    Uint32 i = 0;
    Uint32 total = 0;

    if (maxPurgable == NULL) {
        amErrorSet(101, "amHeapGetMaxPurgable - maxPurgable is NULL");
        return FALSE;
    }
    if (!gAmSystem.heap.initialized) {
        amErrorSet(0x1f7, "amHeapGetMaxPurgable - audio heap not initialized");
        *maxPurgable = 0;
        return FALSE;
    }
    for (i = 0; i < AM_HEAP_BLOCKS; i++) {
        if (gAmSystem.heap.purgable[i].inUse == 1) {
            total += gAmSystem.heap.purgable[i].size;
        } else {
            break;
        }
    }
    *maxPurgable = total + gAmSystem.heap.freeMemory;
    return TRUE;
}

Bool amHeapPurge(Uint32 sizeNeeded)
{
    Sint32 i;
    Uint32 freeMemory = gAmSystem.heap.freeMemory;
    Uint32 maxPurgable = 0;

    if (!gAmSystem.heap.initialized) {
        amErrorSet(0x1f7, "amHeapPurge - Heap is not initialized");
        return FALSE;
    }
    if (sizeNeeded == 0) {
        amErrorSet(103, "amHeapPurge - sizeNeeded is 0");
        return FALSE;
    }
    if (sizeNeeded > freeMemory) {
        if (!amHeapGetMaxPurgable(&maxPurgable)) {
            return FALSE;
        }
        if (sizeNeeded > maxPurgable) {
            amErrorSet(0x1f9, "amHeapPurge - insufficient purgable memory to fill request");
            return FALSE;
        }
    }
    if (freeMemory > sizeNeeded) {
        return TRUE;
    }
    for (i = AM_HEAP_BLOCKS - 1; i >= 0; i--) {
        if (gAmSystem.heap.purgable[i].inUse == 1) {
            gAmSystem.heap.freeMemory += gAmSystem.heap.purgable[i].size;
            freeMemory += gAmSystem.heap.purgable[i].size;
            if (gAmSystem.heap.purgable[i].callback) {
                gAmSystem.heap.purgable[i].callback((void *)gAmSystem.heap.purgable[i].start);
            }
            gAmSystem.heap.purgable[i].start = 0;
            gAmSystem.heap.purgable[i].inUse = 0;
            gAmSystem.heap.purgable[i].fingerprint = 0;
            gAmSystem.heap.purgable[i].size = 0;
        }
        if (freeMemory > sizeNeeded) {
            return TRUE;
        }
    }
    amErrorSet(0x1f9, "amHeapPurge - insufficient purgable memory to fill request");
    return FALSE;
}

Bool amHeapFree(void *buffer)
{
    Uint32 i;

    if (buffer == NULL) {
        amErrorSet(101, "amHeapFree - buffer is NULL");
        return FALSE;
    }
    for (i = 0; i < AM_HEAP_BLOCKS; i++) {
        if (gAmSystem.heap.purgable[i].inUse == 1) {
            if (gAmSystem.heap.purgable[i].start == (Uint32)buffer) {
                if (i < AM_HEAP_BLOCKS - 1) {
                    if (gAmSystem.heap.purgable[i + 1].inUse == 1) {
                        amErrorSet(0x1fa, "amHeapFree - you must free the blocks in reverse order from their allocation");
                        return FALSE;
                    }
                }
                gAmSystem.heap.freeMemory += gAmSystem.heap.purgable[i].size;
                if (gAmSystem.heap.purgable[i].callback) {
                    gAmSystem.heap.purgable[i].callback((void *)gAmSystem.heap.purgable[i].start);
                }
                gAmSystem.heap.purgable[i].start = 0;
                gAmSystem.heap.purgable[i].inUse = 0;
                gAmSystem.heap.purgable[i].fingerprint = 0;
                gAmSystem.heap.purgable[i].size = 0;
                return TRUE;
            }
        }
    }
    for (i = 0; i < AM_HEAP_BLOCKS; i++) {
        if (gAmSystem.heap.fixed[i].inUse == 1) {
            if (gAmSystem.heap.fixed[i].start == (Uint32)buffer) {
                if (i < AM_HEAP_BLOCKS - 1) {
                    if (gAmSystem.heap.fixed[i + 1].inUse == 1) {
                        amErrorSet(0x1fa, "amHeapFree - you must free the blocks in reverse order from their allocation");
                        return FALSE;
                    }
                }
                gAmSystem.heap.freeMemory += gAmSystem.heap.fixed[i].size;
                if (gAmSystem.heap.fixed[i].callback) {
                    gAmSystem.heap.fixed[i].callback((void *)gAmSystem.heap.fixed[i].start);
                }
                gAmSystem.heap.fixed[i].start = 0;
                gAmSystem.heap.fixed[i].inUse = 0;
                gAmSystem.heap.fixed[i].fingerprint = 0;
                gAmSystem.heap.fixed[i].size = 0;
                return TRUE;
            }
        }
    }
    amErrorSet(0x1fb, "amHeapFree - a block with that start address was not found");
    return FALSE;
}

Bool _amHeapAllocFromTop(void **buffer, Uint32 size, Uint32 alignment, AM_HEAP_CALLBACK callback)
{
    char fingerprint[] = "RCTT";
    Uint32 freeMemory = 0;
    Uint32 maxPadding = 2 * (alignment - 1);
    Uint32 address;
    Uint32 adjust;
    Sint16 i;
    AM_HEAP_BLOCK *volatile blk;
    AM_HEAP_BLOCK *q;
    Uint32 *mark;
    Uint32 *target;

    if (gAmSystem.heap.initialized == 0) {
        amErrorSet(0x1f7, "_amHeapAllocFromTop - Heap is not initialized");
        return FALSE;
    }
    amHeapGetFree(&freeMemory);
    if (size + maxPadding + 4 > freeMemory) {
        amErrorSet(0x1fc, "_amHeapAllocFromTop - Warning: Insufficient memory to fill request");
        return FALSE;
    }
    if (alignment != 4 && alignment != 32) {
        amErrorSet(102, "_amHeapAllocFromTop - alignment must be 4 or 32");
        return FALSE;
    }
    if (size == 0) {
        amErrorSet(103, "_amHeapAllocFromTop - size is 0");
        return FALSE;
    }
    if (size & 3) {
        size += 4 - (size & 3);
    }
    size += 4;
    for (i = 0; i < AM_HEAP_BLOCKS; i++) {
        if (!gAmSystem.heap.fixed[i].inUse) {
            if (i == 0) {
                address = *(volatile Uint32 *)&gAmSystem.heap.top;
            } else {
                address = gAmSystem.heap.fixed[i - 1].start;
            }
            address -= size;
            if (address % alignment) {
                adjust = (address - alignment) % alignment;
                size = size + adjust;
                if (i == 0) {
                    address = gAmSystem.heap.top;
                } else {
                    address = gAmSystem.heap.fixed[i - 1].start;
                }
                /* Inferred: this store never runs, but keeps the disc's register choice. */
                if (0) { gAmSystem.heap.fixed[i].size = size; }
                address -= size;
            }
            gAmSystem.heap.fixed[i].inUse = 1;
            gAmSystem.heap.fixed[i].size = size;
            gAmSystem.heap.freeMemory -= size;
            gAmSystem.heap.fixed[i].start = address;
            *buffer = (void *)gAmSystem.heap.fixed[i].start;
            address += size;
            gAmSystem.heap.fixed[i].fingerprint = (Uint32 *)(address - 4);
            if ((Uint32)gAmSystem.heap.purgable[i].fingerprint & 3) {
                amErrorSet(0x321, "_amHeapAllocFromBottom - Internal Error: fingerprint address not dword aligned");
                return FALSE;
            }
            q = &gAmSystem.heap.fixed[i];
            mark = (Uint32 *)&fingerprint[0];
            blk = &gAmSystem.heap.fixed[i];
            target = gAmSystem.heap.fixed[i].fingerprint;
            /* The unused read of start keeps the disc's argument order. */
            acG2WriteLong(target, (gAmSystem.heap.fixed[i].start, *mark));
            gAmSystem.heap.fixed[i].callback = callback;
            return TRUE;
        }
    }
    amErrorSet(0x1fd, "_amHeapAllocFromBottom - out of memory control blocks");
    return FALSE;
}

Bool _amHeapAllocFromBottom(void **buffer, Uint32 size, Uint32 alignment, AM_HEAP_CALLBACK callback)
{
    char fingerprint[] = "RCTT";
    Uint32 freeMemory = 0;
    Uint32 maxPadding = 2 * (alignment - 1);
    Sint16 i;
    Uint32 adjust;
    Uint32 address;
    AM_HEAP_BLOCK *q;
    AM_HEAP_BLOCK *volatile blk;
    Uint32 *mark;
    Uint32 *target;

    if (!gAmSystem.heap.initialized) {
        amErrorSet(0x1f7, "_amHeapAllocFromBottom - Heap is not initialized");
        return FALSE;
    }
    amHeapGetFree(&freeMemory);
    if (size + maxPadding + 4 > freeMemory) {
        amErrorSet(0x1fc, "_amHeapAllocFromBottom - Warning: Insufficient memory to fill request");
        return FALSE;
    }
    if (alignment != 4 && alignment != 32) {
        amErrorSet(102, "_amHeapAllocFromBottom - alignment must be 4 or 32");
        return FALSE;
    }
    if (size == 0) {
        amErrorSet(103, "_amHeapAllocFromBottom - size is 0");
        return FALSE;
    }
    if (size & 3) {
        size += 4 - (size & 3);
    }
    size += 4;
    for (i = 0; i < AM_HEAP_BLOCKS; i++) {
        if (gAmSystem.heap.purgable[i].inUse == 0) {
            if (i == 0) {
                address = gAmSystem.heap.bottom;
            } else {
                address = gAmSystem.heap.purgable[i - 1].start + gAmSystem.heap.purgable[i - 1].size;
            }
            if (address % alignment) {
                adjust = address % alignment;
                adjust = alignment - adjust;
                size = size + adjust;
                if (i == 0) {
                    address = gAmSystem.heap.bottom;
                } else {
                    address = gAmSystem.heap.purgable[i - 1].start + gAmSystem.heap.purgable[i - 1].size;
                }
                address += adjust;
            }
            gAmSystem.heap.purgable[i].inUse = 1;
            gAmSystem.heap.purgable[i].size = size;
            gAmSystem.heap.freeMemory -= size;
            gAmSystem.heap.purgable[i].start = address;
            *buffer = (void *)gAmSystem.heap.purgable[i].start;
            address = address + size;
            gAmSystem.heap.purgable[i].fingerprint = (Uint32 *)(address - 4);
            if (((Uint32)gAmSystem.heap.purgable[i].fingerprint & 3) != 0) {
                return FALSE;
            }
            q = &gAmSystem.heap.purgable[i];
            mark = (Uint32 *)&fingerprint[0];
            blk = &gAmSystem.heap.purgable[i];
            target = gAmSystem.heap.purgable[i].fingerprint;
            /* The unused read of start keeps the disc's argument order. */
            acG2WriteLong(target, (gAmSystem.heap.purgable[i].start, *mark));
            gAmSystem.heap.purgable[i].callback = callback;
            return TRUE;
        }
    }
    amErrorSet(0x1fd, "_amHeapAllocFromBottom - out of memory control blocks");
    return FALSE;
}

Bool amHeapInit(void *memoryPool, Uint32 size)
{
    volatile Uint32 alignment = 4;
    Uint32 adjust = 0;
    Uint32 rem;

    if (memoryPool == NULL) {
        amErrorSet(101, "amHeapInit - memoryPool is NULL");
        return FALSE;
    }
    if (size == 0) {
        amErrorSet(103, "amHeapInit - size is 0");
        return FALSE;
    }
    rem = size & 3;
    if (rem) {
        size -= rem;
    }
    if (gAmSystem.heap.initialized == 1) {
        amErrorSet(0x1fe, "amHeapInit - heap is already initialized");
        return FALSE;
    }
    memset(&gAmSystem.heap, 0, sizeof(gAmSystem.heap));
    rem = (Uint32)memoryPool & 3;
    if (rem) {
        adjust = alignment - rem;
    }
    gAmSystem.heap.pool = (Uint32)memoryPool;
    gAmSystem.heap.bottom = (Uint32)memoryPool + adjust;
    gAmSystem.heap.top = (Uint32)memoryPool + size;
    gAmSystem.heap.size = size - adjust;
    gAmSystem.heap.freeMemory = size - adjust;
    gAmSystem.heap.initialized = 1;
    return TRUE;
}

Bool amHeapClear(Sint32 memoryType)
{
    Uint32 i;

    if (!gAmSystem.heap.initialized) {
        amErrorSet(0x1f7, "amHeapClear - the heap has not been initialized");
        return FALSE;
    }
    if (memoryType < 1 || memoryType > 3) {
        amErrorSet(102, "amHeapClear - memoryType must be AM_FIXED_MEMORY or AM_PURGABLE_MEMORY");
        return FALSE;
    }
    if (memoryType & AM_PURGABLE_MEMORY) {
        for (i = 0; i < AM_HEAP_BLOCKS; i++) {
            if (gAmSystem.heap.purgable[i].inUse == 1) {
                gAmSystem.heap.freeMemory += gAmSystem.heap.purgable[i].size;
                if (gAmSystem.heap.purgable[i].callback) {
                    gAmSystem.heap.purgable[i].callback((void *)gAmSystem.heap.purgable[i].start);
                }
                gAmSystem.heap.purgable[i].start = 0;
                gAmSystem.heap.purgable[i].inUse = 0;
                gAmSystem.heap.purgable[i].fingerprint = 0;
                gAmSystem.heap.purgable[i].size = 0;
            }
        }
    }
    if (memoryType & AM_FIXED_MEMORY) {
        for (i = 0; i < AM_HEAP_BLOCKS; i++) {
            if (gAmSystem.heap.fixed[i].inUse == 1) {
                gAmSystem.heap.freeMemory += gAmSystem.heap.fixed[i].size;
                if (gAmSystem.heap.fixed[i].callback) {
                    gAmSystem.heap.fixed[i].callback((void *)gAmSystem.heap.fixed[i].start);
                }
                gAmSystem.heap.fixed[i].start = 0;
                gAmSystem.heap.fixed[i].inUse = 0;
                gAmSystem.heap.fixed[i].fingerprint = 0;
                gAmSystem.heap.fixed[i].size = 0;
            }
        }
    }
    return TRUE;
}

Bool amHeapCheck(void)
{
    Uint32 fingerprint = AM_HEAP_FINGERPRINT;
    Sint16 i;
    Uint32 v;
    if (!gAmSystem.heap.initialized) {
        amErrorSet(0x1f7, "amHeapCheck - the heap has not been initialized");
        return FALSE;
    }
    for (i = 0; i < AM_HEAP_BLOCKS; i++) {
        if (gAmSystem.heap.purgable[i].inUse == 1) {
            v = *gAmSystem.heap.purgable[i].fingerprint;
            if (v != fingerprint) {
                amErrorSet(0x1ff, "amHeapCheck - the bottom heap zone (PURGABLE) is corrupt");
                return FALSE;
            }
        }
    }
    for (i = 0; i < AM_HEAP_BLOCKS; i++) {
        if (gAmSystem.heap.fixed[i].inUse == 1) {
            v = *gAmSystem.heap.fixed[i].fingerprint;
            if (v != fingerprint) {
                amErrorSet(0x1ff, "amHeapCheck - the top heap zone (FIXED) is corrupt");
                return FALSE;
            }
        }
    }
    return TRUE;
}

