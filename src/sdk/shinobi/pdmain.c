/* Shinobi pd 1.50: peripheral server that turns Kaede device data into PDS_PERIPHERAL, plus gun calls. */
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;
typedef long Bool;

#define NULL ((void *)0)
#define DEVICES 24
#define FUNC_CONTROLLER 0x01
#define FUNC_ARGUN 0x20
#define MODE_OPTIMIZE 0
#define MODE_ENDIAN 5
#define MODE_GUN 8
#define MODE_FLASH 9
#define BTN_TL (1 << 17)
#define BTN_TR (1 << 16)
#define HAS_AY2 (1 << 21)
#define HAS_AX2 (1 << 20)
#define HAS_AY1 (1 << 19)
#define HAS_AX1 (1 << 18)
#define HAS_AL (1 << 17)
#define HAS_AR (1 << 16)
#define ACTIVE 0
#define ERR_RETRY 0xff0000fc
#define ERR_GENERIC 0xff000000

typedef struct {
    Uint8 on, old, connect, remove;
    Uint8 response, dst_ap, src_ap, datasize;
    void *recvdata;
    Sint32 errcode;
    Uint32 reserved[2];
} KDS_DEVICE;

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

typedef struct { Uint32 button; } KDS_CONTROLLERINFO;

typedef struct {
    Uint32 id;
    Uint32 support;
    Uint32 on;
    Uint32 off;
    Uint32 press;
    Uint32 release;
    Uint16 r, l;
    Sint16 x1, y1, x2, y2;
    char *name;
    void *extend;
    Uint32 old;
    KDS_DEVICEINFO *info;
} PDS_PERIPHERAL;

void *memset(void *p, int c, unsigned long n);
Sint32 kdInitSystem(void *r, void *s);
Sint32 kdInitSystemEx(Sint32 *map, void **r, void *s, Sint32 n);
void kdExitSystem(void);
const KDS_DEVICE *kdGetDevice(Sint32 d);
const KDS_DEVICEINFO *kdGetDeviceInfo(Sint32 d);
Sint32 kdDevGetControllerInfo(KDS_CONTROLLERINFO *out, const KDS_DEVICEINFO *inf);
Sint32 kdSetDriverMode(Sint32 type, Sint32 mode);
Sint32 kdGetDriverMode(Sint32 type);
void kdSetHandler(Uint32 no, void (*fn)(void));
void kdGetGunPosition(Sint32 *x, Sint32 *y);
Sint32 kdGetGunLatchedPort(void);
void kdSetGunTrigger(Uint32 port);
void kdSetGunCallback(Sint32 (*fn)(void));
void pdExecPeripheralServerUser(void);

const char pdgBuild[] = "\npd Ver 1.50 Build:Sep 29 2000 10:23:37\n";
const Uint32 pdgGunHandlerNo = 10;
const Bool pdgAutoServer = 1;
static const char noName[] = "(no device)";
static const Sint32 gunPort[4] = {0, 6, 12, 18};

Bool pdgEnableSupport;
Bool pdgKaedeInitFlag;
Uint32 pdgGunMode;
PDS_PERIPHERAL pdgPeripheral[DEVICES];
Sint32 pdgPerError[DEVICES];
Sint32 pdgLogic;
Uint8 pdgThOn;
Uint8 pdgThOff;
/* trigger state that holds TL/TR while the analog value sits between the thresholds */
static Uint8 heldL[DEVICES];
static Uint8 heldR[DEVICES];

static void blank(PDS_PERIPHERAL *p);

void pdInitPeripheral(Sint32 logic, void *recvbuf, void *sendbuf)
{
    Sint32 n;

    pdgLogic = logic;
    pdgKaedeInitFlag = 0;
    pdgEnableSupport = 1;
    pdgGunMode = 0;
    memset(pdgPeripheral, 0, sizeof(pdgPeripheral));
    if (sendbuf != NULL && recvbuf != NULL) {
        pdgKaedeInitFlag = 1;
        kdInitSystem(recvbuf, sendbuf);
    }
    for (n = 0; n < DEVICES; n++) {
        pdgPeripheral[n].info = (KDS_DEVICEINFO *)kdGetDeviceInfo(n);
        blank(&pdgPeripheral[n]);
        pdgPerError[n] = 0;
        heldL[n] = 0;
        heldR[n] = 0;
    }
    pdgThOn = 192;
    pdgThOff = 160;
}

