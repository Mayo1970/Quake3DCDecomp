/* ui_splevel.c; the DC level menu: a scrolling strip of 20 arenas in tiers of 4, the player card and awards. */
#define NULL ((void *)0)

typedef struct {
    char pad[32];
    int integer;
} cvar_t;

typedef struct {
    int *handle;
    char *name;
} shaderDef_t;

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *ptr, int event);
    int (*key)(void *ptr, int a, int b, int key);
    void (*draw)(void *ptr, int focus);
} menuItem_t;

typedef struct {
    int unknown0;
    int nitems;
    menuItem_t **items;
    void (*init)(void);
    void (*draw)(void);
    void (*key)(void);
    int unknown6;
    int cursor;
    int unknown8[3];
} menu_t;

typedef struct {
    char *info;
    int shader;
    int state;
} level_t;

typedef struct {
    int model;
    int pad[3];
    int skins[7];
} character_t;

typedef struct {
    char *name;
    int model;
    int skin;
    int pad[9];
    int type;
    int pad2[3];
} spawnSlot_t;

extern int uiShader_frame01;
extern int uiShader_frame02;
extern int uiShader_select;
extern int uiShader_setup_arrow_left;
extern int uiShader_setup_arrow_right;
extern int uiShader_navbar;
extern int uiShader_navbar_left;
extern int uiShader_navbar_center;
extern int uiShader_dc_locked;
extern int uiShader_dc_played;
extern int uiShader_dc_boss;
extern int uiShader_dc_end;
extern int uiShader_medals[6];
extern int uiShader_white;
extern int uiSound_in;
extern int uiSound_move;
extern int uiSound_buzz;
typedef struct {
    char pad0[156];
    int frametime;
    int realtime;
} clientStatic_t;
extern clientStatic_t cls;
extern cvar_t *g_spSkill;
extern int uiGameType;
extern spawnSlot_t playerSlots[4];
extern character_t playerModelInfo[];
extern char *g_arenaInfos[];
extern char *ui_medalNames[6];
typedef struct {
    int unknown;
} font_t;

extern font_t fontProp_59x44;
extern font_t fontProp_67x50;
extern font_t fontProp_81x60;
extern font_t fontProp_67x70;
extern font_t fontFixed_100x100;
extern font_t fontFixed_50x120;

void *memset(void *s, int c, unsigned long n);
char *strchr(const char *s, int c);
int sprintf(char *s, const char *format, ...);
int atoi(const char *s);
double sin(double x);
char *va(char *format, ...);
char *Info_ValueForKey(const char *s, const char *key);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Q_stricmp(const char *s1, const char *s2);
char *Cvar_VariableString(const char *var_name);
void Cvar_VariableStringBuffer(const char *var_name, char *buffer, int bufsize);
void Cvar_SetValue(const char *var_name, float value);
void Cbuf_ExecuteText(int exec_when, const char *text);
int UI_GetAwardLevel(int award);
char *Q_CleanStrCopy(const char *in, int size, char *out);
int RE_RegisterShaderNoMip(const char *name);
void Lords_Open(void);
char *G_GetBotInfoByName(const char *name);
int PlayerSetup_FindModelSkin(const char *model, int *character, int *skin);
void Fade_Start(int a, void (*func)(void), int b);
void PlayerSetup_Open(int a, int b);
void Vmu_OpenPorts(int a, int b);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
void UI2_CopyVisibleChars(const char *in, int size, int maxchars, char *out);
void UI2_DrawCircuitBackdrop(void);
void UI2_DrawPicNoClip(int x, int y, int w, int h, int a, int b);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
void UI2_SetClipRect(int x, int y, int w, int h);
unsigned int UI2_LerpColor(int a, unsigned int color, float alpha);
void UI2_DrawString(int x, int y, void *font, unsigned int color, int style, const char *s);
void RE_StretchPic(float x, float y, float w, float h, float s1, float t1, float s2, float t2, unsigned int color, int shader);
void UI2_DrawTitle(const char *title);
void UI2_DrawMenu(menu_t *menu);
void UI2_RegisterShaders(shaderDef_t *defs);
void UI2_PushMenu(menu_t *menu, int a);

