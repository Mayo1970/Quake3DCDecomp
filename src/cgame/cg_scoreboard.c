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
extern cgs_t g_8c17d7a0;
extern scoreboard_t g_8c228d64;
extern cl_t g_8c232be0;
extern int g_8c525aa0;
extern netClient_t g_8c2d1370[];
extern font_t g_8c10d0a0;
extern font_t g_8c10d0f0;
extern font_t g_8c10d118;
extern font_t g_8c10d3c0;
extern font_t g_8c10d3e8;
extern font_t g_8c10d500;
extern font_t g_8c10d528;
extern font_t g_8c10d640;
extern font_t g_8c10d668;
extern font_t g_8c10d690;
extern font_t g_8c10d6b8;
extern font_t g_8c10d6e0;
extern font_t g_8c10d870;
extern font_t g_8c10d8e8;

char *va(char *format, ...);
const char *CG_PlaceString(int rank);
void fn_8c0aef24(int x, int y, font_t *font, unsigned color, int flags, const char *s);
unsigned fn_8c0aed34(unsigned from, unsigned to, float frac);
void fn_8c0af39c(int x, int y, int w, int h, unsigned c1, unsigned c2, int shader);
void fn_8c0af2bc(int x, int y, int w, int h, unsigned color, int shader);
void fn_8c07cc90(sbVert_t *verts, int n, int shader, unsigned color);
void fn_8c07ce6e(sbVert_t *verts, int n, float width, int color);
void CG_DrawFlagModel(int x, int y, int w, int h, int team);
void fn_8c0af84c(const char *src, int size, int maxChars, char *dest);
void fn_8c04d614(netClient_t *cl, const char *cmd);

static sbVert_t sb_tab1[7] = {
    { 504, 32, 0, 0 }, { 106, 32, 0, 0 }, { 74, 64, 0, 0 }, { 0, 64, 0, 0 },
    { 0, 0, 0, 0 }, { 504, 0, 0, 0 }, { 504, 32, 0, 0 }
};
static sbVert_t sb_tab2[5] = {
    { -2, 0, 0, 0 }, { 392, 0, 0, 0 }, { 366, 24, 0, 0 }, { -26, 24, 0, 0 }, { -2, 0, 0, 0 }
};

void fn_8c044f0c(int team, int numScores, score_t **list, int *count)
{
    int i;
    score_t *score;
    clientInfo_t *ci;

    for (i = 0; i < numScores; i++) {
        score = &g_8c228d64.scores[i];
        ci = &g_8c17d7a0.clientinfo[score->client];
        if (!ci->infoValid || team != ci->team) {
            continue;
        }
        list[*count] = score;
        (*count)++;
    }
}

static void fn_8c044f6a(int x, int y, int ping)
{
    float frac;
    unsigned int color;

    g_8c10d8e8.scale = 95.0f / 16.0f;
    fn_8c0aef24(x, y - 2, &g_8c10d8e8, 0x606060ff, 2, "\4");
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
    g_8c10d8e8.scale = frac * 95.0f / 16.0f;
    fn_8c0aef24(x, y - 2, &g_8c10d8e8, color, 2, "\4");
}

