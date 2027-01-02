/* cg_draw.c; the DC HUD, reordered and rewritten for split screen. */
#define NULL ((void *)0)
#define MAX_SPLIT 4
#define CS_PLAYERS 544
#define TEAM_RED 1
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorMA(v, s, b, o) ((o)[0] = (v)[0] + (b)[0] * (s), (o)[1] = (v)[1] + (b)[1] * (s), (o)[2] = (v)[2] + (b)[2] * (s))
#define random() (1.0f * rand() / 32767)
#define crandom() (2.0f * random() - 1)

typedef int qboolean;
typedef int qhandle_t;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    char pad0[32];
    int integer;
} cvar_t;

typedef struct {
    int allsolid;
    int startsolid;
    float fraction;
    vec3_t endpos;
    char plane[20];
    int surfaceFlags;
    int contents;
    int entityNum;
} trace_t;

typedef struct {
    int reType;
    int renderfx;
    qhandle_t hModel;
    vec3_t lightingOrigin;
    float shadowPlane;
    vec3_t axis[3];
    qboolean nonNormalizedAxes;
    vec3_t origin;
    int frame;
    vec3_t oldorigin;
    int oldframe;
    float backlerp;
    int skinNum;
    qhandle_t customSkin;
    qhandle_t customShader;
    unsigned char shaderRGBA[4];
    float shaderTexCoord[2];
    float shaderTime;
    float radius;
    float rotation;
} refEntity_t;

typedef struct {
    int x, y, width, height;
    float fov_x, fov_y;
    vec3_t vieworg;
    vec3_t viewaxis[3];
    int time;
    int rdflags;
    char areamask[32];
    char text[8][32];
} refdef_t;

typedef struct {
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    char pad0[44 - 16];
    int weaponTime;
    char pad0b[140 - 48];
    int clientNum;
    int weapon;
    int weaponstate;
    char pad1[184 - 152];
    int stats[16];
    int persistant[16];
    int powerups[16];
    int ammo[16];
    char pad2[28];
} playerState_t;

typedef struct {
    int snapFlags;
    int ping;
    int serverTime;
    unsigned char areamask[32];
    playerState_t ps;
} snapshot_t;

typedef struct {
    char pad0[8];
    float scaleX;
    float scaleY;
    char pad1[20];
    int height;
} font_t;

typedef struct {
    char pad0[188];
    int powerups;
    int weapon;
    char pad1[664 - 196];
} centity_t;

typedef struct cg_s {
    char pad0[12];
    int localNum;
    cvar_t *drawCrosshair;
    char pad1[4];
    cvar_t *cvar24;
    cvar_t *cvar28;
    char pad2[16];
    snapshot_t *snap;
    char pad3[0x19c30 - 52];
    int time;
    char pad4[0x19c44 - 0x19c34];
    qboolean renderingThirdPerson;
    char pad5[4];
    playerState_t predictedPlayerState;
    char pad7[0x1a130 - 0x19c4c - sizeof(playerState_t)];
    refdef_t refdef;
    char pad8[0x1a6cc - 0x1a130 - sizeof(refdef_t)];
    int centerPrintTime;
    font_t *centerPrintFont;
    int centerPrintY;
    char centerPrint[64];
    int centerPrintLines;
    int centerPrintFlags;
    int centerPrintColor;
    int centerPrintColor2;
    int lowAmmoWarning;
    char pad9[4];
    int crosshairClientNum;
    int crosshairClientTime;
    char pad10[8];
    int attackerTime;
    int rewardTime;
    int rewardCount;
    qhandle_t rewardShader;
    int rewardSound;
    int warmup;
    int warmupCount;
    char pad11[4];
    int itemPickup;
    int itemPickupTime;
    int itemPickupBlendTime;
    char pad12[0x1a778 - 0x1a76c];
    float damageTime;
    float damageX;
    char pad13[0x1a78c - 0x1a780];
    float headEndPitch;
    float headEndYaw;
    int headEndTime;
    float headStartPitch;
    float headStartYaw;
    int headStartTime;
} cg_t;

typedef struct {
    qboolean infoValid;
    char name[64];
    int team;
    char pad0[256 - 72];
    vec3_t headOffset;
    char pad1[276 - 268];
    qhandle_t modelIcon;
    int rewardSound;
    char pad2[300 - 284];
    qhandle_t headModel;
    qhandle_t headSkin;
    char pad3[868 - 308];
} clientInfo_t;

typedef struct {
    char pad0[4];
    int gametype;
    char pad1[20];
    int maxclients;
    char pad2[96 - 32];
    int voteTime;
    int voteYes;
    int voteNo;
    qboolean voteModified;
    char voteString[256];
    char pad1b[4];
    int scores1;
    int scores2;
    char pad1c[0x1984 - 380];
    clientInfo_t clientinfo[MAX_SPLIT];
    char pad3[0x32b4 - 0x1984 - MAX_SPLIT * 868];
    cg_t *localcg[MAX_SPLIT];
    char pad4[8];
    qhandle_t armorModel;
    qhandle_t armorIcon;
    char pad4a[0x33e4 - 0x32d4];
    qhandle_t statusShader;
    char pad4c[4];
    qhandle_t redFlagShader;
    qhandle_t blueFlagShader;
    char pad4b[0x34a8 - 0x33f4];
    int voteSound;
    char pad5[0x3514 - 0x34ac];
    int count3Sound;
    int count2Sound;
    int count1Sound;
} cgs_t;

typedef struct {
    int flags;
    char pad0[0x8c8 - 4];
    int localServer;
    int demoPlayback;
    char pad1[0x9e77c - 0x8d0];
    int localNums[MAX_SPLIT];
    int numLocal;
} clientStatic_t;

extern cg_t *g_client;
extern cgs_t cgs;
extern clientStatic_t cls;
extern centity_t cg_entities[];
extern int numLocalViews;
extern font_t fontFixed_120x140;
extern font_t fontFixed_100x100;
extern font_t fontFixed_150x150;
extern vec3_t vec3_origin;
extern qhandle_t cgsRedFlagModel;
extern qhandle_t cgsBlueFlagModel;

