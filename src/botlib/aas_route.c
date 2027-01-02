/* be_aas_route.c from AAS_ClusterAreaNum on. The DC build is an older routing version without the limit of 128
   reachabilities per area. */
typedef struct { int contents; int areaflags; int presencetype; int cluster; int clusterareanum; int numreachableareas; int firstreachablearea; } aas_areasettings_t;
typedef struct { int areanum; int frontcluster; int backcluster; int clusterareanum[2]; } aas_portal_t;
typedef float vec3_t[3];
typedef struct { int areanum; int facenum; int edgenum; vec3_t start; vec3_t end; int traveltype; unsigned short traveltime; } aas_reachability_t;
typedef struct { int areanum; int numfaces; int firstface; vec3_t mins; vec3_t maxs; vec3_t center; } aas_area_t;
typedef struct { int numareas; int numreachabilityareas; int numportals; int firstportal; } aas_cluster_t;
typedef struct aas_routingupdate_s { int cluster; int areanum; vec3_t start; unsigned short tmptraveltime; unsigned short *areatraveltimes; int inlist; struct aas_routingupdate_s *next, *prev; } aas_routingupdate_t;
typedef struct aas_routingcache_s {
    float time;
    int size;
    int cluster;
    int areanum;
    vec3_t origin;
    float starttraveltime;
    int travelflags;
    struct aas_routingcache_s *prev, *next;
    unsigned char *reachabilities;
    unsigned short traveltimes[1];
} aas_routingcache_t;
typedef struct aas_reversedlink_s { int linknum; int areanum; struct aas_reversedlink_s *next; } aas_reversedlink_t;
typedef struct { int numlinks; aas_reversedlink_t *first; } aas_reversedreachability_t;
typedef struct {
    int loaded;
    int initialized;
    char unknown0[0xd4 - 8];
    int numareas;
    aas_area_t *areas;
    int numareasettings;
    aas_areasettings_t *areasettings;
    int reachabilitysize;
    aas_reachability_t *reachability;
    int numnodes;
    void *nodes;
    int numportals;
    aas_portal_t *portals;
    int portalindexsize;
    int *portalindex;
    int numclusters;
    aas_cluster_t *clusters;
    char unknown2[0x1134 - 0x10c];
    int travelflagfortype[32];
    struct aas_routingupdate_s *areaupdate;
    struct aas_routingupdate_s *portalupdate;
    int frameroutingupdates;
    aas_reversedreachability_t *reversedreachability;
    unsigned short ***areatraveltimes;
    struct aas_routingcache_s ***clusterareacache;
    struct aas_routingcache_s **portalcache;
} aas_world_t;

extern aas_world_t aasworld;

float AAS_Time(void);
void FreeMemory(void *ptr);
void *GetClearedMemory(unsigned long size);
float VectorLength(const vec3_t v);
int AAS_AreaCrouch(int areanum);
int AAS_AreaSwim(int areanum);
int Sys_Milliseconds(void);
void BotLib_FreeRouteMemory(void *ptr);
void *BotLib_GetRouteMemory(unsigned long size);

extern int *portalmaxtraveltimes;
extern int bot_developer;
typedef struct { int startsolid; float fraction; vec3_t endpos; int ent; int lastarea; int area; int planenum; } aas_trace_t;
void *memset(void *dest, int c, unsigned long count);
void Com_Memcpy(void *dest, const void *src, unsigned long count);
int rand(void);
int AAS_PointAreaNum(vec3_t point);
aas_trace_t AAS_TraceClientBBox(vec3_t start, vec3_t end, int presencetype, int passent);
float AAS_AreaGroundFaceArea(int areanum);
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
void BotImport_Print(int type, char *fmt, ...);
int AAS_AreaReachability(int areanum);
int AAS_AreaDoNotEnter(int areanum);
int AAS_AreaTravelTimeToGoalArea(int areanum, vec3_t origin, int goalareanum, int travelflags);

int AAS_ClusterAreaNum(int cluster, int areanum)
{
    int side, areacluster;

    areacluster = aasworld.areasettings[areanum].cluster;
    if (areacluster > 0)
        return aasworld.areasettings[areanum].clusterareanum;
    else {
        side = aasworld.portals[-areacluster].frontcluster != cluster;
        return aasworld.portals[-areacluster].clusterareanum[side];
    }
}

