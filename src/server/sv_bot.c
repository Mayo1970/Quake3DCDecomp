/* sv_bot.c; DC bot interface, called directly instead of through a VM or botlib imports. */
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
#define PACKET_BACKUP 32
#define PACKET_MASK (PACKET_BACKUP-1)
#define ERR_DROP 1
#define SVF_BOT 8
#define NA_BOT 0
#define CS_FREE 0
#define CS_ACTIVE 4
#define PRT_MESSAGE 1
#define PRT_WARNING 2
#define PRT_ERROR 3
#define PRT_FATAL 4
#define PRT_EXIT 5
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
#define VectorClear(a) ((a)[0]=(a)[1]=(a)[2]=0)
/* SHC's stdarg.h is unavailable; this reproduces its va_start for a 4-byte last named argument. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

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
	int			incomingSequence;
	int			outgoingSequence;
} netchan_t;

typedef struct {
	int				areabytes;
	byte			areabits[MAX_MAP_AREA_BYTES];
	char			ps[0x1bc];
	int				num_entities;
	int				first_entity;
	int				messageSent;
	int				messageAcked;
	int				messageSize;
} clientSnapshot_t;

/* name is 16 bytes, which puts surface.flags at byte 72 of bsp_trace_t. */
typedef struct {
	char	name[16];
	int		value;
	int		flags;
} bsp_surface_t;

typedef struct {
	qboolean		allsolid;
	qboolean		startsolid;
	float			fraction;
	vec3_t			endpos;
	cplane_t		plane;
	float			exp_dist;
	int				sidenum;
	bsp_surface_t	surface;
	int				contents;
	int				ent;
} bsp_trace_t;

typedef struct client_s {
	int			state;
	char		userinfo[MAX_INFO_STRING];
	char		reliableCommands[MAX_RELIABLE_COMMANDS][MAX_STRING_CHARS];
	int			reliableSequence;
	int			reliableAcknowledge;
	int			messageAcknowledge;
	int			gamestateMessageNum;
	usercmd_t	lastUsercmd;
	int			lastMessageNum;
	int			lastClientCommand;
	sharedEntity_t	*gentity;
	char		name[MAX_NAME_LENGTH];
	int			unknown0[3];
	int			deltaMessage;
	int			nextReliableTime;
	int			lastPacketTime;
	int			lastConnectTime;
	int			nextSnapshotTime;
	int			timeoutCount;
	clientSnapshot_t	frames[PACKET_BACKUP];
	int			ping;
	int			rate;
	int			snapshotMsec;
	netchan_t	netchan;
	char		pad0[0x18330 - 0x14308 - sizeof(netchan_t)];
} client_t;

typedef struct {
	qboolean	initialized;
	int			time;
	int			snapFlagServerBit;
	client_t	*clients;
	int			numSnapshotEntities;
	int			nextSnapshotEntities;
	entityState_t	*snapshotEntities;
} serverStatic_t;

extern serverStatic_t svs;
extern cvar_t *sv_maxclients;
extern int bot_enable;

