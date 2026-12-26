/* DC ui helper library: menu items, menu stack, menu sounds, shader registration and menu switching. */
#define NULL ((void *)0)

typedef struct menu_s menu_t;

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *item, int event);
    int (*key)(menu_t *m, void *item, int player, int key);
    void (*draw)(void *item, int focus);
} item_t;

struct menu_s {
    int unknown0;
    int count;
    item_t **items;
    void (*frame)(int arg);
    void (*draw)(void);
    int (*key)(int player, int key);
    void (*close)(menu_t *m, int event);
    int cursor;
    int time;
    int frames;
    int depth;
};

typedef struct {
    item_t generic;
    char *text;
    int style;
    void *font;
    unsigned int color;
    unsigned int focuscolor;
} text_t;

typedef struct {
    item_t generic;
    int w;
    int h;
    int *shader;
    int *focusshader;
} bitmap_t;

typedef struct {
    item_t generic;
    char *text;
    int flags;
    int lines;
    int count;
    int charw;
    float scroll;
    int offset;
} helpbox_t;

typedef struct {
    item_t generic;
    int unknown32;
    float min;
    float max;
    float step;
    float value;
} slider_t;

typedef struct {
    item_t generic;
    int value;
} radio_t;

typedef struct {
    item_t generic;
    int field;
} field_t;

typedef struct {
    int *glyphs;
    int *shader;
    float xscale;
    float yscale;
    int spacing;
    float texscale;
    int shadowx;
    int shadowy;
    int w;
    int h;
} font_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int x;
    int y;
    int w;
    int h;
    unsigned int color;
    int *shader;
} rect_t;

typedef struct {
    float x[4];
    float y[4];
    float s[4];
    float t[4];
    unsigned int c[4];
} poly_t;

typedef struct {
    int x;
    int y;
    int unknown8[2];
} point_t;

typedef struct {
    char pad0[556];
    int clientNum;
} cl_t;

typedef struct {
    char pad0[3256];
    cl_t *cl;
    int clc;
} localClient_t;

typedef struct {
    int keyCatchers;
    char pad4[152];
    int frametime;
    int realtime;
    char pad164[648920];
    int controller[4];
    int pad649100;
    localClient_t locals[4];
} clientStatic_t;

typedef struct {
    int lcd;
    char pad4[864];
} clientInfo_t;

extern clientStatic_t g_8c232be0;
extern clientInfo_t g_8c17f23c[];
extern int g_8c2e1310;
extern int g_8c5219d8;
extern int g_8c522eb8;
extern menu_t g_8c10d9d0;
extern menu_t g_8c10eaac;
extern menu_t g_8c10f0dc;
extern menu_t g_8c10bf94;

void Com_Error(int level, const char *fmt, ...);
double sin(double x);
void *memset(void *d, int c, unsigned long n);
int FS_LoadZipFile(const char *name);
void *Hunk_Alloc(int size, const char *name);
char *Cmd_Argv(int arg);
int Q_stricmp(const char *a, const char *b);
void Key_ClearStates(void);
void fn_8c050a88(int sfx, int channel);
int fn_8c0507cc(const char *name);
int RE_RegisterShaderNoMip(const char *name);
int fn_8c053a68(const char *name, int flags);
int fn_8c04c2d0(int player, int key);
void *fn_8c06cac2(void *buf, int size, const char *name);
void fn_8c081cac(void *zone);
int fn_8c081cd2(int value);
void fn_8c07c7ec(float x, float y, float w, float h, float s1, float t1, float s2, float t2, int color, int shader);
void fn_8c07ca24(poly_t *p, int shader);
void fn_8c07cc90(point_t *p, int n, int shader, int color);
void *fn_8c055d78(void *d, const void *s, int n);
int fn_8c053854(int port);
int fn_8c05387c(int port, int a, int b, int lcd);
int fn_8c0ab338(int *field, int player, int key);
void fn_8c0ab132(int x, int y, int *field, int focus);
void fn_8c0ab086(int *field, int a, int b);
void fn_8c0ad838(void);
void fn_8c0ad914(void);
void fn_8c0a089a(void);
void fn_8c0aad70(int a);
void fn_8c0a9dcc(void);
void fn_8c0b0d74(int a);
void fn_8c0b4384(void);
void fn_8c09e6f2(void);
void fn_8c0b0dea(void);
void fn_8c0a8e78(void);
void fn_8c0a8e14(void);
void fn_8c09fea0(void);
void fn_8c0a858c(void);
void fn_8c0a8732(int a, void (*f)(void), int b);
void UI_SPPostgameMenu_f(void);
void fn_8c0a9ccc(int key);
void fn_8c0b6270(int *a, void (*f)(int key));
void fn_8c0b6666(void);

