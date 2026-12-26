/* Kamui2 kmChangeStripBlendingMode (0xa79d8): sets the src and dst blend factors in pass idx's TSP word.
   The dead block only steers SHC's register allocation. */
typedef struct {
    unsigned long w[6];
} KmHead;

int kmChangeStripBlendingMode(KmHead *h, int idx, int src, int dst)
{
    unsigned long tbl[12] = {0xff, 0xff, 6, 2, 7, 3, 5, 3, 4, 2, 1, 0};
    unsigned long v;

    if (0) {
        v += v;
    }
    if ((h->w[1] & 0x20000) != 0 || ((h->w[1] & 0x181ff) != 0 && idx == 1)) {
        return 10;
    }
    if (src > 1 && dst > 1) {
        v = (tbl[src] << 29) | (tbl[dst] << 26);
    } else if ((src == 0) | (dst == 0)) {
        v = 0xb0000000;
    } else {
        v = 0x94000000;
    }
    h->w[idx * 2 + 2] = (h->w[idx * 2 + 2] & 0x3ffffff) | v;
    return 0;
}
