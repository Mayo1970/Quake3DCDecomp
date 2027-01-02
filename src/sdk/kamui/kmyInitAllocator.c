/* Kamui2 (0xb918c): sets up the texture memory heap, its banks and its free lists (size strategy). */
typedef unsigned long KMDWORD;
typedef struct KmBlock KmBlock;

struct KmBlock {
    unsigned short flags;
    KmBlock *prev;
    KmBlock *next;
    KMDWORD offset;
    KMDWORD bytes;
    void *owner;
};

typedef struct {
    unsigned short flags;
    void *next;
    KMDWORD offset;
    void *slot[16];
} KmPage;

typedef struct {
    KmBlock *used_first;
    KmBlock *used_last;
    KmBlock *free_first;
    KmBlock *free_last;
} KmBank;

typedef struct {
    KMDWORD one_bank;
    KMDWORD total;
    KMDWORD block_count;
    KMDWORD page_count;
    KMDWORD base0;
    KMDWORD span0;
    KMDWORD base1;
    KMDWORD span1;
    KmBlock *blocks;
    KmBank bank[2];
    void *pages;
    KmPage *page_pool;
    KMDWORD reserved;
    KMDWORD top;
    KMDWORD *top_out;
} KmFbState;

/* In the SDK this is texture.obj, which has no code; it is here because this unit sets it up. */
KmFbState kmytex_TW = {
    1, 0x800000, 0, 0, 0, 0x400000, 0x400000, 0x400000, 0,
    {{0, 0, 0, 0}, {0, 0, 0, 0}},
    0, 0, 0, 0, 0
};

int kmiWriteRegister(KMDWORD off, KMDWORD val);
KmBlock *kmytex_FBAllocEntry(void);
short kmyResetTextureLists(void);

#define SEED_BANK(i, base, size) \
    { \
        b = kmytex_FBAllocEntry(); \
        if (b == 0) { \
            return 3; \
        } \
        b->offset = (base); \
        b->bytes = (size); \
        b->next = kmytex_TW.bank[i].free_first; \
        kmytex_TW.bank[i].free_first = b; \
        b->prev = kmytex_TW.bank[i].free_last; \
        kmytex_TW.bank[i].free_last = b; \
    }
#define SET_LAYOUT(end, second, second_size) \
    { \
        kmytex_TW.top = (end) - kmytex_TW.reserved; \
        kmytex_TW.base0 = 0; \
        kmytex_TW.span0 = kmytex_TW.top; \
        kmytex_TW.base1 = (second); \
        kmytex_TW.span1 = (second_size); \
    }

int kmyInitAllocator(KMDWORD total, KMDWORD block_count, KmBlock *blocks, KMDWORD page_count, KmPage *page_pool)
{
    KmBlock *b;
    KMDWORD n;
    register KMDWORD m;

    kmytex_TW.block_count = block_count;
    /* The dead blocks here and below make SHC's register choice match the disc's. */
    if (0.0f) {
        n = total;
    }
    kmytex_TW.blocks = blocks;
    kmytex_TW.page_count = page_count;
    kmytex_TW.page_pool = page_pool;
    kmytex_TW.reserved = !(kmytex_TW.reserved & 31) ? kmytex_TW.reserved : ((kmytex_TW.reserved + 32) & ~31);
    m = total;
    if (0.0f) {
        m = 0;
    }
    kmytex_TW.total = m;
    if (kmytex_TW.one_bank == 1) {
        if (kmytex_TW.total == 0x1000000) {
            SET_LAYOUT(0x1000000, 0x1000000, 0);
        } else {
            SET_LAYOUT(0x800000, 0x800000, 0);
        }
        kmiWriteRegister(0xe4, 0);
        kmyResetTextureLists();
        SEED_BANK(0, kmytex_TW.base0, kmytex_TW.span0);
    } else {
        if (kmytex_TW.total == 0x1000000) {
            SET_LAYOUT(0x800000, 0x800000, 0x800000);
        } else {
            SET_LAYOUT(0x400000, 0x400000, 0x400000);
        }
        kmiWriteRegister(0xe4, 0);
        kmyResetTextureLists();
        if (0) {
            kmytex_TW.top = 0;
        }
        SEED_BANK(0, kmytex_TW.base0, kmytex_TW.span0);
        SEED_BANK(1, kmytex_TW.base1, kmytex_TW.span1);
    }
    if (kmytex_TW.reserved) {
        *kmytex_TW.top_out = kmytex_TW.top;
    }
    return 0;
}

short kmyResetTextureLists(void)
{
    KMDWORD i;

    for (i = 0; i < kmytex_TW.block_count; i++) {
        kmytex_TW.blocks[i].flags = 0;
    }
    kmytex_TW.bank[0].used_first = 0;
    kmytex_TW.bank[0].used_last = 0;
    kmytex_TW.bank[0].free_first = 0;
    kmytex_TW.bank[0].free_last = 0;
    kmytex_TW.bank[1].used_first = 0;
    kmytex_TW.bank[1].used_last = 0;
    kmytex_TW.bank[1].free_first = 0;
    kmytex_TW.bank[1].free_last = 0;
    for (i = 0; i < kmytex_TW.page_count; i++) {
        kmytex_TW.page_pool[i].flags = 0;
    }
    kmytex_TW.pages = 0;
    return 0;
}
