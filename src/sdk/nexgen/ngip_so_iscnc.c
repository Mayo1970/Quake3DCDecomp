typedef struct NGsock {
    char pad[16];
    int state;
    char pad2[12];
    struct NGsock *head;
    struct NGsock *q0;
    int q0len;
    struct NGsock *q;
    int qlen;
} NGsock;

void ngSoIsConnected(NGsock *so)
{
    NGsock *p;
    so->state &= ~0xc0;
    so->state |= 0x20;
    if (so->head) {
        for (p = so->head; p->q0 && p->q0 != so; p = p->q0) {
        }
        if (p->q0) {
            p->q0 = p->q0->q0;
            so->head->q0len--;
        }
        for (p = so->head; p->q; p = p->q) {
        }
        p->q = so;
        so->q0 = 0;
        so->head->qlen++;
    }
}

void ngSoIsDisconnected(NGsock *so)
{
    NGsock *p;
    if (so->head) {
        for (p = so->head; p->q0 != so && p->q0; p = p->q0) {
        }
        if (p == 0) {
            for (; p->q != so && p->q; p = p->q) {
            }
            if (p->q) {
                so->head->qlen--;
                p->q = so->q;
                so->q = 0;
            }
        } else if (p->q0) {
            so->head->q0len--;
            p->q0 = so->q0;
            so->q0 = 0;
        }
    }
    so->state &= ~0xe0;
    so->state |= 0x0c;
}
