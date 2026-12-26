/* ai_cmd.c; an older version than 1.17: no CTF task preferences, no GFL_DROPPED check and shorter CTF and key area times. */
#define ADDRESSEE 2
#define CHAT_TEAM 1
#define CONTENTS_PLAYERCLIP 65536
#define CONTENTS_SOLID 1
#define CS_PLAYERS 544
#define CTF_GETFLAG_TIME 240
#define CTF_RETURNFLAG_TIME 180
#define CTF_RUSHBASE_TIME 120
#define CTF_TEAM_BLUE 2
#define CTF_TEAM_RED 1
#define ENEMY 4
#define FLAG 1
#define ITEM 3
#define KEYAREA 5
#define LTG_CAMP 7
#define LTG_CAMPORDER 8
#define LTG_DEFENDKEYAREA 3
#define LTG_GETFLAG 4
#define LTG_GETITEM 10
#define LTG_KILL 11
#define LTG_PATROL 9
#define LTG_RETURNFLAG 6
#define LTG_RUSHBASE 5
#define LTG_TEAMACCOMPANY 2
#define LTG_TEAMHELP 1
#define MAX_INFO_STRING 1024
#define MAX_MESSAGE_SIZE 128
#define MAX_NETNAME 36
#define MORE 6
#define MSG_ACCOMPANY 4
#define MSG_CAMP 20
#define MSG_CHECKPOINT 21
#define MSG_CREATENEWFORMATION 15
#define MSG_CTF 300
#define MSG_DEFENDKEYAREA 5
#define MSG_DISMISS 19
#define MSG_DOFORMATION 18
#define MSG_ENTERGAME 2
#define MSG_EVERYONE 101
#define MSG_FOREVER 107
#define MSG_FORMATIONPOSITION 16
#define MSG_FORMATIONSPACE 17
#define MSG_GETFLAG 7
#define MSG_GETITEM 24
#define MSG_HELP 3
#define MSG_JOINSUBTEAM 13
#define MSG_KILL 25
#define MSG_LEADTHEWAY 23
#define MSG_LEAVESUBTEAM 14
#define MSG_ME 100
#define MSG_MINUTES 105
#define MSG_MULTIPLENAMES 102
#define MSG_PATROL 22
#define MSG_RETURNFLAG 27
#define MSG_RUSHBASE 6
#define MSG_SECONDS 106
#define MSG_STARTTEAMLEADERSHIP 8
#define MSG_STOPTEAMLEADERSHIP 9
#define MSG_WAIT 11
#define MSG_WHATAREYOUDOING 12
#define MSG_WHATISMYCOMMAND 28
#define MSG_WHEREAREYOU 26
#define MSG_WHICHTEAM 29
#define MSG_WHOISTEAMLAEDER 10
#define MTCONTEXT_ADDRESSEE 32
#define MTCONTEXT_CTF 256
#define MTCONTEXT_ENTERGAME 2
#define MTCONTEXT_INITIALTEAMCHAT 4
#define MTCONTEXT_PATROLKEYAREA 64
#define MTCONTEXT_TEAMMATE 16
#define MTCONTEXT_TIME 8
#define NAME 6
#define NETNAME 0
#define NUMBER 5
#define PATROL_LOOP 1
#define PATROL_REVERSE 2
#define POSITION 5
#define PRT_MESSAGE 1
#define ST_ADDRESSED 2
#define ST_BACK 512
#define ST_CAPTUREDFLAG 8192
#define ST_FEET 8
#define ST_GOTFLAG 4096
#define ST_HERE 32
#define ST_I 128
#define ST_MORE 256
#define ST_NEARITEM 1
#define ST_RETURNEDFLAG 16384
#define ST_REVERSE 1024
#define ST_SOMEONE 2048
#define ST_THERE 64
#define ST_TIME 16
#define TEAMMATE 4
#define TEAMNAME 4
#define TEAM_ACCOMPANY_TIME 600
#define TEAM_CAMP_TIME 600
#define TEAM_DEFENDKEYAREA_TIME 240
#define TEAM_GETITEM_TIME 60
#define TEAM_HELP_TIME 60
#define TEAM_KILL_SOMEONE 180
#define TEAM_LEAD_TIME 600
#define TEAM_PATROL_TIME 600
#define TFL_DEFAULT 18616254
#define TIME 6
#define GT_CTF 4
#define MAX_MATCHVARIABLES 8
#define NULL ((void *)0)
#define strcpy _builtin_strcpy
#define MAX_CLIENTS 4
#define random() (1.0f * rand() / 32767)
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
#define VectorSubtract(a,b,c) ((c)[0]=(a)[0]-(b)[0],(c)[1]=(a)[1]-(b)[1],(c)[2]=(a)[2]-(b)[2])
#define VectorClear(a) ((a)[0]=(a)[1]=(a)[2]=0)
#define VectorSet(v, x, y, z) ((v)[0]=(x), (v)[1]=(y), (v)[2]=(z))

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

typedef struct bot_waypoint_s {
    int inuse;
    char name[32];
    bot_goal_t goal;
    struct bot_waypoint_s *next, *prev;
} bot_waypoint_t;

typedef struct {
    char offset;
    int length;
} bot_matchvariable_t;

typedef struct {
    char string[MAX_MESSAGE_SIZE];
    int type;
    int subtype;
    bot_matchvariable_t variables[MAX_MATCHVARIABLES];
} bot_match_t;

typedef struct {
    vec3_t normal;
    float dist;
    unsigned char type;
    unsigned char signbits;
    unsigned char pad[2];
} cplane_t;

typedef struct {
    char name[16];
    int flags;
    int value;
} bsp_surface_t;