static void UI_SPLevelMenu_DrawLevels(void *ptr, int focus);
static void UI_SPLevelMenu_DrawPlayer(void *ptr, int focus);
static void UI_SPLevelMenu_DrawButton(void *ptr, int focus);
static int UI_SPLevelMenu_LevelKey(void *ptr, int a, int b, int key);
static int UI_SPLevelMenu_Event(void *ptr, int event);
static void UI_SPLevelMenu_Draw(void);
static void UI_SPLevelMenu_Init(void);

static level_t levels[21];
static int selectedLevel;
static int scrollX;
static int scrollY;
static char botNames[4][16];
static int unused;
static int firstLevel;
static int numLevels;
static int levelLocked;
static char playerName[32];
static int playerIcon;
static int awardLevels[6];

static shaderDef_t levelShaders[] = {
    { &uiShader_frame01, "ui/frame01" },
    { &uiShader_frame02, "ui/frame02" },
    { &uiShader_select, "select" },
    { &uiShader_setup_arrow_left, "ui/setup/arrow_left" },
    { &uiShader_setup_arrow_right, "ui/setup/arrow_right" },
    { &uiShader_navbar, "ui/sp/navbar" },
    { &uiShader_navbar_left, "ui/sp/navbar_left" },
    { &uiShader_navbar_center, "ui/sp/navbar_center" },
    { &uiShader_dc_locked, "ui/mappix/dc_locked" },
    { &uiShader_dc_played, "ui/mappix/dc_played" },
    { &uiShader_dc_boss, "ui/mappix/dc_boss" },
    { &uiShader_dc_end, "ui/mappix/dc_end" },
    { &uiShader_medals[0], "menu/medals/medal_accuracy" },
    { &uiShader_medals[1], "menu/medals/medal_impressive" },
    { &uiShader_medals[2], "menu/medals/medal_excellent" },
    { &uiShader_medals[3], "menu/medals/medal_gauntlet" },
    { &uiShader_medals[4], "menu/medals/medal_frags" },
    { &uiShader_medals[5], "menu/medals/medal_victory" },
    { NULL, NULL }
};

static menuItem_t levelStrip = { 105, 101, 92, 125, 0, UI_SPLevelMenu_Event, UI_SPLevelMenu_LevelKey, UI_SPLevelMenu_DrawLevels };
static menuItem_t levelPlayer = { 105, 102, 0, 319, 0, UI_SPLevelMenu_Event, NULL, UI_SPLevelMenu_DrawPlayer };
static menuItem_t levelBack = { 105, 104, 148, 428, 1, UI_SPLevelMenu_Event, NULL, UI_SPLevelMenu_DrawButton };
static menuItem_t levelFight = { 105, 103, 320, 426, 1, UI_SPLevelMenu_Event, NULL, UI_SPLevelMenu_DrawButton };
static menuItem_t levelSave = { 105, 105, 492, 428, 1, UI_SPLevelMenu_Event, NULL, UI_SPLevelMenu_DrawButton };

static menuItem_t *levelItemList[6] = {
    &levelStrip, &levelPlayer, &levelBack, &levelFight, &levelSave, NULL
};

static menu_t levelMenu = { 1, 5, levelItemList, UI_SPLevelMenu_Init, UI_SPLevelMenu_Draw, NULL, 0, 0, { 0, 0, 0 } };

int awardDrawOrder[6] = {2, 1, 4, 0, 3, 5};

