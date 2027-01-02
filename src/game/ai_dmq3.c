/* ai_dmq3.c; an older version than 1.17: simpler CTF goals, no flag-carrier checks, small info buffers,
   MFL_WALK is 256. */
#ifdef __GNUC__
/* Host build only: the original code tests an array's address, which is never null. */
#pragma GCC diagnostic ignored "-Waddress"
#endif
#define CS_PLAYERS 544
#define EF_TELEPORT_BIT 4
#define ENEMY_HEIGHT 201
#define ENEMY_HORIZONTAL_DIST 200
#define ENTITYNUM_NONE 1023
#define INVENTORY_ARMOR 1
#define INVENTORY_BFG10K 13
#define INVENTORY_BFGAMMO 23
#define INVENTORY_BLUEFLAG 34
#define INVENTORY_BULLETS 16
#define INVENTORY_CELLS 18
#define INVENTORY_ENVIRONMENTSUIT 28
#define INVENTORY_FLIGHT 32
#define INVENTORY_GAUNTLET 4
#define INVENTORY_GRAPPLINGHOOK 14
#define INVENTORY_GRENADELAUNCHER 7
#define INVENTORY_GRENADES 17
#define INVENTORY_HASTE 29
#define INVENTORY_HEALTH 24
#define INVENTORY_INVISIBILITY 30
#define INVENTORY_LIGHTNING 9
#define INVENTORY_LIGHTNINGAMMO 20
#define INVENTORY_MACHINEGUN 6
#define INVENTORY_MEDKIT 26
#define INVENTORY_PLASMAGUN 11
#define INVENTORY_QUAD 27
#define INVENTORY_RAILGUN 10
#define INVENTORY_REDFLAG 33
#define INVENTORY_REGEN 31
#define INVENTORY_ROCKETLAUNCHER 8
#define INVENTORY_ROCKETS 21
#define INVENTORY_SHELLS 15
#define INVENTORY_SHOTGUN 5
#define INVENTORY_SLUGS 22
#define INVENTORY_TELEPORTER 25
#define MAX_INFO_STRING 1024
#define MFL_ONGROUND 2
#define MFL_TELEPORTED 32
#define MFL_WALK 256
#define MFL_WATERJUMP 16
#define MODELINDEX_MEDKIT 27
#define MODELINDEX_TELEPORTER 26
#define PMF_DUCKED 1
#define PMF_TIME_KNOCKBACK 64
#define PMF_TIME_WATERJUMP 256
#define PM_DEAD 3
#define PRESENCE_CROUCH 4
#define PRESENCE_NORMAL 2
#define PRT_ERROR 3
#define PW_BATTLESUIT 2
#define PW_BLUEFLAG 8
#define PW_FLIGHT 6
#define PW_HASTE 3
#define PW_INVIS 4
#define PW_QUAD 1
#define PW_REDFLAG 7
#define PW_REGEN 5
#define STAT_ARMOR 3
#define STAT_HEALTH 0
#define STAT_HOLDABLE_ITEM 1
#define STAT_WEAPONS 2
#define WEAPON_DROPPING 2
#define WEAPON_RAISING 1
#define WP_BFG 9
#define WP_GAUNTLET 1
#define WP_GRAPPLING_HOOK 10
#define WP_GRENADE_LAUNCHER 4
#define WP_LIGHTNING 6
#define WP_MACHINEGUN 2
#define WP_PLASMAGUN 8
#define WP_RAILGUN 7
#define WP_ROCKET_LAUNCHER 5
#define WP_SHOTGUN 3
#define CTF_FLAG_NONE 0
#define CTF_FLAG_RED 1
#define CTF_FLAG_BLUE 2
#define CTF_TEAM_NONE 0
#define CTF_TEAM_RED 1
#define CTF_TEAM_BLUE 2
#define LTG_RUSHBASE 5
#define LTG_TEAMHELP 1
#define LTG_TEAMACCOMPANY 2
#define LTG_DEFENDKEYAREA 3
#define LTG_GETFLAG 4
#define LTG_CAMPORDER 8
#define LTG_PATROL 9
#define CTF_RUSHBASE_TIME 120
#define CTF_ROAM_TIME 60
#define MAX_PS_EVENTS 2
#define MAX_STATS 16
#define MAX_PERSISTANT 16
#define MAX_POWERUPS 16
#define MAX_WEAPONS 16
#define GT_CTF 4
#define MAX_CLIENTS 4
#define MAX_ITEMS 256
#define MAX_FILEPATH 144
#define CTF_GETFLAG_TIME 240
#define TEAM_DEFENDKEYAREA_TIME 240
#define CTF_SKIN_REDTEAM "red"
#define CTF_SKIN_BLUETEAM "blue"
#define NULL ((void *)0)
#define strcpy _builtin_strcpy
#define random() (1.0f * rand() / 32767)
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
#define VectorSubtract(a,b,c) ((c)[0]=(a)[0]-(b)[0],(c)[1]=(a)[1]-(b)[1],(c)[2]=(a)[2]-(b)[2])

typedef float vec3_t[3];
typedef unsigned char byte;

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
    int failure;
    int type;
    int blocked;
    int blockentity;
    int traveltype;
    int flags;
    int weapon;
    vec3_t movedir;
    vec3_t ideal_viewangles;
} bot_moveresult_t;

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
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    int pm_time;
    vec3_t origin;
    vec3_t velocity;
    int weaponTime;
    int gravity;
    int speed;
    int delta_angles[3];
    int groundEntityNum;
    int legsTimer;
    int legsAnim;
    int torsoTimer;
    int torsoAnim;
    int movementDir;
    vec3_t grapplePoint;
    int eFlags;
    int eventSequence;
    int events[MAX_PS_EVENTS];
    int eventParms[MAX_PS_EVENTS];
    int externalEvent;
    int externalEventParm;
    int externalEventTime;
    int clientNum;
    int weapon;
    int weaponstate;
    vec3_t viewangles;
    int viewheight;
    int damageEvent;
    int damageYaw;
    int damagePitch;
    int damageCount;
    int stats[MAX_STATS];
    int persistant[MAX_PERSISTANT];
    int powerups[MAX_POWERUPS];
    int ammo[MAX_WEAPONS];
    int ping;
} playerState_t;


typedef struct {
    int serverTime;
    byte buttons;
    byte weapon;
    int angles[3];
    signed char forwardmove, rightmove, upmove;
} usercmd_t;

typedef struct {
    char characterfile[MAX_FILEPATH];
    int skill;
    char team[MAX_FILEPATH];
} bot_settings_t;

typedef struct bot_state_s {
    int inuse;
    int botthink_residual;
    int client;
    int entitynum;
    playerState_t cur_ps;
    int last_eFlags;
    usercmd_t lastucmd;
    int entityeventTime[1024];
    bot_settings_t settings;
    int (*ainode)(struct bot_state_s *bs);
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
    int enemysuicide;
    int setupcount;
    int entergamechat;
    int num_deaths;
    int num_kills;
    int revenge_enemy;
    int revenge_kills;
    int lastframe_health;
    int lasthitcount;
    int chatto;
    float walker;
    float ltime;
    float entergame_time;
    float ltg_time;
    float nbg_time;
    float respawn_time;
    float respawnchat_time;
    float chase_time;
    float enemyvisible_time;
    float check_time;
    float stand_time;
    float lastchat_time;
    float standfindenemy_time;
    float attackstrafe_time;
    float attackcrouch_time;
    float attackchase_time;
    float attackjump_time;
    float enemysight_time;
    float enemydeath_time;
    float enemyposition_time;
    float activate_time;
    float activatemessage_time;
    float defendaway_time;
    float defendaway_range;
    float rushbaseaway_time;
    float ctfroam_time;
    float killedenemy_time;
    float arrive_time;
    float lastair_time;
    float teleport_time;
    float camp_time;
    float camp_range;
    float weaponchange_time;
    float firethrottlewait_time;
    float firethrottleshoot_time;
    vec3_t aimtarget;
    vec3_t enemyvelocity;
    vec3_t enemyorigin;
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
    vec3_t ideal_viewangles;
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
    char formation_teammate[16];
    float formation_angle;
    vec3_t formation_dir;
    vec3_t formation_origin;
    bot_goal_t formation_goal;
    bot_goal_t activategoal;
    bot_waypoint_t *checkpoints;
    bot_waypoint_t *patrolpoints;
    bot_waypoint_t *curpatrolpoint;
    int patrolflags;
} bot_state_t;

typedef struct {
    char unknown[32];
    int integer;
} cvar_t;

typedef struct {
    vec3_t origin;
    vec3_t velocity;
    vec3_t viewoffset;
    int entitynum;
    int client;
    float thinktime;
    int presencetype;
    vec3_t viewangles;
    int or_moveflags;
} bot_initmove_t;

extern int gametype;
extern bot_goal_t ctf_redflag;
extern bot_goal_t ctf_blueflag;

unsigned long strlen(const char *s);
char *strcpy(char *d, const char *s);
char *strncpy(char *d, const char *s, unsigned long n);
char *strchr(const char *s, int c);
char *strstr(const char *s, const char *f);
void *memmove(void *d, const void *s, unsigned long n);
void *memset(void *d, int c, unsigned long n);
void Com_Memcpy(void *dest, const void *src, int count);
extern unsigned char _ctype[];
#define toupper(c) ((_ctype[(c) & 0xff] & 2) ? (c) - 32 : (c))
int rand(void);
int Q_stricmp(const char *s1, const char *s2);
char *Info_ValueForKey(const char *s, const char *key);
int Cvar_VariableIntegerValue(const char *var_name);
void SV_GetConfigstring(int index, char *buffer, int bufferSize);
float AAS_Time(void);
int AAS_PointAreaNum(vec3_t point);
int AAS_TraceAreas(vec3_t start, vec3_t end, int *areas, vec3_t *points, int maxareas);
void EA_SelectWeapon(int client, int weapon);
void EA_Use(int client);
int BotChooseBestFightWeapon(int weaponstate, int *inventory);
void BotInitMoveState(int handle, bot_initmove_t *initmove);
void BotEntityInfo(int entnum, aas_entityinfo_t *info);
float VectorLength(const vec3_t v);
char *ClientSkin(int client, char *skin, int size);
char *ClientName(int client, char *name, int size);
float BotAggression(bot_state_t *bs);
char *Q_CleanStrCopy(const char *in, int size, char *out);
#define PM_SPECTATOR 2
#define GT_TEAM 3
#define MAX_WAYPOINTS 128
typedef struct {
    int unknown0[3];
    int num_entities;
    int unknown[929];
    int intermissiontime;
} level_locals_t;
extern level_locals_t level;
extern bot_waypoint_t *botai_freewaypoints;
extern bot_waypoint_t botai_waypoints[MAX_WAYPOINTS];
int atoi(const char *s);
int AAS_PointContents(vec3_t point);
int BotAI_GetClientState(int clientNum, playerState_t *state);
void BotAI_Print(int type, char *fmt, ...);
void Q_strncpyz(char *dest, const char *src, int destsize);
int EntityCarriesFlag(aas_entityinfo_t *entinfo);

