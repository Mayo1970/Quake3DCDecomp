/* DC LAN link: NexGen Ethernet/PPPoE setup and the LAN connect state machines. */
#ifdef __GNUC__
/* Host build only: -Wpedantic warns where lanStackConfig casts functions to void *. */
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

int Sys_Milliseconds(void);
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
int NET_ParseIP(const char *s, unsigned int *out);
int NET_IPSocket(int port);
void NET_Disconnect(void);
void LAN_DhcpEvent(int event);

void *NG_Alloc(unsigned int size);
extern char netSocketTable[];
extern char netTcpTable[];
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
extern int ip_socket;
extern int netError;
extern int netState;
extern cvar_t *net_whoami;
extern int netStateTime;
extern unsigned int netLocalAddr;
extern unsigned int netLocalMask;
extern unsigned int netGateway;
extern unsigned int netDns1;
extern unsigned int netDns2;
extern char netPppUser[32];
extern char netPppPass[16];

char lanDhcpMem[88];
unsigned int lanDhcpDns[2];
unsigned int lanPppDns1;
unsigned int lanPppDns2;
int lanDhcpPop3;
unsigned int lanDhcpRouter;
char g_8c2e0c54[64];
unsigned int lanDhcpTimeout;
unsigned int lanPppoeTimeout;
int lanLinkMode;
char lanEthMem[236];
ngIfnet_t *lanIface;
ngIfnet_t *lanPppoeIface;
char lanPppoeMem[1100];
char lanArpTable[280];
int lanDhcpStatus;
int g_8c2e12fc;
int lanDhcpState;
int lanLinkStage;
int lanPppoeState;

ngCfgEnt_t lanDhcpOptions[] = {
    { 0x446, &lanDhcpPop3 },
    { 0x806, lanDhcpDns },
    { 0x403, &lanDhcpRouter },
    { 0xff, NULL }
};
unsigned int lanDhcpStartTime = 0;
unsigned int lanPppoeStartTime = 0;

const ngCfgEnt_t lanStackConfig[] = {
    { 0xfe00, (void *)0x20 },
    { 0xfe03, (void *)NG_Alloc },
    { 0xfe01, (void *)0x2c },
    { 0xfe02, (void *)0x5fb },
    { 0xfe04, (void *)8 },
    { 0xfe05, (void *)8 },
    { 0xfe06, netSocketTable },
    { 0xfe09, (void *)0xbebc2 },
    { 0xff01, ngProto_TCP },
    { 0x420, (void *)8 },
    { 0x421, netTcpTable },
    { 0xff01, ngProto_UDP },
    { 0xff01, ngProto_RAWIP },
    { 0xff01, ngProto_IP },
    { 0xff01, ngProto_ARP },
    { 0x280, (void *)10 },
    { 0x281, lanArpTable },
    { 0x284, (void *)600 },
    { 0xff02, lanEthMem },
    { 0xff04, ngNetDrv_DCLAN },
    { 0x100, "eth0" },
    { 0x10c, NULL },
    { 0xff01, ngProto_DHCPC },
    { 0x502, lanDhcpMem },
    { 0x504, lanEthMem },
    { 0x505, NULL },
    { 0x513, (void *)LAN_DhcpEvent },
    { 0x512, lanDhcpOptions },
    { 0xff01, ngProto_PPP },
    { 0xff01, ngProto_PPPOE },
    { 0xff05, lanPppoeMem },
    { 0xff04, ngNetDrv_PPPOE },
    { 0x100, "pppoe" },
    { 0x102, (void *)6 },
    { 0x350, lanEthMem },
    { 0x352, (void *)5 },
    { 0x353, (void *)25 },
    { 0x302, NULL },
    { 0x303, NULL },
    { 0x304, NULL },
    { 0x327, (void *)-1 },
    { 0x328, (void *)-1 },
    { 0x338, netPppUser },
    { 0x339, netPppPass },
    { 0x331, (void *)-1 },
    { 0x332, (void *)-1 },
    { 0x336, (void *)-1 },
    { 0x337, (void *)-1 },
    { 0x301, (void *)-1 },
    { 0xffff, NULL }
};

void LAN_SeedDhcp(void)
{
    unsigned int *seed;
    unsigned int addr[2];
    unsigned int *p;

    p = addr;
    ngIfGetOption(lanIface, 0x200, &p);
    *(seed = &addr[0]) ^= addr[1];
    *seed ^= Sys_Milliseconds();
    ngDhcpcSetOption(lanIface, 0x514, p);
}


