/* bg_misc.c; DC build of the older item code: BG_CanItemBeGrabbed takes no gametype, and there are no
   persistant powerups. */
#define NULL ((void *)0)
#define ERR_DROP 1
#define M_PI 3.14159265358979323846
#define DEFAULT_GRAVITY 800
#define IT_BAD 0
#define IT_WEAPON 1
#define IT_AMMO 2
#define IT_ARMOR 3
#define IT_HEALTH 4
#define IT_POWERUP 5
#define IT_HOLDABLE 6
#define IT_TEAM 7
#define STAT_HEALTH 0
#define STAT_HOLDABLE_ITEM 1
#define STAT_ARMOR 3
#define STAT_MAX_HEALTH 6
#define PERS_TEAM 3
#define TEAM_RED 1
#define TEAM_BLUE 2
#define HI_TELEPORTER 1
#define HI_MEDKIT 2
#define PW_QUAD 1
#define PW_BATTLESUIT 2
#define PW_HASTE 3
#define PW_INVIS 4
#define PW_REGEN 5
#define PW_FLIGHT 6
#define WP_GAUNTLET 1
#define WP_MACHINEGUN 2
#define WP_SHOTGUN 3
#define WP_GRENADE_LAUNCHER 4
#define WP_ROCKET_LAUNCHER 5
#define WP_LIGHTNING 6
#define WP_RAILGUN 7
#define WP_PLASMAGUN 8
#define WP_BFG 9
#define WP_GRAPPLING_HOOK 10
#define PW_REDFLAG 7
#define PW_BLUEFLAG 8
#define TR_STATIONARY 0
#define TR_INTERPOLATE 1
#define TR_LINEAR 2
#define TR_LINEAR_STOP 3
#define TR_SINE 4
#define TR_GRAVITY 5
#define MAX_PS_EVENTS 2
#define MAX_POWERUPS 16
#define PM_SPECTATOR 2
#define PM_INTERMISSION 5
#define ET_PLAYER 1
#define ET_INVISIBLE 10
#define GIB_HEALTH -40
#define EF_DEAD 0x00000001
#define YAW 1
#define SnapVector(v) {v[0] = ((int)(v[0])); v[1] = ((int)(v[1])); v[2] = ((int)(v[2]));}
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
#define VectorClear(a) ((a)[0]=(a)[1]=(a)[2]=0)
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef enum {qfalse, qtrue} qboolean;
typedef int powerup_t;
typedef int holdable_t;
typedef int weapon_t;

typedef struct {
	int trType;
	int trTime;
	int trDuration;
	vec3_t trBase;
	vec3_t trDelta;
} trajectory_t;

typedef struct gitem_s {
	char *classname;
	char *pickup_sound;
	char *world_model[4];
	char *icon;
	char *pickup_name;
	int quantity;
	int giType;
	int giTag;
	char *precaches;
	char *sounds;
} gitem_t;

typedef struct playerState_s {
	int			commandTime;
	int			pm_type;
	int			bobCycle;
	int			pm_flags;
	int			pm_time;
	vec3_t		origin;
	vec3_t		velocity;
	int			weaponTime;
	int			gravity;
	int			speed;
	int			delta_angles[3];
	int			groundEntityNum;
	int			legsTimer;
	int			legsAnim;
	int			torsoTimer;
	int			torsoAnim;
	int			movementDir;
	vec3_t		grapplePoint;
	int			eFlags;
	int			eventSequence;
	int			events[2];
	int			eventParms[2];
	int			externalEvent;
	int			externalEventParm;
	int			externalEventTime;
	int			clientNum;
	int			weapon;
	int			weaponstate;
	vec3_t		viewangles;
	int			viewheight;
	int			damageEvent;
	int			damageYaw;
	int			damagePitch;
	int			damageCount;
	int			stats[16];
	int			persistant[16];
	int			powerups[16];
	int			ammo[16];
} playerState_t;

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

