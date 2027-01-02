/* g_items.c; DC powerups never expire when dmflags has DF_PERMANENT_POWERUPS, and denied rewards ignore teams. */
#define NULL ((void *)0)
#define FRAMETIME 100
#define MAX_ITEMS 256
#define ITEM_RADIUS 15
#define ENTITYNUM_NONE 1023
#define CS_ITEMS 27
#define MASK_SOLID 1
#define CONTENTS_SOLID 1
#define CONTENTS_TRIGGER 0x40000000
#define CONTENTS_NODROP 0x80000000
#define SVF_NOCLIENT 0x00000001
#define SVF_BROADCAST 0x00000020
#define EF_BOUNCE_HALF 0x00000020
#define EF_NODRAW 0x00000080
#define FL_TEAMSLAVE 0x00000400
#define FL_DROPPED_ITEM 0x00001000
#define DF_PERMANENT_POWERUPS 0x00080000 /* our name */
#define CON_DISCONNECTED 0
#define GT_TEAM 3
#define GT_CTF 4
#define ET_ITEM 2
#define TR_STATIONARY 0
#define TR_GRAVITY 5
#define IT_WEAPON 1
#define IT_AMMO 2
#define IT_ARMOR 3
#define IT_HEALTH 4
#define IT_POWERUP 5
#define IT_HOLDABLE 6
#define IT_TEAM 7
#define WP_GAUNTLET 1
#define WP_MACHINEGUN 2
#define WP_GRAPPLING_HOOK 10
#define STAT_HEALTH 0
#define STAT_HOLDABLE_ITEM 1
#define STAT_WEAPONS 2
#define STAT_ARMOR 3
#define STAT_MAX_HEALTH 6
#define PERS_REWARD_COUNT 5
#define PERS_REWARD 6
#define REWARD_DENIED 3
#define EV_ITEM_PICKUP 19
#define EV_GLOBAL_ITEM_PICKUP 20
#define EV_ITEM_RESPAWN 40
#define EV_GLOBAL_SOUND 46
#define RESPAWN_ARMOR 25
#define RESPAWN_TEAM_WEAPON 30
#define RESPAWN_HEALTH 35
#define RESPAWN_AMMO 40
#define RESPAWN_HOLDABLE 60
#define RESPAWN_MEGAHEALTH 120
#define RESPAWN_POWERUP 120
#define random() (1.0f * rand() / 32767)
#define crandom() (2.0f * random() - 1)
#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorSet(v, x, y, z) ((v)[0] = (x), (v)[1] = (y), (v)[2] = (z))
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}
#define SnapVector(v) {v[0] = ((int)(v[0])); v[1] = ((int)(v[1])); v[2] = ((int)(v[2]));}

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef enum {qfalse, qtrue} qboolean;

typedef struct {
    vec3_t normal;
    float dist;
    unsigned char type;
    unsigned char signbits;
    unsigned char pad[2];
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

typedef struct {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    qboolean modified;
    int modificationCount;
    float value;
    int integer;
} cvar_t;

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
    char pad1[0x98 - 68];
    vec3_t viewangles;
    char pad2[0xb8 - 0xa4];
    int stats[16];
    int persistant[16];
    int powerups[16];
    int ammo[16];
} playerState_t;

typedef struct {
    int connected;
    char pad1[0x1e0 - 0x1c0];
    qboolean predictItemPickup;
} clientPersistant_t;

typedef struct {
    playerState_t ps;
    char pad1[0x1bc - sizeof(playerState_t)];
    clientPersistant_t pers;
    char pad2[0x2c0 - 0x1e4];
} gclient_t;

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
    char pad1[0x198 - 0xbc];
} entityState_t;

typedef struct {
    qboolean linked;
    int linkcount;
    int svFlags;
    qboolean bmodel;
    vec3_t mins, maxs;
    int contents;
    vec3_t absmin, absmax;
    vec3_t currentOrigin;
    vec3_t currentAngles;
    int ownerNum;
} entityShared_t;

typedef enum {
    MOVER_POS1,
    MOVER_POS2,
    MOVER_1TO2,
    MOVER_2TO1
} moverState_t;

typedef struct gentity_s gentity_t;

