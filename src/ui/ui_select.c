/* ui_select.c; the DC "SELECT PLAYERS" menu: four player columns, with a model carousel in the active one. */
#define NULL ((void *)0)
#define strcpy _builtin_strcpy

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
    char *name;
    char *model;
    char *skin;
    int sex;
    char text[32];
    int bot;
    int skill;
    int shader;
    int number;
} slot_t;

typedef struct {
    char *name;
    char *model;
    char *skin;
    int sex;
    int icon;
    int unknown20;
} model_t;

typedef struct {
    char name[16];
    char model[16];
    char skin[16];
    int skill;
} bot_t;

typedef struct {
    char *model;
    int sex;
    int pad8[2];
    char *skins[7];
} playermodel_t;

extern clientStatic_t cls;
extern bot_t botSlots[4];
extern int deviceSlotLocked[4];
extern int uiShader_white;
extern int uiShader_setup_arrow_left;
extern int uiShader_setup_arrow_right;
extern int uiShader_select;
extern int uiShader_player_nums[4];
extern int uiShader_player_num02;
extern int uiShader_player_num03;
extern int uiShader_player_num04;
extern int uiShader_button_a;
extern int uiShader_button_b;
extern int uiShader_button_y;
extern int uiSound_move;
extern int uiShader_splash1;
extern char *playerSexNames[];
extern playermodel_t playerModelInfo[];
extern font_t fontProp_67x150;
extern font_t fontProp_54x120;
extern font_t fontBig_140x140;
extern font_t fontBigGlow_140x140;
extern font_t fontBig_120x120;
extern font_t fontBigGlow_120x120;

char *strcpy(char *d, const char *s);
int Q_stricmp(const char *a, const char *b);
char *va(char *format, ...);
int sprintf(char *buf, const char *format, ...);
char *Cvar_VariableString(const char *name);
void Cvar_Set(const char *name, const char *value);
double sin(double x);
int RE_RegisterShaderNoMip(char *name);
int BotSelect_FindBot(char *name, char *model, model_t *list, int count, int *index);
int BotSelect_BuildList(model_t *list, int team);
void BotSelect_Open(int down, int slot, int team);
void UI_StartServerMenu(void);
void PlayerSetup_SetLcdIcon(int slot);
int PlayerSetup_FindModelEntry(char *model, model_t *list, int count, int *index);
int PlayerSetup_BuildModelList(model_t *list, int team);
int PlayerSetup_FindModelSkin(char *model, int *index, int *skin);
void Setup_Open(int slot, int team);
void UI2_DrawMenu(menu_t *m);
int UI2_DefaultKey(menu_t *m, void *item, int key);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_SetPlayerMask(int mask);
unsigned int UI2_LerpColor(unsigned int from, unsigned int to, float frac);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
void UI2_DrawPicGradientV(int x, int y, int w, int h, int color, int alpha, int shader);
void UI2_SetClipRect(int x, int y, int w, int h);
void UI2_CopyVisibleChars(char *in, int size, int len, char *out);

static menu_t selectMenu;
extern unsigned int playerColors[4][2];

slot_t playerSlots[4];
static model_t selectModels[161];
static int selectModelCount;
static int selectModelIndex;
static int selectActiveSlot;
static int selectAdvanceTime;
static float selectSlideOffset;
static int selectTeamFilter;
int uiGameType;

static void Select_SaveSlot(int i)
{
    slot_t *s;
    char buf[64];

    s = &playerSlots[i];
    if (!s->bot) {
        sprintf(buf, "%s/%s", s->model, s->skin);
        Cvar_Set(va("model%d", i), buf);
        Cvar_Set(va("sex%d", i), playerSexNames[s->sex]);
    } else {
        strcpy(botSlots[i].name, s->name);
        strcpy(botSlots[i].model, s->model);
        strcpy(botSlots[i].skin, s->skin);
        botSlots[i].skill = s->skill;
    }
}