int DC_VmuDrawLcd(int local, int a, int b, int sound);
void Q_strncpyz(char *dest, const char *src, int destsize);
void CG_Trace(trace_t *result, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int skipNumber, int mask);
int CM_PointContents(const vec3_t p, int model);
void *memset(void *s, int c, unsigned long n);
void AnglesToAxis(const vec3_t angles, vec3_t axis[3]);
void AxisClear(vec3_t axis[3]);
void RE_ClearScene(void);
void RE_AddRefEntityToScene(const refEntity_t *re);
void RE_AddDynamicLightToScene(const vec3_t org, float intensity, float r, float g, float b);
void RE_RenderScene(const refdef_t *fd);
void R_ModelBounds(qhandle_t model, vec3_t mins, vec3_t maxs);
double sin(double x);
int rand(void);
void _builtin_fsca(long angle, float *sinv, float *cosv);
const char *CG_ConfigString(int index);
char *Info_ValueForKey(const char *s, const char *key);
void UI2_CopyVisibleChars(const char *src, int size, int flags, char *dest);
void UI2_DrawPicGradientV(int x, int y, int w, int h, int color, int color2, qhandle_t shader);
void UI2_DrawString(int x, int y, void *font, int color, int flags, const char *str);

void CG_DrawVmuImage(int clientNum, int sound)
{
    int i, num;

    if (!cgs.localcg[clientNum]) {
        return;
    }
    if (!sound) {
        sound = cgs.clientinfo[clientNum].rewardSound;
    }
    num = cgs.localcg[clientNum]->localNum;
    for (i = 0; i < MAX_SPLIT; i++) {
        if (cls.localNums[i] == num) {
            DC_VmuDrawLcd(i, 0, 0, sound);
        }
    }
}

void CG_CenterPrint(const char *str)
{
    char *s;

    if (numLocalViews > 1) {
        return;
    }
    Q_strncpyz(g_client->centerPrint, str, sizeof(g_client->centerPrint));
    g_client->centerPrintTime = g_client->time + 3000;
    g_client->centerPrintY = 120;
    g_client->centerPrintFont = &fontFixed_120x140;
    g_client->centerPrintLines = 1;
    g_client->centerPrintFlags = 0;
    g_client->centerPrintColor = 0xa0a0a0ff;
    g_client->centerPrintColor2 = 0xa0a0a000;
    s = g_client->centerPrint;
    while (*s) {
        if (*s == '\n') {
            g_client->centerPrintLines++;
        }
        s++;
    }
}

void CG_ScanForCrosshairEntity(void)
{
    trace_t trace;
    vec3_t start, end;
    int content;

    VectorCopy(g_client->refdef.vieworg, start);
    VectorMA(start, 8192, g_client->refdef.viewaxis[0], end);
    CG_Trace(&trace, start, vec3_origin, vec3_origin, end, g_client->snap->ps.clientNum, 0x2000001);
    if (trace.entityNum >= MAX_SPLIT) {
        return;
    }
    content = CM_PointContents(trace.endpos, 0);
    if (content & 64) {
        return;
    }
    if (cg_entities[trace.entityNum].powerups & 16) {
        return;
    }
    g_client->crosshairClientNum = trace.entityNum;
    g_client->crosshairClientTime = g_client->time + 1000;
}

void CG_Draw3DModel(int x, int y, int w, int h, qhandle_t model, qhandle_t skin, vec3_t origin, vec3_t angles)
{
    refdef_t refdef;
    refEntity_t ent;

    memset(&refdef, 0, sizeof(refdef));
    memset(&ent, 0, sizeof(ent));
    AnglesToAxis(angles, ent.axis);
    VectorCopy(origin, ent.origin);
    ent.hModel = model;
    ent.customSkin = skin;
    ent.renderfx = 64;
    refdef.rdflags = 1;
    AxisClear(refdef.viewaxis);
    refdef.fov_x = 30;
    refdef.fov_y = 30;
    refdef.x = x;
    refdef.y = y;
    refdef.width = w;
    refdef.height = h;
    refdef.time = g_client->time;
    RE_ClearScene();
    RE_AddRefEntityToScene(&ent);
    RE_AddDynamicLightToScene(vec3_origin, 500, 1, 1, 1);
    RE_RenderScene(&refdef);
}

void CG_DrawHead(int x, int y, int w, int h, int clientNum, vec3_t headAngles)
{
    clientInfo_t *ci;
    vec3_t origin;
    vec3_t mins, maxs;

    ci = &cgs.clientinfo[clientNum];
    if (!ci->infoValid) {
        return;
    }
    R_ModelBounds(ci->headModel, mins, maxs);
    origin[0] = (maxs[2] - mins[2]) * (0.7 / 0.268);
    origin[1] = 0.5 * (mins[1] + maxs[1]);
    origin[2] = -0.5 * (mins[2] + maxs[2]);
    VectorAdd(origin, ci->headOffset, origin);
    CG_Draw3DModel(x, y, w, h, ci->headModel, ci->headSkin, origin, headAngles);
}

void CG_DrawFlagModel(int x, int y, int w, int h, int team)
{
    qhandle_t cm;
    vec3_t origin, angles;
    vec3_t mins, maxs;

    cm = team == TEAM_RED ? cgsRedFlagModel : cgsBlueFlagModel;
    R_ModelBounds(cm, mins, maxs);
    origin[0] = (maxs[2] - mins[2]) * (0.7 / 0.268);
    origin[1] = 0.5 * (mins[1] + maxs[1]);
    origin[2] = -0.5 * (mins[2] + maxs[2]);
    angles[0] = angles[2] = 0;
    angles[1] = 60 * sin(1.0f * g_client->time / 2000);
    CG_Draw3DModel(x, y, w, h, cm, 0, origin, angles);
}

void CG_DrawStatusBarHead(int x, int y)
{
    vec3_t angles;
    float size, stretch;
    float frac;
    float s, c;

    VectorClear(angles);
    if (g_client->damageTime && g_client->time - g_client->damageTime < 500) {
        frac = (g_client->time - g_client->damageTime) / 500;
        size = 75 * (1.5 - frac * 0.5);
        stretch = size - 75;
        x -= stretch * 0.5 + g_client->damageX * stretch * 0.5;
        g_client->headStartYaw = 180 + g_client->damageX * 45;
        _builtin_fsca((long)(crandom() * 32767), &s, &c);
        g_client->headEndYaw = 180 + 20 * c;
        g_client->headEndPitch = 5 * s;
        g_client->headStartTime = g_client->time;
        g_client->headEndTime = g_client->time + 100 + random() * 2000;
    } else {
        if (g_client->time >= g_client->headEndTime) {
            g_client->headStartYaw = g_client->headEndYaw;
            g_client->headStartPitch = g_client->headEndPitch;
            g_client->headStartTime = g_client->headEndTime;
            g_client->headEndTime = g_client->time + 100 + random() * 2000;
            _builtin_fsca((long)(crandom() * 32767), &s, &c);
            g_client->headEndYaw = 180 + 20 * c;
            g_client->headEndPitch = 5 * s;
        }
        size = 75;
    }
    if (g_client->headStartTime > g_client->time) {
        g_client->headStartTime = g_client->time;
    }
    frac = (g_client->time - g_client->headStartTime) / (float)(g_client->headEndTime - g_client->headStartTime);
    frac = frac * frac * (3 - 2 * frac);
    angles[1] = g_client->headStartYaw + (g_client->headEndYaw - g_client->headStartYaw) * frac;
    angles[0] = g_client->headStartPitch + (g_client->headEndPitch - g_client->headStartPitch) * frac;
    CG_DrawHead(x, y - size, size, size, g_client->snap->ps.clientNum, angles);
}

