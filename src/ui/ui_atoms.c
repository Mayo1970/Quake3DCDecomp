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

extern clientStatic_t cls;
extern clientInfo_t cgsClientLcd[];
extern int netState;
extern int uiGameType;
extern int chatField;
extern menu_t titleMenu;
extern menu_t confirmMenu;
extern menu_t keyboardMenu;
extern menu_t fadeMenu;

void Com_Error(int level, const char *fmt, ...);
double sin(double x);
void *memset(void *d, int c, unsigned long n);
int FS_LoadZipFile(const char *name);
void *Hunk_Alloc(int size, const char *name);
char *Cmd_Argv(int arg);
int Q_stricmp(const char *a, const char *b);
void Key_ClearStates(void);
void S_StartLocalSound(int sfx, int channel);
int S_RegisterSound(const char *name);
int RE_RegisterShaderNoMip(const char *name);
int DC_RegisterVmuImage(const char *name, int flags);
int Key_IsDown(int player, int key);
void *Z_CreateZone(void *buf, int size, const char *name);
void RE_SetModelZone(void *zone);
int RE_SetResourceTag(int value);
void RE_StretchPic(float x, float y, float w, float h, float s1, float t1, float s2, float t2, int color, int shader);
void RE_DrawQuad2D(poly_t *p, int shader);
void RE_DrawPoly2D(point_t *p, int n, int shader, int color);
void *Com_Memcpy(void *d, const void *s, int n);
int DC_VmuLcdReady(int port);
int DC_VmuDrawLcd(int port, int a, int b, int lcd);
int MField_Key(int *field, int player, int key);
void MField_Draw(int x, int y, int *field, int focus);
void MField_SetText(int *field, int a, int b);
void UI_UpdateLoadingScreen(void);
void Loading_Open(void);
void ListMenu_Reset(void);
void Con_SetEnabled(int a);
void Con_Clear_f(void);
void Title_Open(int a);
void Lobby_Open(void);
void UI_SPLevelMenu(void);
void Splash_Open(void);
void Pause_Open(void);
void Pause_OpenVote(void);
void Alert_Open(void);
void Fade_ComError(void);
void Fade_Start(int a, void (*f)(void), int b);
void UI_SPPostgameMenu_f(void);
void Message_KeyLocal0(int key);
void Keyboard_Open(int *a, void (*f)(int key));
void UI2_RegisterBackdrops(void);

