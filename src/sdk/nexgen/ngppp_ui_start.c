typedef struct NGpppif {
    int pad0[2];
    int if_type;
    int if_flags;
    int pad1[37];
    int state;
    int pad2[44];
    short mru;
    short pad3[7];
    int retry;
} NGpppif;

void ngPppLinkProgress(NGpppif *, int);

int ngPppStart(NGpppif *netp)
{
    if (netp->if_type != 3) {
        return -26;
    }
    if (!(netp->if_flags & 0x40)) {
        return -2;
    }
    if (netp->if_flags & 1) {
        return -7;
    }
    if (netp->state != 1) {
        return -24;
    }
    netp->mru = 1500;
    netp->retry = -1;
    ngPppLinkProgress(netp, 1);
    return 0;
}
