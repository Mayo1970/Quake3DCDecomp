/* Kamui2 (0xcb30c): reads the word at offset 44 of a block. */
typedef struct {
    unsigned long pad[11];
    unsigned long f44;
} KmyBlock;

unsigned long fn_8c0db30c(KmyBlock *p)
{
    return p->f44;
}