typedef struct {
    int allsolid;
    int startsolid;
    float fraction;
    vec3_t endpos;
    cplane_t plane;
    float exp_dist;
    int sidenum;
    bsp_surface_t surface;
    int contents;
    int ent;
} bsp_trace_t;

typedef struct {
    int valid;
    int type;
    int flags;
    float ltime;
    float update_time;
    int number;
    vec3_t origin;
    vec3_t angles;
    vec3_t old_origin;
    vec3_t lastvisorigin;
    vec3_t mins;
    vec3_t maxs;
    int groundent;
    int solid;
    int modelindex;
    int modelindex2;
    int frame;
    int event;
    int eventParm;
    int powerups;
    int weapon;
    int legsAnim;
    int torsoAnim;
} aas_entityinfo_t;

typedef struct {
    int inuse;
    int botthink_residual;
    int client;
    int entitynum;
    char unknown1[0x1300];
    float thinktime;
    vec3_t origin;
    vec3_t velocity;
    int presencetype;
    vec3_t eye;
    int areanum;
    char unknown2[0x448];
    int chatto;
    char unknown3[0x58];
    float defendaway_time;
    float defendaway_range;
    float rushbaseaway_time;
    float ctfroam_time;
    float killedenemy_time;
    float arrive_time;
    char unknown4[0x40];
    int character;
    int ms;
    int gs;
    int cs;
    int ws;
    int enemy;
    char unknown5[0x2c];
    int ltgtype;
    int teammate;
    bot_goal_t teamgoal;
    float teammessage_time;
    float teamgoal_time;
    float teammatevisible_time;
    int lead_teammate;
    bot_goal_t lead_teamgoal;
    float lead_time;
    float leadvisible_time;
    float leadmessage_time;
    float leadbackup_time;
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
    char subteam[32];
    float formation_dist;
    char unknown6[0x9c];
    bot_waypoint_t *checkpoints;
    bot_waypoint_t *patrolpoints;
    bot_waypoint_t *curpatrolpoint;
    int patrolflags;
} bot_state_t;

extern int gametype;
extern bot_goal_t ctf_redflag;
extern bot_goal_t ctf_blueflag;

unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, unsigned long n);
void fn_8c055d78(void *dest, const void *src, int count);
int atoi(const char *s);
double atof(const char *s);
int rand(void);
int sscanf(const char *s, const char *fmt, ...);
int Q_stricmp(const char *s1, const char *s2);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *stristr(char *str, char *charset);
int Cvar_VariableIntegerValue(const char *var_name);
void SV_GetConfigstring(int index, char *buffer, int bufferSize);
float AAS_Time(void);
int AAS_AreaReachability(int areanum);
int AAS_AreaTravelTimeToGoalArea(int areanum, vec3_t origin, int goalareanum, int travelflags);
void BotEnterChat(int chatstate, int client, int sendto);
int BotFindMatch(char *str, bot_match_t *match, unsigned long context);
void BotMatchVariable(bot_match_t *match, int variable, char *buf, int size);
int BotGetLevelItemGoal(int index, char *classname, bot_goal_t *goal);
void BotGoalName(int number, char *name, int size);
void EA_SayTeam(int client, char *str);
int BotPointAreaNum(vec3_t origin);
int BotCTFTeam(bot_state_t *bs);
int ClientFromName(char *name);
char *ClientName(int client, char *name, int size);
char *EasyClientName(int client, char *buf, int size);
int BotSameTeam(bot_state_t *bs, int entnum);
int TeamPlayIsOn(void);
float VectorLength(const vec3_t v);
void BotEntityInfo(int entnum, aas_entityinfo_t *info);
void BotAI_Trace(bsp_trace_t *bsptrace, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask);
void BotAI_BotInitialChat(bot_state_t *bs, char *type, ...);
void BotAI_Print(int type, char *fmt, ...);
bot_waypoint_t *BotFindWayPoint(bot_waypoint_t *waypoints, char *name);
bot_waypoint_t *BotCreateWayPoint(char *name, vec3_t origin, int areanum);
void BotFreeWaypoints(bot_waypoint_t *wp);

int BotGetItemTeamGoal(char *goalname, bot_goal_t *goal) {
	int i;

	if (!strlen(goalname)) return 0;
	i = -1;
	do {
		i = BotGetLevelItemGoal(i, goalname, goal);
		if (i > 0) {
			return 1;
		}
	} while(i > 0);
	return 0;
}

int BotGetMessageTeamGoal(bot_state_t *bs, char *goalname, bot_goal_t *goal) {
	bot_waypoint_t *cp;

	if (BotGetItemTeamGoal(goalname, goal)) return 1;

	cp = BotFindWayPoint(bs->checkpoints, goalname);
	if (cp) {
		fn_8c055d78(goal, &cp->goal, sizeof(bot_goal_t));
		return 1;
	}
	return 0;
}

float BotGetTime(bot_match_t *match) {
	bot_match_t timematch;
	char timestring[MAX_MESSAGE_SIZE];
	float t;

	if (match->subtype & ST_TIME) {

		BotMatchVariable(match, TIME, timestring, MAX_MESSAGE_SIZE);

		if (BotFindMatch(timestring, &timematch, MTCONTEXT_TIME)) {
			if (timematch.type == MSG_FOREVER) {
				t = 99999999;
			}
			else {
				BotMatchVariable(&timematch, TIME, timestring, MAX_MESSAGE_SIZE);
				if (timematch.type == MSG_MINUTES) t = atof(timestring) * 60;
				else if (timematch.type == MSG_SECONDS) t = atof(timestring);
				else t = 0;
			}

			if (t > 0) return AAS_Time() + t;
		}
	}
	return 0;
}

