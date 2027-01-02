/* g_combat.c; the DC build has one death event and no kill log. In an obituary, a killer
   outside the four client slots becomes the world. */
#define NULL ((void *)0)
#define MAX_CLIENTS 4
#define MAX_GENTITIES 1024
#define ENTITYNUM_NONE 1023
#define ENTITYNUM_WORLD 1022
#define MASK_SOLID 1
#define CONTENTS_CORPSE 0x4000000
#define CONTENTS_NODROP 0x80000000
#define SVF_BROADCAST 0x00000020
#define EF_AWARD_EXCELLENT 0x00000008
#define EF_AWARD_GAUNTLET 0x00000040
#define EF_AWARD_IMPRESSIVE 0x00008000
#define FL_GODMODE 0x00000010
#define FL_NO_KNOCKBACK 0x00000800
#define PMF_TIME_KNOCKBACK 64
#define PM_DEAD 3
#define CON_CONNECTED 2
#define TEAM_SPECTATOR 3
#define GT_TEAM 3
#define ET_MOVER 4
#define ET_INVISIBLE 10
#define STAT_WEAPONS 2
#define WP_NONE 0
#define WP_MACHINEGUN 2
#define WP_GRAPPLING_HOOK 10
#define WEAPON_DROPPING 2
#define PW_BATTLESUIT 2
#define PW_NUM_POWERUPS 10
#define STAT_ARMOR 3
#define STAT_DEAD_YAW 4
#define STAT_MAX_HEALTH 6
#define STAT_HEALTH 0
#define PERS_SCORE 0
#define PERS_HITS 1
#define PERS_TEAM 3
#define PERS_REWARD_COUNT 5
#define PERS_REWARD 6
#define PERS_ATTACKER 7
#define PERS_KILLED 8
#define PERS_EXCELLENT_COUNT 10
#define PERS_GAUNTLET_FRAG_COUNT 11
#define REWARD_EXCELLENT 2
#define REWARD_GAUNTLET 4
#define REWARD_SPRITE_TIME 2000
#define CARNAGE_REWARD_TIME 3000
#define MOD_GAUNTLET 2
#define DAMAGE_RADIUS 0x00000001
#define DAMAGE_NO_ARMOR 0x00000002
#define DAMAGE_NO_KNOCKBACK 0x00000008
#define DAMAGE_NO_PROTECTION 0x00000020
#define EV_DEATH1 56
#define EV_OBITUARY 58
#define EV_POWERUP_BATTLESUIT 60
#define EV_GIB_PLAYER 62
#define GIB_HEALTH -40
#define ARMOR_PROTECTION 0.66
#define ANIM_TOGGLEBIT 128
#define BOTH_DEATH1 0
#define BOTH_DEATH2 2
#define BOTH_DEATH3 4
#define YAW 1
#define PITCH 0
#define ROLL 2
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}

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
    int groundEntityNum;
    int legsTimer;
    int legsAnim;
    int torsoTimer;
    int torsoAnim;
    int movementDir;
    vec3_t grapplePoint;
    int eFlags;
    char pad1[0x94 - 108];
    int weaponstate;
    vec3_t viewangles;
    char pad2[0xb8 - 0xa4];
    int stats[16];
    int persistant[16];
    int powerups[16];
    int ammo[16];
} playerState_t;

typedef struct {
    int serverTime;
    unsigned char buttons;
    unsigned char weapon;
    char pad1[2];
} usercmd_t;

typedef struct {
    int connected;
    usercmd_t cmd;
} clientPersistant_t;

typedef struct {
    int sessionTeam;
    int spectatorTime;
    int spectatorState;
    int spectatorClient;
} clientSession_t;

typedef struct {
    playerState_t ps;
    char pad1[0x1bc - sizeof(playerState_t)];
    clientPersistant_t pers;
    char pad2[0x244 - 0x1c8];
    clientSession_t sess;
    char pad3[0x260 - 0x254];
    qboolean noclip;
    char pad4[0x274 - 0x264];
    int damage_armor;
    int damage_blood;
    int damage_knockback;
    vec3_t damage_from;
    qboolean damage_fromWorld;
    char pad5[0x294 - 0x290];
    int lasthurt_client;
    int lasthurt_mod;
    int respawnTime;
    char pad6[0x2a8 - 0x2a0];
    int rewardTime;
    char pad7[0x2b0 - 0x2ac];
    int lastKillTime;
    char pad8[0x2b8 - 0x2b4];
    struct gentity_s *hook;
    char pad9[0x2c0 - 0x2bc];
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
    gclient_t *clients;
    char pad1[0x10 - 4];
    int warmupTime;
    char pad2[0x18 - 0x14];
    int maxclients;
    char pad3[0x20 - 0x1c];
    int time;
    int previousTime;
    char pad4[0x2c - 0x28];
    int teamScores[4];
    char pad5[0xe90 - 0x3c];
    qboolean intermissionQueued;
    int intermissiontime;
} level_locals_t;

