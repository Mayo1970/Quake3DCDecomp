/* ui_playersetup.c; the DC player setup menu (name, effects colour, handicap, crosshair, model list with a 3D preview). */
#define NULL ((void *)0)

typedef struct {
    char pad0[156];
    int frametime;
    int realtime;
    char pad164[0x9e77c - 164];
    int ports[4];
} clientStatic_t;

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *item, int key);
    int (*key)(void *m, void *item, int player, int key);
    void (*draw)(void *item, int focus);
} item_t;

typedef struct {
    item_t generic;
    char *label;
    char *unknown36;
    int flags;
    void *font;
    unsigned int color;
    unsigned int focuscolor;
    int maxchars;
    int width;
    int unknown64[4];
    char buffer[128];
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
    int time;
    int unknown36;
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
    char *name;
    char *model;
    char *skin;
    int sex;
    int icon;
    int lcd;
} modelentry_t;

typedef struct {
    char *model;
    int sex;
    float scale;
    int numSkins;
    char *skins[7];
} modelinfo_t;

typedef struct {
    unsigned int on;
    unsigned int off;
} fxcolor_t;

typedef struct {
    int x;
    int y;
    int width;
    int height;
    float fov_x;
    float fov_y;
    float vieworg[3];
    float viewaxis[3][3];
    int time;
    int rdflags;
    char pad80[288];
} refdef_t;

typedef struct {
    char pad[768];
} playerinfo_t;

extern clientStatic_t cls;
extern int dp_realtime;
extern int uiShader_white;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_back_layer02;
extern int uiShader_back_layer03;
extern int uiShader_select;
extern int uiShader_bracket1_layer;
extern int uiShader_bracket2_layer;
extern int uiSound_move;
extern int uiShader_bracket1;
extern int uiShader_bracket2;
extern font_t fontFixed_100x100;
extern font_t fontFixed_120x120;
extern font_t fontFixed_100x140;
extern font_t fontFixed_200x200;

int Q_stricmp(const char *a, const char *b);
char *va(char *format, ...);
int sprintf(char *buf, const char *format, ...);
#define strcpy _builtin_strcpy
char *strcpy(char *dst, const char *src);
char *strstr(const char *s, const char *find);
void *memset(void *p, int c, unsigned long n);
double sin(double x);
double cos(double x);
void AnglesToAxis(const float *angles, float axis[3][3]);
void Cvar_Set(const char *name, const char *value);
void Cvar_SetValue(const char *name, float value);
char *Cvar_VariableString(const char *name);
float Cvar_VariableValue(const char *name);
void Cvar_VariableStringBuffer(const char *name, char *buf, int size);
float Com_Clamp(float min, float max, float value);
char *Q_strupr(char *s);
int Key_IsDown(int player, int key);
int DC_RegisterVmuImage(char *name, int a);
int DC_VmuDrawLcd(int port, int a, int b, int lcd);
int RE_SetResourceTag(int a);
void RE_FreeTaggedResources(int a);
void RE_ClearScene(void);
void RE_AddDynamicLightToScene(const float *org, float intensity, float r, float g, float b);
void RE_RenderScene(refdef_t *fd);
int RE_RegisterShaderNoMip(char *name);
void UI_PlayerInfo_SetModel(playerinfo_t *pi, char *model);
void UI_PlayerInfo_SetInfo(playerinfo_t *pi, int legs, int torso, int a, int b, int weapon, int c);
int UI_PrecacheWeapons(void);
int UI_PlayerModelId(int a);
void UI_DrawPlayer(playerinfo_t *pi);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_DrawFieldItem(field_t *f, int focus);
void UI2_SetFieldItemText(field_t *f, char *text);
void UI2_ColorCharsToText(char *src, int size, int a, int b, char *dst);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
int UI2_DefaultKey(menu_t *m, void *item, int key);
unsigned int UI2_LerpColor(unsigned int from, unsigned int to, float frac);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
void UI2_DrawBracketBox(int x, int y, int w, int h, int a, int b);
void UI2_DrawString(int x, int y, font_t *font, int color, int style, char *text);
void UI2_SetClipRect(int x, int y, int w, int h);
void UI2_DrawWeaponBackdrop(void);
void UI2_DrawBracketFrame(int a, int b, int c, int d, int e, int f, char *text);
void UI2_DrawTitle(char *title);
void UI2_DrawMenu(menu_t *m);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_PushMenu(menu_t *m, int a);