#define CHARACTERISTIC_ATTACK_SKILL 2
#define CHARACTERISTIC_CAMPER 44
#define CHARACTERISTIC_CROUCHER 36
#define CHARACTERISTIC_JUMPER 37
#define CHARACTERISTIC_WEAPONJUMPING 38
#define CONTENTS_LAVA 8
#define CONTENTS_SLIME 16
#define BFL_STRAFERIGHT 1
#define IDEAL_ATTACKDIST 140
#define LTG_CAMP 7
#define MASK_SOLID 1
#define MOVE_CROUCH 2
#define MOVE_JUMP 4
#define MOVE_WALK 1
#define TFL_DEFAULT 18616254
#define crandom() (2.0f * random() - 1)
#define VectorSet(v, x, y, z) ((v)[0]=(x), (v)[1]=(y), (v)[2]=(z))
#define VectorNegate(a,b) ((b)[0]=-(a)[0],(b)[1]=-(a)[1],(b)[2]=-(a)[2])
#define VectorAdd(a,b,c) ((c)[0]=(a)[0]+(b)[0],(c)[1]=(a)[1]+(b)[1],(c)[2]=(a)[2]+(b)[2])
#define VectorScale(v, s, o) ((o)[0]=(v)[0]*(s),(o)[1]=(v)[1]*(s),(o)[2]=(v)[2]*(s))
extern cvar_t *bot_rocketjump;
float Characteristic_BFloat(int character, int index, float min, float max);
int BotGetNextCampSpotGoal(int num, bot_goal_t *goal);
int AAS_AreaTravelTimeToGoalArea(int areanum, vec3_t origin, int goalareanum, int travelflags);
int BotGetLevelItemGoal(int index, char *classname, bot_goal_t *goal);
void BotRemoveFromAvoidGoals(int goalstate, int number);
void BotAI_Trace(bsp_trace_t *bsptrace, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask);
int SV_PointContents(const vec3_t p, int passEntityNum);
float VectorNormalize(vec3_t v);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
float AngleMod(float a);
void BotMoveToGoal(bot_moveresult_t *result, int movestate, bot_goal_t *goal, int travelflags);
int BotMoveInDirection(int movestate, vec3_t dir, float speed, int type);
void BotGoCamp(bot_state_t *bs, bot_goal_t *goal);
void BotSetupForMovement(bot_state_t *bs);
#define CHARACTERISTIC_ALERTNESS 46
#define CHARACTERISTIC_EASY_FRAGGER 45
#define CONTENTS_FOG 64
#define CONTENTS_PLAYERCLIP 65536
#define CONTENTS_SOLID 1
#define CONTENTS_WATER 32
extern int maxclients;
extern vec3_t lastteleport_origin;
extern float lastteleport_time;
void vectoangles(const vec3_t value1, vec3_t angles);
int InFieldOfVision(vec3_t viewangles, float fov, vec3_t angles);
int BotSameTeam(bot_state_t *bs, int entnum);
float BotEntityVisible(int viewer, vec3_t eye, vec3_t viewangles, float fov, int ent);
int EntityIsDead(aas_entityinfo_t *entinfo);
int EntityIsInvisible(aas_entityinfo_t *entinfo);
int EntityIsShooting(aas_entityinfo_t *entinfo);
int EntityIsChatting(aas_entityinfo_t *entinfo);
void BotUpdateBattleInventory(bot_state_t *bs, int enemy);
int BotWantsToRetreat(bot_state_t *bs);

int BotCTFCarryingFlag(bot_state_t *bs) {
	if (gametype != GT_CTF) return CTF_FLAG_NONE;

	if (bs->inventory[INVENTORY_REDFLAG] > 0) return CTF_FLAG_RED;
	else if (bs->inventory[INVENTORY_BLUEFLAG] > 0) return CTF_FLAG_BLUE;
	return CTF_FLAG_NONE;
}

int BotCTFTeam(bot_state_t *bs) {
	char skin[128], *p;

	if (gametype != GT_CTF) return CTF_TEAM_NONE;
	ClientSkin(bs->client, skin, sizeof(skin));
	p = strchr(skin, '/');
	if (!p) p = skin;
	else p++;
	if (!Q_stricmp(p, CTF_SKIN_REDTEAM)) return CTF_TEAM_RED;
	if (!Q_stricmp(p, CTF_SKIN_BLUETEAM)) return CTF_TEAM_BLUE;
	return CTF_TEAM_NONE;
}

void BotCTFRetreatGoals(bot_state_t *bs) {

	if (BotCTFCarryingFlag(bs)) {

		if (bs->ltgtype != LTG_RUSHBASE) {
			bs->ltgtype = LTG_RUSHBASE;
			bs->teamgoal_time = AAS_Time() + CTF_RUSHBASE_TIME;
			bs->rushbaseaway_time = 0;
		}
	}
}

void BotCTFSeekGoals(bot_state_t *bs) {
	float rnd;

	if (BotCTFCarryingFlag(bs)) {

		if (bs->ltgtype != LTG_RUSHBASE) {
			bs->ltgtype = LTG_RUSHBASE;
			bs->teamgoal_time = AAS_Time() + CTF_RUSHBASE_TIME;
			bs->rushbaseaway_time = 0;
		}
		return;
	}

	if (bs->ctfroam_time > AAS_Time()) return;

	if (bs->ltgtype == LTG_TEAMHELP ||
			bs->ltgtype == LTG_TEAMACCOMPANY ||
			bs->ltgtype == LTG_DEFENDKEYAREA ||
			bs->ltgtype == LTG_GETFLAG ||
			bs->ltgtype == LTG_RUSHBASE ||
			bs->ltgtype == LTG_CAMPORDER ||
			bs->ltgtype == LTG_PATROL) {
		return;
	}

	if (BotAggression(bs) < 50) return;

	bs->teammessage_time = AAS_Time() + 2 * random();

	rnd = random();
	if (rnd < 0.33 && ctf_redflag.areanum && ctf_blueflag.areanum) {
		bs->ltgtype = LTG_GETFLAG;

		bs->teamgoal_time = AAS_Time() + CTF_GETFLAG_TIME;
	}
	else if (rnd < 0.66 && ctf_redflag.areanum && ctf_blueflag.areanum) {

		if (BotCTFTeam(bs) == CTF_TEAM_RED) Com_Memcpy(&bs->teamgoal, &ctf_redflag, sizeof(bot_goal_t));
		else Com_Memcpy(&bs->teamgoal, &ctf_blueflag, sizeof(bot_goal_t));

		bs->ltgtype = LTG_DEFENDKEYAREA;

		bs->teamgoal_time = AAS_Time() + TEAM_DEFENDKEYAREA_TIME;
		bs->defendaway_time = 0;
	}
	else {
		bs->ltgtype = 0;

		bs->ctfroam_time = AAS_Time() + CTF_ROAM_TIME;
	}
}

int BotPointAreaNum(vec3_t origin) {
	int areanum, numareas, areas[10];
	vec3_t end;

	areanum = AAS_PointAreaNum(origin);
	if (areanum) return areanum;
	VectorCopy(origin, end);
	end[2] += 10;
	numareas = AAS_TraceAreas(origin, end, areas, NULL, 10);
	if (numareas > 0) return areas[0];
	return 0;
}

char *ClientName(int client, char *name, int size) {
	char buf[MAX_INFO_STRING];

	if (client < 0 || client >= MAX_CLIENTS) {
		BotAI_Print(PRT_ERROR, "ClientName: client out of range\n");
		return "[client out of range]";
	}
	SV_GetConfigstring(CS_PLAYERS+client, buf, sizeof(buf));
	Q_CleanStrCopy(Info_ValueForKey(buf, "n"), size-1, name);
	return name;
}

char *ClientSkin(int client, char *skin, int size) {
	char buf[MAX_INFO_STRING];

	if (client < 0 || client >= MAX_CLIENTS) {
		BotAI_Print(PRT_ERROR, "ClientSkin: client out of range\n");
		return "[client out of range]";
	}
	SV_GetConfigstring(CS_PLAYERS+client, buf, sizeof(buf));
	strncpy(skin, Info_ValueForKey(buf, "model"), size-1);
	skin[size-1] = '\0';
	return skin;
}

int ClientFromName(char *name) {
	int i;
	char buf[MAX_INFO_STRING];
	static int maxclients;

	if (!maxclients)
		maxclients = Cvar_VariableIntegerValue("sv_maxclients");
	for (i = 0; i < maxclients && i < MAX_CLIENTS; i++) {
		SV_GetConfigstring(CS_PLAYERS+i, buf, sizeof(buf));
		Q_CleanStrCopy(buf, sizeof(buf), buf);
		if (!Q_stricmp(Info_ValueForKey(buf, "n"), name)) return i;
	}
	return -1;
}

char *stristr(char *str, char *charset) {
	int i;

	while(*str) {
		for (i = 0; charset[i] && str[i]; i++) {
			if (toupper(charset[i]) != toupper(str[i])) break;
		}
		if (!charset[i]) return str;
		str++;
	}
	return NULL;
}

char *EasyClientName(int client, char *buf, int size) {
	int i;
	char *str1, *str2, *ptr, c;
	char name[128];

	strcpy(name, ClientName(client, name, sizeof(name)));
	for (i = 0; name[i]; i++) name[i] &= 127;

	for (ptr = strstr(name, " "); ptr; ptr = strstr(name, " ")) {
		memmove(ptr, ptr+1, strlen(ptr+1)+1);
	}

	str1 = strstr(name, "[");
	str2 = strstr(name, "]");
	if (str1 && str2) {
		if (str2 > str1) memmove(str1, str2+1, strlen(str2+1)+1);
		else memmove(str2, str1+1, strlen(str1+1)+1);
	}

	if ((name[0] == 'm' || name[0] == 'M') &&
			(name[1] == 'r' || name[1] == 'R')) {
		memmove(name, name+2, strlen(name+2)+1);
	}

	ptr = name;
	while(*ptr) {
		c = *ptr;
		if ((c >= 'a' && c <= 'z') ||
				(c >= '0' && c <= '9') || c == '_') {
			ptr++;
		}
		else if (c >= 'A' && c <= 'Z') {
			*ptr += 'a' - 'A';
			ptr++;
		}
		else {
			memmove(ptr, ptr+1, strlen(ptr + 1)+1);
		}
	}
	strncpy(buf, name, size-1);
	buf[size-1] = '\0';
	return buf;
}

void BotChooseWeapon(bot_state_t *bs) {
	int newweaponnum;

	if (bs->cur_ps.weaponstate == WEAPON_RAISING ||
			bs->cur_ps.weaponstate == WEAPON_DROPPING) {
		EA_SelectWeapon(bs->client, bs->weaponnum);
	}
	else {
		newweaponnum = BotChooseBestFightWeapon(bs->ws, bs->inventory);
		if (bs->weaponnum != newweaponnum) bs->weaponchange_time = AAS_Time();
		bs->weaponnum = newweaponnum;

		EA_SelectWeapon(bs->client, bs->weaponnum);
	}
}

void BotSetupForMovement(bot_state_t *bs) {
	bot_initmove_t initmove;

	memset(&initmove, 0, sizeof(bot_initmove_t));
	VectorCopy(bs->cur_ps.origin, initmove.origin);
	VectorCopy(bs->cur_ps.velocity, initmove.velocity);
	VectorCopy(bs->cur_ps.origin, initmove.viewoffset);
	initmove.viewoffset[2] += bs->cur_ps.viewheight;
	initmove.entitynum = bs->entitynum;
	initmove.client = bs->client;
	initmove.thinktime = bs->thinktime;

	if (bs->cur_ps.groundEntityNum != ENTITYNUM_NONE) initmove.or_moveflags |= MFL_ONGROUND;

	if ((bs->cur_ps.pm_flags & PMF_TIME_KNOCKBACK) && (bs->cur_ps.pm_time > 0)) {
		initmove.or_moveflags |= MFL_TELEPORTED;
	}

	if ((bs->cur_ps.pm_flags & PMF_TIME_WATERJUMP) && (bs->cur_ps.pm_time > 0)) {
		initmove.or_moveflags |= MFL_WATERJUMP;
	}

	if (bs->cur_ps.pm_flags & PMF_DUCKED) initmove.presencetype = PRESENCE_CROUCH;
	else initmove.presencetype = PRESENCE_NORMAL;

	if (bs->walker > 0.5) initmove.or_moveflags |= MFL_WALK;

	VectorCopy(bs->viewangles, initmove.viewangles);

	BotInitMoveState(bs->ms, &initmove);
}

