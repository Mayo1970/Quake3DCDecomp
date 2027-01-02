/* ui_startserver.c; the DC arena select menu that starts a local game with the chosen bots. */
#ifdef __GNUC__
/* Host build only: sin takes and returns float here, not double; fields left out of an initializer are zero. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
#define NULL ((void *)0)

typedef struct {
    char pad0[156];
    int frametime;
    int realtime;
} clientStatic_t;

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
    int pad[10];
} font_t;

typedef struct {
    char *info;
    int shader;
    int unknown8;
} arena_t;

typedef struct {
    char *name;
    int unknown4;
    char *team;
    char pad12[36];
    int active;
    int skill;
    int pad56[2];
} botslot_t;

extern clientStatic_t cls;
extern char *g_arenaInfos[38];
extern char *gameTypeArenaKeys[];
extern botslot_t playerSlots[4];
extern int uiGameType;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_button3_left0;
extern int uiShader_button3_left1;
extern int uiShader_button3_center0;
extern int uiShader_button3_center1;
extern int uiShader_button3_right0;
extern int uiShader_button3_right1;
extern int uiShader_back_layer02;
extern int uiShader_back_layer03;
extern int uiShader_setup_arrow_left;
extern int uiShader_setup_arrow_right;
extern int uiShader_select;
extern int uiShader_bracket1_layer;
extern int uiShader_bracket2_layer;
extern int uiSound_in;
extern int uiSound_move;
extern int uiShader_bracket1;
extern int uiShader_bracket2;
extern font_t fontProp_59x44;
extern font_t fontProp_67x50;
extern font_t fontProp_67x70;

char *Info_ValueForKey(const char *s, const char *key);
int Q_stricmp(const char *a, const char *b);
void Cvar_SetValue(const char *name, float value);
void Cvar_Set(const char *name, const char *value);
void Cbuf_ExecuteText(int when, const char *text);
char *va(char *format, ...);
int sprintf(char *buf, const char *format, ...);
char *strstr(const char *s, const char *find);
float sin(float x);
int RE_RegisterShaderNoMip(char *name);
void Fade_Start(int mode, void (*func)(void), int arg);
void UI_ArenaOptsMenu(void);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
unsigned int UI2_LerpColor(unsigned int from, unsigned int to, float frac);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
void UI2_DrawBracketBox(int x, int y, int w, int h, int a, int b);
void UI2_DrawString(int x, int y, font_t *font, int color, int style, char *text);
void UI2_SetClipRect(int x, int y, int w, int h);
void UI2_DrawCharacterBackdrop(void);
void UI2_DrawBracketFrame(int a, int b, int c, int d, int e, int f, char *text);
void UI2_DrawTitle(char *title);
void UI2_DrawMenu(menu_t *m);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_PushMenu(menu_t *m, int a);

static item_t startServerArenaItem;
static item_t startServerScoreLimitItem;
static item_t startServerTimeLimitItem;
static button_t startServerBackButton;
static button_t startServerMoreButton;
static menu_t startServerMenu;

static int startServerSelected;
static arena_t startServerArenas[38];
static int startServerNumHumans;
static int startServerNumBots;
static int startServerFragLimit;
static int startServerTimeLimit;
static int startServerCaptureLimit;
static int startServerNumArenas;
static float startServerScroll;

char *StartServer_NextMap(char *map)
{
    int i;

    for (i = 0; i < startServerNumArenas; i++) {
        if (!Q_stricmp(Info_ValueForKey(startServerArenas[i].info, "map"), map)) {
            return Info_ValueForKey(startServerArenas[(i + 1) % startServerNumArenas].info, "map");
        }
    }
    return map;
}

static void StartServer_LaunchGame(void)
{
    char *map;
    char buf[128];
    int i;
    botslot_t *b;
    char *team;

    map = Info_ValueForKey(startServerArenas[startServerSelected].info, "map");
    Cvar_SetValue("g_gameType", uiGameType);
    Cvar_SetValue("bot_enable", startServerNumBots > 0);
    Cvar_SetValue("sv_maxclients", startServerNumHumans + startServerNumBots);
    Cvar_SetValue("timelimit", startServerTimeLimit);
    Cvar_SetValue("fraglimit", startServerFragLimit);
    Cvar_SetValue("capturelimit", startServerCaptureLimit);
    Cvar_Set("sv_hostname", "");
    Cvar_SetValue("dedicated", 0);
    Cvar_SetValue("sv_pure", 0);
    Cbuf_ExecuteText(2, va("map %s\n", map));
    for (i = 0, b = playerSlots; i < 4; i++, b++) {
        if (!b->active) {
            continue;
        }
        if (!Q_stricmp(b->name, "OFF")) {
            continue;
        }
        if (uiGameType >= 3) {
            team = b->team;
        } else {
            team = "?";
        }
        sprintf(buf, "addbot %s %d %s %d\n", b->name, b->skill + 1, team, 0);
        Cbuf_ExecuteText(2, buf);
    }
}

void StartServer_Fight(void)
{
    char *map;

    map = Info_ValueForKey(startServerArenas[startServerSelected].info, "map");
    Fade_Start(3, StartServer_LaunchGame, 0);
}

static int StartServer_Event(item_t *item, int key)
{
    int next;

    next = 0;
    switch (item->id) {
    case 100:
        if (key == 101) {
            next = 105;
        } else if (key == 102) {
            next = 101;
        } else if (key == 100) {
            UI2_PlaySound(uiSound_in);
            StartServer_Fight();
            next = -1;
        }
        break;
    case 101:
        if (key == 101) {
            next = 100;
        } else if (key == 102) {
            next = 102;
        }
        break;
    case 102:
        if (key == 101) {
            next = 101;
        } else if (key == 102) {
            next = 105;
        }
        break;
    case 105:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            next = 100;
        } else if (key == 103) {
            next = 103;
        } else if (key == 104) {
            next = 104;
        } else if (key == 100) {
            UI2_PlaySound(uiSound_in);
            StartServer_Fight();
            next = -1;
        }
        break;
    case 103:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            next = 100;
        } else if (key == 103) {
            next = 104;
        } else if (key == 104) {
            next = 105;
        } else if (key == 100) {
            UI2_PopMenu(0, -1);
        }
        break;
    case 104:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            next = 100;
        } else if (key == 103) {
            next = 105;
        } else if (key == 104) {
            next = 103;
        } else if (key == 100) {
            UI_ArenaOptsMenu();
        }
        break;
    }
    return next;
}

static int StartServer_Key(void *m, item_t *item, int down, int key)
{
    int step;
    int ret;
    int *value;
    int max;

    (void)down;
    (void)m;
    ret = 0;
    if (item == &startServerArenaItem) {
        if (startServerScroll) {
            return 1;
        }
        step = 1;
        value = &startServerSelected;
        max = startServerNumArenas;
    } else {
        step = 5;
        if (item == &startServerScoreLimitItem) {
            if (uiGameType == 4) {
                value = &startServerCaptureLimit;
            } else {
                value = &startServerFragLimit;
            }
            max = 105;
        } else if (item == &startServerTimeLimitItem) {
            value = &startServerTimeLimit;
            max = 65;
        }
    }
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        *value = (*value - step + max) % max;
        if (value == &startServerSelected) {
            startServerScroll = -160.0f;
        }
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 207:
    case 191:
    case 13:
    case 174:
        if (value == &startServerSelected) {
            break;
        }
        /* fall through */
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        *value = (*value + step) % max;
        if (value == &startServerSelected) {
            startServerScroll = 160.0f;
        }
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void StartServer_DrawLimit(item_t *item, int focus)
{
    int x;
    int y;
    char *label;
    int value;
    int color;
    int style;

    x = item->x;
    y = item->y;
    if (item == &startServerScoreLimitItem) {
        if (uiGameType == 4) {
            label = "CAPTURE LIMIT:";
            value = startServerCaptureLimit;
        } else {
            label = "FRAG LIMIT:";
            value = startServerFragLimit;
        }
    } else if (item == &startServerTimeLimitItem) {
        value = startServerTimeLimit;
        label = "TIME LIMIT:";
    }
    UI2_DrawBracketBox(x, y - 7, 36, 28, 130, 8368);
    if (focus) {
        color = 0xff7700ff;
        style = 21;
    } else {
        color = 0x707070ff;
        style = 5;
    }
    UI2_DrawString(x - 10, y, &fontProp_67x50, color, style, label);
    if (!value) {
        UI2_DrawString(x + 64, y, &fontProp_67x50, color, 9, "--");
    } else {
        UI2_DrawString(x + 64, y, &fontProp_67x50, color, 9, va("%d", value));
    }
}

