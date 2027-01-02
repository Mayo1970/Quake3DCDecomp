/* ui_title.c; the DC SEGA splash, the intro scene with three player models and the title menu. */
#define NULL ((void *)0)

typedef float vec3_t[3];

typedef struct {
    int state;
    char pad4[152];
    int frametime;
    int realtime;
} clientStatic_t;

typedef struct {
    int type;
    int id;
    int x;
    int y;
    int flags;
    int (*callback)(void *item, int key);
    int (*key)(void *m, void *item, int down, int key);
    void (*draw)(void *item, int focus);
} item_t;

typedef struct {
    int unknown0;
    int count;
    void **items;
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(void *item, int key);
    int unknown24;
    int cursor;
    int time;
    int frames;
    int depth;
} menu_t;

typedef struct {
    int *handle;
    char *name;
} shaderinfo_t;

typedef struct {
    int unknown0;
    int unknown4;
    float scalex;
    float scaley;
} font_t;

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
    char areamask[32];
    char text[8][32];
} refdef_t;

typedef struct {
    int model;
    vec3_t origin;
    char pad16[620];
    int sound636;
    int sound640;
    char pad644[68];
    int weapon;
    char pad716[28];
    int silent;
    char pad748[20];
} model_t;

extern clientStatic_t cls;
extern int dp_realtime;
extern int uiLoadCount;
extern int uiShader_white;
extern int uiShader_bracket1_layer;
extern int uiShader_bracket2_layer;
extern int uiLcd_logo;
extern int uiLcd_q3arena;
extern int uiSound_in;
extern int uiSound_move;
extern int uiShader_bracket1;
extern int uiShader_bracket2;
extern int uiShader_newlogo;
extern int uiShader_pr_sega;
extern char *g_botInfos[];
extern font_t fontProp_59x44;

char *va(char *format, ...);
int sprintf(char *buf, const char *format, ...);
int rand(void);
void *memset(void *s, int c, unsigned long n);
double sin(double x);
double cos(double x);
void AnglesToAxis(vec3_t angles, vec3_t axis[3]);
void AxisClear(vec3_t axis[3]);
char *Info_ValueForKey(const char *s, const char *key);
void Cbuf_AddText(const char *text);
void Cvar_SetValue(const char *name, float value);
int FS_ReadFile(const char *name, void **buf);
int FS_LoadZipFile(const char *name);
void FS_UnloadZipFile(const char *name);
void RE_ClearScene(void);
void RE_AddDynamicLightToScene(vec3_t org, float intensity, float r, float g, float b);
void RE_RenderScene(refdef_t *fd);
int S_RegisterSound(char *name);
void S_StartLocalSound(int sfx, int channel);
int DC_VmuDrawLcd(int port, int a, int b, int c);
void DC_PlayCDTrack(int a);
void DC_StopCDTrack(void);
void Key_SetLocalNum(int controller, int localNum);
int RE_SetResourceTag(int value);
void RE_FreeTaggedResources(int tag);
void RE_FinishWorldShaders(void);
void RE_LoadWorldMap(char *name);
int RE_RegisterShaderNoMip(char *name);
void Vmu_OpenCheck(void);
void Vmu_OpenPorts(int a, int b);
void Device_Menu(void);
void UI_SPSkillMenu(void);
void Fade_Start(int mode, void (*func)(void), int arg);
void Setup_Open(int a, int b);
void UI_PlayerInfo_SetModel(model_t *m, char *name);
void UI_PlayerInfo_SetInfo(model_t *m, int legs, int torso, float *viewAngles, float *moveAngles, int weapon, int chat);
int UI_PrecacheWeapons(void);
int UI_PlayerModelId(int a);
void UI_DrawPlayer(model_t *m);
int UI2_DefaultKey(menu_t *m, void *item, int key);
void UI2_DrawBracketBox(int x, int y, int w, int h, int a, int b);
void UI2_DrawMenu(menu_t *m);
void UI2_PlaySound(int sound);
void UI2_PopMenu(int a, int b);
void UI2_PushMenu(menu_t *m, int a);
void UI2_RegisterShaders(shaderinfo_t *shaders);
unsigned int UI2_LerpColor(int from, int to, float frac);
void UI2_DrawString(int x, int y, font_t *font, unsigned int color, int style, char *text);
void UI2_DrawPic(int x, int y, int w, int h, unsigned int color, int shader);
void UI2_SetClipRect(int x, int y, int w, int h);
void Internet_Open(void);

