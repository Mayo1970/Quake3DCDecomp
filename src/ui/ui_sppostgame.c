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
extern cgs_t cgs;
extern clientStatic_t cls;
extern int *cgsCgByClientNum[];
extern struct { qhandle_t podium; qhandle_t medals[6]; } cgsPodiumMedia;
extern sfxHandle_t cgsYouWinSound;
extern int postgameAction;
extern postgameMenuInfo_t postgameMenuInfo;
extern int displayCenterX;
extern int displayCenterY;
extern int centerFadeTime;
extern int uiGameType;
extern int dp_realtime;
extern qhandle_t uiShader_white;
extern menu_t *menuStack[];
extern sfxHandle_t uiSound_move;
extern playerInfo_t scenePlayer1;
extern playerInfo_t scenePlayer2;
extern playerInfo_t scenePlayer3;
extern refdef_t sceneRefdef;
extern font_t fontProp_59x44;
extern font_t fontProp_80x80;
extern font_t fontProp_60x60;
extern font_t fontFixed_300x300;

void Com_Memcpy(void *dest, const void *src, int count);
void *memset(void *dest, int c, unsigned long count);
int atoi(const char *s);
int sprintf(char *s, const char *format, ...);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
void AnglesToAxis(const vec3_t angles, vec3_t axis[3]);
int GetConfigString(int index, char *buffer, int bufsize);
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
void DC_PlayCDTrack(int track);
void RE_ClearScene(void);
void RE_AddRefEntityToScene(refEntity_t *ent);
void RE_AddDynamicLightToScene(const vec3_t org, float intensity, float r, float g, float b);
void RE_RenderScene(refdef_t *fd);
void S_StartLocalSound(sfxHandle_t sfx, int channel);
void UI2_DrawString(int x, int y, font_t *font, int color, int style, const char *str);
void UI2_DrawPic(int x, int y, int w, int h, int color, qhandle_t shader);
void UI2_DrawPicGradientH(int x, int y, int w, int h, int color1, int color2, qhandle_t shader);
void UI2_DrawPicGradientV(int x, int y, int w, int h, int color1, int color2, qhandle_t shader);
void UI2_PushMenu(menu_t *menu, int flags);
void UI2_PopMenu(int a, int b);
void Pause_OpenGameOver(void);
int CL_IsLocalServer(void);
void Fade_Start(int a, void (*func)(void), int b);
void Fade_ComError(void);
void ListMenu_Pop(void);
void DC_SetDisplayCenter(int x, int y);
void ListMenu_Push(int a);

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

    Com_Memcpy(&sceneRefdef, &g_client->refdef, sizeof(refdef_t));
    sceneRefdef.rdflags = RDF_NOWORLDMODEL;
    postgameMenuInfo.podium.hModel = cgsPodiumMedia.podium;

    AngleVectors(g_client->refdefViewAngles, dir, NULL, NULL);
    VectorMA(g_client->refdef.vieworg, 80, dir, postgameMenuInfo.podium.origin);
    postgameMenuInfo.podium.origin[2] -= 70;

    angles[0] = 0;
    angles[1] = g_client->refdefViewAngles[1] + 180;
    angles[2] = 0;
    AnglesToAxis(angles, postgameMenuInfo.podium.axis);

    zero[0] = 0;
    zero[1] = 0;
    zero[2] = 0;

    memset(&scenePlayer1, 0, sizeof(playerInfo_t));
    memset(&scenePlayer2, 0, sizeof(playerInfo_t));
    memset(&scenePlayer3, 0, sizeof(playerInfo_t));

    GetConfigString(CS_PLAYERS + postgameMenuInfo.clientNums[0], info, 1024);
    Q_strncpyz(postgameMenuInfo.placeNames[0], Info_ValueForKey(info, "n"), 32);
    UI_PlayerInfo_SetModel(&scenePlayer1, Info_ValueForKey(info, "model"));
    UI_PlayerInfo_SetInfo(&scenePlayer1, 22, 11, angles, zero, 2, 0);
    UI_PlayerInfo_SetInfo(&scenePlayer1, 22, 11, NULL, NULL, 2, 0);
    AngleVectors(angles, forward, right, up);
    VectorMA(postgameMenuInfo.podium.origin, firstOffset[0], forward, scenePlayer1.origin);
    VectorMA(scenePlayer1.origin, firstOffset[1], right, scenePlayer1.origin);
    VectorMA(scenePlayer1.origin, firstOffset[2], up, scenePlayer1.origin);

    GetConfigString(CS_PLAYERS + postgameMenuInfo.clientNums[1], info, 1024);
    Q_strncpyz(postgameMenuInfo.placeNames[1], Info_ValueForKey(info, "n"), 32);
    UI_PlayerInfo_SetModel(&scenePlayer2, Info_ValueForKey(info, "model"));
    UI_PlayerInfo_SetInfo(&scenePlayer2, 22, 11, angles, zero, 2, 0);
    UI_PlayerInfo_SetInfo(&scenePlayer2, 22, 11, NULL, NULL, 2, 0);
    AngleVectors(angles, forward, right, up);
    VectorMA(postgameMenuInfo.podium.origin, secondOffset[0], forward, scenePlayer2.origin);
    VectorMA(scenePlayer2.origin, secondOffset[1], right, scenePlayer2.origin);
    VectorMA(scenePlayer2.origin, secondOffset[2], up, scenePlayer2.origin);

    if (postgameMenuInfo.ranks[2]) {
        GetConfigString(CS_PLAYERS + postgameMenuInfo.clientNums[2], info, 1024);
        Q_strncpyz(postgameMenuInfo.placeNames[2], Info_ValueForKey(info, "n"), 32);
        UI_PlayerInfo_SetModel(&scenePlayer3, Info_ValueForKey(info, "model"));
        UI_PlayerInfo_SetInfo(&scenePlayer3, 22, 11, angles, zero, 2, 0);
        UI_PlayerInfo_SetInfo(&scenePlayer3, 22, 11, NULL, NULL, 2, 0);
        AngleVectors(angles, forward, right, up);
        VectorMA(postgameMenuInfo.podium.origin, thirdOffset[0], forward, scenePlayer3.origin);
    VectorMA(scenePlayer3.origin, thirdOffset[1], right, scenePlayer3.origin);
    VectorMA(scenePlayer3.origin, thirdOffset[2], up, scenePlayer3.origin);
    } else {
        postgameMenuInfo.placeNames[2][0] = 0;
    }

    scenePlayer1.active = 1;
    scenePlayer2.active = 1;
    scenePlayer3.active = 1;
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

    ps = cgsCgByClientNum[cls.ps->clientNum];
    state = ps[9];
    if (!state) {
        if (postgameMenuInfo.starttime) {
            UI2_PopMenu(1, -1);
        }
        return;
    }
    if (state == 1) {
        return;
    }
    if (state == 2 && !postgameMenuInfo.starttime) {
        postgameMenuInfo.starttime = cls.realtime;
        if (postgameMenuInfo.winnerSound == cgsYouWinSound) {
            DC_PlayCDTrack(15);
            goto draw;
        }
        DC_PlayCDTrack(16);
    }

