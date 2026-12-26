/* Entity queries from be_aas_entity.c; aas_entity_t is 148 bytes on the Dreamcast. */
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
    int unknown[10];
} aas_entity_t;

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

int AAS_EntityType(int entnum)
{
    if (!aasworld.initialized)
        return 0;

    if (entnum < 0 || entnum >= aasworld.maxentities) {
        BotImport_Print(4, "AAS_EntityType: entnum %d out of range\n", entnum);
        return 0;
    }
    return aasworld.entities[entnum].type;
}

int AAS_EntityModelNum(int entnum)
{
    if (!aasworld.initialized)
        return 0;

    if (entnum < 0 || entnum >= aasworld.maxentities) {
        BotImport_Print(4, "AAS_EntityModelNum: entnum %d out of range\n", entnum);
        return 0;
    }
    return aasworld.entities[entnum].modelindex;
}

int AAS_OriginOfMoverWithModelNum(int modelnum, vec3_t origin)
{
    int i;
    aas_entity_t *ent;

    for (i = 0; i < aasworld.maxentities; i++) {
        ent = &aasworld.entities[i];
        if (ent->type == 4) {
            if (ent->modelindex == modelnum) {
                origin[0] = ent->origin[0];
                origin[1] = ent->origin[1];
                origin[2] = ent->origin[2];
                return 1;
            }
        }
    }
    return 0;
}
