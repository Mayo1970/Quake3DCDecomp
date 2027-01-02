/* sv_game.c; DC build calls the game module directly instead of a VM. */
#pragma GCC diagnostic ignored "-Wunused-but-set-variable"
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define MAX_GENTITIES 1024
#define MAX_CONFIGSTRINGS 1024
#define MAX_INFO_STRING 1024
#define MAX_ENT_CLUSTERS 16
#define ERR_DROP 1
#define CVAR_SERVERINFO 4
#define SS_GAME 2
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])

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
	int			state;
	char		pad0[0x41c - 4];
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
	char		name[32];
	char		pad2[0x18330 - 0x10458];
} client_t;

typedef struct {
	qboolean	initialized;
	int			time;
	int			snapFlagServerBit;
	client_t	*clients;
} serverStatic_t;

extern server_t sv;
extern serverStatic_t svs;
extern cvar_t *sv_maxclients;
extern cvar_t *com_sv_running;
extern int bot_enable;
extern vec3_t vec3_origin;

void Com_Error(int level, const char *fmt, ...);
void Com_Printf(const char *fmt, ...);
int atoi(const char *s);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *Cvar_InfoString(int bit);
int Sys_Milliseconds(void);
char *CM_EntityString(void);
clipHandle_t CM_InlineModel(int index);
void CM_ModelBounds(clipHandle_t model, vec3_t mins, vec3_t maxs);
int CM_PointLeafnum(const vec3_t p);
int CM_LeafCluster(int leafnum);
int CM_LeafArea(int leafnum);
byte *CM_ClusterPVS(int cluster);
qboolean CM_AreasConnected(int area1, int area2);
void CM_AdjustAreaPortalState(int area1, int area2, qboolean open);
void CM_TransformedBoxTrace(trace_t *results, const vec3_t start, const vec3_t end, vec3_t mins, vec3_t maxs, clipHandle_t model, int brushmask, const vec3_t origin, const vec3_t angles);
clipHandle_t SV_ClipHandleForEntity(const sharedEntity_t *ent);
void SV_LinkEntity(sharedEntity_t *gEnt);
void SV_SendServerCommand(client_t *cl, const char *fmt, ...);
void SV_DropClient(client_t *drop, const char *reason);
void SV_BotInitBotLib(void);
void SV_BotLibShutdown(void);
void G_InitGame(int levelTime, int randomSeed, int restart);
void G_ShutdownGame(int restart);
qboolean ConsoleCommand(void);

void SV_GameError( const char *string ) {
	Com_Error( ERR_DROP, "%s", string );
}

void SV_GamePrint( const char *string ) {
	Com_Printf( "%s", string );
}

int	SV_NumForGentity( sharedEntity_t *ent ) {
	int		num;

	num = ( (byte *)ent - (byte *)sv.gentities ) / sv.gentitySize;

	return num;
}

sharedEntity_t *SV_GentityNum( int num ) {
	sharedEntity_t *ent;

	ent = (sharedEntity_t *)((byte *)sv.gentities + sv.gentitySize*(num));

	return ent;
}

playerState_t *SV_GameClientNum( int num ) {
	playerState_t	*ps;

	ps = (playerState_t *)((byte *)sv.gameClients + sv.gameClientSize*(num));

	return ps;
}

svEntity_t	*SV_SvEntityForGentity( sharedEntity_t *gEnt ) {
	if ( !gEnt || gEnt->s.number < 0 || gEnt->s.number >= MAX_GENTITIES ) {
		Com_Error( ERR_DROP, "SV_SvEntityForGentity: bad gEnt" );
	}
	return &sv.svEntities[ gEnt->s.number ];
}

sharedEntity_t *SV_GEntityForSvEntity( svEntity_t *svEnt ) {
	int		num;

	num = svEnt - sv.svEntities;
	return SV_GentityNum( num );
}

/*
===============
SV_GameSendServerCommand

Sends a command string to a client
===============
*/
void SV_GameSendServerCommand( int clientNum, const char *text ) {
	if ( clientNum == -1 ) {
		SV_SendServerCommand( NULL, "%s", text );
	} else {
		if ( clientNum < 0 || clientNum >= sv_maxclients->integer ) {
			return;
		}
		SV_SendServerCommand( svs.clients + clientNum, "%s", text );	
	}
}


/*
===============
SV_GameDropClient

Disconnects the client with a message
===============
*/
void SV_GameDropClient( int clientNum, const char *reason ) {
	if ( clientNum < 0 || clientNum >= sv_maxclients->integer ) {
		return;
	}
	SV_DropClient( svs.clients + clientNum, reason );	
}


/*
=================
SV_SetBrushModel

sets mins and maxs for inline bmodels
=================
*/
void SV_SetBrushModel( sharedEntity_t *ent, const char *name ) {
	clipHandle_t	h;
	vec3_t			mins, maxs;

	if (!name) {
		Com_Error( ERR_DROP, "SV_SetBrushModel: NULL" );
	}

	if (name[0] != '*') {
		Com_Error( ERR_DROP, "SV_SetBrushModel: %s isn't a brush model", name );
	}


	ent->s.modelindex = atoi( name + 1 );

	h = CM_InlineModel( ent->s.modelindex );
	CM_ModelBounds( h, mins, maxs );
	VectorCopy (mins, ent->r.mins);
	VectorCopy (maxs, ent->r.maxs);
	ent->r.bmodel = qtrue;

	ent->r.contents = -1;		/* we don't know exactly what is in the brushes */

	SV_LinkEntity( ent );		/* FIXME: remove */
}