static void StartServer_DrawArenas(item_t *item, int focus)
{
    int x;
    int y;
    int cx;
    int i;
    int n;
    int color;
    float d;
    char *map;

    (void)d;
    x = item->x;
    y = item->y;
    if (startServerScroll > 0) {
        startServerScroll -= cls.frametime * 0.65f;
        if (startServerScroll < 0) {
            startServerScroll = 0;
        }
    } else if (startServerScroll < 0) {
        startServerScroll += cls.frametime * 0.65f;
        if (startServerScroll > 0) {
            startServerScroll = 0;
        }
    }
    if (!startServerScroll) {
        UI2_DrawString(320, y + 125, &fontProp_67x70, 0x7080d0ff, 9,
            Info_ValueForKey(startServerArenas[startServerSelected].info, "longname"));
    } else {
        UI2_SetClipRect(x, 0, 464, 480);
    }
    cx = x + startServerScroll - 160;
    for (i = -1; i < 4; i++, cx += 160) {
        if (!startServerScroll && (i < 0 || i > 2)) {
            continue;
        }
        n = (startServerSelected + startServerNumArenas + i - 1) % startServerNumArenas;
        if (!startServerArenas[n].shader) {
            map = Info_ValueForKey(startServerArenas[n].info, "map");
            if (*map == '!') {
                map = "dc_nomap";
            }
            startServerArenas[n].shader = RE_RegisterShaderNoMip(va("ui/mappix/%s", map));
        }
        if (i == 1 && !startServerScroll) {
            color = -1;
        } else {
            color = 0x666666ff;
        }
        UI2_DrawPic(cx, y, 144, 108, color, startServerArenas[n].shader);
    }
    if (startServerScroll) {
        UI2_SetClipRect(0, 0, 0, 0);
    }
    if (focus && !startServerScroll) {
        color = UI2_LerpColor(0, 0x6666ddc0, sin(cls.realtime * 0.013333333f) * 0.15f + 0.85f);
        UI2_DrawPic(172, y + 11, 38, 85, color, uiShader_setup_arrow_left);
        UI2_DrawPic(430, y + 11, 38, 85, color, uiShader_setup_arrow_right);
        UI2_DrawPic(x + 138, y - 15, 188, 137, color, uiShader_select);
    }
}

