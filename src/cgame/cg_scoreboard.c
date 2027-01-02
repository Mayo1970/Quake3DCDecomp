/* cg_scoreboard.c; DC split-screen scoreboard (1, 2 and 3-4 player layouts). */
#ifdef __GNUC__
/* Host build only: the original passes an unset colour to the team score line. */
#pragma GCC diagnostic ignored "-Wmaybe-uninitialized"
#endif
#define NULL ((void *)0)
#define GT_TOURNAMENT 1
#define GT_TEAM 3
#define TEAM_FREE 0
#define TEAM_RED 1
#define TEAM_BLUE 2
#define TEAM_SPECTATOR 3
#define PM_DEAD 3
#define PM_INTERMISSION 5
#define STAT_CLIENTS_READY 5
#define PERS_RANK 2
#define MAX_CLIENTS 4

typedef enum { qfalse, qtrue } qboolean;

typedef struct {
    int x;
    int y;
    float s;
    float t;
} sbVert_t;

typedef struct {
    int a;
    int b;
    float scale;
} font_t;

typedef struct {
    int client;
    int score;
    int ping;
    int time;
    int scoreFlags;
    int pad;
} score_t;

typedef struct {
    int scoresRequestTime;
    int numScores;
    int teamScores[2];
    score_t scores[MAX_CLIENTS];
} scoreboard_t;

typedef struct {
    int infoValid;
    char name[64];
    int team;
    int botSkill;
    char pad0[108 - 76];
    int handicap;
    int wins;
    int losses;
    int powerups;
    char pad1[276 - 124];
    int modelIcon;
    char pad2[868 - 280];
} clientInfo_t;

typedef struct {
    char pad0[184];
    int clientNum;
    char pad1[248 - 188];
    int clientsReady;
    char pad2[300 - 252];
    int rank;
} snapshot_t;

typedef struct {
    char pad0[12];
    int localClient;
    char pad1[48 - 16];
    snapshot_t *snap;
    char pad2[0x19c50 - 52];
    int pm_type;
    char pad3[0x1a6b8 - 0x19c54];
    int sbNumScores;
    int sbPad;
    int sbHideTime;
    int sbFadeTime;
    int sbRefresh;
    char pad4[0x1a754 - 0x1a6cc];
    int sbBlock;
} cg_t;

typedef struct {
    int pad0;
    int gametype;
    char pad1[0x1984 - 8];
    clientInfo_t clientinfo[MAX_CLIENTS];
    char pad2[0x33e8 - 0x1984 - MAX_CLIENTS * 868];
    int blackShader;
} cgs_t;

typedef struct {
    char pad0[160];
    int time;
    char pad1[0x8cc - 164];
    int demoPlayback;
    char pad2[0x9e78c - 0x8d0];
    int numLocalClients;
} cl_t;

typedef struct {
    char pad[3264];
} netClient_t;

extern cg_t *g_client;
extern cgs_t cgs;
extern scoreboard_t cgScoreboard;
extern cl_t cls;
extern int uiShader_white;
extern netClient_t clsLocalClients[];
extern font_t fontProp_59x44;
extern font_t fontProp_67x50;
extern font_t fontProp_81x60;
extern font_t fontProp_60x100;
extern font_t fontProp_100x100;
extern font_t fontBig_60x100;
extern font_t fontBigGlow_60x100;
extern font_t fontBig_75x200;
extern font_t fontBigGlow_75x200;
extern font_t fontBig_100x150;
extern font_t fontBigGlow_100x150;
extern font_t fontFixed_100x100;
extern font_t fontFixed_120x120Tight;
extern font_t fontScoreboard;

