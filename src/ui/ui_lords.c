/* ui_lords.c; the DC "ARENA LORDS" ending: player model, credits, flying titles and the VMU maze. */
#define NULL ((void *)0)
#define strcpy _builtin_strcpy

typedef float vec3_t[3];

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
    int height;
    int *shader;
    int *focusShader;
} button_t;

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
    int y;
    font_t *font;
    int color;
    int style;
    char *text;
} credit_t;

typedef struct {
    int start;
    int x;
    int y;
    int type;
    int color;
} flyer_t;

typedef struct {
    float xyz[3];
    float st[2];
    unsigned char modulate[4];
} polyVert_t;

typedef struct {
    int x;
    int y;
    int width;
    int height;
    float fov_x;
    float fov_y;
    vec3_t vieworg;
    vec3_t viewaxis[3];
    int time;
    int rdflags;
    char pad[368 - 80];
} refdef_t;

typedef struct {
    char pad0[4];
    char *model;
    char *skin;
    char pad1[4];
    int icon;
    char pad2[4];
} botmodel_t;

typedef struct {
    float scale;
    char pad[40];
} modelinfo_t;

typedef struct {
    char pad0[160];
    int realtime;
} clientStatic_t;

typedef struct {
    char data[768];
} pinfo_t;

extern cvar_t *g_spSkill;
extern cvar_t *cl_cheats;
extern cvar_t *com_raster;
extern clientStatic_t cls;
extern int vmuSelectedDrive;
extern int botSelectCount;
extern botmodel_t botSelectList[];
extern refdef_t playerPreviewRefdef;
extern pinfo_t uiPlayerInfo;
extern modelinfo_t playerModelInfoScale[];
extern int dp_realtime;
extern int uiShader_button3_left0;
extern int uiShader_button3_left1;
extern int uiShader_button3_right0;
extern int uiShader_button3_right1;
extern void *uiLcd_logo;
extern int uiSound_out;
extern font_t fontProp_59x44;
extern font_t fontProp_80x80;
extern font_t fontProp_60x100;
extern font_t fontProp_100x100;
extern font_t fontFixed_120x120;
extern font_t fontFixed_150x150;

char *strcpy(char *d, const char *s);
void *memset(void *s, int c, unsigned long n);
int rand(void);
double sin(double x);
char *va(char *format, ...);
void _builtin_fsca(long angle, float *sinv, float *cosv);
void Cvar_SetValue(const char *name, float value);
void Cvar_VariableStringBuffer(const char *name, char *buf, int size);
char *Cvar_VariableString(const char *name);
void AnglesToAxis(const vec3_t angles, vec3_t axis[3]);
void RE_ClearScene(void);
void RE_AddPolyToScene(int shader, int numVerts, const polyVert_t *verts);
void RE_AddDynamicLightToScene(const vec3_t org, float intensity, float r, float g, float b);
void RE_RenderScene(const refdef_t *fd);
int RE_SetResourceTag(int a);
void RE_FreeTaggedResources(int a);
int RE_RegisterShaderNoMip(const char *name);
int Key_IsDown(int local, int key);
void *DC_RegisterVmuImage(const char *name, int a);
unsigned char *DC_GetVmuImage(void *file);
void DC_FreeVmuImage(void *file);
void DC_SetVmuAlarm(int port, int a);
int DC_VmuDrawLcd(int port, int x, int y, void *image);
void DC_PlayCDTrack(int a);
void Confirm_Open(char *a, char *b, int c, int d, int e);
int PlayerSetup_FindModelSkin(char *name, int *a, int *b);
int BotSelect_BuildList(botmodel_t *models, int a);
int UI_PrecacheWeapons(void);
int UI_PlayerModelId(int a);
void UI_PlayerInfo_SetModel(void *pi, char *model);
void UI_PlayerInfo_SetInfo(void *pi, int legs, int torso, vec3_t viewAngles, vec3_t moveAngles, int weapon, int chat);
void UI_DrawPlayer(void *pi);
void Vmu_OpenPorts(int player, int mode);
int UI2_LerpColor(int from, int to, float frac);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, int color, int shader);
void UI2_PopMenu(int a, int b);
void UI2_PlaySound(int sound);
void Fade_Start(int mode, void (*func)(int), int arg);
void UI2_DrawTitle(char *title);
void UI2_DrawMenu(menu_t *m);
int UI2_DefaultKey(menu_t *m, void *item, int key);
void UI2_PushMenu(menu_t *m, int a);
void UI2_SetCursorToId(menu_t *m, int id);
void UI2_RegisterShaders(shaderinfo_t *shaders);

