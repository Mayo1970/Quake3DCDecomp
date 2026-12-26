/* g_misc.c; the DC portal camera has no swing flag, and there is no BFG shooter. */
#define NULL ((void *)0)
#define M_PI 3.14159265358979323846
#define TEAM_SPECTATOR 3
#define EV_FIRE_WEAPON 23
#define EV_PLAYER_TELEPORT_IN 42
#define EV_PLAYER_TELEPORT_OUT 43
#define PMF_TIME_KNOCKBACK 64
#define EF_TELEPORT_BIT 0x00000004
#define SVF_PORTAL 0x00000040
#define ET_PORTAL 6
#define WP_GRENADE_LAUNCHER 4
#define WP_ROCKET_LAUNCHER 5
#define WP_PLASMAGUN 8
#define random() (1.0f * rand() / 32767)
#define crandom() (2.0f * random() - 1)
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}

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
    char pad1[104 - 68];
    int eFlags;
    char pad2[0xb8 - 108];
    int stats[16];
} playerState_t;

typedef struct {
    int sessionTeam;
} clientSession_t;

typedef struct {
    playerState_t ps;
    char pad1[0x244 - sizeof(playerState_t)];
    clientSession_t sess;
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
    int powerups;
    int weapon;
    char pad1[0x198 - 0xc4];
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
    char pad1[0x20];
    int time;
    int previousTime;
} level_locals_t;

extern level_locals_t level;

