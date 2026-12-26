/* NexGen: ngSockBufRecv takes the first buffer off the receive queue and gives it to the caller without copying
   its data. so->timeo limits the wait; 0 sets no limit. */
typedef unsigned long size_t;
extern void *memcpy(void *d, const void *s, size_t n);

typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    struct NGbuf *chain;
    int pad12[2];
    unsigned char *data;
    int len;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct {
    int pad[3];
    int flags;
} NGproto;

typedef struct NGsock {
    int pad0[4];
    int state;
    char pad20[48];
    int rcvcc;
    int pad72[2];
    unsigned long timeo;
    NGbufq rcvq;
    char pad96[20];
    NGproto *proto;
} NGsock;

extern NGbufq ngBuf_freeq;
extern int ngOSIntrCtl(int level);
extern unsigned long ngOSClockGetTime(void);
extern void ngYield(void);

#define NG_RCVQ_GET(m) \
    m = so->rcvq.head; \
    if (m) { \
        so->rcvq.head = m->next; \
        if (so->rcvq.head) { \
            so->rcvq.head->prev = 0; \
        } else { \
            so->rcvq.tail = 0; \
        } \
        m->prev = 0; \
        m->next = 0; \
        so->rcvq.count--; \
    }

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

int ngSockBufRecv(NGsock *so, int *flagsp, void *from, NGbuf **bufpp)
{
    NGbuf *m;
    NGbuf *b;
    NGbuf *n;
    int flags;
    int err;
    unsigned long deadline;

    if (flagsp) {
        flags = *flagsp;
    } else {
        flags = 0;
    }
    ngYield();
    if (flags & 0x0c) {
        return -26;
    }
    if (!(so->proto->flags & 1)) {
        err = -56;
        goto done;
    }
    NG_RCVQ_GET(m);
    if (m == 0 && ((flags & 1) || (so->state & 2))) {
        err = -6;
        goto done;
    }
    if (so->timeo) {
        deadline = ngOSClockGetTime() + so->timeo;
    }
    for (;;) {
        if (m == 0) {
            if (so->timeo && (long)(ngOSClockGetTime() - deadline) > 0) {
                err = -6;
                goto done;
            }
            ngYield();
        } else {
            if (m->chain) {
                if (flagsp) {
                    *flagsp |= 0x40;
                }
                /* SDK bug: this skips every second buffer, and reads through 0 after an odd count. */
                for (b = m->chain; b; b = n->chain) {
                    so->rcvcc -= b->len;
                    n = b->chain;
                    NG_BUFPUT(b)
                }
            }
            so->rcvcc -= m->len;
            if (from) {
                memcpy(from, m->data - 8, 8);
            }
            *bufpp = m;
            return 0;
        }
        NG_RCVQ_GET(m);
    }
done:
    return err;
}