void AAS_InitTravelFlagFromType(void)
{
    int i;

    for (i = 0; i < 32; i++)
        aasworld.travelflagfortype[i] = 1;
    aasworld.travelflagfortype[1] = 0x00000001;
    aasworld.travelflagfortype[2] = 0x00000002;
    aasworld.travelflagfortype[3] = 0x00000004;
    aasworld.travelflagfortype[4] = 0x00000008;
    aasworld.travelflagfortype[5] = 0x00000010;
    aasworld.travelflagfortype[6] = 0x00000020;
    aasworld.travelflagfortype[7] = 0x00000080;
    aasworld.travelflagfortype[8] = 0x00000100;
    aasworld.travelflagfortype[9] = 0x00000200;
    aasworld.travelflagfortype[10] = 0x00000400;
    aasworld.travelflagfortype[11] = 0x00000800;
    aasworld.travelflagfortype[12] = 0x00001000;
    aasworld.travelflagfortype[13] = 0x00002000;
    aasworld.travelflagfortype[14] = 0x00004000;
    aasworld.travelflagfortype[15] = 0x00008000;
    aasworld.travelflagfortype[16] = 0x00010000;
    aasworld.travelflagfortype[17] = 0x00020000;
    aasworld.travelflagfortype[18] = 0x00040000;
    aasworld.travelflagfortype[19] = 0x01000000;
}

int AAS_TravelFlagForType(int traveltype)
{
    if (traveltype < 0 || traveltype >= 32)
        return 1;
    return aasworld.travelflagfortype[traveltype];
}

float AAS_RoutingTime(void)
{
    return AAS_Time();
}

void AAS_CreateReversedReachability(void)
{
    int i, n;
    aas_reversedlink_t *revlink;
    aas_reachability_t *reach;
    aas_areasettings_t *settings;
    char *ptr;

    if (aasworld.reversedreachability)
        FreeMemory(aasworld.reversedreachability);
    ptr = (char *)GetClearedMemory(aasworld.numareas * sizeof(aas_reversedreachability_t) +
                              aasworld.reachabilitysize * sizeof(aas_reversedlink_t));
    aasworld.reversedreachability = (aas_reversedreachability_t *)ptr;
    ptr += aasworld.numareas * sizeof(aas_reversedreachability_t);
    for (i = 1; i < aasworld.numareas; i++) {
        settings = &aasworld.areasettings[i];
        for (n = 0; n < settings->numreachableareas; n++) {
            reach = &aasworld.reachability[settings->firstreachablearea + n];
            revlink = (aas_reversedlink_t *)ptr;
            ptr += sizeof(aas_reversedlink_t);
            revlink->areanum = i;
            revlink->linknum = settings->firstreachablearea + n;
            revlink->next = aasworld.reversedreachability[reach->areanum].first;
            aasworld.reversedreachability[reach->areanum].first = revlink;
            aasworld.reversedreachability[reach->areanum].numlinks++;
        }
    }
}

unsigned short AAS_AreaTravelTime(int areanum, vec3_t start, vec3_t end)
{
    int intdist;
    float dist;
    vec3_t dir;

    dir[0] = start[0] - end[0];
    dir[1] = start[1] - end[1];
    dir[2] = start[2] - end[2];
    dist = VectorLength(dir);
    if (AAS_AreaCrouch(areanum))
        dist *= 1.3f;
    else if (AAS_AreaSwim(areanum))
        dist *= 1;
    else
        dist *= 0.33f;
    intdist = (int)dist;
    if (intdist <= 0)
        intdist = 1;
    return intdist;
}

void AAS_CalculateAreaTravelTimes(void)
{
    int i, l, n, size;
    char *ptr;
    vec3_t end;
    aas_reversedreachability_t *revreach;
    aas_reversedlink_t *revlink;
    aas_reachability_t *reach;
    aas_areasettings_t *settings;
    int starttime;

    starttime = Sys_Milliseconds();
    (void)starttime;
    if (aasworld.areatraveltimes)
        FreeMemory(aasworld.areatraveltimes);
    size = aasworld.numareas * sizeof(unsigned short **);
    for (i = 0; i < aasworld.numareas; i++) {
        revreach = &aasworld.reversedreachability[i];
        settings = &aasworld.areasettings[i];
        size += settings->numreachableareas * sizeof(unsigned short *);
        for (l = 0; l < settings->numreachableareas; l++) {
            size += revreach->numlinks * sizeof(unsigned short);
            size = (size + 3) & ~3;
        }
    }
    ptr = (char *)GetClearedMemory(size);
    aasworld.areatraveltimes = (unsigned short ***)ptr;
    ptr += aasworld.numareas * sizeof(unsigned short **);
    for (i = 0; i < aasworld.numareas; i++) {
        revreach = &aasworld.reversedreachability[i];
        settings = &aasworld.areasettings[i];
        aasworld.areatraveltimes[i] = (unsigned short **)ptr;
        ptr += settings->numreachableareas * sizeof(unsigned short *);
        for (l = 0; l < settings->numreachableareas; l++) {
            aasworld.areatraveltimes[i][l] = (unsigned short *)ptr;
            ptr += revreach->numlinks * sizeof(unsigned short);
            ptr = (char *)(((unsigned long)ptr + 3) & ~3UL);
            reach = &aasworld.reachability[settings->firstreachablearea + l];
            for (n = 0, revlink = revreach->first; revlink; revlink = revlink->next, n++) {
                end[0] = aasworld.reachability[revlink->linknum].end[0];
                end[1] = aasworld.reachability[revlink->linknum].end[1];
                end[2] = aasworld.reachability[revlink->linknum].end[2];
                aasworld.areatraveltimes[i][l][n] = AAS_AreaTravelTime(i, end, reach->start);
            }
        }
    }
}