void LAN_DhcpEvent(int event)
{
    switch (event) {
    case 0:
        lanDhcpStatus = 8;
        break;
    case 1:
        lanDhcpStatus = 0;
        break;
    }
}

#pragma inline(LAN_SetLinkMode, LAN_SetTimeout, LAN_GetTimeout)
void LAN_SetLinkMode(int mode)
{
    lanLinkMode = mode;
}

void LAN_SetTimeout(int which, unsigned int ms)
{
    if (which == 1) {
        lanDhcpTimeout = ms;
    } else {
        lanPppoeTimeout = ms;
    }
}

unsigned int LAN_GetTimeout(int which)
{
    if (which == 1) {
        return lanDhcpTimeout;
    } else {
        return lanPppoeTimeout;
    }
}

int LAN_SetStaticAddress(void);
int LAN_RunDhcp(void);
int LAN_RunPppoe(void);

int LAN_RunLink(void)
{
    int ret;

    switch (lanLinkStage) {
    case 1:
        if ((ret = LAN_SetStaticAddress()) >= 0) {
            lanLinkStage = 1;
            return ret;
        }
        lanLinkStage++;
        break;
    case 2:
        ret = LAN_RunDhcp();
        switch (ret) {
        case 0:
            lanLinkStage = 1;
            return ret;
        case 2:
            return 2;
        case -3:
            lanLinkStage++;
            break;
        }
        break;
    case 3:
        ret = LAN_RunPppoe();
        switch (ret) {
        case 0:
            lanLinkStage = 1;
            return ret;
        case 2:
            return 2;
        case -13:
            lanLinkStage++;
            break;
        }
        break;
    case 4:
        lanLinkStage = 1;
        return 4;
    }
}

int LAN_SetStaticAddress(void)
{
    int ret;

    if (netLocalAddr) {
        if (ngIfSetAddr(lanIface, netLocalAddr, netLocalMask)) {
            return -10;
        }
        ret = ngRouteDefault(netGateway);
        if (netDns1) {
            ngDnsInit("", netDns1, netDns2);
        }
    } else {
        ret = -7;
    }
    return ret;
}

int LAN_RunDhcp(void)
{
    int ret;

    ret = 0;
    switch (lanDhcpState) {
    case 1:
        ngDhcpcStart(lanIface);
        LAN_SetLinkMode(1);
        lanDhcpStartTime = Sys_Milliseconds();
        ret = 1;
        lanDhcpState++;
        break;
    case 2:
        ret = 2;
        ngIfGetOption(lanIface, 0x103, &netLocalAddr);
        if (Sys_Milliseconds() - lanDhcpStartTime >= LAN_GetTimeout(1)) {
            ngDhcpcRelease(lanIface);
            lanDhcpState = 1;
            return -3;
        }
        if (*(int *)&netLocalAddr) {
            lanDhcpState++;
        }
        break;
    case 3:
        ngRouteDefault(lanDhcpRouter);
        netLocalAddr = lanIface->addr;
        netLocalMask = lanIface->netmask;
        netGateway = lanDhcpRouter;
        netDns1 = lanDhcpDns[0];
        netDns2 = lanDhcpDns[1];
        if (netDns1) {
            ngDnsInit("", netDns1, netDns2);
        }
        lanDhcpState = 1;
        return 0;
    }
    return ret;
}

int LAN_RunPppoe(void)
{
    int xt;
    int ret;
    int rc;
    unsigned int *dns1;
    unsigned int *dns2;

    ret = 0;
    switch (lanPppoeState) {
    case 1:
        lanPppoeIface = ngIfGetPtr("pppoe");
        ngIfOpen(lanPppoeIface);
        ret = 1;
        rc = ngPppoeStart(lanPppoeIface);
        lanPppoeStartTime = Sys_Milliseconds();
        LAN_SetLinkMode(2);
        if (rc == 0) {
            lanPppoeState++;
        } else {
            return -11;
        }
        break;
    case 2:
        rc = xt = ngPppoeGetState(lanPppoeIface);
        ret = 2;
        if (Sys_Milliseconds() - lanPppoeStartTime >= LAN_GetTimeout(2)) {
            ngPppoeStop(lanPppoeIface);
            lanPppoeState = 1;
            return -13;
        }
        if (rc == -26) {
            ngPppoeStop(lanPppoeIface);
            lanPppoeState = 1;
            return -12;
        } else if (xt == 16) {
            ngPppStart(lanPppoeIface);
            lanPppoeState++;
        }
        break;
    case 3:
        ret = 3;
        rc = ngPppGetState(lanPppoeIface);
        if (rc == 1) {
            ngPppStop(lanPppoeIface);
            ngPppoeStop(lanPppoeIface);
            lanPppoeState = 1;
            ret = -14;
        } else if (rc == 0x100) {
            lanPppoeState++;
        }
        break;
    case 4:
        ngIfGetOption(lanPppoeIface, 0x344, dns1 = &lanPppDns1);
        ngIfGetOption(lanPppoeIface, 0x345, dns2 = &lanPppDns2);
        netLocalAddr = lanPppoeIface->addr;
        netLocalMask = lanPppoeIface->netmask;
        netDns1 = *dns1;
        netDns2 = *dns2;
        ret = 0;
        if (netDns1) {
            ngDnsInit("", netDns1, netDns2);
        }
        lanPppoeState = 5;
        break;
    case 5:
        lanPppoeStartTime = Sys_Milliseconds();
        ngPppStop(lanPppoeIface);
        lanPppoeState = 6;
        ret = 6;
        break;
    case 6:
        if (Sys_Milliseconds() - lanPppoeStartTime >= 3000) {
            lanPppoeState = 1;
            ret = -13;
        } else if (ngPppGetState(lanPppoeIface) != 1) {
            ret = 6;
        } else {
            ngPppoeStop(lanPppoeIface);
            lanPppoeState = 1;
            ret = 0;
        }
        break;
    }
    return ret;
}

