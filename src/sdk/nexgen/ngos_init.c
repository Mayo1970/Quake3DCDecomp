/* NexGen start: reads the config tags, builds the buffer and socket pools, starts the interfaces. */
#define strcpy _builtin_strcpy
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
void *memset(void *, int, unsigned long);
void ngOSInit(void);

typedef struct NGcfg {
    int tag;
    long val;
} NGcfg;

typedef struct NGqent {
    struct NGqent *prev;
    struct NGqent *next;
    int type;
} NGqent;

typedef struct NGso {
    NGqent q;
    int pad[34];
} NGso;

typedef struct NGrw {
    NGqent q;
    int pad[7];
} NGrw;

typedef struct NGqueue {
    NGqent *head;
    NGqent *tail;
    int count;
    int max;
} NGqueue;

typedef struct NGdrv {
    struct NGdrv *next;
    int pad[4];
    void (*init)(void);
    void (*cntl)(int, int, int *);
} NGdrv;

typedef struct NGifdesc {
    int netd_name;
    int netd_type;
    int netd_flags;
    int netd_mtu;
    int netd_bps;
    void (*init)(void *);
    long netd_open_f;
    int netd_close_f;
    int netd_output_f;
    int netd_start_f;
    long netd_cntl_f;
} NGifdesc;

typedef struct NGlist {
    void *head;
    void *tail;
} NGlist;

typedef struct NGifnet {
    struct NGifnet *next;
    int pad0;
    unsigned long if_type;
    int if_flags;
    int pad1[8];
    int if_drvname;
    int if_mtu;
    int if_bps;
    int if_outq_head;
    int if_outq_tail;
    int if_outq_count;
    int if_outq_max;
    int (*start)(struct NGifnet *);
    int if_close_f;
    int if_output_f;
    int if_start_f;
    void (*cntl)(struct NGifnet *, int, int, int *);
    int pad2[11];
    NGlist list;
    int pad3[4];
} NGifnet;

typedef struct NGdevdesc {
    int devd_name;
    int devd_type;
    int devd_flags;
    void (*init)(void *);
    long devd_open_f;
    int devd_close_f;
    long devd_cntl_f;
    int devd_updown_f;
    int devd_sbaud_f;
    int devd_sdata_f;
    int devd_smodem_f;
    int devd_gmodem_f;
    int devd_ibuffer_f;
    int devd_obuffer_f;
} NGdevdesc;

typedef struct NGdev {
    struct NGdev *next;
    int pad0;
    int dev_type;
    int dev_flags;
    int pad1;
    int dev_iflags;
    int dev_oflags;
    int pad2;
    int dev_bps;
    int dev_devname;
    int pad3[7];
    int (*start)(struct NGdev *);
    int dev_close_f;
    void (*cntl)(struct NGdev *, int, int, int *);
    int dev_updown_f;
    int dev_sbaud_f;
    int dev_sdata_f;
    int dev_smodem_f;
    int dev_gmodem_f;
    int dev_ibuffer_f;
    int dev_obuffer_f;
    int pad4[17];
    NGlist list;
} NGdev;

typedef struct NGdevtab {
    NGdev *devs;
    NGqent *head;
    NGqent *tail;
    int count;
    int max;
} NGdevtab;

typedef struct NGtimers {
    int head;
    int tail;
    int count;
    int max;
} NGtimers;

extern char ngVer_str[];
const char nexgenVerOsBuild[] = "\nNexGenOS Ver.1.2 Build:Oct 12 2000 18:33:18\n";
char *ngVer_copyright = "Copyright (c) 2000 WWW.NexGen-Software.fr";
char *ngVer_NGOS = "NexGenOS v1.2";
unsigned long ngOS_clock_freq = 0;
extern NGdevtab ngDevioData;
extern NGqueue ngBuf_freeq;
extern NGdrv *ngProtoList;
extern NGifnet *ngIfList;
extern int ngFd_table[32];
extern int ngGlobalErrno;
extern int ngBuf_free_f;
extern int ngBuf_free_buf_f;
extern unsigned long ngBufDataOffset;
extern unsigned long ngBufDataMax;
extern void *ngBuf_pool;
extern int nexgenBufPoolAllocArg;
extern NGqueue ngSock_freeq;
extern unsigned long nexgenTimerInterval;
extern NGtimers ngBuf_inputq;

