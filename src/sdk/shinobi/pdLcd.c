/* Shinobi pdLcd: VMU LCD numbers per port and the LCD's facing. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;

typedef struct {
    Uint32 function;
    Uint8 fd[3][4];
    Uint8 is_root;
    Uint8 area_code;
    Uint8 connector_dir[2];
    char product_name[32];
    char license[64];
    Uint16 stdby_pow;
    Uint16 max_pow;
} KDS_DEVICEINFO;

#define N 0
#define F 1
#define L 2
#define R 3
#define X 255

const KDS_DEVICEINFO *kdGetDeviceInfo(Uint32 port);

const char pdgLcdBuild[] = "\npdLcd Ver 1.04 Build:Sep 29 2000 10:23:30\n";

/* indexed by 4 * controller connector_dir[slot] + LCD device connector_dir[0] */
static const Uint8 facing[16] = {
    F, N, L, R, N, F, R, L, R, L, F, N, L, R, N, F,
};

const Uint8 pdgLcdNo[24] = {
    X, 0, 1, X, X, X, X, 2, 3, X, X, X,
    X, 4, 5, X, X, X, X, 6, 7, X, X, X,
};

/* the controller port of each expansion port */
static const Uint8 owner[24] = {
    0, 0, 0, 0, 0, 0, 6, 6, 6, 6, 6, 6,
    12, 12, 12, 12, 12, 12, 18, 18, 18, 18, 18, 18,
};

void pdLcdInit(void)
{
}

Sint32 pdLcdGetDirection(Uint32 port)
{
    const KDS_DEVICEINFO *pad;
    const KDS_DEVICEINFO *lcd;
    Sint32 slot;

    pad = kdGetDeviceInfo(owner[port]);
    lcd = kdGetDeviceInfo(port);
    switch (port) {
    case 2:
    case 8:
    case 14:
    case 20:
        slot = 1;
        break;
    default:
        slot = 0;
        break;
    }
    return facing[(4 * pad->connector_dir[slot]) + lcd->connector_dir[0]];
}

void pdLcdExit(void)
{
}