void CG_DrawPlayerIconAndName(int x, int y, int clientNum, float alpha)
{
    clientInfo_t *ci;
    const char *s;
    char name[32];
    int color, color2;

    ci = &cgs.clientinfo[clientNum];
    if (!ci->infoValid) {
        return;
    }
    s = CG_ConfigString(CS_PLAYERS + clientNum);
    UI2_CopyVisibleChars(Info_ValueForKey(s, "n"), 32, 11, name);
    color = (int)(alpha * 255) | 0xffffff00;
    /* This dead block is inferred; the match needs it. */
    if (0) {
        color = color | 0xffffff00;
    }
    color2 = (int)(alpha * 255) | 0xa0a0a000;
    if (x < 320) {
        UI2_DrawPicGradientV(x, y, 52, 52, color, 0xffffff00, ci->modelIcon);
        UI2_DrawString(x, y + 52, &fontFixed_100x100, color2, 515, name);
    } else {
        UI2_DrawPicGradientV(x - 52, y, 52, 52, color, 0xffffff00, ci->modelIcon);
        UI2_DrawString(x, y + 52, &fontFixed_100x100, color2, 517, name);
    }
}

void CG_DrawAttacker(void)
{
    int clientNum;
    float alpha;

    if (!g_client->attackerTime) {
        return;
    }
    if (g_client->predictedPlayerState.stats[0] <= 0) {
        return;
    }
    clientNum = g_client->predictedPlayerState.persistant[7];
    if (clientNum < 0 || clientNum >= MAX_SPLIT || clientNum == g_client->snap->ps.clientNum) {
        return;
    }
    if (g_client->time <= g_client->attackerTime) {
        alpha = 1.0;
    } else {
        alpha = 1.0 - (g_client->time - g_client->attackerTime) * 0.0025;
        if (alpha <= 0) {
            g_client->attackerTime = 0;
            return;
        }
    }
    CG_DrawPlayerIconAndName(620, 40, clientNum, alpha);
}

void CG_DrawCrosshairNames(void)
{
    float alpha;

    if (!g_client->drawCrosshair->integer) {
        return;
    }
    if (g_client->renderingThirdPerson) {
        return;
    }
    CG_ScanForCrosshairEntity();
    if (!g_client->crosshairClientTime) {
        return;
    }
    if (g_client->time <= g_client->crosshairClientTime) {
        alpha = 1.0;
    } else {
        alpha = 1.0 - (g_client->time - g_client->crosshairClientTime) * 0.0025;
        if (alpha <= 0) {
            g_client->crosshairClientTime = 0;
            return;
        }
    }
    CG_DrawPlayerIconAndName(20, 40, g_client->crosshairClientNum, alpha);
}

void UI2_DrawPicNoClip(int x, int y, int w, int h, int color, qhandle_t shader);
char *va(const char *format, ...);

void CG_DrawReward(void)
{
    float alpha;
    int y, color;
    int i, x;

    if (!g_client->rewardTime) {
        return;
    }
    if (g_client->time <= g_client->rewardTime) {
        alpha = 1.0;
    } else {
        alpha = 1.0 - (g_client->time - g_client->rewardTime) * 0.0025;
        if (alpha <= 0) {
            g_client->rewardTime = 0;
            CG_DrawVmuImage(g_client->snap->ps.clientNum, 0);
            return;
        }
    }
    y = alpha * 80;
    color = (int)(alpha * 160) | 0xffffff00;
    if (g_client->rewardCount < 5) {
        x = 320 - g_client->rewardCount * 48 / 2;
        for (i = 0; i < g_client->rewardCount; i++) {
            UI2_DrawPicNoClip(x, y, 48, 48, color, g_client->rewardShader);
            x += 48;
        }
    } else {
        UI2_DrawPicNoClip(296, y, 48, 48, color, g_client->rewardShader);
        UI2_DrawString(359, y + 15, &fontFixed_100x100, color, 3, "X");
        UI2_DrawString(379, y + 10, &fontFixed_150x150, color, 3, va("%d", g_client->rewardCount));
    }
    if (g_client->rewardSound) {
        CG_DrawVmuImage(g_client->snap->ps.clientNum, g_client->rewardSound);
        g_client->rewardSound = 0;
    }
}

int UI2_LerpColor(int color2, int color, float frac);
void Com_Memcpy(void *dest, const void *src, int count);

void CG_DrawCenterString(void)
{
    char linebuffer[128];
    font_t local;
    char *start;
    char *s;
    unsigned int l;
    int color;
    float y;
    float height;
    float spacing;
    font_t *font;
    float frac;
    char c;

    if (g_client->centerPrintTime <= g_client->time) {
        return;
    }
    frac = (g_client->centerPrintTime - g_client->time) * 0.0025;
    if (frac < 0) {
        frac = 0;
    } else if (frac > 1) {
        frac = 1;
    }
    color = UI2_LerpColor(g_client->centerPrintColor2, g_client->centerPrintColor, frac);
    height = g_client->centerPrintFont->scaleY * g_client->centerPrintFont->height;
    spacing = height * 0.2f;
    y = g_client->centerPrintY;
    if (g_client->centerPrintFlags & 1) {
        font = &local;
        Com_Memcpy(font, g_client->centerPrintFont, sizeof(local));
        frac += 0.25;
        font->scaleX *= frac;
        font->scaleY *= frac;
        y += 0.5f * ((1 - frac) * height);
    } else {
        font = g_client->centerPrintFont;
    }
    start = g_client->centerPrint;
    frac = height + spacing;
    while (1) {
        s = start;
        for (l = 0;; l++, s++) {
            c = *s;
            if (!c || c == '\n') {
                break;
            }
        }
        if (!l) {
            break;
        }
        if (l > 127) {
            l = 127;
        }
        UI2_CopyVisibleChars(start, l + 1, 31, linebuffer);
        UI2_DrawString(320, y, font, color, 521, linebuffer);
        if (!c) {
            return;
        }
        start = s + 1;
        y += frac;
    }
}