extern level_locals_t level;
extern gentity_t g_entities[];
extern vec3_t vec3_origin;
extern cvar_t *g_gametype;
extern cvar_t *g_friendlyFire;
extern cvar_t *g_knockback;
extern cvar_t *g_debugDamage;
extern cvar_t *g_blood;

void *memset(void *dest, int c, unsigned long count);
double ceil(double x);
void Com_DPrintf(const char *fmt, ...);
void SV_LinkEntity(gentity_t *ent);
int SV_AreaEntities(const vec3_t mins, const vec3_t maxs, int *list, int maxcount);
void SV_Trace(trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentmask);
int SV_PointContents(const vec3_t point, int passEntityNum);
void Weapon_HookFree(gentity_t *ent);
vec_t VectorNormalize(vec3_t v);
vec_t VectorLength(const vec3_t v);
float vectoyaw(const vec3_t vec);
gitem_t *BG_FindItemForWeapon(int weapon);
gitem_t *BG_FindItemForPowerup(int pw);
gentity_t *Drop_Item(gentity_t *ent, gitem_t *item, float angle);
qboolean OnSameTeam(gentity_t *ent1, gentity_t *ent2);
void Team_FragBonuses(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker);
void Team_CheckHurtCarrier(gentity_t *targ, gentity_t *attacker);
void Cmd_Score_f(gentity_t *ent);
void CalculateRanks(void);
qboolean LogAccuracyHit(gentity_t *target, gentity_t *attacker);
gentity_t *G_TempEntity(vec3_t origin, int event);
void G_AddEvent(gentity_t *ent, int event, int eventParm);

void AddScore(gentity_t *ent, int score) {
    if (!ent->client) {
        return;
    }
    if (level.warmupTime) {
        return;
    }
    ent->client->ps.persistant[PERS_SCORE] += score;
    if (g_gametype->integer == GT_TEAM)
        level.teamScores[ent->client->ps.persistant[PERS_TEAM]] += score;
    CalculateRanks();
}

void TossClientItems(gentity_t *self) {
    gitem_t *item;
    int weapon;
    float angle;
    int i;
    gentity_t *drop;

    weapon = self->s.weapon;

    if (weapon == WP_MACHINEGUN || weapon == WP_GRAPPLING_HOOK) {
        if (self->client->ps.weaponstate == WEAPON_DROPPING) {
            weapon = self->client->pers.cmd.weapon;
        }
        if (!(self->client->ps.stats[STAT_WEAPONS] & (1 << weapon))) {
            weapon = WP_NONE;
        }
    }

    if (weapon > WP_MACHINEGUN && weapon != WP_GRAPPLING_HOOK &&
        self->client->ps.ammo[weapon]) {
        item = BG_FindItemForWeapon(weapon);

        Drop_Item(self, item, 0);
    }

    if (g_gametype->integer != GT_TEAM) {
        angle = 45;
        for (i = 1; i < PW_NUM_POWERUPS; i++) {
            if (self->client->ps.powerups[i] > level.time) {
                item = BG_FindItemForPowerup(i);
                if (!item) {
                    continue;
                }
                drop = Drop_Item(self, item, angle);
                drop->count = (self->client->ps.powerups[i] - level.time) / 1000;
                if (drop->count < 1) {
                    drop->count = 1;
                }
                angle += 45;
            }
        }
    }
}

void LookAtKiller(gentity_t *self, gentity_t *inflictor, gentity_t *attacker) {
    vec3_t dir;
    vec3_t angles;

    if (attacker && attacker != self) {
        VectorSubtract(attacker->s.pos.trBase, self->s.pos.trBase, dir);
    } else if (inflictor && inflictor != self) {
        VectorSubtract(inflictor->s.pos.trBase, self->s.pos.trBase, dir);
    } else {
        self->client->ps.stats[STAT_DEAD_YAW] = self->s.angles[YAW];
        return;
    }

    self->client->ps.stats[STAT_DEAD_YAW] = vectoyaw(dir);

    angles[YAW] = vectoyaw(dir);
    angles[PITCH] = 0;
    angles[ROLL] = 0;
    (void)angles;
}

void GibEntity(gentity_t *self, int killer) {
    G_AddEvent(self, EV_GIB_PLAYER, killer);
    self->takedamage = qfalse;
    self->s.eType = ET_INVISIBLE;
    self->r.contents = 0;
}

