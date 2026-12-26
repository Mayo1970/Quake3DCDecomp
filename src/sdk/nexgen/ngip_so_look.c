typedef struct NGsock {
    struct NGsock *prev;
    struct NGsock *next;
    char pad[116];
    unsigned long faddr;
    unsigned long laddr;
    unsigned short fport;
    unsigned short lport;
} NGsock;

NGsock *ngSoLookup(NGsock *head, unsigned long laddr, unsigned short lport,
                   unsigned long faddr, unsigned long fport)
{
    NGsock *so;
    NGsock *match;
    int best;
    int wild;
    best = 3;
    match = 0;
    for (so = head->next; so != head; so = so->next) {
        if (so->lport != lport) {
            continue;
        }
        wild = 0;
        if (so->laddr) {
            if (laddr == 0) {
                wild++;
            } else if (so->laddr != laddr) {
                continue;
            }
        } else if (laddr) {
            wild++;
        }
        if (so->faddr) {
            if (faddr == 0) {
                wild++;
            } else if (so->faddr != faddr || so->fport != fport) {
                continue;
            }
        } else if (faddr) {
            wild++;
        }
        if (wild < best) {
            best = wild;
            match = so;
            if (best == 0) {
                break;
            }
        }
    }
    return match;
}