static void PlayerSetup_DrawName(field_t *f, int focus);
static int PlayerSetup_EffectsKey(void *m, void *item, int player, int key);
static void PlayerSetup_DrawEffects(item_t *item, int focus);
static int PlayerSetup_HandicapKey(void *m, void *item, int player, int key);
static void PlayerSetup_DrawHandicap(item_t *item, int focus);
static int PlayerSetup_CrosshairKey(void *m, void *item, int player, int key);
static void PlayerSetup_DrawCrosshair(item_t *item, int focus);
static int PlayerSetup_ModelListKey(void *m, void *item, int player, int key);
static void PlayerSetup_DrawModelList(item_t *item, int focus);
static void PlayerSetup_DrawDone(item_t *item, int focus);
static void PlayerSetup_Draw(void);
static int PlayerSetup_ItemCallback(item_t *item, int key);
static void PlayerSetup_KeyHook(void *m, int key);
static int PlayerSetup_Key(void *item, int key);

int gamecodetoui[7] = { 4, 2, 3, 0, 5, 1, 6 };
int uitogamecode[7] = { 4, 6, 2, 3, 1, 5, 7 };

static shaderinfo_t playerSetupShaders[] = {
    { &uiShader_back_layer02, "ui/back_layer02" },
    { &uiShader_back_layer03, "ui/back_layer03" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_bracket1, "bracket1" },
    { &uiShader_bracket2, "bracket2" },
    { &uiShader_bracket1_layer, "ui/bracket1_layer" },
    { &uiShader_bracket2_layer, "ui/bracket2_layer" },
    { &uiShader_select, "select" },
    { NULL, NULL }
};

static field_t playerSetupName = { { 103, 100, 314, 128, 1, (int (*)(void *, int))PlayerSetup_ItemCallback, NULL,
    (void (*)(void *, int))PlayerSetup_DrawName }, "PLAYER NAME:", "", 0x202, &fontFixed_120x120, 0xa0a0a0ff,
    0xa0a0a0ff, 64, 11, { 0 }, { 0 } };
static item_t playerSetupEffects = { 105, 101, 280, 165, 0, (int (*)(void *, int))PlayerSetup_ItemCallback,
    PlayerSetup_EffectsKey, (void (*)(void *, int))PlayerSetup_DrawEffects };
static item_t playerSetupHandicap = { 105, 103, 280, 200, 0, (int (*)(void *, int))PlayerSetup_ItemCallback,
    PlayerSetup_HandicapKey, (void (*)(void *, int))PlayerSetup_DrawHandicap };
static item_t playerSetupCrosshair = { 105, 102, 280, 235, 0, (int (*)(void *, int))PlayerSetup_ItemCallback,
    PlayerSetup_CrosshairKey, (void (*)(void *, int))PlayerSetup_DrawCrosshair };
static item_t playerSetupDone = { 105, 105, 420, 280, 0, (int (*)(void *, int))PlayerSetup_ItemCallback, NULL,
    (void (*)(void *, int))PlayerSetup_DrawDone };
static item_t playerSetupModelList = { 105, 104, 0, 320, 0, (int (*)(void *, int))PlayerSetup_ItemCallback,
    PlayerSetup_ModelListKey, (void (*)(void *, int))PlayerSetup_DrawModelList };
static helpbox_t playerSetupHelp = { 102, 106, 0, 415, 16, { 0, 0, 0 }, NULL, 0, 26, { 0 } };
static void *playerSetupItems[] = { &playerSetupName, &playerSetupEffects, &playerSetupHandicap,
    &playerSetupCrosshair, &playerSetupDone, &playerSetupModelList, &playerSetupHelp };
static menu_t playerSetupMenu = { 1, 7, playerSetupItems, NULL, PlayerSetup_Draw, (int (*)(void *,
    int))PlayerSetup_Key, PlayerSetup_KeyHook, 0, 0, 0, 0 };
