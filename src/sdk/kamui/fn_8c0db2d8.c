/* Kamui2 (0xcb2d8) */
typedef struct {
    unsigned long pad[6];
    unsigned long f24;
} KmyBlock;

void fn_8c0db2d8(KmyBlock *p, unsigned long v)
{
    p->f24 = v;
}
