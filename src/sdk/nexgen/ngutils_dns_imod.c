typedef struct {
    long a, b, c, d, e, f;
} G;
extern G ngDns_data;

int ngDnsInitMod(long a, long b, long c, long d, long e, long f)
{
    if (b) ngDns_data.b = b;
    if (c) ngDns_data.c = c;
    if (a) ngDns_data.a = a;
    if (d) ngDns_data.d = d;
    if (e) ngDns_data.e = e;
    if (f) ngDns_data.f = f;
    return 0;
}
