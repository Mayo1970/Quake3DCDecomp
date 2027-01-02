/* Kamui2 (0xcb2d8) */
typedef struct {
    unsigned long pad[6];
    unsigned long cb;
} KmyBlock;

void kmySetDMACallback(KmyBlock *p, unsigned long v)
{
    p->cb = v;
}
