/* DC modem link: dial string, chat script and PPP over the NexGen modem driver. */
#ifdef __GNUC__
/* Host build only: modemStackConfig stores a function pointer as void *, which -Wpedantic warns about. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
#define NULL ((void *)0)
#define ERR_FATAL 0

typedef struct {
    char *name;
    char *string;
} cvar_t;

struct in_addr {
    unsigned int s_addr;
};

typedef struct {
    char pad0[16];
    unsigned int addr;
} ngIfnet_t;

typedef struct {
    int opt;
    void *arg;
} ngCfgEnt_t;

typedef struct {
    char dial[16];
    char prefix[16];
    char ld[32];
    char area[32];
    char pulse;
    char trimArea;
    char user[28];
    char pass[16];
    char number[120];
    char dns1[16];
    char dns2[16];
} mdmCfg_t;

typedef struct {
    char *send;
    char *expect;
    int pad;
    int next;
    int error;
    int timeout;
} chatEnt_t;

typedef struct {
    char pad0[20];
    char reply[24];
} chat_t;

int Sys_Milliseconds(void);
void Com_Printf(const char *fmt, ...);
void Com_Error(int level, const char *fmt, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(char *format, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
unsigned long strlen(const char *s);
int strncmp(const char *s1, const char *s2, unsigned long n);
int atoi(const char *s);
void Cvar_Set(const char *var_name, const char *value);
void Cvar_SetValue(const char *var_name, float value);
int Q_FilterString(const char *in, int size, int flags, char *out);
int ngIfGetOption(ngIfnet_t *ifp, int opt, void *arg);
ngIfnet_t *ngIfGetPtr(const char *name);
int ngIfOpen(ngIfnet_t *ifp);
int ngIfClose(ngIfnet_t *ifp);
int ngInit(ngCfgEnt_t *cfg);
void ngExit(int code);
int ngDevioClose(int fd);
int ngDevioIoctl(int fd, int level, int cmd, int *val, int *len);
int ngDevioOpen(int dev, int flags, int *fd);
int ngDevioReadByte(int fd, int flags);
int ngModemInit(chat_t *chat, int fd, chatEnt_t *script);
int ngModemPoll(chat_t *chat);
int ngPppStop(ngIfnet_t *ifp);
int ngPppStart(ngIfnet_t *ifp);
int ngPppGetState(ngIfnet_t *ifp);
int ngDnsInit(const char *domain, unsigned int dns1, unsigned int dns2);
int NET_ParseIP(const char *s, unsigned int *out);
int NET_IPSocket(int port);
void NET_Disconnect(void);
void *NG_Alloc(unsigned int size);

extern char netSocketTable[];
extern char netTcpTable[];
extern char ngProto_TCP[];
extern char ngProto_UDP[];
extern char ngProto_RAWIP[];
extern char ngProto_IP[];
extern char ngProto_PPP[];
extern char ngSerDrv_Trisignal[];
extern char ngNetDrv_AHDLC[];
extern int ip_socket;
extern int netError;
extern int netState;
extern cvar_t *net_whoami;
extern int netStateTime;
extern unsigned int netDns1;
extern unsigned int netDns2;
extern char netPppUser[32];
extern char netPppPass[16];

char modemRecvBuf[4096];
char modemSendBuf[4096];
chat_t modemChatState;
char modemVjSlots[32];
char g_8c2df7d8[4320];
char modemPppMem[476];
char modemSerialDev[184];
char modemDialString[64];
ngIfnet_t *modemIface;
int modemFd;
char modemDevTable[80];

chatEnt_t modemChat[] = {
    { "ATZ", "OK", 0, 1, 0, 5 },
    { "ATM1", "OK", 0, 2, 0, 5 },
    { "ATH0", "OK", 0, 3, 0, 5 },
    { modemDialString, "CONNECT", 0, -1, 0, 60 },
    { NULL, "NO CARRIER", 0, -1, 5, 0 },
    { NULL, "NO ANSWER", 0, -1, 7, 0 },
    { NULL, "NO DIALTONE", 0, -1, 4, 0 },
    { NULL, "NO DIAL TONE", 0, -1, 4, 0 },
    { NULL, "BUSY", 0, -1, 3, 0 },
    { NULL, NULL, 0, -1, 8, 0 }
};

ngCfgEnt_t modemStackConfig[] = {
    { 0xfe00, (void *)0x20 },
    { 0xfe03, (void *)NG_Alloc },
    { 0xfe01, (void *)14 },
    { 0xfe02, (void *)1500 },
    { 0xfe05, (void *)8 },
    { 0xfe06, netSocketTable },
    { 0xfe09, (void *)0xbebc2 },
    { 0xfe12, (void *)2 },
    { 0xfe13, modemDevTable },
    { 0xff01, ngProto_TCP },
    { 0x420, (void *)8 },
    { 0x421, netTcpTable },
    { 0xff01, ngProto_UDP },
    { 0xff01, ngProto_RAWIP },
    { 0xff01, ngProto_IP },
    { 0xff01, ngProto_PPP },
    { 0xff03, modemSerialDev },
    { 0xff04, ngSerDrv_Trisignal },
    { 0x0c, (void *)115200 },
    { 0x0d, (void *)50000000 },
    { 0x10, modemRecvBuf },
    { 0x11, (void *)4096 },
    { 0x12, modemSendBuf },
    { 0x13, (void *)4096 },
    { 0xff05, modemPppMem },
    { 0xff04, ngNetDrv_AHDLC },
    { 0x100, "pppmdm" },
    { 0x10e, modemChat },
    { 0x300, modemSerialDev },
    { 0x306, (void *)-1 },
    { 0x320, (void *)-1 },
    { 0x321, (void *)-1 },
    { 0x324, NULL },
    { 0x327, (void *)-1 },
    { 0x328, (void *)-1 },
    { 0x338, netPppUser },
    { 0x339, netPppPass },
    { 0x333, (void *)-1 },
    { 0x334, modemVjSlots },
    { 0x335, (void *)32 },
    { 0x331, (void *)-1 },
    { 0x332, (void *)-1 },
    { 0x336, (void *)-1 },
    { 0x337, (void *)-1 },
    { 0x301, (void *)-1 },
    { 0x302, (void *)-1 },
    { 0x323, (void *)1500 },
    { 0x102, (void *)32 },
    { 0xffff, NULL }
};

char *modemErrorText[] = {
    "OK",
    "No Carrier",
    "No Answer",
    "No Dialtone",
    "Busy",
    "Timed-out"
};

void MDM_BuildDialString(char *out, int size, mdmCfg_t *cfg)
{
    int alen;
    int nlen;
    char number[64];
    char area[64];
    char dial[128];
    char *p;
    int left;
    int n;
    char *mode;

    dial[0] = 0;
    p = dial;
    left = 128;
    Q_strncpyz(p, cfg->prefix, left);
    n = strlen(p);
    if (n && p[n - 1] != ',') {
        p[n] = ',';
        p[n + 1] = 0;
        n++;
    }
    left -= n;
    p += n;
    Q_strncpyz(p, cfg->dial, left);
    n = strlen(p);
    left -= n;
    p += n;
    alen = Q_FilterString(cfg->area, 64, 3, area);
    nlen = Q_FilterString(cfg->number, 64, 3, number);
    if (nlen <= 7) {
        Com_sprintf(number, 64, va("%s%s", area, number));
        nlen = strlen(number);
    }
    if (alen && !strncmp(area, number, alen)) {
        if (nlen >= alen) {
            Q_strncpyz(number, number + alen, nlen - alen + 1);
        }
        if (cfg->trimArea) {
            Q_strncpyz(p, area, left);
            n = strlen(p);
            left -= n;
            p += n;
        }
    } else if (cfg->ld[0]) {
        Q_strncpyz(p, cfg->ld, left);
        n = strlen(p);
        left -= n;
        p += n;
    }
    Q_strncpyz(p, number, left);
    strlen(p);
    Q_FilterString(dial, 128, 2, dial);
    if (cfg->pulse) {
        mode = "ATDP";
    } else {
        mode = "ATDT";
    }
    Com_sprintf(out, size, "%s%s", mode, dial);
}

void MDM_RunConnection(void)
{
    int rc;
    int val;
    int fd;
    struct in_addr ip;
    unsigned char b[4];
    char reply[76];
    char *p;
    char *end;
    int speed;
    int rate;

    switch (netState) {
    case 1:
        netStateTime = Sys_Milliseconds();
        netState = 2;
        break;
    case 2:
        ngIfGetOption(modemIface, 0x300, &fd);
        rc = ngDevioOpen(fd, 0, &modemFd);
        if (rc) {
            netState = 0;
            break;
        }
        rc = 4;
        ngDevioIoctl(modemFd, 0x101, 10, &val, &rc);
        val |= 0x2006;
        ngDevioIoctl(modemFd, 0x101, 9, &val, &rc);
        ngModemInit(&modemChatState, modemFd, modemChat);
        netStateTime = Sys_Milliseconds();
        netState = 3;
        break;
    case 3:
        rc = ngModemPoll(&modemChatState);
        if (rc == 0) {
            netStateTime = Sys_Milliseconds();
            netState = 4;
            Q_strncpyz(reply, modemChatState.reply, 64);
            p = reply + strlen(reply);
            end = reply + 63;
            while (p < end) {
                rc = ngDevioReadByte(modemFd, 0);
                if (rc >= 0) {
                    if (rc < 32 || rc > 126) {
                        break;
                    }
                    *p++ = rc;
                } else if (rc != -6) {
                    break;
                }
            }
            *p = 0;
            Com_Printf("%s\n", reply);
            for (p = reply; *p && (*p < '0' || *p > '9'); p++) {
            }
            if (*p) {
                speed = atoi(p);
            } else {
                speed = 56000;
            }
            if (speed <= 28800) {
                rate = 2500;
            } else if (speed <= 33600) {
                rate = 3000;
            } else {
                rate = 4000;
            }
            Cvar_SetValue("rate", rate);
        } else if (rc != -6) {
            if (rc < 0) {
                netError = 8;
            } else {
                netError = rc;
            }
            NET_Disconnect();
        }
        break;
    case 4:
        ngIfOpen(modemIface);
        ngPppStart(modemIface);
        netStateTime = Sys_Milliseconds();
        netState = 5;
        break;
    case 5:
        rc = ngPppGetState(modemIface);
        if (rc == 1 || rc == 16) {
            netError = 8;
fail:
            NET_Disconnect();
            break;
        }
        if (rc != 0x100) {
            break;
        }
        if (ip_socket == -1) {
            if (!netDns1) {
                ngIfGetOption(modemIface, 0x344, &netDns1);
                ngIfGetOption(modemIface, 0x345, &netDns2);
            }
            ip_socket = NET_IPSocket(27960);
            if (ip_socket == -1) {
                netError = 2;
                goto fail;
            }
            ip.s_addr = modemIface->addr;
            *(unsigned int *)b = ip.s_addr;
            Cvar_Set("net_whoami", va("%d.%d.%d.%d", b[0], b[1], b[2], b[3]));
            Com_Printf("Connected As %s\n", net_whoami->string);
            if (netDns1) {
                ngDnsInit(NULL, netDns1, netDns2);
                netState = 6;
            } else {
                netState = 8;
            }
        }
        break;
    }
}

int MDM_LinkStatus(void)
{
    int st;

    if (netState < 5) {
        return -1;
    }
    st = ngPppGetState(modemIface);
    if (st == 0x100) {
        return 1;
    }
    if (st != 16 && st != 1) {
        return -1;
    }
    return 0;
}

void MDM_Disconnect(void)
{
    int val;
    int len;

    if (netState >= 5) {
        ngPppStop(modemIface);
        ngIfClose(modemIface);
    }
    if (modemFd) {
        len = 4;
        ngDevioIoctl(modemFd, 0x101, 10, &val, &len);
        val &= ~0x2002;
        ngDevioIoctl(modemFd, 0x101, 9, &val, &len);
        ngDevioClose(modemFd);
        modemFd = 0;
    }
    if (modemIface) {
        ngExit(0);
        modemIface = NULL;
    }
}

void MDM_Connect(mdmCfg_t *cfg)
{
    int unused[3]; /* never read; keeps the 12-byte stack frame of the disc's function */

    (void)unused;
    Com_sprintf(netPppUser, 32, "%s", cfg->user);
    Com_sprintf(netPppPass, 16, "%s", cfg->pass);
    MDM_BuildDialString(modemDialString, 64, cfg);
    NET_ParseIP(cfg->dns1, &netDns1);
    NET_ParseIP(cfg->dns2, &netDns2);
    if (!netDns1 && netDns2) {
        netDns1 = netDns2;
        netDns2 = 0;
    }
    if (ngInit(modemStackConfig)) {
        Com_Error(ERR_FATAL, "MDM_Connect: stack failure");
    }
    modemIface = ngIfGetPtr("pppmdm");
}