static void UI_SPLevelMenu_StartServer(void)
{
    int character;
    int skin;
    char *botinfo;
    char *botName;
    char *p;
    char *map;
    int count;
    int i;
    char bots[1024];
    char pad[64];

    (void)pad;
    (void)unused;
    if (selectedLevel == 20) {
        Lords_Open();
        return;
    }

    uiGameType = 2;
    memset(playerSlots, 0, sizeof(playerSlots));

    if (!PlayerSetup_FindModelSkin(Cvar_VariableString("model0"), &character, &skin)) {
        PlayerSetup_FindModelSkin("sarge/default", &character, &skin);
    }
    playerSlots[0].model = playerModelInfo[character].model;
    playerSlots[0].skin = playerModelInfo[character].skins[skin];

    count = 1;
    Q_strncpyz(bots, Info_ValueForKey(levels[selectedLevel].info, "bots"), sizeof(bots));
    p = bots;
    while (*p && count < 4) {
        while (*p && *p == ' ') {
            p++;
        }
        if (!p) {
            break;
        }

        botName = p;
        while (*p && *p != ' ') {
            p++;
        }
        if (*p) {
            *p++ = 0;
        }

        botinfo = G_GetBotInfoByName(botName);
        if (!botinfo) {
            continue;
        }
        if (!PlayerSetup_FindModelSkin(Info_ValueForKey(botinfo, "model"), &character, &skin)) {
            continue;
        }
        Q_strncpyz(botNames[count], botName, 16);
        playerSlots[count].type = 1;
        playerSlots[count].name = botNames[count];
        playerSlots[count].model = playerModelInfo[character].model;
        playerSlots[count].skin = playerModelInfo[character].skins[skin];
        count++;
    }

    for (i = count; i < 4; i++) {
        playerSlots[i].type = 1;
        playerSlots[i].name = "OFF";
    }

    map = Info_ValueForKey(levels[selectedLevel].info, "map");
    if (*map == '!') {
        return;
    }
    Cvar_SetValue("sv_maxclients", count);
    Cbuf_ExecuteText(2, va("spmap %s\n", map));
}

void UI_SPLevelMenu_UpdateLocked(void)
{
    levelLocked = levels[selectedLevel].state == 1;
}

static void UI_SPLevelMenu_DrawLevels(void *ptr, int focus)
{
    menuItem_t *item;
    int y;
    int x;
    int px;
    int py;
    int row;
    int col;
    int start;
    int n;
    level_t *lv;
    int shader;
    unsigned int color;
    unsigned int pulse;
    char *s;
    int style;

    item = (menuItem_t *)ptr;
    x = item->x;
    y = item->y;
    /* Inferred: a dead store keeps the disc's register order. */
    if (0) {
        focus = 0;
    }

    if (scrollX > 0) {
        scrollX -= cls.frametime * 0.65;
        if (scrollX < 0) {
            scrollX = 0;
        }
    } else if (scrollX < 0) {
        scrollX += cls.frametime * 0.65;
        if (scrollX > 0) {
            scrollX = 0;
        }
    }

    if (scrollY > 0) {
        scrollY -= cls.frametime * 0.65 / 2;
        if (scrollY < 0) {
            scrollY = 0;
        }
    } else if (scrollY < 0) {
        scrollY += cls.frametime * 0.65 / 2;
        if (scrollY > 0) {
            scrollY = 0;
        }
    }

    n = selectedLevel;
    if (!scrollX && !scrollY) {
        if (n % 4 == 3) {
            n /= 4;
            s = va("TIER %d BOSS", n + 1);
        } else if (n == 20) {
            s = "VICTORY";
        } else {
            n /= 4;
            s = va("TIER %d", n + 1);
        }
        UI2_DrawString(320, y - 32, &fontProp_67x50, 0x7080d0ff, 9, s);

        if (levels[selectedLevel].state == 1) {
            s = "ACCESS DENIED";
            style = 25;
            if (0) {
                style = 9; /* Inferred: a dead store keeps the disc's register order. */
            }
            color = 0xff7700ff;
        } else {
            if (selectedLevel == 20) {
                s = "ARENA LORDS";
                color = 0x7080d0ff;
                style = 9;
            } else {
                s = Info_ValueForKey(levels[selectedLevel].info, "longname");
                color = 0x7080d0ff;
                style = 9;
            }
        }
        UI2_DrawString(320, y + 135, &fontProp_67x70, color, style, s);
    } else {
        UI2_SetClipRect(x, y - 4, 464, 116);
    }

    py = scrollY + y - 116;
    for (row = -1; row < 2; row++, py += 116) {
        if (!scrollY && (row < 0 || row > 0)) {
            continue;
        }
        if (row < 0) {
            start = firstLevel + 3;
        } else if (row == 0) {
            start = firstLevel;
        } else if (row > 0) {
            start = firstLevel - 3;
        }

        px = scrollX + x - 156;
        for (col = -1; col < 4; col++, px += 156) {
            if (!scrollX && (col < 0 || col > 2)) {
                continue;
            }
            n = (start + col + 21) % 21;
            lv = &levels[n];
            if (n == selectedLevel && !scrollX) {
                color = 0xffffffff;
            } else {
                color = 0x666666ff;
            }
            if (lv->state != 1) {
                UI2_DrawPic(px, py, 144, 108, color, lv->shader);
            }
            if (lv->state == 1) {
                if (n % 4 == 3) {
                    shader = uiShader_dc_boss;
                } else {
                    shader = uiShader_dc_locked;
                }
                UI2_DrawPic(px, py, 144, 108, color, shader);
            } else if (lv->state == 2) {
                UI2_DrawPic(px, py, 144, 108, 0xffffffc0, uiShader_dc_played);
            }
        }
    }

    if (scrollX || scrollY) {
        UI2_SetClipRect(0, 0, 0, 0);
    }

    if (focus && !scrollX && !scrollY) {
        pulse = UI2_LerpColor(0, 0x6666ddc0, 0.85 + 0.15 * sin(cls.realtime * 0.013333333));
        UI2_DrawPic(52, y + 13, 35, 80, pulse, uiShader_setup_arrow_left);
        UI2_DrawPic(553, y + 13, 35, 80, pulse, uiShader_setup_arrow_right);
        px = (selectedLevel - firstLevel) * 156 + x - 22;
        UI2_DrawPic(px, y - 15, 188, 137, pulse, uiShader_select);
    }
}

