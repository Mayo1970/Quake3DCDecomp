/* ui_servers.c; the DC internet server menu: INFO shows the status of the server at the typed address, FIGHT
   connects to it. */
#ifdef __GNUC__
/* Host build only: the DC library's sin takes and returns float, and initializers here omit trailing zero fields. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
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
    int w;
    int h;
    int *shader;
    int *focusshader;
} button_t;

typedef struct {
    int pad[10];
} font_t;

typedef struct {
    item_t generic;
    char *text;
    char *unknown36;
    int unknown40;
    font_t *font;
    unsigned int color;
    unsigned int focuscolor;
    int maxchars;
    int width;
    int unknown64[4];
    short buffer[64];
} field_t;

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
    int (*key)(void *m, int key);
    void (*keyhook)(void *m, int key);
    int cursor;
    int unknown32[2];
    int depth;
} menu_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    int type;
    unsigned char ip[4];
    unsigned short port;
} netadr_t;

typedef struct {
    int score;
    int ping;
    char name[32];
} serverplayer_t;

typedef struct {
    int time;
    int ping;
    int numplayers;
    int maxclients;
    char address[32];
    char mapname[9];
    char hostname[19];
    int gametype;
    int shader;
    serverplayer_t players[4];
} serverinfo_t;

extern clientStatic_t cls;
extern char *gameTypeNames[];
extern int uiShader_white;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_button3_left0;
extern int uiShader_button3_left1;
extern int uiShader_button3_center0;
extern int uiShader_button3_center1;
extern int uiShader_button3_right0;
extern int uiShader_button3_right1;
extern int uiShader_back_layer02a;
extern int uiShader_back_layer03a;
extern int uiShader_dc_nomap;
extern int uiShader_bracket1_layer;
extern int uiShader_bracket2_layer;
extern int uiSound_in;
extern int uiSound_move;
extern int uiShader_bracket1;
extern int uiShader_bracket2;
extern font_t fontProp_59x44;
extern font_t fontProp_67x50;
extern font_t fontProp_81x50;
extern font_t fontFixed_100x100;

void *memset(void *s, int c, unsigned long n);
char *strstr(const char *s, const char *find);
int atoi(const char *s);
float sin(float x);
char *va(char *format, ...);
void Cbuf_AddText(const char *text);
char *COM_Parse(char **data_p);
char *Info_ValueForKey(const char *s, const char *key);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Q_stricmp(const char *s1, const char *s2);
int Q_stricmpn(const char *s1, const char *s2, int n);
char *NET_AdrToString(netadr_t *a);
int NET_StringToAdr(const char *s, netadr_t *a);
void CL_GetPing(int n, char *buf, int buflen, int *pingtime);
void CL_GetPingInfo(int n, char *buf, int buflen);
void CL_ClearPing(int n);
void CL_ServerStatus(char *server);
int NET_LinkStatus(void);
float Com_Clamp(float min, float max, float value);
char *Q_CleanStrCopy(const char *in, int size, char *out);
char *Q_strupr(char *s);
int RE_RegisterShaderNoMip(char *name);
void Fade_Start(int mode, void (*func)(void), int arg);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_DrawFieldItem(field_t *f, int focus);
void UI2_SetFieldItemText(field_t *f, int arg);
void UI2_DrawTitle(char *title);
void UI2_DrawMenu(menu_t *m);
void UI2_DrawBracketBox(int x, int y, int w, int h, int a, int b);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
unsigned int UI2_LerpColor(unsigned int from, unsigned int to, float frac);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
void UI2_DrawPicGradientH(int x, int y, int w, int h, unsigned int color1, unsigned int color2, int shader);
void UI2_ColorCharsToText(short *field, int a, int b, int c, char *out);
void UI2_CopyVisibleChars(const char *src, int size, int maxChars, char *dest);
void Confirm_Open(char *text1, char *text2, int mode, int arg, void (*action)(int id, int arg));
void UI2_DrawCharacterBackdrop(void);

static int Servers_ItemKey(item_t *item, int key);
static void Servers_DrawButton(void *item, int focus);
static void Servers_DrawInfo(void *item, int focus);
static void Servers_DrawAddress(void *item, int focus);
static void Servers_Draw(void);
static void Servers_Activate(void);
static void Servers_KeyHook(void *m, int key);

static serverinfo_t serversQuery;
static int serversOnlineCheckTime;

static shaderinfo_t serversShaders[] = {
    { &uiShader_back_layer02a, "ui/back_layer02a" },
    { &uiShader_back_layer03a, "ui/back_layer03a" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_bracket1, "bracket1" },
    { &uiShader_bracket2, "bracket2" },
    { &uiShader_bracket1_layer, "ui/bracket1_layer" },
    { &uiShader_bracket2_layer, "ui/bracket2_layer" },
    { &uiShader_button3_left0, "button3_left0" },
    { &uiShader_button3_left1, "button3_left1" },
    { &uiShader_button3_right0, "button3_right0" },
    { &uiShader_button3_right1, "button3_right1" },
    { &uiShader_button3_center0, "button3_center0" },
    { &uiShader_button3_center1, "button3_center1" },
    { &uiShader_dc_nomap, "ui/mappix/dc_nomap" },
    { NULL, NULL }
};
static char *serversHelpText[] = {
    "^/ENTER THE SERVER'S DOMAIN NAME OR INTERNET ADDRESS. EXAMPLE: WWW.Q3SERVER.COM OR 192.246.40.125 ",
    "^/RETURN TO THE PREVIOUS MENU. ",
    "^/GET CURRENT SERVER INFORMATION. ",
    "^/ENTER SELECTED ARENA. "
};
static field_t serversAddressField = { { 103, 100, 210, 130, 1, (int (*)(void *, int))Servers_ItemKey, NULL,
    Servers_DrawAddress }, "ADDRESS:", "", 2, &fontFixed_100x100, 0x707070ff, 0xa5c1ffff, 64, 20 };
static item_t serversInfoItem = { 105, 101, 292, 160, 0, NULL, NULL, Servers_DrawInfo };
static button_t serversBackButton = { { 104, 102, 90, 400, 1, (int (*)(void *, int))Servers_ItemKey, NULL,
    Servers_DrawButton }, 171, 72, &uiShader_button3_left0, &uiShader_button3_left1 };
static button_t serversFightButton = { { 104, 103, 246, 395, 1, (int (*)(void *, int))Servers_ItemKey, NULL,
    Servers_DrawButton }, 147, 78, &uiShader_button3_center0, &uiShader_button3_center1 };
static button_t serversInfoButton = { { 104, 104, 379, 400, 1, (int (*)(void *, int))Servers_ItemKey, NULL,
    Servers_DrawButton }, 171, 72, &uiShader_button3_right0, &uiShader_button3_right1 };
static helpbox_t serversHelpBox = { 102, 105, 0, 370, 16, { 0, 0, 0 }, NULL, 0, 26 };
static void *serversItems[] = { &serversAddressField, &serversInfoItem, &serversBackButton, &serversFightButton,
    &serversInfoButton, &serversHelpBox };
static menu_t serversMenu = { 1, 6, serversItems, Servers_Activate, Servers_Draw, NULL, Servers_KeyHook };

static int Servers_CanConnect(void)
{
    if (!serversQuery.ping) {
        return 0;
    }
    if (serversQuery.numplayers >= serversQuery.maxclients) {
        return 0;
    }
    if (!serversQuery.shader || serversQuery.shader == uiShader_dc_nomap) {
        return 0;
    }
    return 1;
}

static void Servers_Connect(void)
{
    Cbuf_AddText(va("connect %s\n", serversQuery.address));
}

static void Servers_StartQuery(void)
{
    netadr_t adr;
    char buf[64];
    int i;

    memset(&serversQuery, 0, sizeof(serversQuery));
    serversQuery.time = cls.realtime;
    for (i = 0; i < 10; i++) {
        CL_ClearPing(i);
    }
    UI2_ColorCharsToText(serversAddressField.buffer, 64, 64, 0, buf);
    NET_StringToAdr(buf, &adr);
    if (adr.type == 3) {
        Q_strncpyz(serversQuery.address, NET_AdrToString(&adr), 32);
        CL_ServerStatus(serversQuery.address);
    }
}

static void Servers_StopQuery(void)
{
    int i;

    serversQuery.time = 0;
    for (i = 0; i < 10; i++) {
        CL_ClearPing(i);
    }
}

static void Servers_CheckQuery(void)
{
    char addr[32];
    char info[1024];
    int ping;
    char *s;
    int i;
    char *tok;
    serverplayer_t *p;

    ping = cls.realtime - serversQuery.time;
    if (ping > 800) {
        serversQuery.time = 0;
        return;
    }
    for (i = 0; i < 10; i++) {
        CL_GetPing(i, addr, 32, &ping);
        if (!addr[0]) {
            continue;
        }
        if (Q_stricmp(addr, serversQuery.address)) {
            continue;
        }
        if (!ping) {
            break;
        }
        CL_GetPingInfo(i, info, 1024);
        if (info[0]) {
            serversQuery.ping = ping;
            Q_CleanStrCopy(Info_ValueForKey(info, "sv_hostname"), 19, serversQuery.hostname);
            Q_CleanStrCopy(Info_ValueForKey(info, "mapname"), 9, serversQuery.mapname);
            Q_strupr(serversQuery.mapname);
            i = atoi(Info_ValueForKey(info, "g_gametype"));
            if (i < 0 || i > 5) {
                i = 5;
            }
            serversQuery.gametype = i;
            serversQuery.maxclients = atoi(Info_ValueForKey(info, "sv_maxclients"));
            if (!Q_stricmpn("dc_ss", serversQuery.mapname, 5)) {
                serversQuery.shader = 0;
            } else if (!Q_stricmpn("dc_", serversQuery.mapname, 3)) {
                serversQuery.shader = RE_RegisterShaderNoMip(va("ui/mappix/%s", serversQuery.mapname));
            }
            if (!serversQuery.shader) {
                serversQuery.shader = uiShader_dc_nomap;
            }
            serversQuery.numplayers = 0;
            p = serversQuery.players;
            s = strstr(info, "\n");
            while (1) {
                tok = COM_Parse(&s);
                if (!*tok) {
                    break;
                }
                p->score = Com_Clamp(0, 999, atoi(tok));
                tok = COM_Parse(&s);
                if (!*tok) {
                    break;
                }
                p->ping = Com_Clamp(0, 999, atoi(tok));
                tok = COM_Parse(&s);
                if (!*tok) {
                    break;
                }
                UI2_CopyVisibleChars(tok, 32, 11, p->name);
                serversQuery.numplayers++;
                if (serversQuery.numplayers >= 4) {
                    break;
                }
                p++;
            }
        }
        CL_ClearPing(i);
        serversQuery.time = 0;
        break;
    }
}

static void Servers_DrawButton(void *self, int focus)
{
    button_t *b;
    int style;
    unsigned int color;

    b = self;
    if (focus) {
        color = UI2_LerpColor(0x808080ff, -1, sin(cls.realtime * 0.013333333f) * 0.5f + 0.5f);
        UI2_DrawPic(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
    }
    if (b == &serversFightButton && !Servers_CanConnect()) {
        color = 0xb04040ff;
    } else if (b == &serversInfoButton && !serversAddressField.buffer[0]) {
        color = 0xb04040ff;
    } else {
        color = -1;
    }
    UI2_DrawPic(b->generic.x, b->generic.y, b->w, b->h, color, *b->shader);
    if (focus) {
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 255;
        style = 8;
    }
    if (b == &serversBackButton) {
        UI2_DrawString(b->generic.x + 84, b->generic.y + 30, &fontProp_59x44, color, style, "BACK");
    } else if (b == &serversInfoButton) {
        UI2_DrawString(b->generic.x + 96, b->generic.y + 30, &fontProp_59x44, color, style, "INFO");
    } else {
        UI2_DrawString(b->generic.x + 76, b->generic.y + 30, &fontProp_59x44, color, style, "FIGHT");
    }
}

static void Servers_DrawInfo(void *self, int focus)
{
    int x;
    int y;
    long i;
    serverplayer_t *p;
    int shader;
    char *s;

    (void)focus;
    x = ((item_t *)self)->x;
    y = ((item_t *)self)->y;
    if (serversQuery.time) {
        UI2_DrawString(320, y + 35, &fontProp_67x50, 0xff7700ff, 8, "SCANNING INTERNET...");
    } else {
        if (serversQuery.ping) {
            shader = serversQuery.shader;
        } else {
            shader = uiShader_dc_nomap;
        }
        UI2_DrawPic(x - 225, y - 2, 96, 80, -1, shader);
        UI2_DrawString(x, y, &fontFixed_100x100, 0x8888ffff, 4, "MAP:");
        UI2_DrawString(x, y + 20, &fontFixed_100x100, 0x8888ffff, 4, "GAME:");
        UI2_DrawString(x, y + 40, &fontFixed_100x100, 0x8888ffff, 4, "SPEED:");
        UI2_DrawString(x, y + 60, &fontFixed_100x100, 0x8888ffff, 4, "SERVER:");
        if (serversQuery.ping) {
            UI2_DrawString(x, y, &fontFixed_100x100, 0x707070ff, 2, serversQuery.mapname);
            UI2_DrawString(x, y + 20, &fontFixed_100x100, 0x707070ff, 2, gameTypeNames[serversQuery.gametype]);
            UI2_DrawString(x, y + 40, &fontFixed_100x100, 0x707070ff, 2, va("%d ms", serversQuery.ping));
            UI2_DrawString(x, y + 60, &fontFixed_100x100, 0x707070ff, 2, serversQuery.hostname);
        } else {
            UI2_DrawString(x, y, &fontFixed_100x100, 0x707070ff, 2, "???");
            UI2_DrawString(x, y + 20, &fontFixed_100x100, 0x707070ff, 2, "???");
            UI2_DrawString(x, y + 40, &fontFixed_100x100, 0x707070ff, 2, "???");
            UI2_DrawString(x, y + 60, &fontFixed_100x100, 0x707070ff, 2, "???");
        }
    }
    UI2_DrawString(118, y + 85, &fontFixed_100x100, 0x8888ffff, 8, "SCORE");
    UI2_DrawString(215, y + 85, &fontFixed_100x100, 0x8888ffff, 8, "SPEED");
    UI2_DrawString(275, y + 85, &fontFixed_100x100, 0x8888ffff, 2, "PLAYER");
    y += 110;
    p = serversQuery.players;
    for (i = 0; i < 4; i++) {
        if (i >= serversQuery.numplayers) s = "--"; else s = va("%d", p->score);
        UI2_DrawString(118, y, &fontFixed_100x100, 0x707070ff, 8, s);
        if (i >= serversQuery.numplayers) s = "--"; else s = va("%d", p->ping);
        UI2_DrawString(215, y, &fontFixed_100x100, 0x707070ff, 8, s);
        if (i >= serversQuery.numplayers) s = "--"; else s = p->name;
        UI2_DrawString(275, y, &fontFixed_100x100, 0x707070ff, 514, s);
        y += 20;
        p++;
    }
}

static void Servers_DrawAddress(void *self, int focus)
{
    field_t *f;
    unsigned int color;
    int style;
    int x;
    int y;

    f = self;
    x = f->generic.x;
    y = f->generic.y;
    UI2_DrawBracketBox(x - 25, y - 4, 31, 26, 381, 0x20b0);
    if (focus) {
        color = 0xff7700ff;
        style = 20;
    } else {
        color = 0x707070ff;
        style = 4;
    }
    UI2_DrawString(x - 25, y, &fontFixed_100x100, color, style, f->text);
    UI2_DrawFieldItem(f, focus);
}

static void Servers_DisconnectAction(int id, int arg)
{
    (void)arg;
    (void)id;
    UI2_PopMenu(1, -999);
}

static int Servers_CheckOnline(void)
{
    if (serversOnlineCheckTime) {
        if (NET_LinkStatus() > 0) {
            serversOnlineCheckTime = cls.realtime + 5000;
            return 1;
        }
        serversOnlineCheckTime = 0;
        Servers_StopQuery();
        Confirm_Open("DISCONNECTED", "FROM INTERNET.", 0, 0, Servers_DisconnectAction);
    }
    return 0;
}

static int Servers_ItemKey(item_t *item, int key)
{
    char *text;
    int next;

    text = NULL;
    next = -1;
    switch (item->id) {
    case 100:
        if (key == 101 || key == 102) {
            if (Servers_CanConnect()) {
                text = serversHelpText[3];
                next = 103;
            } else if (serversAddressField.buffer[0]) {
                text = serversHelpText[2];
                next = 104;
            } else {
                text = serversHelpText[1];
                next = 102;
            }
        }
        break;
    case 102:
        if (key == 101 || key == 102) {
            text = serversHelpText[0];
            next = 100;
        } else if (key == 103 && serversAddressField.buffer[0]) {
            text = serversHelpText[2];
            next = 104;
        } else if (key == 104) {
            if (Servers_CanConnect()) {
                text = serversHelpText[3];
                next = 103;
            } else if (serversAddressField.buffer[0]) {
                text = serversHelpText[2];
                next = 104;
            }
        } else if (key == 100) {
            UI2_PopMenu(0, -1);
        }
        break;
    case 103:
        if (key == 101 || key == 102) {
            text = serversHelpText[0];
            next = 100;
        } else if (key == 103) {
            text = serversHelpText[1];
            next = 102;
        } else if (key == 104) {
            text = serversHelpText[2];
            next = 104;
        } else if (key == 100 && Servers_CanConnect()) {
            {
                UI2_PlaySound(uiSound_move);
                Fade_Start(3, Servers_Connect, 0);
            }
        }
        break;
    case 104:
        if (key == 101 || key == 102) {
            text = serversHelpText[0];
            next = 100;
        } else if (key == 103) {
            if (Servers_CanConnect()) {
                text = serversHelpText[3];
                next = 103;
            } else {
                text = serversHelpText[1];
                next = 102;
            }
        } else if (key == 104) {
            text = serversHelpText[1];
            next = 102;
        } else if (key == 100 && !serversQuery.time) {
            UI2_PlaySound(uiSound_in);
            Servers_StartQuery();
        }
        break;
    }
    if (text) {
        serversHelpBox.text = text;
        UI2_InitHelpBox(&serversHelpBox);
    }
    return next;
}

static void Servers_Draw(void)
{
    if (serversOnlineCheckTime && cls.realtime >= serversOnlineCheckTime) {
        Servers_CheckOnline();
    }
    if (serversQuery.time) {
        Servers_CheckQuery();
    }
    UI2_DrawCharacterBackdrop();
    UI2_DrawPic(10, 34, 89, 411, 0xaf38, uiShader_back_layer02a);
    UI2_DrawPic(99, 77, 442, 280, 0xaf38, uiShader_white);
    UI2_DrawPic(541, 34, 89, 411, 0xaf38, uiShader_back_layer03a);
    UI2_DrawString(77, 88, &fontProp_81x50, 0x7080d0c0, 2, "SPECIFY");
    UI2_DrawPicGradientH(39, 108, 350, 4, 0x7080d0ff, 0x7080d000, uiShader_white);
    UI2_DrawPic(10, 34, 89, 411, -1, uiShader_bracket_left);
    UI2_DrawPic(541, 34, 89, 411, -1, uiShader_bracket_right);
    UI2_DrawTitle("ARENAS");
    UI2_DrawMenu(&serversMenu);
}

static void Servers_Activate(void)
{
    UI2_InitHelpBox(&serversHelpBox);
}

static void Servers_KeyHook(void *m, int key)
{
    (void)m;
    if (key == 200) {
        Servers_StopQuery();
    }
}

void Servers_Open(int arg)
{
    UI2_RegisterShaders(serversShaders);
    serversHelpBox.text = serversHelpText[0];
    UI2_SetFieldItemText(&serversAddressField, arg);
    if (serversAddressField.buffer[0]) {
        Servers_StartQuery();
    } else {
        memset(&serversQuery, 0, sizeof(serversQuery));
    }
    UI2_PushMenu(&serversMenu, 0);
    serversOnlineCheckTime = cls.realtime + 5000;
}
