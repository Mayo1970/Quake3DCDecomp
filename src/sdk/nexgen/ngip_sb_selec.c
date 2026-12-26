typedef struct NGfdset {
    unsigned long fds_bits[1];
} NGfdset;

typedef struct NGtimeval {
    unsigned long tv_sec;
    unsigned long tv_usec;
} NGtimeval;

typedef struct NGproto {
    int pad[3];
    int pr_flags;
} NGproto;

typedef struct NGsock {
    int pad0[4];
    int so_state;
    int pad1[7];
    int so_oobmark;
    int pad2[2];
    int so_error;
    int so_rcv_cnt;
    int so_rcv_cc;
    int pad3;
    int so_rcv_lowat;
    int pad4[5];
    int so_snd_head;
    int so_snd_tail;
    int so_snd_lowat;
    int pad5[1];
    NGproto *so_proto;
} NGsock;

#define FD_ISSET(n, p) ((p)->fds_bits[(n) >> 5] & (1UL << ((n) & 31)))
#define FD_SET(n, p) ((p)->fds_bits[(n) >> 5] |= (1UL << ((n) & 31)))
#define FD_ZERO(p) { unsigned int i_; for (i_ = 0; i_ < sizeof(NGfdset) / sizeof(unsigned long); i_++) (p)->fds_bits[i_] = 0; }

extern int ngGlobalErrno;
extern int ngOS_clock_freq;
NGsock *ngFdGetPtr(int, int);
unsigned long ngOSClockGetTime(void);
void ngYield(void);

int selectsocket(int nfds, NGfdset *rfds, NGfdset *wfds, NGfdset *efds, NGtimeval *tv)
{
    NGfdset rset;
    NGfdset wset;
    NGfdset eset;
    unsigned long deadline;
    int nsel;
    int fd;
    int cnt;
    NGsock *so;

    for (fd = 0; fd < nfds; fd++) {
        if ((rfds && FD_ISSET(fd, rfds)) || (wfds && FD_ISSET(fd, wfds)) ||
            (efds && FD_ISSET(fd, efds))) {
            if (!ngFdGetPtr(fd, 1)) {
                goto badf;
            }
        }
    }
    if (tv) {
        deadline = ngOSClockGetTime() + tv->tv_sec * ngOS_clock_freq + tv->tv_usec * ngOS_clock_freq / 1000000;
    }
    FD_ZERO(&rset);
    FD_ZERO(&wset);
    FD_ZERO(&eset);
    for (;;) {
        nsel = 0;
        for (fd = 0; fd < nfds; fd++) {
            so = 0;
            cnt = 0;
            if (rfds && FD_ISSET(fd, rfds)) {
                if ((so = ngFdGetPtr(fd, 1)) == 0) {
                    goto badf;
                }
                if (so->so_rcv_cc >= so->so_rcv_lowat || (so->so_state & 4) ||
                    so->so_oobmark || so->so_error) {
                    FD_SET(fd, &rset);
                    cnt++;
                }
            }
            if (wfds && FD_ISSET(fd, wfds)) {
                if (!so) {
                    if ((so = ngFdGetPtr(fd, 1)) == 0) {
                        goto badf;
                    }
                }
                if ((so->so_snd_tail - so->so_snd_head >= so->so_snd_lowat &&
                     ((so->so_state & 0x20) || !(so->so_proto->pr_flags & 4))) ||
                    (so->so_state & 8) || so->so_error) {
                    FD_SET(fd, &wset);
                    cnt++;
                }
            }
            if (efds && FD_ISSET(fd, efds)) {
                if (!so) {
                    if ((so = ngFdGetPtr(fd, 1)) == 0) {
                        goto badf;
                    }
                }
                if (so->so_rcv_cnt || (so->so_state & 0x100)) {
                    FD_SET(fd, &eset);
                    cnt++;
                }
            }
            if (cnt) {
                nsel++;
            }
        }
        if (nsel) {
            if (rfds) {
                *rfds = rset;
            }
            if (wfds) {
                *wfds = wset;
            }
            if (efds) {
                *efds = eset;
            }
            return nsel;
        }
        ngYield();
        if (tv && (long)(ngOSClockGetTime() - deadline) >= 0) {
            return 0;
        }
    }
badf:
    ngGlobalErrno = -9;
    return -1;
}
