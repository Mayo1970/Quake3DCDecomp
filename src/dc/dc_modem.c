/* DC modem link: dial string, chat script and PPP over the NexGen modem driver. */
#ifdef __GNUC__
/* Host build only: g_8c100e50 stores a function pointer as void *, which -Wpedantic warns about. */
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

int fn_8c057fb0(void);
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
int fn_8c06beae(const char *in, int size, int flags, char *out);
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
int fn_8c0520e6(const char *s, unsigned int *out);
int fn_8c052222(int port);
void fn_8c052638(void);
void *fn_8c0521cc(unsigned int size);

extern char g_8c2e1328[];
extern char g_8c2e17c8[];
extern char ngProto_TCP[];
extern char ngProto_UDP[];
extern char ngProto_RAWIP[];
extern char ngProto_IP[];
extern char ngProto_PPP[];
extern char ngSerDrv_Trisignal[];
extern char ngNetDrv_AHDLC[];
extern int g_8c101028;
extern int g_8c2e130c;
extern int g_8c2e1310;
extern cvar_t *g_8c2e1314;
extern int g_8c2e1e68;
extern unsigned int g_8c2e1e78;
extern unsigned int g_8c2e1e7c;
extern char g_8c2e1e80[32];
extern char g_8c2e1ea0[16];

char g_8c2dd78c[4096];
char g_8c2de78c[4096];
chat_t g_8c2df78c;
char g_8c2df7b8[32];
char g_8c2df7d8[4320];
char g_8c2e08b8[476];
char g_8c2e0a94[184];
char g_8c2e0b4c[64];
ngIfnet_t *g_8c2e0b8c;
int g_8c2e0b90;
char g_8c2e0b94[80];

chatEnt_t g_8c100d60[] = {
    { "ATZ", "OK", 0, 1, 0, 5 },
    { "ATM1", "OK", 0, 2, 0, 5 },
    { "ATH0", "OK", 0, 3, 0, 5 },
    { g_8c2e0b4c, "CONNECT", 0, -1, 0, 60 },
    { NULL, "NO CARRIER", 0, -1, 5, 0 },
    { NULL, "NO ANSWER", 0, -1, 7, 0 },
    { NULL, "NO DIALTONE", 0, -1, 4, 0 },
    { NULL, "NO DIAL TONE", 0, -1, 4, 0 },
    { NULL, "BUSY", 0, -1, 3, 0 },
    { NULL, NULL, 0, -1, 8, 0 }
};

ngCfgEnt_t g_8c100e50[] = {
    { 0xfe00, (void *)0x20 },
    { 0xfe03, (void *)fn_8c0521cc },
    { 0xfe01, (void *)14 },
    { 0xfe02, (void *)1500 },
    { 0xfe05, (void *)8 },
    { 0xfe06, g_8c2e1328 },
    { 0xfe09, (void *)0xbebc2 },
    { 0xfe12, (void *)2 },
    { 0xfe13, g_8c2e0b94 },
    { 0xff01, ngProto_TCP },
    { 0x420, (void *)8 },
    { 0x421, g_8c2e17c8 },
    { 0xff01, ngProto_UDP },
    { 0xff01, ngProto_RAWIP },
    { 0xff01, ngProto_IP },
    { 0xff01, ngProto_PPP },
    { 0xff03, g_8c2e0a94 },
    { 0xff04, ngSerDrv_Trisignal },
    { 0x0c, (void *)115200 },
    { 0x0d, (void *)50000000 },
    { 0x10, g_8c2dd78c },
    { 0x11, (void *)4096 },
    { 0x12, g_8c2de78c },
    { 0x13, (void *)4096 },
    { 0xff05, g_8c2e08b8 },
    { 0xff04, ngNetDrv_AHDLC },
    { 0x100, "pppmdm" },
    { 0x10e, g_8c100d60 },
    { 0x300, g_8c2e0a94 },
    { 0x306, (void *)-1 },
    { 0x320, (void *)-1 },
    { 0x321, (void *)-1 },
    { 0x324, NULL },
    { 0x327, (void *)-1 },
    { 0x328, (void *)-1 },
    { 0x338, g_8c2e1e80 },
    { 0x339, g_8c2e1ea0 },
    { 0x333, (void *)-1 },
    { 0x334, g_8c2df7b8 },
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

char *g_8c100fd8[] = {
    "OK",
    "No Carrier",
    "No Answer",
    "No Dialtone",
    "Busy",
    "Timed-out"
};

void fn_8c051054(char *out, int size, mdmCfg_t *cfg)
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
    alen = fn_8c06beae(cfg->area, 64, 3, area);
    nlen = fn_8c06beae(cfg->number, 64, 3, number);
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
    fn_8c06beae(dial, 128, 2, dial);
    if (cfg->pulse) {
        mode = "ATDP";
    } else {
        mode = "ATDT";
    }
    Com_sprintf(out, size, "%s%s", mode, dial);
}

