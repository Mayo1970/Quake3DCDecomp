/* cg_marks.c; the 1.17 wall marks, with the DC cg pointer and direct renderer calls. */
#define NULL ((void *)0)
#define MAX_MARK_POLYS 128
#define MAX_VERTS_ON_POLY 10
#define MAX_MARK_FRAGMENTS 128
#define MAX_MARK_POINTS 384
#define MARK_TOTAL_TIME 10000
#define MARK_FADE_TIME 1000
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])

typedef int qboolean;
typedef int qhandle_t;
typedef unsigned char byte;
typedef float vec_t;
typedef vec_t vec3_t[3];

typedef struct {
    vec3_t xyz;
    float st[2];
    byte modulate[4];
} polyVert_t;

typedef struct poly_s {
    qhandle_t hShader;
    int numVerts;
    polyVert_t *verts;
} poly_t;

typedef struct markPoly_s {
    struct markPoly_s *prevMark, *nextMark;
    int time;
    qhandle_t markShader;
    qboolean alphaFade;
    float color[4];
    poly_t poly;
    polyVert_t verts[MAX_VERTS_ON_POLY];
} markPoly_t;

typedef struct {
    int firstPoint;
    int numPoints;
} markFragment_t;

typedef struct {
    char pad[0x19c30];
    int time;
} cg_t;

typedef struct {
    char pad[0x3380];
    qhandle_t energyMarkShader;
} cgs_t;

extern cg_t *g_client;
extern cgs_t g_8c17d7a0;
extern int g_8c228d50;

void *memset(void *dest, int c, unsigned long count);
void fn_8c055d78(void *dest, const void *src, int count);
void ErrorDrop(const char *fmt, ...);
vec_t VectorNormalize2(const vec3_t v, vec3_t out);
void PerpendicularVector(vec3_t dst, const vec3_t src);
void RotatePointAroundVector(vec3_t dst, const vec3_t dir, const vec3_t point, float degrees);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
int R_MarkFragments(int numPoints, const vec3_t *points, const vec3_t projection,
                int maxPoints, vec3_t pointBuffer, int maxFragments, markFragment_t *fragmentBuffer);
void RE_AddPolyToScene(qhandle_t hShader, int numVerts, const polyVert_t *verts);

markPoly_t cg_markPolys[MAX_MARK_POLYS];
markPoly_t cg_activeMarkPolys;
markPoly_t *cg_freeMarkPolys;

void CG_InitMarkPolys(void)
{
    int i;

    memset(cg_markPolys, 0, sizeof(cg_markPolys));

    cg_activeMarkPolys.nextMark = &cg_activeMarkPolys;
    cg_activeMarkPolys.prevMark = &cg_activeMarkPolys;
    cg_freeMarkPolys = cg_markPolys;
    for (i = 0; i < MAX_MARK_POLYS - 1; i++) {
        cg_markPolys[i].nextMark = &cg_markPolys[i + 1];
    }
}

void CG_FreeMarkPoly(markPoly_t *le)
{
    if (!le->prevMark) {
        ErrorDrop("CG_FreeLocalEntity: not active");
    }

    le->prevMark->nextMark = le->nextMark;
    le->nextMark->prevMark = le->prevMark;

    le->nextMark = cg_freeMarkPolys;
    cg_freeMarkPolys = le;
}

markPoly_t *CG_AllocMark(void)
{
    markPoly_t *le;
    int time;

    if (!cg_freeMarkPolys) {
        time = cg_activeMarkPolys.prevMark->time;
        while (cg_activeMarkPolys.prevMark && time == cg_activeMarkPolys.prevMark->time) {
            CG_FreeMarkPoly(cg_activeMarkPolys.prevMark);
        }
    }

    le = cg_freeMarkPolys;
    cg_freeMarkPolys = cg_freeMarkPolys->nextMark;

    memset(le, 0, sizeof(*le));

    le->nextMark = cg_activeMarkPolys.nextMark;
    le->prevMark = &cg_activeMarkPolys;
    cg_activeMarkPolys.nextMark->prevMark = le;
    cg_activeMarkPolys.nextMark = le;
    return le;
}

