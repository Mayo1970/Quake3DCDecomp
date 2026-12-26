typedef struct NGpppif {
    int pad0[2];
    int if_type;
    int if_flags;
    int pad1[37];
    int state;
    int opts;
} NGpppif;

void ngPppLinkProgress(NGpppif *, int);

int ngPppStop(NGpppif *netp)
{
    if (netp->if_type != 3) {
        return -26;
    }
    if (!(netp->if_flags & 0x40)) {
        return -2;
    }
    if (netp->state == 1) {
        return -7;
    }
    if (netp->state != 16) {
        netp->opts |= 0x10;
        ngPppLinkProgress(netp, netp->opts);
    }
    return 0;
}