gitem_t bg_itemlist[] = {
	{NULL, NULL, {NULL, NULL, NULL, NULL}, NULL, NULL, 0, IT_BAD, 0, "", ""},	/* leave index 0 alone */
	{"item_armor_shard", "sound/misc/ar1_pkup.adp",
		{"models/powerups/armor/shard.md3", "models/powerups/armor/shard_sphere.md3", NULL, NULL},
		"icons/iconr_shard", "Armor Shard", 5, IT_ARMOR, 0, "", ""},
	{"item_armor_combat", "sound/misc/ar2_pkup.adp",
		{"models/powerups/armor/armor_yel.md3", NULL, NULL, NULL},
		"icons/iconr_yellow", "Armor", 50, IT_ARMOR, 0, "", ""},
	{"item_armor_body", "sound/misc/ar3_pkup.adp",
		{"models/powerups/armor/armor_red.md3", NULL, NULL, NULL},
		"icons/iconr_red", "Heavy Armor", 100, IT_ARMOR, 0, "", ""},
	{"item_health_small", "sound/items/s_health.adp",
		{"models/powerups/health/small_cross.md3", "models/powerups/health/small_sphere.md3", NULL, NULL},
		"icons/iconh_green", "5 Health", 5, IT_HEALTH, 0, "", ""},
	{"item_health", "sound/items/n_health.adp",
		{"models/powerups/health/medium_cross.md3", "models/powerups/health/medium_sphere.md3", NULL, NULL},
		"icons/iconh_yellow", "25 Health", 25, IT_HEALTH, 0, "", ""},
	{"item_health_large", "sound/items/l_health.adp",
		{"models/powerups/health/large_cross.md3", "models/powerups/health/large_sphere.md3", NULL, NULL},
		"icons/iconh_red", "50 Health", 50, IT_HEALTH, 0, "", ""},
	{"item_health_mega", "sound/items/m_health.adp",
		{"models/powerups/health/mega_cross.md3", "models/powerups/health/mega_sphere.md3", NULL, NULL},
		"icons/iconh_mega", "Mega Health", 100, IT_HEALTH, 0, "", ""},
	{"weapon_gauntlet", "sound/misc/w_pkup.adp",
		{"models/weapons2/gauntlet/gauntlet.md3", NULL, NULL, NULL},
		"icons/iconw_gauntlet", "Gauntlet", 0, IT_WEAPON, WP_GAUNTLET, "", ""},
	{"weapon_shotgun", "sound/misc/w_pkup.adp",
		{"models/weapons2/shotgun/shotgun.md3", NULL, NULL, NULL},
		"icons/iconw_shotgun", "Shotgun", 10, IT_WEAPON, WP_SHOTGUN, "", ""},
	{"weapon_machinegun", "sound/misc/w_pkup.adp",
		{"models/weapons2/machinegun/machinegun.md3", NULL, NULL, NULL},
		"icons/iconw_machinegun", "Machinegun", 40, IT_WEAPON, WP_MACHINEGUN, "", ""},
	{"weapon_grenadelauncher", "sound/misc/w_pkup.adp",
		{"models/weapons2/grenadel/grenadel.md3", NULL, NULL, NULL},
		"icons/iconw_grenade", "Grenade Launcher", 10, IT_WEAPON, WP_GRENADE_LAUNCHER, "",
		"sound/weapons/grenade/hgrenb1a.adp sound/weapons/grenade/hgrenb2a.adp"},
	{"weapon_rocketlauncher", "sound/misc/w_pkup.adp",
		{"models/weapons2/rocketl/rocketl.md3", NULL, NULL, NULL},
		"icons/iconw_rocket", "Rocket Launcher", 10, IT_WEAPON, WP_ROCKET_LAUNCHER, "", ""},
	{"weapon_lightning", "sound/misc/w_pkup.adp",
		{"models/weapons2/lightning/lightning.md3", NULL, NULL, NULL},
		"icons/iconw_lightning", "Lightning Gun", 100, IT_WEAPON, WP_LIGHTNING, "", ""},
	{"weapon_railgun", "sound/misc/w_pkup.adp",
		{"models/weapons2/railgun/railgun.md3", NULL, NULL, NULL},
		"icons/iconw_railgun", "Railgun", 10, IT_WEAPON, WP_RAILGUN, "", ""},
	{"weapon_plasmagun", "sound/misc/w_pkup.adp",
		{"models/weapons2/plasma/plasma.md3", NULL, NULL, NULL},
		"icons/iconw_plasma", "Plasma Gun", 50, IT_WEAPON, WP_PLASMAGUN, "", ""},
	{"weapon_bfg", "sound/misc/w_pkup.adp",
		{"models/weapons2/bfg/bfg.md3", NULL, NULL, NULL},
		"icons/iconw_bfg", "BFG10K", 20, IT_WEAPON, WP_BFG, "", ""},
	{"weapon_grapplinghook", "sound/misc/w_pkup.adp",
		{"models/weapons2/grapple/grapple.md3", NULL, NULL, NULL},
		"icons/iconw_grapple", "Grappling Hook", 0, IT_WEAPON, WP_GRAPPLING_HOOK, "", ""},
	{"ammo_shells", "sound/misc/am_pkup.adp",
		{"models/powerups/ammo/shotgunam.md3", NULL, NULL, NULL},
		"icons/icona_shotgun", "Shells", 10, IT_AMMO, WP_SHOTGUN, "", ""},
	{"ammo_bullets", "sound/misc/am_pkup.adp",
		{"models/powerups/ammo/machinegunam.md3", NULL, NULL, NULL},
		"icons/icona_machinegun", "Bullets", 50, IT_AMMO, WP_MACHINEGUN, "", ""},
	{"ammo_grenades", "sound/misc/am_pkup.adp",
		{"models/powerups/ammo/grenadeam.md3", NULL, NULL, NULL},
		"icons/icona_grenade", "Grenades", 5, IT_AMMO, WP_GRENADE_LAUNCHER, "", ""},
	{"ammo_cells", "sound/misc/am_pkup.adp",
		{"models/powerups/ammo/plasmaam.md3", NULL, NULL, NULL},
		"icons/icona_plasma", "Cells", 30, IT_AMMO, WP_PLASMAGUN, "", ""},
	{"ammo_lightning", "sound/misc/am_pkup.adp",
		{"models/powerups/ammo/lightningam.md3", NULL, NULL, NULL},
		"icons/icona_lightning", "Lightning", 60, IT_AMMO, WP_LIGHTNING, "", ""},
	{"ammo_rockets", "sound/misc/am_pkup.adp",
		{"models/powerups/ammo/rocketam.md3", NULL, NULL, NULL},
		"icons/icona_rocket", "Rockets", 5, IT_AMMO, WP_ROCKET_LAUNCHER, "", ""},
	{"ammo_slugs", "sound/misc/am_pkup.adp",
		{"models/powerups/ammo/railgunam.md3", NULL, NULL, NULL},
		"icons/icona_railgun", "Slugs", 10, IT_AMMO, WP_RAILGUN, "", ""},
	{"ammo_bfg", "sound/misc/am_pkup.adp",
		{"models/powerups/ammo/bfgam.md3", NULL, NULL, NULL},
		"icons/icona_bfg", "BFG Ammo", 15, IT_AMMO, WP_BFG, "", ""},
	{"holdable_teleporter", "sound/items/holdable.adp",
		{"models/powerups/holdable/teleporter.md3", NULL, NULL, NULL},
		"icons/teleporter", "Teleporter", 60, IT_HOLDABLE, HI_TELEPORTER, "", ""},
	{"holdable_medkit", "sound/items/holdable.adp",
		{"models/powerups/holdable/medkit.md3", NULL, NULL, NULL},
		"icons/medkit", "Medkit", 60, IT_HOLDABLE, HI_MEDKIT, "",
		"sound/items/use_medkit.adp"},
	{"item_quad", "sound/items/quaddamage.adp",
		{"models/powerups/instant/quad.md3", "models/powerups/instant/quad_ring.md3", NULL, NULL},
		"icons/quad", "Quad Damage", 30, IT_POWERUP, PW_QUAD, "",
		"sound/items/damage2.adp sound/items/damage3.adp"},
	{"item_enviro", "sound/items/protect.adp",
		{"models/powerups/instant/enviro.md3", "models/powerups/instant/enviro_ring.md3", NULL, NULL},
		"icons/envirosuit", "Battle Suit", 30, IT_POWERUP, PW_BATTLESUIT, "",
		"sound/items/airout.adp sound/items/protect3.adp"},
	{"item_haste", "sound/items/haste.adp",
		{"models/powerups/instant/haste.md3", "models/powerups/instant/haste_ring.md3", NULL, NULL},
		"icons/haste", "Haste", 30, IT_POWERUP, PW_HASTE, "", ""},
	{"item_invis", "sound/items/invisibility.adp",
		{"models/powerups/instant/invis.md3", "models/powerups/instant/invis_ring.md3", NULL, NULL},
		"icons/invis", "Invisibility", 30, IT_POWERUP, PW_INVIS, "", ""},
	{"item_regen", "sound/items/regeneration.adp",
		{"models/powerups/instant/regen.md3", "models/powerups/instant/regen_ring.md3", NULL, NULL},
		"icons/regen", "Regeneration", 30, IT_POWERUP, PW_REGEN, "",
		"sound/items/regen.adp"},
	{"item_flight", "sound/items/flight.adp",
		{"models/powerups/instant/flight.md3", "models/powerups/instant/flight_ring.md3", NULL, NULL},
		"icons/flight", "Flight", 60, IT_POWERUP, PW_FLIGHT, "",
		"sound/items/flight.adp"},
	{"team_CTF_redflag", "sound/teamplay/flagtk_red.adp",
		{"models/flags/r_flag.md3", NULL, NULL, NULL},
		"icons/iconf_red", "Red Flag", 0, IT_TEAM, PW_REDFLAG, "",
		"sound/teamplay/flagcap_red.adp sound/teamplay/flagtk_red.adp sound/teamplay/flagret_red.adp"},
	{"team_CTF_blueflag", "sound/teamplay/flagtk_blu.adp",
		{"models/flags/b_flag.md3", NULL, NULL, NULL},
		"icons/iconf_blu", "Blue Flag", 0, IT_TEAM, PW_BLUEFLAG, "",
		"sound/teamplay/flagcap_blu.adp sound/teamplay/flagtk_blu.adp sound/teamplay/flagret_blu.adp"},
	{NULL, NULL, {NULL, NULL, NULL, NULL}, NULL, NULL, 0, IT_BAD, 0, NULL, NULL}	/* end of list marker */
};