int AAS_PortalMaxTravelTime(int portalnum)
{
    int l, n, t, maxt;
    aas_portal_t *portal;
    aas_reversedreachability_t *revreach;
    aas_reversedlink_t *revlink;
    aas_areasettings_t *settings;

    portal = &aasworld.portals[portalnum];
    revreach = &aasworld.reversedreachability[portal->areanum];
    settings = &aasworld.areasettings[portal->areanum];
    maxt = 0;
    for (l = 0; l < settings->numreachableareas; l++) {
        for (n = 0, revlink = revreach->first; revlink; revlink = revlink->next, n++) {
            t = aasworld.areatraveltimes[portal->areanum][l][n];
            if (t > maxt)
                maxt = t;
        }
    }
    return maxt;
}

void AAS_InitPortalMaxTravelTimes(void)
{
    int i;

    if (portalmaxtraveltimes)
        FreeMemory(portalmaxtraveltimes);
    portalmaxtraveltimes = (int *)GetClearedMemory(aasworld.numportals * sizeof(int));
    for (i = 0; i < aasworld.numportals; i++)
        portalmaxtraveltimes[i] = AAS_PortalMaxTravelTime(i);
}

void AAS_FreeRoutingCache(aas_routingcache_t *cache)
{
    BotLib_FreeRouteMemory(cache);
}

int AAS_FreeOldestCache(void)
{
    int i, j, bestcluster, bestarea, freed;
    float besttime;
    aas_routingcache_t *cache, *bestcache;

    freed = 0;
    besttime = 2147483647;
    bestcache = 0;
    bestcluster = 0;
    bestarea = 0;
    for (i = 0; i < aasworld.numclusters; i++) {
        for (j = 0; j < aasworld.clusters[i].numareas; j++) {
            for (cache = aasworld.clusterareacache[i][j]; cache; cache = cache->next) {
                if (aasworld.areasettings[cache->areanum].cluster < 0)
                    continue;
                if (cache->time < besttime) {
                    bestcache = cache;
                    bestcluster = i;
                    bestarea = j;
                    besttime = cache->time;
                }
            }
        }
    }
    if (bestcache) {
        cache = bestcache;
        if (cache->prev)
            cache->prev->next = cache->next;
        else
            aasworld.clusterareacache[bestcluster][bestarea] = cache->next;
        if (cache->next)
            cache->next->prev = cache->prev;
        AAS_FreeRoutingCache(cache);
        freed = 1;
    }
    besttime = 2147483647;
    bestcache = 0;
    bestarea = 0;
    for (i = 0; i < aasworld.numareas; i++) {
        for (cache = aasworld.portalcache[i]; cache; cache = cache->next) {
            if (cache->time < besttime) {
                bestcache = cache;
                bestarea = i;
                besttime = cache->time;
            }
        }
    }
    if (bestcache) {
        cache = bestcache;
        if (cache->prev)
            cache->prev->next = cache->next;
        else
            aasworld.portalcache[bestarea] = cache->next;
        if (cache->next)
            cache->next->prev = cache->prev;
        AAS_FreeRoutingCache(cache);
        freed = 1;
    }
    return freed;
}

aas_routingcache_t *AAS_AllocRoutingCache(int numtraveltimes)
{
    aas_routingcache_t *cache;
    int size;

    size = sizeof(aas_routingcache_t)
           + numtraveltimes * sizeof(unsigned short)
           + numtraveltimes * sizeof(unsigned char);
    cache = (aas_routingcache_t *)BotLib_GetRouteMemory(size);
    if (!cache)
        return 0;
    cache->reachabilities = (unsigned char *)cache + sizeof(aas_routingcache_t)
                            + numtraveltimes * sizeof(unsigned short);
    cache->size = size;
    return cache;
}