extern qhandle_t cgsCrosshairShader[];

void CG_DrawCrosshair(void)
{
    float w, h;
    float f;

    if (g_client->drawCrosshair->integer && !g_client->renderingThirdPerson) {
        f = 32;
        w = f;
        h = f;
        f = g_client->time - g_client->itemPickupBlendTime;
        if (f < 200) {
            f = 1 + f * 0.005;
            w *= f;
            h *= f;
        }
        UI2_DrawPicNoClip(g_client->refdef.x + 0.5 * (g_client->refdef.width - w),
            g_client->refdef.y + 0.5 * (g_client->refdef.height - h), w, h, -1,
            cgsCrosshairShader[g_client->drawCrosshair->integer - 1]);
    }
}


int CG_DrawScoreboard(void);
void Con_DrawNotify(void);

void CG_DrawIntermission(void)
{
    if (cgs.gametype == 2) {
        return;
    }
    CG_DrawScoreboard();
    if (g_client->cvar28->integer && numLocalViews == 1) {
        Con_DrawNotify();
    }
}

extern font_t fontProp_80x80;
extern font_t fontProp_80x150;
extern font_t fontBigGlow_80x120;
extern font_t fontProp_81x60;
extern font_t fontProp_200x200;
extern font_t fontBigGlow_160x160;
extern font_t fontFixed_120x120;
extern font_t fontProp_121x90;
extern font_t fontProp_59x44;
extern font_t fontProp_108x80;
extern int clsDemoPlayback;
extern qhandle_t uiShader_white;
typedef struct { qhandle_t x; } one_t;

void S_StartLocalSound(int sfx, int channel);
int sprintf(char *s, const char *format, ...);
void UI2_DrawPicGradientH(int x, int y, int w, int h, int color, int color2, qhandle_t shader);

void CG_DrawWarmupPlayers(void)
{
    int i;
    clientInfo_t *ci1, *ci2;

    if (g_client->warmup < 0) {
        UI2_DrawString(320, 40, &fontProp_80x80, 0xff7700ff, 25, "WAITING FOR PLAYERS");
        g_client->warmupCount = 0;
        return;
    }
    ci1 = NULL;
    ci2 = NULL;
    for (i = 0; i < cgs.maxclients; i++) {
        if (cgs.clientinfo[i].infoValid && cgs.clientinfo[i].team == 0) {
            if (!ci1) {
                ci1 = &cgs.clientinfo[i];
            } else {
                ci2 = &cgs.clientinfo[i];
                break;
            }
        }
    }
    if (ci1 && ci2) {
        UI2_DrawString(270, 40, &fontProp_80x150, 0xd0d0d0ff, 517, ci1->name);
        UI2_DrawString(320, 42, &fontBigGlow_80x120, 0xff7700ff, 24, "VS");
        UI2_DrawString(370, 40, &fontProp_80x150, 0xd0d0d0ff, 515, ci2->name);
    }
}

void CG_DrawWarmup(void)
{
    int sec;

    sec = g_client->warmup;
    if (sec <= 0) {
        return;
    }
    sec = (sec - g_client->time) / 1000;
    if (sec < 0) {
        sec = 0;
    }
    UI2_DrawString(320, 94, &fontProp_81x60, 0xd0d000ff, 9, "STARTS IN:");
    if (sec == g_client->warmupCount) {
        return;
    }
    g_client->warmupCount = sec;
    switch (sec) {
    case 0:
        S_StartLocalSound(cgs.count1Sound, 7);
        break;
    case 1:
        S_StartLocalSound(cgs.count2Sound, 7);
        break;
    case 2:
        S_StartLocalSound(cgs.count3Sound, 7);
        break;
    }
    sprintf(g_client->centerPrint, "%d", sec + 1);
    g_client->centerPrintTime = g_client->time + 1000;
    g_client->centerPrintY = 128;
    g_client->centerPrintFont = &fontProp_200x200;
    g_client->centerPrintLines = 1;
    if (sec <= 2) {
        g_client->centerPrintFlags = 1;
        g_client->centerPrintColor = 0xffff00ff;
        g_client->centerPrintColor2 = 0xff000000;
    } else {
        g_client->centerPrintFlags = 0;
        g_client->centerPrintColor = 0xffff0040;
        g_client->centerPrintColor2 = 0xffff0040;
    }
}


void CG_DrawStatusMessages(void)
{
    int black;
    int sec;
    int color;
    const char *s;

    if (clsDemoPlayback) {
        UI2_DrawString(320, 40, &fontBigGlow_160x160, 0x8888ffff, 24, "DEMO MODE");
        CG_DrawCrosshairNames();
        CG_DrawAttacker();
        return;
    }
    if (cgs.voteTime) {
        if (cgs.voteModified) {
            cgs.voteModified = 0;
            S_StartLocalSound(cgs.voteSound, 6);
        }
        sec = (30000 - (g_client->time - cgs.voteTime)) / 1000;
        if (sec < 0) {
            sec = 0;
        }
        UI2_DrawString(320, 40, &fontFixed_120x120, 0xff7700ff, 25, va("VOTE: %d", sec));
        UI2_DrawString(320, 60, &fontFixed_120x120, 0xa0a0a0ff, 9, cgs.voteString);
        UI2_DrawString(320, 80, &fontFixed_120x120, 0xa0a0a0ff, 9, va("NO:%d YES:%d", cgs.voteNo, cgs.voteYes));
    }
    black = 255;
    if (g_client->snap->ps.persistant[3] == 3) {
        UI2_DrawPicGradientH(0, 394, 320, 46, 0, -1, uiShader_white);
        UI2_DrawPicGradientH(320, 394, 320, 46, -1, 0, uiShader_white);
        UI2_DrawString(320, 398, &fontProp_121x90, black, 8, "SPECTATOR");
        s = cgs.gametype == 1 ? "WAITING TO PLAY" : "PRESS START TO PLAY";
        UI2_DrawString(320, 426, &fontProp_59x44, black, 8, s);
        if (cgs.gametype == 1) {
            CG_DrawWarmupPlayers();
            CG_DrawWarmup();
        }
    } else if (g_client->snap->ps.pm_flags & 4096) {
        UI2_DrawPicGradientH(0, 40, 320, 46, 0, -1, uiShader_white);
        UI2_DrawPicGradientH(320, 40, 320, 46, -1, 0, uiShader_white);
        UI2_DrawString(320, 42, &fontProp_59x44, black, 8, "FOLLOWING");
        if (cgs.clientinfo[g_client->snap->ps.clientNum].team == 1) {
            color = 0xc00000ff;
        } else if (cgs.clientinfo[g_client->snap->ps.clientNum].team == 2) {
            color = 0xc0ff;
        } else {
            color = black;
        }
        UI2_DrawString(320, 62, &fontProp_121x90, color, 1560, cgs.clientinfo[g_client->snap->ps.clientNum].name);
        CG_DrawWarmup();
    } else if (g_client->warmup) {
        CG_DrawWarmupPlayers();
        CG_DrawWarmup();
    }
    if (numLocalViews == 1) {
        CG_DrawCrosshairNames();
        CG_DrawAttacker();
        if (g_client->cvar28->integer) {
            Con_DrawNotify();
        }
    }
}

