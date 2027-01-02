/* sv_ccmds.c; older DC operator commands. */
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define MAX_GENTITIES 1024
#define MAX_INFO_STRING 1024
#define MAX_STRING_CHARS 1024
#define MAX_RELIABLE_COMMANDS 64
#define MAX_NAME_LENGTH 32
#define MAX_ENT_CLUSTERS 16
#define MAX_MAP_AREA_BYTES 32
#define MAX_QPATH 64
#define PACKET_BACKUP 32
#define CVAR_SERVERINFO 4
#define CVAR_SYSTEMINFO 8
#define CVAR_LATCH 32
#define SNAPFLAG_SERVERCOUNT 4
#define SS_LOADING 1
#define SS_GAME 2
#define GT_SINGLE_PLAYER 2
#define NA_BOT 0
#define NA_LOOPBACK 2
#define CS_FREE 0
#define CS_ZOMBIE 1
#define CS_CONNECTED 2
#define CS_ACTIVE 4
#define strcpy _builtin_strcpy
char *_builtin_strcpy(char *dest, const char *src);

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef int qboolean;
typedef int clipHandle_t;
typedef unsigned char byte;

typedef struct {
	vec3_t normal;
	float dist;
	byte type;
	byte signbits;
	byte pad[2];
} cplane_t;

typedef struct {
	qboolean allsolid;
	qboolean startsolid;
	float fraction;
	vec3_t endpos;
	cplane_t plane;
	int surfaceFlags;
	int contents;
	int entityNum;
} trace_t;

typedef struct {
	int trType;
	int trTime;
	int trDuration;
	vec3_t trBase;
	vec3_t trDelta;
} trajectory_t;

typedef struct entityState_s {
	int		number;
	int		eType;
	int		eFlags;
	trajectory_t	pos;
	trajectory_t	apos;
	int		time;
	int		time2;
	vec3_t	origin;
	vec3_t	origin2;
	vec3_t	angles;
	vec3_t	angles2;
	int		otherEntityNum;
	int		otherEntityNum2;
	int		groundEntityNum;
	int		constantLight;
	int		loopSound;
	int		modelindex;
	int		modelindex2;
	int		clientNum;
	int		frame;
	int		solid;
	int		event;
	int		eventParm;
	int		powerups;
	int		weapon;
	int		legsAnim;
	int		torsoAnim;
} entityState_t;

typedef struct {
	qboolean	linked;
	int			linkcount;
	int			svFlags;
	qboolean	bmodel;
	vec3_t		mins, maxs;
	int			contents;
	vec3_t		absmin, absmax;
	vec3_t		currentOrigin;
	vec3_t		currentAngles;
	int			ownerNum;
} entityShared_t;

/* Only s and r are known; the game entity has more state between them. */
typedef struct {
	entityState_t	s;
	char			pad[0x198 - sizeof(entityState_t)];
	entityShared_t	r;
} sharedEntity_t;


typedef struct worldSector_s worldSector_t;

typedef struct svEntity_s {
	struct worldSector_s *worldSector;
	struct svEntity_s *nextEntityInWorldSector;
	entityState_t	baseline;
	int			numClusters;
	int			clusternums[MAX_ENT_CLUSTERS];
	int			lastCluster;
	int			areanum, areanum2;
	int			snapshotCounter;
} svEntity_t;

typedef struct {
	int		serverTime;
	byte	buttons;
	byte	weapon;
	int		angles[3];
	signed char	forwardmove, rightmove, upmove;
} usercmd_t;


typedef struct cvar_s {
	char	*name;
	char	*string;
	char	*resetString;
	char	*latchedString;
	int		flags;
	int		modified;
	int		modificationCount;
	float	value;
	int		integer;
} cvar_t;

typedef struct {
	int		type;
	byte	ip[4];
	unsigned short	port;
} netadr_t;

/* Only the score is used here. */
typedef struct playerState_s {
	char	pad[0xf8];
	int		score;
} playerState_t;

typedef struct {
	qboolean	allowoverflow;
	qboolean	overflowed;
	byte	*data;
	int		maxsize;
	int		cursize;
	int		readcount;
	int		bit;
} msg_t;

/* Only the start of netchan_t is used here. */
typedef struct {
	int			sock;
	int			dropped;
	netadr_t	remoteAddress;
	int			qport;
} netchan_t;

typedef struct {
	int				areabytes;
	byte			areabits[MAX_MAP_AREA_BYTES];
	playerState_t	ps;
	int				num_entities;
	int				first_entity;
	int				messageSent;
	int				messageAcked;
	int				messageSize;
} clientSnapshot_t;