void BotUpdateInventory(bot_state_t *bs) {

	bs->inventory[INVENTORY_ARMOR] = bs->cur_ps.stats[STAT_ARMOR];

	bs->inventory[INVENTORY_GAUNTLET] = (bs->cur_ps.stats[STAT_WEAPONS] & (1 << WP_GAUNTLET)) != 0;
	bs->inventory[INVENTORY_SHOTGUN] = (bs->cur_ps.stats[STAT_WEAPONS] & (1 << WP_SHOTGUN)) != 0;
	bs->inventory[INVENTORY_MACHINEGUN] = (bs->cur_ps.stats[STAT_WEAPONS] & (1 << WP_MACHINEGUN)) != 0;
	bs->inventory[INVENTORY_GRENADELAUNCHER] = (bs->cur_ps.stats[STAT_WEAPONS] & (1 << WP_GRENADE_LAUNCHER)) != 0;
	bs->inventory[INVENTORY_ROCKETLAUNCHER] = (bs->cur_ps.stats[STAT_WEAPONS] & (1 << WP_ROCKET_LAUNCHER)) != 0;
	bs->inventory[INVENTORY_LIGHTNING] = (bs->cur_ps.stats[STAT_WEAPONS] & (1 << WP_LIGHTNING)) != 0;
	bs->inventory[INVENTORY_RAILGUN] = (bs->cur_ps.stats[STAT_WEAPONS] & (1 << WP_RAILGUN)) != 0;
	bs->inventory[INVENTORY_PLASMAGUN] = (bs->cur_ps.stats[STAT_WEAPONS] & (1 << WP_PLASMAGUN)) != 0;
	bs->inventory[INVENTORY_BFG10K] = (bs->cur_ps.stats[STAT_WEAPONS] & (1 << WP_BFG)) != 0;
	bs->inventory[INVENTORY_GRAPPLINGHOOK] = (bs->cur_ps.stats[STAT_WEAPONS] & (1 << WP_GRAPPLING_HOOK)) != 0;

	bs->inventory[INVENTORY_SHELLS] = bs->cur_ps.ammo[WP_SHOTGUN];
	bs->inventory[INVENTORY_BULLETS] = bs->cur_ps.ammo[WP_MACHINEGUN];
	bs->inventory[INVENTORY_GRENADES] = bs->cur_ps.ammo[WP_GRENADE_LAUNCHER];
	bs->inventory[INVENTORY_CELLS] = bs->cur_ps.ammo[WP_PLASMAGUN];
	bs->inventory[INVENTORY_LIGHTNINGAMMO] = bs->cur_ps.ammo[WP_LIGHTNING];
	bs->inventory[INVENTORY_ROCKETS] = bs->cur_ps.ammo[WP_ROCKET_LAUNCHER];
	bs->inventory[INVENTORY_SLUGS] = bs->cur_ps.ammo[WP_RAILGUN];
	bs->inventory[INVENTORY_BFGAMMO] = bs->cur_ps.ammo[WP_BFG];

	bs->inventory[INVENTORY_HEALTH] = bs->cur_ps.stats[STAT_HEALTH];
	bs->inventory[INVENTORY_TELEPORTER] = bs->cur_ps.stats[STAT_HOLDABLE_ITEM] == MODELINDEX_TELEPORTER;
	bs->inventory[INVENTORY_MEDKIT] = bs->cur_ps.stats[STAT_HOLDABLE_ITEM] == MODELINDEX_MEDKIT;
	bs->inventory[INVENTORY_QUAD] = bs->cur_ps.powerups[PW_QUAD] != 0;
	bs->inventory[INVENTORY_ENVIRONMENTSUIT] = bs->cur_ps.powerups[PW_BATTLESUIT] != 0;
	bs->inventory[INVENTORY_HASTE] = bs->cur_ps.powerups[PW_HASTE] != 0;
	bs->inventory[INVENTORY_INVISIBILITY] = bs->cur_ps.powerups[PW_INVIS] != 0;
	bs->inventory[INVENTORY_REGEN] = bs->cur_ps.powerups[PW_REGEN] != 0;
	bs->inventory[INVENTORY_FLIGHT] = bs->cur_ps.powerups[PW_FLIGHT] != 0;
	bs->inventory[INVENTORY_REDFLAG] = bs->cur_ps.powerups[PW_REDFLAG] != 0;
	bs->inventory[INVENTORY_BLUEFLAG] = bs->cur_ps.powerups[PW_BLUEFLAG] != 0;

}

void BotUpdateBattleInventory(bot_state_t *bs, int enemy) {
	vec3_t dir;
	aas_entityinfo_t entinfo;

	BotEntityInfo(enemy, &entinfo);
	VectorSubtract(entinfo.origin, bs->origin, dir);
	bs->inventory[ENEMY_HEIGHT] = (int) dir[2];
	dir[2] = 0;
	bs->inventory[ENEMY_HORIZONTAL_DIST] = (int) VectorLength(dir);

}

void BotBattleUseItems(bot_state_t *bs) {
	if (bs->inventory[INVENTORY_HEALTH] < 40) {
		if (bs->inventory[INVENTORY_TELEPORTER] > 0) {
			EA_Use(bs->client);
		}
		if (bs->inventory[INVENTORY_MEDKIT] > 0) {
			EA_Use(bs->client);
		}
	}
}

void BotSetTeleportTime(bot_state_t *bs) {
	if ((bs->cur_ps.eFlags ^ bs->last_eFlags) & EF_TELEPORT_BIT) {
		bs->teleport_time = AAS_Time();
	}
	bs->last_eFlags = bs->cur_ps.eFlags;
}

int BotIsDead(bot_state_t *bs) {
	return (bs->cur_ps.pm_type == PM_DEAD);
}


int BotIsObserver(bot_state_t *bs)
{
    char buf[1024];

    if (bs->cur_ps.pm_type == PM_SPECTATOR)
        return 1;
    SV_GetConfigstring(544 + bs->client, buf, sizeof(buf));
    if (atoi(Info_ValueForKey(buf, "t")) == 3)
        return 1;
    return 0;
}

int BotIntermission(bot_state_t *bs)
{
    if (level.intermissiontime)
        return 1;
    return (bs->cur_ps.pm_type == 4 || bs->cur_ps.pm_type == 5);
}

int BotInLavaOrSlime(bot_state_t *bs)
{
    vec3_t feet;

    feet[0] = bs->origin[0];
    feet[1] = bs->origin[1];
    feet[2] = bs->origin[2];
    feet[2] -= 23;
    return (AAS_PointContents(feet) & (8 | 16));
}

int EntityIsDead(aas_entityinfo_t *entinfo)
{
    playerState_t ps;

    if (entinfo->number >= 0 && entinfo->number < 4) {
        BotAI_GetClientState(entinfo->number, &ps);
        if (ps.pm_type != 0)
            return 1;
    }
    return 0;
}

int EntityIsInvisible(aas_entityinfo_t *entinfo)
{
    if (entinfo->powerups & (1 << 4))
        return 1;
    return 0;
}

int EntityIsShooting(aas_entityinfo_t *entinfo)
{
    if (entinfo->flags & 0x100)
        return 1;
    return 0;
}

int EntityIsChatting(aas_entityinfo_t *entinfo)
{
    if (entinfo->flags & 0x1000)
        return 1;
    return 0;
}
int EntityHasQuad(aas_entityinfo_t *entinfo)
{
    if (entinfo->powerups & (1 << 1))
        return 1;
    return 0;
}

bot_waypoint_t *BotCreateWayPoint(char *name, vec3_t origin, int areanum)
{
    bot_waypoint_t *wp;
    vec3_t waypointmins = {-8, -8, -8}, waypointmaxs = {8, 8, 8};

    wp = botai_freewaypoints;
    if (!wp) {
        BotAI_Print(2, "BotCreateWayPoint: Out of waypoints\n");
        return 0;
    }
    botai_freewaypoints = botai_freewaypoints->next;

    Q_strncpyz(wp->name, name, sizeof(wp->name));
    wp->goal.origin[0] = origin[0];
    wp->goal.origin[1] = origin[1];
    wp->goal.origin[2] = origin[2];
    wp->goal.mins[0] = waypointmins[0];
    wp->goal.mins[1] = waypointmins[1];
    wp->goal.mins[2] = waypointmins[2];
    wp->goal.maxs[0] = waypointmaxs[0];
    wp->goal.maxs[1] = waypointmaxs[1];
    wp->goal.maxs[2] = waypointmaxs[2];
    wp->goal.areanum = areanum;
    wp->next = 0;
    wp->prev = 0;
    return wp;
}

bot_waypoint_t *BotFindWayPoint(bot_waypoint_t *waypoints, char *name)
{
    bot_waypoint_t *wp;

    for (wp = waypoints; wp; wp = wp->next) {
        if (!Q_stricmp(wp->name, name))
            return wp;
    }
    return 0;
}

void BotFreeWaypoints(bot_waypoint_t *wp)
{
    bot_waypoint_t *nextwp;

    for (; wp; wp = nextwp) {
        nextwp = wp->next;
        wp->next = botai_freewaypoints;
        botai_freewaypoints = wp;
    }
}

void BotInitWaypoints(void) {
	int i;

	botai_freewaypoints = NULL;
	for (i = 0; i < MAX_WAYPOINTS; i++) {
		botai_waypoints[i].next = botai_freewaypoints;
		botai_freewaypoints = &botai_waypoints[i];
	}
}

int TeamPlayIsOn(void) {
	return ( gametype == GT_TEAM || gametype == GT_CTF );
}

float BotAggression(bot_state_t *bs) {

	if (bs->inventory[INVENTORY_QUAD]) {

		if (bs->weaponnum != WP_GAUNTLET ||
			bs->inventory[ENEMY_HORIZONTAL_DIST] < 80) {
			return 70;
		}
	}

	if (bs->inventory[ENEMY_HEIGHT] > 200) return 0;

	if (bs->inventory[INVENTORY_HEALTH] < 60) return 0;

	if (bs->inventory[INVENTORY_HEALTH] < 80) {

		if (bs->inventory[INVENTORY_ARMOR] < 40) return 0;
	}

	if (bs->inventory[INVENTORY_BFG10K] > 0 &&
			bs->inventory[INVENTORY_BFGAMMO] > 7) return 100;

	if (bs->inventory[INVENTORY_RAILGUN] > 0 &&
			bs->inventory[INVENTORY_SLUGS] > 5) return 95;

	if (bs->inventory[INVENTORY_LIGHTNING] > 0 &&
			bs->inventory[INVENTORY_LIGHTNINGAMMO] > 50) return 90;

	if (bs->inventory[INVENTORY_ROCKETLAUNCHER] > 0 &&
			bs->inventory[INVENTORY_ROCKETS] > 5) return 90;

	if (bs->inventory[INVENTORY_PLASMAGUN] > 0 &&
			bs->inventory[INVENTORY_CELLS] > 40) return 85;

	if (bs->inventory[INVENTORY_GRENADELAUNCHER] > 0 &&
			bs->inventory[INVENTORY_GRENADES] > 10) return 80;

	if (bs->inventory[INVENTORY_SHOTGUN] > 0 &&
			bs->inventory[INVENTORY_SHELLS] > 10) return 50;

	return 0;
}

int BotWantsToRetreat(bot_state_t *bs) {

	if (BotCTFCarryingFlag(bs)) return 1;

	if (bs->ltgtype == LTG_GETFLAG) return 1;

	if (BotAggression(bs) < 50) return 1;
	return 0;
}

int BotWantsToChase(bot_state_t *bs) {

	if (BotCTFCarryingFlag(bs)) return 0;

	if (bs->ltgtype == LTG_GETFLAG) return 0;

	if (BotAggression(bs) > 50) return 1;
	return 0;
}

int BotWantsToHelp(bot_state_t *bs) {
	(void)bs;
	return 1;
}


int BotCanAndWantsToRocketJump(bot_state_t *bs) {
	float rocketjumper;

	if (!bot_rocketjump->integer) return 0;

	if (bs->inventory[INVENTORY_ROCKETLAUNCHER] <= 0) return 0;

	if (bs->inventory[INVENTORY_ROCKETS] < 3) return 0;

	if (bs->inventory[INVENTORY_QUAD]) return 0;

	if (bs->inventory[INVENTORY_HEALTH] < 60) return 0;

	if (bs->inventory[INVENTORY_HEALTH] < 90) {

		if (bs->inventory[INVENTORY_ARMOR] < 40) return 0;
	}
	rocketjumper = Characteristic_BFloat(bs->character, CHARACTERISTIC_WEAPONJUMPING, 0, 1);
	if (rocketjumper < 0.5) return 0;
	return 1;
}

void BotGoCamp(bot_state_t *bs, bot_goal_t *goal) {
	float camper;

	bs->teammessage_time = 0;

	bs->ltgtype = LTG_CAMP;

	Com_Memcpy(&bs->teamgoal, goal, sizeof(bot_goal_t));

	camper = Characteristic_BFloat(bs->character, CHARACTERISTIC_CAMPER, 0, 1);
	if (camper > 0.99) bs->teamgoal_time = 99999;
	else bs->teamgoal_time = 120 + 180 * camper + random() * 15;

	bs->camp_time = AAS_Time();

	bs->teammate = 0;

	bs->arrive_time = 1;
}

