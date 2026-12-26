typedef struct NGmdmst {
    int f0;
    int f4;
    int f8;
    int pad[3];
    int f24;
} NGmdmst;

extern NGmdmst ngDns_data;
int ngDnsInitMod(const char *a, unsigned int b, unsigned int c, int d, int e, int f);

int ngDnsInit(const char *domain, unsigned int dns1, unsigned int dns2)
{
    if (!dns1) {
        return -26;
    }
    ngDns_data.f0 = 0;
    ngDns_data.f8 = 0;
    ngDns_data.f24 = 0;
    ngDnsInitMod(domain, dns1, dns2, 4, 8, 1);
    return 0;
}