void fn_8c0511f2(void)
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

    switch (g_8c2e1310) {
    case 1:
        g_8c2e1e68 = fn_8c057fb0();
        g_8c2e1310 = 2;
        break;
    case 2:
        ngIfGetOption(g_8c2e0b8c, 0x300, &fd);
        rc = ngDevioOpen(fd, 0, &g_8c2e0b90);
        if (rc) {
            g_8c2e1310 = 0;
            break;
        }
        rc = 4;
        ngDevioIoctl(g_8c2e0b90, 0x101, 10, &val, &rc);
        val |= 0x2006;
        ngDevioIoctl(g_8c2e0b90, 0x101, 9, &val, &rc);
        ngModemInit(&g_8c2df78c, g_8c2e0b90, g_8c100d60);
        g_8c2e1e68 = fn_8c057fb0();
        g_8c2e1310 = 3;
        break;
    case 3:
        rc = ngModemPoll(&g_8c2df78c);
        if (rc == 0) {
            g_8c2e1e68 = fn_8c057fb0();
            g_8c2e1310 = 4;
            Q_strncpyz(reply, g_8c2df78c.reply, 64);
            p = reply + strlen(reply);
            end = reply + 63;
            while (p < end) {
                rc = ngDevioReadByte(g_8c2e0b90, 0);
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
                g_8c2e130c = 8;
            } else {
                g_8c2e130c = rc;
            }
            fn_8c052638();
        }
        break;
    case 4:
        ngIfOpen(g_8c2e0b8c);
        ngPppStart(g_8c2e0b8c);
        g_8c2e1e68 = fn_8c057fb0();
        g_8c2e1310 = 5;
        break;
    case 5:
        rc = ngPppGetState(g_8c2e0b8c);
        if (rc == 1 || rc == 16) {
            g_8c2e130c = 8;
fail:
            fn_8c052638();
            break;
        }
        if (rc != 0x100) {
            break;
        }
        if (g_8c101028 == -1) {
            if (!g_8c2e1e78) {
                ngIfGetOption(g_8c2e0b8c, 0x344, &g_8c2e1e78);
                ngIfGetOption(g_8c2e0b8c, 0x345, &g_8c2e1e7c);
            }
            g_8c101028 = fn_8c052222(27960);
            if (g_8c101028 == -1) {
                g_8c2e130c = 2;
                goto fail;
            }
            ip.s_addr = g_8c2e0b8c->addr;
            *(unsigned int *)b = ip.s_addr;
            Cvar_Set("net_whoami", va("%d.%d.%d.%d", b[0], b[1], b[2], b[3]));
            Com_Printf("Connected As %s\n", g_8c2e1314->string);
            if (g_8c2e1e78) {
                ngDnsInit(NULL, g_8c2e1e78, g_8c2e1e7c);
                g_8c2e1310 = 6;
            } else {
                g_8c2e1310 = 8;
            }
        }
        break;
    }
}

int fn_8c051526(void)
{
    int st;

    if (g_8c2e1310 < 5) {
        return -1;
    }
    st = ngPppGetState(g_8c2e0b8c);
    if (st == 0x100) {
        return 1;
    }
    if (st != 16 && st != 1) {
        return -1;
    }
    return 0;
}

void fn_8c051594(void)
{
    int val;
    int len;

    if (g_8c2e1310 >= 5) {
        ngPppStop(g_8c2e0b8c);
        ngIfClose(g_8c2e0b8c);
    }
    if (g_8c2e0b90) {
        len = 4;
        ngDevioIoctl(g_8c2e0b90, 0x101, 10, &val, &len);
        val &= ~0x2002;
        ngDevioIoctl(g_8c2e0b90, 0x101, 9, &val, &len);
        ngDevioClose(g_8c2e0b90);
        g_8c2e0b90 = 0;
    }
    if (g_8c2e0b8c) {
        ngExit(0);
        g_8c2e0b8c = NULL;
    }
}

void fn_8c051616(mdmCfg_t *cfg)
{
    int unused[3]; /* never read; keeps the 12-byte stack frame of the disc's function */

    (void)unused;
    Com_sprintf(g_8c2e1e80, 32, "%s", cfg->user);
    Com_sprintf(g_8c2e1ea0, 16, "%s", cfg->pass);
    fn_8c051054(g_8c2e0b4c, 64, cfg);
    fn_8c0520e6(cfg->dns1, &g_8c2e1e78);
    fn_8c0520e6(cfg->dns2, &g_8c2e1e7c);
    if (!g_8c2e1e78 && g_8c2e1e7c) {
        g_8c2e1e78 = g_8c2e1e7c;
        g_8c2e1e7c = 0;
    }
    if (ngInit(g_8c100e50)) {
        Com_Error(ERR_FATAL, "MDM_Connect: stack failure");
    }
    g_8c2e0b8c = ngIfGetPtr("pppmdm");
}
