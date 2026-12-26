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

extern clientStatic_t g_8c232be0;
extern char *g_8c109c9c[];
extern int g_8c525aa0;
extern int g_8c525b04;
extern int g_8c525b08;
extern int g_8c525b0c;
extern int g_8c525b10;
extern int g_8c525b14;
extern int g_8c525b18;
extern int g_8c525b1c;
extern int g_8c525b20;
extern int g_8c525b2c;
extern int g_8c525b30;
extern int g_8c525bf0;
extern int g_8c525c60;
extern int g_8c525c64;
extern int g_8c525c70;
extern int g_8c525c74;
extern int g_8c525cc4;
extern int g_8c525cc8;
extern font_t g_8c10d0a0;
extern font_t g_8c10d0f0;
extern font_t g_8c10d168;
extern font_t g_8c10d6e0;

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
int fn_8c052758(void);
float Com_Clamp(float min, float max, float value);
char *fn_8c06bdd4(const char *in, int size, char *out);
char *Q_strupr(char *s);
int RE_RegisterShaderNoMip(char *name);
void fn_8c0a8732(int mode, void (*func)(void), int arg);
void fn_8c0ada14(helpbox_t *box);
void fn_8c0adcc8(field_t *f, int focus);
void fn_8c0adce2(field_t *f, int arg);
void fn_8c0adee0(char *title);
void fn_8c0adf18(menu_t *m);
void fn_8c0ae34c(int x, int y, int w, int h, int a, int b);
void fn_8c0ae612(int sound);
void fn_8c0ae69c(int a, int b);
void fn_8c0ae7a0(menu_t *m, int a);
void fn_8c0ae940(shaderinfo_t *shaders);
unsigned int fn_8c0aed34(unsigned int from, unsigned int to, float frac);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
void fn_8c0af296(int x, int y, int w, int h, unsigned int color, int shader);
void fn_8c0af39c(int x, int y, int w, int h, unsigned int color1, unsigned int color2, int shader);
void fn_8c0af764(short *field, int a, int b, int c, char *out);
void fn_8c0af84c(const char *src, int size, int maxChars, char *dest);
void fn_8c0b46b4(char *text1, char *text2, int mode, int arg, void (*action)(int id, int arg));
void fn_8c0b637c(void);

static int fn_8c0b516c(item_t *item, int key);
static void fn_8c0b4af0(void *item, int focus);
static void fn_8c0b4c30(void *item, int focus);
static void fn_8c0b507e(void *item, int focus);
static void fn_8c0b5308(void);
static void fn_8c0b53de(void);
static void fn_8c0b53e6(void *m, int key);

static serverinfo_t g_8c526a04;
static int g_8c526af8;

static shaderinfo_t g_8c10ead8[] = {
    { &g_8c525b2c, "ui/back_layer02a" },
    { &g_8c525b30, "ui/back_layer03a" },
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
    { &g_8c525b14, "button3_center0" },
    { &g_8c525b18, "button3_center1" },
    { &g_8c525bf0, "ui/mappix/dc_nomap" },
    { NULL, NULL }
};
static char *g_8c10eb58[] = {
    "^/ENTER THE SERVER'S DOMAIN NAME OR INTERNET ADDRESS. EXAMPLE: WWW.Q3SERVER.COM OR 192.246.40.125 ",
    "^/RETURN TO THE PREVIOUS MENU. ",
    "^/GET CURRENT SERVER INFORMATION. ",
    "^/ENTER SELECTED ARENA. "
};
static field_t g_8c10eb68 = { { 103, 100, 210, 130, 1, (int (*)(void *, int))fn_8c0b516c, NULL, fn_8c0b507e }, "ADDRESS:", "", 2, &g_8c10d6e0, 0x707070ff, 0xa5c1ffff, 64, 20 };
static item_t g_8c10ec38 = { 105, 101, 292, 160, 0, NULL, NULL, fn_8c0b4c30 };
static button_t g_8c10ec58 = { { 104, 102, 90, 400, 1, (int (*)(void *, int))fn_8c0b516c, NULL, fn_8c0b4af0 }, 171, 72, &g_8c525b0c, &g_8c525b10 };
static button_t g_8c10ec88 = { { 104, 103, 246, 395, 1, (int (*)(void *, int))fn_8c0b516c, NULL, fn_8c0b4af0 }, 147, 78, &g_8c525b14, &g_8c525b18 };
static button_t g_8c10ecb8 = { { 104, 104, 379, 400, 1, (int (*)(void *, int))fn_8c0b516c, NULL, fn_8c0b4af0 }, 171, 72, &g_8c525b1c, &g_8c525b20 };
static helpbox_t g_8c10ece8 = { 102, 105, 0, 370, 16, { 0, 0, 0 }, NULL, 0, 26 };
static void *g_8c10ed24[] = { &g_8c10eb68, &g_8c10ec38, &g_8c10ec58, &g_8c10ec88, &g_8c10ecb8, &g_8c10ece8 };
static menu_t g_8c10ed3c = { 1, 6, g_8c10ed24, fn_8c0b53de, fn_8c0b5308, NULL, fn_8c0b53e6 };

