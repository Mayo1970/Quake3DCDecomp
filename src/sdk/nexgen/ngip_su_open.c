typedef struct NGsock NGsock;

typedef struct {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned long addr;
} NGsaddr;

typedef struct NGsreq {
    int type;
    int proto;
    int arg;
    int flags;
    NGsaddr local;
    NGsaddr remote;
    int options;
    int sc_timeo;
    int sc_backlog;
    int sc_linger;
    int sc_rcv_buf;
    int sc_snd_buf;
    int sc_rcv_lowat;
    int sc_snd_lowat;
    unsigned long sc_rcv_timeo_ms;
    unsigned long sc_snd_timeo_ms;
} NGsreq;

typedef struct NGproto {
    struct NGproto *next;
    int pad4;
    int proto;
    int flags;
    int pad16[7];
    int (*usrreq)(NGsock *so, int req, void *m, void *addr, void *ctl);
} NGproto;

struct NGsock {
    int pad0[3];
    int options;
    int state;
    int pad20[2];
    int so_linger;
    int pad32[5];
    int so_aqmax;
    int so_timeo;
    int error;
    int pad64[2];
    int so_rcv_hiwat;
    int so_rcv_lowat;
    unsigned long so_rcv_timeo;
    int pad84[5];
    int so_snd_hiwat;
    int so_snd_lowat;
    unsigned long so_snd_timeo;
    NGproto *proto;
    int pad120;
    unsigned long faddr;
    int pad128;
    unsigned short fport;
};

extern NGproto *ngProtoList;
extern unsigned long ngOS_clock_freq;
extern void ngYield(void);
extern NGsock *ngSoAlloc(int a);
extern void ngSoFree(NGsock *so);

int ngSockOpen(NGsreq *req, NGsock **pso)
{
    NGproto *pr;
    NGsock *so;
    int err;
    int listen;

    if (req->type != 2) {
        return -60;
    }
    for (pr = ngProtoList; pr; pr = pr->next) {
        if (pr->proto == req->proto) {
            break;
        }
    }
    if (!pr) {
        return -60;
    }
    so = ngSoAlloc(0);
    if (!so) {
        err = -31;
        goto out;
    }
    so->proto = pr;
    err = so->proto->usrreq(so, 2, 0, (void *)(long)req->arg, 0);
        if (err) {
        goto drop;
    }
    if (req->flags & 2 || req->remote.addr == 0 || req->remote.port == 0) {
        listen = 1;
    } else {
        listen = 0;
    }
    if (req->flags & 1) {
        so->state |= 2;
    }
    so->options |= req->options;
    if (req->sc_timeo) {
        so->so_timeo = req->sc_timeo;
    }
    if (req->sc_linger) {
        so->so_linger = req->sc_linger;
    }
    if (req->sc_rcv_buf) {
        so->so_rcv_hiwat = req->sc_rcv_buf;
    }
    if (req->sc_snd_buf) {
        so->so_snd_hiwat = req->sc_snd_buf;
    }
    if (req->sc_rcv_lowat) {
        so->so_rcv_lowat = req->sc_rcv_lowat;
    }
    if (req->sc_snd_lowat) {
        so->so_snd_lowat = req->sc_snd_lowat;
    }
    so->so_rcv_timeo = req->sc_rcv_timeo_ms * ngOS_clock_freq / 1000;
    so->so_snd_timeo = req->sc_snd_timeo_ms * ngOS_clock_freq / 1000;
    if (req->local.addr || req->local.port) {
        err = so->proto->usrreq(so, 3, 0, 0, &req->local);
        if (err) {
            goto bad;
        }
    }
    if (req->remote.addr && req->remote.port) {
        err = so->proto->usrreq(so, 4, 0, 0, &req->remote);
        if (err) {
            goto bad;
        }
        if ((so->state & 0x22) == 2) {
            *pso = so;
            return -24;
        }
    }
    if (so->proto->flags & 4) {
        if (listen) {
            err = so->proto->usrreq(so, 7, 0, 0, 0);
        if (err) {
                goto bad;
            }
            so->options |= 2;
            so->so_aqmax = req->sc_backlog > 0 ? req->sc_backlog : 1;
        } else {
            while (!(so->state & 0x20) && !so->error) {
                ngYield();
            }
            if (so->error) {
                err = so->error;
                goto bad;
            }
            req->remote.family = 2;
            req->remote.len = 8;
            req->remote.addr = so->faddr;
            req->remote.port = so->fport;
        }
    }
    *pso = so;
    return 0;
bad:
    so->proto->usrreq(so, 5, 0, 0, 0);
drop:
    ngSoFree(so);
out:
    return err;
}
