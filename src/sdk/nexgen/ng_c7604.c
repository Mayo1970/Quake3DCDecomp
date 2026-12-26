/* The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */
#ifdef __GNUC__
/* Host build only: g_8c1180bc stores a function pointer as void *, which -Wpedantic warns about. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
typedef struct {
    unsigned char *s;
    unsigned int n;
} DialStr;

typedef struct {
    DialStr f0, f1, f2, f3, f4, f5, f6, f7, f8, f9, f10, f11, f12, f13, f14, f15, f16;
    char pad[29];
    char alt;
} DialCfg;

typedef struct {
    unsigned long fds_bits[1];
} FdSet;

typedef struct {
    long sec;
    long usec;
} TimeVal;

typedef struct {
    unsigned char len;
    unsigned char family;
    unsigned short port;
    unsigned long addr;
    char zero[8];
} SockAddrIn;

typedef struct {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
} HostEnt;

typedef struct {
    char id;
    HostEnt *h;
} DnsAns;

typedef struct {
    char id;
} DnsReq;

typedef struct {
    char pad[0x88];
    int tail;
    volatile int head;
} NgIface;

typedef struct {
    char pad[0x184];
    int a;
    int b;
} NgPpp;

typedef struct {
    char pad[60];
    int err;
} NgSock;

#define FD_ZERO(p) { unsigned int i_; for (i_ = 0; i_ < sizeof(FdSet); i_ += 4) \
    *(unsigned long *)((char *)(p) + i_) = 0; }
#define FD_ZEROI(p) for (i = 0; i < sizeof(FdSet) / sizeof(long); i++) (p)->fds_bits[i] = 0;
#define FD_SET(n, p) ((p)->fds_bits[(n) >> 5] |= 1UL << ((n) & 31))
#define FD_ISSET(n, p) ((p)->fds_bits[(n) >> 5] & (1UL << ((n) & 31)))

#define PUTL(d, v) cp = (char *)&(v); *(d)++ = *cp++; *(d)++ = *cp++; \
    *(d)++ = *cp++; *(d)++ = *cp;
#define GETL(v, s) cp = (char *)&(v); *cp++ = *(s)++; *cp++ = *(s)++; \
    *cp++ = *(s)++; *cp = *(s)++;

/* A DialStr length that asks for strlen. */
#define USE_STRLEN ((unsigned int)-1)

/* USE_STRLEN is replaced with the real length; an absent field takes its 4-byte length plus one byte. */
#define FLEN(x) if ((x).s) { t = (x).n; if (t == USE_STRLEN) (x).n = t = strlen((char *)(x).s); } else t = 1; size += t + 4;

#define PUTSTR(x) \
    if ((x).s) { \
        n = (x).n; \
        tmp = ngBSwap32(n); \
        PUTL(p, tmp); \
        memcpy(p, (x).s, n); \
        p += n; \
    } else { \
        tmp = ngBSwap32(1); \
        PUTL(p, tmp); \
        *p++ = ' '; \
    }

#ifdef __GNUC__
extern unsigned long strlen(const char *);
#else
extern int strlen(const char *);
#endif
extern void *memcpy(void *, const void *, unsigned long);
extern void *memset(void *, int, unsigned long);
extern unsigned long ngBSwap32(unsigned long);
extern unsigned short ngBSwap16(unsigned short);
extern void ngYield(void);
extern int ngPppGetState(NgPpp *);
extern int ngPppStop(NgPpp *);
extern void ngExit(int);
extern int ngDevioOpen(NgIface *, int, int *);
extern int ngDevioIoctl(int, int, int, int *, int *);
extern int ngDevioClose(int);
extern int ngModemInit(void *, int, void *);
extern int ngModemPoll(void *);
extern int ngIfOpen(void);
extern int ngPppStart(NgPpp *);
extern int ngIfClose(NgPpp *);
extern int ngDnsInit(const char *, unsigned int, unsigned int);
extern int ngADnsInit(int, void *);
extern int ngADnsGetTicket(DnsReq *, char *);
extern int ngADnsPoll(DnsAns *);
extern int ngADnsReleaseTicket(DnsReq *);
extern int sendto(int, void *, int, int, void *, unsigned int);
extern int recvfrom(int, void *, int, int, void *, unsigned int *);
extern int socket(int, int, int);
extern int fcntlsocket(int, int, ...);
extern int closesocket(int);
extern int connect(int, SockAddrIn *, int);
extern int selectsocket(int, FdSet *, FdSet *, FdSet *, TimeVal *);
extern int ioctlsocket(int, unsigned long, int *);
extern NgSock *ngFdGetPtr(int, int);
extern long syCfgInit(void *);
extern long syCfgExit(void);
extern int syCfgGetIndividualID(char *);

