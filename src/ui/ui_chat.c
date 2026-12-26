/* The DC console and chat unit, which runs from 0x99b70 to about 0x9b074 in the binary. */
#ifdef __GNUC__
/* Host build only: the DC library prototypes differ from GCC's builtins, and unused variables stay because the
   original object has them. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif
#define NULL ((void *)0)

typedef struct {
    int unknown0;
    int state;
    char pad8[3084];
    int caps;
    int num;
    char pad3100[144];
    struct {
        char pad0[32];
        int integer;
    } *info;
    char pad3248[16];
} localClient_t;

typedef struct {
    int keyCatchers;
    char pad4[152];
    int frametime;
    int realtime;
    char pad164[2088];
    int noprint;
    char pad2256[0x9e78c - 2256];
    int splitscreen;
    localClient_t locals[4];
} clientStatic_t;

typedef struct font_s font_t;

typedef struct {
    char *label;
    char *hint;
    int unknown8;
    font_t *font;
    int color;
    int color2;
    int maxchars;
    int width;
    int cursor;
    int unknown36[2];
    int unknown44;
    short buffer[64];
} field_t;

typedef struct {
    int unknown0;
    int active;
    short text[4096];
    int local;
    int x;
    int first;
    int current;
    int display;
    float scroll;
    int opentime;
    int times[3];
    field_t history[8];
    int historyLine;
    int nextHistoryLine;
    field_t field;
    int unknown9832;
} console_t;

struct font_s {
    int unknown0;
    int *shader;
    float width;
    float height;
    int unknown16;
    float scale;
    int unknown24;
    int unknown28;
    int unknown32;
    int lines;
};

extern clientStatic_t g_8c232be0;
extern font_t g_8c10d6e0;
extern font_t g_8c10d7a8;
extern int g_8c525aa0;
extern int g_8c525afc;
extern int g_8c525b00;
extern int g_8c2e1310;

void fn_8c0af764(short *field, int a, int b, int c, char *out);
int strlen(const char *s);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void fn_8c04d614(localClient_t *lc, char *cmd);
int fn_8c0ab338(field_t *field, int local, int key);
void fn_8c0ab114(field_t *field);
int fn_8c03fb5a(void);
int fn_8c03fb72(void);
int fn_8c0af7e4(char *text, int a, int b, short *out);
int Q_stricmpn(const char *s1, const char *s2, int n);
void Q_strncpyz(char *dest, const char *src, int destsize);
void Com_Printf(const char *fmt, ...);
int Cmd_Argc(void);
char *Cmd_Argv(int arg);
void Cmd_TokenizeString(const char *text);
void Cmd_CommandCompletion(void (*callback)(const char *s));
void Cvar_CommandCompletion(void (*callback)(const char *s));
int fn_8c0ab06c(short *s);
extern unsigned char _ctype[];
int fn_8c04c2d0(int local, int key);
void Cbuf_AddText(const char *text);
char *fn_8c06bdd4(char *dest, int size, const char *src);
void fn_8c0ae612(int sound);
void Cmd_AddCommand(const char *name, void (*func)(void));

typedef struct {
    char pad[32];
    int integer;
} cvar_t;

extern cvar_t *g_8c3e9e18;
extern int g_8c525c70;
extern int g_8c525c78;
#define tolower(c) ((_ctype[(c) & 0xff] & 1) ? (c) + 32 : (c))
void fn_8c0af43c(int x, int y, int w, int h, unsigned int color);
void fn_8c0af64c(int x, int y, int w, int h);
void *fn_8c055d78(void *dst, const void *src, int n);
void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, void *text);
void fn_8c0ab132(int x, int y, field_t *field, int cursor);
void fn_8c0af296(int x, int y, int w, int h, unsigned int color, int shader);
int fn_8c0521e8(void);
char *va(char *format, ...);
int sprintf(char *buf, const char *fmt, ...);

extern int g_8c525ca4;

static font_t g_8c10c70c = {0, &g_8c525ca4, 1.0f, 1.0f, 0, 0.00390625f, 2, 2, 16, 16};
int g_8c10c734 = 5;

static field_t g_8c522eb8;
static int g_8c522f68;
static int g_8c522f6c;
static int g_8c522f70;
static console_t g_8c522f74;
static char *g_8c5255e0;
static char g_8c5255e4[1024];
static int g_8c5259e4;

void fn_8c0a9b70(int local, int key)
{
    char cmd[1024];
    char text[64];
    int len;
    int i;
    char *s;
    char c;

    switch (key) {
    case 27:
    case 192:
    case 207:
        g_8c232be0.keyCatchers &= ~4;
        break;
    case 13:
    case 174:
    case 204:
        fn_8c0af764(g_8c522eb8.buffer, 64, 64, 1, text);
        len = strlen(text);
        for (s = text, i = 0; i < len; i++, s++) {
            c = *s;
            if (c == ';' || c == '%' || c == '"' || c == '\\') {
                *s = '.';
            }
        }
        if (text[0] && g_8c232be0.locals[local].state == 9) {
            if (g_8c522f70 != -1) {
                Com_sprintf(cmd, 1024, "tell %i \"%s\"", g_8c522f70, text);
            } else if (g_8c522f6c) {
                Com_sprintf(cmd, 1024, "say_team \"%s\"", text);
            } else {
                Com_sprintf(cmd, 1024, "say \"%s\"", text);
            }
            fn_8c04d614(&g_8c232be0.locals[local], cmd);
        }
        g_8c232be0.keyCatchers &= ~4;
        break;
    default:
        fn_8c0ab338(&g_8c522eb8, local, key);
        break;
    }
}

void fn_8c0a9ccc(int key)
{
    fn_8c0a9b70(0, key);
}

void fn_8c0a9cd6(int local, int mode)
{
    if (g_8c232be0.splitscreen != 1) {
        return;
    }
    if (!g_8c232be0.locals[local].info->integer) {
        return;
    }
    switch (mode) {
    case 0:
        g_8c522f70 = -1;
        g_8c522f6c = 0;
        g_8c522eb8.label = "TO EVERYONE:";
        break;
    case 1:
        g_8c522f70 = -1;
        g_8c522f6c = 1;
        g_8c522eb8.label = "TO TEAM:";
        break;
    case 2:
        g_8c522f6c = 0;
        g_8c522f70 = fn_8c03fb5a();
        if (g_8c522f70 < 0 || g_8c522f70 >= 4) {
            g_8c522f70 = -1;
            return;
        }
        g_8c522eb8.label = "TO TARGET:";
        break;
    case 3:
        g_8c522f6c = 0;
        g_8c522f70 = fn_8c03fb72();
        if (g_8c522f70 < 0 || g_8c522f70 >= 4) {
            g_8c522f70 = -1;
            return;
        }
        g_8c522eb8.label = "TO ATTACKER:";
        break;
    }
    fn_8c0ab114(&g_8c522eb8);
    g_8c232be0.keyCatchers |= 4;
}

void fn_8c0a9dcc(void)
{
    int i;

    for (i = 0; i < 4096; i++) {
        g_8c522f74.text[i] = (7 << 8) | ' ';
    }
    fn_8c0af7e4("^5Quake III Arena - Dreamcast", 34, 1, g_8c522f74.text);
    g_8c522f74.first = 0;
    g_8c522f74.display = 0;
    g_8c522f74.current = 1;
    g_8c10c734 = 5;
}

void fn_8c0a9e1e(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        g_8c522f74.times[i] = 0;
    }
}

void fn_8c0a9e70(void)
{
    int i;

    if (g_8c522f74.current >= 0) {
        g_8c522f74.times[g_8c522f74.current % 3] = g_8c232be0.realtime + 5000;
    }
    g_8c522f74.x = 0;
    if (g_8c522f74.display == g_8c522f74.current - 1) {
        g_8c522f74.display++;
        g_8c522f74.scroll = g_8c10d6e0.height * g_8c10d6e0.lines;
    }
    g_8c522f74.current++;
    for (i = 0; i < 34; i++) {
        g_8c522f74.text[(g_8c522f74.current % 120) * 34 + i] = (7 << 8) | ' ';
    }
    if (g_8c522f74.current - g_8c522f74.first >= 120) {
        g_8c522f74.first++;
        if (g_8c522f74.display != g_8c522f74.current - 1) {
            g_8c522f74.display++;
        }
    }
}

void fn_8c0a9f50(void)
{
    int lines[3];
    short buf[36];
    int chat;
    int count;
    int i;
    int time;
    int skip;
    int y;
    float frac;
    int x;
    char *label;

    if (g_8c232be0.keyCatchers & 1) {
        return;
    }
    if (g_8c232be0.keyCatchers & 4) {
        chat = 1;
    } else {
        chat = 0;
    }
    frac = 0;
    count = 0;
    skip = (2 - chat) * 1000;
    for (i = g_8c522f74.current + chat - 3; i < g_8c522f74.current; i++) {
        if (i < 0) {
            continue;
        }
        time = g_8c522f74.times[i % 3] - skip;
        if (time > g_8c232be0.realtime) {
            lines[count++] = i;
            if (time - 250 < g_8c232be0.realtime) {
                frac = 1 - (time - g_8c232be0.realtime) * 0.0025f;
            }
        }
        skip -= 1000;
    }
    if (!chat && !count) {
        return;
    }
    fn_8c0af43c(28, 40, 584, 62, 0x10101080);
    if (frac != 0) {
        fn_8c0af64c(0, 44, 640, 54);
    }
    y = 44 - frac * 18;
    for (i = 0; i < count; i++) {
        fn_8c055d78(buf, &g_8c522f74.text[(lines[i] % 120) * 34], 68);
        buf[34] = 0;
        fn_8c0aef24(48, y, &g_8c10c70c, 255, 259, buf);
        y += 18;
    }
    fn_8c0af64c(0, 0, 0, 0);
    if (!chat) {
        return;
    }
    if (g_8c522f6c) {
        label = "TEAM:";
        x = 136;
    } else {
        label = "SAY:";
        x = 118;
    }
    fn_8c0aef24(48, 80, &g_8c10c70c, 0xa0a0a0ff, 19, label);
    fn_8c0ab132(x, 80, &g_8c522eb8, 1);
}

void fn_8c0aa156(void)
{
    char prompt[8];
    short buf[36];
    float frac;
    float y;
    float h;
    float yy;
    int seconds;
    int row;
    int i;

    if (g_8c522f74.opentime > 0) {
        frac = (g_8c232be0.realtime - g_8c522f74.opentime) * 0.002f;
        if (frac > 1) {
            frac = 1;
            g_8c522f74.opentime = 0;
        }
    } else if (g_8c522f74.opentime < 0) {
        frac = 1 - (g_8c232be0.realtime + g_8c522f74.opentime) * 0.002f;
        if (frac < 0) {
            g_8c522f74.opentime = 0;
            g_8c232be0.keyCatchers &= ~1;
            return;
        }
    } else {
        frac = 1;
    }
    y = frac * 364 - 304;
    fn_8c0af296(40, (int)y, 560, 304, -1, g_8c525afc);
    fn_8c0af296(40, (int)y, 560, 24, 76, g_8c525aa0);
    fn_8c0af296(40, (int)(y + 280), 560, 24, 76, g_8c525aa0);
    fn_8c0af296(30, y - 9, 580, 324, -1, g_8c525b00);
    if (g_8c232be0.locals[g_8c522f74.local].caps) {
        fn_8c0aef24(410, (int)(y - 2), &g_8c10d7a8, 0xff7700ff, 2, "\x08\t\t\t\n");
    }
    fn_8c0aef24(410, (int)(y - 2), &g_8c10d7a8, 255, 2, "\x05\x06\x06\x06\x07");
    fn_8c0aef24(420, (int)y, &g_8c10d6e0, 0x888888ff, 2, "CAPS");
    if (g_8c232be0.locals[g_8c522f74.local].num) {
        fn_8c0aef24(504, (int)(y - 2), &g_8c10d7a8, 0xff7700ff, 2, "\x08\t\t\n");
    }
    fn_8c0aef24(504, (int)(y - 2), &g_8c10d7a8, 255, 2, "\x05\x06\x06\x07");
    fn_8c0aef24(514, (int)y, &g_8c10d6e0, 0x888888ff, 2, "NUM");
    if (g_8c2e1310) {
        seconds = fn_8c0521e8();
    } else {
        seconds = 0;
    }
    fn_8c0aef24(48, y + 4, &g_8c10d6e0, 0x707070ff, 2, va("ONLINE FOR: %2.2d:%2.2d:%2.2d", seconds / 3600, seconds / 60 % 60, seconds % 60));
    if (g_8c522f74.display < g_8c522f74.current - 1) {
        fn_8c0af296(40, (int)(y + 280), 560, 2, 0x1672ffff, g_8c525aa0);
    }
    if (g_8c522f74.scroll > 0) {
        g_8c522f74.scroll -= g_8c232be0.frametime * 0.11999999f;
        if (g_8c522f74.scroll < 0) {
            g_8c522f74.scroll = 0;
        }
    } else if (g_8c522f74.scroll < 0) {
        g_8c522f74.scroll += g_8c232be0.frametime * 0.11999999f;
        if (g_8c522f74.scroll > 0) {
            g_8c522f74.scroll = 0;
        }
    }
    h = g_8c10d6e0.height * g_8c10d6e0.lines;
    fn_8c0af64c(0, y + 24, 640, h * 16);
    yy = y + h * 16 + g_8c522f74.scroll + 24;
    row = g_8c522f74.display + 1;
    for (i = 0; i < 18; i++, row--, yy -= h) {
        if (row < 0) {
            break;
        }
        if (g_8c522f74.current - row >= 120) {
            continue;
        }
            fn_8c055d78(buf, &g_8c522f74.text[(row % 120) * 34], 68);
            buf[34] = 0;
            fn_8c0aef24(48, yy, &g_8c10d6e0, 255, 258, buf);
    }
    fn_8c0af64c(0, 0, 0, 0);
    sprintf(prompt, "^%c]", g_8c10c734 + '0');
    fn_8c0aef24(48, y + 284, &g_8c10d6e0, 0xa0a0a0ff, 514, prompt);
    fn_8c0ab132(64, y + 284, &g_8c522f74.field, 1);
}

void fn_8c0aa5b4(void)
{
    g_8c522f74.display--;
    if (g_8c522f74.display < g_8c522f74.first) {
        g_8c522f74.display = g_8c522f74.first;
    } else {
        g_8c522f74.scroll = -(g_8c10d6e0.height * g_8c10d6e0.lines);
    }
}

void fn_8c0aa5ec(void)
{
    g_8c522f74.display++;
    if (g_8c522f74.display > g_8c522f74.current - 1) {
        g_8c522f74.display = g_8c522f74.current - 1;
    } else {
        g_8c522f74.scroll = g_8c10d6e0.height * g_8c10d6e0.lines;
    }
}

void fn_8c0aa660(void)
{
    g_8c522f74.display = g_8c522f74.first;
}

void fn_8c0aa66c(void)
{
    g_8c522f74.display = g_8c522f74.current - 1;
}

void fn_8c0aa67a(void)
{
    if (g_8c522f74.active) {
        fn_8c0ab114(&g_8c522f74.field);
        fn_8c0a9e1e();
        g_8c232be0.keyCatchers &= ~1;
        g_8c522f74.opentime = 0;
    }
}

void fn_8c0aa6a8(const char *s)
{
    int i;

    if (Q_stricmpn(s, g_8c5255e0, strlen(g_8c5255e0))) {
        return;
    }
    g_8c5259e4++;
    if (g_8c5259e4 == 1) {
        Q_strncpyz(g_8c5255e4, s, sizeof(g_8c5255e4));
        return;
    }
    for (i = 0; s[i]; i++) {
        if (tolower(g_8c5255e4[i]) != tolower(s[i])) {
            g_8c5255e4[i] = 0;
        }
    }
}

void fn_8c0aa780(const char *s)
{
    if (!Q_stricmpn(s, g_8c5255e4, strlen(g_8c5255e4))) {
        Com_Printf("^5    %s\n", s);
    }
}

void fn_8c0aa7b2(short *out)
{
    char buf[128];
    char *p;
    int size;
    int len;
    int i;

    buf[0] = 0;
    size = 128;
    p = buf;
    for (i = 1; i < Cmd_Argc(); i++) {
        Com_sprintf(p, size, " %s", Cmd_Argv(i));
        len = strlen(p);
        p += len;
        size -= len;
    }
    len = fn_8c0ab06c(out);
    out += len;
    fn_8c0af7e4(buf, 64, 0, out);
}

void fn_8c0aa832(void)
{
    char text[1024];
    int slash;
    int n;

    fn_8c0af764(g_8c522f74.field.buffer, 1024, 1024, 0, text);
    Cmd_TokenizeString(text);
    g_8c5255e0 = Cmd_Argv(0);
    if (*g_8c5255e0 == '\\' || *g_8c5255e0 == '/') {
        slash = 1;
        g_8c5255e0++;
    } else if (g_8c232be0.locals[g_8c522f74.local].state == 9) {
        slash = 1;
    } else {
        slash = 0;
    }
    if (!strlen(g_8c5255e0)) {
        return;
    }
    g_8c5259e4 = 0;
    g_8c5255e4[0] = 0;
    Cmd_CommandCompletion(fn_8c0aa6a8);
    Cvar_CommandCompletion(fn_8c0aa6a8);
    if (g_8c5259e4 == 0) {
        return;
    }
    if (g_8c5259e4 == 1) {
        if (slash) {
            Com_sprintf(text, 1024, "\\^%c%s", g_8c10c734 + '0', g_8c5255e4);
        } else {
            Com_sprintf(text, 1024, "^%c%s", g_8c10c734 + '0', g_8c5255e4);
        }
        fn_8c0af7e4(text, 128, 1, g_8c522f74.field.buffer);
        if (Cmd_Argc() == 1) {
            n = fn_8c0ab06c(g_8c522f74.field.buffer);
            g_8c522f74.field.buffer[n] = (g_8c10c734 << 8) | ' ';
            g_8c522f74.field.buffer[n + 1] = 0;
        } else {
            fn_8c0aa7b2(g_8c522f74.field.buffer);
        }
        g_8c522f74.field.cursor = fn_8c0ab06c(g_8c522f74.field.buffer);
        return;
    }
    if (slash) {
        Com_sprintf(text, 1024, "^%c\\%s", g_8c10c734 + '0', g_8c5255e4);
    } else {
        Com_sprintf(text, 1024, "^%c%s", g_8c10c734 + '0', g_8c5255e4);
    }
    fn_8c0af7e4(text, 128, 1, g_8c522f74.field.buffer);
    fn_8c0aa7b2(g_8c522f74.field.buffer);
    g_8c522f74.field.cursor = fn_8c0ab06c(g_8c522f74.field.buffer);
    fn_8c0af764(g_8c522f74.field.buffer, 1024, 1024, 1, text);
    Com_Printf("^%c]%s\n", g_8c10c734 + '0', text);
    Cmd_CommandCompletion(fn_8c0aa780);
    Cvar_CommandCompletion(fn_8c0aa780);
}

void fn_8c0aaa94(int local, int key)
{
    char text[1024];
    int ctrl;
    char *cmd;

    if (g_8c522f74.opentime) {
        return;
    }
    if (local != g_8c522f74.local) {
        return;
    }
    g_8c522f74.field.unknown44 = 0;
    ctrl = fn_8c04c2d0(g_8c522f74.local, 136);
    if (ctrl && key >= 'A' && key <= 'Z') {
        key += 32;
    }
    if (key == 13 || key == 174) {
        fn_8c0af764(g_8c522f74.field.buffer, 1024, 1024, 1, text);
        Com_Printf("^%c]%s\n", g_8c10c734 + '0', text);
        if (!text[0]) {
            return;
        }
        cmd = (char *)g_8c522f74.field.buffer;
        if (g_8c232be0.locals[g_8c522f74.local].state != 9 || *cmd == '\\' || *cmd == '/') {
            fn_8c06bdd4(text, 1024, text);
            if (*cmd == '\\' || *cmd == '/') {
                text[0] = '\\';
            } else {
                Cbuf_AddText("\\");
            }
            Cbuf_AddText(text);
            Cbuf_AddText("\n");
        } else {
            Cbuf_AddText(va("cmd %d say %s\n", local, text));
        }
        g_8c522f74.history[g_8c522f74.nextHistoryLine % 8] = g_8c522f74.field;
        g_8c522f74.nextHistoryLine++;
        g_8c522f74.historyLine = g_8c522f74.nextHistoryLine;
        fn_8c0ab114(&g_8c522f74.field);
        return;
    }
    if (ctrl && key == 'l') {
        Cbuf_AddText("clear\n");
        return;
    }
    if (key == 9) {
        fn_8c0aa832();
        return;
    }
    if (key == 131 || key == 166 || (ctrl && key == 'p')) {
        if (g_8c522f74.nextHistoryLine - g_8c522f74.historyLine < 8 && g_8c522f74.historyLine > 0) {
            g_8c522f74.historyLine--;
        }
        g_8c522f74.field = g_8c522f74.history[g_8c522f74.historyLine % 8];
        return;
    }
    if (key == 132 || key == 172 || (ctrl && key == 'n')) {
        if (g_8c522f74.historyLine == g_8c522f74.nextHistoryLine) {
            return;
        }
        g_8c522f74.historyLine++;
        g_8c522f74.field = g_8c522f74.history[g_8c522f74.historyLine % 8];
        return;
    }
    if (key == 141) {
        fn_8c0aa5b4();
        return;
    }
    if (key == 140) {
        fn_8c0aa5ec();
        return;
    }
    if (ctrl && key == 142) {
        fn_8c0aa660();
        return;
    }
    if (ctrl && key == 143) {
        fn_8c0aa66c();
        return;
    }
    fn_8c0ab338(&g_8c522f74.field, local, key);
}

void fn_8c0aad70(int active)
{
    g_8c522f74.unknown0 = active;
    if (!active) {
        fn_8c0aa67a();
    }
}

void fn_8c0aada8(int local)
{
    if (g_8c232be0.splitscreen > 1) {
        return;
    }
    if (g_8c232be0.keyCatchers & 1) {
        if (local == g_8c522f74.local && !g_8c522f74.opentime) {
            g_8c522f74.opentime = -g_8c232be0.realtime;
            fn_8c0a9e1e();
            fn_8c0ae612(g_8c525c78);
        }
    } else if (g_8c3e9e18->integer || g_8c522f74.unknown0) {
        g_8c232be0.keyCatchers |= 1;
        g_8c522f74.opentime = g_8c232be0.realtime;
        g_8c522f74.local = local;
        fn_8c0ab114(&g_8c522f74.field);
        fn_8c0ae612(g_8c525c70);
    }
}

void fn_8c0aae50(void)
{
    int i;

    g_8c522f74.field.font = &g_8c10d6e0;
    g_8c522f74.field.maxchars = 64;
    g_8c522f74.field.width = 33;
    g_8c522f74.field.unknown8 = 512;
    g_8c522f74.field.hint = "^5PRESS ~ or F12 TO TOGGLE CONSOLE DURING GAME. TYPE \"\\HELP\" FOR A LIST OF COMMANDS.";
    g_8c522f74.field.color = 255;
    g_8c522f74.field.color2 = 255;
    fn_8c0ab114(&g_8c522f74.field);
    for (i = 0; i < 8; i++) {
        fn_8c055d78(&g_8c522f74.history[i], &g_8c522f74.field, sizeof(field_t));
    }
    g_8c522eb8.font = &g_8c10c70c;
    g_8c522eb8.maxchars = 64;
    g_8c522eb8.width = 28;
    g_8c522eb8.unknown8 = 512;
    g_8c522eb8.hint = "";
    g_8c522eb8.color = 255;
    g_8c522eb8.color2 = 255;
    Cmd_AddCommand("!clear", fn_8c0a9dcc);
    fn_8c0a9dcc();
    g_8c522f74.active = 1;
}

void fn_8c0aaefa(char *txt)
{
    int c;
    int l;
    int color;
    int newword;
    char *p;
    int c2;

    if (!g_8c522f74.active) {
        return;
    }
    if (g_8c232be0.noprint) {
        return;
    }
    color = 7;
    newword = 0;
    while (1) {
        c = *txt++;
        if (!c) {
            break;
        }
        if (c == '^' && *txt) {
            c = *txt++;
            if (c != '^') {
                if (c >= '0' && c <= '?') {
                    color = c - '0';
                }
                continue;
            }
        }
        if (newword) {
            l = 0;
            p = txt - 1;
            do {
                c2 = *p++;
                if (c2 <= ' ') {
                    break;
                }
                if (c2 == '^' && *p) {
                    c2 = *p++;
                    if (c2 != '^') {
                        continue;
                    }
                }
                l++;
            } while (l < 34);
            if (g_8c522f74.x + l >= 34) {
                fn_8c0a9e70();
            }
        }
        switch (c) {
        case '\n':
            fn_8c0a9e70();
            break;
        case '\r':
            g_8c522f74.x = 0;
            break;
        default:
            g_8c522f74.text[(g_8c522f74.current % 120) * 34 + g_8c522f74.x] = (color << 8) | c;
            g_8c522f74.x++;
            if (g_8c522f74.x >= 34) {
                fn_8c0a9e70();
            }
            break;
        }
        if (g_8c522f74.x > 0 && c <= ' ') {
            newword = 1;
        } else {
            newword = 0;
        }
    }
}

