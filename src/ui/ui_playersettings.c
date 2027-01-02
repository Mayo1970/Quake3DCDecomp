/* ui_playersettings.c; the DC in-game player setup menu (name, effects colour, handicap, crosshair, and toggles
   for body view, status bar, messages and Jump Pack). */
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
    int pad[10];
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
    int unknown36[2];
    int blink;
    short buffer[64];
} field_t;

typedef struct {
    item_t generic;
    field_t field;
} menufield_t;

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
    int focus;
    int normal;
} colorpair_t;

typedef struct {
    int valid;
    char model[64];
    char skin[64];
    float offset[3];
    char pad144[32];
    int hModel;
    int hSkin;
    char pad184[560];
} uiplayer_t;

typedef struct {
    int infoValid;
    char pad4[124];
    char modelName[64];
    char skinName[64];
    char pad256[612];
} clientinfo_t;

typedef struct {
    char *name;
    char pad4[12];
    char *skins[7];
} modelinfo_t;

typedef struct {
    char pad0[556];
    int clientNum;
} snap_t;

typedef struct {
    char pad0[3256];
    snap_t *snap;
    int pad1;
} localClient_t;

typedef struct {
    char pad0[160];
    int realtime;
    char pad1[0x9e790 - 164];
    localClient_t lc[4];
} clientStatic_t;

typedef struct {
    char pad0[4];
    int gametype;
} cgs_t;

extern clientStatic_t cls;
extern cgs_t cgs;
extern uiplayer_t cgsModelCache[4];
extern clientinfo_t cgsClientinfo[];
extern modelinfo_t playerModelInfo[];
extern colorpair_t playerFxColors[7];
extern int gamecodetoui[];
extern int uitogamecode[];
extern int uiCrosshairShaders[10];
extern int uiShader_white;
extern int uiSound_move;
extern menu_t *menuStack[];
extern font_t fontFixed_100x100;
extern font_t fontFixed_120x120;
extern font_t fontFixed_100x140;
extern font_t fontFixed_120x140;

int Q_stricmp(const char *a, const char *b);
char *va(char *format, ...);
char *Cvar_VariableString(const char *name);
float Cvar_VariableValue(const char *name);
void Cvar_VariableStringBuffer(const char *name, char *buf, int size);
void Cvar_Set(const char *name, const char *value);
void Cvar_SetValue(const char *name, float value);
float Com_Clamp(float min, float max, float value);
int RE_RegisterShaderNoMip(char *name);
void R_ModelBounds(int model, float *mins, float *maxs);
void CG_Draw3DModel(int x, int y, int w, int h, int model, int skin, float *origin, float *angles);
int PlayerSetup_FindModelSkin(char *name, int *model, int *skin);
void UI2_DrawPicGradientH(int x, int y, int w, int h, int c1, int c2, int shader);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
void UI2_DrawFieldItem(void *item, int focus);
void UI2_SetFieldItemText(menufield_t *f, char *text);
void UI2_ColorCharsToText(short *field, int a, int b, int c, char *out);
void UI2_PlaySound(int sfx);
void UI2_DrawPopupFrame(int x, int y, int w, int h, char *text);
void UI2_DrawMenu(menu_t *m);
void UI2_PopMenu(int a, int b);
void ListMenu_Pop(void);
void ListMenu_Push(int a);
void UI2_PushMenu(menu_t *m, int a);
int UI2_DefaultKey(menu_t *m, void *item, int key);

static void PlayerSettings_DrawName(menufield_t *item, int focus);
static int PlayerSettings_EffectsKey(void *m, void *item, int down, int key);
static void PlayerSettings_DrawEffects(item_t *item, int focus);
static int PlayerSettings_HandicapKey(void *m, void *item, int down, int key);
static void PlayerSettings_DrawHandicap(item_t *item, int focus);
static int PlayerSettings_CrosshairKey(void *m, void *item, int down, int key);
static void PlayerSettings_DrawCrosshair(item_t *item, int focus);
static int PlayerSettings_ToggleKey(void *m, void *item, int down, int key);
static void PlayerSettings_DrawToggle(item_t *item, int focus);
static void PlayerSettings_DrawDone(item_t *item, int focus);
static void PlayerSettings_Draw(void);
static int PlayerSettings_ItemCallback(item_t *item, int key);
static int PlayerSettings_Key(void *m, int key);