static void Splash_Draw(void);
static int Splash_Key(void *item, int key);
static int Title_ItemKey(void *m, void *item, int down, int key);
static void Title_ItemDraw(void *item, int focus);
static int Title_ItemCallback(void *item, int key);
static void Title_Draw(void);
static int Title_Key(void *item, int key);
static void Title_Setup(void);

static model_t scenePlayer1;
static model_t scenePlayer2;
static model_t scenePlayer3;
static refdef_t sceneRefdef;
static int uiShader_quake3banner1a;
static int uiShader_quake3banner1b;
static int uiShader_quake3_text1;
static int uiShader_arena_a;
static int uiShader_arena_r;
static int uiShader_arena_e;
static int uiShader_arena_n;
static int titleLetterDelay[5];
static int titleDemoTime;
static int titleCursor;
static float titleScroll;
static int titleMapLoaded;
static int splashTime;
static int titleWeapon1;
static int titleWeapon2;
static int titleWeapon3;
static int titleGestureDone1;
static int titleGestureDone2;
static int titleGestureDone3;
static int titleWeaponTurn1;
static int titleWeaponTurn2;
static int titleWeaponTurn3;
static int titleSoundPlayed;
static int uiSound_poweruprespawn;
static int titleBots[3];
static int titleDemoNum;
static int titleVmuScroll;

static shaderinfo_t titleShaders[] = {
    { &uiShader_bracket1, "bracket1" },
    { &uiShader_bracket2, "bracket2" },
    { &uiShader_bracket1_layer, "ui/bracket1_layer" },
    { &uiShader_bracket2_layer, "ui/bracket2_layer" },
    { &uiShader_quake3banner1a, "quake3banner1a" },
    { &uiShader_quake3banner1b, "quake3banner1b" },
    { &uiShader_quake3_text1, "ui/quake3_text1" },
    { &uiShader_newlogo, "newlogo" },
    { &uiShader_arena_a, "arena_a" },
    { &uiShader_arena_r, "arena_r" },
    { &uiShader_arena_e, "arena_e" },
    { &uiShader_arena_n, "arena_n" },
    { NULL, NULL }
};
static char *titleItemNames[] = { "SINGLE PLAYER", "MULTI PLAYER", "INTERNET GAME", "LOAD GAME", "SETUP" };
static item_t titleItem = { 105, 100, 320, 0, 0, Title_ItemCallback, Title_ItemKey, Title_ItemDraw };
static void *titleItems[] = { &titleItem };
static menu_t titleMenu = { 1, 1, titleItems, Title_Setup, Title_Draw, Title_Key, 0, 0, 0, 0, 0 };
static menu_t splashMenu = { 0, 0, NULL, NULL, Splash_Draw, Splash_Key, 0, 0, 0, 0, 0 };
static int titleLetterOrder[] = { 3, 1, 4, 0, 2 };

static void Splash_FadeDone(void)
{
    if (!splashTime) {
        splashTime = 3000;
    } else if (splashTime < 0) {
        if (uiLoadCount == 1) {
            UI2_PopMenu(5, -1);
            Vmu_OpenCheck();
        } else {
            UI2_PopMenu(1, -1);
        }
    }
}

static int Splash_Key(void *item, int key)
{
    (void)item;
    if (splashTime > 0 && key) {
        splashTime = 1;
    }
    return 0;
}

static void Splash_Draw(void)
{
    UI2_DrawPic(64, 112, 512, 256, -1, uiShader_pr_sega);
    if (splashTime > 0 && cls.realtime - splashMenu.time >= splashTime) {
        splashTime = -1;
        Fade_Start(1, Splash_FadeDone, 0);
    }
}