void AAS_FreeAllClusterAreaCache(void)
{
    int i, j;
    aas_routingcache_t *cache, *nextcache;
    aas_cluster_t *cluster;

    if (!aasworld.clusterareacache)
        return;
    for (i = 0; i < aasworld.numclusters; i++) {
        cluster = &aasworld.clusters[i];
        for (j = 0; j < cluster->numareas; j++) {
            for (cache = aasworld.clusterareacache[i][j]; cache; cache = nextcache) {
                nextcache = cache->next;
                AAS_FreeRoutingCache(cache);
            }
            aasworld.clusterareacache[i][j] = 0;
        }
    }
    FreeMemory(aasworld.clusterareacache);
    aasworld.clusterareacache = 0;
}

void AAS_InitClusterAreaCache(void)
{
    int i, size;
    char *ptr;

    for (size = 0, i = 0; i < aasworld.numclusters; i++)
        size += aasworld.clusters[i].numareas;
    ptr = (char *)GetClearedMemory(aasworld.numclusters * sizeof(aas_routingcache_t **) +
                              size * sizeof(aas_routingcache_t *));
    aasworld.clusterareacache = (aas_routingcache_t ***)ptr;
    ptr += aasworld.numclusters * sizeof(aas_routingcache_t **);
    for (i = 0; i < aasworld.numclusters; i++) {
        aasworld.clusterareacache[i] = (aas_routingcache_t **)ptr;
        ptr += aasworld.clusters[i].numareas * sizeof(aas_routingcache_t *);
    }
}

void AAS_FreeAllPortalCache(void)
{
    int i;
    aas_routingcache_t *cache, *nextcache;

    if (!aasworld.portalcache)
        return;
    for (i = 0; i < aasworld.numareas; i++) {
        for (cache = aasworld.portalcache[i]; cache; cache = nextcache) {
            nextcache = cache->next;
            AAS_FreeRoutingCache(cache);
        }
        aasworld.portalcache[i] = 0;
    }
    FreeMemory(aasworld.portalcache);
    aasworld.portalcache = 0;
}

void AAS_InitPortalCache(void)
{
    aasworld.portalcache = (aas_routingcache_t **)GetClearedMemory(aasworld.numareas * sizeof(aas_routingcache_t *));
}

void AAS_InitRoutingUpdate(void)
{
    int i, maxreachabilityareas;

    if (aasworld.areaupdate)
        FreeMemory(aasworld.areaupdate);
    maxreachabilityareas = 0;
    for (i = 0; i < aasworld.numclusters; i++) {
        if (aasworld.clusters[i].numreachabilityareas > maxreachabilityareas)
            maxreachabilityareas = aasworld.clusters[i].numreachabilityareas;
    }
    aasworld.areaupdate = (aas_routingupdate_t *)GetClearedMemory(maxreachabilityareas * sizeof(aas_routingupdate_t));
    if (aasworld.portalupdate)
        FreeMemory(aasworld.portalupdate);
    aasworld.portalupdate = (aas_routingupdate_t *)GetClearedMemory((aasworld.numportals + 1) * sizeof(aas_routingupdate_t));
}

void AAS_CreateAllRoutingCache(void)
{
    int i, j;

    BotImport_Print(1, "AAS_CreateAllRoutingCache\n");
    for (i = 1; i < aasworld.numareas; i++) {
        if (!AAS_AreaReachability(i))
            continue;
        for (j = 1; j < aasworld.numareas; j++) {
            if (i == j)
                continue;
            if (!AAS_AreaReachability(j))
                continue;
            AAS_AreaTravelTimeToGoalArea(i, aasworld.areas[i].center, j, 0x11c0fbe);
        }
    }
}

void AAS_InitRouting(void)
{
    AAS_InitTravelFlagFromType();
    AAS_InitRoutingUpdate();
    AAS_CreateReversedReachability();
    AAS_InitClusterAreaCache();
    AAS_InitPortalCache();
    AAS_CalculateAreaTravelTimes();
    AAS_InitPortalMaxTravelTimes();
}

void AAS_FreeRoutingCaches(void)
{
    AAS_FreeAllClusterAreaCache();
    AAS_FreeAllPortalCache();
    if (aasworld.areatraveltimes)
        FreeMemory(aasworld.areatraveltimes);
    aasworld.areatraveltimes = 0;
    if (portalmaxtraveltimes)
        FreeMemory(portalmaxtraveltimes);
    portalmaxtraveltimes = 0;
    if (aasworld.reversedreachability)
        FreeMemory(aasworld.reversedreachability);
    aasworld.reversedreachability = 0;
    if (aasworld.areaupdate)
        FreeMemory(aasworld.areaupdate);
    aasworld.areaupdate = 0;
    if (aasworld.portalupdate)
        FreeMemory(aasworld.portalupdate);
    aasworld.portalupdate = 0;
}