int FindClientByName(char *name) {
	int i;
	char buf[MAX_INFO_STRING];
	static int maxclients;

	if (!maxclients)
		maxclients = Cvar_VariableIntegerValue("sv_maxclients");
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		ClientName(i, buf, sizeof(buf));
		if (!Q_stricmp(buf, name)) return i;
	}
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		ClientName(i, buf, sizeof(buf));
		if (stristr(buf, name)) return i;
	}
	return -1;
}

int FindEnemyByName(bot_state_t *bs, char *name) {
	int i;
	char buf[MAX_INFO_STRING];
	static int maxclients;

	if (!maxclients)
		maxclients = Cvar_VariableIntegerValue("sv_maxclients");
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		if (BotSameTeam(bs, i)) continue;
		ClientName(i, buf, sizeof(buf));
		if (!Q_stricmp(buf, name)) return i;
	}
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		if (BotSameTeam(bs, i)) continue;
		ClientName(i, buf, sizeof(buf));
		if (stristr(buf, name)) return i;
	}
	return -1;
}

int NumPlayersOnSameTeam(bot_state_t *bs) {
	int i, num;
	char buf[MAX_INFO_STRING];
	static int maxclients;

	if (!maxclients)
		maxclients = Cvar_VariableIntegerValue("sv_maxclients");

	num = 0;
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		SV_GetConfigstring(CS_PLAYERS+i, buf, MAX_INFO_STRING);
		if (strlen(buf)) {
			if (BotSameTeam(bs, i+1)) num++;
		}
	}
	return num;
}

int BotGetPatrolWaypoints(bot_state_t *bs, bot_match_t *match) {
	char keyarea[MAX_MESSAGE_SIZE];
	int patrolflags;
	bot_waypoint_t *wp, *newwp, *newpatrolpoints;
	bot_match_t keyareamatch;
	bot_goal_t goal;

	newpatrolpoints = NULL;
	patrolflags = 0;

	BotMatchVariable(match, KEYAREA, keyarea, MAX_MESSAGE_SIZE);

	while(1) {
		if (!BotFindMatch(keyarea, &keyareamatch, MTCONTEXT_PATROLKEYAREA)) {
			EA_SayTeam(bs->client, "what do you say?");
			BotFreeWaypoints(newpatrolpoints);
			bs->patrolpoints = NULL;
			return 0;
		}
		BotMatchVariable(&keyareamatch, KEYAREA, keyarea, MAX_MESSAGE_SIZE);
		if (!BotGetMessageTeamGoal(bs, keyarea, &goal)) {

			BotFreeWaypoints(newpatrolpoints);
			bs->patrolpoints = NULL;
			return 0;
		}

		newwp = BotCreateWayPoint(keyarea, goal.origin, goal.areanum);

		newwp->next = NULL;
		for (wp = newpatrolpoints; wp && wp->next; wp = wp->next);
		if (!wp) {
			newpatrolpoints = newwp;
			newwp->prev = NULL;
		}
		else {
			wp->next = newwp;
			newwp->prev = wp;
		}

		if (keyareamatch.subtype & ST_BACK) {
			patrolflags = PATROL_LOOP;
			break;
		}
		else if (keyareamatch.subtype & ST_REVERSE) {
			patrolflags = PATROL_REVERSE;
			break;
		}
		else if (keyareamatch.subtype & ST_MORE) {
			BotMatchVariable(&keyareamatch, MORE, keyarea, MAX_MESSAGE_SIZE);
		}
		else {
			break;
		}
	}

	if (!newpatrolpoints || !newpatrolpoints->next) {
		EA_SayTeam(bs->client, "I need more key points to patrol\n");
		BotFreeWaypoints(newpatrolpoints);
		newpatrolpoints = NULL;
		return 0;
	}

	BotFreeWaypoints(bs->patrolpoints);
	bs->patrolpoints = newpatrolpoints;

	bs->curpatrolpoint = bs->patrolpoints;
	bs->patrolflags = patrolflags;

	return 1;
}

int BotAddressedToBot(bot_state_t *bs, bot_match_t *match) {
	char addressedto[MAX_MESSAGE_SIZE];
	char netname[MAX_MESSAGE_SIZE];
	char name[MAX_MESSAGE_SIZE];
	char botname[128];
	int client;
	bot_match_t addresseematch;

	BotMatchVariable(match, NETNAME, netname, sizeof(netname));
	client = ClientFromName(netname);
	if (client < 0) return 0;
	if (!BotSameTeam(bs, client)) return 0;

	if (match->subtype & ST_ADDRESSED) {
		BotMatchVariable(match, ADDRESSEE, addressedto, sizeof(addressedto));

		ClientName(bs->client, botname, 128);

		while(BotFindMatch(addressedto, &addresseematch, MTCONTEXT_ADDRESSEE)) {
			if (addresseematch.type == MSG_EVERYONE) {
				return 1;
			}
			else if (addresseematch.type == MSG_MULTIPLENAMES) {
				BotMatchVariable(&addresseematch, TEAMMATE, name, sizeof(name));
				if (strlen(name)) {
					if (stristr(botname, name)) return 1;
					if (stristr(bs->subteam, name)) return 1;
				}
				BotMatchVariable(&addresseematch, MORE, addressedto, MAX_MESSAGE_SIZE);
			}
			else {
				BotMatchVariable(&addresseematch, TEAMMATE, name, MAX_MESSAGE_SIZE);
				if (strlen(name)) {
					if (stristr(botname, name)) return 1;
					if (stristr(bs->subteam, name)) return 1;
				}
				break;
			}
		}

		return 0;
	}
	else {

		if (random() > (float ) 1.0 / (NumPlayersOnSameTeam(bs)-1)) return 0;
	}
	return 1;
}

