/* NexGen (0xc22e8): reads from the receive ring of a serial device. */
typedef struct NGdev NGdev;
typedef struct NGdrv NGdrv;

struct NGdrv {
    int pad0[19];
    int (*ioctl)(NGdrv *drv, int set, int opt, int *val);
    int pad80[8];
    char *buf;
    int size;
    volatile int count;
    volatile int rd;
};

struct NGdev {
    NGdev *next;
    NGdev *prev;
    int pad8;
    NGdrv *drv;
    int flags;
    int pad20;
    int min;
    int timeout;
};

extern int ngOSIntrCtl(int level);
extern int ngDevcbSleepOnInput(NGdev *dev, int timeout);
extern void *memcpy(void *dst, const void *src, unsigned long n);

/* SHC keeps drv on the stack only with the assignment inside the expression that reads it. C leaves the order
   of the two undefined, so host compilers get a comma between them. */
#ifdef __GNUC__
#define DRV_DATA (drv = dev->drv, drv->buf + drv->rd)
#define DRV_IOCTL(set, opt) (drv = dev->drv, drv->ioctl(drv, set, opt, 0))
#else
#define DRV_DATA (drv = dev->drv)->buf + drv->rd
#define DRV_IOCTL(set, opt) (drv = dev->drv)->ioctl(drv, set, opt, 0)
#endif

int ngIofDevRead(NGdev *dev, char *buf, int len, int flags)
{
    NGdrv *drv;
    int min;
    int n;
    int s;
    if (len == 0) {
        return 0;
    }
    if (len < 0) {
        return -26;
    }
    if (len > dev->drv->size) {
        len = dev->drv->size;
    }
    if ((flags & 1) || (dev->flags & 4)) {
        min = 0;
    } else if ((flags & 2) || len < dev->min) {
        min = len;
    } else {
        min = dev->min;
    }
    while (1) {
        s = ngOSIntrCtl(0x1001);
        n = dev->drv->count;
        ngOSIntrCtl(s);
        if (n >= min)
            break;
        if (ngDevcbSleepOnInput(dev, dev->timeout))
            break;
    }
    if (n > 0) {
        if (n > len) {
            n = len;
        }
        len = dev->drv->size - dev->drv->rd;
        if (n > len) {
            memcpy(buf, DRV_DATA, len);
            memcpy(buf + len, dev->drv->buf, n - len);
        } else {
            memcpy(buf, DRV_DATA, n);
        }
        s = ngOSIntrCtl(0x1001);
        dev->drv->count -= n;
        ngOSIntrCtl(s);
        DRV_IOCTL(1, 24);
        dev->drv->rd += n;
        if (dev->drv->rd >= dev->drv->size) {
            dev->drv->rd -= dev->drv->size;
        }
        return n;
    }
    return -6;
}
