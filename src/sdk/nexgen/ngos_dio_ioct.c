/* NexGen (0xc207c): ngIofDevIoctl, the serial device ioctl. */
typedef struct NGdrv NGdrv;

struct NGdrv {
    int pad0[19];
    int (*ioctl)(NGdrv *drv, int set, int opt, int *val);
    int pad80[10];
    int f120;
    int pad124[3];
    int f136;
    int f140;
};

typedef struct {
    int pad0[3];
    NGdrv *drv;
    int f16;
    int pad20;
    int f24;
    int f28;
} NGdev;

extern unsigned long ngOS_clock_freq;
extern int ngOSIntrCtl(int level);

/* SHC keeps drv on the stack only when it is assigned inside the call. C leaves that order undefined, so the
   host build assigns drv first. */
#ifdef __GNUC__
#define DRV_IOCTL(set, opt) (drv = dev->drv, drv->ioctl(drv, set, opt, val))
#else
#define DRV_IOCTL(set, opt) (drv = dev->drv)->ioctl(drv, set, opt, val)
#endif

int ngIofDevIoctl(register NGdev *dev, int cmd, int opt, int *val, int *len)
{
    int s;
    NGdrv *drv;
    long a;
    int b;
    switch (cmd) {
    case 256:
        if (*len != 4) {
            return -26;
        }
        switch (opt) {
        default:
            return -26;
        case 3:
            *val = dev->f16;
            break;
        case 5:
            *val = 0;
            s = ngOSIntrCtl(0x1001);
            a = dev->drv->f120;
            b = dev->drv->f140;
            ngOSIntrCtl(s);
            if (a >= dev->f24) {
                *val |= 1;
            }
            b = dev->drv->f136 - b;
            if (b >= 16) {
                *val |= 2;
            }
            break;
        case 6:
            s = ngOSIntrCtl(0x1001);
            a = dev->drv->f120;
            ngOSIntrCtl(s);
            *val = (int)a;
            break;
        case 4:
            dev->f16 = *val & 4;
            break;
        }
        break;
    case 257:
        if (opt == 11 || opt == 12 || opt == 3 || opt == 4) {
        }
        if (*len != 4) {
            return -26;
        }
        switch (opt) {
        case 2:
            *val = dev->f24;
            break;
        case 4:
            *val = dev->f28 * 1000 / ngOS_clock_freq;
            break;
        case 6:
            return DRV_IOCTL(0, 10);
        case 8:
            return DRV_IOCTL(0, 11);
        case 10:
            return DRV_IOCTL(0, 9);
        case 12:
            return DRV_IOCTL(0, 12);
        case 1:
            dev->f24 = *val;
            break;
        case 3:
            dev->f28 = *val * ngOS_clock_freq / 1000;
            break;
        case 5:
            return DRV_IOCTL(1, 10);
        case 7:
            return DRV_IOCTL(1, 11);
        case 9:
            return DRV_IOCTL(1, 9);
        case 11:
            return DRV_IOCTL(1, 12);
        default:
            return -26;
        }
        break;
    default:
        return -26;
    }
    return 0;
}