void Title_DrawPlayers(void)
{
    vec3_t angles;
    vec3_t org;
    float t;
    float x;
    float a;
    float d;

    dp_realtime = cls.realtime * 0.7f;
    sceneRefdef.time = cls.realtime;
    t = (cls.realtime - titleMenu.time) * 0.00059999998f;
    if (t > 0) {
        if (t < 1.0f) {
            x = -500.0f + 575.0f * t;
            if (x > -250.0f && !titleSoundPlayed) {
                S_StartLocalSound(uiSound_poweruprespawn, 0);
                titleSoundPlayed = 1;
            }
        } else {
            x = 75.0f;
            scenePlayer1.silent = 0;
            scenePlayer2.silent = 0;
            scenePlayer3.silent = 0;
        }
        a = 30.0f + (cls.realtime - titleMenu.time) * 0.00024999999f;
        sceneRefdef.vieworg[0] = -(x * cos(a));
        sceneRefdef.vieworg[1] = -(x * sin(a));
        angles[1] = a * 57.295781f;
        angles[0] = -5.0f;
        angles[2] = 0;
        AnglesToAxis(angles, sceneRefdef.viewaxis);

        d = scenePlayer1.origin[0] * sceneRefdef.viewaxis[0][0] + scenePlayer1.origin[1] * sceneRefdef.viewaxis[0][1] + scenePlayer1.origin[2] * sceneRefdef.viewaxis[0][2];
        if (d < -19.0f && (titleWeapon1 < 0 || !titleGestureDone1)) {
            if (!scenePlayer1.silent) {
                S_StartLocalSound(scenePlayer1.sound640, 0);
            }
            if (titleWeapon1 < 0) {
                titleWeapon1 = scenePlayer1.weapon + 1;
                if (titleWeapon1 > 9) {
                    titleWeapon1 = 2;
                }
                UI_PlayerInfo_SetInfo(&scenePlayer1, 22, 11, NULL, NULL, titleWeapon1, 0);
            } else {
                titleGestureDone1 = 1;
                if (!scenePlayer1.silent) {
                    S_StartLocalSound(scenePlayer1.sound636, 0);
                }
                UI_PlayerInfo_SetInfo(&scenePlayer1, 22, 6, NULL, NULL, -1, 0);
            }
        } else if (d > 0 && titleWeapon1 > 0 && titleGestureDone1) {
            titleWeaponTurn1 ^= 1;
            if (titleWeaponTurn1) {
                titleWeapon1 = -1;
            } else {
                titleGestureDone1 = 0;
            }
        }
        d = scenePlayer2.origin[0] * sceneRefdef.viewaxis[0][0] + scenePlayer2.origin[1] * sceneRefdef.viewaxis[0][1] + scenePlayer2.origin[2] * sceneRefdef.viewaxis[0][2];
        if (d < -19.0f && (titleWeapon2 < 0 || !titleGestureDone2)) {
            if (!scenePlayer2.silent) {
                S_StartLocalSound(scenePlayer2.sound640, 0);
            }
            if (titleWeapon2 < 0) {
                titleWeapon2 = scenePlayer2.weapon + 1;
                if (titleWeapon2 > 9) {
                    titleWeapon2 = 2;
                }
                UI_PlayerInfo_SetInfo(&scenePlayer2, 22, 11, NULL, NULL, titleWeapon2, 0);
            } else {
                titleGestureDone2 = 1;
                if (!scenePlayer2.silent) {
                    S_StartLocalSound(scenePlayer2.sound636, 0);
                }
                UI_PlayerInfo_SetInfo(&scenePlayer2, 22, 6, NULL, NULL, -1, 0);
            }
        } else if (d > 0 && titleWeapon2 > 0 && titleGestureDone2) {
            titleWeaponTurn2 ^= 1;
            if (titleWeaponTurn2) {
                titleWeapon2 = -1;
            } else {
                titleGestureDone2 = 0;
            }
        }
        d = scenePlayer3.origin[0] * sceneRefdef.viewaxis[0][0] + scenePlayer3.origin[1] * sceneRefdef.viewaxis[0][1] + scenePlayer3.origin[2] * sceneRefdef.viewaxis[0][2];
        if (d < -19.0f && (titleWeapon3 < 0 || !titleGestureDone3)) {
            if (!scenePlayer3.silent) {
                S_StartLocalSound(scenePlayer3.sound640, 0);
            }
            if (titleWeapon3 < 0) {
                titleWeapon3 = scenePlayer3.weapon + 1;
                if (titleWeapon3 > 9) {
                    titleWeapon3 = 2;
                }
                UI_PlayerInfo_SetInfo(&scenePlayer3, 22, 11, NULL, NULL, titleWeapon3, 0);
            } else {
                titleGestureDone3 = 1;
                if (!scenePlayer3.silent) {
                    S_StartLocalSound(scenePlayer3.sound636, 0);
                }
                UI_PlayerInfo_SetInfo(&scenePlayer3, 22, 6, NULL, NULL, -1, 0);
            }
        } else if (d > 0 && titleWeapon3 > 0 && titleGestureDone3) {
            titleWeaponTurn3 ^= 1;
            if (titleWeaponTurn3) {
                titleWeapon3 = -1;
            } else {
                titleGestureDone3 = 0;
            }
        }
        RE_ClearScene();
        UI_DrawPlayer(&scenePlayer1);
        UI_DrawPlayer(&scenePlayer2);
        UI_DrawPlayer(&scenePlayer3);
        org[0] = sceneRefdef.vieworg[0] * 2.0f;
        org[1] = sceneRefdef.vieworg[1] * 2.0f;
        org[2] = -50.0f;
        RE_AddDynamicLightToScene(org, 650.0f, 1.0f, 1.0f, 1.0f);
        RE_RenderScene(&sceneRefdef);
    }
}