void AAS_AddUpdateToList(aas_routingupdate_t **updateliststart, aas_routingupdate_t **updatelistend,
                         aas_routingupdate_t *update)
{
    if (!update->inlist) {
        if (*updatelistend)
            (*updatelistend)->next = update;
        else
            *updateliststart = update;
        update->prev = *updatelistend;
        update->next = 0;
        *updatelistend = update;
        update->inlist = 1;
    }
}

int AAS_AreaContentsTravelFlags(int areanum)
{
    int contents;

    contents = aasworld.areasettings[areanum].contents;
    if (contents & 1)
        return 0x100000;
    else if (contents & 4)
        return 0x200000;
    else if (contents & 2)
        return 0x400000;
    else if (contents & 0x100)
        return 0x880000;
    else
        return 0x80000;
}

void AAS_UpdateAreaRoutingCache(aas_routingcache_t *areacache)
{
    int i, nextareanum, cluster, badtravelflags, clusterareanum, linknum;
    int numreachabilityareas;
    unsigned short t;
    aas_routingupdate_t *updateliststart, *updatelistend, *curupdate, *nextupdate;
    aas_reachability_t *reach;
    aas_reversedreachability_t *revreach;
    aas_reversedlink_t *revlink;

    numreachabilityareas = aasworld.clusters[areacache->cluster].numreachabilityareas;
    aasworld.frameroutingupdates++;
    badtravelflags = ~areacache->travelflags;
    clusterareanum = AAS_ClusterAreaNum(areacache->cluster, areacache->areanum);
    if (clusterareanum >= numreachabilityareas)
        return;
    curupdate = &aasworld.areaupdate[clusterareanum];
    curupdate->areanum = areacache->areanum;
    curupdate->areatraveltimes = aasworld.areatraveltimes[areacache->areanum][0];
    curupdate->tmptraveltime = areacache->starttraveltime;
    areacache->traveltimes[clusterareanum] = areacache->starttraveltime;
    curupdate->next = 0;
    curupdate->prev = 0;
    updateliststart = curupdate;
    updatelistend = curupdate;
    while (updateliststart) {
        curupdate = updateliststart;
        if (curupdate->next)
            curupdate->next->prev = 0;
        else
            updatelistend = 0;
        updateliststart = curupdate->next;
        curupdate->inlist = 0;
        revreach = &aasworld.reversedreachability[curupdate->areanum];
        for (i = 0, revlink = revreach->first; revlink; revlink = revlink->next, i++) {
            linknum = revlink->linknum;
            reach = &aasworld.reachability[linknum];
            if (aasworld.travelflagfortype[reach->traveltype] & badtravelflags)
                continue;
            if (AAS_AreaContentsTravelFlags(reach->areanum) & badtravelflags)
                continue;
            nextareanum = revlink->areanum;
            cluster = aasworld.areasettings[nextareanum].cluster;
            if (cluster > 0 && cluster != areacache->cluster)
                continue;
            clusterareanum = AAS_ClusterAreaNum(areacache->cluster, nextareanum);
            if (clusterareanum >= numreachabilityareas)
                continue;
            t = curupdate->tmptraveltime + curupdate->areatraveltimes[i] + reach->traveltime;
            if (!areacache->traveltimes[clusterareanum] || areacache->traveltimes[clusterareanum] > t) {
                areacache->traveltimes[clusterareanum] = t;
                areacache->reachabilities[clusterareanum] =
                    linknum - aasworld.areasettings[nextareanum].firstreachablearea;
                nextupdate = &aasworld.areaupdate[clusterareanum];
                nextupdate->areanum = nextareanum;
                nextupdate->tmptraveltime = t;
                nextupdate->areatraveltimes = aasworld.areatraveltimes[nextareanum]
                    [linknum - aasworld.areasettings[nextareanum].firstreachablearea];
                if (!nextupdate->inlist) {
                    nextupdate->next = 0;
                    nextupdate->prev = updatelistend;
                    if (updatelistend)
                        updatelistend->next = nextupdate;
                    else
                        updateliststart = nextupdate;
                    updatelistend = nextupdate;
                    nextupdate->inlist = 1;
                }
            }
        }
    }
}

