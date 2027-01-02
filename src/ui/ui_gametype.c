/* ui_gametype.c; the DC "SELECT GAME" menu (free for all, tournament, team, CTF) before player select. */
#ifdef __GNUC__
/* Host build only: the menu_t initializer leaves out its trailing zero fields. */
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

extern int uiGameType;
extern int uiShader_icon_free_left;
extern int uiShader_icon_free_right;
extern int uiShader_icon_tou_left;
extern int uiShader_icon_tou_right;
extern int uiShader_icon_team_blue;
extern int uiShader_icon_team_red;
extern int uiShader_icon_ctf_blue;
extern int uiShader_icon_ctf_red;
extern int uiShader_bracket1_layer;
extern int uiShader_bracket2_layer;
extern int uiShader_bracket1;
extern int uiShader_bracket2;
extern font_t fontProp_108x80;
extern font_t fontBig_80x120;
extern font_t fontBigGlow_80x120;

void Select_Open(void);
void UI2_DrawTitle(char *title);
void UI2_DrawMenu(menu_t *m);
void UI2_DrawBracketBox(int x, int y, int w, int h, int a, int b);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
void UI2_DrawCharacterBackdrop(void);

static void GameType_DrawItem(item_t *item, int focus);
static int GameType_ItemKey(item_t *item, int key);
static void GameType_Draw(void);

static shaderinfo_t gameTypeShaders[] = {
    { &uiShader_bracket1, "bracket1" },
    { &uiShader_bracket2, "bracket2" },
    { &uiShader_bracket1_layer, "ui/bracket1_layer" },
    { &uiShader_bracket2_layer, "ui/bracket2_layer" },
    { &uiShader_icon_free_left, "ui/icon_free_left" },
    { &uiShader_icon_free_right, "ui/icon_free_right" },
    { &uiShader_icon_tou_left, "ui/icon_tou_left" },
    { &uiShader_icon_tou_right, "ui/icon_tou_right" },
    { &uiShader_icon_team_blue, "ui/icon_team_blue" },
    { &uiShader_icon_team_red, "ui/icon_team_red" },
    { &uiShader_icon_ctf_blue, "ui/icon_ctf_blue" },
    { &uiShader_icon_ctf_red, "ui/icon_ctf_red" },
    { NULL, NULL }
};

static item_t gameTypeFfaItem = { 105, 100, 280, 140, 0, (int (*)(void *, int))GameType_ItemKey, NULL,
    (void (*)(void *, int))GameType_DrawItem };
static item_t gameTypeTourneyItem = { 105, 101, 280, 220, 0, (int (*)(void *, int))GameType_ItemKey, NULL,
    (void (*)(void *, int))GameType_DrawItem };
static item_t gameTypeTeamItem = { 105, 102, 280, 300, 0, (int (*)(void *, int))GameType_ItemKey, NULL,
    (void (*)(void *, int))GameType_DrawItem };
static item_t gameTypeCtfItem = { 105, 103, 280, 380, 0, (int (*)(void *, int))GameType_ItemKey, NULL,
    (void (*)(void *, int))GameType_DrawItem };
static button_t gameTypeReturnButton = { { 100, 104, 320, 425, 1, (int (*)(void *, int))GameType_ItemKey, NULL,
    NULL }, "RETURN", 9, &fontProp_108x80, 0x505050ff, 0xff7700ff };
static void *gameTypeItems[] = { &gameTypeFfaItem, &gameTypeTourneyItem, &gameTypeTeamItem, &gameTypeCtfItem,
    &gameTypeReturnButton };
static menu_t gameTypeMenu = { 1, 5, gameTypeItems, NULL, GameType_Draw };
char *gameTypeNames[] = { "FREE FOR ALL", "TOURNAMENT", "SINGLE PLAYER", "TEAM DEATHMATCH", "CAPTURE THE FLAG", "???" };
char *gameTypeArenaKeys[] = { "ffa", "tourney", "single", "team", "ctf", "???" };


static void GameType_DrawItem(item_t *item, int focus)
{
    int y;
    unsigned int color;
    int style;
    char *text;

    y = item->y;
    UI2_DrawBracketBox(48, y - 40, 75, 60, 545, 8400);
    if (focus) {
        color = 0xffffffff;
    } else {
        color = 0x444444ff;
    }
    if (item == &gameTypeFfaItem) {
        UI2_DrawPic(131, y - 40, 179, 60, color, uiShader_icon_free_left);
        UI2_DrawPic(354, y - 40, 132, 60, color, uiShader_icon_free_right);
        text = "FREE FOR ALL";
    } else if (item == &gameTypeTourneyItem) {
        UI2_DrawPic(123, y - 40, 155, 60, color, uiShader_icon_tou_left);
        UI2_DrawPic(369, y - 40, 143, 60, color, uiShader_icon_tou_right);
        text = "TOURNAMENT";
    } else if (item == &gameTypeTeamItem) {
        UI2_DrawPic(126, y - 40, 148, 60, color, uiShader_icon_team_blue);
        UI2_DrawPic(362, y - 40, 156, 60, color, uiShader_icon_team_red);
        text = "TEAM";
    } else if (item == &gameTypeCtfItem) {
        UI2_DrawPic(130, y - 40, 141, 60, color, uiShader_icon_ctf_blue);
        UI2_DrawPic(363, y - 40, 155, 60, color, uiShader_icon_ctf_red);
        text = "CAPTURE THE FLAG";
    }
    if (focus) {
        color = 0x8888ffff;
        style = 24;
    } else {
        color = 0x303030ff;
        style = 8;
    }
    UI2_DrawString(320, y - 26, &fontBigGlow_80x120, color, style, text);
    UI2_DrawString(320, y - 26, &fontBig_80x120, 255, 8, text);
}

static int GameType_ItemKey(item_t *item, int key)
{
    if (key != 100) {
        return 0;
    }
    switch (item->id) {
    case 100:
        uiGameType = 0;
        Select_Open();
        break;
    case 101:
        uiGameType = 1;
        Select_Open();
        break;
    case 102:
        uiGameType = 3;
        Select_Open();
        break;
    case 103:
        uiGameType = 4;
        Select_Open();
        break;
    case 104:
        UI2_PopMenu(0, -1);
        break;
    }
    return -1;
}

static void GameType_Draw(void)
{
    UI2_DrawCharacterBackdrop();
    UI2_DrawTitle("SELECT GAME");
    UI2_DrawMenu(&gameTypeMenu);
}

void GameType_Open(void)
{
    UI2_RegisterShaders(gameTypeShaders);
    UI2_PushMenu(&gameTypeMenu, 0);
}
