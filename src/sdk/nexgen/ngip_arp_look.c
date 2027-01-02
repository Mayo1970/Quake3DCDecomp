/* NexGen ARP table lookup and entry allocation. */
typedef struct { int flags; unsigned long addr; int pad8[2]; int ae_expire; int ae_asked; int ae_holdmsg; } NGarpent;
extern int ngArp_max; extern NGarpent *ngArp_table;
NGarpent *ngArpLookUp(unsigned long addr, int create)
{
    int i; NGarpent *e;    e = 0;
    for (i = 0; i < ngArp_max; i++) {
        if ((ngArp_table[i].flags & 1) && ngArp_table[i].addr == addr) {
            e = &ngArp_table[i];
            break;
        }
    }
    if (!e && create) {
        for (i = 0; i < ngArp_max; i++) {
            if (!(ngArp_table[i].flags & 1)) {
                e = &ngArp_table[i];
                e->flags = 3;
                e->ae_expire = 0;
                e->ae_asked = 0;
                e->addr = addr;
                e->ae_holdmsg = 0;
                break;
            }
        }
    }
    return e;
}
