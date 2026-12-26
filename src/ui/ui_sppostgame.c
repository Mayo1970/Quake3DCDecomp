/* ui_sppostgame.c; the DC postgame shows a 3D podium in the ui. */
#define NULL ((void *)0)
#define CS_SERVERINFO 0
#define CS_PLAYERS 544
#define RANK_TIED_FLAG 0x4000
#define RDF_NOWORLDMODEL 1
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef int sfxHandle_t;
typedef int qhandle_t;

typedef struct {
    int reType;
    int renderfx;
    qhandle_t hModel;
    vec3_t lightingOrigin;
    float shadowPlane;
    vec3_t axis[3];
    int nonNormalizedAxes;
    vec3_t origin;
    char pad0[140 - 80];
} refEntity_t;

typedef struct {
    int x, y, width, height;
    float fov_x, fov_y;
    vec3_t vieworg;
    vec3_t viewaxis[3];
    int time;
    int rdflags;
    char pad0[368 - 80];
} refdef_t;

typedef struct {
    int pad0;
    vec3_t origin;
    char pad1[644 - 16];
    sfxHandle_t winSound;
    char pad2[744 - 648];
    int active;
    char pad3[768 - 748];
} playerInfo_t;

typedef struct {
    char pad0[0x1a130];
    refdef_t refdef;
    vec3_t refdefViewAngles;
} cg_t;

typedef struct {
    char pad0[13608];
    sfxHandle_t youWinSound;
    sfxHandle_t accuracySound;
    sfxHandle_t impressiveSound;
    sfxHandle_t excellentSound;
    sfxHandle_t gauntletSound;
    sfxHandle_t fragsSound;
    sfxHandle_t perfectSound;
} cgs_t;

typedef struct {
    char pad0[160];
    int realtime;
    char pad1[0x9f448 - 164];
    struct snapq { char pad0[556]; int clientNum; } *ps;
} clientStatic_t;


typedef struct {
    int pad0[3];
    void (*frame)(void);
    void (*draw)(void);
    int (*key)(int down, int key);
    int pad1[4];
    int depth;
} menu_t;

typedef struct {
    int starttime;
    int numAwards;
    int awardsEarned[6];
    int awardsLevels[6];
    int clientNums[4];
    int ranks[4];
    int scores[4];
    int numClients;
    int playerClientNum;
    int level;
    refEntity_t podium;
    char placeNames[3][32];
    sfxHandle_t winnerSound;
    sfxHandle_t awardSounds[6];
} postgameMenuInfo_t;

typedef struct {
    int pad[10];
} font_t;

extern cg_t *g_client;
extern char *ui_medalNames[];
extern cgs_t g_8c17d7a0;
extern clientStatic_t g_8c232be0;
extern int *g_8c180a54[];
extern struct { qhandle_t podium; qhandle_t medals[6]; } g_8c180ba0;
extern sfxHandle_t g_8c180cc8;
extern int g_8c51ef5c;
extern postgameMenuInfo_t g_8c51ef60;
extern int g_8c51f0dc;
extern int g_8c51f0e0;
extern int g_8c51f0e4;
extern int g_8c5219d8;
extern int g_8c5259f0;
extern qhandle_t g_8c525aa0;
extern menu_t *g_8c525b44[];
extern sfxHandle_t g_8c525c74;
extern playerInfo_t g_8c525cd8;
extern playerInfo_t g_8c525fd8;
extern playerInfo_t g_8c5262d8;
extern refdef_t g_8c5265d8;
extern font_t g_8c10d0a0;
extern font_t g_8c10d2f8;
extern font_t g_8c10d320;
extern font_t g_8c10d898;