static void Select_LoadSlot(int i)
{
    slot_t *s;
    int model;
    int skin;
    int ok;

    s = &playerSlots[i];
    s->number = uiShader_player_nums[i];
    if (deviceSlotLocked[i]) {
        s->bot = 0;
        ok = PlayerSetup_FindModelSkin(Cvar_VariableString(va("model%d", i)), &model, &skin);
        if (!ok) {
            PlayerSetup_FindModelSkin("sarge/default", &model, &skin);
        }
        s->model = playerModelInfo[model].model;
        s->skin = playerModelInfo[model].skins[skin];
        s->sex = playerModelInfo[model].sex;
        UI2_CopyVisibleChars(Cvar_VariableString(va("name%d", i)), 32, 8, s->text);
    } else {
        s->bot = 1;
        s->skill = botSlots[i].skill;
        s->name = botSlots[i].name;
        s->model = botSlots[i].model;
        s->skin = botSlots[i].skin;
        UI2_CopyVisibleChars(s->name, 32, 8, s->text);
    }
    s->shader = 0;
}

static void Select_CountTeams(int *red, int *blue)
{
    int i;

    *red = 0;
    *blue = 0;
    for (i = 0; i < 3; i++) {
        if (!Q_stricmp("red", playerSlots[i].skin)) {
            (*red)++;
        } else if (!Q_stricmp("blue", playerSlots[i].skin)) {
            (*blue)++;
        }
    }
}

static void Select_CountPlayers(int *count)
{
    int i;

    *count = 0;
    for (i = 0; i < 3; i++) {
        if (playerSlots[i].bot) {
            if (!Q_stricmp(playerSlots[i].name, "OFF")) {
                continue;
            }
        }
        (*count)++;
    }
}

static void Select_ApplyModel(int i)
{
    slot_t *s;
    model_t *m;
    int n;

    s = &playerSlots[i];
    m = &selectModels[selectModelIndex];
    s->name = m->name;
    s->model = m->model;
    s->skin = m->skin;
    s->sex = m->sex;
    s->shader = 0;
    /* A separate copy keeps i in r4 until the branch, as on the disc. */
    n = i;
    if (s->bot) {
        UI2_CopyVisibleChars(s->name, 32, 8, s->text);
    } else {
        PlayerSetup_SetLcdIcon(n);
    }
    Select_SaveSlot(n);
}

static void Select_SetActiveSlot(int sel)
{
    slot_t *s;
    int red;
    int blue;
    int count;
    int ok;
    char buf[64];

    if (sel < -1) {
        sel = -1;
    } else if (sel > 4) {
        sel = 4;
    }
    selectActiveSlot = sel;
    if (sel < 0 || sel > 3) {
        UI2_SetPlayerMask(-1);
    } else {
        s = &playerSlots[sel];
        if (s->bot) {
            UI2_SetPlayerMask(-1);
        } else {
            UI2_SetPlayerMask(1 << sel);
        }
        if (uiGameType == 0) {
            selectTeamFilter = 0;
        } else if (uiGameType == 1) {
            switch (sel) {
            case 0:
            case 1:
            case 2:
                selectTeamFilter = 0;
                break;
            case 3:
                Select_CountPlayers(&count);
                if (count == 1) {
                    selectTeamFilter = 4;
                } else {
                    selectTeamFilter = 0;
                }
                break;
            }
        } else if (uiGameType == 3 || uiGameType == 4) {
            switch (sel) {
            case 0:
            case 1:
            case 2:
                selectTeamFilter = 3;
                break;
            case 3:
                Select_CountTeams(&red, &blue);
                if (!red) {
                    selectTeamFilter = 1;
                } else if (!blue) {
                    selectTeamFilter = 2;
                } else {
                    selectTeamFilter = 3;
                }
                break;
            }
        }
        sprintf(buf, "%s/%s", s->model, s->skin);
        if (s->bot) {
            selectModelCount = BotSelect_BuildList(selectModels, selectTeamFilter);
            ok = BotSelect_FindBot(s->name, buf, selectModels, selectModelCount, &selectModelIndex);
        } else {
            selectModelCount = PlayerSetup_BuildModelList(selectModels, selectTeamFilter);
            ok = PlayerSetup_FindModelEntry(buf, selectModels, selectModelCount, &selectModelIndex);
        }
        if (!ok) {
            selectModelIndex = 0;
        }
        Select_ApplyModel(sel);
        selectSlideOffset = 0;
    }
}

