/* ai_chat.c; an older version than 1.17: no powerup check in BotValidChatPosition, no BotVisibleEnemies. */
#define NULL ((void *)0)
#define CHARACTERISTIC_CHAT_CPM 23
#define CHARACTERISTIC_CHAT_DEATH 29
#define CHARACTERISTIC_CHAT_ENTEREXITGAME 27
#define CHARACTERISTIC_CHAT_HITNODEATH 32
#define CHARACTERISTIC_CHAT_HITNOKILL 33
#define CHARACTERISTIC_CHAT_HITTALKING 31
#define CHARACTERISTIC_CHAT_INSULT 24
#define CHARACTERISTIC_CHAT_KILL 28
#define CHARACTERISTIC_CHAT_MISC 25
#define CHARACTERISTIC_CHAT_RANDOM 34
#define CHARACTERISTIC_CHAT_STARTENDLEVEL 26
#define CHAT_ALL 0
#define CHAT_TEAM 1
#define CONTENTS_LAVA 8
#define CONTENTS_SLIME 16
#define CS_PLAYERS 544
#define ENTITYNUM_WORLD 1022
#define LTG_RUSHBASE 5
#define LTG_TEAMACCOMPANY 2
#define LTG_TEAMHELP 1
#define MASK_SOLID 1
#define MASK_WATER 56
#define MAX_INFO_STRING 1024
#define MOD_BFG 12
#define MOD_BFG_SPLASH 13
#define MOD_CRUSH 17
#define MOD_FALLING 19
#define MOD_GAUNTLET 2
#define MOD_GRAPPLE 23
#define MOD_GRENADE 4
#define MOD_GRENADE_SPLASH 5
#define MOD_LAVA 16
#define MOD_LIGHTNING 11
#define MOD_MACHINEGUN 3
#define MOD_PLASMA 8
#define MOD_PLASMA_SPLASH 9
#define MOD_RAILGUN 10
#define MOD_ROCKET 6
#define MOD_ROCKET_SPLASH 7
#define MOD_SHOTGUN 1
#define MOD_SLIME 15
#define MOD_SUICIDE 20
#define MOD_TARGET_LASER 21
#define MOD_TELEFRAG 18
#define MOD_TRIGGER_HURT 22
#define MOD_UNKNOWN 0
#define MOD_WATER 14
#define PERS_SCORE 0
#define PRESENCE_CROUCH 4
#define TEAM_SPECTATOR 3
#define strcpy _builtin_strcpy
#define MAX_CLIENTS 4
#define random() (1.0f * rand() / 32767)
#define MAX_ITEMS 256
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])

typedef float vec3_t[3];

typedef struct {
    char unknown1[0xf8];
    int persistant[16];
    char unknown2[0x84];
} playerState_t;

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
    playerState_t cur_ps;
    char unknown1[0x1144];
    float thinktime;
    vec3_t origin;
    vec3_t velocity;
    int presencetype;
    vec3_t eye;
    int areanum;
    int inventory[MAX_ITEMS];
    int tfl;
    int flags;
    int respawn_wait;
    int lasthealth;
    int lastkilledplayer;
    int lastkilledby;
    int botdeathtype;
    int enemydeathtype;
    int botsuicide;
    char unknown2[0x24];
    int chatto;
    char unknown3[0x2c];
    float lastchat_time;
    char unknown4[0x80];
    int character;
    int ms;
    int gs;
    int cs;
    int ws;
    int enemy;
    int lastenemyareanum;
    vec3_t lastenemyorigin;
    int weaponnum;
    vec3_t viewangles;
    char unknown5[0xc];
    int ltgtype;
} bot_state_t;

typedef struct {
    char unknown1[0x294];
    int lasthurt_client;
    int lasthurt_mod;
} gclient_t;

typedef struct {
    char unknown1[0x1f8];
    gclient_t *client;
    char unknown2[0x11c];
} gentity_t;

typedef struct {
    char unknown[32];
    int integer;
} cvar_t;

extern gentity_t g_entities[];
extern cvar_t *bot_nochat;
extern cvar_t *bot_fastchat;

unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, unsigned long n);
int atoi(const char *s);
int rand(void);
char *Info_ValueForKey(const char *s, const char *key);
int Cvar_VariableIntegerValue(const char *var_name);
void SV_GetConfigstring(int index, char *buffer, int bufferSize);
void SV_GetServerinfo(char *buffer, int bufferSize);
int SV_PointContents(const vec3_t p, int passEntityNum);
float AAS_Time(void);
void AAS_PresenceTypeBoundingBox(int presencetype, vec3_t mins, vec3_t maxs);
float Characteristic_BFloat(int character, int index, float min, float max);
int Characteristic_BInteger(int character, int index, int min, int max);
int BotNumInitialChats(int chatstate, char *type);
void BotEnterChat(int chatstate, int client, int sendto);
int BotAI_GetClientState(int clientNum, playerState_t *state);
char *EasyClientName(int client, char *buf, int size);
char *ClientName(int client, char *name, int size);
int BotSameTeam(bot_state_t *bs, int entnum);
int TeamPlayIsOn(void);
int BotIsDead(bot_state_t *bs);
int BotIsObserver(bot_state_t *bs);
void BotEntityInfo(int entnum, aas_entityinfo_t *info);
int EntityIsShooting(aas_entityinfo_t *entinfo);
float BotEntityVisible(int viewer, vec3_t eye, vec3_t viewangles, float fov, int ent);
void BotAI_Trace(bsp_trace_t *bsptrace, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask);
void BotAI_BotInitialChat(bot_state_t *bs, char *type, ...);

int BotNumActivePlayers(void) {
	int i, num;
	char buf[MAX_INFO_STRING];
	static int maxclients;

	if (!maxclients)
		maxclients = Cvar_VariableIntegerValue("sv_maxclients");

	num = 0;
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		SV_GetConfigstring(CS_PLAYERS+i, buf, sizeof(buf));

		if (!strlen(buf) || !strlen(Info_ValueForKey(buf, "n"))) continue;

		if (atoi(Info_ValueForKey(buf, "t")) == TEAM_SPECTATOR) continue;

		num++;
	}
	return num;
}

int BotIsFirstInRankings(bot_state_t *bs) {
	int i, score;
	char buf[MAX_INFO_STRING];
	static int maxclients;
	playerState_t ps;

	if (!maxclients)
		maxclients = Cvar_VariableIntegerValue("sv_maxclients");

	score = bs->cur_ps.persistant[PERS_SCORE];
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		SV_GetConfigstring(CS_PLAYERS+i, buf, sizeof(buf));

		if (!strlen(buf) || !strlen(Info_ValueForKey(buf, "n"))) continue;

		if (atoi(Info_ValueForKey(buf, "t")) == TEAM_SPECTATOR) continue;

		BotAI_GetClientState(i, &ps);
		if (score < ps.persistant[PERS_SCORE]) return 0;
	}
	return 1;
}

int BotIsLastInRankings(bot_state_t *bs) {
	int i, score;
	char buf[MAX_INFO_STRING];
	static int maxclients;
	playerState_t ps;

	if (!maxclients)
		maxclients = Cvar_VariableIntegerValue("sv_maxclients");

	score = bs->cur_ps.persistant[PERS_SCORE];
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		SV_GetConfigstring(CS_PLAYERS+i, buf, sizeof(buf));

		if (!strlen(buf) || !strlen(Info_ValueForKey(buf, "n"))) continue;

		if (atoi(Info_ValueForKey(buf, "t")) == TEAM_SPECTATOR) continue;

		BotAI_GetClientState(i, &ps);
		if (score > ps.persistant[PERS_SCORE]) return 0;
	}
	return 1;
}

char *BotFirstClientInRankings(void) {
	int i, bestscore, bestclient;
	char buf[MAX_INFO_STRING];
	static char name[32];
	static int maxclients;
	playerState_t ps;

	if (!maxclients)
		maxclients = Cvar_VariableIntegerValue("sv_maxclients");

	bestscore = -999999;
	bestclient = 0;
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		SV_GetConfigstring(CS_PLAYERS+i, buf, sizeof(buf));

		if (!strlen(buf) || !strlen(Info_ValueForKey(buf, "n"))) continue;

		if (atoi(Info_ValueForKey(buf, "t")) == TEAM_SPECTATOR) continue;

		BotAI_GetClientState(i, &ps);
		if (ps.persistant[PERS_SCORE] > bestscore) {
			bestscore = ps.persistant[PERS_SCORE];
			bestclient = i;
		}
	}
	EasyClientName(bestclient, name, 32);
	return name;
}