int bg_numItems = sizeof(bg_itemlist) / sizeof(bg_itemlist[0]) - 1;

void Com_Error(int level, const char *error, ...);
int Q_stricmp(const char *s1, const char *s2);
double sin(double x);
double cos(double x);
void BG_EvaluateTrajectory( const trajectory_t *tr, int atTime, vec3_t result );
gitem_t	*BG_FindItemForPowerup( powerup_t pw ) {
	int		i;

	for ( i = 0 ; i < bg_numItems ; i++ ) {
		if ( (bg_itemlist[i].giType == IT_POWERUP || 
					bg_itemlist[i].giType == IT_TEAM) && 
			bg_itemlist[i].giTag == pw ) {
			return &bg_itemlist[i];
		}
	}

	return NULL;
}


/*
==============
BG_FindItemForHoldable
==============
*/
gitem_t	*BG_FindItemForHoldable( holdable_t pw ) {
	int		i;

	for ( i = 0 ; i < bg_numItems ; i++ ) {
		if ( bg_itemlist[i].giType == IT_HOLDABLE && bg_itemlist[i].giTag == pw ) {
			return &bg_itemlist[i];
		}
	}

	Com_Error( ERR_DROP, "HoldableItem not found" );

	return NULL;
}


/*
===============
BG_FindItemForWeapon

===============
*/
gitem_t	*BG_FindItemForWeapon( weapon_t weapon ) {
	gitem_t	*it;
	
	for ( it = bg_itemlist + 1 ; it->classname ; it++) {
		if ( it->giType == IT_WEAPON && it->giTag == weapon ) {
			return it;
		}
	}

	Com_Error( ERR_DROP, "Couldn't find item for weapon %i", weapon);
	return NULL;
}

