/* C89 allows only int bit-fields, signed or unsigned. __extension__ stops GCC's -pedantic warning
 * about the unsigned char ones in NGdnshdr. */
#ifdef __GNUC__
#define BF_EXT __extension__
#else
#define BF_EXT
#endif

typedef struct NGsockbuf {
    int pad[5];
    unsigned char *data;
    int len;
} NGsockbuf;

typedef struct NGsock {
    int pad[20];
    unsigned long timeout;
} NGsock;

typedef struct NGdnshdr {
    unsigned short id;
    BF_EXT unsigned char qr : 1;
    BF_EXT unsigned char opcode : 4;
    BF_EXT unsigned char aa : 1;
    BF_EXT unsigned char tc : 1;
    BF_EXT unsigned char rd : 1;
    BF_EXT unsigned char ra : 1; BF_EXT unsigned char z : 3; BF_EXT unsigned char rcode : 4;
    unsigned short qdcount;
    unsigned short ancount;
} NGdnshdr;

typedef struct NGdnsent {
    int pad0;
    NGsock *so;
    NGsockbuf *buf;
    unsigned char *pkt;
    int pad1;
    unsigned short id;
    unsigned short qtype;
    unsigned short qclass;
    unsigned short rdlen;
    unsigned long time;
    unsigned char pad2[73];
    signed char tries;
    signed char state;
    unsigned char pad3;
    char name[68];
} NGdnsent;

typedef struct NGaddr {
    unsigned long a;
} NGaddr;

typedef struct NGsin {
    unsigned long addr;
    unsigned long port;
} NGsin;

typedef struct NGhostent {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
} NGhostent;

typedef struct NGdnsres {
    signed char idx;
    NGhostent *host;
} NGdnsres;

extern int nexgenADnsMaxTickets;
extern NGdnsent *nexgenADnsTickets;
extern int nexgenDnsMaxTries;
extern unsigned long nexgenDnsTimeoutSec;
extern unsigned long nexgenADnsTicketMask;
extern NGhostent ngDns_HostEntry;
extern char *ngDns_HostAddrList[];
extern unsigned long ngDns_HostAddr[];
extern char ngDns_HostName[];
extern int h_errno;

void *memcpy(void *, const void *, unsigned long);
void *memset(void *, int, unsigned long);
int ngSockBufAlloc(NGsock *, NGsockbuf **);
int ngSockBufFree(NGsock *, NGsockbuf *);
int ngSockBufRecv(NGsock *, int, int, NGsockbuf **);
int dns_write_name(unsigned char *, char *);
int dns_skip_name(unsigned char *);
int dns_read_name(char *, int, unsigned char *, unsigned char *);
int ngSockSetOption(NGsock *, int, int, void *, int);
int ngSockBufSend(NGsock *, NGsockbuf *, int, void *);
int ngSockClose(NGsock *);
unsigned long ngOSClockGetTime(void);
unsigned short ngBSwap16(unsigned short);

