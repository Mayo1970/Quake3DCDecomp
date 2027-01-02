/* ui_alert.c; the connection alert screen and the pop-up list menu. */
#define NULL ((void *)0)

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    int pad0[3];
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(int down, int key);
    int pad1[2];
    int time;
    int frames;
    int depth;
} menu_t;

typedef struct {
    int pad[10];
} font_t;

typedef struct {
    char *text;
    int disabled;
    unsigned int color;
} listitem_t;

typedef struct listmenu_s {
    char *title;
    int numitems;
    listitem_t *items;
    void (*callback)(struct listmenu_s *m, int event);
    int top;
    int cursor;
    int opentime;
    int closetime;
} listmenu_t;

typedef struct {
    int x;
    int y;
    float s;
    float t;
} vert_t;

typedef struct {
    float x[4];
    float y[4];
    float s[4];
    float t[4];
    unsigned int color[4];
} quad_t;

extern clientStatic_t cls;
extern int uiMenuCommand;
extern int uiShader_white;
extern int uiShader_popup;
extern int uiSound_in;
extern int uiSound_move;
extern int uiSound_out;
extern font_t fontBigGlow_200x200;
extern font_t fontBig_200x200;
extern font_t fontProp_67x70;
extern font_t fontProp_54x50;
extern font_t fontFixed_150x150;

void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *str);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
void UI2_DrawPicGradientH(int x, int y, int w, int h, unsigned int color1, unsigned int color2, int shader);
void UI2_PushMenu(menu_t *menu, int flags);
void Fade_Start(int a, void (*fn)(void), int b);
void Fade_ComError(void);
int RE_RegisterShaderNoMip(char *name);
void RE_DrawQuad2D(quad_t *q, int shader);
void RE_DrawPoly2D(vert_t *v, int n, int shader, unsigned int color);
void RE_DrawLines2D(vert_t *v, int n, float width, int color);
void UI2_PlaySound(int sound);
int Key_IsDown(int a, int key);

static void Alert_Draw(void);
static int Alert_Key(int down, int key);

static int alertShader_loading3;

static menu_t alertMenu = {
    {0, 0, 0}, NULL, Alert_Draw, Alert_Key, {0, 0}, 0, 0, 0
};

static int listMenuDepth;
static listmenu_t *listMenuStack[8];
static listmenu_t *listMenuUpper;
static listmenu_t *listMenuLower;

static void Alert_Draw(void)
{
    char *s;

    if (alertShader_loading3) {
        UI2_DrawPic(0, 0, 640, 480, -1, alertShader_loading3);
    }
    UI2_DrawString(320, 55, &fontBigGlow_200x200, 0x400000ff, 24, "ALERT");
    UI2_DrawString(320, 55, &fontBig_200x200, 255, 8, "ALERT");
    switch (uiMenuCommand) {
    case 7:
        s = "SERVER NOT RESPONDING.";
        break;
    case 6:
        s = "DISCONNECTED FROM SERVER.";
        break;
    case 8:
        s = "SERVER FAILURE.";
        break;
    case 14:
        s = "CANCELED CONNECTION.";
        break;
    }
    UI2_DrawString(320, 180, &fontProp_67x70, 0xff7700ff, 9, s);
    UI2_DrawString(320, 220, &fontProp_67x70, 0xff7700ff, 137, "CONNECTION CLOSED.");
    UI2_DrawString(320, 420, &fontProp_67x70, 0x88ffff, 25, "PRESS ANY KEY");
}

static int Alert_Key(int down, int key)
{
    int sound;

    (void)down;
    if (key && cls.realtime - alertMenu.time > 1000) {
        Fade_Start(3, Fade_ComError, 0);
        sound = uiSound_in;
    } else {
        sound = 0;
    }
    return sound;
}

void Alert_Open(void)
{
    alertShader_loading3 = RE_RegisterShaderNoMip("loading/loading3");
    UI2_PushMenu(&alertMenu, 1);
}