extern int ngGlobalErrno;
extern int g_8c52962c;
extern void *g_8c5292f4;
extern char g_8c5292f8[];
extern DnsAns g_8c5295b8;
extern DnsReq g_8c5295c0;
extern unsigned int g_8c5295c4;
extern unsigned long g_8c5295c8;
extern char g_8c5295cc[];
extern char g_8c529630[];
extern int g_8c52965c;
extern NgPpp *g_8c52983c;
extern NgIface g_8c529840;
extern char g_8c529660[];
extern char g_8c5298f8[];
extern char g_8c529998[];
extern char ngNetDrv_AHDLC[];
extern char ngProto_IP[];
extern char ngProto_PPP[];
extern char ngProto_RAWIP[];
extern char ngProto_TCP[];
extern char ngProto_UDP[];
extern char ngSerDrv_Trisignal[];
extern const char g_8c0fcd34[];

typedef struct {
    char *send;
    char *expect;
    int f8;
    int id;
    int result;
    int timeout;
} chatEnt_t;

typedef struct {
    int id;
    void *buf;
} NGbufdesc;

void *fn_8c0d86e2(int size);

void *(*g_8c117f24)(int) = 0;
void (*g_8c117f28)(void *) = 0;
int g_8c117f2c = -1;
int g_8c117f30 = 0;
int g_8c117f34 = 0;
int g_8c117f38 = 0;
long *g_8c117f3c = 0;
char *g_8c117f40 = 0;
unsigned int g_8c117f44 = 0;
int g_8c117f48 = 0;
char *g_8c117f4c = 0;
unsigned int g_8c117f50 = 0;
int g_8c117f54 = 0;
char *g_8c117f58 = 0;
char *g_8c117f5c = 0;
char *g_8c117f60 = 0;
char g_8c117f64[] = "quakeiii.signup.regserv.com";
short g_8c117f80 = 674;
char g_8c117f82[] = "reg1@segareg";
char g_8c117f8f[] = "no,can.du";
char g_8c117f99[] = "ATDT";
char g_8c117f9e[] = "ATDP";
char g_8c117fa3[] = "8777007705";
chatEnt_t g_8c117fb0[] = {
    {"ATZ", "OK", 0, 1, 0, 5},
    {"ATM1", "OK", 0, 2, 0, 5},
    {"ATH0", "OK", 0, 3, 0, 5},
    {g_8c5295cc, "CONNECT", 0, -1, 0, 60},
    {0, "NO CARRIER", 0, -1, -10031, 0},
    {0, "NO ANSWER", 0, -1, -10032, 0},
    {0, "NO DIALTONE", 0, -1, -10033, 0},
    {0, "NO DIAL TONE", 0, -1, -10033, 0},
    {0, "BUSY", 0, -1, -10034, 0},
    {0, 0, 0, -1, -10035, 0},
};
int g_8c1180a0 = 1;
int g_8c1180a4 = 7;
int g_8c1180a8 = 0;
void *g_8c1180ac = 0;
void *g_8c1180b0 = 0;
void *g_8c1180b4 = 0;
void *g_8c1180b8 = 0;
NGbufdesc g_8c1180bc[] = {
    {0xfe00, (void *)32},
    {0xfe03, (void *)fn_8c0d86e2},
    {0xfe01, (void *)14},
    {0xfe02, (void *)1500},
    {0xfe05, (void *)8},
    {0xfe06, 0},
    {0xfe09, (void *)781250},
    {0xfe12, (void *)4},
    {0xfe13, g_8c5298f8},
    {0xff01, ngProto_TCP},
    {0x420, (void *)8},
    {0x421, 0},
    {0xff01, ngProto_UDP},
    {0xff01, ngProto_RAWIP},
    {0xff01, ngProto_IP},
    {0xff01, ngProto_PPP},
    {0xff03, &g_8c529840},
    {0xff04, ngSerDrv_Trisignal},
    {0xc, (void *)115200},
    {0xd, (void *)50000000},
    {0x10, 0},
    {0x11, (void *)2048},
    {0x12, 0},
    {0x13, (void *)2048},
    {0xff05, g_8c529660},
    {0xff04, ngNetDrv_AHDLC},
    {0x100, (void *)g_8c0fcd34},
    {0x10e, g_8c117fb0},
    {0x300, &g_8c529840},
    {0x306, (void *)-1},
    {0x320, (void *)-1},
    {0x321, (void *)-1},
    {0x324, 0},
    {0x327, (void *)-1},
    {0x328, (void *)-1},
    {0x338, g_8c117f82},
    {0x339, g_8c117f8f},
    {0x333, (void *)-1},
    {0x334, g_8c529998},
    {0x335, (void *)32},
    {0x331, (void *)-1},
    {0x332, (void *)-1},
    {0x336, (void *)-1},
    {0x337, (void *)-1},
    {0x301, (void *)-1},
    {0x302, (void *)-1},
    {0x323, (void *)1500},
    {0x102, (void *)32},
    {0xffff, 0},
};
char g_8c118244[12] = {0, 0, 0, 8, 'S', 'E', 'G', 'A', 0, 1, 0, 1};
/* The server reply in memory order: length 8, "GNTY", then 1, all big-endian. */
long g_8c118250[3] = {0x08000000, 0x59544e47, 0x01000000};
char g_8c11825c[8] = {0, 0, 0, 4, 'Q', 'U', 'I', 'T'};
void *g_8c118264 = 0;
char g_8c118268[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
                       'A', 'B', 'C', 'D', 'E', 'F'};