int rand(void);
double sin(double x);
void Com_DPrintf(const char *fmt, ...);
void SV_LinkEntity(gentity_t *ent);
void SV_UnlinkEntity(gentity_t *ent);
vec_t VectorNormalize(vec3_t v);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
void PerpendicularVector(vec3_t dst, const vec3_t src);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
int DirToByte(vec3_t dir);
void BG_PlayerStateToEntityState(playerState_t *ps, entityState_t *s, qboolean snap);
gitem_t *BG_FindItemForWeapon(int weapon);
void RegisterItem(gitem_t *item);
void SetClientViewAngle(gentity_t *ent, vec3_t angle);
void G_KillBox(gentity_t *ent);
qboolean G_SpawnFloat(const char *key, const char *defaultString, float *out);
gentity_t *G_PickTarget(char *targetname);
void G_SetMovedir(vec3_t angles, vec3_t movedir);
void G_FreeEntity(gentity_t *ed);
gentity_t *G_TempEntity(vec3_t origin, int event);
void G_AddEvent(gentity_t *ent, int event, int eventParm);
void G_SetOrigin(gentity_t *ent, vec3_t origin);
gentity_t *fire_plasma(gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_grenade(gentity_t *self, vec3_t start, vec3_t dir);
gentity_t *fire_rocket(gentity_t *self, vec3_t start, vec3_t dir);

void SP_info_camp(gentity_t *self) {
    G_SetOrigin(self, self->s.origin);
}

void SP_info_null(gentity_t *self) {
    G_FreeEntity(self);
}

void SP_info_notnull(gentity_t *self) {
    G_SetOrigin(self, self->s.origin);
}

void SP_light(gentity_t *self) {
    G_FreeEntity(self);
}

void TeleportPlayer(gentity_t *player, vec3_t origin, vec3_t angles) {
    gentity_t *tent;

    if (player->client->sess.sessionTeam != TEAM_SPECTATOR) {
        tent = G_TempEntity(player->client->ps.origin, EV_PLAYER_TELEPORT_OUT);
        tent->s.clientNum = player->s.clientNum;

        tent = G_TempEntity(origin, EV_PLAYER_TELEPORT_IN);
        tent->s.clientNum = player->s.clientNum;
    }

    SV_UnlinkEntity(player);

    VectorCopy(origin, player->client->ps.origin);
    player->client->ps.origin[2] += 1;

    AngleVectors(angles, player->client->ps.velocity, NULL, NULL);
    VectorScale(player->client->ps.velocity, 400, player->client->ps.velocity);
    player->client->ps.pm_time = 160;
    player->client->ps.pm_flags |= PMF_TIME_KNOCKBACK;

    player->client->ps.eFlags ^= EF_TELEPORT_BIT;

    SetClientViewAngle(player, angles);

    if (player->client->sess.sessionTeam != TEAM_SPECTATOR) {
        G_KillBox(player);
    }

    BG_PlayerStateToEntityState(&player->client->ps, &player->s, qtrue);

    VectorCopy(player->client->ps.origin, player->r.currentOrigin);

    if (player->client->sess.sessionTeam != TEAM_SPECTATOR) {
        SV_LinkEntity(player);
    }
}

void SP_misc_teleporter_dest(gentity_t *ent) {
    (void)ent;
}

void SP_misc_model(gentity_t *ent) {
    G_FreeEntity(ent);
}

void locateCamera(gentity_t *ent) {
    vec3_t dir;
    gentity_t *target;
    gentity_t *owner;

    owner = G_PickTarget(ent->target);
    if (!owner) {
        Com_DPrintf("Couldn't find target for misc_partal_surface\n");
        G_FreeEntity(ent);
        return;
    }
    ent->r.ownerNum = owner->s.number;

    if (owner->spawnflags & 1) {
        ent->s.frame = 25;
    } else if (owner->spawnflags & 2) {
        ent->s.frame = 75;
    }

    ent->s.clientNum = owner->s.clientNum;

    VectorCopy(owner->s.origin, ent->s.origin2);

    target = G_PickTarget(owner->target);
    if (target) {
        VectorSubtract(target->s.origin, owner->s.origin, dir);
        VectorNormalize(dir);
    } else {
        G_SetMovedir(owner->s.angles, dir);
    }

    ent->s.eventParm = DirToByte(dir);
}

void SP_misc_portal_surface(gentity_t *ent) {
    VectorClear(ent->r.mins);
    VectorClear(ent->r.maxs);
    SV_LinkEntity(ent);

    ent->r.svFlags = SVF_PORTAL;
    ent->s.eType = ET_PORTAL;

    if (!ent->target) {
        VectorCopy(ent->s.origin, ent->s.origin2);
    } else {
        ent->think = locateCamera;
        ent->nextthink = level.time + 100;
    }
}

void SP_misc_portal_camera(gentity_t *ent) {
    float roll;

    VectorClear(ent->r.mins);
    VectorClear(ent->r.maxs);
    SV_LinkEntity(ent);

    G_SpawnFloat("roll", "0", &roll);

    ent->s.clientNum = roll / 360.0 * 256;
}

void Use_Shooter(gentity_t *ent, gentity_t *other, gentity_t *activator) {
    vec3_t dir;
    float deg;
    vec3_t up, right;

    if (ent->enemy) {
        VectorSubtract(ent->enemy->r.currentOrigin, ent->s.origin, dir);
        VectorNormalize(dir);
    } else {
        VectorCopy(ent->movedir, dir);
    }

    PerpendicularVector(up, dir);
    CrossProduct(up, dir, right);

    deg = crandom() * ent->random;
    VectorMA(dir, deg, up, dir);

    deg = crandom() * ent->random;
    VectorMA(dir, deg, right, dir);

    VectorNormalize(dir);

    switch (ent->s.weapon) {
    case WP_GRENADE_LAUNCHER:
        fire_grenade(ent, ent->s.origin, dir);
        break;
    case WP_ROCKET_LAUNCHER:
        fire_rocket(ent, ent->s.origin, dir);
        break;
    case WP_PLASMAGUN:
        fire_plasma(ent, ent->s.origin, dir);
        break;
    }

    G_AddEvent(ent, EV_FIRE_WEAPON, 0);
    (void)other;
    (void)activator;
}

static void InitShooter_Finish(gentity_t *ent) {
    ent->enemy = G_PickTarget(ent->target);
    ent->think = 0;
    ent->nextthink = 0;
}

void InitShooter(gentity_t *ent, int weapon) {
    ent->use = Use_Shooter;
    ent->s.weapon = weapon;

    RegisterItem(BG_FindItemForWeapon(weapon));

    G_SetMovedir(ent->s.angles, ent->movedir);

    if (!ent->random) {
        ent->random = 1.0;
    }
    ent->random = sin(M_PI * ent->random / 180);
    if (ent->target) {
        ent->think = InitShooter_Finish;
        ent->nextthink = level.time + 500;
    }
    SV_LinkEntity(ent);
}

void SP_shooter_rocket(gentity_t *ent) {
    InitShooter(ent, WP_ROCKET_LAUNCHER);
}

void SP_shooter_plasma(gentity_t *ent) {
    InitShooter(ent, WP_PLASMAGUN);
}

void SP_shooter_grenade(gentity_t *ent) {
    InitShooter(ent, WP_GRENADE_LAUNCHER);
}
