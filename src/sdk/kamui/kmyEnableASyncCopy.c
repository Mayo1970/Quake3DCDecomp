/* Kamui2 kmyEnableASyncCopy (0xb8568): turns the asynchronous copy flag on or off, but only while fn_8c0da69c()
   is 0. */
extern unsigned long g_8c52ac98;

unsigned long fn_8c0da69c(void);

int kmyEnableASyncCopy(int on)
{
    if (fn_8c0da69c() == 0) {
        g_8c52ac98 = on ? 1 : 0;
        return 0;
    }
    return 0xeeee;
}
