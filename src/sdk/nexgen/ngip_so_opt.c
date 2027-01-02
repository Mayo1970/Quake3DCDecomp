typedef struct NGifnet {
    struct NGifnet *next;
    int pad[2];
    unsigned long flags;
    unsigned long addr;
} NGifnet;

typedef struct NGsock NGsock;

typedef struct NGproto {
    int pad[9];
    int (*pr_cntl)(NGsock *, int, int, void *, unsigned int *);
} NGproto;

typedef struct NGlinger {
    int l_onoff;
    int l_linger;
} NGlinger;

typedef struct NGtimeval {
    unsigned long tv_sec;
    unsigned long tv_usec;
} NGtimeval;

typedef struct NGsockaddr {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned long addr;
} NGsockaddr;

struct NGsock {
    int pad0[3];
    unsigned long so_options;
    unsigned long so_state;
    int pad1[2];
    int so_linger;
    int pad2[9];
    int so_rcv_cc;
    int so_rcv_hiwat;
    int so_rcv_lowat;
    unsigned long so_rcvtimeo;
    int pad3[5];
    int so_snd_hiwat;
    int so_snd_lowat;
    unsigned long so_sndtimeo;
    NGproto *so_proto;
    int pad4;
    unsigned long faddr;
    unsigned long laddr;
    unsigned short fport;
    unsigned short lport;
    unsigned char pad5;
    unsigned char ttl;
    unsigned char tos;
    unsigned char so_mcast_ttl;
    NGifnet *ip_ifp;
};

extern NGifnet *ngIfList;
extern unsigned long ngOS_clock_freq;