typedef struct {
    int serverTime;
    char pad[20];
} usercmd_t;

typedef struct {
    int frameSamples[128];
    int frameCount;
    int snapshotFlags[128];
    int snapshotSamples[128];
    int snapshotCount;
} lagometer_t;

typedef struct {
    int snapFlags;
    int ping;
} snapInfo_t;

static lagometer_t lagometer;


int CL_GetCurrentCmdNumber(int localNum);
int CL_GetUserCmd(int localNum, int cmdNumber, usercmd_t *ucmd);

void CG_DrawDisconnect(void)
{
    usercmd_t cmd;

    if (cls.localServer) {
        return;
    }
    if (cls.demoPlayback) {
        return;
    }
    CL_GetUserCmd(g_client->localNum, CL_GetCurrentCmdNumber(g_client->localNum) - 63, &cmd);
    if (cmd.serverTime <= g_client->snap->ps.commandTime || cmd.serverTime > g_client->time) {
        return;
    }
    UI2_DrawPicNoClip(0, 110, 640, 70, 0x101010c0, uiShader_white);
    UI2_DrawString(320, 120, &fontProp_108x80, 0xff7700ff, 24, "CONNECTION");
    UI2_DrawString(320, 150, &fontProp_108x80, 0xff7700ff, 24, "INTERRUPTED!");
    g_client->centerPrintTime = 0;
}

void CG_DrawLagometer(int x, int y, int w, int h)
{
    int a, i;
    float v;
    float mid, range;
    float vscale;

    UI2_DrawPicNoClip(x, y, w, h, 0x101010ff, uiShader_white);
    range = h / 3;
    mid = y + range;
    vscale = range / 300;
    for (a = 0; a < w; a++) {
        i = (lagometer.frameCount - 1 - a) & 127;
        v = lagometer.frameSamples[i];
        v *= vscale;
        if (v > 0) {
            if (v > range) {
                v = range;
            }
            UI2_DrawPicNoClip(x + w - a, mid - v, 1, v, 0xffff00ff, uiShader_white);
        } else if (v < 0) {
            v = -v;
            if (v > range) {
                v = range;
            }
            UI2_DrawPicNoClip(x + w - a, mid, 1, v, 0xffff, uiShader_white);
        }
    }
    range = h / 2;
    a = 0;
    vscale = range / 900;
    mid = y + h;
    y = mid - range;
    for (; a < w; a++) {
        i = (lagometer.snapshotCount - 1 - a) & 127;
        v = lagometer.snapshotSamples[i];
        if (v > 0) {
            if (lagometer.snapshotFlags[i] & 1) {
                h = 0xffff00ff;
            } else {
                h = 0xff00ff;
            }
            v = v * vscale;
            if (v > range) {
                v = range;
            }
            UI2_DrawPicNoClip(x + w - a, mid - v, 1, v, h, uiShader_white);
        } else if (v < 0) {
            UI2_DrawPicNoClip(x + w - a, y, 1, range, 0xff0000ff, uiShader_white);
        }
    }
}

void CG_AddLagometerFrameInfo(void)
{
    int offset;

    if (!(cls.flags & 2)) {
        return;
    }
    offset = g_client->time - *(int *)((char *)g_client + 44);
    lagometer.frameSamples[lagometer.frameCount & 127] = offset;
    lagometer.frameCount++;
}

void CG_AddLagometerSnapshotInfo(snapInfo_t *snap)
{
    if (!(cls.flags & 2)) {
        return;
    }
    if (!snap) {
        lagometer.snapshotSamples[lagometer.snapshotCount & 127] = -1;
        lagometer.snapshotCount++;
        return;
    }
    lagometer.snapshotSamples[lagometer.snapshotCount & 127] = snap->ping;
    lagometer.snapshotFlags[lagometer.snapshotCount & 127] = snap->snapFlags;
    lagometer.snapshotCount++;
}

typedef struct {
    qhandle_t icon;
    char pad[20];
} itemInfo_t;

typedef struct {
    qhandle_t ammoIcon;
    qhandle_t ammoModel;
    char pad[124];
} weaponInfo_t;

typedef struct {
    char pad[28];
    char *pickup_name;
    char pad1[20];
} gitem_t;

typedef struct {
    int x, y;
    float s, t;
} polyVert_t;

polyVert_t statusBarHealthVerts[8] = {
    {270, 423, 0, 0},
    {275, 418, 0, 0},
    {364, 418, 0, 0},
    {369, 423, 0, 0},
    {369, 445, 0, 0},
    {359, 455, 0, 0},
    {280, 455, 0, 0},
    {270, 445, 0, 0},
};
extern int cgsScores1, cgsScores2, cgsGametype;
extern qhandle_t cgsHudStatShader;
extern qhandle_t cgsArmorModel;
extern qhandle_t cgsRedFlagShader;
extern qhandle_t cgsBlueFlagShader;
extern font_t fontProp_50x50;
extern font_t fontProp_70x60;
extern weaponInfo_t cgWeaponsAmmoIcon[];
extern itemInfo_t cgItemsIcon[];
extern gitem_t bg_itemlist[];

void UI2_FillCutCornerRect(int x, int y, int w, int h, int color);
void UI2_DrawRect(int x, int y, int w, int h, int color);
void RE_DrawPoly2D(polyVert_t *p, int n, qhandle_t shader, int color);
void RE_StretchPic(float x, float y, float w, float h, float s1, float t1, float s2, float t2, int color, qhandle_t shader);
gitem_t *BG_FindItemForPowerup(int pw);

