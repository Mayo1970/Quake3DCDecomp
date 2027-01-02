/* cg_event.c; the 1.17 entity events, with four clients, sound indices and the DC cg pointer. */
#define NULL ((void *)0)
#define MAX_CLIENTS 4
#define ENTITYNUM_WORLD 1022
#define CS_SOUNDS 288
#define CS_PLAYERS 544
#define RANK_TIED_FLAG 0x4000
#define EV_EVENT_BITS 0x300
#define ET_EVENTS 12
#define PMF_FOLLOW 4096
#define STEP_TIME 200
#define MAX_STEP_CHANGE 32
#define GT_TEAM 3
#define CHAN_AUTO 0
#define CHAN_VOICE 3
#define CHAN_ITEM 4
#define CHAN_BODY 5
#define IT_WEAPON 1
#define IT_POWERUP 5
#define IT_TEAM 7
#define WP_MACHINEGUN 2
#define WP_RAILGUN 7
#define PW_QUAD 1
#define PW_BATTLESUIT 2
#define PW_REGEN 5
#define PERS_SCORE 0
#define PERS_RANK 2
#define FOOTSTEP_METAL 5
#define FOOTSTEP_SPLASH 6
#define HI_NONE 0
#define HI_TELEPORTER 1
#define HI_MEDKIT 2
#define HI_NUM_HOLDABLE 3
#define GENDER_FEMALE 1
#define GENDER_NEUTER 2
#define strcpy _builtin_strcpy
#define DEBUGNAME(x) if (cg_debugEvents->integer) { Com_DPrintf(x "\n"); }

typedef int qboolean;
typedef int sfxHandle_t;
typedef float vec_t;
typedef vec_t vec3_t[3];

enum {
    MOD_UNKNOWN, MOD_SHOTGUN, MOD_GAUNTLET, MOD_MACHINEGUN, MOD_GRENADE, MOD_GRENADE_SPLASH,
    MOD_ROCKET, MOD_ROCKET_SPLASH, MOD_PLASMA, MOD_PLASMA_SPLASH, MOD_RAILGUN, MOD_LIGHTNING,
    MOD_BFG, MOD_BFG_SPLASH, MOD_WATER, MOD_SLIME, MOD_LAVA, MOD_CRUSH, MOD_TELEFRAG,
    MOD_FALLING, MOD_SUICIDE, MOD_TARGET_LASER, MOD_TRIGGER_HURT, MOD_GRAPPLE
};

enum {
    EV_NONE, EV_FOOTSTEP, EV_FOOTSTEP_METAL, EV_FOOTSPLASH, EV_FOOTWADE, EV_SWIM,
    EV_STEP_4, EV_STEP_8, EV_STEP_12, EV_STEP_16, EV_FALL_SHORT, EV_FALL_MEDIUM, EV_FALL_FAR,
    EV_JUMP_PAD, EV_JUMP, EV_WATER_TOUCH, EV_WATER_LEAVE, EV_WATER_UNDER, EV_WATER_CLEAR,
    EV_ITEM_PICKUP, EV_GLOBAL_ITEM_PICKUP, EV_NOAMMO, EV_CHANGE_WEAPON, EV_FIRE_WEAPON,
    EV_USE_ITEM0, EV_USE_ITEM1, EV_USE_ITEM2, EV_USE_ITEM3, EV_USE_ITEM4, EV_USE_ITEM5,
    EV_USE_ITEM6, EV_USE_ITEM7, EV_USE_ITEM8, EV_USE_ITEM9, EV_USE_ITEM10, EV_USE_ITEM11,
    EV_USE_ITEM12, EV_USE_ITEM13, EV_USE_ITEM14, EV_USE_ITEM15, EV_ITEM_RESPAWN, EV_ITEM_POP,
    EV_PLAYER_TELEPORT_IN, EV_PLAYER_TELEPORT_OUT, EV_GRENADE_BOUNCE, EV_GENERAL_SOUND,
    EV_GLOBAL_SOUND, EV_BULLET_HIT_FLESH, EV_BULLET_HIT_WALL, EV_MISSILE_HIT, EV_MISSILE_MISS,
    EV_RAILTRAIL, EV_SHOTGUN, EV_BULLET, EV_PAIN, EV_DEATH1, EV_DEATH2, EV_DEATH3, EV_OBITUARY,
    EV_POWERUP_QUAD, EV_POWERUP_BATTLESUIT, EV_POWERUP_REGEN, EV_GIB_PLAYER, EV_DEBUG_LINE,
    EV_TAUNT
};

