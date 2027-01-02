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

extern clientStatic_t cls;
extern int netError;
extern int netState;
extern netstatus_t *net_whoami;
extern int uiShader_connecticon_1;
extern int uiShader_connecticon_2;
extern int uiShader_connecticon_3;
extern int uiShader_connecticon_4;
extern int uiShader_connecticonerror;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_back_layer02;
extern int uiShader_back_layer03;
extern int uiSound_move;
extern int uiSound_buzz;
extern char internetDialInfo[];
extern font_t fontProp_59x44;
extern font_t fontProp_67x50;
extern font_t fontFixed_120x120;

char *va(char *format, ...);
void NET_RunConnection(void);
int NET_ConnectedSeconds(void);
void NET_Disconnect(void);
void NET_Connect(char *account);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_DrawTitle(char *title);
void UI2_DrawMenu(menu_t *m);
void UI2_DrawRects(rect_t *rects);
void UI2_DrawBracketFrame(int a, int b, int c, int d, int e, int f, char *text);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
void Lobby_Open(void);
void UI2_DrawCharacterBackdrop(void);

static int connectCancelled;
static unsigned int connectDoneTime;
static int connectStage;
static int connectLastStage;
static int connectErrorShown;

static int Connect_CancelKey(void *m, void *item, int down, int key);
static void Connect_Frame(void);
static void Connect_Draw(void);

static shaderinfo_t connectShaders[] = {
    { &uiShader_back_layer02, "ui/back_layer02" },
    { &uiShader_back_layer03, "ui/back_layer03" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_connecticon_1, "ui/connecticon_1" },
    { &uiShader_connecticon_2, "ui/connecticon_2" },
    { &uiShader_connecticon_3, "ui/connecticon_3" },
    { &uiShader_connecticon_4, "ui/connecticon_4" },
    { &uiShader_connecticonerror, "ui/connecticonerror" },
    { NULL, NULL }
};
static rect_t connectIcons[] = {
    { 135, 210, 88, 59, 0xffffffff, &uiShader_connecticon_1 },
    { 229, 210, 88, 59, 0xffffffff, &uiShader_connecticon_2 },
    { 323, 210, 88, 59, 0xffffffff, &uiShader_connecticon_3 },
    { 417, 210, 88, 59, 0xffffffff, &uiShader_connecticon_4 },
    { 0, 0, 0, 0, 0, NULL }
};
static button_t connectCancelButton = { { 100, 100, 320, 288, 0, NULL, Connect_CancelKey, NULL },
    "^/PRESS ^3\x12^/ TO CANCEL", 0x208, &fontFixed_120x120, 0xa0a0a0ff, 0xa0a0a0ff };
static helpbox_t connectHelpBox = { 102, 101, 0, 403, 16, { 0, 0, 0 }, NULL, 0, 26 };
static void *connectItems[] = { &connectCancelButton, &connectHelpBox };
static menu_t connectMenu = { 0, 2, connectItems, Connect_Frame, Connect_Draw };
static char *connectHelpText[] = {
    "^/CONNECTING TO THE INTERNET. THIS MAY TAKE A FEW MINUTES. PLEASE WAIT. ",
    "^1THE CONNECTION HAS FAILED. PLEASE CHECK YOUR ACCOUNT INFORMATION.  YOUR USER NAME OR PASSWORD MAY REQUIRE THE CORRECT UPPER OR LOWER CASE LETTERS. YOU MAY NEED TO TURN OFF YOUR DREAMCAST, TURN IT BACK ON, AND TRY AGAIN. ",
    "^1YOUR INTERNET PROVIDER IS NOT RESPONDING.  PLEASE CHECK YOUR ACCOUNT INFORMATION AND TRY AGAIN. ",
    "^1THE PHONE NUMBER DIALED HAS A BUSY SIGNAL.  TRY AN ALTERNATE ACCESS NUMBER IF YOU HAVE ONE OR TRY AGAIN LATER. ",
    "^1THE PHONE NUMBER DIALED HAS NO DIAL TONE.  PLEASE CHECK THAT YOUR MODEM CABLE IS PLUGGED INTO A WORKING PHONE JACK AND THE DREAMCAST MODEM. TRY AGAIN. ",
    "^1THE PHONE NUMBER DIALED IS NOT PROVIDING PROPER DATA SIGNALS. PLEASE CHECK THE PHONE NUMBER OF YOUR ACCOUNT INFORMATION AND TRY AGAIN. IF YOU DIAL THIS NUMBER FROM A PHONE, YOU SHOULD HEAR HIGH PITCHED TONES. ",
    "^1YOUR INTERNET PROVIDER DOES NOT RECOGNIZE YOUR USER NAME AND PASSWORD. PLEASE CHECK YOUR ACCOUNT INFORMATION. YOUR USER NAME OR PASSWORD MAY REQUIRE THE CORRECT UPPER OR LOWER CASE LETTERS. ",
    "^1DHCP AND PPP OVER ETHERNET TESTS HAVE FAILED. IF YOU HAVE A STATIC ADDRESS PLEASE VERIFY THE LAN ACCOUNT FIELDS. CHECK THAT THE BROADBAND CABLE IS PLUGGED IN SECURELY. "
};