static menufield_t playerSettingsName = { { 103, 100, 264, 143, 1, (int (*)(void *, int))PlayerSettings_ItemCallback,
    NULL, (void (*)(void *, int))PlayerSettings_DrawName }, { "PLAYER NAME:", "", 0x202, &fontFixed_120x140,
    0xa0a0a0ff, 0xa0a0a0ff, 64, 10, 0, { 0 }, 0, { 0 } } };
static item_t playerSettingsEffects = { 105, 101, 320, 175, 0, (int (*)(void *, int))PlayerSettings_ItemCallback,
    PlayerSettings_EffectsKey, (void (*)(void *, int))PlayerSettings_DrawEffects };
static item_t playerSettingsHandicap = { 105, 103, 320, 200, 0, (int (*)(void *, int))PlayerSettings_ItemCallback,
    PlayerSettings_HandicapKey, (void (*)(void *, int))PlayerSettings_DrawHandicap };
static item_t playerSettingsCrosshair = { 105, 102, 320, 225, 0, (int (*)(void *, int))PlayerSettings_ItemCallback,
    PlayerSettings_CrosshairKey, (void (*)(void *, int))PlayerSettings_DrawCrosshair };
static item_t playerSettingsBodyView = { 105, 105, 320, 250, 0, (int (*)(void *, int))PlayerSettings_ItemCallback,
    PlayerSettings_ToggleKey, (void (*)(void *, int))PlayerSettings_DrawToggle };
static item_t playerSettingsStatusBar = { 105, 104, 320, 275, 0, (int (*)(void *, int))PlayerSettings_ItemCallback,
    PlayerSettings_ToggleKey, (void (*)(void *, int))PlayerSettings_DrawToggle };
static item_t playerSettingsMessages = { 105, 106, 320, 300, 0, (int (*)(void *, int))PlayerSettings_ItemCallback,
    PlayerSettings_ToggleKey, (void (*)(void *, int))PlayerSettings_DrawToggle };
static item_t playerSettingsJumpPack = { 105, 107, 320, 325, 0, (int (*)(void *, int))PlayerSettings_ItemCallback,
    PlayerSettings_ToggleKey, (void (*)(void *, int))PlayerSettings_DrawToggle };
static item_t playerSettingsDone = { 105, 108, 320, 370, 0, (int (*)(void *, int))PlayerSettings_ItemCallback, NULL,
    (void (*)(void *, int))PlayerSettings_DrawDone };
static void *playerSettingsItems[] = { &playerSettingsName, &playerSettingsEffects, &playerSettingsHandicap,
    &playerSettingsCrosshair, &playerSettingsBodyView, &playerSettingsStatusBar, &playerSettingsMessages,
    &playerSettingsJumpPack, &playerSettingsDone };
static menu_t playerSettingsMenu = { 1, 9, playerSettingsItems, NULL, PlayerSettings_Draw, (int (*)(void *,
    int))PlayerSettings_Key, 0, 0, 0, 0, 0 };

static int playerSettingsEffectsValue;
static int playerSettingsHandicapValue;
static int playerSettingsCrosshairValue;
static int playerSettingsStatusBarValue;
static int playerSettingsMessagesValue;
static int playerSettingsBodyViewValue;
static int playerSettingsSlideTime;
static int playerSettingsSlideX;
static int playerSettingsPlayerNum;
static int playerSettingsJumpPackValue;
static int playerSettingsModelIndex;

static int PlayerSettings_FindLoadedModel(char *model, char *skin, int *out)
{
    int i;

    for (i = 0; i < 4; i++) {
        if (!cgsModelCache[i].valid) {
            continue;
        }
        if (!model || Q_stricmp(cgsModelCache[i].model, model)) {
            continue;
        }
        if (!skin || Q_stricmp(cgsModelCache[i].skin, skin)) {
            continue;
        }
        break;
    }
    if (i >= 4) {
        return 0;
    }
    *out = i;
    return 1;
}

static void PlayerSettings_DrawLabel(int x, int y, char *text, int focus)
{
    unsigned int color;
    int style;

    if (focus) {
        UI2_DrawPicGradientH(x - 200, y - 2, 120, 21, 0xff770000, 0xff770050, uiShader_white);
        UI2_DrawPicGradientH(x - 80, y - 2, 100, 21, 0xff770050, 0xff770000, uiShader_white);
        color = 0xff7700ff;
        style = 20;
    } else {
        color = 0x707070ff;
        style = 4;
    }
    UI2_DrawString(x, y, &fontFixed_100x100, color, style, text);
}