extern int g_8c10ca00[];
extern int g_8c10cd3c[];
extern font_t g_8c10d078;
extern font_t g_8c10d0a0;
extern font_t g_8c10d0c8;
extern font_t g_8c10d0f0;
extern font_t g_8c10d118;
extern font_t g_8c10d140;
extern font_t g_8c10d168;
extern font_t g_8c10d190;
extern font_t g_8c10d1b8;
extern font_t g_8c10d1e0;
extern font_t g_8c10d208;
extern font_t g_8c10d230;
extern font_t g_8c10d258;
extern font_t g_8c10d280;
extern font_t g_8c10d2a8;
extern font_t g_8c10d2d0;
extern font_t g_8c10d2f8;
extern font_t g_8c10d320;
extern font_t g_8c10d348;
extern font_t g_8c10d370;
extern font_t g_8c10d398;
extern font_t g_8c10d3c0;
extern font_t g_8c10d3e8;
extern font_t g_8c10d410;
extern font_t g_8c10d438;
extern font_t g_8c10d460;
extern font_t g_8c10d488;
extern font_t g_8c10d4b0;
extern font_t g_8c10d4d8;
extern font_t g_8c10d500;
extern font_t g_8c10d528;
extern font_t g_8c10d550;
extern font_t g_8c10d578;
extern font_t g_8c10d5a0;
extern font_t g_8c10d5c8;
extern font_t g_8c10d5f0;
extern font_t g_8c10d618;
extern font_t g_8c10d640;
extern font_t g_8c10d668;
extern font_t g_8c10d690;
extern font_t g_8c10d6b8;
extern font_t g_8c10d6e0;
extern font_t g_8c10d708;
extern font_t g_8c10d730;
extern font_t g_8c10d758;
extern font_t g_8c10d780;
extern font_t g_8c10d7a8;
extern font_t g_8c10d7d0;
extern font_t g_8c10d7f8;
extern font_t g_8c10d820;
extern font_t g_8c10d848;
extern font_t g_8c10d870;
extern font_t g_8c10d898;
extern font_t g_8c10d8c0;
extern font_t g_8c10d8e8;
extern unsigned int g_8c10d910[];
int g_8c525a88;
int g_8c525a8c;
int g_8c525a90;
int g_8c525a94;
int g_8c525a98;
int g_8c525a9c;
int g_8c525aa0;
int g_8c525aa4;
int g_8c525aa8;
int g_8c525aac;
int g_8c525ab0;
int g_8c525ab4;
int g_8c525ab8;
int g_8c525abc;
int g_8c525ac0;
int g_8c525ac4;
int g_8c525ac8;
int g_8c525acc;
int g_8c525ad0;
int g_8c525ad4;
int g_8c525ad8;
int g_8c525adc;
int g_8c525ae0;
int g_8c525ae4;
int g_8c525ae8;
int g_8c525aec;
int g_8c525af0;
int g_8c525af4;
int g_8c525af8;
int g_8c525afc;
int g_8c525b00;
int g_8c525b04;
int g_8c525b08;
int g_8c525b0c;
int g_8c525b10;
int g_8c525b14;
int g_8c525b18;
int g_8c525b1c;
int g_8c525b20;
int g_8c525b24;
int g_8c525b28;
int g_8c525b2c;
int g_8c525b30;
int g_8c525b34;
int g_8c525b38;
int g_8c525b3c;
void *g_8c525b40;
menu_t *g_8c525b44[10];
int g_8c525b6c;
int g_8c525b70;
int g_8c525b74;
int g_8c525b78;
int g_8c525b7c;
int g_8c525b80;
int g_8c525b84;
int g_8c525b88;
int g_8c525b8c;
int g_8c525b90;
int g_8c525b94;
int g_8c525b98;
int g_8c525b9c;
int g_8c525ba0;
int g_8c525ba4;
int g_8c525ba8;
int g_8c525bac;
int g_8c525bb0;
int g_8c525bb4;
int g_8c525bb8;
int g_8c525bbc;
int g_8c525bc0;
int g_8c525bc4;
int g_8c525bc8;
int g_8c525bcc;
int g_8c525bd0;
int g_8c525bd4;
int g_8c525bd8;
menu_t *g_8c525bdc;
int g_8c525be0;
int g_8c525be4;
int g_8c525be8;
int g_8c525bec;
int g_8c525bf0;
int g_8c525bf4;
int g_8c525bf8;
int g_8c525bfc;
int g_8c525c00;
int g_8c525c04;
int g_8c525c08;
int g_8c525c0c;
int g_8c525c10;
int g_8c525c14;
int g_8c525c18;
int g_8c525c1c;
int g_8c525c20;
int g_8c525c24;
int g_8c525c28;
int g_8c525c2c;
int g_8c525c30;
int g_8c525c34;
int g_8c525c38;
int g_8c525c3c;
int g_8c525c40;
int g_8c525c44;
int g_8c525c48;
int g_8c525c4c;
int g_8c525c50;
int g_8c525c54;
int g_8c525c58;
int g_8c525c5c;
int g_8c525c60;
int g_8c525c64;
int g_8c525c68;
int g_8c525c6c;
int g_8c525c70;
int g_8c525c74;
int g_8c525c78;
int g_8c525c7c;
int g_8c525c80;
int g_8c525c84;
int g_8c525c88;
int g_8c525c8c;
int g_8c525c90;
int g_8c525c94;
int g_8c525c98;
int g_8c525c9c;
int g_8c525ca0;
int g_8c525ca4;
int g_8c525ca8;
int g_8c525cac;
int g_8c525cb0;
int g_8c525cb4;
int g_8c525cb8;
int g_8c525cbc;
int g_8c525cc0;
int g_8c525cc4;
int g_8c525cc8;
int g_8c525ccc;
int g_8c525cd0;
int g_8c525cd4;

