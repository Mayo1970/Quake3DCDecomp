typedef struct NGsockbuf {
    struct NGsockbuf *prev;
    struct NGsockbuf *next;
} NGsockbuf;

typedef struct {
    NGsockbuf *head;
    NGsockbuf *tail;
    int count;
} NGsbqueue;

extern NGsbqueue ngBuf_freeq;
extern int ngOSIntrCtl(int level);

int ngSockBufFree(void *so, NGsockbuf *sb)
{
    NGsbqueue *q;
    int s;
    (void)so;
    q = &ngBuf_freeq;
    s = ngOSIntrCtl(0x1001);
    sb->next = 0;
    sb->prev = q->tail;
    if (q->tail) {
        q->tail->next = sb;
        q->tail = sb;
    } else {
        q->head = sb;
        q->tail = sb;
    }
    q->count++;
    ngOSIntrCtl(s);
    return 0;
}