int BotWantsToCamp(bot_state_t *bs) {
	float camper;
	int cs, traveltime, besttraveltime;
	bot_goal_t goal, bestgoal;

	camper = Characteristic_BFloat(bs->character, CHARACTERISTIC_CAMPER, 0, 1);
	if (camper < 0.1) return 0;

	if (bs->ltgtype == LTG_TEAMHELP ||
			bs->ltgtype == LTG_TEAMACCOMPANY ||
			bs->ltgtype == LTG_DEFENDKEYAREA ||
			bs->ltgtype == LTG_GETFLAG ||
			bs->ltgtype == LTG_RUSHBASE ||
			bs->ltgtype == LTG_CAMP ||
			bs->ltgtype == LTG_CAMPORDER ||
			bs->ltgtype == LTG_PATROL) {
		return 0;
	}

	if (bs->camp_time > AAS_Time() - 60 + 300 * (1-camper)) return 0;

	if (random() > camper) {
		bs->camp_time = AAS_Time();
		return 0;
	}

	if (BotAggression(bs) < 50) return 0;

	if ((bs->inventory[INVENTORY_ROCKETLAUNCHER] <= 0 || bs->inventory[INVENTORY_ROCKETS < 10]) &&
		(bs->inventory[INVENTORY_RAILGUN] <= 0 || bs->inventory[INVENTORY_SLUGS] < 10) &&
		(bs->inventory[INVENTORY_BFG10K] <= 0 || bs->inventory[INVENTORY_BFGAMMO] < 10)) {
		return 0;
	}

	besttraveltime = 99999;
	for (cs = BotGetNextCampSpotGoal(0, &goal); cs; cs = BotGetNextCampSpotGoal(cs, &goal)) {
		traveltime = AAS_AreaTravelTimeToGoalArea(bs->areanum, bs->origin, goal.areanum, TFL_DEFAULT);
		if (traveltime && traveltime < besttraveltime) {
			besttraveltime = traveltime;
			Com_Memcpy(&bestgoal, &goal, sizeof(bot_goal_t));
		}
	}
	if (besttraveltime > 150) return 0;

	BotGoCamp(bs, &bestgoal);

	return 1;
}

void BotDontAvoid(bot_state_t *bs, char *itemname) {
	bot_goal_t goal;
	int num;

	num = BotGetLevelItemGoal(-1, itemname, &goal);
	while(num >= 0) {
		BotRemoveFromAvoidGoals(bs->gs, goal.number);
		num = BotGetLevelItemGoal(num, itemname, &goal);
	}
}

void BotGoForPowerups(bot_state_t *bs) {

	BotDontAvoid(bs, "Quad Damage");
	BotDontAvoid(bs, "Regeneration");
	BotDontAvoid(bs, "Battle Suit");
	BotDontAvoid(bs, "Speed");
	BotDontAvoid(bs, "Invisibility");

	bs->ltg_time = 0;
}

void BotRoamGoal(bot_state_t *bs, vec3_t goal) {
	int pc;
	float i, len, rnd, rnd2, sign1, sign2;
	vec3_t dir, bestorg, belowbestorg;
	bsp_trace_t trace;

	for (i = 0; i < 10; i++) {

		VectorCopy(bs->origin, bestorg);
		rnd = random();
		if (rnd < 0.8) {
			rnd2 = random();
			if (rnd2 < 0.5) sign1 = -1;
			else sign1 = 1;
			bestorg[0] += 700 * sign1 * random() + 50;
		}
		if (rnd > 0.2) {
			rnd2 = random();
			if (rnd2 < 0.5) sign2 = -1;
			else sign2 = 1;
			bestorg[1] += 700 * sign2 * random() + 50;
		}

		bestorg[2] += 144 * random() - 97;

		BotAI_Trace(&trace, bs->origin, NULL, NULL, bestorg, bs->entitynum, MASK_SOLID);

		VectorSubtract(bestorg, bs->origin, dir);
		len = VectorNormalize(dir);

		if (len > 200) {

			len = len * trace.fraction - 40;
			VectorScale(dir, len, dir);
			VectorAdd(bs->origin, dir, bestorg);

			belowbestorg[0] = bestorg[0];
			belowbestorg[1] = bestorg[1];
			belowbestorg[2] = bestorg[2] - 800;
			BotAI_Trace(&trace, bestorg, NULL, NULL, belowbestorg, bs->entitynum, MASK_SOLID);

			if (!trace.startsolid) {
				trace.endpos[2]++;
				pc = SV_PointContents(trace.endpos, bs->entitynum);
				if (!(pc & (CONTENTS_LAVA | CONTENTS_SLIME))) {
					VectorCopy(bestorg, goal);
					return;
				}
			}
		}
	}
	VectorCopy(bestorg, goal);
}

bot_moveresult_t BotAttackMove(bot_state_t *bs, int tfl) {
	int movetype, i;
	float attack_skill, jumper, croucher, dist, strafechange_time;
	float attack_dist, attack_range;
	vec3_t forward, backward, sideward, hordir, up = {0, 0, 1};
	aas_entityinfo_t entinfo;
	bot_moveresult_t moveresult;
	bot_goal_t goal;

	if (bs->attackchase_time > AAS_Time()) {

		goal.entitynum = bs->enemy;
		goal.areanum = bs->lastenemyareanum;
		VectorCopy(bs->lastenemyorigin, goal.origin);
		VectorSet(goal.mins, -8, -8, -8);
		VectorSet(goal.maxs, 8, 8, 8);

		BotSetupForMovement(bs);

		BotMoveToGoal(&moveresult, bs->ms, &goal, tfl);
		return moveresult;
	}

	memset(&moveresult, 0, sizeof(bot_moveresult_t));

	attack_skill = Characteristic_BFloat(bs->character, CHARACTERISTIC_ATTACK_SKILL, 0, 1);
	jumper = Characteristic_BFloat(bs->character, CHARACTERISTIC_JUMPER, 0, 1);
	croucher = Characteristic_BFloat(bs->character, CHARACTERISTIC_CROUCHER, 0, 1);

	if (attack_skill < 0.2) return moveresult;

	BotSetupForMovement(bs);

	BotEntityInfo(bs->enemy, &entinfo);

	VectorSubtract(entinfo.origin, bs->origin, forward);

	dist = VectorNormalize(forward);
	VectorNegate(forward, backward);

	movetype = MOVE_WALK;

	if (bs->attackcrouch_time < AAS_Time() - 1) {
		if (random() < jumper) {
			movetype = MOVE_JUMP;
		}

		else if (bs->attackcrouch_time < AAS_Time() - 1 && random() < croucher) {
			bs->attackcrouch_time = AAS_Time() + croucher * 5;
		}
	}
	if (bs->attackcrouch_time > AAS_Time()) movetype = MOVE_CROUCH;

	if (movetype == MOVE_JUMP) {

		if (bs->attackjump_time > AAS_Time()) {
			movetype = MOVE_WALK;
		}
		else {
			bs->attackjump_time = AAS_Time() + 1;
		}
	}
	if (bs->cur_ps.weapon == WP_GAUNTLET) {
		attack_dist = 0;
		attack_range = 0;
	}
	else {
		attack_dist = IDEAL_ATTACKDIST;
		attack_range = 40;
	}

	if (attack_skill <= 0.4) {

		if (dist > attack_dist + attack_range) {
			if (BotMoveInDirection(bs->ms, forward, 400, movetype)) return moveresult;
		}
		if (dist < attack_dist - attack_range) {
			if (BotMoveInDirection(bs->ms, backward, 400, movetype)) return moveresult;
		}
		return moveresult;
	}

	bs->attackstrafe_time += bs->thinktime;

	strafechange_time = 0.4 + (1 - attack_skill) * 0.2;
	if (attack_skill > 0.7) strafechange_time += crandom() * 0.2;

	if (bs->attackstrafe_time > strafechange_time) {

		if (random() > 0.935) {

			bs->flags ^= BFL_STRAFERIGHT;
			bs->attackstrafe_time = 0;
		}
	}

	for (i = 0; i < 2; i++) {
		hordir[0] = forward[0];
		hordir[1] = forward[1];
		hordir[2] = 0;
		VectorNormalize(hordir);

		CrossProduct(hordir, up, sideward);

		if (bs->flags & BFL_STRAFERIGHT) VectorNegate(sideward, sideward);

		if (random() > 0.9) {
			VectorAdd(sideward, backward, sideward);
		}
		else {

			if (dist > attack_dist + attack_range) VectorAdd(sideward, forward, sideward);
			else if (dist < attack_dist - attack_range) VectorAdd(sideward, backward, sideward);
		}

		if (BotMoveInDirection(bs->ms, sideward, 400, movetype)) return moveresult;

		bs->flags ^= BFL_STRAFERIGHT;
		bs->attackstrafe_time = 0;
	}

	return moveresult;
}

int BotSameTeam(bot_state_t *bs, int entnum) {
	char info1[128], info2[128];

	if (bs->client < 0 || bs->client >= MAX_CLIENTS) {

		return 0;
	}
	if (entnum < 0 || entnum >= MAX_CLIENTS) {

		return 0;
	}
	if (gametype == GT_TEAM || gametype == GT_CTF) {
		SV_GetConfigstring(CS_PLAYERS+bs->client, info1, sizeof(info1));
		SV_GetConfigstring(CS_PLAYERS+entnum, info2, sizeof(info2));

		if (atoi(Info_ValueForKey(info1, "t")) == atoi(Info_ValueForKey(info2, "t"))) return 1;
	}
	return 0;
}

int InFieldOfVision(vec3_t viewangles, float fov, vec3_t angles)
{
	int i;
	float diff, angle;

	for (i = 0; i < 2; i++) {
		angle = AngleMod(viewangles[i]);
		angles[i] = AngleMod(angles[i]);
		diff = angles[i] - angle;
		if (angles[i] > angle) {
			if (diff > 180.0) diff -= 360.0;
		}
		else {
			if (diff < -180.0) diff += 360.0;
		}
		if (diff > 0) {
			if (diff > fov * 0.5) return 0;
		}
		else {
			if (diff < -fov * 0.5) return 0;
		}
	}
	return 1;
}

float BotEntityVisible(int viewer, vec3_t eye, vec3_t viewangles, float fov, int ent) {
	int i, contents_mask, passent, hitent, infog, inwater, otherinfog, pc;
	float fogdist, waterfactor, vis, bestvis, scale;
	bsp_trace_t trace;
	aas_entityinfo_t entinfo;
	vec3_t dir, entangles, start, end, middle;

	BotEntityInfo(ent, &entinfo);
	VectorAdd(entinfo.mins, entinfo.maxs, middle);
	scale = 0.5;
	VectorScale(middle, scale, middle);
	VectorAdd(entinfo.origin, middle, middle);

	VectorSubtract(middle, eye, dir);
	vectoangles(dir, entangles);
	if (!InFieldOfVision(viewangles, fov, entangles)) return 0;

	pc = AAS_PointContents(eye);
	infog = (pc & CONTENTS_SOLID);
	inwater = (pc & (CONTENTS_LAVA|CONTENTS_SLIME|CONTENTS_WATER));

	bestvis = 0;
	for (i = 0; i < 3; i++) {

		contents_mask = CONTENTS_SOLID|CONTENTS_PLAYERCLIP;
		passent = viewer;
		hitent = ent;
		VectorCopy(eye, start);
		VectorCopy(middle, end);

		if (AAS_PointContents(middle) & (CONTENTS_LAVA|CONTENTS_SLIME|CONTENTS_WATER)) {
			contents_mask |= (CONTENTS_LAVA|CONTENTS_SLIME|CONTENTS_WATER);
		}

		if (inwater) {
			if (!(contents_mask & (CONTENTS_LAVA|CONTENTS_SLIME|CONTENTS_WATER))) {
				passent = ent;
				hitent = viewer;
				VectorCopy(middle, start);
				VectorCopy(eye, end);
			}
			contents_mask ^= (CONTENTS_LAVA|CONTENTS_SLIME|CONTENTS_WATER);
		}

		BotAI_Trace(&trace, start, NULL, NULL, end, passent, contents_mask);

		waterfactor = 1.0;
		if (trace.contents & (CONTENTS_LAVA|CONTENTS_SLIME|CONTENTS_WATER)) {

			if (1) {

				contents_mask &= ~(CONTENTS_LAVA|CONTENTS_SLIME|CONTENTS_WATER);
				BotAI_Trace(&trace, trace.endpos, NULL, NULL, end, passent, contents_mask);
				waterfactor = 0.5;
			}
		}

		if (trace.fraction >= 1 || trace.ent == hitent) {

			otherinfog = (AAS_PointContents(middle) & CONTENTS_FOG);
			if (infog && otherinfog) {
				VectorSubtract(trace.endpos, eye, dir);
				fogdist = VectorLength(dir);
			}
			else if (infog) {
				VectorCopy(trace.endpos, start);
				BotAI_Trace(&trace, start, NULL, NULL, eye, viewer, CONTENTS_FOG);
				VectorSubtract(eye, trace.endpos, dir);
				fogdist = VectorLength(dir);
			}
			else if (otherinfog) {
				VectorCopy(trace.endpos, end);
				BotAI_Trace(&trace, eye, NULL, NULL, end, viewer, CONTENTS_FOG);
				VectorSubtract(end, trace.endpos, dir);
				fogdist = VectorLength(dir);
			}
			else {

				fogdist = 0;
			}

			vis = 1 / ((fogdist * fogdist * 0.001) < 1 ? 1 : (fogdist * fogdist * 0.001));

			vis *= waterfactor;

			if (vis > bestvis) bestvis = vis;

			if (bestvis >= 0.95) return bestvis;
		}

		if (i == 0) middle[2] += entinfo.mins[2];
		else if (i == 1) middle[2] += entinfo.maxs[2] - entinfo.mins[2];
	}
	return bestvis;
}

