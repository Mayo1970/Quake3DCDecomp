/* Kamui2 (0xa8acc): copies n bytes to the current list through the store queues and moves its write pointer.
   n must be 32 or 64: one prefetch sends the first 32 bytes, and a second sends the rest only when n is 64. */
typedef struct {
    unsigned long **top;
    unsigned long a4;
    unsigned long *cur;
} KmVtxBuf;

void _builtin_prefetch(void *p);
void kmyMemCopy(void *dst, void *src, int n);

int kmSetVertex(KmVtxBuf *vb, void *src, unsigned long unused, int n)
{
    unsigned long *sq;
    unsigned long list;

    (void)unused;
    list = *vb->cur;
    sq = (unsigned long *)(((unsigned long)vb->top[list] & 0x3ffffff) | 0xe0000000);
    *(unsigned long *)0xff000038 = *(unsigned long *)0xff00003c = (unsigned long)vb->top[list] >> 24;
    kmyMemCopy(sq, src, n);
    _builtin_prefetch(sq);
    if (n == 64) {
        _builtin_prefetch(sq + 8);
    }
    vb->top[list] += n >> 2;
    return 0;
}
