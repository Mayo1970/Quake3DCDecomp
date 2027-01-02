/* ui_font.c; the DC ui helper library: menu framework, menu stack, sounds, fonts, string and pic draws. */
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
    int (*glyphs)[3];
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
int UI2_StringWidth(font_t *font, char *text, int style);
void *memset(void *d, int c, unsigned long n);
int FS_LoadZipFile(const char *name);
void *Hunk_Alloc(int size, const char *name);
char *Cmd_Argv(int arg);
int Q_stricmp(const char *a, const char *b);
void Key_ClearStates(void);
void S_StartLocalSound(int sfx, int channel);
int S_RegisterSound(const char *name);
int fn_8c08b006(const char *name);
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
void fn_8c09f4f4(void);
void Message_KeyLocal0(int key);
void Keyboard_Open(int *a, void (*f)(int key));
void UI2_RegisterBackdrops(void);

extern int vmuLcdSentMask;
extern int uiLoadCount;
extern int uiPlayerMask;
extern int uiShader_seganet_center0;
extern int uiShader_seganet_center1;
extern int uiShader_startup;
extern int uiShader_white;
extern int g_8c525aa4;
extern int g_8c525aa8;
extern int g_8c525aac;
extern int g_8c525ab0;
extern int g_8c525ab4;
extern int g_8c525ab8;
extern int g_8c525abc;
extern int g_8c525ac0;
extern int uiShader_connecticon_1;
extern int uiShader_connecticon_2;
extern int uiShader_connecticon_3;
extern int uiShader_connecticon_4;
extern int uiShader_connecticonerror;
extern int g_8c525ad8;
extern int g_8c525adc;
extern int g_8c525ae0;
extern int g_8c525ae4;
extern int uiShader_disconnectlayer01;
extern int uiShader_dialog;
extern int uiShader_keyboard01;
extern int uiShader_keyboardsel;
extern int uiShader_keyboardsel_2;
extern int uiShader_console;
extern int uiShader_console_frame;
extern int uiShader_bracket_left;
extern int uiShader_bracket_right;
extern int uiShader_button3_left0;
extern int uiShader_button3_left1;
extern int uiShader_button3_center0;
extern int uiShader_button3_center1;
extern int uiShader_button3_right0;
extern int uiShader_button3_right1;
extern int uiShader_back_layer02;
extern int uiShader_back_layer03;
extern int uiShader_back_layer02a;
extern int uiShader_back_layer03a;
extern int uiShader_vmu01;
extern int g_8c525b38;
extern int uiShader_vmu03;
extern void *uiZone;
extern menu_t *menuStack[10];
extern int menuStackDepth;
extern int uiShader_setup_control;
extern int uiShader_setup_player;
extern int uiShader_setup_speaker;
extern int uiShader_setup_exit;
extern int uiShader_setup_vmu;
extern int uiShader_setup_arrow_left;
extern int uiShader_setup_arrow_right;
extern int uiShader_setup_bar;
extern int uiShader_setup_thumb;
extern int g_8c525b94;
extern int g_8c525b98;
extern int g_8c525b9c;
extern int g_8c525ba0;
extern int uiShader_setup_preset_sel;
extern int uiShader_select;
extern int uiShader_icon_free_left;
extern int uiShader_icon_free_right;
extern int uiShader_icon_tou_left;
extern int uiShader_icon_tou_right;
extern int uiShader_icon_team_blue;
extern int uiShader_icon_team_red;
extern int uiShader_icon_ctf_blue;
extern int uiShader_icon_ctf_red;
extern int g_8c525bcc;
extern int g_8c525bd0;
extern int g_8c525bd4;
extern int g_8c525bd8;
extern menu_t *activeMenu;
extern int uiShader_popup;
extern int uiMenuCommand;
extern int uiShader_fadelogo;
extern int uiShader_dc_end;
extern int uiShader_dc_nomap;
extern int uiShader_dc_locked;
extern int uiShader_dc_played;
extern int uiShader_dc_boss;
extern int uiShader_medals;
extern int uiShader_medal_impressive;
extern int uiShader_medal_excellent;
extern int uiShader_medal_gauntlet;
extern int uiShader_medal_frags;
extern int uiShader_medal_victory;
extern int uiShader_player_nums;
extern int uiShader_player_num02;
extern int uiShader_player_num03;
extern int uiShader_player_num04;
extern int uiShader_vmu_ports;
extern int uiShader_vmu_portb;
extern int uiShader_vmu_portc;
extern int uiShader_vmu_portd;
extern int uiShader_button_a;
extern int uiShader_button_b;
extern int uiShader_button_x;
extern int uiShader_button_y;
extern int uiShader_button_y2;
extern int uiShader_frame01;
extern int uiShader_frame02;
extern int uiShader_navbar;
extern int uiShader_navbar_left;
extern int uiShader_navbar_center;
extern int uiShader_bracket1_layer;
extern int uiShader_bracket2_layer;
extern int uiLcd_logo;
extern int uiLcd_q3arena;
extern int uiSound_in;
extern int uiSound_move;
extern int uiSound_out;
extern int uiSound_buzz;
extern int uiKeyDown;
extern int uiShader_device_outline;
extern int uiShader_device_texture;
extern int uiShader_device_joy;
extern int uiShader_device_key;
extern int uiShader_device_mouse;
extern int uiShader_dreamcastlogo;
extern int uiShader_device_panther;
extern int uiShader_font1;
extern int uiShader_font2;
extern int uiShader_font4;
extern int uiShader_font4glow;
extern int uiClipEnabled;
extern int uiClipLeft;
extern int uiClipTop;
extern int uiClipRight;
extern int uiClipBottom;
extern int uiShader_bracket1;
extern int uiShader_bracket2;
extern int uiShader_splash1;
extern int uiShader_newlogo;
extern int uiShader_pr_sega;
int propFontGlyphs[] = {
    0, 0, 15,
    26, 224, 10,
    141, 224, 21,
    227, 0, 25,
    218, 140, 32,
    206, 112, 31,
    167, 112, 29,
    70, 224, 10,
    7, 196, 11,
    22, 196, 11,
    178, 28, 25,
    179, 56, 25,
    117, 224, 10,
    225, 56, 22,
    5, 224, 10,
    204, 0, 11,
    99, 168, 32,
    218, 168, 16,
    9, 140, 32,
    42, 140, 32,
    75, 140, 32,
    108, 140, 32,
    141, 140, 32,
    0, 168, 32,
    33, 168, 32,
    66, 168, 32,
    48, 224, 10,
    91, 224, 10,
    93, 196, 29,
    225, 28, 23,
    126, 196, 29,
    180, 140, 32,
    147, 168, 28,
    0, 0, 32,
    33, 0, 32,
    66, 0, 32,
    99, 0, 32,
    132, 0, 32,
    0, 28, 32,
    33, 28, 32,
    66, 28, 32,
    239, 168, 12,
    104, 28, 32,
    137, 28, 32,
    0, 56, 32,
    33, 56, 32,
    66, 56, 32,
    99, 56, 32,
    132, 56, 32,
    0, 84, 32,
    33, 84, 32,
    66, 84, 32,
    99, 84, 32,
    132, 84, 32,
    0, 112, 32,
    33, 112, 32,
    202, 196, 26,
    86, 112, 32,
    119, 112, 32,
    162, 196, 14,
    184, 0, 11,
    184, 196, 14,
    188, 168, 20,
    171, 84, 32,
    167, 0, 10,
    43, 196, 17,
    181, 224, 10,
    67, 196, 14,
    221, 84, 30,
};
int bigFontGlyphs[] = {
    235, 222, 20,
    216, 191, 17,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    170, 191, 25,
    197, 191, 17,
    235, 222, 20,
    129, 191, 40,
    6, 160, 20,
    28, 160, 40,
    69, 160, 40,
    110, 160, 40,
    151, 160, 40,
    192, 160, 40,
    6, 191, 40,
    47, 191, 40,
    88, 191, 40,
    235, 191, 17,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    6, 5, 40,
    47, 5, 39,
    88, 5, 39,
    129, 5, 39,
    170, 5, 40,
    6, 36, 40,
    47, 36, 40,
    88, 36, 40,
    129, 36, 17,
    148, 36, 40,
    189, 36, 40,
    6, 67, 39,
    47, 67, 39,
    88, 67, 40,
    129, 67, 40,
    170, 67, 40,
    6, 98, 40,
    47, 98, 40,
    88, 98, 40,
    129, 98, 39,
    170, 98, 40,
    6, 129, 39,
    47, 129, 39,
    88, 129, 28,
    119, 129, 39,
    160, 129, 40,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
    235, 222, 20,
};
font_t fontProp_134x100 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 1.34375f, 1.0f, 4, 0.00390625f, 4, 5, 0, 28 };
font_t fontProp_59x44 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.59125f, 0.44f, 4, 0.00390625f, 2, 2, 0, 28 };
font_t fontProp_121x90 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 1.209375f, 0.9f, 4, 0.00390625f, 1, 1, 0, 28 };
font_t fontProp_67x50 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.671875f, 0.5f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t fontProp_81x60 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.80624992f, 0.6f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t fontProp_50x50 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.5f, 0.5f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t fontProp_81x50 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.80624992f, 0.5f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t fontProp_128x95 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 1.2765625f, 0.95f, 4, 0.00390625f, 4, 5, 0,
    28 };
