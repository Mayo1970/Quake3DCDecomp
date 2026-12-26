/* be_aas_move.c. The DC settings are fixed constants, not libvars. The vector macros need a block-local scale
   to match. */
typedef float vec3_t[3];
typedef struct { vec3_t normal; float dist; unsigned char type; unsigned char signbits; unsigned char pad[2]; } cplane_t;
typedef struct { char name[16]; int flags; int value; } bsp_surface_t;
typedef struct {
    int allsolid;
    int startsolid;
    float fraction;
    vec3_t endpos;
    cplane_t plane;
    float exp_dist;
    int sidenum;
    bsp_surface_t surface;
    int contents;
    int ent;
} bsp_trace_t;
typedef struct {
    float phys_friction;
    float phys_stopspeed;
    float phys_gravity;
    float phys_waterfriction;
    float phys_watergravity;
    float phys_maxvelocity;
    float phys_maxwalkvelocity;
    float phys_maxcrouchvelocity;
    float phys_maxswimvelocity;
    float phys_walkaccelerate;
    float phys_airaccelerate;
    float phys_swimaccelerate;
    float phys_maxstep;
    float phys_maxsteepness;
    float phys_maxwaterjump;
    float phys_maxbarrier;
    float phys_jumpvel;
} aas_settings_t;

typedef struct { int planenum; int faceflags; int numedges; int firstedge; int frontarea; int backarea; } aas_face_t;
typedef struct { vec3_t normal; float dist; int type; } aas_plane_t;
typedef struct { int areanum; int numfaces; int firstface; vec3_t mins, maxs, center; } aas_area_t;
typedef struct { int contents; int areaflags; int presencetype; int cluster; int clusterareanum; int numreachableareas; int firstreachablearea; } aas_areasettings_t;
typedef struct {
    int startsolid;
    float fraction;
    vec3_t endpos;
    int ent;
    int lastarea;
    int area;
    int planenum;
} aas_trace_t;
typedef struct {
    int loaded;
    char unknown0[0xb0 - 4];
    aas_plane_t *planes;
    char unknown1[0xc8 - 0xb4];
    aas_face_t *faces;
    int unknown2;
    int *faceindex;
    int unknown3;
    aas_area_t *areas;
    int unknown4;
    aas_areasettings_t *areasettings;
} aas_world_t;

typedef struct {
    vec3_t endpos;
    vec3_t velocity;
    aas_trace_t trace;
    int presencetype;
    int stopevent;
    float endcontents;
    float time;
    int frames;
} aas_clientmove_t;
typedef struct {
    int areanum;
    int facenum;
    int edgenum;
    vec3_t start;
    vec3_t end;
    int traveltype;
    unsigned short traveltime;
} aas_reachability_t;

#define DotProduct(x,y) ((x)[0]*(y)[0]+(x)[1]*(y)[1]+(x)[2]*(y)[2])
#define VectorSubtract(a,b,c) ((c)[0]=(a)[0]-(b)[0],(c)[1]=(a)[1]-(b)[1],(c)[2]=(a)[2]-(b)[2])
#define VectorAdd(a,b,c) ((c)[0]=(a)[0]+(b)[0],(c)[1]=(a)[1]+(b)[1],(c)[2]=(a)[2]+(b)[2])
#define VectorCopy(a,b) ((b)[0]=(a)[0],(b)[1]=(a)[1],(b)[2]=(a)[2])
#define VectorScale(v,s,o) { float scale = (s); (o)[0]=(v)[0]*scale;(o)[1]=(v)[1]*scale;(o)[2]=(v)[2]*scale; }
#define VectorMA(v,s,b,o) { float scale = (s); (o)[0]=(v)[0]+(b)[0]*scale;(o)[1]=(v)[1]+(b)[1]*scale;(o)[2]=(v)[2]+(b)[2]*scale; }

