/* Controller vibration through the Shinobi pdVibMx calls. */
typedef unsigned char Uint8;
typedef signed char Sint8;
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Uint8 unit;
    Uint8 flag;
    Sint8 power;
    Uint8 freq;
    Uint8 inc;
    Uint8 reserved[3];
} PDS_VIBPARAM;

typedef struct {
    int power;
    int freq;
    int inc;
    int flag;
} vibParms_t;

extern int maplePorts[4];

Sint32 pdVibMxIsReady(Uint32 port);
Sint32 pdVibMxStart(Uint32 port, const PDS_VIBPARAM *prm);
Sint32 pdVibMxStop(Uint32 port);

void DC_StartVibration(int player, vibParms_t *parms)
{
    PDS_VIBPARAM prm;
    int i;
    int port;

    port = maplePorts[player] + 1;
    for (i = 0; i < 2; i++, port++) {
        if (pdVibMxIsReady(port)) {
            prm.unit = 1;
            prm.flag = parms->flag;
            prm.power = parms->power;
            prm.freq = parms->freq;
            prm.inc = parms->inc;
            pdVibMxStart(port, &prm);
            return;
        }
    }
}

void DC_StopVibration(int player)
{
    int i;
    int port;

    port = maplePorts[player] + 1;
    for (i = 0; i < 2; i++, port++) {
        if (pdVibMxIsReady(port)) {
            pdVibMxStop(port);
            return;
        }
    }
}
