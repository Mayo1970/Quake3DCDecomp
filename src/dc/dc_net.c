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

int Sys_Milliseconds(void);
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
void MDM_RunConnection(void);
void LAN_RunConnection(void);
void MDM_Disconnect(void);
void LAN_Disconnect(void);
void MDM_Connect(int arg);
void LAN_Connect(int arg);
int MDM_LinkStatus(void);
int LAN_LinkStatus(void);
int LAN_AdapterPresent(void);
void NET_Disconnect(void);

char *netHostNames[NUM_MASTERS] = {
    "master.id-q3a.games.sega.net",
    "master.quake3arena.com",
    "authorize.quake3arena.com",
    "motd.id-q3a.games.sega.net"
};
int ip_socket = -1;

int netError;
int netState;
cvar_t *net_whoami;
int netPacketsSent;
int g_8c2e131c;
int netSocketErrors;
int netUseLan;
char netSocketTable[0x4a0];
char netTcpTable[0x6a0];
int netStateTime;
int netLocalAddr;
int netLocalMask;
int netGateway;
int netDns1;
int netDns2;
char netPppUser[32];
char netPppPass[16];
void *netMemory;
int netDisconnectTime;
int netConnectTime;
dnsCache_t dnsCache[MAX_DNSCACHE];
char dnsWork[0x2c0];
dnsResult_t dnsResult;
char dnsTickets[NUM_MASTERS];

int NET_CacheDns(const char *name, int *addr)
{
    int i;
    int slot;
    int oldest;
    byte b[4];

    slot = -1;
    for (i = 0; i < MAX_DNSCACHE; i++) {
        if (!dnsCache[i].name[0]) {
            slot = i;
            break;
        }
    }
    if (slot < 0) {
        oldest = 0x7fffffff;
        for (i = 0; i < MAX_DNSCACHE; i++) {
            if (oldest > dnsCache[i].time) {
                oldest = dnsCache[i].time;
                slot = i;
            }
        }
        if (slot < 0) {
            slot = 0;
        }
    }
    Q_strncpyz(dnsCache[slot].name, name, 64);
    dnsCache[slot].addr = *(struct in_addr *)addr;
    dnsCache[slot].time = Sys_Milliseconds();
    *(int *)b = *addr;
    Com_DPrintf("resolved %s to %d.%d.%d.%d\n", name, b[0], b[1], b[2], b[3]);
    return slot;
}

qboolean NET_ParseIP(const char *s, unsigned int *out)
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

void *NG_Alloc(unsigned int size)
{
    if (size > NG_MEMSIZE) {
        Com_Error(ERR_FATAL, "NG_Alloc: memory underflow");
    }
    return netMemory;
}

int NET_ConnectedSeconds(void)
{
    int t;

    if (netConnectTime) {
        if (netDisconnectTime > netConnectTime) {
            t = netDisconnectTime - netConnectTime;
        } else {
            t = Sys_Milliseconds() - netConnectTime;
        }
        t /= 1000;
    } else {
        t = 0;
    }
    return t;
}

int NET_IPSocket(int port)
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

void NET_RunConnection(void)
{
    int r;
    int slot;
    int i;

    ngYield();
    if (!netState) {
        return;
    }
    if (Sys_Milliseconds() - netStateTime >= 180000) {
        netError = 1;
        NET_Disconnect();
        return;
    }
    if (Sys_Milliseconds() - netStateTime <= 1000) {
        return;
    }
    if (!netUseLan) {
        MDM_RunConnection();
    } else {
        LAN_RunConnection();
    }
    switch (netState) {
    case 6:
        ngADnsInit(4, dnsWork);
        for (i = 0; i < NUM_MASTERS; i++) {
            r = ngADnsGetTicket(&dnsTickets[i], netHostNames[i]);
            if (r) {
                break;
            }
        }
        if (!r) {
            netStateTime = Sys_Milliseconds();
            netState = 7;
        } else {
            netDns1 = 0;
            netDns2 = 0;
            netState = 8;
        }
        break;
    case 7:
        r = ngADnsPoll(&dnsResult);
        if (r != EWOULDBLOCK) {
            for (i = 0; i < NUM_MASTERS; i++) {
                if (dnsResult.id == dnsTickets[i]) {
                    if (r == 0 && dnsResult.host && dnsResult.host->h_addr_list[0]) {
                        slot = NET_CacheDns(netHostNames[i], (int *)dnsResult.host->h_addr_list[0]);
                        dnsCache[slot].time = 0x7fffffff;
                    }
                    ngADnsReleaseTicket(&dnsTickets[i]);
                }
            }
        }
        for (i = 0; i < NUM_MASTERS; i++) {
            if (!dnsCache[i].name[0]) {
                break;
            }
        }
        if (i >= NUM_MASTERS || Sys_Milliseconds() - netStateTime >= 15000) {
            if (!i) {
                netDns1 = 0;
                netDns2 = 0;
            }
            for (i = 0; i < NUM_MASTERS; i++) {
                ngADnsReleaseTicket(&dnsTickets[i]);
            }
            netState = 8;
        }
        break;
    }
}