int BotFindEnemy(bot_state_t *bs, int curenemy) {
	int i, healthdecrease;
	float f, dist, curdist, alertness, easyfragger, vis;
	aas_entityinfo_t entinfo, curenemyinfo;
	vec3_t dir, angles;

	alertness = Characteristic_BFloat(bs->character, CHARACTERISTIC_ALERTNESS, 0, 1);
	easyfragger = Characteristic_BFloat(bs->character, CHARACTERISTIC_EASY_FRAGGER, 0, 1);

	healthdecrease = bs->lasthealth > bs->inventory[INVENTORY_HEALTH];

	bs->lasthealth = bs->inventory[INVENTORY_HEALTH];

	if (curenemy >= 0) {
		BotEntityInfo(curenemy, &curenemyinfo);
		VectorSubtract(curenemyinfo.origin, bs->origin, dir);
		curdist = VectorLength(dir);
	}
	else {
		curdist = 0;
	}

	for (i = 0; i < MAX_CLIENTS; i++) {

		if (i == bs->client) continue;

		if (i == curenemy) continue;

		BotEntityInfo(i, &entinfo);

		if (!entinfo.valid) continue;

		if (EntityIsDead(&entinfo) || entinfo.number == bs->entitynum) continue;

		if (EntityIsInvisible(&entinfo) && !EntityIsShooting(&entinfo)) {
			continue;
		}

		if (easyfragger < 0.5 && EntityIsChatting(&entinfo)) continue;

		if (lastteleport_time > AAS_Time() - 3) {
			VectorSubtract(entinfo.origin, lastteleport_origin, dir);
			if (VectorLength(dir) < 70) continue;
		}

		VectorSubtract(entinfo.origin, bs->origin, dir);
		dist = VectorLength(dir);

		if (curenemy >= 0 && dist > curdist) continue;

		if (dist > 900 + alertness * 4000) continue;

		if (BotSameTeam(bs, i)) continue;

		if (curenemy < 0 && (healthdecrease || EntityIsShooting(&entinfo))) f = 360;
		else f = 90 + (dist > 810 ? 810 : dist) / 3;

		vis = BotEntityVisible(bs->entitynum, bs->eye, bs->viewangles, f, i);
		if (vis <= 0) continue;

		if (curenemy < 0 && dist > 200 && !healthdecrease && !EntityIsShooting(&entinfo))
		{

			VectorSubtract(bs->origin, entinfo.origin, dir);
			vectoangles(dir, angles);

			if (!InFieldOfVision(entinfo.angles, 120, angles)) {

				BotUpdateBattleInventory(bs, i);

				if (BotWantsToRetreat(bs)) continue;
			}
		}

		bs->enemy = entinfo.number;
		if (curenemy >= 0) bs->enemysight_time = AAS_Time() - 2;
		else bs->enemysight_time = AAS_Time();
		bs->enemysuicide = 0;
		bs->enemydeath_time = 0;
		return 1;
	}
	return 0;
}

#define CHARACTERISTIC_REACTIONTIME 6
#define CHARACTERISTIC_AIM_ACCURACY 7
#define CHARACTERISTIC_AIM_ACCURACY_MACHINEGUN 8
#define CHARACTERISTIC_AIM_ACCURACY_SHOTGUN 9
#define CHARACTERISTIC_AIM_ACCURACY_ROCKETLAUNCHER 10
#define CHARACTERISTIC_AIM_ACCURACY_GRENADELAUNCHER 11
#define CHARACTERISTIC_AIM_ACCURACY_LIGHTNING 12
#define CHARACTERISTIC_AIM_ACCURACY_PLASMAGUN 13
#define CHARACTERISTIC_AIM_ACCURACY_RAILGUN 14
#define CHARACTERISTIC_AIM_ACCURACY_BFG10K 15
#define CHARACTERISTIC_AIM_SKILL 16
#define CHARACTERISTIC_AIM_SKILL_ROCKETLAUNCHER 17
#define CHARACTERISTIC_AIM_SKILL_GRENADELAUNCHER 18
#define CHARACTERISTIC_AIM_SKILL_PLASMAGUN 19
#define CHARACTERISTIC_AIM_SKILL_BFG10K 20
#define CHARACTERISTIC_CHAT_REPLY 35
#define CHARACTERISTIC_FIRETHROTTLE 47
#define CHARACTERISTIC_GENDER 1
#define MASK_SHOT 0x6000001
#define DAMAGETYPE_RADIAL 2
#define WFL_FIRERELEASED 1
#define BFL_ATTACKED 2
#define BFL_AVOIDRIGHT 16
#define BFL_IDEALVIEWSET 32
#define WEAPON_READY 0
#define TFL_FUNCBOB 0x01000000
#define PITCH 0
#define YAW 1
#define MOVERESULT_MOVEMENTVIEW 1
#define WEAPONINDEX_MACHINEGUN 2
#define PRT_MESSAGE 1
#define PRT_WARNING 2
#define MAX_MESSAGE_SIZE 128
#define MAX_NETNAME 36
#define CMS_CHAT 1
#define MTCONTEXT_REPLYCHAT 128
#define ST_TEAM 0x8000
#define NETNAME 0
#define MESSAGE 2
#define CONTEXT_NORMAL 1
#define CONTEXT_NEARBYITEM 2
#define CONTEXT_NAMES 1024
#define CONTEXT_CTFREDTEAM 4
#define CONTEXT_CTFBLUETEAM 8
#define CONTEXT_REPLY 16
#define ET_EVENTS 12
#define EV_EVENT_BITS 0x300
#define EV_OBITUARY 58
#define EV_GLOBAL_SOUND 46
#define EV_PLAYER_TELEPORT_IN 42
#define EV_GENERAL_SOUND 45
#define MAX_SOUNDS 256
#define CS_SOUNDS 288
#define GT_TOURNAMENT 1
#define CHAT_GENDERLESS 0
#define CHAT_GENDERFEMALE 1
#define CHAT_GENDERMALE 2
#define PERS_HITS 1
#define MAX_NODESWITCHES 50
#define VectorClear(a) ((a)[0]=(a)[1]=(a)[2]=0)
#define VectorMA(v, s, b, o) ((o)[0]=(v)[0]+(s)*(b)[0],(o)[1]=(v)[1]+(s)*(b)[1],(o)[2]=(v)[2]+(s)*(b)[2])
#define DotProduct(x,y) ((x)[0]*(y)[0]+(x)[1]*(y)[1]+(x)[2]*(y)[2])
#define strcmp _builtin_strcmp
#define fabs _builtin_fabsf
float _builtin_fabsf(float);
int _builtin_strcmp(const char *, const char *);

typedef struct {
    char name[80];
    char model[80];
    int flags;
    float gravity;
    int damage;
    float radius;
    int visdamage;
    int damagetype;
    int healthinc;
    float push;
    float detonation;
    float bounce;
    float bouncefric;
    float bouncestop;
} projectileinfo_t;

typedef struct {
    int valid;
    int number;
    char name[80];
    char model[80];
    int level;
    int weaponindex;
    int flags;
    char projectile[80];
    int numprojectiles;
    float hspread;
    float vspread;
    float speed;
    float acceleration;
    vec3_t recoil;
    vec3_t offset;
    vec3_t angleoffset;
    float extrazvelocity;
    int ammoamount;
    int ammoindex;
    float activate;
    float reload;
    float spinup;
    float spindown;
    projectileinfo_t proj;
} weaponinfo_t;

typedef struct {
    int startsolid;
    float fraction;
    vec3_t endpos;
    int ent;
    int lastarea;
    int area;
    int planenum;
} aas_trace_t;

typedef struct {
    vec3_t endpos;
    int endarea;
    vec3_t velocity;
    aas_trace_t trace;
    int presencetype;
    int stopevent;
    int endcontents;
    float time;
} aas_clientmove_t;

typedef struct bot_consolemessage_s {
    int handle;
    float time;
    int type;
    char message[MAX_MESSAGE_SIZE];
    struct bot_consolemessage_s *prev, *next;
} bot_consolemessage_t;

typedef struct {
    int offset;
    int length;
} bot_matchvariable_t;

typedef struct {
    char string[MAX_MESSAGE_SIZE];
    int type;
    int subtype;
    bot_matchvariable_t variables[8];
} bot_match_t;

typedef struct {
    int trType;
    int trTime;
    int trDuration;
    vec3_t trBase;
    vec3_t trDelta;
} trajectory_t;

typedef struct {
    int number;
    int eType;
    int eFlags;
    trajectory_t pos;
    trajectory_t apos;
    int time;
    int time2;
    vec3_t origin;
    vec3_t origin2;
    vec3_t angles;
    vec3_t angles2;
    int otherEntityNum;
    int otherEntityNum2;
    int groundEntityNum;
    int constantLight;
    int loopSound;
    int modelindex;
    int modelindex2;
    int clientNum;
    int frame;
    int solid;
    int event;
    int eventParm;
    int powerups;
    int weapon;
    int legsAnim;
    int torsoAnim;
} entityState_t;

typedef struct {
    int linked;
    int linkcount;
    int svFlags;
    int bmodel;
    vec3_t mins, maxs;
    int contents;
    vec3_t absmin, absmax;
    vec3_t currentOrigin;
    vec3_t currentAngles;
    int ownerNum;
} entityShared_t;

typedef struct {
    entityState_t s;
    char pad1[408 - sizeof(entityState_t)];
    entityShared_t r;
    void *client;
    int inuse;
    char pad2[540 - 512];
    int eventTime;
    char pad3[792 - 544];
} gentity_t;

extern gentity_t g_entities[];
extern int max_bspmodelindex;
extern cvar_t *bot_grapple;
extern cvar_t *bot_fastchat;
extern cvar_t *bot_nochat;
extern cvar_t *bot_testrchat;
extern cvar_t *g_gametype;

void BotGetWeaponInfo(int weaponstate, int weapon, weaponinfo_t *weaponinfo);
int AAS_PredictClientMovement(aas_clientmove_t *move, int entnum, vec3_t origin, int presencetype, int onground,
	vec3_t velocity, vec3_t cmdmove, int cmdframes, int maxframes, float frametime, int stopevent, int stopareanum, int visualize);
int BotPredictVisiblePosition(vec3_t origin, int areanum, bot_goal_t *goal, int travelflags, vec3_t target);
void EA_View(int client, vec3_t viewangles);
void EA_Attack(int client);
void EA_Command(int client, char *command);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
void SV_GetServerinfo(char *buffer, int bufferSize);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
int AAS_NextBSPEntity(int ent);
int AAS_ValueForBSPEpairKey(int ent, char *key, char *value, int size);
int AAS_FloatForBSPEpairKey(int ent, char *key, float *value);
int VectorCompare(const vec3_t v1, const vec3_t v2);
void AAS_PresenceTypeBoundingBox(int presencetype, vec3_t mins, vec3_t maxs);
int AAS_AreaReachability(int areanum);
void AIEnter_Seek_ActivateEntity(bot_state_t *bs);
int AINode_Seek_NBG(bot_state_t *bs);
int AINode_Seek_LTG(bot_state_t *bs);
int AINode_Stand(bot_state_t *bs);
void AIEnter_Stand(bot_state_t *bs);
void AIEnter_Seek_LTG(bot_state_t *bs);
void BotRemoveConsoleMessage(int chatstate, int handle);
int BotNumConsoleMessages(int chatstate);
int BotNextConsoleMessage(int chatstate, bot_consolemessage_t *cm);
void UnifyWhiteSpaces(char *string);
void BotReplaceSynonyms(char *string, unsigned long context);
int BotMatchMessage(bot_state_t *bs, char *message);
int BotFindMatch(char *str, bot_match_t *match, unsigned long context);
void BotMatchVariable(bot_match_t *match, int variable, char *buf, int size);
int Export_BotLibVarSet(char *var_name, char *value);
int BotReplyChat(int chatstate, char *message, int mcontext, int vcontext, char *var0, char *var1, char *var2, char *var3, char *var4, char *var5, char *var6, char *var7);
int BotValidChatPosition(bot_state_t *bs);
int NumBots(void);
float BotChatTime(bot_state_t *bs);
void BotGoForPowerups(bot_state_t *bs);
int BotAI_GetSnapshotEntity(int clientNum, int sequence, entityState_t *state);
int BotAI_GetEntityState(int entityNum, entityState_t *state);
void Characteristic_String(int character, int index, char *buf, int size);
void SV_GetUserinfo(int index, char *buffer, int bufferSize);
void Info_SetValueForKey(char *s, const char *key, const char *value);
void SV_SetUserinfo(int index, const char *val);
void BotSetChatGender(int chatstate, int gender);
void BotSetChatName(int chatstate, char *name);
void BotSetTeleportTime(bot_state_t *bs);
void BotUpdateInventory(bot_state_t *bs);
int BotIntermission(bot_state_t *bs);
int BotIsObserver(bot_state_t *bs);
void BotTeamAI(bot_state_t *bs);
int BotChat_EnterGame(bot_state_t *bs);
void BotResetNodeSwitches(void);
void BotDumpGoalStack(int goalstate);
void BotDumpAvoidGoals(int goalstate);
void BotDumpNodeSwitches(bot_state_t *bs);
cvar_t *Cvar_Get(const char *var_name, const char *value, int flags);
void BotInitWaypoints(void);
int BotCTFTeam(bot_state_t *bs);

