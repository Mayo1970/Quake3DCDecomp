/* DC network core: NexGen sockets, DNS cache and master lookup; the modem and LAN units drive the link. */
#define NULL ((void *)0)
#define strcpy _builtin_strcpy
#define ERR_FATAL 0
#define AF_INET 2
#define SOCK_DGRAM 2
#define PORT_ANY -1
#define EWOULDBLOCK -6
#define NG_MEMSIZE 0x18000
#define MAX_DNSCACHE 12
#define NUM_MASTERS 4

typedef enum {qfalse, qtrue} qboolean;
typedef unsigned char byte;

typedef enum {
    NA_BOT,
    NA_BAD,
    NA_LOOPBACK,
    NA_IP
} netadrtype_t;

typedef struct {
    netadrtype_t type;
    byte ip[4];
    unsigned short port;
} netadr_t;

typedef struct {
    qboolean allowoverflow;
    qboolean overflowed;
    byte *data;
    int maxsize;
    int cursize;
    int readcount;
    int bit;
} msg_t;

typedef struct {
    char pad0[32];
    int integer;
} cvar_t;

struct sockaddr_in {
    unsigned char sin_len;
    unsigned char sin_family;
    unsigned short sin_port;
    int sin_addr;
    char sin_zero[8];
};

struct hostent {
    char *h_name;
    char **h_aliases;
    int h_addrtype;
    int h_length;
    char **h_addr_list;
};

struct in_addr {
    unsigned long s_addr;
};

typedef struct {
    char name[64];
    struct in_addr addr;
    int time;
} dnsCache_t;

typedef struct {
    char id;
    struct hostent *host;
} dnsResult_t;

extern int ngGlobalErrno;