char *va(char *format, ...);
const char *CG_PlaceString(int rank);
void UI2_DrawString(int x, int y, font_t *font, unsigned color, int flags, const char *s);
unsigned UI2_LerpColor(unsigned from, unsigned to, float frac);
void UI2_DrawPicGradientH(int x, int y, int w, int h, unsigned c1, unsigned c2, int shader);
void UI2_DrawPicNoClip(int x, int y, int w, int h, unsigned color, int shader);
void RE_DrawPoly2D(sbVert_t *verts, int n, int shader, unsigned color);
void RE_DrawLines2D(sbVert_t *verts, int n, float width, int color);
void CG_DrawFlagModel(int x, int y, int w, int h, int team);
void UI2_CopyVisibleChars(const char *src, int size, int maxChars, char *dest);
void CL_AddReliableCommand(netClient_t *cl, const char *cmd);

static sbVert_t sb_tab1[7] = {
    { 504, 32, 0, 0 }, { 106, 32, 0, 0 }, { 74, 64, 0, 0 }, { 0, 64, 0, 0 },
    { 0, 0, 0, 0 }, { 504, 0, 0, 0 }, { 504, 32, 0, 0 }
};
static sbVert_t sb_tab2[5] = {
    { -2, 0, 0, 0 }, { 392, 0, 0, 0 }, { 366, 24, 0, 0 }, { -26, 24, 0, 0 }, { -2, 0, 0, 0 }
};

void CG_CollectTeamScores(int team, int numScores, score_t **list, int *count)
{
    int i;
    score_t *score;
    clientInfo_t *ci;

    for (i = 0; i < numScores; i++) {
        score = &cgScoreboard.scores[i];
        ci = &cgs.clientinfo[score->client];
        if (!ci->infoValid || team != ci->team) {
            continue;
        }
        list[*count] = score;
        (*count)++;
    }
}

static void CG_DrawPingBar(int x, int y, int ping)
{
    float frac;
    unsigned int color;

    fontScoreboard.scale = 95.0f / 16.0f;
    UI2_DrawString(x, y - 2, &fontScoreboard, 0x606060ff, 2, "\4");
    frac = 1.0f - ping * 0.00125f;
    if (frac < 0.1f) {
        frac = 0.1f;
    } else if (frac > 1.0f) {
        frac = 1.0f;
    }
    if (frac <= 0.3f) {
        color = 0xff000050;
    } else if (frac <= 0.6f) {
        color = 0xff770050;
    } else {
        color = 0x00ff0050;
    }
    fontScoreboard.scale = frac * 95.0f / 16.0f;
    UI2_DrawString(x, y - 2, &fontScoreboard, color, 2, "\4");
}

