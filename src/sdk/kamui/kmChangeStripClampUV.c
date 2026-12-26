/* Kamui2 kmChangeStripClampUV (0xa7a84): sets the 2-bit UV clamp field at bit 15 of pass idx's TSP word.
   The dead block only steers SHC's register allocation. */
typedef struct {
    unsigned long w[6];
} KmHead;

int kmChangeStripClampUV(KmHead *h, int idx, int clamp)
{
    if (0) {
        idx |= 1;
    }
    if ((h->w[1] & 0x179f8) == 0 || ((h->w[1] & 0x101f8) != 0 && idx == 1)) {
        return 10;
    }
    h->w[idx * 2 + 2] = ((clamp & 3) << 15) | (h->w[idx * 2 + 2] & 0xfffe7fff);
    return 0;
}
