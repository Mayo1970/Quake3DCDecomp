/* DC LAN link: NexGen Ethernet/PPPoE setup and the LAN connect state machines. */
#ifdef __GNUC__
/* Host build only: -Wpedantic warns where g_8c0ea354 casts functions to void *. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
#define NULL ((void *)0)
#define ERR_FATAL 0

typedef struct {
    char *name;
    char *string;
} cvar_t;

typedef struct {
    char pad0[16];
    unsigned int addr;
    char pad1[16];
    unsigned int netmask;
} ngIfnet_t;

typedef struct {
    int opt;
    void *arg;
} ngCfgEnt_t;

int fn_8c057fb0(void);
void Com_Printf(const char *fmt, ...);
void Com_Error(int level, const char *fmt, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(char *format, ...);
void Cvar_Set(const char *var_name, const char *value);
void Cvar_SetValue(const char *var_name, float value);
int ngIfGetOption(ngIfnet_t *ifp, int opt, void *arg);
int ngIfSetAddr(ngIfnet_t *ifp, unsigned int addr, unsigned int mask);
ngIfnet_t *ngIfGetPtr(const char *name);
int ngIfOpen(ngIfnet_t *ifp);
int ngIfClose(ngIfnet_t *ifp);
int ngRouteDefault(unsigned int gw);
int ngInit(const ngCfgEnt_t *cfg);
void ngExit(int code);
void ngYield(void);
int ngPppStop(ngIfnet_t *ifp);
int ngPppStart(ngIfnet_t *ifp);
int ngPppGetState(ngIfnet_t *ifp);
int ngPppoeStart(ngIfnet_t *ifp);
int ngPppoeStop(ngIfnet_t *ifp);
int ngPppoeGetState(ngIfnet_t *ifp);
int ngDhcpcSetOption(ngIfnet_t *ifp, int opt, void *arg);
int ngDhcpcRelease(ngIfnet_t *ifp);
int ngDhcpcStart(ngIfnet_t *ifp);
int ngDnsInit(const char *domain, unsigned int dns1, unsigned int dns2);
int ETD_Init(void);
int ETD_Finish(void);
int fn_8c0520e6(const char *s, unsigned int *out);
int fn_8c052222(int port);
void fn_8c052638(void);
void fn_8c051750(int event);

void *fn_8c0521cc(unsigned int size);
extern char g_8c2e1328[];
extern char g_8c2e17c8[];
extern char ngProto_TCP[];
extern char ngProto_UDP[];
extern char ngProto_RAWIP[];
extern char ngProto_IP[];
extern char ngProto_ARP[];
extern char ngNetDrv_DCLAN[];
extern char ngProto_DHCPC[];
extern char ngProto_PPP[];
extern char ngProto_PPPOE[];
extern char ngNetDrv_PPPOE[];
extern int g_8c101028;
extern int g_8c2e130c;
extern int g_8c2e1310;
extern cvar_t *g_8c2e1314;
extern int g_8c2e1e68;
extern unsigned int g_8c2e1e6c;
extern unsigned int g_8c2e1e70;
extern unsigned int g_8c2e1e74;
extern unsigned int g_8c2e1e78;
extern unsigned int g_8c2e1e7c;
extern char g_8c2e1e80[32];
extern char g_8c2e1ea0[16];

char g_8c2e0be4[88];
unsigned int g_8c2e0c3c[2];
unsigned int g_8c2e0c44;
unsigned int g_8c2e0c48;
int g_8c2e0c4c;
unsigned int g_8c2e0c50;
char g_8c2e0c54[64];
unsigned int g_8c2e0c94;
unsigned int g_8c2e0c98;
int g_8c2e0c9c;
char g_8c2e0ca0[236];
ngIfnet_t *g_8c2e0d8c;
ngIfnet_t *g_8c2e0d90;
char g_8c2e0d94[1100];
char g_8c2e11e0[280];
int g_8c2e12f8;
int g_8c2e12fc;
int g_8c2e1300;
int g_8c2e1304;
int g_8c2e1308;

ngCfgEnt_t g_8c100ff0[] = {
    { 0x446, &g_8c2e0c4c },
    { 0x806, g_8c2e0c3c },
    { 0x403, &g_8c2e0c50 },
    { 0xff, NULL }
};
unsigned int g_8c101010 = 0;
unsigned int g_8c101014 = 0;

const ngCfgEnt_t g_8c0ea354[] = {
    { 0xfe00, (void *)0x20 },
    { 0xfe03, (void *)fn_8c0521cc },
    { 0xfe01, (void *)0x2c },
    { 0xfe02, (void *)0x5fb },
    { 0xfe04, (void *)8 },
    { 0xfe05, (void *)8 },
    { 0xfe06, g_8c2e1328 },
    { 0xfe09, (void *)0xbebc2 },
    { 0xff01, ngProto_TCP },
    { 0x420, (void *)8 },
    { 0x421, g_8c2e17c8 },
    { 0xff01, ngProto_UDP },
    { 0xff01, ngProto_RAWIP },
    { 0xff01, ngProto_IP },
    { 0xff01, ngProto_ARP },
    { 0x280, (void *)10 },
    { 0x281, g_8c2e11e0 },
    { 0x284, (void *)600 },
    { 0xff02, g_8c2e0ca0 },
    { 0xff04, ngNetDrv_DCLAN },
    { 0x100, "eth0" },
    { 0x10c, NULL },
    { 0xff01, ngProto_DHCPC },
    { 0x502, g_8c2e0be4 },
    { 0x504, g_8c2e0ca0 },
    { 0x505, NULL },
    { 0x513, (void *)fn_8c051750 },
    { 0x512, g_8c100ff0 },
    { 0xff01, ngProto_PPP },
    { 0xff01, ngProto_PPPOE },
    { 0xff05, g_8c2e0d94 },
    { 0xff04, ngNetDrv_PPPOE },
    { 0x100, "pppoe" },
    { 0x102, (void *)6 },
    { 0x350, g_8c2e0ca0 },
    { 0x352, (void *)5 },
    { 0x353, (void *)25 },
    { 0x302, NULL },
    { 0x303, NULL },
    { 0x304, NULL },
    { 0x327, (void *)-1 },
    { 0x328, (void *)-1 },
    { 0x338, g_8c2e1e80 },
    { 0x339, g_8c2e1ea0 },
    { 0x331, (void *)-1 },
    { 0x332, (void *)-1 },
    { 0x336, (void *)-1 },
    { 0x337, (void *)-1 },
    { 0x301, (void *)-1 },
    { 0xffff, NULL }
};

void fn_8c051708(void)
{
    unsigned int *seed;
    unsigned int addr[2];
    unsigned int *p;

    p = addr;
    ngIfGetOption(g_8c2e0d8c, 0x200, &p);
    *(seed = &addr[0]) ^= addr[1];
    *seed ^= fn_8c057fb0();
    ngDhcpcSetOption(g_8c2e0d8c, 0x514, p);
}


void fn_8c051750(int event)
{
    switch (event) {
    case 0:
        g_8c2e12f8 = 8;
        break;
    case 1:
        g_8c2e12f8 = 0;
        break;
    }
}

#pragma inline(fn_8c05176e, fn_8c051774, fn_8c051788)
void fn_8c05176e(int mode)
{
    g_8c2e0c9c = mode;
}

void fn_8c051774(int which, unsigned int ms)
{
    if (which == 1) {
        g_8c2e0c94 = ms;
    } else {
        g_8c2e0c98 = ms;
    }
}

unsigned int fn_8c051788(int which)
{
    if (which == 1) {
        return g_8c2e0c94;
    } else {
        return g_8c2e0c98;
    }
}

int fn_8c051844(void);
int fn_8c051894(void);
int fn_8c0519a6(void);

int fn_8c05179c(void)
{
    int ret;

    switch (g_8c2e1304) {
    case 1:
        if ((ret = fn_8c051844()) >= 0) {
            g_8c2e1304 = 1;
            return ret;
        }
        g_8c2e1304++;
        break;
    case 2:
        ret = fn_8c051894();
        switch (ret) {
        case 0:
            g_8c2e1304 = 1;
            return ret;
        case 2:
            return 2;
        case -3:
            g_8c2e1304++;
            break;
        }
        break;
    case 3:
        ret = fn_8c0519a6();
        switch (ret) {
        case 0:
            g_8c2e1304 = 1;
            return ret;
        case 2:
            return 2;
        case -13:
            g_8c2e1304++;
            break;
        }
        break;
    case 4:
        g_8c2e1304 = 1;
        return 4;
    }
}

int fn_8c051844(void)
{
    int ret;

    if (g_8c2e1e6c) {
        if (ngIfSetAddr(g_8c2e0d8c, g_8c2e1e6c, g_8c2e1e70)) {
            return -10;
        }
        ret = ngRouteDefault(g_8c2e1e74);
        if (g_8c2e1e78) {
            ngDnsInit("", g_8c2e1e78, g_8c2e1e7c);
        }
    } else {
        ret = -7;
    }
    return ret;
}

int fn_8c051894(void)
{
    int ret;

    ret = 0;
    switch (g_8c2e1300) {
    case 1:
        ngDhcpcStart(g_8c2e0d8c);
        fn_8c05176e(1);
        g_8c101010 = fn_8c057fb0();
        ret = 1;
        g_8c2e1300++;
        break;
    case 2:
        ret = 2;
        ngIfGetOption(g_8c2e0d8c, 0x103, &g_8c2e1e6c);
        if (fn_8c057fb0() - g_8c101010 >= fn_8c051788(1)) {
            ngDhcpcRelease(g_8c2e0d8c);
            g_8c2e1300 = 1;
            return -3;
        }
        if (*(int *)&g_8c2e1e6c) {
            g_8c2e1300++;
        }
        break;
    case 3:
        ngRouteDefault(g_8c2e0c50);
        g_8c2e1e6c = g_8c2e0d8c->addr;
        g_8c2e1e70 = g_8c2e0d8c->netmask;
        g_8c2e1e74 = g_8c2e0c50;
        g_8c2e1e78 = g_8c2e0c3c[0];
        g_8c2e1e7c = g_8c2e0c3c[1];
        if (g_8c2e1e78) {
            ngDnsInit("", g_8c2e1e78, g_8c2e1e7c);
        }
        g_8c2e1300 = 1;
        return 0;
    }
    return ret;
}

int fn_8c0519a6(void)
{
    int xt;
    int ret;
    int rc;
    unsigned int *dns1;
    unsigned int *dns2;

    ret = 0;
    switch (g_8c2e1308) {
    case 1:
        g_8c2e0d90 = ngIfGetPtr("pppoe");
        ngIfOpen(g_8c2e0d90);
        ret = 1;
        rc = ngPppoeStart(g_8c2e0d90);
        g_8c101014 = fn_8c057fb0();
        fn_8c05176e(2);
        if (rc == 0) {
            g_8c2e1308++;
        } else {
            return -11;
        }
        break;
    case 2:
        rc = xt = ngPppoeGetState(g_8c2e0d90);
        ret = 2;
        if (fn_8c057fb0() - g_8c101014 >= fn_8c051788(2)) {
            ngPppoeStop(g_8c2e0d90);
            g_8c2e1308 = 1;
            return -13;
        }
        if (rc == -26) {
            ngPppoeStop(g_8c2e0d90);
            g_8c2e1308 = 1;
            return -12;
        } else if (xt == 16) {
            ngPppStart(g_8c2e0d90);
            g_8c2e1308++;
        }
        break;
    case 3:
        ret = 3;
        rc = ngPppGetState(g_8c2e0d90);
        if (rc == 1) {
            ngPppStop(g_8c2e0d90);
            ngPppoeStop(g_8c2e0d90);
            g_8c2e1308 = 1;
            ret = -14;
        } else if (rc == 0x100) {
            g_8c2e1308++;
        }
        break;
    case 4:
        ngIfGetOption(g_8c2e0d90, 0x344, dns1 = &g_8c2e0c44);
        ngIfGetOption(g_8c2e0d90, 0x345, dns2 = &g_8c2e0c48);
        g_8c2e1e6c = g_8c2e0d90->addr;
        g_8c2e1e70 = g_8c2e0d90->netmask;
        g_8c2e1e78 = *dns1;
        g_8c2e1e7c = *dns2;
        ret = 0;
        if (g_8c2e1e78) {
            ngDnsInit("", g_8c2e1e78, g_8c2e1e7c);
        }
        g_8c2e1308 = 5;
        break;
    case 5:
        g_8c101014 = fn_8c057fb0();
        ngPppStop(g_8c2e0d90);
        g_8c2e1308 = 6;
        ret = 6;
        break;
    case 6:
        if (fn_8c057fb0() - g_8c101014 >= 3000) {
            g_8c2e1308 = 1;
            ret = -13;
        } else if (ngPppGetState(g_8c2e0d90) != 1) {
            ret = 6;
        } else {
            ngPppoeStop(g_8c2e0d90);
            g_8c2e1308 = 1;
            ret = 0;
        }
        break;
    }
    return ret;
}

void fn_8c051be8(void)
{
    int rc;
    unsigned int ip[1];
    unsigned char b[4];

    switch (g_8c2e1310) {
    case 1:
        g_8c2e1e68 = fn_8c057fb0();
        g_8c2e1310 = 2;
        break;
    case 2:
        g_8c2e1e68 = fn_8c057fb0();
        g_8c2e1310 = 4;
        break;
    case 4:
        rc = fn_8c05179c();
        if (rc == 0) {
            g_8c2e1e68 = fn_8c057fb0();
            g_8c2e1310 = 5;
        } else if (rc == 2 || rc == 2 || rc == 3 || rc == -3 || rc == -13 || rc == -14) {
        } else if (rc == 4) {
            g_8c2e130c = 9;
            fn_8c052638();
        }
        break;
    case 5:
        if (g_8c101028 == -1) {
            g_8c101028 = fn_8c052222(27960);
            if (g_8c101028 == -1) {
                g_8c2e130c = 2;
                fn_8c052638();
                break;
            }
            ip[0] = g_8c2e1e6c;
            *(unsigned int *)b = ip[0];
            Cvar_Set("net_whoami", va("%d.%d.%d.%d", b[0], b[1], b[2], b[3]));
            Com_Printf("Connected As %s\n", g_8c2e1314->string);
            Cvar_SetValue("rate", 25000);
            if (g_8c2e1e78) {
                g_8c2e1310 = 6;
            } else {
                g_8c2e1310 = 8;
            }
        }
        break;
    }
}

int fn_8c051d26(void)
{
    int opt;

    if (g_8c2e1310 < 5) {
        return -1;
    }
    opt = 0;
    ngIfGetOption(g_8c2e0d8c, 0x107, &opt);
    return opt & 1;
}

int fn_8c051d58(void)
{
    int err;

    err = 0;
    if (ETD_Init()) {
        err = -1;
    } else if (ETD_Finish()) {
        err = -2;
    }
    return err == 0;
}

void fn_8c051dd8(void)
{
    int rc;

    if (g_8c2e0d90) {
        g_8c2e1308 = 5;
        while ((rc = fn_8c0519a6()) != 0) {
            ngYield();
            if (rc == -13) {
                break;
            }
        }
        ngIfClose(g_8c2e0d90);
        g_8c2e0d90 = NULL;
    }
    if (g_8c2e0d8c) {
        ngIfClose(g_8c2e0d8c);
        g_8c2e0d8c = NULL;
        ngExit(0);
    }
}

void fn_8c051e58(char *cfg)
{
    Com_sprintf(g_8c2e1e80, 32, "%s", cfg + 0x126);
    Com_sprintf(g_8c2e1ea0, 16, "%s", cfg + 0x146);
    fn_8c0520e6(cfg + 0x186, &g_8c2e1e6c);
    fn_8c0520e6(cfg + 0x196, &g_8c2e1e70);
    fn_8c0520e6(cfg + 0x1a6, &g_8c2e1e74);
    fn_8c0520e6(cfg + 0x166, &g_8c2e1e78);
    fn_8c0520e6(cfg + 0x176, &g_8c2e1e7c);
    if (!g_8c2e1e78 && g_8c2e1e7c) {
        g_8c2e1e78 = g_8c2e1e7c;
        g_8c2e1e7c = 0;
    }
    if (ngInit(g_8c0ea354)) {
        Com_Error(ERR_FATAL, "LAN_Connect: stack failure");
    }
    g_8c2e0d8c = ngIfGetPtr("eth0");
    if (!g_8c2e0d8c) {
        Com_Error(ERR_FATAL, "LAN_Connect: ngIfGetPtr failure");
    }
    fn_8c051708();
    fn_8c05176e(0);
    fn_8c051774(1, 60000);
    fn_8c051774(2, 60000);
    g_8c2e1300 = 1;
    g_8c2e1304 = 1;
    g_8c2e1308 = 1;
}