void Com_Error(int level, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
int Q_vsnprintf(char *dest, const char *fmt, char *argptr, int size);
void Q_strncpyz(char *dest, const char *src, int destsize);
cvar_t *Cvar_Get(const char *var_name, const char *value, int flags);
void *Hunk_Alloc(int size, const char *name);
char *CM_EntityString(void);
clipHandle_t CM_InlineModel(int index);
void CM_ModelBounds(clipHandle_t model, vec3_t mins, vec3_t maxs);
float RadiusFromBounds(const vec3_t mins, const vec3_t maxs);
sharedEntity_t *SV_GentityNum(int num);
void SV_Trace(trace_t *results, const vec3_t start, vec3_t mins, vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask);
void SV_ClipToEntity(trace_t *trace, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int entityNum, int contentmask);
int SV_PointContents(const vec3_t p, int passEntityNum);
int SV_inPVS(const vec3_t p1, const vec3_t p2);
void SV_ExecuteClientCommand(client_t *cl, const char *s);
int BotAIStartFrame(int time);
void Export_BotLibInitMemory(void);
void Export_BotLibClearMemory(void);

#ifdef __GNUC__
/* Host build only: variadic arguments are in registers there, so BotImport_Print skips the formatting. */
#define Q_vsnprintf(dest, fmt, ap, size) ((void)(fmt), (void)(ap), (void)(size), (dest)[0] = 0)
#endif

/*
==================
BotImport_Print
==================
*/
void BotImport_Print(int type, char *fmt, ...)
{
	char str[128];
	char *ap;

	VA_START(ap, fmt);
	Q_vsnprintf(str, fmt, ap, sizeof(str));

	switch(type) {
		case PRT_MESSAGE: {
			Com_DPrintf("%s", str);
			break;
		}
		case PRT_WARNING: {
			Com_DPrintf("Warning: %s", str);
			break;
		}
		case PRT_ERROR: {
			Com_DPrintf("Error: %s", str);
			break;
		}
		case PRT_FATAL: {
			Com_DPrintf("Fatal: %s", str);
			break;
		}
		case PRT_EXIT: {
			Com_Error(ERR_DROP, "Exit: %s", str);
			break;
		}
	}
}

/*
==================
BotImport_Trace
==================
*/
void BotImport_Trace(bsp_trace_t *bsptrace, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask) {
	trace_t trace;

	SV_Trace(&trace, start, mins, maxs, end, passent, contentmask);
	/* copy the trace information */
	bsptrace->allsolid = trace.allsolid;
	bsptrace->startsolid = trace.startsolid;
	bsptrace->fraction = trace.fraction;
	VectorCopy(trace.endpos, bsptrace->endpos);
	bsptrace->plane.dist = trace.plane.dist;
	VectorCopy(trace.plane.normal, bsptrace->plane.normal);
	bsptrace->plane.signbits = trace.plane.signbits;
	bsptrace->plane.type = trace.plane.type;
	bsptrace->surface.flags = trace.surfaceFlags;
	bsptrace->ent = trace.entityNum;
	bsptrace->exp_dist = 0;
	bsptrace->sidenum = 0;
	bsptrace->contents = 0;
}

/*
==================
BotImport_EntityTrace
==================
*/
void BotImport_EntityTrace(bsp_trace_t *bsptrace, vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int entnum, int contentmask) {
	trace_t trace;

	SV_ClipToEntity(&trace, start, mins, maxs, end, entnum, contentmask);
	/* copy the trace information */
	bsptrace->allsolid = trace.allsolid;
	bsptrace->startsolid = trace.startsolid;
	bsptrace->fraction = trace.fraction;
	VectorCopy(trace.endpos, bsptrace->endpos);
	bsptrace->plane.dist = trace.plane.dist;
	VectorCopy(trace.plane.normal, bsptrace->plane.normal);
	bsptrace->plane.signbits = trace.plane.signbits;
	bsptrace->plane.type = trace.plane.type;
	bsptrace->surface.flags = trace.surfaceFlags;
	bsptrace->ent = trace.entityNum;
	bsptrace->exp_dist = 0;
	bsptrace->sidenum = 0;
	bsptrace->contents = 0;
}


/*
==================
BotImport_PointContents
==================
*/
int BotImport_PointContents(vec3_t point) {
	return SV_PointContents(point, -1);
}

/*
==================
BotImport_inPVS
==================
*/
int BotImport_inPVS(vec3_t p1, vec3_t p2) {
	return SV_inPVS (p1, p2);
}

/*
==================
BotImport_BSPEntityData
==================
*/
char *BotImport_BSPEntityData(void) {
	return CM_EntityString();
}

/*
==================
BotImport_BSPModelMinsMaxsOrigin
==================
*/
void BotImport_BSPModelMinsMaxsOrigin(int modelnum, vec3_t angles, vec3_t outmins, vec3_t outmaxs, vec3_t origin) {
	clipHandle_t h;
	vec3_t mins, maxs;
	float max;
	int	i;

	h = CM_InlineModel(modelnum);
	CM_ModelBounds(h, mins, maxs);
	/* if the model is rotated */
	if ((angles[0] || angles[1] || angles[2])) {
		/* expand for rotation */

		max = RadiusFromBounds(mins, maxs);
		for (i = 0; i < 3; i++) {
			mins[i] = -max;
			maxs[i] = max;
		}
	}
	if (outmins) VectorCopy(mins, outmins);
	if (outmaxs) VectorCopy(maxs, outmaxs);
	if (origin) VectorClear(origin);
}

/*
==================
BotImport_HunkAlloc
==================
*/
void *BotImport_HunkAlloc( int size ) {
	return Hunk_Alloc( size, "bot" );
}

/*
==================
BotClientCommand
==================
*/
void BotClientCommand( int client, char *command ) {
	SV_ExecuteClientCommand( &svs.clients[client], command );
}

/*
==================
SV_BotAllocateClient
==================
*/
int SV_BotAllocateClient(void) {
	int			i;
	client_t	*cl;

	/* find a client slot */
	for ( i = 0, cl = svs.clients; i < sv_maxclients->integer; i++, cl++ ) {
		if ( cl->state == CS_FREE ) {
			break;
		}
	}

	if ( i >= sv_maxclients->integer ) {
		return -1;
	}

	cl->gentity = SV_GentityNum( i );
	cl->gentity->s.number = i;
	cl->state = CS_ACTIVE;
	cl->lastPacketTime = svs.time;
	cl->netchan.remoteAddress.type = NA_BOT;
	cl->netchan.remoteAddress.port = 0xffff;
	cl->rate = 16384;

	return i;
}

/*
==================
SV_BotFreeClient
==================
*/
void SV_BotFreeClient( int clientNum ) {
	client_t	*cl;

	if ( clientNum < 0 || clientNum >= sv_maxclients->integer ) {
		Com_Error( ERR_DROP, "SV_BotFreeClient: bad clientNum: %i", clientNum );
	}
	cl = &svs.clients[clientNum];
	cl->state = CS_FREE;
	cl->name[0] = 0;
	if ( cl->gentity ) {
		cl->gentity->r.svFlags &= ~SVF_BOT;
	}
}

/*
==================
SV_BotFrame
==================
*/
void SV_BotFrame( int time ) {
	if (!bot_enable) return;
	BotAIStartFrame( time );
}

/*
==================
SV_BotInitCvars
==================
*/
void SV_BotInitCvars(void) {

	Cvar_Get("bot_enable", "0", 0);				/* enable the bot */
	Cvar_Get("bot_developer", "0", 0);			/* bot developer mode */
	Cvar_Get("bot_debug", "0", 0);				/* enable bot debugging */
	Cvar_Get("bot_groundonly", "1", 0);			/* only show ground faces of areas */
	Cvar_Get("bot_reachability", "0", 0);		/* show all reachabilities to other areas */
	Cvar_Get("bot_thinktime", "100", 0);		/* msec the bots thinks */
	Cvar_Get("bot_reloadcharacters", "0", 0);	/* reload the bot characters each time */
	Cvar_Get("bot_testichat", "0", 0);			/* test ichats */
	Cvar_Get("bot_testrchat", "0", 0);			/* test rchats */
	Cvar_Get("bot_fastchat", "0", 0);			/* fast chatting bots */
	Cvar_Get("bot_nochat", "1", 0);				/* disable chats */
	Cvar_Get("bot_grapple", "0", 0);			/* enable grapple */
	Cvar_Get("bot_rocketjump", "1", 0);			/* enable rocket jumping */
}

/*
==================
SV_BotInitBotLib
==================
*/
void SV_BotInitBotLib(void) {
	Export_BotLibInitMemory();
}

/*
==================
SV_BotLibShutdown
==================
*/
void SV_BotLibShutdown( void ) {
	Export_BotLibClearMemory();
}

/*
==================
SV_BotGetConsoleMessage
==================
*/
int SV_BotGetConsoleMessage( int client, char *buf, int size )
{
	client_t	*cl;
	int			index;

	cl = &svs.clients[client];
	cl->lastPacketTime = svs.time;

	if ( cl->reliableAcknowledge == cl->reliableSequence ) {
		return qfalse;
	}

	cl->reliableAcknowledge++;
	index = cl->reliableAcknowledge & ( MAX_RELIABLE_COMMANDS - 1 );

	if ( !cl->reliableCommands[index][0] ) {
		return qfalse;
	}

	Q_strncpyz( buf, cl->reliableCommands[index], size );
	return qtrue;
}

/*
==================
SV_BotGetSnapshotEntity
==================
*/
int SV_BotGetSnapshotEntity( int client, int sequence ) {
	client_t			*cl;
	clientSnapshot_t	*frame;

	cl = &svs.clients[client];
	frame = &cl->frames[cl->netchan.outgoingSequence & PACKET_MASK];
	if (sequence < 0 || sequence >= frame->num_entities) {
		return -1;
	}
	return svs.snapshotEntities[(frame->first_entity + sequence) % svs.numSnapshotEntities].number;
}