char *playerSexNames[3] = { "male", "female", "neutral" };
modelinfo_t playerModelInfo[23] = {
    { "anarki", 0, 1.0, 3, { "default", "red", "blue" } },
    { "biker", 0, 1.0, 7, { "default", "red", "blue", "cadavre", "hossman", "slammer", "stroggo" } },
    { "bitterman", 0, 1.0, 3, { "default", "red", "blue" } },
    { "bones", 0, 1.0, 4, { "default", "red", "blue", "bones" } },
    { "crash", 1, 1.0, 3, { "default", "red", "blue" } },
    { "doom", 0, 1.0, 4, { "default", "red", "blue", "phobos" } },
    { "grunt", 0, 1.0, 4, { "default", "red", "blue", "stripe" } },
    { "hunter", 1, 1.0, 4, { "default", "red", "blue", "harpy" } },
    { "keel", 0, 1.0, 3, { "default", "red", "blue" } },
    { "klesk", 2, 1.0, 4, { "default", "red", "blue", "flisk" } },
    { "lucy", 1, 1.0, 4, { "default", "red", "blue", "angel" } },
    { "major", 1, 1.0, 4, { "default", "red", "blue", "daemia" } },
    { "mynx", 1, 1.0, 3, { "default", "red", "blue" } },
    { "orbb", 2, 1.0, 3, { "default", "red", "blue" } },
    { "ranger", 0, 1.0, 4, { "default", "red", "blue", "wrack" } },
    { "razor", 0, 1.0, 5, { "default", "red", "blue", "id", "patriot" } },
    { "sarge", 0, 1.0, 5, { "default", "red", "blue", "krusade", "roderic" } },
    { "slash", 1, 1.0, 5, { "default", "red", "blue", "grrl", "yuriko" } },
    { "sorlag", 1, 1.2, 3, { "default", "red", "blue" } },
    { "tankjr", 0, 1.2, 3, { "default", "red", "blue" } },
    { "uriel", 0, 1.4, 4, { "default", "red", "blue", "zael" } },
    { "visor", 0, 1.0, 4, { "default", "red", "blue", "gorre" } },
    { "xaero", 0, 1.0, 3, { "default", "red", "blue" } }
};
static fxcolor_t playerFxColors[7] = {
    { 0xcc0000ff, 0x440000ff },
    { 0xcccc00ff, 0x444400ff },
    { 0x00cc00ff, 0x004400ff },
    { 0x00ccccff, 0x004444ff },
    { 0x0000ccff, 0x000044ff },
    { 0xcc00ccff, 0x440044ff },
    { 0xccccccff, 0x444444ff }
};
static char *playerSetupHelpText[6] = {
    "^/ENTER THE NAME FOR YOUR CHARACTER. ",
    "^/USE ^1\023^/ OR \002\003 TO SELECT AN EFFECTS COLOR. ",
    "^/USE ^1\023^/ OR \002\003 TO SET YOUR HANDICAP. A SMALLER VALUE DENOTES A MORE EXTREME HANDICAP. ",
    "^/USE ^1\023^/ OR \002\003 TO SELECT A CROSSHAIR. ",
    "^/RETURN TO PREVIOUS MENU. ",
    "^/USE \002\003 TO SCROLL THROUGH MODELS. USE ^1\023^/ OR ENTER TO CHOOSE. "
};

int uiCrosshairShaders[10];
static refdef_t playerPreviewRefdef;
static playerinfo_t uiPlayerInfo;
static float playerSetupModelScale;
static int playerSetupCrosshairValue;
static int playerSetupHandicapValue;
static int playerSetupEffectsValue;
static char playerSetupLoadedModel[32];
static float playerSetupCameraTilt;
static modelentry_t playerSetupModels[161];
static int playerSetupNumModels;
static int playerSetupCurModel;
static int playerSetupFirstModel;
static float playerSetupScrollOffset;
static int playerSetupPlayerNum;

int PlayerSetup_FindModelSkin(char *name, int *index, int *skin);

static void PlayerSetup_SetLcdIcon(int player, modelentry_t *e)
{
    int i;
    char *name;

    if (!e->lcd) {
        if (!Q_stricmp(e->skin, "default") || !Q_stricmp(e->skin, "red") || !Q_stricmp(e->skin, "blue")) {
            name = e->model;
        } else {
            name = e->skin;
        }
        e->lcd = DC_RegisterVmuImage(va("ui/lcd/%s.lcd", name), 0);
    }
    for (i = 0; i < 4; i++) {
        if (cls.ports[i] == player) {
            DC_VmuDrawLcd(i, 0, 0, e->lcd);
        }
    }
}