struct gentity_s {
    entityState_t s;
    entityShared_t r;
    gclient_t *client;
    qboolean inuse;
    char *classname;
    int spawnflags;
    qboolean neverFree;
    int flags;
    char *model;
    char *model2;
    int freetime;
    int eventTime;
    qboolean freeAfterEvent;
    qboolean unlinkAfterEvent;
    qboolean physicsObject;
    float physicsBounce;
    int clipmask;
    moverState_t moverState;
    int soundPos1;
    int sound1to2;
    int sound2to1;
    int soundPos2;
    int soundLoop;
    gentity_t *parent;
    gentity_t *nextTrain;
    gentity_t *prevTrain;
    vec3_t pos1, pos2;
    char *message;
    int timestamp;
    float angle;
    char *target;
    char *targetname;
    char *team;
    gentity_t *target_ent;
    float speed;
    vec3_t movedir;
    int nextthink;
    void (*think)(gentity_t *self);
    void (*reached)(gentity_t *self);
    void (*blocked)(gentity_t *self, gentity_t *other);
    void (*touch)(gentity_t *self, gentity_t *other, trace_t *trace);
    void (*use)(gentity_t *self, gentity_t *other, gentity_t *activator);
    void (*pain)(gentity_t *self, gentity_t *attacker, int damage);
    void (*die)(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int mod);
    int pain_debounce_time;
    int fly_sound_debounce_time;
    int last_move_time;
    int health;
    qboolean takedamage;
    int damage;
    int splashDamage;
    int splashRadius;
    int methodOfDeath;
    int splashMethodOfDeath;
    int count;
    gentity_t *chain;
    gentity_t *enemy;
    gentity_t *activator;
    gentity_t *teamchain;
    gentity_t *teammaster;
    int watertype;
    int waterlevel;
    int noise_index;
    float wait;
    float random;
    gitem_t *item;
    char pad1[0x318 - 0x314];
};

typedef struct {
    gclient_t *clients;
    char pad1[0x18 - 4];
    int maxclients;
    char pad2[0x20 - 0x1c];
    int time;
    int previousTime;
} level_locals_t;

extern level_locals_t level;
extern gitem_t bg_itemlist[];
extern int bg_numItems;
extern cvar_t *g_gametype;
extern cvar_t *g_dmflags;
extern cvar_t *g_weaponRespawn;

int rand(void);
void *memset(void *dest, int c, unsigned long count);
void Com_DPrintf(const char *fmt, ...);
void G_Error(const char *fmt, ...);
void G_LogPrintf(const char *fmt, ...);
void SV_LinkEntity(gentity_t *ent);
void SV_Trace(trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask);
int SV_PointContents(const vec3_t point, int passEntityNum);
void SV_SetConfigstring(int num, const char *string);
vec_t VectorNormalize(vec3_t v);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
void BG_EvaluateTrajectory(const trajectory_t *tr, int atTime, vec3_t result);
void BG_EvaluateTrajectoryDelta(const trajectory_t *tr, int atTime, vec3_t result);
qboolean BG_CanItemBeGrabbed(const entityState_t *ent, const playerState_t *ps);
gitem_t *BG_FindItem(const char *pickupName);
gitem_t *BG_FindItemForWeapon(int weapon);
int Pickup_Team(gentity_t *ent, gentity_t *other);
void Team_DroppedFlagThink(gentity_t *ent);
void Team_FreeEntity(gentity_t *ent);
void G_RunThink(gentity_t *ent);
qboolean G_SpawnFloat(const char *key, const char *defaultString, float *out);
int G_SoundIndex(char *name);
void G_UseTargets(gentity_t *ent, gentity_t *activator);
char *vtos(const vec3_t v);
gentity_t *G_Spawn(void);
void G_FreeEntity(gentity_t *ed);
gentity_t *G_TempEntity(vec3_t origin, int event);
void G_AddPredictableEvent(gentity_t *ent, int event, int eventParm);
void G_AddEvent(gentity_t *ent, int event, int eventParm);
void G_SetOrigin(gentity_t *ent, vec3_t origin);

void RegisterItem(gitem_t *item);

int itemRegistered[MAX_ITEMS];