void CG_DrawScoreboard1Player(float fade, int count, score_t **list)
{
    int i;
    unsigned int j;
    int y;
    int y2;
    int x;
    score_t *score;
    clientInfo_t *ci;
    int x2;
    int flags;
    int isBot;
    int isLocal;
    float frac;
    unsigned int fill;
    unsigned int line;
    unsigned int color;
    const char *s;
    sbVert_t verts[8];
    sbVert_t *v;
    int textY;

    y = (480 - count * 76) / 2;
    y2 = y + 40;
    for (i = 0; i < count; i++) {
        score = list[i];
        ci = &cgs.clientinfo[score->client];
        isBot = ci->botSkill >= 1 && ci->botSkill <= 5;
        isLocal = score->client == g_client->snap->clientNum;
        frac = fade - i * 0.5f;
        if (frac < 0) {
            frac = 0;
        } else if (frac > 1.0f) {
            frac = 1.0f;
        }
        x = frac * 640.0f - 572.0f;
        for (v = verts, j = 0; j < sizeof(sb_tab1) / sizeof(sb_tab1[0]); j++, v++) {
            v->x = sb_tab1[j].x + x;
            v->y = sb_tab1[j].y + y;
            v->s = v->t = 0;
        }
        if (ci->team == TEAM_RED) {
            fill = 0x60000080;
            line = 0x280000ff;
        } else if (ci->team == TEAM_BLUE) {
            fill = 0x7080;
            line = 0x30ff;
        } else {
            fill = 0x202020c0;
            line = 0xff;
        }
        RE_DrawPoly2D(verts, j - 1, uiShader_white, fill);
        RE_DrawLines2D(verts, j, 1.5f, line);
        x2 = 820.0f - frac * 640.0f;
        for (v = verts, j = 0; j < sizeof(sb_tab2) / sizeof(sb_tab2[0]); j++, v++) {
            v->x = sb_tab2[j].x + x2;
            v->y = sb_tab2[j].y + y2;
            v->s = v->t = 0;
        }
        RE_DrawPoly2D(verts, j - 1, uiShader_white, 0x101010c0);
        RE_DrawLines2D(verts, j, 1.5f, 0xff);

        if (i == 0) {
            UI2_DrawString(x + 180, y - 34, &fontBigGlow_60x100, 0x8888ffff, 8, "SCORE");
            UI2_DrawString(x + 180, y - 34, &fontBig_60x100, 0xff, 8, "SCORE");
            if (cgs.gametype == GT_TOURNAMENT) {
                s = "WINS";
            } else {
                s = "TIME";
            }
            UI2_DrawString(x + 310, y - 34, &fontBigGlow_60x100, 0x8888ffff, 8, s);
            UI2_DrawString(x + 310, y - 34, &fontBig_60x100, 0xff, 8, s);
            UI2_DrawString(x + 440, y - 34, &fontBigGlow_60x100, 0x8888ffff, 8, "SPEED");
            UI2_DrawString(x + 440, y - 34, &fontBig_60x100, 0xff, 8, "SPEED");
        }

        if (isLocal) {
            if (cls.time & 256) {
                color = 0xffffffff;
            } else {
                color = 0xffffff30;
            }
        } else {
            color = 0xa0a0a0ff;
        }
        if (ci->modelIcon) {
            UI2_DrawPicNoClip(x + 7, y + 5, 52, 52, color, ci->modelIcon);
        }

        textY = y + 10;
        if (score->ping == -1) {
            UI2_DrawString(x + 248, textY, &fontProp_67x50, 0x808080ff, 136, "CONNECTING...");
        } else {
            if (isBot) {
                UI2_DrawString(x + 65, y + 5, &fontFixed_120x120Tight, 0x303000ff, 2, "\x98\x98\x98\x98");
                if (ci->botSkill == 2) {
                    s = "\x98";
                } else if (ci->botSkill == 3) {
                    s = "\x98\x98";
                } else if (ci->botSkill == 4) {
                    s = "\x98\x98\x98";
                } else if (ci->botSkill == 5) {
                    s = "\x98\x98\x98\x98";
                } else {
                    s = NULL;
                }
                if (s) {
                    UI2_DrawString(x + 65, y + 5, &fontFixed_120x120Tight, 0xc0c000ff, 2, s);
                }
            } else if (ci->handicap < 100) {
                UI2_DrawString(x + 65, textY, &fontProp_59x44, 0x808080ff, 2, va("%d", ci->handicap));
            }
            if (ci->team == TEAM_SPECTATOR) {
                UI2_DrawString(x + 248, textY, &fontProp_67x50, 0x808080ff, 8, "SPECTATOR");
            } else {
                if (isLocal) {
                    color = 0xff7700ff;
                } else {
                    color = 0x808080ff;
                }
                UI2_DrawString(x + 180, y + 8, &fontProp_81x60, color, 8, va("%d", score->score % 999));
                if (cgs.gametype == GT_TOURNAMENT) {
                    UI2_DrawString(x + 310, textY, &fontProp_59x44, 0x808080ff, 8, va("%d/%d", ci->wins % 99,
                        ci->losses % 99));
                } else {
                    UI2_DrawString(x + 310, textY, &fontProp_59x44, 0x808080ff, 8, va("%2.2d:00", score->time % 99));
                }
            }
            CG_DrawPingBar(x + 394, y + 9, score->ping);
        }

        if (isBot) {
            UI2_DrawString(x2 + 305, y2 + 4, &fontFixed_100x100, 0x606060ff, 2, "CPU");
        }

        s = NULL;
        if ((isBot && g_client->pm_type == PM_INTERMISSION)
            || (g_client->snap->clientsReady & (1 << score->client))) {
            s = "READY!";
        } else if ((cls.time & 512) && isLocal && ci->team != TEAM_SPECTATOR) {
            if (cgs.gametype >= GT_TEAM) {
                if (cgScoreboard.teamScores[0] == cgScoreboard.teamScores[1]) {
                    s = va("TIED AT %d", cgScoreboard.teamScores[0]);
                } else if (cgScoreboard.teamScores[0] > cgScoreboard.teamScores[1]) {
                    s = va("RED LEADS %d TO %d", cgScoreboard.teamScores[0], cgScoreboard.teamScores[1]);
                } else {
                    s = va("BLUE LEADS %d TO %d", cgScoreboard.teamScores[1], cgScoreboard.teamScores[0]);
                }
            } else {
                s = va("%s", CG_PlaceString(g_client->snap->rank + 1));
            }
        }
        if (isLocal) {
            flags = 1554;
        } else {
            flags = 1538;
        }
        if (!s) {
            UI2_DrawString(x2, y2 + 5, &fontProp_67x50, 0x0080ffff, flags, ci->name);
        } else {
            UI2_DrawString(x2, y2 + 6, &fontProp_59x44, 0xff7700ff, flags, s);
        }

        if (ci->powerups & 128) {
            CG_DrawFlagModel(x - 70, y, 68, 68, TEAM_RED);
        } else if (ci->powerups & 256) {
            CG_DrawFlagModel(x - 70, y, 68, 68, TEAM_BLUE);
        }
        y2 += 76;
        y += 76;
    }

    if ((g_client->pm_type == PM_INTERMISSION || g_client->pm_type == PM_DEAD) && !g_client->sbFadeTime) {
        if (g_client->snap->clientsReady & (1 << g_client->snap->clientNum)) {
            UI2_DrawString(320, 415, &fontProp_81x60, 0xa0a0ffff, 137, "WAITING FOR PLAYERS");
        } else {
            UI2_DrawString(320, 403, &fontProp_81x60, 0xa0a0ffff, 25, "PRESS FIRE");
            UI2_DrawString(320, 427, &fontProp_81x60, 0xa0a0ffff, 25, "TO CONTINUE");
        }
    }
}