void pdInitPeripheralEx(Sint32 logic, Sint32 *map, void **recvbuf, void *sendbuf, Sint32 num)
{
    Sint32 n;

    pdgLogic = logic;
    pdgKaedeInitFlag = 0;
    pdgEnableSupport = 1;
    pdgGunMode = 0;
    memset(pdgPeripheral, 0, sizeof(pdgPeripheral));
    if (sendbuf != NULL && recvbuf != NULL) {
        pdgKaedeInitFlag = 1;
        kdInitSystemEx(map, recvbuf, sendbuf, num);
    }
    for (n = 0; n < DEVICES; n++) {
        pdgPeripheral[n].info = (KDS_DEVICEINFO *)kdGetDeviceInfo(n);
        blank(&pdgPeripheral[n]);
        pdgPerError[n] = 0;
        heldL[n] = 0;
        heldR[n] = 0;
    }
    pdgThOn = 192;
    pdgThOff = 160;
}

static void blank(PDS_PERIPHERAL *p)
{
    p->id = 0;
    p->support = 0;
    if (pdgLogic == ACTIVE) {
        p->on = 0;
        p->off = 0xffffffff;
        p->press = 0;
        p->release = 0;
    } else {
        p->on = 0xffffffff;
        p->off = 0;
        p->press = 0xffffffff;
        p->release = 0xffffffff;
    }
    p->x1 = p->y1 = p->x2 = p->y2 = p->l = p->r = 0;
    p->extend = NULL;
    p->name = (char *)noName;
}

/* Condition bytes: buttons lo/hi, R, L, X1, Y1, X2, Y2; buttons are active low. */
static void readPad(PDS_PERIPHERAL *p, const KDS_DEVICE *d, Sint32 n)
{
    Uint32 on;
    Uint8 *c;

    c = d->recvdata;
    c = c + 8;
    on = c[0] | c[1] << 8 | 0xffff0000;
    if (c[3] >= pdgThOn) {
        on &= ~BTN_TL;
        heldL[n] = 1;
    } else if (c[3] <= pdgThOff) {
        on |= BTN_TL;
        heldL[n] = 0;
    } else if (heldL[n]) {
        on &= ~BTN_TL;
    }
    if (c[2] >= pdgThOn) {
        on &= ~BTN_TR;
        heldR[n] = 1;
    } else if (c[2] <= pdgThOff) {
        on |= BTN_TR;
        heldR[n] = 0;
    } else if (heldR[n]) {
        on &= ~BTN_TR;
    }
    if (pdgLogic == ACTIVE) {
        on ^= 0xffffffff;
    }
    p->on = on;
    p->r = (p->support & HAS_AR) ? c[2] : 0;
    p->l = (p->support & HAS_AL) ? c[3] : 0;
    p->x1 = (p->support & HAS_AX1) ? c[4] - 128 : 0;
    p->y1 = (p->support & HAS_AY1) ? c[5] - 128 : 0;
    p->x2 = (p->support & HAS_AX2) ? c[6] - 128 : 0;
    p->y2 = (p->support & HAS_AY2) ? c[7] - 128 : 0;
}

/* Type A drops bits 0-15, moves bits 18-31 down to 8-21 and fills a nibble each for L and R. */
static Uint32 typeA(Uint32 s)
{
    Uint32 r = (s >> 10) & 0x3fff00;

    if (s & HAS_AL) {
        r |= 0xf0;
    }
    if (s & HAS_AR) {
        r |= 0x0f;
    }
    return r;
}

static void identify(PDS_PERIPHERAL *p, const KDS_DEVICEINFO *inf)
{
    KDS_CONTROLLERINFO ci;

    if (inf->function & FUNC_CONTROLLER) {
        if (kdDevGetControllerInfo(&ci, inf) < 0) {
            p->support = 0;
            p->id = 0;
            return;
        }
    }
    /* A gun without the controller function leaves ci unset, as in the library. */
    if (kdGetDriverMode(MODE_ENDIAN) == 1) {
        p->support = typeA(ci.button);
    } else {
        p->support = ci.button;
    }
    p->id = p->support;
    p->name = (char *)inf->product_name;
}

static Sint32 errorOf(PDS_PERIPHERAL *p, const KDS_DEVICEINFO *inf, const KDS_DEVICE *d)
{
    (void)p;
    (void)inf;
    switch (d->response) {
    case 0xfc:
        return (Sint32)ERR_RETRY;
    case 0xff:
    case 0x08:
    case 0x05:
    case 0x06:
    case 0:
        return 0;
    default:
        return (Sint32)ERR_GENERIC;
    }
}