int Pickup_Powerup(gentity_t *ent, gentity_t *other) {
    int quantity;
    int i;
    gclient_t *client;

    if (!(ent->r.svFlags & 8) && (g_dmflags->integer & DF_PERMANENT_POWERUPS)) {
        other->client->ps.powerups[ent->item->giTag] = 0x7fffffff;
    } else {
        if (!other->client->ps.powerups[ent->item->giTag]) {
            other->client->ps.powerups[ent->item->giTag] = level.time - (level.time % 1000);
        }

        if (ent->count) {
            quantity = ent->count;
        } else {
            quantity = ent->item->quantity;
        }

        other->client->ps.powerups[ent->item->giTag] += quantity * 1000;
    }

    for (i = 0; i < level.maxclients; i++) {
        vec3_t delta;
        float len;
        vec3_t forward;
        trace_t tr;

        client = &level.clients[i];
        if (client == other->client) {
            continue;
        }
        if (client->pers.connected == CON_DISCONNECTED) {
            continue;
        }
        if (client->ps.stats[STAT_HEALTH] <= 0) {
            continue;
        }

        VectorSubtract(ent->s.pos.trBase, client->ps.origin, delta);
        len = VectorNormalize(delta);
        if (len > 192) {
            continue;
        }

        AngleVectors(client->ps.viewangles, forward, NULL, NULL);
        if (DotProduct(delta, forward) < 0.4) {
            continue;
        }

        SV_Trace(&tr, client->ps.origin, NULL, NULL, ent->s.pos.trBase, ENTITYNUM_NONE, CONTENTS_SOLID);
        if (tr.fraction != 1.0) {
            continue;
        }

        client->ps.persistant[PERS_REWARD_COUNT]++;
        client->ps.persistant[PERS_REWARD] = REWARD_DENIED;
    }
    return RESPAWN_POWERUP;
}

int Pickup_Holdable(gentity_t *ent, gentity_t *other) {
    other->client->ps.stats[STAT_HOLDABLE_ITEM] = ent->item - bg_itemlist;
    return RESPAWN_HOLDABLE;
}

void Add_Ammo(gentity_t *ent, int weapon, int count) {
    if (ent->client->ps.ammo[weapon] == -1) {
        return;
    }
    ent->client->ps.ammo[weapon] += count;
    if (ent->client->ps.ammo[weapon] > 200) {
        ent->client->ps.ammo[weapon] = 200;
    }
}

int Pickup_Ammo(gentity_t *ent, gentity_t *other) {
    int quantity;

    if (ent->count) {
        quantity = ent->count;
    } else {
        quantity = ent->item->quantity;
    }

    Add_Ammo(other, ent->item->giTag, quantity);

    return RESPAWN_AMMO;
}

int Pickup_Weapon(gentity_t *ent, gentity_t *other) {
    int quantity;

    if (ent->count < 0) {
        quantity = 0;
    } else {
        if (ent->count) {
            quantity = ent->count;
        } else {
            quantity = ent->item->quantity;
        }

        if (!(ent->flags & FL_DROPPED_ITEM) && g_gametype->integer != GT_TEAM) {
            if (other->client->ps.ammo[ent->item->giTag] < quantity) {
                quantity = quantity - other->client->ps.ammo[ent->item->giTag];
            } else {
                quantity = 1;
            }
        }
    }

    other->client->ps.stats[STAT_WEAPONS] |= (1 << ent->item->giTag);

    Add_Ammo(other, ent->item->giTag, quantity);

    if (ent->item->giTag == WP_GRAPPLING_HOOK)
        other->client->ps.ammo[ent->item->giTag] = -1;

    if (g_gametype->integer == GT_TEAM) {
        return RESPAWN_TEAM_WEAPON;
    }

    return g_weaponRespawn->integer;
}

int Pickup_Health(gentity_t *ent, gentity_t *other) {
    int max;
    int quantity;

    if (ent->item->quantity != 5 && ent->item->quantity != 100) {
        max = other->client->ps.stats[STAT_MAX_HEALTH];
    } else {
        max = other->client->ps.stats[STAT_MAX_HEALTH] * 2;
    }

    if (ent->count) {
        quantity = ent->count;
    } else {
        quantity = ent->item->quantity;
    }

    other->health += quantity;

    if (other->health > max) {
        other->health = max;
    }
    other->client->ps.stats[STAT_HEALTH] = other->health;

    if (ent->item->giTag == 100) {
        return RESPAWN_MEGAHEALTH;
    }

    return RESPAWN_HEALTH;
}

