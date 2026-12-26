/* NexGen (0xcd5a0): ngSoSend, waits for buffer space and gives the data to the protocol. */
typedef struct NGiovec {
    void *iov_base;
    int iov_len;
} NGiovec;

typedef struct NGproto {
    int pad[3];
    int pr_flags;
    int pad1[7];
    int (*pr_user_req)(void *, int, NGiovec *, int, void *);
} NGproto;

typedef struct NGsock {
    int pad0[4];
    int so_state;
    int pad1[10];
    int so_error;
    int pad2[9];
    int so_snd_cc;
    int so_snd_hiwat;
    int so_snd_lowat;
    int so_snd_timeo;
    NGproto *so_proto;
} NGsock;

unsigned long ngOSClockGetTime(void);
void ngYield(void);

int ngSoSend(NGsock *so, NGiovec *iov, int iovcnt, int flags, void *addr)
{
    int i;
    int err;
    int len;
    unsigned long deadline;
    unsigned long (*now)(void);

    len = 0;
    for (i = 0; i < iovcnt; i++) {
        len += iov[i].iov_len;
    }
    if (so->so_state & 8) {
        err = -59;
        goto done;
    }
    if (so->so_error) {
        err = so->so_error;
        goto done;
    }
    if (len > so->so_snd_hiwat) {
        if (so->so_proto->pr_flags & 1) {
            err = -33;
            goto done;
        }
        len = so->so_snd_hiwat;
    }
    if (len > so->so_snd_hiwat - so->so_snd_cc) {
        if ((flags & 1) || (so->so_state & 2)) {
            err = -6;
            goto done;
        }
        now = ngOSClockGetTime;
        if (so->so_snd_timeo) {
            deadline = so->so_snd_timeo + now();
        }
        while (!so->so_error && !(so->so_state & 8) &&
               (so->so_snd_cc > so->so_snd_lowat || len > so->so_snd_hiwat - so->so_snd_cc)) {
            if (so->so_snd_timeo && (long)(now() - deadline) > 0) {
                err = -6;
                goto done;
            }
            ngYield();
        }
    }
    if (so->so_state & 8) {
        err = -59;
    } else if (so->so_error) {
        err = so->so_error;
    } else {
        err = so->so_proto->pr_user_req(so, 10, iov, iovcnt, addr);
    }
done:
    return err;
}