void fn_8c04504c(float fade, int count, score_t **list)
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
        ci = &g_8c17d7a0.clientinfo[score->client];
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
        fn_8c07cc90(verts, j - 1, g_8c525aa0, fill);
        fn_8c07ce6e(verts, j, 1.5f, line);
        x2 = 820.0f - frac * 640.0f;
        for (v = verts, j = 0; j < sizeof(sb_tab2) / sizeof(sb_tab2[0]); j++, v++) {
            v->x = sb_tab2[j].x + x2;
            v->y = sb_tab2[j].y + y2;
            v->s = v->t = 0;
        }
        fn_8c07cc90(verts, j - 1, g_8c525aa0, 0x101010c0);
        fn_8c07ce6e(verts, j, 1.5f, 0xff);

        if (i == 0) {
            fn_8c0aef24(x + 180, y - 34, &g_8c10d528, 0x8888ffff, 8, "SCORE");
            fn_8c0aef24(x + 180, y - 34, &g_8c10d500, 0xff, 8, "SCORE");
            if (g_8c17d7a0.gametype == GT_TOURNAMENT) {
                s = "WINS";
            } else {
                s = "TIME";
            }
            fn_8c0aef24(x + 310, y - 34, &g_8c10d528, 0x8888ffff, 8, s);
            fn_8c0aef24(x + 310, y - 34, &g_8c10d500, 0xff, 8, s);
            fn_8c0aef24(x + 440, y - 34, &g_8c10d528, 0x8888ffff, 8, "SPEED");
            fn_8c0aef24(x + 440, y - 34, &g_8c10d500, 0xff, 8, "SPEED");
        }

        if (isLocal) {
            if (g_8c232be0.time & 256) {
                color = 0xffffffff;
            } else {
                color = 0xffffff30;
            }
        } else {
            color = 0xa0a0a0ff;
        }
        if (ci->modelIcon) {
            fn_8c0af2bc(x + 7, y + 5, 52, 52, color, ci->modelIcon);
        }

        textY = y + 10;
        if (score->ping == -1) {
            fn_8c0aef24(x + 248, textY, &g_8c10d0f0, 0x808080ff, 136, "CONNECTING...");
        } else {
            if (isBot) {
                fn_8c0aef24(x + 65, y + 5, &g_8c10d870, 0x303000ff, 2, "\x98\x98\x98\x98");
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
                    fn_8c0aef24(x + 65, y + 5, &g_8c10d870, 0xc0c000ff, 2, s);
                }
            } else if (ci->handicap < 100) {
                fn_8c0aef24(x + 65, textY, &g_8c10d0a0, 0x808080ff, 2, va("%d", ci->handicap));
            }
            if (ci->team == TEAM_SPECTATOR) {
                fn_8c0aef24(x + 248, textY, &g_8c10d0f0, 0x808080ff, 8, "SPECTATOR");
            } else {
                if (isLocal) {
                    color = 0xff7700ff;
                } else {
                    color = 0x808080ff;
                }
                fn_8c0aef24(x + 180, y + 8, &g_8c10d118, color, 8, va("%d", score->score % 999));
                if (g_8c17d7a0.gametype == GT_TOURNAMENT) {
                    fn_8c0aef24(x + 310, textY, &g_8c10d0a0, 0x808080ff, 8, va("%d/%d", ci->wins % 99, ci->losses % 99));
                } else {
                    fn_8c0aef24(x + 310, textY, &g_8c10d0a0, 0x808080ff, 8, va("%2.2d:00", score->time % 99));
                }
            }
            fn_8c044f6a(x + 394, y + 9, score->ping);
        }

        if (isBot) {
            fn_8c0aef24(x2 + 305, y2 + 4, &g_8c10d6e0, 0x606060ff, 2, "CPU");
        }

        s = NULL;
        if ((isBot && g_client->pm_type == PM_INTERMISSION)
            || (g_client->snap->clientsReady & (1 << score->client))) {
            s = "READY!";
        } else if ((g_8c232be0.time & 512) && isLocal && ci->team != TEAM_SPECTATOR) {
            if (g_8c17d7a0.gametype >= GT_TEAM) {
                if (g_8c228d64.teamScores[0] == g_8c228d64.teamScores[1]) {
                    s = va("TIED AT %d", g_8c228d64.teamScores[0]);
                } else if (g_8c228d64.teamScores[0] > g_8c228d64.teamScores[1]) {
                    s = va("RED LEADS %d TO %d", g_8c228d64.teamScores[0], g_8c228d64.teamScores[1]);
                } else {
                    s = va("BLUE LEADS %d TO %d", g_8c228d64.teamScores[1], g_8c228d64.teamScores[0]);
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
            fn_8c0aef24(x2, y2 + 5, &g_8c10d0f0, 0x0080ffff, flags, ci->name);
        } else {
            fn_8c0aef24(x2, y2 + 6, &g_8c10d0a0, 0xff7700ff, flags, s);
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
            fn_8c0aef24(320, 415, &g_8c10d118, 0xa0a0ffff, 137, "WAITING FOR PLAYERS");
        } else {
            fn_8c0aef24(320, 403, &g_8c10d118, 0xa0a0ffff, 25, "PRESS FIRE");
            fn_8c0aef24(320, 427, &g_8c10d118, 0xa0a0ffff, 25, "TO CONTINUE");
        }
    }
}