/*
===============
BG_FindItem

===============
*/
gitem_t	*BG_FindItem( const char *pickupName ) {
	gitem_t	*it;
	
	for ( it = bg_itemlist + 1 ; it->classname ; it++ ) {
		if ( !Q_stricmp( it->pickup_name, pickupName ) )
			return it;
	}

	return NULL;
}

/*
============
BG_PlayerTouchesItem

Items can be picked up without actually touching their physical bounds to make
grabbing them easier
============
*/
qboolean	BG_PlayerTouchesItem( playerState_t *ps, entityState_t *item, int atTime ) {
	vec3_t		origin;

	BG_EvaluateTrajectory( &item->pos, atTime, origin );

	/* we are ignoring ducked differences here */
	if ( ps->origin[0] - origin[0] > 44
		|| ps->origin[0] - origin[0] < -50
		|| ps->origin[1] - origin[1] > 36
		|| ps->origin[1] - origin[1] < -36
		|| ps->origin[2] - origin[2] > 36
		|| ps->origin[2] - origin[2] < -36 ) {
		return qfalse;
	}

	return qtrue;
}



/*
================
BG_CanItemBeGrabbed

Returns false if the item should not be picked up.
This needs to be the same for client side prediction and server use.
================
*/
qboolean BG_CanItemBeGrabbed( const entityState_t *ent, const playerState_t *ps ) {
	gitem_t	*item;

	if ( ent->modelindex < 1 || ent->modelindex >= bg_numItems ) {
		Com_Error( ERR_DROP, "BG_CanItemBeGrabbed: index out of range" );
	}

	item = &bg_itemlist[ent->modelindex];

	switch( item->giType ) {
	case IT_WEAPON:
		return qtrue;	/* weapons are always picked up */

	case IT_AMMO:
		if ( ps->ammo[ item->giTag ] >= 200 ) {
			return qfalse;		/* can't hold any more */
		}
		return qtrue;

	case IT_ARMOR:
		if ( ps->stats[STAT_ARMOR] >= ps->stats[STAT_MAX_HEALTH] * 2 ) {
			return qfalse;
		}
		return qtrue;

	case IT_HEALTH:
		/* small and mega healths will go over the max, otherwise */
		/* don't pick up if already at max */
		if ( item->quantity == 5 || item->quantity == 100 ) {
			if ( ps->stats[STAT_HEALTH] >= ps->stats[STAT_MAX_HEALTH] * 2 ) {
				return qfalse;
			}
			return qtrue;
		}

		if ( ps->stats[STAT_HEALTH] >= ps->stats[STAT_MAX_HEALTH] ) {
			return qfalse;
		}
		return qtrue;

	case IT_POWERUP:
		return qtrue;	/* powerups are always picked up */

	case IT_TEAM: /* team items, such as flags */
		/* ent->modelindex2 is non-zero on items if they are dropped */
		/* we need to know this because we can pick up our dropped flag (and return it) */
		/* but we can't pick up our flag at base */
		if (ps->persistant[PERS_TEAM] == TEAM_RED) {
			if (item->giTag == PW_BLUEFLAG ||
				(item->giTag == PW_REDFLAG && ent->modelindex2) ||
				(item->giTag == PW_REDFLAG && ps->powerups[PW_BLUEFLAG]) )
				return qtrue;
		} else if (ps->persistant[PERS_TEAM] == TEAM_BLUE) {
			if (item->giTag == PW_REDFLAG ||
				(item->giTag == PW_BLUEFLAG && ent->modelindex2) ||
				(item->giTag == PW_BLUEFLAG && ps->powerups[PW_REDFLAG]) )
				return qtrue;
		}

		return qfalse;

	case IT_HOLDABLE:
		/* can only hold one item at a time */
		if ( ps->stats[STAT_HOLDABLE_ITEM] ) {
			return qfalse;
		}
		return qtrue;

        case IT_BAD:
            Com_Error( ERR_DROP, "BG_CanItemBeGrabbed: IT_BAD" );
        default:
         break;
	}

	return qfalse;
}

