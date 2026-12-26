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

extern int g_8c525c4c;
extern int g_8c525c50;
extern int g_8c525aa0;
extern char g_8c10d618[];
extern char g_8c10d5c8[];
extern cvar_t *g_8c3169b0;

void Cvar_SetValue(const char *var_name, float value);
void fn_8c09e6f2(void);
void fn_8c0ae69c(int a, int b);
void fn_8c0b6728(void);
void fn_8c0af2bc(int x, int y, int w, int h, int a, int b);
void fn_8c07c7ec(float x, float y, float w, float h, float s1, float t1, float s2, float t2, int color, int shader);
void fn_8c0adee0(const char *title);
void fn_8c0adf18(menu_t *menu);
void fn_8c0ae940(shaderDef_t *defs);
void fn_8c0ae7a0(menu_t *menu, int a);

static int UI_SPSkillMenu_Event(void *ptr, int event);
static void UI_SPSkillMenu_Draw(void);

static shaderDef_t skillShaders[] = {
    { &g_8c525c4c, "ui/frame01" },
    { &g_8c525c50, "ui/frame02" },
    { NULL, NULL }
};

static menuItem_t skillItems[6] = {
    { 100, 100, 320, 125, 1, UI_SPSkillMenu_Event, 0, 0, "I CAN WIN", 8, g_8c10d618, 0x404040ff, 0xff7700ff },
    { 100, 101, 320, 165, 1, UI_SPSkillMenu_Event, 0, 0, "BRING IT ON", 8, g_8c10d618, 0x404040ff, 0xff7700ff },
    { 100, 102, 320, 207, 1, UI_SPSkillMenu_Event, 0, 0, "HURT ME", 8, g_8c10d618, 0x404040ff, 0xff7700ff },
    { 100, 103, 320, 249, 1, UI_SPSkillMenu_Event, 0, 0, "HARDCORE", 8, g_8c10d618, 0x404040ff, 0xff7700ff },
    { 100, 104, 320, 291, 1, UI_SPSkillMenu_Event, 0, 0, "NIGHTMARE!", 8, g_8c10d618, 0x404040ff, 0xff7700ff },
    { 100, 105, 320, 355, 1, UI_SPSkillMenu_Event, 0, 0, "RETURN", 8, g_8c10d5c8, 0x404040ff, 0xff7700ff }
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
        fn_8c09e6f2();
        break;
    case 105:
        fn_8c0ae69c(0, -1);
        break;
    }
    return -1;
}

static void UI_SPSkillMenu_Draw(void)
{
    int i;
    int y;

    fn_8c0b6728();
    fn_8c0af2bc(90, 118, 460, 273, 0xaf38, g_8c525aa0);

    fn_8c07c7ec(70, 96, 128, 64, 0, 0, 1, 1, -1, g_8c525c4c);
    fn_8c07c7ec(442, 96, 128, 64, 1, 0, 0, 1, -1, g_8c525c4c);
    y = 160;
    for (i = 0; i < 7; i++) {
        fn_8c07c7ec(70, y, 32, 32, 0, 0, 1, 1, -1, g_8c525c50);
        fn_8c07c7ec(538, y, 32, 32, 1, 0, 0, 1, -1, g_8c525c50);
        y += 27;
    }
    fn_8c07c7ec(70, y, 128, 64, 0, 1, 1, 0, -1, g_8c525c4c);
    fn_8c07c7ec(442, y, 128, 64, 1, 1, 0, 0, -1, g_8c525c4c);

    fn_8c0adee0("SELECT SKILL");
    fn_8c0adf18(&skillMenu);
}

void fn_8c09d02a(void)
{
    fn_8c0ae940(skillShaders);
    fn_8c0ae7a0(&skillMenu, 0);
    skillMenu.cursor = g_8c3169b0->integer - 1;
}
