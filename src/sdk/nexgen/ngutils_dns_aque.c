#define strcpy _builtin_strcpy
char *strcpy(char *dest, const char *src);
void *memset(void *, int, unsigned long);

typedef struct NGdnsreq {
    int pad0;
    char data[104];
    char name[68];
} NGdnsreq;

typedef struct NGdnscfg {
    int f0;
    int f4;
    char pad[18];
    unsigned short port;
    unsigned long server;
    char pad2[40];
} NGdnscfg;

extern unsigned long g_8c52733c;
extern NGdnsreq *g_8c527340;
extern unsigned long g_8c527344;
extern unsigned long g_8c5292d4;
unsigned short g_8c10f8e4 = 1;
int ngSockOpen(NGdnscfg *, char *);

int ngADnsInit(unsigned long n, NGdnsreq *tab)
{
    if (!tab) {
        return -1;
    }
    if (n > 32) {
        return -1;
    }
    g_8c527340 = tab;
    g_8c52733c = n;
    g_8c527344 = 0;
    memset(g_8c527340, 0, n * sizeof(NGdnsreq));
    return 0;
}

int ngADnsGetTicket(char *idp, const char *name)
{
    NGdnscfg cfg;
    NGdnsreq *req;
    unsigned long i;
    unsigned long bit;
    int err;

    i = 0;
    for (bit = 1; g_8c527344 & bit; bit <<= 1) {
        i++;
    }
    if (i >= g_8c52733c) {
        return -26;
    }
    memset(&cfg, 0, sizeof(cfg));
    cfg.server = g_8c5292d4;
    if (!cfg.server) {
        return -26;
    }
    cfg.port = 0x3500;
    cfg.f0 = 2;
    cfg.f4 = 2;
    req = &g_8c527340[i];
    memset(req, 0, sizeof(NGdnsreq));
    err = ngSockOpen(&cfg, req->data);
    if (err) {
        return err;
    }
    *(unsigned short *)(req->data + 16) = g_8c10f8e4++;
    strcpy(req->name, name);
    *idp = (char)i;
    g_8c527344 |= bit;
    return 0;
}

int ngADnsReleaseTicket(char *idp)
{
    char id;

    id = *idp;
    if (id < 0 || id > (int)g_8c52733c) {
        return -26;
    }
    g_8c527344 &= ~(1 << id);
    *idp = -1;
    return 0;
}
