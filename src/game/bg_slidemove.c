/* bg_slidemove.c; part of the bg_pmove functionality. */
#define MAX_CLIP_PLANES 5
#define STEPSIZE 18
#define OVERCLIP 1.001f
#define MAXTOUCH 32
#define EV_STEP_4 6
#define EV_STEP_8 7
#define EV_STEP_12 8
#define EV_STEP_16 9
#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)
#define VectorSet(v, x, y, z) ((v)[0] = (x), (v)[1] = (y), (v)[2] = (z))
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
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
    int eventSequence;
    int events[2];
    int eventParms[2];
    int externalEvent;
    int externalEventParm;
    int externalEventTime;
    int clientNum;
} playerState_t;

typedef struct {
    int serverTime;
    unsigned char buttons;
    unsigned char weapon;
    char pad1[2];
    int angles[3];
    signed char forwardmove, rightmove, upmove;
    char pad2;
} usercmd_t;

typedef struct {
    playerState_t *ps;
    usercmd_t cmd;
    int tracemask;
    int debugLevel;
    qboolean noFootsteps;
    qboolean gauntletHit;
    int numtouch;
    int touchents[MAXTOUCH];
    vec3_t mins, maxs;
    int watertype;
    int waterlevel;
    float xyspeed;
    void (*trace)(trace_t *results, const vec3_t start, const vec3_t mins, const vec3_t maxs, const vec3_t end, int passEntityNum, int contentMask);
    int (*pointcontents)(const vec3_t point, int passEntityNum);
} pmove_t;

typedef struct {
    vec3_t forward, right, up;
    float frametime;
    int msec;
    qboolean walking;
    qboolean groundPlane;
    trace_t groundTrace;
    float impactSpeed;
    vec3_t previous_origin;
    vec3_t previous_velocity;
    int previous_waterlevel;
} pml_t;

extern pmove_t *pm;
extern pml_t pml;
extern int c_pmove;

void Com_DPrintf(const char *fmt, ...);
vec_t VectorNormalize(vec3_t v);
vec_t VectorNormalize2(const vec3_t v, vec3_t out);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
void PM_ClipVelocity(vec3_t in, vec3_t normal, vec3_t out, float overbounce);
void PM_AddTouchEnt(int entityNum);
void PM_AddEvent(int newEvent);

qboolean PM_SlideMove(qboolean gravity) {
    int bumpcount, numbumps;
    vec3_t dir;
    float d;
    int numplanes;
    vec3_t planes[MAX_CLIP_PLANES];
    vec3_t primal_velocity;
    vec3_t clipVelocity;
    int i, j, k;
    trace_t trace;
    vec3_t end;
    float time_left;
    float into;
    vec3_t endVelocity;
    vec3_t endClipVelocity;

    numbumps = 4;

    VectorCopy(pm->ps->velocity, primal_velocity);

    if (gravity) {
        VectorCopy(pm->ps->velocity, endVelocity);
        endVelocity[2] -= pm->ps->gravity * pml.frametime;
        pm->ps->velocity[2] = (pm->ps->velocity[2] + endVelocity[2]) * 0.5f;
        primal_velocity[2] = endVelocity[2];
        if (pml.groundPlane) {
            PM_ClipVelocity(pm->ps->velocity, pml.groundTrace.plane.normal, pm->ps->velocity, OVERCLIP);
        }
    }

    time_left = pml.frametime;

    if (pml.groundPlane) {
        numplanes = 1;
        VectorCopy(pml.groundTrace.plane.normal, planes[0]);
    } else {
        numplanes = 0;
    }

    VectorNormalize2(pm->ps->velocity, planes[numplanes]);
    numplanes++;

    for (bumpcount = 0; bumpcount < numbumps; bumpcount++) {
        VectorMA(pm->ps->origin, time_left, pm->ps->velocity, end);

        pm->trace(&trace, pm->ps->origin, pm->mins, pm->maxs, end, pm->ps->clientNum, pm->tracemask);

        if (trace.allsolid) {
            pm->ps->velocity[2] = 0;
            return qtrue;
        }

        if (trace.fraction > 0) {
            VectorCopy(trace.endpos, pm->ps->origin);
        }

        if (trace.fraction == 1) {
            break;
        }

        PM_AddTouchEnt(trace.entityNum);

        time_left -= time_left * trace.fraction;

        if (numplanes >= MAX_CLIP_PLANES) {
            VectorClear(pm->ps->velocity);
            return qtrue;
        }

        for (i = 0; i < numplanes; i++) {
            if (DotProduct(trace.plane.normal, planes[i]) > 0.99f) {
                VectorAdd(trace.plane.normal, pm->ps->velocity, pm->ps->velocity);
                break;
            }
        }
        if (i < numplanes) {
            continue;
        }
        VectorCopy(trace.plane.normal, planes[numplanes]);
        numplanes++;

        for (i = 0; i < numplanes; i++) {
            into = DotProduct(pm->ps->velocity, planes[i]);
            if (into >= 0.1f) {
                continue;
            }

            if (-into > pml.impactSpeed) {
                pml.impactSpeed = -into;
            }

            PM_ClipVelocity(pm->ps->velocity, planes[i], clipVelocity, OVERCLIP);

            PM_ClipVelocity(endVelocity, planes[i], endClipVelocity, OVERCLIP);

            for (j = 0; j < numplanes; j++) {
                if (j == i) {
                    continue;
                }
                if (DotProduct(clipVelocity, planes[j]) >= 0.1f) {
                    continue;
                }

                PM_ClipVelocity(clipVelocity, planes[j], clipVelocity, OVERCLIP);
                PM_ClipVelocity(endClipVelocity, planes[j], endClipVelocity, OVERCLIP);

                if (DotProduct(clipVelocity, planes[i]) >= 0) {
                    continue;
                }

                CrossProduct(planes[i], planes[j], dir);
                VectorNormalize(dir);
                d = DotProduct(dir, pm->ps->velocity);
                VectorScale(dir, d, clipVelocity);

                CrossProduct(planes[i], planes[j], dir);
                VectorNormalize(dir);
                d = DotProduct(dir, endVelocity);
                VectorScale(dir, d, endClipVelocity);

                for (k = 0; k < numplanes; k++) {
                    if (k == i || k == j) {
                        continue;
                    }
                    if (DotProduct(clipVelocity, planes[k]) >= 0.1f) {
                        continue;
                    }

                    VectorClear(pm->ps->velocity);
                    return qtrue;
                }
            }

            VectorCopy(clipVelocity, pm->ps->velocity);
            VectorCopy(endClipVelocity, endVelocity);
            break;
        }
    }

    if (gravity) {
        VectorCopy(endVelocity, pm->ps->velocity);
    }

    if (pm->ps->pm_time) {
        VectorCopy(primal_velocity, pm->ps->velocity);
    }

    return (bumpcount != 0);
}