static void StartServer_DrawButton(void *self, int focus)
{
    button_t *b;
    int style;
    int color;

    b = self;
    if (focus) {
        color = UI2_LerpColor(0x808080ff, -1, sin(cls.realtime * 0.013333333f) * 0.5f + 0.5f);
        UI2_DrawPic(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
    }
    color = -1;
    UI2_DrawPic(b->generic.x, b->generic.y, b->w, b->h, color, *b->shader);
    if (focus) {
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 255;
        style = 8;
    }
    if (b == &startServerBackButton) {
        UI2_DrawString(b->generic.x + 84, b->generic.y + 30, &fontProp_59x44, color, style, "BACK");
    } else if (b == &startServerMoreButton) {
        UI2_DrawString(b->generic.x + 96, b->generic.y + 30, &fontProp_59x44, color, style, "MORE");
    } else {
        UI2_DrawString(b->generic.x + 76, b->generic.y + 30, &fontProp_59x44, color, style, "FIGHT");
    }
}

static void StartServer_Draw(void)
{
    UI2_DrawCharacterBackdrop();
    UI2_DrawBracketFrame(15, 90, 89, 360, 610, 0xaf38, NULL);
    UI2_DrawTitle("SELECT ARENA");
    UI2_DrawMenu(&startServerMenu);
}

static shaderinfo_t startServerShaders[] = {
    { &uiShader_back_layer02, "ui/back_layer02" },
    { &uiShader_back_layer03, "ui/back_layer03" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_select, "select" },
    { &uiShader_setup_arrow_left, "ui/setup/arrow_left" },
    { &uiShader_setup_arrow_right, "ui/setup/arrow_right" },
    { &uiShader_button3_left0, "button3_left0" },
    { &uiShader_button3_left1, "button3_left1" },
    { &uiShader_button3_right0, "button3_right0" },
    { &uiShader_button3_right1, "button3_right1" },
    { &uiShader_button3_center0, "button3_center0" },
    { &uiShader_button3_center1, "button3_center1" },
    { &uiShader_bracket1, "bracket1" },
    { &uiShader_bracket2, "bracket2" },
    { &uiShader_bracket1_layer, "ui/bracket1_layer" },
    { &uiShader_bracket2_layer, "ui/bracket2_layer" },
    { NULL, NULL }
};

static item_t startServerArenaItem = { 105, 100, 88, 120, 0, (int (*)(void *, int))StartServer_Event, (int (*)(void *,
    void *, int, int))StartServer_Key, (void (*)(void *, int))StartServer_DrawArenas };
static item_t startServerScoreLimitItem = { 105, 101, 375, 295, 0, (int (*)(void *, int))StartServer_Event,
    (int (*)(void *, void *, int, int))StartServer_Key, (void (*)(void *, int))StartServer_DrawLimit };
static item_t startServerTimeLimitItem = { 105, 102, 375, 330, 0, (int (*)(void *, int))StartServer_Event,
    (int (*)(void *, void *, int, int))StartServer_Key, (void (*)(void *, int))StartServer_DrawLimit };
static button_t startServerBackButton = { { 104, 103, 90, 375, 1, (int (*)(void *, int))StartServer_Event, NULL,
    StartServer_DrawButton }, 171, 72, &uiShader_button3_left0, &uiShader_button3_left1 };
static button_t startServerFightButton = { { 104, 105, 246, 370, 1, (int (*)(void *, int))StartServer_Event, NULL,
    StartServer_DrawButton }, 147, 78, &uiShader_button3_center0, &uiShader_button3_center1 };
static button_t startServerMoreButton = { { 104, 104, 379, 375, 1, (int (*)(void *, int))StartServer_Event, NULL,
    StartServer_DrawButton }, 171, 72, &uiShader_button3_right0, &uiShader_button3_right1 };
static void *startServerItems[7] = { &startServerArenaItem, &startServerScoreLimitItem, &startServerTimeLimitItem,
    &startServerBackButton, &startServerFightButton, &startServerMoreButton, NULL };
static menu_t startServerMenu = { 1, 6, startServerItems, NULL, StartServer_Draw };

void UI_StartServerMenu(void)
{
    int i;
    botslot_t *b;
    char *type;

    UI2_RegisterShaders(startServerShaders);
    startServerNumBots = 0;
    startServerNumHumans = 0;
    for (i = 0, b = playerSlots; i < 4; i++, b++) {
        if (b->active) {
            if (!Q_stricmp(b->name, "OFF")) {
                continue;
            }
            startServerNumBots++;
        } else {
            startServerNumHumans++;
        }
    }
    startServerNumArenas = 0;
    for (i = 0; i < 38; i++) {
        type = Info_ValueForKey(g_arenaInfos[i], "type");
        if (!strstr(type, gameTypeArenaKeys[uiGameType])) {
            continue;
        }
        if (startServerNumHumans > 1) {
            if (startServerNumHumans == 2 && !strstr(type, "ss2")) {
                continue;
            }
            if (startServerNumHumans >= 3 && !strstr(type, "ss4")) {
                continue;
            }
        } else if (strstr(type, "ss2") && !strstr(type, "ss4")) {
            continue;
        }
        startServerArenas[startServerNumArenas].info = g_arenaInfos[i];
        startServerArenas[startServerNumArenas].shader = 0;
        startServerNumArenas++;
    }
    startServerScroll = 0;
    startServerSelected = 0;
    startServerFragLimit = 0;
    startServerTimeLimit = 0;
    startServerCaptureLimit = 0;
    switch (uiGameType) {
    case 0:
        startServerFragLimit = 20;
        break;
    case 1:
        startServerTimeLimit = 15;
        break;
    case 3:
        startServerTimeLimit = 20;
        break;
    case 4:
        startServerTimeLimit = 30;
        startServerCaptureLimit = 5;
        break;
    }
    UI2_PushMenu(&startServerMenu, 0);
}
