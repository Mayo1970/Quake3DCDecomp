/* g_target.c; the DC build loads .adp sounds and has no neutral flag. */
#define NULL ((void *)0)
#define FRAMETIME 100
#define MAX_QPATH 64
#define ET_BEAM 5
#define ET_SPEAKER 7
#define SVF_BROADCAST 0x00000020
#define CONTENTS_SOLID 1
#define CONTENTS_BODY 0x2000000
#define CONTENTS_CORPSE 0x4000000
#define PW_REDFLAG 7
#define PW_BLUEFLAG 8
#define TEAM_FREE 0
#define TEAM_RED 1
#define TEAM_BLUE 2
#define EV_GENERAL_SOUND 45
#define EV_GLOBAL_SOUND 46
#define DAMAGE_NO_KNOCKBACK 0x00000008
#define DAMAGE_NO_PROTECTION 0x00000020
#define MOD_TELEFRAG 18
#define MOD_TARGET_LASER 21
#define CS_LOCATIONS 548
#ifdef __GNUC__
/* Host build only: GCC warns when a 64-bit pointer is cast to int. */
#define FOFS(x) ((int)__builtin_offsetof(gentity_t, x))
#else
#define FOFS(x) ((int)&(((gentity_t *)0)->x))
#endif
#define random() (1.0f * rand() / 32767)
#define crandom() (2.0f * random() - 1)
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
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
    char pad1[0x138];
    int powerups[16];
    char pad2[0x244 - 0x178];
    int sessionTeam;
    char pad3[0x2c0 - 0x248];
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

typedef struct gentity_s gentity_t;

struct gentity_s {
    entityState_t s;
    entityShared_t r;
    gclient_t *client;
    qboolean inuse;
    char *classname;
    int spawnflags;
    char pad1[0x250 - 0x208];
    gentity_t *nextTrain;
    char pad2[0x270 - 0x254];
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
    void *item;
    char pad3[0x318 - 0x314];
};

typedef struct {
    gclient_t *clients;
    char pad1[0xc - 4];
    int num_entities;
    char pad2[0x20 - 0x10];
    int time;
    char pad3[0xebc - 0x24];
    qboolean locationLinked;
    gentity_t *locationHead;
} level_locals_t;

extern level_locals_t level;
extern gentity_t g_entities[];

int rand(void);
void *memset(void *s, int c, unsigned long n);
char *strstr(const char *s1, const char *s2);
int Q_stricmp(const char *s1, const char *s2);
void Q_strncpyz(char *dest, const char *src, int destsize);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
char *va(char *format, ...);
vec_t VectorNormalize(vec3_t v);
void Com_DPrintf(const char *fmt, ...);
void G_Error(const char *fmt, ...);
void SV_GameSendServerCommand(int clientNum, const char *text);
void SV_SetConfigstring(int num, const char *string);
void SV_LinkEntity(gentity_t *ent);
void SV_UnlinkEntity(gentity_t *ent);
void SV_Trace(trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask);
void G_Damage(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker, vec3_t dir, vec3_t point, int damage, int dflags, int mod);
void TeleportPlayer(gentity_t *player, vec3_t origin, vec3_t angles);
gentity_t *G_Find(gentity_t *from, int fieldofs, const char *match);
gentity_t *G_PickTarget(char *targetname);
void G_UseTargets(gentity_t *ent, gentity_t *activator);
void G_TeamCommand(int team, char *cmd);
int G_SoundIndex(char *name);
void G_AddEvent(gentity_t *ent, int event, int eventParm);
void G_SetMovedir(vec3_t angles, vec3_t movedir);
void G_SetOrigin(gentity_t *ent, vec3_t origin);
char *vtos(const vec3_t v);
qboolean G_SpawnString(const char *key, const char *defaultString, char **out);
qboolean G_SpawnFloat(const char *key, const char *defaultString, float *out);
void Touch_Item(gentity_t *ent, gentity_t *other, trace_t *trace);
void Team_ReturnFlag(int team);
void AddScore(gentity_t *ent, int score);

void Use_Target_Give(gentity_t *ent, gentity_t *other, gentity_t *activator) {
    gentity_t *t;
    trace_t trace;

    (void)other;
    if (!activator->client) {
        return;
    }

    if (!ent->target) {
        return;
    }

    memset(&trace, 0, sizeof(trace));
    t = NULL;
    while ((t = G_Find(t, FOFS(targetname), ent->target)) != NULL) {
        if (!t->item) {
            continue;
        }
        Touch_Item(t, activator, &trace);

        t->nextthink = 0;
        SV_UnlinkEntity(t);
    }
}

void SP_target_give(gentity_t *ent) {
    ent->use = Use_Target_Give;
}

