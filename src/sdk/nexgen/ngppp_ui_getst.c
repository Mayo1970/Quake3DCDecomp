typedef struct NGpppif {
    int pad0[2];
    int if_type;
    int if_flags;
    int pad1[37];
    int state;
} NGpppif;

int ngOSIntrCtl(int);
void ngYield(void);

int ngPppGetState(NGpppif *netp)
{
    int s;
    if (netp->if_type != 3) {
        return -26;
    }
    s = ngOSIntrCtl(0x1001);
    if (netp->if_flags & 1) {
        ngOSIntrCtl(s);
        return 0x100;
    }
    ngOSIntrCtl(s);
    ngYield();
    return netp->state;
}
