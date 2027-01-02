/* sv_client.c; older DC client handling without downloads, pure checks or flood control. */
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
#define MAX_PACKET_USERCMDS 32
#define PACKET_BACKUP 32
#define PACKET_MASK (PACKET_BACKUP-1)
#define ERR_FATAL 0
#define NS_SERVER 4
#define NA_BOT 0
#define SS_GAME 2
#define GT_SINGLE_PLAYER 2
#define CS_FREE 0
#define CS_ZOMBIE 1
#define CS_CONNECTED 2
#define CS_PRIMED 3
#define CS_ACTIVE 4
#define svc_gamestate 2
#define svc_configstring 3
#define svc_baseline 4
#define svc_EOF 0
#define clc_move 2
#define clc_moveNoDelta 3
#define clc_clientCommand 4
#define clc_EOF -1
#define Com_Memset memset
#define strcmp _builtin_strcmp
int _builtin_strcmp(const char *a, const char *b);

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

typedef struct {
	qboolean	allowoverflow;
	qboolean	overflowed;
	byte	*data;
	int		maxsize;
	int		cursize;
	int		readcount;
	int		bit;
} msg_t;

/* Only the start of netchan_t is declared; pad0 in client_t leaves room for the rest. */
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

typedef struct {
	int			state;
	int			restarting;
	int			serverId;
	int			restartedServerId;
	int			checksumFeed;
	int			timeResidual;
	char		pad0[0x41c - 24];
	char		*configstrings[MAX_CONFIGSTRINGS];
	svEntity_t	svEntities[MAX_GENTITIES];
} server_t;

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
} serverStatic_t;

extern server_t sv;
extern serverStatic_t svs;
extern cvar_t *sv_maxclients;

