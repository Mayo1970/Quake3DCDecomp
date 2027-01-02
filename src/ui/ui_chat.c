/* The DC console and chat unit, which runs from 0x99b70 to about 0x9b074 in the binary. */
#ifdef __GNUC__
/* Host build only: the DC library prototypes differ from GCC's builtins, and unused variables stay because the
   original object has them. */
#pragma GCC diagnostic ignored "-Wbuiltin-declaration-mismatch"
#pragma GCC diagnostic ignored "-Wunused-variable"
#endif
#define NULL ((void *)0)

typedef struct {
    int localNum;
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
    int flags;
    font_t *font;
    int color;
    int color2;
    int maxchars;
    int width;
    int cursor;
    int unknown36[2];
    int blink;
    short buffer[64];
} field_t;

typedef struct {
    int enabled;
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

extern clientStatic_t cls;
extern font_t fontFixed_100x100;
extern font_t fontFixed_100x140;
extern int uiShader_white;
extern int uiShader_console;
extern int uiShader_console_frame;
extern int netState;

void UI2_ColorCharsToText(short *field, int a, int b, int c, char *out);
int strlen(const char *s);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void CL_AddReliableCommand(localClient_t *lc, char *cmd);
int MField_Key(field_t *field, int local, int key);
void MField_Clear(field_t *field);
int CG_CrosshairPlayer(void);
int CG_LastAttacker(void);
int UI2_TextToColorChars(char *text, int a, int b, short *out);
int Q_stricmpn(const char *s1, const char *s2, int n);
void Q_strncpyz(char *dest, const char *src, int destsize);
void Com_Printf(const char *fmt, ...);
int Cmd_Argc(void);
char *Cmd_Argv(int arg);
void Cmd_TokenizeString(const char *text);
void Cmd_CommandCompletion(void (*callback)(const char *s));
void Cvar_CommandCompletion(void (*callback)(const char *s));
int MField_Length(short *s);
extern unsigned char _ctype[];
int Key_IsDown(int local, int key);
void Cbuf_AddText(const char *text);
char *Q_CleanStrCopy(char *dest, int size, const char *src);
void UI2_PlaySound(int sound);
void Cmd_AddCommand(const char *name, void (*func)(void));

typedef struct {
    char pad[32];
    int integer;
} cvar_t;

extern cvar_t *com_raster;
extern int uiSound_in;
extern int uiSound_out;
#define tolower(c) ((_ctype[(c) & 0xff] & 1) ? (c) + 32 : (c))
void UI2_FillCutCornerRect(int x, int y, int w, int h, unsigned int color);
void UI2_SetClipRect(int x, int y, int w, int h);
void *Com_Memcpy(void *dst, const void *src, int n);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, void *text);
void MField_Draw(int x, int y, field_t *field, int cursor);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
int NET_ConnectedSeconds(void);
char *va(char *format, ...);
int sprintf(char *buf, const char *fmt, ...);

extern int uiShader_font2;

static font_t chatFont = {0, &uiShader_font2, 1.0f, 1.0f, 0, 0.00390625f, 2, 2, 16, 16};
int fieldTextColor = 5;

static field_t chatField;
static int g_8c522f68;
static int chat_team;
static int chat_playerNum;
static console_t con;
static char *completionString;
static char shortestMatch[1024];
static int matchCount;

void Message_Key(int local, int key)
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
        cls.keyCatchers &= ~4;
        break;
    case 13:
    case 174:
    case 204:
        UI2_ColorCharsToText(chatField.buffer, 64, 64, 1, text);
        len = strlen(text);
        for (s = text, i = 0; i < len; i++, s++) {
            c = *s;
            if (c == ';' || c == '%' || c == '"' || c == '\\') {
                *s = '.';
            }
        }
        if (text[0] && cls.locals[local].state == 9) {
            if (chat_playerNum != -1) {
                Com_sprintf(cmd, 1024, "tell %i \"%s\"", chat_playerNum, text);
            } else if (chat_team) {
                Com_sprintf(cmd, 1024, "say_team \"%s\"", text);
            } else {
                Com_sprintf(cmd, 1024, "say \"%s\"", text);
            }
            CL_AddReliableCommand(&cls.locals[local], cmd);
        }
        cls.keyCatchers &= ~4;
        break;
    default:
        MField_Key(&chatField, local, key);
        break;
    }
}