void Use_target_remove_powerups(gentity_t *ent, gentity_t *other, gentity_t *activator) {
    (void)ent;
    (void)other;
    if (!activator->client) {
        return;
    }

    if (activator->client->powerups[PW_REDFLAG]) {
        Team_ReturnFlag(TEAM_RED);
    } else if (activator->client->powerups[PW_BLUEFLAG]) {
        Team_ReturnFlag(TEAM_BLUE);
    }

    memset(activator->client->powerups, 0, sizeof(activator->client->powerups));
}

void SP_target_remove_powerups(gentity_t *ent) {
    ent->use = Use_target_remove_powerups;
}

void Think_Target_Delay(gentity_t *ent) {
    G_UseTargets(ent, ent->activator);
}

void Use_Target_Delay(gentity_t *ent, gentity_t *other, gentity_t *activator) {
    (void)other;
    ent->nextthink = level.time + (ent->wait + ent->random * crandom()) * 1000;
    ent->think = Think_Target_Delay;
    ent->activator = activator;
}

void SP_target_delay(gentity_t *ent) {
    if (!G_SpawnFloat("delay", "0", &ent->wait)) {
        G_SpawnFloat("wait", "1", &ent->wait);
    }

    if (!ent->wait) {
        ent->wait = 1;
    }
    ent->use = Use_Target_Delay;
}

void Use_Target_Score(gentity_t *ent, gentity_t *other, gentity_t *activator) {
    (void)other;
    AddScore(activator, ent->count);
}

void SP_target_score(gentity_t *ent) {
    if (!ent->count) {
        ent->count = 1;
    }
    ent->use = Use_Target_Score;
}

void Use_Target_Print(gentity_t *ent, gentity_t *other, gentity_t *activator) {
    (void)other;
    if (activator->client && (ent->spawnflags & 4)) {
        SV_GameSendServerCommand(activator - g_entities, va("cp \"%s\"", ent->message));
        return;
    }

    if (ent->spawnflags & 3) {
        if (ent->spawnflags & 1) {
            G_TeamCommand(TEAM_RED, va("cp \"%s\"", ent->message));
        }
        if (ent->spawnflags & 2) {
            G_TeamCommand(TEAM_BLUE, va("cp \"%s\"", ent->message));
        }
        return;
    }

    SV_GameSendServerCommand(-1, va("cp \"%s\"", ent->message));
}

void SP_target_print(gentity_t *ent) {
    ent->use = Use_Target_Print;
}

void Use_Target_Speaker(gentity_t *ent, gentity_t *other, gentity_t *activator) {
    (void)other;
    if (ent->spawnflags & 3) {
        if (ent->s.loopSound)
            ent->s.loopSound = 0;
        else
            ent->s.loopSound = ent->noise_index;
    } else {
        if (ent->spawnflags & 8) {
            G_AddEvent(activator, EV_GENERAL_SOUND, ent->noise_index);
        } else if (ent->spawnflags & 4) {
            G_AddEvent(ent, EV_GLOBAL_SOUND, ent->noise_index);
        } else {
            G_AddEvent(ent, EV_GENERAL_SOUND, ent->noise_index);
        }
    }
}

void SP_target_speaker(gentity_t *ent) {
    char buffer[MAX_QPATH];
    char *s;

    G_SpawnFloat("wait", "0", &ent->wait);
    G_SpawnFloat("random", "0", &ent->random);

    if (!G_SpawnString("noise", "NOSOUND", &s)) {
        G_Error("target_speaker without a noise key at %s", vtos(ent->s.origin));
    }

    if (s[0] == '*') {
        ent->spawnflags |= 8;
    }

    if (!strstr(s, ".adp")) {
        Com_sprintf(buffer, sizeof(buffer), "%s.adp", s);
    } else {
        Q_strncpyz(buffer, s, sizeof(buffer));
    }
    ent->noise_index = G_SoundIndex(buffer);

    ent->s.eType = ET_SPEAKER;
    ent->s.eventParm = ent->noise_index;
    ent->s.frame = ent->wait * 10;
    ent->s.clientNum = ent->random * 10;

    if (ent->spawnflags & 1) {
        ent->s.loopSound = ent->noise_index;
    }

    ent->use = Use_Target_Speaker;

    if (ent->spawnflags & 4) {
        ent->r.svFlags |= SVF_BROADCAST;
    }

    VectorCopy(ent->s.origin, ent->s.pos.trBase);

    SV_LinkEntity(ent);
}