shaderinfo_t g_8c10c968[] = {
    { &g_8c525ca0, "font1" },
    { &g_8c525ca4, "font2" },
    { &g_8c525ca8, "font4" },
    { &g_8c525cac, "font4glow" },
    { &g_8c525aa0, "white" },
    { &g_8c525afc, "console" },
    { &g_8c525b00, "ui/console_frame" },
    { &g_8c525ae8, "ui/disconnectlayer01" },
    { &g_8c525aec, "dialog" },
    { &g_8c525be8, "fadelogo" },
    { NULL, NULL }
};
shaderinfo_t g_8c10c9c0[] = {
    { &g_8c525b8c, "ui/setup/bar" },
    { &g_8c525b90, "ui/setup/thumb" },
    { &g_8c525ba4, "ui/setup/preset_sel" },
    { &g_8c525af0, "ui/keyboard01" },
    { &g_8c525af4, "ui/keyboardsel" },
    { &g_8c525af8, "ui/keyboardsel_2" },
    { &g_8c525be0, "popup" },
    { NULL, NULL }
};

int fn_8c0af67e(font_t *font, char *text, int style);
int fn_8c0af7e4(char *text, int size, int colors, short *out);
void fn_8c0af64c(int x, int y, int w, int h);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text);
void fn_8c0af296(int x, int y, int w, int h, unsigned int color, int shader);
void fn_8c0af39c(int x, int y, int w, int h, unsigned int c1, unsigned int c2, int shader);
void fn_8c0ae066(menu_t *m, int id);
void fn_8c0ae612(int sfx);
void fn_8c0ae69c(int flags, int arg);
void fn_8c0aea14(int menu, int mask);