void CG_DrawStatusBar(void)
{
    vec3_t angles;
    playerState_t *ps;
    vec3_t origin;
    qhandle_t armorModel;
    char scoreA[8];
    char scoreB[8];
    int sorted[16];
    int s1;
    float c;
    float s;
    centity_t *cent;
    int team;
    int i;
    int active;
    int value;
    int s2;
    int v;
    int v2;
    int color;
    int flags;
    qhandle_t model;
    qhandle_t shader;
    float fade;
    int y;
    gitem_t *item;
    int left;

    if (!g_client->cvar24->integer) {
        return;
    }
    CG_DrawStatusBarHead(283, 420);
    ps = &g_client->snap->ps;
    cent = &cg_entities[ps->clientNum];
    team = ps->persistant[3];
    active = 0;
    for (i = 0; i < 16; i++) {
        left = ps->powerups[i] - g_client->time;
        if (left >= 0 && i != 8 && i != 7) {
            sorted[active++] = i;
        }
    }
    UI2_FillCutCornerRect(19, 408, 142, 47, 0x10101080);
    UI2_FillCutCornerRect(167, 408, 97, 47, 0x10101080);
    UI2_FillCutCornerRect(376, 408, 97, 47, 0x10101080);
    if (active) {
        color = 0x101010c0;
    } else {
        color = 0x10101080;
    }
    UI2_FillCutCornerRect(479, 408, 142, 47, color);
    if (team == 1) {
        color = 0x500000c0;
    } else if (team == 2) {
        color = 0x50c0;
    } else {
        color = 0x101010c0;
    }
    RE_DrawPoly2D(statusBarHealthVerts, 8, uiShader_white, color);
    RE_StretchPic(355, 370, 256, 64, 0, 0, 1, 1, -96, cgs.statusShader);
    RE_StretchPic(29, 370, 256, 64, 1, 0, 0, 1, -96, cgs.statusShader);

    s1 = cgs.scores1;
    s2 = cgs.scores2;
    if (cgs.gametype >= 3) {
        if (s1 > 99) {
            v = 99;
        } else if (s1 < -99) {
            v = -99;
        } else {
            v = s1;
        }
        sprintf(scoreA, "%d", v);
        if (s2 > 99) {
            v = 99;
        } else if (s2 < -99) {
            v = -99;
        } else {
            v = s2;
        }
        sprintf(scoreB, "%d", v);
        if (s1 >= s2) {
            if (team == 1) {
                UI2_DrawPicNoClip(26, 415, 64, 32, 0x40000080, uiShader_white);
                UI2_DrawRect(26, 415, 64, 32, 0xff8888c0);
            } else if (team == 2) {
                UI2_DrawPicNoClip(90, 415, 64, 32, 0x4080, uiShader_white);
                UI2_DrawRect(90, 415, 64, 32, 0x8888ffc0);
            }
            UI2_DrawString(82, 426, &fontProp_50x50, 0xcc4444c0, 4, scoreA);
            UI2_DrawString(98, 426, &fontProp_50x50, 0x8888ffc0, 2, scoreB);
        } else {
            if (team == 1) {
                UI2_DrawPicNoClip(90, 415, 64, 32, 0x40000080, uiShader_white);
                UI2_DrawRect(90, 415, 64, 32, 0xff8888c0);
            } else if (team == 2) {
                UI2_DrawPicNoClip(26, 415, 64, 32, 0x4080, uiShader_white);
                UI2_DrawRect(29, 415, 64, 32, 0x8888ffc0);
            }
            UI2_DrawString(82, 426, &fontProp_50x50, 0x8888ffc0, 4, scoreB);
            UI2_DrawString(98, 426, &fontProp_50x50, 0xcc4444c0, 2, scoreA);
        }
    } else {
        team = ps->persistant[0];
        if (team != s1) {
            s2 = team;
        }
        if (s1 > 99) {
            v = 99;
        } else if (s1 < -99) {
            v = -99;
        } else {
            v = s1;
        }
        sprintf(scoreA, "%d", v);
        if (s2 > 99) {
            v = 99;
        } else if (s2 < -99) {
            v = -99;
        } else {
            v = s2;
        }
        sprintf(scoreB, "%d", v);
        if (s1 != -9999) {
            if (team == s1) {
                UI2_DrawPicNoClip(26, 417, 64, 30, 0x4060, uiShader_white);
                UI2_DrawRect(26, 417, 64, 30, 0x8888ff60);
                color = 0x8888ffa0;
            } else {
                color = 0x707070ff;
            }
            UI2_DrawString(82, 426, &fontProp_50x50, color, 4, scoreA);
        }
        if (s2 != -9999) {
            if (team == s2 && team != s1) {
                UI2_DrawPicNoClip(90, 417, 64, 30, 0x4060, uiShader_white);
                UI2_DrawRect(90, 417, 64, 30, 0x8888ff60);
                color = 0x8888ffa0;
            } else {
                color = 0x707070ff;
            }
            UI2_DrawString(98, 426, &fontProp_50x50, color, 2, scoreB);
        }
    }

    if (cent->weapon) {
        value = ps->ammo[cent->weapon];
        if (value >= 0) {
            if (g_client->predictedPlayerState.weaponstate == 3 && g_client->predictedPlayerState.weaponTime > 100) {
                color = 0x88ff80;
            } else if (value > 0) {
                color = 0x88ffff;
            } else {
                color = 0xff7700ff;
            }
            if (g_client->lowAmmoWarning) {
                flags = 24;
            } else {
                flags = 8;
            }
            if (value > 999) {
                value = 999;
            }
            UI2_DrawString(217, 379, &fontProp_70x60, color, flags, va("%d", value));
        }
        model = cgWeaponsAmmoIcon[cent->weapon].ammoModel;
    } else {
        model = 0;
    }

    value = ps->stats[0];
    if (value > 999) {
        value = 999;
    } else if (value < -99) {
        value = -99;
    }
    if (value > ps->stats[6]) {
        color = 0xc0c0c0ff;
    } else {
        color = 0xff7700ff;
    }
    if (value < 25) {
        flags = 24;
    } else {
        flags = 8;
    }
    UI2_DrawString(320, 426, &fontProp_80x80, color, flags, va("%d", value));

    value = ps->stats[3];
    if (value > 0) {
        if (value > 999) {
            value = 999;
        }
        UI2_DrawString(423, 379, &fontProp_70x60, 0x88ffff, 8, va("%d", value));
        armorModel = cgs.armorModel;
    } else {
        armorModel = 0;
    }

    if (active) {
        i = sorted[(g_client->time >> 11) % active];
        if ((item = BG_FindItemForPowerup(i))) {
            fade = (ps->powerups[i] - g_client->time) * 0.001f;
            if (fade > 99) {
                fade = 99;
            }
            value = fade;
            if (fade > 5) {
                color = 0xc0c0c0ff;
                flags = 8;
            } else {
                color = (int)((fade - value) * 255) | 0xffffff00;
                flags = 136;
            }
            UI2_DrawString(523, 422, &fontProp_80x80, 0xff7700ff, flags, va("%d", value));
            UI2_DrawPicNoClip(555, 408, 48, 48, color, cgItemsIcon[item - bg_itemlist].icon);
        }
    }

    if (g_client->itemPickupTime) {
        v2 = g_client->itemPickup;
        if (v2) {
        if (g_client->time <= g_client->itemPickupTime) {
            fade = 1.0f;
        } else {
            fade = 1.0f - (g_client->time - g_client->itemPickupTime) * 0.0025f;
            if (!(fade > 0)) {
                g_client->itemPickupTime = 0;
                fade = 0;
            }
        }
        UI2_DrawPicNoClip(20, 332, 48, 48, (int)(fade * 160) | 0xffffff00, cgItemsIcon[v2].icon);
        UI2_DrawString(76, 347, &fontFixed_100x100, (int)(fade * 255) | 0xa0a0a000, 2, bg_itemlist[v2].pickup_name);
    }
    }

    if (g_client->predictedPlayerState.powerups[7]) {
        shader = cgsRedFlagShader;
    } else if (g_client->predictedPlayerState.powerups[8]) {
        shader = cgsBlueFlagShader;
    } else {
        shader = 0;
    }
    y = 332;
    if (shader) {
        _builtin_fsca((long)(g_client->time * 135.59502f), &s, &c);
        color = UI2_LerpColor(0x808080a0, -96, 0.5f * s + 0.5f);
        UI2_DrawPicNoClip(572, y, 48, 48, color, shader);
        y = 282;
    }
    shader = g_client->snap->ps.stats[1];
    if (shader) {
        UI2_DrawPicNoClip(572, y, 48, 48, -96, cgItemsIcon[shader].icon);
    }

    VectorClear(angles);
    if (model) {
        _builtin_fsca((long)(g_client->time * 10.430387f), &s, &c);
        origin[0] = 70;
        origin[1] = 0;
        origin[2] = 0;
        angles[1] = 90 + 30 * s;
        CG_Draw3DModel(189, 405, 56, 56, model, 0, origin, angles);
    }
    if (armorModel) {
        origin[0] = 90;
        origin[1] = 0;
        origin[2] = -10;
        angles[1] = (g_client->time & 2047) * (360 / 2048.0f);
        CG_Draw3DModel(395, 405, 56, 56, armorModel, 0, origin, angles);
    }
}