void BotAimAtEnemy(bot_state_t *bs) {
	int i, enemyvisible;
	float dist, f, aim_skill, aim_accuracy, speed, reactiontime;
	vec3_t dir, bestorigin, end, start, groundtarget, cmdmove, enemyvelocity;
	vec3_t mins = {-4,-4,-4}, maxs = {4, 4, 4};
	weaponinfo_t wi;
	aas_entityinfo_t entinfo;
	bot_goal_t goal;
	bsp_trace_t trace;
	vec3_t target;

	if (bs->enemy < 0) return;

	aim_skill = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_SKILL, 0, 1);
	aim_accuracy = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_ACCURACY, 0, 1);

	if (aim_skill > 0.95) {
		reactiontime = 0.5 * Characteristic_BFloat(bs->character, CHARACTERISTIC_REACTIONTIME, 0, 1);
		if (bs->enemysight_time > AAS_Time() - reactiontime) return;
		if (bs->teleport_time > AAS_Time() - reactiontime) return;
	}

	BotGetWeaponInfo(bs->ws, bs->weaponnum, &wi);
	if (wi.number == WP_MACHINEGUN) {
		aim_accuracy = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_ACCURACY_MACHINEGUN, 0, 1);
	}
	if (wi.number == WP_SHOTGUN) {
		aim_accuracy = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_ACCURACY_SHOTGUN, 0, 1);
	}
	if (wi.number == WP_GRENADE_LAUNCHER) {
		aim_accuracy = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_ACCURACY_GRENADELAUNCHER, 0, 1);
		aim_skill = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_SKILL_GRENADELAUNCHER, 0, 1);
	}
	if (wi.number == WP_ROCKET_LAUNCHER) {
		aim_accuracy = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_ACCURACY_ROCKETLAUNCHER, 0, 1);
		aim_skill = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_SKILL_ROCKETLAUNCHER, 0, 1);
	}
	if (wi.number == WP_LIGHTNING) {
		aim_accuracy = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_ACCURACY_LIGHTNING, 0, 1);
	}
	if (wi.number == WP_RAILGUN) {
		aim_accuracy = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_ACCURACY_RAILGUN, 0, 1);
	}
	if (wi.number == WP_PLASMAGUN) {
		aim_accuracy = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_ACCURACY_PLASMAGUN, 0, 1);
		aim_skill = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_SKILL_PLASMAGUN, 0, 1);
	}
	if (wi.number == WP_BFG) {
		aim_accuracy = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_ACCURACY_BFG10K, 0, 1);
		aim_skill = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_SKILL_BFG10K, 0, 1);
	}

	if (aim_accuracy <= 0) aim_accuracy = 0.0001;

	BotEntityInfo(bs->enemy, &entinfo);

	if (EntityIsInvisible(&entinfo)) {
		if (random() > 0.1) aim_accuracy *= 0.4;
	}

	VectorSubtract(entinfo.origin, entinfo.lastvisorigin, enemyvelocity);
	f = 1 / entinfo.update_time;
	VectorScale(enemyvelocity, f, enemyvelocity);

	if (bs->enemyposition_time < AAS_Time()) {

		bs->enemyposition_time = AAS_Time() + 0.5;
		VectorCopy(enemyvelocity, bs->enemyvelocity);
		VectorCopy(entinfo.origin, bs->enemyorigin);
	}

	if (aim_skill < 0.9) {
		VectorSubtract(entinfo.origin, bs->enemyorigin, dir);

		if (VectorLength(dir) > 48) {

			if (DotProduct(bs->enemyvelocity, enemyvelocity) < 0) {

				aim_accuracy *= 0.7;
			}
		}
	}

	enemyvisible = BotEntityVisible(bs->entitynum, bs->eye, bs->viewangles, 360, bs->enemy);

	if (enemyvisible) {

		VectorCopy(entinfo.origin, bestorigin);
		bestorigin[2] += 8;

		VectorCopy(bs->origin, start);
		start[2] += bs->cur_ps.viewheight;
		start[2] += wi.offset[2];

		BotAI_Trace(&trace, start, mins, maxs, bestorigin, bs->entitynum, MASK_SHOT);

		if (trace.fraction <= 1 && trace.ent != entinfo.number) {
			bestorigin[2] += 16;
		}

		if (wi.speed) {

			VectorSubtract(bestorigin, bs->origin, dir);
			dist = VectorLength(dir);
			VectorSubtract(entinfo.origin, bs->enemyorigin, dir);

			if (!(dist > 100 && VectorLength(dir) < 32)) {

				if (aim_skill > 0.8 &&

						bs->cur_ps.weaponstate == WEAPON_READY) {
					aas_clientmove_t move;
					vec3_t origin;

					VectorSubtract(entinfo.origin, bs->origin, dir);

					dist = VectorLength(dir);

					VectorSubtract(entinfo.origin, entinfo.lastvisorigin, dir);

					f = 1 / entinfo.update_time;
					VectorScale(dir, f, dir);

					VectorCopy(entinfo.origin, origin);
					origin[2] += 1;

					VectorClear(cmdmove);

					AAS_PredictClientMovement(&move, bs->enemy, origin,
														PRESENCE_CROUCH, 0,
														dir, cmdmove, 0,
														dist * 10 / wi.speed, 0.1, 0, 0, 0);
					VectorCopy(move.endpos, bestorigin);
				}

				else if (aim_skill > 0.4) {
					VectorSubtract(entinfo.origin, bs->origin, dir);

					dist = VectorLength(dir);

					VectorSubtract(entinfo.origin, entinfo.lastvisorigin, dir);
					dir[2] = 0;

					speed = VectorNormalize(dir) / entinfo.update_time;

					f = (dist / wi.speed) * speed;
					VectorMA(entinfo.origin, f, dir, bestorigin);
				}
			}
		}

		if (aim_skill > 0.6 && wi.proj.damagetype & DAMAGETYPE_RADIAL) {

			if (entinfo.origin[2] < bs->origin[2] + 16) {

				VectorCopy(entinfo.origin, end);
				end[2] -= 64;
				BotAI_Trace(&trace, entinfo.origin, NULL, NULL, end, entinfo.number, MASK_SHOT);

				VectorCopy(bestorigin, groundtarget);
				if (trace.startsolid) groundtarget[2] = entinfo.origin[2] - 16;
				else groundtarget[2] = trace.endpos[2] - 8;

				BotAI_Trace(&trace, start, NULL, NULL, groundtarget, bs->entitynum, MASK_SHOT);

				if (fabs(trace.endpos[2] - groundtarget[2]) < 50) {
					VectorSubtract(trace.endpos, groundtarget, dir);

					if (VectorLength(dir) < 60) {
						VectorSubtract(trace.endpos, start, dir);

						if (VectorLength(dir) > 100) {

							trace.endpos[2] += 1;
							BotAI_Trace(&trace, trace.endpos, NULL, NULL, entinfo.origin, entinfo.number, MASK_SHOT);
							if (trace.fraction >= 1) {

								VectorCopy(groundtarget, bestorigin);
							}
						}
					}
				}
			}
		}
		bestorigin[0] += 20 * crandom() * (1 - aim_accuracy);
		bestorigin[1] += 20 * crandom() * (1 - aim_accuracy);
		bestorigin[2] += 10 * crandom() * (1 - aim_accuracy);
	}
	else {

		VectorCopy(bs->lastenemyorigin, bestorigin);
		bestorigin[2] += 8;

		if (aim_skill > 0.5) {

			if (wi.number == WP_BFG ||
				wi.number == WP_ROCKET_LAUNCHER ||
				wi.number == WP_GRENADE_LAUNCHER) {

				goal.entitynum = bs->client;
				goal.areanum = bs->areanum;
				VectorCopy(bs->eye, goal.origin);
				VectorSet(goal.mins, -8, -8, -8);
				VectorSet(goal.maxs, 8, 8, 8);

				if (BotPredictVisiblePosition(bs->lastenemyorigin, bs->lastenemyareanum, &goal, TFL_DEFAULT, target)) {
					VectorCopy(target, bestorigin);
					bestorigin[2] -= 20;
				}
				aim_accuracy = 1;
			}
		}
	}

	if (enemyvisible) {
		BotAI_Trace(&trace, bs->eye, NULL, NULL, bestorigin, bs->entitynum, MASK_SHOT);
		VectorCopy(trace.endpos, bs->aimtarget);
	}
	else {
		VectorCopy(bestorigin, bs->aimtarget);
	}

	VectorSubtract(bestorigin, bs->eye, dir);

	if (wi.number == WP_MACHINEGUN ||
		wi.number == WP_SHOTGUN ||
		wi.number == WP_LIGHTNING ||
		wi.number == WP_RAILGUN) {

		dist = VectorLength(dir);
		if (dist > 150) dist = 150;
		f = 0.6 + dist / 150 * 0.4;
		aim_accuracy *= f;
	}

	if (aim_accuracy < 0.8) {
		VectorNormalize(dir);
		for (i = 0; i < 3; i++) dir[i] += 0.3 * crandom() * (1 - aim_accuracy);
	}

	vectoangles(dir, bs->ideal_viewangles);

	bs->ideal_viewangles[PITCH] += 6 * wi.vspread * crandom() * (1 - aim_accuracy);
	bs->ideal_viewangles[PITCH] = AngleMod(bs->ideal_viewangles[PITCH]);
	bs->ideal_viewangles[YAW] += 6 * wi.hspread * crandom() * (1 - aim_accuracy);
	bs->ideal_viewangles[YAW] = AngleMod(bs->ideal_viewangles[YAW]);

	if (aim_accuracy > 0.9 && bs->enemysight_time < AAS_Time() - 1) {

		if (bs->ideal_viewangles[PITCH] > 180) bs->ideal_viewangles[PITCH] -= 360;
		VectorCopy(bs->ideal_viewangles, bs->viewangles);
		EA_View(bs->client, bs->viewangles);
	}
}