char *fn_8c0d8af0(char *d, const char *s);
char *fn_8c0d8b06(char *d, const char *s, int n);
int fn_8c0d8b8c(char *out);
int fn_8c0d8bf4(const unsigned char *s, const unsigned char *set);
int fn_8c0d8c2a(const char *s);
void fn_8c0d8d82(void);
int fn_8c0d86f8(void);
int fn_8c0d87dc(void);
int fn_8c0d88ae(void);
void fn_8c0d893a(void);
int fn_8c0d8964(void);
int fn_8c0d8a72(void);

#pragma inline(fn_8c0d7ef6, fn_8c0d8b28, fn_8c0d8b36, fn_8c0d8b42, fn_8c0d88a0)
void fn_8c0d7ef6(void);
int fn_8c0d8b28(void);
void fn_8c0d8b36(void);
void fn_8c0d8b42(void);
void fn_8c0d88a0(void);

int fn_8c0d7604(DialCfg *c)
{
    char *p;
    unsigned int size;
    unsigned int len;
    unsigned long tmp;
    unsigned int n;
    unsigned int t;
    char *cp;
    unsigned long *h;
    int ret;
    char id[13];

    p = g_8c5295cc;
    if (c->alt)
        p = fn_8c0d8af0(p, g_8c117f9e);
    else
        p = fn_8c0d8af0(p, g_8c117f99);
    if (c->f14.s) {
        if (c->f14.n == USE_STRLEN)
            c->f14.n = strlen((char *)c->f14.s);
        if (c->f14.n > 15)
            c->f14.n = 15;
        p = fn_8c0d8b06(p, (char *)c->f14.s, c->f14.n);
    }
    if (c->f16.s) {
        if (c->f16.n == USE_STRLEN)
            c->f16.n = strlen((char *)c->f16.s);
        if (c->f16.n > 15)
            c->f16.n = 15;
        p = fn_8c0d8b06(p, (char *)c->f16.s, c->f16.n);
    }
    if (c->f15.s) {
        if (c->f15.n == USE_STRLEN)
            c->f15.n = strlen((char *)c->f15.s);
        if (c->f15.n > 31)
            c->f15.n = 31;
        p = fn_8c0d8b06(p, (char *)c->f15.s, c->f15.n);
    }
    fn_8c0d8af0(p, g_8c117fa3);
    fn_8c0d8b8c(id);

    size = 0;
    FLEN(c->f0)
    FLEN(c->f1)
    FLEN(c->f2)
    FLEN(c->f3)
    FLEN(c->f4)
    FLEN(c->f5)
    FLEN(c->f6)
    FLEN(c->f7)
    FLEN(c->f10)
    FLEN(c->f11)
    FLEN(c->f12)
    FLEN(c->f13)
    size += 24;
    len = size - 4;

    do {
        if (!c->f0.s || !c->f0.n) {
            ret = -10013;
            break;
        }
        if (c->f0.n < 5) {
            ret = -10014;
            break;
        }
        if (fn_8c0d8bf4(c->f0.s, (const unsigned char *)"az09")) {
            ret = -10015;
            break;
        }
        if (!c->f1.s || !c->f1.n) {
            ret = -10016;
            break;
        }
        if (c->f1.n < 6) {
            ret = -10017;
            break;
        }
        if (!c->f2.s || !c->f2.n) {
            ret = -10018;
            break;
        }
        if (!c->f3.s || !c->f3.n) {
            ret = -10019;
            break;
        }
        if ((!c->f4.s || !c->f4.n) && (!c->f5.s || !c->f5.n)) {
            ret = -10020;
            break;
        }
        if (!c->f6.s || !c->f6.n) {
            ret = -10021;
            break;
        }
        if (!c->f7.s || !c->f7.n) {
            ret = -10022;
            break;
        }
        if (fn_8c0d8bf4(c->f7.s, (const unsigned char *)"AZ")) {
            ret = -10023;
            break;
        }
        if (!c->f11.s || !c->f11.n) {
            ret = -10024;
            break;
        }
        if (c->f11.n != 3 || fn_8c0d8bf4(c->f11.s, (const unsigned char *)"09")) {
            ret = -10025;
            break;
        }
        if (!c->f12.s || !c->f12.n) {
            ret = -10026;
            break;
        }
        if (c->f12.n != 7 || fn_8c0d8bf4(c->f12.s, (const unsigned char *)"09")) {
            ret = -10027;
            break;
        }
        if (!c->f13.s || !c->f13.n) {
            ret = -10028;
            break;
        }
        if (fn_8c0d8c2a((char *)c->f13.s)) {
            ret = -10029;
            break;
        }
        h = (unsigned long *)(*g_8c117f24)(size);
        g_8c117f5c = (char *)h;
        p = (char *)h;
        tmp = len;
        ((unsigned long *)p)[0] = ngBSwap32(tmp);
        ((unsigned long *)p)[1] = 0x4157454e;
        p += 8;
        PUTSTR(c->f0)
        PUTSTR(c->f1)
        PUTSTR(c->f2)
        PUTSTR(c->f3)
        PUTSTR(c->f4)
        PUTSTR(c->f5)
        PUTSTR(c->f6)
        PUTSTR(c->f7)
        PUTSTR(c->f10)
        PUTSTR(c->f11)
        PUTSTR(c->f12)
        tmp = 12;
        tmp = ngBSwap32(tmp);
        PUTL(p, tmp);
        p = fn_8c0d8af0(p, id);
        PUTSTR(c->f13)
        g_8c1180a4 = 7;
        g_8c1180a8 = 0;
        g_8c1180a0 = 2;
        ret = 2;
    } while (0);
    return ret;
}

