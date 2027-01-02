/* Kamui2 texture memory: block sort, block copy, compaction. */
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
    KMDWORD *surface;
} KmySlot;

typedef struct KmyPage {
    unsigned short flags;
    struct KmyPage *next;
    KMDWORD offset;
    KmySlot *slot[16];
} KmyPage;

typedef struct {
    KMDWORD pad0[2];
    KMDWORD nblocks;
    KMDWORD npages;
    KMDWORD pad10[4];
    KmyBlock *blocks;
    KmyBank bank[2];
    KmyPage *pages;
} KmyHeap;

extern KmyHeap kmytex_TW;

KmyBlock *kmytex_FBAllocEntry(void);
void kmytex_FBFreeEntry(KmyBlock *b);
void kmytex_FBEnQueueTop(KmyBlock **first, KmyBlock **last, KmyBlock *b);
void kmytex_FBEnQueueEntry(KmyBlock **last, KmyBlock *b, KmyBlock *prev);
void kmytex_FBDeQueueEntry(KmyBlock **first, KmyBlock **last, KmyBlock *b);
int kmyCopyFromTexture(void *dst, KMDWORD src, KMDWORD n);
int kmyCopyToTexture(KMDWORD dst, void *src, KMDWORD n, int mode);
void kmyPurgeCache(void *p);

void kmyMoveTextureData(KMDWORD dst, KMDWORD src, KMDWORD bytes);
void kmySortBlockList(KmyBlock **first, KmyBlock **last);
KmyPage *kmyFindPageByOffset(KMDWORD offset);
int kmyCompactBank(KmyBlock **free_first, KmyBlock **free_last, KmyBlock **used_first,
                KmyBlock **used_last);

#define FREE_LIST(w) &kmytex_TW.bank[w].free_first, &kmytex_TW.bank[w].free_last
#define USED_LIST(w) &kmytex_TW.bank[w].used_first, &kmytex_TW.bank[w].used_last

int kmyGarbageCollection(void)
{
    int status;

    kmySortBlockList(USED_LIST(0));
    kmySortBlockList(USED_LIST(1));
    kmySortBlockList(FREE_LIST(0));
    kmySortBlockList(FREE_LIST(1));
    status = kmyCompactBank(FREE_LIST(0), USED_LIST(0));
    if (!status)
        status = kmyCompactBank(FREE_LIST(1), USED_LIST(1));
    return status;
}

#define PURGE() \
    { \
        for (i = 64; i; i--) { \
            kmyPurgeCache(line); \
            line += 8; \
            continue; \
        } \
    }

void kmyMoveTextureData(KMDWORD dst, KMDWORD src, KMDWORD bytes)
{
    KMDWORD buffer[0x200];
    KMDWORD *line;
    KMDWORD *volatile data;
    int i;
    KMDWORD chunk = 0x800;

    if (bytes > chunk) {
        data = buffer;
        do {
            kmyCopyFromTexture(data, src, chunk);
            line = data;
            PURGE();
            kmyCopyToTexture(dst, data, chunk, 0);
            bytes = bytes - chunk;
            src += chunk;
            dst = dst + chunk;
        } while (bytes > chunk);
    }
    kmyCopyFromTexture(data = buffer, src, bytes);
    line = data;
    PURGE();
    kmyCopyToTexture(dst, data, bytes, 0);
}

void kmySortBlockList(KmyBlock **first, KmyBlock **last)
{
    KmyBlock *cursor;
    KmyBlock *highest;
    KmyBlock *end;
    int count = 0;
    int i;
    int j;
    int remaining;

    if (*first) {
        cursor = *first;
        highest = cursor;
        do {
            if (cursor->offset > highest->offset)
                highest = cursor;
            cursor = cursor->next;
            count++;
        } while (cursor);
        if (count > 1) {
            if (*last != highest) {
                kmytex_FBDeQueueEntry(first, last, highest);
                kmytex_FBEnQueueEntry(last, highest, *last);
            }
            count -= 2;
            remaining = count;
            for (i = 0; i < count; i++) {
                highest = end = *first;
                for (j = 0; j < remaining; j++) {
                    end = end->next;
                    if (end->offset > highest->offset)
                        highest = end;
                }
                if (end != highest) {
                    kmytex_FBDeQueueEntry(first, last, highest);
                    kmytex_FBEnQueueEntry(last, highest, end);
                }
                remaining--;
            }
        }
    }
}

KmyPage *kmyFindPageByOffset(KMDWORD offset)
{
    KmyPage *page;
    KmyPage *found;

    found = 0;
    page = kmytex_TW.pages;
    do {
        if (page->offset == offset) {
            found = page;
            page = 0;
        }
        if (!found)
            page = page->next;
    } while (page);
    return found;
}

int kmyCompactBank(KmyBlock **free_first, KmyBlock **free_last, KmyBlock **used_first,
                KmyBlock **used_last)
{
    KmyBlock *free_block;
    KmyBlock *used;
    KmyBlock *prefix;
    KmyBlock *next;
    KmyBlock *prev;
    KmyPage *page;
    int kind;
    int i;
    int old;
    KMDWORD distance;

    (void)used_last;
    free_block = *free_first;
    used = *used_first;
    if (!free_block)
        return 0;
    if (!used)
        return 0;
    do {
        kind = 0;
        if (!(used->flags & 2)) {
            if (used->flags & 4)
                kind = 2;
            else
                kind = 1;
        }
        if (kind) {
            if (free_block->offset + free_block->bytes == used->offset) {
                if (free_block->offset & 31) {
                    prefix = kmytex_FBAllocEntry();
                    if (!prefix)
                        return 3;
                    prefix->offset = free_block->offset;
                    free_block->offset = (free_block->offset + 31) & -32;
                    prefix->bytes = free_block->offset - prefix->offset;
                    free_block->bytes -= prefix->bytes;
                    prev = free_block->prev;
                    if (!prev)
                        kmytex_FBEnQueueTop(free_first, free_last, prefix);
                    else
                        kmytex_FBEnQueueEntry(free_last, prefix, prev);
                }
                kmyMoveTextureData(free_block->offset, used->offset, used->bytes);
                old = used->offset;
                distance = old - free_block->offset;
                used->offset = free_block->offset;
                free_block->offset += used->bytes;
                if (kind == 1) {
                    *used->owner = used->offset;
                } else {
                    page = kmyFindPageByOffset(old);
                    page->offset = used->offset;
                    for (i = 0; i < 16; i++) {
                        if (page->slot[i])
                            page->slot[i]->surface -= distance / 4;
                    }
                }
                next = free_block->next;
                if (next && free_block->offset + free_block->bytes == next->offset) {
                    free_block->bytes += next->bytes;
                    kmytex_FBDeQueueEntry(free_first, free_last, next);
                    kmytex_FBFreeEntry(next);
                }
            }
            while (used && free_block->offset > used->offset)
                used = used->next;
            if (!used)
                return 0;
        } else {
            while (free_block && free_block->offset < used->offset)
                free_block = free_block->next;
            if (!free_block)
                return 0;
            while (used && free_block->offset > used->offset)
                used = used->next;
            if (!used)
                return 0;
        }
    } while (free_block);
    return 0;
}