aas_routingcache_t *AAS_GetAreaRoutingCache(int clusternum, int areanum, int travelflags)
{
    int clusterareanum;
    aas_routingcache_t *cache, *clustercache;

    clusterareanum = AAS_ClusterAreaNum(clusternum, areanum);
    clustercache = aasworld.clusterareacache[clusternum][clusterareanum];
    for (cache = clustercache; cache; cache = cache->next) {
        if (cache->travelflags == travelflags)
            break;
    }
    if (!cache) {
        cache = AAS_AllocRoutingCache(aasworld.clusters[clusternum].numreachabilityareas);
        if (!cache)
            return 0;
        cache->cluster = clusternum;
        cache->areanum = areanum;
        VectorCopy(aasworld.areas[areanum].center, cache->origin);
        cache->starttraveltime = 1;
        cache->travelflags = travelflags;
        cache->prev = 0;
        cache->next = clustercache;
        if (clustercache)
            clustercache->prev = cache;
        aasworld.clusterareacache[clusternum][clusterareanum] = cache;
        AAS_UpdateAreaRoutingCache(cache);
    }
    cache->time = AAS_RoutingTime();
    return cache;
}

int AAS_UpdatePortalRoutingCache(aas_routingcache_t *portalcache)
{
    int i, portalnum, clusterareanum, clusternum;
    unsigned short t;
    aas_portal_t *portal;
    aas_cluster_t *cluster;
    aas_routingcache_t *cache;
    aas_routingupdate_t *updateliststart, *updatelistend, *curupdate, *nextupdate;

    curupdate = &aasworld.portalupdate[aasworld.numportals];
    curupdate->cluster = portalcache->cluster;
    curupdate->areanum = portalcache->areanum;
    curupdate->tmptraveltime = portalcache->starttraveltime;
    clusternum = aasworld.areasettings[portalcache->areanum].cluster;
    if (clusternum < 0)
        portalcache->traveltimes[-clusternum] = portalcache->starttraveltime;
    curupdate->next = 0;
    curupdate->prev = 0;
    updateliststart = curupdate;
    updatelistend = curupdate;
    while (updateliststart) {
        curupdate = updateliststart;
        if (curupdate->next)
            curupdate->next->prev = 0;
        else
            updatelistend = 0;
        updateliststart = curupdate->next;
        curupdate->inlist = 0;
        cluster = &aasworld.clusters[curupdate->cluster];
        cache = AAS_GetAreaRoutingCache(curupdate->cluster, curupdate->areanum, portalcache->travelflags);
        if (!cache)
            return 0;
        for (i = 0; i < cluster->numportals; i++) {
            portalnum = aasworld.portalindex[cluster->firstportal + i];
            portal = &aasworld.portals[portalnum];
            if (portal->areanum == curupdate->areanum)
                continue;
            clusterareanum = AAS_ClusterAreaNum(curupdate->cluster, portal->areanum);
            if (clusterareanum >= cluster->numreachabilityareas)
                continue;
            t = cache->traveltimes[clusterareanum];
            if (!t)
                continue;
            t += curupdate->tmptraveltime;
            if (!portalcache->traveltimes[portalnum] || portalcache->traveltimes[portalnum] > t) {
                portalcache->traveltimes[portalnum] = t;
                nextupdate = &aasworld.portalupdate[portalnum];
                if (portal->frontcluster == curupdate->cluster)
                    nextupdate->cluster = portal->backcluster;
                else
                    nextupdate->cluster = portal->frontcluster;
                nextupdate->areanum = portal->areanum;
                nextupdate->tmptraveltime = t + portalmaxtraveltimes[portalnum];
                if (!nextupdate->inlist) {
                    nextupdate->next = 0;
                    nextupdate->prev = updatelistend;
                    if (updatelistend)
                        updatelistend->next = nextupdate;
                    else
                        updateliststart = nextupdate;
                    updatelistend = nextupdate;
                    nextupdate->inlist = 1;
                }
            }
        }
    }
    return 1;
}

aas_routingcache_t *AAS_GetPortalRoutingCache(int clusternum, int areanum, int travelflags)
{
    aas_routingcache_t *cache;

    for (cache = aasworld.portalcache[areanum]; cache; cache = cache->next) {
        if (cache->travelflags == travelflags)
            break;
    }
    if (!cache) {
        cache = AAS_AllocRoutingCache(aasworld.numportals);
        if (!cache)
            return 0;
        cache->cluster = clusternum;
        cache->areanum = areanum;
        VectorCopy(aasworld.areas[areanum].center, cache->origin);
        cache->starttraveltime = 1;
        cache->travelflags = travelflags;
        cache->prev = 0;
        cache->next = aasworld.portalcache[areanum];
        if (aasworld.portalcache[areanum])
            aasworld.portalcache[areanum]->prev = cache;
        aasworld.portalcache[areanum] = cache;
        if (!AAS_UpdatePortalRoutingCache(cache))
            return 0;
    }
    cache->time = AAS_RoutingTime();
    return cache;
}

