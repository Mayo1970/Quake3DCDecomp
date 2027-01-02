/* Kamui2 (0xa884c): calls kmyGetFreeSize; the result local stops the tail call. */
int kmyGetFreeSize(unsigned long *total, unsigned long *largest);

int kmGetFreeTextureMem(unsigned long *total, unsigned long *largest)
{
    int r;

    r = kmyGetFreeSize(total, largest);
    return r;
}