extern aas_settings_t aassettings;
extern aas_world_t aasworld;
extern vec3_t vec3_origin;
float _builtin_sqrtf(float);
void *memset(void *d, int c, unsigned long n);
void AngleVectors(const vec3_t angles, vec3_t forward, vec3_t right, vec3_t up);
float VectorLength(const vec3_t v);
float VectorNormalize(vec3_t v);
bsp_trace_t AAS_Trace(vec3_t start, vec3_t mins, vec3_t maxs, vec3_t end, int passent, int contentmask);
int AAS_PointContents(vec3_t point);
int AAS_PointAreaNum(vec3_t point);
int AAS_PointPresenceType(vec3_t point);
aas_trace_t AAS_TraceClientBBox(vec3_t start, vec3_t end, int presencetype, int passent);
aas_plane_t *AAS_PlaneFromNum(int planenum);
int AAS_TraceAreas(vec3_t start, vec3_t end, int *areas, vec3_t *points, int maxareas);
int AAS_Swimming(vec3_t origin);
int AAS_OnGround(vec3_t origin, int presencetype, int passent);
void BotImport_Print(int type, char *fmt, ...);
int AAS_PredictClientMovement(aas_clientmove_t *move, int entnum, vec3_t origin, int presencetype, int onground,
                              vec3_t velocity, vec3_t cmdmove, int cmdframes, int maxframes, float frametime,
                              int stopevent, int stopareanum, int visualize);

extern int abs(int n);
int AAS_PointInsideFace(int facenum, vec3_t point, float epsilon);
int VectorCompare(const vec3_t v1, const vec3_t v2);
#define VectorClear(a) ((a)[0]=(a)[1]=(a)[2]=0)

int AAS_DropToFloor(vec3_t origin, vec3_t mins, vec3_t maxs)
{
    vec3_t end;
    bsp_trace_t trace;

    end[0] = origin[0];
    end[1] = origin[1];
    end[2] = origin[2];
    end[2] -= 100;
    trace = AAS_Trace(origin, mins, maxs, end, 0, 1);
    if (trace.startsolid)
        return 0;
    origin[0] = trace.endpos[0];
    origin[1] = trace.endpos[1];
    origin[2] = trace.endpos[2];
    return 1;
}

void AAS_InitSettings(void)
{
    aassettings.phys_friction = 6;
    aassettings.phys_stopspeed = 100;
    aassettings.phys_gravity = 800;
    aassettings.phys_waterfriction = 1;
    aassettings.phys_watergravity = 400;
    aassettings.phys_maxvelocity = 320;
    aassettings.phys_maxwalkvelocity = 300;
    aassettings.phys_maxcrouchvelocity = 100;
    aassettings.phys_maxswimvelocity = 150;
    aassettings.phys_walkaccelerate = 10;
    aassettings.phys_airaccelerate = 1;
    aassettings.phys_swimaccelerate = 4;
    aassettings.phys_maxstep = 18;
    aassettings.phys_maxsteepness = 0.7f;
    aassettings.phys_maxwaterjump = 17;
    aassettings.phys_maxbarrier = 32;
    aassettings.phys_jumpvel = 270;
}

int AAS_AgainstLadder(vec3_t origin)
{
    int areanum, i, facenum, side;
    vec3_t org;
    aas_plane_t *plane;
    aas_face_t *face;
    aas_area_t *area;

    org[0] = origin[0];
    org[1] = origin[1];
    org[2] = origin[2];
    areanum = AAS_PointAreaNum(org);
    if (!areanum) {
        org[0] += 1;
        areanum = AAS_PointAreaNum(org);
        if (!areanum) {
            org[1] += 1;
            areanum = AAS_PointAreaNum(org);
            if (!areanum) {
                org[0] -= 2;
                areanum = AAS_PointAreaNum(org);
                if (!areanum) {
                    org[1] -= 2;
                    areanum = AAS_PointAreaNum(org);
                }
            }
        }
    }
    if (!areanum)
        return 0;
    if (!(aasworld.areasettings[areanum].areaflags & 2))
        return 0;
    if (!(aasworld.areasettings[areanum].presencetype & 2))
        return 0;
    area = &aasworld.areas[areanum];
    for (i = 0; i < area->numfaces; i++) {
        facenum = aasworld.faceindex[area->firstface + i];
        side = facenum < 0;
        face = &aasworld.faces[abs(facenum)];
        if (!(face->faceflags & 2))
            continue;
        plane = &aasworld.planes[face->planenum ^ side];
        if (abs((int)(plane->normal[0] * origin[0] + plane->normal[1] * origin[1] + plane->normal[2] * origin[2] - plane->dist)) < 3) {
            if (AAS_PointInsideFace(abs(facenum), origin, 0.1f))
                return 1;
        }
    }
    return 0;
}

