/* ui_spskill.c; the DC skill menu is a static item table drawn over a framed panel. */
#ifdef __GNUC__
/* Host build only: fields left out of an initializer are zero. */
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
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
    int unknown6;
    int unknown7;
    char *string;
    int style;
    void *font;
    unsigned int color;
    unsigned int focuscolor;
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

extern int uiShader_frame01;
extern int uiShader_frame02;
extern int uiShader_white;
extern char fontBigGlow_120x120[];
extern char fontBigGlow_100x100[];
extern cvar_t *g_spSkill;

void Cvar_SetValue(const char *var_name, float value);
void UI_SPLevelMenu(void);
void UI2_PopMenu(int a, int b);
void UI2_DrawCircuitBackdrop(void);
void UI2_DrawPicNoClip(int x, int y, int w, int h, int a, int b);
void RE_StretchPic(float x, float y, float w, float h, float s1, float t1, float s2, float t2, int color, int shader);
void UI2_DrawTitle(const char *title);
void UI2_DrawMenu(menu_t *menu);
void UI2_RegisterShaders(shaderDef_t *defs);
void UI2_PushMenu(menu_t *menu, int a);

static int UI_SPSkillMenu_Event(void *ptr, int event);
static void UI_SPSkillMenu_Draw(void);

static shaderDef_t skillShaders[] = {
    { &uiShader_frame01, "ui/frame01" },
    { &uiShader_frame02, "ui/frame02" },
    { NULL, NULL }
};

static menuItem_t skillItems[6] = {
    { 100, 100, 320, 125, 1, UI_SPSkillMenu_Event, 0, 0, "I CAN WIN", 8, fontBigGlow_120x120, 0x404040ff, 0xff7700ff },
    { 100, 101, 320, 165, 1, UI_SPSkillMenu_Event, 0, 0, "BRING IT ON", 8, fontBigGlow_120x120, 0x404040ff,
        0xff7700ff },
    { 100, 102, 320, 207, 1, UI_SPSkillMenu_Event, 0, 0, "HURT ME", 8, fontBigGlow_120x120, 0x404040ff, 0xff7700ff },
    { 100, 103, 320, 249, 1, UI_SPSkillMenu_Event, 0, 0, "HARDCORE", 8, fontBigGlow_120x120, 0x404040ff, 0xff7700ff },
    { 100, 104, 320, 291, 1, UI_SPSkillMenu_Event, 0, 0, "NIGHTMARE!", 8, fontBigGlow_120x120, 0x404040ff, 0xff7700ff },
    { 100, 105, 320, 355, 1, UI_SPSkillMenu_Event, 0, 0, "RETURN", 8, fontBigGlow_100x100, 0x404040ff, 0xff7700ff }
};

static menuItem_t *skillItemList[6] = {
    &skillItems[0], &skillItems[1], &skillItems[2], &skillItems[3], &skillItems[4], &skillItems[5]
};

static menu_t skillMenu = { 1, 6, skillItemList, NULL, UI_SPSkillMenu_Draw };

static int UI_SPSkillMenu_Event(void *ptr, int event)
{
    if (event != 100) {
        return 0;
    }

    switch (((menuItem_t *)ptr)->id) {
    case 100:
    case 101:
    case 102:
    case 103:
    case 104:
        Cvar_SetValue("g_spSkill", ((menuItem_t *)ptr)->id - 99);
        UI_SPLevelMenu();
        break;
    case 105:
        UI2_PopMenu(0, -1);
        break;
    }
    return -1;
}

static void UI_SPSkillMenu_Draw(void)
{
    int i;
    int y;

    UI2_DrawCircuitBackdrop();
    UI2_DrawPicNoClip(90, 118, 460, 273, 0xaf38, uiShader_white);

    RE_StretchPic(70, 96, 128, 64, 0, 0, 1, 1, -1, uiShader_frame01);
    RE_StretchPic(442, 96, 128, 64, 1, 0, 0, 1, -1, uiShader_frame01);
    y = 160;
    for (i = 0; i < 7; i++) {
        RE_StretchPic(70, y, 32, 32, 0, 0, 1, 1, -1, uiShader_frame02);
        RE_StretchPic(538, y, 32, 32, 1, 0, 0, 1, -1, uiShader_frame02);
        y += 27;
    }
    RE_StretchPic(70, y, 128, 64, 0, 1, 1, 0, -1, uiShader_frame01);
    RE_StretchPic(442, y, 128, 64, 1, 1, 0, 0, -1, uiShader_frame01);

    UI2_DrawTitle("SELECT SKILL");
    UI2_DrawMenu(&skillMenu);
}

void UI_SPSkillMenu(void)
{
    UI2_RegisterShaders(skillShaders);
    UI2_PushMenu(&skillMenu, 0);
    skillMenu.cursor = g_spSkill->integer - 1;
}