static void PlayerSetup_InitRefdef(void)
{
    playerSetupCameraTilt = 0.5f;
    memset(&playerPreviewRefdef, 0, sizeof(playerPreviewRefdef));
    playerPreviewRefdef.rdflags = 1;
    playerPreviewRefdef.x = -140;
    playerPreviewRefdef.y = 0;
    playerPreviewRefdef.width = 640;
    playerPreviewRefdef.height = 480;
    playerPreviewRefdef.fov_x = 90;
    playerPreviewRefdef.fov_y = 73.74f;
}

static void PlayerSetup_UpdateModel(void)
{
    int index;
    int skin;
    int old;
    char model[64];
    modelentry_t *e;

    e = &playerSetupModels[playerSetupCurModel];
    sprintf(model, "%s/%s", e->model, e->skin);
    if (!Q_stricmp(model, playerSetupLoadedModel)) {
        return;
    }
    strcpy(playerSetupLoadedModel, model);
    PlayerSetup_FindModelSkin(model, &index, &skin);
    playerSetupModelScale = playerModelInfo[index].scale;
    UI_PrecacheWeapons();
    RE_FreeTaggedResources(2);
    UI_PlayerModelId(1);
    old = RE_SetResourceTag(2);
    UI_PlayerInfo_SetModel(&uiPlayerInfo, model);
    UI_PlayerInfo_SetInfo(&uiPlayerInfo, 14, 11, 0, 0, 2, 0);
    RE_SetResourceTag(old);
}

static void PlayerSetup_DrawPlayer(void)
{
    float angle;
    float dist;
    float angles[3];
    float org[3];

    if (Key_IsDown(playerSetupPlayerNum, 201)) {
        playerSetupCameraTilt -= cls.frametime * 0.00125f;
        if (playerSetupCameraTilt < 0) {
            playerSetupCameraTilt = 0;
        }
    } else if (Key_IsDown(playerSetupPlayerNum, 200)) {
        playerSetupCameraTilt += cls.frametime * 0.00125f;
        if (playerSetupCameraTilt > 1) {
            playerSetupCameraTilt = 1;
        }
    }
    dp_realtime = cls.realtime * 0.4f;
    playerPreviewRefdef.time = dp_realtime;
    angle = (cls.realtime - playerSetupMenu.time) * 0.0005f + 1.57f;
    dist = -(playerSetupModelScale * 58);
    playerPreviewRefdef.vieworg[0] = dist * cos(angle);
    playerPreviewRefdef.vieworg[1] = dist * sin(angle);
    playerPreviewRefdef.vieworg[2] = playerSetupCameraTilt * 55 + -15;
    angles[1] = angle * 57.2957802f;
    angles[0] = playerSetupCameraTilt * 45 + -15;
    angles[2] = 0;
    AnglesToAxis(angles, playerPreviewRefdef.viewaxis);
    RE_ClearScene();
    UI_DrawPlayer(&uiPlayerInfo);
    org[0] = playerPreviewRefdef.vieworg[0] * 2;
    org[1] = playerPreviewRefdef.vieworg[1] * 2;
    org[2] = playerPreviewRefdef.vieworg[2] * 5;
    RE_AddDynamicLightToScene(org, 800, 1, 1, 1);
    RE_RenderScene(&playerPreviewRefdef);
}

static void PlayerSetup_DrawName(field_t *f, int focus)
{
    int x;
    int y;
    int color;
    int style;
    char *name;
    modelentry_t *e;
    char buf[32];

    x = f->generic.x;
    y = f->generic.y;
    UI2_DrawBracketBox(x - 34, y - 6, 40, 32, 280, 0x40008020);
    if (focus) {
        color = 0xff7700ff;
        style = 18;
    } else {
        color = 0x707070ff;
        style = 2;
    }
    UI2_DrawString(x + 12, y - 26, &fontFixed_100x100, color, style, "PLAYER NAME:");
    if (!focus && playerSetupItems[playerSetupMenu.cursor] == &playerSetupModelList) {
        e = &playerSetupModels[playerSetupCurModel];
        if (!Q_stricmp(e->skin, "default") || !Q_stricmp(e->skin, "red") || !Q_stricmp(e->skin, "blue")) {
            name = e->model;
        } else {
            name = e->skin;
        }
        strcpy(buf, name);
        Q_strupr(buf);
        UI2_DrawString(x, y, &fontFixed_120x120, 0x8888ffff, 2, buf);
    } else {
        UI2_DrawFieldItem(f, focus);
    }
}