int AAS_OnGround(vec3_t origin, int presencetype, int passent)
{
    aas_trace_t trace;
    vec3_t end, up = {0, 0, 1};
    aas_plane_t *plane;

    end[0] = origin[0];
    end[1] = origin[1];
    end[2] = origin[2];
    end[2] -= 10;
    trace = AAS_TraceClientBBox(origin, end, presencetype, passent);
    if (trace.startsolid)
        return 0;
    if (trace.fraction >= 1.0)
        return 0;
    if (origin[2] - trace.endpos[2] > 10)
        return 0;
    plane = AAS_PlaneFromNum(trace.planenum);
    if (plane->normal[0] * up[0] + plane->normal[1] * up[1] + plane->normal[2] * up[2] < aassettings.phys_maxsteepness)
        return 0;
    return 1;
}

int AAS_Swimming(vec3_t origin)
{
    vec3_t testorg;

    testorg[0] = origin[0];
    testorg[1] = origin[1];
    testorg[2] = origin[2];
    testorg[2] -= 2;
    if (AAS_PointContents(testorg) & (8 | 16 | 32))
        return 1;
    return 0;
}

static vec3_t VEC_UP = {0, -1, 0};
static vec3_t MOVEDIR_UP = {0, 0, 1};
static vec3_t VEC_DOWN = {0, -2, 0};
static vec3_t MOVEDIR_DOWN = {0, 0, -1};

void AAS_SetMovedir(vec3_t angles, vec3_t movedir)
{
    if (VectorCompare(angles, VEC_UP)) {
        movedir[0] = MOVEDIR_UP[0];
        movedir[1] = MOVEDIR_UP[1];
        movedir[2] = MOVEDIR_UP[2];
    } else if (VectorCompare(angles, VEC_DOWN)) {
        movedir[0] = MOVEDIR_DOWN[0];
        movedir[1] = MOVEDIR_DOWN[1];
        movedir[2] = MOVEDIR_DOWN[2];
    } else {
        AngleVectors(angles, movedir, 0, 0);
    }
}

void AAS_JumpReachRunStart(aas_reachability_t *reach, vec3_t runstart)
{
    vec3_t hordir, start, cmdmove;
    aas_clientmove_t move;

    hordir[0] = reach->start[0] - reach->end[0];
    hordir[1] = reach->start[1] - reach->end[1];
    hordir[2] = 0;
    VectorNormalize(hordir);
    VectorCopy(reach->start, start);
    start[2] += 1;
    VectorScale(hordir, 400, cmdmove);
    AAS_PredictClientMovement(&move, -1, start, 2, 1, vec3_origin, cmdmove, 1, 2, 0.1f, 4 | 8 | 16 | 32 | 64, 0, 0);
    VectorCopy(move.endpos, runstart);
    if (move.stopevent & (8 | 16 | 32)) {
        VectorCopy(start, runstart);
    }
}

float AAS_WeaponJumpZVelocity(vec3_t origin, float radiusdamage)
{
    vec3_t kvel, v, start, end, forward, right, viewangles, dir;
    float mass, knockback, points;
    vec3_t rocketoffset = {8, 8, -8};
    vec3_t botmins = {-16, -16, -24};
    vec3_t botmaxs = {16, 16, 32};
    bsp_trace_t bsptrace;

    viewangles[0] = 90;
    viewangles[1] = 0;
    viewangles[2] = 0;
    VectorCopy(origin, start);
    start[2] += 8;
    AngleVectors(viewangles, forward, right, 0);
    start[0] += forward[0] * rocketoffset[0] + right[0] * rocketoffset[1];
    start[1] += forward[1] * rocketoffset[0] + right[1] * rocketoffset[1];
    start[2] += forward[2] * rocketoffset[0] + right[2] * rocketoffset[1] + rocketoffset[2];
    VectorMA(start, 500, forward, end);
    bsptrace = AAS_Trace(start, 0, 0, end, 1, 1);
    VectorAdd(botmins, botmaxs, v);
    VectorMA(origin, 0.5, v, v);
    VectorSubtract(bsptrace.endpos, v, v);
    points = radiusdamage - 0.5 * VectorLength(v);
    if (points < 0)
        points = 0;
    points *= 0.5;
    mass = 200;
    knockback = points;
    VectorSubtract(origin, bsptrace.endpos, dir);
    VectorNormalize(dir);
    VectorScale(dir, 1600.0 * (float)knockback / mass, kvel);
    return kvel[2] + aassettings.phys_jumpvel;
}

