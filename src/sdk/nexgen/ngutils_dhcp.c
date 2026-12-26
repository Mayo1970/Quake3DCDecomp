/* NexGen (0xc690c): encodes and parses DHCP options, and sends DHCP messages.
   The dead if (0) block is inferred; the match needs it for register order. */
typedef struct {
    unsigned char code;
    unsigned char len;
    unsigned char *data;
} DhcpOpt;

typedef struct {
    char pad[20];
    unsigned char *data;
    int len;
} NGbuf;

typedef struct NGifnet {
    char pad0[8];
    int type;
    char pad1[40];
    int mtu;
    char pad2[36];
    int (*cntl)(struct NGifnet *, int, int, void *);
} NGifnet;

typedef struct {
    unsigned char op;
    unsigned char htype;
    unsigned char hlen;
    unsigned char hops;
    unsigned long xid;
    char pad0[20];
    unsigned char chaddr[16];
    unsigned char sname[64];
    unsigned char file[128];
    unsigned long magic;
    unsigned char options[4];
} Bootp;

typedef struct {
    int sock;
    NGbuf *buf;
    NGifnet *netp;
    DhcpOpt *opts;
    unsigned long xid;
    unsigned char noopts;
    unsigned char op;
} DhcpCtx;

extern unsigned long ngBufDataMax;
typedef struct {
    char pad0[44];
    int (*usrreq)(int, int, NGbuf *, int, int);
} NGusrsw;

extern NGusrsw ngProto_UDP;
void *memcpy(void *, const void *, unsigned long);
void *memset(void *, int, unsigned long);
int memcmp(const void *, const void *, unsigned long);

#define MIN(a, b) ((a) < (b) ? (a) : (b))

int ngDhcpWriteCore(unsigned char *cp, int *lenp, DhcpOpt *opts)
{
    int i, j, n;

    for (i = 0, n = 0; opts[i].code != 0xff; i++) {
        if (opts[i].data == 0) {
            continue;
        }
        if (n + opts[i].len + 2 >= *lenp) {
            *cp = 0xff;
            *lenp = ++n;
            return i;
        }
        *cp++ = opts[i].code;
        *cp++ = opts[i].len;
        for (j = 0; j < opts[i].len; j++) {
            *cp++ = opts[i].data[j];
        }
        n += opts[i].len + 2;
    }
    *cp = 0xff;
    *lenp = ++n;
    return 0;
}

typedef struct {
    unsigned char code;
    unsigned char len;
    unsigned char data[1];
} DhcpTlv;

int ngDhcpReadCore(unsigned char *buf, int len, DhcpOpt *opts, unsigned char *overload, DhcpOpt *opts2,
                unsigned long *mask)
{
    DhcpTlv *p;
    int i, j, k;
    int ret;

    ret = 0;
    for (i = 0; buf[i] != 0xff && i < len; i += p->len + 2) {
        if (overload && buf[i] == 52) {
            *overload = buf[i + 2];
        }
        p = (DhcpTlv *)&buf[i];
        if (p->code == 53) {
            ret = 1;
        }
        for (j = 0; opts[j].code != 0xff; j++) {
            if (opts[j].code == buf[i] && opts[j].data) {
                memcpy(opts[j].data, p->data, MIN(p->len, opts[j].len));
                break;
            }
        }
        if (opts2) {
            for (k = 0; opts2[k].code != 0xff && k < 32; k++) {
                DhcpOpt *q = &opts2[k];
                if (q->code == p->code && q->data) {
                    if (q->len > buf[i + 1]) {
                        q->len = buf[i + 1];
                    }
                    if (memcmp(q->data, p->data, MIN(p->len, q->len))) {
                        memcpy(q->data, p->data, MIN(p->len, q->len));
                        if (mask) {
                            *mask |= 1 << k;
                        }
                    }
                    break;
                }
                if (0) {
                    q->len = MIN(p->len, q->len);
                }
            }
        }
    }
    return ret;
}

int ngDhcpSendPacket(DhcpCtx *d)
{
    Bootp *bp;
    unsigned char *cp;
    unsigned char ov;
    void *hwaddr;
    int n, total, room, hlen, j, err;

    if (d->buf->len < 548) {
        return -47;
    }
    bp = (Bootp *)d->buf->data;
    bp->op = d->op;
    bp->xid = d->xid;
    if (d->netp->type == 1) {
        bp->htype = 1;
        bp->hlen = 6;
    } else {
        return -60;
    }
    if (d->op == 1) {
        hwaddr = bp->chaddr;
        if ((err = d->netp->cntl(d->netp, 0, 0x200, &hwaddr)) != 0) {
            return err;
        }
    }
    total = 0;
    for (j = 0; d->opts[j].code != 0xff; j++) {
        if (d->opts[j].data) {
            total += d->opts[j].len + 2;
        }
    }
    room = MIN(ngBufDataMax, (unsigned long)d->netp->mtu) - 264;
    if (total > room) {
        if (total - room > 128) {
            ov = 3;
        } else {
            ov = 1;
        }
    } else {
        ov = 0;
    }
    n = room;
    bp->magic = 0x63538263;
    cp = (unsigned char *)(&bp->magic + 1);
    if (ov) {
        *cp++ = 52;
        *cp++ = 1;
        *cp++ = ov;
        hlen = 7;
    } else {
        hlen = 4;
    }
    j = ngDhcpWriteCore(cp, &n, d->opts);
    if (d->noopts == 0) {
        hlen += n;
    } else {
        hlen = 64;
    }
    d->buf->len = hlen + 236;
    if (j && (ov & 1)) {
        cp = bp->file;
        n = 128;
        j = ngDhcpWriteCore(cp, &n, &d->opts[j]);
    }
    if (j && (ov & 2)) {
        cp = bp->sname;
        n = 64;
        j = ngDhcpWriteCore(cp, &n, &d->opts[j]);
    }
    err = ngProto_UDP.usrreq(0, 11, d->buf, 0, d->sock);
    if (err < 0) {
        return err;
    }
    return 0;
}

int ngDhcpParsePacket(NGbuf *bufp, DhcpOpt *opts, DhcpOpt *opts2, unsigned long *mask)
{
    Bootp *bp;
    unsigned char overload;
    int len, j, ret;

    overload = 0;
    len = bufp->len - 240;
    bp = (Bootp *)bufp->data;
    ret = 0;
    if (bp->magic != 0x63538263) {
        return -26;
    }
    for (j = 0; opts[j].code != 0xff; j++) {
        if (opts[j].data) {
            memset(opts[j].data, 0, opts[j].len);
        }
    }
    ret = ngDhcpReadCore((unsigned char *)(&bp->magic + 1), len, opts, &overload, opts2, mask);
    if (!ret) {
        return -26;
    }
    if (overload & 1) {
        ngDhcpReadCore(bp->file, 128, opts, 0, opts2, mask);
    }
    if (overload & 2) {
        ngDhcpReadCore(bp->sname, 64, opts, 0, opts2, mask);
    }
    return 0;
}
