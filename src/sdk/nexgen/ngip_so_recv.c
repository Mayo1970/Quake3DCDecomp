/* NexGen socket receive (soreceive). */
typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    struct NGbuf *cont;
    int pad[2];
    unsigned char *data;
    unsigned long len;
} NGbuf;

typedef struct NGbufq {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct NGiovec {
    unsigned char *base;
    unsigned long len;
} NGiovec;

typedef struct NGsockaddr {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned long addr;
} NGsockaddr;

typedef struct NGsock NGsock;

typedef struct NGproto {
    int pad0[3];
    int pr_flags;
    int pad1[7];
    int (*pr_usrreq)(NGsock *, int, void *, void *, void *);
} NGproto;

struct NGsock {
    int pad0[4];
    int so_state;
    int pad1[10];
    int so_error;
    int pad2[1];
    unsigned long so_rcv_cc;
    unsigned long so_rcv_max;
    long so_rcv_lowat;
    unsigned long so_rcvtimeo;
    NGbuf *so_rcv_head;
    NGbuf *so_rcv_tail;
    int so_rcv_count;
    int pad3[5];
    NGproto *so_proto;
    int pad4[1];
    unsigned long so_faddr;
    int pad5[1];
    unsigned short so_fport;
};

extern NGbufq ngBuf_freeq;
int ngOSClockGetTime(void);
void ngYield(void);
int ngOSIntrCtl(int);
void *memcpy(void *, const void *, unsigned long);

#define NG_BUFPUT(m) { \
    int s_; \
    s_ = ngOSIntrCtl(0x1001); \
    (m)->next = 0; \
    (m)->prev = ngBuf_freeq.tail; \
    if (ngBuf_freeq.tail) { \
        ngBuf_freeq.tail->next = (m); \
        ngBuf_freeq.tail = (m); \
    } else { \
        ngBuf_freeq.head = (m); \
        ngBuf_freeq.tail = (m); \
    } \
    ngBuf_freeq.count++; \
    ngOSIntrCtl(s_); \
}

#define NG_SODEQ(so, m) { \
    (m) = (so)->so_rcv_head; \
    if (m) { \
        (so)->so_rcv_head = (m)->next; \
        if ((so)->so_rcv_head) { \
            (so)->so_rcv_head->prev = 0; \
        } else { \
            (so)->so_rcv_tail = 0; \
        } \
        (m)->prev = 0; \
        (m)->next = 0; \
        (so)->so_rcv_count--; \
    } \
}

int ngSoRecv(NGsock *so, NGiovec *iov, int iovcnt, int *flagsp, NGsockaddr *from)
{
    int i;
    int fl;
    int err;
    NGbuf *m;
    int block;
    int waitall;
    int nopeek;
    int first;
    long deadline;
    NGbuf *next;
    unsigned long total;
    unsigned long left;
    unsigned long avail;
    unsigned long n;
    unsigned long c;
    unsigned char *base;
    unsigned char *data;
    int idx;
    unsigned long len;
    len = 0;
    for (i = 0; i < iovcnt; i++) {
        len += iov[i].len;
    }
    if (flagsp) {
        fl = *flagsp;
    } else {
        fl = 0;
    }
    if ((so->so_proto->pr_flags & 4) && !(so->so_state & 0x24)) {
        err = -50;
        goto out;
    }
    if (len == 0) {
    zero:
        err = 0;
        goto out;
    }
    if (fl & 4) {
        err = -56;
        goto out;
    }
    if (len > so->so_rcv_max) {
        len = so->so_rcv_max;
    }
    m = so->so_rcv_head;
    first = 1;
    if (!m && so->so_error) {
        err = so->so_error;
        if (!(fl & 8)) {
            so->so_error = 0;
        }
        goto out;
    }
    if (!m && ((fl & 1) || (so->so_state & 6))) {
        if (so->so_state & 4) {
            goto zero;
        } else {
            err = -6;
        }
        goto out;
    } else if (so->so_rcvtimeo) {
        deadline = ngOSClockGetTime() + so->so_rcvtimeo;
    }
    block = !(fl & 1);
    waitall = fl & 2;
    nopeek = !(fl & 8);
    for (;;) {
        if (!(so->so_state & 4) &&
        ((!m && (so->so_proto->pr_flags & 1)) ||
        (!(so->so_proto->pr_flags & 1) &&
        ((so->so_rcv_cc < len && (long)so->so_rcv_cc < so->so_rcv_lowat && block &&
        !(so->so_state & 2)) ||
        (so->so_rcv_cc < len && waitall))))) {
            if (so->so_rcvtimeo && ngOSClockGetTime() - deadline > 0) {
                err = -6;
                goto out;
            }
            ngYield();
        } else {
            if (!m) {
                if (so->so_error) {
                    err = so->so_error;
                    if (fl & 8) {
                        goto out;
                    }
                    so->so_error = 0;
                    goto out;
                }
                err = 0;
                goto out;
            }
            if (so->so_proto->pr_flags & 1) {
                total = 0;
                for (next = m; next; next = next->cont) {
                    total += next->len;
                }
                if (len < total) {
                    if (flagsp) {
                        *flagsp |= 0x40;
                    }
                } else {
                    len = total;
                }
            } else if (len > so->so_rcv_cc) {
                len = so->so_rcv_cc;
            }
            if (from && (so->so_proto->pr_flags & 2)) {
                memcpy(from, m->data - 8, 8);
            } else if (from) {
                from->addr = so->so_faddr;
                from->port = so->so_fport;
            }
            /* Inferred: this dead block makes SHC assign registers in the original order. */
            if (0) {
                len = 0;
            }
            left = len;
            idx = 0;
            base = iov[0].base;
            avail = iov[0].len;
            while (m) {
                data = m->data;
                n = m->len;
                if (n > left) {
                    n = left;
                }
                total = n;
                while (n > 0) {
                    c = n > avail ? avail : n;
                    memcpy(base, data, c);
                    avail -= c;
                    if (avail == 0) {
                        idx++;
                        base = iov[idx].base;
                        avail = iov[idx].len;
                    } else {
                        base += c;
                    }
                    data += c;
                    n -= c;
                    left -= c;
                }
                if (so->so_proto->pr_flags & 1) {
                    next = m->cont;
                    if (!(fl & 8)) {
                        if (first) {
                            NG_SODEQ(so, m)
                            first = 0;
                        }
                        so->so_rcv_cc -= m->len;
                        NG_BUFPUT(m)
                    } else if (!left) {
                        break;
                    }
                } else {
                    next = m->next;
                    if (!(fl & 8)) {
                        so->so_rcv_cc -= total;
                        if (total == m->len) {
                            NG_SODEQ(so, m)
                            NG_BUFPUT(m)
                        } else {
                            m->data += total;
                            m->len -= total;
                        }
                    }
                    if (!left) {
                        break;
                    }
                }
                m = next;
            }
            if (nopeek && (so->so_proto->pr_flags & 8)) {
                so->so_proto->pr_usrreq(so, 8, 0, 0, 0);
            }
            return len;
        }
        if (!m) {
            m = so->so_rcv_head;
        }
    }
out:
    return err;
}