static int PlayerSetup_EffectsKey(void *m, void *item, int player, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)player;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        playerSetupEffectsValue = (playerSetupEffectsValue + 6) % 7;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 205:
    case 211:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
        playerSetupEffectsValue = (playerSetupEffectsValue + 1) % 7;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void PlayerSetup_DrawEffects(item_t *item, int focus)
{
    int x;
    int y;
    int i;
    int cx;
    int color;
    int style;

    x = item->x;
    y = item->y;
    UI2_DrawBracketBox(x + 52, y, 30, 24, 228, 0x40008020);
    for (cx = x + 94, i = 0; i < 7; i++, cx += 21) {
        if (i == playerSetupEffectsValue) {
            color = playerFxColors[i].on;
        } else {
            color = playerFxColors[i].off;
        }
        UI2_DrawPic(cx, y + 4, 18, 16, color, uiShader_white);
    }
    if (focus) {
        UI2_DrawString(x + 70, y + 3, &fontFixed_120x120, 0xff7700ff, 18, "\002        \003");
        color = 0xff7700ff;
        style = 18;
    } else {
        color = 0x707070ff;
        style = 2;
    }
    UI2_DrawString(x, y + 4, &fontFixed_100x100, color, style, "FX:");
}

static int PlayerSetup_HandicapKey(void *m, void *item, int player, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)player;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        playerSetupHandicapValue = (playerSetupHandicapValue + 95) % 100;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 205:
    case 211:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
        playerSetupHandicapValue = (playerSetupHandicapValue + 5) % 100;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void PlayerSetup_DrawHandicap(item_t *item, int focus)
{
    int x;
    int y;
    int color;
    int style;

    x = item->x;
    y = item->y;
    UI2_DrawBracketBox(x + 148, y, 30, 24, 132, 0x40008020);
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (!playerSetupHandicapValue || playerSetupHandicapValue == 100) {
        UI2_DrawString(x + 216, y + 3, &fontFixed_120x120, color, 8, "--");
    } else {
        UI2_DrawString(x + 216, y + 3, &fontFixed_120x120, color, 8, va("%d", playerSetupHandicapValue));
    }
    if (focus) {
        UI2_DrawString(x + 168, y + 3, &fontFixed_120x120, 0xff7700ff, 18, "\002   \003");
        color = 0xff7700ff;
        style = 18;
    } else {
        color = 0x707070ff;
        style = 2;
    }
    UI2_DrawString(x - 2, y + 4, &fontFixed_100x100, color, style, "HANDICAP:");
}

static int PlayerSetup_CrosshairKey(void *m, void *item, int player, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)player;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        playerSetupCrosshairValue = (playerSetupCrosshairValue + 10) % 11;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 205:
    case 211:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
        playerSetupCrosshairValue = (playerSetupCrosshairValue + 1) % 11;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void PlayerSetup_DrawCrosshair(item_t *item, int focus)
{
    int x;
    int y;
    int color;
    int style;

    x = item->x;
    y = item->y;
    UI2_DrawBracketBox(x + 164, y, 30, 24, 116, 0x40008020);
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (!playerSetupCrosshairValue) {
        UI2_DrawString(x + 223, y + 3, &fontFixed_120x120, color, 8, "-");
    } else {
        UI2_DrawString(x + 223, y + 3, &fontFixed_120x120, color, 8, va("%c", playerSetupCrosshairValue + 64));
        UI2_DrawPic(152, 192, 48, 48, -1, uiCrosshairShaders[playerSetupCrosshairValue - 1]);
    }
    if (focus) {
        UI2_DrawString(x + 186, y + 3, &fontFixed_120x120, 0xff7700ff, 18, "\002  \003");
        color = 0xff7700ff;
        style = 18;
    } else {
        color = 0x707070ff;
        style = 2;
    }
    UI2_DrawString(x, y + 4, &fontFixed_100x100, color, style, "CROSSHAIR:");
}

