/* ui_keyboard.c; the DC on-screen keyboard: 75-cell grid, shift and caps lock, slide-in, ENTER/CANCEL. */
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
    char *name;
    char *title;
    int flags;
    font_t *font;
    unsigned int color;
    unsigned int focuscolor;
    int maxchars;
    int width;
    int unknown32[2];
    int cursor;
    int blink;
    short buffer[64];
} mfield_t;

typedef struct {
    item_t generic;
    mfield_t field;
} field_t;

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
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    short ch;
    short key;
} kbkey_t;

extern clientStatic_t cls;
extern menu_t *menuStack[];
extern unsigned int textColorTable[];
extern int uiShader_white;
extern int uiShader_keyboard01;
extern int uiShader_keyboardsel;
extern int uiShader_keyboardsel_2;
extern int uiSound_move;
extern int uiSound_out;
extern font_t fontFixed_120x120;

double sin(double x);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void MField_SetText(mfield_t *f, int mode, short *text);
int UI2_FieldItemKey(field_t *f, void *m, int key);
void UI2_DrawFieldItem(field_t *f, int focus);
void UI2_DrawMenu(menu_t *m);
void UI2_DrawTextButton(int x, int y, int size, unsigned int color, int focus, char *text);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
unsigned int UI2_LerpColor(unsigned int from, unsigned int to, float frac);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);

static int Keyboard_GridKey(void *m, void *item, int down, int key);
static void Keyboard_GridDraw(void *item, int focus);
static int Keyboard_FieldCallback(void *item, int key);
static int Keyboard_Key(void *m, int key);
static void Keyboard_Draw(void);

static int keyboardActive;
static mfield_t *keyboardTarget;
static int keyboardSlideY;
static int keyboardCapsLock;
static int keyboardShift;
static int keyboardCursor;
static kbkey_t *keyboardCurrentKeys;
static int keyboardSlideTime;
static char keyboardTitle[128];
static void (*keyboardCallback)(int key);
static int keyboardResult;

static shaderinfo_t keyboardShaders[] = {
    { &uiShader_keyboard01, "ui/keyboard01" },
    { &uiShader_keyboardsel, "ui/keyboardsel" },
    { &uiShader_keyboardsel_2, "ui/keyboardsel_2" },
    { NULL, NULL }
};
static item_t keyboardGridItem = { 105, 100, 0, 0, 0, NULL, Keyboard_GridKey, Keyboard_GridDraw };
static field_t keyboardField = { { 103, 101, 88, 0, 1, Keyboard_FieldCallback, NULL, Keyboard_GridDraw }, { NULL,
    keyboardTitle, 2, &fontFixed_120x120, 0, 0, 64, 24, { 0, 0 }, 0, 0, { 0 } } };
