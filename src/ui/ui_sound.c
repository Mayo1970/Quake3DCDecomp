/* ui_sound.c; the DC sound setup menu (music and effects volume, stereo), not the 1.17 one. In game it slides
   in over the pause screen and adds the CD track slider. */
#ifdef __GNUC__
/* Host build only: initializers here omit trailing zero fields. */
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
    int unknown24;
    void (*draw)(void *item, int focus);
} item_t;

typedef struct {
    item_t generic;
    int width;
    int unknown36;
    float maxvalue;
    float step;
    float curvalue;
} slider_t;

typedef struct {
    item_t generic;
    int curvalue;
} radio_t;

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
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    char pad[0x17c];
    int track;
} cgs_t;

extern cvar_t *cl_paused;
extern clientStatic_t g_8c232be0;
extern cgs_t g_8c17d7a0;
extern int g_8c525aa0;
extern int g_8c525b04;
extern int g_8c525b08;
extern int g_8c525b24;
extern int g_8c525b28;
extern int g_8c525b8c;
extern int g_8c525b90;
extern menu_t *g_8c525b44[];
extern font_t g_8c10d0f0;
extern font_t g_8c10d7d0;

void Cvar_SetValue(const char *name, float value);
float Cvar_VariableValue(const char *name);
char *va(char *format, ...);
void fn_8c054018(float volume, float music, int stereo);
int fn_8c053fea(void);
void fn_8c054012(int track);
void fn_8c0ae69c(int a, int b);
void fn_8c0a029a(void);
void fn_8c0a0202(int a);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
void fn_8c0af296(int x, int y, int w, int h, int color, int shader);
int fn_8c0aed34(int from, int to, float frac);
void fn_8c0ae4ec(int x, int y, int size, int color, int focus, char *text);
void fn_8c0ada14(helpbox_t *box);
void fn_8c0adac8(helpbox_t *box);
void fn_8c0b65a4(void);
void fn_8c0adee0(char *title);
void fn_8c0ae408(int a, int b, int c, int d, int e, int f, char *text);
void fn_8c0adf18(menu_t *m);
void fn_8c09fecc(int x, int y, int w, int h, char *text);
int fn_8c0ae092(menu_t *m, void *item, int key);
void fn_8c0ae940(shaderinfo_t *shaders);
void fn_8c0ae7a0(menu_t *m, int a);
void fn_8c0ae066(menu_t *m, int id);

static slider_t g_8c10c3a4;
static slider_t g_8c10c3d8;
static slider_t g_8c10c40c;
static radio_t g_8c10c440;
static item_t g_8c10c464;
static helpbox_t g_8c10c484;
static menu_t g_8c10c4d4;
static char *g_8c10c500[4];

static int g_8c522ea4;
static int g_8c522ea8;

static void fn_8c0a8fc4(void)
{
    Cvar_SetValue("s_musicvolume", g_8c10c3d8.curvalue);
    Cvar_SetValue("s_volume", g_8c10c40c.curvalue);
    Cvar_SetValue("s_stereo", g_8c10c440.curvalue);
    fn_8c054018(g_8c10c40c.curvalue, g_8c10c3d8.curvalue, g_8c10c440.curvalue);
}

static void fn_8c0a8ffc(void)
{
    int t;

    if (!cl_paused->integer) {
        fn_8c0ae69c(0, -1);
        return;
    }
    t = fn_8c053fea();
    if (t != (int)g_8c10c3a4.curvalue) {
        g_8c17d7a0.track = g_8c10c3a4.curvalue + 1;
        fn_8c054012(g_8c10c3a4.curvalue);
    }
    fn_8c0a029a();
    g_8c522ea4 = -g_8c232be0.realtime;
}

static void fn_8c0a9052(slider_t *s, int focus)
{
    char *text;
    int color;
    int style;
    int x;
    int y;
    float frac;

    if (s->generic.id == 101) {
        text = "MUSIC";
    } else if (s->generic.id == 102) {
        text = "EFFECTS";
    } else {
        if (!cl_paused->integer) {
            return;
        }
        if (!s->curvalue) {
            text = "TRACK --";
        } else {
            text = va("TRACK %d", (int)s->curvalue);
        }
    }
    if (focus) {
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 0x707070ff;
        style = 8;
    }
    fn_8c0aef24(g_8c522ea8 + 320, s->generic.y - 20, &g_8c10d0f0, color, style, text);

    x = s->generic.x + g_8c522ea8;
    y = s->generic.y;
    frac = s->curvalue / s->maxvalue;

    if (s->generic.id != 100) {
        color = fn_8c0aed34(0xff000020, 0x00ff0070, frac);
    } else {
        color = 0xff30;
    }
    fn_8c0af296(x + 10, y + 4, 225, 12, color, g_8c525aa0);
    fn_8c0af296(x, y, 245, 21, -1, g_8c525b8c);
    fn_8c0af296(x + 21 + frac * 195, y - 2, 9, 25, -1, g_8c525b90);
}