static int PlayerSetup_ModelListKey(void *m, void *item, int player, int key)
{
    int ret;

    (void)m;
    (void)item;
    if (playerSetupScrollOffset) {
        return 1;
    }
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        playerSetupCurModel = (playerSetupNumModels + playerSetupCurModel - 1) % playerSetupNumModels;
        if (playerSetupCurModel == (playerSetupNumModels + playerSetupFirstModel - 1) % playerSetupNumModels) {
            playerSetupFirstModel = playerSetupCurModel;
            playerSetupScrollOffset = -50.0f;
        }
        PlayerSetup_SetLcdIcon(player, &playerSetupModels[playerSetupCurModel]);
        UI2_PlaySound(uiSound_move);
        ret = 1;
        break;
    case 211:
    case 186:
    case 134:
    case 170:
        playerSetupCurModel = (playerSetupCurModel + 1) % playerSetupNumModels;
        if (playerSetupCurModel == (playerSetupFirstModel + 7) % playerSetupNumModels) {
            playerSetupFirstModel = (playerSetupFirstModel + 1) % playerSetupNumModels;
            playerSetupScrollOffset = 50.0f;
        }
        PlayerSetup_SetLcdIcon(player, &playerSetupModels[playerSetupCurModel]);
        UI2_PlaySound(uiSound_move);
        ret = 1;
        break;
    case 208:
    case 209:
    case 131:
    case 166:
    case 132:
    case 172:
    case 183:
    case 184:
    case 212:
    case 213:
        PlayerSetup_UpdateModel();
        break;
    case 205:
    case 191:
    case 13:
        PlayerSetup_UpdateModel();
        UI2_PlaySound(uiSound_move);
        ret = 1;
        break;
    }
    return ret;
}

static void PlayerSetup_DrawModelList(item_t *item, int focus)
{
    int y;
    int cx;
    int i;
    int n;
    int color;
    float f;
    modelentry_t *e;

    if (playerSetupScrollOffset > 0) {
        playerSetupScrollOffset -= cls.frametime * 0.4f;
        if (playerSetupScrollOffset < 0) {
            playerSetupScrollOffset = 0;
        }
    } else if (playerSetupScrollOffset < 0) {
        playerSetupScrollOffset += cls.frametime * 0.4f;
        if (playerSetupScrollOffset > 0) {
            playerSetupScrollOffset = 0;
        }
    }
    y = item->y;
    UI2_DrawBracketBox(80, y, 64, 64, 480, 0x40008020);
    if (playerSetupScrollOffset) {
        UI2_SetClipRect(146, 0, 350, 480);
    }
    cx = playerSetupScrollOffset + 96;
    for (i = -1; i < 8; i++, cx += 50) {
        if (!playerSetupScrollOffset && (i < 0 || i > 6)) {
            continue;
        }
        n = (playerSetupNumModels + playerSetupFirstModel + i) % playerSetupNumModels;
        if (n == playerSetupCurModel && !playerSetupScrollOffset) {
            color = -1;
        } else {
            color = 0x404040ff;
        }
        e = &playerSetupModels[n];
        if (!e->icon) {
            e->icon = RE_RegisterShaderNoMip(va("models/players/%s/icon_%s", e->model, e->skin));
        }
        UI2_DrawPic(cx, y + 8, 48, 48, color, e->icon);
    }
    if (playerSetupScrollOffset) {
        UI2_SetClipRect(0, 0, 0, 0);
    }
    if (focus) {
        UI2_DrawString(110, y + 18, &fontFixed_200x200, 0x6666ddff, 18, "\002");
        UI2_DrawString(500, y + 18, &fontFixed_200x200, 0x6666ddff, 18, "\003");
        f = sin(cls.realtime * 0.013333333f) * 0.15f + 0.85f;
        color = UI2_LerpColor(0, 0x6666ddff, f);
    } else {
        color = 0x6666ddff;
    }
    if (!playerSetupScrollOffset) {
        cx = (playerSetupNumModels + playerSetupCurModel - playerSetupFirstModel) % playerSetupNumModels * 50 + 146;
        UI2_DrawPic(cx - 8, y, 64, 64, color, uiShader_select);
    }
}