static void Title_InitPlayers(void)
{
    vec3_t viewAngles;
    vec3_t moveAngles;
    int mark;
    int n;
    int m;
    int i;
    int j;

    n = UI_PrecacheWeapons();
    m = UI_PlayerModelId(0);
    if (scenePlayer1.model != m || scenePlayer2.model != m || scenePlayer3.model != m) {
        n++;
    }
    if (n) {
        memset(&scenePlayer1, 0, 768);
        memset(&scenePlayer2, 0, 768);
        memset(&scenePlayer3, 0, 768);
        for (i = 0; i < 3; i++) {
            titleBots[i] = rand() % 32;
            for (j = 0; j < i; j++) {
                if (titleBots[i] == titleBots[j]) {
                    i--;
                    break;
                }
            }
        }
        RE_FreeTaggedResources(2);
        UI_PlayerModelId(1);
        mark = RE_SetResourceTag(2);
        UI_PlayerInfo_SetModel(&scenePlayer1, Info_ValueForKey(g_botInfos[titleBots[0]], "model"));
        UI_PlayerInfo_SetModel(&scenePlayer2, Info_ValueForKey(g_botInfos[titleBots[1]], "model"));
        UI_PlayerInfo_SetModel(&scenePlayer3, Info_ValueForKey(g_botInfos[titleBots[2]], "model"));
        FS_LoadZipFile("sound/intro.zip");
        uiSound_poweruprespawn = S_RegisterSound("sound/items/poweruprespawn.adp");
        FS_UnloadZipFile("sound/intro.zip");
        RE_SetResourceTag(mark);
    }
    memset(&sceneRefdef, 0, 368);
    AxisClear(sceneRefdef.viewaxis);
    sceneRefdef.rdflags = 1;
    sceneRefdef.width = 640;
    sceneRefdef.height = 480;
    sceneRefdef.fov_x = 90.0f;
    sceneRefdef.fov_y = 73.74f;
    viewAngles[0] = viewAngles[1] = viewAngles[2] = 0;
    moveAngles[0] = moveAngles[1] = moveAngles[2] = 0;
    viewAngles[1] = 60.0f;
    UI_PlayerInfo_SetInfo(&scenePlayer1, 22, 11, viewAngles, moveAngles, 0, 0);
    UI_PlayerInfo_SetInfo(&scenePlayer1, 22, 11, NULL, NULL, 2, 0);
    scenePlayer1.origin[0] = 10.0f;
    scenePlayer1.origin[1] = 17.3205f;
    scenePlayer1.origin[2] = 0;
    viewAngles[1] = 180.0f;
    UI_PlayerInfo_SetInfo(&scenePlayer2, 22, 11, viewAngles, moveAngles, 0, 0);
    UI_PlayerInfo_SetInfo(&scenePlayer2, 22, 11, NULL, NULL, 2, 0);
    scenePlayer2.origin[0] = -20.0f;
    scenePlayer2.origin[1] = 0;
    scenePlayer2.origin[2] = 0;
    viewAngles[1] = 300.0f;
    UI_PlayerInfo_SetInfo(&scenePlayer3, 22, 11, viewAngles, moveAngles, 0, 0);
    UI_PlayerInfo_SetInfo(&scenePlayer3, 22, 11, NULL, NULL, 2, 0);
    scenePlayer3.origin[0] = 10.0f;
    scenePlayer3.origin[1] = -17.3205f;
    scenePlayer3.origin[2] = 0;
    titleWeapon1 = -1;
    titleWeapon2 = -1;
    titleWeapon3 = -1;
    titleGestureDone1 = 1;
    titleGestureDone2 = 1;
    titleGestureDone3 = 1;
    titleWeaponTurn1 = 1;
    titleWeaponTurn2 = 1;
    titleWeaponTurn3 = 1;
    scenePlayer1.silent = 1;
    scenePlayer2.silent = 1;
    scenePlayer3.silent = 1;
    titleSoundPlayed = 0;
}