/*====================================================================== */

/*
================
BG_EvaluateTrajectory

================
*/
void BG_EvaluateTrajectory( const trajectory_t *tr, int atTime, vec3_t result ) {
	float		deltaTime;
	float		phase;

	switch( tr->trType ) {
	case TR_STATIONARY:
	case TR_INTERPOLATE:
		VectorCopy( tr->trBase, result );
		break;
	case TR_LINEAR:
		deltaTime = ( atTime - tr->trTime ) * 0.001;	/* milliseconds to seconds */
		VectorMA( tr->trBase, deltaTime, tr->trDelta, result );
		break;
	case TR_SINE:
		deltaTime = ( atTime - tr->trTime ) / (float) tr->trDuration;
		phase = sin( deltaTime * M_PI * 2 );
		VectorMA( tr->trBase, phase, tr->trDelta, result );
		break;
	case TR_LINEAR_STOP:
		if ( atTime > tr->trTime + tr->trDuration ) {
			atTime = tr->trTime + tr->trDuration;
		}
		deltaTime = ( atTime - tr->trTime ) * 0.001;	/* milliseconds to seconds */
		if ( deltaTime < 0 ) {
			deltaTime = 0;
		}
		VectorMA( tr->trBase, deltaTime, tr->trDelta, result );
		break;
	case TR_GRAVITY:
		deltaTime = ( atTime - tr->trTime ) * 0.001;	/* milliseconds to seconds */
		VectorMA( tr->trBase, deltaTime, tr->trDelta, result );
		result[2] -= 0.5 * DEFAULT_GRAVITY * deltaTime * deltaTime;		/* FIXME: local gravity... */
		break;
	default:
		Com_Error( ERR_DROP, "BG_EvaluateTrajectory: unknown trType: %i", tr->trTime );
		break;
	}
}

