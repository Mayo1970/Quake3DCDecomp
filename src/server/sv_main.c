/* sv_main.c; DC server frame and packet handling, without master servers or rcon. */
#pragma GCC diagnostic ignored "-Wunused-parameter"
#define NULL ((void *)0)
#define qfalse 0
#define qtrue 1
#define MAX_GENTITIES 1024
#define MAX_CONFIGSTRINGS 1024
#define MAX_INFO_STRING 1024
#define MAX_STRING_CHARS 1024
#define MAX_RELIABLE_COMMANDS 64
#define MAX_MSGLEN 16384
#define MAX_NAME_LENGTH 32
#define MAX_ENT_CLUSTERS 16
#define MAX_MAP_AREA_BYTES 32
#define PACKET_BACKUP 32
#define CVAR_SERVERINFO 4
#define CVAR_SYSTEMINFO 8
#define CS_SERVERINFO 0
#define CS_SYSTEMINFO 1
#define SVF_BOT 8
#define CS_FREE 0
#define CS_ZOMBIE 1
#define CS_CONNECTED 2
#define CS_PRIMED 3
#define CS_ACTIVE 4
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

/* Only ping is used here. */
typedef struct playerState_s {
	char	pad[0x1b8];
	int		ping;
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
	int			checksumFeed;
	int			timeResidual;
} server_t;

