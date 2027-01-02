/* Kamui2 (0xcb8e0): copies COUNT words into the PVR palette RAM at entry INDEX; returns BAD_RANGE on a bad range.
   The dead if (0.0f) block is inferred; the match needs it. */
#define BAD_RANGE 18
int kmiWriteRegister(unsigned long off, unsigned long val);

long kmyCopyPaletteData(long index, unsigned long *data, long count)
{
    long ret;
    long i;

    if (0.0f) {
        ret = ret;
    }
    ret = 0;
    if (count > 0 && index + count <= 0x400 && index >= 0) {
        for (i = 0; i < count; i++) {
            kmiWriteRegister(0x1000 + (index + i) * 4, *(data + i));
        }
    } else {
        ret = BAD_RANGE;
    }
    return ret;
}

unsigned long kmyWritePaletteDMA(void)
{
    return 0xeeee;
}