static void CG_DrawScoreboard2Player(float fade, int count, score_t **list)
{
    int winsX;
    int y;
    score_t *score;
    clientInfo_t *ci;
    int isBot;
    int isLocal;
    float frac;
    int alpha;
    unsigned int tc;
    unsigned int color;
    const char *s;
    const char *hdr;
    int i;
    int nameX;
    int scoreX;
    char name[64];

    y = 240 - count * 45 / 2;
    for (i = 0; i < count; i++) {
        score = list[i];
        ci = &cgs.clientinfo[score->client];
        isBot = (ci->botSkill >= 1 && ci->botSkill <= 5);
        isLocal = score->client == g_client->snap->clientNum;
        frac = fade - i * 0.5f;
        if (frac < 0) {
            frac = 0;
        } else if (frac > 1.0f) {
            frac = 1.0f;
        }
        alpha = frac * 255.0f;
        if (isLocal) {
            if (ci->team == TEAM_RED) {
                tc = 0x40000000;
            } else if (ci->team == TEAM_BLUE) {
                tc = 0x4000;
            } else {
                tc = 0;
            }
            UI2_DrawPicGradientH(-64, y - 10, 384, 48, tc, alpha | tc, uiShader_white);
            UI2_DrawPicGradientH(320, y - 10, 384, 48, alpha | tc, tc, uiShader_white);
        }
        if (isLocal) {
            color = 0xff770000 | alpha;
        } else if (ci->team == TEAM_RED) {
            color = 0xd0202000 | alpha;
        } else if (ci->team == TEAM_BLUE) {
            color = 0x2020d000 | alpha;
        } else {
            color = 0xa0a0a000 | alpha;
        }

        if (i == 0) {
            if (cgs.gametype == GT_TOURNAMENT) {
                hdr = "PLAYER       SCORE    WINS";
                nameX = 45;
                scoreX = 365;
                winsX = 510;
            } else {
                hdr = "PLAYER       SCORE";
                nameX = 108;
                scoreX = 430;
            }
            UI2_DrawString(320, y - 75, &fontBigGlow_75x200, UI2_LerpColor(255, 0x8888ffff, frac), 8, hdr);
            if (alpha) {
                UI2_DrawString(320, y - 75, &fontBig_75x200, alpha, 8, hdr);
            }
        }

        s = NULL;
        if (ci->team == TEAM_SPECTATOR) {
            s = "SPECTATOR";
        }
        if (cls.time & 512) {
            if (score->ping == -1) {
                s = "CONNECTING...";
            } else if ((isBot && g_client->pm_type == PM_INTERMISSION)
                       || (g_client->snap->clientsReady & (1 << score->client))) {
                s = "READY!";
            } else if (isLocal && ci->team != TEAM_SPECTATOR) {
                if (cgs.gametype >= GT_TEAM) {
                    if (cgScoreboard.teamScores[0] == cgScoreboard.teamScores[1]) {
                        s = va("Tied at %d", cgScoreboard.teamScores[0]);
                    } else if (cgScoreboard.teamScores[0] > cgScoreboard.teamScores[1]) {
                        s = va("Red leads %d to %d", cgScoreboard.teamScores[0], cgScoreboard.teamScores[1]);
                    } else {
                        s = va("Blue leads %d to %d", cgScoreboard.teamScores[1], cgScoreboard.teamScores[0]);
                    }
                } else {
                    s = va("%s", CG_PlaceString(g_client->snap->rank + 1));
                }
            }
        }
        if (!s) {
            UI2_CopyVisibleChars(ci->name, 64, 11, name);
            UI2_DrawString(nameX, y, &fontProp_60x100, color, 1539, name);
            UI2_DrawString(scoreX, y, &fontProp_60x100, color, 9, va("%d", score->score % 999));
            if (cgs.gametype == GT_TOURNAMENT) {
                UI2_DrawString(winsX, y, &fontProp_60x100, color, 9, va("%d/%d", ci->wins % 99, ci->losses % 99));
            }
        } else {
            UI2_DrawString(nameX, y, &fontProp_60x100, color, 3, s);
        }
        y += 45;
    }

    if ((g_client->pm_type == PM_INTERMISSION || g_client->pm_type == PM_DEAD) && !g_client->sbFadeTime) {
        if (g_client->snap->clientsReady & (1 << g_client->snap->clientNum)) {
            UI2_DrawString(320, 407, &fontProp_60x100, 0xa0a0ffff, 137, "WAITING FOR PLAYERS");
        } else {
            UI2_DrawString(320, 388, &fontProp_60x100, 0xa0a0ffff, 25, "PRESS FIRE");
            UI2_DrawString(320, 427, &fontProp_60x100, 0xa0a0ffff, 25, "TO CONTINUE");
        }
    }
}

