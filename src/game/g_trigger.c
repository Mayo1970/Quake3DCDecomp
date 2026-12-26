/* g_trigger.c; the DC build loads .adp sounds and has no team checks on triggers. */
#define NULL ((void *)0)
#define FRAMETIME 100
#define CONTENTS_TRIGGER 0x40000000
#define SVF_NOCLIENT 0x00000001
#define ET_PUSH_TRIGGER 8
#define ET_TELEPORT_TRIGGER 9
#define PM_NORMAL 0
#define PM_DEAD 3
#define PW_FLIGHT 6
#define EV_JUMP_PAD 13
#define CHAN_AUTO 0
#define DAMAGE_NO_PROTECTION 0x00000020
#define MOD_TRIGGER_HURT 22
#define sqrt _builtin_sqrtf
#define random() (1.0f * rand() / 32767)
#define crandom() (2.0f * random() - 1)
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef enum {qfalse, qtrue} qboolean;

typedef struct cvar_s {
    char *name;
    char *string;
    char *resetString;
    char *latchedString;
    int flags;
    qboolean modified;
    int modificationCount;
    float value;
    int integer;
    struct cvar_s *next;
    struct cvar_s *hashNext;
} cvar_t;

typedef struct {
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    int pm_time;
    vec3_t origin;
    vec3_t velocity;
    char pad1[0x138 - 0x2c];
    int powerups[16];
} playerState_t;

typedef struct {
    playerState_t ps;
    char pad1[0x2b8 - sizeof(playerState_t)];
    struct gentity_s *hook;
    char pad2[0x2c0 - 0x2bc];
} gclient_t;

typedef struct {
    int trType;
    int trTime;
    int trDuration;
    vec3_t trBase;
    vec3_t trDelta;
} trajectory_t;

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
    char pad1[0x198 - 0x80];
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

typedef struct trace_s trace_t;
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
    char pad1[0x274 - 0x214];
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
    char pad2[0x2f0 - 0x2d4];
    gentity_t *activator;
    char pad3[0x304 - 0x2f4];
    int noise_index;
    float wait;
    float random;
    char pad4[0x318 - 0x310];
};

typedef struct {
    char pad1[0x20];
    int time;
} level_locals_t;

extern level_locals_t level;
extern vec3_t vec3_origin;
extern cvar_t *g_gravity;

float _builtin_sqrtf(float);
int rand(void);
int VectorCompare(const vec3_t v1, const vec3_t v2);
vec_t VectorNormalize(vec3_t v);
void G_SetMovedir(vec3_t angles, vec3_t movedir);
void G_UseTargets(gentity_t *ent, gentity_t *activator);
void G_FreeEntity(gentity_t *ed);
gentity_t *G_PickTarget(char *targetname);
int G_SoundIndex(char *name);
void G_Sound(gentity_t *ent, int channel, int soundIndex);
void G_AddPredictableEvent(gentity_t *ent, int event, int eventParm);
char *vtos(const vec3_t v);
void Com_DPrintf(const char *fmt, ...);
qboolean G_SpawnFloat(const char *key, const char *defaultString, float *out);
void SV_SetBrushModel(gentity_t *ent, const char *name);
void SV_LinkEntity(gentity_t *ent);
void SV_UnlinkEntity(gentity_t *ent);
void Weapon_HookFree(gentity_t *ent);
void TeleportPlayer(gentity_t *player, vec3_t origin, vec3_t angles);
void G_Damage(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker, vec3_t dir, vec3_t point, int damage, int dflags, int mod);

void InitTrigger(gentity_t *self)
{
    if (!VectorCompare(self->s.angles, vec3_origin))
        G_SetMovedir(self->s.angles, self->movedir);

    SV_SetBrushModel(self, self->model);
    self->r.contents = CONTENTS_TRIGGER;
    self->r.svFlags = SVF_NOCLIENT;
}

void multi_wait(gentity_t *ent)
{
    ent->nextthink = 0;
}

