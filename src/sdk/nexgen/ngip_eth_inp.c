typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int chain;
    int buf_ifnetp;
    int flags;
    unsigned char *data;
    int len;
} NGbuf;

typedef struct {
    unsigned char dst[6];
    unsigned char src[6];
    unsigned short type;
} NGether;

typedef struct NGifnet NGifnet;

extern void ngIfGenInput(NGifnet *netp, NGbuf *bufp, int arg);

void ngEtherInput(NGifnet *netp, NGbuf *bufp, int arg)
{
    unsigned char *p;
    int type;
    bufp->flags &= ~0x6f;
    type = ((NGether *)bufp->data)->type;
    switch (type) {
    case 0x0008:
        bufp->flags |= 0x01;
        break;
    case 0x0608:
        bufp->flags |= 0x05;
        break;
    case 0x3580:
        bufp->flags |= 0x06;
        break;
    case 0x6388:
    case 0x6488:
        bufp->flags |= 0x0a;
        break;
    }
    p = bufp->data;
    if (*p++ == 0x01 && *p++ == 0x00 && *p++ == 0x5e && !(*p++ & 0x80)) {
        bufp->flags |= 0x40;
    } else {
        p = bufp->data;
        if (*p++ == 0xff && *p++ == 0xff && *p++ == 0xff &&
            *p++ == 0xff && *p++ == 0xff && *p++ == 0xff) {
            bufp->flags |= 0x20;
        }
    }
    bufp->data += 14;
    bufp->len -= 14;
    ngIfGenInput(netp, bufp, arg);
}