static void UI_SPLevelMenu_DrawPlayer(void *ptr, int focus)
{
    int y;
    int x;
    int i;
    int award;
    int value;
    unsigned int color;
    unsigned int pulse;
    char buf[16];

    y = ((menuItem_t *)ptr)->y;
    UI2_DrawPic(288, y, 64, 64, focus ? 0xffffffff : 0x666666ff, playerIcon);
    if (focus) {
        pulse = UI2_LerpColor(0, 0x6666ddff, 0.85 + 0.15 * sin(cls.realtime * 0.013333333));
        UI2_DrawPic(276, y - 12, 88, 88, pulse, uiShader_select);
    }
    UI2_DrawString(320, y + 68, &fontFixed_100x100, 0xa0a0a0ff, 520, playerName);

    y -= 30;
    x = 46;
    for (i = 0; i < 6; i++, x += 84) {
        if (i < 3) {
            y += 12;
        } else if (i > 3) {
            y -= 12;
        } else {
            x += 80;
        }
        award = awardDrawOrder[i];
        value = awardLevels[award];
        if (value) {
            color = 0xffffffff;
        } else {
            color = 0xffffff50;
        }
        UI2_DrawPic(x, y, 48, 48, color, uiShader_medals[award]);
        UI2_DrawString(x + 24, y - 18, &fontFixed_50x120, 0x7080d0ff, 8, ui_medalNames[award]);
        if (value >= 1000000) {
            sprintf(buf, "%dM", value / 1000000);
        } else if (value >= 1000) {
            sprintf(buf, "%dK", value / 1000);
        } else if (value > 0) {
            sprintf(buf, "%d", value);
        }
        if (value) {
            UI2_DrawString(x + 24, y + 48, &fontFixed_100x100, 0x7080d0ff, 8, buf);
        }
    }
}

static void UI_SPLevelMenu_DrawButton(void *ptr, int focus)
{
    menuItem_t *item;
    unsigned int color;
    int style;

    item = (menuItem_t *)ptr;
    if (focus) {
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 0x7080d0ff;
        style = 8;
    }

    if (item == &levelBack) {
        if (focus) {
            RE_StretchPic(64, 422, 256, 32, 0, 0, 1, 1, 0xff7700ff, uiShader_navbar_left);
        }
        UI2_DrawString(item->x, item->y, &fontProp_59x44, color, style, "BACK");
    } else if (item == &levelFight) {
        if (focus) {
            RE_StretchPic(243, 417, 256, 32, 0, 0, 1, 1, 0xff7700ff, uiShader_navbar_center);
        }
        if (levelLocked) {
            color = 0x7080d060;
        }
        UI2_DrawString(item->x, item->y, &fontProp_81x60, color, style, "FIGHT");
    } else {
        if (focus) {
            RE_StretchPic(320, 422, 256, 32, 1, 0, 0, 1, 0xff7700ff, uiShader_navbar_left);
        }
        UI2_DrawString(item->x, item->y, &fontProp_59x44, color, style, "SAVE");
    }
}

