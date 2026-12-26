/* ai_team.c; an older version than 1.17: no CTF task preferences, no strategy switch and no caps on defenders
   or attackers. */
#define NULL ((void *)0)
#define MAX_CLIENTS 4
#define MAX_INFO_STRING 1024
#define MAX_NETNAME 36
#define MAX_MESSAGE_SIZE 128
#define CS_PLAYERS 544
#define TEAM_SPECTATOR 3
#define GT_TEAM 3
#define GT_CTF 4
#define CTF_TEAM_RED 1
#define CHAT_TEAM 1
#define CMS_CHAT 1
#define TFL_DEFAULT 0x11c0fbe
#define random() (1.0f * rand() / 32767)

typedef float vec3_t[3];

typedef struct {
    vec3_t origin;
    int areanum;
    vec3_t mins, maxs;
    int entitynum;
    int number;
    int flags;
    int iteminfo;
} bot_goal_t;

typedef struct {
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    int pm_time;
    vec3_t origin;
    int unknown[103];
} playerState_t;

typedef struct {
    int inuse;
    int botthink_residual;
    int client;
    int entitynum;
    char unknown1[0x1784];
    float entergame_time;
    char unknown2[0xb0];
    int cs;
    char unknown3[0xcc];
    char teamleader[32];
    float askteamleader_time;
    float becometeamleader_time;
    float teamgiveorders_time;
    int numteammates;
    int redflagstatus;
    int blueflagstatus;
    int flagstatuschanged;
    int forceorders;
    int flagcarrier;
} bot_state_t;

extern int gametype;
extern bot_goal_t ctf_redflag;
extern bot_goal_t ctf_blueflag;

unsigned long strlen(const char *s);
char *strncpy(char *d, const char *s, unsigned long n);
int atoi(const char *s);
int rand(void);
int Q_stricmp(const char *s1, const char *s2);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *Info_ValueForKey(const char *s, const char *key);
int Cvar_VariableIntegerValue(const char *var_name);
void SV_GetConfigstring(int index, char *buffer, int bufferSize);
float AAS_Time(void);
int AAS_AreaTravelTimeToGoalArea(int areanum, vec3_t origin, int goalareanum, int travelflags);
void BotQueueConsoleMessage(int chatstate, int type, char *message);
void BotEnterChat(int chatstate, int client, int sendto);
void BotGetChatMessage(int chatstate, char *buf, int size);
int BotAI_GetClientState(int clientNum, playerState_t *state);
int BotPointAreaNum(vec3_t origin);
int BotCTFTeam(bot_state_t *bs);
int ClientFromName(char *name);
char *ClientName(int client, char *name, int size);
int BotSameTeam(bot_state_t *bs, int entnum);
void BotAI_BotInitialChat(bot_state_t *bs, char *type, ...);

int BotValidTeamLeader(bot_state_t *bs) {
    if (!strlen(bs->teamleader)) return 0;
    if (ClientFromName(bs->teamleader) == -1) return 0;
    return 1;
}

int BotNumTeamMates(bot_state_t *bs) {
    int i, numplayers;
    char buf[MAX_INFO_STRING];
    static int maxclients;

    if (!maxclients)
        maxclients = Cvar_VariableIntegerValue("sv_maxclients");

    numplayers = 0;
    for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
        SV_GetConfigstring(CS_PLAYERS + i, buf, sizeof(buf));
        if (!strlen(buf) || !strlen(Info_ValueForKey(buf, "n"))) continue;
        if (atoi(Info_ValueForKey(buf, "t")) == TEAM_SPECTATOR) continue;
        if (BotSameTeam(bs, i)) {
            numplayers++;
        }
    }
    return numplayers;
}

int BotClientTravelTimeToGoal(int client, bot_goal_t *goal) {
    playerState_t ps;
    int areanum;

    BotAI_GetClientState(client, &ps);
    areanum = BotPointAreaNum(ps.origin);
    if (!areanum) return 1;
    return AAS_AreaTravelTimeToGoalArea(areanum, ps.origin, goal->areanum, TFL_DEFAULT);
}