void fn_8c055d78(void *dest, const void *src, int count);
void *memset(void *dest, int c, unsigned long count);
int atoi(const char *s);
int sprintf(char *s, const char *format, ...);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
void AnglesToAxis(const vec3_t angles, vec3_t axis[3]);
int fn_8c04b69c(int index, char *buffer, int bufsize);
char *Info_ValueForKey(const char *s, const char *key);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *Cmd_Argv(int arg);
void Cbuf_AddText(const char *text);
const char *G_GetArenaInfoByMap(const char *map);
void UI_SetBestScore(int level, int score);
void UI_LogAwardData(int award, int data);
int UI_GetAwardLevel(int award);
void UI_PlayerInfo_SetModel(playerInfo_t *pi, const char *model);
void UI_PlayerInfo_SetInfo(playerInfo_t *pi, int legsAnim, int torsoAnim, vec3_t viewAngles, vec3_t moveAngles, int weapon, int chat);
void UI_DrawPlayer(playerInfo_t *pi);
void fn_8c053e7c(int track);
void RE_ClearScene(void);
void RE_AddRefEntityToScene(refEntity_t *ent);
void RE_AddDynamicLightToScene(const vec3_t org, float intensity, float r, float g, float b);
void RE_RenderScene(refdef_t *fd);
void fn_8c050a88(sfxHandle_t sfx, int channel);
void fn_8c0aef24(int x, int y, font_t *font, int color, int style, const char *str);
void fn_8c0af296(int x, int y, int w, int h, int color, qhandle_t shader);
void fn_8c0af39c(int x, int y, int w, int h, int color1, int color2, qhandle_t shader);
void fn_8c0af304(int x, int y, int w, int h, int color1, int color2, qhandle_t shader);
void fn_8c0ae7a0(menu_t *menu, int flags);
void fn_8c0ae69c(int a, int b);
void fn_8c0a8e00(void);
int fn_8c04c298(void);
void fn_8c0a8732(int a, void (*func)(void), int b);
void fn_8c0a858c(void);
void fn_8c0a029a(void);
void fn_8c056268(int x, int y);
void fn_8c0a0202(int a);

static void UI_SPPostgameMenu_MenuDraw(void);
static int UI_SPPostgameMenu_MenuKey(int down, int key);
static void UI_SPPostgameMenu_Frame(void);

static vec3_t firstOffset = {0, 0, 74};
static vec3_t secondOffset = {-10, 60, 54};
static vec3_t thirdOffset = {-19, -60, 45};

static int medalLocations[6] = {412, 108, 36, 484, 180, 556};

static menu_t postgameMenu = {
    {0, 0, 0}, UI_SPPostgameMenu_Frame, UI_SPPostgameMenu_MenuDraw, UI_SPPostgameMenu_MenuKey, {0, 0, 0, 0}, 0
};

static void UI_SPPostgameMenu_Init(void)
{
    vec3_t angles;
    vec3_t zero;
    char info[1024];
    vec3_t dir;
    vec3_t unused;
    vec3_t forward;
    vec3_t right;
    vec3_t up;

    (void)unused;

    fn_8c055d78(&g_8c5265d8, &g_client->refdef, sizeof(refdef_t));
    g_8c5265d8.rdflags = RDF_NOWORLDMODEL;
    g_8c51ef60.podium.hModel = g_8c180ba0.podium;

    AngleVectors(g_client->refdefViewAngles, dir, NULL, NULL);
    VectorMA(g_client->refdef.vieworg, 80, dir, g_8c51ef60.podium.origin);
    g_8c51ef60.podium.origin[2] -= 70;

    angles[0] = 0;
    angles[1] = g_client->refdefViewAngles[1] + 180;
    angles[2] = 0;
    AnglesToAxis(angles, g_8c51ef60.podium.axis);

    zero[0] = 0;
    zero[1] = 0;
    zero[2] = 0;

    memset(&g_8c525cd8, 0, sizeof(playerInfo_t));
    memset(&g_8c525fd8, 0, sizeof(playerInfo_t));
    memset(&g_8c5262d8, 0, sizeof(playerInfo_t));

    fn_8c04b69c(CS_PLAYERS + g_8c51ef60.clientNums[0], info, 1024);
    Q_strncpyz(g_8c51ef60.placeNames[0], Info_ValueForKey(info, "n"), 32);
    UI_PlayerInfo_SetModel(&g_8c525cd8, Info_ValueForKey(info, "model"));
    UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 11, angles, zero, 2, 0);
    UI_PlayerInfo_SetInfo(&g_8c525cd8, 22, 11, NULL, NULL, 2, 0);
    AngleVectors(angles, forward, right, up);
    VectorMA(g_8c51ef60.podium.origin, firstOffset[0], forward, g_8c525cd8.origin);
    VectorMA(g_8c525cd8.origin, firstOffset[1], right, g_8c525cd8.origin);
    VectorMA(g_8c525cd8.origin, firstOffset[2], up, g_8c525cd8.origin);

    fn_8c04b69c(CS_PLAYERS + g_8c51ef60.clientNums[1], info, 1024);
    Q_strncpyz(g_8c51ef60.placeNames[1], Info_ValueForKey(info, "n"), 32);
    UI_PlayerInfo_SetModel(&g_8c525fd8, Info_ValueForKey(info, "model"));
    UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 11, angles, zero, 2, 0);
    UI_PlayerInfo_SetInfo(&g_8c525fd8, 22, 11, NULL, NULL, 2, 0);
    AngleVectors(angles, forward, right, up);
    VectorMA(g_8c51ef60.podium.origin, secondOffset[0], forward, g_8c525fd8.origin);
    VectorMA(g_8c525fd8.origin, secondOffset[1], right, g_8c525fd8.origin);
    VectorMA(g_8c525fd8.origin, secondOffset[2], up, g_8c525fd8.origin);

    if (g_8c51ef60.ranks[2]) {
        fn_8c04b69c(CS_PLAYERS + g_8c51ef60.clientNums[2], info, 1024);
        Q_strncpyz(g_8c51ef60.placeNames[2], Info_ValueForKey(info, "n"), 32);
        UI_PlayerInfo_SetModel(&g_8c5262d8, Info_ValueForKey(info, "model"));
        UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 11, angles, zero, 2, 0);
        UI_PlayerInfo_SetInfo(&g_8c5262d8, 22, 11, NULL, NULL, 2, 0);
        AngleVectors(angles, forward, right, up);
        VectorMA(g_8c51ef60.podium.origin, thirdOffset[0], forward, g_8c5262d8.origin);
    VectorMA(g_8c5262d8.origin, thirdOffset[1], right, g_8c5262d8.origin);
    VectorMA(g_8c5262d8.origin, thirdOffset[2], up, g_8c5262d8.origin);
    } else {
        g_8c51ef60.placeNames[2][0] = 0;
    }

    g_8c525cd8.active = 1;
    g_8c525fd8.active = 1;
    g_8c5262d8.active = 1;
}