/* Indices into cg_customSoundNames, in cg_players.c. */
enum {
    SND_DEATH1, SND_DEATH2, SND_DEATH3, SND_JUMP1, SND_PAIN25, SND_PAIN50, SND_PAIN75,
    SND_PAIN100, SND_FALLING1, SND_GASP, SND_DROWN, SND_FALL1, SND_TAUNT
};

typedef struct {
    char pad0[32];
    int integer;
} cvar_t;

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
    int powerups;
    int weapon;
    int legsAnim;
    int torsoAnim;
} entityState_t;

typedef struct {
    entityState_t currentState;
    char pad0[0x1a4 - sizeof(entityState_t)];
    int previousEvent;
    char pad1[0x1b0 - 0x1a8];
    int miscTime;
    char pad2[0x214 - 0x1b4];
    int painTime;
    int painDirection;
    char pad3[0x280 - 0x21c];
    vec3_t lerpOrigin;
} centity_t;

typedef struct {
    char pad0[0x10c];
    int footsteps;
    int gender;
    char pad1[0x364 - 0x114];
} clientInfo_t;

typedef struct {
    int commandTime;
    int pm_type;
    int bobCycle;
    int pm_flags;
    char pad0[140 - 16];
    int clientNum;
    char pad1[248 - 144];
    int persistant[16];
} playerState_t;

typedef struct {
    int snapFlags;
    int ping;
    int serverTime;
    unsigned char areamask[32];
    playerState_t ps;
} snapshot_t;

typedef struct {
    char pad0[32];
    cvar_t *autoswitch;
    char pad1[12];
    snapshot_t *snap;
    char pad2[0x19c30 - 52];
    int time;
    char pad3[0x19cd8 - 0x19c34];
    int predictedClientNum;
    char pad4[0x1a0b4 - 0x19cdc];
    float stepChange;
    int stepTime;
    char pad5[0x1a0c4 - 0x1a0bc];
    float landChange;
    int landTime;
    int weaponSelect;
    char pad6[0x1a6bc - 0x1a0d0];
    int killer;
    char pad7[0x1a738 - 0x1a6c0];
    int powerupActive;
    int powerupTime;
    char pad8[0x1a760 - 0x1a740];
    int itemPickup;
    int itemPickupTime;
    int itemPickupBlendTime;
    int weaponSelectTime;
} cg_t;

typedef struct {
    int pad0;
    int gametype;
    char pad1[0x580 - 8];
    sfxHandle_t gameSounds[256];
    char pad2[0x1984 - 0x980];
    clientInfo_t clientinfo[MAX_CLIENTS];
    char pad3[0x32b4 - 0x1984 - 4 * 0x364];
    cg_t *localCg[MAX_CLIENTS];
    char pad4[0x341c - 0x32c4];
    sfxHandle_t quadSound;
    char pad5[0x3424 - 0x3420];
    sfxHandle_t selectSound;
    sfxHandle_t useNothingSound;
    char pad6[0x3430 - 0x342c];
    sfxHandle_t footsteps[7][2];
    char pad7[0x3488 - 0x3468];
    sfxHandle_t gibSound;
    char pad8[0x3498 - 0x348c];
    sfxHandle_t teleInSound;
    sfxHandle_t teleOutSound;
    sfxHandle_t noAmmoSound;
    sfxHandle_t respawnSound;
    char pad9[0x34ac - 0x34a8];
    sfxHandle_t landSound;
    char pad10[0x34b4 - 0x34b0];
    sfxHandle_t jumpPadSound;
    char pad11[0x34f4 - 0x34b8];
    sfxHandle_t watrInSound;
    sfxHandle_t watrOutSound;
    sfxHandle_t watrUnSound;
    char pad12[0x3504 - 0x3500];
    sfxHandle_t medkitSound;
} cgs_t;