void Com_Error(int level, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void *memset(void *dest, int c, unsigned long count);
unsigned long strlen(const char *s);
int atoi(const char *s);
void Q_strncpyz(char *dest, const char *src, int destsize);
char *va(char *format, ...);
char *Info_ValueForKey(const char *s, const char *key);
void Info_SetValueForKey(char *s, const char *key, const char *value);
float Cvar_VariableValue(const char *var_name);
void Cmd_TokenizeString(const char *text);
char *Cmd_Argv(int arg);
void NET_OutOfBandPrint(int sock, netadr_t *adr, const char *format, ...);
void Netchan_Setup(int sock, netchan_t *chan, netadr_t *adr, int qport);
void MSG_Init(msg_t *buf, byte *data, int length);
void MSG_WriteByte(msg_t *sb, int c);
void MSG_WriteShort(msg_t *sb, int c);
void MSG_WriteLong(msg_t *sb, int c);
void MSG_WriteString(msg_t *sb, const char *s);
void MSG_WriteDeltaEntity(msg_t *msg, entityState_t *from, entityState_t *to, qboolean force);
int MSG_ReadByte(msg_t *msg);
int MSG_ReadLong(msg_t *msg);
char *MSG_ReadString(msg_t *msg);
void MSG_ReadDeltaUsercmd(msg_t *msg, usercmd_t *from, usercmd_t *to);
sharedEntity_t *SV_GentityNum(int num);
void SV_SendServerCommand(client_t *cl, const char *fmt, ...);
void SV_SendMessageToClient(msg_t *msg, client_t *client);
void SV_BotFreeClient(int clientNum);
char *ClientConnect(int clientNum, qboolean firstTime, qboolean isBot);
void ClientDisconnect(int clientNum);
void ClientBegin(int clientNum);
void ClientUserinfoChanged(int clientNum);
void ClientCommand(int clientNum);
void ClientThink(int clientNum);

void SV_UserinfoChanged( client_t *cl );
void SV_SendGameState( client_t *client );

/*
=================
SV_GetChallenge

A "getchallenge" OOB command has been received
=================
*/
void SV_GetChallenge( netadr_t *from ) {
	if ( Cvar_VariableValue( "g_gametype" ) == GT_SINGLE_PLAYER ) {
		return;
	}
	NET_OutOfBandPrint( NS_SERVER, from, "challengeResponse %i", svs.time );
}

/*
==================
SV_DirectConnect

A "connect" OOB command has been received
==================
*/
void SV_DirectConnect( netadr_t *from ) {
	char		userinfo[MAX_INFO_STRING];
	int			i;
	client_t	*cl, *newcl;
	sharedEntity_t *ent;
	int			clientNum;
	int			qport;
	char		*denied;

	Q_strncpyz( userinfo, Cmd_Argv(1), sizeof(userinfo) );

	qport = atoi( Info_ValueForKey( userinfo, "qport" ) );

	Info_SetValueForKey( userinfo, "ip", "localhost" );
	Info_SetValueForKey( userinfo, "client", va( "%d", from->port ) );

	/* find a client slot */
	newcl = NULL;
	for ( i = 0 ; i < sv_maxclients->integer ; i++ ) {
		cl = &svs.clients[i];
		if (cl->state == CS_FREE) {
			newcl = cl;
			break;
		}
	}

	if ( !newcl ) {
		Com_Error( ERR_FATAL, "Server Full" );
	}

	/* build a new connection */
	/* accept the new client */
	/* this is the only place a client_t is ever initialized */
	memset( newcl, 0, sizeof(client_t) );
	clientNum = newcl - svs.clients;
	ent = SV_GentityNum( clientNum );
	newcl->gentity = ent;

	/* save the address */
	Netchan_Setup( NS_SERVER, &newcl->netchan, from, qport );

	/* save the userinfo */
	Q_strncpyz( newcl->userinfo, userinfo, sizeof(newcl->userinfo) );

	/* get the game a chance to reject this connection or modify the userinfo */
	denied = ClientConnect( clientNum, qtrue, qfalse );
	if ( denied ) {
		Com_Error( ERR_FATAL, "Game rejected connection" );
	}

	SV_UserinfoChanged( newcl );

	/* send the connect packet to the client */
	NET_OutOfBandPrint( NS_SERVER, from, "connectResponse" );

	Com_DPrintf( "Going from CS_FREE to CS_CONNECTED for %s\n", newcl->name );

	newcl->state = CS_CONNECTED;
	newcl->lastPacketTime = svs.time;
	newcl->lastConnectTime = svs.time;

	/* when we receive the first packet from the client, we will */
	/* notice that it is from a different serverid and that the */
	/* gamestate message was not just sent, forcing a retransmit */
	newcl->gamestateMessageNum = -1;
}


/*
=====================
SV_DropClient

Called when the player is totally leaving the server, either willingly
or unwillingly.  This is NOT called if the entire server is quiting
or crashing -- SV_FinalMessage() will handle that
=====================
*/
void SV_DropClient( client_t *drop, const char *reason ) {
	if ( drop->state == CS_ZOMBIE ) {
		return;		/* already dropped */
	}

	/* tell everyone why they got dropped */
	SV_SendServerCommand( NULL, "print \"%s^7 %s\n\"", drop->name, reason );

	Com_DPrintf( "Going to CS_ZOMBIE for %s\n", drop->name );
	drop->state = CS_ZOMBIE;		/* become free in a few seconds */

	/* call the prog function for removing a client */
	/* this will remove the body, among other things */
	ClientDisconnect( drop - svs.clients );

	/* add the disconnect command */
	SV_SendServerCommand( drop, "disconnect" );

	if ( drop->netchan.remoteAddress.type == NA_BOT ) {
		SV_BotFreeClient( drop - svs.clients );
	}
}

/*
================
SV_SendGameState

Sends the first message from the server to a connected client.
This will be sent on the initial connection and upon each new map load.

It will be resent if the client acknowledges a later message but has
the wrong gamestate.
================
*/
void SV_SendGameState( client_t *client ) {
	int			start;
	entityState_t	*base, nullstate;
	msg_t		msg;
	byte		msgBuffer[MAX_MSGLEN];

 	Com_DPrintf ("SV_SendGameState() for %s\n", client->name);
	Com_DPrintf( "Going from CS_CONNECTED to CS_PRIMED for %s\n", client->name );
	client->state = CS_PRIMED;

	/* when we receive the first packet from the client, we will */
	/* notice that it is from a different serverid and that the */
	/* gamestate message was not just sent, forcing a retransmit */
	client->gamestateMessageNum = client->netchan.outgoingSequence;

	MSG_Init( &msg, msgBuffer, sizeof( msgBuffer ) );

	/* send the gamestate */
	MSG_WriteByte( &msg, svc_gamestate );
	MSG_WriteLong( &msg, client->reliableSequence );

	/* write the configstrings */
	for ( start = 0 ; start < MAX_CONFIGSTRINGS ; start++ ) {
		if (sv.configstrings[start][0]) {
			MSG_WriteByte( &msg, svc_configstring );
			MSG_WriteShort( &msg, start );
			MSG_WriteString( &msg, sv.configstrings[start] );
		}
	}

	/* write the baselines */
	Com_Memset( &nullstate, 0, sizeof( nullstate ) );
	for ( start = 0 ; start < MAX_GENTITIES; start++ ) {
		base = &sv.svEntities[start].baseline;
		if ( !base->number ) {
			continue;
		}
		MSG_WriteByte( &msg, svc_baseline );
		MSG_WriteDeltaEntity( &msg, &nullstate, base, qtrue );
	}

	MSG_WriteByte( &msg, svc_EOF );

	/* deliver this to the client */
	SV_SendMessageToClient( &msg, client );
}


/*
==================
SV_ClientEnterWorld
==================
*/
void SV_ClientEnterWorld( client_t *client, usercmd_t *cmd ) {
	int		clientNum;
	sharedEntity_t *ent;

	Com_DPrintf( "Going from CS_PRIMED to CS_ACTIVE for %s\n", client->name );
	client->state = CS_ACTIVE;

	/* set up the entity for the client */
	clientNum = client - svs.clients;
	ent = SV_GentityNum( clientNum );
	ent->s.number = clientNum;
	client->gentity = ent;

	client->deltaMessage = -1;
	client->lastUsercmd = *cmd;

	/* call the game begin function */
	ClientBegin( client - svs.clients );
}

/*
============================================================

CLIENT COMMAND EXECUTION

============================================================
*/

/*
=================
SV_Disconnect_f

The client is going to disconnect, so remove the connection immediately  FIXME: move to game?
=================
*/
void SV_Disconnect_f( client_t *cl ) {
	SV_DropClient( cl, "disconnected" );
}

/*
=================
SV_UserinfoChanged

Pull specific info from a newly changed userinfo string
into a more C friendly form.
=================
*/
void SV_UserinfoChanged( client_t *cl ) {
	char	*val;
	int		i;

	/* name for C code */
	Q_strncpyz( cl->name, Info_ValueForKey (cl->userinfo, "name"), sizeof(cl->name) );

	/* rate command */

	/* if the client is on the same subnet as the server and we aren't running an */
	/* internet public server, assume they don't need a rate choke */
	cl->rate = 99999;	/* lans should not rate limit */

	/* snaps command */
	val = Info_ValueForKey (cl->userinfo, "snaps");
	if (strlen(val)) {
		i = atoi(val);
		if ( i < 1 ) {
			i = 1;
		} else if ( i > 30 ) {
			i = 30;
		}
		cl->snapshotMsec = 1000/i;
	} else {
		cl->snapshotMsec = 50;
	}
}


/*
==================
SV_UpdateUserinfo_f
==================
*/
static void SV_UpdateUserinfo_f( client_t *cl ) {
	Q_strncpyz( cl->userinfo, Cmd_Argv(1), sizeof(cl->userinfo) );

	/* call prog code to allow overrides */
	ClientUserinfoChanged( cl - svs.clients );

	SV_UserinfoChanged( cl );
}

/*
==================
SV_ExecuteClientCommand

Also called by bot code
==================
*/
void SV_ExecuteClientCommand( client_t *cl, const char *s ) {
	char	*c;

	Cmd_TokenizeString( s );
	c = Cmd_Argv(0);

	if ( !strcmp( "userinfo", c ) ) {
		SV_UpdateUserinfo_f( cl );
	} else if ( !strcmp( "disconnect", c ) ) {
		SV_UpdateUserinfo_f( cl );
	} else if ( sv.state == SS_GAME ) {
		ClientCommand( cl - svs.clients );
	}
}

/*
===============
SV_ClientCommand
===============
*/
static qboolean SV_ClientCommand( client_t *cl, msg_t *msg ) {
	int		seq;
	const char	*s;

	seq = MSG_ReadLong( msg );
	s = MSG_ReadString( msg );

	/* see if we have already executed it */
	if ( cl->lastClientCommand >= seq ) {
		return qtrue;
	}

	Com_DPrintf( "clientCommand: %s : %i : %s\n", cl->name, seq, s );

	/* drop the connection if we have somehow lost commands */
	if ( seq > cl->lastClientCommand + 1 ) {
		Com_DPrintf( "Client %s lost %i clientCommands\n", cl->name, 
			seq - cl->lastClientCommand + 1 );
		SV_DropClient( cl, "Lost reliable commands" );
		return qfalse;
	}

	cl->nextReliableTime = svs.time + 1000;

	SV_ExecuteClientCommand( cl, s );

	cl->lastClientCommand = seq;
	return qtrue;		/* continue procesing */
}





/*
==================
SV_ClientThink

Also called by bot code
==================
*/
void SV_ClientThink (client_t *cl, usercmd_t *cmd) {
	cl->lastUsercmd = *cmd;

	if ( cl->state != CS_ACTIVE ) {
		return;		/* may have been kicked during the last usercmd */
	}

	ClientThink( cl - svs.clients );
}

/*
==================
SV_UserMove

The message usually contains all the movement commands 
that were in the last three packets, so that the information
in dropped packets can be recovered.

On very fast clients, there may be multiple usercmd packed into
each of the backup packets.
==================
*/
static void SV_UserMove( client_t *cl, msg_t *msg, qboolean delta ) {
	int			i;
	int			cmdCount;
	usercmd_t	nullcmd;
	usercmd_t	cmds[MAX_PACKET_USERCMDS];
	usercmd_t	*cmd, *oldcmd;

	if ( delta ) {
		cl->deltaMessage = cl->messageAcknowledge;
	} else {
		cl->deltaMessage = -1;
	}

	cmdCount = MSG_ReadByte( msg );

	if ( cmdCount < 1 ) {
		Com_DPrintf( "cmdCount < 1\n" );
		return;
	}

	if ( cmdCount > MAX_PACKET_USERCMDS ) {
		Com_DPrintf( "cmdCount > MAX_PACKET_USERCMDS\n" );
		return;
	}

	Com_Memset( &nullcmd, 0, sizeof(nullcmd) );
	oldcmd = &nullcmd;
	for ( i = 0 ; i < cmdCount ; i++ ) {
		cmd = &cmds[i];
		MSG_ReadDeltaUsercmd( msg, oldcmd, cmd );
		oldcmd = cmd;
	}

	/* save time for ping calculation */
	cl->frames[ cl->messageAcknowledge & PACKET_MASK ].messageAcked = svs.time;

	/* if this is the first usercmd we have received */
	/* this gamestate, put the client into the world */
	if ( cl->state == CS_PRIMED ) {
		SV_ClientEnterWorld( cl, &cmds[0] );
		/* the moves can be processed normaly */
	}

	if (cl->state != CS_ACTIVE) {
		cl->deltaMessage = -1;
		return;
	}

	/* usually, the first couple commands will be duplicates */
	/* of ones we have previously received, but the servertimes */
	/* in the commands will cause them to be immediately discarded */
	for ( i =  0 ; i < cmdCount ; i++ ) {
		/* if this is a cmd from before a map_restart ignore it */
		if ( cmds[i].serverTime > cmds[cmdCount-1].serverTime ) {
			continue;
		}
		SV_ClientThink (cl, &cmds[ i ]);
	}
}


/*
===========================================================================

USER CMD EXECUTION

===========================================================================
*/

/*
===================
SV_ExecuteClientMessage

Parse a client packet
===================
*/
void SV_ExecuteClientMessage( client_t *cl, msg_t *msg ) {
	int			c;
	int			serverId;

	serverId = MSG_ReadLong( msg );
	cl->messageAcknowledge = MSG_ReadLong( msg );
	cl->reliableAcknowledge = MSG_ReadLong( msg );

	/* if this is a usercmd from a previous gamestate, */
	/* ignore it or retransmit the current gamestate */
	if ( serverId != sv.serverId ) {
		if ( serverId == sv.restartedServerId ) {
			/* they just haven't caught the map_restart yet */
			return;
		}
		/* if we can tell that the client has dropped the last */
		/* gamestate we sent them, resend it */
		if ( cl->messageAcknowledge > cl->gamestateMessageNum ) {
			Com_DPrintf( "%s : dropped gamestate, resending\n", cl->name );
			SV_SendGameState( cl );
		}
		return;
	}

	/* read optional clientCommand strings */
	do {
		c = MSG_ReadByte( msg );
		if ( c == clc_EOF ) {
			break;
		}
		if ( c != clc_clientCommand ) {
			break;
		}
		if ( !SV_ClientCommand( cl, msg ) ) {
			return;	/* we couldn't execute it because of the flood protection */
		}
		if (cl->state == CS_ZOMBIE) {
			return;	/* disconnect command */
		}
	} while ( 1 );

	/* read the usercmd_t */
	if ( c == clc_move ) {
		SV_UserMove( cl, msg, qtrue );
	} else if ( c == clc_moveNoDelta ) {
		SV_UserMove( cl, msg, qfalse );
	} else if ( c != clc_EOF ) {
		Com_DPrintf( "WARNING: bad command byte for client %i\n", cl - svs.clients );
	}
	if ( msg->readcount != msg->cursize ) {
		Com_DPrintf( "WARNING: Junk at end of packet for client %i\n", cl - svs.clients );
	}
}
