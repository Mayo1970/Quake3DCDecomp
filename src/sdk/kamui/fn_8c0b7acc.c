/* Kamui2 strip setter (0xa7acc): 2-bit field at bit 27 of ISP word 1; the dead block sets SHC's register choice. */
typedef struct {
    unsigned long w[6];
} KmHead;

int fn_8c0b7acc(KmHead *h, int mode)
{
    if (0) {
        mode |= 1;
    }
    h->w[1] = ((mode & 3) << 27) | (h->w[1] & 0xe7ffffff);
    return 0;
}
