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
    int min;
    int max;
    int step;
    int unknown12;
    int cur;
} optdata_t;

typedef struct {
    char *name;
    char *label;
    int type;
    optdata_t *data;
} option_t;

typedef struct {
    char *info;
    int unknown4;
    int unknown8;
} arena_t;

extern clientStatic_t cls;
extern int startServerSelected;
extern arena_t startServerArenas[];
extern int uiShader_white;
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
extern int uiShader_setup_bar;
extern int uiShader_setup_thumb;
extern int uiShader_bracket1_layer;
extern int uiShader_bracket2_layer;
extern int uiSound_in;
extern int uiSound_move;
extern int uiSound_buzz;
extern int uiShader_bracket1;
extern int uiShader_bracket2;
extern font_t fontProp_59x44;
extern font_t fontProp_67x70;
extern font_t fontFixed_100x100;
extern font_t fontFixed_120x120;
extern font_t fontFixed_100x140;

float Cvar_VariableValue(const char *name);
void Cvar_SetValue(const char *name, float value);
void Cvar_Reset(const char *name);
char *va(char *format, ...);
char *Info_ValueForKey(const char *s, const char *key);
double sin(double x);
float Com_Clamp(float min, float max, float value);
void UI2_PlaySound(int sound);
void StartServer_Fight(void);
void UI2_PopMenu(int a, int b);
unsigned int UI2_LerpColor(unsigned int from, unsigned int to, float frac);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
void UI2_DrawPicGradientH(int x, int y, int w, int h, int color1, int color2, int shader);
void UI2_DrawBracketBox(int x, int y, int w, int h, int a, int b);
void UI2_DrawString(int x, int y, font_t *font, int color, int style, char *text);
void UI2_SetClipRect(int x, int y, int w, int h);
void UI2_DrawCharacterBackdrop(void);
void UI2_DrawBracketFrame(int a, int b, int c, int d, int e, int f, char *text);
void UI2_DrawTitle(char *title);
void UI2_DrawMenu(menu_t *m);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_PushMenu(menu_t *m, int a);

static item_t arenaOptsListItem;
static item_t arenaOptsResetItem;
static button_t arenaOptsLeftBackButton;
static button_t arenaOptsFightButton;
static button_t arenaOptsRightBackButton;
static menu_t arenaOptsMenu;
static option_t arenaOptsTable[10];

static int arenaOptsSelected;
static int arenaOptsTop;
static int arenaOptsScroll;

static void ArenaOpts_LoadCvars(void)
{
    int i;
    option_t *o;

    for (i = 0, o = arenaOptsTable; i < 10; i++, o++) {
        o->data->cur = Com_Clamp(o->data->min, o->data->max, Cvar_VariableValue(o->name));
    }
}

static void ArenaOpts_SaveCvars(void)
{
    int i;
    option_t *o;

    for (i = 0, o = arenaOptsTable; i < 10; i++, o++) {
        Cvar_SetValue(o->name, o->data->cur);
    }
}

static void ArenaOpts_ResetCvars(void)
{
    int i;
    option_t *o;

    for (i = 0, o = arenaOptsTable; i < 10; i++, o++) {
        Cvar_Reset(o->name);
    }
    ArenaOpts_LoadCvars();
}