static void CG_DrawScoreboard4Player(float fade, int count, score_t **list)
{
    int i;
    int y;
    score_t *score;
    clientInfo_t *ci;
    int isBot;
    float frac;
    int alpha;
    unsigned int tc;
    unsigned int color;
    const char *hdr;
    int scoreX;
    int nameX;
    int winsX;
    int isLocal;
    const char *s;
    char name[32];

    y = 240 - count * 45 / 2;
    for (i = 0; i < count; i++) {
        score = list[i];
        ci = &cgs.clientinfo[score->client];
        isBot = (ci->botSkill >= 1 && ci->botSkill <= 5);
        isLocal = score->client == g_client->snap->clientNum;
        frac = fade - i * 0.5f;
        if (frac < 0) {
            frac = 0;
        } else if (frac > 1.0f) {
            frac = 1.0f;
        }
        alpha = frac * 255.0f;
        if (isLocal) {
            if (ci->team == TEAM_RED) {
                tc = 0x40000000;
            } else if (ci->team == TEAM_BLUE) {
                tc = 0x4000;
            } else {
                tc = 0;
            }
            UI2_DrawPicGradientH(-64, y - 10, 384, 48, tc, alpha | tc, uiShader_white);
            UI2_DrawPicGradientH(320, y - 10, 384, 48, alpha | tc, tc, uiShader_white);
        }
        if (isLocal) {
            color = 0xff770000 | alpha;
        } else if (ci->team == TEAM_RED) {
            color = 0xd0202000 | alpha;
        } else if (ci->team == TEAM_BLUE) {
            color = 0x2020d000 | alpha;
        } else {
            color = 0xa0a0a000 | alpha;
        }

        if (i == 0) {
            if (cgs.gametype == GT_TOURNAMENT) {
                hdr = "PLAYER  SCORE  WINS";
                nameX = 55;
                scoreX = 365;
                winsX = 540;
            } else {
                hdr = "PLAYER  SCORE";
                nameX = 130;
                scoreX = 430;
            }
            UI2_DrawString(320, y - 55, &fontBigGlow_100x150, UI2_LerpColor(255, 0x8888ffff, frac), 8, hdr);
            if (alpha) {
                UI2_DrawString(320, y - 55, &fontBig_100x150, alpha, 8, hdr);
            }
        }

        s = NULL;
        if (ci->team == TEAM_SPECTATOR) {
            s = "SPECTATOR";
        }
        if (cls.time & 512) {
            if (score->ping == -1) {
                s = "CONNECTING...";
            } else if ((isBot && g_client->pm_type == PM_INTERMISSION)
                       || (g_client->snap->clientsReady & (1 << score->client))) {
                s = "READY!";
            } else if (isLocal && ci->team != TEAM_SPECTATOR) {
                if (cgs.gametype >= GT_TEAM) {
                    if (cgScoreboard.teamScores[0] == cgScoreboard.teamScores[1]) {
                        s = va("Tied at %d", cgScoreboard.teamScores[0]);
                    } else if (cgScoreboard.teamScores[0] > cgScoreboard.teamScores[1]) {
                        s = va("Red leads %d to %d", cgScoreboard.teamScores[0], cgScoreboard.teamScores[1]);
                    } else {
                        s = va("Blue leads %d to %d", cgScoreboard.teamScores[1], cgScoreboard.teamScores[0]);
                    }
                } else {
                    s = va("%s", CG_PlaceString(g_client->snap->rank + 1));
                }
            }
        }
        if (!s) {
            UI2_CopyVisibleChars(ci->name, 32, 6, name);
            UI2_DrawString(nameX, y, &fontProp_100x100, color, 1539, name);
            UI2_DrawString(scoreX, y, &fontProp_100x100, color, 9, va("%d", score->score % 999));
            if (cgs.gametype == GT_TOURNAMENT) {
                UI2_DrawString(winsX, y, &fontProp_100x100, color, 9, va("%d/%d", ci->wins % 99, ci->losses % 99));
            }
        } else {
            UI2_DrawString(320, y, &fontProp_100x100, color, 9, s);
        }
        y += 45;
    }

    if ((g_client->pm_type == PM_INTERMISSION || g_client->pm_type == PM_DEAD) && !g_client->sbFadeTime) {
        if (g_client->snap->clientsReady & (1 << g_client->snap->clientNum)) {
            UI2_DrawString(320, 415, &fontProp_100x100, 0xa0a0ffff, 137, "WAITING...");
        } else {
            UI2_DrawString(320, 403, &fontProp_100x100, 0xa0a0ffff, 25, "PRESS FIRE");
        }
    }
}