draw:
    sceneRefdef.time = cls.realtime;
    RE_ClearScene();
    RE_AddRefEntityToScene(&postgameMenuInfo.podium);
    dp_realtime = cls.realtime * 0.7f;
    UI_DrawPlayer(&scenePlayer1);
    UI_DrawPlayer(&scenePlayer2);
    UI_DrawPlayer(&scenePlayer3);
    RE_AddDynamicLightToScene(sceneRefdef.vieworg, 500, 1, 1, 1);
    RE_RenderScene(&sceneRefdef);

    UI2_DrawString(320, 360, &fontProp_80x80, 0xff7700ff, 0x619, postgameMenuInfo.placeNames[0]);
    UI2_DrawString(60, 415, &fontProp_80x80, 0xa0a0a0ff, 0x203, postgameMenuInfo.placeNames[1]);
    if ((long)postgameMenuInfo.placeNames[2]) {
        UI2_DrawString(580, 420, &fontProp_80x80, 0xa0a0a0ff, 0x205, postgameMenuInfo.placeNames[2]);
    }

    t = cls.realtime - postgameMenuInfo.starttime - 1000;
    if (t > 0 && postgameMenuInfo.winnerSound) {
        S_StartLocalSound(postgameMenuInfo.winnerSound, 0);
        postgameMenuInfo.winnerSound = 0;
    }

    timer = (cls.realtime - postgameMenuInfo.starttime - 5000) * 0.0005f;
    if (timer < 0) {
        return;
    }

    for (n = 0; n < postgameMenuInfo.numAwards; n++) {
        t = timer - n;
        if (t <= 0) {
            break;
        }
        t *= 2;
        if (t > 1) {
            t = 1;
        }

        if (postgameMenuInfo.awardSounds[n]) {
            S_StartLocalSound(postgameMenuInfo.awardSounds[n], 0);
            postgameMenuInfo.awardSounds[n] = 0;
        }

        medal = postgameMenuInfo.awardsEarned[n];

        /* Inferred: a dead block keeps the register order of n and buf. */
        if (0) { }
        x = medalLocations[medal];
        UI2_DrawPic(x, 90, 48, 48, (int)(t * 255) | 0xcccccc00, cgsPodiumMedia.medals[medal]);

        amount = postgameMenuInfo.awardsLevels[n];
        if (medal == 0) {
            sprintf(buf, "%d%%", amount);
        } else {
            sprintf(buf, "%d", amount);
        }

        color = (int)(t * 255) | 0xa0a0a000;
        if (t < 1) {
            UI2_DrawString(320, 180, &fontProp_80x80, color, 9, ui_medalNames[medal]);
        }
        UI2_DrawString(x + 24, 146, &fontProp_59x44, color, 9, buf);
    }
}

static int UI_SPPostgameMenu_MenuKey(int down, int key)
{
    (void)down;
    if (key) {
        Pause_OpenGameOver();
    }
    return 0;
}