static int ArenaOpts_Event(item_t *item, int key)
{
    int next;

    next = 0;
    switch (item->id) {
    case 101:
        if (key == 101) {
            next = 105;
        } else if (key == 102) {
            next = 102;
        }
        break;
    case 102:
        if (key == 101) {
            arenaOptsSelected = arenaOptsTop + 5;
            next = 101;
        } else if (key == 102) {
            next = 105;
        } else if (key == 100) {
            UI2_PlaySound(uiSound_move);
            ArenaOpts_ResetCvars();
            next = -1;
        } else {
            next = -1;
        }
        break;
    case 105:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            arenaOptsSelected = arenaOptsTop;
            next = 101;
        } else if (key == 103) {
            next = 103;
        } else if (key == 104) {
            next = 104;
        } else if (key == 100) {
            ArenaOpts_SaveCvars();
            UI2_PlaySound(uiSound_in);
            StartServer_Fight();
            next = -1;
        }
        break;
    case 103:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            arenaOptsSelected = arenaOptsTop;
            next = 101;
        } else if (key == 103) {
            next = 104;
        } else if (key == 104) {
            next = 105;
        } else if (key == 100) {
            UI2_PopMenu(0, -1);
            next = -1;
        }
        break;
    case 104:
        if (key == 101) {
            next = 102;
        } else if (key == 102) {
            arenaOptsSelected = arenaOptsTop;
            next = 101;
        } else if (key == 103) {
            next = 105;
        } else if (key == 104) {
            next = 103;
        } else if (key == 100) {
            UI2_PopMenu(0, -1);
            next = -1;
        }
        break;
    }
    return next;
}

static void ArenaOpts_StepSlider(option_t *o, int dir)
{
    optdata_t *d;

    d = o->data;
    if (dir > 0) {
        if (d->cur < d->max) {
            d->cur += d->step;
            if (d->cur > d->max) {
                d->cur = d->max;
            }
            UI2_PlaySound(uiSound_move);
        } else {
            UI2_PlaySound(uiSound_buzz);
        }
    } else if (dir < 0) {
        if (d->cur > d->min) {
            d->cur -= d->step;
            if (d->cur < d->min) {
                d->cur = d->min;
            }
            UI2_PlaySound(uiSound_move);
        } else {
            UI2_PlaySound(uiSound_buzz);
        }
    }
}

static void ArenaOpts_StepNumber(option_t *o, int dir)
{
    optdata_t *d;

    d = o->data;
    if (dir > 0) {
        if (d->cur == d->max) {
            d->cur = d->min;
        } else {
            d->cur += d->step;
            d->cur = d->cur / d->step * d->step;
            if (d->cur > d->max) {
                d->cur = d->max;
            }
        }
        UI2_PlaySound(uiSound_move);
    } else if (dir < 0) {
        if (d->cur == d->min) {
            d->cur = d->max;
        } else {
            d->cur -= d->step;
            d->cur = d->cur / d->step * d->step;
            if (d->cur < d->min) {
                d->cur = d->min;
            }
        }
        UI2_PlaySound(uiSound_move);
    }
}

static void ArenaOpts_ToggleOption(option_t *o)
{
    optdata_t *d;

    d = o->data;
    if (d->cur == d->min) {
        d->cur = d->max;
    } else if (d->cur == d->max) {
        d->cur = d->min;
    }
    UI2_PlaySound(uiSound_move);
}

static void ArenaOpts_DrawSlider(int x, int y, int focus, float frac)
{
    int color;

    (void)focus;
    color = UI2_LerpColor(0xff000020, 0x00ff0070, frac);
    UI2_DrawPic(x + 10, y + 3, 165, 12, color, uiShader_white);
    UI2_DrawPic(x, y, 185, 18, -1, uiShader_setup_bar);
    UI2_DrawPic(x + 20 + frac * 138, y - 2, 9, 20, -1, uiShader_setup_thumb);
}

static void ArenaOpts_DrawNumber(int x, int y, int value, int focus)
{
    int color;

    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    UI2_DrawBracketBox(x, y - 3, 30, 24, 115, 0x20b0);
    UI2_DrawString(x + 58, y - 2, &fontFixed_120x120, color, 8, va("%d", value));
}

static void ArenaOpts_DrawOnOff(int x, int y, int on, int focus)
{
    int color;

    if (focus) {
        color = 0xff7700ff;
    } else {
        color = 0x707070ff;
    }
    if (!on) {
        UI2_DrawString(x, y, &fontFixed_100x100, -1, 2, "\x8d");
        UI2_DrawString(x + 20, y, &fontFixed_100x100, color, 2, "OFF");
    } else {
        UI2_DrawString(x, y, &fontFixed_100x100, -1, 2, "\x8c");
        UI2_DrawString(x + 20, y, &fontFixed_100x100, color, 2, "ON");
    }
}