float AAS_RocketJumpZVelocity(vec3_t origin)
{
    return AAS_WeaponJumpZVelocity(origin, 120);
}

float AAS_BFGJumpZVelocity(vec3_t origin)
{
    return AAS_WeaponJumpZVelocity(origin, 120);
}

void AAS_Accelerate(vec3_t velocity, float frametime, vec3_t wishdir, float wishspeed, float accel)
{
    int         i;
    float       addspeed, accelspeed, currentspeed;
    currentspeed = DotProduct(velocity, wishdir);
    addspeed = wishspeed - currentspeed;
    if (addspeed <= 0) {
        return;
    }
    accelspeed = accel*frametime*wishspeed;
    if (accelspeed > addspeed) {
        accelspeed = addspeed;
    }
    for (i=0 ; i<3 ; i++) {
        velocity[i] += accelspeed*wishdir[i];
    }
}
void AAS_AirControl(vec3_t start, vec3_t end, vec3_t velocity, vec3_t cmdmove)
{
    vec3_t dir;
    VectorSubtract(end, start, dir);
    (void)velocity;
    (void)cmdmove;
}
void AAS_ApplyFriction(vec3_t vel, float friction, float stopspeed,
                                                    float frametime)
{
    float speed, control, newspeed;
    speed = _builtin_sqrtf(vel[0] * vel[0] + vel[1] * vel[1]);
    if (speed)
    {
        control = speed < stopspeed ? stopspeed : speed;
        newspeed = speed - frametime * control * friction;
        if (newspeed < 0) newspeed = 0;
        newspeed /= speed;
        vel[0] *= newspeed;
        vel[1] *= newspeed;
    }
}
int AAS_PredictClientMovement(aas_clientmove_t *move,
                                int entnum, vec3_t origin,
                                int presencetype, int onground,
                                vec3_t velocity, vec3_t cmdmove,
                                int cmdframes,
                                int maxframes, float frametime,
                                int stopevent, int stopareanum,
                                int visualize)
{
    float phys_friction, phys_stopspeed, phys_gravity, phys_waterfriction;
    float phys_watergravity;
    float phys_walkaccelerate, phys_airaccelerate, phys_swimaccelerate;
    float phys_maxwalkvelocity, phys_maxcrouchvelocity, phys_maxswimvelocity;
    float phys_maxstep, phys_maxsteepness, phys_jumpvel, friction;
    float gravity, delta, maxvel, wishspeed, accelerate;
    int n, i, j, pc, step, swimming, ax, crouch, event, jump_frame, areanum;
    int areas[20], numareas;
    vec3_t points[20];
    vec3_t org, end, feet, start, stepend, lastorg, wishdir;
    vec3_t frame_test_vel, old_frame_test_vel, left_test_vel;
    vec3_t up = {0, 0, 1};
    aas_plane_t *plane, *plane2;
    aas_trace_t trace, steptrace;
    if (frametime <= 0) frametime = 0.1f;
    phys_friction = aassettings.phys_friction;
    phys_stopspeed = aassettings.phys_stopspeed;
    phys_gravity = aassettings.phys_gravity;
    phys_waterfriction = aassettings.phys_waterfriction;
    phys_watergravity = aassettings.phys_watergravity;
    phys_maxwalkvelocity = aassettings.phys_maxwalkvelocity;
    phys_maxcrouchvelocity = aassettings.phys_maxcrouchvelocity;
    phys_maxswimvelocity = aassettings.phys_maxswimvelocity;
    phys_walkaccelerate = aassettings.phys_walkaccelerate;
    phys_airaccelerate = aassettings.phys_airaccelerate;
    phys_swimaccelerate = aassettings.phys_swimaccelerate;
    phys_maxstep = aassettings.phys_maxstep;
    phys_maxsteepness = aassettings.phys_maxsteepness;
    phys_jumpvel = aassettings.phys_jumpvel * frametime;
    memset(move, 0, sizeof(aas_clientmove_t));
    memset(&trace, 0, sizeof(aas_trace_t));
    VectorCopy(origin, org);
    org[2] += 0.25;
    VectorScale(velocity, frametime, frame_test_vel);
    jump_frame = -1;
    for (n = 0; n < maxframes; n++)
    {
        swimming = AAS_Swimming(org);
        gravity = swimming ? phys_watergravity : phys_gravity;
        frame_test_vel[2] = frame_test_vel[2] - (gravity * 0.1 * frametime);
        if (onground || swimming)
        {
            friction = swimming ? phys_friction : phys_waterfriction;
            VectorScale(frame_test_vel, 1/frametime, frame_test_vel);
            AAS_ApplyFriction(frame_test_vel, friction, phys_stopspeed, frametime);
            VectorScale(frame_test_vel, frametime, frame_test_vel);
        }
        crouch = 0;
        if (n < cmdframes)
        {
            ax = 0;
            maxvel = phys_maxwalkvelocity;
            accelerate = phys_airaccelerate;
            VectorCopy(cmdmove, wishdir);
            if (onground)
            {
                if (cmdmove[2] < -300)
                {
                    crouch = 1;
                    maxvel = phys_maxcrouchvelocity;
                }
                if (!swimming && cmdmove[2] > 1)
                {
                    frame_test_vel[2] = phys_jumpvel - (gravity * 0.1 * frametime) + 5;
                    jump_frame = n;
                    accelerate = phys_airaccelerate;
                }
                else
                {
                    accelerate = phys_walkaccelerate;
                }
                ax = 2;
            }
            if (swimming)
            {
                maxvel = phys_maxswimvelocity;
                accelerate = phys_swimaccelerate;
                ax = 3;
            }
            else
            {
                wishdir[2] = 0;
            }
            wishspeed = VectorNormalize(wishdir);
            if (wishspeed > maxvel) wishspeed = maxvel;
            VectorScale(frame_test_vel, 1/frametime, frame_test_vel);
            AAS_Accelerate(frame_test_vel, frametime, wishdir, wishspeed, accelerate);
            VectorScale(frame_test_vel, frametime, frame_test_vel);
        }
        if (crouch)
        {
            presencetype = 4;
        }
        else if (presencetype == 4)
        {
            if (AAS_PointPresenceType(org) & 2)
            {
                presencetype = 2;
            }
        }
        VectorCopy(org, lastorg);
        VectorCopy(frame_test_vel, left_test_vel);
        j = 0;
        do
        {
            VectorAdd(org, left_test_vel, end);
            trace = AAS_TraceClientBBox(org, end, presencetype, entnum);
            if (stopevent & 512)
            {
                numareas = AAS_TraceAreas(org, trace.endpos, areas, points, 20);
                for (i = 0; i < numareas; i++)
                {

                        if (areas[i] == stopareanum)
                        {
                            VectorCopy(points[i], move->endpos);
                            VectorScale(frame_test_vel, 1/frametime, move->velocity);
                            move->trace = trace;
                            move->stopevent = 512;
                            move->presencetype = presencetype;
                            move->endcontents = 0;
                            move->time = n * frametime;
                            move->frames = n;
                            return 1;
                        }

                }
            }
            VectorCopy(trace.endpos, org);
            if (trace.fraction < 1.0)
            {
                plane = AAS_PlaneFromNum(trace.planenum);
                if (stopevent & 1024)
                {
                    if (DotProduct(plane->normal, up) > phys_maxsteepness)
                    {
                        VectorCopy(org, start);
                        start[2] += 0.5;
                        if (AAS_PointAreaNum(start) == stopareanum)
                        {
                            VectorCopy(start, move->endpos);
                            VectorScale(frame_test_vel, 1/frametime, move->velocity);
                            move->trace = trace;
                            move->stopevent = 1024;
                            move->presencetype = presencetype;
                            move->endcontents = 0;
                            move->time = n * frametime;
                            move->frames = n;
                            return 1;
                        }
                    }
                }
                step = 0;
                if (plane->normal[2] == 0 && (jump_frame < 0 || n - jump_frame > 2))
                {
                    VectorMA(org, -0.25, plane->normal, start);
                    VectorCopy(start, stepend);
                    start[2] += phys_maxstep;
                    steptrace = AAS_TraceClientBBox(start, stepend, presencetype, entnum);
                    if (!steptrace.startsolid)
                    {
                        plane2 = AAS_PlaneFromNum(steptrace.planenum);
                        if (DotProduct(plane2->normal, up) > phys_maxsteepness)
                        {
                            VectorSubtract(end, steptrace.endpos, left_test_vel);
                            left_test_vel[2] = 0;
                            frame_test_vel[2] = 0;

                            if (visualize)
                            {
                                if (steptrace.endpos[2] - org[2] > 0.125)
                                {
                                    VectorCopy(org, start);
                                    start[2] = steptrace.endpos[2];
                                }
                            }
                            org[2] = steptrace.endpos[2];
                            step = 1;
                        }
                    }
                }
                if (!step)
                {
                    VectorMA(left_test_vel, -DotProduct(left_test_vel, plane->normal),
                                        plane->normal, left_test_vel);
                    VectorCopy(frame_test_vel, old_frame_test_vel);
                    VectorMA(frame_test_vel, -DotProduct(frame_test_vel, plane->normal),
                                        plane->normal, frame_test_vel);
                    if (DotProduct(plane->normal, up) > phys_maxsteepness)
                    {
                        onground = 1;
                    }
                    if (stopevent & 32)
                    {
                        delta = 0;
                        if (old_frame_test_vel[2] < 0 &&
                                frame_test_vel[2] > old_frame_test_vel[2] &&
                                !onground)
                        {
                            delta = old_frame_test_vel[2];
                        }
                        else if (onground)
                        {
                            delta = frame_test_vel[2] - old_frame_test_vel[2];
                        }
                        if (delta)
                        {
                            delta = delta * 10;
                            delta = delta * delta * 0.0001;
                            if (swimming) delta = 0;
                            if (delta > 40)
                            {
                                VectorCopy(org, move->endpos);
                                VectorCopy(frame_test_vel, move->velocity);
                                move->trace = trace;
                                move->stopevent = 32;
                                move->presencetype = presencetype;
                                move->endcontents = 0;
                                move->time = n * frametime;
                                move->frames = n;
                                return 1;
                            }
                        }
                    }
                }
            }
            if (++j > 20) return 0;
        } while(trace.fraction < 1.0);
        if (frame_test_vel[2] <= 10)
        {
            VectorCopy(org, feet);
            feet[2] -= 22;
            pc = AAS_PointContents(feet);
            event = 0;
            if (pc & 8) event |= 16;
            if (pc & 16) event |= 8;
            if (pc & 32) event |= 4;
            areanum = AAS_PointAreaNum(org);
            if (aasworld.areasettings[areanum].contents & 2)
                event |= 16;
            if (aasworld.areasettings[areanum].contents & 4)
                event |= 8;
            if (aasworld.areasettings[areanum].contents & 1)
                event |= 4;
            if (event & stopevent)
            {
                VectorCopy(org, move->endpos);
                VectorScale(frame_test_vel, 1/frametime, move->velocity);
                move->stopevent = event & stopevent;
                move->presencetype = presencetype;
                move->endcontents = pc;
                move->time = n * frametime;
                move->frames = n;
                return 1;
            }
        }
        onground = AAS_OnGround(org, presencetype, entnum);
        if (onground)
        {
            if (stopevent & 1)
            {
                VectorCopy(org, move->endpos);
                VectorScale(frame_test_vel, 1/frametime, move->velocity);
                move->trace = trace;
                move->stopevent = 1;
                move->presencetype = presencetype;
                move->endcontents = 0;
                move->time = n * frametime;
                move->frames = n;
                return 1;
            }
        }
        else if (stopevent & 2)
        {
            VectorCopy(org, move->endpos);
            VectorScale(frame_test_vel, 1/frametime, move->velocity);
            move->trace = trace;
            move->stopevent = 2;
            move->presencetype = presencetype;
            move->endcontents = 0;
            move->time = n * frametime;
            move->frames = n;
            return 1;
        }
        else if (stopevent & 64)
        {
            aas_trace_t gaptrace;
            VectorCopy(org, start);
            VectorCopy(start, end);
            end[2] -= 48 + aassettings.phys_maxbarrier;
            gaptrace = AAS_TraceClientBBox(start, end, 4, -1);
            if (!gaptrace.startsolid)
            {
                if (gaptrace.endpos[2] < org[2] - aassettings.phys_maxstep - 1)
                {
                    if (!(AAS_PointContents(end) & 32))
                    {
                        VectorCopy(lastorg, move->endpos);
                        VectorScale(frame_test_vel, 1/frametime, move->velocity);
                        move->trace = trace;
                        move->stopevent = 64;
                        move->presencetype = presencetype;
                        move->endcontents = 0;
                        move->time = n * frametime;
                        move->frames = n;
                        return 1;
                    }
                }
            }
        }
        if (stopevent & 128)
        {
            if (aasworld.areasettings[AAS_PointAreaNum(org)].contents & 128)
            {
                VectorCopy(org, move->endpos);
                VectorScale(frame_test_vel, 1/frametime, move->velocity);
                move->trace = trace;
                move->stopevent = 128;
                move->presencetype = presencetype;
                move->endcontents = 0;
                move->time = n * frametime;
                move->frames = n;
                return 1;
            }
        }
        if (stopevent & 256)
        {
            if (aasworld.areasettings[AAS_PointAreaNum(org)].contents & 64)
            {
                VectorCopy(org, move->endpos);
                VectorScale(frame_test_vel, 1/frametime, move->velocity);
                move->trace = trace;
                move->stopevent = 256;
                move->presencetype = presencetype;
                move->endcontents = 0;
                move->time = n * frametime;
                move->frames = n;
                return 1;
            }
        }
    }
    VectorCopy(org, move->endpos);
    VectorScale(frame_test_vel, 1/frametime, move->velocity);
    move->stopevent = 0;
    move->presencetype = presencetype;
    move->endcontents = 0;
    move->time = n * frametime;
    move->frames = n;
    return 1;
}