void body_die(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath) {
    (void)inflictor;
    (void)attacker;
    (void)damage;
    (void)meansOfDeath;
    if (self->health > GIB_HEALTH) {
        return;
    }
    if (!g_blood->integer) {
        self->health = GIB_HEALTH + 1;
        return;
    }

    GibEntity(self, 0);
}

void player_die(gentity_t *self, gentity_t *inflictor, gentity_t *attacker, int damage, int meansOfDeath) {
    gentity_t *ent;
    int anim;
    int contents;
    int killer;
    int i;

    (void)damage;
    if (self->client->ps.pm_type == PM_DEAD) {
        return;
    }

    if (level.intermissiontime) {
        return;
    }

    if (self->client && self->client->hook) {
        Weapon_HookFree(self->client->hook);
    }

    self->client->ps.pm_type = PM_DEAD;

    if (attacker) {
        killer = attacker->s.number;
    } else {
        killer = ENTITYNUM_WORLD;
    }

    if (killer < 0 || killer >= MAX_CLIENTS) {
        killer = ENTITYNUM_WORLD;
    }

    ent = G_TempEntity(self->r.currentOrigin, EV_OBITUARY);
    ent->s.eventParm = meansOfDeath;
    ent->s.otherEntityNum = self->s.number;
    ent->s.otherEntityNum2 = killer;
    ent->r.svFlags = SVF_BROADCAST;

    self->enemy = attacker;

    self->client->ps.persistant[PERS_KILLED]++;

    if (attacker && attacker->client) {
        if (attacker == self || OnSameTeam(self, attacker)) {
            AddScore(attacker, -1);
        } else {
            AddScore(attacker, 1);

            if (meansOfDeath == MOD_GAUNTLET) {
                attacker->client->ps.persistant[PERS_GAUNTLET_FRAG_COUNT]++;
                attacker->client->ps.persistant[PERS_REWARD] = REWARD_GAUNTLET;
                attacker->client->ps.persistant[PERS_REWARD_COUNT]++;

                attacker->client->ps.eFlags &= ~(EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET);
                attacker->client->ps.eFlags |= EF_AWARD_GAUNTLET;
                attacker->client->rewardTime = level.time + REWARD_SPRITE_TIME;

                self->client->ps.persistant[PERS_REWARD] = REWARD_GAUNTLET;
                self->client->ps.persistant[PERS_REWARD_COUNT]++;
            }

            if (level.time - attacker->client->lastKillTime < CARNAGE_REWARD_TIME) {
                attacker->client->ps.persistant[PERS_REWARD_COUNT]++;
                attacker->client->ps.persistant[PERS_REWARD] = REWARD_EXCELLENT;
                attacker->client->ps.persistant[PERS_EXCELLENT_COUNT]++;

                attacker->client->ps.eFlags &= ~(EF_AWARD_IMPRESSIVE | EF_AWARD_EXCELLENT | EF_AWARD_GAUNTLET);
                attacker->client->ps.eFlags |= EF_AWARD_EXCELLENT;
                attacker->client->rewardTime = level.time + REWARD_SPRITE_TIME;
            }
            attacker->client->lastKillTime = level.time;
        }
    } else {
        AddScore(self, -1);
    }

    Team_FragBonuses(self, inflictor, attacker);

    contents = SV_PointContents(self->r.currentOrigin, -1);
    if (!(contents & CONTENTS_NODROP)) {
        TossClientItems(self);
    }

    Cmd_Score_f(self);
    for (i = 0; i < level.maxclients; i++) {
        gclient_t *client;

        client = &level.clients[i];
        if (client->pers.connected != CON_CONNECTED) {
            continue;
        }
        if (client->sess.sessionTeam != TEAM_SPECTATOR) {
            continue;
        }
        if (client->sess.spectatorClient == self->s.number) {
            Cmd_Score_f(g_entities + i);
        }
    }

    self->takedamage = qtrue;

    self->s.weapon = WP_NONE;
    self->s.powerups = 0;
    self->r.contents = CONTENTS_CORPSE;

    self->s.angles[0] = 0;
    self->s.angles[2] = 0;
    LookAtKiller(self, inflictor, attacker);

    VectorCopy(self->s.angles, self->client->ps.viewangles);

    self->s.loopSound = 0;

    self->r.maxs[2] = -8;

    self->client->respawnTime = level.time + 1700;

    memset(self->client->ps.powerups, 0, sizeof(self->client->ps.powerups));

    if (self->health <= GIB_HEALTH && !(contents & CONTENTS_NODROP) && g_blood->integer) {
        GibEntity(self, killer);
    } else {
        static int i;

        switch (i) {
        case 0:
            anim = BOTH_DEATH1;
            break;
        case 1:
            anim = BOTH_DEATH2;
            break;
        case 2:
        default:
            anim = BOTH_DEATH3;
            break;
        }

        if (self->health <= GIB_HEALTH) {
            self->health = GIB_HEALTH + 1;
        }

        self->client->ps.legsAnim =
            ((self->client->ps.legsAnim & ANIM_TOGGLEBIT) ^ ANIM_TOGGLEBIT) | anim;
        self->client->ps.torsoAnim =
            ((self->client->ps.torsoAnim & ANIM_TOGGLEBIT) ^ ANIM_TOGGLEBIT) | anim;

        G_AddEvent(self, EV_DEATH1, killer);

        self->die = body_die;

        i = (i + 1) % 3;
    }

    SV_LinkEntity(self);
}

