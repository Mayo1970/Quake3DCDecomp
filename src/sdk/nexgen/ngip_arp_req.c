typedef unsigned long size_t;
extern void *memcpy(void *d, const void *s, size_t n);
void *memset(void *d, int c, size_t n);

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
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct NGifnet {
    char pad[16];
    unsigned long addr;
    char pad20[64];
    int (*output)(struct NGifnet *netp, NGbuf *bufp, void *dst);
    char pad88[76];
    unsigned char hwaddr[6];
} NGifnet;

typedef struct {
    unsigned char dst[6];
    unsigned char src[6];
    unsigned short type;
} NGether;

typedef struct {
    unsigned short hrd;
    unsigned short pro;
    unsigned char hln;
    unsigned char pln;
    unsigned short op;
    unsigned char sha[6];
    unsigned char spa[4];
    unsigned char tha[6];
    unsigned char tpa[4];
} NGarp;

extern NGbufq ngBuf_freeq;
extern int ngBufDataOffset;
extern unsigned char ngEtherAddrBcast[];
extern int ngOSIntrCtl(int level);

void ngArpRequest(NGifnet *netp, unsigned long addr)
{
    NGbuf *bufp;
    NGarp *ar;
    int s;
    s = ngOSIntrCtl(0x1001);
    bufp = ngBuf_freeq.head;
    if (bufp) {
        ngBuf_freeq.head = bufp->next;
        if (ngBuf_freeq.head) {
            ngBuf_freeq.head->prev = 0;
        } else {
            ngBuf_freeq.tail = 0;
        }
        bufp->prev = 0;
        bufp->next = 0;
        ngBuf_freeq.count--;
    }
    ngOSIntrCtl(s);
    if (bufp) {
        bufp->flags = 0;
        bufp->buf_ifnetp = 0;
        bufp->chain = 0;
    }
    if (bufp == 0) {
        return;
    }
    bufp->data = (unsigned char *)bufp + ngBufDataOffset - 14;
    bufp->len = 42;
    memcpy(((NGether *)bufp->data)->dst, ngEtherAddrBcast, 6);
    ((NGether *)bufp->data)->type = 0x0608;
    ar = (NGarp *)((unsigned char *)bufp + ngBufDataOffset);
    ar->hrd = 0x0100;
    ar->pro = 0x0008;
    ar->hln = 6;
    ar->pln = 4;
    ar->op = 0x0100;
    memcpy(ar->sha, netp->hwaddr, 6);
    memcpy(ar->spa, &netp->addr, 4);
    memset(ar->tha, 0, 6);
    memcpy(ar->tpa, &addr, 4);
    bufp->flags |= 0x30;
    netp->output(netp, bufp, 0);
}