typedef struct {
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

extern cg_t *g_client;
extern cgs_t cgs;
extern cvar_t *cg_debugEvents;
extern cvar_t *cg_nopredict;
extern cvar_t *cg_synchronousClients;
extern int cg_footsteps;
extern int clsDemoPlayback;
extern int numLocalViews;
extern gitem_t bg_itemlist[];
extern int bg_numItems;

char *va(char *format, ...);
void Com_sprintf(char *dest, int size, const char *fmt, ...);
void Com_Printf(const char *fmt, ...);
void Com_DPrintf(const char *fmt, ...);
void ErrorDrop(const char *fmt, ...);
char *Info_ValueForKey(const char *s, const char *key);
int rand(void);
void ByteToDir(int v, vec3_t dir);
void BG_EvaluateTrajectory(const trajectory_t *tr, int atTime, vec3_t result);
gitem_t *BG_FindItemForHoldable(int pw);
const char *CG_ConfigString(int index);
void UI2_CopyVisibleChars(const char *src, int size, int maxChars, char *dest);
void CG_CenterPrint(const char *str);
void CG_ScoresDown_f(cg_t *cg);
void CG_ScoresUp_f(cg_t *cg);
void CG_RumbleClient(int clientNum, int type);
void S_StartSound(vec3_t origin, int entityNum, int entchannel, sfxHandle_t sfx);
sfxHandle_t S_RegisterSound(const char *sample);
sfxHandle_t CG_CustomSound(int clientNum, int soundIndex);
sfxHandle_t CG_CustomSoundName(int clientNum, const char *soundName);
void CG_OutOfAmmoChange(void);
void CG_FireWeapon(centity_t *cent);
void CG_SpawnEffect(vec3_t org);
void CG_MissileHitPlayer(int weapon, vec3_t origin, vec3_t dir, int entityNum);
void CG_MissileHitWall(int weapon, int clientNum, vec3_t origin, vec3_t dir);
void CG_RailTrail(clientInfo_t *ci, vec3_t start, vec3_t end);
void CG_Bullet(vec3_t end, int sourceEntityNum, vec3_t normal, qboolean flesh, int fleshEntityNum);
void CG_ShotgunFire(entityState_t *es);
void CG_GibPlayer(vec3_t playerOrigin);
void CG_Beam(centity_t *cent);
void CG_SetEntitySoundPosition(centity_t *cent);

const char *CG_PlaceString(int rank)
{
    static char str[32];
    char *s, *t;

    if (rank & RANK_TIED_FLAG) {
        rank &= ~RANK_TIED_FLAG;
        t = "Tied for ";
    } else {
        t = "";
    }

    if (rank == 1) {
        s = "1st";
    } else if (rank == 2) {
        s = "2nd";
    } else if (rank == 3) {
        s = "3rd";
    } else if (rank == 11) {
        s = "11th";
    } else if (rank == 12) {
        s = "12th";
    } else if (rank == 13) {
        s = "13th";
    } else if (rank % 10 == 1) {
        s = va("%ist", rank);
    } else if (rank % 10 == 2) {
        s = va("%ind", rank);
    } else if (rank % 10 == 3) {
        s = va("%ird", rank);
    } else {
        s = va("%ith", rank);
    }

    Com_sprintf(str, sizeof(str), "%s%s", t, s);
    return str;
}

static void CG_Obituary(entityState_t *ent)
{
    int mod;
    int target, attacker;
    char *message;
    char *message2;
    const char *targetInfo;
    const char *attackerInfo;
    char targetName[32];
    char attackerName[32];
    int gender;
    clientInfo_t *ci;

    target = ent->otherEntityNum;
    attacker = ent->otherEntityNum2;
    mod = ent->eventParm;

    if (target < 0 || target >= MAX_CLIENTS) {
        ErrorDrop("CG_Obituary: target out of range");
    }
    ci = &cgs.clientinfo[target];

    if (attacker < 0 || attacker >= MAX_CLIENTS) {
        attacker = ENTITYNUM_WORLD;
        attackerInfo = NULL;
    } else {
        attackerInfo = CG_ConfigString(CS_PLAYERS + attacker);
    }

    targetInfo = CG_ConfigString(CS_PLAYERS + target);
    if (!targetInfo) {
        return;
    }

    if (target == g_client->snap->ps.clientNum) {
        if (attacker != target && attackerInfo) {
            g_client->killer = attacker + 1;
        } else {
            g_client->killer = 0;
        }
        CG_ScoresDown_f(g_client);
    }

    UI2_CopyVisibleChars(Info_ValueForKey(targetInfo, "n"), sizeof(targetName), 11, targetName);

    switch (mod) {
    case MOD_SUICIDE:
        message = "suicides";
        break;
    case MOD_FALLING:
        message = "cratered";
        break;
    case MOD_CRUSH:
        message = "was squished";
        break;
    case MOD_WATER:
        message = "sank like a rock";
        break;
    case MOD_SLIME:
        message = "melted";
        break;
    case MOD_LAVA:
        message = "does a back flip into the lava";
        break;
    case MOD_TARGET_LASER:
        message = "saw the light";
        break;
    case MOD_TRIGGER_HURT:
        message = "was in the wrong place";
        break;
    default:
        message = NULL;
        break;
    }

    if (attacker == target) {
        gender = ci->gender;
        switch (mod) {
        case MOD_GRENADE_SPLASH:
            if (gender == GENDER_FEMALE)
                message = "tripped on her own grenade";
            else if (gender == GENDER_NEUTER)
                message = "tripped on its own grenade";
            else
                message = "tripped on his own grenade";
            break;
        case MOD_ROCKET_SPLASH:
            if (gender == GENDER_FEMALE)
                message = "blew herself up";
            else if (gender == GENDER_NEUTER)
                message = "blew itself up";
            else
                message = "blew himself up";
            break;
        case MOD_PLASMA_SPLASH:
            if (gender == GENDER_FEMALE)
                message = "melted herself";
            else if (gender == GENDER_NEUTER)
                message = "melted itself";
            else
                message = "melted himself";
            break;
        case MOD_BFG_SPLASH:
            message = "should have used a smaller gun";
            break;
        default:
            if (gender == GENDER_FEMALE)
                message = "killed herself";
            else if (gender == GENDER_NEUTER)
                message = "killed itself";
            else
                message = "killed himself";
            break;
        }
    }

    if (message) {
        Com_Printf("%s^7 %s.\n", targetName, message);
        return;
    }

    if (attacker == g_client->snap->ps.clientNum) {
        char *s;

        if (cgs.gametype < GT_TEAM) {
            s = va("You fragged %s\n^7%s place with %i", targetName,
                   CG_PlaceString(g_client->snap->ps.persistant[PERS_RANK] + 1),
                   g_client->snap->ps.persistant[PERS_SCORE]);
        } else {
            s = va("You fragged %s", targetName);
        }
        CG_CenterPrint(s);
    }

    if (!attackerInfo) {
        attacker = ENTITYNUM_WORLD;
        strcpy(attackerName, "NONAME");
    } else {
        UI2_CopyVisibleChars(Info_ValueForKey(attackerInfo, "n"), sizeof(attackerName), 11, attackerName);
    }

    message2 = "";

    if (attacker != ENTITYNUM_WORLD) {
        switch (mod) {
        case MOD_GRAPPLE:
            message = "was caught by";
            break;
        case MOD_GAUNTLET:
            message = "was pummeled by";
            break;
        case MOD_MACHINEGUN:
            message = "was machinegunned by";
            break;
        case MOD_SHOTGUN:
            message = "was gunned down by";
            break;
        case MOD_GRENADE:
            message = "ate";
            message2 = "'s grenade";
            break;
        case MOD_GRENADE_SPLASH:
            message = "was shredded by";
            message2 = "'s shrapnel";
            break;
        case MOD_ROCKET:
            message = "ate";
            message2 = "'s rocket";
            break;
        case MOD_ROCKET_SPLASH:
            message = "almost dodged";
            message2 = "'s rocket";
            break;
        case MOD_PLASMA:
            message = "was melted by";
            message2 = "'s plasmagun";
            break;
        case MOD_PLASMA_SPLASH:
            message = "was melted by";
            message2 = "'s plasmagun";
            break;
        case MOD_RAILGUN:
            message = "was railed by";
            break;
        case MOD_LIGHTNING:
            message = "was electrocuted by";
            break;
        case MOD_BFG:
        case MOD_BFG_SPLASH:
            message = "was blasted by";
            message2 = "'s BFG";
            break;
        case MOD_TELEFRAG:
            message = "tried to invade";
            message2 = "'s personal space";
            break;
        default:
            message = "was killed by";
            break;
        }

        if (message) {
            Com_Printf("%s^7 %s %s^7%s.\n", targetName, message, attackerName, message2);
            return;
        }
    }

    Com_Printf("%s^7 died.\n", targetName);
}

static void CG_UseItem(centity_t *cent)
{
    int itemNum;
    gitem_t *item;
    entityState_t *es;

    es = &cent->currentState;

    itemNum = es->event - EV_USE_ITEM0;
    if (itemNum < 0 || itemNum > HI_NUM_HOLDABLE) {
        itemNum = 0;
    }

    if (es->number == g_client->snap->ps.clientNum) {
        if (!itemNum) {
            CG_CenterPrint("No item to use");
        } else {
            item = BG_FindItemForHoldable(itemNum);
            CG_CenterPrint(va("Use %s", item->pickup_name));
        }
    }

    switch (itemNum) {
    default:
    case HI_NONE:
        S_StartSound(NULL, es->number, CHAN_BODY, cgs.useNothingSound);
        break;

    case HI_TELEPORTER:
        break;

    case HI_MEDKIT:
        S_StartSound(NULL, es->number, CHAN_BODY, cgs.medkitSound);
        break;
    }
}

static void CG_ItemPickup(int itemNum)
{
    g_client->itemPickup = itemNum;
    g_client->itemPickupTime = g_client->time + 3000;
    g_client->itemPickupBlendTime = g_client->time;
    if (bg_itemlist[itemNum].giType == IT_WEAPON) {
        if (g_client->autoswitch->integer && bg_itemlist[itemNum].giTag != WP_MACHINEGUN) {
            g_client->weaponSelectTime = g_client->time + 1000;
            g_client->weaponSelect = bg_itemlist[itemNum].giTag;
        }
    }
    CG_RumbleClient(g_client->snap->ps.clientNum, 9);
}

void CG_PainEvent(centity_t *cent, int health)
{
    int snd;

    if (g_client->time - cent->painTime < 500) {
        return;
    }

    if (health < 25) {
        snd = SND_PAIN25;
    } else if (health < 50) {
        snd = SND_PAIN50;
    } else if (health < 75) {
        snd = SND_PAIN75;
    } else {
        snd = SND_PAIN100;
    }
    S_StartSound(NULL, cent->currentState.number, CHAN_VOICE,
                CG_CustomSound(cent->currentState.number, snd));

    cent->painTime = g_client->time;
    cent->painDirection ^= 1;
}

void CG_EntityEvent(centity_t *cent, vec3_t position)
{
    entityState_t *es;
    int event;
    vec3_t dir;
    const char *s;
    int clientNum;
    clientInfo_t *ci;

    es = &cent->currentState;
    event = es->event & ~EV_EVENT_BITS;

    if (cg_debugEvents->integer) {
        Com_DPrintf("ent:%3i  event:%3i ", es->number, event);
    }

    if (!event) {
        DEBUGNAME("ZEROEVENT");
        return;
    }

    clientNum = es->clientNum;
    if (clientNum < 0 || clientNum >= MAX_CLIENTS) {
        clientNum = 0;
    }
    ci = &cgs.clientinfo[clientNum];

    switch (event) {
    case EV_FOOTSTEP:
        DEBUGNAME("EV_FOOTSTEP");
        if (cg_footsteps) {
            S_StartSound(NULL, es->number, CHAN_BODY,
                        cgs.footsteps[ci->footsteps][rand() & 1]);
        }
        break;
    case EV_FOOTSTEP_METAL:
        DEBUGNAME("EV_FOOTSTEP_METAL");
        if (cg_footsteps) {
            S_StartSound(NULL, es->number, CHAN_BODY,
                        cgs.footsteps[FOOTSTEP_METAL][rand() & 1]);
        }
        break;
    case EV_FOOTSPLASH:
        DEBUGNAME("EV_FOOTSPLASH");
        if (cg_footsteps) {
            S_StartSound(NULL, es->number, CHAN_BODY,
                        cgs.footsteps[FOOTSTEP_SPLASH][rand() & 1]);
        }
        break;
    case EV_FOOTWADE:
        DEBUGNAME("EV_FOOTWADE");
        if (cg_footsteps) {
            S_StartSound(NULL, es->number, CHAN_BODY,
                        cgs.footsteps[FOOTSTEP_SPLASH][rand() & 1]);
        }
        break;
    case EV_SWIM:
        DEBUGNAME("EV_SWIM");
        if (cg_footsteps) {
            S_StartSound(NULL, es->number, CHAN_BODY,
                        cgs.footsteps[FOOTSTEP_SPLASH][rand() & 1]);
        }
        break;

    case EV_FALL_SHORT:
        DEBUGNAME("EV_FALL_SHORT");
        S_StartSound(NULL, es->number, CHAN_AUTO, cgs.landSound);
        if (clientNum == g_client->predictedClientNum) {
            g_client->landChange = -8;
            g_client->landTime = g_client->time;
        }
        break;
    case EV_FALL_MEDIUM:
        DEBUGNAME("EV_FALL_MEDIUM");
        if (clientNum == g_client->predictedClientNum) {
            g_client->landChange = -16;
            g_client->landTime = g_client->time;
        }
        break;
    case EV_FALL_FAR:
        DEBUGNAME("EV_FALL_FAR");
        S_StartSound(NULL, es->number, CHAN_AUTO, CG_CustomSound(es->number, SND_FALL1));
        cent->painTime = g_client->time;
        if (clientNum == g_client->predictedClientNum) {
            g_client->landChange = -24;
            g_client->landTime = g_client->time;
        }
        break;

    case EV_STEP_4:
    case EV_STEP_8:
    case EV_STEP_12:
    case EV_STEP_16:
        DEBUGNAME("EV_STEP");
    {
        float oldStep;
        int delta;
        int step;

        if (clientNum != g_client->predictedClientNum) {
            break;
        }
        if (clsDemoPlayback || (g_client->snap->ps.pm_flags & PMF_FOLLOW) ||
            cg_nopredict->integer || cg_synchronousClients->integer) {
            break;
        }
        delta = g_client->time - g_client->stepTime;
        if (delta < STEP_TIME) {
            oldStep = g_client->stepChange * (STEP_TIME - delta) / STEP_TIME;
        } else {
            oldStep = 0;
        }

        step = 4 * (event - EV_STEP_4 + 1);
        g_client->stepChange = oldStep + step;
        if (g_client->stepChange > MAX_STEP_CHANGE) {
            g_client->stepChange = MAX_STEP_CHANGE;
        }
        g_client->stepTime = g_client->time;
        break;
    }

    case EV_JUMP_PAD:
        DEBUGNAME("EV_JUMP_PAD");
        S_StartSound(cent->lerpOrigin, -1, CHAN_VOICE, cgs.jumpPadSound);
        S_StartSound(NULL, es->number, CHAN_VOICE, CG_CustomSound(es->number, SND_JUMP1));
        break;

    case EV_JUMP:
        DEBUGNAME("EV_JUMP");
        S_StartSound(NULL, es->number, CHAN_VOICE, CG_CustomSound(es->number, SND_JUMP1));
        break;
    case EV_TAUNT:
        DEBUGNAME("EV_TAUNT");
        S_StartSound(NULL, es->number, CHAN_VOICE, CG_CustomSound(es->number, SND_TAUNT));
        break;
    case EV_WATER_TOUCH:
        DEBUGNAME("EV_WATER_TOUCH");
        S_StartSound(NULL, es->number, CHAN_AUTO, cgs.watrInSound);
        break;
    case EV_WATER_LEAVE:
        DEBUGNAME("EV_WATER_LEAVE");
        S_StartSound(NULL, es->number, CHAN_AUTO, cgs.watrOutSound);
        break;
    case EV_WATER_UNDER:
        DEBUGNAME("EV_WATER_UNDER");
        S_StartSound(NULL, es->number, CHAN_AUTO, cgs.watrUnSound);
        break;
    case EV_WATER_CLEAR:
        DEBUGNAME("EV_WATER_CLEAR");
        S_StartSound(NULL, es->number, CHAN_AUTO, CG_CustomSound(es->number, SND_GASP));
        break;

    case EV_ITEM_PICKUP:
        DEBUGNAME("EV_ITEM_PICKUP");
        {
            gitem_t *item;
            int index;

            index = es->eventParm;

            if (index < 1 || index >= bg_numItems) {
                break;
            }
            item = &bg_itemlist[index];

            if (item->giType == IT_POWERUP || item->giType == IT_TEAM) {
                S_StartSound(NULL, es->number, CHAN_AUTO, S_RegisterSound("sound/items/n_health.adp"));
            } else {
                S_StartSound(NULL, es->number, CHAN_AUTO, S_RegisterSound(item->pickup_sound));
            }

            if (es->number == g_client->snap->ps.clientNum) {
                CG_ItemPickup(index);
            }
        }
        break;

    case EV_GLOBAL_ITEM_PICKUP:
        DEBUGNAME("EV_GLOBAL_ITEM_PICKUP");
        {
            gitem_t *item;
            int index;

            index = es->eventParm;

            if (index < 1 || index >= bg_numItems) {
                break;
            }
            item = &bg_itemlist[index];
            S_StartSound(NULL, g_client->snap->ps.clientNum, CHAN_AUTO, S_RegisterSound(item->pickup_sound));

            if (es->number == g_client->snap->ps.clientNum) {
                CG_ItemPickup(index);
            }
        }
        break;

    case EV_NOAMMO:
        DEBUGNAME("EV_NOAMMO");
        S_StartSound(NULL, es->number, CHAN_AUTO, cgs.noAmmoSound);
        if (es->number == g_client->snap->ps.clientNum) {
            CG_OutOfAmmoChange();
        }
        break;
    case EV_CHANGE_WEAPON:
        DEBUGNAME("EV_CHANGE_WEAPON");
        S_StartSound(NULL, es->number, CHAN_AUTO, cgs.selectSound);
        break;
    case EV_FIRE_WEAPON:
        DEBUGNAME("EV_FIRE_WEAPON");
        CG_FireWeapon(cent);
        break;

    case EV_USE_ITEM0:
        DEBUGNAME("EV_USE_ITEM0");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM1:
        DEBUGNAME("EV_USE_ITEM1");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM2:
        DEBUGNAME("EV_USE_ITEM2");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM3:
        DEBUGNAME("EV_USE_ITEM3");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM4:
        DEBUGNAME("EV_USE_ITEM4");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM5:
        DEBUGNAME("EV_USE_ITEM5");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM6:
        DEBUGNAME("EV_USE_ITEM6");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM7:
        DEBUGNAME("EV_USE_ITEM7");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM8:
        DEBUGNAME("EV_USE_ITEM8");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM9:
        DEBUGNAME("EV_USE_ITEM9");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM10:
        DEBUGNAME("EV_USE_ITEM10");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM11:
        DEBUGNAME("EV_USE_ITEM11");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM12:
        DEBUGNAME("EV_USE_ITEM12");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM13:
        DEBUGNAME("EV_USE_ITEM13");
        CG_UseItem(cent);
        break;
    case EV_USE_ITEM14:
        DEBUGNAME("EV_USE_ITEM14");
        CG_UseItem(cent);
        break;

    case EV_PLAYER_TELEPORT_IN:
        DEBUGNAME("EV_PLAYER_TELEPORT_IN");
        if (numLocalViews == 1) {
            if (clientNum == g_client->snap->ps.clientNum) {
                CG_ScoresUp_f(g_client);
            }
        } else {
            cg_t *lcg = cgs.localCg[clientNum];

            if (lcg) {
                CG_ScoresUp_f(lcg);
            }
        }
        S_StartSound(NULL, es->number, CHAN_AUTO, cgs.teleInSound);
        CG_SpawnEffect(position);
        break;

    case EV_PLAYER_TELEPORT_OUT:
        DEBUGNAME("EV_PLAYER_TELEPORT_OUT");
        S_StartSound(NULL, es->number, CHAN_AUTO, cgs.teleOutSound);
        CG_SpawnEffect(position);
        break;

    case EV_ITEM_POP:
        DEBUGNAME("EV_ITEM_POP");
        S_StartSound(NULL, es->number, CHAN_AUTO, cgs.respawnSound);
        break;
    case EV_ITEM_RESPAWN:
        DEBUGNAME("EV_ITEM_RESPAWN");
        cent->miscTime = g_client->time;
        S_StartSound(NULL, es->number, CHAN_AUTO, cgs.respawnSound);
        break;

    case EV_GRENADE_BOUNCE:
        DEBUGNAME("EV_GRENADE_BOUNCE");
        if (rand() & 1) {
            S_StartSound(NULL, es->number, CHAN_AUTO, S_RegisterSound("sound/weapons/grenade/hgrenb1a.adp"));
        } else {
            S_StartSound(NULL, es->number, CHAN_AUTO, S_RegisterSound("sound/weapons/grenade/hgrenb2a.adp"));
        }
        break;

    case EV_MISSILE_HIT:
        DEBUGNAME("EV_MISSILE_HIT");
        ByteToDir(es->eventParm, dir);
        CG_MissileHitPlayer(es->weapon, position, dir, es->otherEntityNum);
        break;

    case EV_MISSILE_MISS:
        DEBUGNAME("EV_MISSILE_MISS");
        ByteToDir(es->eventParm, dir);
        CG_MissileHitWall(es->weapon, 0, position, dir);
        break;

    case EV_RAILTRAIL:
        DEBUGNAME("EV_RAILTRAIL");
        cent->currentState.weapon = WP_RAILGUN;
        if (es->eventParm != 255) {
            ByteToDir(es->eventParm, dir);
            CG_MissileHitWall(es->weapon, es->clientNum, position, dir);
        }
        CG_RailTrail(ci, es->origin2, es->pos.trBase);
        break;

    case EV_BULLET_HIT_WALL:
        DEBUGNAME("EV_BULLET_HIT_WALL");
        ByteToDir(es->eventParm, dir);
        CG_Bullet(es->pos.trBase, es->otherEntityNum, dir, 0, ENTITYNUM_WORLD);
        break;

    case EV_BULLET_HIT_FLESH:
        DEBUGNAME("EV_BULLET_HIT_FLESH");
        CG_Bullet(es->pos.trBase, es->otherEntityNum, dir, 1, es->eventParm);
        break;

    case EV_SHOTGUN:
        DEBUGNAME("EV_SHOTGUN");
        CG_ShotgunFire(es);
        break;

    case EV_GENERAL_SOUND:
        DEBUGNAME("EV_GENERAL_SOUND");
        if (cgs.gameSounds[es->eventParm]) {
            S_StartSound(NULL, es->number, CHAN_VOICE, cgs.gameSounds[es->eventParm]);
        } else {
            s = CG_ConfigString(CS_SOUNDS + es->eventParm);
            S_StartSound(NULL, es->number, CHAN_VOICE, CG_CustomSoundName(es->number, s));
        }
        break;

    case EV_GLOBAL_SOUND:
        DEBUGNAME("EV_GLOBAL_SOUND");
        if (cgs.gameSounds[es->eventParm]) {
            S_StartSound(NULL, g_client->snap->ps.clientNum, CHAN_AUTO, cgs.gameSounds[es->eventParm]);
        } else {
            s = CG_ConfigString(CS_SOUNDS + es->eventParm);
            S_StartSound(NULL, g_client->snap->ps.clientNum, CHAN_AUTO, CG_CustomSoundName(es->number, s));
        }
        break;

    case EV_PAIN:
        DEBUGNAME("EV_PAIN");
        if (cent->currentState.number != g_client->snap->ps.clientNum) {
            CG_PainEvent(cent, es->eventParm);
        }
        break;

    case EV_DEATH1:
    case EV_DEATH2:
    case EV_DEATH3:
        DEBUGNAME("EV_DEATHx");
        S_StartSound(NULL, es->number, CHAN_VOICE, CG_CustomSound(es->number, event - EV_DEATH1));
        break;

    case EV_OBITUARY:
        DEBUGNAME("EV_OBITUARY");
        CG_Obituary(es);
        break;

    case EV_POWERUP_QUAD:
        DEBUGNAME("EV_POWERUP_QUAD");
        if (es->number == g_client->snap->ps.clientNum) {
            g_client->powerupActive = PW_QUAD;
            g_client->powerupTime = g_client->time;
        }
        S_StartSound(NULL, es->number, CHAN_ITEM, cgs.quadSound);
        break;
    case EV_POWERUP_BATTLESUIT:
        DEBUGNAME("EV_POWERUP_BATTLESUIT");
        if (es->number == g_client->snap->ps.clientNum) {
            g_client->powerupActive = PW_BATTLESUIT;
            g_client->powerupTime = g_client->time;
        }
        S_StartSound(NULL, es->number, CHAN_ITEM, S_RegisterSound("sound/items/protect3.adp"));
        break;
    case EV_POWERUP_REGEN:
        DEBUGNAME("EV_POWERUP_REGEN");
        if (es->number == g_client->snap->ps.clientNum) {
            g_client->powerupActive = PW_REGEN;
            g_client->powerupTime = g_client->time;
        }
        S_StartSound(NULL, es->number, CHAN_ITEM, S_RegisterSound("sound/items/regen.adp"));
        break;

    case EV_GIB_PLAYER:
        DEBUGNAME("EV_GIB_PLAYER");
        S_StartSound(NULL, es->number, CHAN_BODY, cgs.gibSound);
        CG_GibPlayer(cent->lerpOrigin);
        break;

    case EV_DEBUG_LINE:
        DEBUGNAME("EV_DEBUG_LINE");
        CG_Beam(cent);
        break;

    default:
        DEBUGNAME("UNKNOWN");
        ErrorDrop("Unknown event: %i", event);
        break;
    }
}

void CG_CheckEvents(centity_t *cent)
{
    if (cent->currentState.eType > ET_EVENTS) {
        if (cent->previousEvent) {
            return;
        }
        cent->previousEvent = 1;

        cent->currentState.event = cent->currentState.eType - ET_EVENTS;
    } else {
        if (cent->currentState.event == cent->previousEvent) {
            return;
        }
        cent->previousEvent = cent->currentState.event;
        if ((cent->currentState.event & ~EV_EVENT_BITS) == 0) {
            return;
        }
    }

    BG_EvaluateTrajectory(&cent->currentState.pos, g_client->snap->serverTime, cent->lerpOrigin);
    CG_SetEntitySoundPosition(cent);

    CG_EntityEvent(cent, cent->lerpOrigin);
}