void Message_KeyLocal0(int key)
{
    Message_Key(0, key);
}

void Con_MessageMode(int local, int mode)
{
    if (cls.splitscreen != 1) {
        return;
    }
    if (!cls.locals[local].info->integer) {
        return;
    }
    switch (mode) {
    case 0:
        chat_playerNum = -1;
        chat_team = 0;
        chatField.label = "TO EVERYONE:";
        break;
    case 1:
        chat_playerNum = -1;
        chat_team = 1;
        chatField.label = "TO TEAM:";
        break;
    case 2:
        chat_team = 0;
        chat_playerNum = CG_CrosshairPlayer();
        if (chat_playerNum < 0 || chat_playerNum >= 4) {
            chat_playerNum = -1;
            return;
        }
        chatField.label = "TO TARGET:";
        break;
    case 3:
        chat_team = 0;
        chat_playerNum = CG_LastAttacker();
        if (chat_playerNum < 0 || chat_playerNum >= 4) {
            chat_playerNum = -1;
            return;
        }
        chatField.label = "TO ATTACKER:";
        break;
    }
    MField_Clear(&chatField);
    cls.keyCatchers |= 4;
}

void Con_Clear_f(void)
{
    int i;

    for (i = 0; i < 4096; i++) {
        con.text[i] = (7 << 8) | ' ';
    }
    UI2_TextToColorChars("^5Quake III Arena - Dreamcast", 34, 1, con.text);
    con.first = 0;
    con.display = 0;
    con.current = 1;
    fieldTextColor = 5;
}

void Con_ClearNotify(void)
{
    int i;

    for (i = 0; i < 3; i++) {
        con.times[i] = 0;
    }
}

void Con_Linefeed(void)
{
    int i;

    if (con.current >= 0) {
        con.times[con.current % 3] = cls.realtime + 5000;
    }
    con.x = 0;
    if (con.display == con.current - 1) {
        con.display++;
        con.scroll = fontFixed_100x100.height * fontFixed_100x100.lines;
    }
    con.current++;
    for (i = 0; i < 34; i++) {
        con.text[(con.current % 120) * 34 + i] = (7 << 8) | ' ';
    }
    if (con.current - con.first >= 120) {
        con.first++;
        if (con.display != con.current - 1) {
            con.display++;
        }
    }
}

void Con_DrawNotify(void)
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

    if (cls.keyCatchers & 1) {
        return;
    }
    if (cls.keyCatchers & 4) {
        chat = 1;
    } else {
        chat = 0;
    }
    frac = 0;
    count = 0;
    skip = (2 - chat) * 1000;
    for (i = con.current + chat - 3; i < con.current; i++) {
        if (i < 0) {
            continue;
        }
        time = con.times[i % 3] - skip;
        if (time > cls.realtime) {
            lines[count++] = i;
            if (time - 250 < cls.realtime) {
                frac = 1 - (time - cls.realtime) * 0.0025f;
            }
        }
        skip -= 1000;
    }
    if (!chat && !count) {
        return;
    }
    UI2_FillCutCornerRect(28, 40, 584, 62, 0x10101080);
    if (frac != 0) {
        UI2_SetClipRect(0, 44, 640, 54);
    }
    y = 44 - frac * 18;
    for (i = 0; i < count; i++) {
        Com_Memcpy(buf, &con.text[(lines[i] % 120) * 34], 68);
        buf[34] = 0;
        UI2_DrawString(48, y, &chatFont, 255, 259, buf);
        y += 18;
    }
    UI2_SetClipRect(0, 0, 0, 0);
    if (!chat) {
        return;
    }
    if (chat_team) {
        label = "TEAM:";
        x = 136;
    } else {
        label = "SAY:";
        x = 118;
    }
    UI2_DrawString(48, 80, &chatFont, 0xa0a0a0ff, 19, label);
    MField_Draw(x, 80, &chatField, 1);
}

