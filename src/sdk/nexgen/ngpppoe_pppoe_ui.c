typedef struct NGpppif {
    int pad0[3];
    int if_flags;
    int pad1[109];
    unsigned long modem_state;
} NGpppif;

typedef struct NGdev {
    struct NGdev *next;
    int pad[3];
    int type;
    int pad1;
    int (*ioctl)(int, int, void *);
} NGdev;

extern NGdev *ngProtoList;
extern unsigned long ngOS_clock_freq;
void ngPppoeLinkProgress(NGpppif *, int);
unsigned long ngOSClockGetTime(void);
void ngYield(void);

static int ngPppoeCheckIf(NGpppif *netp)
{
    NGdev *dev;
    int err;

    dev = ngProtoList;
    while (dev->type != 10) {
        dev = dev->next;
        if (!dev) {
            return -58;
        }
    }
    err = dev->ioctl(0, 865, &netp);
    if (err == 1) {
        return 0;
    }
    return -26;
}

int ngPppoeStart(NGpppif *netp)
{
    int err;

    if (!(netp->if_flags & 0x40)) {
        return -2;
    }
    if ((err = ngPppoeCheckIf(netp)) != 0) {
        return err;
    }
    if (!(netp->modem_state & 1)) {
        return -57;
    }
    ngPppoeLinkProgress(netp, 2);
    return 0;
}

int ngPppoeStop(NGpppif *netp)
{
    int err;

    if (!(netp->if_flags & 0x40)) {
        return -2;
    }
    if ((err = ngPppoeCheckIf(netp)) != 0) {
        return err;
    }
    if (!(netp->modem_state & 0x8000) && !(netp->modem_state & 0x10)) {
        return -57;
    }
    ngPppoeLinkProgress(netp, 32);
    return 0;
}

int ngPppoeWaitState(NGpppif *netp, unsigned long okmask, unsigned long errmask, unsigned long timeout)
{
    unsigned long tmo;
    unsigned long start;
    unsigned long st;

    tmo = ngOS_clock_freq * (timeout / 1000);
    start = ngOSClockGetTime();
    while (tmo == 0 || ngOSClockGetTime() - start < tmo) {
        ngYield();
        st = netp->modem_state;
        if (st & okmask) {
            return 0;
        }
        if (st & errmask) {
            return -12;
        }
    }
    return -68;
}

unsigned long ngPppoeGetState(NGpppif *netp)
{
    int err;

    if ((err = ngPppoeCheckIf(netp)) != 0) {
        return err;
    }
    ngYield();
    err = netp->modem_state;
    return err;
}
