/* sv_snapshot.c; the DC server sends its local clients, except bots, one shared snapshot message through the
   first client's netchan. */
#ifdef __GNUC__
/* Host build only: SV_AddEntitiesVisibleFromPoint keeps the unused portal flag. */
#pragma GCC diagnostic ignored "-Wunused-parameter"
#endif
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
#define MAX_SNAPSHOT_ENTITIES 1024
#define GENTITYNUM_BITS 10
#define SVF_NOCLIENT 0x00000001
#define SVF_BOT 0x00000008
#define SVF_BROADCAST 0x00000020
#define SVF_PORTAL 0x00000040
#define SNAPFLAG_RATE_DELAYED 1
#define SNAPFLAG_NOT_ACTIVE 2
#define PACKET_BACKUP 32
#define PACKET_MASK (PACKET_BACKUP-1)
#define ERR_FATAL 0
#define ERR_DROP 1
#define NS_SERVER 4
#define NA_BOT 0
#define SS_GAME 2
#define GT_SINGLE_PLAYER 2
#define CS_FREE 0
#define CS_ZOMBIE 1
#define CS_CONNECTED 2
#define CS_PRIMED 3
#define CS_ACTIVE 4
#define svc_snapshot 8
#define svc_serverCommand 9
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

/* Only the start of netchan_t is used here. */
typedef struct {
	int			sock;
	int			dropped;
	netadr_t	remoteAddress;
	int			qport;
	int			incomingSequence;
	int			outgoingSequence;
} netchan_t;

/* Only the fields used here; the DC playerState_t is 0x1bc bytes. */
typedef struct {
	char	pad0[20];
	vec3_t	origin;
	char	pad1[0x8c - 32];
	int		clientNum;
	char	pad2[0xa4 - 0x90];
	int		viewheight;
	char	pad3[0x1bc - 0xa8];
} playerState_t;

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
	int			snapshotCounter;
	int			timeResidual;
	char		pad0[0x41c - 24];
	char		*configstrings[MAX_CONFIGSTRINGS];
	svEntity_t	svEntities[MAX_GENTITIES];
	char		*entityParsePoint;
	sharedEntity_t	*gentities;
	int			gentitySize;
	int			num_entities;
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
	int			numSnapshotEntities;
	int			nextSnapshotEntities;
	entityState_t	*snapshotEntities;
} serverStatic_t;

typedef struct {
	int		numSnapshotEntities;
	int		snapshotEntities[MAX_SNAPSHOT_ENTITIES];
} snapshotEntityNumbers_t;

extern server_t sv;
extern serverStatic_t svs;
extern cvar_t *sv_maxclients;