void AAS_TestMovementPrediction(int entnum, vec3_t origin, vec3_t dir)
{
    vec3_t velocity, cmdmove;
    aas_clientmove_t move;

    VectorClear(velocity);
    if (!AAS_Swimming(origin))
        dir[2] = 0;
    VectorNormalize(dir);
    VectorScale(dir, 400, cmdmove);
    cmdmove[2] = 224;
    AAS_PredictClientMovement(&move, entnum, origin, 2, 1, velocity, cmdmove, 13, 13, 0.1f, 1, 0, 1);
    if (move.stopevent & 2)
        BotImport_Print(1, "leave ground\n");
}

int AAS_HorizontalVelocityForJump(float zvel, vec3_t start, vec3_t end, float *velocity)
{
    float phys_gravity, phys_maxvelocity;
    float maxjump, height2fall, t, top;
    vec3_t dir;

    phys_gravity = aassettings.phys_gravity;
    phys_maxvelocity = aassettings.phys_maxvelocity;
    maxjump = 0.5 * phys_gravity * (zvel / phys_gravity) * (zvel / phys_gravity);
    top = start[2] + maxjump;
    height2fall = top - end[2];
    if (height2fall < 0) {
        *velocity = phys_maxvelocity;
        return 0;
    }
    t = _builtin_sqrtf(height2fall / (0.5 * phys_gravity));
    VectorSubtract(end, start, dir);
    *velocity = _builtin_sqrtf(dir[0] * dir[0] + dir[1] * dir[1]) / (t + zvel / phys_gravity);
    if (*velocity > phys_maxvelocity) {
        *velocity = phys_maxvelocity;
        return 0;
    }
    return 1;
}
