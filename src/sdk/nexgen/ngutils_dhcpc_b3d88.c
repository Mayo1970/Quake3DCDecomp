typedef struct NGrand {
    unsigned long seed;
    unsigned long clients;
    unsigned long clientCur;
    unsigned long timerSelecting;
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
    ngDhcpcVar.clients = 0;
    ngDhcpcVar.clientCur = 0;
    ngDhcpcVar.timerSelecting = 25;
    ngUdp_DirectPort = ngBSwap16(68);
    ngUdp_DirectInput_f = dhcpcInput;
}