char *BotLastClientInRankings(void) {
	int i, worstscore, bestclient;
	char buf[MAX_INFO_STRING];
	static char name[32];
	static int maxclients;
	playerState_t ps;

	if (!maxclients)
		maxclients = Cvar_VariableIntegerValue("sv_maxclients");

	worstscore = 999999;
	bestclient = 0;
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		SV_GetConfigstring(CS_PLAYERS+i, buf, sizeof(buf));

		if (!strlen(buf) || !strlen(Info_ValueForKey(buf, "n"))) continue;

		if (atoi(Info_ValueForKey(buf, "t")) == TEAM_SPECTATOR) continue;

		BotAI_GetClientState(i, &ps);
		if (ps.persistant[PERS_SCORE] < worstscore) {
			worstscore = ps.persistant[PERS_SCORE];
			bestclient = i;
		}
	}
	EasyClientName(bestclient, name, 32);
	return name;
}

char *BotRandomOpponentName(bot_state_t *bs) {
	int i, count;
	char buf[MAX_INFO_STRING];
	int opponents[MAX_CLIENTS], numopponents;
	static int maxclients;
	static char name[32];

	if (!maxclients)
		maxclients = Cvar_VariableIntegerValue("sv_maxclients");

	numopponents = 0;
	opponents[0] = 0;
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		if (i == bs->client) continue;

		SV_GetConfigstring(CS_PLAYERS+i, buf, sizeof(buf));

		if (!strlen(buf) || !strlen(Info_ValueForKey(buf, "n"))) continue;

		if (atoi(Info_ValueForKey(buf, "t")) == TEAM_SPECTATOR) continue;

		if (BotSameTeam(bs, i)) continue;

		opponents[numopponents] = i;
		numopponents++;
	}
	count = random() * numopponents;
	for (i = 0; i < numopponents; i++) {
		count--;
		if (count <= 0) {
			EasyClientName(opponents[i], name, sizeof(name));
			return name;
		}
	}
	EasyClientName(opponents[0], name, sizeof(name));
	return name;
}

char *BotMapTitle(void) {
	char info[1024];
	static char mapname[128];

	SV_GetServerinfo(info, sizeof(info));

	strncpy(mapname, Info_ValueForKey( info, "mapname" ), sizeof(mapname)-1);
	mapname[sizeof(mapname)-1] = '\0';

	return mapname;
}

char *BotWeaponNameForMeansOfDeath(int mod) {
	switch(mod) {
		case MOD_SHOTGUN: return "Shotgun";
		case MOD_GAUNTLET: return "Gauntlet";
		case MOD_MACHINEGUN: return "Machinegun";
		case MOD_GRENADE:
		case MOD_GRENADE_SPLASH: return "Grenade Launcher";
		case MOD_ROCKET:
		case MOD_ROCKET_SPLASH: return "Rocket Launcher";
		case MOD_PLASMA:
		case MOD_PLASMA_SPLASH: return "Plasmagun";
		case MOD_RAILGUN: return "Railgun";
		case MOD_LIGHTNING: return "Lightning Gun";
		case MOD_BFG:
		case MOD_BFG_SPLASH: return "BFG10K";
		case MOD_GRAPPLE: return "Grapple";
		default: return "[unknown weapon]";
	}
}

char *BotRandomWeaponName(void) {
	int rnd;

	rnd = random() * 8.9;
	switch(rnd) {
		case 0: return "Gauntlet";
		case 1: return "Shotgun";
		case 2: return "Machinegun";
		case 3: return "Grenade Launcher";
		case 4: return "Rocket Launcher";
		case 5: return "Plasmagun";
		case 6: return "Railgun";
		case 7: return "Lightning Gun";
		default: return "BFG10K";
	}
}