extern int propFontGlyphs[];
extern int bigFontGlyphs[];
extern font_t fontProp_134x100;
extern font_t fontProp_59x44;
extern font_t fontProp_121x90;
extern font_t fontProp_67x50;
extern font_t fontProp_81x60;
extern font_t fontProp_50x50;
extern font_t fontProp_81x50;
extern font_t fontProp_128x95;
extern font_t fontProp_108x80;
extern font_t fontProp_67x70;
extern font_t fontProp_67x150;
extern font_t fontProp_54x120;
extern font_t fontProp_54x50;
extern font_t fontProp_80x150;
extern font_t fontProp_200x200;
extern font_t fontProp_70x60;
extern font_t fontProp_80x80;
extern font_t fontProp_60x60;
extern font_t fontProp_120x150;
extern font_t fontProp_60x120;
extern font_t fontProp_120x120;
extern font_t fontProp_60x100;
extern font_t fontProp_100x100;
extern font_t fontBig_160x160;
extern font_t fontBigGlow_160x160;
extern font_t fontBig_140x140;
extern font_t fontBigGlow_140x140;
extern font_t fontBig_80x120;
extern font_t fontBigGlow_80x120;
extern font_t fontBig_60x100;
extern font_t fontBigGlow_60x100;
extern font_t fontBig_200x200;
extern font_t fontBigGlow_200x200;
extern font_t fontBig_100x100;
extern font_t fontBigGlow_100x100;
extern font_t fontBig_120x120;
extern font_t fontBigGlow_120x120;
extern font_t fontBig_75x200;
extern font_t fontBigGlow_75x200;
extern font_t fontBig_100x150;
extern font_t fontBigGlow_100x150;
extern font_t fontFixed_100x100;
extern font_t fontFixed_120x120;
extern font_t fontFixed_80x90;
extern font_t fontFixed_93x100;
extern font_t fontFixed_80x100;
extern font_t fontFixed_100x140;
extern font_t fontFixed_200x200;
extern font_t fontFixed_150x150;
extern font_t fontFixed_120x140;
extern font_t fontFixed_120x100;
extern font_t fontFixed_120x120Tight;
extern font_t fontFixed_300x300;
extern font_t fontFixed_50x120;
extern font_t fontScoreboard;
extern unsigned int textColorTable[];
int vmuLcdSentMask;
int uiLoadCount;
int uiPlayerMask;
int uiShader_seganet_center0;
int uiShader_seganet_center1;
int uiShader_startup;
int uiShader_white;
int g_8c525aa4;
int g_8c525aa8;
int g_8c525aac;
int g_8c525ab0;
int g_8c525ab4;
int g_8c525ab8;
int g_8c525abc;
int g_8c525ac0;
int uiShader_connecticon_1;
int uiShader_connecticon_2;
int uiShader_connecticon_3;
int uiShader_connecticon_4;
int uiShader_connecticonerror;
int g_8c525ad8;
int g_8c525adc;
int g_8c525ae0;
int g_8c525ae4;
int uiShader_disconnectlayer01;
int uiShader_dialog;
int uiShader_keyboard01;
int uiShader_keyboardsel;
int uiShader_keyboardsel_2;
int uiShader_console;
int uiShader_console_frame;
int uiShader_bracket_left;
int uiShader_bracket_right;
int uiShader_button3_left0;
int uiShader_button3_left1;
int uiShader_button3_center0;
int uiShader_button3_center1;
int uiShader_button3_right0;
int uiShader_button3_right1;
int uiShader_back_layer02;
int uiShader_back_layer03;
int uiShader_back_layer02a;
int uiShader_back_layer03a;
int uiShader_vmu01;
int g_8c525b38;
int uiShader_vmu03;
void *uiZone;
menu_t *menuStack[10];
int menuStackDepth;
int uiShader_setup_control;
int uiShader_setup_player;
int uiShader_setup_speaker;
int uiShader_setup_exit;
int uiShader_setup_vmu;
int uiShader_setup_arrow_left;
int uiShader_setup_arrow_right;
int uiShader_setup_bar;
int uiShader_setup_thumb;
int g_8c525b94;
int g_8c525b98;
int g_8c525b9c;
int g_8c525ba0;
int uiShader_setup_preset_sel;
int uiShader_select;
int uiShader_icon_free_left;
int uiShader_icon_free_right;
int uiShader_icon_tou_left;
int uiShader_icon_tou_right;
int uiShader_icon_team_blue;
int uiShader_icon_team_red;
int uiShader_icon_ctf_blue;
int uiShader_icon_ctf_red;
int g_8c525bcc;
int g_8c525bd0;
int g_8c525bd4;
int g_8c525bd8;
menu_t *activeMenu;
int uiShader_popup;
int uiMenuCommand;
int uiShader_fadelogo;
int uiShader_dc_end;
int uiShader_dc_nomap;
int uiShader_dc_locked;
int uiShader_dc_played;
int uiShader_dc_boss;
int uiShader_medals;
int uiShader_medal_impressive;
int uiShader_medal_excellent;
int uiShader_medal_gauntlet;
int uiShader_medal_frags;
int uiShader_medal_victory;
int uiShader_player_nums;
int uiShader_player_num02;
int uiShader_player_num03;
int uiShader_player_num04;
int uiShader_vmu_ports;
int uiShader_vmu_portb;
int uiShader_vmu_portc;
int uiShader_vmu_portd;
int uiShader_button_a;
int uiShader_button_b;
int uiShader_button_x;
int uiShader_button_y;
int uiShader_button_y2;
int uiShader_frame01;
int uiShader_frame02;
int uiShader_navbar;
int uiShader_navbar_left;
int uiShader_navbar_center;
int uiShader_bracket1_layer;
int uiShader_bracket2_layer;
int uiLcd_logo;
int uiLcd_q3arena;
int uiSound_in;
int uiSound_move;
int uiSound_out;
int uiSound_buzz;
int uiKeyDown;
int uiShader_device_outline;
int uiShader_device_texture;
int uiShader_device_joy;
int uiShader_device_key;
int uiShader_device_mouse;
int uiShader_dreamcastlogo;
int uiShader_device_panther;
int uiShader_font1;
int uiShader_font2;
int uiShader_font4;
int uiShader_font4glow;
int uiClipEnabled;
int uiClipLeft;
int uiClipTop;
int uiClipRight;
int uiClipBottom;
int uiShader_bracket1;
int uiShader_bracket2;
int uiShader_splash1;
int uiShader_newlogo;
int uiShader_pr_sega;

