/* ui_internet.c; the DC internet account screen: dial-up and LAN settings, dial summary and save prompts. */
#define NULL ((void *)0)
#define strcmp _builtin_strcmp

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *item, int key);
    int (*key)(void *m, void *item, int down, int key);
    void (*draw)(void *item, int focus);
} item_t;

typedef struct {
    item_t item;
    int width;
    int height;
    int *shader;
    int *focusShader;
} button_t;

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int height;
    int unknown20[3];
    char *text;
    int unknown36;
    int lines;
    int unknown44[4];
} helpbox_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(void *item, int key);
    int unknown24;
    int cursor;
    int time;
    int unknown36;
    int depth;
} menu_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int unknown0[3];
    float scale;
    int unknown16[5];
    int height;
} font_t;

typedef struct {
    char *label;
    char *hint;
    int flags;
    font_t *font;
    int color;
    int color2;
    int maxchars;
    int width;
    int cursor;
    int scroll;
    int changed;
    int blink;
    short buffer[64];
} field_t;

typedef struct {
    char *label;
    int value;
} toggle_t;

typedef struct {
    int type;
    int id;
    void *data;
} entry_t;

typedef struct {
    char pad0[156];
    int frametime;
    int realtime;
} clientStatic_t;

typedef struct {
    char callwait[16];
    char outside[16];
    char longdist[32];
    char area[32];
    unsigned char pulse;
    unsigned char dialarea;
    char user[28];
    char pass[16];
    char phone[40];
    char unknown182[80];
    char dns1[16];
    char dns2[16];
    char lanuser[32];
    char lanpass[32];
    char landns1[16];
    char landns2[16];
    char ip[16];
    char mask[16];
    char gateway[16];
} dialinfo_t;

extern clientStatic_t g_8c232be0;
extern int g_8c525aa0;
extern int g_8c525c74;
extern font_t g_8c10d0a0;
extern font_t g_8c10d118;
extern font_t g_8c10d6e0;
extern font_t g_8c10d7d0;
extern int g_8c525a94;
extern int g_8c525a98;
extern int g_8c525b04;
extern int g_8c525b08;
extern int g_8c525b0c;
extern int g_8c525b10;
extern int g_8c525b1c;
extern int g_8c525b20;
extern int g_8c525b24;
extern int g_8c525b28;
extern int g_8c525c60;
extern int g_8c525c64;
extern int g_8c525cc4;
extern int g_8c525cc8;

