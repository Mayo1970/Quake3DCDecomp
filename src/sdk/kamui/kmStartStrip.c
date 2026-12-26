/* Kamui2 kmStartStrip (0xa8b40): selects the list of a strip head and writes the head through the store queues. */
typedef struct {
    unsigned long **top;
    unsigned long a4;
    unsigned long *cur;
} KmVtxBuf;

typedef struct {
    unsigned long ctrl;
} KmStripHead;

void _builtin_prefetch(void *p);
void kmyMemCopy(void *dst, void *src, int n);

int kmStartStrip(KmVtxBuf *vb, KmStripHead *head)
{
    KmStripHead *h = head;
    void *src = h;
    unsigned long *sq;
    int list;

    list = (h->ctrl >> 24) & 7;
    *vb->cur = list;
    sq = (unsigned long *)(((unsigned long)vb->top[list] & 0x3ffffff) | 0xe0000000);
    *(unsigned long *)0xff000038 = *(unsigned long *)0xff00003c = (unsigned long)vb->top[list] >> 24;
    if ((h->ctrl & 0x1400) == 0) {
        kmyMemCopy(sq, src, 32);
        _builtin_prefetch(sq);
        vb->top[list] += 8;
    } else {
        kmyMemCopy(sq, src, 64);
        _builtin_prefetch(sq);
        _builtin_prefetch(sq + 8);
        vb->top[list] += 16;
    }
    return 0;
}