int ngInit(NGcfg *cfg)
{
    NGifnet *ifp;
    NGdev *dev;
    NGifdesc *ifd;
    NGdevdesc *dd;
    int i;
    NGrw *raw;
    NGso *socks;
    int nbufs;
    unsigned long bufsize;
    int err;
    NGdrv *drv;
    int nraw;
    int nsocks;
    void *(*balloc)(unsigned long, int *);
    NGdev *lastdev;
    void *(*balloc1)(unsigned long);
    NGifnet *lastif;
    NGdrv *lastdrv;
    unsigned long bufmem;
    int more;
    int ntimers;
    unsigned long tick;
    unsigned char *b;

    strcpy(ngVer_str, ngVer_NGOS);
    strcat(ngVer_str, ", ");
    strcat(ngVer_str, ngVer_copyright);
    ngOSInit();
    if (!cfg) {
        return -1;
    }
    err = 0;
    ntimers = 4;
    nbufs = 0;
    bufmem = 0;
    bufsize = 0;
    balloc = 0;
    balloc1 = 0;
    nsocks = 0;
    socks = 0;
    nraw = 0;
    raw = 0;
    ngProtoList = 0;
    ngIfList = 0;
    ngDevioData.devs = 0;
    for (i = 0; i < 32; i++) {
        ngFd_table[i] = 0;
    }
    ngGlobalErrno = 0;
    ngBuf_free_f = 0;
    ngBuf_free_buf_f = 0;
    drv = 0;
    lastdrv = 0;
    ifp = 0;
    lastif = ifp;
    dev = 0;
    lastdev = dev;
    more = 1;
    while (more) {
        switch (cfg->tag) {
        case 0xffff:
            more = 0;
            break;
        case 0xff00:
            break;
        case 0xfe00:
            nbufs = cfg->val;
            break;
        case 0xfe01:
        case 0xfe02:
            if (cfg->tag == 0xfe01) {
                bufmem = cfg->val;
            } else {
                bufsize = cfg->val;
            }
            if (bufmem && bufsize) {
                ngBufDataOffset = (bufmem + 39) & ~3;
                bufsize = (ngBufDataOffset + bufsize + 3) & ~3;
                ngBufDataMax = bufsize - ngBufDataOffset;
            }
            break;
        case 0xfe03:
            balloc = (void *(*)(unsigned long, int *))cfg->val;
            break;
        case 0xfe15:
            balloc1 = (void *(*)(unsigned long))cfg->val;
            break;
        case 0xfe21:
            ngBuf_free_f = cfg->val;
            break;
        case 0xfe22:
            ngBuf_free_buf_f = cfg->val;
            break;
        case 0xfe04:
            ntimers = cfg->val;
            break;
        case 0xfe05:
            nsocks = cfg->val;
            break;
        case 0xfe06:
            socks = (NGso *)cfg->val;
            break;
        case 0xfe09:
            ngOS_clock_freq = cfg->val;
            break;
        case 0xfe12:
            nraw = cfg->val;
            break;
        case 0xfe13:
            raw = (NGrw *)cfg->val;
            break;
        case 0xff01:
            drv = (NGdrv *)cfg->val;
            ifp = 0;
            dev = 0;
            if (lastdrv) {
                lastdrv->next = drv;
            } else {
                ngProtoList = drv;
            }
            lastdrv = drv;
            if (drv->init) {
                drv->init();
            }
            break;
        case 0xff02:
        case 0xff05:
            drv = 0;
            ifp = (NGifnet *)cfg->val;
            cfg++;
            dev = 0;
            if (cfg->tag != 0xff04) {
                ifp = 0;
                cfg--;
                break;
            }
            ifd = (NGifdesc *)cfg->val;
            memset(ifp, 0, sizeof(NGifnet));
            ifp->if_type = ifd->netd_type;
            ifp->if_flags = ifd->netd_flags;
            ifp->if_mtu = ifd->netd_mtu;
            ifp->if_bps = ifd->netd_bps;
            ifp->if_drvname = ifd->netd_name;
            ifp->start = (int (*)(NGifnet *))ifd->netd_open_f;
            ifp->if_close_f = ifd->netd_close_f;
            ifp->if_output_f = ifd->netd_output_f;
            ifp->if_start_f = ifd->netd_start_f;
            ifp->cntl = (void (*)(NGifnet *, int, int, int *))ifd->netd_cntl_f;
            ifp->if_outq_head = 0;
            ifp->if_outq_tail = 0;
            ifp->if_outq_count = 0;
            ifp->if_outq_max = 4;
            ifp->list.head = &ifp->list;
            ifp->list.tail = &ifp->list;
            if (ifd->init) {
                ifd->init(ifp);
            }
            if (lastif) {
                lastif->next = ifp;
            } else {
                ngIfList = ifp;
            }
            lastif = ifp;
            if (cfg[-1].tag == 0xff02) {
                ifp->if_type |= 0x8000;
            }
            break;
        case 0xff03:
            drv = 0;
            dev = (NGdev *)cfg->val;
            cfg++;
            ifp = 0;
            if (cfg->tag != 0xff04) {
                dev = 0;
                cfg--;
                break;
            }
            dd = (NGdevdesc *)cfg->val;
            memset(dev, 0, sizeof(NGdev));
            dev->dev_type = dd->devd_type;
            dev->dev_flags = dd->devd_flags;
            dev->dev_devname = dd->devd_name;
            dev->start = (int (*)(NGdev *))dd->devd_open_f;
            dev->dev_close_f = dd->devd_close_f;
            dev->cntl = (void (*)(NGdev *, int, int, int *))dd->devd_cntl_f;
            dev->dev_updown_f = dd->devd_updown_f;
            dev->dev_sbaud_f = dd->devd_sbaud_f;
            dev->dev_sdata_f = dd->devd_sdata_f;
            dev->dev_smodem_f = dd->devd_smodem_f;
            dev->dev_gmodem_f = dd->devd_gmodem_f;
            dev->dev_ibuffer_f = dd->devd_ibuffer_f;
            dev->dev_obuffer_f = dd->devd_obuffer_f;
            dev->dev_iflags = 2;
            dev->dev_oflags = 2;
            dev->dev_bps = 9600;
            dev->list.head = &dev->list;
            dev->list.tail = &dev->list;
            if (dd->init) {
                dd->init(dev);
            }
            if (lastdev) {
                lastdev->next = dev;
            } else {
                ngDevioData.devs = dev;
            }
            lastdev = dev;
            break;
        default:
            if (ifp) {
                ifp->cntl(ifp, 1, cfg->tag, (int *)&cfg->val);
            } else if (dev) {
                dev->cntl(dev, 1, cfg->tag, (int *)&cfg->val);
            } else if (drv) {
                drv->cntl(1, cfg->tag, (int *)&cfg->val);
            }
            break;
        }
        cfg++;
    }
    if (nbufs > 0) {
        if ((balloc || balloc1) && bufmem && bufsize) {
            ngBuf_freeq.head = 0;
            ngBuf_freeq.tail = 0;
            ngBuf_freeq.count = 0;
            ngBuf_freeq.max = nbufs;
            if (balloc) {
                b = ngBuf_pool = balloc(nbufs * bufsize, &nexgenBufPoolAllocArg);
                if (b) {
                    for (i = 0; i < nbufs; i++) {
                        ((NGqent *)b)->prev = (NGqent *)b;
                        ((NGqent *)b)->next = 0;
                        ((NGqent *)b)->prev = ngBuf_freeq.tail;
                        if (ngBuf_freeq.tail) {
                            ngBuf_freeq.tail->next = (NGqent *)b;
                            ngBuf_freeq.tail = (NGqent *)b;
                        } else {
                            ngBuf_freeq.head = (NGqent *)b;
                            ngBuf_freeq.tail = (NGqent *)b;
                        }
                        ngBuf_freeq.count++;
                        b += bufsize;
                    }
                } else {
                    err = 1;
                }
            } else {
                for (i = 0; i < nbufs; i++) {
                    b = balloc1(bufsize);
                    if (b) {
                        ((NGqent *)b)->prev = (NGqent *)b;
                        ((NGqent *)b)->next = 0;
                        ((NGqent *)b)->prev = ngBuf_freeq.tail;
                        if (ngBuf_freeq.tail) {
                            ngBuf_freeq.tail->next = (NGqent *)b;
                            ngBuf_freeq.tail = (NGqent *)b;
                        } else {
                            ngBuf_freeq.head = (NGqent *)b;
                            ngBuf_freeq.tail = (NGqent *)b;
                        }
                        ngBuf_freeq.count++;
                    } else {
                        err |= 1;
                    }
                }
            }
        } else {
            err = 2;
        }
    } else {
        ngBuf_freeq.head = 0;
        ngBuf_freeq.tail = 0;
        ngBuf_freeq.count = 0;
        ngBuf_freeq.max = 0;
    }
    if (nsocks > 0) {
        if (socks) {
            ngSock_freeq.head = 0;
            ngSock_freeq.tail = 0;
            ngSock_freeq.count = 0;
            ngSock_freeq.max = nsocks;
            memset(socks, 0, nsocks * sizeof(NGso));
            for (i = 0; i < nsocks; i++) {
                ((NGqent *)socks)->type = 1;
                ((NGqent *)socks)->next = 0;
                ((NGqent *)socks)->prev = ngSock_freeq.tail;
                if (ngSock_freeq.tail) {
                    ngSock_freeq.tail->next = (NGqent *)socks;
                    ngSock_freeq.tail = (NGqent *)socks;
                } else {
                    ngSock_freeq.head = (NGqent *)socks;
                    ngSock_freeq.tail = (NGqent *)socks;
                }
                ngSock_freeq.count++;
                socks++;
            }
        } else {
            err |= 4;
        }
    } else {
        ngSock_freeq.head = 0;
        ngSock_freeq.tail = 0;
        ngSock_freeq.count = 0;
        ngSock_freeq.max = 0;
    }
    if (nraw > 0) {
        if (raw) {
            ngDevioData.head = 0;
            ngDevioData.tail = 0;
            ngDevioData.count = 0;
            ngDevioData.max = nraw;
            memset(raw, 0, nraw * sizeof(NGrw));
            for (i = 0; i < nraw; i++) {
                ((NGqent *)raw)->type = 2;
                ((NGqent *)raw)->next = 0;
                ((NGqent *)raw)->prev = ngDevioData.tail;
                if (ngDevioData.tail) {
                    ngDevioData.tail->next = (NGqent *)raw;
                    ngDevioData.tail = (NGqent *)raw;
                } else {
                    ngDevioData.head = (NGqent *)raw;
                    ngDevioData.tail = (NGqent *)raw;
                }
                ngDevioData.count++;
                raw++;
            }
        } else {
            err |= 8;
        }
    } else {
        ngDevioData.head = 0;
        ngDevioData.tail = 0;
        ngDevioData.count = 0;
        ngDevioData.max = 0;
    }
    tick = ngOS_clock_freq;
    if (!tick) {
        err |= 16;
    }
    if (err) {
        return err;
    }
    nexgenTimerInterval = tick / 5;
    for (i = 0; i < 32; i++) {
        ngFd_table[i] = 0;
    }
    ngBuf_inputq.head = 0;
    ngBuf_inputq.tail = 0;
    ngBuf_inputq.count = 0;
    ngBuf_inputq.max = ntimers;
    for (dev = ngDevioData.devs; dev; dev = dev->next) {
        if (dev->start(dev)) {
            return 256;
        }
    }
    for (ifp = ngIfList; ifp; ifp = ifp->next) {
        if (ifp->if_type & 0x8000) {
            ifp->if_type &= ~0x8000;
            if (ifp->start(ifp)) {
                return 512;
            }
        }
    }
    return 0;
}
