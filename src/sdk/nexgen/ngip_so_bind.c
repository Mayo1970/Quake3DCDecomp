/* NexGen (0xc0820): address and port binding like BSD in_pcbbind, but without a check for port conflicts.
   ngSoFindEphemeral selects a free local port. */
typedef struct NGifnet {
    struct NGifnet *next;
    int pad[3];
    unsigned long addr;
} NGifnet;

typedef struct NGsock {
    struct NGsock *prev;
    struct NGsock *next;
    char pad[120];
    unsigned long laddr;
    unsigned short pad132;
    unsigned short lport;
} NGsock;

typedef struct {
    unsigned short sin_family;
    unsigned short sin_port;
    unsigned long sin_addr;
} NGsockaddr_in;

extern NGifnet *ngIfList;
extern unsigned short ngBSwap16(unsigned short x);

void ngSoFindEphemeral(NGsock *so, NGsock *head, unsigned short *portp);

int ngSoBind(NGsock *so, NGsockaddr_in *sin, NGsock *head, unsigned short *portp)
{
    NGifnet *ifp;
    NGifnet *p;
    int err;
    ifp = ngIfList;
    if (ifp == 0) {
        return -4;
    }
    if (so->lport != 0 || so->laddr != 0) {
        return -26;
    }
    if (sin) {
        if (sin->sin_addr) {
            err = -4;
            p = ifp;
            while (p) {
                if (p->addr == sin->sin_addr) {
                    err = 0;
                    break;
                }
                p = p->next;
            }
            if (err) {
                return err;
            }
        }
        so->laddr = sin->sin_addr;
        so->lport = sin->sin_port;
    }
    if (so->lport == 0) {
        ngSoFindEphemeral(so, head, portp);
    }
    return 0;
}

void ngSoFindEphemeral(NGsock *so, NGsock *head, unsigned short *portp)
{
    NGsock *p;
    do {
        so->lport = ngBSwap16(*portp);
        (*portp)++;
        if (*portp >= 5000) {
            *portp = 1024;
        }
        for (p = head->next; p != head; p = p->next) {
            if (p != so && p->lport == so->lport) {
                break;
            }
        }
    } while (p != head);
}
