typedef struct NGsockbuf {
    struct NGsockbuf *prev;
    struct NGsockbuf *next;
    int chain;
    int buf_ifnetp;
    int buf_flags;
} NGsockbuf;

typedef struct {
    NGsockbuf *head;
    NGsockbuf *tail;
    int count;
} NGsbqueue;

typedef struct NGproto {
    char pad[44];
    int (*usrreq)(void *so, int req, void *m, void *a, void *b);
} NGproto;

typedef struct NGsock {
    char pad[116];
    NGproto *proto;
} NGsock;

extern NGsbqueue ngBuf_freeq;
extern int ngOSIntrCtl(int level);

int ngSockBufAlloc(NGsock *so, NGsockbuf **sbp)
{
    NGsockbuf *sb;
    int s;
    int err;
    s = ngOSIntrCtl(0x1001);
    sb = ngBuf_freeq.head;
    if (sb) {
        ngBuf_freeq.head = sb->next;
        if (ngBuf_freeq.head) {
            ngBuf_freeq.head->prev = 0;
        } else {
            ngBuf_freeq.tail = 0;
        }
        sb->prev = 0;
        sb->next = 0;
        ngBuf_freeq.count--;
    }
    ngOSIntrCtl(s);
    if (sb) {
        sb->buf_flags = 0;
        sb->buf_ifnetp = 0;
        sb->chain = 0;
    }
    if (!sb) {
        return -39;
    }
    err = so->proto->usrreq(so, 12, sb, 0, 0);
    if (err) {
        s = ngOSIntrCtl(0x1001);
        sb->next = 0;
        sb->prev = ngBuf_freeq.tail;
        if (ngBuf_freeq.tail) {
            ngBuf_freeq.tail->next = sb;
            ngBuf_freeq.tail = sb;
        } else {
            ngBuf_freeq.head = sb;
            ngBuf_freeq.tail = sb;
        }
        ngBuf_freeq.count++;
        ngOSIntrCtl(s);
    } else {
        *sbp = sb;
    }
    return err;
}