void Con_DrawSolidConsole(void)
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

    if (con.opentime > 0) {
        frac = (cls.realtime - con.opentime) * 0.002f;
        if (frac > 1) {
            frac = 1;
            con.opentime = 0;
        }
    } else if (con.opentime < 0) {
        frac = 1 - (cls.realtime + con.opentime) * 0.002f;
        if (frac < 0) {
            con.opentime = 0;
            cls.keyCatchers &= ~1;
            return;
        }
    } else {
        frac = 1;
    }
    y = frac * 364 - 304;
    UI2_DrawPic(40, (int)y, 560, 304, -1, uiShader_console);
    UI2_DrawPic(40, (int)y, 560, 24, 76, uiShader_white);
    UI2_DrawPic(40, (int)(y + 280), 560, 24, 76, uiShader_white);
    UI2_DrawPic(30, y - 9, 580, 324, -1, uiShader_console_frame);
    if (cls.locals[con.local].caps) {
        UI2_DrawString(410, (int)(y - 2), &fontFixed_100x140, 0xff7700ff, 2, "\x08\t\t\t\n");
    }
    UI2_DrawString(410, (int)(y - 2), &fontFixed_100x140, 255, 2, "\x05\x06\x06\x06\x07");
    UI2_DrawString(420, (int)y, &fontFixed_100x100, 0x888888ff, 2, "CAPS");
    if (cls.locals[con.local].num) {
        UI2_DrawString(504, (int)(y - 2), &fontFixed_100x140, 0xff7700ff, 2, "\x08\t\t\n");
    }
    UI2_DrawString(504, (int)(y - 2), &fontFixed_100x140, 255, 2, "\x05\x06\x06\x07");
    UI2_DrawString(514, (int)y, &fontFixed_100x100, 0x888888ff, 2, "NUM");
    if (netState) {
        seconds = NET_ConnectedSeconds();
    } else {
        seconds = 0;
    }
    UI2_DrawString(48, y + 4, &fontFixed_100x100, 0x707070ff, 2, va("ONLINE FOR: %2.2d:%2.2d:%2.2d", seconds / 3600,
        seconds / 60 % 60, seconds % 60));
    if (con.display < con.current - 1) {
        UI2_DrawPic(40, (int)(y + 280), 560, 2, 0x1672ffff, uiShader_white);
    }
    if (con.scroll > 0) {
        con.scroll -= cls.frametime * 0.11999999f;
        if (con.scroll < 0) {
            con.scroll = 0;
        }
    } else if (con.scroll < 0) {
        con.scroll += cls.frametime * 0.11999999f;
        if (con.scroll > 0) {
            con.scroll = 0;
        }
    }
    h = fontFixed_100x100.height * fontFixed_100x100.lines;
    UI2_SetClipRect(0, y + 24, 640, h * 16);
    yy = y + h * 16 + con.scroll + 24;
    row = con.display + 1;
    for (i = 0; i < 18; i++, row--, yy -= h) {
        if (row < 0) {
            break;
        }
        if (con.current - row >= 120) {
            continue;
        }
            Com_Memcpy(buf, &con.text[(row % 120) * 34], 68);
            buf[34] = 0;
            UI2_DrawString(48, yy, &fontFixed_100x100, 255, 258, buf);
    }
    UI2_SetClipRect(0, 0, 0, 0);
    sprintf(prompt, "^%c]", fieldTextColor + '0');
    UI2_DrawString(48, y + 284, &fontFixed_100x100, 0xa0a0a0ff, 514, prompt);
    MField_Draw(64, y + 284, &con.field, 1);
}

void Con_PageUp(void)
{
    con.display--;
    if (con.display < con.first) {
        con.display = con.first;
    } else {
        con.scroll = -(fontFixed_100x100.height * fontFixed_100x100.lines);
    }
}

