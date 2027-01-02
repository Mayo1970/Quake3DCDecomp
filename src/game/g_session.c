/* g_session.c; the DC build saves six session fields and can take a team from a red or blue model skin. */
#define NULL ((void *)0)
#define MAX_STRING_CHARS 1024
#define GT_FFA 0
#define GT_TOURNAMENT 1
#define GT_SINGLE_PLAYER 2
#define GT_TEAM 3
#define TEAM_FREE 0
#define TEAM_RED 1
#define TEAM_BLUE 2
#define TEAM_SPECTATOR 3
#define SPECTATOR_FREE 1
#define CON_CONNECTED 2

typedef enum {qfalse, qtrue} qboolean;
typedef int team_t;

typedef struct cvar_s {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    qboolean modified;
    int modificationCount;
    float value;
    int integer;
} cvar_t;

typedef struct {
    team_t sessionTeam;
    int spectatorTime;
    int spectatorState;
    int spectatorClient;
    int wins, losses;
} clientSession_t;

typedef struct gclient_s {
    char pad1[0x1bc];
    int connected;
    char pad2[0x244 - 0x1c0];
    clientSession_t sess;
    char pad3[0x2c0 - 0x25c];
} gclient_t;

typedef struct {
    gclient_t *clients;
    char pad1[0x18 - 4];
    int maxclients;
    char pad2[0x20 - 0x1c];
    int time;
    char pad3[0x40 - 0x24];
    qboolean newSession;
    char pad4[0x4c - 0x44];
    int numNonSpectatorClients;
} level_locals_t;

extern level_locals_t level;
extern cvar_t *g_gametype;
extern cvar_t *g_maxGameClients;

int atoi(const char *s);
int sscanf(const char *s, const char *format, ...);
char *strchr(const char *s, int c);
int Q_stricmp(const char *s1, const char *s2);
char *va(char *format, ...);
char *Info_ValueForKey(const char *s, const char *key);
void Cvar_Set(const char *var_name, const char *value);
void Cvar_VariableStringBuffer(const char *var_name, char *buffer, int bufsize);
team_t PickTeam(int ignoreClientNum);

void G_WriteClientSessionData(gclient_t *client) {
    const char *s;
    const char *var;

    s = va("%i %i %i %i %i %i",
           client->sess.sessionTeam,
           client->sess.spectatorTime,
           client->sess.spectatorState,
           client->sess.spectatorClient,
           client->sess.wins,
           client->sess.losses
          );

    var = va("session%i", client - level.clients);

    Cvar_Set(var, s);
}

void G_ReadSessionData(gclient_t *client) {
    char s[MAX_STRING_CHARS];
    const char *var;

    var = va("session%i", client - level.clients);
    Cvar_VariableStringBuffer(var, s, sizeof(s));

    sscanf(s, "%i %i %i %i %i %i",
           &client->sess.sessionTeam,
           &client->sess.spectatorTime,
           &client->sess.spectatorState,
           &client->sess.spectatorClient,
           &client->sess.wins,
           &client->sess.losses
          );
}

void G_InitSessionData(gclient_t *client, char *userinfo) {
    clientSession_t *sess;
    const char *value;
    char *p;

    sess = &client->sess;

    if (g_gametype->integer >= GT_TEAM) {
        value = Info_ValueForKey(userinfo, "team");
        if (value[0] == 'r') {
            sess->sessionTeam = TEAM_RED;
        } else if (value[0] == 'b') {
            sess->sessionTeam = TEAM_BLUE;
        } else {
            value = Info_ValueForKey(userinfo, "model");
            if ((p = strchr(value, '/')) != NULL) {
                if (!Q_stricmp(p + 1, "red")) {
                    sess->sessionTeam = TEAM_RED;
                } else if (!Q_stricmp(p + 1, "blue")) {
                    sess->sessionTeam = TEAM_BLUE;
                }
            } else {
                sess->sessionTeam = PickTeam(client - level.clients);
            }
        }
    } else {
        value = Info_ValueForKey(userinfo, "team");
        if (value[0] == 's') {
            sess->sessionTeam = TEAM_SPECTATOR;
        } else {
            switch (g_gametype->integer) {
            default:
            case GT_FFA:
            case GT_SINGLE_PLAYER:
                if (g_maxGameClients->integer > 0 &&
                    level.numNonSpectatorClients >= g_maxGameClients->integer) {
                    sess->sessionTeam = TEAM_SPECTATOR;
                } else {
                    sess->sessionTeam = TEAM_FREE;
                }
                break;
            case GT_TOURNAMENT:
                if (level.numNonSpectatorClients >= 2) {
                    sess->sessionTeam = TEAM_SPECTATOR;
                } else {
                    sess->sessionTeam = TEAM_FREE;
                }
                break;
            }
        }
    }

    sess->spectatorState = SPECTATOR_FREE;
    sess->spectatorTime = level.time;

    G_WriteClientSessionData(client);
}

void G_InitWorldSession(void) {
    char s[MAX_STRING_CHARS];
    int gt;

    Cvar_VariableStringBuffer("session", s, sizeof(s));
    gt = atoi(s);

    if (g_gametype->integer != gt) {
        level.newSession = qtrue;
    }
}

void G_WriteSessionData(void) {
    int i;

    Cvar_Set("session", va("%i", g_gametype->integer));

    for (i = 0; i < level.maxclients; i++) {
        if (level.clients[i].connected == CON_CONNECTED) {
            G_WriteClientSessionData(&level.clients[i]);
        }
    }
}
