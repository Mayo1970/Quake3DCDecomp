/* The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */
#ifdef __GNUC__
/* Host build only: signupStackConfig stores a function pointer as void *, which -Wpedantic warns about. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
typedef struct {
    unsigned char *s;
    unsigned int n;
} DialStr;

typedef struct {
    DialStr user, pass, first, last, addr, addr2, city, state, f8, zip, email, area, phone, birth, callwait, longdist,
        outside;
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
extern int signupError;
extern void *signupStackMem;
extern char signupDnsWork[];
extern DnsAns signupDnsAnswer;
extern DnsReq signupDnsTicket;
extern unsigned int signupReplyLeft;
extern unsigned long signupServerAddr;
extern char signupDialString[];
extern char signupChatState[];
extern int signupModemFd;
extern NgPpp *signupIface;
extern NgIface signupSerialDev;
extern char signupPppMem[];
extern char signupDevTable[];
extern char signupVjSlots[];
extern char ngNetDrv_AHDLC[];
extern char ngProto_IP[];
extern char ngProto_PPP[];
extern char ngProto_RAWIP[];
extern char ngProto_TCP[];
extern char ngProto_UDP[];
extern char ngSerDrv_Trisignal[];
extern const char signupIfaceName[];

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

void *Signup_AllocStackMem(int size);

void *(*signupAlloc)(int) = 0;
void (*signupFree)(void *) = 0;
int signupSocket = -1;
int signupIfaceOpen = 0;
int signupPppStopping = 0;
int signupModemOpen = 0;
long *signupReply = 0;
char *signupReplyPos = 0;
unsigned int signupReplyLen = 0;
int signupReplyDone = 0;
char *signupSendPos = 0;
unsigned int signupSendLeft = 0;
int signupServerError = 0;
char *signupErrorText = 0;
char *signupRequest = 0;
char *signupResult = 0;
char signupHost[] = "quakeiii.signup.regserv.com";
short signupPort = 674;
char signupPppUser[] = "reg1@segareg";
char signupPppPass[] = "no,can.du";
char signupToneDial[] = "ATDT";
char signupPulseDial[] = "ATDP";
char signupPhone[] = "8777007705";
chatEnt_t signupChat[] = {
    {"ATZ", "OK", 0, 1, 0, 5},
    {"ATM1", "OK", 0, 2, 0, 5},
    {"ATH0", "OK", 0, 3, 0, 5},
    {signupDialString, "CONNECT", 0, -1, 0, 60},
    {0, "NO CARRIER", 0, -1, -10031, 0},
    {0, "NO ANSWER", 0, -1, -10032, 0},
    {0, "NO DIALTONE", 0, -1, -10033, 0},
    {0, "NO DIAL TONE", 0, -1, -10033, 0},
    {0, "BUSY", 0, -1, -10034, 0},
    {0, 0, 0, -1, -10035, 0},
};
int signupLinkState = 1;
int signupState = 7;
int signupQuitSent = 0;
void *signupSerialRecvBuf = 0;
void *signupSerialSendBuf = 0;
void *signupSocketTable = 0;
void *signupTcpTable = 0;
NGbufdesc signupStackConfig[] = {
    {0xfe00, (void *)32},
    {0xfe03, (void *)Signup_AllocStackMem},
    {0xfe01, (void *)14},
    {0xfe02, (void *)1500},
    {0xfe05, (void *)8},
    {0xfe06, 0},
    {0xfe09, (void *)781250},
    {0xfe12, (void *)4},
    {0xfe13, signupDevTable},
    {0xff01, ngProto_TCP},
    {0x420, (void *)8},
    {0x421, 0},
    {0xff01, ngProto_UDP},
    {0xff01, ngProto_RAWIP},
    {0xff01, ngProto_IP},
    {0xff01, ngProto_PPP},
    {0xff03, &signupSerialDev},
    {0xff04, ngSerDrv_Trisignal},
    {0xc, (void *)115200},
    {0xd, (void *)50000000},
    {0x10, 0},
    {0x11, (void *)2048},
    {0x12, 0},
    {0x13, (void *)2048},
    {0xff05, signupPppMem},
    {0xff04, ngNetDrv_AHDLC},
    {0x100, (void *)signupIfaceName},
    {0x10e, signupChat},
    {0x300, &signupSerialDev},
    {0x306, (void *)-1},
    {0x320, (void *)-1},
    {0x321, (void *)-1},
    {0x324, 0},
    {0x327, (void *)-1},
    {0x328, (void *)-1},
    {0x338, signupPppUser},
    {0x339, signupPppPass},
    {0x333, (void *)-1},
    {0x334, signupVjSlots},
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
char signupHello[12] = {0, 0, 0, 8, 'S', 'E', 'G', 'A', 0, 1, 0, 1};
/* The server reply in memory order: length 8, "GNTY", then 1, all big-endian. */
long signupHelloReply[3] = {0x08000000, 0x59544e47, 0x01000000};
char signupQuit[8] = {0, 0, 0, 4, 'Q', 'U', 'I', 'T'};
void *signupSysCfgWork = 0;
char signupHexDigits[16] = {'0', '1', '2', '3', '4', '5', '6', '7', '8', '9',
                       'A', 'B', 'C', 'D', 'E', 'F'};

