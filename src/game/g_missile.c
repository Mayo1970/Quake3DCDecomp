/* g_missile.c; the DC build has no metal impact event, and its fire functions don't clear target_ent. */
#define NULL ((void *)0)
#define strcmp _builtin_strcmp
#define FRAMETIME 100
#define MISSILE_PRESTEP_TIME 50
#define MASK_SHOT 0x06000001
#define SURF_NOIMPACT 0x10
#define SVF_USE_CURRENT_ORIGIN 0x00000080
#define EF_BOUNCE 0x00000010
#define EF_BOUNCE_HALF 0x00000020
#define PMF_GRAPPLE_PULL 2048
#define PERS_ACCURACY_HITS 13
#define ET_GENERAL 0
#define ET_MISSILE 3
#define ET_GRAPPLE 11
#define TR_LINEAR 2
#define TR_GRAVITY 5
#define EV_GRENADE_BOUNCE 44
#define EV_MISSILE_HIT 49
#define EV_MISSILE_MISS 50
#define WP_GRENADE_LAUNCHER 4
#define WP_ROCKET_LAUNCHER 5
#define WP_PLASMAGUN 8
#define WP_BFG 9
#define WP_GRAPPLING_HOOK 10
#define MOD_GRENADE 4
#define MOD_GRENADE_SPLASH 5
#define MOD_ROCKET 6
#define MOD_ROCKET_SPLASH 7
#define MOD_PLASMA 8
#define MOD_PLASMA_SPLASH 9
#define MOD_BFG 12
#define MOD_BFG_SPLASH 13
#define MOD_GRAPPLE 23
#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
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
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    char pad1[92 - 16];
    vec3_t grapplePoint;
    char pad2[0xb8 - 104];
    int stats[16];
    int persistant[16];
    int powerups[16];
} playerState_t;

