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
int fn_8c0af67e(font_t *font, char *text, int style);
void *memset(void *d, int c, unsigned long n);
int FS_LoadZipFile(const char *name);
void *Hunk_Alloc(int size, const char *name);
char *Cmd_Argv(int arg);
int Q_stricmp(const char *a, const char *b);
void Key_ClearStates(void);
void fn_8c050a88(int sfx, int channel);
int fn_8c0507cc(const char *name);
int fn_8c08b006(const char *name);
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
void fn_8c09f4f4(void);
void fn_8c0a9ccc(int key);
void fn_8c0b6270(int *a, void (*f)(int key));
void fn_8c0b6666(void);

extern int g_8c525a88;
extern int g_8c525a8c;
extern int g_8c525a90;
extern int g_8c525a94;
extern int g_8c525a98;
extern int g_8c525a9c;
extern int g_8c525aa0;
extern int g_8c525aa4;
extern int g_8c525aa8;
extern int g_8c525aac;
extern int g_8c525ab0;
extern int g_8c525ab4;
extern int g_8c525ab8;
extern int g_8c525abc;
extern int g_8c525ac0;
extern int g_8c525ac4;
extern int g_8c525ac8;
extern int g_8c525acc;
extern int g_8c525ad0;
extern int g_8c525ad4;
extern int g_8c525ad8;
extern int g_8c525adc;
extern int g_8c525ae0;
extern int g_8c525ae4;
extern int g_8c525ae8;
extern int g_8c525aec;
extern int g_8c525af0;
extern int g_8c525af4;
extern int g_8c525af8;
extern int g_8c525afc;
extern int g_8c525b00;
extern int g_8c525b04;
extern int g_8c525b08;
extern int g_8c525b0c;
extern int g_8c525b10;
extern int g_8c525b14;
extern int g_8c525b18;
extern int g_8c525b1c;
extern int g_8c525b20;
extern int g_8c525b24;
extern int g_8c525b28;
extern int g_8c525b2c;
extern int g_8c525b30;
extern int g_8c525b34;
extern int g_8c525b38;
extern int g_8c525b3c;
extern void *g_8c525b40;
extern menu_t *g_8c525b44[10];
extern int g_8c525b6c;
extern int g_8c525b70;
extern int g_8c525b74;
extern int g_8c525b78;
extern int g_8c525b7c;
extern int g_8c525b80;
extern int g_8c525b84;
extern int g_8c525b88;
extern int g_8c525b8c;
extern int g_8c525b90;
extern int g_8c525b94;
extern int g_8c525b98;
extern int g_8c525b9c;
extern int g_8c525ba0;
extern int g_8c525ba4;
extern int g_8c525ba8;
extern int g_8c525bac;
extern int g_8c525bb0;
extern int g_8c525bb4;
extern int g_8c525bb8;
extern int g_8c525bbc;
extern int g_8c525bc0;
extern int g_8c525bc4;
extern int g_8c525bc8;
extern int g_8c525bcc;
extern int g_8c525bd0;
extern int g_8c525bd4;
extern int g_8c525bd8;
extern menu_t *g_8c525bdc;
extern int g_8c525be0;
extern int g_8c525be4;
extern int g_8c525be8;
extern int g_8c525bec;
extern int g_8c525bf0;
extern int g_8c525bf4;
extern int g_8c525bf8;
extern int g_8c525bfc;
extern int g_8c525c00;
extern int g_8c525c04;
extern int g_8c525c08;
extern int g_8c525c0c;
extern int g_8c525c10;
extern int g_8c525c14;
extern int g_8c525c18;
extern int g_8c525c1c;
extern int g_8c525c20;
extern int g_8c525c24;
extern int g_8c525c28;
extern int g_8c525c2c;
extern int g_8c525c30;
extern int g_8c525c34;
extern int g_8c525c38;
extern int g_8c525c3c;
extern int g_8c525c40;
extern int g_8c525c44;
extern int g_8c525c48;
extern int g_8c525c4c;
extern int g_8c525c50;
extern int g_8c525c54;
extern int g_8c525c58;
extern int g_8c525c5c;
extern int g_8c525c60;
extern int g_8c525c64;
extern int g_8c525c68;
extern int g_8c525c6c;
extern int g_8c525c70;
extern int g_8c525c74;
extern int g_8c525c78;
extern int g_8c525c7c;
extern int g_8c525c80;
extern int g_8c525c84;
extern int g_8c525c88;
extern int g_8c525c8c;
extern int g_8c525c90;
extern int g_8c525c94;
extern int g_8c525c98;
extern int g_8c525c9c;
extern int g_8c525ca0;
extern int g_8c525ca4;
extern int g_8c525ca8;
extern int g_8c525cac;
extern int g_8c525cb0;
extern int g_8c525cb4;
extern int g_8c525cb8;
extern int g_8c525cbc;
extern int g_8c525cc0;
extern int g_8c525cc4;
extern int g_8c525cc8;
extern int g_8c525ccc;
extern int g_8c525cd0;
extern int g_8c525cd4;
int g_8c10ca00[] = {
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
int g_8c10cd3c[] = {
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
font_t g_8c10d078 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.34375f, 1.0f, 4, 0.00390625f, 4, 5, 0, 28 };
font_t g_8c10d0a0 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.59125f, 0.44f, 4, 0.00390625f, 2, 2, 0, 28 };
font_t g_8c10d0c8 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.209375f, 0.9f, 4, 0.00390625f, 1, 1, 0, 28 };
font_t g_8c10d0f0 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.671875f, 0.5f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t g_8c10d118 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.80624992f, 0.6f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t g_8c10d140 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.5f, 0.5f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t g_8c10d168 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.80624992f, 0.5f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t g_8c10d190 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.2765625f, 0.95f, 4, 0.00390625f, 4, 5, 0, 28 };
font_t g_8c10d1b8 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.075f, 0.8f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d1e0 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.671875f, 0.7f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d208 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.671875f, 1.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d230 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.5375f, 1.2f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d258 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.5375f, 0.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d280 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.8f, 1.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d2a8 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 2.0f, 2.0f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d2d0 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.7f, 0.6f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d2f8 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.8f, 0.8f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d320 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.6f, 0.6f, 4, 0.00390625f, 3, 3, 0, 28 };
font_t g_8c10d348 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.2f, 1.5f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d370 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.6f, 1.2f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d398 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.2f, 1.2f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d3c0 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 0.6f, 1.0f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d3e8 = { (int (*)[3])g_8c10ca00, &g_8c525ca0, 1.0f, 1.0f, 4, 0.00390625f, 3, 4, 0, 28 };
font_t g_8c10d410 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 1.6f, 1.6f, -10, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d438 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 1.6f, 1.6f, -10, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d460 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 1.4f, 1.4f, -10, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d488 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 1.4f, 1.4f, -10, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d4b0 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 0.8f, 1.2f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d4d8 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 0.8f, 1.2f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d500 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 0.6f, 1.0f, -4, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d528 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 0.6f, 1.0f, -4, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d550 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 2.0f, 2.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d578 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 2.0f, 2.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d5a0 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 1.0f, 1.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d5c8 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 1.0f, 1.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d5f0 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 1.2f, 1.2f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d618 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 1.2f, 1.2f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d640 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 0.75f, 2.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d668 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 0.75f, 2.0f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d690 = { (int (*)[3])g_8c10cd3c, &g_8c525ca8, 1.0f, 1.5f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d6b8 = { (int (*)[3])g_8c10cd3c, &g_8c525cac, 1.0f, 1.5f, -5, 0.00390625f, 3, 3, 0, 29 };
font_t g_8c10d6e0 = { NULL, &g_8c525ca4, 1.0f, 1.0f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d708 = { NULL, &g_8c525ca4, 1.2f, 1.2f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d730 = { NULL, &g_8c525ca4, 0.8f, 0.9f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d758 = { NULL, &g_8c525ca4, 0.93f, 1.0f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d780 = { NULL, &g_8c525ca4, 0.8f, 1.0f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d7a8 = { NULL, &g_8c525ca4, 1.0f, 1.4f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d7d0 = { NULL, &g_8c525ca4, 2.0f, 2.0f, 1, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d7f8 = { NULL, &g_8c525ca4, 1.5f, 1.5f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d820 = { NULL, &g_8c525ca4, 1.2f, 1.4f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d848 = { NULL, &g_8c525ca4, 1.2f, 1.0f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d870 = { NULL, &g_8c525ca4, 1.2f, 1.2f, -8, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d898 = { NULL, &g_8c525ca4, 3.0f, 3.0f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d8c0 = { NULL, &g_8c525ca4, 0.5f, 1.2f, 0, 0.00390625f, 1, 1, 16, 16 };
font_t g_8c10d8e8 = { NULL, &g_8c525ca4, 1.0f, 1.0f, 0, 0.00390625f, 1, 1, 16, 16 };
unsigned int g_8c10d910[] = { 0x666666ff, 0xcc3333ff, 0x22cc22ff, 0xcccc22ff, 0x4c4cffff, 0x8888ffff, 0xcc33ccff, 0xa0a0a0ff };
unsigned int fn_8c0aed34(unsigned int a, unsigned int b, float t)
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

void fn_8c0aed98(int x, int y, int w, int h, float s0, float t0, float s1, float t1, unsigned int color, int shader)
{
    int x1;
    int y1;
    int x2;
    int y2;

    if (!g_8c525cb0) {
        fn_8c07c7ec(x, y, w, h, s0, t0, s1, t1, color, shader);
        return;
    }
    x1 = x;
    y1 = y;
    x2 = x + w - 1;
    y2 = y + h - 1;
    if (x1 > g_8c525cbc || x2 < g_8c525cb4 || y1 > g_8c525cc0 || y2 < g_8c525cb8) {
        return;
    }
    if (x1 < g_8c525cb4) {
        s0 = s0 + (s1 - s0) * ((float)(g_8c525cb4 - x1) / (float)(x2 - x1 + 1));
        x1 = g_8c525cb4;
    }
    if (x2 > g_8c525cbc) {
        s1 = s0 + (s1 - s0) * ((float)(g_8c525cbc - x1) / (float)(x2 - x1 + 1));
        x2 = g_8c525cbc;
    }
    if (y1 < g_8c525cb8) {
        t0 = t0 + (t1 - t0) * ((float)(g_8c525cb8 - y1) / (float)(y2 - y1 + 1));
        y1 = g_8c525cb8;
    }
    if (y2 > g_8c525cc0) {
        t1 = t0 + (t1 - t0) * ((float)(g_8c525cc0 - y1) / (float)(y2 - y1 + 1));
        y2 = g_8c525cc0;
    }
    fn_8c07c7ec(x1, y1, x2 - x1 + 1, y2 - y1 + 1, s0, t0, s1, t1, color, shader);
}

void fn_8c0aef24(int x, int y, font_t *font, unsigned int color, int style, char *text)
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

    blink = (g_8c232be0.realtime / 200) & 1;
    if (color) {
        if ((style & 128) && blink) {
            return;
        }
        if (style & 16) {
            a = 0.75f + sin(g_8c232be0.realtime * 0.013333333f) * 0.25f;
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
        x -= fn_8c0af67e(font, text, style);
    } else if (style & 8) {
        x -= fn_8c0af67e(font, text, style) / 2;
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
                        draw = (g_8c10d910[idx & 7] & 0xffffff00) | (color & 255);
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
                    draw = (g_8c10d910[n & 7] & 0xffffff00) | (color & 255);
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
                fn_8c0aed98(fx + font->shadowx, y + font->shadowy, iw, h, s0, t0, s1, t1, shadow, *font->shader);
            }
            fn_8c0aed98(fx, y, iw, h, s0, t0, s1, t1, draw, *font->shader);
        }
        fx += cw + font->spacing;
    }
}

void fn_8c0af296(int x, int y, int w, int h, unsigned int color, int shader)
{
    fn_8c0aed98(x, y, w, h, 0, 0, 1, 1, color, shader);
}

void fn_8c0af2bc(int x, int y, int w, int h, unsigned int color, int shader)
{
    fn_8c07c7ec(x, y, w, h, 0, 0, 1, 1, color, shader);
}

void fn_8c0af304(int x, int y, int w, int h, unsigned int c1, unsigned int c2, int shader)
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
    fn_8c07ca24(&p, shader);
}

void fn_8c0af39c(int x, int y, int w, int h, unsigned int c1, unsigned int c2, int shader)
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
    fn_8c07ca24(&p, shader);
}

void fn_8c0af43c(int x, int y, int w, int h, unsigned int color)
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
    fn_8c07cc90(p, 8, g_8c525aa0, color);
}

void fn_8c0af4e6(int x, int y, int w, int h, unsigned int color)
{
    if (g_8c525cb0) {
        fn_8c0aed98(x, y, w, 1, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c0aed98(x, y, 1, h, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c0aed98(x, y + h - 1, w, 1, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c0aed98(x + w - 1, y, 1, h, 0, 0, 0, 0, color, g_8c525aa0);
    } else {
        fn_8c07c7ec(x, y, w, 1, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c07c7ec(x, y, 1, h, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c07c7ec(x, y + h - 1, w, 1, 0, 0, 0, 0, color, g_8c525aa0);
        fn_8c07c7ec(x + w - 1, y, 1, h, 0, 0, 0, 0, color, g_8c525aa0);
    }
}

void fn_8c0af64c(int x, int y, int w, int h)
{
    if (!w && !h) {
        g_8c525cb0 = 0;
    } else {
        g_8c525cb0 = 1;
        g_8c525cb4 = x;
        g_8c525cb8 = y;
        g_8c525cbc = x + w - 1;
        g_8c525cc0 = y + h - 1;
    }
}

int fn_8c0af67e(font_t *font, char *text, int style)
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

void fn_8c0af764(short *src, int size, int n, int colors, char *out)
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

int fn_8c0af7e4(char *text, int size, int colors, short *out)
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

void fn_8c0af84c(char *text, int size, char n, char *out)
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
