/* ui_cheats.c; the DC cheats panel, which slides in over the pause screen and toggles dmflags bits. */
#ifdef __GNUC__
/* Host build only: cheatsMenu omits its trailing fields, which C sets to zero. */
#pragma GCC diagnostic ignored "-Wmissing-field-initializers"
#endif
#define NULL ((void *)0)

typedef struct {
    char pad[32];
    int integer;
} cvar_t;

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *item, int key);
    int (*toggle)(void *m, void *item, int a, int key);
    void (*draw)(void *item, int focus);
} item_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(void *m, int key);
    int unknown24;
    int cursor;
    int unknown32[2];
    int depth;
} menu_t;

typedef struct {
    int unknown0;
} font_t;

typedef struct {
    char pad0[12];
    char servername[148];
    int realtime;
} clientStatic_t;

extern cvar_t *cl_paused;
extern cvar_t *g_dmflags;
extern cvar_t *cl_cheats;
extern clientStatic_t cls;
extern menu_t *menuStack[];
extern int uiShader_white;
extern int uiSound_move;
extern font_t fontFixed_100x100;
extern font_t fontFixed_120x120;
extern font_t fontFixed_100x140;

void Cvar_SetValue(const char *name, float value);
void UI2_PlaySound(int sound);
void UI2_DrawPicGradientH(int x, int y, int w, int h, int color1, int color2, int shader);
void UI2_PopMenu(int a, int b);
void ListMenu_Pop(void);
void ListMenu_Push(int a);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawMenu(menu_t *m);
void UI2_DrawPopupFrame(int x, int y, int w, int h, char *text);
int UI2_DefaultKey(menu_t *m, void *item, int key);
void UI2_PushMenu(menu_t *m, int a);
void UI2_SetCursorToId(menu_t *m, int id);
int UI2_MoveCursor(menu_t *m, int id);

static int Cheats_Toggle(void *m, void *item, int a, int key);
static void Cheats_DrawItem(item_t *item, int focus);
static void Cheats_DrawDone(void *item, int focus);
static int Cheats_ItemKey(item_t *item, int key);
static void Cheats_Draw(void);
static int Cheats_Key(void *item, int key);

static int cheatsSlideTime;
static int cheatsSlideX;

static item_t cheatsArmorItem = { 105, 100, 320, 165, 0, (int (*)(void *, int))Cheats_ItemKey, Cheats_Toggle,
    (void (*)(void *, int))Cheats_DrawItem };
static item_t cheatsWeaponsItem = { 105, 101, 320, 190, 0, (int (*)(void *, int))Cheats_ItemKey, Cheats_Toggle,
    (void (*)(void *, int))Cheats_DrawItem };
static item_t cheatsHealthItem = { 105, 102, 320, 215, 0, (int (*)(void *, int))Cheats_ItemKey, Cheats_Toggle,
    (void (*)(void *, int))Cheats_DrawItem };
static item_t cheatsPowerupsItem = { 105, 103, 320, 240, 0, (int (*)(void *, int))Cheats_ItemKey, Cheats_Toggle,
    (void (*)(void *, int))Cheats_DrawItem };
static item_t cheatsAmmoItem = { 105, 104, 320, 265, 0, (int (*)(void *, int))Cheats_ItemKey, Cheats_Toggle,
    (void (*)(void *, int))Cheats_DrawItem };
static item_t cheatsDoneItem = { 105, 105, 320, 310, 0, (int (*)(void *, int))Cheats_ItemKey, NULL, Cheats_DrawDone };
static void *cheatsItems[] = { &cheatsArmorItem, &cheatsWeaponsItem, &cheatsHealthItem, &cheatsPowerupsItem,
    &cheatsAmmoItem, &cheatsDoneItem };
static menu_t cheatsMenu = { 1, 6, cheatsItems, NULL, Cheats_Draw, Cheats_Key };

void Cheats_Close(void)
{
    ListMenu_Pop();
    cheatsSlideTime = -cls.realtime;
}

