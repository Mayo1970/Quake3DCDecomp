typedef struct NGifnet {
    struct NGifnet *next;
    int pad4[2];
    int flags;
    unsigned long addr;
    unsigned long dstaddr;
    int pad24[2];
    unsigned long subnet;
    unsigned long netmask;
} NGifnet;

typedef struct {
    NGifnet *ifp;
    unsigned long gw;
    unsigned long net;
    unsigned long mask;
} NGroute;

extern NGifnet *ngIfList;
extern int ngIp_route_max;
extern NGroute *ngIp_route_table;
extern NGroute ngIp_route_default;

void ngIpRouteUpdate(void)
{
    NGifnet *ifp;
    int i;
    if (ngIp_route_default.gw) {
        ngIp_route_default.ifp = 0;
        for (ifp = ngIfList; ifp; ifp = ifp->next) {
            if (ifp->addr == 0) {
                continue;
            }
            if (ifp->flags & 0x10) {
                if (ngIp_route_default.gw == ifp->addr || ngIp_route_default.gw == ifp->dstaddr) {
                    ngIp_route_default.ifp = ifp;
                    break;
                }
            } else if ((ngIp_route_default.gw & ifp->netmask) == ifp->subnet) {
                ngIp_route_default.ifp = ifp;
                break;
            }
        }
    }
    for (i = 0; i < ngIp_route_max; i++) {
        if (ngIp_route_table[i].gw == 0) {
            continue;
        }
        ngIp_route_table[i].ifp = 0;
        for (ifp = ngIfList; ifp; ifp = ifp->next) {
            if (ifp->addr == 0) {
                continue;
            }
            if (ifp->flags & 0x10) {
                if (ngIp_route_table[i].gw == ifp->addr || ngIp_route_table[i].gw == ifp->dstaddr) {
                    ngIp_route_table[i].ifp = ifp;
                    break;
                }
            } else if ((ngIp_route_table[i].gw & ifp->netmask) == ifp->subnet) {
                ngIp_route_table[i].ifp = ifp;
                break;
            }
        }
    }
}