static void Title_StartDemo(void)
{
    char name[64];
    int i;
    int len;

    for (i = 0; i < 4; i++) {
        DC_VmuDrawLcd(i, 0, 0, uiLcd_logo);
    }
    DC_StopCDTrack();
    for (;;) {
        sprintf(name, "demos/demo%4.4d.dm3", titleDemoNum);
        len = FS_ReadFile(name, NULL);
        if (len > 0) {
            Cbuf_AddText(va("demo %s\n", name));
            uiShader_pr_sega = 0;
            titleDemoNum++;
            return;
        } else if (titleDemoNum) {
            titleDemoNum = 0;
        } else {
            return;
        }
    }
}

static void Title_OpenSelected(void)
{
    int i;

    for (i = 0; i < 4; i++) {
        DC_VmuDrawLcd(i, 0, 0, uiLcd_logo);
    }
    DC_StopCDTrack();
    switch (titleCursor) {
    case 0:
        UI_SPSkillMenu();
        break;
    case 1:
        Device_Menu();
        break;
    case 2:
        Internet_Open();
        break;
    case 3:
        Vmu_OpenPorts(0, 18);
        break;
    case 4:
        Setup_Open(0, 0);
        break;
    }
    Fade_Start(2, NULL, 0);
}

static int Title_ItemKey(void *m, void *item, int down, int key)
{
    (void)m;
    (void)item;
    (void)down;
    if (!titleScroll) {
        switch (key) {
        case 208:
        case 200:
        case 183:
        case 131:
        case 166:
        case 212:
            titleCursor--;
            if (titleCursor < 0) {
                titleCursor = 4;
            }
            titleScroll = -22.0f;
            UI2_PlaySound(uiSound_move);
            return 1;
        case 209:
        case 201:
        case 184:
        case 132:
        case 172:
        case 213:
            titleCursor++;
            if (titleCursor > 4) {
                titleCursor = 0;
            }
            titleScroll = 22.0f;
            UI2_PlaySound(uiSound_move);
            return 1;
        }
    }
    return 0;
}

static void Title_ItemDraw(void *item, int focus)
{
    int y;
    int i;
    int n;
    int style;
    unsigned int color;
    float sx;
    float sy;

    (void)item;
    (void)focus;
    y = titleItem.y;
    UI2_DrawBracketBox(113, y, 75, 80, 414, 16544);
    if (titleScroll > 0) {
        titleScroll -= cls.frametime * 0.09999999f;
        if (titleScroll < 0) {
            titleScroll = 0;
        }
    } else if (titleScroll < 0) {
        titleScroll += cls.frametime * 0.09999999f;
        if (titleScroll > 0) {
            titleScroll = 0;
        }
    }
    UI2_SetClipRect(0, y + 13, 640, 57);
    y += titleScroll - 9.0f;
    for (i = 0; i < 5; i++) {
        n = (titleCursor + i + 3) % 5;
        if ((i == 2 && !titleScroll) || (i == 1 && titleScroll > 0) || (i == 3 && titleScroll < 0)) {
            color = 0xff7700ff;
            style = 25;
            y -= fontProp_59x44.scaley * 0.149999995f / 2.0f;
            sx = fontProp_59x44.scalex;
            sy = fontProp_59x44.scaley;
            fontProp_59x44.scalex *= 1.15f;
            fontProp_59x44.scaley *= 1.15f;
        } else {
            color = 0x808080ff;
            style = 9;
        }
        UI2_DrawString(titleItem.x, y, &fontProp_59x44, color, style, titleItemNames[n]);
        if (style & 16) {
            fontProp_59x44.scalex = sx;
            fontProp_59x44.scaley = sy;
        }
        y += 22;
}
    UI2_SetClipRect(0, 0, 0, 0);
}

static int Title_ItemCallback(void *item, int key)
{
    (void)item;
    if (key != 100) {
        return 0;
    }
    UI2_PlaySound(uiSound_in);
    Fade_Start(1, Title_OpenSelected, 0);
    return -1;
}