static void PlayerSettings_DrawName(menufield_t *item, int focus)
{
    int x;
    int y;

    x = item->generic.x;
    y = item->generic.y;
    item->generic.x += playerSettingsSlideX;
    UI2_DrawFieldItem(item, focus);
    item->generic.x -= playerSettingsSlideX;
    PlayerSettings_DrawLabel(playerSettingsSlideX + x + 192, y - 28, "PLAYER NAME:", focus);
}

static int PlayerSettings_EffectsKey(void *m, void *item, int down, int key)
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
        playerSettingsEffectsValue = (playerSettingsEffectsValue + 6) % 7;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
    case 191:
    case 13:
        playerSettingsEffectsValue = (playerSettingsEffectsValue + 1) % 7;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void PlayerSettings_DrawEffects(item_t *item, int focus)
{
    int x;
    int y;
    int i;
    int cx;
    int color;

    x = item->x + playerSettingsSlideX;
    y = item->y;
    PlayerSettings_DrawLabel(x - 10, y + 4, "FX:", focus);
    cx = x + 14;
    for (i = 0; i < 7; i++, cx += 21) {
        if (i == playerSettingsEffectsValue) {
            color = playerFxColors[i].focus;
        } else {
            color = playerFxColors[i].normal;
        }
        UI2_DrawPic(cx, y + 4, 18, 16, color, uiShader_white);
    }
    if (focus) {
        UI2_DrawString(x - 10, y + 3, &fontFixed_120x120, 0xff7700ff, 18, "\002        \003");
    }
}

static int PlayerSettings_HandicapKey(void *m, void *item, int down, int key)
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
        playerSettingsHandicapValue = (playerSettingsHandicapValue + 95) % 100;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
    case 191:
    case 13:
        playerSettingsHandicapValue = (playerSettingsHandicapValue + 5) % 100;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void PlayerSettings_DrawHandicap(item_t *item, int focus)
{
    int x;
    int y;
    unsigned int color;

    x = item->x + playerSettingsSlideX;
    y = item->y;
    PlayerSettings_DrawLabel(x - 10, y + 4, "HANDICAP:", focus);
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (!playerSettingsHandicapValue || playerSettingsHandicapValue == 100) {
        UI2_DrawString(x + 14, y + 3, &fontFixed_120x120, color, 2, "--");
    } else {
        UI2_DrawString(x + 14, y + 3, &fontFixed_120x120, color, 2, va("%d", playerSettingsHandicapValue));
    }
    if (focus) {
        UI2_DrawString(x - 10, y + 3, &fontFixed_120x120, 0xff7700ff, 18, "\002   \003");
    }
}

static int PlayerSettings_CrosshairKey(void *m, void *item, int down, int key)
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
        playerSettingsCrosshairValue = (playerSettingsCrosshairValue + 10) % 11;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
    case 191:
    case 13:
        playerSettingsCrosshairValue = (playerSettingsCrosshairValue + 1) % 11;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void PlayerSettings_DrawCrosshair(item_t *item, int focus)
{
    int x;
    int y;
    unsigned int color;

    x = item->x + playerSettingsSlideX;
    y = item->y;
    PlayerSettings_DrawLabel(x - 10, y + 4, "CROSSHAIR:", focus);
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (!playerSettingsCrosshairValue) {
        UI2_DrawString(x + 14, y + 3, &fontFixed_120x120, color, 2, "-");
    } else {
        UI2_DrawPic(x + 10, y, 24, 24, -1, uiCrosshairShaders[playerSettingsCrosshairValue - 1]);
    }
    if (focus) {
        UI2_DrawString(x - 10, y + 3, &fontFixed_120x120, 0xff7700ff, 18, "\002  \003");
    }
}