font_t fontProp_108x80 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 1.075f, 0.8f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_67x70 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.671875f, 0.7f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_67x150 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.671875f, 1.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_54x120 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.5375f, 1.2f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_54x50 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.5375f, 0.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_80x150 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.8f, 1.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_200x200 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 2.0f, 2.0f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_70x60 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.7f, 0.6f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_80x80 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.8f, 0.8f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_60x60 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.6f, 0.6f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t fontProp_120x150 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 1.2f, 1.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_60x120 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.6f, 1.2f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_120x120 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 1.2f, 1.2f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_60x100 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 0.6f, 1.0f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontProp_100x100 = { (int (*)[3])propFontGlyphs, &uiShader_font1, 1.0f, 1.0f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t fontBig_160x160 = { (int (*)[3])bigFontGlyphs, &uiShader_font4, 1.6f, 1.6f, -10, 0.00390625f, 3, 3, 0, 29 };
font_t fontBigGlow_160x160 = { (int (*)[3])bigFontGlyphs, &uiShader_font4glow, 1.6f, 1.6f, -10, 0.00390625f, 3, 3, 0,
    29 };
font_t fontBig_140x140 = { (int (*)[3])bigFontGlyphs, &uiShader_font4, 1.4f, 1.4f, -10, 0.00390625f, 3, 3, 0, 29 };
font_t fontBigGlow_140x140 = { (int (*)[3])bigFontGlyphs, &uiShader_font4glow, 1.4f, 1.4f, -10, 0.00390625f, 3, 3, 0,
    29 };
font_t fontBig_80x120 = { (int (*)[3])bigFontGlyphs, &uiShader_font4, 0.8f, 1.2f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t fontBigGlow_80x120 = { (int (*)[3])bigFontGlyphs, &uiShader_font4glow, 0.8f, 1.2f, -5, 0.00390625f, 3, 3, 0,
    29 };
font_t fontBig_60x100 = { (int (*)[3])bigFontGlyphs, &uiShader_font4, 0.6f, 1.0f, -4, 0.00390625f, 3, 3, 0, 29 };
font_t fontBigGlow_60x100 = { (int (*)[3])bigFontGlyphs, &uiShader_font4glow, 0.6f, 1.0f, -4, 0.00390625f, 3, 3, 0,
    29 };
font_t fontBig_200x200 = { (int (*)[3])bigFontGlyphs, &uiShader_font4, 2.0f, 2.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t fontBigGlow_200x200 = { (int (*)[3])bigFontGlyphs, &uiShader_font4glow, 2.0f, 2.0f, -5, 0.00390625f, 3, 3, 0,
    29 };
font_t fontBig_100x100 = { (int (*)[3])bigFontGlyphs, &uiShader_font4, 1.0f, 1.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t fontBigGlow_100x100 = { (int (*)[3])bigFontGlyphs, &uiShader_font4glow, 1.0f, 1.0f, -5, 0.00390625f, 3, 3, 0,
    29 };
font_t fontBig_120x120 = { (int (*)[3])bigFontGlyphs, &uiShader_font4, 1.2f, 1.2f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t fontBigGlow_120x120 = { (int (*)[3])bigFontGlyphs, &uiShader_font4glow, 1.2f, 1.2f, -5, 0.00390625f, 3, 3, 0,
    29 };
font_t fontBig_75x200 = { (int (*)[3])bigFontGlyphs, &uiShader_font4, 0.75f, 2.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t fontBigGlow_75x200 = { (int (*)[3])bigFontGlyphs, &uiShader_font4glow, 0.75f, 2.0f, -5, 0.00390625f, 3, 3, 0,
    29 };
font_t fontBig_100x150 = { (int (*)[3])bigFontGlyphs, &uiShader_font4, 1.0f, 1.5f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t fontBigGlow_100x150 = { (int (*)[3])bigFontGlyphs, &uiShader_font4glow, 1.0f, 1.5f, -5, 0.00390625f, 3, 3, 0,
    29 };
font_t fontFixed_100x100 = { NULL, &uiShader_font2, 1.0f, 1.0f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_120x120 = { NULL, &uiShader_font2, 1.2f, 1.2f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_80x90 = { NULL, &uiShader_font2, 0.8f, 0.9f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_93x100 = { NULL, &uiShader_font2, 0.93f, 1.0f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_80x100 = { NULL, &uiShader_font2, 0.8f, 1.0f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_100x140 = { NULL, &uiShader_font2, 1.0f, 1.4f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_200x200 = { NULL, &uiShader_font2, 2.0f, 2.0f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_150x150 = { NULL, &uiShader_font2, 1.5f, 1.5f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_120x140 = { NULL, &uiShader_font2, 1.2f, 1.4f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_120x100 = { NULL, &uiShader_font2, 1.2f, 1.0f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_120x120Tight = { NULL, &uiShader_font2, 1.2f, 1.2f, -8, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_300x300 = { NULL, &uiShader_font2, 3.0f, 3.0f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t fontFixed_50x120 = { NULL, &uiShader_font2, 0.5f, 1.2f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t fontScoreboard = { NULL, &uiShader_font2, 1.0f, 1.0f, 0, 0.00390625f, 1, 1, 16, 16 };
unsigned int textColorTable[] = { 0x666666ff, 0xcc3333ff, 0x22cc22ff, 0xcccc22ff, 0x4c4cffff, 0x8888ffff, 0xcc33ccff,
    0xa0a0a0ff };
unsigned int UI2_LerpColor(unsigned int a, unsigned int b, float t)
{
    unsigned char c[4];
    unsigned char *p;
    int i;
    int ca, cb;

    if (t <= 0) {
        return a;
    }
    else if (t >= 1) {
        return b;
    }
    p = c;
    for (i = 0; i < 4; i++) {
        ca = a & 0xff;
        cb = b & 0xff;
        *p++ = ca + (cb - ca) * t;
        a >>= 8;
        b >>= 8;
    }
    return *(unsigned int *)c;
}

void UI2_DrawStretchPicClipped(int x, int y, int w, int h, float s0, float t0, float s1, float t1, unsigned int color,
    int shader)
{
    int x1;
    int y1;
    int x2;
    int y2;

    if (!uiClipEnabled) {
        RE_StretchPic(x, y, w, h, s0, t0, s1, t1, color, shader);
        return;
    }
    x1 = x;
    y1 = y;
    x2 = x + w - 1;
    y2 = y + h - 1;
    if (x1 > uiClipRight || x2 < uiClipLeft || y1 > uiClipBottom || y2 < uiClipTop) {
        return;
    }
    if (x1 < uiClipLeft) {
        s0 = s0 + (s1 - s0) * ((float)(uiClipLeft - x1) / (float)(x2 - x1 + 1));
        x1 = uiClipLeft;
    }
    if (x2 > uiClipRight) {
        s1 = s0 + (s1 - s0) * ((float)(uiClipRight - x1) / (float)(x2 - x1 + 1));
        x2 = uiClipRight;
    }
    if (y1 < uiClipTop) {
        t0 = t0 + (t1 - t0) * ((float)(uiClipTop - y1) / (float)(y2 - y1 + 1));
        y1 = uiClipTop;
    }
    if (y2 > uiClipBottom) {
        t1 = t0 + (t1 - t0) * ((float)(uiClipBottom - y1) / (float)(y2 - y1 + 1));
        y2 = uiClipBottom;
    }
    RE_StretchPic(x1, y1, x2 - x1 + 1, y2 - y1 + 1, s0, t0, s1, t1, color, shader);
}

void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text)
{
    int code;
    int blink;
    unsigned int base;
    unsigned int draw;
    unsigned int shadow;
    int codes;
    int hidden;
    unsigned char rgba[4];
    float a;
    float fx;
    float cw;
    float tx;
    float ty;
    float tw;
    float th;
    float s0;
    float t0;
    float s1;
    float t1;
    int *glyph;
    int h;
    float fh;
    int iw;
    int idx;
    int n;
    char c;

    blink = (cls.realtime / 200) & 1;
    if (color) {
        if ((style & 128) && blink) {
            return;
        }
        if (style & 16) {
            a = 0.75f + sin(cls.realtime * 0.013333333f) * 0.25f;
            rgba[0] = color;
            rgba[1] = ((color >> 8) & 255) * a;
            rgba[2] = ((color >> 16) & 255) * a;
            rgba[3] = ((color >> 24) & 255) * a;
            draw = *(unsigned int *)rgba;
        } else {
            draw = color;
        }
        shadow = draw & 255;
    } else {
        draw = 0xa0a0a0ff;
        shadow = draw & 255;
    }
    base = draw;
    if (style & 4) {
        x -= UI2_StringWidth(font, text, style);
    } else if (style & 8) {
        x -= UI2_StringWidth(font, text, style) / 2;
    }
    hidden = 0;
    fx = x;
    codes = style & 0x300;
    for (;;) {
        c = *text++;
        if (!c) {
            break;
        }
        if (codes == 0x200 && c == '^' && *text) {
            n = *text++;
            if (n != '^') {
                if (!(style & 1024)) {
                    if (n == '/') {
                        draw = base;
                    } else if (n >= '0' && n <= '?') {
                        idx = n;
                        idx -= '0';
                        draw = (textColorTable[idx & 7] & 0xffffff00) | (color & 255);
                        code = idx;
                        hidden = blink && (code & 8);
                    }
                }
                continue;
            }
        }
        if (style & 64) {
            c = '*';
        }
        if (font->glyphs) {
            if (c >= 'a' && c <= 'z') {
                c -= 32;
            }
            if (c >= 33 && c <= 96) {
                idx = c - 32;
            } else if (c >= 123 && c <= 126) {
                idx = c - 58;
            } else {
                c = ' ';
                idx = 0;
            }
            glyph = font->glyphs[idx];
            tx = glyph[0];
            ty = glyph[1];
            tw = glyph[2];
            th = font->h;
        } else {
            tw = font->w;
            th = font->h;
            tx = (c & 15) * tw;
            ty = (c >> 4) * th;
        }
        cw = tw * font->xscale;
        if (style & 256) {
            n = *text++;
            if (!(style & 1024)) {
                if (n == -1) {
                    draw = base;
                } else {
                    draw = (textColorTable[n & 7] & 0xffffff00) | (color & 255);
                    hidden = blink && (n & 8);
                }
            }
        }
        if (!(hidden || c == ' ')) {
            fh = th * font->yscale;
            s0 = tx * font->texscale;
            t0 = ty * font->texscale;
            s1 = (tx + tw) * font->texscale;
            t1 = (ty + th) * font->texscale;
            h = fh;
            iw = (int)cw;
            if (style & 1) {
                UI2_DrawStretchPicClipped(fx + font->shadowx, y + font->shadowy, iw, h, s0, t0, s1, t1, shadow, *font->shader);
            }
            UI2_DrawStretchPicClipped(fx, y, iw, h, s0, t0, s1, t1, draw, *font->shader);
        }
        fx += cw + font->spacing;
    }
}

void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader)
{
    UI2_DrawStretchPicClipped(x, y, w, h, 0, 0, 1, 1, color, shader);
}

void UI2_DrawPicNoClip(int x, int y, int w, int h, unsigned int color, int shader)
{
    RE_StretchPic(x, y, w, h, 0, 0, 1, 1, color, shader);
}

void UI2_DrawPicGradientV(int x, int y, int w, int h, unsigned int c1, unsigned int c2, int shader)
{
    poly_t p;

    p.c[0] = p.c[1] = c1;
    p.c[2] = p.c[3] = c2;
    p.s[0] = 0;
    p.t[0] = 0;
    p.s[1] = 1;
    p.t[1] = 0;
    p.s[2] = 1;
    p.t[2] = 1;
    p.s[3] = 0;
    p.t[3] = 1;
    p.x[0] = x;
    p.y[0] = y;
    p.x[1] = x + w;
    p.y[1] = y;
    p.x[2] = x + w;
    p.y[2] = y + h;
    p.x[3] = x;
    p.y[3] = y + h;
    RE_DrawQuad2D(&p, shader);
}

void UI2_DrawPicGradientH(int x, int y, int w, int h, unsigned int c1, unsigned int c2, int shader)
{
    poly_t p;

    p.c[0] = p.c[3] = c1;
    p.c[1] = p.c[2] = c2;
    p.s[0] = 0;
    p.t[0] = 0;
    p.s[1] = 1;
    p.t[1] = 0;
    p.s[2] = 1;
    p.t[2] = 1;
    p.s[3] = 0;
    p.t[3] = 1;
    p.x[0] = x;
    p.y[0] = y;
    p.x[1] = x + w;
    p.y[1] = y;
    p.x[2] = x + w;
    p.y[2] = y + h;
    p.x[3] = x;
    p.y[3] = y + h;
    RE_DrawQuad2D(&p, shader);
}

void UI2_FillCutCornerRect(int x, int y, int w, int h, unsigned int color)
{
    point_t p[8];

    memset(p, 0, sizeof(p));
    p[0].x = p[7].x = x;
    p[1].x = p[6].x = x + 10;
    p[2].x = p[5].x = x + w - 10;
    p[3].x = p[4].x = x + w;
    p[1].y = p[2].y = y;
    p[0].y = p[3].y = y + 10;
    p[7].y = p[4].y = y + h - 10;
    p[6].y = p[5].y = y + h;
    RE_DrawPoly2D(p, 8, uiShader_white, color);
}

void UI2_DrawRect(int x, int y, int w, int h, unsigned int color)
{
    if (uiClipEnabled) {
        UI2_DrawStretchPicClipped(x, y, w, 1, 0, 0, 0, 0, color, uiShader_white);
        UI2_DrawStretchPicClipped(x, y, 1, h, 0, 0, 0, 0, color, uiShader_white);
        UI2_DrawStretchPicClipped(x, y + h - 1, w, 1, 0, 0, 0, 0, color, uiShader_white);
        UI2_DrawStretchPicClipped(x + w - 1, y, 1, h, 0, 0, 0, 0, color, uiShader_white);
    } else {
        RE_StretchPic(x, y, w, 1, 0, 0, 0, 0, color, uiShader_white);
        RE_StretchPic(x, y, 1, h, 0, 0, 0, 0, color, uiShader_white);
        RE_StretchPic(x, y + h - 1, w, 1, 0, 0, 0, 0, color, uiShader_white);
        RE_StretchPic(x + w - 1, y, 1, h, 0, 0, 0, 0, color, uiShader_white);
    }
}

void UI2_SetClipRect(int x, int y, int w, int h)
{
    if (!w && !h) {
        uiClipEnabled = 0;
    } else {
        uiClipEnabled = 1;
        uiClipLeft = x;
        uiClipTop = y;
        uiClipRight = x + w - 1;
        uiClipBottom = y + h - 1;
    }
}

int UI2_StringWidth(font_t *font, char *text, int style)
{
    float w;
    int codes;
    int idx;
    char c;

    w = 0;
    codes = style & 512;
    for (;;) {
        c = *text++;
        if (!c) {
            break;
        }
        if (style & 256) {
            text++;
        } else if (codes && c == '^' && *text) {
            c = *text++;
            if (c != '^') {
                continue;
            }
        }
        if (font->glyphs) {
            if (c >= 'a' && c <= 'z') {
                c -= 32;
            }
            if (c >= 32 && c <= 96) {
                idx = c - 32;
            } else if (c >= 123 && c <= 126) {
                idx = c - 58;
            } else {
                idx = 0;
            }
            w += font->glyphs[idx][2] * font->xscale + font->spacing;
        } else {
            w += font->w * font->xscale + font->spacing;
        }
    }
    if (w) {
        w -= font->spacing;
    }
    return w;
}

void UI2_ColorCharsToText(short *src, int size, int n, int colors, char *out)
{
    int cur;
    int col;
    int c;

    cur = -1;
    for (; size > 1 && n > 0; n--) {
        c = *src++;
        if (!c) {
            break;
        }
        if (colors) {
            col = (c & 0xf00) >> 8;
            if (col != cur) {
                if (size < 4) {
                    break;
                }
                cur = col;
                *out++ = '^';
                *out++ = cur + '0';
                size -= 2;
            }
            if ((c & 0xff) == '^') {
                if (size < 3) {
                    break;
                }
                *out++ = '^';
                size--;
            }
        }
        *out++ = c;
        size--;
    }
    if (size > 0) {
        *out = 0;
    }
}

int UI2_TextToColorChars(char *text, int size, int colors, short *out)
{
    int col;
    int orig;
    int c;

    col = 7;
    orig = size;
    while (size > 1) {
        c = *text++;
        if (!c) {
            break;
        }
        if (colors && c == '^') {
            c = *text++;
            if (!c) {
                break;
            }
            if (c != '^') {
                if (c >= '/' && c <= '?') {
                    col = c - '0';
                }
                continue;
            }
        }
        *out++ = (col << 8) | c;
        size--;
    }
    if (size) {
        *out = 0;
    }
    return orig - size;
}

void UI2_CopyVisibleChars(char *text, int size, char n, char *out)
{
    int c;

    while (size > 1 && n > 0) {
        c = *text++;
        if (!c) {
            break;
        }
        if (c == '^') {
            c = *text++;
            if (!c) {
                break;
            }
            if (size < 3) {
                break;
            }
            *out++ = '^';
            *out++ = c;
            size -= 2;
            if (c == '^') {
                n--;
            }
        } else {
            *out++ = c;
            size--;
            n--;
        }
    }
    if (size) {
        *out = 0;
    }
}