void CG_ImpactMark(qhandle_t markShader, const vec3_t origin, const vec3_t dir,
                   float orientation, float red, float green, float blue, float alpha,
                   qboolean alphaFade, float radius, qboolean temporary)
{
    vec3_t axis[3];
    float texCoordScale;
    vec3_t originalPoints[4];
    byte colors[4];
    int i, j;
    int numFragments;
    markFragment_t markFragments[MAX_MARK_FRAGMENTS], *mf;
    vec3_t markPoints[MAX_MARK_POINTS];
    vec3_t projection;

    if (!g_8c228d50) {
        return;
    }

    if (radius <= 0) {
        ErrorDrop("CG_ImpactMark called with <= 0 radius");
    }

    VectorNormalize2(dir, axis[0]);
    PerpendicularVector(axis[1], axis[0]);
    RotatePointAroundVector(axis[2], axis[0], axis[1], orientation);
    CrossProduct(axis[0], axis[2], axis[1]);

    texCoordScale = 0.5 * 1.0 / radius;

    for (i = 0; i < 3; i++) {
        originalPoints[0][i] = origin[i] - radius * axis[1][i] - radius * axis[2][i];
        originalPoints[1][i] = origin[i] + radius * axis[1][i] - radius * axis[2][i];
        originalPoints[2][i] = origin[i] + radius * axis[1][i] + radius * axis[2][i];
        originalPoints[3][i] = origin[i] - radius * axis[1][i] + radius * axis[2][i];
    }

    VectorScale(dir, -20, projection)
    numFragments = R_MarkFragments(4, (void *)originalPoints,
                               projection, MAX_MARK_POINTS, markPoints[0],
                               MAX_MARK_FRAGMENTS, markFragments);

    colors[0] = red * 255;
    colors[1] = green * 255;
    colors[2] = blue * 255;
    colors[3] = alpha * 255;

    for (i = 0, mf = markFragments; i < numFragments; i++, mf++) {
        polyVert_t *v;
        polyVert_t verts[MAX_VERTS_ON_POLY];
        markPoly_t *mark;

        if (mf->numPoints > MAX_VERTS_ON_POLY) {
            mf->numPoints = MAX_VERTS_ON_POLY;
        }
        for (j = 0, v = verts; j < mf->numPoints; j++, v++) {
            vec3_t delta;

            VectorAdd(markPoints[mf->firstPoint + j], dir, v->xyz);

            VectorSubtract(v->xyz, origin, delta);
            v->st[0] = 0.5 + DotProduct(delta, axis[1]) * texCoordScale;
            v->st[1] = 0.5 + DotProduct(delta, axis[2]) * texCoordScale;
            *(int *)v->modulate = *(int *)colors;
        }

        if (temporary) {
            RE_AddPolyToScene(markShader, mf->numPoints, verts);
            continue;
        }

        mark = CG_AllocMark();
        mark->time = g_client->time;
        mark->alphaFade = alphaFade;
        mark->markShader = markShader;
        mark->poly.numVerts = mf->numPoints;
        mark->color[0] = red;
        mark->color[1] = green;
        mark->color[2] = blue;
        mark->color[3] = alpha;
        fn_8c055d78(mark->verts, verts, mf->numPoints * sizeof(verts[0]));
    }
}

void CG_AddMarks(void)
{
    int j;
    markPoly_t *mp, *next;
    int t;
    int fade;

    if (!g_8c228d50) {
        return;
    }

    mp = cg_activeMarkPolys.nextMark;
    for (; mp != &cg_activeMarkPolys; mp = next) {
        next = mp->nextMark;

        if (g_client->time > mp->time + MARK_TOTAL_TIME) {
            CG_FreeMarkPoly(mp);
            continue;
        }

        if (mp->markShader == g_8c17d7a0.energyMarkShader) {
            fade = 450 - 450 * ((g_client->time - mp->time) / 3000.0);
            if (fade < 255) {
                if (fade < 0) {
                    fade = 0;
                }
                if (mp->verts[0].modulate[0] != 0) {
                    for (j = 0; j < mp->poly.numVerts; j++) {
                        mp->verts[j].modulate[0] = mp->color[0] * fade;
                        mp->verts[j].modulate[1] = mp->color[1] * fade;
                        mp->verts[j].modulate[2] = mp->color[2] * fade;
                    }
                }
            }
        }

        t = mp->time + MARK_TOTAL_TIME - g_client->time;
        if (t < MARK_FADE_TIME) {
            fade = 255 * t / MARK_FADE_TIME;
            if (mp->alphaFade) {
                for (j = 0; j < mp->poly.numVerts; j++) {
                    mp->verts[j].modulate[3] = fade;
                }
            } else {
                for (j = 0; j < mp->poly.numVerts; j++) {
                    mp->verts[j].modulate[0] = mp->color[0] * fade;
                    mp->verts[j].modulate[1] = mp->color[1] * fade;
                    mp->verts[j].modulate[2] = mp->color[2] * fade;
                }
            }
        }

        RE_AddPolyToScene(mp->markShader, mp->poly.numVerts, mp->verts);
    }
}