/* The pads cover the other fields; the offsets come from the disc. */
typedef struct client_s {
	int			state;
	char		userinfo[MAX_INFO_STRING];
	char		reliableCommands[MAX_RELIABLE_COMMANDS][MAX_STRING_CHARS];
	int			reliableSequence;
	int			reliableAcknowledge;
	char		pad0[0x10434 - 0x1040c];
	sharedEntity_t	*gentity;
	char		name[MAX_NAME_LENGTH];
	char		pad1[0x1046c - 0x10458];
	int			lastPacketTime;
	char		pad2[0x10478 - 0x10470];
	int			timeoutCount;
	clientSnapshot_t	frames[PACKET_BACKUP];
	int			ping;
	char		pad3[0x14308 - 0x14300];
	netchan_t	netchan;
	char		pad4[0x18330 - 0x14308 - sizeof(netchan_t)];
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
extern cvar_t *sv_timeout;
extern cvar_t *sv_zombietime;
extern cvar_t *com_sv_running;
extern cvar_t *cl_paused;
extern int cvar_modifiedFlags;

void Com_DPrintf(const char *fmt, ...);
int Q_vsnprintf(char *dest, const char *fmt, char *argptr, int size);
void Q_strncpyz(char *dest, const char *src, int destsize);
int Q_stricmp(const char *s1, const char *s2);
char *va(char *format, ...);
char *Cvar_InfoString(int bit);
char *Cvar_VariableString(const char *var_name);
void Cbuf_AddText(const char *text);
void Cmd_TokenizeString(const char *text);
char *Cmd_Argv(int arg);
void MSG_BeginReading(msg_t *msg);
int MSG_ReadLong(msg_t *msg);
char *MSG_ReadStringLine(msg_t *msg);
char *NET_AdrToString(netadr_t *a);
playerState_t *SV_GameClientNum(int num);
void SV_SetConfigstring(int index, const char *val);
void SV_DropClient(client_t *drop, const char *reason);
void SV_GetChallenge(netadr_t *from);
void SV_DirectConnect(netadr_t *from);
void SV_ExecuteClientMessage(client_t *cl, msg_t *msg);
void SV_Shutdown(char *finalmsg);
void SV_BotFrame(int time);
void SV_SendClientMessages(void);
void G_RunFrame(int levelTime);

/*
======================
SV_AddServerCommand

The given command will be transmitted to the client, and is guaranteed to
not have future snapshot_t executed before it is executed
======================
*/
void SV_AddServerCommand( client_t *client, const char *cmd ) {
	int		index;

	client->reliableSequence++;
	/* if we would be losing an old command that hasn't been acknowledged, */
	/* we must drop the connection */
	if ( client->reliableSequence - client->reliableAcknowledge == MAX_RELIABLE_COMMANDS + 1 ) {
		SV_DropClient( client, "Server command overflow" );
		return;
	}
	index = client->reliableSequence & ( MAX_RELIABLE_COMMANDS - 1 );
	Q_strncpyz( client->reliableCommands[ index ], cmd, sizeof( client->reliableCommands[ index ] ) );
}


/*
=================
SV_SendServerCommand

Sends a reliable command string to be interpreted by 
the client game module: "cp", "print", "chat", etc
A NULL client will broadcast to all clients
=================
*/
void SV_SendServerCommand(client_t *cl, const char *fmt, ...) {
	char		*argptr;
	byte		message[MAX_MSGLEN];
	client_t	*client;
	int			j;
	
	VA_START (argptr,fmt);
	Q_vsnprintf ((char *)message, fmt, argptr, sizeof(message));

	if ( cl != NULL ) {
		SV_AddServerCommand( cl, (char *)message );
		return;
	}

	/* send the data to all relevent clients */
	for (j = 0, client = svs.clients; j < sv_maxclients->integer ; j++, client++) {
		if ( client->state < CS_PRIMED ) {
			continue;
		}
		SV_AddServerCommand( client, (char *)message );
	}
}


/*
=================
SV_ConnectionlessPacket

A connectionless packet has four leading 0xff
characters to distinguish it from a game channel.
Clients that are in the game can still send
connectionless packets.
=================
*/
void SV_ConnectionlessPacket( netadr_t *from, msg_t *msg ) {
	char	*s;
	char	*c;

	MSG_BeginReading( msg );
	MSG_ReadLong( msg );		/* skip the -1 marker */

	s = MSG_ReadStringLine( msg );

	Cmd_TokenizeString( s );

	c = Cmd_Argv(0);
	Com_DPrintf ("SV packet %s : %s\n", NET_AdrToString(from), c);

	if (!Q_stricmp(c, "getchallenge")) {
		SV_GetChallenge( from );
	} else if (!Q_stricmp(c, "connect")) {
		SV_DirectConnect( from );
	}
}

/* ============================================================================ */

/*
=================
SV_ReadPackets
=================
*/
void SV_PacketEvent( int sequence, netadr_t *from, msg_t *msg ) {
	int			i;
	client_t	*cl;

	if ( !com_sv_running->integer ) {
		return;
	}

	/* check for connectionless packet (0xffffffff) first */
	if ( msg->cursize >= 4 && *(int *)msg->data == -1) {
		SV_ConnectionlessPacket( from, msg );
		return;
	}

	/* read the qport out of the message so we can fix up */
	/* stupid address translating routers */
	MSG_BeginReading( msg );

	/* find which client the message is from */
	for (i=0, cl=svs.clients ; i < sv_maxclients->integer ; i++,cl++) {
		if (cl->state == CS_FREE) {
			continue;
		}
		if ( from->port != cl->netchan.remoteAddress.port ) {
			continue;
		}

		/* zombie clients still need to do the Netchan_Process */
		/* to make sure they don't need to retransmit the final */
		/* reliable message, but they don't do any other processing */
		if (cl->state == CS_ZOMBIE) {
			return;
		}
		cl->lastPacketTime = svs.time;	/* don't timeout */
		SV_ExecuteClientMessage( cl, msg );
		break;
	}
}


/*
===================
SV_CalcPings

Updates the cl->ping variables
===================
*/
void SV_CalcPings( void ) {
	int			i, j;
	client_t	*cl;
	int			total, count;
	int			delta;
	playerState_t	*ps;

	for (i=0 ; i < sv_maxclients->integer ; i++) {
		cl = &svs.clients[i];
		if ( cl->state != CS_ACTIVE ) {
			cl->ping = 999;
			continue;
		}
		if ( !cl->gentity ) {
			cl->ping = 999;
			continue;
		}
		if ( cl->gentity->r.svFlags & SVF_BOT ) {
			cl->ping = 0;
			continue;
		}

		total = 0;
		count = 0;
		for ( j = 0 ; j < PACKET_BACKUP ; j++ ) {
			if ( cl->frames[j].messageAcked <= 0 ) {
				continue;
			}
			delta = cl->frames[j].messageAcked - cl->frames[j].messageSent;
			count++;
			total += delta;
		}
		if (!count) {
			cl->ping = 999;
		} else {
			cl->ping = total/count;
			if ( cl->ping > 999 ) {
				cl->ping = 999;
			}
		}

		/* let the game dll know about the ping */
		ps = SV_GameClientNum( i );
		ps->ping = cl->ping;
	}
}

/*
==================
SV_CheckTimeouts

If a packet has not been received from a client for timeout->integer 
seconds, drop the conneciton.  Server time is used instead of
realtime to avoid dropping the local client while debugging.

When a client is normally dropped, the client_t goes into a zombie state
for a few seconds to make sure any final reliable message gets resent
if necessary
==================
*/
void SV_CheckTimeouts( void ) {
	int		i;
	client_t	*cl;
	int			droppoint;
	int			zombiepoint;

	droppoint = svs.time - 1000 * sv_timeout->integer;
	zombiepoint = svs.time - 1000 * sv_zombietime->integer;

	for (i=0,cl=svs.clients ; i < sv_maxclients->integer ; i++,cl++) {
		/* message times may be wrong across a changelevel */
		if (cl->lastPacketTime > svs.time) {
			cl->lastPacketTime = svs.time;
		}

		if (cl->state == CS_ZOMBIE
		&& cl->lastPacketTime < zombiepoint) {
			Com_DPrintf( "Going from CS_ZOMBIE to CS_FREE for %s\n", cl->name );
			cl->state = CS_FREE;	/* can now be reused */
			continue;
		}
		if ( cl->state >= CS_CONNECTED && cl->lastPacketTime < droppoint) {
			/* wait several frames so a debugger session doesn't */
			/* cause a timeout */
			if ( ++cl->timeoutCount > 5 ) {
				SV_DropClient (cl, "timed out"); 
				cl->state = CS_FREE;	/* don't bother with zombie state */
			}
		} else {
			cl->timeoutCount = 0;
		}
	}
}

/*
==================
SV_Frame

Player movement occurs as a result of packet events, which
happen before SV_Frame is called
==================
*/
void SV_Frame( int msec ) {
	int		frameMsec;

	if ( !com_sv_running->integer ) {
		return;
	}

	if ( cl_paused->integer ) {
		return;
	}

	frameMsec = 50;

	sv.timeResidual += msec;

	SV_BotFrame( svs.time + sv.timeResidual );

	/* if time is about to hit the 32nd bit, kick all clients */
	/* and clear sv.time, rather */
	/* than checking for negative time wraparound everywhere. */
	/* 2giga-milliseconds = 23 days, so it won't be too often */
	if ( svs.time > 0x70000000 ) {
		SV_Shutdown( "Restarting server" );
		Cbuf_AddText( va( "map %s\n", Cvar_VariableString( "mapname" ) ) );
		return;
	}

	/* update infostrings if anything has been changed */
	if ( cvar_modifiedFlags & CVAR_SERVERINFO ) {
		SV_SetConfigstring( CS_SERVERINFO, Cvar_InfoString( CVAR_SERVERINFO ) );
		cvar_modifiedFlags &= ~CVAR_SERVERINFO;
	}
	if ( cvar_modifiedFlags & CVAR_SYSTEMINFO ) {
		SV_SetConfigstring( CS_SYSTEMINFO, Cvar_InfoString( CVAR_SYSTEMINFO ) );
		cvar_modifiedFlags &= ~CVAR_SYSTEMINFO;
	}

	/* update ping based on the all received frames */
	SV_CalcPings();

	/* run the game simulation in chunks */
	while ( sv.timeResidual >= frameMsec ) {
		sv.timeResidual -= frameMsec;
		svs.time += frameMsec;

		/* let everything in the world think and move */
		G_RunFrame( svs.time );
	}

	/* check timeouts */
	SV_CheckTimeouts();

	/* send messages back to the clients */
	SV_SendClientMessages();
}
