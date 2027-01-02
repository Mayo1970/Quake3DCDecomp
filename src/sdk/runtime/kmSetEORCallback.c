/* Kamui2 (0xa79a8): registers the end-of-render callback. */

int kmyRegisterCallback(int mode, long a, long b);

int kmSetEORCallback(long a, long b)
{
    return kmyRegisterCallback(0, a, b);
}
