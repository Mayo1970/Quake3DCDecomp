/* NexGen (0xcc490): get and set of the IP interface options. */
typedef unsigned long NGuint;

typedef struct NGifnet {
    struct NGifnet *if_next;
    const char *if_name;
    int if_type;
    NGuint if_flags;
    NGuint if_addr;
    NGuint if_dstaddr;
    NGuint if_net;
    NGuint if_netmask;
    NGuint if_subnet;
    NGuint if_subnetmask;
    NGuint if_netbroadcast;
    NGuint if_broadaddr;
    int pad0[6];
    int if_outq_max;
    int pad1[18];
    NGuint if_opt[4];
} NGifnet;

typedef struct NGroute {
    NGifnet *rt_ifp;
    NGuint rt_gateway;
    NGuint pad[2];
} NGroute;

extern NGroute ngIp_route_default;
extern int ngIp_route_max;
extern NGroute *ngIp_route_table;

int ngIfGenCntl(NGifnet *netp, int cmd, int opt, void *arg)
{
    int i;
    if (cmd == 1) {
        switch (opt) {
        default:
            return -26;
        case 256:
            netp->if_name = *(const char **)arg;
            break;
        case 258:
            if (*(int *)arg > 0) {
                netp->if_outq_max = *(int *)arg;
            } else {
                return -26;
            }
            break;
        case 259:
        case 260:
            if (opt == 259) {
                netp->if_addr = *(NGuint *)arg;
                if (!(netp->if_addr & 0x80)) {
                    netp->if_netmask = 0xff;
                } else if ((netp->if_addr & 0xc0) == 0x80) {
                    netp->if_netmask = 0xffff;
                } else if ((netp->if_addr & 0xe0) == 0xc0) {
                    netp->if_netmask = 0xffffff;
                } else {
                    netp->if_addr = 0;
                    netp->if_netmask = 0;
                }
                netp->if_subnetmask = netp->if_netmask;
            } else {
                netp->if_subnetmask = netp->if_netmask | *(NGuint *)arg;
            }
            netp->if_net = netp->if_addr & netp->if_netmask;
            netp->if_netbroadcast = netp->if_net | ~netp->if_netmask;
            netp->if_subnet = netp->if_addr & netp->if_subnetmask;
            netp->if_broadaddr = netp->if_subnet | ~netp->if_subnetmask;
            if (ngIp_route_default.rt_ifp == netp) {
                ngIp_route_default.rt_ifp = 0;
            }
            if ((ngIp_route_default.rt_gateway & netp->if_subnetmask) == netp->if_subnet) {
                ngIp_route_default.rt_ifp = netp;
            }
            for (i = 0; i < ngIp_route_max; i++) {
                if (ngIp_route_table[i].rt_ifp == netp) {
                    ngIp_route_table[i].rt_ifp = 0;
                }
                if ((ngIp_route_table[i].rt_gateway & netp->if_subnetmask) == netp->if_subnet) {
                    ngIp_route_table[i].rt_ifp = netp;
                }
            }
            break;
        case 262:
            if (!(netp->if_flags & 0x10)) {
                return -26;
            }
            netp->if_dstaddr = *(NGuint *)arg;
            break;
        case 263:
            netp->if_flags = (netp->if_flags & 0x8c52) | (*(NGuint *)arg & ~0x8c52);
            break;
        case 268:
            netp->if_opt[0] = *(NGuint *)arg;
            break;
        case 269:
            netp->if_opt[1] = *(NGuint *)arg;
            break;
        case 270:
            netp->if_opt[2] = *(NGuint *)arg;
            break;
        case 271:
            netp->if_opt[3] = *(NGuint *)arg;
            break;
        }
    } else if (cmd == 0) {
        switch (opt) {
        case 256:
            *(const char **)arg = netp->if_name;
            break;
        case 258:
            *(int *)arg = netp->if_outq_max;
            break;
        case 259:
            *(NGuint *)arg = netp->if_addr;
            break;
        case 260:
            *(NGuint *)arg = netp->if_subnetmask;
            break;
        case 261:
            if (netp->if_flags & 0x10) {
                return -26;
            }
            *(NGuint *)arg = netp->if_broadaddr;
            break;
        case 262:
            if (!(netp->if_flags & 0x10)) {
                return -26;
            }
            *(NGuint *)arg = netp->if_dstaddr;
            break;
        case 263:
            *(NGuint *)arg = netp->if_flags;
            break;
        case 268:
            *(NGuint *)arg = netp->if_opt[0];
            break;
        case 269:
            *(NGuint *)arg = netp->if_opt[1];
            break;
        case 270:
            *(NGuint *)arg = netp->if_opt[2];
            break;
        case 271:
            *(NGuint *)arg = netp->if_opt[3];
            break;
        default:
            return -26;
        }
    } else {
        return -26;
    }
    return 0;
}
