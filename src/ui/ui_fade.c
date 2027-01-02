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

extern int clsRealtime;
extern menu_t *menuStack[];
extern qhandle_t uiShader_white;
extern qhandle_t uiShader_fadelogo;

void Com_Error(int level, const char *fmt, ...);
int UI2_LerpColor(int from, int to, float frac);
void RE_StretchPic(float x, float y, float w, float h, float s1, float t1, float s2, float t2, int color, qhandle_t shader);
void DC_SetMasterVolume(float v);
void UI2_PopMenu(int a, int b);
void S_StopAllSounds(void);
void DC_StopCDTrack(void);
void UI2_PushMenu(menu_t *menu, int flags);

static void (*fadeFunc)(int arg);
static int fadeMode;
static int fadeArg;
static float fadeSpeed;

static void Fade_Draw(void);

static menu_t fadeMenu = {
    0, 0, NULL, NULL, Fade_Draw, 0, 0, 0, 0, 0, 0
};

void Fade_ComError(void)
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
        menuStack[fadeMenu.depth - 1]->draw();
    }

    t = (clsRealtime - fadeMenu.time) * fadeSpeed;

    if (fadeMode == 3) {
        if (t <= 1) {
            color = UI2_LerpColor(-1, 0xff606000, t);
            s0 = 0.5f - t * 0.5f;
            s1 = t * 0.5f + 0.5f;
        } else {
            color = UI2_LerpColor(0xff606000, 0, t - 1);
            s0 = 0 - (t - 1) * 1.0f;
            s1 = (t - 1) * 1.0f + 1;
        }
        shader = uiShader_fadelogo;
        vol = 1 - t * 0.5f;
    } else if (fadeMode == 1) {
        s0 = s1 = 0;
        color = UI2_LerpColor(0, 255, t);
        shader = uiShader_white;
        vol = 1 - t;
    } else {
        s0 = s1 = 0;
        color = UI2_LerpColor(255, 0, t);
        shader = uiShader_white;
        vol = t;
    }

    RE_StretchPic(0, 0, 640, 480, s0, s0, s1, s1, color, shader);
    DC_SetMasterVolume(vol);

    if ((fadeMode == 3 && t > 2.1f) || (fadeMode != 3 && t > 1.1f)) {
        UI2_PopMenu(1, -1);
        if (vol <= 0) {
            S_StopAllSounds();
            DC_StopCDTrack();
        }
        DC_SetMasterVolume(1);
        if (fadeFunc) {
            fadeFunc(fadeArg);
        }
    }
}

void Fade_Start(int mode, void (*func)(int arg), int arg)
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
        DC_SetMasterVolume(0);
    }
    UI2_PushMenu(&fadeMenu, 1);
}