void Lords_DrawButton(button_t *b, int focus);
int Lords_ButtonEvent(item_t *item, int key);
void Lords_Activate(void);
void Lords_Draw(void);
int Lords_Key(void *item, int key);

static int uiShader_winner;
static int uiShader_champion;
static int uiShader_victory;
static int uiShader_arenalords;
static int uiShader_swirl;
static void *lordsMazeImage;
static int lordsMazeX;
static int lordsMazeY;
static int lordsMazeWidth;
static int lordsMazeHeight;
static unsigned char *lordsMazeCells;
static int lordsMazeMoveTime;
static flyer_t lordsFlyers[2];
static int lordsCreditsTime;

static int lordsFlyerColors[] = { 0xff80ffc0, 0x40ff40c0, 0x4040ffc0, 0xff7700c0, 0xffe040c0, 0x8888ffc0 };

static shaderinfo_t lordsShaders[] = {
    { &uiShader_button3_left0, "button3_left0" },
    { &uiShader_button3_left1, "button3_left1" },
    { &uiShader_button3_right0, "button3_right0" },
    { &uiShader_button3_right1, "button3_right1" },
    { &uiShader_arenalords, "arenalords" },
    { &uiShader_winner, "ui/end/winner" },
    { &uiShader_champion, "ui/end/champion" },
    { &uiShader_victory, "ui/end/victory" },
    { &uiShader_swirl, "swirl" },
    { NULL, NULL }
};

static button_t lordsBackButton = { { 104, 100, 90, 400, 1, (int (*)(void *, int))Lords_ButtonEvent, 0,
    (void (*)(void *, int))Lords_DrawButton }, 171, 72, &uiShader_button3_left0, &uiShader_button3_left1 };
static button_t lordsMoreButton = { { 104, 101, 379, 400, 1, (int (*)(void *, int))Lords_ButtonEvent, 0,
    (void (*)(void *, int))Lords_DrawButton }, 171, 72, &uiShader_button3_right0, &uiShader_button3_right1 };
static void *lordsItems[] = { &lordsBackButton, &lordsMoreButton };
static menu_t lordsMenu = { 1, 2, lordsItems, Lords_Activate, Lords_Draw, Lords_Key, 0, 0, { 0, 0 }, 0 };

static polyVert_t lordsSwirlVerts[4] = {
    { { 64, -64, -25 }, { 0, 1 }, { 0x60, 0x60, 0x60, 0x60 } },
    { { -64, -64, -25 }, { 0, 0 }, { 0x60, 0x60, 0x60, 0x60 } },
    { { -64, 64, -25 }, { 1, 0 }, { 0x60, 0x60, 0x60, 0x60 } },
    { { 64, 64, -25 }, { 1, 1 }, { 0x60, 0x60, 0x60, 0x60 } }
};