static int UI_SPLevelMenu_LevelKey(void *ptr, int a, int b, int key)
{
    int ret;

    (void)ptr;
    (void)a;
    (void)b;
    ret = 0;
    if (scrollX || scrollY) {
        return 1;
    }

    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        if (selectedLevel > 0) {
            selectedLevel--;
            if (selectedLevel < 19 && selectedLevel % 4 == 3) {
                firstLevel = selectedLevel - 2;
                scrollY = 116;
            }
            UI2_PlaySound(uiSound_move);
        } else {
            UI2_PlaySound(uiSound_buzz);
        }
        if (firstLevel > selectedLevel) {
            firstLevel = selectedLevel;
            scrollX = -156;
        }
        levelLocked = levels[selectedLevel].state == 1;
        ret = 1;
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        if (selectedLevel < numLevels - 1) {
            selectedLevel++;
            if (selectedLevel < 20 && selectedLevel % 4 == 0) {
                firstLevel = selectedLevel;
                scrollY = -116;
            }
            UI2_PlaySound(uiSound_move);
        } else {
            UI2_PlaySound(uiSound_buzz);
        }
        if (firstLevel < selectedLevel - 2) {
            firstLevel = selectedLevel - 2;
            scrollX = 156;
        }
        levelLocked = levels[selectedLevel].state == 1;
        ret = 1;
        break;
    }
    return ret;
}

static int UI_SPLevelMenu_Event(void *ptr, int event)
{
    int next;

    next = -1;

    switch (((menuItem_t *)ptr)->id) {
    case 101:
        if (event == 101) {
            if (!levelLocked) {
                next = 103;
            } else {
                next = 104;
            }
        } else if (event == 102) {
            next = 102;
        } else if (event == 100) {
            if (levelLocked) {
                UI2_PlaySound(uiSound_buzz);
            } else {
                UI2_PlaySound(uiSound_in);
                Fade_Start(3, UI_SPLevelMenu_StartServer, 0);
            }
        }
        break;
    case 102:
        if (event == 101) {
            next = 101;
        } else if (event == 102) {
            if (!levelLocked) {
                next = 103;
            } else {
                next = 104;
            }
        } else if (event == 100) {
            PlayerSetup_Open(0, 0);
        }
        break;
    case 103:
        if (event == 101) {
            next = 102;
        } else if (event == 102) {
            next = 101;
        } else if (event == 103) {
            next = 104;
        } else if (event == 104) {
            next = 105;
        } else if (event == 100) {
            UI2_PlaySound(uiSound_in);
            Fade_Start(3, UI_SPLevelMenu_StartServer, 0);
        }
        break;
    case 104:
        if (event == 101) {
            next = 102;
        } else if (event == 102) {
            next = 101;
        } else if (event == 103) {
            next = 105;
        } else if (event == 104) {
            if (!levelLocked) {
                next = 103;
            } else {
                next = 105;
            }
        } else if (event == 100) {
            UI2_PopMenu(0, -1);
        }
        break;
    case 105:
        if (event == 101) {
            next = 102;
        } else if (event == 102) {
            next = 101;
        } else if (event == 103) {
            if (!levelLocked) {
                next = 103;
            } else {
                next = 104;
            }
        } else if (event == 104) {
            next = 104;
        } else if (event == 100) {
            Vmu_OpenPorts(0, 34);
        }
        break;
    }
    return next;
}