extern font_t fontProp_60x120;
extern font_t fontProp_120x120;
extern qhandle_t cgsArmorIcon;

void CG_DrawStatusBar2Player(void)
{
    int sorted[16];
    float c;
    float s;
    playerState_t *ps;
    centity_t *cent;
    int team;
    int i, active;
    int value, sec, holdable;
    int color, flags;
    qhandle_t shader;
    gitem_t *item;
    float fade;
    int y;
    int left;

    if (!g_client->cvar24->integer) {
        return;
    }
    ps = &g_client->snap->ps;
    cent = &cg_entities[ps->clientNum];
    team = ps->persistant[3];
    if (g_client->itemPickupTime) {
        sec = g_client->itemPickup;
        if (sec) {
        if (g_client->time <= g_client->itemPickupTime) {
            fade = 1.0f;
        } else {
            fade = 1.0f - (g_client->time - g_client->itemPickupTime) * 0.0025f;
            if (!(fade > 0)) {
                g_client->itemPickupTime = 0;
                fade = 0;
            }
        }
        UI2_DrawPicNoClip(20, 410, 48, 48, (int)(fade * 160) | 0xffffff00, cgItemsIcon[sec].icon);
    }
    }

    if (cent->weapon) {
        UI2_FillCutCornerRect(88, 408, 140, 55, 0x101010c0);
        value = ps->ammo[cent->weapon];
        if (value >= 0) {
            if (g_client->predictedPlayerState.weaponstate == 3 && g_client->predictedPlayerState.weaponTime > 100) {
                color = 0x88ff80;
            } else if (value > 0) {
                color = 0x88ffff;
            } else {
                color = 0xff7700ff;
            }
            if (g_client->lowAmmoWarning) {
                flags = 24;
            } else {
                flags = 8;
            }
            if (value > 999) {
                value = 999;
            }
            UI2_DrawString(180, 420, &fontProp_60x120, color, flags, va("%d", value));
        }
        UI2_DrawPicNoClip(94, 410, 48, 48, -96, cgWeaponsAmmoIcon[cent->weapon].ammoIcon);
    }

    if (team == 1) {
        color = 0x500000c0;
    } else if (team == 2) {
        color = 0x50c0;
    } else {
        color = 0x101010c0;
    }
    UI2_FillCutCornerRect(239, 408, 162, 55, color);

    value = ps->stats[0];
    if (value > 999) {
        value = 999;
    } else if (value < -99) {
        value = -99;
    }
    if (value > ps->stats[6]) {
        color = 0xc0c0c0ff;
    } else {
        color = 0xff7700ff;
    }
    if (value < 25) {
        flags = 24;
    } else {
        flags = 8;
    }
    UI2_DrawString(345, 420, &fontProp_60x120, color, flags, va("%d", value));

    value = ps->stats[3];
    if (value > 0) {
        UI2_FillCutCornerRect(412, 408, 140, 55, 0x101010c0);
        if (value > 999) {
            value = 999;
        }
        UI2_DrawString(504, 420, &fontProp_60x120, 0x88ffff, 8, va("%d", value));
        UI2_DrawPicNoClip(418, 410, 48, 48, -96, cgsArmorIcon);
    }

    active = 0;
    for (i = 0; i < 16; i++) {
        left = ps->powerups[i] - g_client->time;
        if (left >= 0 && i != 8 && i != 7) {
            sorted[active++] = i;
        }
    }
    if (active) {
        i = sorted[(g_client->time >> 11) % active];
        item = BG_FindItemForPowerup(i);
        if (item) {
            fade = (ps->powerups[i] - g_client->time) * 0.001f;
            if (fade > 99) {
                fade = 99;
            }
            sec = fade;
            if (fade > 5) {
                color = 0xc0c0c0ff;
                flags = 8;
            } else {
                color = (int)((fade - sec) * 255) | 0xffffff00;
                flags = 136;
            }
            UI2_DrawString(600, 372, &fontProp_60x120, 0xff7700ff, flags, va("%d", sec));
            UI2_DrawPicNoClip(576, 410, 48, 48, color, cgItemsIcon[item - bg_itemlist].icon);
        }
        y = 310;
    } else {
        y = 410;
    }

    if (g_client->predictedPlayerState.powerups[7]) {
        shader = cgsRedFlagShader;
    } else if (g_client->predictedPlayerState.powerups[8]) {
        shader = cgsBlueFlagShader;
    } else {
        shader = 0;
    }
    if (shader) {
        _builtin_fsca((long)(g_client->time * 135.59502f), &s, &c);
        color = UI2_LerpColor(0x808080a0, -96, 0.5f * s + 0.5f);
        UI2_DrawPicNoClip(576, y, 48, 48, color, shader);
        y = y - 52;
    }
    holdable = g_client->snap->ps.stats[1];
    if (holdable) {
        UI2_DrawPicNoClip(576, y, 48, 48, -96, cgItemsIcon[holdable].icon);
    }
    CG_DrawStatusBarHead(240, 465);
}