char *va(char *format, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
unsigned long strlen(const char *s);
int strcmp(const char *a, const char *b);
int strncmp(const char *a, const char *b, unsigned long n);
void *fn_8c055d78(void *dst, const void *src, int n);
int fn_8c06beae(const char *in, int size, int flags, char *out);
int fn_8c0520e6(const char *s, int *addr);
int fn_8c05276c(void);
int fn_8c052ef8(int account);
int fn_8c052f3c(int account, dialinfo_t *info);
int fn_8c052fdc(int account, dialinfo_t *info);
void fn_8c0530e4(void);
void fn_8c053132(void);
void fn_8c0985b0(void);
void fn_8c0ab086(field_t *field, int a, char *text);
void fn_8c0ab132(int x, int y, field_t *field, int cursor);
int fn_8c0ab338(field_t *field, int down, int key);
void fn_8c0ada14(helpbox_t *box);
void fn_8c0adee0(char *title);
void fn_8c0adf18(menu_t *m);
void fn_8c0ae066(menu_t *m, int id);
int fn_8c0ae092(menu_t *m, void *item, int key);
void fn_8c0ae34c(int x, int y, int w, int h, int a, int b);
void fn_8c0ae408(int a, int b, int c, int d, int e, int f, char *text);
void fn_8c0ae612(int sound);
void fn_8c0ae69c(int a, int b);
void fn_8c0ae7a0(menu_t *m, int a);
void fn_8c0ae940(shaderinfo_t *shaders);
unsigned int fn_8c0aed34(unsigned int from, unsigned int to, float frac);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
void fn_8c0af296(int x, int y, int w, int h, unsigned int color, int shader);
void fn_8c0af39c(int x, int y, int w, int h, unsigned int color1, unsigned int color2, int shader);
void fn_8c0af64c(int x, int y, int w, int h);
void fn_8c0af764(short *field, int a, int b, int c, char *out);
void fn_8c0b2a8a(void);
void fn_8c0b46b4(char *text1, char *text2, int mode, int arg, void (*action)(int id, int arg));
void fn_8c0b637c(void);
double sin(double x);

dialinfo_t g_8c5267cc;
int g_8c526984;
static int g_8c526988;
static int g_8c52698c;
static int g_8c526990;
static int g_8c526994;
static entry_t *g_8c526998;
static int g_8c52699c;

static int fn_8c0b1b3c(void *m, void *item, int down, int key);
static void fn_8c0b1b8e(item_t *item, int focus);
static int fn_8c0b1c3c(void *m, void *item, int down, int key);
static void fn_8c0b1d84(item_t *item, int focus);
static void fn_8c0b2118(button_t *b, int focus);
static int fn_8c0b2230(item_t *item, int key);
static void fn_8c0b23d4(void);
static int fn_8c0b2404(void *item, int key);
static void fn_8c0b2474(void);

static shaderinfo_t g_8c10da3c[] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525cc4, "bracket1" },
    { &g_8c525cc8, "bracket2" },
    { &g_8c525c60, "ui/bracket1_layer" },
    { &g_8c525c64, "ui/bracket2_layer" },
    { &g_8c525b0c, "button3_left0" },
    { &g_8c525b10, "button3_left1" },
    { &g_8c525b1c, "button3_right0" },
    { &g_8c525b20, "button3_right1" },
    { &g_8c525a94, "seganet_center0" },
    { &g_8c525a98, "seganet_center1" },
    { NULL, NULL }
};
static char *g_8c10dab4[] = {
    "^/ENTER THE PHONE NUMBER INCLUDING AREA CODE OF YOUR INTERNET SERVICE PROVIDER TO BE DIALED. EXAMPLE: \"800-123-4567\". ",
    "^/ENTER THE USER NAME FOR YOUR INTERNET ACCOUNT. EXAMPLE: \"GAMER@SEGA.NET\". ",
    "^/ENTER THE PASSWORD FOR YOUR INTERNET ACCOUNT. ",
    "^/RETURN TO THE PREVIOUS MENU. ",
    "^/START CONNECTING TO THE INTERNET. ",
    "^/OPTIONAL: ENTER THE PRIMARY DNS FOR YOUR INTERNET ACCOUNT. IF IN DOUBT, USE \"0.0.0.0\". CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE SECONDARY DNS FOR YOUR INTERNET ACCOUNT. IF IN DOUBT, USE \"0.0.0.0\". CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/GET 50 FREE HOURS ONLINE FROM SEGANET.  THE GAMER'S ISP CHOICE. ",
    "^/USE \x02\x03 TO SELECT AN ALTERNATE DIAL-UP ACCOUNT. ",
    "^/OPTIONAL: ENTER THE CODES YOUR PHONE NEEDS TO GET AN OUTSIDE LINE. RESIDENTIAL PHONES DO NOT NEED THIS. EXAMPLE: \"9\". ",
    "^/OPTIONAL: ENTER THE CODES TO DISABLE CALL WAITING. IF YOU DO NOT HAVE CALL WAITING YOU DO NOT NEED THIS. EXAMPLE: \"*70\". ",
    "^/OPTIONAL: ENTER THE CODES FOR LONG DISTANCE CALLING. EXAMPLE: \"1\". ",
    "^/OPTIONAL: ENTER YOUR LOCAL AREA CODE. EXAMPLE: \"123\". ",
    "^/USE \x02\x03 TO TURN ON OR OFF. SET TO ON IF YOUR LOCAL AREA CODE YOU ENTERED SHOULD BE DIALED AS PART OF THE PHONE NUMBER. SOME AREAS REQUIRE AN AREA CODE FOR LOCAL CALLS. ",
    "^/USE \x02\x03 TO TURN ON OR OFF. SET TO ON IF YOUR PHONE LINE REQUIRES THE OLDER PULSE DIALING METHOD. ",
    "^/THIS IS THE DIALING STRING THE MODEM WILL USE TO CONNECT. ",
    "^/ENTER THE USER NAME FOR YOUR ACCOUNT IF USING PPP OVER ETHERNET. THIS NAME IS PROVIDED BY YOUR INTERNET PROVIDER (FOR THIS SUPPORTED PROTOCOL ONLY). CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/ENTER THE PASSWORD FOR YOUR ACCOUNT IF USING PPP OVER ETHERNET. THIS PASSWORD IS PROVIDED BY YOUR INTERNET PROVIDER (FOR THIS SUPPORTED PROTOCOL ONLY). CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE INTERNET ADDRESS OF YOUR DREAMCAST. IF IN DOUBT, USE \"0.0.0.0\". AN ADDRESS IS PROVIDED BY SOME INTERNET PROVIDERS OR AUTOMATICALLY ASSIGNED BY DHCP ON CONNECTION. CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE SUBNET MASK OF YOUR INTERNET ADDRESS. IF IN DOUBT, USE \"255.255.255.0\". THIS ADDRESS IS PROVIDED BY SOME INTERNET PROVIDERS. CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE ADDRESS TO A ROUTER ON YOUR NETWORK. IF IN DOUBT, USE \"0.0.0.0\". THIS ADDRESS IS PROVIDED BY SOME INTERNET PROVIDERS. CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE ADDRESS OF A PRIMARY NAME SERVER. IF IN DOUBT, USE \"0.0.0.0\". THIS ADDRESS IS PROVIDED BY SOME INTERNET PROVIDERS. CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
    "^/OPTIONAL: ENTER THE ADDRESS OF A SECONDARY NAME SERVER. IF IN DOUBT, USE \"0.0.0.0\". THIS ADDRESS IS PROVIDED BY SOME INTERNET PROVIDERS. CONTACT YOUR INTERNET PROVIDER FOR DETAILS. ",
};
static field_t g_8c10db10 = { "USER NAME:", "", 0x2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10dbc0 = { "PASSWORD:", "", 0x40, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10dc70 = { "IP ADDRESS:", "", 0x40002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10dd20 = { "SUBNET MASK:", "", 0x40002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10ddd0 = { "GATEWAY:", "", 0x40002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10de80 = { "PRIMARY DNS:", "", 0x40002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10df30 = { "SECONDARY DNS:", "", 0x40002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10dfe0 = { "OUTSIDE LINE PREFIX:", "", 0x20002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10e090 = { "CALL WAITING PREFIX:", "", 0x20002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10e140 = { "LONG DISTANCE PREFIX:", "", 0x20002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10e1f0 = { "LOCAL AREA CODE:", "", 0x10002, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static field_t g_8c10e2a0 = { "PHONE NUMBER:", "", 0x2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static toggle_t g_8c10e350 = { "DIAL LOCAL AREA CODE:", 0 };
static toggle_t g_8c10e358 = { "PULSE DIALING:", 0 };
static field_t g_8c10e360 = { "SUMMARY DIAL: (READ-ONLY)", NULL, 0x802, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 26, 0, 0, 0, 0, { 0 } };
static entry_t g_8c10e410[] = {
    { 103, 1, &g_8c10db10 },
    { 103, 2, &g_8c10dbc0 },
    { 103, 5, &g_8c10de80 },
    { 103, 6, &g_8c10df30 },
    { 103, 9, &g_8c10dfe0 },
    { 103, 10, &g_8c10e090 },
    { 103, 11, &g_8c10e140 },
    { 103, 12, &g_8c10e1f0 },
    { 103, 0, &g_8c10e2a0 },
    { 107, 13, &g_8c10e350 },
    { 107, 14, &g_8c10e358 },
    { 103, 15, &g_8c10e360 },
};
static entry_t g_8c10e4a0[] = {
    { 103, 16, &g_8c10db10 },
    { 103, 17, &g_8c10dbc0 },
    { 103, 18, &g_8c10dc70 },
    { 103, 19, &g_8c10dd20 },
    { 103, 20, &g_8c10ddd0 },
    { 103, 21, &g_8c10de80 },
    { 103, 22, &g_8c10df30 },
};
static item_t g_8c10e4f4 = { 105, 100, 0, 110, 0, (int (*)(void *, int))fn_8c0b2230, fn_8c0b1b3c, (void (*)(void *, int))fn_8c0b1b8e };
static item_t g_8c10e514 = { 105, 101, 0, 155, 0, (int (*)(void *, int))fn_8c0b2230, fn_8c0b1c3c, (void (*)(void *, int))fn_8c0b1d84 };
static button_t g_8c10e534 = { { 104, 102, 75, 375, 1, (int (*)(void *, int))fn_8c0b2230, NULL, (void (*)(void *, int))fn_8c0b2118 }, 171, 72, &g_8c525b0c, &g_8c525b10 };
static button_t g_8c10e564 = { { 104, 103, 210, 362, 1, (int (*)(void *, int))fn_8c0b2230, NULL, (void (*)(void *, int))fn_8c0b2118 }, 219, 94, &g_8c525a94, &g_8c525a98 };
static button_t g_8c10e594 = { { 104, 104, 394, 375, 1, (int (*)(void *, int))fn_8c0b2230, NULL, (void (*)(void *, int))fn_8c0b2118 }, 171, 72, &g_8c525b1c, &g_8c525b20 };
static helpbox_t g_8c10e5c4 = { 102, 105, 0, 345, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *g_8c10e600[] = { &g_8c10e4f4, &g_8c10e514, &g_8c10e534, &g_8c10e564, &g_8c10e594, &g_8c10e5c4 };
static menu_t g_8c10e618 = { 1, 6, g_8c10e600, fn_8c0b2474, fn_8c0b23d4, fn_8c0b2404, 0, 0, 0, 0, 0 };

void fn_8c0b0e80(void)
{
    char buf[64];
    char phone[64];
    char area[64];
    char *p;
    int left;
    int len;
    int areaLen;
    int phoneLen;

    buf[0] = 0;
    left = sizeof(buf);
    p = buf;
    if (g_8c10dfe0.buffer[0]) {
        fn_8c0af764(g_8c10dfe0.buffer, 64, 64, 0, p);
        len = strlen(p);
        if (len && p[len - 1] != ',') {
            p[len] = ',';
            p[len + 1] = 0;
            len++;
        }
        left -= len;
        p += len;
    }
    if (g_8c10e090.buffer[0]) {
        fn_8c0af764(g_8c10e090.buffer, left, left, 0, p);
        len = strlen(p);
        left -= len;
        p += len;
    }
    fn_8c06beae(buf, 64, 2, buf);
    fn_8c0af764(g_8c10e1f0.buffer, 64, 64, 0, area);
    fn_8c0af764(g_8c10e2a0.buffer, 64, 64, 0, phone);
    areaLen = fn_8c06beae(area, 64, 3, area);
    phoneLen = fn_8c06beae(phone, 64, 3, phone);
    if (phoneLen <= 7) {
        Com_sprintf(phone, 64, va("%s%s", area, phone));
        phoneLen = strlen(phone);
    }
    if (areaLen && !strncmp(area, phone, areaLen)) {
        if (phoneLen >= areaLen) {
            Q_strncpyz(phone, phone + areaLen, phoneLen - areaLen + 1);
        }
        if (g_8c10e350.value) {
            Q_strncpyz(p, area, left);
            len = strlen(p);
            left -= len;
            p += len;
        }
    } else if (g_8c10e140.buffer[0]) {
        fn_8c0af764(g_8c10e140.buffer, left, left, 0, p);
        len = strlen(p);
        left -= len;
        p += len;
    }
    Q_strncpyz(p, phone, left);
    len = strlen(p);
    p += len;
    fn_8c0ab086(&g_8c10e360, 0, buf);
}

void fn_8c0b1050(int account)
{
    dialinfo_t info; /* unused, but the disc reserves its stack */

    (void)sizeof(info);
    fn_8c052f3c(account, &g_8c5267cc);
    if (!g_8c52699c) {
        g_8c10e090.maxchars = 16;
        fn_8c0ab086(&g_8c10e090, 0, g_8c5267cc.callwait);
        g_8c10dfe0.maxchars = 16;
        fn_8c0ab086(&g_8c10dfe0, 0, g_8c5267cc.outside);
        g_8c10e140.maxchars = 32;
        fn_8c0ab086(&g_8c10e140, 0, g_8c5267cc.longdist);
        g_8c10e1f0.maxchars = 32;
        fn_8c0ab086(&g_8c10e1f0, 0, g_8c5267cc.area);
        g_8c10e358.value = g_8c5267cc.pulse;
        g_8c10e350.value = g_8c5267cc.dialarea;
        g_8c10e2a0.maxchars = 40;
        fn_8c0ab086(&g_8c10e2a0, 0, g_8c5267cc.phone);
        g_8c10db10.maxchars = 28;
        fn_8c0ab086(&g_8c10db10, 0, g_8c5267cc.user);
        g_8c10dbc0.maxchars = 16;
        fn_8c0ab086(&g_8c10dbc0, 0, g_8c5267cc.pass);
        g_8c10de80.maxchars = 16;
        fn_8c0ab086(&g_8c10de80, 0, g_8c5267cc.dns1);
        g_8c10df30.maxchars = 16;
        fn_8c0ab086(&g_8c10df30, 0, g_8c5267cc.dns2);
        fn_8c0b0e80();
    } else {
        g_8c10db10.maxchars = 32;
        fn_8c0ab086(&g_8c10db10, 0, g_8c5267cc.lanuser);
        g_8c10dbc0.maxchars = 32;
        fn_8c0ab086(&g_8c10dbc0, 0, g_8c5267cc.lanpass);
        g_8c10dc70.maxchars = 16;
        fn_8c0ab086(&g_8c10dc70, 0, g_8c5267cc.ip);
        g_8c10dd20.maxchars = 16;
        fn_8c0ab086(&g_8c10dd20, 0, g_8c5267cc.mask);
        g_8c10ddd0.maxchars = 16;
        fn_8c0ab086(&g_8c10ddd0, 0, g_8c5267cc.gateway);
        g_8c10de80.maxchars = 16;
        fn_8c0ab086(&g_8c10de80, 0, g_8c5267cc.landns1);
        g_8c10df30.maxchars = 16;
        fn_8c0ab086(&g_8c10df30, 0, g_8c5267cc.landns2);
    }
}

void fn_8c0b120a(int account)
{
    fn_8c052fdc(account, &g_8c5267cc);
}

static int fn_8c0b1264(void)
{
    dialinfo_t old;
    dialinfo_t info;
    char number[64];
    char area[4];
    char rest[8];
    char *text;
    int changed;
    int len;

    fn_8c052f3c(g_8c526984, &old);
    fn_8c055d78(&info, &old, sizeof(info));
    changed = 0;
    if (!g_8c52699c) {
        if (g_8c10e090.changed) {
            fn_8c0af764(g_8c10e090.buffer, 16, 16, 0, info.callwait);
            if (strcmp(old.callwait, info.callwait)) {
                changed = 1;
            }
        }
        if (g_8c10dfe0.changed) {
            fn_8c0af764(g_8c10dfe0.buffer, 16, 16, 0, info.outside);
            if (strcmp(old.outside, info.outside)) {
                changed = 1;
            }
        }
        if (g_8c10e140.changed) {
            fn_8c0af764(g_8c10e140.buffer, 32, 32, 0, info.longdist);
            if (strcmp(old.longdist, info.longdist)) {
                changed = 1;
            }
        }
        if (g_8c10e1f0.changed) {
            fn_8c0af764(g_8c10e1f0.buffer, 32, 32, 0, info.area);
            if (strcmp(old.area, info.area)) {
                changed = 1;
            }
        }
        info.pulse = g_8c10e358.value;
        if (old.pulse != info.pulse) {
            changed = 1;
        }
        info.dialarea = g_8c10e350.value;
        if (old.dialarea != info.dialarea) {
            changed = 1;
        }
        if (g_8c10e2a0.changed) {
            fn_8c0af764(g_8c10e2a0.buffer, 40, 40, 0, info.phone);
            if (strcmp(old.phone, info.phone)) {
                changed = 1;
                fn_8c06beae(info.phone, 64, 3, number);
                len = strlen(number);
                if (len == 10) {
                    Q_strncpyz(area, number, 4);
                    Q_strncpyz(rest, number + 3, 8);
                    text = va("(%s)%s", area, rest);
                } else if (len == 7 && strlen(info.area) == 3) {
                    text = va("(%s)%s", info.area, number);
                } else {
                    text = info.phone;
                }
                Q_strncpyz(info.phone, text, 40);
            }
        }
        if (g_8c10db10.changed) {
            fn_8c0af764(g_8c10db10.buffer, 28, 28, 0, info.user);
            if (strcmp(old.user, info.user)) {
                changed = 1;
            }
        }
        if (g_8c10dbc0.changed) {
            fn_8c0af764(g_8c10dbc0.buffer, 16, 16, 0, info.pass);
            if (strcmp(old.pass, info.pass)) {
                changed = 1;
            }
        }
        if (g_8c10de80.changed) {
            fn_8c0af764(g_8c10de80.buffer, 16, 16, 0, info.dns1);
            if (strcmp(old.dns1, info.dns1)) {
                changed = 1;
            }
        }
        if (g_8c10df30.changed) {
            fn_8c0af764(g_8c10df30.buffer, 16, 16, 0, info.dns2);
            if (strcmp(old.dns2, info.dns2)) {
                changed = 1;
            }
        }
    } else {
        if (g_8c10db10.changed) {
            fn_8c0af764(g_8c10db10.buffer, 32, 32, 0, info.lanuser);
            if (strcmp(old.lanuser, info.lanuser)) {
                changed = 1;
            }
        }
        if (g_8c10dbc0.changed) {
            fn_8c0af764(g_8c10dbc0.buffer, 32, 32, 0, info.lanpass);
            if (strcmp(old.lanpass, info.lanpass)) {
                changed = 1;
            }
        }
        if (g_8c10dc70.changed) {
            fn_8c0af764(g_8c10dc70.buffer, 16, 16, 0, info.ip);
            if (strcmp(old.ip, info.ip)) {
                changed = 1;
            }
        }
        if (g_8c10dd20.changed) {
            fn_8c0af764(g_8c10dd20.buffer, 16, 16, 0, info.mask);
            if (strcmp(old.mask, info.mask)) {
                changed = 1;
            }
        }
        if (g_8c10ddd0.changed) {
            fn_8c0af764(g_8c10ddd0.buffer, 16, 16, 0, info.gateway);
            if (strcmp(old.gateway, info.gateway)) {
                changed = 1;
            }
        }
        if (g_8c10de80.changed) {
            fn_8c0af764(g_8c10de80.buffer, 16, 16, 0, info.landns1);
            if (strcmp(old.landns1, info.landns1)) {
                changed = 1;
            }
        }
        if (g_8c10df30.changed) {
            fn_8c0af764(g_8c10df30.buffer, 16, 16, 0, info.landns2);
            if (strcmp(old.landns2, info.landns2)) {
                changed = 1;
            }
        }
    }
    if (changed) {
        fn_8c055d78(&g_8c5267cc, &info, sizeof(info));
    } else {
        fn_8c055d78(&g_8c5267cc, &old, sizeof(old));
    }
    return changed;
}

void fn_8c0b1750(int id, int arg)
{
    char *text;

    if (id == 103) {
        return;
    }
    if (arg < 0) {
        if (id == 101) {
            text = "SAVE CHANGES.";
            arg -= 10000;
        } else {
            text = "LOSE CHANGES.";
        }
        fn_8c0b46b4(text, "ARE YOU SURE?", 1, -arg, fn_8c0b1750);
        return;
    }
    if (id == 100) {
        return;
    }
    if (id == 101 && arg > 10000) {
        fn_8c0b120a(g_8c526984);
        arg -= 10000;
    }
    switch (arg) {
    case 102:
        fn_8c053132();
        fn_8c0ae69c(0, -1);
        break;
    case 103:
        fn_8c0985b0();
        break;
    case 104:
        fn_8c053132();
        fn_8c0b2a8a();
        break;
    case 100:
        if (!g_8c526984) {
            g_8c526984 = 1;
        } else if (g_8c526984 == 1) {
            g_8c526984 = 0;
        }
        fn_8c0b1050(g_8c526984);
        fn_8c0ae612(g_8c525c74);
        break;
    }
}

static int fn_8c0b1858(void)
{
    char *title;
    char *text;
    int addr;

    title = NULL;
    if (!g_8c52699c) {
        if (!g_8c5267cc.user[0]) {
            title = "MISSING";
            text = "USER NAME!";
        } else if (!g_8c5267cc.pass[0]) {
            title = "MISSING";
            text = "PASSWORD!";
        } else if (g_8c5267cc.dns1[0] && !fn_8c0520e6(g_8c5267cc.dns1, &addr)) {
            title = "INVALID";
            text = "PRIMARY DNS!";
        } else if (g_8c5267cc.dns2[0] && !fn_8c0520e6(g_8c5267cc.dns2, &addr)) {
            title = "INVALID";
            text = "SECONDARY DNS!";
        } else {
            fn_8c0b0e80();
            if (!g_8c10e360.buffer[0]) {
                title = "NOTHING TO";
                text = "DIAL!";
            }
        }
    } else {
        if (g_8c5267cc.ip[0] && !fn_8c0520e6(g_8c5267cc.ip, &addr)) {
            title = "INVALID";
            text = "IP ADDRESS!";
        } else if (g_8c5267cc.mask[0] && !fn_8c0520e6(g_8c5267cc.mask, &addr)) {
            title = "INVALID";
            text = "SUBNET MASK!";
        } else if (g_8c5267cc.gateway[0] && !fn_8c0520e6(g_8c5267cc.gateway, &addr)) {
            title = "INVALID";
            text = "GATEWAY!";
        } else if (g_8c5267cc.landns1[0] && !fn_8c0520e6(g_8c5267cc.landns1, &addr)) {
            title = "INVALID";
            text = "PRIMARY DNS!";
        } else if (g_8c5267cc.landns2[0] && !fn_8c0520e6(g_8c5267cc.landns2, &addr)) {
            title = "INVALID";
            text = "SECONDARY DNS!";
        }
    }
    if (title) {
        fn_8c0b46b4(title, text, 0, 0, NULL);
        return 0;
    }
    return 1;
}

void fn_8c0b19fc(int id)
{
    int changed;

    changed = fn_8c0b1264();
    if (id == 104 && !fn_8c0b1858()) {
        return;
    }
    if (changed) {
        fn_8c0b46b4("SAVE CHANGES?", NULL, 1, -id, fn_8c0b1750);
    } else {
        fn_8c0b1750(101, id);
    }
}

void fn_8c0b1a44(void)
{
    char *text;

    text = g_8c10dab4[g_8c526998[g_8c52698c].id];
    if (text && g_8c10e5c4.text != text) {
        g_8c10e5c4.text = text;
        fn_8c0ada14(&g_8c10e5c4);
    }
}

int fn_8c0b1aa0(toggle_t *t, int down, int key)
{
    (void)down;
    switch (key) {
    case 202:
    case 203:
    case 205:
    case 210:
    case 211:
    case 185:
    case 133:
    case 168:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
    case 174:
        t->value = !t->value;
        fn_8c0ae612(g_8c525c74);
        return 1;
    }
    return 0;
}

static int fn_8c0b1b3c(void *m, void *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)down;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        fn_8c0b19fc(100);
        ret = 1;
        break;
    }
    return ret;
}

static void fn_8c0b1b8e(item_t *item, int focus)
{
    unsigned int color;
    int style;
    int y;
    char *text;

    y = item->y;
    if (focus) {
        fn_8c0aef24(320, y - 11, &g_8c10d7d0, 0x7080d0ff, 24, "\x02            \x03");
        color = 0x7080d0ff;
        style = 24;
    } else {
        color = 0x7080d0c0;
        style = 8;
    }
    if (!g_8c52699c) {
        text = va("DIAL ACCOUNT %d", g_8c526984 + 1);
    } else {
        text = "LAN ACCOUNT";
    }
    fn_8c0aef24(320, y, &g_8c10d118, color, style, text);
}

static int fn_8c0b1c3c(void *m, void *item, int down, int key)
{
    int ret;
    entry_t *e;
    int top;

    (void)m;
    (void)item;
    ret = 0;
    switch (key) {
    case 208:
    case 183:
    case 200:
    case 131:
    case 166:
    case 212:
        if (!g_8c526990) {
            if (g_8c52698c > 0) {
            } else {
                break;
            }
            g_8c52698c--;
            fn_8c0ae612(g_8c525c74);
            if (g_8c526988 > g_8c52698c) {
                g_8c526988 = g_8c52698c;
                g_8c526990 = -55;
            }
            fn_8c0b1a44();
        }
        ret = 1;
        break;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
    case 13:
    case 174:
        if (!g_8c526990) {
            if (g_8c52698c < g_8c526994 - 1) {
            g_8c52698c++;
            fn_8c0ae612(g_8c525c74);
            top = g_8c52698c - 2;
            if (g_8c526988 < top) {
                g_8c526988 = top;
                g_8c526990 = 55;
            }
            fn_8c0b1a44();
            } else {
                break;
            }
        }
        ret = 1;
        break;
    default:
        e = &g_8c526998[g_8c52698c];
        if (e->type == 103) {
            ret = fn_8c0ab338(e->data, down, key);
        } else if (e->type == 107) {
            ret = fn_8c0b1aa0(e->data, down, key);
        }
        break;
    }
    return ret;
}

static void fn_8c0b1d84(item_t *item, int focus)
{
    unsigned int color;
    int cursor;
    char *label;
    float y;
    int i;
    int n;
    int style;
    entry_t *e;

    if (g_8c526988) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(100, 138, 220, 4, color & 0xffffff00, color, g_8c525aa0);
    fn_8c0af39c(320, 138, 220, 4, color, color & 0xffffff00, g_8c525aa0);
    if (g_8c526988 + 3 < g_8c526994) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    fn_8c0af39c(100, 326, 220, 4, color & 0xffffff00, color, g_8c525aa0);
    fn_8c0af39c(320, 326, 220, 4, color, color & 0xffffff00, g_8c525aa0);
    if (g_8c526990 > 0) {
        g_8c526990 -= g_8c232be0.frametime * 0.001f * 150;
        if (g_8c526990 < 0) {
            g_8c526990 = 0;
        }
    } else if (g_8c526990 < 0) {
        g_8c526990 += g_8c232be0.frametime * 0.001f * 150;
        if (g_8c526990 > 0) {
            g_8c526990 = 0;
        }
    }
    if (g_8c526990) {
        fn_8c0af64c(0, 142, 640, 184);
    }
    y = item->y + g_8c526990 - 55;
    for (i = -1; i < 4; i++, y += 55.0f) {
        if (!g_8c526990 && (i < 0 || i > 2)) {
            continue;
        }
        n = g_8c526988 + i;
        if (n >= g_8c526994) {
            break;
        }
        if (n < 0) {
            continue;
        }
        if (n == g_8c52698c && !g_8c526990 && focus) {
            color = 0xff7700ff;
            style = 16;
            cursor = 1;
            fn_8c0af39c(80, (int)(y + -2.0f), 80, 21, 0xff770000, 0xff770050, g_8c525aa0);
            fn_8c0af39c(160, (int)(y + -2.0f), 250, 21, 0xff770050, 0xff770000, g_8c525aa0);
        } else {
            color = 0x707070ff;
            style = 0;
            cursor = 0;
        }
        e = &g_8c526998[n];
        switch (e->type) {
        case 103:
            label = ((field_t *)e->data)->label;
            break;
        case 107:
            label = ((toggle_t *)e->data)->label;
            break;
        }
        fn_8c0aef24(111, y, &g_8c10d6e0, color, style | 2, label);
        switch (e->type) {
        case 103:
            fn_8c0ae34c(84, (int)(y + 21.0f), 31, 26, 470, 8368);
            fn_8c0ab132(111, (int)(y + 25.0f), e->data, cursor);
            break;
        case 107:
            fn_8c0ae34c(84, (int)(y + 21.0f), 31, 26, 125, 8368);
            if (!((toggle_t *)e->data)->value) {
                fn_8c0aef24(111, (int)(y + 25.0f), &g_8c10d6e0, -1, 2, "\x8d");
                fn_8c0aef24(131, (int)(y + 25.0f), &g_8c10d6e0, color, 2, "OFF");
            } else {
                fn_8c0aef24(111, (int)(y + 25.0f), &g_8c10d6e0, -1, 2, "\x8c");
                fn_8c0aef24(131, (int)(y + 25.0f), &g_8c10d6e0, color, 2, "ON");
            }
            break;
        }
    }
    if (g_8c526990) {
        fn_8c0af64c(0, 0, 0, 0);
    }
}

static void fn_8c0b2118(button_t *b, int focus)
{
    unsigned int glow;
    int style = 0;
    unsigned int color;
    char *text;

    if (b->item.flags & 8) {
        return;
    }
    if (focus) {
        glow = fn_8c0aed34(0x808080ff, -1, sin(g_8c232be0.realtime * 0.013333333f) * 0.5f + 0.5f);
        fn_8c0af296(b->item.x, b->item.y, b->width, b->height, glow, *b->focusShader);
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 0x000000ff;
        style = 8;
    }
    fn_8c0af296(b->item.x, b->item.y, b->width, b->height, -1, *b->shader);
    if (b == &g_8c10e534) {
        fn_8c0aef24(b->item.x + 84, b->item.y + 30, &g_8c10d0a0, color, style, "BACK");
    } else if (b == &g_8c10e594) {
        if (!g_8c52699c) {
            text = "DIAL";
        } else {
            text = "NEXT";
        }
        fn_8c0aef24(b->item.x + 96, b->item.y + 30, &g_8c10d0a0, color, style, text);
    }
}

static int fn_8c0b2230(item_t *item, int key)
{
    char *text;
    int ret;

    ret = -1;
    text = NULL;
    switch (item->id) {
    case 100:
        if (key == 101) {
            text = g_8c10dab4[4];
            ret = 104;
        } else if (key == 102) {
            g_8c52698c = g_8c526988;
            fn_8c0b1a44();
            ret = 101;
        }
        break;
    case 101:
        if (key == 101) {
            if (g_8c10e4f4.flags & 4) {
                text = g_8c10dab4[4];
                ret = 104;
            } else {
                text = g_8c10dab4[8];
                ret = 100;
            }
        } else if (key == 102 || key == 100) {
            text = g_8c10dab4[4];
            ret = 104;
        }
        break;
    case 102:
        if (key == 101) {
            g_8c52698c = g_8c526988 + 2;
            fn_8c0b1a44();
            ret = 101;
        } else if (key == 102) {
            if (g_8c10e4f4.flags & 4) {
                g_8c52698c = g_8c526988;
                fn_8c0b1a44();
                ret = 101;
            } else {
                text = g_8c10dab4[8];
                ret = 100;
            }
        } else if (key == 103) {
            text = g_8c10dab4[4];
            ret = 104;
        } else if (key == 104) {
            if (g_8c10e564.item.flags & 4) {
                text = g_8c10dab4[4];
                ret = 104;
            } else {
                text = g_8c10dab4[7];
                ret = 103;
            }
        } else if (key == 100) {
            fn_8c0b19fc(102);
        }
        break;
    case 103:
        if (key == 101) {
            g_8c52698c = g_8c526988 + 2;
            fn_8c0b1a44();
            ret = 101;
        } else if (key == 102) {
            text = g_8c10dab4[8];
            ret = 100;
        } else if (key == 103) {
            text = g_8c10dab4[3];
            ret = 102;
        } else if (key == 104) {
            text = g_8c10dab4[4];
            ret = 104;
        } else if (key == 100) {
            fn_8c0b19fc(103);
        }
        break;
    case 104:
        if (key == 101) {
            g_8c52698c = g_8c526988 + 2;
            fn_8c0b1a44();
            ret = 101;
        } else if (key == 102) {
            if (g_8c10e4f4.flags & 4) {
                g_8c52698c = g_8c526988;
                fn_8c0b1a44();
                ret = 101;
            } else {
                text = g_8c10dab4[8];
                ret = 100;
            }
        } else if (key == 103) {
            if (g_8c10e564.item.flags & 4) {
                text = g_8c10dab4[3];
                ret = 102;
            } else {
                text = g_8c10dab4[7];
                ret = 103;
            }
        } else if (key == 104) {
            text = g_8c10dab4[3];
            ret = 102;
        } else if (key == 100) {
            fn_8c0b19fc(104);
        }
        break;
    }
    if (text) {
        g_8c10e5c4.text = text;
        fn_8c0ada14(&g_8c10e5c4);
    }
    return ret;
}

static void fn_8c0b23d4(void)
{
    fn_8c0b637c();
    fn_8c0ae408(15, 90, 89, 360, 610, 0xaf38, NULL);
    fn_8c0adee0("INTERNET");
    fn_8c0adf18(&g_8c10e618);
}

static int fn_8c0b2404(void *item, int key)
{
    int ret;

    switch (key) {
    case 207:
    case 192:
    case 27:
        fn_8c0b19fc(102);
        return 0;
    }
    ret = fn_8c0ae092(&g_8c10e618, item, key);
    if (key && !g_8c52699c && g_8c526998[g_8c52698c].data != &g_8c10e360) {
        fn_8c0b0e80();
    }
    return ret;
}

static void fn_8c0b2474(void)
{
    g_8c52698c = 0;
    g_8c526988 = 0;
    g_8c526990 = 0;
    fn_8c0530e4();
    fn_8c0b1050(g_8c526984);
    if (g_8c52699c == 1) {
        fn_8c0ae066(&g_8c10e618, 104);
        g_8c10e5c4.text = g_8c10dab4[4];
        fn_8c0ada14(&g_8c10e5c4);
    } else {
        fn_8c0ae066(&g_8c10e618, 101);
        fn_8c0b1a44();
    }
}

void fn_8c0b2520(void)
{
    int first;
    int second;
    int account;

    fn_8c0ae940(g_8c10da3c);
    fn_8c0530e4();
    g_8c52699c = fn_8c05276c();
    if (g_8c52699c == 1) {
        g_8c10e564.item.flags |= 12;
        g_8c10e4f4.flags |= 4;
        g_8c526994 = 7;
        g_8c526998 = g_8c10e4a0;
        account = 100;
    } else {
        g_8c10e564.item.flags &= ~12;
        g_8c10e4f4.flags &= ~4;
        g_8c526994 = 12;
        g_8c526998 = g_8c10e410;
        first = fn_8c052ef8(0);
        second = fn_8c052ef8(1);
        account = 0;
        if (first == 1) {
            account = 1;
        } else if (second == 1) {
            account = 2;
        } else if (first) {
            account = 1;
        } else if (second) {
            account = 2;
        }
    }
    if (account) {
        g_8c526984 = account - 1;
        fn_8c0ae7a0(&g_8c10e618, 0);
    } else {
        fn_8c0ae7a0(&g_8c10e618, 5);
        fn_8c0985b0();
    }
}