static int Select_CarouselKey(void *m, void *item, int down, int key)
{
    int ret;

    (void)m;
    (void)item;
    if (selectSlideOffset) {
        return 1;
    }
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        selectModelIndex = (selectModelIndex + selectModelCount - 1) % selectModelCount;
        selectSlideOffset = -56.0f;
        Select_ApplyModel(selectActiveSlot);
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        selectModelIndex = (selectModelIndex + 1) % selectModelCount;
        selectSlideOffset = 56.0f;
        Select_ApplyModel(selectActiveSlot);
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 98:
    case 66:
    case 192:
    case 27:
    case 207:
        Select_SetActiveSlot(selectActiveSlot - 1);
        if (selectActiveSlot < 0) {
            UI2_PopMenu(0, -1);
        } else {
            UI2_PlaySound(uiSound_move);
        }
        ret = 1;
        break;
    case 97:
    case 65:
    case 191:
    case 13:
    case 174:
    case 205:
        Select_SetActiveSlot(selectActiveSlot + 1);
        if (selectActiveSlot == 4) {
            selectAdvanceTime = cls.realtime + 500;
        }
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 121:
    case 89:
    case 196:
        if (!playerSlots[selectActiveSlot].bot) {
            Setup_Open(selectActiveSlot, selectTeamFilter);
        } else {
            BotSelect_Open(down, selectActiveSlot, selectTeamFilter);
        }
        ret = 1;
        UI2_PlaySound(uiSound_move);
    }
    return ret;
}

static void Select_DrawSlots(void *item, int focus)
{
    slot_t *s;
    model_t *m;
    int i;
    int ix;
    unsigned int color;
    int j;
    int x;
    int k;
    int alpha;
    unsigned int c;

    (void)item;
    (void)focus;
    if (selectSlideOffset > 0) {
        selectSlideOffset -= cls.frametime * 0.5f;
        if (selectSlideOffset < 0) {
            selectSlideOffset = 0;
        }
    } else if (selectSlideOffset < 0) {
        selectSlideOffset += cls.frametime * 0.5f;
        if (selectSlideOffset > 0) {
            selectSlideOffset = 0;
        }
    }
    UI2_DrawPic(0, 400, 640, 80, 0xaf38, uiShader_white);
    for (x = 0, s = playerSlots, i = 0; i < 4; x += 160, i++, s++) {
        if (!s->shader) {
            s->shader = RE_RegisterShaderNoMip(va("models/players/%s/splash_%s", s->model, s->skin));
        }
        color = playerColors[i][1];
        UI2_DrawPicGradientV(x, 80, 160, 400, -1, 255, s->shader);
        if (i < selectActiveSlot) {
            alpha = 255;
        } else {
            alpha = 80;
        }
        UI2_DrawPic(x + 35, 250, 90, 90, color | alpha, s->number);
        if (s->bot) {
            UI2_DrawString(x + 80, 80, &fontBigGlow_120x120, color | 0xff, 8, "CPU");
            UI2_DrawString(x + 80, 80, &fontBig_120x120, 255, 8, "CPU");
        }
        if (i == selectActiveSlot) {
            UI2_DrawString(x + 80, 365, &fontProp_54x120, color | 0xff, 1544, s->text);
            UI2_DrawPic(x + 28, 125, 103, 34, 0xffffffa0, uiShader_button_y);
            UI2_DrawPic(x + 28, 159, 103, 34, 0xffffffa0, uiShader_button_a);
            UI2_DrawPic(x + 28, 193, 103, 34, 0xffffffa0, uiShader_button_b);
            if (selectSlideOffset) {
                UI2_SetClipRect(x, 0, 160, 480);
            }
            ix = x + selectSlideOffset + -56.0f;
            for (j = -1; j < 4; j++, ix += 56) {
                if (!selectSlideOffset && (j < 0 || j > 2)) {
                    continue;
                }
                k = (selectModelIndex + selectModelCount + j - 1) % selectModelCount;
                m = &selectModels[k];
                if (!m->icon) {
                    m->icon = RE_RegisterShaderNoMip(va("models/players/%s/icon_%s", m->model, m->skin));
                }
                if (j == 1 && !selectSlideOffset) {
                    c = 0xffffffff;
                } else {
                    c = 0x666666ff;
                }
                UI2_DrawPic(ix, 405, 48, 48, c, m->icon);
            }
            if (!selectSlideOffset) {
                c = UI2_LerpColor(0, color | 0x80, 0.85 + sin(cls.realtime * 0.013333333333) * 0.15);
                UI2_DrawPic(x + 7, 405, 35, 48, c, uiShader_setup_arrow_left);
                UI2_DrawPic(x + 119, 405, 35, 48, c, uiShader_setup_arrow_right);
                UI2_DrawPic(x + 48, 397, 64, 64, c, uiShader_select);
            } else {
                UI2_SetClipRect(0, 0, 0, 0);
            }
        } else if (i < selectActiveSlot) {
            UI2_DrawString(x + 80, 365, &fontProp_54x120, color | 0xff, 1544, s->text);
            UI2_DrawString(x + 80, 410, &fontProp_67x150, 0xffffffff, 8, "READY");
        } else {
            UI2_DrawString(x + 80, 414, &fontProp_54x120, color | 0xff, 1544, s->text);
        }
    }
}