qboolean CG_DrawScoreboard(void)
{
    float fade;
    int count;
    int numLocal;
    score_t *list[MAX_CLIENTS];

    if (!g_client->sbHideTime || cls.demoPlayback) {
        goto hidden;
    }
    if (g_client->pm_type == PM_INTERMISSION || g_client->pm_type == PM_DEAD) {
        g_client->sbHideTime = cls.time;
    }
    if (g_client->sbFadeTime) {
        if (g_client->sbFadeTime > 0) {
            fade = (cls.time - g_client->sbFadeTime) * 0.004f;
            if (fade >= 1.0f + g_client->sbNumScores * 0.5f) {
                g_client->sbFadeTime = 0;
            }
        } else {
            fade = g_client->sbNumScores * 0.5f - (cls.time + g_client->sbFadeTime) * 0.004f + 1.0f;
            if (fade <= 0) {
                g_client->sbFadeTime = 0;
                g_client->sbNumScores = cgScoreboard.numScores;
                g_client->sbPad = 0;
                if (g_client->sbRefresh) {
                    g_client->sbRefresh = 0;
                    g_client->sbFadeTime = cls.time;
                    return qtrue;
                } else {
                    g_client->sbHideTime = 0;
                }
hidden:
                return qfalse;
            }
        }
    } else {
        if ((g_client->sbHideTime && g_client->sbHideTime < cls.time) || g_client->sbRefresh) {
            g_client->sbFadeTime = -cls.time;
            fade = 1.0f + g_client->sbNumScores * 0.5f;
        } else {
            fade = 1.0f + g_client->sbNumScores * 0.5f;
        }
    }

    count = 0;
    if (cgs.gametype >= GT_TEAM) {
        if (cgScoreboard.teamScores[0] >= cgScoreboard.teamScores[1]) {
            CG_CollectTeamScores(TEAM_RED, g_client->sbNumScores, list, &count);
            CG_CollectTeamScores(TEAM_BLUE, g_client->sbNumScores, list, &count);
        } else {
            CG_CollectTeamScores(TEAM_BLUE, g_client->sbNumScores, list, &count);
            CG_CollectTeamScores(TEAM_RED, g_client->sbNumScores, list, &count);
        }
    } else {
        CG_CollectTeamScores(TEAM_FREE, g_client->sbNumScores, list, &count);
    }
    CG_CollectTeamScores(TEAM_SPECTATOR, g_client->sbNumScores, list, &count);

    numLocal = cls.numLocalClients;
    if (numLocal == 1) {
        CG_DrawScoreboard1Player(fade, count, list);
    } else if (numLocal == 2) {
        CG_DrawScoreboard2Player(fade, count, list);
    } else if (numLocal >= 3) {
        CG_DrawScoreboard4Player(fade, count, list);
    }
    return qtrue;
}

