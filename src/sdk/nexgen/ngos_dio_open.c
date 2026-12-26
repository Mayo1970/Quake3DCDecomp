typedef struct NGdev NGdev;
typedef struct NGdrv NGdrv;

struct NGdrv {
    int pad0[19];
    int (*ioctl)(NGdrv *drv, int set, int opt, int *val);
    int pad80[24];
    NGdev *devs;
};

struct NGdev {
    NGdev *next;
    NGdev **prev;
    int pad8;
    NGdrv *drv;
    int flags;
};

extern NGdev *ngDevcbAlloc(void);

int ngIofDevOpen(NGdev **pdev, NGdrv *drv, int c, int d, int flags)
{
    register NGdev *dev;
    int v;
    int fl;

    (void)c;
    (void)d;
    fl = flags;
    dev = ngDevcbAlloc();
    if (!dev) {
        return -31;
    }
    dev->drv = drv;
    dev->flags = fl & 4;
    dev->next = drv->devs;
    dev->prev = &drv->devs;
    drv->devs->prev = &dev->next;
    drv->devs = dev;
    drv->ioctl(drv, 0, 2, &v);
    if (!(v & 1)) {
        v |= 1;
        drv->ioctl(drv, 1, 2, &v);
    }
    *pdev = dev;
    return 0;
}