int BotGPSToPosition(char *buf, vec3_t position) {
	int i, j = 0;
	int num, sign;

	for (i = 0; i < 3; i++) {
		num = 0;
		while(buf[j] == ' ') j++;
		if (buf[j] == '-') {
			j++;
			sign = -1;
		}
		else {
			sign = 1;
		}
		while (buf[j]) {
			if (buf[j] >= '0' && buf[j] <= '9') {
				num = num * 10 + buf[j] - '0';
				j++;
			}
			else {
				j++;
				break;
			}
		}
		BotAI_Print(PRT_MESSAGE, "%d\n", sign * num);
		position[i] = (float) sign * num;
	}
	return 1;
}

void BotMatch_HelpAccompany(bot_state_t *bs, bot_match_t *match) {
	int client, other, areanum;
	char teammate[MAX_MESSAGE_SIZE], netname[MAX_MESSAGE_SIZE];
	char itemname[MAX_MESSAGE_SIZE];
	bot_match_t teammatematch;
	aas_entityinfo_t entinfo;

	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	BotMatchVariable(match, TEAMMATE, teammate, sizeof(teammate));

	if (BotFindMatch(teammate, &teammatematch, MTCONTEXT_TEAMMATE) &&

			teammatematch.type == MSG_ME) {

		BotMatchVariable(match, NETNAME, netname, sizeof(netname));
		client = ClientFromName(netname);
		other = 0;
	}
	else {

		client = FindClientByName(teammate);

		if (client == bs->client) {
			other = 0;
		}
		else if (!BotSameTeam(bs, client)) {

			return;
		}
		else {
			other = 1;
		}
	}

	if (client < 0) {
		if (other) BotAI_BotInitialChat(bs, "whois", teammate, NULL);
		else BotAI_BotInitialChat(bs, "whois", netname, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
		return;
	}

	if (client == bs->client) {
		return;
	}

	bs->teamgoal.entitynum = -1;
	BotEntityInfo(client, &entinfo);

	if (entinfo.valid) {
		areanum = BotPointAreaNum(entinfo.origin);
		if (areanum && AAS_AreaReachability(areanum)) {
			bs->teamgoal.entitynum = client;
			bs->teamgoal.areanum = areanum;
			VectorCopy(entinfo.origin, bs->teamgoal.origin);
			VectorSet(bs->teamgoal.mins, -8, -8, -8);
			VectorSet(bs->teamgoal.maxs, 8, 8, 8);
		}
	}

	if (bs->teamgoal.entitynum < 0) {

		if (match->subtype & ST_NEARITEM) {

			BotMatchVariable(match, ITEM, itemname, sizeof(itemname));

			if (!BotGetMessageTeamGoal(bs, itemname, &bs->teamgoal)) {

				return;
			}
		}
	}

	if (bs->teamgoal.entitynum < 0) {
		if (other) BotAI_BotInitialChat(bs, "whereis", teammate, NULL);
		else BotAI_BotInitialChat(bs, "whereareyou", netname, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
		return;
	}

	bs->teammate = client;

	bs->teammatevisible_time = AAS_Time();

	bs->teammessage_time = AAS_Time() + 2 * random();

	bs->teamgoal_time = BotGetTime(match);

	if (match->type == MSG_HELP) {
		bs->ltgtype = LTG_TEAMHELP;
		if (!bs->teamgoal_time) bs->teamgoal_time = AAS_Time() + TEAM_HELP_TIME;
	}
	else {
		bs->ltgtype = LTG_TEAMACCOMPANY;
		if (!bs->teamgoal_time) bs->teamgoal_time = AAS_Time() + TEAM_ACCOMPANY_TIME;
		bs->formation_dist = 3.5 * 32;
		bs->arrive_time = 0;
	}
}

void BotMatch_DefendKeyArea(bot_state_t *bs, bot_match_t *match) {
	char itemname[MAX_MESSAGE_SIZE];

	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	BotMatchVariable(match, KEYAREA, itemname, sizeof(itemname));

	if (!BotGetMessageTeamGoal(bs, itemname, &bs->teamgoal)) {

		return;
	}

	bs->teammessage_time = AAS_Time() + 2 * random();

	bs->ltgtype = LTG_DEFENDKEYAREA;

	bs->teamgoal_time = BotGetTime(match);

	if (!bs->teamgoal_time) bs->teamgoal_time = AAS_Time() + TEAM_DEFENDKEYAREA_TIME;

	bs->defendaway_time = 0;
}

void BotMatch_GetItem(bot_state_t *bs, bot_match_t *match) {
	char itemname[MAX_MESSAGE_SIZE];

	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	BotMatchVariable(match, ITEM, itemname, sizeof(itemname));

	if (!BotGetMessageTeamGoal(bs, itemname, &bs->teamgoal)) {

		return;
	}

	bs->teammessage_time = AAS_Time() + 2 * random();

	bs->ltgtype = LTG_GETITEM;

	bs->teamgoal_time = AAS_Time() + TEAM_GETITEM_TIME;
}

void BotMatch_Camp(bot_state_t *bs, bot_match_t *match) {
	int client, areanum;
	char netname[MAX_MESSAGE_SIZE];
	char itemname[MAX_MESSAGE_SIZE];
	aas_entityinfo_t entinfo;

	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	BotMatchVariable(match, NETNAME, netname, sizeof(netname));

	client = FindClientByName(netname);

	if (client < 0) {
		BotAI_BotInitialChat(bs, "whois", netname, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
		return;
	}

	BotMatchVariable(match, KEYAREA, itemname, sizeof(itemname));

	if (match->subtype & ST_THERE) {

		bs->teamgoal.entitynum = bs->entitynum;
		bs->teamgoal.areanum = bs->areanum;
		VectorCopy(bs->origin, bs->teamgoal.origin);
		VectorSet(bs->teamgoal.mins, -8, -8, -8);
		VectorSet(bs->teamgoal.maxs, 8, 8, 8);
	}
	else if (match->subtype & ST_HERE) {

		if (client == bs->client) return;

		bs->teamgoal.entitynum = -1;
		BotEntityInfo(client, &entinfo);

		if (entinfo.valid) {
			areanum = BotPointAreaNum(entinfo.origin);
			if (areanum && AAS_AreaReachability(areanum)) {

					bs->teamgoal.entitynum = client;
					bs->teamgoal.areanum = areanum;
					VectorCopy(entinfo.origin, bs->teamgoal.origin);
					VectorSet(bs->teamgoal.mins, -8, -8, -8);
					VectorSet(bs->teamgoal.maxs, 8, 8, 8);

			}
		}

		if (bs->teamgoal.entitynum < 0) {
			BotAI_BotInitialChat(bs, "whereareyou", netname, NULL);
			BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
			return;
		}
	}
	else if (!BotGetMessageTeamGoal(bs, itemname, &bs->teamgoal)) {

		return;
	}

	bs->teammessage_time = AAS_Time() + 2 * random();

	bs->ltgtype = LTG_CAMPORDER;

	bs->teamgoal_time = BotGetTime(match);

	if (!bs->teamgoal_time) bs->teamgoal_time = AAS_Time() + TEAM_CAMP_TIME;

	bs->teammate = client;

	bs->arrive_time = 0;

}

void BotMatch_Patrol(bot_state_t *bs, bot_match_t *match) {
	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	if (!BotGetPatrolWaypoints(bs, match)) return;

	bs->teammessage_time = AAS_Time() + 2 * random();

	bs->ltgtype = LTG_PATROL;

	bs->teamgoal_time = BotGetTime(match);

	if (!bs->teamgoal_time) bs->teamgoal_time = AAS_Time() + TEAM_PATROL_TIME;

}

void BotMatch_GetFlag(bot_state_t *bs, bot_match_t *match) {

	if (gametype != GT_CTF || !ctf_redflag.areanum || !ctf_blueflag.areanum) return;

	if (!BotAddressedToBot(bs, match)) return;

	bs->teammessage_time = AAS_Time() + 2 * random();

	bs->ltgtype = LTG_GETFLAG;

	bs->teamgoal_time = AAS_Time() + CTF_GETFLAG_TIME;
}

void BotMatch_RushBase(bot_state_t *bs, bot_match_t *match) {

	if (gametype != GT_CTF || !ctf_redflag.areanum || !ctf_blueflag.areanum) return;

	if (!BotAddressedToBot(bs, match)) return;

	bs->teammessage_time = AAS_Time() + 2 * random();

	bs->ltgtype = LTG_RUSHBASE;

	bs->teamgoal_time = AAS_Time() + CTF_RUSHBASE_TIME;
	bs->rushbaseaway_time = 0;
}

void BotMatch_ReturnFlag(bot_state_t *bs, bot_match_t *match) {

	if (gametype != GT_CTF) return;

	if (!BotAddressedToBot(bs, match)) return;

	bs->teammessage_time = AAS_Time() + 2 * random();

	bs->ltgtype = LTG_RETURNFLAG;

	bs->teamgoal_time = AAS_Time() + CTF_RETURNFLAG_TIME;
	bs->rushbaseaway_time = 0;
}

void BotMatch_JoinSubteam(bot_state_t *bs, bot_match_t *match) {
	char teammate[MAX_MESSAGE_SIZE];

	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	BotMatchVariable(match, TEAMNAME, teammate, MAX_MESSAGE_SIZE);

	strncpy(bs->subteam, teammate, 32);
	bs->subteam[31] = '\0';

	BotAI_BotInitialChat(bs, "joinedteam", teammate, NULL);
	BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
}

void BotMatch_LeaveSubteam(bot_state_t *bs, bot_match_t *match) {
	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	if (strlen(bs->subteam))
	{
		BotAI_BotInitialChat(bs, "leftteam", bs->subteam, NULL);
	}
	BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
	strcpy(bs->subteam, "");
}

void BotMatch_WhichTeam(bot_state_t *bs, bot_match_t *match) {
	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	if (strlen(bs->subteam)) {
		BotAI_BotInitialChat(bs, "inteam", bs->subteam, NULL);
	}
	else {
		BotAI_BotInitialChat(bs, "noteam", NULL);
	}
	BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
}

void BotMatch_CheckPoint(bot_state_t *bs, bot_match_t *match) {
	int areanum;
	char buf[MAX_MESSAGE_SIZE];
	vec3_t position;
	bot_waypoint_t *cp;

	if (!TeamPlayIsOn()) return;

	BotMatchVariable(match, POSITION, buf, MAX_MESSAGE_SIZE);
	VectorClear(position);

	sscanf(buf, "%f %f %f", &position[0], &position[1], &position[2]);
	position[2] += 0.5;
	areanum = BotPointAreaNum(position);
	if (!areanum) {
		if (BotAddressedToBot(bs, match)) {
			BotAI_BotInitialChat(bs, "checkpoint_invalid", NULL);
			BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
		}
		return;
	}

	BotMatchVariable(match, NAME, buf, MAX_MESSAGE_SIZE);

	cp = BotFindWayPoint(bs->checkpoints, buf);
	if (cp) {
		if (cp->next) cp->next->prev = cp->prev;
		if (cp->prev) cp->prev->next = cp->next;
		else bs->checkpoints = cp->next;
		cp->inuse = 0;
	}

	cp = BotCreateWayPoint(buf, position, areanum);

	cp->next = bs->checkpoints;
	if (bs->checkpoints) bs->checkpoints->prev = cp;
	bs->checkpoints = cp;

	if (BotAddressedToBot(bs, match)) {
		Com_sprintf(buf, sizeof(buf), "%1.0f %1.0f %1.0f", cp->goal.origin[0],
													cp->goal.origin[1],
													cp->goal.origin[2]);

		BotAI_BotInitialChat(bs, "checkpoint_confirm", cp->name, buf, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
	}
}

void BotMatch_FormationSpace(bot_state_t *bs, bot_match_t *match) {
	char buf[MAX_MESSAGE_SIZE];
	float space;

	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	BotMatchVariable(match, NUMBER, buf, MAX_MESSAGE_SIZE);

	if (match->subtype & ST_FEET) space = 0.3048 * 32 * atof(buf);

	else space = 32 * atof(buf);

	if (space < 48 || space > 500) space = 100;
	bs->formation_dist = space;
}

void BotMatch_Dismiss(bot_state_t *bs, bot_match_t *match) {
	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	bs->ltgtype = 0;
	bs->lead_time = 0;

	BotAI_BotInitialChat(bs, "dismissed", NULL);
	BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
}

void BotMatch_StartTeamLeaderShip(bot_state_t *bs, bot_match_t *match) {
	int client;
	char teammate[MAX_MESSAGE_SIZE];

	if (!TeamPlayIsOn()) return;

	if (match->subtype & ST_I) {

		BotMatchVariable(match, NETNAME, teammate, sizeof(teammate));
		strncpy(bs->teamleader, teammate, sizeof(bs->teamleader));
		bs->teamleader[sizeof(bs->teamleader)] = '\0';
	}

	else {

		BotMatchVariable(match, TEAMMATE, teammate, sizeof(teammate));
		client = FindClientByName(teammate);
		if (client >= 0) ClientName(client, bs->teamleader, sizeof(bs->teamleader));
	}
}

void BotMatch_StopTeamLeaderShip(bot_state_t *bs, bot_match_t *match) {
	int client;
	char teammate[MAX_MESSAGE_SIZE];
	char netname[MAX_MESSAGE_SIZE];

	if (!TeamPlayIsOn()) return;

	BotMatchVariable(match, TEAMMATE, teammate, sizeof(teammate));

	if (match->subtype & ST_I) {
		BotMatchVariable(match, NETNAME, netname, sizeof(netname));
		client = FindClientByName(netname);
	}

	else {
		client = FindClientByName(teammate);
	}
	if (client >= 0) {
		if (!Q_stricmp(bs->teamleader, ClientName(client, netname, sizeof(netname)))) {
			bs->teamleader[0] = '\0';
		}
	}
}

void BotMatch_WhoIsTeamLeader(bot_state_t *bs, bot_match_t *match) {
	char netname[MAX_MESSAGE_SIZE];
	(void)match;

	if (!TeamPlayIsOn()) return;

	ClientName(bs->client, netname, sizeof(netname));

	if (!Q_stricmp(netname, bs->teamleader)) {
		EA_SayTeam(bs->client, "I'm the team leader\n");
	}
}

void BotMatch_WhatAreYouDoing(bot_state_t *bs, bot_match_t *match) {
	char netname[MAX_MESSAGE_SIZE];
	char goalname[MAX_MESSAGE_SIZE];

	if (!BotAddressedToBot(bs, match)) return;

	switch(bs->ltgtype) {
		case LTG_TEAMHELP:
		{
			BotMatchVariable(match, NETNAME, netname, sizeof(netname));
			EasyClientName(bs->teammate, netname, sizeof(netname));
			BotAI_BotInitialChat(bs, "helping", netname, NULL);
			break;
		}
		case LTG_TEAMACCOMPANY:
		{
			BotMatchVariable(match, NETNAME, netname, sizeof(netname));
			EasyClientName(bs->teammate, netname, sizeof(netname));
			BotAI_BotInitialChat(bs, "accompanying", netname, NULL);
			break;
		}
		case LTG_DEFENDKEYAREA:
		{
			BotGoalName(bs->teamgoal.number, goalname, sizeof(goalname));
			BotAI_BotInitialChat(bs, "defending", goalname, NULL);
			break;
		}
		case LTG_GETITEM:
		{
			BotGoalName(bs->teamgoal.number, goalname, sizeof(goalname));
			BotAI_BotInitialChat(bs, "gettingitem", goalname, NULL);
			break;
		}
		case LTG_KILL:
		{
			ClientName(bs->teamgoal.entitynum, netname, sizeof(netname));
			BotAI_BotInitialChat(bs, "killing", netname, NULL);
			break;
		}
		case LTG_CAMP:
		case LTG_CAMPORDER:
		{
			BotAI_BotInitialChat(bs, "camping", NULL);
			break;
		}
		case LTG_PATROL:
		{
			BotAI_BotInitialChat(bs, "patrolling", NULL);
			break;
		}
		case LTG_GETFLAG:
		{
			BotAI_BotInitialChat(bs, "capturingflag", NULL);
			break;
		}
		case LTG_RUSHBASE:
		{
			BotAI_BotInitialChat(bs, "rushingbase", NULL);
			break;
		}
		case LTG_RETURNFLAG:
		{
			BotAI_BotInitialChat(bs, "returningflag", NULL);
			break;
		}
		default:
		{
			BotAI_BotInitialChat(bs, "roaming", NULL);
			break;
		}
	}

	BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
}

void BotMatch_WhatIsMyCommand(bot_state_t *bs, bot_match_t *match) {
	char netname[MAX_NETNAME];
	(void)match;

	ClientName(bs->client, netname, sizeof(netname));
	if (Q_stricmp(netname, bs->teamleader) != 0) return;
	bs->forceorders = 1;
}

float BotNearestVisibleItem(bot_state_t *bs, char *itemname, bot_goal_t *goal) {
	int i;
	char name[64];
	bot_goal_t tmpgoal;
	float dist, bestdist;
	vec3_t dir;
	bsp_trace_t trace;

	bestdist = 999999;
	i = -1;
	do {
		i = BotGetLevelItemGoal(i, itemname, &tmpgoal);
		BotGoalName(tmpgoal.number, name, sizeof(name));
		if (Q_stricmp(itemname, name) != 0) continue;
		VectorSubtract(tmpgoal.origin, bs->origin, dir);
		dist = VectorLength(dir);
		if (dist < bestdist) {

			BotAI_Trace(&trace, bs->eye, NULL, NULL, tmpgoal.origin, bs->client, CONTENTS_SOLID|CONTENTS_PLAYERCLIP);
			if (trace.fraction >= 1.0) {
				bestdist = dist;
				fn_8c055d78(goal, &tmpgoal, sizeof(bot_goal_t));
			}
		}
	} while(i > 0);
	return bestdist;
}

void BotMatch_WhereAreYou(bot_state_t *bs, bot_match_t *match) {
	float dist, bestdist;
	int i, bestitem, redflagtt, blueflagtt, redtobluett;
	bot_goal_t goal;
	char *nearbyitems[] = {
		"Shotgun",
		"Grenade Launcher",
		"Rocket Launcher",
		"Plasmagun",
		"Railgun",
		"Lightning Gun",
		"BFG10K",
		"Quad Damage",
		"Regeneration",
		"Battle Suit",
		"Speed",
		"Invisibility",
		"Flight",
		"Armor",
		"Heavy Armor",
		"Red Flag",
		"Blue Flag",
		NULL
	};
	(void)redtobluett;

	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	bestitem = -1;
	bestdist = 999999;
	for (i = 0; nearbyitems[i]; i++) {
		dist = BotNearestVisibleItem(bs, nearbyitems[i], &goal);
		if (dist < bestdist) {
			bestdist = dist;
			bestitem = i;
		}
	}
	if (bestitem != -1) {
		if (gametype == GT_CTF) {
			redflagtt = AAS_AreaTravelTimeToGoalArea(bs->areanum, bs->origin, ctf_redflag.areanum, TFL_DEFAULT);
			blueflagtt = AAS_AreaTravelTimeToGoalArea(bs->areanum, bs->origin, ctf_blueflag.areanum, TFL_DEFAULT);
			redtobluett = AAS_AreaTravelTimeToGoalArea(ctf_redflag.areanum, ctf_redflag.origin, ctf_blueflag.areanum, TFL_DEFAULT);
			if (redflagtt < (redflagtt + blueflagtt) * 0.4) {
				BotAI_BotInitialChat(bs, "ctflocation", nearbyitems[bestitem], "red", NULL);
			}
			else if (blueflagtt < (redflagtt + blueflagtt) * 0.4) {
				BotAI_BotInitialChat(bs, "ctflocation", nearbyitems[bestitem], "blue", NULL);
			}
			else {
				BotAI_BotInitialChat(bs, "location", nearbyitems[bestitem], NULL);
			}
		}
		else {
			BotAI_BotInitialChat(bs, "location", nearbyitems[bestitem], NULL);
		}
		BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
	}
}

void BotMatch_LeadTheWay(bot_state_t *bs, bot_match_t *match) {
	aas_entityinfo_t entinfo;
	char netname[MAX_MESSAGE_SIZE], teammate[MAX_MESSAGE_SIZE];
	int client, areanum, other;

	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	if (match->subtype & ST_SOMEONE) {

		BotMatchVariable(match, TEAMMATE, teammate, sizeof(teammate));
		client = FindClientByName(teammate);

		if (client == bs->client) {
			other = 0;
		}
		else if (!BotSameTeam(bs, client)) {

			return;
		}
		else {
			other = 1;
		}
	}
	else {

		BotMatchVariable(match, NETNAME, netname, sizeof(netname));
		client = ClientFromName(netname);
		other = 0;
	}

	if (client < 0) {
		BotAI_BotInitialChat(bs, "whois", netname, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
		return;
	}

	bs->lead_teamgoal.entitynum = -1;
	BotEntityInfo(client, &entinfo);

	if (entinfo.valid) {
		areanum = BotPointAreaNum(entinfo.origin);
		if (areanum && AAS_AreaReachability(areanum)) {
			bs->lead_teamgoal.entitynum = client;
			bs->lead_teamgoal.areanum = areanum;
			VectorCopy(entinfo.origin, bs->lead_teamgoal.origin);
			VectorSet(bs->lead_teamgoal.mins, -8, -8, -8);
			VectorSet(bs->lead_teamgoal.maxs, 8, 8, 8);
		}
	}

	if (bs->teamgoal.entitynum < 0) {
		if (other) BotAI_BotInitialChat(bs, "whereis", teammate, NULL);
		else BotAI_BotInitialChat(bs, "whereareyou", netname, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
		return;
	}
	bs->lead_teammate = client;
	bs->lead_time = AAS_Time() + TEAM_LEAD_TIME;
	bs->leadvisible_time = 0;
	bs->leadmessage_time = -(AAS_Time() + 2 * random());
}

void BotMatch_Kill(bot_state_t *bs, bot_match_t *match) {
	char enemy[MAX_MESSAGE_SIZE];
	int client;

	if (!TeamPlayIsOn()) return;

	if (!BotAddressedToBot(bs, match)) return;

	BotMatchVariable(match, ENEMY, enemy, sizeof(enemy));

	client = FindEnemyByName(bs, enemy);
	if (client < 0) {
		BotAI_BotInitialChat(bs, "whois", enemy, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_TEAM);
		return;
	}
	bs->teamgoal.entitynum = client;

	bs->teammessage_time = AAS_Time() + 2 * random();

	bs->ltgtype = LTG_KILL;

	bs->teamgoal_time = AAS_Time() + TEAM_KILL_SOMEONE;
}

void BotMatch_CTF(bot_state_t *bs, bot_match_t *match) {

	char flag[128], netname[MAX_NETNAME];

	BotMatchVariable(match, FLAG, flag, sizeof(flag));
	if (match->subtype & ST_GOTFLAG) {
		if (!Q_stricmp(flag, "red")) {
			bs->redflagstatus = 1;
			if (BotCTFTeam(bs) == CTF_TEAM_BLUE) {
				BotMatchVariable(match, NETNAME, netname, sizeof(netname));
				bs->flagcarrier = ClientFromName(netname);
			}
		}
		else {
			bs->blueflagstatus = 1;
			if (BotCTFTeam(bs) == CTF_TEAM_RED) {
				BotMatchVariable(match, NETNAME, netname, sizeof(netname));
				bs->flagcarrier = ClientFromName(netname);
			}
		}
		bs->flagstatuschanged = 1;
	}
	else if (match->subtype & ST_CAPTUREDFLAG) {
		bs->redflagstatus = 0;
		bs->blueflagstatus = 0;
		bs->flagcarrier = 0;
		bs->flagstatuschanged = 1;
	}
	else if (match->subtype & ST_RETURNEDFLAG) {
		if (!Q_stricmp(flag, "red")) bs->redflagstatus = 0;
		else bs->blueflagstatus = 0;
		bs->flagstatuschanged = 1;
	}
}

int BotMatchMessage(bot_state_t *bs, char *message) {
	bot_match_t match;

	match.type = 0;

	if (!BotFindMatch(message, &match, MTCONTEXT_ENTERGAME
											|MTCONTEXT_INITIALTEAMCHAT
											|MTCONTEXT_CTF)) {
		return 0;
	}

	switch(match.type)
	{
		case MSG_HELP:
		case MSG_ACCOMPANY:
		{
			BotMatch_HelpAccompany(bs, &match);
			break;
		}
		case MSG_DEFENDKEYAREA:
		{
			BotMatch_DefendKeyArea(bs, &match);
			break;
		}
		case MSG_CAMP:
		{
			BotMatch_Camp(bs, &match);
			break;
		}
		case MSG_PATROL:
		{
			BotMatch_Patrol(bs, &match);
			break;
		}
		case MSG_GETFLAG:
		{
			BotMatch_GetFlag(bs, &match);
			break;
		}
		case MSG_RUSHBASE:
		{
			BotMatch_RushBase(bs, &match);
			break;
		}
		case MSG_RETURNFLAG:
		{
			BotMatch_ReturnFlag(bs, &match);
			break;
		}
		case MSG_GETITEM:
		{
			BotMatch_GetItem(bs, &match);
			break;
		}
		case MSG_JOINSUBTEAM:
		{
			BotMatch_JoinSubteam(bs, &match);
			break;
		}
		case MSG_LEAVESUBTEAM:
		{
			BotMatch_LeaveSubteam(bs, &match);
			break;
		}
		case MSG_WHICHTEAM:
		{
			BotMatch_WhichTeam(bs, &match);
			break;
		}
		case MSG_CHECKPOINT:
		{
			BotMatch_CheckPoint(bs, &match);
			break;
		}
		case MSG_CREATENEWFORMATION:
		{
			EA_SayTeam(bs->client, "the part of my brain to create formations has been damaged");
			break;
		}
		case MSG_FORMATIONPOSITION:
		{
			EA_SayTeam(bs->client, "the part of my brain to create formations has been damaged");
			break;
		}
		case MSG_FORMATIONSPACE:
		{
			BotMatch_FormationSpace(bs, &match);
			break;
		}
		case MSG_DOFORMATION:
		{
			break;
		}
		case MSG_DISMISS:
		{
			BotMatch_Dismiss(bs, &match);
			break;
		}
		case MSG_STARTTEAMLEADERSHIP:
		{
			BotMatch_StartTeamLeaderShip(bs, &match);
			break;
		}
		case MSG_STOPTEAMLEADERSHIP:
		{
			BotMatch_StopTeamLeaderShip(bs, &match);
			break;
		}
		case MSG_WHOISTEAMLAEDER:
		{
			BotMatch_WhoIsTeamLeader(bs, &match);
			break;
		}
		case MSG_WHATAREYOUDOING:
		{
			BotMatch_WhatAreYouDoing(bs, &match);
			break;
		}
		case MSG_WHATISMYCOMMAND:
		{
			BotMatch_WhatIsMyCommand(bs, &match);
			break;
		}
		case MSG_WHEREAREYOU:
		{
			BotMatch_WhereAreYou(bs, &match);
			break;
		}
		case MSG_LEADTHEWAY:
		{
			BotMatch_LeadTheWay(bs, &match);
			break;
		}
		case MSG_KILL:
		{
			BotMatch_Kill(bs, &match);
			break;
		}
		case MSG_ENTERGAME:
		{

			break;
		}
		case MSG_CTF:
		{
			BotMatch_CTF(bs, &match);
			break;
		}
		case MSG_WAIT:
		{
			break;
		}
		default:
		{
			BotAI_Print(PRT_MESSAGE, "unknown match type\n");
			break;
		}
	}
	return 1;
}