void Com_Error(int level, const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void *memset(void *dest, int c, unsigned long count);
void qsort(void *base, unsigned long num, unsigned long width, int (*compare)(const void *, const void *));
int CM_PointLeafnum(const vec3_t p);
int CM_LeafArea(int leafnum);
int CM_LeafCluster(int leafnum);
int CM_WriteAreaBits(byte *buffer, int area);
byte *CM_ClusterPVS(int cluster);
qboolean CM_AreasConnected(int area1, int area2);
void Netchan_Transmit(netchan_t *chan, int length, const byte *data);
void MSG_Init(msg_t *buf, byte *data, int length);
void MSG_WriteByte(msg_t *sb, int c);
void MSG_WriteLong(msg_t *sb, int c);
void MSG_WriteString(msg_t *sb, const char *s);
void MSG_WriteData(msg_t *buf, const void *data, int length);
void MSG_WriteBits(msg_t *msg, int value, int bits);
void MSG_WriteDeltaEntity(msg_t *msg, entityState_t *from, entityState_t *to, qboolean force);
void MSG_ReadDeltaPlayerstate(msg_t *msg, playerState_t *from, playerState_t *to);
sharedEntity_t *SV_GentityNum(int num);
playerState_t *SV_GameClientNum(int num);
svEntity_t *SV_SvEntityForGentity(sharedEntity_t *gEnt);

/*
=======================
SV_SendMessageToClient

Called by SV_SendClientSnapshot and SV_SendClientGameState
=======================
*/
void SV_SendMessageToClient( msg_t *msg, client_t *client ) {
	/* record information about the message */
	client->frames[client->netchan.outgoingSequence & PACKET_MASK].messageSize = msg->cursize;
	client->frames[client->netchan.outgoingSequence & PACKET_MASK].messageSent = svs.time;
	client->frames[client->netchan.outgoingSequence & PACKET_MASK].messageAcked = -1;

	/* send the datagram */
	Netchan_Transmit( &client->netchan, msg->cursize, msg->data );
}

/*
=============
SV_EmitPacketEntities

Writes a delta update of an entityState_t list to the message.
=============
*/
static void SV_EmitPacketEntities( clientSnapshot_t *from, clientSnapshot_t *to, msg_t *msg ) {
	entityState_t	*oldent, *newent;
	int		oldindex, newindex;
	int		oldnum, newnum;
	int		from_num_entities;

	/* generate the delta update */
	if ( !from ) {
		from_num_entities = 0;
	} else {
		from_num_entities = from->num_entities;
	}

	newent = NULL;
	oldent = NULL;
	newindex = 0;
	oldindex = 0;
	while ( newindex < to->num_entities || oldindex < from_num_entities ) {
		if ( newindex >= to->num_entities ) {
			newnum = 9999;
		} else {
			newent = &svs.snapshotEntities[(to->first_entity+newindex) % svs.numSnapshotEntities];
			newnum = newent->number;
		}

		if ( oldindex >= from_num_entities ) {
			oldnum = 9999;
		} else {
			oldent = &svs.snapshotEntities[(from->first_entity+oldindex) % svs.numSnapshotEntities];
			oldnum = oldent->number;
		}

		if ( newnum == oldnum ) {
			/* delta update from old position */
			/* because the force parm is qfalse, this will not result */
			/* in any bytes being emited if the entity has not changed at all */
			MSG_WriteDeltaEntity (msg, oldent, newent, qfalse );
			oldindex++;
			newindex++;
			continue;
		}

		if ( newnum < oldnum ) {
			/* this is a new entity, send it from the baseline */
			MSG_WriteDeltaEntity (msg, &sv.svEntities[newnum].baseline, newent, qtrue );
			newindex++;
			continue;
		}

		if ( newnum > oldnum ) {
			/* the old entity isn't present in the new message */
			MSG_WriteDeltaEntity (msg, oldent, NULL, qtrue );
			oldindex++;
			continue;
		}
	}

	MSG_WriteBits( msg, (MAX_GENTITIES-1), GENTITYNUM_BITS );	/* end of packetentities */
}

/*
==================
SV_WriteSnapshotToClient
==================
*/
static void SV_WriteSnapshotToClient( msg_t *msg, client_t **clients, int numClients ) {
	clientSnapshot_t	*frame;
	client_t			*client;
	int					i, j;
	int					snapFlags;

	for ( i = 0 ; i < numClients ; i++ ) {
		client = clients[i];
		for ( j = client->reliableAcknowledge + 1 ; j <= client->reliableSequence ; j++ ) {
			MSG_WriteByte( msg, svc_serverCommand );
			MSG_WriteLong( msg, client->netchan.remoteAddress.port );
			MSG_WriteLong( msg, j );
			MSG_WriteString( msg, client->reliableCommands[ j & (MAX_RELIABLE_COMMANDS-1) ] );
		}
	}

	/* this is the snapshot we are creating */
	client = clients[0];
	frame = &client->frames[ client->netchan.outgoingSequence & PACKET_MASK ];

	MSG_WriteByte (msg, svc_snapshot);
	MSG_WriteLong( msg, numClients );
	MSG_WriteLong (msg, svs.time);

	snapFlags = svs.snapFlagServerBit;
	if ( client->nextSnapshotTime ) {
		snapFlags |= SNAPFLAG_RATE_DELAYED;
	}
	if ( client->state != CS_ACTIVE ) {
		snapFlags |= SNAPFLAG_NOT_ACTIVE;
	}

	MSG_WriteByte (msg, snapFlags);

	/* send over the areabits */
	MSG_WriteByte (msg, frame->areabytes);
	MSG_WriteData (msg, frame->areabits, frame->areabytes);

	/* delta encode the entities */
	SV_EmitPacketEntities (NULL, frame, msg);

	for ( i = 0 ; i < numClients ; i++ ) {
		MSG_WriteLong( msg, clients[i]->netchan.remoteAddress.port );
		MSG_WriteLong( msg, clients[i]->lastClientCommand );
		MSG_ReadDeltaPlayerstate( msg, NULL, SV_GameClientNum( clients[i] - svs.clients ) );
	}
}

/*
=======================
SV_QsortEntityNumbers
=======================
*/
static int SV_QsortEntityNumbers( const void *a, const void *b ) {
	int	ea, eb;

	ea = *(int *)a;
	eb = *(int *)b;

	if ( ea == eb ) {
		return 0;
	}

	if ( ea < eb ) {
		return -1;
	}

	return 1;
}

/*
===============
SV_AddEntToSnapshot
===============
*/
static void SV_AddEntToSnapshot( svEntity_t *svEnt, sharedEntity_t *gEnt, snapshotEntityNumbers_t *eNums ) {
	/* if we have already added this entity to this snapshot, don't add again */
	if ( svEnt->snapshotCounter == sv.snapshotCounter ) {
		return;
	}
	svEnt->snapshotCounter = sv.snapshotCounter;

	/* if we are full, silently discard entities */
	if ( eNums->numSnapshotEntities == MAX_SNAPSHOT_ENTITIES ) {
		return;
	}

	eNums->snapshotEntities[ eNums->numSnapshotEntities ] = gEnt->s.number;
	eNums->numSnapshotEntities++;
}

/*
===============
SV_AddEntitiesVisibleFromPoint
===============
*/
static void SV_AddEntitiesVisibleFromPoint( vec3_t origin, clientSnapshot_t *frame, 
									snapshotEntityNumbers_t *eNums, qboolean portal ) {
	int		e, i;
	sharedEntity_t *ent;
	svEntity_t	*svEnt;
	int		l;
	int		clientarea, clientcluster;
	int		leafnum;
	byte	*clientpvs;
	byte	*bitvector;

	/* during an error shutdown message we may need to transmit */
	/* the shutdown message after the server has shutdown, so */
	/* specfically check for it */
	if ( !sv.state ) {
		return;
	}

	leafnum = CM_PointLeafnum (origin);
	clientarea = CM_LeafArea (leafnum);
	clientcluster = CM_LeafCluster (leafnum);

	/* calculate the visible areas */
	frame->areabytes = CM_WriteAreaBits( frame->areabits, clientarea );

	clientpvs = CM_ClusterPVS (clientcluster);

	for ( e = 0 ; e < sv.num_entities ; e++ ) {
		ent = SV_GentityNum(e);

		/* never send entities that aren't linked in */
		if ( !ent->r.linked ) {
			continue;
		}

		if (ent->s.number != e) {
			Com_DPrintf ("FIXING ENT->S.NUMBER!!!\n");
			ent->s.number = e;
		}

		/* entities can be flagged to explicitly not be sent to the client */
		if ( ent->r.svFlags & SVF_NOCLIENT ) {
			continue;
		}

		svEnt = SV_SvEntityForGentity( ent );

		/* don't double add an entity through portals */
		if ( svEnt->snapshotCounter == sv.snapshotCounter ) {
			continue;
		}

		/* broadcast entities are always sent */
		if ( ent->r.svFlags & SVF_BROADCAST ) {
			SV_AddEntToSnapshot( svEnt, ent, eNums );
			continue;
		}

		/* ignore if not touching a PV leaf */
		/* check area */
		if ( !CM_AreasConnected( clientarea, svEnt->areanum ) ) {
			/* doors can legally straddle two areas, so */
			/* we may need to check another one */
			if ( !CM_AreasConnected( clientarea, svEnt->areanum2 ) ) {
				continue;		/* blocked by a door */
			}
		}

		bitvector = clientpvs;

		/* check individual leafs */
		if ( !svEnt->numClusters ) {
			continue;
		}
		l = 0;
		for ( i=0 ; i < svEnt->numClusters ; i++ ) {
			l = svEnt->clusternums[i];
			if ( bitvector[l >> 3] & (1 << (l&7) ) ) {
				break;
			}
		}

		/* if we haven't found it to be visible, */
		/* check overflow clusters that coudln't be stored */
		if ( i == svEnt->numClusters ) {
			if ( svEnt->lastCluster ) {
				for ( ; l <= svEnt->lastCluster ; l++ ) {
					if ( bitvector[l >> 3] & (1 << (l&7) ) ) {
						break;
					}
				}
				if ( l == svEnt->lastCluster ) {
					continue;	/* not visible */
				}
			} else {
				continue;
			}
		}

		/* add it */
		SV_AddEntToSnapshot( svEnt, ent, eNums );

		/* if its a portal entity, add everything visible from its camera position */
		if ( ent->r.svFlags & SVF_PORTAL ) {
			SV_AddEntitiesVisibleFromPoint( ent->s.origin2, frame, eNums, qtrue );
		}
	}
}

/*
=============
SV_BuildClientSnapshot

Builds the snapshot of a bot client, which is never sent.
=============
*/
static void SV_BuildClientSnapshot( client_t *client ) {
	vec3_t						org;
	clientSnapshot_t			*frame;
	snapshotEntityNumbers_t		entityNumbers;
	int							i;
	sharedEntity_t				*ent;
	entityState_t				*state;
	svEntity_t					*svEnt;
	sharedEntity_t				*clent;
	int							clientNum;
	playerState_t				*ps;

	/* bump the counter used to prevent double adding */
	sv.snapshotCounter++;

	/* this is the frame we are creating */
	frame = &client->frames[ client->netchan.outgoingSequence & PACKET_MASK ];

	/* clear everything in this snapshot */
	entityNumbers.numSnapshotEntities = 0;
	Com_Memset( frame->areabits, 0, sizeof( frame->areabits ) );

	clent = client->gentity;
	if ( !clent || client->state == CS_ZOMBIE ) {
		return;
	}

	/* grab the current playerState_t */
	ps = SV_GameClientNum( client - svs.clients );
	frame->ps = *ps;

	/* never send client's own entity, because it can */
	/* be regenerated from the playerstate */
	clientNum = frame->ps.clientNum;
	if ( clientNum < 0 || clientNum >= MAX_GENTITIES ) {
		Com_Error( ERR_DROP, "SV_SvEntityForGentity: bad gEnt" );
	}
	svEnt = &sv.svEntities[ clientNum ];

	svEnt->snapshotCounter = sv.snapshotCounter;

	/* find the client's viewpoint */
	org[0] = ps->origin[0];
	org[1] = ps->origin[1];
	org[2] = ps->origin[2];
	org[2] += ps->viewheight;

	/* add all the entities directly visible to the eye, which */
	/* may include portal entities that merge other viewpoints */
	SV_AddEntitiesVisibleFromPoint( org, frame, &entityNumbers, qfalse );

	/* if there were portals visible, there may be out of order entities */
	/* in the list which will need to be resorted for the delta compression */
	/* to work correctly.  This also catches the error condition */
	/* of an entity being included twice. */
	qsort( entityNumbers.snapshotEntities, entityNumbers.numSnapshotEntities, 
		sizeof( entityNumbers.snapshotEntities[0] ), SV_QsortEntityNumbers );

	/* now that all viewpoint's areabits have been OR'd together, invert */
	/* all of them to make it a mask vector */
	for ( i = 0 ; i < MAX_MAP_AREA_BYTES/4 ; i++ ) {
		((int *)frame->areabits)[i] = ((int *)frame->areabits)[i] ^ -1;
	}

	/* copy the entity states out */
	frame->num_entities = 0;
	frame->first_entity = svs.nextSnapshotEntities;
	for ( i = 0 ; i < entityNumbers.numSnapshotEntities ; i++ ) {
		ent = SV_GentityNum(entityNumbers.snapshotEntities[i]);
		state = &svs.snapshotEntities[svs.nextSnapshotEntities % svs.numSnapshotEntities];
		*state = ent->s;
		svs.nextSnapshotEntities++;
		frame->num_entities++;
	}
}

/*
=============
SV_BuildClientSnapshots

Builds one snapshot in the frame of the first client from all their viewpoints.
=============
*/
static void SV_BuildClientSnapshots( client_t **clients, int numClients ) {
	vec3_t						org;
	clientSnapshot_t			*frame;
	snapshotEntityNumbers_t		entityNumbers;
	int							i, n;
	sharedEntity_t				*ent;
	entityState_t				*state;
		client_t					*client;
	int							clientNum;
	playerState_t				*ps;

	/* bump the counter used to prevent double adding */
	sv.snapshotCounter++;

	/* this is the frame we are creating */
	frame = &clients[0]->frames[ clients[0]->netchan.outgoingSequence & PACKET_MASK ];

	/* clear everything in this snapshot */
	entityNumbers.numSnapshotEntities = 0;
	Com_Memset( frame->areabits, 0, sizeof( frame->areabits ) );

	for ( n = 0 ; n < numClients ; n++ ) {
		client = clients[n];
		if ( !client->gentity || client->state == CS_ZOMBIE ) {
			continue;
		}

		ps = SV_GameClientNum( client - svs.clients );

		if ( numClients == 1 ) {
			clientNum = ps->clientNum;
			if ( clientNum < 0 || clientNum >= MAX_GENTITIES ) {
				Com_Error( ERR_DROP, "SV_SvEntityForGentity: bad gEnt" );
			}
			sv.svEntities[ clientNum ].snapshotCounter = sv.snapshotCounter;
		}

		org[0] = ps->origin[0];
		org[1] = ps->origin[1];
		org[2] = ps->origin[2];
		org[2] += ps->viewheight;

		SV_AddEntitiesVisibleFromPoint( org, frame, &entityNumbers, qfalse );
	}

	for ( i = 0 ; i < MAX_MAP_AREA_BYTES/4 ; i++ ) {
		((int *)frame->areabits)[i] ^= -1;
	}

	frame->num_entities = 0;
	frame->first_entity = svs.nextSnapshotEntities;
	for ( i = 0 ; i < entityNumbers.numSnapshotEntities ; i++ ) {
		ent = SV_GentityNum(entityNumbers.snapshotEntities[i]);
		state = &svs.snapshotEntities[svs.nextSnapshotEntities % svs.numSnapshotEntities];
		*state = ent->s;
		svs.nextSnapshotEntities++;
		frame->num_entities++;
	}
}

/*
=======================
SV_SendClientSnapshot
=======================
*/
void SV_SendClientSnapshot( client_t **clients, int numClients ) {
	byte		msg_buf[MAX_MSGLEN];
	msg_t		msg;

	MSG_Init (&msg, msg_buf, sizeof(msg_buf));

	/* send over all the relevant entityState_t */
	/* and the playerState_t */
	SV_WriteSnapshotToClient( &msg, clients, numClients );

	SV_SendMessageToClient( &msg, clients[0] );
}

/*
=======================
SV_SendClientMessages
=======================
*/
void SV_SendClientMessages( void ) {
	int			numClients;
	client_t	*c;
	client_t	*clients[4];
	int			i;

	/* send a message to each connected client */
	c = svs.clients;
	numClients = 0;
	for (i=0 ; i < sv_maxclients->integer ; i++, c++) {
		if (!c->state) {
			continue;		/* not connected */
		}

		/* bots need their snapshots built, but */
		/* they query them directly without needing to be sent */
		if ( c->gentity && c->gentity->r.svFlags & SVF_BOT ) {
			SV_BuildClientSnapshot( c );
			continue;
		}

		clients[numClients++] = c;
	}

	if ( numClients ) {
		SV_BuildClientSnapshots( clients, numClients );
		SV_SendClientSnapshot( clients, numClients );
	}
}