void UI2_DrawPopupFrame(int x, int y, int w, int h, char *text)
{
    quad_t q;
    vert_t v[16];
    int shader;

    q.color[0] = q.color[1] = q.color[2] = q.color[3] = 0x66ff80;
    q.s[0] = 0;
    q.t[0] = 0;
    q.s[1] = 0;
    q.t[1] = 0;
    q.s[2] = 0;
    q.t[2] = 0;
    q.t[3] = q.s[3] = 0;
    q.x[0] = x + 25;
    q.y[0] = y - 25;
    q.x[1] = x + w - 25;
    q.y[1] = q.y[0];
    q.x[2] = x + w;
    q.y[2] = y;
    q.x[3] = x;
    q.y[3] = y;
    shader = uiShader_white;
    RE_DrawQuad2D(&q, shader);

    v[0].s = v[5].s = 0;
    v[1].s = v[2].s = 1;
    v[3].s = (float)(w - 25) / w;
    v[4].s = 1 - v[3].s;
    v[0].t = v[1].t = 0;
    v[2].t = v[5].t = 1 - 25.0f / h;
    v[3].t = v[4].t = 1;
    v[0].x = v[5].x = x;
    v[1].x = v[2].x = x + w;
    v[3].x = x + w - 25;
    v[4].x = x + 25;
    v[0].y = v[1].y = y;
    v[2].y = v[5].y = y + h;
    v[3].y = v[4].y = y + h + 25;
    RE_DrawPoly2D(v, 6, uiShader_popup, 0xc0c0c0b0);

    v[0].x = x + 25;
    v[0].y = y - 25;
    v[1].x = x + w - 25;
    v[1].y = v[0].y;
    v[2].x = x + w;
    v[2].y = y;
    v[3].x = x;
    v[3].y = y;
    v[4].x = v[0].x;
    v[4].y = v[0].y;
    v[5].x = x;
    v[5].y = y;
    v[6].x = x;
    v[6].y = y + h;
    v[7].x = x + 25;
    v[7].y = y + h + 25;
    v[8].x = x + w - 25;
    v[8].y = v[7].y;
    v[9].x = x + w;
    v[9].y = v[6].y;
    v[10].x = v[9].x;
    v[10].y = y;
    RE_DrawLines2D(v, 11, 1.5f, 0xa0);

    UI2_DrawString(x + w / 2, y - 18, &fontProp_54x50, 255, 8, text);
}

static void ListMenu_CursorUp(listmenu_t *m)
{
    for (;;) {
        if (m->cursor == m->numitems && m->numitems > 4) {
            m->cursor = m->top + 4;
        } else {
            m->cursor = (m->cursor + m->numitems) % (m->numitems + 1);
        }
        if (m->cursor == m->numitems) break;
        if (!m->items[m->cursor].disabled) break;
    }
    if (m->top > m->cursor) {
        m->top = m->cursor;
    }
}

static void ListMenu_CursorDown(listmenu_t *m)
{
    for (;;) {
        if (m->cursor == m->numitems) {
            m->cursor = m->top;
        } else {
            m->cursor = (m->cursor + 1) % (m->numitems + 1);
        }
        if (m->cursor == m->numitems) break;
        if (!m->items[m->cursor].disabled) break;
    }
    if (m->cursor < m->numitems && m->top < m->cursor - 4) {
        m->top = m->cursor - 4;
    } else if (m->cursor == m->numitems && m->top < m->cursor - 5) {
        m->top = m->cursor - 5;
    }
}

void ListMenu_Push(listmenu_t *m)
{
    if (listMenuDepth >= 1) {
        listMenuLower = listMenuStack[listMenuDepth - 1];
        listMenuLower->closetime = cls.realtime;
    } else {
        listMenuLower = NULL;
    }
    listMenuUpper = m;
    if (m) {
        m->top = 0;
        m->cursor = 0;
        m->opentime = cls.realtime;
        for (;;) {
            if (!m->items[m->cursor].disabled) break;
            m->cursor = (m->cursor + 1) % (m->numitems + 1);
            if (m->cursor == m->numitems) break;
        }
        if (m->cursor < m->numitems && m->top < m->cursor - 4) {
            m->top = m->cursor - 4;
        }
        listMenuStack[listMenuDepth++] = m;
    }
    UI2_PlaySound(uiSound_in);
}

void ListMenu_Pop(void)
{
    if (!listMenuUpper && !listMenuLower) {
        if (listMenuDepth >= 1) {
            listMenuUpper = listMenuStack[listMenuDepth - 1];
            listMenuUpper->opentime = cls.realtime;
        }
    } else {
        if (listMenuDepth >= 1) {
            listMenuUpper = listMenuStack[listMenuDepth - 1];
            listMenuUpper->closetime = cls.realtime;
        } else {
            listMenuUpper = NULL;
        }
        if (listMenuDepth >= 2) {
            listMenuLower = listMenuStack[listMenuDepth - 2];
            listMenuLower->opentime = cls.realtime;
        } else {
            listMenuLower = NULL;
        }
        listMenuDepth--;
    }
    UI2_PlaySound(uiSound_out);
}

void ListMenu_CloseAll(void)
{
    ListMenu_Pop();
    listMenuLower = NULL;
    listMenuDepth = 0;
}

static int ListMenu_HandleKey(listmenu_t *m, int down, int key)
{
    switch (key) {
    case 9:
        if (Key_IsDown(down, 137)) {
            ListMenu_CursorUp(m);
        } else {
            ListMenu_CursorDown(m);
        }
        UI2_PlaySound(uiSound_move);
        break;
    case 208:
    case 200:
    case 183:
    case 131:
    case 166:
    case 212:
        ListMenu_CursorUp(m);
        UI2_PlaySound(uiSound_move);
        break;
    case 209:
    case 201:
    case 184:
    case 132:
    case 172:
    case 213:
        ListMenu_CursorDown(m);
        UI2_PlaySound(uiSound_move);
        break;
    case 205:
    case 191:
    case 13:
        if (m->cursor == m->numitems) {
            ListMenu_Pop();
        } else if (m->callback) {
            m->callback(m, 100);
        }
        break;
    case 207:
    case 204:
    case 192:
    case 27:
        ListMenu_Pop();
        break;
    }
    return 1;
}