void CG_DrawTourneyScoreboard(void)
{
    int count;
    int i;
    int y;
    score_t *score;
    clientInfo_t *ci;
    int isBot;
    unsigned int color;
    const char *s;
    const char *hdr;
    int nameX, scoreX, winsX;
    char name[32];
    score_t *list[MAX_CLIENTS];

    UI2_DrawPicNoClip(0, 0, 640, 480, 0xffffffff, cgs.blackShader);
    count = 0;
    if (cgs.gametype >= GT_TEAM) {
        if (cgScoreboard.teamScores[0] >= cgScoreboard.teamScores[1]) {
            CG_CollectTeamScores(TEAM_RED, cgScoreboard.numScores, list, &count);
            CG_CollectTeamScores(TEAM_BLUE, cgScoreboard.numScores, list, &count);
        } else {
            CG_CollectTeamScores(TEAM_BLUE, cgScoreboard.numScores, list, &count);
            CG_CollectTeamScores(TEAM_RED, cgScoreboard.numScores, list, &count);
        }
        CG_CollectTeamScores(TEAM_SPECTATOR, cgScoreboard.numScores, list, &count);
    } else {
        CG_CollectTeamScores(TEAM_FREE, cgScoreboard.numScores, list, &count);
        CG_CollectTeamScores(TEAM_SPECTATOR, cgScoreboard.numScores, list, &count);
    }

    y = 240 - count * 45 / 2;
    if (cgs.gametype >= GT_TEAM) {
        if (cgScoreboard.teamScores[0] == cgScoreboard.teamScores[1]) {
            s = va("Tied at %d", cgScoreboard.teamScores[0]);
        } else if (cgScoreboard.teamScores[0] > cgScoreboard.teamScores[1]) {
            s = va("Red leads %d to %d", cgScoreboard.teamScores[0], cgScoreboard.teamScores[1]);
        } else {
            s = va("Blue leads %d to %d", cgScoreboard.teamScores[1], cgScoreboard.teamScores[0]);
        }
        UI2_DrawString(320, y - 105, &fontProp_100x100, color, 9, s);
    }

    for (i = 0; i < count; i++) {
        score = list[i];
        ci = &cgs.clientinfo[score->client];
        isBot = ci->botSkill >= 1 && ci->botSkill <= 5;
        if (ci->team == TEAM_RED) {
            color = 0xd02020ff;
        } else if (ci->team == TEAM_BLUE) {
            color = 0x2020d0ff;
        } else {
            color = 0xa0a0a0ff;
        }
        if (i == 0) {
            if (cgs.gametype == GT_TOURNAMENT) {
                hdr = "PLAYER  SCORE  WINS";
                nameX = 55;
                scoreX = 365;
                winsX = 540;
            } else {
                hdr = "PLAYER  SCORE";
                nameX = 130;
                scoreX = 430;
            }
            UI2_DrawString(320, y - 55, &fontBigGlow_100x150, 0x8888ffff, 8, hdr);
            UI2_DrawString(320, y - 55, &fontBig_100x150, 255, 8, hdr);
        }
        s = NULL;
        if (ci->team == TEAM_SPECTATOR) {
            s = "SPECTATOR";
        }
        if ((cls.time & 512) && score->ping == -1) {
            s = "CONNECTING...";
        }
        if (!s) {
            UI2_CopyVisibleChars(ci->name, 32, 6, name);
            UI2_DrawString(nameX, y, &fontProp_100x100, color, 1539, name);
            UI2_DrawString(scoreX, y, &fontProp_100x100, color, 9, va("%d", score->score % 999));
            if (cgs.gametype == GT_TOURNAMENT) {
                UI2_DrawString(winsX, y, &fontProp_100x100, color, 9, va("%d/%d", ci->wins % 99, ci->losses % 99));
            }
        } else {
            UI2_DrawString(nameX, y, &fontProp_100x100, color, 3, s);
        }
        y += 45;
    }
}

