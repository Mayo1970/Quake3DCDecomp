/* NexGen serial device option get and set. */
typedef struct NGifnet NGifnet;
typedef int (*NGiffn)(NGifnet *ifp);

struct NGifnet {
    int pad0;
    int f4;
    int pad8;
    int flags;
    int f16;
    int f20;
    int f24;
    int pad28;
    int f32;
    int pad36;
    int f40;
    int f44;
    int f48;
    int f52;
    int f56;
    int f60;
    int pad64[4];
    NGiffn fn80;
    NGiffn fn84;
    NGiffn fn88;
    NGiffn fn92;
    NGiffn fn96;
    NGiffn fn100;
    NGiffn fn104;
    int pad108;
    int f112;
    volatile int f116;
    int f120;
    int f124;
    int f128;
    int f132;
    int f136;
    int f140;
    int f144;
    int f148;
    int f152;
    int f156;
};

extern int ngOSIntrCtl(int level);

int ngDevCntl(NGifnet *ifp, int cmd, int opt, int *val)
{
    int s;
    int up;
    int old;

    s = ngOSIntrCtl(0x1001);
    up = ifp->flags & 0x40;
    ngOSIntrCtl(s);
    if (cmd == 1) {
        switch (opt) {
        case 1:
            ifp->f4 = *val;
            break;
        case 3:
            ifp->f40 = *val;
            break;
        case 4:
            ifp->f44 = *val;
            break;
        case 13:
            ifp->f52 = *val;
            break;
        case 5:
            ifp->f48 = *val;
            break;
        case 6:
            ifp->f56 = *val;
            break;
        case 7:
            ifp->f60 = *val;
            break;
        case 2:
            if (!up && (*val & 1)) {
                return -26;
            }
            s = ngOSIntrCtl(0x1001);
            old = ifp->flags;
            ifp->flags = (ifp->flags & ~5) | (*val & 5);
            if ((old ^ ifp->flags) & 1) {
                ngOSIntrCtl(s);
                ifp->fn80(ifp);
                s = ngOSIntrCtl(0x1001);
                if (!(ifp->flags & 1)) if (!(ifp->f16 & 0x2000)) {
                    ifp->f16 = ifp->f16 & ~6;
                    ngOSIntrCtl(s);
                    ifp->fn92(ifp);
                    break;
                }
            }
            ngOSIntrCtl(s);
            break;
        case 9: {
                int chg;

                s = ngOSIntrCtl(0x1001);
                chg = ifp->f16;
                ifp->f16 = (ifp->f16 & 0x78) | (*val & ~0x78);
                chg ^= ifp->f16;
                ngOSIntrCtl(s);
                if (up) {
                    if (chg & 0x1f80) {
                        ifp->fn88(ifp);
                    }
                    if (!(chg & 6)) {
                        break;
                    }
                    ifp->fn92(ifp);
                }
                break;
            }
        case 12:
            ifp->f32 = *val;
            if (up) {
                ifp->fn84(ifp);
            }
            break;
        case 10: {
                int chg;

                s = ngOSIntrCtl(0x1001);
                chg = ifp->f20;
                ifp->f20 = *val;
                chg ^= ifp->f20;
                if (chg & 8) {
                    if (ifp->f20 & 8) {
                        ifp->f16 &= ~4;
                    } else {
                        ifp->f16 |= 4;
                    }
                    if (ifp->flags & 0x40) {
                        ngOSIntrCtl(s);
                        ifp->fn92(ifp);
                        break;
                    }
                }
                ngOSIntrCtl(s);
                break;
            }
        case 11: {
                int chg;

                s = ngOSIntrCtl(0x1001);
                chg = ifp->f24;
                ifp->f24 = *val;
                chg ^= ifp->f24;
                if (up && (((chg & 8) && !(ifp->f24 & 8)) ||
                ((chg & 2) && !(ifp->f24 & 2)))) {
                    ngOSIntrCtl(s);
                    ifp->fn104(ifp);
                    break;
                }
                ngOSIntrCtl(s);
                break;
            }
        case 16:
            ifp->f112 = *val;
            break;
        case 17:
            ifp->f116 = *val;
            ifp->f120 = 0;
            ifp->f124 = 0;
            ifp->f128 = 0;
            ifp->f152 = 16;
            ifp->f156 = ifp->f116 - 16;
            break;
        case 18:
            ifp->f132 = *val;
            break;
        case 19:
            ifp->f136 = *val;
            ifp->f140 = 0;
            ifp->f144 = 0;
            ifp->f148 = 0;
            break;
        case 24:
            if (!up) {
                break;
            }
            s = ngOSIntrCtl(0x1001);
            if (ifp->f120 <= ifp->f152 && (ifp->f20 & 10) == 10) {
                ifp->f20 &= ~8;
                ifp->f16 &= ~4;
                ngOSIntrCtl(s);
                ifp->fn92(ifp);
            } else {
                ngOSIntrCtl(s);
            }
            ifp->fn100(ifp);
            break;
        case 33:
            if (!up) {
                break;
            }
            ifp->fn104(ifp);
            break;
        default:
            return -26;
        }
    } else if (cmd == 0) {
        switch (opt) {
        case 1:
            *val = ifp->f4;
            break;
        case 2:
            *val = ifp->flags;
            break;
        case 9:
            if (up && ifp->fn96) {
                ifp->fn96(ifp);
            }
            s = ngOSIntrCtl(0x1001);
            *val = ifp->f16;
            ngOSIntrCtl(s);
            break;
        case 10:
            s = ngOSIntrCtl(0x1001);
            *val = ifp->f20;
            ngOSIntrCtl(s);
            break;
        case 11:
            s = ngOSIntrCtl(0x1001);
            *val = ifp->f24;
            ngOSIntrCtl(s);
            break;
        case 12:
            *val = ifp->f32;
            break;
        default:
            return -26;
        }
    } else {
        return -26;
    }
    return 0;
}