static void UI_SPLevelMenu_Draw(void)
{
    int i;
    int y;

    UI2_DrawCircuitBackdrop();
    UI2_DrawPicNoClip(40, 110, 560, 140, 0xaf38, uiShader_white);

    RE_StretchPic(20, 88, 128, 64, 0, 0, 1, 1, -1, uiShader_frame01);
    RE_StretchPic(492, 88, 128, 64, 1, 0, 0, 1, -1, uiShader_frame01);
    y = 152;
    for (i = 0; i < 2; i++) {
        RE_StretchPic(20, y, 32, 32, 0, 0, 1, 1, -1, uiShader_frame02);
        RE_StretchPic(588, y, 32, 32, 1, 0, 0, 1, -1, uiShader_frame02);
        y += 27;
    }
    RE_StretchPic(20, y, 128, 64, 0, 1, 1, 0, -1, uiShader_frame01);
    RE_StretchPic(492, y, 128, 64, 1, 1, 0, 0, -1, uiShader_frame01);

    UI2_DrawPicNoClip(64, 410, 512, 64, -1, uiShader_navbar);
    UI2_DrawTitle("SELECT ARENA");
    UI2_DrawMenu(&levelMenu);
}

static void UI_SPLevelMenu_SetupLevels(void)
{
    int cheat;
    int tier;
    int played;
    int level;
    int last;
    int won;
    int j;
    int score;
    char *scores;
    char *map;
    char key[16];
    char name[64];

    Q_CleanStrCopy(playerName, 64, name);
    cheat = !Q_stricmp(name, "iamacheat");

    memset(levels, 0, 20 * sizeof(level_t));
    for (j = 0; j < 20; j++) {
        levels[j].state = cheat ? 0 : 1;
    }
    levels[0].state = 0;

    scores = Cvar_VariableString(va("g_spScores%d", g_spSkill->integer));
    played = 0;
    last = 0;
    level = 0;
    for (tier = 0; tier < 5; tier++) {
        won = 0;
        for (j = 0; j < 4; j++, level++) {
            sprintf(key, "l%i", level);
            score = atoi(Info_ValueForKey(scores, key));
            if (score == 1) {
                levels[level].state = 2;
                played++;
                if (j < 3) {
                    won++;
                }
            } else if (level == 0 && !cheat) {
                break;
            } else if (j < 3 || won == 3) {
                levels[level].state = 0;
                if (!last) {
                    last = level + 1;
                }
            }
        }
        if (!cheat && (!level || levels[level - 1].state != 2 || won != 3)) {
            break;
        }
    }

    selectedLevel = last - 1;
    if (selectedLevel < 0) {
        selectedLevel = 0;
    }
    levelLocked = levels[selectedLevel].state == 1;
    firstLevel = selectedLevel / 4 * 4;
    if (firstLevel < selectedLevel - 2) {
        firstLevel = selectedLevel - 2;
    }

    numLevels = (tier + 1) * 4;
    if (numLevels > 20) {
        numLevels = 20;
    }
    for (last = 0; last < numLevels; last++) {
        levels[last].info = g_arenaInfos[last];
        map = Info_ValueForKey(g_arenaInfos[last], "map");
        levels[last].shader = RE_RegisterShaderNoMip(va("ui/mappix/%s", map));
    }

    scrollX = 0;
    scrollY = 0;
    if (played == 20) {
        numLevels = 21;
        selectedLevel = 20;
        firstLevel = 18;
        levelLocked = 0;
        levels[20].info = NULL;
        levels[20].state = 0;
        levels[20].shader = uiShader_dc_end;
    }
}

static void UI_SPLevelMenu_Init(void)
{
    char *skin;
    char model[64];

    UI2_CopyVisibleChars(Cvar_VariableString("name0"), 32, 11, playerName);
    Cvar_VariableStringBuffer("model0", model, sizeof(model));
    skin = strchr(model, '/');
    if (skin) {
        *skin++ = 0;
    } else {
        skin = "default";
    }
    playerIcon = RE_RegisterShaderNoMip(va("models/players/%s/icon_%s", model, skin));
    UI_SPLevelMenu_SetupLevels();
}

void UI_SPLevelMenu(void)
{
    int i;

    UI2_RegisterShaders(levelShaders);
    for (i = 0; i < 6; i++) {
        awardLevels[i] = UI_GetAwardLevel(i);
    }
    awardLevels[4] = awardLevels[4] / 100 * 100;
    UI2_PushMenu(&levelMenu, 0);
}
