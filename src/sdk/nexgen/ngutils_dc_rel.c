/* NexGen DHCP release: sends the message if a lease is held (states 3 to 5), then clears the
 * address. If the send fails, the address stays. */
void *memset(void *, int, unsigned long);

typedef struct NGifnet {
    int pad[23];
    int (*if_cntl)(struct NGifnet *, int, int, void *);
} NGifnet;

typedef struct NGbuf {
    struct NGbuf *buf_prev;
    struct NGbuf *buf_next;
    int buf_chain;
    NGifnet *buf_ifnetp;
    int buf_flags;
    char *buf_datap;
    int buf_datalen;
} NGbuf;

typedef struct NGbufq {
    NGbuf *qu_head;
    NGbuf *qu_tail;
    int qu_nelts;
} NGbufq;

typedef struct NGdhcpent {
    unsigned char pad0[4];
    unsigned char state;
    unsigned char flags;
    unsigned char pad1[2];
    NGifnet *netp;
    unsigned long dc_xid;
    int pad2[2];
    unsigned long server;
    unsigned long addr;
    int pad3[7];
    unsigned long reqaddr;
    int reqlen;
} NGdhcpent;

typedef struct NGdhcppkt {
    unsigned long f0[3];
    unsigned long ciaddr;
    unsigned long yiaddr;
    unsigned long siaddr;
} NGdhcppkt;

typedef struct NGdhcpreq {
    unsigned char f0;
    unsigned char len;
    unsigned short pad;
    unsigned long addr;
} NGdhcpreq;

typedef struct NGdhcpopt {
    int f0;
    unsigned char *f4;
    int f8;
    unsigned long *server;
    NGdhcpreq req;
    int f24;
    int f28;
} NGdhcpopt;

typedef struct NGsin {
    unsigned short sin_family;
    unsigned short sin_port;
    unsigned long sin_addr;
} NGsin;

typedef struct NGudpout {
    NGsin *dst;
    NGbuf *bufp;
    NGifnet *netp;
    NGdhcpopt *opts;
    unsigned long src;
    unsigned char noopts;
    unsigned char op;
} NGudpout;

typedef struct NGaddrarg {
    unsigned long addr;
    NGifnet *netp;
} NGaddrarg;

extern NGbufq ngBuf_freeq;
unsigned char dhcpReleaseMsgType[1] = {7};
typedef struct {
    char pad0[44];
    int (*usrreq)(int, int, NGbuf *, int, int);
} NGusrsw;

extern NGusrsw ngProto_UDP;
int ngOSIntrCtl(int);
NGdhcpent *ngDhcpcFindClient(int);
unsigned short ngBSwap16(unsigned short);
int ngDhcpSendPacket(NGudpout *);

/* SHC needs the assignment inside the call to match the disc's registers. C doesn't order it before
 * the argument that reads arg.netp, so the host build assigns first. */
#ifdef __GNUC__
#define ARG_CNTL(set, opt, val) (arg.netp = ep->netp, arg.netp->if_cntl(arg.netp, set, opt, val))
#else
#define ARG_CNTL(set, opt, val) (arg.netp = ep->netp)->if_cntl(arg.netp, set, opt, val)
#endif

int ngDhcpcRelease(int id)
{
    NGsin sin;
    NGudpout out;
    static const NGdhcpopt z = { 0x135, dhcpReleaseMsgType, 0x436, 0, { 61, 0, 0, 0 }, 0xff, 0 };
    NGdhcpopt opts;
    NGdhcpopt *op;
    NGaddrarg arg;
    NGdhcpent *ep;
    NGbuf *bufp;
    NGdhcppkt *pkt;
    int err;

    op = &opts;
    opts = z;
    if ((ep = ngDhcpcFindClient(id)) == 0) {
        return -41;
    }
    if (ep->flags & 1) {
        return -26;
    }
    switch (ep->state) { case 3: case 4: case 5:
        { int s; s = ngOSIntrCtl(0x1001);
            bufp = ngBuf_freeq.qu_head;
            if (bufp) {
                ngBuf_freeq.qu_head = bufp->buf_next;
                if (ngBuf_freeq.qu_head) {
                    ngBuf_freeq.qu_head->buf_prev = 0;
                } else {
                    ngBuf_freeq.qu_tail = 0;
                }
                bufp->buf_prev = 0;
                bufp->buf_next = 0;
                ngBuf_freeq.qu_nelts--;
            }
            ngOSIntrCtl(s); }
        if (bufp) {
            bufp->buf_flags = 0;
            bufp->buf_ifnetp = 0;
            bufp->buf_chain = 0;
        }
        if (!bufp) {
            return -39;
        }
        if ((err = ngProto_UDP.usrreq(0, 12, bufp, 0, 0)) != 0) {
            { int s; s = ngOSIntrCtl(0x1001);
                bufp->buf_next = 0;
                bufp->buf_prev = ngBuf_freeq.qu_tail;
                if (ngBuf_freeq.qu_tail) {
                    ngBuf_freeq.qu_tail->buf_next = bufp;
                    ngBuf_freeq.qu_tail = bufp;
                } else {
                    ngBuf_freeq.qu_head = bufp;
                    ngBuf_freeq.qu_tail = bufp;
                }
                ngBuf_freeq.qu_nelts++;
                ngOSIntrCtl(s);
                }
            return err;
        }
        bufp->buf_ifnetp = ep->netp;
        pkt = (NGdhcppkt *)bufp->buf_datap;
        memset(pkt, 0, bufp->buf_datalen);
        pkt->yiaddr = ep->addr;
        pkt->ciaddr = ep->addr;
        pkt->siaddr = ep->server;
        op->server = &ep->server;
        if (ep->reqaddr && ep->reqlen) {
            NGdhcpreq *r = &op->req;
            r->addr = ep->reqaddr;
            r->len = (unsigned char)ep->reqlen;
        }
        sin.sin_addr = ep->server;
        sin.sin_port = ngBSwap16(67);
        out.op = 1;
        out.bufp = bufp;
        out.src = ep->dc_xid;
        out.netp = ep->netp;
        out.opts = op;
        out.dst = &sin;
        out.noopts = 0;
        err = ngDhcpSendPacket(&out);
        if (err) {
            { int s; s = ngOSIntrCtl(0x1001);
                bufp->buf_next = 0;
                bufp->buf_prev = ngBuf_freeq.qu_tail;
                if (ngBuf_freeq.qu_tail) {
                    ngBuf_freeq.qu_tail->buf_next = bufp;
                    ngBuf_freeq.qu_tail = bufp;
                } else {
                    ngBuf_freeq.qu_head = bufp;
                    ngBuf_freeq.qu_tail = bufp;
                }
                ngBuf_freeq.qu_nelts++;
                ngOSIntrCtl(s);
                }
            return err;
        }
    }
    ep->addr = 0;
    arg.addr = 0;
    ARG_CNTL(1, 259, &arg);
    ep->flags |= 1;
    return 0;
}