int CheckArmor(gentity_t *ent, int damage, int dflags) {
    gclient_t *client;
    int save;
    int count;

    if (!damage)
        return 0;

    client = ent->client;

    if (!client)
        return 0;

    if (dflags & DAMAGE_NO_ARMOR)
        return 0;

    count = client->ps.stats[STAT_ARMOR];
    save = ceil(damage * ARMOR_PROTECTION);
    if (save >= count)
        save = count;

    if (!save)
        return 0;

    client->ps.stats[STAT_ARMOR] -= save;

    return save;
}

void G_Damage(gentity_t *targ, gentity_t *inflictor, gentity_t *attacker,
              vec3_t dir, vec3_t point, int damage, int dflags, int mod) {
    gclient_t *client;
    int take;
    int save;
    int asave;
    int knockback;

    (void)point;
    if (!targ->takedamage) {
        return;
    }

    if (level.intermissionQueued) {
        return;
    }

    if (!inflictor) {
        inflictor = &g_entities[ENTITYNUM_WORLD];
    }
    if (!attacker) {
        attacker = &g_entities[ENTITYNUM_WORLD];
    }

    if (targ->s.eType == ET_MOVER) {
        if (targ->use && targ->moverState == MOVER_POS1) {
            targ->use(targ, inflictor, attacker);
        }
        return;
    }

    if (attacker->client && attacker != targ) {
        damage = damage * attacker->client->ps.stats[STAT_MAX_HEALTH] / 100;
    }

    client = targ->client;

    if (client) {
        if (client->noclip) {
            return;
        }
    }

    if (!dir) {
        dflags |= DAMAGE_NO_KNOCKBACK;
    } else {
        VectorNormalize(dir);
    }

    knockback = damage;
    if (knockback > 200) {
        knockback = 200;
    }
    if (targ->flags & FL_NO_KNOCKBACK) {
        knockback = 0;
    }
    if (dflags & DAMAGE_NO_KNOCKBACK) {
        knockback = 0;
    }

    if (knockback && targ->client) {
        vec3_t kvel;
        float mass;

        mass = 200;

        VectorScale(dir, g_knockback->value * (float)knockback / mass, kvel);
        VectorAdd(targ->client->ps.velocity, kvel, targ->client->ps.velocity);

        if (!targ->client->ps.pm_time) {
            int t;

            t = knockback * 2;
            if (t < 50) {
                t = 50;
            }
            if (t > 200) {
                t = 200;
            }
            targ->client->ps.pm_time = t;
            targ->client->ps.pm_flags |= PMF_TIME_KNOCKBACK;
        }
    }

    if (!(dflags & DAMAGE_NO_PROTECTION)) {
        if (targ != attacker && OnSameTeam(targ, attacker)) {
            if (!g_friendlyFire->integer) {
                return;
            }
        }

        if (targ->flags & FL_GODMODE) {
            return;
        }
    }

    if (client && client->ps.powerups[PW_BATTLESUIT]) {
        G_AddEvent(targ, EV_POWERUP_BATTLESUIT, 0);
        if (dflags & DAMAGE_RADIUS) {
            return;
        }
        damage *= 0.5;
    }

    if (attacker->client && targ != attacker && targ->health > 0) {
        if (OnSameTeam(targ, attacker)) {
            attacker->client->ps.persistant[PERS_HITS] -= damage;
        } else {
            attacker->client->ps.persistant[PERS_HITS] += damage;
        }
    }

    if (targ == attacker) {
        damage *= 0.5;
    }

    if (damage < 1) {
        damage = 1;
    }
    take = damage;
    save = 0;

    asave = CheckArmor(targ, take, dflags);
    take -= asave;

    if (g_debugDamage->integer) {
        Com_DPrintf("client:%i health:%i damage:%i armor:%i\n", targ->s.number,
                    targ->health, take, asave);
    }

    if (client) {
        if (attacker) {
            client->ps.persistant[PERS_ATTACKER] = attacker->s.number;
        } else {
            client->ps.persistant[PERS_ATTACKER] = ENTITYNUM_WORLD;
        }
        client->damage_armor += asave;
        client->damage_blood += take;
        client->damage_knockback += knockback;
        if (dir) {
            VectorCopy(dir, client->damage_from);
            client->damage_fromWorld = qfalse;
        } else {
            VectorCopy(targ->r.currentOrigin, client->damage_from);
            client->damage_fromWorld = qtrue;
        }
    }

    Team_CheckHurtCarrier(targ, attacker);

    if (targ->client) {
        targ->client->lasthurt_client = attacker->s.number;
        targ->client->lasthurt_mod = mod;
    }

    if (take) {
        targ->health = targ->health - take;
        if (targ->client) {
            targ->client->ps.stats[STAT_HEALTH] = targ->health;
        }

        if (targ->health <= 0) {
            if (client)
                targ->flags |= FL_NO_KNOCKBACK;

            if (targ->health < -999)
                targ->health = -999;

            targ->enemy = attacker;
            targ->die(targ, inflictor, attacker, take, mod);
            return;
        } else if (targ->pain) {
            targ->pain(targ, attacker, take);
        }
    }
    (void)save;
}

