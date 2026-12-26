/* Kamui2 (0xb8860): frees the texture memory block at an offset, merging it with adjacent free blocks.
   The dead if (0) blocks are inferred; the match needs them. */
typedef struct KmBlock KmBlock;
struct KmBlock {
    unsigned short flags;
    KmBlock *prev;
    KmBlock *next;
    long offset;
    long bytes;
    void *owner;
};
typedef struct {
    KmBlock *used_first;
    KmBlock *used_last;
    KmBlock *free_first;
    KmBlock *free_last;
} KmBank;
typedef struct {
    long one_bank;
    long total;
    unsigned long block_count;
    unsigned long page_count;
    long base0;
    long span0;
    long base1;
    long span1;
    KmBlock *blocks;
    KmBank bank[2];
} KmyHeap;
extern KmyHeap kmytex_TW;
void fn_8c0dbeba(KmBlock **first, KmBlock **last, KmBlock *b);
void fn_8c0dbe4c(KmBlock *b);
void fn_8c0dbe7a(KmBlock **first, KmBlock **last, KmBlock *b);
KmBlock *fn_8c0c8884(long offset, short *which);
int fn_8c0c88bc(short which, KmBlock *block);
int fn_8c0c8860(long offset)
{
    short which;
    KmBlock *block;
    volatile long o;
    o = offset;
    block = fn_8c0c8884(offset, &which);
    if (block == 0) {
        return 7;
    }
    return fn_8c0c88bc(which, block);
}

KmBlock *fn_8c0c8884(long offset, short *which)
{
    KmBlock *block;
    KmBlock *found;
    if ((unsigned long)offset < (unsigned long)kmytex_TW.base1) {
        *which = 0;
    } else {
        *which = 1;
    }
    found = 0;
    block = kmytex_TW.bank[*which].used_first;
    if (block) {
        do {
            if (block->offset == offset) {
                found = block;
                block = 0;
            } else {
                block = block->next;
            }
        } while (block);
    }
    return found;
}

int fn_8c0c88bc(short w, KmBlock *b)
{
    short which;
    KmBlock *block;
    KmBlock *cursor;
    KmBlock *adjacent;
    block = b;
    which = w;
    if (0) {
        fn_8c0dbeba(&kmytex_TW.bank[which].free_first, &kmytex_TW.bank[which].free_last, adjacent);
    }
    if (0) {
        adjacent = 0;
    }
    if (0) {
        adjacent->bytes += b->bytes;
    }
    fn_8c0dbeba(&kmytex_TW.bank[which].used_first, &kmytex_TW.bank[which].used_last, b);
    adjacent = 0;
    cursor = kmytex_TW.bank[which].free_first;
    if (cursor) {
        do {
            if (cursor->offset == block->offset + block->bytes ||
            block->offset == cursor->offset + cursor->bytes) {
                adjacent = cursor;
                cursor = 0;
            } else {
                cursor = cursor->next;
            }
        } while (cursor);
    }
    if (adjacent) {
        if (0) {
            which = 0;
        }
        do {
            if (adjacent->offset == block->offset + block->bytes) {
                adjacent->offset = block->offset;
            }
            adjacent->bytes += block->bytes;
            fn_8c0dbe4c(block);
            fn_8c0dbeba(&kmytex_TW.bank[which].free_first, &kmytex_TW.bank[which].free_last, adjacent);
            block = adjacent;
            adjacent = 0;
            cursor = kmytex_TW.bank[which].free_first;
            if (cursor) {
                do {
                    if (cursor->offset == block->offset + block->bytes ||
                    block->offset == cursor->offset + cursor->bytes) {
                        adjacent = cursor;
                        cursor = 0;
                    } else {
                        cursor = cursor->next;
                    }
                } while (cursor);
            }
        } while (adjacent);
    }
    fn_8c0dbe7a(&kmytex_TW.bank[which].free_first, &kmytex_TW.bank[which].free_last, block);
    return 0;
}
