/* Kamui2 (0xba34c): stores the strip buffer enable bit (on) and n / 32 into 0x8c52aad0, the copy of register
   0x44, and keeps on and n as passed. */
extern volatile unsigned long g_8c52aad0;
extern volatile long g_8c52ab68;
extern volatile long g_8c52ab6c;

int fn_8c0ca34c(long on, long n)
{
    long d = n / 32;
    unsigned long v = g_8c52aad0 & 0xffa0ffff;

    v |= ((d & 31) << 16) | ((on & 1) << 22);
    g_8c52aad0 = v;
    g_8c52ab68 = on;
    g_8c52ab6c = n;
    return 0;
}
