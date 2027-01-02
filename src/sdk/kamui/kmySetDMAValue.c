/* Kamui2 (0xcb308): stores a word at offset 44 of a block. */
typedef struct {
    unsigned long pad[11];
    unsigned long value;
} KmyBlock;

void kmySetDMAValue(KmyBlock *p, unsigned long v)
{
    p->value = v;
}