int Pickup_Armor(gentity_t *ent, gentity_t *other) {
    other->client->ps.stats[STAT_ARMOR] += ent->item->quantity;
    if (other->client->ps.stats[STAT_ARMOR] > other->client->ps.stats[STAT_MAX_HEALTH] * 2) {
        other->client->ps.stats[STAT_ARMOR] = other->client->ps.stats[STAT_MAX_HEALTH] * 2;
    }

    return RESPAWN_ARMOR;
}

void RespawnItem(gentity_t *ent) {
    if (ent->team) {
        gentity_t *master;
        int count;
        int choice;

        if (!ent->teammaster) {
            G_Error("RespawnItem: bad teammaster");
        }
        master = ent->teammaster;

        for (count = 0, ent = master; ent; ent = ent->teamchain, count++)
            ;

        choice = rand() % count;

        for (count = 0, ent = master; count < choice; ent = ent->teamchain, count++)
            ;
    }

    ent->r.contents = CONTENTS_TRIGGER;
    ent->s.eFlags &= ~EF_NODRAW;
    ent->r.svFlags &= ~SVF_NOCLIENT;
    SV_LinkEntity(ent);

    if (ent->item->giType == IT_POWERUP) {
        gentity_t *te;

        te = G_TempEntity(ent->s.pos.trBase, EV_GLOBAL_SOUND);
        te->s.eventParm = G_SoundIndex("sound/items/poweruprespawn.adp");
        te->r.svFlags |= SVF_BROADCAST;
    }

    G_AddEvent(ent, EV_ITEM_RESPAWN, 0);

    ent->nextthink = 0;
}

void Touch_Item(gentity_t *ent, gentity_t *other, trace_t *trace) {
    int respawn;

    (void)trace;
    if (!other->client)
        return;
    if (other->health < 1)
        return;

    if (!BG_CanItemBeGrabbed(&ent->s, &other->client->ps)) {
        return;
    }

    G_LogPrintf("Item: %i %s\n", other->s.number, ent->item->classname);

    switch (ent->item->giType) {
    case IT_WEAPON:
        respawn = Pickup_Weapon(ent, other);
        break;
    case IT_AMMO:
        respawn = Pickup_Ammo(ent, other);
        break;
    case IT_ARMOR:
        respawn = Pickup_Armor(ent, other);
        break;
    case IT_HEALTH:
        respawn = Pickup_Health(ent, other);
        break;
    case IT_POWERUP:
        respawn = Pickup_Powerup(ent, other);
        break;
    case IT_TEAM:
        respawn = Pickup_Team(ent, other);
        break;
    case IT_HOLDABLE:
        respawn = Pickup_Holdable(ent, other);
        break;
    default:
        return;
    }

    if (!respawn) {
        return;
    }

    if (other->client->pers.predictItemPickup) {
        G_AddPredictableEvent(other, EV_ITEM_PICKUP, ent->s.modelindex);
    } else {
        G_AddEvent(other, EV_ITEM_PICKUP, ent->s.modelindex);
    }

    if (ent->item->giType == IT_POWERUP || ent->item->giType == IT_TEAM) {
        gentity_t *te;

        te = G_TempEntity(ent->s.pos.trBase, EV_GLOBAL_ITEM_PICKUP);
        te->s.eventParm = ent->s.modelindex;
        te->r.svFlags |= SVF_BROADCAST;
    }

    G_UseTargets(ent, other);

    if (ent->wait == -1) {
        ent->r.svFlags |= SVF_NOCLIENT;
        ent->s.eFlags |= EF_NODRAW;
        ent->r.contents = 0;
        ent->unlinkAfterEvent = qtrue;
        return;
    }

    if (ent->wait) {
        respawn = ent->wait;
    }

    if (ent->random) {
        respawn += crandom() * ent->random;
        if (respawn < 1) {
            respawn = 1;
        }
    }

    if (ent->flags & FL_DROPPED_ITEM) {
        ent->freeAfterEvent = qtrue;
    }

    ent->r.svFlags |= SVF_NOCLIENT;
    ent->s.eFlags |= EF_NODRAW;
    ent->r.contents = 0;

    if (respawn <= 0) {
        ent->nextthink = 0;
        ent->think = 0;
    } else {
        ent->nextthink = level.time + respawn * 1000;
        ent->think = RespawnItem;
    }
    SV_LinkEntity(ent);
}

