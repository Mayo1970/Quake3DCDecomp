#define strcpy _builtin_strcpy
char *strcpy(char *dest, const char *src);
void *memset(void *, int, unsigned long);

typedef struct NGdnsreq {
    int pad0;
    char data[104];
    char name[68];
} NGdnsreq;

typedef struct NGdnscfg {
    int sc_family;
    int sc_type;
    char pad[18];
    unsigned short port;
    unsigned long server;
    char pad2[40];
} NGdnscfg;

extern unsigned long nexgenADnsMaxTickets;
extern NGdnsreq *nexgenADnsTickets;
extern unsigned long nexgenADnsTicketMask;
extern unsigned long nexgenDnsServerAddr;
unsigned short nexgenADnsNextId = 1;
int ngSockOpen(NGdnscfg *, char *);

int ngADnsInit(unsigned long n, NGdnsreq *tab)
{
    if (!tab) {
        return -1;
    }
    if (n > 32) {
        return -1;
    }
    nexgenADnsTickets = tab;
    nexgenADnsMaxTickets = n;
    nexgenADnsTicketMask = 0;
    memset(nexgenADnsTickets, 0, n * sizeof(NGdnsreq));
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
    for (bit = 1; nexgenADnsTicketMask & bit; bit <<= 1) {
        i++;
    }
    if (i >= nexgenADnsMaxTickets) {
        return -26;
    }
    memset(&cfg, 0, sizeof(cfg));
    cfg.server = nexgenDnsServerAddr;
    if (!cfg.server) {
        return -26;
    }
    cfg.port = 0x3500;
    cfg.sc_family = 2;
    cfg.sc_type = 2;
    req = &nexgenADnsTickets[i];
    memset(req, 0, sizeof(NGdnsreq));
    err = ngSockOpen(&cfg, req->data);
    if (err) {
        return err;
    }
    *(unsigned short *)(req->data + 16) = nexgenADnsNextId++;
    strcpy(req->name, name);
    *idp = (char)i;
    nexgenADnsTicketMask |= bit;
    return 0;
}

int ngADnsReleaseTicket(char *idp)
{
    char id;

    id = *idp;
    if (id < 0 || id > (int)nexgenADnsMaxTickets) {
        return -26;
    }
    nexgenADnsTicketMask &= ~(1 << id);
    *idp = -1;
    return 0;
}
