/* DC-only CENTER DISPLAY screen: the arrows move the picture offset, and START fades the screen out and exits. */
/* `clear` is a local, not a literal 0, because the disc's code holds it in a register for the gradient calls. */
#define NULL ((void *)0)

typedef int sfxHandle_t;
typedef int qhandle_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    int pad0[3];
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(int down, int key);
    int pad1[4];
    int depth;
} menu_t;

typedef struct {
    int pad[10];
} font_t;

extern clientStatic_t g_8c232be0;
extern int g_8c51f0dc;
extern int g_8c51f0e0;
extern int g_8c51f0e4;
extern qhandle_t g_8c525aa0;
extern menu_t *g_8c525b44[];
extern sfxHandle_t g_8c525c74;
extern font_t g_8c10d2f8;
extern font_t g_8c10d320;
extern font_t g_8c10d898;

void fn_8c0aef24(int x, int y, font_t *font, int color, int style, const char *str);
void fn_8c0af296(int x, int y, int w, int h, int color, qhandle_t shader);
void fn_8c0af39c(int x, int y, int w, int h, int color1, int color2, qhandle_t shader);
void fn_8c0af304(int x, int y, int w, int h, int color1, int color2, qhandle_t shader);
void fn_8c0ae7a0(menu_t *menu, int flags);
void fn_8c0ae69c(int a, int b);
void fn_8c0a029a(void);
void fn_8c056268(int x, int y);
void fn_8c0a0202(int a);

static void UI_CenterDisplay_Draw(void);
static int UI_CenterDisplay_Key(int down, int key);

static menu_t centerMenu = {
    {0, 0, 0}, NULL, UI_CenterDisplay_Draw, UI_CenterDisplay_Key, {0}, 0
};

static void UI_CenterDisplay_Draw(void)
{
    float alpha;
    int color;
    int clear;

    g_8c525b44[centerMenu.depth - 1]->draw();
    clear = 0;

    if (g_8c51f0e4 > 0) {
        alpha = (g_8c232be0.realtime - g_8c51f0e4) * 0.006f;
        if (alpha > 1) {
            alpha = 1;
            g_8c51f0e4 = clear;
        }
    } else if (g_8c51f0e4 < 0) {
        alpha = 1 - (g_8c232be0.realtime + g_8c51f0e4) * 0.006f;
        if (alpha < 0) {
            fn_8c0a029a();
            fn_8c0ae69c(1, -1);
            return;
        }
    } else {
        alpha = 1;
    }

    fn_8c0af296(0, 0, 640, 480, (int)(alpha * 192) | 0x10101800, g_8c525aa0);

    color = (int)(alpha * 255) | 0x66ff00;
    fn_8c0aef24(320, 214, &g_8c10d2f8, color, 8, "CENTER DISPLAY");
    fn_8c0aef24(320, 245, &g_8c10d320, color, 8, "PRESS START TO EXIT");

    fn_8c0af39c(160, 32, 160, 2, clear, 0xc0c0c0ff, g_8c525aa0);
    fn_8c0af39c(320, 32, 160, 2, 0xc0c0c0ff, clear, g_8c525aa0);
    fn_8c0af39c(160, 446, 160, 2, clear, 0xc0c0c0ff, g_8c525aa0);
    fn_8c0af39c(320, 446, 160, 2, 0xc0c0c0ff, clear, g_8c525aa0);
    fn_8c0af304(32, 120, 2, 120, clear, 0xc0c0c0ff, g_8c525aa0);
    fn_8c0af304(32, 240, 2, 120, 0xc0c0c0ff, clear, g_8c525aa0);
    fn_8c0af304(606, 120, 2, 120, clear, 0xc0c0c0ff, g_8c525aa0);
    fn_8c0af304(606, 240, 2, 120, 0xc0c0c0ff, clear, g_8c525aa0);

    color = (int)(alpha * 255) | 0xff770000;
    fn_8c0aef24(32, 213, &g_8c10d898, color, 18, "\x02");
    fn_8c0aef24(608, 213, &g_8c10d898, color, 20, "\x03");
    fn_8c0aef24(320, 28, &g_8c10d898, color, 24, "\x0b");
    fn_8c0aef24(320, 406, &g_8c10d898, color, 24, "\x0c");
}

static int UI_CenterDisplay_Key(int down, int key)
{
    int sound;

    (void)down;
    sound = 0;

    switch (key) {
    case 208:
    case 200:
    case 183:
    case 166:
    case 131:
    case 212:
        if (g_8c51f0e0 > -32) {
            g_8c51f0e0--;
            if (g_8c51f0e0 < -32) {
                g_8c51f0e0 = -32;
            }
            fn_8c056268(g_8c51f0dc, g_8c51f0e0);
            sound = g_8c525c74;
        }
        break;
    case 209:
    case 201:
    case 184:
    case 172:
    case 132:
    case 213:
        if (g_8c51f0e0 < 32) {
            g_8c51f0e0++;
            if (g_8c51f0e0 > 32) {
                g_8c51f0e0 = 32;
            }
            fn_8c056268(g_8c51f0dc, g_8c51f0e0);
            sound = g_8c525c74;
        }
        break;
    case 210:
    case 202:
    case 185:
    case 168:
    case 133:
        if (g_8c51f0dc > -32) {
            g_8c51f0dc--;
            if (g_8c51f0dc < -32) {
                g_8c51f0dc = -32;
            }
            fn_8c056268(g_8c51f0dc, g_8c51f0e0);
            sound = g_8c525c74;
        }
        break;
    case 211:
    case 203:
    case 186:
    case 170:
    case 134:
        if (g_8c51f0dc < 32) {
            g_8c51f0dc++;
            if (g_8c51f0dc > 32) {
                g_8c51f0dc = 32;
            }
            fn_8c056268(g_8c51f0dc, g_8c51f0e0);
            sound = g_8c525c74;
        }
        break;
    case 205:
    case 207:
    case 204:
    case 191:
    case 192:
    case 27:
    case 13:
        if (!g_8c51f0e4) {
            g_8c51f0e4 = -g_8c232be0.realtime;
        }
        break;
    }
    return sound;
}

void fn_8c09fd20(void)
{
    fn_8c0a0202(0);
    fn_8c0ae7a0(&centerMenu, 0);
    g_8c51f0e4 = g_8c232be0.realtime;
}
