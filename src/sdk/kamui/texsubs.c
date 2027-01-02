/* Kamui2 (0xcb954): video memory block allocators and their block list helpers (size strategy). */
typedef unsigned long KMDWORD;

typedef struct KmyBlock {
    unsigned short flags;
    struct KmyBlock *prev;
    struct KmyBlock *next;
    KMDWORD offset;
    KMDWORD bytes;
    KMDWORD *owner;
} KmyBlock;

typedef struct {
    KmyBlock *used_first;
    KmyBlock *used_last;
    KmyBlock *free_first;
    KmyBlock *free_last;
} KmyBank;

typedef struct {
    KMDWORD pad0[2];
    KMDWORD nblocks;
    KMDWORD npages;
    KMDWORD pad10[4];
    KmyBlock *blocks;
    KmyBank bank[2];
} KmyHeap;

typedef struct {
    KmyBlock *prev;
    KmyBlock *next;
} KmyLink;

extern KmyHeap kmytex_TW;

KmyBlock *kmytex_FBAllocEntry(void);
void kmytex_FBFreeEntry(KmyBlock *b);
void kmytex_FBEnQueueTop(KmyBlock **first, KmyBlock **last, KmyBlock *b);
void kmytex_FBEnQueueEntry(KmyBlock **last, KmyBlock *b, KmyBlock *prev);
void kmytex_FBDeQueueEntry(KmyBlock **first, KmyBlock **last, KmyBlock *b);

#define ALIGN32(x) (!((x) & 31) ? (x) : (((x) + 32) & ~31))
#define FREE_LIST(w) &kmytex_TW.bank[w].free_first, &kmytex_TW.bank[w].free_last
#define USED_LIST(w) &kmytex_TW.bank[w].used_first, &kmytex_TW.bank[w].used_last
#define BIND(b, f0, f1) \
    { \
        *address = (b)->offset; \
        (b)->owner = address; \
        (b)->flags = 1; \
        if (which == 0) \
            (b)->flags |= (f0); \
        else \
            (b)->flags |= (f1); \
        (b)->flags |= flags; \
    }

int kmytex_ABSalloc(int flags, KMDWORD bytes, KMDWORD *address, short which)
{
    KMDWORD offset;
    KMDWORD end;
    KMDWORD old_size;
    KMDWORD prefix;
    KMDWORD remaining;
    KmyBlock *block;
    KmyBlock *allocated;
    KmyBlock *found;
    KmyBlock *tail;

    offset = ALIGN32(*address);
    bytes = ALIGN32(bytes);
    end = offset + bytes;
    found = 0;
    block = kmytex_TW.bank[which].free_first;
    if (block) {
        do {
            if (block->offset <= offset && block->offset + block->bytes > offset &&
                block->offset <= end && block->offset + block->bytes >= end) {
                found = block;
                block = 0;
            } else {
                block = block->next;
            }
        } while (block);
    }
    if (!found)
        return 3;
    if (found->bytes == bytes) {
        kmytex_FBDeQueueEntry(FREE_LIST(which), found);
        kmytex_FBEnQueueTop(USED_LIST(which), found);
        BIND(found, 64, 128);
    } else if (found->offset == offset) {
        allocated = kmytex_FBAllocEntry();
        if (!allocated)
            return 3;
        allocated->offset = found->offset;
        allocated->bytes = bytes;
        remaining = found->bytes - bytes;
        found->bytes = remaining;
        found->offset += bytes;
        kmytex_FBEnQueueTop(USED_LIST(which), allocated);
        BIND(allocated, 64, 128);
    } else if (found->offset + found->bytes == end) {
        allocated = kmytex_FBAllocEntry();
        if (!allocated)
            return 3;
        remaining = found->bytes - bytes;
        found->bytes = remaining;
        allocated->offset = offset;
        allocated->bytes = bytes;
        kmytex_FBEnQueueTop(USED_LIST(which), allocated);
        BIND(allocated, 64, 128);
    } else {
        allocated = kmytex_FBAllocEntry();
        if (!allocated)
            return 3;
        tail = kmytex_FBAllocEntry();
        if (!tail) {
            kmytex_FBFreeEntry(allocated);
            return 3;
        }
        old_size = found->bytes;
        prefix = offset - found->offset;
        found->bytes = prefix;
        allocated->offset = offset;
        allocated->bytes = bytes;
        kmytex_FBEnQueueTop(USED_LIST(which), allocated);
        tail->offset = end;
        tail->bytes = old_size - bytes - prefix;
        kmytex_FBEnQueueEntry(&kmytex_TW.bank[which].free_last, tail, kmytex_TW.bank[which].free_last);
        BIND(allocated, 64, 128);
    }
    return 0;
}

