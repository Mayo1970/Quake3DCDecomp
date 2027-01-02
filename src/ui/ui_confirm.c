/* ui_confirm.c; the DC confirm box: YES/NO or OK over the menu below, answer passed to a callback. */
#ifdef __GNUC__
/* Host build only: Confirm_Draw declares buf but never uses it. */
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif
#define NULL ((void *)0)

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *item, int key);
    int unknown24;
    void (*draw)(void *item, int focus);
} item_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(void *item, int key);
    int unknown24;
    int cursor;
    int unknown32[2];
    int depth;
} menu_t;

typedef struct {
    int unknown0;
} font_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

extern clientStatic_t cls;
extern int uiShader_white;
extern int uiShader_disconnectlayer01;
extern int uiShader_dialog;
extern int uiSound_move;
extern menu_t *menuStack[];
extern font_t fontProp_67x50;

void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
void UI2_DrawTextButton(int x, int y, int size, int color, int focus, char *text);
void UI2_PushMenu(menu_t *m, int a);
void UI2_SetCursorToId(menu_t *m, int id);
void UI2_DrawMenu(menu_t *m);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
int UI2_DefaultKey(menu_t *m, void *item, int key);

static void (*confirmAction)(int id, int arg);
static char *confirmText1;
static char *confirmText2;
static int confirmFadeTime;
static int g_8c5269fc;
static int confirmArg;

static void Confirm_DrawItem(void *ptr, int focus);
static int Confirm_ItemKey(item_t *item, int key);
static void Confirm_Draw(void);
static int Confirm_Key(void *item, int key);

static item_t confirmYesItem = { 105, 101, 250, 275, 1, (int (*)(void *, int))Confirm_ItemKey, 0, (void (*)(void *,
    int))Confirm_DrawItem };
static item_t confirmNoItem = { 105, 100, 390, 275, 1, (int (*)(void *, int))Confirm_ItemKey, 0, (void (*)(void *,
    int))Confirm_DrawItem };
static item_t confirmOkItem = { 105, 102, 320, 275, 1, (int (*)(void *, int))Confirm_ItemKey, 0, (void (*)(void *,
    int))Confirm_DrawItem };
static void *confirmItems[2] = { NULL, NULL };
static menu_t confirmMenu = { 0, 0, confirmItems, NULL, Confirm_Draw, Confirm_Key, 0, 0, { 0, 0 }, 0 };

static void Confirm_DrawItem(void *ptr, int focus)
{
    item_t *item;
    int x;
    int y;
    char *text;
    int size;

    item = ptr;
    x = item->x;
    y = item->y;
    if (item == &confirmYesItem) {
        text = "YES";
        size = 4;
    } else if (item == &confirmNoItem) {
        text = "NO";
        size = 4;
    } else {
        text = "OK";
        size = 4;
    }
    UI2_DrawTextButton(x, y, size, 0, focus, text);
}

static int Confirm_ItemKey(item_t *item, int key)
{
    if (confirmFadeTime) {
        return -1;
    }
    if (key == 100) {
        UI2_PlaySound(uiSound_move);
        UI2_PopMenu(5, -1);
        if (confirmAction) {
            confirmAction(item->id, confirmArg);
        }
        return -1;
    }
    return 0;
}

static void Confirm_Draw(void)
{
    char buf[128];
    float f;

    if (confirmMenu.depth > 0) {
        menuStack[confirmMenu.depth - 1]->draw();
    }
    if (confirmFadeTime) {
        f = (cls.realtime - confirmFadeTime) * 0.003f;
        if (f > 1) {
            f = 1;
            confirmFadeTime = 0;
        }
    } else {
        f = 1;
    }
    UI2_DrawPic(0, 0, 640, 480, 0 | (int)(96 * f), uiShader_white);
    UI2_DrawPic(114, 133, 413, 214, 0x280000d0, uiShader_disconnectlayer01);
    UI2_DrawPic(109, 128, 423, 224, -1, uiShader_dialog);
    if (confirmText1 && !confirmText2) {
        UI2_DrawString(320, 220, &fontProp_67x50, 0xc05900ff, 9, confirmText1);
    } else {
        UI2_DrawString(320, 208, &fontProp_67x50, 0xc05900ff, 9, confirmText1);
        UI2_DrawString(320, 232, &fontProp_67x50, 0xc05900ff, 9, confirmText2);
    }
    UI2_DrawMenu(&confirmMenu);
}

static int Confirm_Key(void *item, int key)
{
    switch (key) {
    case 207:
    case 192:
    case 27:
        UI2_PopMenu(4, -1);
        if (confirmAction) {
            confirmAction(103, confirmArg);
        }
        return 0;
    }
    return UI2_DefaultKey(&confirmMenu, item, key);
}

void Confirm_Open(char *text1, char *text2, int mode, int arg, void (*action)(int id, int arg))
{
    confirmText1 = text1;
    confirmText2 = text2;
    confirmAction = action;
    confirmArg = arg;
    if (mode == 0) {
        confirmItems[0] = &confirmOkItem;
        confirmMenu.count = 1;
    } else {
        confirmItems[0] = &confirmYesItem;
        confirmItems[1] = &confirmNoItem;
        confirmMenu.count = 2;
    }
    confirmFadeTime = cls.realtime;
    UI2_PushMenu(&confirmMenu, 0);
    if (mode == 1) {
        UI2_SetCursorToId(&confirmMenu, 100);
    }
}
