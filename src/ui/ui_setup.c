/* DC setup hub: a carousel of five icons (player, controls, sound, VMU, exit). */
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
    int width;
    int height;
    int *shader;
} icon_t;

typedef struct {
    int unknown0;
} font_t;

typedef struct {
    char pad0[156];
    int frametime;
    int realtime;
} clientStatic_t;

extern clientStatic_t g_8c232be0;
extern int g_8c525b04;
extern int g_8c525b08;
extern int g_8c525b24;
extern int g_8c525b28;
extern int g_8c525b70;
extern int g_8c525b74;
extern int g_8c525b78;
extern int g_8c525b7c;
extern int g_8c525b80;
extern int g_8c525b84;
extern int g_8c525b88;
extern font_t g_8c10d118;

double sin(double x);
double cos(double x);
char *va(char *format, ...);
void fn_8c0a5722(int player, int a);
void fn_8c0a84e8(int player);
void fn_8c0a9588(void);
void fn_8c09bfdc(int player, int a);
void fn_8c0ae69c(int a, int b);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
void fn_8c0af296(int x, int y, int w, int h, int color, int shader);
int fn_8c0aed34(int from, int to, float frac);
void fn_8c0ada14(helpbox_t *box);
void fn_8c0b65a4(void);
void fn_8c0adee0(char *title);
void fn_8c0ae408(int a, int b, int c, int d, int e, int f, char *text);
void fn_8c0adf18(menu_t *m);
void fn_8c0ae940(shaderinfo_t *shaders);
void fn_8c0ae7a0(menu_t *m, int a);

static shaderinfo_t g_8c10c510[12];
static item_t g_8c10c570;
static item_t g_8c10c590;
static item_t g_8c10c5b0;
static item_t g_8c10c5d0;
static item_t g_8c10c5f0;
static helpbox_t g_8c10c610;
static menu_t g_8c10c668;
static char *g_8c10c694[5];
static char *g_8c10c6a8[5];
static icon_t g_8c10c6bc[5];
static int g_8c10c6f8[5];

static int g_8c522eac;
static float g_8c522eb0;
static int g_8c522eb4;

static int fn_8c0a96c0(item_t *item, int key)
{
    int next;
    char *help;

    if (g_8c522eb0) {
        return -1;
    }
    next = -1;
    help = NULL;
    switch (item->id) {
    case 100:
        if (key == 103) {
            help = g_8c10c6a8[4];
            next = 104;
        } else if (key == 104) {
            help = g_8c10c6a8[1];
            next = 101;
        } else if (key == 100) {
            fn_8c0a5722(g_8c522eb4, g_8c522eac);
        }
        break;
    case 101:
        if (key == 103) {
            help = g_8c10c6a8[0];
            next = 100;
        } else if (key == 104) {
            help = g_8c10c6a8[2];
            next = 102;
        } else if (key == 100) {
            fn_8c0a84e8(g_8c522eb4);
        }
        break;
    case 102:
        if (key == 103) {
            help = g_8c10c6a8[1];
            next = 101;
        } else if (key == 104) {
            help = g_8c10c6a8[3];
            next = 103;
        } else if (key == 100) {
            fn_8c0a9588();
        }
        break;
    case 103:
        if (key == 103) {
            help = g_8c10c6a8[2];
            next = 102;
        } else if (key == 104) {
            help = g_8c10c6a8[4];
            next = 104;
        } else if (key == 100) {
            fn_8c09bfdc(g_8c522eb4, 49);
        }
        break;
    case 104:
        if (key == 103) {
            help = g_8c10c6a8[3];
            next = 103;
        } else if (key == 104) {
            help = g_8c10c6a8[0];
            next = 100;
        } else if (key == 100) {
            fn_8c0ae69c(0, -1);
        }
        break;
    }
    if (key == 103) {
        g_8c522eb0 = 1.2566358447f;
    } else if (key == 104) {
        g_8c522eb0 = -1.2566358447f;
    }
    if (help) {
        g_8c10c610.text = help;
        fn_8c0ada14(&g_8c10c610);
    }
    return next;
}