int BotValidChatPosition(bot_state_t *bs) {
	vec3_t point, start, end, mins, maxs;
	bsp_trace_t trace;

	if (BotIsDead(bs)) return 1;



	VectorCopy(bs->origin, point);
	point[2] -= 24;
	if (SV_PointContents(point,bs->entitynum) & (CONTENTS_LAVA|CONTENTS_SLIME)) return 0;

	VectorCopy(bs->origin, point);
	point[2] += 32;
	if (SV_PointContents(point,bs->entitynum) & MASK_WATER) return 0;

	VectorCopy(bs->origin, start);
	VectorCopy(bs->origin, end);
	start[2] += 1;
	end[2] -= 10;
	AAS_PresenceTypeBoundingBox(PRESENCE_CROUCH, mins, maxs);
	BotAI_Trace(&trace, start, mins, maxs, end, bs->client, MASK_SOLID);
	if (trace.ent != ENTITYNUM_WORLD) return 0;

	return 1;
}

int BotChat_EnterGame(bot_state_t *bs) {
	char name[32];
	float rnd;

	if (bot_nochat->integer) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;

	if (TeamPlayIsOn()) return 0;
	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_ENTEREXITGAME, 0, 1);
	if (!bot_fastchat->integer) {
		if (random() > rnd) return 0;
	}
	if (BotNumActivePlayers() <= 1) return 0;
	if (!BotValidChatPosition(bs)) return 0;
	BotAI_BotInitialChat(bs, "game_enter",
				EasyClientName(bs->client, name, 32),
				BotRandomOpponentName(bs),
				"[invalid var]",
				"[invalid var]",
				BotMapTitle(),
				NULL);
	bs->lastchat_time = AAS_Time();
	bs->chatto = CHAT_ALL;
	return 1;
}

int BotChat_ExitGame(bot_state_t *bs) {
	char name[32];
	float rnd;

	if (bot_nochat->integer) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;

	if (TeamPlayIsOn()) return 0;
	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_ENTEREXITGAME, 0, 1);
	if (!bot_fastchat->integer) {
		if (random() > rnd) return 0;
	}
	if (BotNumActivePlayers() <= 1) return 0;

	BotAI_BotInitialChat(bs, "game_exit",
				EasyClientName(bs->client, name, 32),
				BotRandomOpponentName(bs),
				"[invalid var]",
				"[invalid var]",
				BotMapTitle(),
				NULL);
	bs->lastchat_time = AAS_Time();
	bs->chatto = CHAT_ALL;
	return 1;
}

int BotChat_StartLevel(bot_state_t *bs) {
	char name[32];
	float rnd;

	if (bot_nochat->integer) return 0;
	if (BotIsObserver(bs)) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;

	if (TeamPlayIsOn()) return 0;
	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_STARTENDLEVEL, 0, 1);
	if (!bot_fastchat->integer) {
		if (random() > rnd) return 0;
	}
	if (BotNumActivePlayers() <= 1) return 0;
	BotAI_BotInitialChat(bs, "level_start",
				EasyClientName(bs->client, name, 32),
				NULL);
	bs->lastchat_time = AAS_Time();
	bs->chatto = CHAT_ALL;
	return 1;
}

int BotChat_EndLevel(bot_state_t *bs) {
	char name[32];
	float rnd;

	if (bot_nochat->integer) return 0;
	if (BotIsObserver(bs)) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;

	if (TeamPlayIsOn()) return 0;
	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_STARTENDLEVEL, 0, 1);
	if (!bot_fastchat->integer) {
		if (random() > rnd) return 0;
	}
	if (BotNumActivePlayers() <= 1) return 0;

	if (BotIsFirstInRankings(bs)) {
		BotAI_BotInitialChat(bs, "level_end_victory",
				EasyClientName(bs->client, name, 32),
				BotRandomOpponentName(bs),
				"[invalid var]",
				BotLastClientInRankings(),
				BotMapTitle(),
				NULL);
	}
	else if (BotIsLastInRankings(bs)) {
		BotAI_BotInitialChat(bs, "level_end_lose",
				EasyClientName(bs->client, name, 32),
				BotRandomOpponentName(bs),
				BotFirstClientInRankings(),
				"[invalid var]",
				BotMapTitle(),
				NULL);
	}
	else {
		BotAI_BotInitialChat(bs, "level_end",
				EasyClientName(bs->client, name, 32),
				BotRandomOpponentName(bs),
				BotFirstClientInRankings(),
				BotLastClientInRankings(),
				BotMapTitle(),
				NULL);
	}
	bs->lastchat_time = AAS_Time();
	bs->chatto = CHAT_ALL;
	return 1;
}

