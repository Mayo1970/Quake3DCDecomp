/* Kamui2 (0xa7c00). */
int kmWaitVBlank(void);
int kmyAdjustDisplayCenter(void *a, void *b, int c);

int kmAdjustDisplayCenter(void *a, void *b)
{
    kmWaitVBlank();
    return kmyAdjustDisplayCenter(a, b, 0);
}