void AAS_FreeAllRoutingCaches(void)
{
    int i, j;
    aas_routingcache_t *cache, *nextcache;

    for (i = 0; i < aasworld.numclusters; i++) {
        for (j = 0; j < aasworld.clusters[i].numareas; j++) {
            for (cache = aasworld.clusterareacache[i][j]; cache; cache = nextcache) {
                nextcache = cache->next;
                if (aasworld.areasettings[cache->areanum].cluster < 0)
                    continue;
                if (cache->prev)
                    cache->prev->next = cache->next;
                else
                    aasworld.clusterareacache[i][j] = cache->next;
                if (cache->next)
                    cache->next->prev = cache->prev;
                AAS_FreeRoutingCache(cache);
            }
        }
    }
    for (i = 0; i < aasworld.numareas; i++) {
        for (cache = aasworld.portalcache[i]; cache; cache = nextcache) {
            nextcache = cache->next;
            if (cache->prev)
                cache->prev->next = cache->next;
            else
                aasworld.portalcache[i] = cache->next;
            if (cache->next)
                cache->next->prev = cache->prev;
            AAS_FreeRoutingCache(cache);
        }
    }
}

int AAS_AreaTravelTimeToGoalArea(int areanum, vec3_t origin, int goalareanum, int travelflags)
{
    int clusternum, goalclusternum, portalnum, i, clusterareanum, retry;
    unsigned short t, besttime;
    aas_portal_t *portal;
    aas_cluster_t *cluster;
    aas_routingcache_t *areacache, *portalcache;
    aas_reachability_t *reach;

    if (!aasworld.initialized)
        return 0;
    if (areanum == goalareanum)
        return 1;
    if (areanum <= 0 || areanum >= aasworld.numareas) {
        if (bot_developer)
            BotImport_Print(3, "AAS_AreaTravelTimeToGoalArea: areanum %d out of range\n", areanum);
        return 0;
    }
    if (goalareanum <= 0 || goalareanum >= aasworld.numareas) {
        if (bot_developer)
            BotImport_Print(3, "AAS_AreaTravelTimeToGoalArea: goalareanum %d out of range\n", goalareanum);
        return 0;
    }
    retry = 0;
again:
    if (retry) {
        BotImport_Print(1, "Routing Cache Freed\n");
        AAS_FreeAllRoutingCaches();
    }
    if (AAS_AreaDoNotEnter(areanum) || AAS_AreaDoNotEnter(goalareanum))
        travelflags |= 0x800000;
    clusternum = aasworld.areasettings[areanum].cluster;
    goalclusternum = aasworld.areasettings[goalareanum].cluster;
    if (clusternum < 0 && goalclusternum > 0) {
        portal = &aasworld.portals[-clusternum];
        if (portal->frontcluster == goalclusternum || portal->backcluster == goalclusternum)
            clusternum = goalclusternum;
    } else if (clusternum > 0 && goalclusternum < 0) {
        portal = &aasworld.portals[-goalclusternum];
        if (portal->frontcluster == clusternum || portal->backcluster == clusternum)
            goalclusternum = clusternum;
    }
    if (clusternum > 0 && goalclusternum > 0 && clusternum == goalclusternum) {
        areacache = AAS_GetAreaRoutingCache(clusternum, goalareanum, travelflags);
        if (!areacache) {
            retry = 1;
            goto again;
        }
        clusterareanum = AAS_ClusterAreaNum(clusternum, areanum);
        cluster = &aasworld.clusters[clusternum];
        if (clusterareanum >= cluster->numreachabilityareas)
            return 0;
        if (areacache->traveltimes[clusterareanum] != 0) {
            if (!origin)
                return areacache->traveltimes[clusterareanum];
            reach = &aasworld.reachability[areacache->reachabilities[clusterareanum] +
                                           aasworld.areasettings[areanum].firstreachablearea];
            return areacache->traveltimes[clusterareanum] + AAS_AreaTravelTime(areanum, origin, reach->start);
        }
    }
    clusternum = aasworld.areasettings[areanum].cluster;
    goalclusternum = aasworld.areasettings[goalareanum].cluster;
    if (goalclusternum < 0) {
        portal = &aasworld.portals[-goalclusternum];
        goalclusternum = portal->frontcluster;
    }
    portalcache = AAS_GetPortalRoutingCache(goalclusternum, goalareanum, travelflags);
    if (!portalcache) {
        retry = 1;
        goto again;
    }
    if (clusternum < 0)
        return portalcache->traveltimes[-clusternum];
    besttime = 0;
    cluster = &aasworld.clusters[clusternum];
    for (i = 0; i < cluster->numportals; i++) {
        portalnum = aasworld.portalindex[cluster->firstportal + i];
        if (!portalcache->traveltimes[portalnum])
            continue;
        portal = &aasworld.portals[portalnum];
        areacache = AAS_GetAreaRoutingCache(clusternum, portal->areanum, travelflags);
        if (!areacache) {
            retry = 1;
            goto again;
        }
        clusterareanum = AAS_ClusterAreaNum(clusternum, areanum);
        if (clusterareanum >= cluster->numreachabilityareas)
            continue;
        if (!areacache->traveltimes[clusterareanum])
            continue;
        t = portalcache->traveltimes[portalnum] + areacache->traveltimes[clusterareanum];
        t += portalmaxtraveltimes[portalnum];
        if (origin) {
            reach = &aasworld.reachability[areacache->reachabilities[clusterareanum] +
                                           aasworld.areasettings[areanum].firstreachablearea];
            t += AAS_AreaTravelTime(areanum, origin, reach->start);
        }
        if (!besttime || t < besttime)
            besttime = t;
    }
    return besttime;
}

