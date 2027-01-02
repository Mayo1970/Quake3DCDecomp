/* Kamui2 kmChangeStripListType (0xa7b1c): 3-bit field at bit 24 of word 0.
   An odd mode needs the 0x20000 flag in word 1 set; an even mode needs it clear. */
typedef struct {
    unsigned long w[6];
} KmHead;

int kmChangeStripListType(KmHead *h, int mode)
{
    unsigned long m;

    m = h->w[1] & 0x20000;
    if ((m != 0 && (mode & 1) == 0) || (m == 0 && (mode & 1) == 1)) {
        return 10;
    }
    h->w[0] = ((mode & 7) << 24) | (h->w[0] & 0xf8ffffff);
    return 0;
}