gentity_t *LaunchItem(gitem_t *item, vec3_t origin, vec3_t velocity) {
    gentity_t *dropped;

    dropped = G_Spawn();

    dropped->s.eType = ET_ITEM;
    dropped->s.modelindex = item - bg_itemlist;
    dropped->s.modelindex2 = 1;

    dropped->classname = item->classname;
    dropped->item = item;
    VectorSet(dropped->r.mins, -ITEM_RADIUS, -ITEM_RADIUS, -ITEM_RADIUS);
    VectorSet(dropped->r.maxs, ITEM_RADIUS, ITEM_RADIUS, ITEM_RADIUS);
    dropped->r.contents = CONTENTS_TRIGGER;

    dropped->touch = Touch_Item;

    G_SetOrigin(dropped, origin);
    dropped->s.pos.trType = TR_GRAVITY;
    dropped->s.pos.trTime = level.time;
    VectorCopy(velocity, dropped->s.pos.trDelta);

    dropped->s.eFlags |= EF_BOUNCE_HALF;

    if (item->giType == IT_TEAM) {
        dropped->think = Team_DroppedFlagThink;
        dropped->nextthink = level.time + 30000;
    } else {
        dropped->think = G_FreeEntity;
        dropped->nextthink = level.time + 30000;
    }

    dropped->flags = FL_DROPPED_ITEM;

    SV_LinkEntity(dropped);

    return dropped;
}

gentity_t *Drop_Item(gentity_t *ent, gitem_t *item, float angle) {
    vec3_t velocity;
    vec3_t angles;

    VectorCopy(ent->s.apos.trBase, angles);
    angles[1] += angle;
    angles[0] = 0;

    AngleVectors(angles, velocity, NULL, NULL);
    VectorScale(velocity, 150, velocity);
    velocity[2] += 200 + crandom() * 50;

    return LaunchItem(item, ent->s.pos.trBase, velocity);
}

void Use_Item(gentity_t *ent, gentity_t *other, gentity_t *activator) {
    (void)other;
    (void)activator;
    RespawnItem(ent);
}

void FinishSpawningItem(gentity_t *ent) {
    trace_t tr;
    vec3_t dest;

    VectorSet(ent->r.mins, -ITEM_RADIUS, -ITEM_RADIUS, -ITEM_RADIUS);
    VectorSet(ent->r.maxs, ITEM_RADIUS, ITEM_RADIUS, ITEM_RADIUS);

    ent->s.eType = ET_ITEM;
    ent->s.modelindex = ent->item - bg_itemlist;
    ent->s.modelindex2 = 0;

    ent->r.contents = CONTENTS_TRIGGER;
    ent->touch = Touch_Item;
    ent->use = Use_Item;

    if (ent->spawnflags & 1) {
        G_SetOrigin(ent, ent->s.origin);
    } else {
        VectorSet(dest, ent->s.origin[0], ent->s.origin[1], ent->s.origin[2] - 4096);
        SV_Trace(&tr, ent->s.origin, ent->r.mins, ent->r.maxs, dest, ent->s.number, MASK_SOLID);
        if (tr.startsolid) {
            Com_DPrintf("FinishSpawningItem: %s startsolid at %s\n", ent->classname, vtos(ent->s.origin));
            G_FreeEntity(ent);
            return;
        }

        ent->s.groundEntityNum = tr.entityNum;

        G_SetOrigin(ent, tr.endpos);
    }

    if ((ent->flags & FL_TEAMSLAVE) || ent->targetname) {
        ent->s.eFlags |= EF_NODRAW;
        ent->r.contents = 0;
        return;
    }

    if (ent->item->giType == IT_POWERUP) {
        float respawn;

        respawn = 45 + crandom() * 15;
        ent->s.eFlags |= EF_NODRAW;
        ent->r.contents = 0;
        ent->nextthink = level.time + respawn * 1000;
        ent->think = RespawnItem;
        return;
    }

    SV_LinkEntity(ent);
}

