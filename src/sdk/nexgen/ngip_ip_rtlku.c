/* NexGen IP route lookup. */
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

NGifnet *ngIpRouteLookup(unsigned long dst, unsigned long *gw)
{
    NGifnet *ifp;
    NGifnet *rifp;
    unsigned long rgw;
    unsigned long mask;
    int i;

    if (dst == 0xffffffffUL) {
        *gw = dst;
        for (rifp = ngIfList; rifp; rifp = rifp->next) {
            if (rifp->flags & 2) {
                break;
            }
        }
        return rifp;
    }
    if ((dst & 0xf0) == 0xe0) {
        *gw = dst;
        for (rifp = ngIfList; rifp; rifp = rifp->next) {
            if (rifp->flags & 0x8000) {
                break;
            }
        }
        return rifp;
    }
    rgw = 0;
    mask = 0;
    for (ifp = ngIfList; ifp; ifp = ifp->next) {
        if (ifp->flags & 0x10) {
            if (dst == ifp->dstaddr) {
                *gw = dst;
                return ifp;
            }
        } else if (ifp->addr && (dst & ifp->netmask) == ifp->subnet &&
        (mask == 0 || ifp->netmask > mask)) {
            rgw = dst;
            mask = ifp->netmask;
            rifp = ifp;
        }
    }
    for (i = 0; i < ngIp_route_max; i++) {
        if ((dst & ngIp_route_table[i].mask) == ngIp_route_table[i].net) {
            if (ngIp_route_table[i].mask > mask) {
                rgw = ngIp_route_table[i].gw ? ngIp_route_table[i].gw : dst;
                mask = ngIp_route_table[i].mask;
                rifp = ngIp_route_table[i].ifp;
            }
        }
    }
    if (rgw == 0) {
        if (ngIp_route_default.gw == 0) {
            return 0;
        }
        rgw = ngIp_route_default.gw;
        rifp = ngIp_route_default.ifp;
    }
    *gw = rgw;
    return rifp;
}
