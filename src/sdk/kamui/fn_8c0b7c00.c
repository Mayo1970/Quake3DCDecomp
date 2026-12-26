/* Kamui2 (0xa7c00). */
int kmWaitVBlank(void);
int fn_8c0c79b4(void *a, void *b, int c);

int fn_8c0b7c00(void *a, void *b)
{
    kmWaitVBlank();
    return fn_8c0c79b4(a, b, 0);
}