static int fn_8c0b474c(void)
{
    if (!g_8c526a04.ping) {
        return 0;
    }
    if (g_8c526a04.numplayers >= g_8c526a04.maxclients) {
        return 0;
    }
    if (!g_8c526a04.shader || g_8c526a04.shader == g_8c525bf0) {
        return 0;
    }
    return 1;
}

static void fn_8c0b4776(void)
{
    Cbuf_AddText(va("connect %s\n", g_8c526a04.address));
}

static void fn_8c0b478e(void)
{
    netadr_t adr;
    char buf[64];
    int i;

    memset(&g_8c526a04, 0, sizeof(g_8c526a04));
    g_8c526a04.time = g_8c232be0.realtime;
    for (i = 0; i < 10; i++) {
        CL_ClearPing(i);
    }
    fn_8c0af764(g_8c10eb68.buffer, 64, 64, 0, buf);
    NET_StringToAdr(buf, &adr);
    if (adr.type == 3) {
        Q_strncpyz(g_8c526a04.address, NET_AdrToString(&adr), 32);
        CL_ServerStatus(g_8c526a04.address);
    }
}

static void fn_8c0b4810(void)
{
    int i;

    g_8c526a04.time = 0;
    for (i = 0; i < 10; i++) {
        CL_ClearPing(i);
    }
}

static void fn_8c0b487c(void)
{
    char addr[32];
    char info[1024];
    int ping;
    char *s;
    int i;
    char *tok;
    serverplayer_t *p;

    ping = g_8c232be0.realtime - g_8c526a04.time;
    if (ping > 800) {
        g_8c526a04.time = 0;
        return;
    }
    for (i = 0; i < 10; i++) {
        CL_GetPing(i, addr, 32, &ping);
        if (!addr[0]) {
            continue;
        }
        if (Q_stricmp(addr, g_8c526a04.address)) {
            continue;
        }
        if (!ping) {
            break;
        }
        CL_GetPingInfo(i, info, 1024);
        if (info[0]) {
            g_8c526a04.ping = ping;
            fn_8c06bdd4(Info_ValueForKey(info, "sv_hostname"), 19, g_8c526a04.hostname);
            fn_8c06bdd4(Info_ValueForKey(info, "mapname"), 9, g_8c526a04.mapname);
            Q_strupr(g_8c526a04.mapname);
            i = atoi(Info_ValueForKey(info, "g_gametype"));
            if (i < 0 || i > 5) {
                i = 5;
            }
            g_8c526a04.gametype = i;
            g_8c526a04.maxclients = atoi(Info_ValueForKey(info, "sv_maxclients"));
            if (!Q_stricmpn("dc_ss", g_8c526a04.mapname, 5)) {
                g_8c526a04.shader = 0;
            } else if (!Q_stricmpn("dc_", g_8c526a04.mapname, 3)) {
                g_8c526a04.shader = RE_RegisterShaderNoMip(va("ui/mappix/%s", g_8c526a04.mapname));
            }
            if (!g_8c526a04.shader) {
                g_8c526a04.shader = g_8c525bf0;
            }
            g_8c526a04.numplayers = 0;
            p = g_8c526a04.players;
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
                fn_8c0af84c(tok, 32, 11, p->name);
                g_8c526a04.numplayers++;
                if (g_8c526a04.numplayers >= 4) {
                    break;
                }
                p++;
            }
        }
        CL_ClearPing(i);
        g_8c526a04.time = 0;
        break;
    }
}