void fn_8c0ad958(text_t *t, int focus)
{
    int style;
    unsigned int color;

    if (focus && (t->generic.flags & 1)) {
        color = t->focuscolor;
        style = t->style | 16;
    } else {
        style = t->style;
        if (t->generic.flags & 4) {
            color = (t->color & 0xffffff00) | 0x70;
        } else {
            color = t->color;
        }
    }
    fn_8c0aef24(t->generic.x, t->generic.y, t->font, color, style, t->text);
}

void fn_8c0ad9a0(bitmap_t *b, int focus)
{
    unsigned int color;

    fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, -1, *b->shader);
    if (focus && (b->generic.flags & 1)) {
        color = (int)(191.0f + sin(g_8c232be0.realtime * 0.013333333f) * 63.0f) | 0xffffff00;
        fn_8c0af296(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
    }
}

void fn_8c0ada14(helpbox_t *box)
{
    char line[68];
    short buf[256];
    int n;

    if (box->text) {
        n = box->lines;
        if (n > 64) {
            n = 64;
        }
        memset(line, ' ', n);
        line[n + 1] = 0;
        box->scroll = -fn_8c0af67e(&g_8c10d6e0, line, 512);
        line[0] = ' ';
        line[1] = 0;
        box->charw = fn_8c0af67e(&g_8c10d6e0, line, 512);
        box->count = fn_8c0af7e4(box->text, 256, 1, buf);
        box->offset = 0;
    }
}

void fn_8c0adac8(helpbox_t *box)
{
    char line[68];
    char out[136];
    short buf[256];
    int n;
    int i;
    int x;
    int w;
    int len;
    char *p;
    short *src;

    if (!box->text) {
        return;
    }
    n = box->lines;
    if (n > 64) {
        n = 64;
    }
    if (!(box->flags & 1)) {
        line[0] = 8;
        for (i = 1; i < box->lines; i++) {
            line[i] = 9;
        }
        line[i] = 10;
        line[i + 1] = 0;
        fn_8c0aef24(320, box->generic.y, &g_8c10d7a8, 0x40a0, 8, line);
        line[0] = 5;
        for (i = 1; i < box->lines; i++) {
            line[i] = 6;
        }
        line[i] = 7;
        line[i + 1] = 0;
        fn_8c0aef24(320, box->generic.y, &g_8c10d7a8, 0x8888ffff, 8, line);
    }
    w = n * g_8c10d6e0.xscale * g_8c10d6e0.w / 2.0f;
    fn_8c0af64c(x = 320 - w, 0, w * 2, 480);
    box->scroll += g_8c232be0.frametime * 0.099999994f;
    if (box->scroll >= box->charw) {
        box->offset++;
        box->offset %= box->count;
        box->scroll -= box->charw;
    }
    fn_8c0af7e4(box->text, 256, 1, buf);
    n += 2;
    src = &buf[box->offset];
    len = box->count - box->offset;
    if (len >= n) {
        len = n;
    }
    p = out;
    fn_8c055d78(p, src, len * 2);
    n -= len;
    p += len * 2;
    while (n > 0) {
        len = n;
        if (len > box->count) {
            len = box->count;
        }
        fn_8c055d78(p, buf, len * 2);
        n -= len;
        p += len * 2;
    }
    *(short *)p = 0;
    fn_8c0aef24(x - box->scroll, box->generic.y + 2, &g_8c10d6e0, 0x8888ffff, 258, out);
    fn_8c0af64c(0, 0, 0, 0);
}

int fn_8c0adcbc(field_t *f, int player, int key)
{
    return fn_8c0ab338(&f->field, player, key);
}

void fn_8c0adcc8(field_t *f, int focus)
{
    fn_8c0ab132(f->generic.x, f->generic.y, &f->field, focus);
}

void fn_8c0adce2(field_t *f, int a)
{
    fn_8c0ab086(&f->field, 0, a);
}

