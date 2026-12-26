typedef struct NGifnet {
    struct NGifnet *next;
    int pad[2];
    int flags;
    unsigned long addr;
    int pad20[6];
    unsigned long bcast;
} NGifnet;

typedef struct NGsock {
    char pad[124];
    unsigned long faddr;
    unsigned long laddr;
    unsigned short fport;
    unsigned short lport;
    int pad136;
    NGifnet *mcastif;
} NGsock;

typedef struct {
    unsigned short sin_family;
    unsigned short sin_port;
    unsigned long sin_addr;
} NGsockaddr_in;

extern NGifnet *ngIfList;
extern NGifnet *ngIpRouteLookup(unsigned long dst, unsigned long *gw);
extern void ngSoFindEphemeral(NGsock *so, NGsock *head, unsigned short *portp);

int ngSoConnect(NGsock *so, NGsockaddr_in *sin, NGsock *head, unsigned short *portp)
{
    NGifnet *ifp;
    NGifnet *first;
    unsigned long gw;
    if (sin->sin_port == 0 || sin->sin_addr == 0) {
        return -4;
    }
    first = ngIfList;
    if (first == 0) {
        return -4;
    }
    if (sin->sin_addr == 0xffffffffUL || (sin->sin_addr & 0xf0) == 0xe0) {
        if (so->mcastif) {
            ifp = so->mcastif;
        } else {
            ifp = first;
        }
        if (ifp == 0) {
            return -4;
        }
        if (sin->sin_addr == 0xffffffffUL) {
            if (!(ifp->flags & 2)) {
                return -4;
            }
            if (ifp->addr) {
                so->faddr = ifp->bcast;
            } else {
                so->faddr = 0xffffffffUL;
            }
        } else {
            if (!(ifp->flags & 0x8000)) {
                return -4;
            }
            so->faddr = sin->sin_addr;
        }
    } else {
        so->faddr = sin->sin_addr;
        if (so->laddr == 0) {
            ifp = ngIpRouteLookup(so->faddr, &gw);
            if (ifp == 0) {
                return -4;
            }
        }
    }
    so->fport = sin->sin_port;
    if (so->laddr == 0) {
        so->laddr = ifp->addr;
    }
    if (so->lport == 0) {
        ngSoFindEphemeral(so, head, portp);
    }
    return 0;
}