char *Signup_CopyStr(char *d, const char *s);
char *Signup_CopyStrN(char *d, const char *s, int n);
int Signup_GetConsoleId(char *out);
int Signup_HasBadChar(const unsigned char *s, const unsigned char *set);
int Signup_BadDate(const char *s);
void Signup_CloseLink(void);
int Signup_Connect(void);
int Signup_PollConnect(void);
int Signup_CheckHello(void);
void Signup_SendRequest(void);
int Signup_ParseReply(void);
int Signup_CheckServerError(void);

#pragma inline(Signup_SocketError, Signup_SerialRoom, Signup_ResetReply, Signup_SendQuit, Signup_SendHello)
void Signup_SocketError(void);
int Signup_SerialRoom(void);
void Signup_ResetReply(void);
void Signup_SendQuit(void);
void Signup_SendHello(void);

int Signup_Start(DialCfg *c)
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

    p = signupDialString;
    if (c->alt)
        p = Signup_CopyStr(p, signupPulseDial);
    else
        p = Signup_CopyStr(p, signupToneDial);
    if (c->callwait.s) {
        if (c->callwait.n == USE_STRLEN)
            c->callwait.n = strlen((char *)c->callwait.s);
        if (c->callwait.n > 15)
            c->callwait.n = 15;
        p = Signup_CopyStrN(p, (char *)c->callwait.s, c->callwait.n);
    }
    if (c->outside.s) {
        if (c->outside.n == USE_STRLEN)
            c->outside.n = strlen((char *)c->outside.s);
        if (c->outside.n > 15)
            c->outside.n = 15;
        p = Signup_CopyStrN(p, (char *)c->outside.s, c->outside.n);
    }
    if (c->longdist.s) {
        if (c->longdist.n == USE_STRLEN)
            c->longdist.n = strlen((char *)c->longdist.s);
        if (c->longdist.n > 31)
            c->longdist.n = 31;
        p = Signup_CopyStrN(p, (char *)c->longdist.s, c->longdist.n);
    }
    Signup_CopyStr(p, signupPhone);
    Signup_GetConsoleId(id);

    size = 0;
    FLEN(c->user)
    FLEN(c->pass)
    FLEN(c->first)
    FLEN(c->last)
    FLEN(c->addr)
    FLEN(c->addr2)
    FLEN(c->city)
    FLEN(c->state)
    FLEN(c->email)
    FLEN(c->area)
    FLEN(c->phone)
    FLEN(c->birth)
    size += 24;
    len = size - 4;

    do {
        if (!c->user.s || !c->user.n) {
            ret = -10013;
            break;
        }
        if (c->user.n < 5) {
            ret = -10014;
            break;
        }
        if (Signup_HasBadChar(c->user.s, (const unsigned char *)"az09")) {
            ret = -10015;
            break;
        }
        if (!c->pass.s || !c->pass.n) {
            ret = -10016;
            break;
        }
        if (c->pass.n < 6) {
            ret = -10017;
            break;
        }
        if (!c->first.s || !c->first.n) {
            ret = -10018;
            break;
        }
        if (!c->last.s || !c->last.n) {
            ret = -10019;
            break;
        }
        if ((!c->addr.s || !c->addr.n) && (!c->addr2.s || !c->addr2.n)) {
            ret = -10020;
            break;
        }
        if (!c->city.s || !c->city.n) {
            ret = -10021;
            break;
        }
        if (!c->state.s || !c->state.n) {
            ret = -10022;
            break;
        }
        if (Signup_HasBadChar(c->state.s, (const unsigned char *)"AZ")) {
            ret = -10023;
            break;
        }
        if (!c->area.s || !c->area.n) {
            ret = -10024;
            break;
        }
        if (c->area.n != 3 || Signup_HasBadChar(c->area.s, (const unsigned char *)"09")) {
            ret = -10025;
            break;
        }
        if (!c->phone.s || !c->phone.n) {
            ret = -10026;
            break;
        }
        if (c->phone.n != 7 || Signup_HasBadChar(c->phone.s, (const unsigned char *)"09")) {
            ret = -10027;
            break;
        }
        if (!c->birth.s || !c->birth.n) {
            ret = -10028;
            break;
        }
        if (Signup_BadDate((char *)c->birth.s)) {
            ret = -10029;
            break;
        }
        h = (unsigned long *)(*signupAlloc)(size);
        signupRequest = (char *)h;
        p = (char *)h;
        tmp = len;
        ((unsigned long *)p)[0] = ngBSwap32(tmp);
        ((unsigned long *)p)[1] = 0x4157454e;
        p += 8;
        PUTSTR(c->user)
        PUTSTR(c->pass)
        PUTSTR(c->first)
        PUTSTR(c->last)
        PUTSTR(c->addr)
        PUTSTR(c->addr2)
        PUTSTR(c->city)
        PUTSTR(c->state)
        PUTSTR(c->email)
        PUTSTR(c->area)
        PUTSTR(c->phone)
        tmp = 12;
        tmp = ngBSwap32(tmp);
        PUTL(p, tmp);
        p = Signup_CopyStr(p, id);
        PUTSTR(c->birth)
        signupState = 7;
        signupQuitSent = 0;
        signupLinkState = 2;
        ret = 2;
    } while (0);
    return ret;
}

