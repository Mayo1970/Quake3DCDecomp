/* Entity invalidation, nearest-entity search, best reachable area and iteration from be_aas_entity.c. */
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
    int loaded;
    int initialized;
    char unknown0[0x124 - 8];
    int maxentities;
    int unknown1;
    aas_entity_t *entities;
} aas_world_t;

extern aas_world_t aasworld;

int abs(int n);
float VectorLength(const vec3_t v);
int AAS_BestReachableLinkArea(struct aas_link_s *areas);

void AAS_InvalidateEntities(void)
{
    int i;

    for (i = 0; i < aasworld.maxentities; i++) {
        aasworld.entities[i].i.valid = 0;
        aasworld.entities[i].i.number = i;
    }
}

int AAS_NearestEntity(vec3_t origin, int modelindex)
{
    int i, bestentnum;
    float dist, bestdist;
    aas_entity_t *ent;
    vec3_t dir;

    bestentnum = 0;
    bestdist = 99999;
    for (i = 0; i < aasworld.maxentities; i++) {
        ent = &aasworld.entities[i];
        if (ent->i.modelindex != modelindex)
            continue;
        (dir[0] = ent->i.origin[0] - origin[0],
         dir[1] = ent->i.origin[1] - origin[1],
         dir[2] = ent->i.origin[2] - origin[2]);
        if (abs((int)dir[0]) < 40) {
            if (abs((int)dir[1]) < 40) {
                dist = VectorLength(dir);
                if (dist < bestdist) {
                    bestdist = dist;
                    bestentnum = i;
                }
            }
        }
    }
    return bestentnum;
}

int AAS_BestReachableEntityArea(int entnum)
{
    aas_entity_t *ent;

    ent = &aasworld.entities[entnum];
    return AAS_BestReachableLinkArea(ent->areas);
}

int AAS_NextEntity(int entnum)
{
    if (!aasworld.loaded)
        return 0;

    if (entnum < 0)
        entnum = -1;
    while (++entnum < aasworld.maxentities) {
        if (aasworld.entities[entnum].i.valid)
            return entnum;
    }
    return 0;
}
