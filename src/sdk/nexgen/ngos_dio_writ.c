/* NexGen (0xcd784): ngIofDevWrite, writes to the transmit ring of a serial device. */
typedef struct NGdev {
    int pad0[19];
    int (*dev_ioctl)(struct NGdev *, int, int, void *);
    int pad1[13];
    char *dev_obuf;
    int dev_osize;
    volatile int dev_ocnt;
    int pad2;
    volatile int dev_owpos;
} NGdev;

typedef struct NGdevcb {
    int pad0[3];
    NGdev *cb_dev;
    int cb_flags;
    int pad1[2];
    int cb_timeout;
} NGdevcb;

int ngOSIntrCtl(int);
int ngDevcbSleepOnOutput(NGdevcb *, int);
void *memcpy(void *, const void *, unsigned long);

/* SHC keeps dev on the stack only when it is assigned inside the expression. C leaves that order undefined, so
   the host build assigns dev first. */
#ifdef __GNUC__
#define DEV_DATA (dev = cb->cb_dev, dev->dev_obuf + dev->dev_owpos)
#define DEV_IOCTL(set, opt) (dev = cb->cb_dev, dev->dev_ioctl(dev, set, opt, 0))
#else
#define DEV_DATA (dev = cb->cb_dev)->dev_obuf + dev->dev_owpos
#define DEV_IOCTL(set, opt) (dev = cb->cb_dev)->dev_ioctl(dev, set, opt, 0)
#endif

int ngIofDevWrite(NGdevcb *cb, const char *buf, int len, int flags)
{
    NGdev *dev;
    int s;
    int min;
    int n;

    if (len == 0) {
        return 0;
    }
    if (len < 0) {
        return -26;
    }
    if (len > cb->cb_dev->dev_osize) {
        len = cb->cb_dev->dev_osize;
    }
    if ((flags & 1) || (cb->cb_flags & 4)) {
        min = 0;
    } else if ((flags & 2) || len < 16) {
        min = len;
    } else {
        min = 16;
    }
    do {
        s = ngOSIntrCtl(0x1001);
        n = cb->cb_dev->dev_ocnt;
        ngOSIntrCtl(s);
        n = cb->cb_dev->dev_osize - n;
        if (n >= min) {
            break;
        }
    } while (ngDevcbSleepOnOutput(cb, cb->cb_timeout) == 0);
    if (n > 0) {
        if (n > len) {
            n = len;
        }
        len = cb->cb_dev->dev_osize - cb->cb_dev->dev_owpos;
        if (n > len) {
            memcpy(DEV_DATA, buf, len);
            memcpy(cb->cb_dev->dev_obuf, buf + len, n - len);
        } else {
            memcpy(DEV_DATA, buf, n);
        }
        s = ngOSIntrCtl(0x1001);
        cb->cb_dev->dev_ocnt += n;
        ngOSIntrCtl(s);
        cb->cb_dev->dev_owpos += n;
        if (cb->cb_dev->dev_owpos >= cb->cb_dev->dev_osize) {
            cb->cb_dev->dev_owpos -= cb->cb_dev->dev_osize;
        }
        DEV_IOCTL(1, 33);
        return n;
    }
    return -6;
}
