typedef struct NGrand {
    unsigned long seed;
    unsigned long f4;
    unsigned long f8;
    unsigned long f12;
} NGrand;

typedef struct NGbuf NGbuf;

extern NGrand ngDhcpcVar;
extern unsigned short ngUdp_DirectPort;
extern void (*ngUdp_DirectInput_f)(NGbuf *m, void *from);
unsigned long ngOSClockGetTime(void);
unsigned short ngBSwap16(unsigned short);
void dhcpcInput(NGbuf *m, void *opt);

void dhcpcInit(void)
{
    ngDhcpcVar.seed = ngOSClockGetTime();
    ngDhcpcVar.f4 = 0;
    ngDhcpcVar.f8 = 0;
    ngDhcpcVar.f12 = 25;
    ngUdp_DirectPort = ngBSwap16(68);
    ngUdp_DirectInput_f = dhcpcInput;
}