void LAN_RunConnection(void)
{
    int rc;
    unsigned int ip[1];
    unsigned char b[4];

    switch (netState) {
    case 1:
        netStateTime = Sys_Milliseconds();
        netState = 2;
        break;
    case 2:
        netStateTime = Sys_Milliseconds();
        netState = 4;
        break;
    case 4:
        rc = LAN_RunLink();
        if (rc == 0) {
            netStateTime = Sys_Milliseconds();
            netState = 5;
        } else if (rc == 2 || rc == 2 || rc == 3 || rc == -3 || rc == -13 || rc == -14) {
        } else if (rc == 4) {
            netError = 9;
            NET_Disconnect();
        }
        break;
    case 5:
        if (ip_socket == -1) {
            ip_socket = NET_IPSocket(27960);
            if (ip_socket == -1) {
                netError = 2;
                NET_Disconnect();
                break;
            }
            ip[0] = netLocalAddr;
            *(unsigned int *)b = ip[0];
            Cvar_Set("net_whoami", va("%d.%d.%d.%d", b[0], b[1], b[2], b[3]));
            Com_Printf("Connected As %s\n", net_whoami->string);
            Cvar_SetValue("rate", 25000);
            if (netDns1) {
                netState = 6;
            } else {
                netState = 8;
            }
        }
        break;
    }
}

int LAN_LinkStatus(void)
{
    int opt;

    if (netState < 5) {
        return -1;
    }
    opt = 0;
    ngIfGetOption(lanIface, 0x107, &opt);
    return opt & 1;
}

int LAN_AdapterPresent(void)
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

void LAN_Disconnect(void)
{
    int rc;

    if (lanPppoeIface) {
        lanPppoeState = 5;
        while ((rc = LAN_RunPppoe()) != 0) {
            ngYield();
            if (rc == -13) {
                break;
            }
        }
        ngIfClose(lanPppoeIface);
        lanPppoeIface = NULL;
    }
    if (lanIface) {
        ngIfClose(lanIface);
        lanIface = NULL;
        ngExit(0);
    }
}

void LAN_Connect(char *cfg)
{
    Com_sprintf(netPppUser, 32, "%s", cfg + 0x126);
    Com_sprintf(netPppPass, 16, "%s", cfg + 0x146);
    NET_ParseIP(cfg + 0x186, &netLocalAddr);
    NET_ParseIP(cfg + 0x196, &netLocalMask);
    NET_ParseIP(cfg + 0x1a6, &netGateway);
    NET_ParseIP(cfg + 0x166, &netDns1);
    NET_ParseIP(cfg + 0x176, &netDns2);
    if (!netDns1 && netDns2) {
        netDns1 = netDns2;
        netDns2 = 0;
    }
    if (ngInit(lanStackConfig)) {
        Com_Error(ERR_FATAL, "LAN_Connect: stack failure");
    }
    lanIface = ngIfGetPtr("eth0");
    if (!lanIface) {
        Com_Error(ERR_FATAL, "LAN_Connect: ngIfGetPtr failure");
    }
    LAN_SeedDhcp();
    LAN_SetLinkMode(0);
    LAN_SetTimeout(1, 60000);
    LAN_SetTimeout(2, 60000);
    lanDhcpState = 1;
    lanLinkStage = 1;
    lanPppoeState = 1;
}
