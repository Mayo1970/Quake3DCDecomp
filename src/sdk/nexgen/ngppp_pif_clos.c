typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    int pad[2];
    int flags;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct NGpppif {
    int pad0[3];
    int flags;
    char pad16[44];
    NGbufq sendq;
    char pad72[92];
    int pif_state;
    int pif_event;
} NGpppif;

extern NGbufq ngBuf_freeq;
extern int ngOSIntrCtl(int level);

int ngPppifClose(NGpppif *pif)
{
    NGbuf *m;
    int s;
    if (!(pif->flags & 0x40)) {
        return -26;
    }
    pif->flags &= ~0x41;
    pif->pif_state = 1;
    pif->pif_event = 0;
    for (;;) {
        m = pif->sendq.head;
        if (m) {
            pif->sendq.head = m->next;
            if (pif->sendq.head) {
                pif->sendq.head->prev = 0;
            } else {
                pif->sendq.tail = 0;
            }
            m->prev = 0;
            m->next = 0;
            pif->sendq.count--;
        }
        if (!m) {
            break;
        }
        s = ngOSIntrCtl(0x1001);
        if (m->flags & 0x100) {
            m->flags &= ~0x200;
        } else {
            m->next = 0;
            m->prev = ngBuf_freeq.tail;
            if (ngBuf_freeq.tail) {
                ngBuf_freeq.tail->next = m;
                ngBuf_freeq.tail = m;
            } else {
                ngBuf_freeq.head = m;
                ngBuf_freeq.tail = m;
            }
            ngBuf_freeq.count++;
        }
        ngOSIntrCtl(s);
    }
    return 0;
}