static void fn_8c0a981c(void)
{
    float fx;
    float a;
    int color;
    float w;
    float h;
    int *p;
    float scale;
    float y;
    int i;
    float base;
    float x;
    float fy;
    float c;
    float z;

    fn_8c0b65a4();
    fn_8c0ae408(85, 95, 89, 290, 470, 90, "SETUP");
    fn_8c0adee0(va("PLAYER %d", g_8c522eb4 + 1));
    if (g_8c522eb0 > 0) {
        g_8c522eb0 -= g_8c232be0.frametime * 0.003f;
        if (g_8c522eb0 < 0) {
            g_8c522eb0 = 0;
        }
    } else if (g_8c522eb0 < 0) {
        g_8c522eb0 += g_8c232be0.frametime * 0.003f;
        if (g_8c522eb0 > 0) {
            g_8c522eb0 = 0;
        }
    }
    base = g_8c10c668.cursor * 72 * 0.0174532765f + g_8c522eb0 + 1.5707949995f;
    for (p = g_8c10c6f8; p < &g_8c10c6f8[5]; p++) {
        i = (g_8c10c668.cursor + *p) % 5;
        a = i * 72 * 0.0174532765f - base;
        c = cos(a) * 200;
        z = sin(a) * 200 + 500;
        w = g_8c10c6bc[i].width;
        h = g_8c10c6bc[i].height;
        scale = 1.0f / z;
        fx = scale * (c - w / 2);
        fy = h / 2 * scale;
        h = h * scale;
        w = w * scale;
        h *= 320;
        w = w * 320;
        x = 320 + 320 * fx;
        y = 220 - fy * 240;
        color = fn_8c0aed34(0, -1, scale * 270);
        fn_8c0af296(x, y, w, h, color, *g_8c10c6bc[i].shader);
    }
    if (!g_8c522eb0) {
        c = sin(g_8c232be0.realtime * 0.0133333331f) * 0.15f + 0.85f;
        color = fn_8c0aed34(0, 0xff770070, c);
        fn_8c0af296(201, 186, 38, 107, color, g_8c525b84);
        fn_8c0af296(401, 186, 38, 107, color, g_8c525b88);
        fn_8c0aef24(320, 350, &g_8c10d118, 0xff7700ff, 24, g_8c10c694[g_8c10c668.cursor]);
    }
    fn_8c0adf18(&g_8c10c668);
}

static void fn_8c0a9af0(void)
{
    fn_8c0ada14(&g_8c10c610);
    g_8c522eb0 = 0;
}

static shaderinfo_t g_8c10c510[12] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525b70, "ui/setup/control" },
    { &g_8c525b74, "ui/setup/player" },
    { &g_8c525b78, "ui/setup/speaker" },
    { &g_8c525b7c, "ui/setup/exit" },
    { &g_8c525b80, "ui/setup/vmu" },
    { &g_8c525b84, "ui/setup/arrow_left" },
    { &g_8c525b88, "ui/setup/arrow_right" },
    { NULL, NULL }
};

static item_t g_8c10c570 = { 105, 100, 0, 0, 0, (int (*)(void *, int))fn_8c0a96c0, 0, NULL };
static item_t g_8c10c590 = { 105, 101, 0, 0, 0, (int (*)(void *, int))fn_8c0a96c0, 0, NULL };
static item_t g_8c10c5b0 = { 105, 102, 0, 0, 0, (int (*)(void *, int))fn_8c0a96c0, 0, NULL };
static item_t g_8c10c5d0 = { 105, 103, 0, 0, 0, (int (*)(void *, int))fn_8c0a96c0, 0, NULL };
static item_t g_8c10c5f0 = { 105, 104, 0, 0, 0, (int (*)(void *, int))fn_8c0a96c0, 0, NULL };
static helpbox_t g_8c10c610 = { 102, 105, 0, 415, 16, { 0, 0, 0 }, NULL, 0, 26, { 0, 0, 0, 0 } };
static void *g_8c10c64c[] = { &g_8c10c570, &g_8c10c590, &g_8c10c5b0, &g_8c10c5d0, &g_8c10c5f0, &g_8c10c610, NULL };
static menu_t g_8c10c668 = { 1, 6, g_8c10c64c, fn_8c0a9af0, fn_8c0a981c, 0, 0, 0, { 0, 0 }, 0 };
static char *g_8c10c694[5] = { "PLAYER", "CONTROLS", "SOUND", "VMU", "EXIT" };
static char *g_8c10c6a8[5] = {
    "^/PRESS ^1\023^/ OR ENTER TO SETUP YOUR CHARACTER'S ATTRIBUTES. ",
    "^/PRESS ^1\023^/ OR ENTER TO CUSTOMIZE YOUR CONTROLLER AND KEYBOARD SETTINGS. ",
    "^/PRESS ^1\023^/ OR ENTER TO SET THE AUDIO VOLUMES. ",
    "^/PRESS ^1\023^/ OR ENTER TO SAVE OR LOAD YOUR SETTINGS. ",
    "^/PRESS ^1\023^/ OR ENTER TO EXIT THE SETUP MENU. "
};
static icon_t g_8c10c6bc[5] = {
    { 87, 178, &g_8c525b74 },
    { 135, 142, &g_8c525b70 },
    { 125, 153, &g_8c525b78 },
    { 125, 140, &g_8c525b80 },
    { 154, 143, &g_8c525b7c }
};
static int g_8c10c6f8[5] = { 2, 3, 1, 4, 0 };

void fn_8c0a9b04(int player, int a)
{
    g_8c522eb4 = player;
    g_8c522eac = a;
    fn_8c0ae940(g_8c10c510);
    g_8c10c610.text = g_8c10c6a8[0];
    fn_8c0ae7a0(&g_8c10c668, 0);
}