void CG_DrawStatusBar4Player(void)
{
    int sorted[16];
    float c;
    float s;
    playerState_t *ps;
    centity_t *cent;
    int team;
    int i, active;
    int value, sec, holdable;
    int color, flags;
    qhandle_t shader;
    gitem_t *item;
    float fade;
    int y;
    int left;

    if (!g_client->cvar24->integer) {
        return;
    }
    ps = &g_client->snap->ps;
    cent = &cg_entities[ps->clientNum];
    team = ps->persistant[3];
    if (g_client->itemPickupTime) {
        sec = g_client->itemPickup;
        if (sec) {
        if (g_client->time <= g_client->itemPickupTime) {
            fade = 1.0f;
        } else {
            fade = 1.0f - (g_client->time - g_client->itemPickupTime) * 0.0025f;
            if (!(fade > 0)) {
                g_client->itemPickupTime = 0;
                fade = 0;
            }
        }
        UI2_DrawPicNoClip(20, 410, 48, 48, (int)(fade * 160) | 0xffffff00, cgItemsIcon[sec].icon);
    }
    }

    if (cent->weapon) {
        UI2_FillCutCornerRect(88, 408, 140, 55, 0x101010c0);
        value = ps->ammo[cent->weapon];
        if (value >= 0) {
            if (g_client->predictedPlayerState.weaponstate == 3 && g_client->predictedPlayerState.weaponTime > 100) {
                color = 0x88ff80;
            } else if (value > 0) {
                color = 0x88ffff;
            } else {
                color = 0xff7700ff;
            }
            if (g_client->lowAmmoWarning) {
                flags = 24;
            } else {
                flags = 8;
            }
            if (value > 999) {
                value = 999;
            }
            UI2_DrawString(158, 420, &fontProp_120x120, color, flags, va("%d", value));
        }
    }

    if (team == 1) {
        color = 0x500000c0;
    } else if (team == 2) {
        color = 0x50c0;
    } else {
        color = 0x101010c0;
    }
    UI2_FillCutCornerRect(239, 408, 162, 55, color);

    value = ps->stats[0];
    if (value > 999) {
        value = 999;
    } else if (value < -99) {
        value = -99;
    }
    if (value > ps->stats[0]) {
        color = 0xc0c0c0ff;
    } else {
        color = 0xff7700ff;
    }
    if (value < 25) {
        flags = 24;
    } else {
        flags = 8;
    }
    UI2_DrawString(320, 420, &fontProp_120x120, color, flags, va("%d", value));

    value = ps->stats[3];
    if (value > 0) {
        UI2_FillCutCornerRect(412, 408, 140, 55, 0x101010c0);
        if (value > 999) {
            value = 999;
        }
        UI2_DrawString(482, 420, &fontProp_120x120, 0x88ffff, 8, va("%d", value));
    }

    active = 0;
    for (i = 0; i < 16; i++) {
        left = ps->powerups[i] - g_client->time;
        if (left >= 0 && i != 8 && i != 7) {
            sorted[active++] = i;
        }
    }
    if (active) {
        i = sorted[(g_client->time >> 11) % active];
        item = BG_FindItemForPowerup(i);
        if (item) {
            fade = (ps->powerups[i] - g_client->time) * 0.001f;
            if (fade > 99) {
                fade = 99;
            }
            sec = fade;
            if (fade > 5) {
                color = 0xc0c0c0ff;
                flags = 8;
            } else {
                color = (int)((fade - sec) * 255) | 0xffffff00;
                flags = 136;
            }
            UI2_DrawString(600, 372, &fontProp_120x120, 0xff7700ff, flags, va("%d", sec));
            UI2_DrawPicNoClip(576, 410, 48, 48, color, cgItemsIcon[item - bg_itemlist].icon);
        }
        y = 310;
    } else {
        y = 410;
    }

    if (g_client->predictedPlayerState.powerups[7]) {
        shader = cgs.redFlagShader;
    } else if (g_client->predictedPlayerState.powerups[8]) {
        shader = cgs.blueFlagShader;
    } else {
        shader = 0;
    }
    if (shader) {
        _builtin_fsca((long)(g_client->time * 135.59502f), &s, &c);
        color = UI2_LerpColor(0x808080a0, -96, 0.5f * s + 0.5f);
        UI2_DrawPicNoClip(576, y, 48, 48, color, shader);
        y -= 52;
    }
    holdable = g_client->snap->ps.stats[1];
    if (holdable) {
        UI2_DrawPicNoClip(576, y, 48, 48, -96, cgItemsIcon[holdable].icon);
    }
}


extern cvar_t *cl_paused;
void CG_DrawWeaponSelect(void);

void CG_Draw2D(void)
{
    if (g_client->snap->ps.pm_type == 5) {
        CG_DrawIntermission();
        return;
    }
    if (cl_paused->integer) {
        if (cls.numLocal > 1) {
            UI2_DrawString(320, 40, &fontBigGlow_160x160, 0x8888ffff, 24, va("PLAYER %d", g_client->localNum + 1));
        }
        return;
    }
    CG_DrawStatusMessages();
    if (g_client->snap->ps.persistant[3] == 3) {
        CG_DrawCrosshair();
    } else if (g_client->snap->ps.stats[0] > 0) {
        CG_DrawCrosshair();
        CG_DrawReward();
        CG_DrawWeaponSelect();
        if (cls.numLocal == 1) {
            CG_DrawStatusBar();
        } else if (cls.numLocal == 2) {
            CG_DrawStatusBar2Player();
        } else if (cls.numLocal >= 3) {
            CG_DrawStatusBar4Player();
        }
    }
    if (!CG_DrawScoreboard()) {
        CG_DrawCenterString();
    }
    CG_DrawDisconnect();
}
