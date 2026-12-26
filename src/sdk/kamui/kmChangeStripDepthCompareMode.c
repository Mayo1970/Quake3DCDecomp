/* Kamui2 kmChangeStripDepthCompareMode (0xa7aec): sets the 3-bit ISP depth compare field. */
typedef struct {
    unsigned long w[6];
} KmHead;

int kmChangeStripDepthCompareMode(KmHead *h, int mode)
{
    if ((h->w[1] & 0x20000) != 0) {
        return 10;
    }
    h->w[1] = ((mode & 7) << 29) | (h->w[1] & 0x1fffffff);
    return 0;
}