int kmytex_TXalloc(int flags, KMDWORD bytes, KMDWORD *address, short which)
{
    KmyBlock *block;
    KmyBlock *found;
    KmyBlock *allocated;
    KMDWORD remaining;

    bytes = ALIGN32(bytes);
    found = 0;
    block = kmytex_TW.bank[which].free_first;
    if (block) {
        do {
            if (block->bytes >= bytes) {
                found = block;
                block = 0;
            } else {
                block = block->next;
            }
        } while (block);
    }
    if (!found)
        return 3;
    if (found->bytes == bytes) {
        kmytex_FBDeQueueEntry(FREE_LIST(which), found);
        kmytex_FBEnQueueTop(USED_LIST(which), found);
        BIND(found, 16, 32);
    } else {
        allocated = kmytex_FBAllocEntry();
        if (!allocated)
            return 3;
        allocated->offset = found->offset;
        allocated->bytes = bytes;
        remaining = found->bytes - bytes;
        found->bytes = remaining;
        found->offset += bytes;
        kmytex_FBEnQueueTop(USED_LIST(which), allocated);
        *address = allocated->offset;
        allocated->owner = address;
        if (which == 0)
            allocated->flags |= 16;
        else
            allocated->flags |= 32;
        allocated->flags |= flags;
    }
    return 0;
}

int kmytex_TXalloc2(int flags, KMDWORD bytes, KMDWORD *address, short which)
{
    KMDWORD aligned;
    KMDWORD end;
    int placement;
    int status;
    KmyBlock *block;
    KmyBlock *found;
    KmyBlock *fallback;
    KmyBlock *allocated;
    KMDWORD remaining;

    placement = 0;
    bytes = ALIGN32(bytes);
    fallback = 0;
    found = 0;
    block = kmytex_TW.bank[which].free_first;
    if (block) {
        do {
            if (block->bytes >= bytes) {
                if (!fallback)
                    fallback = block;
                if (block->offset & 0x7ff) {
                    aligned = (block->offset + 0x800) & ~0x7ff;
                    end = block->offset + block->bytes;
                    if (aligned >= end) {
                        placement = 1;
                        found = block;
                        block = 0;
                    } else if (aligned - block->offset >= bytes) {
                        placement = 1;
                        found = block;
                        block = 0;
                    } else if (end - aligned >= bytes) {
                        placement = 2;
                        found = block;
                        block = 0;
                    } else {
                        block = block->next;
                    }
                } else {
                    aligned = block->offset;
                    placement = 1;
                    found = block;
                    block = 0;
                }
            } else {
                block = block->next;
            }
        } while (block);
    }
    if (!placement && fallback) {
        placement = 1;
        found = fallback;
    }
    if (!found) {
        return 3;
    } else if (placement == 2) {
        *address = aligned;
        status = kmytex_ABSalloc(0, bytes, address, which);
        return status;
    } else if (found->bytes == bytes) {
        kmytex_FBDeQueueEntry(FREE_LIST(which), found);
        kmytex_FBEnQueueTop(USED_LIST(which), found);
        BIND(found, 16, 32);
    } else {
        allocated = kmytex_FBAllocEntry();
        if (!allocated)
            return 3;
        allocated->offset = found->offset;
        allocated->bytes = bytes;
        remaining = found->bytes - bytes;
        found->bytes = remaining;
        found->offset += bytes;
        kmytex_FBEnQueueTop(USED_LIST(which), allocated);
        *address = allocated->offset;
        allocated->owner = address;
        if (which == 0)
            allocated->flags |= 16;
        else
            allocated->flags |= 32;
        allocated->flags |= flags;
    }
    return 0;
}

KmyBlock *kmytex_FBAllocEntry(void)
{
    KMDWORD i;

    for (i = 0; i < kmytex_TW.nblocks; i++) {
        if (!(kmytex_TW.blocks[i].flags & 1)) {
            kmytex_TW.blocks[i].flags = 1;
            return &kmytex_TW.blocks[i];
        }
    }
    return 0;
}

void kmytex_FBFreeEntry(KmyBlock *b)
{
    KMDWORD i;

    for (i = 0; i < kmytex_TW.nblocks; i++) {
        if (&kmytex_TW.blocks[i] == b) {
            kmytex_TW.blocks[i].flags &= 0xfffe;
        }
    }
}

void kmytex_FBEnQueueTop(KmyBlock **first, KmyBlock **last, KmyBlock *b)
{
    KmyBlock *head;

    if (!*first) {
        b->prev = 0;
        b->next = 0;
        *first = b;
        *last = b;
    } else {
        head = *first;
        b->prev = head->prev;
        b->next = *first;
        head->prev = b;
        *first = b;
    }
}

void kmytex_FBEnQueueEntry(KmyBlock **last, KmyBlock *b, KmyBlock *prev)
{
    KmyBlock *next;

    if (!prev->next) {
        *last = b;
        b->prev = prev;
        b->next = 0;
    } else {
        next = prev->next;
        next->prev = b;
        b->prev = prev;
        b->next = prev->next;
    }
    prev->next = b;
}

void kmytex_FBDeQueueEntry(KmyBlock **first, KmyBlock **last, KmyBlock *b)
{
    /* the disc code keeps both links on the stack and reloads them */
    volatile KmyLink old;
    KmyBlock *prev;

    old.prev = prev = b->prev;
    old.next = b->next;
    if (!prev) {
        *first = b->next;
    } else {
        old.prev->next = b->next;
    }
    if (!b->next) {
        *last = b->prev;
    } else {
        old.next->prev = b->prev;
    }
}