int fn_8c0add18(slider_t *s, int player, int key)
{
    (void)player;
    switch (key) {
    case 210:
    case 202:
    case 185:
    case 133:
    case 168:
        if (s->value > s->min) {
            s->value -= s->step;
            if (s->value < s->min) {
                s->value = s->min;
            }
            if (s->generic.callback) {
                s->generic.callback(s, 100);
            }
            fn_8c0ae612(g_8c525c74);
        } else {
            fn_8c0ae612(g_8c525c7c);
        }
        return 1;
    case 211:
    case 203:
    case 186:
    case 134:
    case 170:
        if (s->value < s->max) {
            s->value += s->step;
            if (s->value > s->max) {
                s->value = s->max;
            }
            if (s->generic.callback) {
                s->generic.callback(s, 100);
            }
            fn_8c0ae612(g_8c525c74);
        } else {
            fn_8c0ae612(g_8c525c7c);
        }
        return 1;
    }
    return 0;
}

int fn_8c0ade32(radio_t *r, int player, int key)
{
    (void)player;
    switch (key) {
    case 202:
    case 203:
    case 205:
    case 210:
    case 211:
    case 185:
    case 133:
    case 168:
    case 186:
    case 134:
    case 170:
    case 191:
    case 13:
    case 174:
        r->value = !r->value;
        if (r->generic.callback) {
            r->generic.callback(r, 100);
        }
        fn_8c0ae612(g_8c525c74);
        return 1;
    }
    return 0;
}

void fn_8c0adee0(char *title)
{
    fn_8c0aef24(320, 35, &g_8c10d438, 0xc05900ff, 8, title);
    fn_8c0aef24(320, 35, &g_8c10d410, 0xff, 8, title);
}

void fn_8c0adf18(menu_t *m)
{
    int i;
    int focus;
    item_t *item;

    for (i = 0; i < m->count; i++) {
        item = m->items[i];
        focus = i == m->cursor;
        if (item->draw) {
            item->draw(item, focus);
            continue;
        }
        switch (item->type) {
        case 100:
            fn_8c0ad958((text_t *)item, focus);
            break;
        case 102:
            fn_8c0adac8((helpbox_t *)item);
            break;
        case 103:
            fn_8c0ab132(item->x, item->y, &((field_t *)item)->field, focus);
            break;
        case 104:
            fn_8c0ad9a0((bitmap_t *)item, focus);
            break;
        }
    }
}

int fn_8c0adfa0(menu_t *m, int dir)
{
    int old;
    int ret;
    item_t *item;

    if (m->count <= 1) {
        return 0;
    }
    old = m->cursor;
    item = m->items[m->cursor];
    if (item->callback) {
        ret = item->callback(item, dir);
        if (ret == -1) {
            return m->cursor != old;
        }
        if (ret) {
            fn_8c0ae066(m, ret);
            return m->cursor != old;
        }
    }
    if (dir == 101 || dir == 103) {
        dir = -1;
    } else {
        dir = 1;
    }
    for (;;) {
        m->cursor += dir;
        if (m->cursor < 0) {
            m->cursor = m->count - 1;
        } else if (m->cursor > m->count - 1) {
            m->cursor = 0;
        }
        item = m->items[m->cursor];
        if (!(item->flags & 28)) {
            break;
        }
    }
    return m->cursor != old;
}

void fn_8c0ae066(menu_t *m, int id)
{
    int i;

    for (i = 0; i < m->count; i++) {
        if (m->items[i]->id == id && !(m->items[i]->flags & 28)) {
            m->cursor = i;
            break;
        }
    }
}

