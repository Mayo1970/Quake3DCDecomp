/* NexGen serial device option get and set. */
typedef struct NGifnet NGifnet;
typedef int (*NGiffn)(NGifnet *ifp);

struct NGifnet {
    int pad0;
    int dev_name;
    int pad8;
    int flags;
    int dev_cflags;
    int dev_iflags;
    int dev_oflags;
    int pad28;
    int dev_bps;
    int pad36;
    int dev_devirno;
    int dev_devport;
    int dev_devbase;
    int dev_devclk;
    int dev_spec1;
    int dev_spec2;
    int pad64[4];
    NGiffn dev_updown_f;
    NGiffn dev_sbaud_f;
    NGiffn dev_sdata_f;
    NGiffn dev_smodem_f;
    NGiffn dev_gmodem_f;
    NGiffn dev_ibuffer_f;
    NGiffn dev_obuffer_f;
    int pad108;
    int dev_ibuf_ptr;
    volatile int dev_ibuf_len;
    int dev_ibuf_cc;
    int dev_ibuf_ptr_r;
    int dev_ibuf_ptr_w;
    int dev_obuf_ptr;
    int dev_obuf_len;
    int dev_obuf_cc;
    int dev_obuf_ptr_r;
    int dev_obuf_ptr_w;
    int dev_ibuflo;
    int dev_ibufhi;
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
            ifp->dev_name = *val;
            break;
        case 3:
            ifp->dev_devirno = *val;
            break;
        case 4:
            ifp->dev_devport = *val;
            break;
        case 13:
            ifp->dev_devclk = *val;
            break;
        case 5:
            ifp->dev_devbase = *val;
            break;
        case 6:
            ifp->dev_spec1 = *val;
            break;
        case 7:
            ifp->dev_spec2 = *val;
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
                ifp->dev_updown_f(ifp);
                s = ngOSIntrCtl(0x1001);
                if (!(ifp->flags & 1)) if (!(ifp->dev_cflags & 0x2000)) {
                    ifp->dev_cflags = ifp->dev_cflags & ~6;
                    ngOSIntrCtl(s);
                    ifp->dev_smodem_f(ifp);
                    break;
                }
            }
            ngOSIntrCtl(s);
            break;
        case 9: {
                int chg;

                s = ngOSIntrCtl(0x1001);
                chg = ifp->dev_cflags;
                ifp->dev_cflags = (ifp->dev_cflags & 0x78) | (*val & ~0x78);
                chg ^= ifp->dev_cflags;
                ngOSIntrCtl(s);
                if (up) {
                    if (chg & 0x1f80) {
                        ifp->dev_sdata_f(ifp);
                    }
                    if (!(chg & 6)) {
                        break;
                    }
                    ifp->dev_smodem_f(ifp);
                }
                break;
            }
        case 12:
            ifp->dev_bps = *val;
            if (up) {
                ifp->dev_sbaud_f(ifp);
            }
            break;
        case 10: {
                int chg;

                s = ngOSIntrCtl(0x1001);
                chg = ifp->dev_iflags;
                ifp->dev_iflags = *val;
                chg ^= ifp->dev_iflags;
                if (chg & 8) {
                    if (ifp->dev_iflags & 8) {
                        ifp->dev_cflags &= ~4;
                    } else {
                        ifp->dev_cflags |= 4;
                    }
                    if (ifp->flags & 0x40) {
                        ngOSIntrCtl(s);
                        ifp->dev_smodem_f(ifp);
                        break;
                    }
                }
                ngOSIntrCtl(s);
                break;
            }
        case 11: {
                int chg;

                s = ngOSIntrCtl(0x1001);
                chg = ifp->dev_oflags;
                ifp->dev_oflags = *val;
                chg ^= ifp->dev_oflags;
                if (up && (((chg & 8) && !(ifp->dev_oflags & 8)) ||
                ((chg & 2) && !(ifp->dev_oflags & 2)))) {
                    ngOSIntrCtl(s);
                    ifp->dev_obuffer_f(ifp);
                    break;
                }
                ngOSIntrCtl(s);
                break;
            }
        case 16:
            ifp->dev_ibuf_ptr = *val;
            break;
        case 17:
            ifp->dev_ibuf_len = *val;
            ifp->dev_ibuf_cc = 0;
            ifp->dev_ibuf_ptr_r = 0;
            ifp->dev_ibuf_ptr_w = 0;
            ifp->dev_ibuflo = 16;
            ifp->dev_ibufhi = ifp->dev_ibuf_len - 16;
            break;
        case 18:
            ifp->dev_obuf_ptr = *val;
            break;
        case 19:
            ifp->dev_obuf_len = *val;
            ifp->dev_obuf_cc = 0;
            ifp->dev_obuf_ptr_r = 0;
            ifp->dev_obuf_ptr_w = 0;
            break;
        case 24:
            if (!up) {
                break;
            }
            s = ngOSIntrCtl(0x1001);
            if (ifp->dev_ibuf_cc <= ifp->dev_ibuflo && (ifp->dev_iflags & 10) == 10) {
                ifp->dev_iflags &= ~8;
                ifp->dev_cflags &= ~4;
                ngOSIntrCtl(s);
                ifp->dev_smodem_f(ifp);
            } else {
                ngOSIntrCtl(s);
            }
            ifp->dev_ibuffer_f(ifp);
            break;
        case 33:
            if (!up) {
                break;
            }
            ifp->dev_obuffer_f(ifp);
            break;
        default:
            return -26;
        }
    } else if (cmd == 0) {
        switch (opt) {
        case 1:
            *val = ifp->dev_name;
            break;
        case 2:
            *val = ifp->flags;
            break;
        case 9:
            if (up && ifp->dev_gmodem_f) {
                ifp->dev_gmodem_f(ifp);
            }
            s = ngOSIntrCtl(0x1001);
            *val = ifp->dev_cflags;
            ngOSIntrCtl(s);
            break;
        case 10:
            s = ngOSIntrCtl(0x1001);
            *val = ifp->dev_iflags;
            ngOSIntrCtl(s);
            break;
        case 11:
            s = ngOSIntrCtl(0x1001);
            *val = ifp->dev_oflags;
            ngOSIntrCtl(s);
            break;
        case 12:
            *val = ifp->dev_bps;
            break;
        default:
            return -26;
        }
    } else {
        return -26;
    }
    return 0;
}