int BotSortTeamMatesByBaseTravelTime(bot_state_t *bs, int *teammates, int maxteammates) {
    int i, j, k, numteammates, traveltime;
    char buf[MAX_INFO_STRING];
    static int maxclients;
    int traveltimes[MAX_CLIENTS];
    bot_goal_t *goal;

    if (BotCTFTeam(bs) == CTF_TEAM_RED) goal = &ctf_redflag;
    else goal = &ctf_blueflag;

    if (!maxclients)
        maxclients = Cvar_VariableIntegerValue("sv_maxclients");

    numteammates = 0;
    for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
        SV_GetConfigstring(CS_PLAYERS + i, buf, sizeof(buf));
        if (!strlen(buf) || !strlen(Info_ValueForKey(buf, "n"))) continue;
        if (atoi(Info_ValueForKey(buf, "t")) == TEAM_SPECTATOR) continue;
        if (BotSameTeam(bs, i)) {
            traveltime = BotClientTravelTimeToGoal(i, goal);
            for (j = 0; j < numteammates; j++) {
                if (traveltime < traveltimes[j]) {
                    for (k = numteammates; k > j; k--) {
                        traveltimes[k] = traveltimes[k - 1];
                        teammates[k] = teammates[k - 1];
                    }
                    traveltimes[j] = traveltime;
                    teammates[j] = i;
                    break;
                }
            }
            if (j >= numteammates) {
                traveltimes[j] = traveltime;
                teammates[j] = i;
            }
            numteammates++;
            if (numteammates >= maxteammates) break;
        }
    }
    return numteammates;
}

void BotSayTeamOrder(bot_state_t *bs, int toclient) {
    char teamchat[MAX_MESSAGE_SIZE];
    char buf[MAX_MESSAGE_SIZE];
    char name[MAX_NETNAME];

    if (bs->client == toclient) {
        BotGetChatMessage(bs->cs, buf, sizeof(buf));
        ClientName(bs->client, name, sizeof(name));
        Com_sprintf(teamchat, sizeof(teamchat), "(%s): %s", name, buf);
        BotQueueConsoleMessage(bs->cs, CMS_CHAT, teamchat);
    }
    else {
        BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
    }
}