static kbkey_t keyboardKeys[75] = {
    { 153, 149 }, { 154, 150 }, { 155, 151 }, { 156, 152 }, { 157, 153 },
    { 158, 154 }, { 159, 155 }, { 160, 156 }, { 161, 157 }, { 21, 138 },
    { 22, 139 }, { 29, 127 }, { 96, 96 }, { 49, 49 }, { 50, 50 },
    { 51, 51 }, { 52, 52 }, { 53, 53 }, { 54, 54 }, { 55, 55 },
    { 56, 56 }, { 57, 57 }, { 48, 48 }, { 45, 45 }, { 61, 61 },
    { 97, 97 }, { 98, 98 }, { 99, 99 }, { 100, 100 }, { 101, 101 },
    { 102, 102 }, { 103, 103 }, { 104, 104 }, { 105, 105 }, { 106, 106 },
    { 91, 91 }, { 93, 93 }, { 24, 128 }, { 107, 107 }, { 108, 108 },
    { 109, 109 }, { 110, 110 }, { 111, 111 }, { 112, 112 }, { 113, 113 },
    { 114, 114 }, { 115, 115 }, { 59, 59 }, { 39, 39 }, { 30, 13 },
    { 23, 137 }, { 116, 116 }, { 117, 117 }, { 118, 118 }, { 119, 119 },
    { 120, 120 }, { 121, 121 }, { 122, 122 }, { 44, 44 }, { 46, 46 },
    { 47, 47 }, { 92, 92 }, { 32, 27 }, { 32, 27 }, { 32, 27 },
    { 32, 27 }, { 2, 133 }, { 3, 134 }, { 32, 32 }, { 11, 131 },
    { 12, 132 }, { 32, 13 }, { 32, 13 }, { 32, 13 }, { 32, 13 }
};
static kbkey_t keyboardShiftKeys[75] = {
    { 153, 149 }, { 154, 150 }, { 155, 151 }, { 156, 152 }, { 157, 153 },
    { 158, 154 }, { 159, 155 }, { 160, 156 }, { 161, 157 }, { 21, 138 },
    { 22, 139 }, { 29, 127 }, { 126, 126 }, { 33, 33 }, { 64, 64 },
    { 35, 35 }, { 36, 36 }, { 37, 37 }, { 94, 94 }, { 38, 38 },
    { 42, 42 }, { 40, 40 }, { 41, 41 }, { 95, 95 }, { 43, 43 },
    { 65, 65 }, { 66, 66 }, { 67, 67 }, { 68, 68 }, { 69, 69 },
    { 70, 70 }, { 71, 71 }, { 72, 72 }, { 73, 73 }, { 74, 74 },
    { 123, 123 }, { 125, 125 }, { 24, 128 }, { 75, 75 }, { 76, 76 },
    { 77, 77 }, { 78, 78 }, { 79, 79 }, { 80, 80 }, { 81, 81 },
    { 82, 82 }, { 83, 83 }, { 58, 58 }, { 34, 34 }, { 30, 13 },
    { 23, 137 }, { 84, 84 }, { 85, 85 }, { 86, 86 }, { 87, 87 },
    { 88, 88 }, { 89, 89 }, { 90, 90 }, { 60, 60 }, { 62, 62 },
    { 63, 63 }, { 124, 124 }, { 32, 27 }, { 32, 27 }, { 32, 27 },
    { 32, 27 }, { 2, 133 }, { 3, 134 }, { 32, 32 }, { 11, 131 },
    { 12, 132 }, { 32, 13 }, { 32, 13 }, { 32, 13 }, { 32, 13 }
};
static kbkey_t *keyboardLayouts[2] = { keyboardKeys, keyboardShiftKeys };
static void *keyboardItems[] = { &keyboardGridItem };
static menu_t keyboardMenu = { 1, 1, keyboardItems, NULL, Keyboard_Draw, Keyboard_Key, NULL, 0, { 0, 0 }, 0 };

static void Keyboard_Close(int key)
{
    if (key == 13) {
        MField_SetText(keyboardTarget, 1, keyboardField.field.buffer);
        keyboardTarget->cursor = keyboardField.field.cursor;
    } else {
        MField_SetText(keyboardTarget, 0, NULL);
    }
    keyboardActive = 0;
    keyboardSlideTime = -cls.realtime;
    keyboardResult = key;
    UI2_PlaySound(uiSound_out);
}

static int Keyboard_GridKey(void *m, void *item, int down, int key)
{
    (void)m;
    (void)item;
    (void)down;
    (void)key;
    return 0;
}