void target_laser_think(gentity_t *self) {
    vec3_t end;
    trace_t tr;
    vec3_t point;

    if (self->enemy) {
        VectorMA(self->enemy->s.origin, 0.5, self->enemy->r.mins, point);
        VectorMA(point, 0.5, self->enemy->r.maxs, point);
        VectorSubtract(point, self->s.origin, self->movedir);
        VectorNormalize(self->movedir);
    }

    VectorMA(self->s.origin, 2048, self->movedir, end);

    SV_Trace(&tr, self->s.origin, NULL, NULL, end, self->s.number, CONTENTS_SOLID | CONTENTS_BODY | CONTENTS_CORPSE);

    if (tr.entityNum) {
        G_Damage(&g_entities[tr.entityNum], self, self->activator, self->movedir,
                    tr.endpos, self->damage, DAMAGE_NO_KNOCKBACK, MOD_TARGET_LASER);
    }

    VectorCopy(tr.endpos, self->s.origin2);

    SV_LinkEntity(self);
    self->nextthink = level.time + FRAMETIME;
}

void target_laser_on(gentity_t *self) {
    if (!self->activator)
        self->activator = self;
    target_laser_think(self);
}

void target_laser_off(gentity_t *self) {
    SV_UnlinkEntity(self);
    self->nextthink = 0;
}

void target_laser_use(gentity_t *self, gentity_t *other, gentity_t *activator) {
    (void)other;
    self->activator = activator;
    if (self->nextthink > 0)
        target_laser_off(self);
    else
        target_laser_on(self);
}

void target_laser_start(gentity_t *self) {
    gentity_t *ent;

    self->s.eType = ET_BEAM;

    if (self->target) {
        ent = G_Find(NULL, FOFS(targetname), self->target);
        if (!ent) {
            Com_DPrintf("%s at %s: %s is a bad target\n", self->classname, vtos(self->s.origin), self->target);
        }
        self->enemy = ent;
    } else {
        G_SetMovedir(self->s.angles, self->movedir);
    }

    self->use = target_laser_use;
    self->think = target_laser_think;

    if (!self->damage) {
        self->damage = 1;
    }

    if (self->spawnflags & 1)
        target_laser_on(self);
    else
        target_laser_off(self);
}

void SP_target_laser(gentity_t *self) {
    self->think = target_laser_start;
    self->nextthink = level.time + FRAMETIME;
}

void target_teleporter_use(gentity_t *self, gentity_t *other, gentity_t *activator) {
    gentity_t *dest;

    (void)other;
    if (!activator->client)
        return;
    dest = G_PickTarget(self->target);
    if (!dest) {
        Com_DPrintf("Couldn't find teleporter destination\n");
        return;
    }

    TeleportPlayer(activator, dest->s.origin, dest->s.angles);
}

void SP_target_teleporter(gentity_t *self) {
    if (!self->targetname)
        Com_DPrintf("untargeted %s at %s\n", self->classname, vtos(self->s.origin));

    self->use = target_teleporter_use;
}

void target_relay_use(gentity_t *self, gentity_t *other, gentity_t *activator) {
    (void)other;
    if ((self->spawnflags & 1) && activator->client
        && activator->client->sessionTeam != TEAM_RED) {
        return;
    }
    if ((self->spawnflags & 2) && activator->client
        && activator->client->sessionTeam != TEAM_BLUE) {
        return;
    }
    if (self->spawnflags & 4) {
        gentity_t *ent;

        ent = G_PickTarget(self->target);
        if (ent && ent->use) {
            ent->use(ent, self, activator);
        }
        return;
    }
    G_UseTargets(self, activator);
}

void SP_target_relay(gentity_t *self) {
    self->use = target_relay_use;
}

void target_kill_use(gentity_t *self, gentity_t *other, gentity_t *activator) {
    (void)self;
    (void)other;
    G_Damage(activator, NULL, NULL, NULL, NULL, 100000, DAMAGE_NO_PROTECTION, MOD_TELEFRAG);
}

void SP_target_kill(gentity_t *self) {
    self->use = target_kill_use;
}

void SP_target_position(gentity_t *self) {
    G_SetOrigin(self, self->s.origin);
}

static void target_location_linkup(gentity_t *ent) {
    int i;
    int n;

    if (level.locationLinked)
        return;

    level.locationLinked = qtrue;

    level.locationHead = NULL;

    SV_SetConfigstring(CS_LOCATIONS, "unknown");

    for (i = 0, ent = g_entities, n = 1;
         i < level.num_entities;
         i++, ent++) {
        if (ent->classname && !Q_stricmp(ent->classname, "target_location")) {
            ent->health = n;
            SV_SetConfigstring(CS_LOCATIONS + n, ent->message);
            n++;
            ent->nextTrain = level.locationHead;
            level.locationHead = ent;
        }
    }
}

void SP_target_location(gentity_t *self) {
    self->think = target_location_linkup;
    self->nextthink = level.time + 200;

    G_SetOrigin(self, self->s.origin);
}
