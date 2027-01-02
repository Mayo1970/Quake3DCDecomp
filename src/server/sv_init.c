/* sv_init.c; DC build. SV_SpawnServer adds bots back and loads zip files. */
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define MAX_GENTITIES 1024
#define MAX_CONFIGSTRINGS 1024
#define MAX_INFO_STRING 1024
#define MAX_NAME_LENGTH 32
#define MAX_ENT_CLUSTERS 16
#define MAX_QPATH 64
#define ERR_DROP 1
#define ERR_FATAL 0
#define CVAR_ARCHIVE 1
#define CVAR_USERINFO 2
#define CVAR_SERVERINFO 4
#define CVAR_SYSTEMINFO 8
#define CVAR_INIT 16
#define CVAR_LATCH 32
#define CVAR_ROM 64
#define CVAR_TEMP 256
#define CS_SERVERINFO 0
#define CS_SYSTEMINFO 1
#define SS_DEAD 0
#define SS_LOADING 1
#define SS_GAME 2
#define CS_CONNECTED 2
#define NA_BOT 0
#define EXEC_APPEND 2
#define SNAPFLAG_SERVERCOUNT 4
#define PACKET_BACKUP 32
#define PROTOCOL_VERSION 43
#define MAX_BOTS 4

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

/* Only s and r are known. The 0xcc bytes between them are the size of a second entityState_t. */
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

typedef struct playerState_s playerState_t;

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

/* Only the start of netchan_t is used here. */
typedef struct {
	int			sock;
	int			dropped;
	netadr_t	remoteAddress;
} netchan_t;

typedef struct {
	int			state;
	int			restarting;
	int			serverId;
	int			restartedServerId;
	char		pad0[0x41c - 16];
	char		*configstrings[MAX_CONFIGSTRINGS];
	svEntity_t	svEntities[MAX_GENTITIES];
	char		*entityParsePoint;
	sharedEntity_t	*gentities;
	int			gentitySize;
	int			num_entities;
	playerState_t	*gameClients;
	int			gameClientSize;
} server_t;

/* The pads cover the other fields; the offsets come from the disc. */
typedef struct client_s {
	int			state;
	char		userinfo[MAX_INFO_STRING];
	char		pad0[0x10414 - 0x404];
	usercmd_t	lastUsercmd;
	char		pad1[0x10434 - 0x1042c];
	sharedEntity_t	*gentity;
	char		name[MAX_NAME_LENGTH];
	char		pad2[0x14308 - 0x10458];
	netchan_t	netchan;
	char		pad3[0x18330 - 0x14308 - sizeof(netchan_t)];
} client_t;

typedef struct {
	qboolean	initialized;
	int			time;
	int			snapFlagServerBit;
	client_t	*clients;
	int			numSnapshotEntities;
	int			nextSnapshotEntities;
	entityState_t	*snapshotEntities;
	int			nextHeartbeatTime;
	int			startTime;
} serverStatic_t;

extern server_t sv;
extern serverStatic_t svs;
extern cvar_t *sv_mapname;
extern cvar_t *sv_gametype;
extern cvar_t *sv_hostname;
extern cvar_t *sv_maxclients;
extern cvar_t *sv_serverid;
extern cvar_t *sv_pure;
extern cvar_t *sv_timeout;
extern cvar_t *sv_zombietime;
extern cvar_t *sv_reconnectlimit;
extern cvar_t *sv_showloss;
extern cvar_t *sv_mapChecksum;
extern cvar_t *sv_cyclemap;
extern cvar_t *com_sv_running;
extern int com_frameTime;
extern int com_errorEntered;
extern int cvar_modifiedFlags;
extern int bot_enable;

