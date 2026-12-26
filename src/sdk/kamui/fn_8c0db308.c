/* Kamui2 (0xcb308): stores a word at offset 44 of a block. */
typedef struct {
    unsigned long pad[11];
    unsigned long f44;
} KmyBlock;

void fn_8c0db308(KmyBlock *p, unsigned long v)
{
    p->f44 = v;
}