static void fn_8c0b4af0(void *self, int focus)
{
    button_t *b;
    int style;
    unsigned int color;

    b = self;
    if (focus) {
        color = fn_8c0aed34(0x808080ff, -1, sin(g_8c232be0.realtime * 0.013333333f) * 0.5f + 0.5f);
        fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
    }
    if (b == &g_8c10ec88 && !fn_8c0b474c()) {
        color = 0xb04040ff;
    } else if (b == &g_8c10ecb8 && !g_8c10eb68.buffer[0]) {
        color = 0xb04040ff;
    } else {
        color = -1;
    }
    fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->shader);
    if (focus) {
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 255;
        style = 8;
    }
    if (b == &g_8c10ec58) {
        fn_8c0aef24(b->generic.x + 84, b->generic.y + 30, &g_8c10d0a0, color, style, "BACK");
    } else if (b == &g_8c10ecb8) {
        fn_8c0aef24(b->generic.x + 96, b->generic.y + 30, &g_8c10d0a0, color, style, "INFO");
    } else {
        fn_8c0aef24(b->generic.x + 76, b->generic.y + 30, &g_8c10d0a0, color, style, "FIGHT");
    }
}

static void fn_8c0b4c30(void *self, int focus)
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
    if (g_8c526a04.time) {
        fn_8c0aef24(320, y + 35, &g_8c10d0f0, 0xff7700ff, 8, "SCANNING INTERNET...");
    } else {
        if (g_8c526a04.ping) {
            shader = g_8c526a04.shader;
        } else {
            shader = g_8c525bf0;
        }
        fn_8c0af296(x - 225, y - 2, 96, 80, -1, shader);
        fn_8c0aef24(x, y, &g_8c10d6e0, 0x8888ffff, 4, "MAP:");
        fn_8c0aef24(x, y + 20, &g_8c10d6e0, 0x8888ffff, 4, "GAME:");
        fn_8c0aef24(x, y + 40, &g_8c10d6e0, 0x8888ffff, 4, "SPEED:");
        fn_8c0aef24(x, y + 60, &g_8c10d6e0, 0x8888ffff, 4, "SERVER:");
        if (g_8c526a04.ping) {
            fn_8c0aef24(x, y, &g_8c10d6e0, 0x707070ff, 2, g_8c526a04.mapname);
            fn_8c0aef24(x, y + 20, &g_8c10d6e0, 0x707070ff, 2, g_8c109c9c[g_8c526a04.gametype]);
            fn_8c0aef24(x, y + 40, &g_8c10d6e0, 0x707070ff, 2, va("%d ms", g_8c526a04.ping));
            fn_8c0aef24(x, y + 60, &g_8c10d6e0, 0x707070ff, 2, g_8c526a04.hostname);
        } else {
            fn_8c0aef24(x, y, &g_8c10d6e0, 0x707070ff, 2, "???");
            fn_8c0aef24(x, y + 20, &g_8c10d6e0, 0x707070ff, 2, "???");
            fn_8c0aef24(x, y + 40, &g_8c10d6e0, 0x707070ff, 2, "???");
            fn_8c0aef24(x, y + 60, &g_8c10d6e0, 0x707070ff, 2, "???");
        }
    }
    fn_8c0aef24(118, y + 85, &g_8c10d6e0, 0x8888ffff, 8, "SCORE");
    fn_8c0aef24(215, y + 85, &g_8c10d6e0, 0x8888ffff, 8, "SPEED");
    fn_8c0aef24(275, y + 85, &g_8c10d6e0, 0x8888ffff, 2, "PLAYER");
    y += 110;
    p = g_8c526a04.players;
    for (i = 0; i < 4; i++) {
        if (i >= g_8c526a04.numplayers) s = "--"; else s = va("%d", p->score);
        fn_8c0aef24(118, y, &g_8c10d6e0, 0x707070ff, 8, s);
        if (i >= g_8c526a04.numplayers) s = "--"; else s = va("%d", p->ping);
        fn_8c0aef24(215, y, &g_8c10d6e0, 0x707070ff, 8, s);
        if (i >= g_8c526a04.numplayers) s = "--"; else s = p->name;
        fn_8c0aef24(275, y, &g_8c10d6e0, 0x707070ff, 514, s);
        y += 20;
        p++;
    }
}

static void fn_8c0b507e(void *self, int focus)
{
    field_t *f;
    unsigned int color;
    int style;
    int x;
    int y;

    f = self;
    x = f->generic.x;
    y = f->generic.y;
    fn_8c0ae34c(x - 25, y - 4, 31, 26, 381, 0x20b0);
    if (focus) {
        color = 0xff7700ff;
        style = 20;
    } else {
        color = 0x707070ff;
        style = 4;
    }
    fn_8c0aef24(x - 25, y, &g_8c10d6e0, color, style, f->text);
    fn_8c0adcc8(f, focus);
}

static void fn_8c0b50dc(int id, int arg)
{
    (void)arg;
    (void)id;
    fn_8c0ae69c(1, -999);
}