typedef struct {
	int			state;
	int			restarting;
	int			serverId;
	int			restartedServerId;
} server_t;

/* The pads cover the other fields; the offsets come from the disc. */
typedef struct client_s {
	int			state;
	char		userinfo[MAX_INFO_STRING];
	char		reliableCommands[MAX_RELIABLE_COMMANDS][MAX_STRING_CHARS];
	char		pad0[0x10414 - 0x10404];
	usercmd_t	lastUsercmd;
	char		pad1[0x10438 - 0x1042c];
	char		name[MAX_NAME_LENGTH];
	char		pad2[0x1046c - 0x10458];
	int			lastPacketTime;
	char		pad3[0x142fc - 0x10470];
	int			ping;
	int			rate;
	char		pad4[0x14308 - 0x14304];
	netchan_t	netchan;
	char		pad5[0x18330 - 0x14308 - sizeof(netchan_t)];
} client_t;

typedef struct {
	qboolean	initialized;
	int			time;
	int			snapFlagServerBit;
	client_t	*clients;
} serverStatic_t;

extern server_t sv;
extern serverStatic_t svs;
extern cvar_t *sv_mapname;
extern cvar_t *sv_gametype;
extern cvar_t *sv_maxclients;
extern cvar_t *com_sv_running;
extern int com_frameTime;