int BotChat_Death(bot_state_t *bs) {
	char name[32];
	float rnd;

	if (bot_nochat->integer) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;
	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_DEATH, 0, 1);

	if (!bot_fastchat->integer) {
		if (random() > rnd) return 0;
	}
	if (BotNumActivePlayers() <= 1) return 0;

	if (bs->lastkilledby >= 0 && bs->lastkilledby < MAX_CLIENTS)
		EasyClientName(bs->lastkilledby, name, 32);
	else
		strcpy(name, "[world]");

	if (TeamPlayIsOn() && BotSameTeam(bs, bs->lastkilledby)) {
		if (bs->lastkilledby == bs->client) return 0;
		BotAI_BotInitialChat(bs, "death_teammate", name, NULL);
		bs->chatto = CHAT_TEAM;
	}
	else
	{

		if (TeamPlayIsOn()) return 0;

		if (bs->botdeathtype == MOD_WATER)
			BotAI_BotInitialChat(bs, "death_drown", BotRandomOpponentName(bs), NULL);
		else if (bs->botdeathtype == MOD_SLIME)
			BotAI_BotInitialChat(bs, "death_slime", BotRandomOpponentName(bs), NULL);
		else if (bs->botdeathtype == MOD_LAVA)
			BotAI_BotInitialChat(bs, "death_lava", BotRandomOpponentName(bs), NULL);
		else if (bs->botdeathtype == MOD_FALLING)
			BotAI_BotInitialChat(bs, "death_cratered", BotRandomOpponentName(bs), NULL);
		else if (bs->botsuicide ||
				bs->botdeathtype == MOD_CRUSH ||
				bs->botdeathtype == MOD_SUICIDE ||
				bs->botdeathtype == MOD_TARGET_LASER ||
				bs->botdeathtype == MOD_TRIGGER_HURT ||
				bs->botdeathtype == MOD_UNKNOWN)
			BotAI_BotInitialChat(bs, "death_suicide", BotRandomOpponentName(bs), NULL);
		else if (bs->botdeathtype == MOD_TELEFRAG)
			BotAI_BotInitialChat(bs, "death_telefrag", name, NULL);
		else {
			if ((bs->botdeathtype == MOD_GAUNTLET ||
				bs->botdeathtype == MOD_RAILGUN ||
				bs->botdeathtype == MOD_BFG ||
				bs->botdeathtype == MOD_BFG_SPLASH) && random() < 0.5) {

				if (bs->botdeathtype == MOD_GAUNTLET)
					BotAI_BotInitialChat(bs, "death_gauntlet",
							name,
							BotWeaponNameForMeansOfDeath(bs->botdeathtype),
							NULL);
				else if (bs->botdeathtype == MOD_RAILGUN)
					BotAI_BotInitialChat(bs, "death_rail",
							name,
							BotWeaponNameForMeansOfDeath(bs->botdeathtype),
							NULL);
				else
					BotAI_BotInitialChat(bs, "death_bfg",
							name,
							BotWeaponNameForMeansOfDeath(bs->botdeathtype),
							NULL);
			}

			else if (random() < Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_INSULT, 0, 1)) {
				BotAI_BotInitialChat(bs, "death_insult",
							name,
							BotWeaponNameForMeansOfDeath(bs->botdeathtype),
							NULL);
			}
			else {
				BotAI_BotInitialChat(bs, "death_praise",
							name,
							BotWeaponNameForMeansOfDeath(bs->botdeathtype),
							NULL);
			}
		}
		bs->chatto = CHAT_ALL;
	}
	bs->lastchat_time = AAS_Time();
	return 1;
}

