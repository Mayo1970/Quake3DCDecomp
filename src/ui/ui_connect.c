/* ui_connect.c; the DC modem/LAN connect screen: dial progress icons, status text, error help, timer. */
#ifdef __GNUC__
/* Host build only: the zeros are implicit. */
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
#define NULL ((void *)0)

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
    item_t generic;
    char *text;
    int style;
    void *font;
    unsigned int color;
    unsigned int focuscolor;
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
    int unknown32[2];
    int depth;
} menu_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int x;
    int y;
    int w;
    int h;
    unsigned int color;
    int *shader;
} rect_t;

typedef struct {
    int unknown0;
} font_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    int unknown0;
    char *text;
} netstatus_t;

extern clientStatic_t g_8c232be0;
extern int g_8c2e130c;
extern int g_8c2e1310;
extern netstatus_t *g_8c2e1314;
extern int g_8c525ac4;
extern int g_8c525ac8;
extern int g_8c525acc;
extern int g_8c525ad0;
extern int g_8c525ad4;
extern int g_8c525b04;
extern int g_8c525b08;
extern int g_8c525b24;
extern int g_8c525b28;
extern int g_8c525c74;
extern int g_8c525c7c;
extern char g_8c5267cc[];
extern font_t g_8c10d0a0;
extern font_t g_8c10d0f0;
extern font_t g_8c10d708;

char *va(char *format, ...);
void fn_8c0522f2(void);
int fn_8c0521e8(void);
void fn_8c052638(void);
void fn_8c0526a0(char *account);
void fn_8c0ada14(helpbox_t *box);
void fn_8c0adee0(char *title);
void fn_8c0adf18(menu_t *m);
void fn_8c0ae31a(rect_t *rects);
void fn_8c0ae408(int a, int b, int c, int d, int e, int f, char *text);
void fn_8c0ae612(int sound);
void fn_8c0ae69c(int a, int b);
void fn_8c0ae7a0(menu_t *m, int a);
void fn_8c0ae940(shaderinfo_t *shaders);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
void fn_8c0af296(int x, int y, int w, int h, unsigned int color, int shader);
void fn_8c0b4384(void);
void fn_8c0b637c(void);

static int g_8c5269a0;
static unsigned int g_8c5269a4;
static int g_8c5269a8;
static int g_8c5269ac;
static int g_8c5269b0;

static int fn_8c0b2a32(void *m, void *item, int down, int key);
static void fn_8c0b2a68(void);
static void fn_8c0b29f4(void);

