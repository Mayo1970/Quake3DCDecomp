typedef struct NGmdmst {
    int dns_domain;
    int f4;
    int dns_addr2;
    int pad[3];
    int dns_curserv;
} NGmdmst;

extern NGmdmst ngDns_data;
int ngDnsInitMod(const char *a, unsigned int b, unsigned int c, int d, int e, int f);

int ngDnsInit(const char *domain, unsigned int dns1, unsigned int dns2)
{
    if (!dns1) {
        return -26;
    }
    ngDns_data.dns_domain = 0;
    ngDns_data.dns_addr2 = 0;
    ngDns_data.dns_curserv = 0;
    ngDnsInitMod(domain, dns1, dns2, 4, 8, 1);
    return 0;
}