shaderinfo_t uiCommonShaders[] = {
    { &uiShader_font1, "font1" },
    { &uiShader_font2, "font2" },
    { &uiShader_font4, "font4" },
    { &uiShader_font4glow, "font4glow" },
    { &uiShader_white, "white" },
    { &uiShader_console, "console" },
    { &uiShader_console_frame, "ui/console_frame" },
    { &uiShader_disconnectlayer01, "ui/disconnectlayer01" },
    { &uiShader_dialog, "dialog" },
    { &uiShader_fadelogo, "fadelogo" },
    { NULL, NULL }
};
shaderinfo_t uiIngameShaders[] = {
    { &uiShader_setup_bar, "ui/setup/bar" },
    { &uiShader_setup_thumb, "ui/setup/thumb" },
    { &uiShader_setup_preset_sel, "ui/setup/preset_sel" },
    { &uiShader_keyboard01, "ui/keyboard01" },
    { &uiShader_keyboardsel, "ui/keyboardsel" },
    { &uiShader_keyboardsel_2, "ui/keyboardsel_2" },
    { &uiShader_popup, "popup" },
    { NULL, NULL }
};

int UI2_StringWidth(font_t *font, char *text, int style);
int UI2_TextToColorChars(char *text, int size, int colors, short *out);
void UI2_SetClipRect(int x, int y, int w, int h);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
void UI2_DrawPicGradientH(int x, int y, int w, int h, unsigned int c1, unsigned int c2, int shader);
void UI2_SetCursorToId(menu_t *m, int id);
void UI2_PlaySound(int sfx);
void UI2_PopMenu(int flags, int arg);
void UI_SetActiveMenu(int menu, int mask);

void UI2_DrawTextItem(text_t *t, int focus)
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
    UI2_DrawString(t->generic.x, t->generic.y, t->font, color, style, t->text);
}

void UI2_DrawBitmapItem(bitmap_t *b, int focus)
{
    unsigned int color;

    UI2_DrawPic(b->generic.x, b->generic.y, b->w, b->h, -1, *b->shader);
    if (focus && (b->generic.flags & 1)) {
        color = (int)(191.0f + sin(cls.realtime * 0.013333333f) * 63.0f) | 0xffffff00;
        UI2_DrawPic(b->generic.x, b->generic.y, b->w, b->h, color, *b->focusshader);
    }
}

void UI2_InitHelpBox(helpbox_t *box)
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
        box->scroll = -UI2_StringWidth(&fontFixed_100x100, line, 512);
        line[0] = ' ';
        line[1] = 0;
        box->charw = UI2_StringWidth(&fontFixed_100x100, line, 512);
        box->count = UI2_TextToColorChars(box->text, 256, 1, buf);
        box->offset = 0;
    }
}

void UI2_DrawHelpBox(helpbox_t *box)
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
        UI2_DrawString(320, box->generic.y, &fontFixed_100x140, 0x40a0, 8, line);
        line[0] = 5;
        for (i = 1; i < box->lines; i++) {
            line[i] = 6;
        }
        line[i] = 7;
        line[i + 1] = 0;
        UI2_DrawString(320, box->generic.y, &fontFixed_100x140, 0x8888ffff, 8, line);
    }
    w = n * fontFixed_100x100.xscale * fontFixed_100x100.w / 2.0f;
    UI2_SetClipRect(x = 320 - w, 0, w * 2, 480);
    box->scroll += cls.frametime * 0.099999994f;
    if (box->scroll >= box->charw) {
        box->offset++;
        box->offset %= box->count;
        box->scroll -= box->charw;
    }
    UI2_TextToColorChars(box->text, 256, 1, buf);
    n += 2;
    src = &buf[box->offset];
    len = box->count - box->offset;
    if (len >= n) {
        len = n;
    }
    p = out;
    Com_Memcpy(p, src, len * 2);
    n -= len;
    p += len * 2;
    while (n > 0) {
        len = n;
        if (len > box->count) {
            len = box->count;
        }
        Com_Memcpy(p, buf, len * 2);
        n -= len;
        p += len * 2;
    }
    *(short *)p = 0;
    UI2_DrawString(x - box->scroll, box->generic.y + 2, &fontFixed_100x100, 0x8888ffff, 258, out);
    UI2_SetClipRect(0, 0, 0, 0);
}