/*
================
BG_EvaluateTrajectoryDelta

For determining velocity at a given time
================
*/
void BG_EvaluateTrajectoryDelta( const trajectory_t *tr, int atTime, vec3_t result ) {
	float	deltaTime;
	float	phase;

	switch( tr->trType ) {
	case TR_STATIONARY:
	case TR_INTERPOLATE:
		VectorClear( result );
		break;
	case TR_LINEAR:
		VectorCopy( tr->trDelta, result );
		break;
	case TR_SINE:
		deltaTime = ( atTime - tr->trTime ) / (float) tr->trDuration;
		phase = cos( deltaTime * M_PI * 2 );	/* derivative of sin = cos */
		phase *= 0.5;
		VectorScale( tr->trDelta, phase, result );
		break;
	case TR_LINEAR_STOP:
		if ( atTime > tr->trTime + tr->trDuration ) {
			VectorClear( result );
			return;
		}
		VectorCopy( tr->trDelta, result );
		break;
	case TR_GRAVITY:
		deltaTime = ( atTime - tr->trTime ) * 0.001;	/* milliseconds to seconds */
		VectorCopy( tr->trDelta, result );
		result[2] -= DEFAULT_GRAVITY * deltaTime;		/* FIXME: local gravity... */
		break;
	default:
		Com_Error( ERR_DROP, "BG_EvaluateTrajectoryDelta: unknown trType: %i", tr->trTime );
		break;
	}
}

void BG_AddPredictableEventToPlayerstate( int newEvent, int eventParm, playerState_t *ps ) {
	ps->events[ps->eventSequence & (MAX_PS_EVENTS-1)] = newEvent;
	ps->eventParms[ps->eventSequence & (MAX_PS_EVENTS-1)] = eventParm;
	ps->eventSequence++;
}

/*
========================
BG_PlayerStateToEntityState

This is done after each set of usercmd_t on the server,
and after local prediction on the client
========================
*/
void BG_PlayerStateToEntityState( playerState_t *ps, entityState_t *s, qboolean snap ) {
	int		i;

	if ( ps->pm_type == PM_INTERMISSION || ps->pm_type == PM_SPECTATOR ) {
		s->eType = ET_INVISIBLE;
	} else if ( ps->stats[STAT_HEALTH] <= GIB_HEALTH ) {
		s->eType = ET_INVISIBLE;
	} else {
		s->eType = ET_PLAYER;
	}

	s->number = ps->clientNum;

	s->pos.trType = TR_INTERPOLATE;
	VectorCopy( ps->origin, s->pos.trBase );
	if ( snap ) {
		SnapVector( s->pos.trBase );
	}

	s->apos.trType = TR_INTERPOLATE;
	VectorCopy( ps->viewangles, s->apos.trBase );
	if ( snap ) {
		SnapVector( s->apos.trBase );
	}

	s->angles2[YAW] = ps->movementDir;
	s->legsAnim = ps->legsAnim;
	s->torsoAnim = ps->torsoAnim;
	s->clientNum = ps->clientNum;		/* ET_PLAYER looks here instead of at number */
										/* so corpses can also reference the proper config */
	s->eFlags = ps->eFlags;
	if ( ps->stats[STAT_HEALTH] <= 0 ) {
		s->eFlags |= EF_DEAD;
	} else {
		s->eFlags &= ~EF_DEAD;
	}

	if ( ps->externalEvent ) {
		s->event = ps->externalEvent;
		s->eventParm = ps->externalEventParm;
	} else {
		int		seq;

		seq = (ps->eventSequence-1) & (MAX_PS_EVENTS-1);
		s->event = ps->events[ seq ] | ( ( ps->eventSequence & 3 ) << 8 );
		s->eventParm = ps->eventParms[ seq ];
	}

	s->weapon = ps->weapon;
	s->groundEntityNum = ps->groundEntityNum;

	s->powerups = 0;
	for ( i = 0 ; i < MAX_POWERUPS ; i++ ) {
		if ( ps->powerups[ i ] ) {
			s->powerups |= 1 << i;
		}
	}
}
