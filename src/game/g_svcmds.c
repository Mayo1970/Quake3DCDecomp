/* g_svcmds.c; the DC build keeps only entitylist, forceteam and addbot. */
#define NULL ((void *)0)
#define MAX_TOKEN_CHARS 1024

typedef enum {qfalse, qtrue} qboolean;

typedef enum {
    ET_GENERAL,
    ET_PLAYER,
    ET_ITEM,
    ET_MISSILE,
    ET_MOVER,
    ET_BEAM,
    ET_PORTAL,
    ET_SPEAKER,
    ET_PUSH_TRIGGER,
    ET_TELEPORT_TRIGGER,
    ET_INVISIBLE,
    ET_GRAPPLE
} entityType_t;

typedef enum {
    CON_DISCONNECTED,
    CON_CONNECTING,
    CON_CONNECTED
} clientConnected_t;

typedef struct gentity_s {
    int number;
    int eType;
    char pad1[0x1fc - 8];
    qboolean inuse;
    char *classname;
    char pad2[0x318 - 0x204];
} gentity_t;

typedef struct gclient_s {
    char pad1[0x1bc];
    clientConnected_t connected;
    char pad2[0x1e4 - 0x1c0];
    char netname[36];
    char pad3[0x2c0 - 0x208];
} gclient_t;

typedef struct {
    gclient_t *clients;
    char pad1[0xc - 4];
    int num_entities;
    char pad2[0x18 - 0x10];
    int maxclients;
} level_locals_t;

extern level_locals_t level;
extern gentity_t g_entities[];

int Q_stricmp(const char *s1, const char *s2);
int atoi(const char *s);
void Cmd_ArgvBuffer(int n, char *buffer, int bufferLength);
void Com_DPrintf(const char *fmt, ...);
void SetTeam(gentity_t *ent, char *s);
void Svcmd_AddBot_f(void);

void Svcmd_EntityList_f(void) {
    int e;
    gentity_t *check;

    check = g_entities + 1;
    for (e = 1; e < level.num_entities; e++, check++) {
        if (!check->inuse) {
            continue;
        }
        Com_DPrintf("%3i:", e);
        switch (check->eType) {
        case ET_GENERAL:
            Com_DPrintf("ET_GENERAL          ");
            break;
        case ET_PLAYER:
            Com_DPrintf("ET_PLAYER           ");
            break;
        case ET_ITEM:
            Com_DPrintf("ET_ITEM             ");
            break;
        case ET_MISSILE:
            Com_DPrintf("ET_MISSILE          ");
            break;
        case ET_MOVER:
            Com_DPrintf("ET_MOVER            ");
            break;
        case ET_BEAM:
            Com_DPrintf("ET_BEAM             ");
            break;
        case ET_PORTAL:
            Com_DPrintf("ET_PORTAL           ");
            break;
        case ET_SPEAKER:
            Com_DPrintf("ET_SPEAKER          ");
            break;
        case ET_PUSH_TRIGGER:
            Com_DPrintf("ET_PUSH_TRIGGER     ");
            break;
        case ET_TELEPORT_TRIGGER:
            Com_DPrintf("ET_TELEPORT_TRIGGER ");
            break;
        case ET_INVISIBLE:
            Com_DPrintf("ET_INVISIBLE        ");
            break;
        case ET_GRAPPLE:
            Com_DPrintf("ET_GRAPPLE          ");
            break;
        default:
            Com_DPrintf("%3i                 ", check->eType);
            break;
        }

        if (check->classname) {
            Com_DPrintf("%s", check->classname);
        }
        Com_DPrintf("\n");
    }
}

gclient_t *ClientForString(const char *s) {
    gclient_t *cl;
    int i;
    int idnum;

    if (s[0] >= '0' && s[0] <= '9') {
        idnum = atoi(s);
        if (idnum < 0 || idnum >= level.maxclients) {
            Com_DPrintf("Bad client slot: %i\n", idnum);
            return NULL;
        }

        cl = &level.clients[idnum];
        if (cl->connected == CON_DISCONNECTED) {
            Com_DPrintf("Client %i is not connected\n", idnum);
            return NULL;
        }
        return cl;
    }

    for (i = 0; i < level.maxclients; i++) {
        cl = &level.clients[i];
        if (cl->connected == CON_DISCONNECTED) {
            continue;
        }
        if (!Q_stricmp(cl->netname, s)) {
            return cl;
        }
    }

    Com_DPrintf("User %s is not on the server\n", s);

    return NULL;
}

void Svcmd_ForceTeam_f(void) {
    gclient_t *cl;
    char str[MAX_TOKEN_CHARS];

    Cmd_ArgvBuffer(1, str, sizeof(str));
    cl = ClientForString(str);
    if (!cl) {
        return;
    }

    Cmd_ArgvBuffer(2, str, sizeof(str));
    SetTeam(&g_entities[cl - level.clients], str);
}

qboolean ConsoleCommand(void) {
    char cmd[MAX_TOKEN_CHARS];

    Cmd_ArgvBuffer(0, cmd, sizeof(cmd));

    if (Q_stricmp(cmd, "entitylist") == 0) {
        Svcmd_EntityList_f();
        return qtrue;
    }

    if (Q_stricmp(cmd, "forceteam") == 0) {
        Svcmd_ForceTeam_f();
        return qtrue;
    }

    if (Q_stricmp(cmd, "addbot") == 0) {
        Svcmd_AddBot_f();
        return qtrue;
    }

    return qfalse;
}