int UI2_FieldItemKey(field_t *f, int player, int key)
{
    return MField_Key(&f->field, player, key);
}

void UI2_DrawFieldItem(field_t *f, int focus)
{
    MField_Draw(f->generic.x, f->generic.y, &f->field, focus);
}

void UI2_SetFieldItemText(field_t *f, int a)
{
    MField_SetText(&f->field, 0, a);
}

int UI2_SliderKey(slider_t *s, int player, int key)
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
            UI2_PlaySound(uiSound_move);
        } else {
            UI2_PlaySound(uiSound_buzz);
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
            UI2_PlaySound(uiSound_move);
        } else {
            UI2_PlaySound(uiSound_buzz);
        }
        return 1;
    }
    return 0;
}

int UI2_RadioKey(radio_t *r, int player, int key)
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
        UI2_PlaySound(uiSound_move);
        return 1;
    }
    return 0;
}

void UI2_DrawTitle(char *title)
{
    UI2_DrawString(320, 35, &fontBigGlow_160x160, 0xc05900ff, 8, title);
    UI2_DrawString(320, 35, &fontBig_160x160, 0xff, 8, title);
}

void UI2_DrawMenu(menu_t *m)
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
            UI2_DrawTextItem((text_t *)item, focus);
            break;
        case 102:
            UI2_DrawHelpBox((helpbox_t *)item);
            break;
        case 103:
            MField_Draw(item->x, item->y, &((field_t *)item)->field, focus);
            break;
        case 104:
            UI2_DrawBitmapItem((bitmap_t *)item, focus);
            break;
        }
    }
}

int UI2_MoveCursor(menu_t *m, int dir)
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
            UI2_SetCursorToId(m, ret);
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

void UI2_SetCursorToId(menu_t *m, int id)
{
    int i;

    for (i = 0; i < m->count; i++) {
        if (m->items[i]->id == id && !(m->items[i]->flags & 28)) {
            m->cursor = i;
            break;
        }
    }
}

int UI2_DefaultKey(menu_t *m, int player, int key)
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
        sound = UI2_FieldItemKey((field_t *)item, player, key);
        break;
    case 106:
        sound = UI2_SliderKey((slider_t *)item, player, key);
        break;
    case 107:
        sound = UI2_RadioKey((radio_t *)item, player, key);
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
        sound = UI2_MoveCursor(m, 101);
        return sound ? uiSound_move : 0;
    case 210:
    case 185:
    case 202:
    case 133:
    case 168:
        sound = UI2_MoveCursor(m, 103);
        /* Inferred: with a dead branch here, the compiler picks the disc code's registers. */
        if (0) { }
        return sound ? uiSound_move : 0;
    case 9:
        sound = UI2_MoveCursor(m, Key_IsDown(player, 137) ? 101 : 102);
        return sound ? uiSound_move : 0;
    case 209:
    case 184:
    case 201:
    case 132:
    case 172:
    case 213:
        sound = UI2_MoveCursor(m, 102);
        return sound ? uiSound_move : 0;
    case 211:
    case 186:
    case 203:
    case 134:
    case 170:
        sound = UI2_MoveCursor(m, 104);
        return sound ? uiSound_move : 0;
    case 205:
    case 191:
    case 13:
    case 174:
        if (item->callback) {
            ret = item->callback(item, 100);
            if (ret != -1 && ret) {
                old = m->cursor;
                UI2_SetCursorToId(m, ret);
                return m->cursor != old ? uiSound_move : 0;
            }
        }
        break;
    case 207:
    case 192:
    case 27:
        if (menuStackDepth) {
            UI2_PopMenu(0, -1);
        }
        break;
    }
    return 0;
}

void UI2_DrawRects(rect_t *r)
{
    for (;;) {
        if (!r->shader) {
            break;
        }
        UI2_DrawPic(r->x, r->y, r->w, r->h, r->color, *r->shader);
        r++;
    }
}

void UI2_DrawBracketBox(int x, int y, int w, int h, int width, unsigned int color)
{
    UI2_DrawPic(x, y, w, h, color, uiShader_bracket1_layer);
    UI2_DrawPic(x + w, y, width - w * 2, h, color, uiShader_white);
    UI2_DrawPic(x - w + width, y, w, h, color, uiShader_bracket2_layer);
    UI2_DrawPic(x, y, w, h, -1, uiShader_bracket1);
    UI2_DrawPic(x - w + width, y, w, h, -1, uiShader_bracket2);
}