void BotCheckAttack(bot_state_t *bs) {
	float points, reactiontime, fov, firethrottle;
	bsp_trace_t bsptrace;
	vec3_t forward, right, start, end, dir, angles;
	weaponinfo_t wi;
	bsp_trace_t trace;
	aas_entityinfo_t entinfo;
	vec3_t mins = {-8, -8, -8}, maxs = {8, 8, 8};

	if (bs->enemy < 0) return;

	reactiontime = Characteristic_BFloat(bs->character, CHARACTERISTIC_REACTIONTIME, 0, 1);
	if (bs->enemysight_time > AAS_Time() - reactiontime) return;
	if (bs->teleport_time > AAS_Time() - reactiontime) return;

	if (bs->weaponchange_time > AAS_Time() - 0.1) return;

	if (bs->firethrottlewait_time > AAS_Time()) return;
	firethrottle = Characteristic_BFloat(bs->character, CHARACTERISTIC_FIRETHROTTLE, 0, 1);
	if (bs->firethrottleshoot_time < AAS_Time()) {
		if (random() > firethrottle) {
			bs->firethrottlewait_time = AAS_Time() + firethrottle;
			bs->firethrottleshoot_time = 0;
		}
		else {
			bs->firethrottleshoot_time = AAS_Time() + 1 - firethrottle;
			bs->firethrottlewait_time = 0;
		}
	}

	BotEntityInfo(bs->enemy, &entinfo);
	VectorSubtract(entinfo.origin, bs->eye, dir);

	if (VectorLength(dir) < 100) fov = 120;
	else fov = 50;

	vectoangles(dir, angles);
	if (!InFieldOfVision(bs->viewangles, fov, angles)) return;
	BotAI_Trace(&bsptrace, bs->eye, NULL, NULL, bs->aimtarget, bs->client, CONTENTS_SOLID|CONTENTS_PLAYERCLIP);
	if (bsptrace.fraction < 1 && bsptrace.ent != bs->enemy) return;

	BotGetWeaponInfo(bs->ws, bs->weaponnum, &wi);

	VectorCopy(bs->origin, start);
	start[2] += bs->cur_ps.viewheight;
	AngleVectors(bs->viewangles, forward, right, NULL);
	start[0] += forward[0] * wi.offset[0] + right[0] * wi.offset[1];
	start[1] += forward[1] * wi.offset[0] + right[1] * wi.offset[1];
	start[2] += forward[2] * wi.offset[0] + right[2] * wi.offset[1] + wi.offset[2];

	points = 1000;
	VectorMA(start, points, forward, end);
	points = -12;
	VectorMA(start, points, forward, start);
	BotAI_Trace(&trace, start, mins, maxs, end, bs->entitynum, MASK_SHOT);

	if (trace.ent != bs->enemy) {

		if (trace.ent > 0 && trace.ent <= MAX_CLIENTS) {

			if (BotSameTeam(bs, trace.ent)) return;
		}

		if (wi.proj.damagetype & DAMAGETYPE_RADIAL) {
			if (trace.fraction * 1000 < wi.proj.radius) {
				points = (wi.proj.damage - 0.5 * trace.fraction * 1000) * 0.5;
				if (points > 0) {
					return;
				}
			}
		}
	}

	if (wi.flags & WFL_FIRERELEASED) {
		if (bs->flags & BFL_ATTACKED) {
			EA_Attack(bs->client);
		}
	}
	else {
		EA_Attack(bs->client);
	}
	bs->flags ^= BFL_ATTACKED;
}

void BotMapScripts(bot_state_t *bs) {
	char info[1024];
	char mapname[128];
	int i, shootbutton;
	float aim_accuracy;
	aas_entityinfo_t entinfo;
	vec3_t dir;

	SV_GetServerinfo(info, sizeof(info));

	strncpy(mapname, Info_ValueForKey( info, "mapname" ), sizeof(mapname)-1);
	mapname[sizeof(mapname)-1] = '\0';

	if (!Q_stricmp(mapname, "q3tourney6")) {
		vec3_t mins = {700, 204, 672}, maxs = {964, 468, 680};
		vec3_t buttonorg = {304, 352, 920};

		bs->tfl &= ~TFL_FUNCBOB;

		if (bs->origin[0] > mins[0] && bs->origin[0] < maxs[0]) {
			if (bs->origin[1] > mins[1] && bs->origin[1] < maxs[1]) {
				if (bs->origin[2] < mins[2]) {
					return;
				}
			}
		}
		shootbutton = 0;

		for (i = 0; i < MAX_CLIENTS; i++) {

			if (i == bs->client) continue;

			BotEntityInfo(i, &entinfo);

			if (!entinfo.valid) continue;

			if (EntityIsDead(&entinfo) || entinfo.number == bs->entitynum) continue;

			if (entinfo.origin[0] > mins[0] && entinfo.origin[0] < maxs[0]) {
				if (entinfo.origin[1] > mins[1] && entinfo.origin[1] < maxs[1]) {
					if (entinfo.origin[2] < mins[2]) {

						if (BotSameTeam(bs, i)) {
							shootbutton = 0;
							break;
						}
						else {
							shootbutton = 1;
						}
					}
				}
			}
		}
		if (shootbutton) {
			bs->flags |= BFL_IDEALVIEWSET;
			VectorSubtract(buttonorg, bs->eye, dir);
			vectoangles(dir, bs->ideal_viewangles);
			aim_accuracy = Characteristic_BFloat(bs->character, CHARACTERISTIC_AIM_ACCURACY, 0, 1);
			bs->ideal_viewangles[PITCH] += 8 * crandom() * (1 - aim_accuracy);
			bs->ideal_viewangles[PITCH] = AngleMod(bs->ideal_viewangles[PITCH]);
			bs->ideal_viewangles[YAW] += 8 * crandom() * (1 - aim_accuracy);
			bs->ideal_viewangles[YAW] = AngleMod(bs->ideal_viewangles[YAW]);

			if (InFieldOfVision(bs->viewangles, 20, bs->ideal_viewangles)) {
				EA_Attack(bs->client);
			}
		}
	}
}

int BotEntityToActivate(int entitynum) {
	int i, ent, cur_entities[10];
	char model[MAX_INFO_STRING], tmpmodel[128];
	char target[128], classname[128];
	float health;
	char targetname[10][128];
	aas_entityinfo_t entinfo;

	BotEntityInfo(entitynum, &entinfo);
	Com_sprintf(model, sizeof( model ), "*%d", entinfo.modelindex);
	for (ent = AAS_NextBSPEntity(0); ent; ent = AAS_NextBSPEntity(ent)) {
		if (!AAS_ValueForBSPEpairKey(ent, "model", tmpmodel, sizeof(tmpmodel))) continue;
		if (!strcmp(model, tmpmodel)) break;
	}
	if (!ent) {
		BotAI_Print(PRT_ERROR, "BotEntityToActivate: no entity found with model %s\n", model);
		return 0;
	}
	AAS_ValueForBSPEpairKey(ent, "classname", classname, sizeof(classname));
	if (!classname) {
		BotAI_Print(PRT_ERROR, "BotEntityToActivate: entity with model %s has no classname\n", model);
		return 0;
	}

	if (!strcmp(classname, "func_door")) {
		if (AAS_FloatForBSPEpairKey(ent, "health", &health)) {

			if (health) return ent;
		}
	}

	if (!AAS_ValueForBSPEpairKey(ent, "targetname", targetname[0], sizeof(targetname[0]))) {
		return 0;
	}

	cur_entities[0] = AAS_NextBSPEntity(0);
	for (i = 0; i >= 0 && i < 10;) {
		for (ent = cur_entities[i]; ent; ent = AAS_NextBSPEntity(ent)) {
			if (!AAS_ValueForBSPEpairKey(ent, "target", target, sizeof(target))) continue;
			if (!strcmp(targetname[i], target)) {
				cur_entities[i] = AAS_NextBSPEntity(ent);
				break;
			}
		}
		if (!ent) {
			BotAI_Print(PRT_ERROR, "BotEntityToActivate: no entity with target \"%s\"\n", targetname[i]);
			i--;
			continue;
		}
		if (!AAS_ValueForBSPEpairKey(ent, "classname", classname, sizeof(classname))) {
			BotAI_Print(PRT_ERROR, "BotEntityToActivate: entity with target \"%s\" has no classname\n", targetname[i]);
			continue;
		}
		if (!strcmp(classname, "func_button")) {

			return ent;
		}
		else if (!strcmp(classname, "trigger_multiple")) {

			return ent;
		}
		else {
			i--;
		}
	}
	BotAI_Print(PRT_ERROR, "BotEntityToActivate: unknown activator with classname \"%s\"\n", classname);
	return 0;
}

vec3_t VEC_UP		= {0, -1,  0};
vec3_t MOVEDIR_UP	= {0,  0,  1};
vec3_t VEC_DOWN		= {0, -2,  0};
vec3_t MOVEDIR_DOWN	= {0,  0, -1};

void BotSetMovedir(vec3_t angles, vec3_t movedir) {
	if (VectorCompare(angles, VEC_UP)) {
		VectorCopy(MOVEDIR_UP, movedir);
	}
	else if (VectorCompare(angles, VEC_DOWN)) {
		VectorCopy(MOVEDIR_DOWN, movedir);
	}
	else {
		AngleVectors(angles, movedir, NULL, NULL);
	}
}

void BotModelMinsMaxs(int modelindex, vec3_t mins, vec3_t maxs) {
	gentity_t *ent;
	int i;

	ent = &g_entities[0];
	for (i = 0; i < level.num_entities; i++, ent++) {
		if ( !ent->inuse ) {
			continue;
		}
		if (ent->s.modelindex == modelindex) {
			VectorCopy(ent->r.mins, mins);
			VectorCopy(ent->r.maxs, maxs);
			return;
		}
	}
	VectorClear(mins);
	VectorClear(maxs);
}

void BotAIBlocked(bot_state_t *bs, bot_moveresult_t *moveresult, int activate) {
	int movetype, ent, i, areas[10], numareas, modelindex;
	char classname[128], model[128];
	float lip, dist, health, angle, s;
	vec3_t hordir, size, start, end, mins, maxs, sideward, angles;
	vec3_t movedir, origin, goalorigin, bboxmins, bboxmaxs;
	vec3_t up = {0, 0, 1}, extramins = {-1, -1, -1}, extramaxs = {1, 1, 1};
	aas_entityinfo_t entinfo;

	if (!moveresult->blocked) {
		return;
	}

	BotEntityInfo(moveresult->blockentity, &entinfo);

	if (entinfo.modelindex > 0 && entinfo.modelindex <= max_bspmodelindex && activate) {

		ent = BotEntityToActivate(entinfo.number);
		if (!ent) {
			strcpy(classname, "");
		}
		else {
			AAS_ValueForBSPEpairKey(ent, "classname", classname, sizeof(classname));
		}
		if (!strcmp(classname, "func_button")) {

			AAS_ValueForBSPEpairKey(ent, "model", model, sizeof(model));
			modelindex = atoi(model+1);

			if (!modelindex) return;
			VectorClear(angles);
			BotModelMinsMaxs(modelindex, mins, maxs);

			AAS_FloatForBSPEpairKey(ent, "lip", &lip);
			if (!lip) lip = 4;

			AAS_FloatForBSPEpairKey(ent, "angle", &angle);
			VectorSet(angles, 0, angle, 0);
			BotSetMovedir(angles, movedir);

			VectorSubtract(maxs, mins, size);
			VectorAdd(mins, maxs, origin);
			s = 0.5;
			VectorScale(origin, s, origin);
			dist = fabs(movedir[0]) * size[0] + fabs(movedir[1]) * size[1] + fabs(movedir[2]) * size[2];
			dist *= 0.5;

			AAS_FloatForBSPEpairKey(ent, "health", &health);

			if (health) {

				s = -dist;
				VectorMA(origin, s, movedir, goalorigin);

				VectorSubtract(goalorigin, bs->origin, movedir);
				vectoangles(movedir, moveresult->ideal_viewangles);
				moveresult->flags |= MOVERESULT_MOVEMENTVIEW;

				EA_SelectWeapon(bs->client, WEAPONINDEX_MACHINEGUN);
				EA_Attack(bs->client);
				return;
			}
			else {

				AAS_PresenceTypeBoundingBox(PRESENCE_CROUCH, bboxmins, bboxmaxs);
				for (i = 0; i < 3; i++) {
					if (movedir[i] < 0) dist += fabs(movedir[i]) * fabs(bboxmaxs[i]);
					else dist += fabs(movedir[i]) * fabs(bboxmins[i]);
				}

				s = -dist;
				VectorMA(origin, s, movedir, goalorigin);

				VectorCopy(goalorigin, start);
				start[2] += 24;
				VectorCopy(start, end);
				end[2] -= 100;
				numareas = AAS_TraceAreas(start, end, areas, NULL, 10);

				for (i = 0; i < numareas; i++) {
					if (AAS_AreaReachability(areas[i])) {
						break;
					}
				}
				if (i < numareas) {

					VectorCopy(origin, bs->activategoal.origin);
					bs->activategoal.areanum = areas[i];
					VectorSubtract(mins, origin, bs->activategoal.mins);
					VectorSubtract(maxs, origin, bs->activategoal.maxs);

					VectorAdd(bs->activategoal.mins, extramins, bs->activategoal.mins);
					VectorAdd(bs->activategoal.maxs, extramaxs, bs->activategoal.maxs);

					bs->activategoal.entitynum = entinfo.number;
					bs->activategoal.number = 0;
					bs->activategoal.flags = 0;
					bs->activate_time = AAS_Time() + 10;
					AIEnter_Seek_ActivateEntity(bs);
				}
				else {
					if (bs->ainode == AINode_Seek_NBG) bs->nbg_time = 0;
					else if (bs->ainode == AINode_Seek_LTG) bs->ltg_time = 0;
				}
			}
		}
	}

	hordir[0] = moveresult->movedir[0];
	hordir[1] = moveresult->movedir[1];
	hordir[2] = 0;

	if (VectorNormalize(hordir) < 0.1) {
		VectorSet(angles, 0, 360 * random(), 0);
		AngleVectors(angles, hordir, NULL, NULL);
	}

	movetype = MOVE_WALK;

	VectorCopy(bs->origin, start);
	start[2] += 18;
	s = 5;
	VectorMA(start, s, hordir, end);
	VectorSet(mins, -16, -16, -24);
	VectorSet(maxs, 16, 16, 4);

	CrossProduct(hordir, up, sideward);

	if (bs->flags & BFL_AVOIDRIGHT) VectorNegate(sideward, sideward);

	if (movetype != MOVE_CROUCH || !BotMoveInDirection(bs->ms, hordir, 400, movetype)) {

		if (!BotMoveInDirection(bs->ms, sideward, 400, movetype)) {

			bs->flags ^= BFL_AVOIDRIGHT;

			VectorNegate(sideward, sideward);

			BotMoveInDirection(bs->ms, sideward, 400, movetype);
		}
	}

	if (bs->ainode == AINode_Seek_NBG) bs->nbg_time = 0;
	else if (bs->ainode == AINode_Seek_LTG) bs->ltg_time = 0;
}