void Signup_SocketError(void)
{
    signupError = ngGlobalErrno;
    if (signupError != -24)
        signupLinkState = 18;
}

void Signup_RunLink(void)
{
    int ret;
    int a;
    unsigned int b;
    FdSet fds;
    TimeVal tv;
    unsigned int i;

    if (signupLinkState != 1) {
        ngYield();
        switch (signupLinkState) {
        case 2:
            ret = ngDevioOpen(&signupSerialDev, 0, &signupModemFd);
            if (ret)
                goto fail;
            signupModemOpen = 1;
            ret = 4;
            ngDevioIoctl(signupModemFd, 0x101, 10, &a, &ret);
            a |= 6;
            ngDevioIoctl(signupModemFd, 0x101, 9, &a, &ret);
            ret = ngModemInit(signupChatState, signupModemFd, signupChat);
            signupLinkState = 3;
            break;
        case 3:
            ret = ngModemPoll(signupChatState);
            if (ret == 0)
                signupLinkState = 4;
            else {
                if (ret == -6)
                    break;
fail:
                signupLinkState = 18;
                if (0) a = signupLinkState;
                signupError = ret;
                break;
            }
            break;
        case 4:
            if (0) ret = signupLinkState;
            ret = ngIfOpen();
            ret = ngPppStart(signupIface);
            signupLinkState = 5;
            break;
        case 5:
            if ((ret = ngPppGetState(signupIface)) == 1) {
                signupLinkState = 18;
                signupError = -10036;
                return;
            }
            if (ret == 0x100) {
                signupLinkState = 6;
                signupIfaceOpen = 1;
                { unsigned int x_ = signupIface->a, y_ = signupIface->b; ret = ngDnsInit(0, x_, y_); }
                ret = ngADnsInit(4, signupDnsWork);
            }
            break;
        case 6:
            if ((ret = ngPppGetState(signupIface)) == 1) {
                signupLinkState = 18;
                signupError = -10037;
                break;
            } else {
                if (signupSocket == -1)
                    break;
                a = Signup_SerialRoom(), b = signupSendLeft;
                if (b > 0) {
                    if (a >= 16) {
                        if (0) { goto done; }
                        if (b < (unsigned int)a)
                            a = sendto(signupSocket, signupSendPos, b, 0, 0, 0);
                        else
                            a = sendto(signupSocket, signupSendPos, a, 0, 0, 0);
                        if (a < 0) {
                            Signup_SocketError();
                            break;
                        }
                        if ((signupSendLeft -= a) == 0)
                            signupSendPos = 0;
                    }
                }
                if (!signupReplyDone) {
                    for (i = 0; i < sizeof(FdSet); i += 4)
                        *(unsigned long *)((char *)&fds + i) = 0;
                    FD_SET(signupSocket, &fds);
                    memset(&tv, 0, sizeof(tv));
                    ret = selectsocket(signupSocket + 1, &fds, 0, 0, &tv);
                    if (ret) {
                        if (FD_ISSET(signupSocket, &fds)) {
                            if (ioctlsocket(signupSocket, 0x4004667f, &ret) < 0) {
                                Signup_SocketError();
                                break;
                            } else {
                                if (ret == 0) {
                                    if (signupQuitSent)
                                        signupError = 10004;
                                    else
                                        signupError = -10012;
                                    signupLinkState = 18;
                                    return;
                                }
                                if (signupReplyPos == 0) {
                                    b = (unsigned int)(unsigned long)signupReply;
                                    if ((unsigned int)ret > 8)
                                        ret = 8;
                                    ret = recvfrom(signupSocket, signupReply, ret, 0, 0, 0);
                                    if (ret < 0) {
                                        Signup_SocketError();
                                        break;
                                    }
                                    signupReplyLen = ret;
                                    a = *(long *)(unsigned long)b;
                                    signupReplyLeft = ngBSwap32(a) - signupReplyLen + 4;
                                    if (signupReplyLeft == 0) {
                                        signupReplyDone = 1;
                                        goto done;
                                    } else
                                        signupReplyPos = (char *)signupReply + signupReplyLen;
                                } else {
                                    b = signupReplyLeft;
                                    if ((unsigned int)ret < b) {
                                        ret = recvfrom(signupSocket, signupReplyPos, ret, 0, 0, 0);
                                        if (ret < 0) {
                                            Signup_SocketError();
                                            return;
                                        }
                                        signupReplyPos += ret;
                                        signupReplyLen += ret;
                                        signupReplyLeft -= ret;
                                    } else {
                                        ret = recvfrom(signupSocket, signupReplyPos, b, 0, 0, 0);
                                        if (ret < 0) {
                                            Signup_SocketError();
                                        } else {
                                            signupReplyLen += ret;
                                            signupReplyPos = 0;
                                            signupReplyLeft = 0;
                                            signupReplyDone = 1;
                                        }
                                    }
                                }
                            }
                        } else {
                            signupError = -10010;
                            signupLinkState = 18;
                        }
                    }
                }
            }
            goto done;
        case 18:
            if (signupIfaceOpen) {
                if (!signupPppStopping) {
                    ngPppStop(signupIface);
                    /* volatile is only for the match: it gives the original's register order. */
                *(volatile int *)&signupPppStopping = 1;
                    return;
                }
                ret = ngPppGetState(signupIface);
                if (ret >= 0) {
                    if (ret != 1)
                        break;
                }
            }
            Signup_CloseLink();
            signupLinkState = 19;
            break;
        case 19:
            return;
        }
    }
done:;
}