void CG_ShowScoreboard(cg_t *cg)
{
    if (!cgScoreboard.numScores) {
        return;
    }
    if (cg->sbBlock > 0) {
        return;
    }
    if (!cg->sbFadeTime && !cg->sbHideTime) {
        cg->sbFadeTime = cls.time;
        cg->sbNumScores = cgScoreboard.numScores;
    } else if (cg->sbFadeTime < 0 || cg->sbNumScores != cgScoreboard.numScores) {
        cg->sbRefresh = 1;
    }
    if (cg->pm_type == PM_DEAD) {
        cg->sbHideTime = 0x7fffffff;
    } else if (!cg->sbHideTime) {
        cg->sbHideTime = cls.time + 4000;
    }
}

void CG_ScoresDown_f(cg_t *cg)
{
    if (cg->sbBlock > 0) {
        return;
    }
    CG_ShowScoreboard(cg);
    if (cgScoreboard.scoresRequestTime + 2000 < cls.time) {
        cgScoreboard.scoresRequestTime = cls.time;
        CL_AddReliableCommand(&clsLocalClients[cg->localClient], "score");
    }
}

void CG_ScoresUp_f(cg_t *cg)
{
    if (cg->sbFadeTime >= 0 && cg->sbHideTime) {
        cg->sbHideTime = cls.time;
        cg->sbRefresh = 0;
    }
}

void CG_ResetScoreboard(cg_t *cg)
{
    cg->sbNumScores = 0;
    cg->sbFadeTime = 0;
    cg->sbRefresh = 0;
    cg->sbHideTime = 0;
}