void BotCheckConsoleMessages(bot_state_t *bs) {
	char botname[MAX_NETNAME], message[MAX_MESSAGE_SIZE], netname[MAX_NETNAME];
	float chat_reply;
	int context, handle;
	bot_consolemessage_t m;
	bot_match_t match;

	ClientName(bs->client, botname, sizeof(botname));

	while((handle = BotNextConsoleMessage(bs->cs, &m)) != 0) {

		if (BotNumConsoleMessages(bs->cs) < 10) {

			if (m.type == CMS_CHAT && m.time > AAS_Time() - (1 + random())) break;
		}

		UnifyWhiteSpaces(m.message);

		context = CONTEXT_NORMAL|CONTEXT_NEARBYITEM|CONTEXT_NAMES;
		if (BotCTFTeam(bs) == CTF_TEAM_RED) context |= CONTEXT_CTFREDTEAM;
		else context |= CONTEXT_CTFBLUETEAM;
		BotReplaceSynonyms(m.message, context);

		if (!BotMatchMessage(bs, m.message)) {

			if (m.type == CMS_CHAT && !bot_nochat->integer) {

				if (!BotFindMatch(m.message, &match, MTCONTEXT_REPLYCHAT)) {
					BotRemoveConsoleMessage(bs->cs, handle);
					continue;
				}

				if (match.subtype & ST_TEAM) {
					BotRemoveConsoleMessage(bs->cs, handle);
					continue;
				}

				BotMatchVariable(&match, NETNAME, netname, sizeof(netname));
				BotMatchVariable(&match, MESSAGE, message, sizeof(message));

				if (!Q_stricmp(netname, botname)) {
					BotRemoveConsoleMessage(bs->cs, handle);
					continue;
				}

				UnifyWhiteSpaces(message);

				if (bot_testrchat->integer) {

					Export_BotLibVarSet("bot_testrchat", "1");

					if (BotReplyChat(bs->cs, message, context, CONTEXT_REPLY,
															NULL, NULL,
															NULL, NULL,
															NULL, NULL,
															botname, netname)) {
						BotAI_Print(PRT_MESSAGE, "------------------------\n");
					}
					else {
						BotAI_Print(PRT_MESSAGE, "**** no valid reply ****\n");
					}
				}

				else if (bs->ainode != AINode_Stand && BotValidChatPosition(bs)) {
					chat_reply = Characteristic_BFloat(bs->character, CHARACTERISTIC_CHAT_REPLY, 0, 1);
					if (random() < 1.5 / (NumBots()+1) && random() < chat_reply) {

						if (BotReplyChat(bs->cs, message, context, CONTEXT_REPLY,
																NULL, NULL,
																NULL, NULL,
																NULL, NULL,
																botname, netname)) {

							BotRemoveConsoleMessage(bs->cs, handle);
							bs->stand_time = AAS_Time() + BotChatTime(bs);
							AIEnter_Stand(bs);

							break;
						}
					}
				}
			}
		}

		BotRemoveConsoleMessage(bs->cs, handle);
	}
}

void BotCheckEvents(bot_state_t *bs, entityState_t *state) {
	int event;
	char buf[128];

	if (bs->entityeventTime[state->number] == g_entities[state->number].eventTime) {
		return;
	}
	bs->entityeventTime[state->number] = g_entities[state->number].eventTime;

	if (state->eType > ET_EVENTS) {
		event = (state->eType - ET_EVENTS) & ~EV_EVENT_BITS;
	}
	else {
		event = state->event & ~EV_EVENT_BITS;
	}

	switch(event) {

		case EV_OBITUARY:
		{
			int target, attacker, mod;

			target = state->otherEntityNum;
			attacker = state->otherEntityNum2;
			mod = state->eventParm;

			if (target == bs->client) {
				bs->botdeathtype = mod;
				bs->lastkilledby = attacker;

				if (target == attacker) bs->botsuicide = 1;
				else bs->botsuicide = 0;

				bs->num_deaths++;
			}

			else if (attacker == bs->client) {
				bs->enemydeathtype = mod;
				bs->lastkilledplayer = target;
				bs->killedenemy_time = AAS_Time();

				bs->num_kills++;
			}
			else if (attacker == bs->enemy && target == attacker) {
				bs->enemysuicide = 1;
			}
			break;
		}
		case EV_GLOBAL_SOUND:
		{
			if (state->eventParm < 0 || state->eventParm > MAX_SOUNDS) {
				BotAI_Print(PRT_ERROR, "EV_GLOBAL_SOUND: eventParm (%d) out of range\n", state->eventParm);
				break;
			}
			SV_GetConfigstring(CS_SOUNDS + state->eventParm, buf, sizeof(buf));
			if (!strcmp(buf, "sound/teamplay/flagret_red.adp")) {

				bs->redflagstatus = 0;
				bs->flagstatuschanged = 1;
			}
			else if (!strcmp(buf, "sound/teamplay/flagret_blu.adp")) {

				bs->blueflagstatus = 0;
				bs->flagstatuschanged = 1;
			}
			else if (!strcmp(buf, "sound/items/poweruprespawn.adp")) {

				BotGoForPowerups(bs);
			}
			break;
		}
		case EV_PLAYER_TELEPORT_IN:
		{
			VectorCopy(state->origin, lastteleport_origin);
			lastteleport_time = AAS_Time();
			break;
		}
		case EV_GENERAL_SOUND:
		{

			if (state->number == bs->client) {
				if (state->eventParm < 0 || state->eventParm > MAX_SOUNDS) {
					BotAI_Print(PRT_ERROR, "EV_GENERAL_SOUND: eventParm (%d) out of range\n", state->eventParm);
					break;
				}

				SV_GetConfigstring(CS_SOUNDS + state->eventParm, buf, sizeof(buf));

				if (!strcmp(buf, "*falling1.adp")) {

					if (bs->inventory[INVENTORY_TELEPORTER] > 0) {

						EA_Use(bs->client);
					}
				}
			}
			break;
		}
	}
}

void BotCheckSnapshot(bot_state_t *bs) {
	int ent;
	entityState_t state;

	ent = 0;
	while( ( ent = BotAI_GetSnapshotEntity( bs->client, ent, &state ) ) != -1 ) {

		BotCheckEvents(bs, &state);
	}

	BotAI_GetEntityState(bs->client, &state);

	state.event = bs->cur_ps.externalEvent;
	state.eventParm = bs->cur_ps.externalEventParm;

	BotCheckEvents(bs, &state);
}

void BotCheckAir(bot_state_t *bs) {
	if (bs->inventory[INVENTORY_ENVIRONMENTSUIT] <= 0) {
		if (AAS_PointContents(bs->eye) & (CONTENTS_WATER|CONTENTS_SLIME|CONTENTS_LAVA)) {
			return;
		}
	}
	bs->lastair_time = AAS_Time();
}

void BotDeathmatchAI(bot_state_t *bs, float thinktime) {
	char gender[144], name[144], buf[144];
	char userinfo[MAX_INFO_STRING];
	int i;

    (void)thinktime;
	if (bs->setupcount > 0) {
		bs->setupcount--;
		if (bs->setupcount > 0) return;

		Characteristic_String(bs->character, CHARACTERISTIC_GENDER, gender, sizeof(gender));

		SV_GetUserinfo(bs->client, userinfo, sizeof(userinfo));
		Info_SetValueForKey(userinfo, "sex", gender);
		SV_SetUserinfo(bs->client, userinfo);

		if ( g_gametype->integer != GT_TOURNAMENT ) {
			Com_sprintf(buf, sizeof(buf), "team %s", bs->settings.team);
			EA_Command(bs->client, buf);
		}

		if (gender[0] == 'm') BotSetChatGender(bs->cs, CHAT_GENDERMALE);
		else if (gender[0] == 'f')  BotSetChatGender(bs->cs, CHAT_GENDERFEMALE);
		else  BotSetChatGender(bs->cs, CHAT_GENDERLESS);

		ClientName(bs->client, name, sizeof(name));
		BotSetChatName(bs->cs, name);

		bs->lastframe_health = bs->inventory[INVENTORY_HEALTH];
		bs->lasthitcount = bs->cur_ps.persistant[PERS_HITS];

		bs->setupcount = 0;
	}

	bs->flags &= ~BFL_IDEALVIEWSET;

	BotSetTeleportTime(bs);

	BotUpdateInventory(bs);

	BotCheckConsoleMessages(bs);

	BotCheckSnapshot(bs);

	BotCheckAir(bs);

	if (!BotIntermission(bs) && !BotIsObserver(bs)) {

		BotTeamAI(bs);
	}

	if (!bs->ainode) {
		AIEnter_Seek_LTG(bs);
	}

	if (!bs->entergamechat && bs->entergame_time > AAS_Time() - 8) {
		if (BotChat_EnterGame(bs)) {
			bs->stand_time = AAS_Time() + BotChatTime(bs);
			AIEnter_Stand(bs);
		}
		bs->entergamechat = 1;
	}

	BotResetNodeSwitches();

	for (i = 0; i < MAX_NODESWITCHES; i++) {
		if (bs->ainode(bs)) break;
	}

	if (!bs->inuse) return;

	if (i >= MAX_NODESWITCHES) {
		BotDumpGoalStack(bs->gs);
		BotDumpAvoidGoals(bs->gs);
		BotDumpNodeSwitches(bs);
		ClientName(bs->client, name, sizeof(name));
		BotAI_Print(PRT_ERROR, "%s at %1.1f switched more than %d AI nodes\n", name, AAS_Time(), MAX_NODESWITCHES);
	}

	bs->lastframe_health = bs->inventory[INVENTORY_HEALTH];
	bs->lasthitcount = bs->cur_ps.persistant[PERS_HITS];
}

void BotSetupDeathmatchAI(void) {
	int ent, modelnum;
	char model[128];

	gametype = Cvar_VariableIntegerValue("g_gametype");

	bot_rocketjump = Cvar_Get("bot_rocketjump", "1", 0);
	bot_grapple = Cvar_Get("bot_grapple", "0", 0);
	bot_fastchat = Cvar_Get("bot_fastchat", "0", 0);
	bot_nochat = Cvar_Get("bot_nochat", "1", 0);
	bot_testrchat = Cvar_Get("bot_testrchat", "0", 0);

	if (gametype == GT_CTF) {
		if (BotGetLevelItemGoal(-1, "Red Flag", &ctf_redflag) < 0)
			BotAI_Print(PRT_WARNING, "CTF without Red Flag\n");
		if (BotGetLevelItemGoal(-1, "Blue Flag", &ctf_blueflag) < 0)
			BotAI_Print(PRT_WARNING, "CTF without Blue Flag\n");
	}

	max_bspmodelindex = 0;
	for (ent = AAS_NextBSPEntity(0); ent; ent = AAS_NextBSPEntity(ent)) {
		if (!AAS_ValueForBSPEpairKey(ent, "model", model, sizeof(model))) continue;
		if (model[0] == '*') {
			modelnum = atoi(model+1);
			if (modelnum > max_bspmodelindex)
				max_bspmodelindex = modelnum;
		}
	}

	BotInitWaypoints();
}

void BotShutdownDeathmatchAI(void) {
}