int Signup_Run(void)
{
    int ret;

    Signup_RunLink();
    if ((ret = signupLinkState) == 19)
        return signupError;
    if (ret != 6)
        return ret;
    switch (signupState) {
    case 1:
        signupSendPos = 0;
        signupSendLeft = 0;
        signupReplyDone = 0;
        break;
    case 7:
        ret = ngADnsGetTicket(&signupDnsTicket, signupHost);
        if (ret == 0) {
            signupState = 8;
            break;
        }
        goto dnsfail;
    case 8:
        if ((ret = ngADnsPoll(&signupDnsAnswer)) != -6) {
            if (signupDnsAnswer.id == signupDnsTicket.id) {
                if (ret == 0 && signupDnsAnswer.h && signupDnsAnswer.h->h_addr_list[0]) {
                    signupServerAddr = *(unsigned long *)signupDnsAnswer.h->h_addr_list[0];
                    signupState = 9;
                    ngADnsReleaseTicket(&signupDnsTicket);
                    break;
                }
                ngADnsReleaseTicket(&signupDnsTicket);
dnsfail:
                signupLinkState = 18;
                signupError = -10007;
                return 18;
            }
        }
        break;
    case 9:
        switch (signupError = Signup_Connect()) {
        case 0:
            signupState = 11;
            break;
        case -24:
            signupState = 10;
            break;
        default:
            return signupLinkState;
            break;
        }
        break;
    case 10:
        switch (signupError = Signup_PollConnect()) {
        case 0:
            signupState = 11;
            break;
        case -24:
            break;
        default:
            return signupLinkState;
        }
        break;
    case 11:
        Signup_SendHello();
        signupState = 12;
        break;
    case 12:
        if (signupSendLeft == 0)
            signupState = 13;
        break;
    case 13:
        switch (signupError = Signup_CheckHello()) {
        case 0:
            signupState = 14;
            break;
        case -24:
            break;
        default:
            return signupLinkState = 18;
        }
        break;
    case 14:
        Signup_SendRequest();
        signupState = 15;
        break;
    case 15:
        switch (signupError = Signup_ParseReply()) {
        case 0:
            signupState = 16;
            break;
        case -24:
            break;
        default:
            signupLinkState = 18;
            return signupLinkState;
        }
        break;
    case 16:
        (*signupFree)(signupRequest);
        signupRequest = 0;
        Signup_SendQuit();
        signupState = 17;
        signupQuitSent = 1;
        break;
    case 17:
        if (signupSendLeft == 0)
            signupState = 1;
        break;
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
        break;
    }
    return signupState;
}