int ngSoOption(NGsock *so, int level, int optname, void *optval, unsigned int *optlen)
{
    unsigned long t;
    NGifnet *ifp;

    if (level == 0xffff) {
        switch (optname) {
        case 0x8001:
        case 0x8004:
        case 0x8008:
        case 0x8010:
        case 0x8020:
        case 0x8100:
        case 0x9f01:
        case 0x9001:
        case 0x9002:
        case 0x9003:
        case 0x9004:
            if (*optlen != 4) {
                return -26;
            }
            switch (optname) {
            case 0x9f01:
                if (*(int *)optval) {
                    so->so_state |= 2;
                } else {
                    so->so_state &= ~2;
                }
                break;
            case 0x9001:
                so->so_snd_hiwat = *(int *)optval;
                break;
            case 0x9002:
                so->so_rcv_hiwat = *(int *)optval;
                break;
            case 0x9003:
                so->so_snd_lowat = *(int *)optval;
                break;
            case 0x9004:
                so->so_rcv_lowat = *(int *)optval;
                break;
            default:
                optname &= ~0x8000;
                if (*(int *)optval) {
                    so->so_options |= optname;
                } else {
                    so->so_options &= ~optname;
                }
                break;
            }
            break;
        case 0x8080:
            if (*optlen != 8) {
                return -26;
            }
            so->so_linger = ((NGlinger *)optval)->l_linger;
            if (((NGlinger *)optval)->l_onoff) {
                so->so_options |= 0x80;
            } else {
                so->so_options &= ~0x80;
            }
            break;
        case 0x9005:
        case 0x9006:
            if (*optlen != 8) {
                return -26;
            }
            t = ((NGtimeval *)optval)->tv_sec * 1000 + ((NGtimeval *)optval)->tv_usec / 1000;
            t = ngOS_clock_freq * t / 1000;
            switch (optname) {
            case 0x9005:
                so->so_sndtimeo = t;
                break;
            case 0x9006:
                so->so_rcvtimeo = t;
                break;
            }
            break;
        case 0x0001:
        case 0x0004:
        case 0x0008:
        case 0x0010:
        case 0x0020:
        case 0x0100:
        case 0x1f01:
        case 0x1f03:
        case 0x1001:
        case 0x1002:
        case 0x1003:
        case 0x1004:
        case 0x1f02:
            if (*optlen < 4) {
                return -26;
            }
            *optlen = 4;
            switch (optname) {
            case 0x1f01:
                *(int *)optval = so->so_state & 2;
                break;
            case 0x1f03:
                *(int *)optval = so->so_state & 0x100;
                break;
            case 0x1001:
                *(int *)optval = so->so_snd_hiwat;
                break;
            case 0x1002:
                *(int *)optval = so->so_rcv_hiwat;
                break;
            case 0x1003:
                *(int *)optval = so->so_snd_lowat;
                break;
            case 0x1004:
                *(int *)optval = so->so_rcv_lowat;
                break;
            case 0x1f02:
                *(int *)optval = so->so_rcv_cc;
                break;
            default:
                *(int *)optval = so->so_options & optname;
                break;
            }
            break;
        case 0x0080:
            if (*optlen < 8) {
                return -26;
            }
            *optlen = 8;
            ((NGlinger *)optval)->l_onoff = so->so_options & 0x80;
            ((NGlinger *)optval)->l_linger = so->so_linger;
            break;
        case 0x1005:
        case 0x1006:
            if (*optlen < 8) {
                return -26;
            }
            *optlen = 8;
            switch (optname) {
            case 0x1005:
                t = so->so_sndtimeo;
                break;
            case 0x1006:
                t = so->so_rcvtimeo;
                break;
            }
            t = t * 1000 / ngOS_clock_freq;
            ((NGtimeval *)optval)->tv_sec = t / 1000;
            ((NGtimeval *)optval)->tv_usec = (t - ((NGtimeval *)optval)->tv_sec * 1000) * 1000;
            break;
        case 0x1f04:
        case 0x1f05:
            if (*optlen < 8) {
                return -26;
            }
            *optlen = 8;
            ((NGsockaddr *)optval)->len = 8;
            ((NGsockaddr *)optval)->family = 2;
            /* Always true, as in the original, so 0x1f05 (peer name) gets the local address and port. */
            if ((!optname) | 0x1f04) {
                ((NGsockaddr *)optval)->addr = so->laddr;
                ((NGsockaddr *)optval)->port = so->lport;
            } else {
                ((NGsockaddr *)optval)->addr = so->faddr;
                ((NGsockaddr *)optval)->port = so->fport;
            }
            break;
        default:
            return -46;
        }
    } else if (level == 0) {
        switch (optname) {
        case 0x8003:
        case 0x8004:
        case 0x8006:
            if (*optlen != 4) {
                return -26;
            }
            switch (optname) {
            case 0x8003:
                so->tos = *(int *)optval;
                break;
            case 0x8004:
                so->ttl = *(int *)optval;
                break;
            case 0x8006:
                so->so_mcast_ttl = *(int *)optval;
                break;
            }
            break;
        case 0x8005:
            if (*optlen != 8) {
                return -26;
            }
            if (((NGsockaddr *)optval)->addr == 0) {
                so->ip_ifp = 0;
                break;
            }
            for (ifp = ngIfList; ifp; ifp = ifp->next) {
                if (ifp->addr == ((NGsockaddr *)optval)->addr) {
                    break;
                }
            }
            if (!ifp || !(ifp->flags & 0x8000)) {
                return -4;
            }
            so->ip_ifp = ifp;
            break;
        case 0x8007:
            if (*optlen != 4) {
                return -26;
            }
            so->ip_ifp = *(NGifnet **)optval;
            break;
        case 0x0003:
        case 0x0004:
        case 0x0006:
            if (*optlen < 4) {
                return -26;
            }
            *optlen = 4;
            switch (optname) {
            case 0x0003:
                *(int *)optval = so->tos;
                break;
            case 0x0004:
                *(int *)optval = so->ttl;
                break;
            case 0x0006:
                *(int *)optval = so->so_mcast_ttl;
                break;
            }
            break;
        case 0x0005:
            if (*optlen < 8) {
                return -26;
            }
            *optlen = 8;
            ((NGsockaddr *)optval)->len = 8;
            ((NGsockaddr *)optval)->family = 2;
            ((NGsockaddr *)optval)->port = 0;
            if (so->ip_ifp) {
                ((NGsockaddr *)optval)->addr = so->ip_ifp->addr;
            } else {
                ((NGsockaddr *)optval)->addr = 0;
            }
            break;
        case 0x0007:
            if (*optlen < 4) {
                return -26;
            }
            *optlen = 4;
            *(NGifnet **)optval = so->ip_ifp;
            break;
        default:
            return -46;
        }
    } else {
        if (so->so_proto->pr_cntl) {
            return so->so_proto->pr_cntl(so, level, optname, optval, optlen);
        }
    }
    return 0;
}
