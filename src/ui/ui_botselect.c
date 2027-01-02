/* ui_botselect.c; the DC CPU player setup menu (bot model list with a 3D preview and skill). */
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
    int unknown12;
    int icon;
    int unknown20;
} botentry_t;

typedef struct {
    char name[16];
    char model[16];
    char skin[16];
    int skill;
} botslot_t;

typedef struct {
    char *model;
    int unknown4;
    float scale;
    int unknown12;
    char *skins[7];
} modelinfo_t;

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
extern char *g_botInfos[32];
extern modelinfo_t playerModelInfo[];
extern int dp_realtime;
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
extern int uiShader_newlogo;
extern font_t fontProp_108x80;
extern font_t fontFixed_100x100;
extern font_t fontFixed_120x120;
extern font_t fontFixed_100x140;
extern font_t fontFixed_200x200;

char *Info_ValueForKey(const char *s, const char *key);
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
int Key_IsDown(int player, int key);
int RE_SetResourceTag(int a);
void RE_FreeTaggedResources(int a);
void RE_ClearScene(void);
void RE_AddDynamicLightToScene(const float *org, float intensity, float r, float g, float b);
void RE_RenderScene(refdef_t *fd);
int RE_RegisterShaderNoMip(char *name);
int PlayerSetup_FindModelSkin(char *model, int *index, int *skin);
void UI_PlayerInfo_SetModel(playerinfo_t *pi, char *model);
void UI_PlayerInfo_SetInfo(playerinfo_t *pi, int legs, int torso, int a, int b, int weapon, int c);
int UI_PrecacheWeapons(void);
int UI_PlayerModelId(int a);
void UI_DrawPlayer(playerinfo_t *pi);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
int UI2_DefaultKey(menu_t *m, int player, int key);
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

static item_t botSelectSkillItem;
static item_t botSelectDoneItem;
static item_t botSelectListItem;
static helpbox_t botSelectHelpBox;
static menu_t botSelectMenu;
static char *botSelectHelpText[3];
static char *botSelectSkillNames[5];

static botslot_t botSlots[4];
static botentry_t botSelectList[161];
static int botSelectCount;
static int botSelectSlot;
static int botSelectPlayer;
static char botSelectNames[32][16];
static int botSelectSkill;
static refdef_t botSelectRefdef;
static playerinfo_t botSelectPlayerInfo;
static char botSelectModelName[32];
static float botSelectModelScale;
static float botSelectViewHeight;
static int botSelectCurrent;
static int botSelectFirst;
static float botSelectScroll;

