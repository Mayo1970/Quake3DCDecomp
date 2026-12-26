/* Kamui2 strip setter (0xa7bcc): 1-bit field at bit 26 of word 1, refused when the 0x20000 control flag is set. */
typedef struct {
    unsigned long w[6];
} KmHead;

int fn_8c0b7bcc(KmHead *h, int mode)
{
    if ((h->w[1] & 0x20000) != 0) {
        return 10;
    }
    h->w[1] = ((mode & 1) << 26) | (h->w[1] & 0xfbffffff);
    return 0;
}