static int PlayerSettings_ToggleKey(void *m, void *item, int down, int key)
{
    int *p;
    int ret;

    (void)m;
    (void)down;
    ret = 0;
    if (item == &playerSettingsBodyView) {
        p = &playerSettingsBodyViewValue;
    } else if (item == &playerSettingsStatusBar) {
        p = &playerSettingsStatusBarValue;
    } else if (item == &playerSettingsMessages) {
        p = &playerSettingsMessagesValue;
    } else if (item == &playerSettingsJumpPack) {
        p = &playerSettingsJumpPackValue;
    } else {
        return 0;
    }
    switch (key) {
    case 210:
    case 211:
    case 205:
    case 207:
    case 185:
    case 202:
    case 133:
    case 168:
    case 186:
    case 203:
    case 134:
    case 170:
    case 191:
    case 13:
        *p ^= 1;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void PlayerSettings_DrawToggle(item_t *item, int focus)
{
    int x;
    int y;
    unsigned int color;
    int v;
    char *label;

    x = item->x + playerSettingsSlideX;
    y = item->y;
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (item == &playerSettingsBodyView) {
        label = "BODY VIEW:";
        v = playerSettingsBodyViewValue;
    } else if (item == &playerSettingsStatusBar) {
        label = "STATUS BAR:";
        v = playerSettingsStatusBarValue;
    } else if (item == &playerSettingsMessages) {
        label = "MESSAGES:";
        v = playerSettingsMessagesValue;
    } else if (item == &playerSettingsJumpPack) {
        label = "JUMP PACK:";
        v = playerSettingsJumpPackValue;
    } else {
        return;
    }
    PlayerSettings_DrawLabel(x - 10, y + 4, label, focus);
    if (!v) {
        UI2_DrawString(x + 14, y + 4, &fontFixed_100x100, -1, 2, "\215");
        UI2_DrawString(x + 34, y + 4, &fontFixed_100x100, color, 2, "OFF");
    } else {
        UI2_DrawString(x + 14, y + 4, &fontFixed_100x100, -1, 2, "\214");
        UI2_DrawString(x + 34, y + 4, &fontFixed_100x100, color, 2, "ON");
    }
    if (focus) {
        UI2_DrawString(x - 10, y + 3, &fontFixed_120x120, 0xff7700ff, 18, "\002    \003");
    }
}

static void PlayerSettings_DrawDone(item_t *item, int focus)
{
    int x;
    int y;
    unsigned int color;
    int style;

    x = item->x + playerSettingsSlideX;
    y = item->y;
    if (focus) {
        color = 0xc05900ff;
        style = 24;
    } else {
        color = 0x202020ff;
        style = 8;
    }
    UI2_DrawString(x, y, &fontFixed_100x140, color, style, "\010\011\011\011\011\011\011\012");
    UI2_DrawString(x, y, &fontFixed_100x140, 0xc0c0c0ff, 8, "\005\006\006\006\006\006\006\007");
    UI2_DrawString(x, y + 2, &fontFixed_100x100, 0xc0c0c0ff, 8, "DONE");
}

static void PlayerSettings_Draw(void)
{
    float t;
    uiplayer_t *p;
    float angles[3];
    float origin[3];
    float mins[3];
    float maxs[3];

    menuStack[playerSettingsMenu.depth - 1]->draw();
    if (playerSettingsSlideTime > 0) {
        t = (cls.realtime - playerSettingsSlideTime) * 0.003f;
        if (t > 1.0f) {
            t = 1.0f;
            playerSettingsSlideTime = 0;
        }
    } else if (playerSettingsSlideTime < 0) {
        t = 1 - (cls.realtime + playerSettingsSlideTime) * 0.003f;
        if (t < 0) {
            playerSettingsSlideTime = 0;
            UI2_PopMenu(1, -1);
            return;
        }
    } else {
        t = 1.0f;
    }
    playerSettingsSlideX = 535 - t * 535;
    UI2_DrawPopupFrame(playerSettingsSlideX + 105, 95, 430, 290, va("PLAYER %d", playerSettingsPlayerNum + 1));
    p = &cgsModelCache[playerSettingsModelIndex];
    if (p->valid) {
        angles[1] = (cls.realtime - playerSettingsMenu.time) * 0.02f + 180;
        angles[0] = 0;
        angles[2] = 0;
        R_ModelBounds(p->hModel, mins, maxs);
        origin[0] = (maxs[2] - mins[2]) * 2.6119404f;
        origin[1] = 0.5f * (mins[1] + maxs[1]);
        origin[2] = -(0.5f * (mins[2] + maxs[2]));
        origin[0] = origin[0] + p->offset[0];
        origin[1] = origin[1] + p->offset[1];
        origin[2] = origin[2] + p->offset[2];
        CG_Draw3DModel(playerSettingsSlideX + 130, 100, 110, 110, p->hModel, p->hSkin, origin, angles);
    }
    UI2_DrawMenu(&playerSettingsMenu);
}

static void PlayerSettings_LoadSettings(int n)
{
    char buf[64];
    int model;
    int skin;
    char *name;
    char *skinname;
    snap_t *snap;
    int c;
    float min;

    UI2_SetFieldItemText(&playerSettingsName, Cvar_VariableString(va("name%d", n)));
    min = 0;
    c = Com_Clamp(min, 6.0f, Cvar_VariableValue(va("color%d", n)) - 1);
    playerSettingsEffectsValue = gamecodetoui[c];
    playerSettingsCrosshairValue = Com_Clamp(min, 11.0f, Cvar_VariableValue(va("crosshair%d", n)));
    playerSettingsHandicapValue = (int)Com_Clamp(min, 100.0f, Cvar_VariableValue(va("handicap%d", n))) % 100;
    playerSettingsStatusBarValue = Cvar_VariableValue(va("statusbar%d", n));
    playerSettingsMessagesValue = Cvar_VariableValue(va("messages%d", n));
    playerSettingsJumpPackValue = Cvar_VariableValue(va("jumppack%d", n));
    playerSettingsBodyViewValue = Cvar_VariableValue(va("thirdperson%d", n));
    playerSettingsModelIndex = -1;
    snap = cls.lc[n].snap;
    if (snap && cgsClientinfo[snap->clientNum].infoValid) {
        name = cgsClientinfo[snap->clientNum].modelName;
        skinname = cgsClientinfo[snap->clientNum].skinName;
    } else {
        Cvar_VariableStringBuffer(va("model%d", n), buf, 64);
        if (!PlayerSetup_FindModelSkin(buf, &model, &skin)) {
            model = 0;
            skin = 0;
            PlayerSetup_FindModelSkin("sarge/default", &model, &skin);
        }
        name = playerModelInfo[model].name;
        skinname = playerModelInfo[model].skins[skin];
    }
    if (PlayerSettings_FindLoadedModel(name, skinname, &playerSettingsModelIndex)) {
        return;
    }
    if (cgs.gametype >= 3) {
        if (PlayerSettings_FindLoadedModel(NULL, skinname, &playerSettingsModelIndex)) {
            return;
        }
    } else {
        if (PlayerSettings_FindLoadedModel(name, NULL, &playerSettingsModelIndex)) {
            return;
        }
    }
    playerSettingsModelIndex = 0;
}

static void PlayerSettings_SaveChanges(int n)
{
    char buf[64];

    UI2_ColorCharsToText(playerSettingsName.field.buffer, 64, 11, 1, buf);
    Cvar_Set(va("name%d", n), buf);
    Cvar_SetValue(va("color%d", n), uitogamecode[playerSettingsEffectsValue]);
    if (!playerSettingsHandicapValue) {
        playerSettingsHandicapValue = 100;
    }
    Cvar_SetValue(va("handicap%d", n), playerSettingsHandicapValue);
    Cvar_SetValue(va("crosshair%d", n), playerSettingsCrosshairValue);
    Cvar_SetValue(va("thirdperson%d", n), playerSettingsBodyViewValue);
    Cvar_SetValue(va("statusbar%d", n), playerSettingsStatusBarValue);
    Cvar_SetValue(va("messages%d", n), playerSettingsMessagesValue);
    Cvar_SetValue(va("jumppack%d", n), playerSettingsJumpPackValue);
}

void PlayerSettings_Close(void)
{
    PlayerSettings_SaveChanges(playerSettingsPlayerNum);
    ListMenu_Pop();
    playerSettingsSlideTime = -cls.realtime;
}

static int PlayerSettings_ItemCallback(item_t *item, int key)
{
    int ret;

    ret = 0;
    switch (item->id) {
    case 100:
        if (key == 103 || key == 104) {
            ret = -1;
        }
        break;
    case 108:
        if (key == 100) {
            PlayerSettings_Close();
            ret = -1;
        } else if (key == 103 || key == 104) {
            ret = -1;
        }
        break;
    }
    return ret;
}

static int PlayerSettings_Key(void *m, int key)
{
    if (playerSettingsSlideTime) {
        return 0;
    }
    switch (key) {
    case 207:
    case 204:
    case 192:
    case 27:
        PlayerSettings_Close();
        return 0;
    }
    return UI2_DefaultKey(&playerSettingsMenu, m, key);
}

void PlayerSettings_Open(int n)
{
    int i;

    playerSettingsPlayerNum = n;
    PlayerSettings_LoadSettings(n);
    for (i = 0; i < 10; i++) {
        uiCrosshairShaders[i] = RE_RegisterShaderNoMip(va("gfx/2d/crosshair%c", 'a' + i));
    }
    ListMenu_Push(0);
    playerSettingsSlideTime = cls.realtime;
    UI2_PushMenu(&playerSettingsMenu, 1);
}