static void PlayerSetup_DrawDone(item_t *item, int focus)
{
    int color;
    int style;

    (void)item;
    if (focus) {
        color = 0xc05900ff;
        style = 24;
    } else {
        color = 0x202020ff;
        style = 8;
    }
    UI2_DrawString(playerSetupDone.x, playerSetupDone.y, &fontFixed_100x140, color, style, "\b\t\t\t\t\t\t\n");
    UI2_DrawString(playerSetupDone.x, playerSetupDone.y, &fontFixed_100x140, 0xc0c0c0ff, 8,
        "\005\006\006\006\006\006\006\007");
    UI2_DrawString(playerSetupDone.x, playerSetupDone.y + 2, &fontFixed_100x100, 0xc0c0c0ff, 8, "DONE");
}

static void PlayerSetup_Draw(void)
{
    UI2_DrawWeaponBackdrop();
    UI2_DrawBracketFrame(15, 80, 89, 320, 610, 90, NULL);
    UI2_DrawTitle(va("PLAYER %d", playerSetupPlayerNum + 1));
    PlayerSetup_DrawPlayer();
    UI2_DrawMenu(&playerSetupMenu);
}

int PlayerSetup_FindModelEntry(char *model, modelentry_t *list, int count, int *out)
{
    char mdl[64];
    char skin[64];
    char *p;
    int i;
    modelentry_t *e;

    strcpy(mdl, model);
    p = strstr(mdl, "/");
    if (p) {
        *p++ = 0;
        strcpy(skin, p);
    } else {
        strcpy(skin, "default");
    }
    *out = -1;
    for (e = list, i = 0; i < count; i++, e++) {
        if (!Q_stricmp(e->model, mdl) && !Q_stricmp(e->skin, skin)) {
            *out = i;
            break;
        }
    }
    if (*out < 0) {
        e = list;
        for (i = 0; i < count; i++, e++) {
            if (!Q_stricmp(e->model, mdl)) {
                *out = i;
                break;
            }
        }
    }
    return *out >= 0;
}

int PlayerSetup_BuildModelList(modelentry_t *list, int mode)
{
    int i;
    int j;
    int n;
    modelinfo_t *m;

    n = 0;
    for (i = 0, m = playerModelInfo; i < 23; i++, m++) {
        for (j = 0; j < m->numSkins; j++) {
            if (mode == 1 && j != 1) {
                continue;
            }
            if (mode == 2 && j != 2) {
                continue;
            }
            if (mode == 3 && (j < 1 || j > 2)) {
                continue;
            }
            list->model = m->model;
            list->skin = m->skins[j];
            list->sex = m->sex;
            list->icon = 0;
            list->lcd = 0;
            list++;
            n++;
        }
    }
    return n;
}

int PlayerSetup_FindModelSkin(char *name, int *index, int *skin)
{
    char mdl[64];
    char skn[64];
    char *p;
    int i;
    int j;
    modelinfo_t *m;

    strcpy(mdl, name);
    p = strstr(mdl, "/");
    if (p) {
        *p++ = 0;
        strcpy(skn, p);
    } else {
        strcpy(skn, "default");
    }
    for (m = playerModelInfo, i = 0; i < 23; i++, m++) {
        if (!Q_stricmp(mdl, m->model)) {
            break;
        }
    }
    if (i >= 23) {
        return 0;
    }
    for (j = 0; j < m->numSkins; j++) {
        if (!Q_stricmp(skn, m->skins[j])) {
            break;
        }
    }
    if (j >= m->numSkins) {
        return 0;
    }
    *index = i;
    *skin = j;
    return 1;
}

static void PlayerSetup_SaveChanges(int player)
{
    char model[64];
    char name[64];
    modelentry_t *e;

    UI2_ColorCharsToText(playerSetupName.buffer, 64, 11, 1, name);
    Cvar_Set(va("name%d", player), name);
    Cvar_SetValue(va("color%d", player), uitogamecode[playerSetupEffectsValue]);
    if (!playerSetupHandicapValue) {
        playerSetupHandicapValue = 100;
    }
    Cvar_SetValue(va("handicap%d", player), playerSetupHandicapValue);
    Cvar_SetValue(va("crosshair%d", player), playerSetupCrosshairValue);
    e = &playerSetupModels[playerSetupCurModel];
    sprintf(model, "%s/%s", e->model, e->skin);
    Cvar_Set(va("model%d", player), model);
    Cvar_Set(va("sex%d", player), playerSexNames[e->sex]);
}