void NET_Disconnect(void)
{
    if (netState) {
        if (ip_socket != -1) {
            closesocket(ip_socket);
            ip_socket = -1;
            netDns1 = 0;
        }
        memset(dnsCache, 0, sizeof(dnsCache));
        netDisconnectTime = Sys_Milliseconds();
        if (!netUseLan) {
            MDM_Disconnect();
        } else {
            LAN_Disconnect();
        }
        Cvar_Set("net_whoami", "");
        netState = 0;
    }
}

void NET_Connect(int arg)
{
    if (netState) {
        return;
    }
    memset(netMemory, 0, NG_MEMSIZE);
    if (!netUseLan) {
        MDM_Connect(arg);
    } else {
        LAN_Connect(arg);
    }
    netDisconnectTime = 0;
    netConnectTime = Sys_Milliseconds();
    netStateTime = netConnectTime;
    netError = 0;
    netState = 1;
    Cvar_Set("net_whoami", "");
}

void NET_Shutdown(void)
{
    NET_Disconnect();
}

int NET_LinkStatus(void)
{
    if (!netUseLan) {
        return MDM_LinkStatus();
    } else {
        return LAN_LinkStatus();
    }
}

int NET_UsingLan(void)
{
    return netUseLan;
}

void NET_Init(void)
{
    net_whoami = Cvar_Get("net_whoami", "", 0);
    netMemory = Hunk_Alloc(NG_MEMSIZE, "net");
    if (LAN_AdapterPresent()) {
        netUseLan = 1;
    } else {
        netUseLan = 0;
    }
}

qboolean Sys_StringToAdr(const char *s, netadr_t *a)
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
        if (NET_ParseIP(s, &tmp)) {
            *(int *)ip = *(int *)&tmp;
        } else {
            return qfalse;
        }
    } else {
        if (ip_socket == -1 || !netDns1) {
            return qfalse;
        }
        for (i = 0; i < MAX_DNSCACHE; i++) {
            if (dnsCache[i].name[0] && !Q_stricmp(s, dnsCache[i].name)) {
                *(int *)ip = dnsCache[i].addr.s_addr;
                now = Sys_Milliseconds();
                if ((unsigned int)dnsCache[i].time < now) {
                    dnsCache[i].time = now;
                }
                goto done;
            }
        }
        ngADnsInit(1, dnsWork);
        r = ngADnsGetTicket(dnsTickets, s);
        if (r) {
            return qfalse;
        }
        found = 0;
        start = Sys_Milliseconds();
        for (;;) {
            ngYield();
            r = ngADnsPoll(&dnsResult);
            if (r != 0 && r != EWOULDBLOCK) {
                break;
            }
            if (r == 0 && dnsResult.id == dnsTickets[0]) {
                h = dnsResult.host;
                if (h && h->h_addr_list[0]) {
                    NET_CacheDns(s, (int *)h->h_addr_list[0]);
                    *(int *)ip = *(int *)dnsResult.host->h_addr_list[0];
                    found = 1;
                    break;
                }
            }
            if (Sys_Milliseconds() - start >= 15000) {
                break;
            }
        }
        ngADnsReleaseTicket(dnsTickets);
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

qboolean Sys_GetPacket(netadr_t *net_from, msg_t *net_message)
{
    int ret;
    int fromlen;
    struct sockaddr_in from;

    if (ip_socket == -1) {
        return 0;
    }
    fromlen = sizeof(from);
    while (1) {
        ret = recvfrom(ip_socket, net_message->data, net_message->maxsize, 0, &from, &fromlen);
        if (ret != -1) {
        } else {
            if (ngGlobalErrno == EWOULDBLOCK) {
                break;
            }
            Com_DPrintf("Sys_GetPacket: Error %d\n", ngGlobalErrno);
            netSocketErrors++;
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

void Sys_SendPacket(int length, const void *data, netadr_t *to)
{
    int ret;
    struct sockaddr_in addr;

    if (to->type != NA_IP) {
        Com_Error(ERR_FATAL, "Sys_SendPacket: bad address type");
    }
    if (ip_socket == -1) {
        return;
    }
    addr.sin_len = 0;
    addr.sin_family = AF_INET;
    addr.sin_port = to->port;
    addr.sin_addr = *(int *)to->ip;
    ret = sendto(ip_socket, data, length, 0, &addr, sizeof(addr));
    if (ret == -1) {
        Com_DPrintf("Sys_SendPacket: err: %d len: %d\n", ngGlobalErrno, length);
        netSocketErrors++;
        return;
    }
    netPacketsSent++;
}