int BotSelect_FindBot(char *name, char *model, botentry_t *list, int count, int *out)
{
    char mdl[64];
    char skin[64];
    char *p;
    int i;
    botentry_t *e;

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
        if (!Q_stricmp(e->name, name) && !Q_stricmp(e->model, mdl) && !Q_stricmp(e->skin, skin)) {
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

int BotSelect_BuildList(botentry_t *list, int mode)
{
    int i;
    int j;
    int n;
    int index;
    int skin;
    int k;

    if (mode == 0 || mode == 3) {
        list->name = "OFF";
        list->model = "none";
        list->skin = "none";
        list->icon = 0;
        list->unknown20 = 0;
        list++;
        n = 1;
    } else {
        n = 0;
    }
    for (i = 0; i < 32; i++) {
        index = 0;
        skin = 0;
        PlayerSetup_FindModelSkin(Info_ValueForKey(g_botInfos[i], "model"), &index, &skin);
        strcpy(botSelectNames[i], Info_ValueForKey(g_botInfos[i], "name"));
        for (j = 0; j < 3; j++) {
            if ((mode == 1 && j != 1) || (mode == 2 && j != 2) || (mode == 3 && j == 0)
                || (mode == 0 && j != 0) || (mode == 4 && j != 0)) {
                continue;
            }
            if (!j) {
                k = skin;
            } else {
                k = j;
            }
            list->name = botSelectNames[i];
            list->model = playerModelInfo[index].model;
            list->skin = playerModelInfo[index].skins[k];
            list->icon = 0;
            list->unknown20 = 0;
            list++;
            n++;
        }
    }
    return n;
}

static void BotSelect_SaveSlot(int slot)
{
    strcpy(botSlots[slot].name, botSelectList[botSelectCurrent].name);
    strcpy(botSlots[slot].model, botSelectList[botSelectCurrent].model);
    strcpy(botSlots[slot].skin, botSelectList[botSelectCurrent].skin);
    botSlots[slot].skill = botSelectSkill;
}

static void BotSelect_InitView(void)
{
    botSelectViewHeight = 0.5f;
    memset(&botSelectRefdef, 0, sizeof(botSelectRefdef));
    botSelectRefdef.rdflags = 1;
    botSelectRefdef.x = -140;
    botSelectRefdef.y = 0;
    botSelectRefdef.width = 640;
    botSelectRefdef.height = 480;
    botSelectRefdef.fov_x = 90;
    botSelectRefdef.fov_y = 73.74f;
}

static void BotSelect_UpdateModel(void)
{
    int index;
    int skin;
    int old;
    int found;
    char model[64];
    botentry_t *e;

    e = &botSelectList[botSelectCurrent];
    sprintf(model, "%s/%s", e->model, e->skin);
    BotSelect_SaveSlot(botSelectSlot);
    if (!Q_stricmp(model, botSelectModelName)) {
        return;
    }
    strcpy(botSelectModelName, model);
    found = PlayerSetup_FindModelSkin(model, &index, &skin);
    if (!found) {
        botSelectModelScale = 0;
        return;
    }
    botSelectModelScale = playerModelInfo[index].scale;
    UI_PrecacheWeapons();
    RE_FreeTaggedResources(2);
    UI_PlayerModelId(1);
    old = RE_SetResourceTag(2);
    UI_PlayerInfo_SetModel(&botSelectPlayerInfo, model);
    UI_PlayerInfo_SetInfo(&botSelectPlayerInfo, 14, 11, 0, 0, 2, 0);
    RE_SetResourceTag(old);
}

static void BotSelect_LoadSlot(int slot)
{
    char *p;
    int found;

    botSelectSkill = botSlots[slot].skill;
    p = va("%s/%s", botSlots[slot].model, botSlots[slot].skin);
    found = BotSelect_FindBot(botSlots[slot].name, p, botSelectList, botSelectCount, &botSelectCurrent);
    if (!found) {
        botSelectCurrent = 0;
    }
    botSelectFirst = (botSelectCount + botSelectCurrent - 3) % botSelectCount;
    botSelectModelName[0] = '\0';
    BotSelect_UpdateModel();
}

static void BotSelect_DrawModel(void)
{
    float angle;
    float dist;
    float angles[3];
    float org[3];

    if (!botSelectModelScale) {
        UI2_DrawPic(70, 110, 220, 200, 0xffffff, uiShader_newlogo);
        return;
    }
    if (Key_IsDown(botSelectPlayer, 201)) {
        botSelectViewHeight -= cls.frametime * 0.00125f;
        if (botSelectViewHeight < 0) {
            botSelectViewHeight = 0;
        }
    } else if (Key_IsDown(botSelectPlayer, 200)) {
        botSelectViewHeight += cls.frametime * 0.00125f;
        if (botSelectViewHeight > 1) {
            botSelectViewHeight = 1;
        }
    }
    dp_realtime = cls.realtime * 0.4f;
    botSelectRefdef.time = dp_realtime;
    angle = (cls.realtime - botSelectMenu.time) * 0.0005f + 1.57f;
    dist = -(botSelectModelScale * 58);
    botSelectRefdef.vieworg[0] = dist * cos(angle);
    botSelectRefdef.vieworg[1] = dist * sin(angle);
    botSelectRefdef.vieworg[2] = botSelectViewHeight * 55 + -15;
    angles[1] = angle * 57.2957802f;
    angles[0] = botSelectViewHeight * 45 + -15;
    angles[2] = 0;
    AnglesToAxis(angles, botSelectRefdef.viewaxis);
    RE_ClearScene();
    UI_DrawPlayer(&botSelectPlayerInfo);
    org[0] = botSelectRefdef.vieworg[0] * 2;
    org[1] = botSelectRefdef.vieworg[1] * 2;
    org[2] = botSelectRefdef.vieworg[2] * 5;
    RE_AddDynamicLightToScene(org, 800, 1, 1, 1);
    RE_RenderScene(&botSelectRefdef);
}

static int BotSelect_SkillKey(void *m, item_t *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)down;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        botSelectSkill = (botSelectSkill + 4) % 5;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 211:
    case 205:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
        botSelectSkill = (botSelectSkill + 1) % 5;
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void BotSelect_DrawSkill(item_t *item, int focus)
{
    int x;
    int y;
    int color;
    int style;

    x = item->x;
    y = item->y;
    UI2_DrawBracketBox(x - 110, y, 40, 32, 220, 0x40008020);
    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    UI2_DrawString(x, y + 5, &fontFixed_120x120, color, 8, botSelectSkillNames[botSelectSkill]);
    if (focus) {
        UI2_DrawString(x, y + 6, &fontFixed_120x120, 0xff7700ff, 24, "\002       \003");
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 0x707070ff;
        style = 8;
    }
    UI2_DrawString(x, y - 20, &fontFixed_100x100, color, style, "SKILL:");
}

static int BotSelect_ListKey(void *m, item_t *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    (void)down;
    if (botSelectScroll) {
        return 1;
    }
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 133:
    case 168:
        botSelectCurrent = (botSelectCount + botSelectCurrent - 1) % botSelectCount;
        if (botSelectCurrent == (botSelectCount + botSelectFirst - 1) % botSelectCount) {
            botSelectFirst = botSelectCurrent;
            botSelectScroll = -50.0f;
        }
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 211:
    case 186:
    case 134:
    case 170:
        botSelectCurrent = (botSelectCurrent + 1) % botSelectCount;
        if (botSelectCurrent == (botSelectFirst + 7) % botSelectCount) {
            botSelectFirst = (botSelectFirst + 1) % botSelectCount;
            botSelectScroll = 50.0f;
        }
        ret = 1;
        UI2_PlaySound(uiSound_move);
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
        BotSelect_UpdateModel();
        break;
    case 205:
    case 191:
    case 13:
        BotSelect_UpdateModel();
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void BotSelect_DrawList(item_t *item, int focus)
{
    int y;
    int cx;
    int i;
    int n;
    int color;
    botentry_t *e;

    if (botSelectScroll > 0) {
        botSelectScroll -= cls.frametime * 0.4f;
        if (botSelectScroll < 0) {
            botSelectScroll = 0;
        }
    } else if (botSelectScroll < 0) {
        botSelectScroll += cls.frametime * 0.4f;
        if (botSelectScroll > 0) {
            botSelectScroll = 0;
        }
    }
    y = item->y;
    UI2_DrawString(420, 120, &fontProp_108x80, 0x6666ddff, 9, botSlots[botSelectSlot].name);
    UI2_DrawBracketBox(80, y, 64, 64, 480, 0x40008020);
    if (botSelectScroll) {
        UI2_SetClipRect(146, 0, 350, 480);
    }
    cx = botSelectScroll + 96;
    for (i = -1; i < 8; i++, cx += 50) {
        if (!botSelectScroll && (i < 0 || i > 6)) {
            continue;
        }
        n = (botSelectCount + botSelectFirst + i) % botSelectCount;
        if (n == botSelectCurrent && !botSelectScroll) {
            color = -1;
        } else {
            color = 0x404040ff;
        }
        e = &botSelectList[n];
        if (!e->icon) {
            e->icon = RE_RegisterShaderNoMip(va("models/players/%s/icon_%s", e->model, e->skin));
        }
        UI2_DrawPic(cx, y + 8, 48, 48, color, e->icon);
    }
    if (botSelectScroll) {
        UI2_SetClipRect(0, 0, 0, 0);
    }
    if (focus) {
        UI2_DrawString(110, y + 18, &fontFixed_200x200, 0x6666ddff, 18, "\002");
        UI2_DrawString(500, y + 18, &fontFixed_200x200, 0x6666ddff, 18, "\003");
        color = UI2_LerpColor(0, 0x6666ddff, sin(cls.realtime * 0.013333333f) * 0.15f + 0.85f);
    } else {
        color = 0x6666ddff;
    }
    if (!botSelectScroll) {
        cx = (botSelectCount + botSelectCurrent - botSelectFirst) % botSelectCount * 50 + 146;
        UI2_DrawPic(cx - 8, y, 64, 64, color, uiShader_select);
    }
}

static void BotSelect_DrawDone(void *item, int focus)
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
    UI2_DrawString(botSelectDoneItem.x, botSelectDoneItem.y, &fontFixed_100x140, color, style, "\b\t\t\t\t\t\t\n");
    UI2_DrawString(botSelectDoneItem.x, botSelectDoneItem.y, &fontFixed_100x140, 0xc0c0c0ff, 8,
        "\005\006\006\006\006\006\006\007");
    UI2_DrawString(botSelectDoneItem.x, botSelectDoneItem.y + 2, &fontFixed_100x100, 0xc0c0c0ff, 8, "DONE");
}

static void BotSelect_Draw(void)
{
    UI2_DrawWeaponBackdrop();
    UI2_DrawBracketFrame(15, 80, 89, 320, 610, 90, NULL);
    UI2_DrawTitle(va("CPU %d", botSelectSlot + 1));
    BotSelect_DrawModel();
    UI2_DrawMenu(&botSelectMenu);
}

static int BotSelect_ItemKey(item_t *item, int key)
{
    int next;
    char *help;

    help = NULL;
    next = 0;
    switch (item->id) {
    case 100:
        if (key == 101) {
            help = botSelectHelpText[2];
            next = 101;
        } else if (key == 102) {
            help = botSelectHelpText[1];
            next = 102;
        }
        break;
    case 102:
        if (key == 101) {
            help = botSelectHelpText[0];
            next = 100;
        } else if (key == 102) {
            help = botSelectHelpText[2];
            next = 101;
        } else if (key == 100) {
            UI2_PopMenu(0, -1);
        }
        break;
    case 101:
        if (key == 101) {
            help = botSelectHelpText[1];
            next = 102;
        } else if (key == 102) {
            help = botSelectHelpText[0];
            next = 100;
        }
        break;
    }
    if (help) {
        botSelectHelpBox.text = help;
        UI2_InitHelpBox(&botSelectHelpBox);
    }
    return next;
}

static int BotSelect_Key(int player, int key)
{
    if (player == botSelectPlayer) {
        switch (key) {
        case 202:
        case 203:
        case 201:
        case 200:
            return 0;
        }
        return UI2_DefaultKey(&botSelectMenu, player, key);
    }
}

static void BotSelect_KeyHook(void *m, int key)
{
    (void)m;
    if (key == 200) {
        BotSelect_SaveSlot(botSelectSlot);
    }
}

static shaderinfo_t botSelectShaders[] = {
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

static item_t botSelectSkillItem = { 105, 100, 420, 190, 0, (int (*)(void *, int))BotSelect_ItemKey, (int (*)(void *,
    void *, int, int))BotSelect_SkillKey, (void (*)(void *, int))BotSelect_DrawSkill };
static item_t botSelectDoneItem = { 105, 102, 420, 255, 0, (int (*)(void *, int))BotSelect_ItemKey, NULL,
    BotSelect_DrawDone };
static item_t botSelectListItem = { 105, 101, 0, 320, 0, (int (*)(void *, int))BotSelect_ItemKey, (int (*)(void *,
    void *, int, int))BotSelect_ListKey, (void (*)(void *, int))BotSelect_DrawList };
static helpbox_t botSelectHelpBox = { 102, 103, 0, 415, 16, { 0, 0, 0 }, NULL, 0, 26, { 0 } };
static void *botSelectItems[] = { &botSelectSkillItem, &botSelectDoneItem, &botSelectListItem, &botSelectHelpBox };
static menu_t botSelectMenu = { 1, 4, botSelectItems, NULL, BotSelect_Draw, (int (*)(void *,
    int))(void (*)(void))BotSelect_Key, BotSelect_KeyHook, 0, 0, 0, 0 };
static char *botSelectHelpText[3] = {
    "^/USE ^1\023^/ OR \002\003 TO SET THE SKILL LEVEL. ",
    "^/RETURN TO PREVIOUS MENU. ",
    "^/USE \002\003 TO SCROLL THROUGH BOTS. PRESS ^1\023^/ OR ENTER TO PREVIEW. "
};
static char *botSelectSkillNames[5] = { "EASY", "MEDIUM", "HARD", "EXPERT", "EXTREME" };

void BotSelect_Open(int player, int slot, int mode)
{
    botSelectPlayer = player;
    botSelectSlot = slot;
    UI2_RegisterShaders(botSelectShaders);
    botSelectCount = BotSelect_BuildList(botSelectList, mode);
    BotSelect_LoadSlot(slot);
    botSelectHelpBox.text = botSelectHelpText[0];
    UI2_InitHelpBox(&botSelectHelpBox);
    BotSelect_InitView();
    botSelectScroll = 0;
    UI2_PushMenu(&botSelectMenu, 0);
}