/*
=================
SV_inPVS

Also checks portalareas so that doors block sight
=================
*/
qboolean SV_inPVS (const vec3_t p1, const vec3_t p2)
{
	int		leafnum;
	int		cluster;
	int		area1, area2;
	byte	*mask;

	leafnum = CM_PointLeafnum (p1);
	cluster = CM_LeafCluster (leafnum);
	area1 = CM_LeafArea (leafnum);
	mask = CM_ClusterPVS (cluster);

	leafnum = CM_PointLeafnum (p2);
	cluster = CM_LeafCluster (leafnum);
	area2 = CM_LeafArea (leafnum);
	if ( mask && (!(mask[cluster>>3] & (1<<(cluster&7)) ) ) )
		return qfalse;
	if (!CM_AreasConnected (area1, area2))
		return qfalse;		/* a door blocks sight */
	return qtrue;
}


/*
=================
SV_inPVSIgnorePortals

Does NOT check portalareas
=================
*/
qboolean SV_inPVSIgnorePortals( const vec3_t p1, const vec3_t p2)
{
	int		leafnum;
	int		cluster;
	int		area1, area2;
	byte	*mask;

	leafnum = CM_PointLeafnum (p1);
	cluster = CM_LeafCluster (leafnum);
	area1 = CM_LeafArea (leafnum);
	mask = CM_ClusterPVS (cluster);

	leafnum = CM_PointLeafnum (p2);
	cluster = CM_LeafCluster (leafnum);
	area2 = CM_LeafArea (leafnum);

	if ( mask && (!(mask[cluster>>3] & (1<<(cluster&7)) ) ) )
		return qfalse;

	return qtrue;
}


/*
========================
SV_AdjustAreaPortalState
========================
*/
void SV_AdjustAreaPortalState( sharedEntity_t *ent, qboolean open ) {
	svEntity_t	*svEnt;

	svEnt = SV_SvEntityForGentity( ent );
	if ( svEnt->areanum2 == -1 ) {
		return;
	}
	CM_AdjustAreaPortalState( svEnt->areanum, svEnt->areanum2, open );
}


/*
==================
SV_GameAreaEntities
==================
*/
qboolean	SV_EntityContact( vec3_t mins, vec3_t maxs, const sharedEntity_t *gEnt ) {
	const float	*origin, *angles;
	clipHandle_t	ch;
	trace_t			trace;

	/* check for exact collision */
	origin = gEnt->r.currentOrigin;
	angles = gEnt->r.currentAngles;

	ch = SV_ClipHandleForEntity( gEnt );
	CM_TransformedBoxTrace ( &trace, vec3_origin, vec3_origin, mins, maxs,
		ch, -1, origin, angles );

	return trace.startsolid;
}


/*
===============
SV_GetServerinfo

===============
*/
void SV_GetServerinfo( char *buffer, int bufferSize ) {
	if ( bufferSize < 1 ) {
		Com_Error( ERR_DROP, "SV_GetServerinfo: bufferSize == %i", bufferSize );
	}
	Q_strncpyz( buffer, Cvar_InfoString( CVAR_SERVERINFO ), bufferSize );
}

/*
===============
SV_LocateGameData

===============
*/
void SV_LocateGameData( sharedEntity_t *gEnts, int numGEntities, int sizeofGEntity_t,
					   playerState_t *clients, int sizeofGameClient ) {
	sv.gentities = gEnts;
	sv.gentitySize = sizeofGEntity_t;
	sv.num_entities = numGEntities;

	sv.gameClients = clients;
	sv.gameClientSize = sizeofGameClient;
}


/*
===============
SV_GetUsercmd

===============
*/
void SV_GetUsercmd( int clientNum, usercmd_t *cmd ) {
	if ( clientNum < 0 || clientNum >= sv_maxclients->integer ) {
		Com_Error( ERR_DROP, "SV_GetUsercmd: bad clientNum:%i", clientNum );
	}
	*cmd = svs.clients[clientNum].lastUsercmd;
}

void SV_ShutdownGameProgs( void ) {
	G_ShutdownGame( qfalse );
	if ( bot_enable ) {
		SV_BotLibShutdown();
	}
}

void SV_InitGameVM( qboolean restart ) {
	int		i;

	/* start the entity parsing at the beginning */
	sv.entityParsePoint = CM_EntityString();

	G_InitGame( svs.time, Sys_Milliseconds(), restart );

	for ( i = 0 ; i < sv_maxclients->integer ; i++ ) {
		svs.clients[i].gentity = NULL;
	}
}

void SV_RestartGameProgs( void ) {
	G_ShutdownGame( qtrue );
	SV_InitGameVM( qtrue );
}

void SV_InitGameProgs( void ) {
	if ( bot_enable ) {
		SV_BotInitBotLib();
	}
	SV_InitGameVM( qfalse );
}

qboolean SV_GameCommand( void ) {
	if ( !com_sv_running || !com_sv_running->integer || sv.state != SS_GAME ) {
		return qfalse;
	}
	return ConsoleCommand();
}