qboolean CanDamage(gentity_t *targ, vec3_t origin) {
    vec3_t dest;
    trace_t tr;
    vec3_t midpoint;

    VectorAdd(targ->r.absmin, targ->r.absmax, midpoint);
    VectorScale(midpoint, 0.5, midpoint);

    VectorCopy(midpoint, dest);
    SV_Trace(&tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
    if (tr.fraction == 1.0)
        return qtrue;

    VectorCopy(midpoint, dest);
    dest[0] += 15.0;
    dest[1] += 15.0;
    SV_Trace(&tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
    if (tr.fraction == 1.0)
        return qtrue;

    VectorCopy(midpoint, dest);
    dest[0] += 15.0;
    dest[1] -= 15.0;
    SV_Trace(&tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
    if (tr.fraction == 1.0)
        return qtrue;

    VectorCopy(midpoint, dest);
    dest[0] -= 15.0;
    dest[1] += 15.0;
    SV_Trace(&tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
    if (tr.fraction == 1.0)
        return qtrue;

    VectorCopy(midpoint, dest);
    dest[0] -= 15.0;
    dest[1] -= 15.0;
    SV_Trace(&tr, origin, vec3_origin, vec3_origin, dest, ENTITYNUM_NONE, MASK_SOLID);
    if (tr.fraction == 1.0)
        return qtrue;

    return qfalse;
}

qboolean G_RadiusDamage(vec3_t origin, gentity_t *attacker, float damage, float radius,
                        gentity_t *ignore, int mod) {
    float points, dist;
    gentity_t *ent;
    int entityList[MAX_GENTITIES];
    int numListedEntities;
    vec3_t mins, maxs;
    vec3_t v;
    vec3_t dir;
    int i, e;
    qboolean hitClient = qfalse;

    if (radius < 1) {
        radius = 1;
    }

    for (i = 0; i < 3; i++) {
        mins[i] = origin[i] - radius;
        maxs[i] = origin[i] + radius;
    }

    numListedEntities = SV_AreaEntities(mins, maxs, entityList, MAX_GENTITIES);

    for (e = 0; e < numListedEntities; e++) {
        ent = &g_entities[entityList[e]];

        if (ent == ignore)
            continue;
        if (!ent->takedamage)
            continue;

        for (i = 0; i < 3; i++) {
            if (origin[i] < ent->r.absmin[i]) {
                v[i] = ent->r.absmin[i] - origin[i];
            } else if (origin[i] > ent->r.absmax[i]) {
                v[i] = origin[i] - ent->r.absmax[i];
            } else {
                v[i] = 0;
            }
        }

        dist = VectorLength(v);
        if (dist >= radius) {
            continue;
        }

        points = damage * (1.0 - dist / radius);

        if (CanDamage(ent, origin)) {
            if (LogAccuracyHit(ent, attacker)) {
                hitClient = qtrue;
            }
            VectorSubtract(ent->r.currentOrigin, origin, dir);
            dir[2] += 24;
            G_Damage(ent, NULL, attacker, dir, origin, (int)points, DAMAGE_RADIUS, mod);
        }
    }

    return hitClient;
}