void Com_Printf(const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
int atoi(const char *s);
unsigned long strlen(const char *s);
char *strcat(char *dest, const char *src);
int Q_stricmp(const char *s1, const char *s2);
int Q_stricmpn(const char *s1, const char *s2, int n);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *Q_CleanStrCopy(const char *src, int size, char *dest);
char *va(char *format, ...);
void Info_Print(const char *s);
cvar_t *Cvar_Get(const char *var_name, const char *value, int flags);
void Cvar_Set(const char *var_name, const char *value);
void Cvar_SetValue(const char *var_name, float value);
char *Cvar_VariableString(const char *var_name);
char *Cvar_InfoString(int bit);
int Cmd_Argc(void);
char *Cmd_Argv(int arg);
char *Cmd_Args(void);
void Cmd_AddCommand(const char *cmd_name, void (*function)(void));
char *NET_AdrToString(netadr_t *a);
playerState_t *SV_GameClientNum(int num);
void SV_SpawnServer(char *server, qboolean killBots);
void SV_RestartGameProgs(void);
void SV_AddServerCommand(client_t *client, const char *cmd);
void SV_SendServerCommand(client_t *cl, const char *fmt, ...);
void SV_DropClient(client_t *drop, const char *reason);
void SV_ClientEnterWorld(client_t *client, usercmd_t *cmd);
void SV_SectorList_f(void);
char *ClientConnect(int clientNum, qboolean firstTime, qboolean isBot);
void G_RunFrame(int levelTime);

/*
===============================================================================

OPERATOR COMMANDS

===============================================================================
*/


/*
==================
SV_GetPlayerByName

Returns the player with name from Cmd_Argv(1)
==================
*/
client_t *SV_GetPlayerByName( void ) {
	client_t	*cl;
	int			i;
	int			idnum;
	char		*s;
	char		cleanName[64];

	/* make sure server is running */
	if ( !com_sv_running->integer ) {
		return NULL;
	}

	if ( Cmd_Argc() < 2 ) {
		Com_Printf( "No player specified.\n" );
		return NULL;
	}

	s = Cmd_Argv(1);

	/* numeric values are just slot numbers */
	if ( s[0] >= '0' && s[0] <= '9' ) {
		idnum = atoi( s );
		if ( idnum < 0 || idnum >= sv_maxclients->integer ) {
			Com_Printf( "Bad client slot: %i\n", idnum );
			return NULL;
		}

		cl = &svs.clients[idnum];
		if ( !cl->state ) {
			Com_Printf( "Client %i is not active\n", idnum );
			return NULL;
		}
		return cl;
	}

	/* check for a name match */
	for ( i=0, cl=svs.clients ; i < sv_maxclients->integer ; i++,cl++ ) {
		if ( !cl->state ) {
			continue;
		}
		if ( !Q_stricmp( cl->name, s ) ) {
			return cl;
		}

		Q_CleanStrCopy( cl->name, sizeof(cleanName), cleanName );
		if ( !Q_stricmp( cleanName, s ) ) {
			return cl;
		}
	}

	Com_Printf( "User %s is not on the server\n", s );

	return NULL;
}

/* ========================================================= */


/*
==================
SV_Map_f

Restart the server on a different map
==================
*/
static void SV_Map_f( void ) {
	char		*cmd;
	char		*map;
	qboolean	killBots;
	char		mapname[MAX_QPATH];

	map = Cmd_Argv(1);
	if ( !map ) {
		return;
	}

	cmd = Cmd_Argv(0);
	Cvar_Get( "g_gametype", "0", CVAR_SERVERINFO | CVAR_LATCH );
	if( !Q_stricmpn( cmd, "sp", 2 ) ) {
		Cvar_SetValue( "bot_enable", 1 );
		Cvar_SetValue( "g_gametype", GT_SINGLE_PLAYER );
		killBots = qtrue;
	}
	else {
		if ( sv_gametype->integer == GT_SINGLE_PLAYER ) {
			Cvar_SetValue( "g_gametype", 0 );
		}
		killBots = qfalse;
	}

	/* save the map name here cause on a map restart we reload the q3config.cfg */
	/* and thus nuke the arguments of the map command */
	Q_strncpyz(mapname, map, sizeof(mapname));

	/* start up the map */
	SV_SpawnServer( mapname, killBots );
}

/*
================
SV_MapRestart_f

Completely restarts a level, but doesn't send a new gamestate to the clients.
This allows fair starts with variable load times.
================
*/
static void SV_MapRestart_f( void ) {
	int			i;
	client_t	*client;
	char		*denied;
	qboolean	isBot;
	char		mapname[MAX_QPATH];

	/* make sure we aren't restarting twice in the same frame */
	if ( com_frameTime == sv.serverId ) {
		return;
	}

	/* make sure server is running */
	if ( !com_sv_running->integer ) {
		return;
	}

	/* check for changes in variables that can't just be restarted */
	/* check for maxclients change */
	if ( sv_maxclients->modified || sv_gametype->modified ) {
		/* restart the map the slow way */
		Q_strncpyz( mapname, Cvar_VariableString( "mapname" ), sizeof( mapname ) );

		SV_SpawnServer( mapname, qfalse );
		return;
	}

	/* toggle the server bit so clients can detect that a */
	/* map_restart has happened */
	svs.snapFlagServerBit ^= SNAPFLAG_SERVERCOUNT;

	/* generate a new serverid */
	sv.restartedServerId = sv.serverId;
	sv.serverId = com_frameTime;
	Cvar_Set( "sv_serverid", va("%i", sv.serverId ) );

	/* reset all the vm data in place without changing memory allocation */
	/* note that we do NOT set sv.state = SS_LOADING, so configstrings that */
	/* had been changed from their default values will generate broadcast updates */
	sv.state = SS_LOADING;
	sv.restarting = qtrue;

	SV_RestartGameProgs();

	/* run a few frames to allow everything to settle */
	for ( i = 0 ;i < 3 ; i++ ) {
		G_RunFrame( svs.time );
		svs.time += 100;
	}

	sv.state = SS_GAME;
	sv.restarting = qfalse;

	/* connect and begin all the clients */
	for (i=0 ; i<sv_maxclients->integer ; i++) {
		client = &svs.clients[i];

		/* send the new gamestate to all connected clients */
		if ( client->state < CS_CONNECTED) {
			continue;
		}

		if ( client->netchan.remoteAddress.type == NA_BOT ) {
			isBot = qtrue;
		} else {
			isBot = qfalse;
		}

		/* add the map_restart command */
		SV_AddServerCommand( client, "map_restart\n" );

		/* connect the client again, without the firstTime flag */
		denied = ClientConnect( i, qfalse, isBot );
		if ( denied ) {
			/* this generally shouldn't happen, because the client */
			/* was connected before the level change */
			SV_DropClient( client, denied );
			continue;
		}

		client->state = CS_ACTIVE;

		SV_ClientEnterWorld( client, &client->lastUsercmd );
	}	

	/* run another frame to allow things to look at all the players */
	G_RunFrame( svs.time );
	svs.time += 100;
}

/*
==================
SV_Kick_f

Kick a user off of the server
==================
*/
static void SV_Kick_f( void ) {
	client_t	*cl;

	/* make sure server is running */
	if ( !com_sv_running->integer ) {
		Com_DPrintf( "Server is not running.\n" );
		return;
	}

	if ( Cmd_Argc() != 2 ) {
		Com_DPrintf ("Usage: kick <user>\n");
		return;
	}

	cl = SV_GetPlayerByName();
	if ( !cl ) {
		return;
	}
	if( cl->netchan.remoteAddress.type == NA_LOOPBACK ) {
		Com_DPrintf("Can not kick host player\n");
		return;
	}

	SV_DropClient( cl, "was kicked" );
	cl->lastPacketTime = svs.time;	/* in case there is a funny zombie */
}

/*
================
SV_Status_f
================
*/
static void SV_Status_f( void ) {
	int			i, j, l;
	client_t	*cl;
	playerState_t	*ps;
	const char		*s;
	int			ping;

	/* make sure server is running */
	if ( !com_sv_running->integer ) {
		Com_DPrintf( "Server is not running.\n" );
		return;
	}

	Com_DPrintf ("map: %s\n", sv_mapname->string );

	Com_DPrintf ("num score ping name            lastmsg address               qport rate\n");
	Com_DPrintf ("--- ----- ---- --------------- ------- --------------------- ----- -----\n");
	for (i=0,cl=svs.clients ; i < sv_maxclients->integer ; i++,cl++)
	{
		if (!cl->state)
			continue;
		Com_DPrintf ("%3i ", i);
		ps = SV_GameClientNum( i );
		Com_DPrintf ("%5i ", ps->score);

		if (cl->state == CS_CONNECTED)
			Com_DPrintf ("CNCT ");
		else if (cl->state == CS_ZOMBIE)
			Com_DPrintf ("ZMBI ");
		else
		{
			ping = cl->ping < 9999 ? cl->ping : 9999;
			Com_DPrintf ("%4i ", ping);
		}

		Com_DPrintf ("%s", cl->name);
		l = 16 - strlen(cl->name);
		for (j=0 ; j<l ; j++)
			Com_DPrintf (" ");

		Com_DPrintf ("%7i ", svs.time - cl->lastPacketTime );

		s = NET_AdrToString( &cl->netchan.remoteAddress );
		Com_DPrintf ("%s", s);
		l = 22 - strlen(s);
		for (j=0 ; j<l ; j++)
			Com_DPrintf (" ");
		
		Com_DPrintf ("%5i", cl->netchan.qport);

		Com_DPrintf (" %5i", cl->rate);

		Com_DPrintf ("\n");
	}
	Com_DPrintf ("\n");
}

/*
==================
SV_ConSay_f
==================
*/
void SV_ConSay_f(void) {
	char	*p;
	char	text[1024];

	/* make sure server is running */
	if ( !com_sv_running->integer ) {
		Com_Printf( "Server is not running.\n" );
		return;
	}

	if ( Cmd_Argc () < 2 ) {
		return;
	}

	strcpy (text, "console: ");
	p = Cmd_Args();

	if ( *p == '"' ) {
		p++;
		p[strlen(p)-1] = 0;
	}

	strcat(text, p);

	SV_SendServerCommand(NULL, "chat \"%s\n\"", text);
}


/*
===========
SV_Serverinfo_f

Examine the serverinfo string
===========
*/
static void SV_Serverinfo_f( void ) {
	Com_Printf ("Server info settings:\n");
	Info_Print ( Cvar_InfoString( CVAR_SERVERINFO ) );
}


/*
===========
SV_Systeminfo_f

Examine or change the serverinfo string
===========
*/
static void SV_Systeminfo_f( void ) {
	Com_Printf ("System info settings:\n");
	Info_Print ( Cvar_InfoString( CVAR_SYSTEMINFO ) );
}


/*
===========
SV_DumpUser_f

Examine all a users info strings FIXME: move to game
===========
*/
static void SV_DumpUser_f( void ) {
	client_t	*cl;

	/* make sure server is running */
	if ( !com_sv_running->integer ) {
		Com_DPrintf( "Server is not running.\n" );
		return;
	}

	if ( Cmd_Argc() != 2 ) {
		Com_DPrintf ("Usage: info <userid>\n");
		return;
	}

	cl = SV_GetPlayerByName();
	if ( !cl ) {
		return;
	}

	Com_Printf( "userinfo\n" );
	Com_Printf( "--------\n" );
	Info_Print( cl->userinfo );
}


/* =========================================================== */

/*
==================
SV_AddOperatorCommands
==================
*/
void SV_AddOperatorCommands( void ) {
	static qboolean	initialized;

	if ( initialized ) {
		return;
	}
	initialized = qtrue;

	Cmd_AddCommand ("kick", SV_Kick_f);
	Cmd_AddCommand ("status", SV_Status_f);
	Cmd_AddCommand ("serverinfo", SV_Serverinfo_f);
	Cmd_AddCommand ("systeminfo", SV_Systeminfo_f);
	Cmd_AddCommand ("dumpuser", SV_DumpUser_f);
	Cmd_AddCommand ("map_restart", SV_MapRestart_f);
	Cmd_AddCommand ("sectorlist", SV_SectorList_f);
	Cmd_AddCommand ("map", SV_Map_f);
	Cmd_AddCommand ("spmap", SV_Map_f);
}