int Signup_Cancel(void)
{
    signupState = 1;
    Signup_CloseLink();
    return signupLinkState = 1;
}

void Signup_Shutdown(void)
{
    Signup_CloseLink();
    ngExit(0);
    if (signupStackMem) {
        (*signupFree)(signupStackMem);
        signupStackMem = 0;
    }
    (*signupFree)(signupSysCfgWork);
    (*signupFree)(signupTcpTable);
    (*signupFree)(signupSocketTable);
    (*signupFree)(signupSerialSendBuf);
    (*signupFree)(signupSerialRecvBuf);
    (*signupFree)(signupErrorText);
    (*signupFree)(signupReply);
}

char *Signup_GetResult(void)
{
    return signupResult;
}

int Signup_GetErrorText(char *dst)
{
    char *s;
    unsigned int n;

    switch (signupError) {
    case -10008:
        s = signupErrorText;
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

void *Signup_AllocStackMem(int size)
{
    void *p;

    p = (*signupAlloc)(size);
    signupStackMem = p;
    return p;
}

int Signup_Connect(void)
{
    SockAddrIn sa;
    int fl;
    if (0) { sa.addr = signupServerAddr; }
    signupSocket = socket(2, 1, 0);
    if (0) { fl += fl; }
    if (signupSocket == -1)
        goto fail;
    fl = fcntlsocket(signupSocket, 3, 0);
    if (0.0f) { fl = 5; }
    if (fl < 0)
        goto fail;
    fl |= 4;
    if (fcntlsocket(signupSocket, 4, fl) < 0) {
        if (0) { signupError = -10010; }
fail:
        signupError = -10010;
        return -10010;
    }
    memset(&sa, 0, sizeof(sa));
    sa.family = 2;
    if (0) { signupError = -10010; }
    sa.port = ngBSwap16(signupPort);
    sa.addr = signupServerAddr;
    signupError = connect(signupSocket, &sa, sizeof(sa));
    if (signupError < 0) {
        signupError = ngGlobalErrno;
        if (signupError != -24)
            signupLinkState = 18;
    }
    return signupError;
}

int Signup_PollConnect(void)
{
    FdSet rfds;
    FdSet wfds;
    TimeVal tv;
    NgSock *so;
    int ret;

    rfds.fds_bits[0] = 0;
    FD_SET(signupSocket, &rfds);
    wfds = rfds;
    memset(&tv, 0, sizeof(tv));
    ret = selectsocket(signupSocket + 1, &rfds, &wfds, 0, &tv);
    if (ret == 0)
        return -24;
    if (FD_ISSET(signupSocket, &rfds) || FD_ISSET(signupSocket, &wfds)) {
        so = ngFdGetPtr(signupSocket, 1);
        if (so->err) {
            signupError = so->err;
            signupLinkState = 18;
        } else {
            signupError = 0;
            Signup_ResetReply();
        }
    } else {
        signupError = -10010;
        signupLinkState = 18;
        goto done;
    }
done:
    return signupError;
}

void Signup_SendHello(void)
{
    signupSendPos = signupHello;
    signupSendLeft = 12;
}

int Signup_CheckHello(void)
{
    long *p;

    if (signupReplyDone) {
        p = signupReply;
        Signup_ResetReply();
        if (Signup_CheckServerError())
            return -10008;
        if (p[0] != signupHelloReply[0])
            goto bad;
        if (p[1] != signupHelloReply[1])
            goto bad;
        if (p[2] != signupHelloReply[2])
            goto bad;
        return 0;
bad:
        return -10009;
    }
    return -24;
}

void Signup_SendRequest(void)
{
    long n;

    n = *(long *)signupRequest;
    n = ngBSwap32(n);
    signupSendLeft = n + 4;
    signupSendPos = signupRequest;
}

int Signup_ParseReply(void)
{
    long *p;
    char *s;
    char *d;
    long tmp;
    char *cp;
    int cnt;
    int n;
    if (signupReplyDone) {
        p = signupReply;
        Signup_ResetReply();
        if (Signup_CheckServerError())
            return -10008;
        if (p[1] == 0x444f4f47) {
            signupResult = (char *)(*signupAlloc)(signupReplyLen);
            s = (char *)p + 12;
            d = signupResult;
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

int Signup_CheckServerError(void)
{
    long *p;
    long tmp;
    unsigned int n;

    p = signupReply;
    if (p[1] != 0x52524541)
        return 0;
    if (!signupServerError) {
        tmp = p[2];
        signupServerError = ngBSwap32(tmp);
        tmp = p[3];
        n = ngBSwap32(tmp);
        if (n > signupReplyLen)
            n = signupReplyLen;
        if (n > 0xfb)
            n = 0xfb;
        *(long *)signupErrorText = signupServerError;
        memcpy(signupErrorText + 4, p + 4, n);
        signupErrorText[n + 4] = 0;
    }
    return 1;
}

char *Signup_CopyStr(char *d, const char *s)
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

char *Signup_CopyStrN(char *d, const char *s, int n)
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

int Signup_SerialRoom(void)
{
    return signupSerialDev.tail - signupSerialDev.head;
}

void Signup_ResetReply(void)
{
    signupReplyDone = 0;
    signupReplyPos = 0;
}

void Signup_SendQuit(void)
{
    signupSendPos = signupQuit;
    signupSendLeft = 8;
}

int Signup_GetConsoleId(char *out)
{
    char id[8];
    int i;
    char *b;
    char c;
    char hi;
    int ret;
    char lo;

    syCfgInit(signupSysCfgWork);
    ret = syCfgGetIndividualID(id);
    b = &id[5];
    i = 6;
    do {
        c = *b--;
        hi = (c & 0xf0) >> 4;
        *out++ = signupHexDigits[(int)hi];
        lo = c & 0x0f;
        *out++ = signupHexDigits[(int)lo];
        i--;
    } while (i);
    *out = 0;
    syCfgExit();
    return ret;
}

int Signup_HasBadChar(const unsigned char *s, const unsigned char *set)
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

int Signup_BadDate(const char *s)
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

void Signup_CloseLink(void)
{
    int v;
    int len;

    if (signupSocket != -1) {
        closesocket(signupSocket);
        ngYield();
        signupSocket = -1;
    }
    if (signupIfaceOpen) {
        ngIfClose(signupIface);
        ngYield();
        signupIfaceOpen = 0;
        signupPppStopping = 0;
    }
    if (signupModemOpen) {
        len = 4;
        ngDevioIoctl(signupModemFd, 0x101, 10, &v, &len);
        v &= ~2;
        ngDevioIoctl(signupModemFd, 0x101, 9, &v, &len);
        ngDevioClose(signupModemFd);
        ngYield();
        signupModemOpen = 0;
    }
    if (signupRequest) {
        (*signupFree)(signupRequest);
        signupRequest = 0;
    }
}