void UI2_DrawBracketFrame(int x, int y, int w, int h, int width, unsigned int color, char *text)
{
    UI2_DrawPic(x, y, w, h, color, uiShader_back_layer02);
    UI2_DrawPic(x + w, y + 5, width - w * 2, h - 5, color, uiShader_white);
    UI2_DrawPic(x - w + width, y, w, h, color, uiShader_back_layer03);
    if (text) {
        UI2_DrawString(x + 85, y + 15, &fontProp_81x50, 0x7080d0c0, 2, text);
        UI2_DrawPicGradientH(x + 47, y + 35, 350, 4, 0x7080d0ff, 0x7080d000, uiShader_white);
    }
    UI2_DrawPic(x + 1, y, w, h, -1, uiShader_bracket_left);
    UI2_DrawPic(x - w + width - 1, y, w, h, -1, uiShader_bracket_right);
}

void UI2_DrawTextButton(int x, int y, unsigned int n, unsigned int color, int glow, char *text)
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
        UI2_DrawString(x, y, &fontFixed_100x140, color, style, buf);
    }
    buf[0] = 5;
    for (i = 1; i <= (int)n; i++) {
        buf[i] = 6;
    }
    buf[i] = 7;
    UI2_DrawString(x, y, &fontFixed_100x140, 0xa0a0a0ff, 8, buf);
    UI2_DrawString(x, y + 2, &fontFixed_100x100, 0xa0a0a0ff, 8, text);
}

int UI_ConsoleCommand(void)
{
    char *s;

    s = Cmd_Argv(0);
    if (*s == '\\') {
        s++;
    }
    if (!Q_stricmp(s, "postgame")) {
        UI_SetActiveMenu(11, 1);
        return 1;
    }
    return 0;
}

void UI2_PlaySound(int sfx)
{
    S_StartLocalSound(sfx, 1);
}

void UI_KeyEvent(int player, int key, int down)
{
    int sound;

    if (!activeMenu) {
        return;
    }
    if (!(uiPlayerMask & (1 << player))) {
        return;
    }
    uiKeyDown = down;
    if (activeMenu->key) {
        sound = activeMenu->key(player, key);
    } else {
        sound = UI2_DefaultKey(activeMenu, player, key);
    }
    if (sound > 0) {
        UI2_PlaySound(sound);
    }
}

void UI2_PopMenu(int flags, int arg)
{
    menu_t *m;
    menu_t *prev;
    int depth;

    if (menuStackDepth < 1) {
        Com_Error(0, "UI2_PopMenu: menu stack underflow");
    }
    m = activeMenu;
    if (m == &titleMenu) {
        return;
    }
    depth = menuStackDepth;
    if (m->close) {
        m->close(m, 200);
        if (menuStackDepth > depth) {
            return;
        }
    }
    if (!(flags & 1)) {
        UI2_PlaySound(uiSound_out);
    }
    menuStackDepth--;
    if (menuStackDepth) {
        prev = activeMenu;
        activeMenu = menuStack[menuStackDepth - 1];
        if (prev == &confirmMenu || prev == &keyboardMenu || prev == &fadeMenu) {
            return;
        }
        activeMenu->frames = 0;
        activeMenu->time = cls.realtime;
        if (!(flags & 4) && activeMenu->frame) {
            activeMenu->frame(arg);
        }
    } else {
        UI_SetActiveMenu(0, 0);
    }
}

void UI2_PushMenu(menu_t *m, int flags)
{
    int i;
    item_t *item;

    if (menuStackDepth >= 10) {
        Com_Error(0, "UI2_PushMenu: menu stack overflow");
    }
    m->depth = menuStackDepth;
    menuStack[menuStackDepth++] = m;
    activeMenu = m;
    m->cursor = 0;
    m->frames = 0;
    m->time = cls.realtime;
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
    if (menuStackDepth > 1 && !(flags & 1)) {
        UI2_PlaySound(uiSound_in);
    }
}