static void ListMenu_DrawList(listmenu_t *m)
{
    quad_t q;
    vert_t v[16];
    float frac;
    int shader;
    float fy;
    int x2;
    int h;
    int n;
    int x;
    int y;
    int i;
    int idx;
    int iy;
    unsigned int color;

    if (m->opentime) {
        frac = 1 - (cls.realtime - m->opentime) * 0.003f;
        if (frac < 0) {
            frac = 0;
            m->opentime = 0;
        }
    } else if (m->closetime) {
        frac = (cls.realtime - m->closetime) * 0.003f;
        if (frac > 1) {
            m->closetime = 0;
            if (m == listMenuLower) {
                listMenuLower = NULL;
            } else if (m == listMenuUpper) {
                listMenuUpper = NULL;
            }
            return;
        }
    } else {
        frac = 0;
    }

    n = m->numitems;
    if (n > 5) {
        n = 5;
    }
    x = 360 + frac * 280;
    h = (n - 1) * 20 + n * 16 + 60;
    y = 240 - h / 2;

    q.color[0] = q.color[1] = q.color[2] = q.color[3] = 0x66ff80;
    q.s[0] = 0;
    q.t[0] = 0;
    q.s[1] = 0;
    q.t[1] = 0;
    q.s[2] = 0;
    q.t[2] = 0;
    q.t[3] = q.s[3] = 0;
    q.x[0] = x + 25;
    q.y[0] = y - 25;
    q.x[1] = x + 280;
    q.y[1] = q.y[0];
    q.x[2] = q.x[1];
    q.y[2] = y;
    q.x[3] = x;
    q.y[3] = fy = y;
    shader = uiShader_white;
    RE_DrawQuad2D(&q, shader);

    v[0].s = v[1].s = v[2].s = v[3].s = v[4].s = v[5].s = 0;
    v[0].t = v[1].t = v[2].t = v[3].t = v[4].t = v[5].t = 0;
    v[0].x = v[5].x = x;
    x2 = x + 280;
    v[1].x = v[2].x = x2;
    v[3].x = x + 255;
    v[4].x = x + 25;
    v[1].y = y;
    v[0].y = y;
    v[2].y = v[5].y = y + h;
    v[3].y = v[4].y = y + h + 25;
    RE_DrawPoly2D(v, 6, uiShader_white, 0x101018d0);

    UI2_DrawString(x + 140, y - 18, &fontProp_54x50, 255, 8, m->title);

    iy = y + 20;
    for (i = 0; i < n; i++, iy += 36) {
        idx = m->top + i;
        if (!m->items[idx].disabled) {
            color = m->items[idx].color;
            if (!color) {
                color = 0x66ffff;
            }
            if (idx == m->cursor) {
                UI2_DrawPicGradientH(x + 26, iy - 6, 258, 24, color, color & 0xffffff00, uiShader_white);
                UI2_DrawString(x, iy - 7, &fontFixed_150x150, color, 130, "\x03");
                color = 255;
            }
        } else {
            color = 0x303030ff;
        }
        UI2_DrawString(x + 30, iy, &fontProp_54x50, color, 2, m->items[idx].text);
    }

    x += 140;
    y += h - 8;
    if (m->cursor == m->numitems) {
        UI2_DrawString(x, y - 6, &fontFixed_150x150, 0x66ffff, 8, "\x08\t\t\t\t\t\n");
        color = 255;
    } else {
        UI2_DrawString(x, y - 6, &fontFixed_150x150, 0x66ffff, 8, "\x05\x06\x06\x06\x06\x06\x07");
        color = 0x66ffff;
    }
    UI2_DrawString(x, y, &fontProp_54x50, color, 8, "RETURN");
}

int ListMenu_IsActive(void)
{
    if (!listMenuUpper && !listMenuLower && !listMenuDepth) {
        return 0;
    }
    return 1;
}

void ListMenu_Draw(void)
{
    if (listMenuLower) {
        ListMenu_DrawList(listMenuLower);
    }
    if (listMenuUpper) {
        ListMenu_DrawList(listMenuUpper);
    }
}

int ListMenu_Key(int down, int key)
{
    if (listMenuUpper && !listMenuUpper->opentime && !listMenuUpper->closetime) {
        ListMenu_HandleKey(listMenuUpper, down, key);
    } else if (listMenuLower && !listMenuLower->opentime && !listMenuLower->closetime) {
        ListMenu_HandleKey(listMenuLower, down, key);
    }
    return 0;
}

void ListMenu_Reset(void)
{
    listMenuUpper = NULL;
    listMenuLower = NULL;
    listMenuDepth = 0;
}