static void Title_Draw(void)
{
    unsigned int c[5];
    refdef_t rd;
    vec3_t pad;
    unsigned int v;
    int i;
    int y;
    float t;

    (void)pad;
    memset(&rd, 0, 368);
    AxisClear(rd.viewaxis);
    rd.vieworg[0] = -3600.0f;
    rd.vieworg[1] = 128.0f;
    rd.vieworg[2] = 128.0f;
    rd.time = cls.realtime;
    rd.width = 640;
    rd.height = 480;
    rd.fov_x = 90.0f;
    rd.fov_y = 73.74f;
    RE_ClearScene();
    RE_RenderScene(&rd);
    UI2_DrawPic(13, 28, 613, 84, 0xcc0000cc, uiShader_quake3_text1);
    UI2_SetClipRect(13, 28, 601, 75);
    UI2_DrawPic(0, 18, 640, 70, 0xaa0000ff, uiShader_quake3banner1a);
    UI2_DrawPic(0, 58, 640, 70, 0xaa0000ff, uiShader_quake3banner1b);
    UI2_SetClipRect(0, 0, 0, 0);
    for (i = 0; i < 5; i++) {
        t = (cls.realtime - titleMenu.time - titleLetterDelay[i]) * 0.00099999996f;
        c[i] = UI2_LerpColor(0, 0x55303000, t);
    }
    UI2_DrawPic(100, 105, 57, 48, c[0], uiShader_arena_a);
    UI2_DrawPic(200, 105, 57, 48, c[1], uiShader_arena_r);
    UI2_DrawPic(300, 105, 57, 48, c[2], uiShader_arena_e);
    UI2_DrawPic(400, 105, 57, 48, c[3], uiShader_arena_n);
    UI2_DrawPic(500, 105, 57, 48, c[4], uiShader_arena_a);
    Title_DrawPlayers();
    t = (cls.realtime - titleMenu.time - 1000) * 0.0029999999f;
    if (t <= 0) {
        v = 140;
    } else {
        v = 100.0f + sin(t + 1.5707963f) * 40.0f;
    }
    UI2_DrawPic(79, 33, 481, 414, (v << 24) | (v << 16) | (v << 8) | 0xff, uiShader_newlogo);
    t = (cls.realtime - titleMenu.time - 1800) * 0.0039999998f;
    if (t < 0) {
        y = 0;
    } else if (t > 1.0f) {
        y = 120;
    } else {
        y = t * 120.0f;
    }
    titleItem.y = 480 - y;
    UI2_DrawMenu(&titleMenu);
    t = 1.0f - (cls.realtime - titleMenu.time) * 0.00099999996f;
    if (t > 0) {
        UI2_DrawPic(0, 0, 640, 480, t * 255.0f, uiShader_white);
    }
    if (titleDemoTime && cls.realtime > titleDemoTime) {
        if (cls.state & 1) {
            titleDemoTime = cls.realtime + 45000;
        } else {
            titleDemoTime = 0;
            Fade_Start(3, Title_StartDemo, 0);
        }
    }
    if (titleVmuScroll != cls.realtime >> 5) {
        titleVmuScroll = cls.realtime >> 5;
        for (i = 0; i < 4; i++) {
            DC_VmuDrawLcd(i, titleVmuScroll, 0, uiLcd_q3arena);
        }
    }
}

static int Title_Key(void *item, int key)
{
    titleDemoTime = cls.realtime + 45000;
    if (cls.realtime - titleMenu.time < 1000) {
        return 0;
    }
    return UI2_DefaultKey(&titleMenu, item, key);
}

static void Title_Setup(void)
{
    int i;

    if (!titleMapLoaded) {
        RE_LoadWorldMap("maps/p_tube.bsp");
        RE_FinishWorldShaders();
        titleMapLoaded = 1;
    }
    UI2_RegisterShaders(titleShaders);
    Title_InitPlayers();
    for (i = 0; i < 5; i++) {
        titleLetterDelay[titleLetterOrder[i]] = i * 300;
    }
    titleDemoTime = cls.realtime + 45000;
    DC_PlayCDTrack(10);
}

void Title_Open(int a)
{
    int i;

    titleCursor = 1;
    titleMapLoaded = 0;
    for (i = 0; i < 4; i++) {
        Key_SetLocalNum(i, 0);
        Cvar_SetValue(va("port%d", i), 0);
    }
    UI2_PushMenu(&titleMenu, a);
}

void Splash_Open(void)
{
    uiShader_pr_sega = RE_RegisterShaderNoMip("ui/pr_sega");
    splashTime = 0;
    UI2_PushMenu(&splashMenu, 1);
    Fade_Start(2, Splash_FadeDone, 0);
}
