/* ui_controls.c; the DC controls setup menu: binds, toggles and sliders in five groups, with presets.
   The dead if (0) blocks are inferred; the match needs them. */
#ifdef __GNUC__
/* Host build only: some DC library prototypes differ from GCC's built-ins. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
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
    int (*key)(void *a, int b, int c, int key);
    void (*draw)(void *item, int focus);
} menuitem_t;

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
    int unknown24;
    int cursor;
    int unknown32[2];
    int depth;
} menu_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int unknown0;
} font_t;

typedef struct {
    char *name;
    float min;
    float max;
    float value;
} cvarrec_t;

typedef struct {
    char *name;
    int id;
    int key1;
    int key2;
} bindrec_t;

typedef struct {
    char *label;
    int type;
    void *rec;
} item_t;

typedef struct {
    char *name;
    int key;
} keyname_t;

typedef struct {
    int key1;
    int key2;
    float value;
    int type;
    void *rec;
} preset_t;

#define CV(p) ((cvarrec_t *)(p)->rec)
#define BD(p) ((bindrec_t *)(p)->rec)

extern cvar_t *cl_paused;
typedef struct {
    char pad0[156];
    int frametime;
    int realtime;
} clientStatic_t;

extern clientStatic_t cls;
extern int uiShader_white;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_back_layer02;
extern int uiShader_back_layer03;
extern int uiShader_setup_bar;
extern int uiShader_setup_thumb;
extern int uiShader_setup_preset_sel;
extern int uiSound_move;
extern int uiSound_out;
extern int uiSound_buzz;
extern int uiKeyDown;
extern menu_t *menuStack[];
extern font_t fontProp_81x60;
extern font_t fontFixed_100x100;
extern font_t fontFixed_100x140;
extern font_t fontFixed_200x200;
extern font_t fontFixed_150x150;

char *va(char *format, ...);
int sprintf(char *s, const char *format, ...);
int strlen(const char *s);
float Cvar_VariableValue(const char *name);
void Cvar_SetValue(const char *name, float value);
float Com_Clamp(float min, float max, float value);
int FS_ReadFile(const char *name, void **buf);
int FS_FreeFile(void *buf);
void Com_Error(int level, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
char *COM_Parse(char **p);
void Q_strncpyz(char *dest, const char *src, int size);
int Q_stricmp(const char *a, const char *b);
double atof(const char *s);
int Key_StringToKeynum(char *name);
void Key_SetBinding(int local, int key, int id);
int Key_GetBinding(int local, int key);
void UI2_PlaySound(int sfx);
void UI2_InitHelpBox(helpbox_t *box);
void UI2_DrawHelpBox(helpbox_t *box);
int UI2_LerpColor(int from, int to, float frac);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
void UI2_DrawPicGradientH(int x, int y, int w, int h, int c1, int c2, int shader);
void UI2_DrawRect(int x, int y, int w, int h, int color);
void UI2_SetClipRect(int x, int y, int w, int h);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawWeaponBackdrop(void);
void UI2_DrawTitle(char *title);
void UI2_DrawBracketFrame(int a, int b, int c, int d, int e, int f, char *text);
void UI2_DrawMenu(menu_t *m);
void UI2_DrawPopupFrame(int x, int y, int w, int h, char *text);
void UI2_PopMenu(int a, int b);
void ListMenu_Pop(void);
void ListMenu_Push(int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
void UI2_PushMenu(menu_t *m, int a);
void UI2_SetCursorToId(menu_t *m, int id);
int UI2_DefaultKey(menu_t *m, void *item, int key);

static int controlsGroupNum;
static int controlsItemCount;
static int controlsCursor;
static int controlsTopItem;
static float controlsScrollOffset;
static int controlsWaitingForKey;
static int controlsPresetNum;
static int controlsChanged;
static int controlsSlideTime;
static int controlsSlideX;
static int controlsClientNum;
static char controlsKeyNameBuf[8];

static shaderinfo_t controlsShaders[8];
static menuitem_t controlsPresetItem;
static menuitem_t controlsDoneItem;
static helpbox_t controlsHelpBox;
static menu_t controlsMenu;
static char *controlsHelpText[7];
static char *controlsGroupNames[5];
static item_t *controlsGroups[5];
static keyname_t controlsKeyNames[82];
static preset_t controlsPresetCustom[43];
static preset_t *controlsPresetTables[5];

void Controls_ApplyPreset(int n)
{
    int i;
    preset_t *table;

    table = controlsPresetTables[n];
    for (i = 0; ; i++) {
        if (!table[i].rec) {
            break;
        }
        switch (table[i].type) {
        case 2:
        case 3:
        case 1:
            CV(&table[i])->value = table[i].value;
            break;
        case 0:
            BD(&table[i])->key1 = table[i].key1;
            BD(&table[i])->key2 = table[i].key2;
            break;
        }
    }
    controlsChanged = 0;
}

void Controls_SaveCustomPreset(void)
{
    int i;
    preset_t *table;

    table = controlsPresetCustom;
    for (i = 0; ; i++) {
        if (!table[i].rec) {
            break;
        }
        switch (table[i].type) {
        case 2:
        case 3:
        case 1:
            table[i].value = CV(&table[i])->value;
            break;
        case 0:
            table[i].key1 = BD(&table[i])->key1;
            table[i].key2 = BD(&table[i])->key2;
            break;
        }
    }
}

void Controls_UpdateHelp(void)
{
    char *help;
    item_t *item;

    help = NULL;
    if (controlsWaitingForKey) {
        help = controlsHelpText[4];
    } else {
        item = &controlsGroups[controlsGroupNum][controlsCursor];
        if (item->type == 1) {
            help = controlsHelpText[2];
        } else if (item->type == 2 || item->type == 3) {
            help = controlsHelpText[1];
        } else if (item->type == 0) {
            help = controlsHelpText[3];
        }
    }
    if (help && controlsHelpBox.text != help) {
        controlsHelpBox.text = help;
        UI2_InitHelpBox(&controlsHelpBox);
    }
}

static void Controls_ClearBind(item_t *item)
{
    bindrec_t *b;

    b = item->rec;
    if (b->key1 == -1 && b->key2 == -1) {
        return;
    }
    if (b->key2 != -1) {
        b->key2 = -1;
    } else {
        b->key1 = -1;
    }
    UI2_PlaySound(uiSound_move);
    controlsChanged = 1;
    controlsPresetNum = 4;
}

static void Controls_AssignKey(int key)
{
    item_t *item;
    bindrec_t *b;
    item_t **group;
    item_t *it;

    switch (key) {
    case 208:
    case 209:
    case 210:
    case 211:
        return;
    case 27:
    case 204:
        controlsWaitingForKey = 0;
        Controls_UpdateHelp();
        UI2_PlaySound(uiSound_out);
        return;
    }
    item = &controlsGroups[controlsGroupNum][controlsCursor];
    b = item->rec;
    if (key >= 'A' && key <= 'Z') {
        key += 32;
    }
    if (b->key1 == -1) {
        b->key1 = key;
    } else if (b->key1 != key && b->key2 == -1) {
        b->key2 = key;
    } else if (b->key1 != key && b->key2 != key) {
        b->key1 = b->key2;
        b->key2 = key;
    }
    for (group = controlsGroups; group < &controlsGroups[5]; ) {
        for (it = *group++; ; it++) {
            if (!it->label) {
                break;
            }
            if (it == item) {
                continue;
            }
            switch (it->type) {
            case 0:
                b = it->rec;
                if (b->key2 == key) {
                    b->key2 = -1;
                }
                if (b->key1 == key) {
                    b->key1 = b->key2;
                    b->key2 = -1;
                }
                break;
            }
        }
    }
    controlsWaitingForKey = 0;
    Controls_UpdateHelp();
    UI2_PlaySound(uiSound_move);
    controlsChanged = 1;
    controlsPresetNum = 4;
}

static void Controls_AdjustSlider(item_t *item, int dir)
{
    cvarrec_t *c;
    float step;

    c = item->rec;
    step = (c->max - c->min) / 25.0f;
    if (dir > 0) {
        if (c->value < c->max) {
            c->value += step;
            if (c->value > c->max) {
                c->value = c->max;
            }
            UI2_PlaySound(uiSound_move);
        } else {
            UI2_PlaySound(uiSound_buzz);
        }
    } else if (dir < 0) {
        if (c->value > c->min) {
            c->value -= step;
            if (c->value < c->min) {
                c->value = c->min;
            }
            UI2_PlaySound(uiSound_move);
        } else {
            UI2_PlaySound(uiSound_buzz);
        }
    }
    controlsChanged = 1;
    controlsPresetNum = 4;
}

static void Controls_ToggleValue(item_t *item)
{
    cvarrec_t *c;

    c = item->rec;
    if (c->value == c->min) {
        c->value = c->max;
    } else if (c->value == c->max) {
        c->value = c->min;
    }
    UI2_PlaySound(uiSound_move);
    controlsChanged = 1;
    controlsPresetNum = 4;
}

static char *Controls_KeyName(int key)
{
    keyname_t *kn;

    if (key > 32 && key <= 127) {
        if (key >= 'a' && key <= 'z') {
            key -= 32;
        }
        controlsKeyNameBuf[0] = 'K';
        controlsKeyNameBuf[1] = key;
        controlsKeyNameBuf[2] = 0;
        return controlsKeyNameBuf;
    }
    for (kn = controlsKeyNames; kn->name; kn++) {
        if (key == kn->key) {
            return kn->name;
        }
    }
    return "K???";
}

static void Controls_DrawSlider(int x, int y, float frac)
{
    int color;

    color = UI2_LerpColor(0xff000020, 0x00ff0070, frac);
    UI2_DrawPic(x + 10, y + 3, 165, 12, color, uiShader_white);
    UI2_DrawPic(x, y, 185, 18, -1, uiShader_setup_bar);
    UI2_DrawPic(x + 20 + frac * 138, y - 2, 9, 20, -1, uiShader_setup_thumb);
}

static void Controls_DrawToggle(int x, int y, int on)
{
    if (!on) {
        UI2_DrawString(x, y, &fontFixed_100x100, -1, 2, "\215");
        UI2_DrawString(x + 20, y, &fontFixed_100x100, 0x707070ff, 2, "OFF");
    } else {
        UI2_DrawString(x, y, &fontFixed_100x100, -1, 2, "\214");
        UI2_DrawString(x + 20, y, &fontFixed_100x100, 0x707070ff, 2, "ON");
    }
}

static int Controls_DrawKey(int x, int y, int key, int blink)
{
    int w;
    char *name;
    unsigned int color;

    if (blink && controlsWaitingForKey && (cls.realtime / 150) & 1) {
        return 0;
    }
    if (key == -1) {
        UI2_DrawString(x, y, &fontFixed_100x100, 0x707070ff, 2, "???");
        return 0;
    }
    name = Controls_KeyName(key);
    switch (name[0]) {
    case 'K':
        w = strlen(name + 1);
        UI2_DrawPic(x - 4, y - 2, w * 16 + 8, 20, 0x404040ff, uiShader_white);
        UI2_DrawRect(x - 4, y - 2, w * 16 + 8, 20, 0xa0a0a0ff);
        UI2_DrawString(x, y - 1, &fontFixed_100x100, 0xa0a0a0ff, 2, name + 1);
        x += w * 16;
        break;
    case 'J':
        switch ((unsigned char)name[1]) {
        case 19:
            color = 0x9c0c0cff;
            break;
        case 20:
            color = 0x3d4a85ff;
            break;
        case 18:
            color = 0xa49243ff;
            break;
        case 17:
            color = 0x3cb317ff;
            break;
        case 149:
        case 150:
        case 151:
            color = 0xd030d0ff;
            break;
        default:
            color = 0x707070ff;
            break;
        }
        UI2_DrawString(x - 4, y - 4, &fontFixed_150x150, color, 2, name + 1);
        x += 16;
        break;
    case 'M':
        UI2_DrawPic(x - 4, y - 4, 25, 25, 0xd030d0ff, uiShader_setup_preset_sel);
        UI2_DrawString(x, y - 1, &fontFixed_100x100, 0xd030d0ff, 2, name + 1);
        x += 16;
        break;
    }
    return x;
}

static void Controls_InitGroup(void)
{
    item_t *items;
    int n;

    items = controlsGroups[controlsGroupNum];
    for (n = 0; ; n++) {
        if (!items[n].label) {
            break;
        }
    }
    controlsItemCount = n;
    controlsCursor = 0;
    controlsTopItem = 0;
    controlsScrollOffset = 0;
}

static int Controls_GroupKey(void *a, int b, int c, int key)
{
    int ret;

    (void)a;
    (void)b;
    (void)c;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        controlsGroupNum--;
        if (controlsGroupNum < 0) {
            controlsGroupNum = 4;
        }
        Controls_InitGroup();
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        controlsGroupNum++;
        if (controlsGroupNum > 4) {
            controlsGroupNum = 0;
        }
        Controls_InitGroup();
        ret = 1;
        UI2_PlaySound(uiSound_move);
        break;
    }
    return ret;
}

static void Controls_GroupDraw(void *item, int focus)
{
    int x;
    unsigned int color;
    int style;

    (void)item;
    x = controlsSlideX + 320;
    if (focus) {
        UI2_DrawString(x, 88, &fontFixed_200x200, 0x7080d0ff, 24, "\002        \003");
        color = 0x7080d0ff;
        style = 24;
    } else {
        color = 0x7080d0b0;
        style = 8;
    }
    UI2_DrawString(x, 98, &fontProp_81x60, color, style, controlsGroupNames[controlsGroupNum]);
}

static int Controls_ListKey(void *a, int b, int c, int key)
{
    item_t *item;
    int ret;
    int i;

    (void)a;
    (void)b;
    (void)c;
    if (controlsWaitingForKey) {
        Controls_AssignKey(uiKeyDown);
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
        if (!controlsScrollOffset) {
            if (controlsCursor <= 0) {
                break;
            } else {
                controlsCursor--;
                UI2_PlaySound(uiSound_move);
                if (controlsTopItem > controlsCursor) {
                    controlsTopItem = controlsCursor;
                    controlsScrollOffset = -25.0f;
                }
                Controls_UpdateHelp();
            }
        }
one:
        ret = 1;
        break;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
        if (!controlsScrollOffset) {
            if (controlsCursor < controlsItemCount - 1) {
                controlsCursor++;
                UI2_PlaySound(uiSound_move);
                i = controlsCursor - 6;
                if (controlsTopItem < i) {
                    controlsTopItem = i;
                    controlsScrollOffset = 25.0f;
                }
                Controls_UpdateHelp();
                goto one;
            }
        } else {
            goto one;
        }
        break;
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        item = &controlsGroups[controlsGroupNum][controlsCursor];
        if (item->type == 1) {
            Controls_AdjustSlider(item, -1);
        } else if (item->type == 2 || item->type == 3) {
            Controls_ToggleValue(item);
        }
        ret = 1;
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        item = &controlsGroups[controlsGroupNum][controlsCursor];
        if (item->type == 1) {
            Controls_AdjustSlider(item, 1);
        } else if (item->type == 2 || item->type == 3) {
            Controls_ToggleValue(item);
        }
        ret = 1;
        break;
    case 205:
    case 191:
    case 13:
    case 174:
        item = &controlsGroups[controlsGroupNum][controlsCursor];
        if (item->type == 1) {
            Controls_AdjustSlider(item, 1);
            ret = 1;
        } else if (item->type == 2 || item->type == 3) {
            Controls_ToggleValue(item);
            ret = 1;
        } else if (item->type == 0) {
            controlsWaitingForKey = 1;
            Controls_UpdateHelp();
            UI2_PlaySound(uiSound_move);
            ret = 1;
        }
        break;
    case 195:
    case 127:
        item = &controlsGroups[controlsGroupNum][controlsCursor];
        if (item->type == 0) {
            Controls_ClearBind(item);
            ret = 1;
        }
        break;
    }
    return ret;
}

static void Controls_ListDraw(void *self, int focus)
{
    int x;
    int y;
    int i;
    int n;
    int w;
    int key;
    int color;
    int style;
    float frac;
    item_t *items;

    (void)self;
    if (0) {
        i = controlsGroupNum;
        focus = i;
    }
    x = controlsSlideX;
    color = controlsTopItem ? 0x7080d0ff : 0x606060ff;
    UI2_DrawPicGradientH(x + 100, 124, 220, 4, color & ~0xff, color, uiShader_white);
    UI2_DrawPicGradientH(x + 320, 124, 220, 4, color, color & ~0xff, uiShader_white);
    if (controlsTopItem + 7 < controlsItemCount) {
        color = 0x7080d0ff;
    } else {
        if (0) {
            focus = 1;
            focus = 0;
        }
        color = 0x606060ff;
    }
    UI2_DrawPicGradientH(x + 100, 308, 220, 4, color & ~0xff, color, uiShader_white);
    UI2_DrawPicGradientH(x + 320, 308, 220, 4, color, color & ~0xff, uiShader_white);

    if (controlsScrollOffset > 0) {
        controlsScrollOffset -= cls.frametime * 0.11999999f;
        if (controlsScrollOffset < 0) {
            controlsScrollOffset = 0;
        }
    } else if (controlsScrollOffset < 0) {
        controlsScrollOffset += cls.frametime * 0.11999999f;
        if (controlsScrollOffset > 0) {
            controlsScrollOffset = 0;
        }
    }
    if (controlsScrollOffset) {
        UI2_SetClipRect(x, 130, 640, 175);
    }
    if (controlsItemCount > 7) {
        y = controlsScrollOffset + 110.0f;
    } else {
        y = 197 - controlsItemCount * 25 / 2;
    }
    items = controlsGroups[controlsGroupNum];
    for (i = -1; i < 8; i++, y += 25) {
        if (!controlsScrollOffset) {
            if (i < 0 || i > 6) {
                continue;
            }
        }
        n = controlsTopItem + i;
        if (n >= controlsItemCount) {
            break;
        }
        if (n < 0) {
            continue;
        }
        if (n == controlsCursor && !controlsScrollOffset && focus) {
            color = 0xff7700ff;
            if (!controlsWaitingForKey) {
                style = 16;
            } else {
                style = 0;
            }
            UI2_DrawPicGradientH(x + 80, y - 2, 160, 21, 0xff770000, 0xff770050, uiShader_white);
            if (0) {
                n = 16;
            }
            UI2_DrawPicGradientH(x + 240, y - 2, 100, 21, 0xff770050, 0xff770000, uiShader_white);
        } else {
            color = 0x707070ff;
            if (0) {
                y = i;
            }
            style = 0;
        }
        UI2_DrawString(x + 305, y, &fontFixed_100x100, color, style | 4, items[n].label);
        UI2_DrawString(x + 320, y, &fontFixed_100x100, color, style | 8, "=");
        switch (items[n].type) {
        case 0:
            key = BD(&items[n])->key1;
            if ((w = Controls_DrawKey(x + 340, y, key, n == controlsCursor && focus)) == 0) {
                break;
            }
            key = BD(&items[n])->key2;
            if (key != -1) {
                UI2_DrawString(w, y, &fontFixed_100x100, 0x707070ff, 2, " or ");
                Controls_DrawKey(w + 64, y, key, n == controlsCursor && focus);
            }
            break;
        case 2:
            Controls_DrawToggle(x + 340, y, CV(&items[n])->value == CV(&items[n])->max);
            break;
        case 3:
            Controls_DrawToggle(x + 340, y, CV(&items[n])->value == CV(&items[n])->min);
            break;
        case 1:
            frac = (CV(&items[n])->value - CV(&items[n])->min) / (CV(&items[n])->max - CV(&items[n])->min);
            Controls_DrawSlider(x + 340, y, frac);
            break;
        }
    }
    if (controlsScrollOffset) {
        UI2_SetClipRect(x, 0, 0, 0);
    }
}

static void Controls_DoneDraw(void *self, int focus)
{
    int x;
    unsigned int color;
    int style;

    (void)self;
    x = controlsSlideX + 320;
    if (focus) {
        color = 0xc05900ff;
        style = 24;
    } else {
        color = 0x202020ff;
        style = 8;
    }
    UI2_DrawString(x, controlsDoneItem.y, &fontFixed_100x140, color, style, "\010\t\t\t\t\t\t\n");
    UI2_DrawString(x, controlsDoneItem.y, &fontFixed_100x140, 0xc0c0c0ff, 8, "\005\006\006\006\006\006\006\007");
    UI2_DrawString(x, controlsDoneItem.y + 2, &fontFixed_100x100, 0xc0c0c0ff, 8, "DONE");
}

static int Controls_PresetKey(void *a, int b, int c, int key)
{
    int ret;

    (void)a;
    (void)b;
    (void)c;
    ret = 0;
    switch (key) {
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        controlsPresetNum--;
        if (controlsPresetNum < 0) {
            controlsPresetNum = 4;
        }
        if (controlsChanged) {
            Controls_SaveCustomPreset();
        }
        Controls_ApplyPreset(controlsPresetNum);
        UI2_PlaySound(uiSound_move);
        ret = 1;
        break;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        controlsPresetNum++;
        if (controlsPresetNum > 4) {
            controlsPresetNum = 0;
        }
        if (controlsChanged) {
            Controls_SaveCustomPreset();
        }
        Controls_ApplyPreset(controlsPresetNum);
        UI2_PlaySound(uiSound_move);
        ret = 1;
        break;
    }
    return ret;
}

static void Controls_PresetDraw(void *self, int focus)
{
    int x;
    int y;
    unsigned int color;
    int style;

    (void)self;
    x = controlsSlideX;
    y = controlsPresetItem.y;
    UI2_DrawString(x + 320, y, &fontFixed_100x140, 0x202050ff, 8, "\010\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\t\n");
    UI2_DrawString(x + 320, y, &fontFixed_100x140, 0xc0c0c0ff, 8,
        "\005\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\006\007");
    style = 0;
    if (focus) {
        color = 0xff7700ff;
        style = 16;
    } else {
        color = 0xc0c0c0ff;
    }
    UI2_DrawString(x + 190, y + 2, &fontFixed_100x100, color, style | 2, "PRESET");

    style = 0;
    if (controlsPresetNum == 0) {
        color = 0xff7700ff;
        if (focus) {
            style = 16;
        }
    } else {
        color = 0xc0c0c0ff;
    }
    UI2_DrawPic(x + 306, y - 2, 25, 25, color, uiShader_setup_preset_sel);
    UI2_DrawString(x + 310, y + 2, &fontFixed_100x100, color, style | 2, "1");

    style = 0;
    if (controlsPresetNum == 1) {
        color = 0xff7700ff;
        if (focus) {
            style = 16;
        }
    } else {
        color = 0xc0c0c0ff;
    }
    UI2_DrawPic(x + 336, y - 2, 25, 25, color, uiShader_setup_preset_sel);
    UI2_DrawString(x + 340, y + 2, &fontFixed_100x100, color, style | 2, "2");

    style = 0;
    if (controlsPresetNum == 2) {
        color = 0xff7700ff;
        if (focus) {
            style = 16;
        }
    } else {
        color = 0xc0c0c0ff;
    }
    UI2_DrawPic(x + 366, y - 2, 25, 25, color, uiShader_setup_preset_sel);
    UI2_DrawString(x + 370, y + 2, &fontFixed_100x100, color, style | 2, "3");

    style = 0;
    if (controlsPresetNum == 3) {
        color = 0xff7700ff;
        if (focus) {
            style = 16;
        }
    } else {
        color = 0xc0c0c0ff;
    }
    UI2_DrawPic(x + 396, y - 2, 25, 25, color, uiShader_setup_preset_sel);
    UI2_DrawString(x + 400, y + 2, &fontFixed_100x100, color, style | 2, "4");

    style = 0;
    if (controlsPresetNum == 4) {
        color = 0xff7700ff;
        if (focus) {
            style = 16;
        }
    } else {
        color = 0xc0c0c0ff;
    }
    UI2_DrawPic(x + 426, y - 2, 25, 25, color, uiShader_setup_preset_sel);
    UI2_DrawString(x + 430, y + 2, &fontFixed_100x100, color, style | 2, "C");
}

static void Controls_Draw(void)
{
    float t;

    if (!cl_paused->integer) {
        UI2_DrawWeaponBackdrop();
        UI2_DrawTitle(va("PLAYER %d", controlsClientNum + 1));
        UI2_DrawBracketFrame(60, 80, 89, 320, 520, 90, NULL);
        UI2_DrawMenu(&controlsMenu);
        UI2_DrawHelpBox(&controlsHelpBox);
    } else {
        menuStack[controlsMenu.depth - 1]->draw();
        if (controlsSlideTime > 0) {
            t = (cls.realtime - controlsSlideTime) * 0.003f;
            if (t > 1.0f) {
                t = 1.0f;
                controlsSlideTime = 0;
            }
        } else if (controlsSlideTime < 0) {
            t = 1 - (cls.realtime + controlsSlideTime) * 0.003f;
            if (t < 0) {
                controlsSlideTime = 0;
                UI2_PopMenu(1, -1);
                return;
            }
        } else {
            t = 1.0f;
        }
        controlsSlideX = 560 - t * 560;
        UI2_DrawPopupFrame(controlsSlideX + 80, 84, 480, 295, va("PLAYER %d", controlsClientNum + 1));
        UI2_DrawMenu(&controlsMenu);
    }
}

static void Controls_GetKeyAssignment(int id, int *keys)
{
    int count;
    int j;
    int b;

    keys[0] = keys[1] = -1;
    count = 0;
    for (j = 0; j < 256; j++) {
        b = Key_GetBinding(controlsClientNum, j);
        if (!b) {
            continue;
        }
        if (b == id) {
            if (j >= 'A' && j <= 'Z') {
                keys[count] = j + 32;
            } else {
                keys[count] = j;
            }
            count++;
            if (count == 2) {
                break;
            }
        }
    }
    if (keys[0] == keys[1]) {
        keys[1] = -1;
    }
}

static void Controls_GetConfig(void)
{
    item_t **group;
    item_t *it;
    preset_t *table;
    int keys[2];
    int k1;
    int k2;
    int match;
    int i;
    int j;

    for (group = controlsGroups; group < &controlsGroups[5]; ) {
        for (it = *group++; ; it++) {
            if (!it->label) {
                break;
            }
            switch (it->type) {
            case 0:
                Controls_GetKeyAssignment(BD(it)->id, keys);
                BD(it)->key1 = keys[0];
                BD(it)->key2 = keys[1];
                break;
            case 2:
            case 3:
            case 1:
                CV(it)->value = Com_Clamp(CV(it)->min, CV(it)->max, Cvar_VariableValue(va(CV(it)->name,
                    controlsClientNum)));
                break;
            }
        }
    }
    for (i = 0; i < 5; i++) {
        match = 1;
        table = controlsPresetTables[i];
        for (j = 0; ; j++) {
            if (!table[j].rec) {
                break;
            }
            switch (table[j].type) {
            case 2:
            case 3:
            case 1:
                if (table[j].value != CV(&table[j])->value) {
                    match = 0;
                }
                break;
            case 0:
                k1 = BD(&table[j])->key1;
                k2 = BD(&table[j])->key2;
                if (table[j].key1 == k1 && table[j].key2 == k2) {
                    break;
                } else if (table[j].key1 == k2 && table[j].key2 == k1) {
                    break;
                } else {
                    match = 0;
                }
                break;
            }
            if (!match) {
                break;
            }
        }
        if (match) {
            break;
        }
    }
    if (!match) {
        Controls_SaveCustomPreset();
        controlsPresetNum = 4;
    } else {
        controlsPresetNum = i;
    }
    controlsChanged = 0;
}

static void Controls_SetConfig(void)
{
    item_t **group;
    item_t *it;
    int j;

    for (j = 0; j < 256; j++) {
        Key_SetBinding(controlsClientNum, j, 0);
    }
    for (group = controlsGroups; group < &controlsGroups[5]; ) {
        for (it = *group++; ; it++) {
            if (!it->label) {
                break;
            }
            switch (it->type) {
            case 0:
                if (BD(it)->key1 != -1) {
                    Key_SetBinding(controlsClientNum, BD(it)->key1, BD(it)->id);
                    if (BD(it)->key2 != -1) {
                        Key_SetBinding(controlsClientNum, BD(it)->key2, BD(it)->id);
                    }
                }
                break;
            case 2:
            case 3:
            case 1:
                Cvar_SetValue(va(CV(it)->name, controlsClientNum), CV(it)->value);
                break;
            }
        }
    }
    if (controlsChanged) {
        Controls_SaveCustomPreset();
    }
}

static void Controls_Close(void)
{
    Controls_SetConfig();
    if (!cl_paused->integer) {
        UI2_PopMenu(0, -1);
        return;
    }
    ListMenu_Pop();
    controlsSlideTime = -cls.realtime;
}

static int Controls_ItemCallback(menuitem_t *item, int key)
{
    int next;
    char *help;

    help = NULL;
    next = 0;
    switch (item->id) {
    case 100:
        if (key == 101) {
            help = controlsHelpText[6];
            next = 103;
        } else if (key == 102) {
            controlsCursor = controlsTopItem;
            Controls_UpdateHelp();
            next = 101;
        }
        break;
    case 101:
        if (key == 101) {
            help = controlsHelpText[0];
            next = 100;
        } else if (key == 102) {
            help = controlsHelpText[5];
            next = 102;
        }
        break;
    case 102:
        if (key == 101) {
            controlsCursor = controlsTopItem + 6;
            if (controlsCursor > controlsItemCount - 1) {
                controlsCursor = controlsItemCount - 1;
            }
            Controls_UpdateHelp();
            next = 101;
        } else if (key == 102) {
            help = controlsHelpText[6];
            next = 103;
        }
        break;
    case 103:
        if (key == 101) {
            help = controlsHelpText[5];
            next = 102;
        } else if (key == 102) {
            help = controlsHelpText[0];
            next = 100;
        } else if (key == 100) {
            Controls_Close();
        }
        break;
    }
    if (help) {
        controlsHelpBox.text = help;
        UI2_InitHelpBox(&controlsHelpBox);
    }
    return next;
}

static int Controls_Key(void *item, int key)
{
    if (controlsSlideTime) {
        return 0;
    }
    switch (key) {
    case 204:
        if (!cl_paused->integer) {
            break;
        }
        Controls_Close();
        return 0;
    case 207:
    case 192:
    case 27:
        if (controlsWaitingForKey) {
            break;
        }
        Controls_Close();
        return 0;
    }
    return UI2_DefaultKey(&controlsMenu, item, key);
}

void UI2_LoadPresets(void)
{
    char *p;
    preset_t *table;
    int i;
    char *buf;
    char filename[64];
    int keys[2];
    char value[32];
    char name[32];
    cvarrec_t *cv;
    bindrec_t *bd;
    char *token;
    int found;
    int j;

    for (i = 0; i < 5; i++) {
        table = controlsPresetTables[i];
        for (j = 0; ; j++) {
            if (!table[j].rec) {
                break;
            }
            switch (table[j].type) {
            case 2:
            case 3:
            case 1:
                cv = CV(&table[j]);
                table[j].value = Com_Clamp(cv->min, cv->max, Cvar_VariableValue(va(cv->name, controlsClientNum)));
                break;
            case 0:
                bd = BD(&table[j]);
                Controls_GetKeyAssignment(bd->id, keys);
                table[j].key1 = keys[0];
                table[j].key2 = keys[1];
                break;
            }
        }
    }
    for (i = 0; i < 4; i++) {
        sprintf(filename, "scripts/preset%d.txt", i + 1);
        FS_ReadFile(filename, (void **)&buf);
        if (!buf) {
            Com_Error(0, "UI2_LoadPresets: cannot find %s", filename);
        }
        table = controlsPresetTables[i];
        p = buf;
        for (;;) {
            token = COM_Parse(&p);
            if (!p && !token[0]) {
                break;
            }
            Q_strncpyz(name, token, 32);
            token = COM_Parse(&p);
            if (!p && !token[0]) {
                break;
            }
            Q_strncpyz(value, token, 32);
            found = 0;
            for (j = 0; ; j++) {
                if (!table[j].rec || found) {
                    break;
                }
                switch (table[j].type) {
                case 2:
                case 3:
                case 1:
                    cv = CV(&table[j]);
                    if (!Q_stricmp(name, cv->name)) {
                        table[j].value = Com_Clamp(cv->min, cv->max, atof(value));
                        found = 1;
                    }
                    break;
                case 0:
                    bd = BD(&table[j]);
                    if (!Q_stricmp(name, bd->name)) {
                        if (table[j].key1 == -1) {
                            table[j].key1 = Key_StringToKeynum(value);
                        } else if (table[j].key2 == -1) {
                            table[j].key2 = Key_StringToKeynum(value);
                        }
                        found = 1;
                    }
                    break;
                }
            }
            if (!found) {
                Com_DPrintf("%s not found\n", name);
            }
        }
        FS_FreeFile(buf);
    }
    Controls_ApplyPreset(0);
    Controls_SaveCustomPreset();
    for (i = 0; i < 4; i++) {
        controlsClientNum = i;
        Controls_SetConfig();
    }
}

void Controls_Open(int localClient)
{
    controlsWaitingForKey = 0;
    controlsClientNum = localClient;
    Controls_GetConfig();
    controlsGroupNum = 0;
    Controls_InitGroup();
    if (!cl_paused->integer) {
        UI2_RegisterShaders(controlsShaders);
        controlsSlideTime = 0;
        controlsSlideX = 0;
    } else {
        ListMenu_Push(0);
        controlsSlideTime = cls.realtime;
    }
    UI2_PushMenu(&controlsMenu, 0);
    UI2_SetCursorToId(&controlsMenu, 101);
    Controls_UpdateHelp();
}

static shaderinfo_t controlsShaders[8] = {
    { &uiShader_back_layer02, "ui/back_layer02" },
    { &uiShader_back_layer03, "ui/back_layer03" },
    { &uiShader_bracket_left, "bracket_left" },
    { &uiShader_bracket_right, "bracket_right" },
    { &uiShader_setup_bar, "ui/setup/bar" },
    { &uiShader_setup_thumb, "ui/setup/thumb" },
    { &uiShader_setup_preset_sel, "ui/setup/preset_sel" },
    { NULL, NULL }
};

static menuitem_t controlsGroupItem = { 105, 100, 0, 0, 0, (int (*)(void *, int))Controls_ItemCallback,
    Controls_GroupKey, Controls_GroupDraw };
static menuitem_t controlsListItem = { 105, 101, 0, 0, 0, (int (*)(void *, int))Controls_ItemCallback,
    Controls_ListKey, Controls_ListDraw };
static menuitem_t controlsPresetItem = { 105, 102, 0, 328, 0, (int (*)(void *, int))Controls_ItemCallback,
    Controls_PresetKey, Controls_PresetDraw };
static menuitem_t controlsDoneItem = { 105, 103, 0, 363, 0, (int (*)(void *, int))Controls_ItemCallback, NULL,
    Controls_DoneDraw };
static helpbox_t controlsHelpBox = { 102, 104, 0, 415, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *controlsItems[] = { &controlsGroupItem, &controlsListItem, &controlsPresetItem, &controlsDoneItem };
static menu_t controlsMenu = { 1, 4, controlsItems, 0, Controls_Draw, Controls_Key, 0, 0, { 0, 0 }, 0 };
static char *controlsHelpText[7] = {
    "USE \002\003 TO CHANGE CONTROL GROUP. ",
    "USE \023 OR ENTER OR \002\003 TO TOGGLE. ",
    "USE \002\003 TO SLIDE THUMB. ",
    "PRESS \023 OR ENTER TO CHANGE. PRESS \022 OR BACKSPACE TO CLEAR. ",
    "PRESS THE KEY TO BE ASSIGNED. ",
    "USE \002\003 TO SELECT A PRESET. SELECT C FOR YOUR CUSTOM SETTINGS. ",
    "RETURN TO PREVIOUS MENU. "
};
static cvarrec_t controlsCvars[] = {
    { "run%d", 0.0f, 1.0f, 0.0f },
    { "lookspring%d", 0.0f, 1.0f, 0.0f },
    { "invertmouse%d", 0.0f, 1.0f, 0.0f },
    { "autoswitch%d", 0.0f, 1.0f, 0.0f },
    { "joystickx%d", 0.0f, 6.0f, 0.0f },
    { "joysticky%d", 0.0f, 6.0f, 0.0f },
    { "triggerl%d", 0.0f, 6.0f, 0.0f },
    { "triggerr%d", 0.0f, 6.0f, 0.0f },
    { "mousex%d", 0.0f, 100.0f, 0.0f },
    { "mousey%d", 0.0f, 100.0f, 0.0f },
};
static bindrec_t controlsBinds[] = {
    { "speed", 13, -1, -1 },
    { "forward", 6, -1, -1 },
    { "back", 7, -1, -1 },
    { "moveleft", 11, -1, -1 },
    { "moveright", 12, -1, -1 },
    { "moveup", 2, -1, -1 },
    { "movedown", 3, -1, -1 },
    { "left", 4, -1, -1 },
    { "right", 5, -1, -1 },
    { "strafe", 10, -1, -1 },
    { "lookup", 8, -1, -1 },
    { "lookdown", 9, -1, -1 },
    { "centerview", 1, -1, -1 },
    { "zoom", 19, -1, -1 },
    { "attack", 14, -1, -1 },
    { "weapnext", 17, -1, -1 },
    { "weapprev", 18, -1, -1 },
    { "weapon 1", 20, -1, -1 },
    { "weapon 2", 21, -1, -1 },
    { "weapon 3", 22, -1, -1 },
    { "weapon 4", 23, -1, -1 },
    { "weapon 5", 24, -1, -1 },
    { "weapon 6", 25, -1, -1 },
    { "weapon 7", 26, -1, -1 },
    { "weapon 8", 27, -1, -1 },
    { "weapon 9", 28, -1, -1 },
    { "scores", 29, -1, -1 },
    { "button2", 15, -1, -1 },
    { "messagemode", 30, -1, -1 },
    { "messagemode2", 31, -1, -1 },
    { "messagemode3", 32, -1, -1 },
    { "messagemode4", 33, -1, -1 },
    { "gesture", 16, -1, -1 },
};
static item_t controlsMovementItems[] = {
    { "ALWAYS RUN", 2, &controlsCvars[0] },
    { "RUN or WALK", 0, &controlsBinds[0] },
    { "WALK FORWARD", 0, &controlsBinds[1] },
    { "BACKPEDAL", 0, &controlsBinds[2] },
    { "STEP LEFT", 0, &controlsBinds[3] },
    { "STEP RIGHT", 0, &controlsBinds[4] },
    { "JUMP", 0, &controlsBinds[5] },
    { "CROUCH", 0, &controlsBinds[6] },
    { "TURN LEFT", 0, &controlsBinds[7] },
    { "TURN RIGHT", 0, &controlsBinds[8] },
    { "SIDESTEP", 0, &controlsBinds[9] },
    { NULL, 0, NULL }
};
static item_t controlsLookingItems[] = {
    { "LOOK UP", 0, &controlsBinds[10] },
    { "LOOK DOWN", 0, &controlsBinds[11] },
    { "CENTER VIEW", 0, &controlsBinds[12] },
    { "ZOOM VIEW", 0, &controlsBinds[13] },
    { "INVERT MOUSE", 2, &controlsCvars[2] },
    { "AUTO CENTER", 2, &controlsCvars[1] },
    { NULL, 0, NULL }
};
static item_t controlsWeaponsItems[] = {
    { "ATTACK", 0, &controlsBinds[14] },
    { "NEXT WEAPON", 0, &controlsBinds[15] },
    { "PREV WEAPON", 0, &controlsBinds[16] },
    { "AUTO SWITCH", 2, &controlsCvars[3] },
    { "GAUNTLET", 0, &controlsBinds[17] },
    { "MACHINEGUN", 0, &controlsBinds[18] },
    { "SHOTGUN", 0, &controlsBinds[19] },
    { "G.LAUNCHER", 0, &controlsBinds[20] },
    { "R.LAUNCHER", 0, &controlsBinds[21] },
    { "LIGHTNING", 0, &controlsBinds[22] },
    { "RAILGUN", 0, &controlsBinds[23] },
    { "PLASMA GUN", 0, &controlsBinds[24] },
    { "BFG", 0, &controlsBinds[25] },
    { NULL, 0, NULL }
};
static item_t controlsSensitivityItems[] = {
    { "JOYSTICK X", 1, &controlsCvars[4] },
    { "JOYSTICK Y", 1, &controlsCvars[5] },
    { "LEFT TRIGGER", 1, &controlsCvars[6] },
    { "RIGHT TRIGGER", 1, &controlsCvars[7] },
    { "MOUSE X", 1, &controlsCvars[8] },
    { "MOUSE Y", 1, &controlsCvars[9] },
    { NULL, 0, NULL }
};
static item_t controlsMiscItems[] = {
    { "SHOW SCORES", 0, &controlsBinds[26] },
    { "USE ITEM", 0, &controlsBinds[27] },
    { "GESTURE", 0, &controlsBinds[32] },
    { "CHAT", 0, &controlsBinds[28] },
    { "TO: TEAM", 0, &controlsBinds[29] },
    { "TO: TARGET", 0, &controlsBinds[30] },
    { "TO: ATTACKER", 0, &controlsBinds[31] },
    { NULL, 0, NULL }
};
static char *controlsGroupNames[5] = { "MOVEMENT", "LOOKING", "WEAPONS", "SENSITIVITY", "MISC" };
static item_t *controlsGroups[5] = { controlsMovementItems, controlsLookingItems, controlsWeaponsItems,
    controlsSensitivityItems, controlsMiscItems };
static keyname_t controlsKeyNames[82] = {
    { "KS1", 146 },
    { "KS2", 147 },
    { "KS3", 148 },
    { "KPAUS", 130 },
    { "KSCRL", 144 },
    { "KPRNT", 145 },
    { "KPAUS", 130 },
    { "KTAB", 9 },
    { "K\036", 13 },
    { "KESC", 27 },
    { "KSP", 32 },
    { "K\035", 127 },
    { "K\212", 131 },
    { "K\213", 132 },
    { "K\031", 133 },
    { "K\032", 134 },
    { "KALT", 135 },
    { "KCTRL", 136 },
    { "KSHFT", 137 },
    { "KCAPS", 128 },
    { "KF1", 149 },
    { "KF2", 150 },
    { "KF3", 151 },
    { "KF4", 152 },
    { "KF5", 153 },
    { "KF6", 154 },
    { "KF7", 155 },
    { "KF8", 156 },
    { "KF9", 157 },
    { "KF10", 158 },
    { "KF11", 159 },
    { "KF12", 160 },
    { "KINS", 138 },
    { "KDEL", 139 },
    { "KPGDN", 140 },
    { "KPGUP", 141 },
    { "KHOME", 142 },
    { "KEND", 143 },
    { "J\202", 183 },
    { "J\204", 184 },
    { "J\203", 185 },
    { "J\205", 186 },
    { "J\221", 187 },
    { "J\223", 188 },
    { "J\222", 189 },
    { "J\224", 190 },
    { "J\023", 191 },
    { "J\024", 192 },
    { "J\225", 193 },
    { "J\226", 194 },
    { "J\022", 195 },
    { "J\021", 196 },
    { "J\227", 197 },
    { "J\206", 200 },
    { "J\210", 201 },
    { "J\207", 202 },
    { "J\211", 203 },
    { "J\200", 198 },
    { "J\201", 199 },
    { "KNUM", 180 },
    { "KK7", 165 },
    { "KK8", 166 },
    { "KK9", 167 },
    { "KK4", 168 },
    { "KK5", 169 },
    { "KK6", 170 },
    { "KK1", 171 },
    { "KK2", 172 },
    { "KK3", 173 },
    { "KKENT", 174 },
    { "KK0", 175 },
    { "KK.", 176 },
    { "KK/", 177 },
    { "KK-", 178 },
    { "KK+", 179 },
    { "KK*", 181 },
    { "M1", 205 },
    { "M2", 206 },
    { "M3", 207 },
    { "M\013", 212 },
    { "M\014", 213 },
    { NULL, 0 }
};
static preset_t controlsPreset1[] = {
    { -1, -1, 0.0f, 2, &controlsCvars[0] },
    { -1, -1, 0.0f, 0, &controlsBinds[0] },
    { -1, -1, 0.0f, 0, &controlsBinds[1] },
    { -1, -1, 0.0f, 0, &controlsBinds[2] },
    { -1, -1, 0.0f, 0, &controlsBinds[3] },
    { -1, -1, 0.0f, 0, &controlsBinds[4] },
    { -1, -1, 0.0f, 0, &controlsBinds[5] },
    { -1, -1, 0.0f, 0, &controlsBinds[6] },
    { -1, -1, 0.0f, 0, &controlsBinds[7] },
    { -1, -1, 0.0f, 0, &controlsBinds[8] },
    { -1, -1, 0.0f, 0, &controlsBinds[9] },
    { -1, -1, 0.0f, 0, &controlsBinds[10] },
    { -1, -1, 0.0f, 0, &controlsBinds[11] },
    { -1, -1, 0.0f, 0, &controlsBinds[12] },
    { -1, -1, 0.0f, 0, &controlsBinds[13] },
    { -1, -1, 0.0f, 2, &controlsCvars[2] },
    { -1, -1, 0.0f, 2, &controlsCvars[1] },
    { -1, -1, 0.0f, 0, &controlsBinds[14] },
    { -1, -1, 0.0f, 0, &controlsBinds[15] },
    { -1, -1, 0.0f, 0, &controlsBinds[16] },
    { -1, -1, 0.0f, 2, &controlsCvars[3] },
    { -1, -1, 0.0f, 0, &controlsBinds[17] },
    { -1, -1, 0.0f, 0, &controlsBinds[18] },
    { -1, -1, 0.0f, 0, &controlsBinds[19] },
    { -1, -1, 0.0f, 0, &controlsBinds[20] },
    { -1, -1, 0.0f, 0, &controlsBinds[21] },
    { -1, -1, 0.0f, 0, &controlsBinds[22] },
    { -1, -1, 0.0f, 0, &controlsBinds[23] },
    { -1, -1, 0.0f, 0, &controlsBinds[24] },
    { -1, -1, 0.0f, 0, &controlsBinds[25] },
    { -1, -1, 0.0f, 1, &controlsCvars[4] },
    { -1, -1, 0.0f, 1, &controlsCvars[5] },
    { -1, -1, 0.0f, 1, &controlsCvars[6] },
    { -1, -1, 0.0f, 1, &controlsCvars[7] },
    { -1, -1, 0.0f, 1, &controlsCvars[8] },
    { -1, -1, 0.0f, 1, &controlsCvars[9] },
    { -1, -1, 0.0f, 0, &controlsBinds[26] },
    { -1, -1, 0.0f, 0, &controlsBinds[27] },
    { -1, -1, 0.0f, 0, &controlsBinds[28] },
    { -1, -1, 0.0f, 0, &controlsBinds[29] },
    { -1, -1, 0.0f, 0, &controlsBinds[30] },
    { -1, -1, 0.0f, 0, &controlsBinds[31] },
    { 0, 0, 0, 0, NULL }
};
static preset_t controlsPreset2[] = {
    { -1, -1, 0.0f, 2, &controlsCvars[0] },
    { -1, -1, 0.0f, 0, &controlsBinds[0] },
    { -1, -1, 0.0f, 0, &controlsBinds[1] },
    { -1, -1, 0.0f, 0, &controlsBinds[2] },
    { -1, -1, 0.0f, 0, &controlsBinds[3] },
    { -1, -1, 0.0f, 0, &controlsBinds[4] },
    { -1, -1, 0.0f, 0, &controlsBinds[5] },
    { -1, -1, 0.0f, 0, &controlsBinds[6] },
    { -1, -1, 0.0f, 0, &controlsBinds[7] },
    { -1, -1, 0.0f, 0, &controlsBinds[8] },
    { -1, -1, 0.0f, 0, &controlsBinds[9] },
    { -1, -1, 0.0f, 0, &controlsBinds[10] },
    { -1, -1, 0.0f, 0, &controlsBinds[11] },
    { -1, -1, 0.0f, 0, &controlsBinds[12] },
    { -1, -1, 0.0f, 0, &controlsBinds[13] },
    { -1, -1, 0.0f, 2, &controlsCvars[2] },
    { -1, -1, 0.0f, 2, &controlsCvars[1] },
    { -1, -1, 0.0f, 0, &controlsBinds[14] },
    { -1, -1, 0.0f, 0, &controlsBinds[15] },
    { -1, -1, 0.0f, 0, &controlsBinds[16] },
    { -1, -1, 0.0f, 2, &controlsCvars[3] },
    { -1, -1, 0.0f, 0, &controlsBinds[17] },
    { -1, -1, 0.0f, 0, &controlsBinds[18] },
    { -1, -1, 0.0f, 0, &controlsBinds[19] },
    { -1, -1, 0.0f, 0, &controlsBinds[20] },
    { -1, -1, 0.0f, 0, &controlsBinds[21] },
    { -1, -1, 0.0f, 0, &controlsBinds[22] },
    { -1, -1, 0.0f, 0, &controlsBinds[23] },
    { -1, -1, 0.0f, 0, &controlsBinds[24] },
    { -1, -1, 0.0f, 0, &controlsBinds[25] },
    { -1, -1, 0.0f, 1, &controlsCvars[4] },
    { -1, -1, 0.0f, 1, &controlsCvars[5] },
    { -1, -1, 0.0f, 1, &controlsCvars[6] },
    { -1, -1, 0.0f, 1, &controlsCvars[7] },
    { -1, -1, 0.0f, 1, &controlsCvars[8] },
    { -1, -1, 0.0f, 1, &controlsCvars[9] },
    { -1, -1, 0.0f, 0, &controlsBinds[26] },
    { -1, -1, 0.0f, 0, &controlsBinds[27] },
    { -1, -1, 0.0f, 0, &controlsBinds[28] },
    { -1, -1, 0.0f, 0, &controlsBinds[29] },
    { -1, -1, 0.0f, 0, &controlsBinds[30] },
    { -1, -1, 0.0f, 0, &controlsBinds[31] },
    { 0, 0, 0, 0, NULL }
};
static preset_t controlsPreset3[] = {
    { -1, -1, 0.0f, 2, &controlsCvars[0] },
    { -1, -1, 0.0f, 0, &controlsBinds[0] },
    { -1, -1, 0.0f, 0, &controlsBinds[1] },
    { -1, -1, 0.0f, 0, &controlsBinds[2] },
    { -1, -1, 0.0f, 0, &controlsBinds[3] },
    { -1, -1, 0.0f, 0, &controlsBinds[4] },
    { -1, -1, 0.0f, 0, &controlsBinds[5] },
    { -1, -1, 0.0f, 0, &controlsBinds[6] },
    { -1, -1, 0.0f, 0, &controlsBinds[7] },
    { -1, -1, 0.0f, 0, &controlsBinds[8] },
    { -1, -1, 0.0f, 0, &controlsBinds[9] },
    { -1, -1, 0.0f, 0, &controlsBinds[10] },
    { -1, -1, 0.0f, 0, &controlsBinds[11] },
    { -1, -1, 0.0f, 0, &controlsBinds[12] },
    { -1, -1, 0.0f, 0, &controlsBinds[13] },
    { -1, -1, 0.0f, 2, &controlsCvars[2] },
    { -1, -1, 0.0f, 2, &controlsCvars[1] },
    { -1, -1, 0.0f, 0, &controlsBinds[14] },
    { -1, -1, 0.0f, 0, &controlsBinds[15] },
    { -1, -1, 0.0f, 0, &controlsBinds[16] },
    { -1, -1, 0.0f, 2, &controlsCvars[3] },
    { -1, -1, 0.0f, 0, &controlsBinds[17] },
    { -1, -1, 0.0f, 0, &controlsBinds[18] },
    { -1, -1, 0.0f, 0, &controlsBinds[19] },
    { -1, -1, 0.0f, 0, &controlsBinds[20] },
    { -1, -1, 0.0f, 0, &controlsBinds[21] },
    { -1, -1, 0.0f, 0, &controlsBinds[22] },
    { -1, -1, 0.0f, 0, &controlsBinds[23] },
    { -1, -1, 0.0f, 0, &controlsBinds[24] },
    { -1, -1, 0.0f, 0, &controlsBinds[25] },
    { -1, -1, 0.0f, 1, &controlsCvars[4] },
    { -1, -1, 0.0f, 1, &controlsCvars[5] },
    { -1, -1, 0.0f, 1, &controlsCvars[6] },
    { -1, -1, 0.0f, 1, &controlsCvars[7] },
    { -1, -1, 0.0f, 1, &controlsCvars[8] },
    { -1, -1, 0.0f, 1, &controlsCvars[9] },
    { -1, -1, 0.0f, 0, &controlsBinds[26] },
    { -1, -1, 0.0f, 0, &controlsBinds[27] },
    { -1, -1, 0.0f, 0, &controlsBinds[28] },
    { -1, -1, 0.0f, 0, &controlsBinds[29] },
    { -1, -1, 0.0f, 0, &controlsBinds[30] },
    { -1, -1, 0.0f, 0, &controlsBinds[31] },
    { 0, 0, 0, 0, NULL }
};
static preset_t controlsPreset4[] = {
    { -1, -1, 0.0f, 2, &controlsCvars[0] },
    { -1, -1, 0.0f, 0, &controlsBinds[0] },
    { -1, -1, 0.0f, 0, &controlsBinds[1] },
    { -1, -1, 0.0f, 0, &controlsBinds[2] },
    { -1, -1, 0.0f, 0, &controlsBinds[3] },
    { -1, -1, 0.0f, 0, &controlsBinds[4] },
    { -1, -1, 0.0f, 0, &controlsBinds[5] },
    { -1, -1, 0.0f, 0, &controlsBinds[6] },
    { -1, -1, 0.0f, 0, &controlsBinds[7] },
    { -1, -1, 0.0f, 0, &controlsBinds[8] },
    { -1, -1, 0.0f, 0, &controlsBinds[9] },
    { -1, -1, 0.0f, 0, &controlsBinds[10] },
    { -1, -1, 0.0f, 0, &controlsBinds[11] },
    { -1, -1, 0.0f, 0, &controlsBinds[12] },
    { -1, -1, 0.0f, 0, &controlsBinds[13] },
    { -1, -1, 0.0f, 2, &controlsCvars[2] },
    { -1, -1, 0.0f, 2, &controlsCvars[1] },
    { -1, -1, 0.0f, 0, &controlsBinds[14] },
    { -1, -1, 0.0f, 0, &controlsBinds[15] },
    { -1, -1, 0.0f, 0, &controlsBinds[16] },
    { -1, -1, 0.0f, 2, &controlsCvars[3] },
    { -1, -1, 0.0f, 0, &controlsBinds[17] },
    { -1, -1, 0.0f, 0, &controlsBinds[18] },
    { -1, -1, 0.0f, 0, &controlsBinds[19] },
    { -1, -1, 0.0f, 0, &controlsBinds[20] },
    { -1, -1, 0.0f, 0, &controlsBinds[21] },
    { -1, -1, 0.0f, 0, &controlsBinds[22] },
    { -1, -1, 0.0f, 0, &controlsBinds[23] },
    { -1, -1, 0.0f, 0, &controlsBinds[24] },
    { -1, -1, 0.0f, 0, &controlsBinds[25] },
    { -1, -1, 0.0f, 1, &controlsCvars[4] },
    { -1, -1, 0.0f, 1, &controlsCvars[5] },
    { -1, -1, 0.0f, 1, &controlsCvars[6] },
    { -1, -1, 0.0f, 1, &controlsCvars[7] },
    { -1, -1, 0.0f, 1, &controlsCvars[8] },
    { -1, -1, 0.0f, 1, &controlsCvars[9] },
    { -1, -1, 0.0f, 0, &controlsBinds[26] },
    { -1, -1, 0.0f, 0, &controlsBinds[27] },
    { -1, -1, 0.0f, 0, &controlsBinds[28] },
    { -1, -1, 0.0f, 0, &controlsBinds[29] },
    { -1, -1, 0.0f, 0, &controlsBinds[30] },
    { -1, -1, 0.0f, 0, &controlsBinds[31] },
    { 0, 0, 0, 0, NULL }
};
static preset_t controlsPresetCustom[43] = {
    { -1, -1, 0.0f, 2, &controlsCvars[0] },
    { -1, -1, 0.0f, 0, &controlsBinds[0] },
    { -1, -1, 0.0f, 0, &controlsBinds[1] },
    { -1, -1, 0.0f, 0, &controlsBinds[2] },
    { -1, -1, 0.0f, 0, &controlsBinds[3] },
    { -1, -1, 0.0f, 0, &controlsBinds[4] },
    { -1, -1, 0.0f, 0, &controlsBinds[5] },
    { -1, -1, 0.0f, 0, &controlsBinds[6] },
    { -1, -1, 0.0f, 0, &controlsBinds[7] },
    { -1, -1, 0.0f, 0, &controlsBinds[8] },
    { -1, -1, 0.0f, 0, &controlsBinds[9] },
    { -1, -1, 0.0f, 0, &controlsBinds[10] },
    { -1, -1, 0.0f, 0, &controlsBinds[11] },
    { -1, -1, 0.0f, 0, &controlsBinds[12] },
    { -1, -1, 0.0f, 0, &controlsBinds[13] },
    { -1, -1, 0.0f, 2, &controlsCvars[2] },
    { -1, -1, 0.0f, 2, &controlsCvars[1] },
    { -1, -1, 0.0f, 0, &controlsBinds[14] },
    { -1, -1, 0.0f, 0, &controlsBinds[15] },
    { -1, -1, 0.0f, 0, &controlsBinds[16] },
    { -1, -1, 0.0f, 2, &controlsCvars[3] },
    { -1, -1, 0.0f, 0, &controlsBinds[17] },
    { -1, -1, 0.0f, 0, &controlsBinds[18] },
    { -1, -1, 0.0f, 0, &controlsBinds[19] },
    { -1, -1, 0.0f, 0, &controlsBinds[20] },
    { -1, -1, 0.0f, 0, &controlsBinds[21] },
    { -1, -1, 0.0f, 0, &controlsBinds[22] },
    { -1, -1, 0.0f, 0, &controlsBinds[23] },
    { -1, -1, 0.0f, 0, &controlsBinds[24] },
    { -1, -1, 0.0f, 0, &controlsBinds[25] },
    { -1, -1, 0.0f, 1, &controlsCvars[4] },
    { -1, -1, 0.0f, 1, &controlsCvars[5] },
    { -1, -1, 0.0f, 1, &controlsCvars[6] },
    { -1, -1, 0.0f, 1, &controlsCvars[7] },
    { -1, -1, 0.0f, 1, &controlsCvars[8] },
    { -1, -1, 0.0f, 1, &controlsCvars[9] },
    { -1, -1, 0.0f, 0, &controlsBinds[26] },
    { -1, -1, 0.0f, 0, &controlsBinds[27] },
    { -1, -1, 0.0f, 0, &controlsBinds[28] },
    { -1, -1, 0.0f, 0, &controlsBinds[29] },
    { -1, -1, 0.0f, 0, &controlsBinds[30] },
    { -1, -1, 0.0f, 0, &controlsBinds[31] },
    { 0, 0, 0, 0, NULL }
};
static preset_t *controlsPresetTables[5] = { controlsPreset1, controlsPreset2, controlsPreset3, controlsPreset4,
    controlsPresetCustom };