void pdExecPeripheralServer(void)
{
    if (pdgAutoServer) {
        pdExecPeripheralServerUser();
    }
}

void pdExecPeripheralServerUser(void)
{
    Sint32 n;
    Sint32 k;
    const KDS_DEVICE *d;
    const KDS_DEVICEINFO *inf;
    PDS_PERIPHERAL *p;
    Uint32 diff;

    for (n = 0, k = 0; n < DEVICES; n++, k++) {
        d = kdGetDevice(n);
        inf = kdGetDeviceInfo(n);
        p = &pdgPeripheral[n];
        p->info = (KDS_DEVICEINFO *)inf;
        p->old = p->on;
        pdgPerError[n] = errorOf(p, inf, d);
        if (n % 6 == 0) {
            if ((inf->function & (FUNC_CONTROLLER | FUNC_ARGUN)) && d->connect == 0 && d->response == 0x08) {
                identify(p, inf);
                readPad(p, d, n);
            } else {
                blank(p);
            }
            p->off = ~p->on;
            if (pdgLogic == ACTIVE) {
                diff = p->old ^ p->on;
                p->press = p->on & diff;
                p->release = diff & p->off;
            } else {
                diff = p->old ^ p->on;
                diff ^= 0xffffffff;
                p->press = p->on | diff;
                p->release = diff | p->off;
            }
        } else {
            p->name = (char *)inf->product_name;
        }
    }
}

const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port)
{
    return &pdgPeripheral[port];
}

void pdExitPeripheral(void)
{
    Sint32 n;

    if (pdgKaedeInitFlag) {
        kdExitSystem();
    }
    memset(pdgPeripheral, 0, sizeof(pdgPeripheral));
    for (n = 0; n < DEVICES; n++) {
        blank(&pdgPeripheral[n]);
        pdgPerError[n] = 0;
    }
}

Sint32 pdGetPeripheralError(Uint32 port)
{
    return pdgPerError[port];
}

const KDS_DEVICEINFO *pdGetPeripheralInfo(Uint32 port)
{
    return kdGetDeviceInfo(port);
}

void pdSetMode(Sint32 mode)
{
    kdSetDriverMode(MODE_ENDIAN, mode);
}

Sint32 pdGetMode(void)
{
    return kdGetDriverMode(MODE_ENDIAN);
}

void pdSetOptimize(Uint32 count)
{
    kdSetDriverMode(MODE_OPTIMIZE, count);
}

Uint32 pdGetOptimize(void)
{
    return kdGetDriverMode(MODE_OPTIMIZE);
}

void pdSetThreshold(Uint8 on, Uint8 off)
{
    pdgThOn = on;
    pdgThOff = off;
}

void pdGunEnter(Uint32 ports)
{
    if (ports) {
        kdSetDriverMode(MODE_GUN, ports);
        kdSetDriverMode(MODE_FLASH, -1);
        pdgGunMode = ports;
    }
}

void pdGunLeave(void)
{
    kdSetDriverMode(MODE_GUN, 0);
    kdSetDriverMode(MODE_FLASH, 0);
    kdSetHandler(pdgGunHandlerNo, NULL);
    pdgGunMode = 0;
}

Sint32 pdGunCheck(void)
{
    return kdGetDriverMode(MODE_GUN);
}

void pdGunGetPosition(Sint32 *x, Sint32 *y)
{
    kdGetGunPosition(x, y);
}

void pdGunSetFlashColor(Uint32 color)
{
    kdSetDriverMode(MODE_FLASH, color);
}

Uint32 pdGunGetFlashColor(void)
{
    return kdGetDriverMode(MODE_FLASH);
}

Sint32 pdGunGetLatchedPort(void)
{
    Sint32 port = kdGetGunLatchedPort();

    if (port > 0) {
        port = gunPort[port];
    }
    return port;
}

void pdGunSetTrigger(Uint32 port)
{
    switch (port) {
    case 0: kdSetGunTrigger(0); break;
    case 6: kdSetGunTrigger(1); break;
    case 12: kdSetGunTrigger(2); break;
    case 18: kdSetGunTrigger(3); break;
    }
}

void pdGunSetCallback(Sint32 (*fn)(void))
{
    kdSetGunCallback(fn);
}