int fn_8c0ae092(menu_t *m, int player, int key)
{
    item_t *item;
    int sound;
    int ret;
    int old;

    if (!m->items) {
        return 0;
    }
    item = m->items[m->cursor];
    sound = 0;
    if (item->key) {
        sound = item->key(m, item, player, key);
        if (sound) {
            return 0;
        }
    }
    switch (item->type) {
    case 103:
        sound = fn_8c0adcbc((field_t *)item, player, key);
        break;
    case 106:
        sound = fn_8c0add18((slider_t *)item, player, key);
        break;
    case 107:
        sound = fn_8c0ade32((radio_t *)item, player, key);
        break;
    }
    if (sound) {
        return 0;
    }
    switch (key) {
    case 208:
    case 183:
    case 200:
    case 131:
    case 166:
    case 212:
        sound = fn_8c0adfa0(m, 101);
        return sound ? g_8c525c74 : 0;
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        sound = fn_8c0adfa0(m, 103);
        /* Inferred: with a dead branch here, the compiler picks the disc code's registers. */
        if (0) { }
        return sound ? g_8c525c74 : 0;
    case 9:
        sound = fn_8c0adfa0(m, fn_8c04c2d0(player, 137) ? 101 : 102);
        return sound ? g_8c525c74 : 0;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
        sound = fn_8c0adfa0(m, 102);
        return sound ? g_8c525c74 : 0;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        sound = fn_8c0adfa0(m, 104);
        return sound ? g_8c525c74 : 0;
    case 205:
    case 191:
    case 13:
    case 174:
        if (item->callback) {
            ret = item->callback(item, 100);
            if (ret != -1 && ret) {
                old = m->cursor;
                fn_8c0ae066(m, ret);
                return m->cursor != old ? g_8c525c74 : 0;
            }
        }
        break;
    case 207:
    case 192:
    case 27:
        if (g_8c525b6c) {
            fn_8c0ae69c(0, -1);
        }
        break;
    }
    return 0;
}

void fn_8c0ae31a(rect_t *r)
{
    for (;;) {
        if (!r->shader) {
            break;
        }
        fn_8c0af296(r->x, r->y, r->w, r->h, r->color, *r->shader);
        r++;
    }
}

void fn_8c0ae34c(int x, int y, int w, int h, int width, unsigned int color)
{
    fn_8c0af296(x, y, w, h, color, g_8c525c60);
    fn_8c0af296(x + w, y, width - w * 2, h, color, g_8c525aa0);
    fn_8c0af296(x - w + width, y, w, h, color, g_8c525c64);
    fn_8c0af296(x, y, w, h, -1, g_8c525cc4);
    fn_8c0af296(x - w + width, y, w, h, -1, g_8c525cc8);
}

void fn_8c0ae408(int x, int y, int w, int h, int width, unsigned int color, char *text)
{
    fn_8c0af296(x, y, w, h, color, g_8c525b24);
    fn_8c0af296(x + w, y + 5, width - w * 2, h - 5, color, g_8c525aa0);
    fn_8c0af296(x - w + width, y, w, h, color, g_8c525b28);
    if (text) {
        fn_8c0aef24(x + 85, y + 15, &g_8c10d168, 0x7080d0c0, 2, text);
        fn_8c0af39c(x + 47, y + 35, 350, 4, 0x7080d0ff, 0x7080d000, g_8c525aa0);
    }
    fn_8c0af296(x + 1, y, w, h, -1, g_8c525b04);
    fn_8c0af296(x - w + width - 1, y, w, h, -1, g_8c525b08);
}

void fn_8c0ae4ec(int x, int y, unsigned int n, unsigned int color, int glow, char *text)
{
    char buf[32];
    int i;
    int style;

    if (n > 29) {
        n = 29;
    }
    buf[0] = 8;
    for (i = 1; i <= (int)n; i++) {
        buf[i] = 9;
    }
    buf[i] = 10;
    buf[i + 1] = 0;
    if (glow) {
        color = 0xc05900ff;
        style = 24;
    } else {
        style = 8;
    }
    if (color) {
        fn_8c0aef24(x, y, &g_8c10d7a8, color, style, buf);
    }
    buf[0] = 5;
    for (i = 1; i <= (int)n; i++) {
        buf[i] = 6;
    }
    buf[i] = 7;
    fn_8c0aef24(x, y, &g_8c10d7a8, 0xa0a0a0ff, 8, buf);
    fn_8c0aef24(x, y + 2, &g_8c10d6e0, 0xa0a0a0ff, 8, text);
}