void PM_StepSlideMove(qboolean gravity) {
    vec3_t start_o, start_v;
    vec3_t down_o, down_v;
    trace_t trace;
    vec3_t up, down;

    VectorCopy(pm->ps->origin, start_o);
    VectorCopy(pm->ps->velocity, start_v);

    if (PM_SlideMove(gravity) == 0) {
        return;
    }

    VectorCopy(start_o, down);
    down[2] -= STEPSIZE;
    pm->trace(&trace, start_o, pm->mins, pm->maxs, down, pm->ps->clientNum, pm->tracemask);
    VectorSet(up, 0, 0, 1);
    if (pm->ps->velocity[2] > 0 && (trace.fraction == 1.0f ||
                                    DotProduct(trace.plane.normal, up) < 0.7f)) {
        return;
    }

    VectorCopy(pm->ps->origin, down_o);
    VectorCopy(pm->ps->velocity, down_v);
    (void)down_o;
    (void)down_v;

    VectorCopy(start_o, up);
    up[2] += STEPSIZE;

    pm->trace(&trace, up, pm->mins, pm->maxs, up, pm->ps->clientNum, pm->tracemask);
    if (trace.allsolid) {
        if (pm->debugLevel) {
            Com_DPrintf("%i:bend can't step\n", c_pmove);
        }
        return;
    }

    VectorCopy(up, pm->ps->origin);
    VectorCopy(start_v, pm->ps->velocity);

    PM_SlideMove(gravity);

    VectorCopy(pm->ps->origin, down);
    down[2] -= STEPSIZE;
    pm->trace(&trace, pm->ps->origin, pm->mins, pm->maxs, down, pm->ps->clientNum, pm->tracemask);
    if (!trace.allsolid) {
        VectorCopy(trace.endpos, pm->ps->origin);
    }
    if (trace.fraction < 1.0f) {
        PM_ClipVelocity(pm->ps->velocity, trace.plane.normal, pm->ps->velocity, OVERCLIP);
    }

    {
        float delta;

        delta = pm->ps->origin[2] - start_o[2];
        if (delta > 2) {
            if (delta < 7) {
                PM_AddEvent(EV_STEP_4);
            } else if (delta < 11) {
                PM_AddEvent(EV_STEP_8);
            } else if (delta < 15) {
                PM_AddEvent(EV_STEP_12);
            } else {
                PM_AddEvent(EV_STEP_16);
            }
        }
        if (pm->debugLevel) {
            Com_DPrintf("%i:stepped\n", c_pmove);
        }
    }
}