static void Keyboard_GridDraw(void *item, int focus)
{
    char buf[2];
    int row;
    int i;
    int x;
    int y;
    int sel;
    int left;
    kbkey_t *e;
    unsigned int color;
    unsigned int c;

    (void)item;
    UI2_DrawPic(62, keyboardSlideY + 102, 516, 276, -1, uiShader_keyboard01);
    keyboardField.generic.y = keyboardSlideY + 115;
    UI2_DrawFieldItem(&keyboardField, focus);
    buf[1] = 0;
    e = keyboardCurrentKeys;
    x = 106;
    left = x;
    y = keyboardSlideY + 179;
    for (row = 0; row < 3; row++) {
        for (i = 0; i < 12; i++, e++, x += 37) {
            if (row == 0 && i <= 8) {
                buf[0] = e->ch;
                color = textColorTable[i & 7] & 0xffffff00;
                if (focus && e == &keyboardCurrentKeys[keyboardCursor]) {
                    c = UI2_LerpColor(color, color | 255, sin(cls.realtime * 0.013333333f) * 0.25f + 0.75f);
                    UI2_DrawPic(x - 7, y - 5, 33, 33, c, uiShader_keyboardsel_2);
                } else {
                    UI2_DrawPic(x - 7, y - 5, 33, 33, color | 255, uiShader_keyboardsel_2);
                }
                UI2_DrawPic(x - 7, y - 5, 33, 33, 0xa0a0a0ff, uiShader_keyboardsel);
                UI2_DrawString(x, y, &fontFixed_120x120, 255, 2, buf);
            } else {
                buf[0] = e->ch;
                if (focus && e == &keyboardCurrentKeys[keyboardCursor]) {
                    c = UI2_LerpColor(0xc0590000, 0xc05900ff, sin(cls.realtime * 0.013333333f) * 0.25f + 0.75f);
                    UI2_DrawPic(x - 7, y - 5, 33, 33, c, uiShader_keyboardsel_2);
                } else {
                    UI2_DrawPic(x - 7, y - 5, 33, 33, 80, uiShader_keyboardsel_2);
                }
                UI2_DrawPic(x - 7, y - 5, 33, 33, 0xa0a0a0ff, uiShader_keyboardsel);
                UI2_DrawString(x, y, &fontFixed_120x120, 0xa0a0a0ff, 2, buf);
            }
        }
        x = left;
        y += 60;
        e += 13;
    }
    e = keyboardCurrentKeys + 12;
    x = 88;
    left = x;
    y = keyboardSlideY + 209;
    for (row = 0; row < 3; row++) {
        for (i = 0; i < 13; i++, e++, x += 37) {
            if (row == 2 && (i < 4 || i > 8)) {
                continue;
            }
            buf[0] = e->ch;
            if (focus && e == &keyboardCurrentKeys[keyboardCursor]) {
                c = UI2_LerpColor(0xc0590000, 0xc05900ff, sin(cls.realtime * 0.013333333f) * 0.25f + 0.75f);
                UI2_DrawPic(x - 7, y - 5, 33, 33, c, uiShader_keyboardsel_2);
            } else {
                UI2_DrawPic(x - 7, y - 5, 33, 33, 80, uiShader_keyboardsel_2);
            }
            UI2_DrawPic(x - 7, y - 5, 33, 33, 0xa0a0a0ff, uiShader_keyboardsel);
            UI2_DrawString(x, y, &fontFixed_120x120, 0xa0a0a0ff, 2, buf);
        }
        x = left;
        y = y + 60;
        e += 12;
    }
    sel = focus && keyboardCursor >= 62 && keyboardCursor <= 65;
    UI2_DrawTextButton(154, keyboardSlideY + 335, 6, 0x202020ff, sel, "CANCEL");
    sel = focus && keyboardCursor >= 71 && keyboardCursor <= 74;
    UI2_DrawTextButton(485, keyboardSlideY + 335, 6, 0x202020ff, sel, "ENTER\x1e");
}

static int Keyboard_FieldCallback(void *item, int key)
{
    (void)item;
    (void)key;
    (void)sizeof(keyboardLayouts);
    return -1;
}

static int Keyboard_Key(void *m, int key)
{
    int sound;
    int k;

    if (keyboardSlideTime) {
        return 0;
    }
    sound = 0;
    switch (key) {
    case 195:
        UI2_FieldItemKey(&keyboardField, m, 127);
        sound = uiSound_move;
        break;
    case 207:
    case 27:
    case 192:
    case 204:
        Keyboard_Close(27);
        break;
    case 13:
    case 174:
        Keyboard_Close(13);
        break;
    case 208:
    case 200:
    case 183:
        if (keyboardCursor >= 62 && keyboardCursor <= 65) {
            keyboardCursor = 50;
        } else if (keyboardCursor >= 71 && keyboardCursor <= 74) {
            keyboardCursor = 61;
        } else {
            if (!(keyboardCursor >= 12 && keyboardCursor <= 23) && !(keyboardCursor >= 37 && keyboardCursor <= 48)
                && !(keyboardCursor >= 62 && keyboardCursor <= 73)) {
                keyboardCursor--;
            }
            keyboardCursor = (keyboardCursor + 63) % 75;
        }
        sound = uiSound_move;
        break;
    case 209:
    case 201:
    case 184:
        if (keyboardCursor >= 62 && keyboardCursor <= 65) {
            keyboardCursor = 0;
        } else if (keyboardCursor >= 71 && keyboardCursor <= 74) {
            keyboardCursor = 11;
        } else {
            if ((keyboardCursor >= 12 && keyboardCursor <= 23) || (keyboardCursor >= 37 && keyboardCursor <= 48)
                || (keyboardCursor >= 62 && keyboardCursor <= 73)) {
                keyboardCursor++;
            }
            keyboardCursor = (keyboardCursor + 12) % 75;
        }
        sound = uiSound_move;
        break;
    case 210:
    case 202:
    case 185:
        if (keyboardCursor == 0) {
            keyboardCursor = 11;
        } else if (keyboardCursor == 12) {
            keyboardCursor = 24;
        } else if (keyboardCursor == 25) {
            keyboardCursor = 36;
        } else if (keyboardCursor == 37) {
            keyboardCursor = 49;
        } else if (keyboardCursor == 50) {
            keyboardCursor = 61;
        } else if (keyboardCursor >= 62 && keyboardCursor <= 65) {
            keyboardCursor = 71;
        } else if (keyboardCursor >= 71 && keyboardCursor <= 74) {
            keyboardCursor = 70;
        } else {
            keyboardCursor--;
        }
        sound = uiSound_move;
        break;
    case 211:
    case 203:
    case 186:
        if (keyboardCursor == 11) {
            keyboardCursor = 0;
        } else if (keyboardCursor == 24) {
            keyboardCursor = 12;
        } else if (keyboardCursor == 36) {
            keyboardCursor = 25;
        } else if (keyboardCursor == 49) {
            keyboardCursor = 37;
        } else if (keyboardCursor == 61) {
            keyboardCursor = 50;
        } else if (keyboardCursor >= 62 && keyboardCursor <= 65) {
            keyboardCursor = 66;
        } else if (keyboardCursor >= 71 && keyboardCursor <= 74) {
            keyboardCursor = 65;
        } else {
            keyboardCursor++;
        }
        sound = uiSound_move;
        break;
    case 205:
    case 191:
        k = keyboardCurrentKeys[keyboardCursor].key;
        key = k;
        switch (key) {
        case 128:
            keyboardCapsLock ^= 1;
            if (!keyboardCapsLock) {
                keyboardCurrentKeys = keyboardKeys;
            } else {
                keyboardCurrentKeys = keyboardShiftKeys;
            }
            sound = uiSound_move;
            break;
        case 137:
            keyboardShift = 1;
            keyboardCurrentKeys = keyboardShiftKeys;
            sound = uiSound_move;
            break;
        case 27:
        case 13:
            Keyboard_Close(key);
            break;
        case 131:
        case 132:
            keyboardShift = 0;
            keyboardCapsLock = 0;
            if (keyboardCurrentKeys == keyboardKeys) {
                keyboardCurrentKeys = keyboardShiftKeys;
            } else if (keyboardCurrentKeys == keyboardShiftKeys) {
                keyboardCurrentKeys = keyboardKeys;
            }
            sound = uiSound_move;
            break;
        default:
            UI2_FieldItemKey(&keyboardField, m, key);
            if (keyboardShift) {
                keyboardShift = 0;
                keyboardCurrentKeys = keyboardKeys;
            }
            sound = uiSound_move;
            break;
        }
        break;
    default:
        UI2_FieldItemKey(&keyboardField, m, key);
        break;
    }
    keyboardField.field.blink = 0;
    return sound;
}