void multi_trigger(gentity_t *ent, gentity_t *activator)
{
    ent->activator = activator;
    if (ent->nextthink) {
        return;
    }

    G_UseTargets(ent, ent->activator);

    if (ent->wait > 0) {
        ent->think = multi_wait;
        ent->nextthink = level.time + (ent->wait + ent->random * crandom()) * 1000;
    } else {
        ent->touch = 0;
        ent->nextthink = level.time + FRAMETIME;
        ent->think = G_FreeEntity;
    }
}

void Use_Multi(gentity_t *ent, gentity_t *other, gentity_t *activator)
{
    (void)other;
    multi_trigger(ent, activator);
}

void Touch_Multi(gentity_t *self, gentity_t *other, trace_t *trace)
{
    (void)trace;
    if (!other->client) {
        return;
    }
    multi_trigger(self, other);
}

void SP_trigger_multiple(gentity_t *ent)
{
    G_SpawnFloat("wait", "0.5", &ent->wait);
    G_SpawnFloat("random", "0", &ent->random);

    if (ent->random >= ent->wait && ent->wait >= 0) {
        ent->random = ent->wait - FRAMETIME;
        Com_DPrintf("trigger_multiple has random >= wait\n");
    }

    ent->touch = Touch_Multi;
    ent->use = Use_Multi;

    InitTrigger(ent);
    SV_LinkEntity(ent);
}

void trigger_always_think(gentity_t *ent)
{
    G_UseTargets(ent, ent);
    G_FreeEntity(ent);
}

void SP_trigger_always(gentity_t *ent)
{
    ent->nextthink = level.time + 300;
    ent->think = trigger_always_think;
}

void trigger_push_touch(gentity_t *self, gentity_t *other, trace_t *trace)
{
    (void)trace;
    if (!other->client) {
        return;
    }
    if (other->client->ps.pm_type != PM_NORMAL) {
        return;
    }
    if (other->client->ps.powerups[PW_FLIGHT]) {
        return;
    }
    if (other->client && other->client->hook) {
        Weapon_HookFree(other->client->hook);
    }
    if (other->client->ps.velocity[2] < 100) {
        G_AddPredictableEvent(other, EV_JUMP_PAD, 0);
    }
    VectorCopy(self->s.origin2, other->client->ps.velocity);
}

void AimAtTarget(gentity_t *self)
{
    gentity_t *ent;
    vec3_t origin;
    float height, gravity, time, forward;
    float dist;

    VectorAdd(self->r.absmin, self->r.absmax, origin);
    VectorScale(origin, 0.5, origin);

    ent = G_PickTarget(self->target);
    if (!ent) {
        G_FreeEntity(self);
        return;
    }

    height = ent->s.origin[2] - origin[2];
    gravity = g_gravity->value;
    time = sqrt(height / (.5 * gravity));
    if (!time) {
        G_FreeEntity(self);
        return;
    }

    VectorSubtract(ent->s.origin, origin, self->s.origin2);
    self->s.origin2[2] = 0;
    dist = VectorNormalize(self->s.origin2);

    forward = dist / time;
    VectorScale(self->s.origin2, forward, self->s.origin2);

    self->s.origin2[2] = time * gravity;
}

void SP_trigger_push(gentity_t *self)
{
    InitTrigger(self);

    self->r.svFlags &= ~SVF_NOCLIENT;

    G_SoundIndex("sound/world/jumppad.adp");

    self->s.eType = ET_PUSH_TRIGGER;
    self->touch = trigger_push_touch;
    self->think = AimAtTarget;
    self->nextthink = level.time + FRAMETIME;
    SV_LinkEntity(self);
}

void Use_target_push(gentity_t *self, gentity_t *other, gentity_t *activator)
{
    (void)other;
    if (!activator->client) {
        return;
    }

    if (activator->client->ps.pm_type != PM_NORMAL) {
        return;
    }
    if (activator->client->ps.powerups[PW_FLIGHT]) {
        return;
    }

    VectorCopy(self->s.origin2, activator->client->ps.velocity);

    if (activator->fly_sound_debounce_time < level.time) {
        activator->fly_sound_debounce_time = level.time + 1500;
        G_Sound(activator, CHAN_AUTO, self->noise_index);
    }
}

