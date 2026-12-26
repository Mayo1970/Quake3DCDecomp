/* Entity size, BSP data and link reset from be_aas_entity.c. */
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
    vec3_t origin;
    vec3_t angles;
    vec3_t absmins;
    vec3_t absmaxs;
    int solid;
    int modelnum;
} bsp_entdata_t;

typedef struct {
    int loaded;
    int initialized;
    char unknown0[0x124 - 8];
    int maxentities;
    int unknown1;
    aas_entity_t *entities;
} aas_world_t;

extern aas_world_t aasworld;

void BotImport_Print(int type, char *fmt, ...);

void AAS_EntitySize(int entnum, vec3_t mins, vec3_t maxs)
{
    aas_entity_t *ent;

    if (!aasworld.initialized)
        return;

    if (entnum < 0 || entnum >= aasworld.maxentities) {
        BotImport_Print(4, "AAS_EntitySize: entnum %d out of range\n", entnum);
        return;
    }

    ent = &aasworld.entities[entnum];
    mins[0] = ent->i.mins[0];
    mins[1] = ent->i.mins[1];
    mins[2] = ent->i.mins[2];
    maxs[0] = ent->i.maxs[0];
    maxs[1] = ent->i.maxs[1];
    maxs[2] = ent->i.maxs[2];
}

void AAS_EntityBSPData(int entnum, bsp_entdata_t *entdata)
{
    aas_entity_t *ent;

    ent = &aasworld.entities[entnum];
    entdata->origin[0] = ent->i.origin[0];
    entdata->origin[1] = ent->i.origin[1];
    entdata->origin[2] = ent->i.origin[2];
    entdata->angles[0] = ent->i.angles[0];
    entdata->angles[1] = ent->i.angles[1];
    entdata->angles[2] = ent->i.angles[2];
    entdata->absmins[0] = ent->i.origin[0] + ent->i.mins[0];
    entdata->absmins[1] = ent->i.origin[1] + ent->i.mins[1];
    entdata->absmins[2] = ent->i.origin[2] + ent->i.mins[2];
    entdata->absmaxs[0] = ent->i.origin[0] + ent->i.maxs[0];
    entdata->absmaxs[1] = ent->i.origin[1] + ent->i.maxs[1];
    entdata->absmaxs[2] = ent->i.origin[2] + ent->i.maxs[2];
    entdata->solid = ent->i.solid;
    entdata->modelnum = ent->i.modelindex - 1;
}

void AAS_ResetEntityLinks(void)
{
    int i;

    for (i = 0; i < aasworld.maxentities; i++) {
        aasworld.entities[i].areas = 0;
        aasworld.entities[i].leaves = 0;
    }
}