static shaderinfo_t g_8c10e644[] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525ac4, "ui/connecticon_1" },
    { &g_8c525ac8, "ui/connecticon_2" },
    { &g_8c525acc, "ui/connecticon_3" },
    { &g_8c525ad0, "ui/connecticon_4" },
    { &g_8c525ad4, "ui/connecticonerror" },
    { NULL, NULL }
};
static rect_t g_8c10e694[] = {
    { 135, 210, 88, 59, 0xffffffff, &g_8c525ac4 },
    { 229, 210, 88, 59, 0xffffffff, &g_8c525ac8 },
    { 323, 210, 88, 59, 0xffffffff, &g_8c525acc },
    { 417, 210, 88, 59, 0xffffffff, &g_8c525ad0 },
    { 0, 0, 0, 0, 0, NULL }
};
static button_t g_8c10e70c = { { 100, 100, 320, 288, 0, NULL, fn_8c0b2a32, NULL }, "^/PRESS ^3\x12^/ TO CANCEL", 0x208, &g_8c10d708, 0xa0a0a0ff, 0xa0a0a0ff };
static helpbox_t g_8c10e740 = { 102, 101, 0, 403, 16, { 0, 0, 0 }, NULL, 0, 26 };
static void *g_8c10e77c[] = { &g_8c10e70c, &g_8c10e740 };
static menu_t g_8c10e784 = { 0, 2, g_8c10e77c, fn_8c0b2a68, fn_8c0b29f4 };
static char *g_8c10e7b0[] = {
    "^/CONNECTING TO THE INTERNET. THIS MAY TAKE A FEW MINUTES. PLEASE WAIT. ",
    "^1THE CONNECTION HAS FAILED. PLEASE CHECK YOUR ACCOUNT INFORMATION.  YOUR USER NAME OR PASSWORD MAY REQUIRE THE CORRECT UPPER OR LOWER CASE LETTERS. YOU MAY NEED TO TURN OFF YOUR DREAMCAST, TURN IT BACK ON, AND TRY AGAIN. ",
    "^1YOUR INTERNET PROVIDER IS NOT RESPONDING.  PLEASE CHECK YOUR ACCOUNT INFORMATION AND TRY AGAIN. ",
    "^1THE PHONE NUMBER DIALED HAS A BUSY SIGNAL.  TRY AN ALTERNATE ACCESS NUMBER IF YOU HAVE ONE OR TRY AGAIN LATER. ",
    "^1THE PHONE NUMBER DIALED HAS NO DIAL TONE.  PLEASE CHECK THAT YOUR MODEM CABLE IS PLUGGED INTO A WORKING PHONE JACK AND THE DREAMCAST MODEM. TRY AGAIN. ",
    "^1THE PHONE NUMBER DIALED IS NOT PROVIDING PROPER DATA SIGNALS. PLEASE CHECK THE PHONE NUMBER OF YOUR ACCOUNT INFORMATION AND TRY AGAIN. IF YOU DIAL THIS NUMBER FROM A PHONE, YOU SHOULD HEAR HIGH PITCHED TONES. ",
    "^1YOUR INTERNET PROVIDER DOES NOT RECOGNIZE YOUR USER NAME AND PASSWORD. PLEASE CHECK YOUR ACCOUNT INFORMATION. YOUR USER NAME OR PASSWORD MAY REQUIRE THE CORRECT UPPER OR LOWER CASE LETTERS. ",
    "^1DHCP AND PPP OVER ETHERNET TESTS HAVE FAILED. IF YOU HAVE A STATIC ADDRESS PLEASE VERIFY THE LAN ACCOUNT FIELDS. CHECK THAT THE BROADBAND CABLE IS PLUGGED IN SECURELY. "
};