static void Connect_DrawStatus(void)
{
    char *text;
    int msg;
    int i;
    rect_t *r;
    int t;

    NET_RunConnection();
    switch (netState) {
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
        if (!connectDoneTime) {
            connectDoneTime = cls.realtime + 3000;
        }
        break;
    case 0:
        text = "Closed.";
        break;
    default:
        text = "";
    }
    UI2_DrawString(320, 156, &fontProp_67x50, 0xff7700ff, 8, text);
    if (netError) {
        switch (netError) {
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
        if (!connectErrorShown) {
            connectErrorShown = 1;
            connectHelpBox.text = connectHelpText[msg];
            UI2_InitHelpBox(&connectHelpBox);
            UI2_PlaySound(uiSound_buzz);
        }
        UI2_DrawString(320, 176, &fontProp_59x44, 0xff7700ff, 136, text);
    } else if (netState) {
        switch (netState) {
        case 1:
            connectStage = 0;
            text = "Starting...";
            break;
        case 2:
            connectStage = 1;
            text = "Opening...";
            break;
        case 3:
            connectStage = 2;
            text = "Dialing...";
            break;
        case 4:
            connectStage = 2;
            text = "Logging In...";
            break;
        case 5:
        case 6:
        case 7:
            connectStage = 3;
            text = "Configuring...";
            break;
        case 8:
            connectStage = 4;
            text = net_whoami->text;
            break;
        case 0:
            connectStage = 0;
            text = "Disconnected!";
            break;
        default:
            text = "";
            break;
        }
        if (connectStage != connectLastStage && netState >= 2) {
            connectLastStage = connectStage;
            UI2_PlaySound(uiSound_move);
        }
        UI2_DrawString(320, 176, &fontProp_59x44, 0x707070ff, 8, text);
    }
    for (i = 0; i < 4; i++) {
        connectIcons[i].color = i < connectStage ? 0xffffffff : 0xaaaaaa80;
    }
    if (netError && connectStage) {
        r = &connectIcons[connectStage - 1];
        UI2_DrawPic(r->x, r->y, r->w, r->h, 0xffffff80, uiShader_connecticonerror);
    }
    t = NET_ConnectedSeconds();
    UI2_DrawString(320, 311, &fontFixed_120x120, 0x8888ffff, 8, va("%2.2d:%2.2d", t / 60, t % 60));
    if (!netState && connectCancelled) {
        UI2_PopMenu(0, -1);
    } else if (netState == 8 && connectDoneTime && connectDoneTime < (unsigned int)cls.realtime) {
        Lobby_Open();
    }
}

static void Connect_Draw(void)
{
    UI2_DrawCharacterBackdrop();
    UI2_DrawBracketFrame(70, 130, 160, 220, 500, 0xaf38, NULL);
    UI2_DrawRects(connectIcons);
    Connect_DrawStatus();
    UI2_DrawTitle("CONNECT");
    UI2_DrawMenu(&connectMenu);
}

static int Connect_CancelKey(void *m, void *item, int down, int key)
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
        connectCancelled = 1;
        NET_Disconnect();
        break;
    }
    return 1;
}

static void Connect_Frame(void)
{
    UI2_InitHelpBox(&connectHelpBox);
    if (!netState) {
        UI2_PopMenu(1, -1);
    }
}

void Connect_Open(void)
{
    UI2_RegisterShaders(connectShaders);
    connectHelpBox.text = connectHelpText[0];
    connectCancelled = 0;
    connectDoneTime = 0;
    connectLastStage = connectStage = 0;
    connectErrorShown = 0;
    connectIcons[0].color = 0xaaaaaa80;
    connectIcons[1].color = 0xaaaaaa80;
    connectIcons[2].color = 0xaaaaaa80;
    connectIcons[3].color = 0xaaaaaa80;
    NET_Connect(internetDialInfo);
    UI2_PushMenu(&connectMenu, 0);
}