static void Keyboard_Draw(void)
{
    float f;

    if (keyboardMenu.depth > 0) {
        menuStack[keyboardMenu.depth - 1]->draw();
    }
    if (keyboardSlideTime > 0) {
        f = (cls.realtime - keyboardSlideTime) * 0.0015f;
        if (f > 1) {
            f = 1;
            keyboardSlideTime = 0;
        }
    } else if (keyboardSlideTime < 0) {
        f = 1 - (cls.realtime + keyboardSlideTime) * 0.0015f;
        if (f < 0) {
            f = 0;
            keyboardSlideTime = 0;
            UI2_PopMenu(1, -1);
            if (keyboardCallback) {
                keyboardCallback(keyboardResult);
            }
        }
    } else {
        f = 1;
    }
    keyboardSlideY = 378 - f * 378;
    UI2_DrawPic(0, 0, 640, 480, (int)(f * 160) | 0x2000, uiShader_white);
    UI2_DrawMenu(&keyboardMenu);
}

void Keyboard_Open(mfield_t *src, void (*callback)(int key))
{
    unsigned int color;

    UI2_RegisterShaders(keyboardShaders);
    if (src->name) {
        Com_sprintf(keyboardTitle, 128, "^5ENTER CHARACTERS FOR \"%s\"", src->name);
    }
    keyboardField.field.flags = src->flags & 0x7f240;
    keyboardField.field.maxchars = src->maxchars;
    if (keyboardField.field.maxchars > 64) {
        keyboardField.field.maxchars = 64;
    }
    if (keyboardField.field.flags & 512) {
        color = 0xa0a0a0ff;
    } else {
        keyboardField.field.flags |= 1024;
        color = 0xa5c1ffff;
    }
    keyboardField.field.color = color;
    keyboardField.field.focuscolor = color;
    MField_SetText(&keyboardField.field, 1, src->buffer);
    keyboardField.field.cursor = src->cursor;
    keyboardTarget = src;
    keyboardActive = 1;
    keyboardCurrentKeys = keyboardKeys;
    keyboardCursor = 0;
    keyboardSlideTime = cls.realtime;
    keyboardCapsLock = 0;
    keyboardShift = 0;
    keyboardCallback = callback;
    UI2_PushMenu(&keyboardMenu, 0);
}