void SP_target_push(gentity_t *self)
{
    if (!self->speed) {
        self->speed = 1000;
    }
    G_SetMovedir(self->s.angles, self->s.origin2);
    VectorScale(self->s.origin2, self->speed, self->s.origin2);

    if (self->spawnflags & 1) {
        self->noise_index = G_SoundIndex("sound/world/jumppad.adp");
    } else {
        self->noise_index = G_SoundIndex("sound/misc/windfly.adp");
    }
    if (self->target) {
        VectorCopy(self->s.origin, self->r.absmin);
        VectorCopy(self->s.origin, self->r.absmax);
        self->think = AimAtTarget;
        self->nextthink = level.time + FRAMETIME;
    }
    self->use = Use_target_push;
}

void trigger_teleporter_touch(gentity_t *self, gentity_t *other, trace_t *trace)
{
    gentity_t *dest;

    (void)trace;
    if (!other->client) {
        return;
    }
    if (other->client->ps.pm_type == PM_DEAD) {
        return;
    }

    dest = G_PickTarget(self->target);
    if (!dest) {
        Com_DPrintf("Couldn't find teleporter destination\n");
        return;
    }

    TeleportPlayer(other, dest->s.origin, dest->s.angles);
}

void SP_trigger_teleport(gentity_t *self)
{
    InitTrigger(self);

    self->r.svFlags &= ~SVF_NOCLIENT;

    G_SoundIndex("sound/world/jumppad.adp");

    self->s.eType = ET_TELEPORT_TRIGGER;
    self->touch = trigger_teleporter_touch;

    SV_LinkEntity(self);
}

void hurt_use(gentity_t *self, gentity_t *other, gentity_t *activator)
{
    (void)other;
    (void)activator;
    if (self->r.linked) {
        SV_UnlinkEntity(self);
    } else {
        SV_LinkEntity(self);
    }
}

void hurt_touch(gentity_t *self, gentity_t *other, trace_t *trace)
{
    int dflags;

    (void)trace;
    if (!other->takedamage) {
        return;
    }

    if (self->timestamp > level.time) {
        return;
    }

    if (self->spawnflags & 16) {
        self->timestamp = level.time + 1000;
    } else {
        self->timestamp = level.time + FRAMETIME;
    }

    if (!(self->spawnflags & 4)) {
        G_Sound(other, CHAN_AUTO, self->noise_index);
    }

    if (self->spawnflags & 8)
        dflags = DAMAGE_NO_PROTECTION;
    else
        dflags = 0;
    G_Damage(other, self, self, NULL, NULL, self->damage, dflags, MOD_TRIGGER_HURT);
}

void SP_trigger_hurt(gentity_t *self)
{
    InitTrigger(self);

    self->noise_index = G_SoundIndex("sound/world/electro.adp");
    self->touch = hurt_touch;

    if (!self->damage) {
        self->damage = 5;
    }

    self->r.contents = CONTENTS_TRIGGER;

    if (self->spawnflags & 2) {
        self->use = hurt_use;
    }

    if (!(self->spawnflags & 1)) {
        SV_LinkEntity(self);
    }
}

void func_timer_think(gentity_t *self)
{
    G_UseTargets(self, self->activator);
    self->nextthink = level.time + 1000 * (self->wait + crandom() * self->random);
}

void func_timer_use(gentity_t *self, gentity_t *other, gentity_t *activator)
{
    (void)other;
    self->activator = activator;

    if (self->nextthink) {
        self->nextthink = 0;
        return;
    }

    func_timer_think(self);
}

void SP_func_timer(gentity_t *self)
{
    G_SpawnFloat("random", "1", &self->random);
    G_SpawnFloat("wait", "1", &self->wait);

    self->use = func_timer_use;
    self->think = func_timer_think;

    if (self->random >= self->wait) {
        self->random = self->wait - FRAMETIME;
        Com_DPrintf("func_timer at %s has random >= wait\n", vtos(self->s.origin));
    }

    if (self->spawnflags & 1) {
        self->nextthink = level.time + FRAMETIME;
        self->activator = self;
    }

    self->r.svFlags = SVF_NOCLIENT;
}