static int ArenaOpts_ListKey(void *m, item_t *item, int down, int key)
{
    option_t *o;
    int ret;
    int n;

    (void)m;
    (void)item;
    (void)down;
    if (arenaOptsScroll) {
        return 1;
    }
    ret = 0;
    switch (key) {
    case 208:
    case 183:
    case 200:
    case 131:
    case 166:
    case 212:
        if (arenaOptsSelected > 0) {
            arenaOptsSelected--;
            UI2_PlaySound(uiSound_move);
            if (arenaOptsTop > arenaOptsSelected) {
                arenaOptsTop = arenaOptsSelected;
                arenaOptsScroll = -28;
            }
            ret = 1;
        } else {
            break;
        }
        break;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
        if (arenaOptsSelected < 9) {
            arenaOptsSelected++;
            UI2_PlaySound(uiSound_move);
            n = arenaOptsSelected - 5;
            if (arenaOptsTop < n) {
                arenaOptsTop = n;
                arenaOptsScroll = 28;
            }
            ret = 1;
        } else {
            break;
        }
        break;
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        o = &arenaOptsTable[arenaOptsSelected];
        if (o->type == 2) {
            ArenaOpts_StepSlider(o, -1);
            ret = 1;
        } else if (o->type == 3) {
            ArenaOpts_StepNumber(o, -1);
            ret = 1;
        } else if (o->type == 0 || o->type == 1) {
            ArenaOpts_ToggleOption(o);
            ret = 1;
        }
        break;
    case 207:
    case 211:
    case 191:
    case 13:
    case 186:
    case 203:
    case 134:
    case 170:
        o = &arenaOptsTable[arenaOptsSelected];
        if (o->type == 2) {
            ArenaOpts_StepSlider(o, 1);
            ret = 1;
        } else if (o->type == 3) {
            ArenaOpts_StepNumber(o, 1);
            ret = 1;
        } else if (o->type == 0 || o->type == 1) {
            ArenaOpts_ToggleOption(o);
            ret = 1;
        }
        break;
    }
    return ret;
}