static void fn_8c0a91ba(void *item, int focus)
{
    int color;
    int style;

    (void)item;
    if (focus) {
        color = 0xff7700ff;
        style = 18;
    } else {
        color = 0x707070ff;
        style = 2;
    }
    if (g_8c10c440.curvalue) {
        fn_8c0aef24(g_8c522ea8 + 246, g_8c10c440.generic.y, &g_8c10d0f0, color, style, "STEREO");
        fn_8c0aef24(g_8c522ea8 + 211, g_8c10c440.generic.y - 10, &g_8c10d7d0, color, style, "\016     \015");
    } else {
        fn_8c0aef24(g_8c522ea8 + 270, g_8c10c440.generic.y, &g_8c10d0f0, color, style, "MONO");
        fn_8c0aef24(g_8c522ea8 + 235, g_8c10c440.generic.y - 10, &g_8c10d7d0, color, style, "\016    ");
    }
}

static void fn_8c0a9294(void *item, int focus)
{
    (void)item;
    fn_8c0ae4ec(g_8c10c464.x + g_8c522ea8, g_8c10c464.y, 6, 0x202020ff, focus, " DONE ");
}

static int fn_8c0a92c0(item_t *item, int key)
{
    int next;
    char *help;

    next = -1;
    help = NULL;
    switch (item->id) {
    case 100:
        if (key == 101) {
            next = 104;
        } else if (key == 102) {
            next = 101;
        }
        break;
    case 101:
        if (key == 101) {
            if (!cl_paused->integer) {
                help = g_8c10c500[3];
                next = 104;
            } else {
                next = 100;
            }
        } else if (key == 102) {
            help = g_8c10c500[1];
            next = 102;
        } else if (key == 100) {
            fn_8c0a8fc4();
        }
        break;
    case 102:
        if (key == 101) {
            help = g_8c10c500[0];
            next = 101;
        } else if (key == 102) {
            help = g_8c10c500[2];
            next = 103;
        } else if (key == 100) {
            fn_8c0a8fc4();
        }
        break;
    case 103:
        if (key == 101) {
            help = g_8c10c500[1];
            next = 102;
        } else if (key == 102) {
            help = g_8c10c500[3];
            next = 104;
        } else if (key == 100) {
            fn_8c0a8fc4();
        }
        break;
    case 104:
        if (key == 101) {
            help = g_8c10c500[2];
            next = 103;
        } else if (key == 102) {
            if (!cl_paused->integer) {
                help = g_8c10c500[0];
                next = 101;
            } else {
                next = 100;
            }
        } else if (key == 100) {
            fn_8c0a8ffc();
        }
        break;
    }
    if (help) {
        g_8c10c484.text = help;
        fn_8c0ada14(&g_8c10c484);
    }
    return next;
}

static void fn_8c0a93e0(void)
{
    float t;

    if (!cl_paused->integer) {
        fn_8c0b65a4();
        fn_8c0adee0("SETUP");
        fn_8c0ae408(85, 100, 89, 280, 470, 90, "SOUND");
        fn_8c0adf18(&g_8c10c4d4);
        fn_8c0adac8(&g_8c10c484);
    } else {
        g_8c525b44[g_8c10c4d4.depth - 1]->draw();
        if (g_8c522ea4 > 0) {
            t = (g_8c232be0.realtime - g_8c522ea4) * 0.003f;
            if (t > 1.0f) {
                t = 1.0f;
                g_8c522ea4 = 0;
            }
        } else if (g_8c522ea4 < 0) {
            t = 1 - (g_8c232be0.realtime + g_8c522ea4) * 0.003f;
            if (t < 0) {
                g_8c522ea4 = 0;
                fn_8c0ae69c(1, -1);
                return;
            }
        } else {
            t = 1.0f;
        }
        g_8c522ea8 = 485 - t * 485;
        fn_8c09fecc(g_8c522ea8 + 155, 110, 330, 260, "SOUND");
        fn_8c0adf18(&g_8c10c4d4);
    }
}