static int Cheats_Toggle(void *m, void *item, int a, int key)
{
    int bit;
    int ret;
    int flags;

    (void)a;
    (void)m;
    flags = g_dmflags->integer;
    ret = 0;
    if (item == &cheatsArmorItem) {
        bit = 0x10000;
    } else if (item == &cheatsWeaponsItem) {
        bit = 0x40000;
    } else if (item == &cheatsHealthItem) {
        bit = 0x20000;
    } else if (item == &cheatsPowerupsItem) {
        bit = 0x80000;
    } else if (item == &cheatsAmmoItem) {
        bit = 0x100000;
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
        Cvar_SetValue("dmflags", flags ^ bit);
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void Cheats_DrawItem(item_t *item, int focus)
{
    int x;
    int y;
    char *label;
    int on;
    unsigned int color;
    int style;

    x = item->x + cheatsSlideX;
    y = item->y;
    if (item->flags & 4) {
        label = "LOCKED:";
        on = 0;
    } else if (item == &cheatsArmorItem) {
        label = "ARMOR:";
        on = g_dmflags->integer & 0x10000;
    } else if (item == &cheatsWeaponsItem) {
        label = "WEAPONS:";
        on = g_dmflags->integer & 0x40000;
    } else if (item == &cheatsHealthItem) {
        label = "HEALTH:";
        on = g_dmflags->integer & 0x20000;
    } else if (item == &cheatsPowerupsItem) {
        label = "POWERUPS:";
        on = g_dmflags->integer & 0x80000;
    } else if (item == &cheatsAmmoItem) {
        label = "AMMO:";
        on = g_dmflags->integer & 0x100000;
    } else {
        return;
    }
    if (focus) {
        UI2_DrawPicGradientH(x - 210, y + 2, 120, 21, 0xff770000, 0xff770050, uiShader_white);
        UI2_DrawPicGradientH(x - 90, y + 2, 100, 21, 0xff770050, 0xff770000, uiShader_white);
        color = 0xff7700ff;
        style = 20;
    } else {
        color = 0x707070ff;
        style = 4;
    }
    UI2_DrawString(x - 10, y + 4, &fontFixed_100x100, color, style, label);
    if (!on) {
        UI2_DrawString(x + 14, y + 4, &fontFixed_100x100, 0xffffffff, 2, "\x8d");
        UI2_DrawString(x + 34, y + 4, &fontFixed_100x100, color, 2, "OFF");
    } else {
        UI2_DrawString(x + 14, y + 4, &fontFixed_100x100, 0xffffffff, 2, "\x8c");
        UI2_DrawString(x + 34, y + 4, &fontFixed_100x100, color, 2, "ON");
    }
    if (focus) {
        UI2_DrawString(x - 10, y + 3, &fontFixed_120x120, 0xff7700ff, 18, "\x02    \x03");
    }
}

static void Cheats_DrawDone(void *item, int focus)
{
    int x;
    int y;
    unsigned int color;
    int style;

    (void)item;
    x = cheatsDoneItem.x + cheatsSlideX;
    y = cheatsDoneItem.y;
    if (focus) {
        color = 0xc05900ff;
        style = 24;
    } else {
        color = 0x202020ff;
        style = 8;
    }
    UI2_DrawString(x, y, &fontFixed_100x140, color, style, "\x08\t\t\t\t\t\t\n");
    UI2_DrawString(x, y, &fontFixed_100x140, 0xc0c0c0ff, 8, "\x05\x06\x06\x06\x06\x06\x06\x07");
    UI2_DrawString(x, y + 2, &fontFixed_100x100, 0xc0c0c0ff, 8, "DONE");
}

static int Cheats_ItemKey(item_t *item, int key)
{
    int ret;

    ret = 0;
    switch (item->id) {
    case 105:
        if (key == 100) {
            Cheats_Close();
            ret = -1;
        } else if (key == 103 || key == 104) {
            ret = -1;
        }
        break;
    }
    return ret;
}

static void Cheats_Draw(void)
{
    float t;

    menuStack[cheatsMenu.depth - 1]->draw();
    if (cheatsSlideTime > 0) {
        t = (cls.realtime - cheatsSlideTime) * 0.003f;
        if (t > 1.0f) {
            t = 1.0f;
            cheatsSlideTime = 0;
        }
    } else if (cheatsSlideTime < 0) {
        t = 1 - (cls.realtime + cheatsSlideTime) * 0.003f;
        if (t < 0) {
            cheatsSlideTime = 0;
            UI2_PopMenu(1, -1);
            return;
        }
    } else {
        t = 1.0f;
    }
    cheatsSlideX = 560 - t * 560;
    UI2_DrawPopupFrame(cheatsSlideX + 90, 155, 460, 170, "CHEATS!");
    UI2_DrawMenu(&cheatsMenu);
}

static int Cheats_Key(void *item, int key)
{
    if (cheatsSlideTime) {
        return 0;
    }
    switch (key) {
    case 204:
        if (!cl_paused->integer) {
            break;
        }
        /* fall through */
    case 207:
    case 192:
    case 27:
        Cheats_Close();
        return 0;
    }
    return UI2_DefaultKey(&cheatsMenu, item, key);
}

void Cheats_Open(void)
{
    cheatsArmorItem.flags = (cl_cheats->integer & 1) ? 0 : 4;
    cheatsWeaponsItem.flags = (cl_cheats->integer & 2) ? 0 : 4;
    cheatsHealthItem.flags = (cl_cheats->integer & 4) ? 0 : 4;
    cheatsPowerupsItem.flags = (cl_cheats->integer & 8) ? 0 : 4;
    cheatsAmmoItem.flags = (cl_cheats->integer & 16) ? 0 : 4;
    ListMenu_Push(0);
    cheatsSlideTime = cls.realtime;
    UI2_PushMenu(&cheatsMenu, 0);
    UI2_SetCursorToId(&cheatsMenu, 105);
    UI2_MoveCursor(&cheatsMenu, 102);
}
