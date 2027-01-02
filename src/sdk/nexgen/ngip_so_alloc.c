typedef struct NGbuf {
    struct NGbuf *prev;
    struct NGbuf *next;
    struct NGbuf *chain;
} NGbuf;

typedef struct {
    NGbuf *head;
    NGbuf *tail;
    int count;
} NGbufq;

typedef struct NGsock {
    struct NGsock *prev;
    struct NGsock *next;
    int pad8;
    int so_options;
    int so_state;
    int pad20[3];
    struct NGsock *head;
    int so_acceptq0;
    int so_aq0len;
    int so_acceptq;
    int so_aqlen;
    int so_aqmax;
    int so_timeo;
    int so_error;
    int pad64;
    int so_rcv_cc;
    int so_rcv_hiwat;
    int so_rcv_lowat;
    int so_rcv_timeo;
    NGbufq rcvq;
    int so_rcv_qmax;
    int so_snd_cc;
    int so_snd_hiwat;
    int so_snd_lowat;
    int so_snd_timeo;
    int so_proto;
    int pad120;
    int so_faddr;
    int so_laddr;
    unsigned short so_fport;
    unsigned short so_lport;
    char pad136;
    unsigned char so_ttl;
    unsigned char so_tos;
    unsigned char so_mcast_ttl;
    int so_mcast_ifnetp;
    int so_data;
} NGsock;

typedef struct {
    NGsock *head;
    NGsock *tail;
    int count;
} NGsockq;

extern NGsockq ngSock_freeq;
extern NGbufq ngBuf_freeq;
extern int ngIp_ttl;
extern unsigned char ngIp_tos;
extern int ngOSIntrCtl(int level);

NGsock *ngSoAlloc(NGsock *head)
{
    NGsock *so;
    so = ngSock_freeq.head;
    if (so) {
        ngSock_freeq.head = so->next;
        if (ngSock_freeq.head) {
            ngSock_freeq.head->prev = 0;
        } else {
            ngSock_freeq.tail = 0;
        }
        so->prev = 0;
        so->next = 0;
        ngSock_freeq.count--;
    }
    if (so == 0) {
        return 0;
    }
    if (head) {
        so->so_options = head->so_options;
        so->so_state = head->so_state;
        so->so_timeo = head->so_timeo;
        so->so_proto = head->so_proto;
        so->so_rcv_hiwat = head->so_rcv_hiwat;
        so->so_rcv_lowat = head->so_rcv_lowat;
        so->so_snd_hiwat = head->so_snd_hiwat;
        so->so_snd_lowat = head->so_snd_lowat;
        so->so_ttl = head->so_ttl;
        so->so_tos = head->so_tos;
        so->so_mcast_ttl = head->so_mcast_ttl;
        so->so_mcast_ifnetp = head->so_mcast_ifnetp;
        so->head = head;
    } else {
        so->so_options = 0;
        so->so_state = 0;
        so->so_timeo = 0;
        so->so_proto = 0;
        so->so_rcv_hiwat = 0;
        so->so_rcv_lowat = 0;
        so->so_snd_hiwat = 0;
        so->so_snd_lowat = 0;
        so->so_ttl = ngIp_ttl;
        so->so_tos = ngIp_tos;
        so->so_mcast_ttl = ngIp_ttl;
        so->so_mcast_ifnetp = 0;
        so->head = 0;
    }
    so->so_error = 0;
    so->so_rcv_cc = 0;
    so->so_rcv_timeo = 0;
    so->rcvq.head = 0;
    so->rcvq.tail = 0;
    so->rcvq.count = 0;
    so->so_rcv_qmax = 0;
    so->so_snd_cc = 0;
    so->so_snd_timeo = 0;
    so->so_faddr = 0;
    so->so_fport = 0;
    so->so_laddr = 0;
    so->so_lport = 0;
    so->so_acceptq0 = 0;
    so->so_aq0len = 0;
    so->so_acceptq = 0;
    so->so_aqlen = 0;
    so->so_aqmax = 0;
    so->so_data = 0;
    return so;
}

void ngSoFree(NGsock *so)
{
    NGbuf *m;
    NGbuf *n;
    int s;
    for (;;) {
        m = so->rcvq.head;
        if (m) {
            so->rcvq.head = m->next;
            if (so->rcvq.head) {
                so->rcvq.head->prev = 0;
            } else {
                so->rcvq.tail = 0;
            }
            m->prev = 0;
            m->next = 0;
            so->rcvq.count--;
        }
        if (m == 0) {
            break;
        }
        while (m) {
            n = m->chain;
            s = ngOSIntrCtl(0x1001);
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
            ngOSIntrCtl(s);
            m = n;
        }
    }
    so->so_rcv_cc = 0;
    so->next = 0;
    so->prev = ngSock_freeq.tail;
    if (ngSock_freeq.tail) {
        ngSock_freeq.tail->next = so;
        ngSock_freeq.tail = so;
    } else {
        ngSock_freeq.head = so;
        ngSock_freeq.tail = so;
    }
    ngSock_freeq.count++;
}
