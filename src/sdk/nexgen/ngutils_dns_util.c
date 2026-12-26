/* NexGen dns_util (0xc6dd8): writes, reads and skips names in DNS messages.
   The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */
int dns_write_name(char *dst, const char *name)
{
    int len = 0;
    int n;

    for (;;) {
        for (n = 0; name[n] != '.' && name[n] != 0; n++)
            ;
        if (n > 63)
            return -1;
        if (n == 0)
            break;
        len += n + 1;
        *dst++ = n;
        while (n > 0) {
            *dst++ = *name++;
            n--;
        }
        if (*name == 0)
            break;
        name++;
    }
    len++;
    *dst = 0;
    return len;
}

int dns_read_name(char *dst, int size, unsigned char *p, unsigned char *msg)
{
    int len = 0;
    int jumped = 0;
    int n, i;
    for (;;) {
        if (!jumped)
            len++;
        n = *p++;
        if (n == 0)
            break;
        if (n > 63) {
            /* compressed label: jump to the offset in the message */
            if (!jumped)
                len++;
            jumped = jumped + 1;
            p = msg + (((n & 63) << 8) | *p);
            continue;
        }
        if (!jumped)
            len += n;
        for (i = 0; i < n; i++) {
            if (size > 1) {
                *dst++ = *p++;
                size--;
            } else {
                p++;
            }
        }
        if (0) {
            jumped++;
        }
        if (0.0f) {
            dst++;
        }
        if (size > 1)
            *dst++ = '.';
    }
    if (len > 0)
        dst = dst - 1;
    *dst = 0;
    return len;
}

int dns_skip_name(unsigned char *p)
{
    int len = 0;
    int n;

    for (;;) {
        n = *p++;
        len++;
        if (n == 0)
            break;
        if (n > 63) {
            len++;
            break;
        }
        p += n;
        len += n;
    }
    return len;
}