static void PlayerSetup_LoadSettings(int player)
{
    int c;
    int found;
    char model[64];

    UI2_SetFieldItemText(&playerSetupName, Cvar_VariableString(va("name%d", player)));
    c = Cvar_VariableValue(va("color%d", player)) - 1;
    if (c < 0 || c > 6) {
        c = 6;
    }
    playerSetupEffectsValue = gamecodetoui[c];
    playerSetupCrosshairValue = Com_Clamp(0, 11, Cvar_VariableValue(va("crosshair%d", player)));
    playerSetupHandicapValue = (int)Com_Clamp(0, 100, Cvar_VariableValue(va("handicap%d", player))) % 100;
    Cvar_VariableStringBuffer(va("model%d", player), model, 64);
    found = PlayerSetup_FindModelEntry(model, playerSetupModels, playerSetupNumModels, &playerSetupCurModel);
    if (!found) {
        playerSetupCurModel = 0;
    }
    playerSetupFirstModel = (playerSetupNumModels + playerSetupCurModel - 3) % playerSetupNumModels;
    PlayerSetup_SetLcdIcon(player, &playerSetupModels[playerSetupCurModel]);
    playerSetupLoadedModel[0] = 0;
    PlayerSetup_UpdateModel();
}

static void PlayerSetup_KeyHook(void *m, int key)
{
    (void)m;
    if (key == 200) {
        PlayerSetup_SaveChanges(playerSetupPlayerNum);
    }
}

static int PlayerSetup_ItemCallback(item_t *item, int key)
{
    char *help;
    int next;

    help = NULL;
    next = 0;
    switch (item->id) {
    case 100:
        if (key == 101) {
            help = playerSetupHelpText[5];
            next = 104;
        } else if (key == 102) {
            help = playerSetupHelpText[1];
            next = 101;
        } else if (key == 103 || key == 104) {
            next = -1;
        }
        break;
    case 101:
        if (key == 101) {
            help = playerSetupHelpText[0];
            next = 100;
        } else if (key == 102) {
            help = playerSetupHelpText[2];
            next = 103;
        }
        break;
    case 103:
        if (key == 101) {
            help = playerSetupHelpText[1];
            next = 101;
        } else if (key == 102) {
            help = playerSetupHelpText[3];
            next = 102;
        }
        break;
    case 102:
        if (key == 101) {
            help = playerSetupHelpText[2];
            next = 103;
        } else if (key == 102) {
            help = playerSetupHelpText[4];
            next = 105;
        }
        break;
    case 105:
        if (key == 101) {
            help = playerSetupHelpText[3];
            next = 102;
        } else if (key == 102) {
            help = playerSetupHelpText[5];
            next = 104;
        } else if (key == 103 || key == 104) {
            next = -1;
        } else if (key == 100) {
            UI2_PopMenu(0, -1);
            next = -1;
        }
        break;
    case 104:
        if (key == 101) {
            help = playerSetupHelpText[4];
            next = 105;
        } else if (key == 102) {
            help = playerSetupHelpText[0];
            next = 100;
        }
        break;
    }
    if (help) {
        playerSetupHelp.text = help;
        UI2_InitHelpBox(&playerSetupHelp);
    }
    return next;
}

static int PlayerSetup_Key(void *item, int key)
{
    switch (key) {
    case 202:
    case 203:
    case 201:
    case 200:
        return 0;
    }
    return UI2_DefaultKey(&playerSetupMenu, item, key);
}

void PlayerSetup_Open(int player, int mode)
{
    int i;

    playerSetupPlayerNum = player;
    UI2_RegisterShaders(playerSetupShaders);
    for (i = 0; i < 10; i++) {
        uiCrosshairShaders[i] = RE_RegisterShaderNoMip(va("gfx/2d/crosshair%c", 'a' + i));
    }
    playerSetupNumModels = PlayerSetup_BuildModelList(playerSetupModels, mode);
    PlayerSetup_LoadSettings(player);
    playerSetupHelp.text = playerSetupHelpText[0];
    UI2_InitHelpBox(&playerSetupHelp);
    PlayerSetup_InitRefdef();
    playerSetupScrollOffset = 0;
    UI2_PushMenu(&playerSetupMenu, 0);
}