void fn_8c0d7ef6(void)
{
    g_8c52962c = ngGlobalErrno;
    if (g_8c52962c != -24)
        g_8c1180a0 = 18;
}

void fn_8c0d7f0e(void)
{
    int ret;
    int a;
    unsigned int b;
    FdSet fds;
    TimeVal tv;
    unsigned int i;

    if (g_8c1180a0 != 1) {
        ngYield();
        switch (g_8c1180a0) {
        case 2:
            ret = ngDevioOpen(&g_8c529840, 0, &g_8c52965c);
            if (ret)
                goto fail;
            g_8c117f38 = 1;
            ret = 4;
            ngDevioIoctl(g_8c52965c, 0x101, 10, &a, &ret);
            a |= 6;
            ngDevioIoctl(g_8c52965c, 0x101, 9, &a, &ret);
            ret = ngModemInit(g_8c529630, g_8c52965c, g_8c117fb0);
            g_8c1180a0 = 3;
            break;
        case 3:
            ret = ngModemPoll(g_8c529630);
            if (ret == 0)
                g_8c1180a0 = 4;
            else {
                if (ret == -6)
                    break;
fail:
                g_8c1180a0 = 18;
                if (0) a = g_8c1180a0;
                g_8c52962c = ret;
                break;
            }
            break;
        case 4:
            if (0) ret = g_8c1180a0;
            ret = ngIfOpen();
            ret = ngPppStart(g_8c52983c);
            g_8c1180a0 = 5;
            break;
        case 5:
            if ((ret = ngPppGetState(g_8c52983c)) == 1) {
                g_8c1180a0 = 18;
                g_8c52962c = -10036;
                return;
            }
            if (ret == 0x100) {
                g_8c1180a0 = 6;
                g_8c117f30 = 1;
                { unsigned int x_ = g_8c52983c->a, y_ = g_8c52983c->b; ret = ngDnsInit(0, x_, y_); }
                ret = ngADnsInit(4, g_8c5292f8);
            }
            break;
        case 6:
            if ((ret = ngPppGetState(g_8c52983c)) == 1) {
                g_8c1180a0 = 18;
                g_8c52962c = -10037;
                break;
            } else {
                if (g_8c117f2c == -1)
                    break;
                a = fn_8c0d8b28(), b = g_8c117f50;
                if (b > 0) {
                    if (a >= 16) {
                        if (0) { goto done; }
                        if (b < (unsigned int)a)
                            a = sendto(g_8c117f2c, g_8c117f4c, b, 0, 0, 0);
                        else
                            a = sendto(g_8c117f2c, g_8c117f4c, a, 0, 0, 0);
                        if (a < 0) {
                            fn_8c0d7ef6();
                            break;
                        }
                        if ((g_8c117f50 -= a) == 0)
                            g_8c117f4c = 0;
                    }
                }
                if (!g_8c117f48) {
                    for (i = 0; i < sizeof(FdSet); i += 4)
                        *(unsigned long *)((char *)&fds + i) = 0;
                    FD_SET(g_8c117f2c, &fds);
                    memset(&tv, 0, sizeof(tv));
                    ret = selectsocket(g_8c117f2c + 1, &fds, 0, 0, &tv);
                    if (ret) {
                        if (FD_ISSET(g_8c117f2c, &fds)) {
                            if (ioctlsocket(g_8c117f2c, 0x4004667f, &ret) < 0) {
                                fn_8c0d7ef6();
                                break;
                            } else {
                                if (ret == 0) {
                                    if (g_8c1180a8)
                                        g_8c52962c = 10004;
                                    else
                                        g_8c52962c = -10012;
                                    g_8c1180a0 = 18;
                                    return;
                                }
                                if (g_8c117f40 == 0) {
                                    b = (unsigned int)(unsigned long)g_8c117f3c;
                                    if ((unsigned int)ret > 8)
                                        ret = 8;
                                    ret = recvfrom(g_8c117f2c, g_8c117f3c, ret, 0, 0, 0);
                                    if (ret < 0) {
                                        fn_8c0d7ef6();
                                        break;
                                    }
                                    g_8c117f44 = ret;
                                    a = *(long *)(unsigned long)b;
                                    g_8c5295c4 = ngBSwap32(a) - g_8c117f44 + 4;
                                    if (g_8c5295c4 == 0) {
                                        g_8c117f48 = 1;
                                        goto done;
                                    } else
                                        g_8c117f40 = (char *)g_8c117f3c + g_8c117f44;
                                } else {
                                    b = g_8c5295c4;
                                    if ((unsigned int)ret < b) {
                                        ret = recvfrom(g_8c117f2c, g_8c117f40, ret, 0, 0, 0);
                                        if (ret < 0) {
                                            fn_8c0d7ef6();
                                            return;
                                        }
                                        g_8c117f40 += ret;
                                        g_8c117f44 += ret;
                                        g_8c5295c4 -= ret;
                                    } else {
                                        ret = recvfrom(g_8c117f2c, g_8c117f40, b, 0, 0, 0);
                                        if (ret < 0) {
                                            fn_8c0d7ef6();
                                        } else {
                                            g_8c117f44 += ret;
                                            g_8c117f40 = 0;
                                            g_8c5295c4 = 0;
                                            g_8c117f48 = 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            g_8c52962c = -10010;
                            g_8c1180a0 = 18;
                        }
                    }
                }
            }
            goto done;
        case 18:
            if (g_8c117f30) {
                if (!g_8c117f34) {
                    ngPppStop(g_8c52983c);
                    /* volatile is only for the match: it gives the original's register order. */
                *(volatile int *)&g_8c117f34 = 1;
                    return;
                }
                ret = ngPppGetState(g_8c52983c);
                if (ret >= 0) {
                    if (ret != 1)
                        break;
                }
            }
            fn_8c0d8d82();
            g_8c1180a0 = 19;
            break;
        case 19:
            return;
        }
    }
done:;
}

int fn_8c0d83da(void)
{
    int ret;

    fn_8c0d7f0e();
    if ((ret = g_8c1180a0) == 19)
        return g_8c52962c;
    if (ret != 6)
        return ret;
    switch (g_8c1180a4) {
    case 1:
        g_8c117f4c = 0;
        g_8c117f50 = 0;
        g_8c117f48 = 0;
        break;
    case 7:
        ret = ngADnsGetTicket(&g_8c5295c0, g_8c117f64);
        if (ret == 0) {
            g_8c1180a4 = 8;
            break;
        }
        goto dnsfail;
    case 8:
        if ((ret = ngADnsPoll(&g_8c5295b8)) != -6) {
            if (g_8c5295b8.id == g_8c5295c0.id) {
                if (ret == 0 && g_8c5295b8.h && g_8c5295b8.h->h_addr_list[0]) {
                    g_8c5295c8 = *(unsigned long *)g_8c5295b8.h->h_addr_list[0];
                    g_8c1180a4 = 9;
                    ngADnsReleaseTicket(&g_8c5295c0);
                    break;
                }
                ngADnsReleaseTicket(&g_8c5295c0);
dnsfail:
                g_8c1180a0 = 18;
                g_8c52962c = -10007;
                return 18;
            }
        }
        break;
    case 9:
        switch (g_8c52962c = fn_8c0d86f8()) {
        case 0:
            g_8c1180a4 = 11;
            break;
        case -24:
            g_8c1180a4 = 10;
            break;
        default:
            return g_8c1180a0;
            break;
        }
        break;
    case 10:
        switch (g_8c52962c = fn_8c0d87dc()) {
        case 0:
            g_8c1180a4 = 11;
            break;
        case -24:
            break;
        default:
            return g_8c1180a0;
        }
        break;
    case 11:
        fn_8c0d88a0();
        g_8c1180a4 = 12;
        break;
    case 12:
        if (g_8c117f50 == 0)
            g_8c1180a4 = 13;
        break;
    case 13:
        switch (g_8c52962c = fn_8c0d88ae()) {
        case 0:
            g_8c1180a4 = 14;
            break;
        case -24:
            break;
        default:
            return g_8c1180a0 = 18;
        }
        break;
    case 14:
        fn_8c0d893a();
        g_8c1180a4 = 15;
        break;
    case 15:
        switch (g_8c52962c = fn_8c0d8964()) {
        case 0:
            g_8c1180a4 = 16;
            break;
        case -24:
            break;
        default:
            g_8c1180a0 = 18;
            return g_8c1180a0;
        }
        break;
    case 16:
        (*g_8c117f28)(g_8c117f5c);
        g_8c117f5c = 0;
        fn_8c0d8b42();
        g_8c1180a4 = 17;
        g_8c1180a8 = 1;
        break;
    case 17:
        if (g_8c117f50 == 0)
            g_8c1180a4 = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    return g_8c1180a4;
}

int fn_8c0d85d8(void)
{
    g_8c1180a4 = 1;
    fn_8c0d8d82();
    return g_8c1180a0 = 1;
}

void fn_8c0d85ec(void)
{
    fn_8c0d8d82();
    ngExit(0);
    if (g_8c5292f4) {
        (*g_8c117f28)(g_8c5292f4);
        g_8c5292f4 = 0;
    }
    (*g_8c117f28)(g_8c118264);
    (*g_8c117f28)(g_8c1180b8);
    (*g_8c117f28)(g_8c1180b4);
    (*g_8c117f28)(g_8c1180b0);
    (*g_8c117f28)(g_8c1180ac);
    (*g_8c117f28)(g_8c117f58);
    (*g_8c117f28)(g_8c117f3c);
}

char *fn_8c0d864c(void)
{
    return g_8c117f60;
}

int fn_8c0d8694(char *dst)
{
    char *s;
    unsigned int n;

    switch (g_8c52962c) {
    case -10008:
        s = g_8c117f58;
        n = strlen(s + 4) + 4;
        if (dst) {
            if (n)
                memcpy(dst, s, n);
            dst[n] = 0;
        }
        n++;
        break;
    default:
        n = 0;
        break;
    }
    return n;
}

void *fn_8c0d86e2(int size)
{
    void *p;

    p = (*g_8c117f24)(size);
    g_8c5292f4 = p;
    return p;
}

int fn_8c0d86f8(void)
{
    SockAddrIn sa;
    int fl;
    if (0) { sa.addr = g_8c5295c8; }
    g_8c117f2c = socket(2, 1, 0);
    if (0) { fl += fl; }
    if (g_8c117f2c == -1)
        goto fail;
    fl = fcntlsocket(g_8c117f2c, 3, 0);
    if (0.0f) { fl = 5; }
    if (fl < 0)
        goto fail;
    fl |= 4;
    if (fcntlsocket(g_8c117f2c, 4, fl) < 0) {
        if (0) { g_8c52962c = -10010; }
fail:
        g_8c52962c = -10010;
        return -10010;
    }
    memset(&sa, 0, sizeof(sa));
    sa.family = 2;
    if (0) { g_8c52962c = -10010; }
    sa.port = ngBSwap16(g_8c117f80);
    sa.addr = g_8c5295c8;
    g_8c52962c = connect(g_8c117f2c, &sa, sizeof(sa));
    if (g_8c52962c < 0) {
        g_8c52962c = ngGlobalErrno;
        if (g_8c52962c != -24)
            g_8c1180a0 = 18;
    }
    return g_8c52962c;
}

int fn_8c0d87dc(void)
{
    FdSet rfds;
    FdSet wfds;
    TimeVal tv;
    NgSock *so;
    int ret;

    rfds.fds_bits[0] = 0;
    FD_SET(g_8c117f2c, &rfds);
    wfds = rfds;
    memset(&tv, 0, sizeof(tv));
    ret = selectsocket(g_8c117f2c + 1, &rfds, &wfds, 0, &tv);
    if (ret == 0)
        return -24;
    if (FD_ISSET(g_8c117f2c, &rfds) || FD_ISSET(g_8c117f2c, &wfds)) {
        so = ngFdGetPtr(g_8c117f2c, 1);
        if (so->err) {
            g_8c52962c = so->err;
            g_8c1180a0 = 18;
        } else {
            g_8c52962c = 0;
            fn_8c0d8b36();
        }
    } else {
        g_8c52962c = -10010;
        g_8c1180a0 = 18;
        goto done;
    }
done:
    return g_8c52962c;
}

void fn_8c0d88a0(void)
{
    g_8c117f4c = g_8c118244;
    g_8c117f50 = 12;
}

int fn_8c0d88ae(void)
{
    long *p;

    if (g_8c117f48) {
        p = g_8c117f3c;
        fn_8c0d8b36();
        if (fn_8c0d8a72())
            return -10008;
        if (p[0] != g_8c118250[0])
            goto bad;
        if (p[1] != g_8c118250[1])
            goto bad;
        if (p[2] != g_8c118250[2])
            goto bad;
        return 0;
bad:
        return -10009;
    }
    return -24;
}

void fn_8c0d893a(void)
{
    long n;

    n = *(long *)g_8c117f5c;
    n = ngBSwap32(n);
    g_8c117f50 = n + 4;
    g_8c117f4c = g_8c117f5c;
}

int fn_8c0d8964(void)
{
    long *p;
    char *s;
    char *d;
    long tmp;
    char *cp;
    int cnt;
    int n;
    if (g_8c117f48) {
        p = g_8c117f3c;
        fn_8c0d8b36();
        if (fn_8c0d8a72())
            return -10008;
        if (p[1] == 0x444f4f47) {
            g_8c117f60 = (char *)(*g_8c117f24)(g_8c117f44);
            s = (char *)p + 12;
            d = g_8c117f60;
            tmp = p[2];
            cnt = ngBSwap32(tmp);
            *d++ = cnt;
            if (cnt) {
                do {
                    GETL(tmp, s);
                    n = ngBSwap32(tmp);
                    *d++ = n;
                    do {
                        *d++ = *s++;
                    } while (--n);
                    GETL(tmp, s);
                    n = ngBSwap32(tmp);
                    *d++ = n;
                    do {
                        *d++ = *s++;
                    } while (--n);
                } while (--cnt);
            }
        } else {
            return -10009;
        }
        return 0;
    }
    return -24;
}

int fn_8c0d8a72(void)
{
    long *p;
    long tmp;
    unsigned int n;

    p = g_8c117f3c;
    if (p[1] != 0x52524541)
        return 0;
    if (!g_8c117f54) {
        tmp = p[2];
        g_8c117f54 = ngBSwap32(tmp);
        tmp = p[3];
        n = ngBSwap32(tmp);
        if (n > g_8c117f44)
            n = g_8c117f44;
        if (n > 0xfb)
            n = 0xfb;
        *(long *)g_8c117f58 = g_8c117f54;
        memcpy(g_8c117f58 + 4, p + 4, n);
        g_8c117f58[n + 4] = 0;
    }
    return 1;
}

char *fn_8c0d8af0(char *d, const char *s)
{
    if (s) {
        for (;;) {
            *d = *s++;
            if (*d == 0)
                break;
            d++;
        }
    }
    return d;
}

char *fn_8c0d8b06(char *d, const char *s, int n)
{
    if (s && n > 0) {
        if (n) {
            do {
                *d = *s++;
                if (*d == 0)
                    break;
                n--;
                d++;
            } while (n);
        }
    }
    return d;
}

int fn_8c0d8b28(void)
{
    return g_8c529840.tail - g_8c529840.head;
}

void fn_8c0d8b36(void)
{
    g_8c117f48 = 0;
    g_8c117f40 = 0;
}

void fn_8c0d8b42(void)
{
    g_8c117f4c = g_8c11825c;
    g_8c117f50 = 8;
}

int fn_8c0d8b8c(char *out)
{
    char id[8];
    int i;
    char *b;
    char c;
    char hi;
    int ret;
    char lo;

    syCfgInit(g_8c118264);
    ret = syCfgGetIndividualID(id);
    b = &id[5];
    i = 6;
    do {
        c = *b--;
        hi = (c & 0xf0) >> 4;
        *out++ = g_8c118268[(int)hi];
        lo = c & 0x0f;
        *out++ = g_8c118268[(int)lo];
        i--;
    } while (i);
    *out = 0;
    syCfgExit();
    return ret;
}

int fn_8c0d8bf4(const unsigned char *s, const unsigned char *set)
{
    const unsigned char *r;
    unsigned char c;

    if (*s) {
        do {
            c = *s;
            r = set;
            do {
                if (c >= r[0] && c <= r[1])
                    break;
                r += 2;
                if (*r == 0)
                    return 1;
            } while (1);
            s++;
        } while (*s);
    }
    return 0;
}

int fn_8c0d8c2a(const char *s)
{
    char c;
    char d;
    char y0;
    char y1;
    char y2;
    char y3;
    int m;
    int day;
    int y;

    do {
        c = *s++;
        if (c < '0' || c > '9')
            break;
        d = *s++;
        if (d != '/') {
            if (d < '0' || d > '9')
                break;
            m = (c - '0') * 10 + d - '0';
            c = *s++;
            if (c != '/')
                break;
        } else {
            m = c - '0';
        }
        if (m == 0 || m > 12)
            break;
        c = *s++;
        if (c < '0' || c > '9')
            break;
        d = *s++;
        if (d != '/') {
            if (d < '0' || d > '9')
                break;
            day = (c - '0') * 10 + d - '0';
            c = *s++;
            if (c != '/')
                break;
        } else {
            day = c - '0';
        }
        if (day == 0 || day > 31)
            break;
        y0 = *s++;
        if (y0 < '0' || y0 > '9')
            break;
        y1 = *s++;
        if (y1 < '0' || y1 > '9')
            break;
        y2 = *s++;
        if (y2 < '0' || y2 > '9')
            break;
        y3 = *s;
        if (y3 < '0' || y3 > '9')
            break;
        y = (y0 - '0') * 1000 + (y1 - '0') * 100 + (y2 - '0') * 10 + y3 - '0';
        if (y < 1870 || y > 2030)
            break;
        return 0;
    } while (0);
    return 1;
}

void fn_8c0d8d82(void)
{
    int v;
    int len;

    if (g_8c117f2c != -1) {
        closesocket(g_8c117f2c);
        ngYield();
        g_8c117f2c = -1;
    }
    if (g_8c117f30) {
        ngIfClose(g_8c52983c);
        ngYield();
        g_8c117f30 = 0;
        g_8c117f34 = 0;
    }
    if (g_8c117f38) {
        len = 4;
        ngDevioIoctl(g_8c52965c, 0x101, 10, &v, &len);
        v &= ~2;
        ngDevioIoctl(g_8c52965c, 0x101, 9, &v, &len);
        ngDevioClose(g_8c52965c);
        ngYield();
        g_8c117f38 = 0;
    }
    if (g_8c117f5c) {
        (*g_8c117f28)(g_8c117f5c);
        g_8c117f5c = 0;
    }
}