int BotChat_Kill(bot_state_t *bs) {
	char name[32];
	float rnd;

	if (bot_nochat->integer) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;
	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_KILL, 0, 1);

	if (!bot_fastchat->integer) {
		if (random() > rnd) return 0;
	}
	if (bs->lastkilledplayer == bs->client) return 0;
	if (BotNumActivePlayers() <= 1) return 0;
	if (!BotValidChatPosition(bs)) return 0;



	EasyClientName(bs->lastkilledplayer, name, 32);

	bs->chatto = CHAT_ALL;
	if (TeamPlayIsOn() && BotSameTeam(bs, bs->lastkilledplayer)) {
		BotAI_BotInitialChat(bs, "kill_teammate", name, NULL);
		bs->chatto = CHAT_TEAM;
	}
	else
	{

		if (TeamPlayIsOn()) return 0;

		if (bs->enemydeathtype == MOD_GAUNTLET) {
			BotAI_BotInitialChat(bs, "kill_gauntlet", name, NULL);
		}
		else if (bs->enemydeathtype == MOD_RAILGUN) {
			BotAI_BotInitialChat(bs, "kill_rail", name, NULL);
		}
		else if (bs->enemydeathtype == MOD_TELEFRAG) {
			BotAI_BotInitialChat(bs, "kill_telefrag", name, NULL);
		}

		else if (random() < Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_INSULT, 0, 1)) {
			BotAI_BotInitialChat(bs, "kill_insult", name, NULL);
		}
		else {
			BotAI_BotInitialChat(bs, "kill_praise", name, NULL);
		}
	}
	bs->lastchat_time = AAS_Time();
	return 1;
}

int BotChat_EnemySuicide(bot_state_t *bs) {
	char name[32];
	float rnd;

	if (bot_nochat->integer) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;
	if (BotNumActivePlayers() <= 1) return 0;

	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_KILL, 0, 1);

	if (TeamPlayIsOn()) return 0;

	if (!bot_fastchat->integer) {
		if (random() > rnd) return 0;
	}
	if (!BotValidChatPosition(bs)) return 0;



	if (bs->enemy >= 0) EasyClientName(bs->enemy, name, 32);
	else strcpy(name, "");
	BotAI_BotInitialChat(bs, "enemy_suicide", name, NULL);
	bs->lastchat_time = AAS_Time();
	bs->chatto = CHAT_ALL;
	return 1;
}

int BotChat_HitTalking(bot_state_t *bs) {
	char name[32], *weap;
	int lasthurt_client;
	float rnd;

	if (bot_nochat->integer) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;
	if (BotNumActivePlayers() <= 1) return 0;
	lasthurt_client = g_entities[bs->client].client->lasthurt_client;
	if (!lasthurt_client) return 0;
	if (lasthurt_client == bs->client) return 0;

	if (lasthurt_client < 0 || lasthurt_client >= MAX_CLIENTS) return 0;

	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_HITTALKING, 0, 1);

	if (TeamPlayIsOn()) return 0;

	if (!bot_fastchat->integer) {
		if (random() > rnd * 0.5) return 0;
	}
	if (!BotValidChatPosition(bs)) return 0;

	ClientName(g_entities[bs->client].client->lasthurt_client, name, sizeof(name));
	weap = BotWeaponNameForMeansOfDeath(g_entities[bs->client].client->lasthurt_client);

	BotAI_BotInitialChat(bs, "hit_talking", name, weap, NULL);
	bs->lastchat_time = AAS_Time();
	bs->chatto = CHAT_ALL;
	return 1;
}