void Con_PageDown(void)
{
    con.display++;
    if (con.display > con.current - 1) {
        con.display = con.current - 1;
    } else {
        con.scroll = fontFixed_100x100.height * fontFixed_100x100.lines;
    }
}

void Con_Top(void)
{
    con.display = con.first;
}

void Con_Bottom(void)
{
    con.display = con.current - 1;
}

void Con_Close(void)
{
    if (con.active) {
        MField_Clear(&con.field);
        Con_ClearNotify();
        cls.keyCatchers &= ~1;
        con.opentime = 0;
    }
}

void FindMatches(const char *s)
{
    int i;

    if (Q_stricmpn(s, completionString, strlen(completionString))) {
        return;
    }
    matchCount++;
    if (matchCount == 1) {
        Q_strncpyz(shortestMatch, s, sizeof(shortestMatch));
        return;
    }
    for (i = 0; s[i]; i++) {
        if (tolower(shortestMatch[i]) != tolower(s[i])) {
            shortestMatch[i] = 0;
        }
    }
}

void PrintMatches(const char *s)
{
    if (!Q_stricmpn(s, shortestMatch, strlen(shortestMatch))) {
        Com_Printf("^5    %s\n", s);
    }
}

void keyConcatArgs(short *out)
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
    len = MField_Length(out);
    out += len;
    UI2_TextToColorChars(buf, 64, 0, out);
}

void CompleteCommand(void)
{
    char text[1024];
    int slash;
    int n;

    UI2_ColorCharsToText(con.field.buffer, 1024, 1024, 0, text);
    Cmd_TokenizeString(text);
    completionString = Cmd_Argv(0);
    if (*completionString == '\\' || *completionString == '/') {
        slash = 1;
        completionString++;
    } else if (cls.locals[con.local].state == 9) {
        slash = 1;
    } else {
        slash = 0;
    }
    if (!strlen(completionString)) {
        return;
    }
    matchCount = 0;
    shortestMatch[0] = 0;
    Cmd_CommandCompletion(FindMatches);
    Cvar_CommandCompletion(FindMatches);
    if (matchCount == 0) {
        return;
    }
    if (matchCount == 1) {
        if (slash) {
            Com_sprintf(text, 1024, "\\^%c%s", fieldTextColor + '0', shortestMatch);
        } else {
            Com_sprintf(text, 1024, "^%c%s", fieldTextColor + '0', shortestMatch);
        }
        UI2_TextToColorChars(text, 128, 1, con.field.buffer);
        if (Cmd_Argc() == 1) {
            n = MField_Length(con.field.buffer);
            con.field.buffer[n] = (fieldTextColor << 8) | ' ';
            con.field.buffer[n + 1] = 0;
        } else {
            keyConcatArgs(con.field.buffer);
        }
        con.field.cursor = MField_Length(con.field.buffer);
        return;
    }
    if (slash) {
        Com_sprintf(text, 1024, "^%c\\%s", fieldTextColor + '0', shortestMatch);
    } else {
        Com_sprintf(text, 1024, "^%c%s", fieldTextColor + '0', shortestMatch);
    }
    UI2_TextToColorChars(text, 128, 1, con.field.buffer);
    keyConcatArgs(con.field.buffer);
    con.field.cursor = MField_Length(con.field.buffer);
    UI2_ColorCharsToText(con.field.buffer, 1024, 1024, 1, text);
    Com_Printf("^%c]%s\n", fieldTextColor + '0', text);
    Cmd_CommandCompletion(PrintMatches);
    Cvar_CommandCompletion(PrintMatches);
}