int fn_8c0ae5e0(void)
{
    char *s;

    s = Cmd_Argv(0);
    if (*s == '\\') {
        s++;
    }
    if (!Q_stricmp(s, "postgame")) {
        fn_8c0aea14(11, 1);
        return 1;
    }
    return 0;
}

void fn_8c0ae612(int sfx)
{
    fn_8c050a88(sfx, 1);
}

void fn_8c0ae618(int player, int key, int down)
{
    int sound;

    if (!g_8c525bdc) {
        return;
    }
    if (!(g_8c525a90 & (1 << player))) {
        return;
    }
    g_8c525c80 = down;
    if (g_8c525bdc->key) {
        sound = g_8c525bdc->key(player, key);
    } else {
        sound = fn_8c0ae092(g_8c525bdc, player, key);
    }
    if (sound > 0) {
        fn_8c0ae612(sound);
    }
}

void fn_8c0ae69c(int flags, int arg)
{
    menu_t *m;
    menu_t *prev;
    int depth;

    if (g_8c525b6c < 1) {
        Com_Error(0, "UI2_PopMenu: menu stack underflow");
    }
    m = g_8c525bdc;
    if (m == &g_8c10d9d0) {
        return;
    }
    depth = g_8c525b6c;
    if (m->close) {
        m->close(m, 200);
        if (g_8c525b6c > depth) {
            return;
        }
    }
    if (!(flags & 1)) {
        fn_8c0ae612(g_8c525c78);
    }
    g_8c525b6c--;
    if (g_8c525b6c) {
        prev = g_8c525bdc;
        g_8c525bdc = g_8c525b44[g_8c525b6c - 1];
        if (prev == &g_8c10eaac || prev == &g_8c10f0dc || prev == &g_8c10bf94) {
            return;
        }
        g_8c525bdc->frames = 0;
        g_8c525bdc->time = g_8c232be0.realtime;
        if (!(flags & 4) && g_8c525bdc->frame) {
            g_8c525bdc->frame(arg);
        }
    } else {
        fn_8c0aea14(0, 0);
    }
}

void fn_8c0ae7a0(menu_t *m, int flags)
{
    int i;
    item_t *item;

    if (g_8c525b6c >= 10) {
        Com_Error(0, "UI2_PushMenu: menu stack overflow");
    }
    m->depth = g_8c525b6c;
    g_8c525b44[g_8c525b6c++] = m;
    g_8c525bdc = m;
    m->cursor = 0;
    m->frames = 0;
    m->time = g_8c232be0.realtime;
    if (!(flags & 4) && m->frame) {
        m->frame(0);
    }
    if (!m->cursor) {
        for (i = 0; i < m->count; i++) {
            item = m->items[i];
            if (!(item->flags & 28)) {
                m->cursor = i;
                break;
            }
        }
    }
    if (g_8c525b6c > 1 && !(flags & 1)) {
        fn_8c0ae612(g_8c525c70);
    }
}

void fn_8c0ae846(void)
{
    menu_t *m;
    int i;
    int bit;
    int c;
    int lcd;

    m = g_8c525bdc;
    if (!m) {
        return;
    }
    if (m->frames < 2) {
        m->time = g_8c232be0.realtime;
    }
    m->draw();
    m->frames++;
    if (g_8c525be4 == 1 || g_8c525be4 == 2) {
        for (bit = 1, i = 0; i < 4; i++, bit <<= 1) {
            if (!fn_8c053854(i)) {
                g_8c525a88 &= ~bit;
            } else {
                /* Inferred: with a dead branch here, the compiler picks the disc code's registers. */
                if (0) { }
                if (!(g_8c525a88 & bit)) {
                if (g_8c525be4 == 1) {
                    lcd = g_8c525c68;
                } else {
                    c = g_8c232be0.controller[i];
                    if (c < 0) {
                        continue;
                    }
                    lcd = g_8c17f23c[g_8c232be0.locals[c].cl->clientNum].lcd;
                }
                fn_8c05387c(i, 0, 0, lcd);
                g_8c525a88 |= bit;
            }
            }
        }
    }
}