void AAS_ReachabilityFromNum(int num, aas_reachability_t *reach)
{
    if (!aasworld.initialized) {
        memset(reach, 0, sizeof(aas_reachability_t));
        return;
    }
    if (num < 0 || num >= aasworld.reachabilitysize) {
        memset(reach, 0, sizeof(aas_reachability_t));
        return;
    }
    Com_Memcpy(reach, &aasworld.reachability[num], sizeof(aas_reachability_t));
}

int AAS_NextAreaReachability(int areanum, int reachnum)
{
    aas_areasettings_t *settings;

    if (!aasworld.initialized)
        return 0;
    if (areanum <= 0 || areanum >= aasworld.numareas) {
        BotImport_Print(3, "AAS_NextAreaReachability: areanum %d out of range\n", areanum);
        return 0;
    }
    settings = &aasworld.areasettings[areanum];
    if (!reachnum)
        return settings->firstreachablearea;
    if (reachnum < settings->firstreachablearea) {
        BotImport_Print(4, "AAS_NextAreaReachability: reachnum < settings->firstreachableara");
        return 0;
    }
    reachnum++;
    if (reachnum >= settings->firstreachablearea + settings->numreachableareas)
        return 0;
    return reachnum;
}

int AAS_NextModelReachability(int num, int modelnum)
{
    int i;

    if (num <= 0)
        num = 1;
    else if (num >= aasworld.reachabilitysize)
        return 0;
    else
        num++;
    for (i = num; i < aasworld.reachabilitysize; i++) {
        if (aasworld.reachability[i].traveltype == 11) {
            if (aasworld.reachability[i].facenum == modelnum)
                return i;
        } else if (aasworld.reachability[i].traveltype == 19) {
            if ((aasworld.reachability[i].facenum & 0x0000FFFF) == modelnum)
                return i;
        }
    }
    return 0;
}

int AAS_RandomGoalArea(int areanum, int travelflags, int *goalareanum, vec3_t goalorigin)
{
    int i, n, t;
    vec3_t start, end;
    aas_trace_t trace;

    if (!AAS_AreaReachability(areanum))
        return 0;
    n = aasworld.numareas * (rand() * 1.0f / 32767);
    for (i = 0; i < aasworld.numareas; i++) {
        if (n <= 0)
            n = 1;
        if (n >= aasworld.numareas)
            n = 1;
        if (AAS_AreaReachability(n)) {
            t = AAS_AreaTravelTimeToGoalArea(areanum, aasworld.areas[areanum].center, n, travelflags);
            if (t > 0) {
                if (AAS_AreaSwim(n)) {
                    *goalareanum = n;
                    VectorCopy(aasworld.areas[n].center, goalorigin);
                    return 1;
                }
                VectorCopy(aasworld.areas[n].center, start);
                /* The DC build drops the Log_Write here but keeps the AAS_PointAreaNum call. */
                if (!AAS_PointAreaNum(start)) {
                }
                VectorCopy(start, end);
                end[2] -= 300;
                trace = AAS_TraceClientBBox(start, end, 4, -1);
                if (!trace.startsolid && AAS_PointAreaNum(trace.endpos) == n) {
                    if (AAS_AreaGroundFaceArea(n) > 300) {
                        *goalareanum = n;
                        VectorCopy(trace.endpos, goalorigin);
                        return 1;
                    }
                }
            }
        }
        n++;
    }
    return 0;
}
