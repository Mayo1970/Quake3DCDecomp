/* ui_confirm.c; the DC confirm box: YES/NO or OK over the menu below, answer passed to a callback. */
#ifdef __GNUC__
/* Host build only: fn_8c0b44c0 declares buf but never uses it. */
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

extern clientStatic_t g_8c232be0;
extern int g_8c525aa0;
extern int g_8c525ae8;
extern int g_8c525aec;
extern int g_8c525c74;
extern menu_t *g_8c525b44[];
extern font_t g_8c10d0f0;

void fn_8c0ae612(int sound);
void fn_8c0ae69c(int a, int b);
void fn_8c0ae4ec(int x, int y, int size, int color, int focus, char *text);
void fn_8c0ae7a0(menu_t *m, int a);
void fn_8c0ae066(menu_t *m, int id);
void fn_8c0adf18(menu_t *m);
void fn_8c0af296(int x, int y, int w, int h, int color, int shader);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
int fn_8c0ae092(menu_t *m, void *item, int key);

static void (*g_8c5269ec)(int id, int arg);
static char *g_8c5269f0;
static char *g_8c5269f4;
static int g_8c5269f8;
static int g_8c5269fc;
static int g_8c526a00;

static void fn_8c0b4434(void *ptr, int focus);
static int fn_8c0b4474(item_t *item, int key);
static void fn_8c0b44c0(void);
static int fn_8c0b45fa(void *item, int key);

static item_t g_8c10ea44 = { 105, 101, 250, 275, 1, (int (*)(void *, int))fn_8c0b4474, 0, (void (*)(void *, int))fn_8c0b4434 };
static item_t g_8c10ea64 = { 105, 100, 390, 275, 1, (int (*)(void *, int))fn_8c0b4474, 0, (void (*)(void *, int))fn_8c0b4434 };
static item_t g_8c10ea84 = { 105, 102, 320, 275, 1, (int (*)(void *, int))fn_8c0b4474, 0, (void (*)(void *, int))fn_8c0b4434 };
static void *g_8c10eaa4[2] = { NULL, NULL };
static menu_t g_8c10eaac = { 0, 0, g_8c10eaa4, NULL, fn_8c0b44c0, fn_8c0b45fa, 0, 0, { 0, 0 }, 0 };

static void fn_8c0b4434(void *ptr, int focus)
{
    item_t *item;
    int x;
    int y;
    char *text;
    int size;

    item = ptr;
    x = item->x;
    y = item->y;
    if (item == &g_8c10ea44) {
        text = "YES";
        size = 4;
    } else if (item == &g_8c10ea64) {
        text = "NO";
        size = 4;
    } else {
        text = "OK";
        size = 4;
    }
    fn_8c0ae4ec(x, y, size, 0, focus, text);
}

static int fn_8c0b4474(item_t *item, int key)
{
    if (g_8c5269f8) {
        return -1;
    }
    if (key == 100) {
        fn_8c0ae612(g_8c525c74);
        fn_8c0ae69c(5, -1);
        if (g_8c5269ec) {
            g_8c5269ec(item->id, g_8c526a00);
        }
        return -1;
    }
    return 0;
}

static void fn_8c0b44c0(void)
{
    char buf[128];
    float f;

    if (g_8c10eaac.depth > 0) {
        g_8c525b44[g_8c10eaac.depth - 1]->draw();
    }
    if (g_8c5269f8) {
        f = (g_8c232be0.realtime - g_8c5269f8) * 0.003f;
        if (f > 1) {
            f = 1;
            g_8c5269f8 = 0;
        }
    } else {
        f = 1;
    }
    fn_8c0af296(0, 0, 640, 480, 0 | (int)(96 * f), g_8c525aa0);
    fn_8c0af296(114, 133, 413, 214, 0x280000d0, g_8c525ae8);
    fn_8c0af296(109, 128, 423, 224, -1, g_8c525aec);
    if (g_8c5269f0 && !g_8c5269f4) {
        fn_8c0aef24(320, 220, &g_8c10d0f0, 0xc05900ff, 9, g_8c5269f0);
    } else {
        fn_8c0aef24(320, 208, &g_8c10d0f0, 0xc05900ff, 9, g_8c5269f0);
        fn_8c0aef24(320, 232, &g_8c10d0f0, 0xc05900ff, 9, g_8c5269f4);
    }
    fn_8c0adf18(&g_8c10eaac);
}

static int fn_8c0b45fa(void *item, int key)
{
    switch (key) {
    case 207:
    case 192:
    case 27:
        fn_8c0ae69c(4, -1);
        if (g_8c5269ec) {
            g_8c5269ec(103, g_8c526a00);
        }
        return 0;
    }
    return fn_8c0ae092(&g_8c10eaac, item, key);
}

void fn_8c0b46b4(char *text1, char *text2, int mode, int arg, void (*action)(int id, int arg))
{
    g_8c5269f0 = text1;
    g_8c5269f4 = text2;
    g_8c5269ec = action;
    g_8c526a00 = arg;
    if (mode == 0) {
        g_8c10eaa4[0] = &g_8c10ea84;
        g_8c10eaac.count = 1;
    } else {
        g_8c10eaa4[0] = &g_8c10ea44;
        g_8c10eaa4[1] = &g_8c10ea64;
        g_8c10eaac.count = 2;
    }
    g_8c5269f8 = g_8c232be0.realtime;
    fn_8c0ae7a0(&g_8c10eaac, 0);
    if (mode == 1) {
        fn_8c0ae066(&g_8c10eaac, 100);
    }
}
