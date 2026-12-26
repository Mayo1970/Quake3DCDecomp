typedef struct NGent {
    char pad[5];
    unsigned char flags;
} NGent;

extern NGent *g_8c5272fc;
typedef struct {
    char pad0[24];
    int (*cntl)(int, int, int);
} NGcntlsw;

extern NGcntlsw ngProto_DHCPC;
NGent *ngDhcpcFindClient(int);

int ngDhcpcSetOption(int id, int a, int b)
{
    NGent *ep;
    int err;

    ep = ngDhcpcFindClient(id);
    if (!ep) {
        return -41;
    }
    if (!(ep->flags & 1)) {
        return -26;
    }
    g_8c5272fc = ep;
    err = ngProto_DHCPC.cntl(1, a, b);
    return err;
}
