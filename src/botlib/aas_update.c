/* Entity update and lookups from be_aas_entity.c. The DC AAS_UpdateEntity requires a non-NULL state;
   it has no path that takes NULL to unlink the entity. */
typedef float vec3_t[3];

typedef struct {
    int valid;
    int type;
    int flags;
    float ltime;
    float update_time;
    int number;
    vec3_t origin;
    vec3_t angles;
    vec3_t old_origin;
    vec3_t lastvisorigin;
    vec3_t mins;
    vec3_t maxs;
    int groundent;
    int solid;
    int modelindex;
    int modelindex2;
    int frame;
    int event;
    int eventParm;
    int powerups;
    int weapon;
    int legsAnim;
    int torsoAnim;
} aas_entityinfo_t;

typedef struct aas_entity_s {
    aas_entityinfo_t i;
    struct aas_link_s *areas;
    struct bsp_link_s *leaves;
} aas_entity_t;

typedef struct {
    int type;
    int flags;
    vec3_t origin;
    vec3_t angles;
    vec3_t old_origin;
    vec3_t mins;
    vec3_t maxs;
    int groundent;
    int solid;
    int modelindex;
    int modelindex2;
    int frame;
    int event;
    int eventParm;
    int powerups;
    int weapon;
    int legsAnim;
    int torsoAnim;
} bot_entitystate_t;

typedef struct {
    int loaded;
    int initialized;
    int savefile;
    int bspchecksum;
    float time;
    int numframes;
    char unknown0[0x124 - 24];
    int maxentities;
    int unknown1;
    aas_entity_t *entities;
} aas_world_t;

extern aas_world_t aasworld;

void BotImport_Print(int type, char *fmt, ...);
float AAS_Time(void);
int VectorCompare(const vec3_t v1, const vec3_t v2);
void AAS_BSPModelMinsMaxsOrigin(int modelnum, vec3_t angles, vec3_t mins, vec3_t maxs, vec3_t origin);
void AAS_UnlinkFromAreas(struct aas_link_s *areas);
struct aas_link_s *AAS_LinkEntityClientBBox(vec3_t absmins, vec3_t absmaxs, int entnum, int presencetype);
void AAS_UnlinkFromBSPLeaves(struct bsp_link_s *leaves);
struct bsp_link_s *AAS_BSPLinkEntity(vec3_t absmins, vec3_t absmaxs, int entnum, int modelnum);
void *memset(void *dest, int c, unsigned long count);
void fn_8c055d78(void *dest, const void *src, int count);

int AAS_UpdateEntity(int entnum, bot_entitystate_t *state)
{
    int relink;
    aas_entity_t *ent;
    vec3_t absmins, absmaxs;

    if (!aasworld.loaded) {
        BotImport_Print(1, "AAS_UpdateEntity: not loaded\n");
        return 5;
    }

    ent = &aasworld.entities[entnum];

    ent->i.update_time = AAS_Time() - ent->i.ltime;
    ent->i.type = state->type;
    ent->i.flags = state->flags;
    ent->i.ltime = AAS_Time();
    ent->i.lastvisorigin[0] = ent->i.origin[0];
    ent->i.lastvisorigin[1] = ent->i.origin[1];
    ent->i.lastvisorigin[2] = ent->i.origin[2];
    ent->i.old_origin[0] = state->old_origin[0];
    ent->i.old_origin[1] = state->old_origin[1];
    ent->i.old_origin[2] = state->old_origin[2];
    ent->i.solid = state->solid;
    ent->i.groundent = state->groundent;
    ent->i.modelindex = state->modelindex;
    ent->i.modelindex2 = state->modelindex2;
    ent->i.frame = state->frame;
    ent->i.event = state->event;
    ent->i.eventParm = state->eventParm;
    ent->i.powerups = state->powerups;
    ent->i.weapon = state->weapon;
    ent->i.legsAnim = state->legsAnim;
    ent->i.torsoAnim = state->torsoAnim;
    ent->i.number = entnum;
    ent->i.valid = 1;
    if (aasworld.numframes == 1)
        relink = 1;
    else
        relink = 0;

    if (ent->i.solid == 3) {
        if (!VectorCompare(state->angles, ent->i.angles)) {
            ent->i.angles[0] = state->angles[0];
            ent->i.angles[1] = state->angles[1];
            ent->i.angles[2] = state->angles[2];
            relink = 1;
        }
        AAS_BSPModelMinsMaxsOrigin(ent->i.modelindex, ent->i.angles, ent->i.mins, ent->i.maxs, 0);
    } else if (ent->i.solid == 2) {
        if (!VectorCompare(state->mins, ent->i.mins) ||
            !VectorCompare(state->maxs, ent->i.maxs)) {
            ent->i.mins[0] = state->mins[0];
            ent->i.mins[1] = state->mins[1];
            ent->i.mins[2] = state->mins[2];
            ent->i.maxs[0] = state->maxs[0];
            ent->i.maxs[1] = state->maxs[1];
            ent->i.maxs[2] = state->maxs[2];
            relink = 1;
        }
    }
    if (!VectorCompare(state->origin, ent->i.origin)) {
        ent->i.origin[0] = state->origin[0];
        ent->i.origin[1] = state->origin[1];
        ent->i.origin[2] = state->origin[2];
        relink = 1;
    }
    if (relink) {
        if (entnum != 1022) {
            absmins[0] = ent->i.mins[0] + ent->i.origin[0];
            absmins[1] = ent->i.mins[1] + ent->i.origin[1];
            absmins[2] = ent->i.mins[2] + ent->i.origin[2];
            absmaxs[0] = ent->i.maxs[0] + ent->i.origin[0];
            absmaxs[1] = ent->i.maxs[1] + ent->i.origin[1];
            absmaxs[2] = ent->i.maxs[2] + ent->i.origin[2];
            AAS_UnlinkFromAreas(ent->areas);
            ent->areas = AAS_LinkEntityClientBBox(absmins, absmaxs, entnum, 2);
            AAS_UnlinkFromBSPLeaves(ent->leaves);
            ent->leaves = AAS_BSPLinkEntity(absmins, absmaxs, entnum, 0);
        }
    }
    return 0;
}

void AAS_EntityInfo(int entnum, aas_entityinfo_t *info)
{
    if (!aasworld.initialized) {
        BotImport_Print(4, "AAS_EntityInfo: aasworld not initialized\n");
        memset(info, 0, sizeof(aas_entityinfo_t));
        return;
    }

    if (entnum < 0 || entnum >= aasworld.maxentities) {
        BotImport_Print(4, "AAS_EntityInfo: entnum %d out of range\n", entnum);
        memset(info, 0, sizeof(aas_entityinfo_t));
        return;
    }

    fn_8c055d78(info, &aasworld.entities[entnum].i, sizeof(aas_entityinfo_t));
}

void AAS_EntityOrigin(int entnum, vec3_t origin)
{
    if (entnum < 0 || entnum >= aasworld.maxentities) {
        BotImport_Print(4, "AAS_EntityOrigin: entnum %d out of range\n", entnum);
        origin[0] = origin[1] = origin[2] = 0;
        return;
    }

    (origin[0] = aasworld.entities[entnum].i.origin[0],
     origin[1] = aasworld.entities[entnum].i.origin[1],
     origin[2] = aasworld.entities[entnum].i.origin[2]);
}

int AAS_EntityModelindex(int entnum)
{
    if (entnum < 0 || entnum >= aasworld.maxentities) {
        BotImport_Print(4, "AAS_EntityModelindex: entnum %d out of range\n", entnum);
        return 0;
    }
    return aasworld.entities[entnum].i.modelindex;
}
