/* Kamui2 kmyAllocateSmallVQArea (0xb7c28): reserves space for a small VQ texture in a block shared by up to 16. */
typedef struct {
    unsigned long type;
    unsigned long size;
    unsigned long x8;
    unsigned long page_size;
    unsigned long count;
} KmVQDesc;

typedef struct KmVQBlock {
    unsigned short flags;
    struct KmVQBlock *next;
    unsigned long *base;
    void *slot[16];
} KmVQBlock;

typedef struct {
    unsigned long mode;
    char p04[0xc - 0x4];
    unsigned long nblocks;
    char p10[0x44 - 0x10];
    KmVQBlock *list;
    KmVQBlock *pool;
} KmVQState;

typedef struct {
    unsigned long *addr;
} KmVQArea;

extern KmVQState kmytex_TW;

int kmytex_GetSmallVQprofile(KmVQDesc *d, void *tex);
int kmytex_GetfreememEx(unsigned long *a, unsigned long *b);
int kmytex_TXalloc2(int n, unsigned long size, void *out, int flag);
int kmytex_TXalloc(int n, unsigned long size, void *out, int flag);
void kmytex_VQFreeEntry(KmVQBlock *b);

static int kmyAllocateSmallVQSlot(int flag, KmVQArea *area, KmVQDesc d);
static KmVQBlock *kmyGetFreeVQPage(void);
static void kmyLinkVQPage(KmVQBlock **head, KmVQBlock *b);

int kmyAllocateSmallVQArea(unsigned long flags, void *tex, KmVQArea *area)
{
    KmVQDesc d;
    int ret;

    /* Dead code; it makes the compiler's register choice match the disc's. */
    if (0) { return ret; }
    kmytex_GetSmallVQprofile(&d, tex);
    if (flags & 1) {
        ret = kmyAllocateSmallVQSlot(1, area, d);
    } else {
        ret = kmyAllocateSmallVQSlot(0, area, d);
    }
    return ret;
}

static int kmyAllocateSmallVQSlot(int flag, KmVQArea *area, KmVQDesc d)
{
    KmVQState *g = &kmytex_TW;
    KmVQBlock *p;
    KmVQBlock *found;
    unsigned long i;
    unsigned long idx;
    unsigned long size;
    int ret;
    unsigned long a;
    unsigned long b;

    found = 0;
    p = g->list;
    if (p != 0) {
        do {
            if ((p->flags & 0xf000) == d.type) {
                for (i = 0; i < d.count; i++) {
                    if (p->slot[i] == 0) {
                        found = p;
                        idx = i;
                        i = d.count;
                        p = 0;
                    }
                }
            }
            if (found == 0) {
                p = p->next;
            }
        } while (p != 0);
    }
    if (found == 0) {
        void **q;

        found = kmyGetFreeVQPage();
        if (found == 0) {
            return 3;
        }
        for (q = &found->slot[0]; q < &found->slot[16]; q++) {
            *q = 0;
        }
        idx = 0;
        kmyLinkVQPage(&g->list, found);
        found->flags |= d.type;
        size = d.page_size;
        if (g->mode == 1) {
            if (flag) {
                ret = kmytex_TXalloc2(4, size, &found->base, 0);
            } else {
                ret = kmytex_TXalloc(4, size, &found->base, 0);
            }
        } else {
            kmytex_GetfreememEx(&a, &b);
            if (a < b) {
                if (flag) {
                    ret = kmytex_TXalloc2(4, size, &found->base, 1);
                } else {
                    ret = kmytex_TXalloc(4, size, &found->base, 1);
                }
            } else {
                if (flag) {
                    ret = kmytex_TXalloc2(4, size, &found->base, 0);
                } else {
                    ret = kmytex_TXalloc(4, size, &found->base, 0);
                }
            }
        }
        if (ret != 0) {
            kmytex_VQFreeEntry(found);
            return 3;
        }
    }
    area->addr = found->base + idx * (d.size >> 2);
    found->slot[idx] = area;
    found->flags |= 2;
    return 0;
}

static KmVQBlock *kmyGetFreeVQPage(void)
{
    long i;

    for (i = 0; (unsigned long)i < kmytex_TW.nblocks; i++) {
        if (!(kmytex_TW.pool[i].flags & 1)) {
            kmytex_TW.pool[i].flags = 1;
            return &kmytex_TW.pool[i];
        }
    }
    return 0;
}

static void kmyLinkVQPage(KmVQBlock **head, KmVQBlock *b)
{
    if (*head == 0) {
        b->next = 0;
        *head = b;
    } else {
        b->next = *head;
        *head = b;
    }
}