int ngADnsQuery(signed char idx, int ptr, char *name, char *cname, int cnamelen, NGaddr *addrs, int *naddrs)
{
    NGsockbuf *buf;
    int err;
    int n;
    unsigned char *p;
    NGdnsent *e;
    int found;
    NGsin sin;
    if (idx < 0 || idx > nexgenADnsMaxTickets)
        return -26;
    e = &nexgenADnsTickets[idx];
    if (e->tries >= nexgenDnsMaxTries) goto fail;
    switch (e->state) {
    case 0:
        if (!e->buf) {
            err = ngSockBufAlloc(e->so, &e->buf);
            if (err)
                goto close;
        }
        e->pkt = e->buf->data;
        if ((unsigned long)e->pkt & 3) goto fail;
        memset(e->pkt, 0, 12);
        ((NGdnshdr *)e->pkt)->id = e->id;
        ((NGdnshdr *)e->pkt)->rd = 1;
        ((NGdnshdr *)e->pkt)->opcode = 0;
        ((NGdnshdr *)e->pkt)->qdcount = 0x100;
        p = 12 + e->pkt;
        p += dns_write_name(p, name);
        if (!ptr) e->qtype = 0x100;
        else e->qtype = 0xc00;
        e->qclass = 0x100;
        memcpy(p, &e->qtype, 2);
        p += 2;
        memcpy(p, &e->qclass, 2);
        p += 2;
        e->buf->len = p - e->pkt;
        sin.addr = nexgenDnsTimeoutSec;
        sin.port = 0;
        ngSockSetOption(e->so, 0xffff, 0x1006, &sin, 8);
        n = 1;
        ngSockSetOption(e->so, 0xffff, 0x1f01, &n, 4);
        e->time = ngOSClockGetTime();
        buf = e->buf;
        err = ngSockBufSend(e->so, buf, 0, 0);
        if (err < 0)
            goto out;
        err = -6;
        e->state = 1;
        goto done;
    case 1:
        if (!e->buf) {
            e->state = -1;
            err = -68;
            goto close;
        }
        err = ngSockBufRecv(e->so, 0, 0, &e->buf);
        if (err == 0) {
            err = -6;
            e->pkt = e->buf->data;
            if ((unsigned long)e->pkt & 3) {
            fail: e->state = -1;
                err = -68;
                goto out;
            }
            if (e->buf->len < 12 || ((NGdnshdr *)e->pkt)->id != e->id) {
                ngSockBufFree(e->so, e->buf);
                e->buf = 0;
                e->tries++;
                e->state = 0;
                goto done;
            }
            if (((NGdnshdr *)e->pkt)->qr != 1) {
                ngSockBufFree(e->so, e->buf);
                e->buf = 0;
                e->tries++;
                e->state = 0;
                goto done;
            }
            ((NGdnshdr *)e->pkt)->qdcount = ngBSwap16(((NGdnshdr *)e->pkt)->qdcount);
            ((NGdnshdr *)e->pkt)->ancount = ngBSwap16(((NGdnshdr *)e->pkt)->ancount);
            if (((NGdnshdr *)e->pkt)->tc || ((NGdnshdr *)e->pkt)->rcode != 0 || ((NGdnshdr *)e->pkt)->ancount == 0) {
                e->tries = nexgenDnsMaxTries;
                e->state = 0;
                goto done;
            }
            p = e->pkt + 12;
            for (n = ((NGdnshdr *)e->pkt)->qdcount; n > 0; n--) {
                p += dns_skip_name(p);
                p += 4;
            }
            found = 0;
            for (n = ((NGdnshdr *)e->pkt)->ancount; n > 0; n--) {
                p += dns_skip_name(p);
                memcpy(&e->qtype, p, 2);
                p += 8;
                memcpy(&e->rdlen, p, 2);
                p += 2;
                e->rdlen = ngBSwap16(e->rdlen);
                switch (e->qtype) {
                case 0x100:
                    if (naddrs == 0 || addrs == 0) break;
                    if (found < *naddrs) {
                        memcpy(addrs++, p, 4);
                        found++;
                    }
                    break;
                case 0x500:
                case 0xc00:
                    if (cname == 0 || cnamelen == 0) break;
                    dns_read_name(cname, cnamelen, p, e->pkt);
                    break;
                }
                p += e->rdlen;
            }
            if (naddrs) *naddrs = found;
            err = 0;
            e->state = -1;
            goto out;
        }
        if (err == -68 || ngOSClockGetTime() > e->time + e->so->timeout) {
            e->tries++;
            e->state = 0;
            goto done;
        }
        if (err != -6) {
            e->state = -1;
            goto close;
        }
        goto done;
    default:
        err = -26;
    }
out:
    if (e->buf) {
        ngSockBufFree(e->so, e->buf);
        e->buf = 0;
    }
close:
    if (e->id) {
        ngSockClose(e->so);
        e->id = 0;
    }
done:
    return err;
}

int ngADnsPoll(NGdnsres *res)
{
    signed char i;
    unsigned long mask;
    NGdnsent *e;
    int err;
    int cnt;
    res->idx = -1;
    res->host = 0;
    i = 0;
    for (mask = nexgenADnsTicketMask; mask; i++, mask >>= 1) {
        if (mask & 1) {
            e = &nexgenADnsTickets[i];
            cnt = 8;
            err = ngADnsQuery(i, 0, e->name, ngDns_HostName, 64, (NGaddr *)ngDns_HostAddr, &cnt);
            switch (err) {
            case -6: continue;
            case 0:
                ngDns_HostEntry.h_name = ngDns_HostName;
                ngDns_HostEntry.h_aliases = 0;
                ngDns_HostEntry.h_addrtype = 2;
                ngDns_HostEntry.h_length = 4;
                ngDns_HostEntry.h_addr_list = ngDns_HostAddrList;
                ngDns_HostAddrList[cnt] = 0;
                while (--cnt >= 0)
                    ngDns_HostAddrList[cnt] = (char *)&ngDns_HostAddr[cnt];
                res->idx = i;
                res->host = &ngDns_HostEntry;
                return 0;
            default:
                res->idx = i;
                h_errno = 1;
                return -68;
            }
        }
    }
    if (nexgenADnsTicketMask) {
        return -6;
    }
    return -26;
}