static void fn_8c0457a8(float fade, int count, score_t **list)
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
        ci = &g_8c17d7a0.clientinfo[score->client];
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
            fn_8c0af39c(-64, y - 10, 384, 48, tc, alpha | tc, g_8c525aa0);
            fn_8c0af39c(320, y - 10, 384, 48, alpha | tc, tc, g_8c525aa0);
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
            if (g_8c17d7a0.gametype == GT_TOURNAMENT) {
                hdr = "PLAYER       SCORE    WINS";
                nameX = 45;
                scoreX = 365;
                winsX = 510;
            } else {
                hdr = "PLAYER       SCORE";
                nameX = 108;
                scoreX = 430;
            }
            fn_8c0aef24(320, y - 75, &g_8c10d668, fn_8c0aed34(255, 0x8888ffff, frac), 8, hdr);
            if (alpha) {
                fn_8c0aef24(320, y - 75, &g_8c10d640, alpha, 8, hdr);
            }
        }

        s = NULL;
        if (ci->team == TEAM_SPECTATOR) {
            s = "SPECTATOR";
        }
        if (g_8c232be0.time & 512) {
            if (score->ping == -1) {
                s = "CONNECTING...";
            } else if ((isBot && g_client->pm_type == PM_INTERMISSION)
                       || (g_client->snap->clientsReady & (1 << score->client))) {
                s = "READY!";
            } else if (isLocal && ci->team != TEAM_SPECTATOR) {
                if (g_8c17d7a0.gametype >= GT_TEAM) {
                    if (g_8c228d64.teamScores[0] == g_8c228d64.teamScores[1]) {
                        s = va("Tied at %d", g_8c228d64.teamScores[0]);
                    } else if (g_8c228d64.teamScores[0] > g_8c228d64.teamScores[1]) {
                        s = va("Red leads %d to %d", g_8c228d64.teamScores[0], g_8c228d64.teamScores[1]);
                    } else {
                        s = va("Blue leads %d to %d", g_8c228d64.teamScores[1], g_8c228d64.teamScores[0]);
                    }
                } else {
                    s = va("%s", CG_PlaceString(g_client->snap->rank + 1));
                }
            }
        }
        if (!s) {
            fn_8c0af84c(ci->name, 64, 11, name);
            fn_8c0aef24(nameX, y, &g_8c10d3c0, color, 1539, name);
            fn_8c0aef24(scoreX, y, &g_8c10d3c0, color, 9, va("%d", score->score % 999));
            if (g_8c17d7a0.gametype == GT_TOURNAMENT) {
                fn_8c0aef24(winsX, y, &g_8c10d3c0, color, 9, va("%d/%d", ci->wins % 99, ci->losses % 99));
            }
        } else {
            fn_8c0aef24(nameX, y, &g_8c10d3c0, color, 3, s);
        }
        y += 45;
    }

    if ((g_client->pm_type == PM_INTERMISSION || g_client->pm_type == PM_DEAD) && !g_client->sbFadeTime) {
        if (g_client->snap->clientsReady & (1 << g_client->snap->clientNum)) {
            fn_8c0aef24(320, 407, &g_8c10d3c0, 0xa0a0ffff, 137, "WAITING FOR PLAYERS");
        } else {
            fn_8c0aef24(320, 388, &g_8c10d3c0, 0xa0a0ffff, 25, "PRESS FIRE");
            fn_8c0aef24(320, 427, &g_8c10d3c0, 0xa0a0ffff, 25, "TO CONTINUE");
        }
    }
}