void UI_Refresh(void)
{
    menu_t *m;
    int i;
    int bit;
    int c;
    int lcd;

    m = activeMenu;
    if (!m) {
        return;
    }
    if (m->frames < 2) {
        m->time = cls.realtime;
    }
    m->draw();
    m->frames++;
    if (uiMenuCommand == 1 || uiMenuCommand == 2) {
        for (bit = 1, i = 0; i < 4; i++, bit <<= 1) {
            if (!DC_VmuLcdReady(i)) {
                vmuLcdSentMask &= ~bit;
            } else {
                /* Inferred: with a dead branch here, the compiler picks the disc code's registers. */
                if (0) { }
                if (!(vmuLcdSentMask & bit)) {
                if (uiMenuCommand == 1) {
                    lcd = uiLcd_logo;
                } else {
                    c = cls.controller[i];
                    if (c < 0) {
                        continue;
                    }
                    lcd = cgsClientLcd[cls.locals[c].cl->clientNum].lcd;
                }
                DC_VmuDrawLcd(i, 0, 0, lcd);
                vmuLcdSentMask |= bit;
            }
            }
        }
    }
}

void UI2_RegisterShaders(shaderinfo_t *t)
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

void UI2_LoadIngameAssets(void)
{
    FS_LoadZipFile("system/ui_ingame.zip");
    UI_UpdateLoadingScreen();
    UI2_RegisterShaders(uiIngameShaders);
    uiSound_in = S_RegisterSound("sound/misc/menu1.adp");
    uiSound_move = S_RegisterSound("sound/misc/menu2.adp");
    uiSound_out = S_RegisterSound("sound/misc/menu3.adp");
    uiSound_buzz = S_RegisterSound("sound/misc/menu4.adp");
}

void UI2_SetPlayerMask(int mask)
{
    uiPlayerMask = mask;
}

void UI_SetActiveMenu(int menu, int mask)
{
    int page;

    if (uiMenuCommand == menu) {
        return;
    }
    uiPlayerMask = mask;
    uiMenuCommand = menu;
    Key_ClearStates();
    switch (menu) {
    case 0:
        menuStackDepth = 0;
        activeMenu = NULL;
        uiZone = NULL;
        ListMenu_Reset();
        RE_SetModelZone(NULL);
        cls.keyCatchers &= ~2;
        break;
    case 1:
        uiLoadCount++;
        FS_LoadZipFile("system/ui.zip");
        uiZone = Z_CreateZone(Hunk_Alloc(0x480000, "ui"), 0x480000, "ui");
        RE_SetModelZone(uiZone);
        RE_SetResourceTag(1);
        uiSound_in = S_RegisterSound("sound/misc/menu1.adp");
        uiSound_move = S_RegisterSound("sound/misc/menu2.adp");
        uiSound_out = S_RegisterSound("sound/misc/menu3.adp");
        uiSound_buzz = S_RegisterSound("sound/misc/menu4.adp");
        UI2_RegisterBackdrops();
        uiLcd_logo = DC_RegisterVmuImage("ui/lcd/logo.lcd", 0);
        uiLcd_q3arena = DC_RegisterVmuImage("ui/lcd/q3arena.lcd", 0);
        cls.keyCatchers = 2;
        menuStackDepth = 0;
        uiPlayerMask = -1;
        Con_SetEnabled(0);
        Con_Clear_f();
        ListMenu_Reset();
        if (netState == 8 || uiGameType == 2 || !uiShader_pr_sega) {
            page = 5;
        } else {
            page = 1;
        }
        Title_Open(page);
        if (netState == 8) {
            Lobby_Open();
        } else if (uiGameType == 2) {
            UI_SPLevelMenu();
        } else if (!uiShader_pr_sega) {
            Splash_Open();
        }
        break;
    case 2:
        cls.keyCatchers = 2;
        Pause_Open();
        break;
    case 10:
        cls.keyCatchers = 2;
        Pause_OpenVote();
        break;
    case 5:
        cls.keyCatchers = 2;
        menuStackDepth = 0;
        Loading_Open();
        UI_UpdateLoadingScreen();
        break;
    case 6:
    case 7:
    case 8:
    case 14:
        cls.keyCatchers = 2;
        menuStackDepth = 0;
        uiPlayerMask = -1;
        Alert_Open();
        break;
    case 9:
        cls.keyCatchers = 2;
        Fade_Start(3, Fade_ComError, 0);
        break;
    case 11:
        cls.keyCatchers = 2;
        UI_SPPostgameMenu_f();
        break;
    case 13:
        cls.keyCatchers = 2;
        Keyboard_Open(&chatField, Message_KeyLocal0);
        break;
    }
}