int BotChat_HitNoDeath(bot_state_t *bs) {
	char name[32], *weap;
	float rnd;
	int lasthurt_client;
	aas_entityinfo_t entinfo;

	lasthurt_client = g_entities[bs->client].client->lasthurt_client;
	if (!lasthurt_client) return 0;
	if (lasthurt_client == bs->client) return 0;

	if (lasthurt_client < 0 || lasthurt_client >= MAX_CLIENTS) return 0;

	if (bot_nochat->integer) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;
	if (BotNumActivePlayers() <= 1) return 0;
	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_HITNODEATH, 0, 1);

	if (TeamPlayIsOn()) return 0;

	if (!bot_fastchat->integer) {
		if (random() > rnd * 0.5) return 0;
	}
	if (!BotValidChatPosition(bs)) return 0;



	if (BotEntityVisible(bs->client, bs->eye, bs->viewangles, 360, bs->enemy)) return 0;

	BotEntityInfo(bs->enemy, &entinfo);
	if (EntityIsShooting(&entinfo)) return 0;

	ClientName(lasthurt_client, name, sizeof(name));
	weap = BotWeaponNameForMeansOfDeath(g_entities[bs->client].client->lasthurt_mod);

	BotAI_BotInitialChat(bs, "hit_nodeath", name, weap, NULL);
	bs->lastchat_time = AAS_Time();
	bs->chatto = CHAT_ALL;
	return 1;
}

int BotChat_HitNoKill(bot_state_t *bs) {
	char name[32], *weap;
	float rnd;
	aas_entityinfo_t entinfo;

	if (bot_nochat->integer) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;
	if (BotNumActivePlayers() <= 1) return 0;
	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_HITNOKILL, 0, 1);

	if (TeamPlayIsOn()) return 0;

	if (!bot_fastchat->integer) {
		if (random() > rnd * 0.5) return 0;
	}
	if (!BotValidChatPosition(bs)) return 0;



	if (BotEntityVisible(bs->client, bs->eye, bs->viewangles, 360, bs->enemy)) return 0;

	BotEntityInfo(bs->enemy, &entinfo);
	if (EntityIsShooting(&entinfo)) return 0;

	ClientName(bs->enemy, name, sizeof(name));
	weap = BotWeaponNameForMeansOfDeath(g_entities[bs->enemy].client->lasthurt_mod);

	BotAI_BotInitialChat(bs, "hit_nokill", name, weap, NULL);
	bs->lastchat_time = AAS_Time();
	bs->chatto = CHAT_ALL;
	return 1;
}

int BotChat_Random(bot_state_t *bs) {
	float rnd;
	char name[32];

	if (bot_nochat->integer) return 0;
	if (BotIsObserver(bs)) return 0;
	if (bs->lastchat_time > AAS_Time() - 3) return 0;

	if (TeamPlayIsOn()) return 0;

	if (bs->ltgtype == LTG_TEAMHELP ||
		bs->ltgtype == LTG_TEAMACCOMPANY ||
		bs->ltgtype == LTG_RUSHBASE) return 0;

	rnd = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_RANDOM, 0, 1);
	if (random() > bs->thinktime * 0.1) return 0;
	if (!bot_fastchat->integer) {
		if (random() > rnd) return 0;
		if (random() > 0.25) return 0;
	}
	if (BotNumActivePlayers() <= 1) return 0;
	if (!BotValidChatPosition(bs)) return 0;

	if (bs->lastkilledplayer == bs->client) {
		strcpy(name, BotRandomOpponentName(bs));
	}
	else {
		EasyClientName(bs->lastkilledplayer, name, sizeof(name));
	}

	if (random() < Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_MISC, 0, 1)) {
		BotAI_BotInitialChat(bs, "random_misc",
					BotRandomOpponentName(bs),
					name,
					"[invalid var]",
					"[invalid var]",
					BotMapTitle(),
					BotRandomWeaponName(),
					NULL);
	}
	else {
		BotAI_BotInitialChat(bs, "random_insult",
					BotRandomOpponentName(bs),
					name,
					"[invalid var]",
					"[invalid var]",
					BotMapTitle(),
					BotRandomWeaponName(),
					NULL);
	}
	bs->lastchat_time = AAS_Time();
	bs->chatto = CHAT_ALL;
	return 1;
}

float BotChatTime(bot_state_t *bs) {
	int cpm;

	(void)cpm;
	cpm = Characteristic_BInteger(bs->character, CHARACTERISTIC_CHAT_CPM, 1, 4000);

	return 2.0;
}