void BotCTFOrders_BothFlagsNotAtBase(bot_state_t *bs) {
    int numteammates, defenders, attackers, i, other;
    int teammates[MAX_CLIENTS];
    char name[MAX_NETNAME], carriername[MAX_NETNAME];

    numteammates = BotSortTeamMatesByBaseTravelTime(bs, teammates, sizeof(teammates));
    switch (bs->numteammates) {
        case 1: break;
        case 2:
        {
            if (teammates[0] != bs->flagcarrier) other = teammates[0];
            else other = teammates[1];
            ClientName(other, name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_getflag", name, NULL);
            BotSayTeamOrder(bs, other);
            break;
        }
        case 3:
        {
            if (teammates[0] != bs->flagcarrier) other = teammates[0];
            else other = teammates[1];
            ClientName(other, name, sizeof(name));
            ClientName(bs->flagcarrier, carriername, sizeof(carriername));
            if (bs->flagcarrier == bs->client) {
                BotAI_BotInitialChat(bs, "cmd_accompanyme", name, NULL);
            }
            else {
                BotAI_BotInitialChat(bs, "cmd_accompany", name, carriername, NULL);
            }
            BotSayTeamOrder(bs, other);
            if (teammates[2] != bs->flagcarrier) other = teammates[2];
            else other = teammates[1];
            ClientName(other, name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_getflag", name, NULL);
            BotSayTeamOrder(bs, other);
            break;
        }
        default:
        {
            defenders = (int) (float) numteammates * 0.4 + 0.5;
            attackers = (int) (float) numteammates * 0.5 + 0.5;
            ClientName(bs->flagcarrier, carriername, sizeof(carriername));
            for (i = 0; i < defenders; i++) {
                if (teammates[i] == bs->flagcarrier) {
                    continue;
                }
                ClientName(teammates[i], name, sizeof(name));
                if (bs->flagcarrier == bs->client) {
                    BotAI_BotInitialChat(bs, "cmd_accompanyme", name, NULL);
                }
                else {
                    BotAI_BotInitialChat(bs, "cmd_accompany", name, carriername, NULL);
                }
                BotSayTeamOrder(bs, teammates[i]);
            }
            for (i = 0; i < attackers; i++) {
                if (teammates[numteammates - i - 1] == bs->flagcarrier) {
                    continue;
                }
                ClientName(teammates[numteammates - i - 1], name, sizeof(name));
                BotAI_BotInitialChat(bs, "cmd_getflag", name, NULL);
                BotSayTeamOrder(bs, teammates[numteammates - i - 1]);
            }
            break;
        }
    }
}

void BotCTFOrders_FlagNotAtBase(bot_state_t *bs) {
    int numteammates, defenders, attackers, i;
    int teammates[MAX_CLIENTS];
    char name[MAX_NETNAME];

    numteammates = BotSortTeamMatesByBaseTravelTime(bs, teammates, sizeof(teammates));
    switch (bs->numteammates) {
        case 1: break;
        case 2:
        {
            ClientName(teammates[0], name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_defendbase", name, NULL);
            BotSayTeamOrder(bs, teammates[0]);
            ClientName(teammates[1], name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_getflag", name, NULL);
            BotSayTeamOrder(bs, teammates[1]);
            break;
        }
        case 3:
        {
            ClientName(teammates[0], name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_defendbase", name, NULL);
            BotSayTeamOrder(bs, teammates[0]);
            ClientName(teammates[1], name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_getflag", name, NULL);
            BotSayTeamOrder(bs, teammates[1]);
            ClientName(teammates[2], name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_getflag", name, NULL);
            BotSayTeamOrder(bs, teammates[2]);
            break;
        }
        default:
        {
            defenders = (int) (float) numteammates * 0.3 + 0.5;
            attackers = (int) (float) numteammates * 0.5 + 0.5;
            for (i = 0; i < defenders; i++) {
                ClientName(teammates[i], name, sizeof(name));
                BotAI_BotInitialChat(bs, "cmd_defendbase", name, NULL);
                BotSayTeamOrder(bs, teammates[i]);
            }
            for (i = 0; i < attackers; i++) {
                ClientName(teammates[numteammates - i - 1], name, sizeof(name));
                BotAI_BotInitialChat(bs, "cmd_getflag", name, NULL);
                BotSayTeamOrder(bs, teammates[numteammates - i - 1]);
            }
            break;
        }
    }
}

void BotCTFOrders_EnemyFlagNotAtBase(bot_state_t *bs) {
    int numteammates, defenders, attackers, i, other;
    int teammates[MAX_CLIENTS];
    char name[MAX_NETNAME], carriername[MAX_NETNAME];

    numteammates = BotSortTeamMatesByBaseTravelTime(bs, teammates, sizeof(teammates));
    switch (numteammates) {
        case 1: break;
        case 2:
        {
            if (teammates[0] == bs->flagcarrier) other = teammates[1];
            else other = teammates[0];
            ClientName(other, name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_defendbase", name, NULL);
            BotSayTeamOrder(bs, other);
            break;
        }
        case 3:
        {
            if (teammates[0] != bs->flagcarrier) other = teammates[0];
            else other = teammates[1];
            ClientName(other, name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_defendbase", name, NULL);
            BotSayTeamOrder(bs, other);
            if (teammates[2] != bs->flagcarrier) other = teammates[2];
            else other = teammates[1];
            ClientName(other, name, sizeof(name));
            ClientName(bs->flagcarrier, carriername, sizeof(carriername));
            if (bs->flagcarrier == bs->client) {
                BotAI_BotInitialChat(bs, "cmd_accompanyme", name, NULL);
            }
            else {
                BotAI_BotInitialChat(bs, "cmd_accompany", name, carriername, NULL);
            }
            BotSayTeamOrder(bs, other);
            break;
        }
        default:
        {
            defenders = (int) (float) numteammates * 0.4 + 0.5;
            attackers = (int) (float) numteammates * 0.5 + 0.5;
            for (i = 0; i < defenders; i++) {
                if (teammates[i] == bs->flagcarrier) {
                    continue;
                }
                ClientName(teammates[i], name, sizeof(name));
                BotAI_BotInitialChat(bs, "cmd_defendbase", name, NULL);
                BotSayTeamOrder(bs, teammates[i]);
            }
            ClientName(bs->flagcarrier, carriername, sizeof(carriername));
            for (i = 0; i < attackers; i++) {
                if (teammates[numteammates - i - 1] == bs->flagcarrier) {
                    continue;
                }
                ClientName(teammates[numteammates - i - 1], name, sizeof(name));
                if (bs->flagcarrier == bs->client) {
                    BotAI_BotInitialChat(bs, "cmd_accompanyme", name, NULL);
                }
                else {
                    BotAI_BotInitialChat(bs, "cmd_accompany", name, carriername, NULL);
                }
                BotSayTeamOrder(bs, teammates[numteammates - i - 1]);
            }
            break;
        }
    }
}

void BotCTFOrders_BothFlagsAtBase(bot_state_t *bs) {
    int numteammates, defenders, attackers, i;
    int teammates[MAX_CLIENTS];
    char name[MAX_NETNAME];

    numteammates = BotSortTeamMatesByBaseTravelTime(bs, teammates, sizeof(teammates));
    switch (numteammates) {
        case 1: break;
        case 2:
        {
            ClientName(teammates[0], name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_defendbase", name, NULL);
            BotSayTeamOrder(bs, teammates[0]);
            ClientName(teammates[1], name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_getflag", name, NULL);
            BotSayTeamOrder(bs, teammates[1]);
            break;
        }
        case 3:
        {
            ClientName(teammates[0], name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_defendbase", name, NULL);
            BotSayTeamOrder(bs, teammates[0]);
            ClientName(teammates[1], name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_defendbase", name, NULL);
            BotSayTeamOrder(bs, teammates[1]);
            ClientName(teammates[2], name, sizeof(name));
            BotAI_BotInitialChat(bs, "cmd_getflag", name, NULL);
            BotSayTeamOrder(bs, teammates[2]);
            break;
        }
        default:
        {
            defenders = (int) (float) numteammates * 0.5 + 0.5;
            attackers = (int) (float) numteammates * 0.3 + 0.5;
            for (i = 0; i < defenders; i++) {
                ClientName(teammates[i], name, sizeof(name));
                BotAI_BotInitialChat(bs, "cmd_defendbase", name, NULL);
                BotSayTeamOrder(bs, teammates[i]);
            }
            for (i = 0; i < attackers; i++) {
                ClientName(teammates[numteammates - i - 1], name, sizeof(name));
                BotAI_BotInitialChat(bs, "cmd_getflag", name, NULL);
                BotSayTeamOrder(bs, teammates[numteammates - i - 1]);
            }
            break;
        }
    }
}

void BotTeamOrders(bot_state_t *bs) {
    (void)bs;
}

void BotTeamAI(bot_state_t *bs) {
    int numteammates, flagstatus;
    char netname[MAX_NETNAME];

    if (gametype != GT_TEAM && gametype != GT_CTF) return;
    if (!BotValidTeamLeader(bs)) {
        if (!bs->askteamleader_time && !bs->becometeamleader_time) {
            if (bs->entergame_time + 10 > AAS_Time()) {
                bs->askteamleader_time = AAS_Time() + 5 + random() * 10;
            }
            else {
                bs->becometeamleader_time = AAS_Time() + 5 + random() * 10;
            }
        }
        if (bs->askteamleader_time && bs->askteamleader_time < AAS_Time()) {
            BotAI_BotInitialChat(bs, "whoisteamleader", NULL);
            BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
            bs->askteamleader_time = 0;
            bs->becometeamleader_time = AAS_Time() + 15 + random() * 10;
        }
        if (bs->becometeamleader_time && bs->becometeamleader_time < AAS_Time()) {
            BotAI_BotInitialChat(bs, "iamteamleader", NULL);
            BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
            ClientName(bs->client, netname, sizeof(netname));
            strncpy(bs->teamleader, netname, sizeof(bs->teamleader));
            bs->teamleader[sizeof(bs->teamleader)] = '\0';
            bs->becometeamleader_time = 0;
        }
        return;
    }
    bs->askteamleader_time = 0;
    bs->becometeamleader_time = 0;

    ClientName(bs->client, netname, sizeof(netname));
    if (Q_stricmp(netname, bs->teamleader) != 0) return;
    numteammates = BotNumTeamMates(bs);
    switch (gametype) {
        case GT_TEAM:
        {
            if (bs->numteammates != numteammates || bs->forceorders) {
                bs->teamgiveorders_time = AAS_Time();
                bs->numteammates = numteammates;
                bs->forceorders = 0;
            }
            if (bs->teamgiveorders_time < AAS_Time() - 5) {
                BotTeamOrders(bs);
                bs->teamgiveorders_time = 0;
            }
            break;
        }
        case GT_CTF:
        {
            if (bs->numteammates != numteammates || bs->flagstatuschanged || bs->forceorders) {
                bs->teamgiveorders_time = AAS_Time();
                bs->numteammates = numteammates;
                bs->flagstatuschanged = 0;
                bs->forceorders = 0;
            }
            if (bs->teamgiveorders_time && bs->teamgiveorders_time < AAS_Time() - 3) {
                if (BotCTFTeam(bs) == CTF_TEAM_RED) flagstatus = bs->redflagstatus * 2 + bs->blueflagstatus;
                else flagstatus = bs->blueflagstatus * 2 + bs->redflagstatus;
                switch (flagstatus) {
                    case 0: BotCTFOrders_BothFlagsAtBase(bs); break;
                    case 1: BotCTFOrders_EnemyFlagNotAtBase(bs); break;
                    case 2: BotCTFOrders_FlagNotAtBase(bs); break;
                    case 3: BotCTFOrders_BothFlagsNotAtBase(bs); break;
                }
                bs->teamgiveorders_time = 0;
            }
            break;
        }
    }
}