void G_CheckTeamItems(void) {
    if (g_gametype->integer == GT_CTF) {
        gitem_t *item;

        item = BG_FindItem("Red Flag");
        if (!item || !itemRegistered[item - bg_itemlist]) {
            G_Error("No team_CTF_redflag in map");
        }
        item = BG_FindItem("Blue Flag");
        if (!item || !itemRegistered[item - bg_itemlist]) {
            G_Error("No team_CTF_blueflag in map");
        }
    }
}

void ClearRegisteredItems(void) {
    memset(itemRegistered, 0, sizeof(itemRegistered));

    RegisterItem(BG_FindItemForWeapon(WP_MACHINEGUN));
    RegisterItem(BG_FindItemForWeapon(WP_GAUNTLET));
}

void RegisterItem(gitem_t *item) {
    if (!item) {
        G_Error("RegisterItem: NULL");
    }
    itemRegistered[item - bg_itemlist] = qtrue;
}

void SaveRegisteredItems(void) {
    char string[MAX_ITEMS + 1];
    int i;
    int count;

    count = 0;
    for (i = 0; i < bg_numItems; i++) {
        if (itemRegistered[i]) {
            count++;
            string[i] = '1';
        } else {
            string[i] = '0';
        }
    }
    string[bg_numItems] = 0;

    Com_DPrintf("%i items registered\n", count);
    SV_SetConfigstring(CS_ITEMS, string);
}

void G_SpawnItem(gentity_t *ent, gitem_t *item) {
    G_SpawnFloat("random", "0", &ent->random);
    G_SpawnFloat("wait", "0", &ent->wait);

    RegisterItem(item);
    ent->item = item;
    ent->nextthink = level.time + FRAMETIME * 2;
    ent->think = FinishSpawningItem;

    ent->physicsBounce = 0.50;

    if (item->giType == IT_POWERUP) {
        G_SoundIndex("sound/items/poweruprespawn.adp");
    }
}

void G_BounceItem(gentity_t *ent, trace_t *trace) {
    vec3_t velocity;
    float dot;
    int hitTime;

    hitTime = level.previousTime + (level.time - level.previousTime) * trace->fraction;
    BG_EvaluateTrajectoryDelta(&ent->s.pos, hitTime, velocity);
    dot = DotProduct(velocity, trace->plane.normal);
    VectorMA(velocity, -2 * dot, trace->plane.normal, ent->s.pos.trDelta);

    VectorScale(ent->s.pos.trDelta, ent->physicsBounce, ent->s.pos.trDelta);

    if (trace->plane.normal[2] > 0 && ent->s.pos.trDelta[2] < 40) {
        trace->endpos[2] += 1.0;
        SnapVector(trace->endpos);
        G_SetOrigin(ent, trace->endpos);
        ent->s.groundEntityNum = trace->entityNum;
        return;
    }

    VectorAdd(ent->r.currentOrigin, trace->plane.normal, ent->r.currentOrigin);
    VectorCopy(ent->r.currentOrigin, ent->s.pos.trBase);
    ent->s.pos.trTime = level.time;
}

void G_RunItem(gentity_t *ent) {
    vec3_t origin;
    trace_t tr;
    int contents;
    int mask;

    if (ent->s.groundEntityNum == -1) {
        if (ent->s.pos.trType != TR_GRAVITY) {
            ent->s.pos.trType = TR_GRAVITY;
            ent->s.pos.trTime = level.time;
        }
    }

    if (ent->s.pos.trType == TR_STATIONARY) {
        G_RunThink(ent);
        return;
    }

    BG_EvaluateTrajectory(&ent->s.pos, level.time, origin);

    if (ent->clipmask) {
        mask = ent->clipmask;
    } else {
        mask = MASK_SOLID;
    }
    SV_Trace(&tr, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, origin, ent->r.ownerNum, mask);

    VectorCopy(tr.endpos, ent->r.currentOrigin);

    if (tr.startsolid) {
        tr.fraction = 0;
    }

    SV_LinkEntity(ent);

    G_RunThink(ent);

    if (tr.fraction == 1) {
        return;
    }

    contents = SV_PointContents(ent->r.currentOrigin, -1);
    if (contents & CONTENTS_NODROP) {
        if (ent->item && ent->item->giType == IT_TEAM) {
            Team_FreeEntity(ent);
        } else {
            G_FreeEntity(ent);
        }
        return;
    }

    G_BounceItem(ent, &tr);
}