static credit_t lordsCredits[] = {
    { 365, &fontProp_100x100, 0x8888ffff, 17, "CONGRATULATIONS" },
    { 55, &fontProp_80x80, 0xa0a0a0ff, 513, "" },
    { 50, &fontProp_80x80, 0xc0c0c0ff, 1, "YOU ARE AN ARENA LORD." },
    { 250, &fontProp_80x80, 0xc0c0c0ff, 1, "THERE IS YET ANOTHER" },
    { 35, &fontProp_80x80, 0xc0c0c0ff, 1, "CHALLENGE." },
    { 70, &fontProp_80x80, 0xc0c0c0ff, 1, "ITS REWARD WILL BRING" },
    { 35, &fontProp_80x80, 0xc0c0c0ff, 1, "YOU GREAT STRENGTH AND" },
    { 35, &fontProp_80x80, 0xc0c0c0ff, 1, "POWER." },
    { 70, &fontProp_80x80, 0xc0c0c0ff, 1, "YOUR VMU WILL BE" },
    { 35, &fontProp_80x80, 0xc0c0c0ff, 1, "YOUR GUIDE." },
    { 250, &fontProp_60x100, 0xc0c0c0ff, 1, "id Software is:" },
    { 50, &fontFixed_120x120, 0x8888ffff, 1, "PROGRAMMING" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "John Carmack, Robert A. Duffy," },
    { 20, &fontFixed_120x120, 0xc0c0c0ff, 1, "Jim Dose" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "ART" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Adrian Carmack, Kevin Cloud," },
    { 20, &fontFixed_120x120, 0xc0c0c0ff, 1, "Kenneth Scott, Seneca Menard" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "GAME DESIGNER" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Graeme Devine" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "LEVEL DESIGN" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Tim Willits, Christian Antkow," },
    { 20, &fontFixed_120x120, 0xc0c0c0ff, 1, "Paul Jaquays" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "CEO" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Todd Hollenshead" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "DIRECTOR OF BUSINESS DEVELOPMENT" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Marty Stratton" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "OFFICE MANAGER" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Donna Jackson" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "DEVELOPMENT ASSISTANT" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Eric Webb" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "BOT AI" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Jan Paul van Waveren" },
    { 250, &fontProp_60x100, 0xc0c0c0ff, 1, "Raster Productions" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "PROGRAMMING" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Aaron Seeler" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "ART" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Won Choi" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "LEVEL DESIGN" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Martin Kaai Cluney" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "ORIGINAL DREAMCAST MUSIC" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Razor" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "ADDITIONAL LEVEL DESIGN" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "William Joseph" },
    { 250, &fontProp_60x100, 0xc0c0c0ff, 1, "Sega of America Dreamcast" },
    { 50, &fontFixed_120x120, 0x8888ffff, 1, "SENIOR PRODUCER" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Scott Hawkins" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "NETWORK PRODUCER" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Jeff Hedges" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "PRODUCT MANAGER" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Rob Alvarez" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "ASSISTANT PRODUCT MANAGER" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Cord Smith" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "PROJECT COORDINATOR" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Frank Viloria" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "LEAD TESTER" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Chris Meyer" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "LEAD NETWORK TESTER" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Darren Nagtalon" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "ASSISTANT LEAD TESTERS" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Keehwan Her, Jordan Romaidis" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "DEVELOPER SUPPORT" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Gary Lake, David Rudolph," },
    { 20, &fontFixed_120x120, 0xc0c0c0ff, 1, "Sammy Tabikh" },
    { 250, &fontProp_60x100, 0xc0c0c0ff, 1, "Activision" },
    { 50, &fontFixed_120x120, 0x8888ffff, 1, "EXECUTIVE PRODUCER" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Jonathan Knight" },
    { 40, &fontFixed_120x120, 0x8888ffff, 1, "ASSISTANT PRODUCER" },
    { 25, &fontFixed_120x120, 0xc0c0c0ff, 1, "Steve Rosenthal" },
    { 250, &fontFixed_150x150, 0xa0a0a0ff, 1, "QUAKE III ARENA" },
    { 25, &fontFixed_150x150, 0xa0a0a0ff, 1, "DEVELOPED BY" },
    { 25, &fontFixed_150x150, 0xa0a0a0ff, 1, "ID SOFTWARE, INC." },
    { 25, &fontFixed_150x150, 0xa0a0a0ff, 1, "WWW.IDSOFTWARE.COM" },
    { 75, &fontFixed_150x150, 0xa0a0a0ff, 1, "DREAMCAST EDITION BY" },
    { 25, &fontFixed_150x150, 0xa0a0a0ff, 1, "RASTER PRODUCTIONS, LLC." },
    { 25, &fontFixed_150x150, 0xa0a0a0ff, 1, "WWW.RASTERPRODUCTIONS.COM" }
};

static int lordsMazeBlink = 0;

void Lords_DrawCredits(void)
{
    int i;
    int n;
    int y;
    int t;
    unsigned int color;
    float f;
    credit_t *c;

    if (!lordsCreditsTime) {
        return;
    }
    t = (cls.realtime - lordsCreditsTime) * 0.025f;
    y = -t;
    n = sizeof(lordsCredits) / sizeof(lordsCredits[0]);
    for (i = 0; i < n; i++) {
        c = &lordsCredits[i];
        y += c->y;
        if (y <= 0) {
            continue;
        } else if (y >= 480) {
            break;
        }
        f = (y - 240) * 1.0f / 125;
        f = 1.0f - f * f;
        color = UI2_LerpColor(c->color & 0xffffff00, c->color, f);
        if ((unsigned char)color) {
            UI2_DrawString(320, y, c->font, color, c->style | 8, c->text);
        }
    }
    if (y <= 0) {
        lordsCreditsTime = cls.realtime;
    }
}

void Lords_DrawFlyers(void)
{
    unsigned int i;
    flyer_t *f;
    float t;
    float s;
    float c;
    int x;
    int color;
    int w;
    int shader;

    f = lordsFlyers;
    for (i = 0; i < sizeof(lordsFlyers) / sizeof(lordsFlyers[0]); i++, f++) {
        t = (cls.realtime - f->start) * 0.0002f;
        if (t <= 0) {
            continue;
        } else if (t > 1.0f) {
            f->x = rand() % 600 + 20;
            f->y = (lordsFlyers[i ^ 1].y + ((rand() & 1) + 1) * 120) % 480;
            f->start = cls.realtime + rand() * 1.0f / 32767 * 2000 + 1000;
            f->color = lordsFlyerColors[rand() % 6];
            f->type = rand() % 3;
            continue;
        }
        _builtin_fsca((long)(t * 65536 + 32768), &s, &c);
        x = f->x - (cls.realtime - f->start) * 0.1f;
        color = UI2_LerpColor(f->color & 0xffffff00, f->color, c * 0.5f + 0.5f);
        if (f->type == 0) {
            shader = uiShader_victory;
            w = 568;
        } else if (f->type == 1) {
            shader = uiShader_champion;
            w = 682;
        } else {
            shader = uiShader_winner;
            w = 527;
        }
        UI2_DrawPic(x, f->y, w, 119, color, shader);
    }
}

void Lords_DrawIconColumn(int side)
{
    int i;
    int n;
    int offset;
    int x;
    int y;
    botmodel_t *m;

    offset = (int)(cls.realtime * 0.04f) / 96 % botSelectCount;
    n = (int)(cls.realtime * 0.04f) % 96;
    if (!side) {
        x = 0;
        y = n - 96;
        offset = -offset;
    } else {
        x = 544;
        y = -n;
    }
    for (i = 0; i < 6; i++) {
        m = &botSelectList[(i + offset + botSelectCount) % botSelectCount];
        UI2_DrawPic(x, y, 96, 96, 0xffffff50, m->icon);
        y += 98;
    }
}

void Lords_InitPlayer(void)
{
    int head;
    int skin;
    int old;
    char model[64];
    vec3_t angles;

    Cvar_VariableStringBuffer("model0", model, sizeof(model));
    if (!PlayerSetup_FindModelSkin(model, &head, &skin)) {
        strcpy(model, "sarge");
        head = 0;
        skin = 0;
    }
    UI_PrecacheWeapons();
    RE_FreeTaggedResources(2);
    UI_PlayerModelId(1);
    old = RE_SetResourceTag(2);
    memset(&uiPlayerInfo, 0, sizeof(uiPlayerInfo));
    UI_PlayerInfo_SetModel(&uiPlayerInfo, model);
    UI_PlayerInfo_SetInfo(&uiPlayerInfo, 22, 11, NULL, NULL, 2, 0);
    RE_SetResourceTag(old);
    memset(&playerPreviewRefdef, 0, sizeof(playerPreviewRefdef));
    playerPreviewRefdef.rdflags = 1;
    playerPreviewRefdef.x = 0;
    playerPreviewRefdef.y = 0;
    playerPreviewRefdef.width = 640;
    playerPreviewRefdef.height = 480;
    playerPreviewRefdef.fov_x = 90;
    playerPreviewRefdef.fov_y = 73.74f;
    playerPreviewRefdef.vieworg[0] = playerModelInfoScale[head].scale * 70;
    playerPreviewRefdef.vieworg[1] = 0;
    playerPreviewRefdef.vieworg[2] = 10;
    angles[1] = 180;
    angles[0] = 0;
    angles[2] = 0;
    AnglesToAxis(angles, playerPreviewRefdef.viewaxis);
    lordsCredits[1].text = Cvar_VariableString("name0");
}

void Lords_DrawPlayer(void)
{
    float org[6];

    dp_realtime = cls.realtime * 0.7f;
    playerPreviewRefdef.time = cls.realtime;
    RE_ClearScene();
    RE_AddPolyToScene(uiShader_swirl, 4, lordsSwirlVerts);
    UI_DrawPlayer(&uiPlayerInfo);
    org[0] = playerPreviewRefdef.vieworg[0] * 2;
    org[1] = playerPreviewRefdef.vieworg[1] * 2;
    org[2] = playerPreviewRefdef.vieworg[2] * 5;
    RE_AddDynamicLightToScene(org, 800, 1, 1, 1);
    RE_RenderScene(&playerPreviewRefdef);
}

void Lords_TransitionDone(int mode)
{
    switch (mode) {
    case 1:
        Vmu_OpenPorts(0, 4);
        break;
    case 2:
        lordsCreditsTime = cls.realtime;
        if (vmuSelectedDrive >= 0) {
            DC_SetVmuAlarm(vmuSelectedDrive, 0);
        }
        break;
    case 3:
        UI2_PopMenu(1, -1);
        break;
    }
}

void Lords_Exit(void)
{
    int i;

    if (lordsMazeImage) {
        DC_FreeVmuImage(lordsMazeImage);
        lordsMazeImage = 0;
    }
    for (i = 0; i < 4; i++) {
        DC_VmuDrawLcd(i, 0, 0, uiLcd_logo);
    }
    UI2_PlaySound(uiSound_out);
    Fade_Start(1, Lords_TransitionDone, 3);
}

#pragma inline(Lords_GetMazeCell, Lords_SetMazeCell)
int Lords_GetMazeCell(int x, int y)
{
    return lordsMazeCells[y * lordsMazeWidth + x];
}

void Lords_SetMazeCell(int x, int y, int value)
{
    lordsMazeCells[y * lordsMazeWidth + x] = value;
}

void Lords_UpdateMaze(void)
{
    int changed;
    int dx;
    int dy;
    int c;
    int bit;
    cvar_t *cheats;

    changed = 0;
    if ((cls.realtime & 256) && !lordsMazeBlink) {
        lordsMazeBlink = 1;
        changed = 1;
    } else if (!(cls.realtime & 256) && lordsMazeBlink) {
        lordsMazeBlink = 0;
        changed = 1;
    }
    dx = 0;
    dy = 0;
    if (cls.realtime >= lordsMazeMoveTime) {
        lordsMazeMoveTime = cls.realtime + 50;
        if (Key_IsDown(0, 202) > 31) {
            dx = -1;
        } else if (Key_IsDown(0, 203) > 31) {
            dx = 1;
        }
        if (Key_IsDown(0, 200) > 31) {
            dy = -1;
        } else if (Key_IsDown(0, 201) > 31) {
            dy = 1;
        }
        if (dx || dy) {
            c = Lords_GetMazeCell(lordsMazeX + dx, lordsMazeY + dy);
            if (!(c & 240)) {
                c = Lords_GetMazeCell(lordsMazeX + dx, lordsMazeY);
                if (!(c & 240)) {
                    c = Lords_GetMazeCell(lordsMazeX, lordsMazeY + dy);
                    if (!(c & 240)) {
                        dx = 0;
                        dy = 0;
                    } else {
                        dx = 0;
                    }
                } else {
                    dy = 0;
                }
            }
            if (dx || dy) {
                if (c & 16) {
                    bit = 1 << (g_spSkill->integer - 1);
                    cheats = cl_cheats;
                    if (!(cheats->integer & bit)) {
                        Cvar_SetValue("cl_cheats", bit | cheats->integer);
                        Confirm_Open("CHEAT", "UNLOCKED!", 0, 0, 0);
                    }
                }
                lordsMazeBlink = 0;
                changed |= 1;
            }
        }
    }
    if (!changed) {
        return;
    }
    if (!lordsMazeBlink) {
        c = Lords_GetMazeCell(lordsMazeX, lordsMazeY - 1);
        if (!(c & 128)) {
            Lords_SetMazeCell(lordsMazeX, lordsMazeY - 1, c & 240);
        }
        c = Lords_GetMazeCell(lordsMazeX - 1, lordsMazeY);
        if (!(c & 128)) {
            Lords_SetMazeCell(lordsMazeX - 1, lordsMazeY, c & 240);
        }
        c = Lords_GetMazeCell(lordsMazeX + 1, lordsMazeY);
        if (!(c & 128)) {
            Lords_SetMazeCell(lordsMazeX + 1, lordsMazeY, c & 240);
        }
        c = Lords_GetMazeCell(lordsMazeX, lordsMazeY + 1);
        if (!(c & 128)) {
            Lords_SetMazeCell(lordsMazeX, lordsMazeY + 1, c & 240);
        }
    } else {
        Lords_SetMazeCell(lordsMazeX, lordsMazeY - 1, Lords_GetMazeCell(lordsMazeX, lordsMazeY - 1) | 15);
        Lords_SetMazeCell(lordsMazeX - 1, lordsMazeY, Lords_GetMazeCell(lordsMazeX - 1, lordsMazeY) | 15);
        Lords_SetMazeCell(lordsMazeX + 1, lordsMazeY, Lords_GetMazeCell(lordsMazeX + 1, lordsMazeY) | 15);
        Lords_SetMazeCell(lordsMazeX, lordsMazeY + 1, Lords_GetMazeCell(lordsMazeX, lordsMazeY + 1) | 15);
    }
    if (dx || dy) {
        lordsMazeX += dx;
        lordsMazeY += dy;
        if ((g_spSkill->integer == 1 || com_raster->integer) && ((lordsMazeX & 1) ^ (lordsMazeY & 1))) {
            c = Lords_GetMazeCell(lordsMazeX, lordsMazeY);
            if ((c & 112) == 64) {
                Lords_SetMazeCell(lordsMazeX, lordsMazeY, c | 143);
            }
        }
    }
    DC_VmuDrawLcd(vmuSelectedDrive >> 1, lordsMazeX - 24, lordsMazeY - 16, lordsMazeImage);
}

void Lords_InitMaze(void)
{
    int x;
    int y;
    int c;
    unsigned char *p;

    lordsMazeCells = DC_GetVmuImage(lordsMazeImage);
    lordsMazeWidth = ((short *)lordsMazeCells)[0];
    lordsMazeHeight = ((short *)lordsMazeCells)[1];
    lordsMazeX = 24;
    lordsMazeY = 16;
    lordsMazeMoveTime = 0;
    lordsMazeCells += 4;
    p = lordsMazeCells;
    for (y = 0; y < lordsMazeHeight; y++) {
        for (x = 0; x < lordsMazeWidth; x++, p++) {
            c = *p;
            if (c & 240) {
                *p = c & 112;
                if (c & 32) {
                    lordsMazeX = x;
                    lordsMazeY = y;
                }
            }
        }
    }
}

void Lords_DrawButton(button_t *b, int focus)
{
    int color;
    int style;

    if (focus) {
        color = UI2_LerpColor(0x808080ff, -1, sin(cls.realtime * 0.013333333f) * 0.5f + 0.5f);
        UI2_DrawPic(b->generic.x, b->generic.y, b->width, b->height, color, *b->focusShader);
        color = 0xff7700ff;
        style = 24;
    } else {
        color = 255;
        style = 8;
    }
    UI2_DrawPic(b->generic.x, b->generic.y, b->width, b->height, -1, *b->shader);
    if (b == &lordsBackButton) {
        UI2_DrawString(b->generic.x + 84, b->generic.y + 30, &fontProp_59x44, color, style, "BACK");
    } else {
        UI2_DrawString(b->generic.x + 96, b->generic.y + 30, &fontProp_59x44, color, style, "MORE");
    }
}

int Lords_ButtonEvent(item_t *item, int key)
{
    int next;

    next = -1;
    switch (item->id) {
    case 100:
        if (key == 103 || key == 104) {
            next = 101;
        } else if (key == 100) {
            Lords_Exit();
        }
        break;
    case 101:
        if (key == 103 || key == 104) {
            next = 100;
        } else if (key == 100) {
            Fade_Start(1, Lords_TransitionDone, 1);
        }
        break;
    }
    return next;
}

void Lords_Draw(void)
{
    if (lordsMazeImage && vmuSelectedDrive >= 0) {
        Lords_UpdateMaze();
    }
    Lords_DrawFlyers();
    UI2_DrawPic(27, 0, 586, 356, -1, uiShader_arenalords);
    Lords_DrawPlayer();
    Lords_DrawIconColumn(0);
    Lords_DrawIconColumn(1);
    Lords_DrawCredits();
    UI2_DrawTitle("ARENA LORDS");
    UI2_DrawMenu(&lordsMenu);
}

int Lords_Key(void *item, int key)
{
    switch (key) {
    case 202:
    case 203:
    case 201:
    case 200:
        return 0;
    case 207:
    case 192:
    case 27:
        Lords_Exit();
        return 0;
    }
    return UI2_DefaultKey(&lordsMenu, item, key);
}

void Lords_Activate(void)
{
    int i;

    if (vmuSelectedDrive >= 0) {
        vmuSelectedDrive &= ~1;
    }
    if (vmuSelectedDrive >= 0 && !lordsMazeImage) {
        lordsMazeImage = DC_RegisterVmuImage(va("ui/lcd/mazes/maze%d.lcd", g_spSkill->integer - 1), 1);
    }
    if (vmuSelectedDrive >= 0 && lordsMazeImage) {
        Lords_InitMaze();
        DC_SetVmuAlarm(vmuSelectedDrive, 1);
    } else {
        for (i = 0; i < 4; i++) {
            DC_VmuDrawLcd(i, 0, 0, uiLcd_logo);
        }
    }
    lordsCreditsTime = 0;
    Fade_Start(2, Lords_TransitionDone, 2);
    DC_PlayCDTrack(15);
}

void Lords_Open(void)
{
    int i;
    botmodel_t *m;

    UI2_RegisterShaders(lordsShaders);
    Lords_InitPlayer();
    botSelectCount = BotSelect_BuildList(botSelectList, 4);
    for (i = 0, m = botSelectList; i < botSelectCount; i++, m++) {
        if (!m->icon) {
            m->icon = RE_RegisterShaderNoMip(va("models/players/%s/icon_%s", m->model, m->skin));
        }
    }
    vmuSelectedDrive = -1;
    lordsMazeImage = 0;
    UI2_PushMenu(&lordsMenu, 0);
    UI2_SetCursorToId(&lordsMenu, 101);
}