static void fn_8c0b2614(void)
{
    char *text;
    int msg;
    int i;
    rect_t *r;
    int t;

    fn_8c0522f2();
    switch (g_8c2e1310) {
    case 1:
    case 2:
    case 3:
    case 4:
    case 5:
    case 6:
    case 7:
        text = "Connecting...";
        break;
    case 8:
        text = "Connected!";
        if (!g_8c5269a4) {
            g_8c5269a4 = g_8c232be0.realtime + 3000;
        }
        break;
    case 0:
        text = "Closed.";
        break;
    default:
        text = "";
    }
    fn_8c0aef24(320, 156, &g_8c10d0f0, 0xff7700ff, 8, text);
    if (g_8c2e130c) {
        switch (g_8c2e130c) {
        case 1:
            text = "Timeout.";
            msg = 2;
            break;
        case 2:
            text = "Protocol Failure.";
            msg = 1;
            break;
        case 3:
            text = "Line Busy.";
            msg = 3;
            break;
        case 4:
            text = "No Dial Tone.";
            msg = 4;
            break;
        case 5:
            text = "No Carrier.";
            msg = 5;
            break;
        case 6:
            text = "Bad Password.";
            msg = 6;
            break;
        case 7:
            text = "No Answer.";
            msg = 1;
            break;
        case 9:
            text = "No Protocols.";
            msg = 7;
            break;
        default:
            text = "General Failure.";
            msg = 1;
            break;
        }
        if (!g_8c5269b0) {
            g_8c5269b0 = 1;
            g_8c10e740.text = g_8c10e7b0[msg];
            fn_8c0ada14(&g_8c10e740);
            fn_8c0ae612(g_8c525c7c);
        }
        fn_8c0aef24(320, 176, &g_8c10d0a0, 0xff7700ff, 136, text);
    } else if (g_8c2e1310) {
        switch (g_8c2e1310) {
        case 1:
            g_8c5269a8 = 0;
            text = "Starting...";
            break;
        case 2:
            g_8c5269a8 = 1;
            text = "Opening...";
            break;
        case 3:
            g_8c5269a8 = 2;
            text = "Dialing...";
            break;
        case 4:
            g_8c5269a8 = 2;
            text = "Logging In...";
            break;
        case 5:
        case 6:
        case 7:
            g_8c5269a8 = 3;
            text = "Configuring...";
            break;
        case 8:
            g_8c5269a8 = 4;
            text = g_8c2e1314->text;
            break;
        case 0:
            g_8c5269a8 = 0;
            text = "Disconnected!";
            break;
        default:
            text = "";
            break;
        }
        if (g_8c5269a8 != g_8c5269ac && g_8c2e1310 >= 2) {
            g_8c5269ac = g_8c5269a8;
            fn_8c0ae612(g_8c525c74);
        }
        fn_8c0aef24(320, 176, &g_8c10d0a0, 0x707070ff, 8, text);
    }
    for (i = 0; i < 4; i++) {
        g_8c10e694[i].color = i < g_8c5269a8 ? 0xffffffff : 0xaaaaaa80;
    }
    if (g_8c2e130c && g_8c5269a8) {
        r = &g_8c10e694[g_8c5269a8 - 1];
        fn_8c0af296(r->x, r->y, r->w, r->h, 0xffffff80, g_8c525ad4);
    }
    t = fn_8c0521e8();
    fn_8c0aef24(320, 311, &g_8c10d708, 0x8888ffff, 8, va("%2.2d:%2.2d", t / 60, t % 60));
    if (!g_8c2e1310 && g_8c5269a0) {
        fn_8c0ae69c(0, -1);
    } else if (g_8c2e1310 == 8 && g_8c5269a4 && g_8c5269a4 < (unsigned int)g_8c232be0.realtime) {
        fn_8c0b4384();
    }
}

static void fn_8c0b29f4(void)
{
    fn_8c0b637c();
    fn_8c0ae408(70, 130, 160, 220, 500, 0xaf38, NULL);
    fn_8c0ae31a(g_8c10e694);
    fn_8c0b2614();
    fn_8c0adee0("CONNECT");
    fn_8c0adf18(&g_8c10e784);
}

static int fn_8c0b2a32(void *m, void *item, int down, int key)
{
    (void)down;
    (void)item;
    (void)m;
    switch (key) {
    case 195:
    case 192:
    case 207:
    case 27:
    case 'x':
    case 'X':
        g_8c5269a0 = 1;
        fn_8c052638();
        break;
    }
    return 1;
}

static void fn_8c0b2a68(void)
{
    fn_8c0ada14(&g_8c10e740);
    if (!g_8c2e1310) {
        fn_8c0ae69c(1, -1);
    }
}

void fn_8c0b2a8a(void)
{
    fn_8c0ae940(g_8c10e644);
    g_8c10e740.text = g_8c10e7b0[0];
    g_8c5269a0 = 0;
    g_8c5269a4 = 0;
    g_8c5269ac = g_8c5269a8 = 0;
    g_8c5269b0 = 0;
    g_8c10e694[0].color = 0xaaaaaa80;
    g_8c10e694[1].color = 0xaaaaaa80;
    g_8c10e694[2].color = 0xaaaaaa80;
    g_8c10e694[3].color = 0xaaaaaa80;
    fn_8c0526a0(g_8c5267cc);
    fn_8c0ae7a0(&g_8c10e784, 0);
}
