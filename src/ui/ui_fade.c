/* DC screen fade: a menu layer that draws a fading quad and then calls back. */
#define NULL ((void *)0)

typedef int qhandle_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(void *m, int key);
    void (*key2)(void *item, int key);
    int cursor;
    int time;
    int unknown36;
    int depth;
} menu_t;

extern int g_8c232c80;
extern menu_t *g_8c525b44[];
extern qhandle_t g_8c525aa0;
extern qhandle_t g_8c525be8;

void Com_Error(int level, const char *fmt, ...);
int fn_8c0aed34(int from, int to, float frac);
void fn_8c07c7ec(float x, float y, float w, float h, float s1, float t1, float s2, float t2, int color, qhandle_t shader);
void fn_8c0540ce(float v);
void fn_8c0ae69c(int a, int b);
void fn_8c050b08(void);
void fn_8c053f16(void);
void fn_8c0ae7a0(menu_t *menu, int flags);

static void (*fadeFunc)(int arg);
static int fadeMode;
static int fadeArg;
static float fadeSpeed;

static void Fade_Draw(void);

static menu_t fadeMenu = {
    0, 0, NULL, NULL, Fade_Draw, 0, 0, 0, 0, 0, 0
};

void fn_8c0a858c(void)
{
    Com_Error(4, 0);
}

static void Fade_Draw(void)
{
    float t;
    float vol;
    float s0;
    float s1;
    int color;
    qhandle_t shader;

    if (fadeMenu.depth > 0) {
        g_8c525b44[fadeMenu.depth - 1]->draw();
    }

    t = (g_8c232c80 - fadeMenu.time) * fadeSpeed;

    if (fadeMode == 3) {
        if (t <= 1) {
            color = fn_8c0aed34(-1, 0xff606000, t);
            s0 = 0.5f - t * 0.5f;
            s1 = t * 0.5f + 0.5f;
        } else {
            color = fn_8c0aed34(0xff606000, 0, t - 1);
            s0 = 0 - (t - 1) * 1.0f;
            s1 = (t - 1) * 1.0f + 1;
        }
        shader = g_8c525be8;
        vol = 1 - t * 0.5f;
    } else if (fadeMode == 1) {
        s0 = s1 = 0;
        color = fn_8c0aed34(0, 255, t);
        shader = g_8c525aa0;
        vol = 1 - t;
    } else {
        s0 = s1 = 0;
        color = fn_8c0aed34(255, 0, t);
        shader = g_8c525aa0;
        vol = t;
    }

    fn_8c07c7ec(0, 0, 640, 480, s0, s0, s1, s1, color, shader);
    fn_8c0540ce(vol);

    if ((fadeMode == 3 && t > 2.1f) || (fadeMode != 3 && t > 1.1f)) {
        fn_8c0ae69c(1, -1);
        if (vol <= 0) {
            fn_8c050b08();
            fn_8c053f16();
        }
        fn_8c0540ce(1);
        if (fadeFunc) {
            fadeFunc(fadeArg);
        }
    }
}

void fn_8c0a8732(int mode, void (*func)(int arg), int arg)
{
    fadeMode = mode;
    fadeFunc = func;
    fadeArg = arg;
    if (fadeMode == 3) {
        fadeSpeed = 0.001f;
    } else {
        fadeSpeed = 0.002f;
    }
    if (fadeMode == 2) {
        fn_8c0540ce(0);
    }
    fn_8c0ae7a0(&fadeMenu, 1);
}