static void UI_SPPostgameMenu_MenuDraw(void)
{
    int state;
    int *ps;
    int n;
    int medal;
    int x;
    int color;
    int amount;
    float t;
    float timer;
    char buf[16];

    ps = g_8c180a54[g_8c232be0.ps->clientNum];
    state = ps[9];
    if (!state) {
        if (g_8c51ef60.starttime) {
            fn_8c0ae69c(1, -1);
        }
        return;
    }
    if (state == 1) {
        return;
    }
    if (state == 2 && !g_8c51ef60.starttime) {
        g_8c51ef60.starttime = g_8c232be0.realtime;
        if (g_8c51ef60.winnerSound == g_8c180cc8) {
            fn_8c053e7c(15);
            goto draw;
        }
        fn_8c053e7c(16);
    }

draw:
    g_8c5265d8.time = g_8c232be0.realtime;
    RE_ClearScene();
    RE_AddRefEntityToScene(&g_8c51ef60.podium);
    g_8c5259f0 = g_8c232be0.realtime * 0.7f;
    UI_DrawPlayer(&g_8c525cd8);
    UI_DrawPlayer(&g_8c525fd8);
    UI_DrawPlayer(&g_8c5262d8);
    RE_AddDynamicLightToScene(g_8c5265d8.vieworg, 500, 1, 1, 1);
    RE_RenderScene(&g_8c5265d8);

    fn_8c0aef24(320, 360, &g_8c10d2f8, 0xff7700ff, 0x619, g_8c51ef60.placeNames[0]);
    fn_8c0aef24(60, 415, &g_8c10d2f8, 0xa0a0a0ff, 0x203, g_8c51ef60.placeNames[1]);
    if ((long)g_8c51ef60.placeNames[2]) {
        fn_8c0aef24(580, 420, &g_8c10d2f8, 0xa0a0a0ff, 0x205, g_8c51ef60.placeNames[2]);
    }

    t = g_8c232be0.realtime - g_8c51ef60.starttime - 1000;
    if (t > 0 && g_8c51ef60.winnerSound) {
        fn_8c050a88(g_8c51ef60.winnerSound, 0);
        g_8c51ef60.winnerSound = 0;
    }

    timer = (g_8c232be0.realtime - g_8c51ef60.starttime - 5000) * 0.0005f;
    if (timer < 0) {
        return;
    }

    for (n = 0; n < g_8c51ef60.numAwards; n++) {
        t = timer - n;
        if (t <= 0) {
            break;
        }
        t *= 2;
        if (t > 1) {
            t = 1;
        }

        if (g_8c51ef60.awardSounds[n]) {
            fn_8c050a88(g_8c51ef60.awardSounds[n], 0);
            g_8c51ef60.awardSounds[n] = 0;
        }

        medal = g_8c51ef60.awardsEarned[n];

        /* Inferred: a dead block keeps the register order of n and buf. */
        if (0) { }
        x = medalLocations[medal];
        fn_8c0af296(x, 90, 48, 48, (int)(t * 255) | 0xcccccc00, g_8c180ba0.medals[medal]);

        amount = g_8c51ef60.awardsLevels[n];
        if (medal == 0) {
            sprintf(buf, "%d%%", amount);
        } else {
            sprintf(buf, "%d", amount);
        }

        color = (int)(t * 255) | 0xa0a0a000;
        if (t < 1) {
            fn_8c0aef24(320, 180, &g_8c10d2f8, color, 9, ui_medalNames[medal]);
        }
        fn_8c0aef24(x + 24, 146, &g_8c10d0a0, color, 9, buf);
    }
}

