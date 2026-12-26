/* Shinobi pdKbd: keyboard server; copies each controller port's keyboard data from Kaede. */
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;

#define NULL ((void *)0)
#define F_KEYBOARD 0x40
#define R_DATA 0x08
#define KBD_DATA_OFFSET 8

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

typedef struct {
    Uint8 on;
    Uint8 old;
    Uint8 connect;
    Uint8 remove;
    Uint8 response;
    Uint8 dst_ap;
    Uint8 src_ap;
    Uint8 datasize;
    void *recvdata;
    Sint32 errcode;
    Uint32 reserved[2];
} KDS_DEVICE;

typedef struct {
    Uint32 type;
} PeriphInfo;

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
    PeriphInfo *info;
} PDS_PERIPHERAL;

typedef struct {
    Uint8 lang;
    Uint8 type;
    Uint8 led;
    Uint8 led_ctrl;
} PDS_KEYBOARDINFO;

typedef struct {
    Uint8 ctrl;
    Uint8 led;
    Uint8 key[6];
    PDS_KEYBOARDINFO *info;
} PDS_KEYBOARD;

void *memset(void *p, int c, unsigned long n);
void kdSetHandler(Uint32 no, void (*fn)(void));
const KDS_DEVICE *kdGetDevice(Sint32 port);
const KDS_DEVICEINFO *kdGetDeviceInfo(Uint32 port);
const Uint8 *kdDevGetFD(const KDS_DEVICEINFO *info, Uint32 func);
const PDS_PERIPHERAL *pdGetPeripheral(Uint32 port);
void pdKbdExecServer(void);

const char pdgKbdBuild[] = "\npdKbd Ver 1.51 Build:Sep 29 2000 10:23:41\n";
static const Uint8 pads[] = { 0, 6, 12, 18 };
Uint32 pdgKbdHandlerNo = 15;
PDS_KEYBOARD pdgKbdData[24];
PDS_KEYBOARDINFO pdgKbdInfo[24];

void pdKbdInit(void)
{
    Sint32 k;
    memset(pdgKbdData, 0, sizeof(pdgKbdData));
    memset(pdgKbdInfo, 0, sizeof(pdgKbdInfo));
    for (k = 0; k < 24; k++)
        pdgKbdData[k].info = &pdgKbdInfo[k];
    kdSetHandler(pdgKbdHandlerNo, pdKbdExecServer);
}

/* the condition starts KBD_DATA_OFFSET bytes into the response; a null fd leaves the port's PDS_KEYBOARDINFO unchanged */
void pdSetKbdData(Sint32 port, const KDS_DEVICE *dev, const KDS_DEVICEINFO *info,
                  const Uint8 *fd)
{
    PDS_KEYBOARD *kb;
    PDS_KEYBOARDINFO *ki;
    const Uint8 *in;
    Uint8 *out;
    Uint32 k;
    (void)info;
    in = dev->recvdata;
    in += KBD_DATA_OFFSET;
    kb = &pdgKbdData[port];
    ki = kb->info;
    kb->ctrl = *in++;
    kb->led = *in++;
    out = kb->key;
    for (k = 0; k < sizeof(kb->key); k++)
        *out++ = *in++;
    if (fd) {
        ki->lang = fd[0];
        ki->type = fd[1];
        ki->led = fd[2];
        ki->led_ctrl = fd[3];
    }
}

void pdSetKbdDataNull(Sint32 port)
{
    PDS_KEYBOARD *kb;
    PDS_KEYBOARDINFO *ki;
    Uint8 *out;
    Uint32 k;
    kb = &pdgKbdData[port];
    ki = kb->info;
    kb->ctrl = 0;
    kb->led = 0;
    out = kb->key;
    for (k = 0; k < sizeof(kb->key); k++)
        *out++ = 0;
    ki->lang = 0;
    ki->type = 0;
    ki->led = 0;
    ki->led_ctrl = 0;
}

const PDS_KEYBOARDINFO *pdKbdGetInfo(Uint32 port)
{
    return &pdgKbdInfo[port];
}

const PDS_KEYBOARD *pdKbdGetData(Uint32 port)
{
    const PDS_PERIPHERAL *p = pdGetPeripheral(port);
    if (p->info->type & 0x40)
        return &pdgKbdData[port];
    return NULL;
}

void pdKbdExecServer(void)
{
    Sint32 port;
    const KDS_DEVICE *dev;
    const KDS_DEVICEINFO *info;
    const Uint8 *fd;
    Uint32 k;

    for (k = 0; k < sizeof(pads); k++) {
        port = pads[k];
        dev = kdGetDevice(port);
        info = kdGetDeviceInfo(port);
        fd = kdDevGetFD(info, F_KEYBOARD);
        if ((info->function & F_KEYBOARD) && !dev->connect && dev->response == R_DATA)
            pdSetKbdData(port, dev, info, fd);
        else
            pdSetKbdDataNull(port);
    }
}

void pdKbdExit(void)
{
    Sint32 k;
    kdSetHandler(pdgKbdHandlerNo, NULL);
    memset(pdgKbdData, 0, sizeof(pdgKbdData));
    memset(pdgKbdInfo, 0, sizeof(pdgKbdInfo));
    for (k = 0; k < 24; k++)
        pdgKbdData[k].info = &pdgKbdInfo[k];
}