static int fn_8c0a94ee(void *item, int key)
{
    if (g_8c522ea4) {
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
        fn_8c0a8ffc();
        return 0;
    }
    return fn_8c0ae092(&g_8c10c4d4, item, key);
}

static shaderinfo_t g_8c10c36c[] = {
    { &g_8c525b24, "ui/back_layer02" },
    { &g_8c525b28, "ui/back_layer03" },
    { &g_8c525b04, "bracket_left" },
    { &g_8c525b08, "bracket_right" },
    { &g_8c525b8c, "ui/setup/bar" },
    { &g_8c525b90, "ui/setup/thumb" },
    { NULL, NULL }
};

static slider_t g_8c10c3a4 = { { 106, 100, 197, 0, 0, (int (*)(void *, int))fn_8c0a92c0, 0, (void (*)(void *, int))fn_8c0a9052 }, 245, 0, 14.0f, 1.0f, 0 };
static slider_t g_8c10c3d8 = { { 106, 101, 197, 0, 0, (int (*)(void *, int))fn_8c0a92c0, 0, (void (*)(void *, int))fn_8c0a9052 }, 245, 0, 1.0f, 0.05f, 0 };
static slider_t g_8c10c40c = { { 106, 102, 197, 0, 0, (int (*)(void *, int))fn_8c0a92c0, 0, (void (*)(void *, int))fn_8c0a9052 }, 245, 0, 1.0f, 0.05f, 0 };
static radio_t g_8c10c440 = { { 107, 103, 0, 0, 0, (int (*)(void *, int))fn_8c0a92c0, 0, fn_8c0a91ba }, 0 };
static item_t g_8c10c464 = { 105, 104, 320, 0, 0, (int (*)(void *, int))fn_8c0a92c0, 0, fn_8c0a9294 };
static helpbox_t g_8c10c484 = { 102, 105, 0, 415, 16, { 0, 0, 0 }, NULL, 0, 26 };
static void *g_8c10c4c0[] = { &g_8c10c3a4, &g_8c10c3d8, &g_8c10c40c, &g_8c10c440, &g_8c10c464 };
static menu_t g_8c10c4d4 = { 1, 5, g_8c10c4c0, 0, fn_8c0a93e0, fn_8c0a94ee };
static char *g_8c10c500[4] = {
    "^/USE \002\003 TO ADJUST THE MUSIC VOLUME. ",
    "^/USE \002\003 TO ADJUST THE SOUND EFFECTS VOLUME. ",
    "^/USE \002\003 TO SET THE DESIRED AUDIO MODE. ",
    "^/PRESS ^1\023^/ OR ENTER TO RETURN TO THE PREVIOUS MENU. "
};

void fn_8c0a9588(void)
{
    int id;

    g_8c10c484.text = g_8c10c500[0];
    fn_8c0ada14(&g_8c10c484);
    g_8c10c3d8.curvalue = Cvar_VariableValue("s_musicvolume");
    g_8c10c40c.curvalue = Cvar_VariableValue("s_volume");
    g_8c10c440.curvalue = Cvar_VariableValue("s_stereo");
    g_8c10c3a4.curvalue = fn_8c053fea();
    if (!cl_paused->integer) {
        fn_8c0ae940(g_8c10c36c);
        g_8c522ea4 = 0;
        g_8c522ea8 = 0;
        g_8c10c3d8.generic.y = 170;
        g_8c10c40c.generic.y = 235;
        g_8c10c440.generic.y = 295;
        g_8c10c464.y = 340;
    } else {
        g_8c10c3a4.generic.y = 150;
        g_8c10c3d8.generic.y = 205;
        g_8c10c40c.generic.y = 260;
        g_8c10c440.generic.y = 310;
        g_8c10c464.y = 355;
        fn_8c0a0202(0);
        g_8c522ea4 = g_8c232be0.realtime;
    }
    fn_8c0ae7a0(&g_8c10c4d4, 0);
    if (!cl_paused->integer) {
        id = 101;
    } else {
        id = 100;
    }
    fn_8c0ae066(&g_8c10c4d4, id);
}