static void fn_8c045c46(float fade, int count, score_t **list)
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
        ci = &g_8c17d7a0.clientinfo[score->client];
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
            fn_8c0af39c(-64, y - 10, 384, 48, tc, alpha | tc, g_8c525aa0);
            fn_8c0af39c(320, y - 10, 384, 48, alpha | tc, tc, g_8c525aa0);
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
            if (g_8c17d7a0.gametype == GT_TOURNAMENT) {
                hdr = "PLAYER  SCORE  WINS";
                nameX = 55;
                scoreX = 365;
                winsX = 540;
            } else {
                hdr = "PLAYER  SCORE";
                nameX = 130;
                scoreX = 430;
            }
            fn_8c0aef24(320, y - 55, &g_8c10d6b8, fn_8c0aed34(255, 0x8888ffff, frac), 8, hdr);
            if (alpha) {
                fn_8c0aef24(320, y - 55, &g_8c10d690, alpha, 8, hdr);
            }
        }

        s = NULL;
        if (ci->team == TEAM_SPECTATOR) {
            s = "SPECTATOR";
        }
        if (g_8c232be0.time & 512) {
            if (score->ping == -1) {
                s = "CONNECTING...";
            } else if ((isBot && g_client->pm_type == PM_INTERMISSION)
                       || (g_client->snap->clientsReady & (1 << score->client))) {
                s = "READY!";
            } else if (isLocal && ci->team != TEAM_SPECTATOR) {
                if (g_8c17d7a0.gametype >= GT_TEAM) {
                    if (g_8c228d64.teamScores[0] == g_8c228d64.teamScores[1]) {
                        s = va("Tied at %d", g_8c228d64.teamScores[0]);
                    } else if (g_8c228d64.teamScores[0] > g_8c228d64.teamScores[1]) {
                        s = va("Red leads %d to %d", g_8c228d64.teamScores[0], g_8c228d64.teamScores[1]);
                    } else {
                        s = va("Blue leads %d to %d", g_8c228d64.teamScores[1], g_8c228d64.teamScores[0]);
                    }
                } else {
                    s = va("%s", CG_PlaceString(g_client->snap->rank + 1));
                }
            }
        }
        if (!s) {
            fn_8c0af84c(ci->name, 32, 6, name);
            fn_8c0aef24(nameX, y, &g_8c10d3e8, color, 1539, name);
            fn_8c0aef24(scoreX, y, &g_8c10d3e8, color, 9, va("%d", score->score % 999));
            if (g_8c17d7a0.gametype == GT_TOURNAMENT) {
                fn_8c0aef24(winsX, y, &g_8c10d3e8, color, 9, va("%d/%d", ci->wins % 99, ci->losses % 99));
            }
        } else {
            fn_8c0aef24(320, y, &g_8c10d3e8, color, 9, s);
        }
        y += 45;
    }

    if ((g_client->pm_type == PM_INTERMISSION || g_client->pm_type == PM_DEAD) && !g_client->sbFadeTime) {
        if (g_client->snap->clientsReady & (1 << g_client->snap->clientNum)) {
            fn_8c0aef24(320, 415, &g_8c10d3e8, 0xa0a0ffff, 137, "WAITING...");
        } else {
            fn_8c0aef24(320, 403, &g_8c10d3e8, 0xa0a0ffff, 25, "PRESS FIRE");
        }
    }
}

