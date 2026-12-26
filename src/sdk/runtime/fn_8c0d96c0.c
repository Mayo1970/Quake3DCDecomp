/* Hitachi SH C runtime (sh4nlfzn) string length check. Returns 1 and sets errno to 0x450 when a conversion's
 * end is at least 512 bytes past start and not at a NUL. Otherwise returns 0 and leaves errno alone. */

extern volatile int errno;

int fn_8c0d96c0(const char *end, const char *start)
{
    if (*end != 0) {
        if (end - start >= 512) {
            errno = 0x450;
            return 1;
        }
    }
    return 0;
}