int fn_8c057fb0(void);
void Com_DPrintf(const char *fmt, ...);
void Com_Error(int level, const char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Q_stricmp(const char *s1, const char *s2);
void *Hunk_Alloc(int size, const char *name);
cvar_t *Cvar_Get(const char *var_name, const char *value, int flags);
void Cvar_Set(const char *var_name, const char *value);
char *NET_AdrToString(netadr_t *a);
unsigned long strlen(const char *s);
int atoi(const char *s);
void *memset(void *d, int c, unsigned long n);
int socket(int domain, int type, int protocol);
int fcntlsocket(int s, int cmd, ...);
int bind(int s, struct sockaddr_in *addr, int len);
int closesocket(int s);
int recvfrom(int s, void *buf, int len, int flags, struct sockaddr_in *from, int *fromlen);
int sendto(int s, const void *buf, int len, int flags, struct sockaddr_in *to, int tolen);
unsigned short ngBSwap16(unsigned short x);
void ngYield(void);
int ngADnsInit(int count, void *buf);
int ngADnsGetTicket(char *id, const char *name);
int ngADnsReleaseTicket(char *id);
int ngADnsPoll(dnsResult_t *res);
void fn_8c0511f2(void);
void fn_8c051be8(void);
void fn_8c051594(void);
void fn_8c051dd8(void);
void fn_8c051616(int arg);
void fn_8c051e58(int arg);
int fn_8c051526(void);
int fn_8c051d26(void);
int fn_8c051d58(void);
void fn_8c052638(void);

char *g_8c101018[NUM_MASTERS] = {
    "master.id-q3a.games.sega.net",
    "master.quake3arena.com",
    "authorize.quake3arena.com",
    "motd.id-q3a.games.sega.net"
};
int g_8c101028 = -1;

int g_8c2e130c;
int g_8c2e1310;
cvar_t *g_8c2e1314;
int g_8c2e1318;
int g_8c2e131c;
int g_8c2e1320;
int g_8c2e1324;
char g_8c2e1328[0x4a0];
char g_8c2e17c8[0x6a0];
int g_8c2e1e68;
int g_8c2e1e6c;
int g_8c2e1e70;
int g_8c2e1e74;
int g_8c2e1e78;
int g_8c2e1e7c;
char g_8c2e1e80[32];
char g_8c2e1ea0[16];
void *g_8c2e1eb0;
int g_8c2e1eb4;
int g_8c2e1eb8;
dnsCache_t g_8c2e1ebc[MAX_DNSCACHE];
char g_8c2e221c[0x2c0];
dnsResult_t g_8c2e24dc;
char g_8c2e24e4[NUM_MASTERS];

int fn_8c051fa0(const char *name, int *addr)
{
    int i;
    int slot;
    int oldest;
    byte b[4];

    slot = -1;
    for (i = 0; i < MAX_DNSCACHE; i++) {
        if (!g_8c2e1ebc[i].name[0]) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        oldest = 0x7fffffff;
        for (i = 0; i < MAX_DNSCACHE; i++) {
            if (oldest > g_8c2e1ebc[i].time) {
                oldest = g_8c2e1ebc[i].time;
                slot = i;
            }
        }
        if (slot < 0) {
            slot = 0;
        }
    }
    Q_strncpyz(g_8c2e1ebc[slot].name, name, 64);
    g_8c2e1ebc[slot].addr = *(struct in_addr *)addr;
    g_8c2e1ebc[slot].time = fn_8c057fb0();
    *(int *)b = *addr;
    Com_DPrintf("resolved %s to %d.%d.%d.%d\n", name, b[0], b[1], b[2], b[3]);
    return slot;
}

qboolean fn_8c0520e6(const char *s, unsigned int *out)
{
    int len;
    int i;
    int n;
    int c;
    char *start;
    int v;
    char buf[16];
    byte b[4];

    len = strlen(s);
    if (len >= 7) {
        if (len <= 15) {
            strcpy(buf, s);
            i = 0;
            n = 0;
            start = buf;
            for (;;) {
                for (; i <= len; i++) {
                    c = buf[i];
                    if (c >= '0' && c <= '9') {
                    } else {
                        break;
                    }
                }
                if (start == &buf[i]) {
                    break;
                }
                if (c == '.') {
                    buf[i] = 0;
                } else if (c) {
                    break;
                }
                v = atoi(start);
                if (v < 0) {
                    break;
                } else if (v > 255) {
                    break;
                }
                if (n < 4) {
                    b[n] = v;
                }
                i++;
                n++;
                start = &buf[i];
            }
            if (n == 4) {
                *out = *(unsigned int *)b;
                return qtrue;
            }
        }
    }
    *out = 0;
    return qfalse;
}

void *fn_8c0521cc(unsigned int size)
{
    if (size > NG_MEMSIZE) {
        Com_Error(ERR_FATAL, "NG_Alloc: memory underflow");
    }
    return g_8c2e1eb0;
}

int fn_8c0521e8(void)
{
    int t;

    if (g_8c2e1eb8) {
        if (g_8c2e1eb4 > g_8c2e1eb8) {
            t = g_8c2e1eb4 - g_8c2e1eb8;
        } else {
            t = fn_8c057fb0() - g_8c2e1eb8;
        }
        t /= 1000;
    } else {
        t = 0;
    }
    return t;
}

int fn_8c052222(int port)
{
    int s;
    struct sockaddr_in addr;

    Com_DPrintf("IP socket: port:%d\n", port);
    if ((s = socket(AF_INET, SOCK_DGRAM, 0)) == -1) {
        Com_DPrintf("NET_IPSocket: socket err: %d\n", ngGlobalErrno);
        return -1;
    }
    fcntlsocket(s, 4, 4);
    addr.sin_addr = 0;
    addr.sin_family = AF_INET;
    addr.sin_len = sizeof(addr);
    if (port == PORT_ANY) {
        addr.sin_port = 0;
    } else {
        addr.sin_port = ngBSwap16((unsigned short)port);
    }
    if (bind(s, &addr, sizeof(addr)) == -1) {
        Com_DPrintf("NET_IPSocket: bind err: %d\n", ngGlobalErrno);
        return -1;
    }
    return s;
}

void fn_8c0522f2(void)
{
    int r;
    int slot;
    int i;

    ngYield();
    if (!g_8c2e1310) {
        return;
    }
    if (fn_8c057fb0() - g_8c2e1e68 >= 180000) {
        g_8c2e130c = 1;
        fn_8c052638();
        return;
    }
    if (fn_8c057fb0() - g_8c2e1e68 <= 1000) {
        return;
    }
    if (!g_8c2e1324) {
        fn_8c0511f2();
    } else {
        fn_8c051be8();
    }
    switch (g_8c2e1310) {
    case 6:
        ngADnsInit(4, g_8c2e221c);
        for (i = 0; i < NUM_MASTERS; i++) {
            r = ngADnsGetTicket(&g_8c2e24e4[i], g_8c101018[i]);
            if (r) {
                break;
            }
        }
        if (!r) {
            g_8c2e1e68 = fn_8c057fb0();
            g_8c2e1310 = 7;
        } else {
            g_8c2e1e78 = 0;
            g_8c2e1e7c = 0;
            g_8c2e1310 = 8;
        }
        break;
    case 7:
        r = ngADnsPoll(&g_8c2e24dc);
        if (r != EWOULDBLOCK) {
            for (i = 0; i < NUM_MASTERS; i++) {
                if (g_8c2e24dc.id == g_8c2e24e4[i]) {
                    if (r == 0 && g_8c2e24dc.host && g_8c2e24dc.host->h_addr_list[0]) {
                        slot = fn_8c051fa0(g_8c101018[i], (int *)g_8c2e24dc.host->h_addr_list[0]);
                        g_8c2e1ebc[slot].time = 0x7fffffff;
                    }
                    ngADnsReleaseTicket(&g_8c2e24e4[i]);
                }
            }
        }
        for (i = 0; i < NUM_MASTERS; i++) {
            if (!g_8c2e1ebc[i].name[0]) {
                break;
            }
        }
        if (i >= NUM_MASTERS || fn_8c057fb0() - g_8c2e1e68 >= 15000) {
            if (!i) {
                g_8c2e1e78 = 0;
                g_8c2e1e7c = 0;
            }
            for (i = 0; i < NUM_MASTERS; i++) {
                ngADnsReleaseTicket(&g_8c2e24e4[i]);
            }
            g_8c2e1310 = 8;
        }
        break;
    }
}

void fn_8c052638(void)
{
    if (g_8c2e1310) {
        if (g_8c101028 != -1) {
            closesocket(g_8c101028);
            g_8c101028 = -1;
            g_8c2e1e78 = 0;
        }
        memset(g_8c2e1ebc, 0, sizeof(g_8c2e1ebc));
        g_8c2e1eb4 = fn_8c057fb0();
        if (!g_8c2e1324) {
            fn_8c051594();
        } else {
            fn_8c051dd8();
        }
        Cvar_Set("net_whoami", "");
        g_8c2e1310 = 0;
    }
}

void fn_8c0526a0(int arg)
{
    if (g_8c2e1310) {
        return;
    }
    memset(g_8c2e1eb0, 0, NG_MEMSIZE);
    if (!g_8c2e1324) {
        fn_8c051616(arg);
    } else {
        fn_8c051e58(arg);
    }
    g_8c2e1eb4 = 0;
    g_8c2e1eb8 = fn_8c057fb0();
    g_8c2e1e68 = g_8c2e1eb8;
    g_8c2e130c = 0;
    g_8c2e1310 = 1;
    Cvar_Set("net_whoami", "");
}

void fn_8c052754(void)
{
    fn_8c052638();
}

int fn_8c052758(void)
{
    if (!g_8c2e1324) {
        return fn_8c051526();
    } else {
        return fn_8c051d26();
    }
}

int fn_8c05276c(void)
{
    return g_8c2e1324;
}

void fn_8c052772(void)
{
    g_8c2e1314 = Cvar_Get("net_whoami", "", 0);
    g_8c2e1eb0 = Hunk_Alloc(NG_MEMSIZE, "net");
    if (fn_8c051d58()) {
        g_8c2e1324 = 1;
    } else {
        g_8c2e1324 = 0;
    }
}

qboolean fn_8c0527aa(const char *s, netadr_t *a)
{
    int i;
    unsigned int now;
    int start;
    int r;
    int found;
    struct hostent *h;
    byte ip[4];
    unsigned int tmp;

    if (s[0] >= '0' && s[0] <= '9') {
        if (fn_8c0520e6(s, &tmp)) {
            *(int *)ip = *(int *)&tmp;
        } else {
            return qfalse;
        }
    } else {
        if (g_8c101028 == -1 || !g_8c2e1e78) {
            return qfalse;
        }
        for (i = 0; i < MAX_DNSCACHE; i++) {
            if (g_8c2e1ebc[i].name[0] && !Q_stricmp(s, g_8c2e1ebc[i].name)) {
                *(int *)ip = g_8c2e1ebc[i].addr.s_addr;
                now = fn_8c057fb0();
                if ((unsigned int)g_8c2e1ebc[i].time < now) {
                    g_8c2e1ebc[i].time = now;
                }
                goto done;
            }
        }
        ngADnsInit(1, g_8c2e221c);
        r = ngADnsGetTicket(g_8c2e24e4, s);
        if (r) {
            return qfalse;
        }
        found = 0;
        start = fn_8c057fb0();
        for (;;) {
            ngYield();
            r = ngADnsPoll(&g_8c2e24dc);
            if (r != 0 && r != EWOULDBLOCK) {
                break;
            }
            if (r == 0 && g_8c2e24dc.id == g_8c2e24e4[0]) {
                h = g_8c2e24dc.host;
                if (h && h->h_addr_list[0]) {
                    fn_8c051fa0(s, (int *)h->h_addr_list[0]);
                    *(int *)ip = *(int *)g_8c2e24dc.host->h_addr_list[0];
                    found = 1;
                    break;
                }
            }
            if (fn_8c057fb0() - start >= 15000) {
                break;
            }
        }
        ngADnsReleaseTicket(g_8c2e24e4);
        if (!found) {
            return qfalse;
        }
    }
done:
    a->type = NA_IP;
    a->port = 0;
    *(int *)a->ip = *(int *)ip;
    return qtrue;
}

qboolean fn_8c052986(netadr_t *net_from, msg_t *net_message)
{
    int ret;
    int fromlen;
    struct sockaddr_in from;

    if (g_8c101028 == -1) {
        return 0;
    }
    fromlen = sizeof(from);
    while (1) {
        ret = recvfrom(g_8c101028, net_message->data, net_message->maxsize, 0, &from, &fromlen);
        if (ret != -1) {
        } else {
            if (ngGlobalErrno == EWOULDBLOCK) {
                break;
            }
            Com_DPrintf("Sys_GetPacket: Error %d\n", ngGlobalErrno);
            g_8c2e1320++;
            break;
        }
        net_from->type = NA_IP;
        net_from->port = from.sin_port;
        *(int *)net_from->ip = from.sin_addr;
        if (ret >= net_message->maxsize) {
            Com_DPrintf("Oversize packet from %s\n", NET_AdrToString(net_from));
            continue;
        }
        net_message->cursize = ret;
        return 1;
    }
    return 0;
}

void fn_8c052a50(int length, const void *data, netadr_t *to)
{
    int ret;
    struct sockaddr_in addr;

    if (to->type != NA_IP) {
        Com_Error(ERR_FATAL, "Sys_SendPacket: bad address type");
    }
    if (g_8c101028 == -1) {
        return;
    }
    addr.sin_len = 0;
    addr.sin_family = AF_INET;
    addr.sin_port = to->port;
    addr.sin_addr = *(int *)to->ip;
    ret = sendto(g_8c101028, data, length, 0, &addr, sizeof(addr));
    if (ret == -1) {
        Com_DPrintf("Sys_SendPacket: err: %d len: %d\n", ngGlobalErrno, length);
        g_8c2e1320++;
        return;
    }
    g_8c2e1318++;
}
