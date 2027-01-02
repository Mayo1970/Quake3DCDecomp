/* NexGen (0xbee7c): self test of the ETD LAN adapter. */
typedef struct {
    int errpkt;
    int xmit;
    int rcvmod;
    int filter;
    int trns;
    int mode;
} EtdCfg;

typedef struct {
    unsigned long rxbase;
    unsigned long rxend;
    unsigned long txaddr[6];
    unsigned long rxptr;
    char pad36[2];
    unsigned short imr;
    char pad40[16];
    unsigned long rxok;
} EtdWork;

extern EtdCfg ETMainControl;
extern EtdWork ETMainAdapter;

extern void ETD_DriverInit(void);
extern int ETD_CardInit(void);
extern unsigned char ETD_G2Read8(unsigned long a);
extern unsigned short ETD_G2Read16(unsigned long a);
extern unsigned long ETD_G2Read32(unsigned long a);
extern void ETD_G2Write8(unsigned long a, unsigned char v);
extern void ETD_G2Write16(unsigned long a, unsigned short v);
extern void ETD_G2Write32(unsigned long a, unsigned long v);

int ETD_DiagMain(void)
{
    struct {
        unsigned char b[6];
    }
    mac;
    EtdCfg save;
    unsigned long v;
    unsigned long p;
    unsigned short s;
    unsigned char c;
    unsigned char t[4];
    int i;
    int j;
    int r;
    unsigned long pat;
    (void)sizeof(t);
    save = ETMainControl;
    v = ETD_G2Read32(0xa100141c);
    if (v != 0x41474553) {
        return -31;
    }
    ETD_G2Write32(0xa100141c, 0x55aaff00);
    if (ETD_G2Read32(0xa100141c) != 0x55aaff00) {
        return -32;
    }
    pat = 0xaa5500ff;
    ETD_G2Write32(0xa100141c, pat);
    if (ETD_G2Read32(0xa100141c) != pat) {
        return -33;
    }
    ETD_G2Write32(0xa100141c, v);
    ETD_G2Write8(0xa1001737, 16);
    for (i = 0; i < 1000; i++) {
        if (!(ETD_G2Read8(0xa1001737) & 16)) {
            break;
        }
    }
    if (ETD_G2Read8(0xa1001737) & 12) {
        return -34;
    }
    ETD_G2Write8(0xa1001737, 8);
    if (!(ETD_G2Read8(0xa1001737) & 8)) {
        return -41;
    }
    ETD_G2Write8(0xa1001737, 4);
    if (!(ETD_G2Read8(0xa1001737) & 4)) {
        return -42;
    }
    ETD_G2Write8(0xa1001737, 0);
    ETD_G2Write32(0xa1001708, 0x55aaff00);
    ETD_G2Write32(0xa100170c, pat);
    if (ETD_G2Read32(0xa1001708) != 0x55aaff00 || ETD_G2Read32(0xa100170c) != pat) {
        return -43;
    }
    ETMainControl.xmit = 1;
    ETMainControl.errpkt = 0;
    ETMainControl.rcvmod = 0;
    ETMainControl.filter = -1;
    ETMainControl.trns = 0;
    ETMainControl.mode = 3;
    ETD_DriverInit();
    r = ETD_CardInit();
    if (r < 0) {
        ETMainControl = save;
        return -44;
    }
    ETD_G2Write8(0xa1001737, 12);
    ETD_G2Write32(0xa1001740, ETMainAdapter.rxend);
    ETD_G2Write32(0xa1001744, ETMainAdapter.rxbase);
    ETD_G2Write16(0xa100173e, 0xffff);
    if (!(ETD_G2Read8(0xa1001737) & 1)) {
        ETMainControl = save;
        return -45;
    }
    ETMainControl.xmit = 1;
    ETMainControl.errpkt = 1;
    ETMainControl.rcvmod = 5;
    ETMainControl.filter = -1;
    ETMainControl.trns = 0;
    ETMainControl.mode = 3;
    ETD_DriverInit();
    r = ETD_CardInit();
    if (r < 0) {
        ETMainControl = save;
        return -51;
    }
    ETD_G2Write8(0xa1001737, 12);
    ETD_G2Write32(0xa1001740, ETMainAdapter.rxend);
    ETD_G2Write32(0xa1001744, ETMainAdapter.rxbase);
    ETD_G2Write16(0xa100173e, 0xffff);
    ETMainAdapter.imr = 0;
    ETD_G2Write16(0xa100173c, 0);
    p = ETMainAdapter.txaddr[0] | 0xa0000000;
    for (i = 0; i < 6; i++) {
        ETD_G2Write8(p++, 0xff);
    }
    for (i = 0; i < 6; i++) {
        ETD_G2Write8(p++, mac.b[i]);
    }
    ETD_G2Write8(p++, 0xea);
    ETD_G2Write8(p++, 5);
    for (j = 0; j < 1500; j++) {
        ETD_G2Write8(p++, j + 85);
    }
    p = ETMainAdapter.txaddr[0] | 0xa0000000;
    p += 14;
    for (i = 0; i < 1500; i++) {
        if (ETD_G2Read8(p++) != (unsigned char)(i + 85)) {
            ETMainControl = save;
            return -60;
        }
    }
    ETMainControl.xmit = 1;
    ETMainControl.errpkt = 1;
    ETMainControl.rcvmod = 5;
    ETMainControl.filter = 0;
    ETMainControl.trns = 0;
    ETMainControl.mode = 3;
    ETD_DriverInit();
    r = ETD_CardInit();
    if (r < 0) {
        ETMainControl = save;
        return -71;
    }
    ETD_G2Write8(0xa1001737, 12);
    ETD_G2Write32(0xa1001740, ETMainAdapter.rxend);
    ETD_G2Write32(0xa1001744, ETMainAdapter.rxbase);
    ETD_G2Write16(0xa100173e, 0xffff);
    ETMainAdapter.imr = 83;
    ETD_G2Write16(0xa100173c, 83);
    p = ETMainAdapter.txaddr[0] | 0xa0000000;
    for (i = 0; i < 6; i++) {
        ETD_G2Write8(p++, 0xff);
    }
    for (i = 0; i < 6; i++) {
        ETD_G2Write8(p++, mac.b[i]);
    }
    ETD_G2Write8(p++, 0xea);
    ETD_G2Write8(p++, 5);
    for (i = 0; i < 1500; i++) {
        ETD_G2Write8(p++, i + 90);
    }
    if (ETMainAdapter.rxok != 0) {
        ETMainControl = save;
        return -72;
    }
    p = (ETMainAdapter.txaddr[0] | 0xa0000000);
    p += 14;
    for (i = 0; i < 1500; i += 2) {
        s = ETD_G2Read16(p);
        if ((unsigned char)s != (c = i + 90) ||
            (unsigned char)(s >> 8) != (unsigned char)(c + 1)) {
            ETMainControl = save;
            return -81;
        }
        p += 2;
    }
    ETMainControl = save;
    ETD_DriverInit();
    r = ETD_CardInit();
    if (r < 0) {
        return -91;
    }
    return 0;
}
