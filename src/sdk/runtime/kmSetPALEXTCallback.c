/* Kamui2 (0xa79c0): registers the callback that picks the PAL EXT height ratio. */

int kmyRegisterCallback(int mode, long a, long b);
extern long kmyCallback11Arg;

int kmSetPALEXTCallback(long a)
{
    return kmyRegisterCallback(11, a, (long)&kmyCallback11Arg);
}