static int fn_8c0b50e4(void)
{
    if (g_8c526af8) {
        if (fn_8c052758() > 0) {
            g_8c526af8 = g_8c232be0.realtime + 5000;
            return 1;
        }
        g_8c526af8 = 0;
        fn_8c0b4810();
        fn_8c0b46b4("DISCONNECTED", "FROM INTERNET.", 0, 0, fn_8c0b50dc);
    }
    return 0;
}

static int fn_8c0b516c(item_t *item, int key)
{
    char *text;
    int next;

    text = NULL;
    next = -1;
    switch (item->id) {
    case 100:
        if (key == 101 || key == 102) {
            if (fn_8c0b474c()) {
                text = g_8c10eb58[3];
                next = 103;
            } else if (g_8c10eb68.buffer[0]) {
                text = g_8c10eb58[2];
                next = 104;
            } else {
                text = g_8c10eb58[1];
                next = 102;
            }
        }
        break;
    case 102:
        if (key == 101 || key == 102) {
            text = g_8c10eb58[0];
            next = 100;
        } else if (key == 103 && g_8c10eb68.buffer[0]) {
            text = g_8c10eb58[2];
            next = 104;
        } else if (key == 104) {
            if (fn_8c0b474c()) {
                text = g_8c10eb58[3];
                next = 103;
            } else if (g_8c10eb68.buffer[0]) {
                text = g_8c10eb58[2];
                next = 104;
            }
        } else if (key == 100) {
            fn_8c0ae69c(0, -1);
        }
        break;
    case 103:
        if (key == 101 || key == 102) {
            text = g_8c10eb58[0];
            next = 100;
        } else if (key == 103) {
            text = g_8c10eb58[1];
            next = 102;
        } else if (key == 104) {
            text = g_8c10eb58[2];
            next = 104;
        } else if (key == 100 && fn_8c0b474c()) {
            {
                fn_8c0ae612(g_8c525c74);
                fn_8c0a8732(3, fn_8c0b4776, 0);
            }
        }
        break;
    case 104:
        if (key == 101 || key == 102) {
            text = g_8c10eb58[0];
            next = 100;
        } else if (key == 103) {
            if (fn_8c0b474c()) {
                text = g_8c10eb58[3];
                next = 103;
            } else {
                text = g_8c10eb58[1];
                next = 102;
            }
        } else if (key == 104) {
            text = g_8c10eb58[1];
            next = 102;
        } else if (key == 100 && !g_8c526a04.time) {
            fn_8c0ae612(g_8c525c70);
            fn_8c0b478e();
        }
        break;
    }
    if (text) {
        g_8c10ece8.text = text;
        fn_8c0ada14(&g_8c10ece8);
    }
    return next;
}

static void fn_8c0b5308(void)
{
    if (g_8c526af8 && g_8c232be0.realtime >= g_8c526af8) {
        fn_8c0b50e4();
    }
    if (g_8c526a04.time) {
        fn_8c0b487c();
    }
    fn_8c0b637c();
    fn_8c0af296(10, 34, 89, 411, 0xaf38, g_8c525b2c);
    fn_8c0af296(99, 77, 442, 280, 0xaf38, g_8c525aa0);
    fn_8c0af296(541, 34, 89, 411, 0xaf38, g_8c525b30);
    fn_8c0aef24(77, 88, &g_8c10d168, 0x7080d0c0, 2, "SPECIFY");
    fn_8c0af39c(39, 108, 350, 4, 0x7080d0ff, 0x7080d000, g_8c525aa0);
    fn_8c0af296(10, 34, 89, 411, -1, g_8c525b04);
    fn_8c0af296(541, 34, 89, 411, -1, g_8c525b08);
    fn_8c0adee0("ARENAS");
    fn_8c0adf18(&g_8c10ed3c);
}

static void fn_8c0b53de(void)
{
    fn_8c0ada14(&g_8c10ece8);
}

static void fn_8c0b53e6(void *m, int key)
{
    (void)m;
    if (key == 200) {
        fn_8c0b4810();
    }
}

void fn_8c0b5460(int arg)
{
    fn_8c0ae940(g_8c10ead8);
    g_8c10ece8.text = g_8c10eb58[0];
    fn_8c0adce2(&g_8c10eb68, arg);
    if (g_8c10eb68.buffer[0]) {
        fn_8c0b478e();
    } else {
        memset(&g_8c526a04, 0, sizeof(g_8c526a04));
    }
    fn_8c0ae7a0(&g_8c10ed3c, 0);
    g_8c526af8 = g_8c232be0.realtime + 5000;
}