static void UI_SPPostgameMenu_Frame(void)
{
    int action;

    action = postgameAction;
    postgameAction = 0;
    switch (action) {
    case 1:
        Fade_Start(3, Fade_ComError, 0);
        break;
    case 2:
        if (CL_IsLocalServer()) {
            Cbuf_AddText("map_restart\n");
        }
        break;
    case 3:
        uiGameType = 0;
        Fade_Start(3, Fade_ComError, 0);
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

    memset(&postgameMenuInfo, 0, sizeof(postgameMenuInfo));
    postgameAction = 0;
    playerGameRank = 4;

    postgameMenuInfo.numClients = atoi(Cmd_Argv(1));
    postgameMenuInfo.playerClientNum = atoi(Cmd_Argv(2));

    for (n = 0; n < 6; n++) {
        awardValues[n] = atoi(Cmd_Argv(n + 3));
    }

    for (n = 0; n < postgameMenuInfo.numClients; n++) {
        postgameMenuInfo.clientNums[n] = atoi(Cmd_Argv(n * 3 + 9));
        postgameMenuInfo.ranks[n] = atoi(Cmd_Argv(n * 3 + 10));
        postgameMenuInfo.scores[n] = atoi(Cmd_Argv(n * 3 + 11));

        if (postgameMenuInfo.clientNums[n] == postgameMenuInfo.playerClientNum) {
            playerGameRank = (postgameMenuInfo.ranks[n] & ~RANK_TIED_FLAG) + 1;
        }
    }

    GetConfigString(CS_SERVERINFO, info, sizeof(info));
    Q_strncpyz(map, Info_ValueForKey(info, "mapname"), sizeof(map));
    arena = G_GetArenaInfoByMap(map);
    if (!arena) {
        return;
    }
    postgameMenuInfo.level = atoi(Info_ValueForKey(arena, "num"));

    UI_SetBestScore(postgameMenuInfo.level, playerGameRank);

    if (awardValues[2]) {
        UI_LogAwardData(2, awardValues[2]);
        postgameMenuInfo.awardsEarned[postgameMenuInfo.numAwards] = 2;
        postgameMenuInfo.awardsLevels[postgameMenuInfo.numAwards] = awardValues[2];
        postgameMenuInfo.awardSounds[postgameMenuInfo.numAwards] = cgs.excellentSound;
        postgameMenuInfo.numAwards++;
    }

    if (awardValues[1]) {
        UI_LogAwardData(1, awardValues[1]);
        postgameMenuInfo.awardsEarned[postgameMenuInfo.numAwards] = 1;
        postgameMenuInfo.awardsLevels[postgameMenuInfo.numAwards] = awardValues[1];
        postgameMenuInfo.awardSounds[postgameMenuInfo.numAwards] = cgs.impressiveSound;
        postgameMenuInfo.numAwards++;
    }

    oldFrags = UI_GetAwardLevel(4) / 100;
    UI_LogAwardData(4, awardValues[4]);
    newFrags = UI_GetAwardLevel(4) / 100;
    if (newFrags > oldFrags) {
        postgameMenuInfo.awardsEarned[postgameMenuInfo.numAwards] = 4;
        postgameMenuInfo.awardsLevels[postgameMenuInfo.numAwards] = newFrags * 100;
        postgameMenuInfo.awardSounds[postgameMenuInfo.numAwards] = cgs.fragsSound;
        postgameMenuInfo.numAwards++;
    }

    if (awardValues[0] >= 50) {
        UI_LogAwardData(0, 1);
        postgameMenuInfo.awardsEarned[postgameMenuInfo.numAwards] = 0;
        postgameMenuInfo.awardsLevels[postgameMenuInfo.numAwards] = awardValues[0];
        postgameMenuInfo.awardSounds[postgameMenuInfo.numAwards] = cgs.accuracySound;
        postgameMenuInfo.numAwards++;
    }

    if (awardValues[3]) {
        UI_LogAwardData(3, awardValues[3]);
        postgameMenuInfo.awardsEarned[postgameMenuInfo.numAwards] = 3;
        postgameMenuInfo.awardsLevels[postgameMenuInfo.numAwards] = awardValues[3];
        postgameMenuInfo.awardSounds[postgameMenuInfo.numAwards] = cgs.gauntletSound;
        postgameMenuInfo.numAwards++;
    }

    if (awardValues[5]) {
        UI_LogAwardData(5, 1);
        postgameMenuInfo.awardsEarned[postgameMenuInfo.numAwards] = 5;
        postgameMenuInfo.awardsLevels[postgameMenuInfo.numAwards] = 1;
        postgameMenuInfo.awardSounds[postgameMenuInfo.numAwards] = cgs.perfectSound;
        postgameMenuInfo.numAwards++;
    }

    UI_SPPostgameMenu_Init();

    if (playerGameRank == 1) {
        postgameMenuInfo.winnerSound = cgs.youWinSound;
    } else {
        postgameMenuInfo.winnerSound = scenePlayer1.winSound;
    }

    UI2_PushMenu(&postgameMenu, 1);
}