static int Select_Key(void *item, int key)
{
    if (selectAdvanceTime) {
        return 0;
    }
    return UI2_DefaultKey(&selectMenu, item, key);
}

static void Select_Draw(void)
{
    UI2_DrawPic(0, 0, 640, 480, 0xffffffff, uiShader_splash1);
    UI2_DrawMenu(&selectMenu);
    UI2_DrawString(320, 35, &fontBigGlow_140x140, 0xc05900ff, 8, "SELECT PLAYERS");
    UI2_DrawString(320, 35, &fontBig_140x140, 255, 8, "SELECT PLAYERS");
    if (selectAdvanceTime && selectAdvanceTime < cls.realtime) {
        selectAdvanceTime = 0;
        selectActiveSlot = 3;
        UI_StartServerMenu();
    }
}

static void Select_Activate(void)
{
    Select_LoadSlot(selectActiveSlot);
    Select_SetActiveSlot(selectActiveSlot);
}

static shaderinfo_t selectShaders[] = {
    { &uiShader_select, "select" },
    { &uiShader_button_a, "ui/button_a" },
    { &uiShader_button_b, "ui/button_b" },
    { &uiShader_button_y, "ui/button_y" },
    { &uiShader_setup_arrow_left, "ui/setup/arrow_left" },
    { &uiShader_setup_arrow_right, "ui/setup/arrow_right" },
    { &uiShader_player_nums[0], "ui/player_num01" },
    { &uiShader_player_num02, "ui/player_num02" },
    { &uiShader_player_num03, "ui/player_num03" },
    { &uiShader_player_num04, "ui/player_num04" },
    { NULL, NULL }
};

static item_t selectCarouselItem = { 105, 100, 0, 0, 0, NULL, Select_CarouselKey, (void (*)(void *,
    int))Select_DrawSlots };
static void *selectItems[] = { &selectCarouselItem, NULL };
static menu_t selectMenu = { 1, 1, selectItems, Select_Activate, Select_Draw, Select_Key, NULL, 0, { 0, 0 }, 0 };
unsigned int playerColors[4][2] = {
    { 0x50101000, 0xc0303000 },
    { 0x50501000, 0xc0c03000 },
    { 0x20502000, 0x40c04000 },
    { 0x20205000, 0x4040c000 }
};

void Select_Open(void)
{
    int i;

    UI2_RegisterShaders(selectShaders);
    for (i = 0; i < 4; i++) {
        strcpy(botSlots[i].name, "OFF");
        strcpy(botSlots[i].model, "none");
        strcpy(botSlots[i].skin, "none");
        botSlots[i].skill = 1;
    }
    for (i = 0; i < 4; i++) {
        Select_LoadSlot(i);
    }
    for (i = 0; i < 4; i++) {
        Select_SetActiveSlot(i);
    }
    Select_SetActiveSlot(0);
    UI2_PushMenu(&selectMenu, 0);
}