static int UI_SPPostgameMenu_MenuKey(int down, int key)
{
    (void)down;
    if (key) {
        fn_8c0a8e00();
    }
    return 0;
}

static void UI_SPPostgameMenu_Frame(void)
{
    int action;

    action = g_8c51ef5c;
    g_8c51ef5c = 0;
    switch (action) {
    case 1:
        fn_8c0a8732(3, fn_8c0a858c, 0);
        break;
    case 2:
        if (fn_8c04c298()) {
            Cbuf_AddText("map_restart\n");
        }
        break;
    case 3:
        g_8c5219d8 = 0;
        fn_8c0a8732(3, fn_8c0a858c, 0);
        break;
    }
}

void UI_SPPostgameMenu_f(void)
{
    int playerGameRank;
    int n;
    int oldFrags, newFrags;
    const char *arena;
    int awardValues[6];
    char info[1024];
    char map[32];

    memset(&g_8c51ef60, 0, sizeof(g_8c51ef60));
    g_8c51ef5c = 0;
    playerGameRank = 4;

    g_8c51ef60.numClients = atoi(Cmd_Argv(1));
    g_8c51ef60.playerClientNum = atoi(Cmd_Argv(2));

    for (n = 0; n < 6; n++) {
        awardValues[n] = atoi(Cmd_Argv(n + 3));
    }

    for (n = 0; n < g_8c51ef60.numClients; n++) {
        g_8c51ef60.clientNums[n] = atoi(Cmd_Argv(n * 3 + 9));
        g_8c51ef60.ranks[n] = atoi(Cmd_Argv(n * 3 + 10));
        g_8c51ef60.scores[n] = atoi(Cmd_Argv(n * 3 + 11));

        if (g_8c51ef60.clientNums[n] == g_8c51ef60.playerClientNum) {
            playerGameRank = (g_8c51ef60.ranks[n] & ~RANK_TIED_FLAG) + 1;
        }
    }

    fn_8c04b69c(CS_SERVERINFO, info, sizeof(info));
    Q_strncpyz(map, Info_ValueForKey(info, "mapname"), sizeof(map));
    arena = G_GetArenaInfoByMap(map);
    if (!arena) {
        return;
    }
    g_8c51ef60.level = atoi(Info_ValueForKey(arena, "num"));

    UI_SetBestScore(g_8c51ef60.level, playerGameRank);

    if (awardValues[2]) {
        UI_LogAwardData(2, awardValues[2]);
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 2;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = awardValues[2];
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = g_8c17d7a0.excellentSound;
        g_8c51ef60.numAwards++;
    }

    if (awardValues[1]) {
        UI_LogAwardData(1, awardValues[1]);
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 1;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = awardValues[1];
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = g_8c17d7a0.impressiveSound;
        g_8c51ef60.numAwards++;
    }

    oldFrags = UI_GetAwardLevel(4) / 100;
    UI_LogAwardData(4, awardValues[4]);
    newFrags = UI_GetAwardLevel(4) / 100;
    if (newFrags > oldFrags) {
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 4;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = newFrags * 100;
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = g_8c17d7a0.fragsSound;
        g_8c51ef60.numAwards++;
    }

    if (awardValues[0] >= 50) {
        UI_LogAwardData(0, 1);
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 0;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = awardValues[0];
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = g_8c17d7a0.accuracySound;
        g_8c51ef60.numAwards++;
    }

    if (awardValues[3]) {
        UI_LogAwardData(3, awardValues[3]);
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 3;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = awardValues[3];
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = g_8c17d7a0.gauntletSound;
        g_8c51ef60.numAwards++;
    }

    if (awardValues[5]) {
        UI_LogAwardData(5, 1);
        g_8c51ef60.awardsEarned[g_8c51ef60.numAwards] = 5;
        g_8c51ef60.awardsLevels[g_8c51ef60.numAwards] = 1;
        g_8c51ef60.awardSounds[g_8c51ef60.numAwards] = g_8c17d7a0.perfectSound;
        g_8c51ef60.numAwards++;
    }

    UI_SPPostgameMenu_Init();

    if (playerGameRank == 1) {
        g_8c51ef60.winnerSound = g_8c17d7a0.youWinSound;
    } else {
        g_8c51ef60.winnerSound = g_8c525cd8.winSound;
    }

    fn_8c0ae7a0(&postgameMenu, 1);
}

