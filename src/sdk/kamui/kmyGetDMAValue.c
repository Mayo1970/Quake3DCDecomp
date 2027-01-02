/* Kamui2 (0xcb30c): reads the word at offset 44 of a block. */
typedef struct {
    unsigned long pad[11];
    unsigned long value;
} KmyBlock;

unsigned long kmyGetDMAValue(KmyBlock *p)
{
    return p->value;
}
