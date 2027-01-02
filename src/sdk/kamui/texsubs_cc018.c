/* Kamui2 (0xcc018): size of the largest free block in each of the heap's two banks, or 0 for none. In
   KmyHeap, next overlays a bank's free_first. */
typedef unsigned long KMDWORD;

typedef struct KmyBlock KmyBlock;
struct KmyBlock {
    KMDWORD flags;
    KmyBlock *prev;
    KmyBlock *next;
    KMDWORD addr;
    KMDWORD size;
};

typedef struct {
    KMDWORD pad00[9];
    KMDWORD bank[2][4];
} KmyHeap;

extern KmyHeap kmytex_TW;

int kmytex_GetfreememEx(KMDWORD *max0, KMDWORD *max1)
{
    KmyBlock *b;
    KMDWORD m0;
    KMDWORD m1;

    m0 = m1 = 0;
    b = (KmyBlock *)kmytex_TW.bank[0];
    b = b->next;
    if (b) {
        do {
            if (b->size > m0) {
                m0 = b->size;
            }
            b = b->next;
        } while (b);
    }
    b = (KmyBlock *)kmytex_TW.bank[1];
    b = b->next;
    if (b) {
        do {
            if (b->size > m1) {
                m1 = b->size;
            }
            b = b->next;
        } while (b);
    }
    *max0 = m0;
    *max1 = m1;
    return 0;
}
