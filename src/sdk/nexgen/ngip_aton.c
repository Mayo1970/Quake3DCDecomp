typedef unsigned long NGuint;

NGuint ngBSwap32(NGuint);

int ngInetATON(const char *cp, NGuint *addr)
{
    NGuint parts[4];
    NGuint *pp;
    NGuint val;
    char c;
    int n;

    pp = parts;
    c = *cp;
    for (;;) {
        if (c < '0' || c > '9') {
            return -26;
        }
        val = 0;
        for (;;) {
            if (c < '0' || c > '9') {
                break;
            }
            val = val * 10 + (c - '0');
            c = *++cp;
        }
        if (c == '.') {
            if (pp >= parts + 3 || val > 255) {
                return -26;
            }
            *pp++ = val;
            c = *++cp;
        } else {
            break;
        }
    }
    if (c != '\0' && c != ' ') {
        return -26;
    }
    n = pp - parts + 1;
    switch (n) {
    case 0:
        return -26;
    case 1:
        break;
    case 2:
        if (val > 0xffffff) {
            return -26;
        }
        val |= parts[0] << 24;
        break;
    case 3:
        if (val > 0xffff) {
            return -26;
        }
        val |= (parts[0] << 24) | (parts[1] << 16);
        break;
    case 4:
        if (val > 0xff) {
            return -26;
        }
        val |= (parts[0] << 24) | (parts[1] << 16) | (parts[2] << 8);
        break;
    }
    if (addr) {
        *addr = ngBSwap32(val);
    }
    return 0;
}
