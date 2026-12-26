/* Kamui2 (0xb7e28): rewrites register 0xe8 with bit 3 set for mode 1, holding bit 0 of register 0x44 clear meanwhile. */
extern volatile unsigned long g_8c52aad0;
extern volatile unsigned long g_8c52ab0c;

int fn_8c0d9e50(unsigned long off, unsigned long val);

int fn_8c0c7e28(int mode)
{
    unsigned long v;

    if (mode == 1) {
        fn_8c0d9e50(0x44, g_8c52aad0 & ~1UL);
        v = g_8c52ab0c | 8;
    } else {
        fn_8c0d9e50(0x44, g_8c52aad0 & ~1UL);
        v = g_8c52ab0c;
    }
    fn_8c0d9e50(0xe8, v);
    fn_8c0d9e50(0x44, g_8c52aad0);
    return 0;
}