void Console_Key(int local, int key)
{
    char text[1024];
    int ctrl;
    char *cmd;

    if (con.opentime) {
        return;
    }
    if (local != con.local) {
        return;
    }
    con.field.blink = 0;
    ctrl = Key_IsDown(con.local, 136);
    if (ctrl && key >= 'A' && key <= 'Z') {
        key += 32;
    }
    if (key == 13 || key == 174) {
        UI2_ColorCharsToText(con.field.buffer, 1024, 1024, 1, text);
        Com_Printf("^%c]%s\n", fieldTextColor + '0', text);
        if (!text[0]) {
            return;
        }
        cmd = (char *)con.field.buffer;
        if (cls.locals[con.local].state != 9 || *cmd == '\\' || *cmd == '/') {
            Q_CleanStrCopy(text, 1024, text);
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
        con.history[con.nextHistoryLine % 8] = con.field;
        con.nextHistoryLine++;
        con.historyLine = con.nextHistoryLine;
        MField_Clear(&con.field);
        return;
    }
    if (ctrl && key == 'l') {
        Cbuf_AddText("clear\n");
        return;
    }
    if (key == 9) {
        CompleteCommand();
        return;
    }
    if (key == 131 || key == 166 || (ctrl && key == 'p')) {
        if (con.nextHistoryLine - con.historyLine < 8 && con.historyLine > 0) {
            con.historyLine--;
        }
        con.field = con.history[con.historyLine % 8];
        return;
    }
    if (key == 132 || key == 172 || (ctrl && key == 'n')) {
        if (con.historyLine == con.nextHistoryLine) {
            return;
        }
        con.historyLine++;
        con.field = con.history[con.historyLine % 8];
        return;
    }
    if (key == 141) {
        Con_PageUp();
        return;
    }
    if (key == 140) {
        Con_PageDown();
        return;
    }
    if (ctrl && key == 142) {
        Con_Top();
        return;
    }
    if (ctrl && key == 143) {
        Con_Bottom();
        return;
    }
    MField_Key(&con.field, local, key);
}

void Con_SetEnabled(int active)
{
    con.enabled = active;
    if (!active) {
        Con_Close();
    }
}

void Con_ToggleConsole_f(int local)
{
    if (cls.splitscreen > 1) {
        return;
    }
    if (cls.keyCatchers & 1) {
        if (local == con.local && !con.opentime) {
            con.opentime = -cls.realtime;
            Con_ClearNotify();
            UI2_PlaySound(uiSound_out);
        }
    } else if (com_raster->integer || con.enabled) {
        cls.keyCatchers |= 1;
        con.opentime = cls.realtime;
        con.local = local;
        MField_Clear(&con.field);
        UI2_PlaySound(uiSound_in);
    }
}

void Con_Init(void)
{
    int i;

    con.field.font = &fontFixed_100x100;
    con.field.maxchars = 64;
    con.field.width = 33;
    con.field.flags = 512;
    con.field.hint = "^5PRESS ~ or F12 TO TOGGLE CONSOLE DURING GAME. TYPE \"\\HELP\" FOR A LIST OF COMMANDS.";
    con.field.color = 255;
    con.field.color2 = 255;
    MField_Clear(&con.field);
    for (i = 0; i < 8; i++) {
        Com_Memcpy(&con.history[i], &con.field, sizeof(field_t));
    }
    chatField.font = &chatFont;
    chatField.maxchars = 64;
    chatField.width = 28;
    chatField.flags = 512;
    chatField.hint = "";
    chatField.color = 255;
    chatField.color2 = 255;
    Cmd_AddCommand("!clear", Con_Clear_f);
    Con_Clear_f();
    con.active = 1;
}

void CL_ConsolePrint(char *txt)
{
    int c;
    int l;
    int color;
    int newword;
    char *p;
    int c2;

    if (!con.active) {
        return;
    }
    if (cls.noprint) {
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
            if (con.x + l >= 34) {
                Con_Linefeed();
            }
        }
        switch (c) {
        case '\n':
            Con_Linefeed();
            break;
        case '\r':
            con.x = 0;
            break;
        default:
            con.text[(con.current % 120) * 34 + con.x] = (color << 8) | c;
            con.x++;
            if (con.x >= 34) {
                Con_Linefeed();
            }
            break;
        }
        if (con.x > 0 && c <= ' ') {
            newword = 1;
        } else {
            newword = 0;
        }
    }
}

