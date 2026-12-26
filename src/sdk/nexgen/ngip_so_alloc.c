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
    int f12;
    int f16;
    int pad20[3];
    struct NGsock *head;
    int f36;
    int f40;
    int f44;
    int f48;
    int f52;
    int f56;
    int f60;
    int pad64;
    int f68;
    int f72;
    int f76;
    int f80;
    NGbufq rcvq;
    int f96;
    int f100;
    int f104;
    int f108;
    int f112;
    int f116;
    int pad120;
    int f124;
    int f128;
    unsigned short f132;
    unsigned short f134;
    char pad136;
    unsigned char f137;
    unsigned char f138;
    unsigned char f139;
    int f140;
    int f144;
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
        so->f12 = head->f12;
        so->f16 = head->f16;
        so->f56 = head->f56;
        so->f116 = head->f116;
        so->f72 = head->f72;
        so->f76 = head->f76;
        so->f104 = head->f104;
        so->f108 = head->f108;
        so->f137 = head->f137;
        so->f138 = head->f138;
        so->f139 = head->f139;
        so->f140 = head->f140;
        so->head = head;
    } else {
        so->f12 = 0;
        so->f16 = 0;
        so->f56 = 0;
        so->f116 = 0;
        so->f72 = 0;
        so->f76 = 0;
        so->f104 = 0;
        so->f108 = 0;
        so->f137 = ngIp_ttl;
        so->f138 = ngIp_tos;
        so->f139 = ngIp_ttl;
        so->f140 = 0;
        so->head = 0;
    }
    so->f60 = 0;
    so->f68 = 0;
    so->f80 = 0;
    so->rcvq.head = 0;
    so->rcvq.tail = 0;
    so->rcvq.count = 0;
    so->f96 = 0;
    so->f100 = 0;
    so->f112 = 0;
    so->f124 = 0;
    so->f132 = 0;
    so->f128 = 0;
    so->f134 = 0;
    so->f36 = 0;
    so->f40 = 0;
    so->f44 = 0;
    so->f48 = 0;
    so->f52 = 0;
    so->f144 = 0;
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
    so->f68 = 0;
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