void BotChatTest(bot_state_t *bs) {

	char name[32];
	char *weap;
	int num, i;

	num = BotNumInitialChats(bs->cs, "game_enter");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "game_enter",
					EasyClientName(bs->client, name, 32),
					BotRandomOpponentName(bs),
					"[invalid var]",
					"[invalid var]",
					BotMapTitle(),
					NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "game_exit");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "game_exit",
					EasyClientName(bs->client, name, 32),
					BotRandomOpponentName(bs),
					"[invalid var]",
					"[invalid var]",
					BotMapTitle(),
					NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "level_start");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "level_start",
					EasyClientName(bs->client, name, 32),
					NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "level_end_victory");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "level_end_victory",
				EasyClientName(bs->client, name, 32),
				BotRandomOpponentName(bs),
				BotFirstClientInRankings(),
				BotLastClientInRankings(),
				BotMapTitle(),
				NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "level_end_lose");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "level_end_lose",
				EasyClientName(bs->client, name, 32),
				BotRandomOpponentName(bs),
				BotFirstClientInRankings(),
				BotLastClientInRankings(),
				BotMapTitle(),
				NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "level_end");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "level_end",
				EasyClientName(bs->client, name, 32),
				BotRandomOpponentName(bs),
				BotFirstClientInRankings(),
				BotLastClientInRankings(),
				BotMapTitle(),
				NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	EasyClientName(bs->lastkilledby, name, sizeof(name));
	num = BotNumInitialChats(bs->cs, "death_drown");
	for (i = 0; i < num; i++)
	{

		BotAI_BotInitialChat(bs, "death_drown", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "death_slime");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "death_slime", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "death_lava");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "death_lava", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "death_cratered");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "death_cratered", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "death_suicide");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "death_suicide", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "death_telefrag");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "death_telefrag", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "death_gauntlet");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "death_gauntlet",
				name,
				BotWeaponNameForMeansOfDeath(bs->botdeathtype),
				NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "death_rail");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "death_rail",
				name,
				BotWeaponNameForMeansOfDeath(bs->botdeathtype),
				NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "death_bfg");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "death_bfg",
				name,
				BotWeaponNameForMeansOfDeath(bs->botdeathtype),
				NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "death_insult");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "death_insult",
					name,
					BotWeaponNameForMeansOfDeath(bs->botdeathtype),
					NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "death_praise");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "death_praise",
					name,
					BotWeaponNameForMeansOfDeath(bs->botdeathtype),
					NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}

	EasyClientName(bs->lastkilledplayer, name, 32);

	num = BotNumInitialChats(bs->cs, "kill_gauntlet");
	for (i = 0; i < num; i++)
	{

		BotAI_BotInitialChat(bs, "kill_gauntlet", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "kill_rail");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "kill_rail", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "kill_telefrag");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "kill_telefrag", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "kill_insult");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "kill_insult", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "kill_praise");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "kill_praise", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "enemy_suicide");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "enemy_suicide", name, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	ClientName(g_entities[bs->client].client->lasthurt_client, name, sizeof(name));
	weap = BotWeaponNameForMeansOfDeath(g_entities[bs->client].client->lasthurt_client);
	num = BotNumInitialChats(bs->cs, "hit_talking");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "hit_talking", name, weap, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "hit_nodeath");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "hit_nodeath", name, weap, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "hit_nokill");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "hit_nokill", name, weap, NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}

	if (bs->lastkilledplayer == bs->client) {
		strcpy(name, BotRandomOpponentName(bs));
	}
	else {
		EasyClientName(bs->lastkilledplayer, name, sizeof(name));
	}

	num = BotNumInitialChats(bs->cs, "random_misc");
	for (i = 0; i < num; i++)
	{

		BotAI_BotInitialChat(bs, "random_misc",
					BotRandomOpponentName(bs),
					name,
					"[invalid var]",
					"[invalid var]",
					BotMapTitle(),
					BotRandomWeaponName(),
					NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
	num = BotNumInitialChats(bs->cs, "random_insult");
	for (i = 0; i < num; i++)
	{
		BotAI_BotInitialChat(bs, "random_insult",
					BotRandomOpponentName(bs),
					name,
					"[invalid var]",
					"[invalid var]",
					BotMapTitle(),
					BotRandomWeaponName(),
					NULL);
		BotEnterChat(bs->cs, bs->client, CHAT_ALL);
	}
}
