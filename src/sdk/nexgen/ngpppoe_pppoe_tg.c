/* NexGen (0xc6724): reads and writes the PPPoE discovery tags. */
typedef struct {
    unsigned long flags;
    unsigned char *service[4];
    unsigned char *vendor[4];
    unsigned char *ac;
    unsigned char *cookie;
    unsigned char *relay;
    unsigned char *svcerr;
    unsigned char *acerr;
    unsigned char *generr;
    unsigned char *hostuniq;
} NGtags;

extern void *memcpy(void *, const void *, unsigned long);

/* C doesn't order the operands of |. SHC evaluates the left one first, so its
   GETSHORT sets a there; the host's sets a before evaluating either. */
#ifdef __GNUC__
#define GETSHORT(cp) (a = (unsigned long)(cp), BYTE(a, 1) | (BYTE(a, 0) << 8))
#else
#define GETSHORT(cp) (BYTE(a = (unsigned long)(cp), 1) | (BYTE(a, 0) << 8))
#endif
#define BYTE(addr, i) (((unsigned char *)(addr))[i])

int pppoeParseTag(NGtags *tags, unsigned char *p, unsigned long len)
{
    unsigned long a;
    int n;

    if (len < 4)
        return -26;
    tags->flags = 0;
    while (len) {
        switch (GETSHORT(p)) {
        case 0:
            return 0;
        case 0x101:
            n = tags->flags & 15;
            if (n < 4) {
                tags->service[n] = p;
                n++;
                tags->flags &= ~15;
                tags->flags |= n;
            }
            break;
        case 0x102:
            tags->ac = p;
            tags->flags |= 0x100;
            break;
        case 0x103:
            tags->hostuniq = p;
            tags->flags |= 0x800;
            break;
        case 0x104:
            tags->cookie = p;
            tags->flags |= 0x200;
            break;
        case 0x105:
            n = (tags->flags & 0xf0) >> 4;
            if (n < 4) {
                tags->vendor[n] = p;
                n++;
                tags->flags &= ~0xf0;
                tags->flags |= n << 4;
            }
            break;
        case 0x110:
            tags->relay = p;
            tags->flags |= 0x400;
            break;
        case 0x201:
            tags->svcerr = p;
            tags->flags |= 0x2000;
            break;
        case 0x202:
            tags->acerr = p;
            tags->flags |= 0x4000;
            break;
        case 0x203:
            tags->generr = p;
            tags->flags |= 0x8000;
            break;
        }
        n = GETSHORT(p + 2);
        p = p + n + 4;
        len -= n + 4;
    }
    if (tags->flags)
        return 0;
    return -26;
}

int pppoeAddTag(unsigned char **pp, unsigned long *rem, unsigned short tag, void *data, int len)
{
    unsigned long need;

    need = len + 4;
    if (*rem < need)
        return -26;
    (*pp)[1] = tag;
    (*pp)[0] = tag >> 8;
    (*pp)[3] = len;
    (*pp)[2] = (unsigned short)len >> 8;
    if (len && data)
        memcpy(*pp + 4, data, len);
    *pp = *pp + len + 4;
    *rem -= need;
    return 0;
}