qboolean fn_8c0460cc(void)
{
    float fade;
    int count;
    int numLocal;
    score_t *list[MAX_CLIENTS];

    if (!g_client->sbHideTime || g_8c232be0.demoPlayback) {
        goto hidden;
    }
    if (g_client->pm_type == PM_INTERMISSION || g_client->pm_type == PM_DEAD) {
        g_client->sbHideTime = g_8c232be0.time;
    }
    if (g_client->sbFadeTime) {
        if (g_client->sbFadeTime > 0) {
            fade = (g_8c232be0.time - g_client->sbFadeTime) * 0.004f;
            if (fade >= 1.0f + g_client->sbNumScores * 0.5f) {
                g_client->sbFadeTime = 0;
            }
        } else {
            fade = g_client->sbNumScores * 0.5f - (g_8c232be0.time + g_client->sbFadeTime) * 0.004f + 1.0f;
            if (fade <= 0) {
                g_client->sbFadeTime = 0;
                g_client->sbNumScores = g_8c228d64.numScores;
                g_client->sbPad = 0;
                if (g_client->sbRefresh) {
                    g_client->sbRefresh = 0;
                    g_client->sbFadeTime = g_8c232be0.time;
                    return qtrue;
                } else {
                    g_client->sbHideTime = 0;
                }
hidden:
                return qfalse;
            }
        }
    } else {
        if ((g_client->sbHideTime && g_client->sbHideTime < g_8c232be0.time) || g_client->sbRefresh) {
            g_client->sbFadeTime = -g_8c232be0.time;
            fade = 1.0f + g_client->sbNumScores * 0.5f;
        } else {
            fade = 1.0f + g_client->sbNumScores * 0.5f;
        }
    }

    count = 0;
    if (g_8c17d7a0.gametype >= GT_TEAM) {
        if (g_8c228d64.teamScores[0] >= g_8c228d64.teamScores[1]) {
            fn_8c044f0c(TEAM_RED, g_client->sbNumScores, list, &count);
            fn_8c044f0c(TEAM_BLUE, g_client->sbNumScores, list, &count);
        } else {
            fn_8c044f0c(TEAM_BLUE, g_client->sbNumScores, list, &count);
            fn_8c044f0c(TEAM_RED, g_client->sbNumScores, list, &count);
        }
    } else {
        fn_8c044f0c(TEAM_FREE, g_client->sbNumScores, list, &count);
    }
    fn_8c044f0c(TEAM_SPECTATOR, g_client->sbNumScores, list, &count);

    numLocal = g_8c232be0.numLocalClients;
    if (numLocal == 1) {
        fn_8c04504c(fade, count, list);
    } else if (numLocal == 2) {
        fn_8c0457a8(fade, count, list);
    } else if (numLocal >= 3) {
        fn_8c045c46(fade, count, list);
    }
    return qtrue;
}