void Com_Error(int level, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
int sprintf(char *s, const char *fmt, ...);
char *va(char *format, ...);
void *memset(void *dest, int c, unsigned long count);
char *strcpy(char *dest, const char *src);
int strcmp(const char *a, const char *b);
int atoi(const char *s);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *Info_ValueForKey(const char *s, const char *key);
void Z_Free(void *ptr);
char *CopyString(const char *in);
void *Hunk_Alloc(int size, const char *name);
cvar_t *Cvar_Get(const char *var_name, const char *value, int flags);
void Cvar_Set(const char *var_name, const char *value);
float Cvar_VariableValue(const char *var_name);
char *Cvar_InfoString(int bit);
void Cbuf_ExecuteText(int exec_when, const char *text);
int FS_LoadZipFile(const char *name);
void UI_UpdateLoadingScreen(void);
char *StartServer_NextMap(const char *mapname);
int CL_MapLoading(void);
void CM_LoadMap(const char *name, qboolean clientload, int *checksum);
sharedEntity_t *SV_GentityNum(int num);
void SV_ClearWorld(void);
void SV_InitGameProgs(void);
void SV_ShutdownGameProgs(void);
void SV_SendServerCommand(client_t *cl, const char *fmt, ...);
void SV_AddOperatorCommands(void);
void SV_BotInitCvars(void);
void SV_BotFrame(int time);
void SV_SendClientSnapshot(client_t **clients, int numClients);
void G_RunFrame(int levelTime);

#define strcpy _builtin_strcpy
#define strcmp _builtin_strcmp
char *_builtin_strcpy(char *dest, const char *src);
int _builtin_strcmp(const char *a, const char *b);


/*
===============
SV_SetConfigstring

===============
*/
void SV_SetConfigstring (int index, const char *val) {
	if ( index < 0 || index >= MAX_CONFIGSTRINGS ) {
		Com_Error (ERR_DROP, "SV_SetConfigstring: bad index %i\n", index);
	}

	if ( !val ) {
		val = "";
	}

	/* don't bother broadcasting an update if no change */
	if ( !strcmp( val, sv.configstrings[ index ] ) ) {
		return;
	}

	/* change the string in sv */
	Z_Free( sv.configstrings[index] );
	sv.configstrings[index] = CopyString( val );

	/* send it to all the clients if we aren't */
	/* spawning a new server */
	if ( sv.state == SS_GAME || sv.restarting ) {
		SV_SendServerCommand( NULL, "cs %i \"%s\"\n", index, val );
	}
}



/*
===============
SV_GetConfigstring

===============
*/
void SV_GetConfigstring( int index, char *buffer, int bufferSize ) {
	if ( bufferSize < 1 ) {
		Com_Error( ERR_DROP, "SV_GetConfigstring: bufferSize == %i", bufferSize );
	}
	if ( index < 0 || index >= MAX_CONFIGSTRINGS ) {
		Com_Error (ERR_DROP, "SV_GetConfigstring: bad index %i\n", index);
	}
	if ( !sv.configstrings[index] ) {
		buffer[0] = 0;
		return;
	}

	Q_strncpyz( buffer, sv.configstrings[index], bufferSize );
}


/*
===============
SV_SetUserinfo

===============
*/
void SV_SetUserinfo( int index, const char *val ) {
	if ( index < 0 || index >= sv_maxclients->integer ) {
		Com_Error (ERR_DROP, "SV_SetUserinfo: bad index %i\n", index);
	}

	if ( !val ) {
		val = "";
	}

	Q_strncpyz( svs.clients[index].userinfo, val, sizeof( svs.clients[ index ].userinfo ) );
	Q_strncpyz( svs.clients[index].name, Info_ValueForKey( val, "name" ), sizeof(svs.clients[index].name) );
}



/*
===============
SV_GetUserinfo

===============
*/
void SV_GetUserinfo( int index, char *buffer, int bufferSize ) {
	if ( bufferSize < 1 ) {
		Com_Error( ERR_DROP, "SV_GetUserinfo: bufferSize == %i", bufferSize );
	}
	if ( index < 0 || index >= sv_maxclients->integer ) {
		Com_Error (ERR_DROP, "SV_GetUserinfo: bad index %i\n", index);
	}
	Q_strncpyz( buffer, svs.clients[ index ].userinfo, bufferSize );
}


/*
================
SV_CreateBaseline

Entity baselines are used to compress non-delta messages
to the clients -- only the fields that differ from the
baseline will be transmitted
================
*/
void SV_CreateBaseline( void ) {
	sharedEntity_t *svent;
	int				entnum;	

	for ( entnum = 1; entnum < sv.num_entities ; entnum++ ) {
		svent = SV_GentityNum(entnum);
		if (!svent->r.linked) {
			continue;
		}
		svent->s.number = entnum;

		
		/* take current state as baseline */
		
		sv.svEntities[entnum].baseline = svent->s;
	}
}


/*
================
SV_SpawnServer

Change the server to a new map, taking all connected
clients along with it.
================
*/
void SV_SpawnServer( char *server, qboolean killBots ) {
	int			i;
	int			checksum;
	int			numBots;
	char		*userinfo;
	char		systemInfo[MAX_INFO_STRING];
	char		bspName[MAX_QPATH];
	char		zipName[MAX_QPATH];
	char		botNames[MAX_BOTS][32];
	char		botTeams[MAX_BOTS][32];
	int			botSkills[MAX_BOTS];
	char		cmd[128];

	(void)killBots;
	Com_DPrintf ("SV_SpawnServer: %s\n",server);

	/* shut down the existing game if it is running */
	SV_ShutdownGameProgs();

	sv_gametype->modified = qfalse;
	sv_maxclients->modified = qfalse;

	Cvar_Set( "mapname", server );
	if ( sv_cyclemap->integer ) {
		Cvar_Set( "nextmap", StartServer_NextMap( server ) );
	} else {
		Cvar_Set( "nextmap", server );
	}

	svs.initialized = qtrue;
	numBots = 0;
	if ( com_sv_running->integer ) {
		/* remember the bots so they can be added back on the new map */
		for ( i = 0 ; i < sv_maxclients->integer ; i++ ) {
			if ( svs.clients[i].state >= CS_CONNECTED ) {
				if ( svs.clients[i].netchan.remoteAddress.type == NA_BOT ) {
					userinfo = svs.clients[i].userinfo;
					strcpy( botNames[numBots], Info_ValueForKey( userinfo, "name" ) );
					strcpy( botTeams[numBots], Info_ValueForKey( userinfo, "team" ) );
					botSkills[numBots] = atoi( Info_ValueForKey( userinfo, "skill" ) );
					numBots++;
				}
			}
		}
	} else {
		Cvar_Set( "sv_running", "1" );
	}

	svs.startTime = CL_MapLoading();
	for ( i = 0 ; i < numBots ; i++ ) {
		sprintf( cmd, "addbot %s %d %s %d\n", botNames[i], botSkills[i], botTeams[i], 0 );
		Cbuf_ExecuteText( EXEC_APPEND, cmd );
	}

	svs.numSnapshotEntities = sv_maxclients->integer * PACKET_BACKUP * 8 / 2;
	svs.clients = Hunk_Alloc( sizeof(client_t) * sv_maxclients->integer, "clients" );
	svs.snapshotEntities = Hunk_Alloc( sizeof(entityState_t)*svs.numSnapshotEntities, "snapents" );

	/* toggle the server bit so clients can detect that a */
	/* server has changed */
	svs.snapFlagServerBit ^= SNAPFLAG_SERVERCOUNT;

	/* wipe the entire per-level structure */
	for ( i = 0 ; i < MAX_CONFIGSTRINGS ; i++ ) {
		if ( sv.configstrings[i] ) {
			Z_Free( sv.configstrings[i] );
		}
	}
	memset (&sv, 0, sizeof(sv));

	for ( i = 0 ; i < MAX_CONFIGSTRINGS ; i++ ) {
		sv.configstrings[i] = CopyString("");
	}

	Com_sprintf( zipName, sizeof( zipName ), "maps/%s/bsp.zip", server );
	Com_sprintf( bspName, sizeof( bspName ), "maps/%s.bsp", server );
	FS_LoadZipFile( zipName );
	UI_UpdateLoadingScreen();

	bot_enable = Cvar_VariableValue( "bot_enable" );
	if ( bot_enable ) {
		Com_sprintf( zipName, sizeof( zipName ), "maps/%s/aas.zip", server );
		FS_LoadZipFile( zipName );
		UI_UpdateLoadingScreen();
		FS_LoadZipFile( "botfiles/botfiles.zip" );
		UI_UpdateLoadingScreen();
	}

	CM_LoadMap( bspName, qfalse, &checksum );
	UI_UpdateLoadingScreen();

	/* set serverinfo visible name */
	Cvar_Set( "sv_mapChecksum", va("%i",checksum) );

	/* serverid should be different each time */
	sv.serverId = com_frameTime;
	sv.restartedServerId = sv.serverId;
	Cvar_Set( "sv_serverid", va("%i", sv.serverId ) );

	/* clear physics interaction links */
	SV_ClearWorld ();
	
	/* media configstring setting should be done during */
	/* the loading stage, so connected clients don't have */
	/* to load during actual gameplay */
	sv.state = SS_LOADING;

	/* load and spawn all other entities */
	SV_InitGameProgs();

	/* run a few frames to allow everything to settle */
	for ( i = 0 ;i < 3 ; i++ ) {
		G_RunFrame( svs.time );
		SV_BotFrame( svs.time );
		svs.time += 100;
	}

	/* create a baseline for more efficient communications */
	SV_CreateBaseline ();

	/* run another frame to allow things to look at all the players */
	G_RunFrame( svs.time );
	SV_BotFrame( svs.time );
	svs.time += 100;

	Cvar_Set( "sv_paks", "" );

	/* save systeminfo and serverinfo strings */
	Q_strncpyz( systemInfo, Cvar_InfoString( CVAR_SYSTEMINFO ), sizeof( systemInfo ) );
	cvar_modifiedFlags &= ~CVAR_SYSTEMINFO;
	SV_SetConfigstring( CS_SYSTEMINFO, systemInfo );

	SV_SetConfigstring( CS_SERVERINFO, Cvar_InfoString( CVAR_SERVERINFO ) );
	cvar_modifiedFlags &= ~CVAR_SERVERINFO;

	/* any media configstring setting now should issue a warning */
	/* and any configstring changes should be reliably transmitted */
	/* to all clients */
	sv.state = SS_GAME;
}

/*
===============
SV_Init

Only called at main exe startup, not for each game
===============
*/
void SV_Init (void) {
	SV_AddOperatorCommands ();

	/* serverinfo vars */
	sv_gametype = Cvar_Get ("g_gametype", "0", CVAR_SERVERINFO | CVAR_LATCH );
	sv_mapname = Cvar_Get ("mapname", "nomap", CVAR_SERVERINFO | CVAR_ROM);
	sv_hostname = Cvar_Get ("sv_hostname", "noname", CVAR_SERVERINFO );
	sv_maxclients = Cvar_Get ("sv_maxclients", "4", CVAR_SERVERINFO | CVAR_LATCH);
	Cvar_Get ("dmflags", "0", CVAR_SERVERINFO);
	Cvar_Get ("fraglimit", "20", CVAR_SERVERINFO);
	Cvar_Get ("timelimit", "0", CVAR_SERVERINFO);
	Cvar_Get ("sv_keywords", "", CVAR_SERVERINFO);
	Cvar_Get ("protocol", va("%i", PROTOCOL_VERSION), CVAR_SERVERINFO | CVAR_ROM);

	/* systeminfo */
	sv_serverid = Cvar_Get ("sv_serverid", "0", CVAR_SYSTEMINFO | CVAR_ROM );
	sv_pure = Cvar_Get ("sv_pure", "0", CVAR_SYSTEMINFO | CVAR_LATCH );
	Cvar_Get ("sv_paks", "", CVAR_SYSTEMINFO | CVAR_ROM );

	/* server vars */
	sv_timeout = Cvar_Get ("sv_timeout", "120", CVAR_TEMP );
	sv_zombietime = Cvar_Get ("sv_zombietime", "2", CVAR_TEMP );
	sv_reconnectlimit = Cvar_Get ("sv_reconnectlimit", "3", 0);
	sv_showloss = Cvar_Get ("sv_showloss", "0", 0);
	sv_mapChecksum = Cvar_Get ("sv_mapChecksum", "", CVAR_ROM);
	sv_cyclemap = Cvar_Get ("sv_cyclemap", "1", CVAR_TEMP);
	Cvar_Get ("nextmap", "", CVAR_TEMP );

	/* initialize bot cvars so they are listed and can be set before loading the botlib */
	SV_BotInitCvars();
}


/*
==================
SV_FinalMessage

Used by SV_Shutdown to send a final message to all
connected clients before the server goes down.  The messages are sent immediately,
not just stuck on the outgoing message list, because the server is going
to totally exit after returning from this function.
==================
*/
void SV_FinalMessage( char *message ) {
	int			i, numClients;
	client_t	*cl;
	client_t	*clients[MAX_BOTS];

	if ( message ) {
		SV_SendServerCommand( NULL, "print \"%s\"", message );
	}
	SV_SendServerCommand( NULL, "disconnect" );

	numClients = 0;
	for (i=0, cl = svs.clients ; i < sv_maxclients->integer ; i++, cl++) {
		if (cl->state >= CS_CONNECTED) {
			clients[numClients++] = cl;
		}
	}
	if ( numClients ) {
		SV_SendClientSnapshot( clients, numClients );
	}
}


/*
================
SV_Shutdown

Called when each game quits,
before Sys_Quit or Sys_Error
================
*/
void SV_Shutdown( char *finalmsg ) {
	int		i;

	if ( !com_sv_running->integer ) {
		return;
	}

	Com_DPrintf( "Server Shutdown\n" );

	if ( svs.clients && !com_errorEntered ) {
		SV_FinalMessage( finalmsg );
	}

	SV_ShutdownGameProgs();

	/* free current level */
	for ( i = 0 ; i < MAX_CONFIGSTRINGS ; i++ ) {
		if ( sv.configstrings[i] ) {
			Z_Free( sv.configstrings[i] );
		}
	}
	memset( &sv, 0, sizeof( sv ) );

	/* free server static data */
	memset( &svs, 0, sizeof( svs ) );

	Cvar_Set( "sv_running", "0" );
}