typedef struct {
    playerState_t ps;
    char pad1[0x2b8 - sizeof(playerState_t)];
    struct gentity_s *hook;
    char pad2[0x2c0 - 0x2bc];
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
    char pad1[0xc0 - 0x90];
    int weapon;
    char pad2[0x198 - 0xc4];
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

typedef struct gentity_s gentity_t;

struct gentity_s {
    entityState_t s;
    entityShared_t r;
    gclient_t *client;
    qboolean inuse;
    char *classname;
    char pad1[0x220 - 0x204];
    qboolean freeAfterEvent;
    char pad2[0x230 - 0x224];
    int clipmask;
    char pad3[0x24c - 0x234];
    gentity_t *parent;
    char pad4[0x29c - 0x250];
    int nextthink;
    void (*think)(gentity_t *self);
    char pad5[0x2cc - 0x2a4];
    qboolean takedamage;
    int damage;
    int splashDamage;
    int splashRadius;
    int methodOfDeath;
    int splashMethodOfDeath;
    char pad6[0x2ec - 0x2e4];
    gentity_t *enemy;
    char pad7[0x318 - 0x2f0];
};

typedef struct {
    char pad1[0x20];
    int time;
    int previousTime;
} level_locals_t;

extern level_locals_t level;
extern gentity_t g_entities[];

int strcmp(const char *s1, const char *s2);
vec_t VectorNormalize(vec3_t v);
vec_t VectorLength(const vec3_t v);
void BG_EvaluateTrajectory(const trajectory_t *tr, int atTime, vec3_t result);
void BG_EvaluateTrajectoryDelta(const trajectory_t *tr, int atTime, vec3_t result);
void SV_LinkEntity(gentity_t *ent);
void SV_Trace(trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask);
void G_Damage(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker, vec3_t dir, vec3_t point, int damage, int dflags, int mod);
void Weapon_HookFree(gentity_t *ent);
qboolean G_RadiusDamage(vec3_t origin, gentity_t *attacker, float damage, float radius, gentity_t *ignore, int mod);
qboolean LogAccuracyHit(gentity_t *target, gentity_t *attacker);
gentity_t *G_Spawn(void);
void G_FreeEntity(gentity_t *ed);
void G_SetOrigin(gentity_t *ent, vec3_t origin);
void G_AddEvent(gentity_t *ent, int event, int eventParm);
void G_RunThink(gentity_t *ent);
int DirToByte(vec3_t dir);
void SnapVectorTowards(vec3_t v, vec3_t to);
void Weapon_HookThink(gentity_t *ent);

void G_BounceMissile(gentity_t *ent, trace_t *trace) {
    vec3_t velocity;
    float dot;
    int hitTime;

    hitTime = level.previousTime + (level.time - level.previousTime) * trace->fraction;
    BG_EvaluateTrajectoryDelta(&ent->s.pos, hitTime, velocity);
    dot = DotProduct(velocity, trace->plane.normal);
    VectorMA(velocity, -2 * dot, trace->plane.normal, ent->s.pos.trDelta);

    if (ent->s.eFlags & EF_BOUNCE_HALF) {
        VectorScale(ent->s.pos.trDelta, 0.65, ent->s.pos.trDelta);
        if (trace->plane.normal[2] > 0.2 && VectorLength(ent->s.pos.trDelta) < 40) {
            G_SetOrigin(ent, trace->endpos);
            return;
        }
    }

    VectorAdd(ent->r.currentOrigin, trace->plane.normal, ent->r.currentOrigin);
    VectorCopy(ent->r.currentOrigin, ent->s.pos.trBase);
    ent->s.pos.trTime = level.time;
}

void G_MissileImpact(gentity_t *ent, trace_t *trace) {
    gentity_t *other;
    qboolean hitClient = qfalse;

    other = &g_entities[trace->entityNum];

    if (!other->takedamage &&
        (ent->s.eFlags & (EF_BOUNCE | EF_BOUNCE_HALF))) {
        G_BounceMissile(ent, trace);
        G_AddEvent(ent, EV_GRENADE_BOUNCE, 0);
        return;
    }

    if (other->takedamage) {
        if (ent->damage) {
            vec3_t velocity;

            if (LogAccuracyHit(other, &g_entities[ent->r.ownerNum])) {
                g_entities[ent->r.ownerNum].client->ps.persistant[PERS_ACCURACY_HITS]++;
                hitClient = qtrue;
            }
            BG_EvaluateTrajectoryDelta(&ent->s.pos, level.time, velocity);
            if (VectorLength(velocity) == 0) {
                velocity[2] = 1;
            }
            G_Damage(other, ent, &g_entities[ent->r.ownerNum], velocity,
                        ent->s.origin, ent->damage,
                        0, ent->methodOfDeath);
        }
    }

    if (!strcmp(ent->classname, "hook")) {
        gentity_t *nent;
        vec3_t v;

        nent = G_Spawn();
        if (other->takedamage && other->client) {

            G_AddEvent(nent, EV_MISSILE_HIT, DirToByte(trace->plane.normal));
            nent->s.otherEntityNum = other->s.number;

            ent->enemy = other;

            v[0] = other->r.currentOrigin[0] + (other->r.mins[0] + other->r.maxs[0]) * 0.5;
            v[1] = other->r.currentOrigin[1] + (other->r.mins[1] + other->r.maxs[1]) * 0.5;
            v[2] = other->r.currentOrigin[2] + (other->r.mins[2] + other->r.maxs[2]) * 0.5;

            SnapVectorTowards(v, ent->s.pos.trBase);
        } else {
            VectorCopy(trace->endpos, v);
            G_AddEvent(nent, EV_MISSILE_MISS, DirToByte(trace->plane.normal));
            ent->enemy = NULL;
        }

        SnapVectorTowards(v, ent->s.pos.trBase);

        nent->freeAfterEvent = qtrue;
        nent->s.eType = ET_GENERAL;
        ent->s.eType = ET_GRAPPLE;

        G_SetOrigin(ent, v);
        G_SetOrigin(nent, v);

        ent->think = Weapon_HookThink;
        ent->nextthink = level.time + FRAMETIME;

        ent->parent->client->ps.pm_flags |= PMF_GRAPPLE_PULL;
        VectorCopy(ent->r.currentOrigin, ent->parent->client->ps.grapplePoint);

        SV_LinkEntity(ent);
        SV_LinkEntity(nent);

        return;
    }

    if (other->takedamage && other->client) {
        G_AddEvent(ent, EV_MISSILE_HIT, DirToByte(trace->plane.normal));
        ent->s.otherEntityNum = other->s.number;
    } else {
        G_AddEvent(ent, EV_MISSILE_MISS, DirToByte(trace->plane.normal));
    }

    ent->freeAfterEvent = qtrue;

    ent->s.eType = ET_GENERAL;

    SnapVectorTowards(trace->endpos, ent->s.pos.trBase);

    G_SetOrigin(ent, trace->endpos);

    if (ent->splashDamage) {
        if (G_RadiusDamage(trace->endpos, ent->parent, ent->splashDamage, ent->splashRadius,
                           other, ent->splashMethodOfDeath)) {
            if (!hitClient) {
                g_entities[ent->r.ownerNum].client->ps.persistant[PERS_ACCURACY_HITS]++;
            }
        }
    }

    SV_LinkEntity(ent);
}

void G_ExplodeMissile(gentity_t *ent) {
    vec3_t dir;
    vec3_t origin;

    BG_EvaluateTrajectory(&ent->s.pos, level.time, origin);
    SnapVector(origin);
    G_SetOrigin(ent, origin);

    dir[0] = dir[1] = 0;
    dir[2] = 1;

    ent->s.eType = ET_GENERAL;
    G_AddEvent(ent, EV_MISSILE_MISS, DirToByte(dir));

    ent->freeAfterEvent = qtrue;

    if (ent->splashDamage) {
        if (G_RadiusDamage(ent->r.currentOrigin, ent->parent, ent->splashDamage, ent->splashRadius, NULL,
                           ent->splashMethodOfDeath)) {
            g_entities[ent->r.ownerNum].client->ps.persistant[PERS_ACCURACY_HITS]++;
        }
    }

    SV_LinkEntity(ent);
}

void G_RunMissile(gentity_t *ent) {
    vec3_t origin;
    trace_t tr;

    BG_EvaluateTrajectory(&ent->s.pos, level.time, origin);

    SV_Trace(&tr, ent->r.currentOrigin, ent->r.mins, ent->r.maxs, origin,
                ent->r.ownerNum, ent->clipmask);

    VectorCopy(tr.endpos, ent->r.currentOrigin);

    if (tr.startsolid) {
        tr.fraction = 0;
    }

    SV_LinkEntity(ent);

    if (tr.fraction != 1) {
        if (tr.surfaceFlags & SURF_NOIMPACT) {
            if (ent->parent && ent->parent->client->hook == ent) {
                ent->parent->client->hook = NULL;
            }
            G_FreeEntity(ent);
            return;
        }
        G_MissileImpact(ent, &tr);
        if (ent->s.eType != ET_MISSILE) {
            return;
        }
    }
    G_RunThink(ent);
}

gentity_t *fire_plasma(gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *bolt;

    VectorNormalize(dir);

    bolt = G_Spawn();
    bolt->classname = "plasma";
    bolt->nextthink = level.time + 10000;
    bolt->think = G_ExplodeMissile;
    bolt->s.eType = ET_MISSILE;
    bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    bolt->s.weapon = WP_PLASMAGUN;
    bolt->r.ownerNum = self->s.number;
    bolt->parent = self;
    bolt->damage = 20;
    bolt->splashDamage = 15;
    bolt->splashRadius = 20;
    bolt->methodOfDeath = MOD_PLASMA;
    bolt->splashMethodOfDeath = MOD_PLASMA_SPLASH;
    bolt->clipmask = MASK_SHOT;

    bolt->s.pos.trType = TR_LINEAR;
    bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;
    VectorCopy(start, bolt->s.pos.trBase);
    VectorScale(dir, 2000, bolt->s.pos.trDelta);
    SnapVector(bolt->s.pos.trDelta);

    VectorCopy(start, bolt->r.currentOrigin);

    return bolt;
}

gentity_t *fire_grenade(gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *bolt;

    VectorNormalize(dir);

    bolt = G_Spawn();
    bolt->classname = "grenade";
    bolt->nextthink = level.time + 2500;
    bolt->think = G_ExplodeMissile;
    bolt->s.eType = ET_MISSILE;
    bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    bolt->s.weapon = WP_GRENADE_LAUNCHER;
    bolt->s.eFlags = EF_BOUNCE_HALF;
    bolt->r.ownerNum = self->s.number;
    bolt->parent = self;
    bolt->damage = 100;
    bolt->splashDamage = 100;
    bolt->splashRadius = 150;
    bolt->methodOfDeath = MOD_GRENADE;
    bolt->splashMethodOfDeath = MOD_GRENADE_SPLASH;
    bolt->clipmask = MASK_SHOT;

    bolt->s.pos.trType = TR_GRAVITY;
    bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;
    VectorCopy(start, bolt->s.pos.trBase);
    VectorScale(dir, 700, bolt->s.pos.trDelta);
    SnapVector(bolt->s.pos.trDelta);

    VectorCopy(start, bolt->r.currentOrigin);

    return bolt;
}

gentity_t *fire_bfg(gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *bolt;

    VectorNormalize(dir);

    bolt = G_Spawn();
    bolt->classname = "bfg";
    bolt->nextthink = level.time + 10000;
    bolt->think = G_ExplodeMissile;
    bolt->s.eType = ET_MISSILE;
    bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    bolt->s.weapon = WP_BFG;
    bolt->r.ownerNum = self->s.number;
    bolt->parent = self;
    bolt->damage = 100;
    bolt->splashDamage = 100;
    bolt->splashRadius = 120;
    bolt->methodOfDeath = MOD_BFG;
    bolt->splashMethodOfDeath = MOD_BFG_SPLASH;
    bolt->clipmask = MASK_SHOT;

    bolt->s.pos.trType = TR_LINEAR;
    bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;
    VectorCopy(start, bolt->s.pos.trBase);
    VectorScale(dir, 2000, bolt->s.pos.trDelta);
    SnapVector(bolt->s.pos.trDelta);
    VectorCopy(start, bolt->r.currentOrigin);

    return bolt;
}

gentity_t *fire_rocket(gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *bolt;

    VectorNormalize(dir);

    bolt = G_Spawn();
    bolt->classname = "rocket";
    bolt->nextthink = level.time + 10000;
    bolt->think = G_ExplodeMissile;
    bolt->s.eType = ET_MISSILE;
    bolt->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    bolt->s.weapon = WP_ROCKET_LAUNCHER;
    bolt->r.ownerNum = self->s.number;
    bolt->parent = self;
    bolt->damage = 100;
    bolt->splashDamage = 100;
    bolt->splashRadius = 120;
    bolt->methodOfDeath = MOD_ROCKET;
    bolt->splashMethodOfDeath = MOD_ROCKET_SPLASH;
    bolt->clipmask = MASK_SHOT;

    bolt->s.pos.trType = TR_LINEAR;
    bolt->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;
    VectorCopy(start, bolt->s.pos.trBase);
    VectorScale(dir, 900, bolt->s.pos.trDelta);
    SnapVector(bolt->s.pos.trDelta);
    VectorCopy(start, bolt->r.currentOrigin);

    return bolt;
}

gentity_t *fire_grapple(gentity_t *self, vec3_t start, vec3_t dir) {
    gentity_t *hook;

    VectorNormalize(dir);

    hook = G_Spawn();
    hook->classname = "hook";
    hook->nextthink = level.time + 10000;
    hook->think = Weapon_HookFree;
    hook->s.eType = ET_MISSILE;
    hook->r.svFlags = SVF_USE_CURRENT_ORIGIN;
    hook->s.weapon = WP_GRAPPLING_HOOK;
    hook->r.ownerNum = self->s.number;
    hook->methodOfDeath = MOD_GRAPPLE;
    hook->clipmask = MASK_SHOT;
    hook->parent = self;

    hook->s.pos.trType = TR_LINEAR;
    hook->s.pos.trTime = level.time - MISSILE_PRESTEP_TIME;
    hook->s.otherEntityNum = self->s.number;
    VectorCopy(start, hook->s.pos.trBase);
    VectorScale(dir, 800, hook->s.pos.trDelta);
    SnapVector(hook->s.pos.trDelta);
    VectorCopy(start, hook->r.currentOrigin);

    self->client->hook = hook;

    return hook;
}