static void ArenaOpts_DrawList(item_t *item, int focus)
{
    int i;
    int idx;
    int color;
    int style;
    int sel;
    float fy;
    float frac;
    option_t *o;

    UI2_DrawString(320, 115, &fontProp_67x70, 0x7080d0ff, 9,
        Info_ValueForKey(startServerArenas[startServerSelected].info, "longname"));

    if (arenaOptsTop) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(100, 149, 220, 4, color & ~0xff, color, uiShader_white);
    UI2_DrawPicGradientH(320, 149, 220, 4, color, color & ~0xff, uiShader_white);
    if (arenaOptsTop + 6 < 10) {
        color = 0x7080d0ff;
    } else {
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(100, 326, 220, 4, color & ~0xff, color, uiShader_white);
    UI2_DrawPicGradientH(320, 326, 220, 4, color, color & ~0xff, uiShader_white);

    if (arenaOptsScroll > 0) {
        arenaOptsScroll -= cls.frametime * 0.09999999f;
        if (arenaOptsScroll < 0) {
            arenaOptsScroll = 0;
        }
    } else if (arenaOptsScroll < 0) {
        arenaOptsScroll += cls.frametime * 0.09999999f;
        if (arenaOptsScroll > 0) {
            arenaOptsScroll = 0;
        }
    }
    if (arenaOptsScroll) {
        UI2_SetClipRect(0, 155, 640, 170);
    }

    fy = item->y + arenaOptsScroll - 28;
    for (i = -1; i < 7; i++, fy += 28) {
        if (!arenaOptsScroll && (i < 0 || i > 5)) {
            continue;
        }
        idx = arenaOptsTop + i;
        if (idx >= 10) {
            break;
        }
        if (idx < 0) {
            continue;
        }
        if (idx == arenaOptsSelected && !arenaOptsScroll && focus) {
            color = 0xff7700ff;
            style = 16;
            sel = 1;
            UI2_DrawPicGradientH(40, fy - 2, 200, 21, 0xff770000, 0xff770050, uiShader_white);
            UI2_DrawPicGradientH(240, fy - 2, 100, 21, 0xff770050, 0xff770000, uiShader_white);
        } else {
            color = 0x707070ff;
            style = 0;
            sel = 0;
        }

        o = &arenaOptsTable[idx];
        UI2_DrawString(305, fy, &fontFixed_100x100, color, style | 4, o->label);
        UI2_DrawString(320, fy, &fontFixed_100x100, color, style | 8, "=");
        switch (o->type) {
        case 0:
            ArenaOpts_DrawOnOff(340, fy, o->data->cur == o->data->max, sel);
            break;
        case 1:
            ArenaOpts_DrawOnOff(340, fy, o->data->cur == o->data->min, sel);
            break;

        case 2:
            frac = (float)(o->data->cur - o->data->min) / (float)(o->data->max - o->data->min);
            ArenaOpts_DrawSlider(340, fy, sel, frac);

            break;
        case 3:
            ArenaOpts_DrawNumber(340, fy, o->data->cur, sel);
            break;
        }
    }
    if (arenaOptsScroll) {
        UI2_SetClipRect(0, 0, 0, 0);
    }
}

static void ArenaOpts_DrawButton(item_t *item, int focus)
{
    button_t *b = (button_t *)item;
    int color;
    int style;

    if (focus) {
        color = UI2_LerpColor(0x808080ff, -1, 0.5f + 0.5f * sin(cls.realtime * 0.013333333f));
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
    if (b == &arenaOptsLeftBackButton) {
        UI2_DrawString(b->generic.x + 84, b->generic.y + 30, &fontProp_59x44, color, style, "BACK");
    } else if (b == &arenaOptsRightBackButton) {
        UI2_DrawString(b->generic.x + 96, b->generic.y + 30, &fontProp_59x44, color, style, "BACK");
    } else {
        UI2_DrawString(b->generic.x + 76, b->generic.y + 30, &fontProp_59x44, color, style, "FIGHT");
    }
}

static void ArenaOpts_DrawReset(item_t *item, int focus)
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
    UI2_DrawString(320, arenaOptsResetItem.y, &fontFixed_100x140, color, style, "\x08\t\t\t\t\t\t\n");
    UI2_DrawString(320, arenaOptsResetItem.y, &fontFixed_100x140, 0xc0c0c0ff, 8, "\x05\x06\x06\x06\x06\x06\x06\x07");
    UI2_DrawString(320, arenaOptsResetItem.y + 2, &fontFixed_100x100, 0xc0c0c0ff, 8, "RESET");
}

static void ArenaOpts_Draw(void)
{
    UI2_DrawCharacterBackdrop();
    UI2_DrawBracketFrame(15, 90, 89, 360, 610, 0xaf38, NULL);
    UI2_DrawTitle("ARENA OPTIONS");
    UI2_DrawMenu(&arenaOptsMenu);
}

static void ArenaOpts_KeyHook(void *m, int key)
{
    (void)m;
    if (key == 200) {
        ArenaOpts_SaveCvars();
    }
}

static shaderinfo_t arenaOptsShaders[] = {
    { &uiShader_back_layer02, "ui/back_layer02" },
    { &uiShader_back_layer03, "ui/back_layer03" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_button3_left0, "button3_left0" },
    { &uiShader_button3_left1, "button3_left1" },
    { &uiShader_button3_right0, "button3_right0" },
    { &uiShader_button3_right1, "button3_right1" },
    { &uiShader_button3_center0, "button3_center0" },
    { &uiShader_button3_center1, "button3_center1" },
    { &uiShader_setup_bar, "ui/setup/bar" },
    { &uiShader_setup_thumb, "ui/setup/thumb" },
    { &uiShader_bracket1, "bracket1" },
    { &uiShader_bracket2, "bracket2" },
    { &uiShader_bracket1_layer, "ui/bracket1_layer" },
    { &uiShader_bracket2_layer, "ui/bracket2_layer" },
    { NULL, NULL }
};

static item_t arenaOptsListItem = { 105, 101, 0, 160, 0, (int (*)(void *, int))ArenaOpts_Event, (int (*)(void *,
    void *, int, int))ArenaOpts_ListKey, (void (*)(void *, int))ArenaOpts_DrawList };
static item_t arenaOptsResetItem = { 105, 102, 0, 345, 0, (int (*)(void *, int))ArenaOpts_Event, 0, (void (*)(void *,
    int))ArenaOpts_DrawReset };
static button_t arenaOptsLeftBackButton = { { 104, 103, 90, 375, 1, (int (*)(void *, int))ArenaOpts_Event, 0,
    (void (*)(void *, int))ArenaOpts_DrawButton }, 171, 72, &uiShader_button3_left0, &uiShader_button3_left1 };
static button_t arenaOptsFightButton = { { 104, 105, 246, 370, 1, (int (*)(void *, int))ArenaOpts_Event, 0,
    (void (*)(void *, int))ArenaOpts_DrawButton }, 147, 78, &uiShader_button3_center0, &uiShader_button3_center1 };
static button_t arenaOptsRightBackButton = { { 104, 104, 379, 375, 1, (int (*)(void *, int))ArenaOpts_Event, 0,
    (void (*)(void *, int))ArenaOpts_DrawButton }, 171, 72, &uiShader_button3_right0, &uiShader_button3_right1 };
static void *arenaOptsItems[6] = { &arenaOptsListItem, &arenaOptsResetItem, &arenaOptsLeftBackButton,
    &arenaOptsFightButton, &arenaOptsRightBackButton };
static menu_t arenaOptsMenu = { 1, 5, arenaOptsItems, 0, ArenaOpts_Draw, 0, ArenaOpts_KeyHook, 0, { 0, 0 }, 0 };

static optdata_t arenaOptsFriendlyFire = { 0, 1, 1, 0, 0 };
static optdata_t arenaOptsSpeed = { 100, 500, 20, 0, 0 };
static optdata_t arenaOptsGravity = { 100, 800, 20, 0, 0 };
static optdata_t arenaOptsKnockback = { 0, 2000, 100, 0, 0 };
static optdata_t arenaOptsQuadFactor = { 1, 5, 1, 0, 0 };
static optdata_t arenaOptsWeaponRespawn = { 1, 60, 5, 0, 0 };
static optdata_t arenaOptsForceRespawn = { 1, 60, 5, 0, 0 };
static optdata_t arenaOptsBlood = { 0, 1, 1, 0, 0 };
static optdata_t arenaOptsWarmup = { 0, 120, 10, 0, 0 };
static optdata_t arenaOptsCycleMap = { 0, 1, 1, 0, 0 };

static option_t arenaOptsTable[10] = {
    { "com_blood", "BLOOD", 0, &arenaOptsBlood },
    { "sv_cyclemap", "CYCLE ARENA", 0, &arenaOptsCycleMap },
    { "g_friendlyfire", "FRIENDLY FIRE", 0, &arenaOptsFriendlyFire },
    { "g_warmup", "WARMUP TIME", 3, &arenaOptsWarmup },
    { "g_weaponrespawn", "WEAPON RESPAWN", 3, &arenaOptsWeaponRespawn },
    { "g_forcerespawn", "PLAYER RESPAWN", 3, &arenaOptsForceRespawn },
    { "g_speed", "SPEED", 2, &arenaOptsSpeed },
    { "g_gravity", "GRAVITY", 2, &arenaOptsGravity },
    { "g_knockback", "KNOCKBACK", 2, &arenaOptsKnockback },
    { "g_quadfactor", "QUAD FACTOR", 2, &arenaOptsQuadFactor }
};

void UI_ArenaOptsMenu(void)
{
    UI2_RegisterShaders(arenaOptsShaders);
    ArenaOpts_LoadCvars();
    arenaOptsSelected = 0;
    arenaOptsTop = 0;
    arenaOptsScroll = 0;
    UI2_PushMenu(&arenaOptsMenu, 0);
}