void fn_8c0ae940(shaderinfo_t *t)
{
    int h;

    for (;;) {
        if (!t->handle && !t->name) {
            break;
        }
        h = RE_RegisterShaderNoMip(t->name);
        if (t->handle) {
            *t->handle = h;
        }
        t++;
    }
}

void fn_8c0ae972(void)
{
    FS_LoadZipFile("system/ui_ingame.zip");
    fn_8c0ad838();
    fn_8c0ae940(g_8c10c9c0);
    g_8c525c70 = fn_8c0507cc("sound/misc/menu1.adp");
    g_8c525c74 = fn_8c0507cc("sound/misc/menu2.adp");
    g_8c525c78 = fn_8c0507cc("sound/misc/menu3.adp");
    g_8c525c7c = fn_8c0507cc("sound/misc/menu4.adp");
}

void fn_8c0ae9b4(int mask)
{
    g_8c525a90 = mask;
}

void fn_8c0aea14(int menu, int mask)
{
    int page;

    if (g_8c525be4 == menu) {
        return;
    }
    g_8c525a90 = mask;
    g_8c525be4 = menu;
    Key_ClearStates();
    switch (menu) {
    case 0:
        g_8c525b6c = 0;
        g_8c525bdc = NULL;
        g_8c525b40 = NULL;
        fn_8c0a089a();
        fn_8c081cac(NULL);
        g_8c232be0.keyCatchers &= ~2;
        break;
    case 1:
        g_8c525a8c++;
        FS_LoadZipFile("system/ui.zip");
        g_8c525b40 = fn_8c06cac2(Hunk_Alloc(0x480000, "ui"), 0x480000, "ui");
        fn_8c081cac(g_8c525b40);
        fn_8c081cd2(1);
        g_8c525c70 = fn_8c0507cc("sound/misc/menu1.adp");
        g_8c525c74 = fn_8c0507cc("sound/misc/menu2.adp");
        g_8c525c78 = fn_8c0507cc("sound/misc/menu3.adp");
        g_8c525c7c = fn_8c0507cc("sound/misc/menu4.adp");
        fn_8c0b6666();
        g_8c525c68 = fn_8c053a68("ui/lcd/logo.lcd", 0);
        g_8c525c6c = fn_8c053a68("ui/lcd/q3arena.lcd", 0);
        g_8c232be0.keyCatchers = 2;
        g_8c525b6c = 0;
        g_8c525a90 = -1;
        fn_8c0aad70(0);
        fn_8c0a9dcc();
        fn_8c0a089a();
        if (g_8c2e1310 == 8 || g_8c5219d8 == 2 || !g_8c525cd4) {
            page = 5;
        } else {
            page = 1;
        }
        fn_8c0b0d74(page);
        if (g_8c2e1310 == 8) {
            fn_8c0b4384();
        } else if (g_8c5219d8 == 2) {
            fn_8c09e6f2();
        } else if (!g_8c525cd4) {
            fn_8c0b0dea();
        }
        break;
    case 2:
        g_8c232be0.keyCatchers = 2;
        fn_8c0a8e78();
        break;
    case 10:
        g_8c232be0.keyCatchers = 2;
        fn_8c0a8e14();
        break;
    case 5:
        g_8c232be0.keyCatchers = 2;
        g_8c525b6c = 0;
        fn_8c0ad914();
        fn_8c0ad838();
        break;
    case 6:
    case 7:
    case 8:
    case 14:
        g_8c232be0.keyCatchers = 2;
        g_8c525b6c = 0;
        g_8c525a90 = -1;
        fn_8c09fea0();
        break;
    case 9:
        g_8c232be0.keyCatchers = 2;
        fn_8c0a8732(3, fn_8c0a858c, 0);
        break;
    case 11:
        g_8c232be0.keyCatchers = 2;
        UI_SPPostgameMenu_f();
        break;
    case 13:
        g_8c232be0.keyCatchers = 2;
        fn_8c0b6270(&g_8c522eb8, fn_8c0a9ccc);
        break;
    }
}