void fn_8c046300(void)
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

    fn_8c0af2bc(0, 0, 640, 480, 0xffffffff, g_8c17d7a0.blackShader);
    count = 0;
    if (g_8c17d7a0.gametype >= GT_TEAM) {
        if (g_8c228d64.teamScores[0] >= g_8c228d64.teamScores[1]) {
            fn_8c044f0c(TEAM_RED, g_8c228d64.numScores, list, &count);
            fn_8c044f0c(TEAM_BLUE, g_8c228d64.numScores, list, &count);
        } else {
            fn_8c044f0c(TEAM_BLUE, g_8c228d64.numScores, list, &count);
            fn_8c044f0c(TEAM_RED, g_8c228d64.numScores, list, &count);
        }
        fn_8c044f0c(TEAM_SPECTATOR, g_8c228d64.numScores, list, &count);
    } else {
        fn_8c044f0c(TEAM_FREE, g_8c228d64.numScores, list, &count);
        fn_8c044f0c(TEAM_SPECTATOR, g_8c228d64.numScores, list, &count);
    }

    y = 240 - count * 45 / 2;
    if (g_8c17d7a0.gametype >= GT_TEAM) {
        if (g_8c228d64.teamScores[0] == g_8c228d64.teamScores[1]) {
            s = va("Tied at %d", g_8c228d64.teamScores[0]);
        } else if (g_8c228d64.teamScores[0] > g_8c228d64.teamScores[1]) {
            s = va("Red leads %d to %d", g_8c228d64.teamScores[0], g_8c228d64.teamScores[1]);
        } else {
            s = va("Blue leads %d to %d", g_8c228d64.teamScores[1], g_8c228d64.teamScores[0]);
        }
        fn_8c0aef24(320, y - 105, &g_8c10d3e8, color, 9, s);
    }

    for (i = 0; i < count; i++) {
        score = list[i];
        ci = &g_8c17d7a0.clientinfo[score->client];
        isBot = ci->botSkill >= 1 && ci->botSkill <= 5;
        if (ci->team == TEAM_RED) {
            color = 0xd02020ff;
        } else if (ci->team == TEAM_BLUE) {
            color = 0x2020d0ff;
        } else {
            color = 0xa0a0a0ff;
        }
        if (i == 0) {
            if (g_8c17d7a0.gametype == GT_TOURNAMENT) {
                hdr = "PLAYER  SCORE  WINS";
                nameX = 55;
                scoreX = 365;
                winsX = 540;
            } else {
                hdr = "PLAYER  SCORE";
                nameX = 130;
                scoreX = 430;
            }
            fn_8c0aef24(320, y - 55, &g_8c10d6b8, 0x8888ffff, 8, hdr);
            fn_8c0aef24(320, y - 55, &g_8c10d690, 255, 8, hdr);
        }
        s = NULL;
        if (ci->team == TEAM_SPECTATOR) {
            s = "SPECTATOR";
        }
        if ((g_8c232be0.time & 512) && score->ping == -1) {
            s = "CONNECTING...";
        }
        if (!s) {
            fn_8c0af84c(ci->name, 32, 6, name);
            fn_8c0aef24(nameX, y, &g_8c10d3e8, color, 1539, name);
            fn_8c0aef24(scoreX, y, &g_8c10d3e8, color, 9, va("%d", score->score % 999));
            if (g_8c17d7a0.gametype == GT_TOURNAMENT) {
                fn_8c0aef24(winsX, y, &g_8c10d3e8, color, 9, va("%d/%d", ci->wins % 99, ci->losses % 99));
            }
        } else {
            fn_8c0aef24(nameX, y, &g_8c10d3e8, color, 3, s);
        }
        y += 45;
    }
}

void fn_8c046634(cg_t *cg)
{
    if (!g_8c228d64.numScores) {
        return;
    }
    if (cg->sbBlock > 0) {
        return;
    }
    if (!cg->sbFadeTime && !cg->sbHideTime) {
        cg->sbFadeTime = g_8c232be0.time;
        cg->sbNumScores = g_8c228d64.numScores;
    } else if (cg->sbFadeTime < 0 || cg->sbNumScores != g_8c228d64.numScores) {
        cg->sbRefresh = 1;
    }
    if (cg->pm_type == PM_DEAD) {
        cg->sbHideTime = 0x7fffffff;
    } else if (!cg->sbHideTime) {
        cg->sbHideTime = g_8c232be0.time + 4000;
    }
}

void fn_8c0466a4(cg_t *cg)
{
    if (cg->sbBlock > 0) {
        return;
    }
    fn_8c046634(cg);
    if (g_8c228d64.scoresRequestTime + 2000 < g_8c232be0.time) {
        g_8c228d64.scoresRequestTime = g_8c232be0.time;
        fn_8c04d614(&g_8c2d1370[cg->localClient], "score");
    }
}

void fn_8c0466e4(cg_t *cg)
{
    if (cg->sbFadeTime >= 0 && cg->sbHideTime) {
        cg->sbHideTime = g_8c232be0.time;
        cg->sbRefresh = 0;
    }
}

void fn_8c046740(cg_t *cg)
{
    cg->sbNumScores = 0;
    cg->sbFadeTime = 0;
    cg->sbRefresh = 0;
    cg->sbHideTime = 0;
}
