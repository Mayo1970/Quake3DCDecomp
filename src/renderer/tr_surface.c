/* tr_surface.c; the DC renderer back end: adds surfaces to tess, or draws them directly, as with beams. */
#define ERR_DROP 1

#define SHADER_MAX_VERTEXES 1000
#define SHADER_MAX_INDEXES (6 * SHADER_MAX_VERTEXES)
#define MAX_GRID_SIZE 65
#define VERTEXSIZE 8
#define FUNCTABLE_SIZE 1024
#define FUNCTABLE_MASK (FUNCTABLE_SIZE - 1)
#define MD3_XYZ_SCALE (1.0 / 64)

#define RT_SPRITE 2
#define RT_BEAM 3
#define RT_RAIL_CORE 4
#define RT_RAIL_RINGS 5
#define RT_LIGHTNING 6

#define GL_LINES 1
#define GL_TRIANGLE_STRIP 5
#define GLS_SRCBLEND_ONE 0x2
#define GLS_DSTBLEND_ONE 0x20

typedef float vec_t;
typedef vec_t vec2_t[2];
typedef vec_t vec3_t[3];
typedef vec_t vec4_t[4];
typedef unsigned char byte;
typedef unsigned char color4ub_t[4];
typedef int qboolean;
typedef int surfaceType_t;

typedef struct cvar_s {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct {
    vec3_t normal;
    float dist;
    unsigned char type;
    unsigned char signbits;
    unsigned char pad[2];
} cplane_t;

typedef struct {
    vec3_t origin;
    vec3_t axis[3];
    vec3_t viewOrigin;
    float modelMatrix[16];
} orientationr_t;

typedef struct {
    orientationr_t or;
    orientationr_t world;
    vec3_t pvsOrigin;
    qboolean isPortal;
    qboolean isMirror;
    char pad268[212];
} viewParms_t;

typedef struct {
    int reType;
    int renderfx;
    int hModel;
    vec3_t lightingOrigin;
    float shadowPlane;
    vec3_t axis[3];
    qboolean nonNormalizedAxes;
    vec3_t origin;
    int frame;
    vec3_t oldorigin;
    int oldframe;
    float backlerp;
    int skinNum;
    int customSkin;
    int customShader;
    byte shaderRGBA[4];
    float shaderTexCoord[2];
    float shaderTime;
    float radius;
    float rotation;
} refEntity_t;

typedef struct {
    refEntity_t e;
} trRefEntity_t;

typedef struct {
    char refdef[424];
    viewParms_t viewParms;
    char pad904[12];
    orientationr_t or;
    char pad1040[52];
    trRefEntity_t *currentEntity;
} backEndState_t;

typedef struct {
    char pad0[56];
    void *whiteImage;
    char pad60[27008];
    float sinTable[FUNCTABLE_SIZE];
} trGlobals_t;

typedef struct {
    char pad0[168];
    qboolean needsNormal;
} shader_t;

typedef struct {
    vec2_t colors;
} stageVars_t;

typedef struct {
    unsigned indexes[SHADER_MAX_INDEXES];
    vec4_t xyz[SHADER_MAX_VERTEXES];
    vec4_t normal[SHADER_MAX_VERTEXES];
    vec2_t texCoords[SHADER_MAX_VERTEXES][2];
    color4ub_t vertexColors[SHADER_MAX_VERTEXES];
    int vertexDlightBits[SHADER_MAX_VERTEXES];
    char svars[20000];
    shader_t *shader;
    int fogNum;
    int dlightBits;
    int numIndexes;
    int numVertexes;
} shaderCommands_t;

typedef struct {
    vec3_t xyz;
    float st[2];
    float lightmap[2];
    vec3_t normal;
    byte color[4];
} drawVert_t;

typedef struct {
    vec3_t xyz;
    float st[2];
    byte modulate[4];
} polyVert_t;

typedef struct {
    surfaceType_t surfaceType;
    int hShader;
    int fogIndex;
    int numVerts;
    polyVert_t *verts;
} srfPoly_t;

typedef struct {
    surfaceType_t surfaceType;
    int dlightBits;
    vec3_t bounds[2];
    vec3_t localOrigin;
    float radius;
    int numIndexes;
    int *indexes;
    int numVerts;
    drawVert_t *verts;
} srfTriangles_t;

typedef struct {
    surfaceType_t surfaceType;
    cplane_t plane;
    int dlightBits;
    int numPoints;
    int numIndices;
    int ofsIndices;
    float points[1][VERTEXSIZE];
} srfSurfaceFace_t;

typedef struct {
    surfaceType_t surfaceType;
    int dlightBits;
    vec3_t meshBounds[2];
    vec3_t localOrigin;
    float meshRadius;
    vec3_t lodOrigin;
    float lodRadius;
    int width;
    int height;
    float *widthLodError;
    float *heightLodError;
    drawVert_t verts[1];
} srfGridMesh_t;

typedef struct {
    surfaceType_t surfaceType;
} srfFlare_t;

typedef struct {
    surfaceType_t surfaceType;
} srfDisplayList_t;

typedef struct {
    int ident;
    char name[64];
    int flags;
    int numFrames;
    int numShaders;
    int numVerts;
    int numTriangles;
    int ofsTriangles;
    int ofsShaders;
    int ofsSt;
    int ofsXyzNormals;
    int ofsEnd;
} md3Surface_t;

extern backEndState_t g_8c3ef03c;
#define backEnd g_8c3ef03c
extern shaderCommands_t g_8c4b49e0;
#define tess g_8c4b49e0
extern trGlobals_t g_8c4a83ec;
#define tr g_8c4a83ec

extern cvar_t *r_railWidth;
extern cvar_t *r_railCoreWidth;
extern cvar_t *r_railSegmentLength;
extern cvar_t *r_lodCurveError;
extern vec3_t vec3_origin;

void Com_DPrintf(const char *fmt, ...);
void Com_Error(int code, const char *fmt, ...);
vec_t VectorNormalize(vec3_t v);
void CrossProduct(const vec3_t v1, const vec3_t v2, vec3_t cross);
void PerpendicularVector(vec3_t dst, const vec3_t src);
void RotatePointAroundVector(vec3_t dst, const vec3_t dir, const vec3_t point, float degrees);
void MakeNormalVectors(const vec3_t forward, vec3_t right, vec3_t up);
void _builtin_fsca(long angle, float *sinv, float *cosv);
void fn_8c088904(void);
void fn_8c087436(shader_t *shader, int fogNum);
void GL_Bind(void *image);
void GL_State(unsigned long stateBits);
void fn_8c056a8e(float width);
void fn_8c05630c(int mode);
void fn_8c056396(float r, float g, float b);
void fn_8c057306(float x, float y, float z);
void fn_8c0573a4(const float *v);
void fn_8c056794(void);

#define RB_EndSurface fn_8c088904
#define RB_BeginSurface fn_8c087436
#define qglLineWidth fn_8c056a8e
#define qglBegin fn_8c05630c
#define qglColor3f fn_8c056396
#define qglVertex3f fn_8c057306
#define qglVertex3fv fn_8c0573a4
#define qglEnd fn_8c056794

#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorAdd(a, b, c) ((c)[0] = (a)[0] + (b)[0], (c)[1] = (a)[1] + (b)[1], (c)[2] = (a)[2] + (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}

#define RB_CHECKOVERFLOW(v, i) if (tess.numVertexes + (v) >= SHADER_MAX_VERTEXES || tess.numIndexes + (i) >= SHADER_MAX_INDEXES) {RB_CheckOverflow(v, i);}

void RB_CheckOverflow(int verts, int indexes)
{
    if (tess.numVertexes + verts < SHADER_MAX_VERTEXES
        && tess.numIndexes + indexes < SHADER_MAX_INDEXES) {
        return;
    }

    RB_EndSurface();

    if (verts >= SHADER_MAX_VERTEXES) {
        Com_Error(ERR_DROP, "RB_CheckOverflow: verts > MAX (%d > %d)", verts, SHADER_MAX_VERTEXES);
    }
    if (indexes >= SHADER_MAX_INDEXES) {
        Com_Error(ERR_DROP, "RB_CheckOverflow: indices > MAX (%d > %d)", indexes, SHADER_MAX_INDEXES);
    }

    RB_BeginSurface(tess.shader, tess.fogNum);
}

void RB_AddQuadStampExt(vec3_t origin, vec3_t left, vec3_t up, byte *color, float s1, float t1, float s2, float t2)
{
    vec3_t normal;
    int ndx;

    RB_CHECKOVERFLOW(4, 6);

    ndx = tess.numVertexes;

    tess.indexes[tess.numIndexes] = ndx;
    tess.indexes[tess.numIndexes + 1] = ndx + 1;
    tess.indexes[tess.numIndexes + 2] = ndx + 3;

    tess.indexes[tess.numIndexes + 3] = ndx + 3;
    tess.indexes[tess.numIndexes + 4] = ndx + 1;
    tess.indexes[tess.numIndexes + 5] = ndx + 2;

    tess.xyz[ndx][0] = origin[0] + left[0] + up[0];
    tess.xyz[ndx][1] = origin[1] + left[1] + up[1];
    tess.xyz[ndx][2] = origin[2] + left[2] + up[2];

    tess.xyz[ndx + 1][0] = origin[0] - left[0] + up[0];
    tess.xyz[ndx + 1][1] = origin[1] - left[1] + up[1];
    tess.xyz[ndx + 1][2] = origin[2] - left[2] + up[2];

    tess.xyz[ndx + 2][0] = origin[0] - left[0] - up[0];
    tess.xyz[ndx + 2][1] = origin[1] - left[1] - up[1];
    tess.xyz[ndx + 2][2] = origin[2] - left[2] - up[2];

    tess.xyz[ndx + 3][0] = origin[0] + left[0] - up[0];
    tess.xyz[ndx + 3][1] = origin[1] + left[1] - up[1];
    tess.xyz[ndx + 3][2] = origin[2] + left[2] - up[2];

    VectorSubtract(vec3_origin, backEnd.viewParms.or.axis[0], normal);

    tess.normal[ndx][0] = tess.normal[ndx + 1][0] = tess.normal[ndx + 2][0] = tess.normal[ndx + 3][0] = normal[0];
    tess.normal[ndx][1] = tess.normal[ndx + 1][1] = tess.normal[ndx + 2][1] = tess.normal[ndx + 3][1] = normal[1];
    tess.normal[ndx][2] = tess.normal[ndx + 1][2] = tess.normal[ndx + 2][2] = tess.normal[ndx + 3][2] = normal[2];

    tess.texCoords[ndx][0][0] = tess.texCoords[ndx][1][0] = s1;
    tess.texCoords[ndx][0][1] = tess.texCoords[ndx][1][1] = t1;

    tess.texCoords[ndx + 1][0][0] = tess.texCoords[ndx + 1][1][0] = s2;
    tess.texCoords[ndx + 1][0][1] = tess.texCoords[ndx + 1][1][1] = t1;

    tess.texCoords[ndx + 2][0][0] = tess.texCoords[ndx + 2][1][0] = s2;
    tess.texCoords[ndx + 2][0][1] = tess.texCoords[ndx + 2][1][1] = t2;

    tess.texCoords[ndx + 3][0][0] = tess.texCoords[ndx + 3][1][0] = s1;
    tess.texCoords[ndx + 3][0][1] = tess.texCoords[ndx + 3][1][1] = t2;

    *(unsigned int *)&tess.vertexColors[ndx] =
    *(unsigned int *)&tess.vertexColors[ndx + 1] =
    *(unsigned int *)&tess.vertexColors[ndx + 2] =
    *(unsigned int *)&tess.vertexColors[ndx + 3] =
        *(unsigned int *)color;

    tess.numVertexes += 4;
    tess.numIndexes += 6;
}

void RB_AddQuadStamp(vec3_t origin, vec3_t left, vec3_t up, byte *color)
{
    RB_AddQuadStampExt(origin, left, up, color, 0, 0, 1, 1);
}

static void RB_SurfaceSprite(void)
{
    vec3_t left, up;
    float radius;

    radius = backEnd.currentEntity->e.radius;
    if (backEnd.currentEntity->e.rotation == 0) {
        VectorScale(backEnd.viewParms.or.axis[1], radius, left);
        VectorScale(backEnd.viewParms.or.axis[2], radius, up);
    } else {
        float s, c;

        _builtin_fsca((long)(backEnd.currentEntity->e.rotation * (65536.0f / 360.0f)), &s, &c);

        VectorScale(backEnd.viewParms.or.axis[1], c * radius, left);
        VectorMA(left, -s * radius, backEnd.viewParms.or.axis[2], left);

        VectorScale(backEnd.viewParms.or.axis[2], c * radius, up);
        VectorMA(up, s * radius, backEnd.viewParms.or.axis[1], up);
    }
    if (backEnd.viewParms.isMirror) {
        VectorSubtract(vec3_origin, left, left);
    }

    RB_AddQuadStamp(backEnd.currentEntity->e.origin, left, up, backEnd.currentEntity->e.shaderRGBA);
}

void RB_SurfacePolychain(srfPoly_t *p)
{
    int i;
    int numv;

    RB_CHECKOVERFLOW(p->numVerts, 3 * (p->numVerts - 2));

    numv = tess.numVertexes;
    for (i = 0; i < p->numVerts; i++) {
        VectorCopy(p->verts[i].xyz, tess.xyz[numv]);
        tess.texCoords[numv][0][0] = p->verts[i].st[0];
        tess.texCoords[numv][0][1] = p->verts[i].st[1];
        *(int *)&tess.vertexColors[numv] = *(int *)p->verts[i].modulate;

        numv++;
    }

    for (i = 0; i < p->numVerts - 2; i++) {
        tess.indexes[tess.numIndexes + 0] = tess.numVertexes;
        tess.indexes[tess.numIndexes + 1] = tess.numVertexes + i + 1;
        tess.indexes[tess.numIndexes + 2] = tess.numVertexes + i + 2;
        tess.numIndexes += 3;
    }

    tess.numVertexes = numv;
}

void RB_SurfaceTriangles(srfTriangles_t *srf)
{
    int i;
    drawVert_t *dv;
    float *xyz, *normal, *texCoords;
    byte *color;
    int dlightBits;
    qboolean needsNormal;

    dlightBits = srf->dlightBits;
    tess.dlightBits |= dlightBits;

    RB_CHECKOVERFLOW(srf->numVerts, srf->numIndexes);

    for (i = 0; i < srf->numIndexes; i += 3) {
        tess.indexes[tess.numIndexes + i + 0] = tess.numVertexes + srf->indexes[i + 0];
        tess.indexes[tess.numIndexes + i + 1] = tess.numVertexes + srf->indexes[i + 1];
        tess.indexes[tess.numIndexes + i + 2] = tess.numVertexes + srf->indexes[i + 2];
    }
    tess.numIndexes += srf->numIndexes;

    dv = srf->verts;
    xyz = tess.xyz[tess.numVertexes];
    normal = tess.normal[tess.numVertexes];
    texCoords = tess.texCoords[tess.numVertexes][0];
    color = tess.vertexColors[tess.numVertexes];
    needsNormal = tess.shader->needsNormal;

    for (i = 0; i < srf->numVerts; i++, dv++, xyz += 4, normal += 4, texCoords += 4, color += 4) {
        xyz[0] = dv->xyz[0];
        xyz[1] = dv->xyz[1];
        xyz[2] = dv->xyz[2];

        if (needsNormal) {
            normal[0] = dv->normal[0];
            normal[1] = dv->normal[1];
            normal[2] = dv->normal[2];
        }

        texCoords[0] = dv->st[0];
        texCoords[1] = dv->st[1];

        texCoords[2] = dv->lightmap[0];
        texCoords[3] = dv->lightmap[1];

        *(int *)color = *(int *)dv->color;
    }

    for (i = 0; i < srf->numVerts; i++) {
        tess.vertexDlightBits[tess.numVertexes + i] = dlightBits;
    }

    tess.numVertexes += srf->numVerts;
}

#define NUM_BEAM_SEGS 6

void RB_SurfaceBeam(void)
{
    refEntity_t *e;
    int i;
    vec3_t perpvec;
    vec3_t direction, normalized_direction;
    vec3_t start_points[NUM_BEAM_SEGS], end_points[NUM_BEAM_SEGS];
    vec3_t oldorigin, origin;

    e = &backEnd.currentEntity->e;

    oldorigin[0] = e->oldorigin[0];
    oldorigin[1] = e->oldorigin[1];
    oldorigin[2] = e->oldorigin[2];

    origin[0] = e->origin[0];
    origin[1] = e->origin[1];
    origin[2] = e->origin[2];

    normalized_direction[0] = direction[0] = oldorigin[0] - origin[0];
    normalized_direction[1] = direction[1] = oldorigin[1] - origin[1];
    normalized_direction[2] = direction[2] = oldorigin[2] - origin[2];

    if (VectorNormalize(normalized_direction) == 0)
        return;

    PerpendicularVector(perpvec, normalized_direction);

    VectorScale(perpvec, 4, perpvec);

    for (i = 0; i < NUM_BEAM_SEGS; i++) {
        RotatePointAroundVector(start_points[i], normalized_direction, perpvec, (360.0 / NUM_BEAM_SEGS) * i);
        VectorAdd(start_points[i], direction, end_points[i]);
    }

    GL_Bind(tr.whiteImage);

    GL_State(GLS_SRCBLEND_ONE | GLS_DSTBLEND_ONE);

    qglColor3f(1, 0, 0);

    qglBegin(GL_TRIANGLE_STRIP);
    for (i = 0; i <= NUM_BEAM_SEGS; i++) {
        qglVertex3fv(start_points[i % NUM_BEAM_SEGS]);
        qglVertex3fv(end_points[i % NUM_BEAM_SEGS]);
    }
    qglEnd();
}

static void DoRailCore(const vec3_t start, const vec3_t end, const vec3_t up, float len, float spanWidth)
{
    float spanWidth2;
    int vbase;
    float t = len / 256.0f;

    vbase = tess.numVertexes;

    spanWidth2 = -spanWidth;

    VectorMA(start, spanWidth, up, tess.xyz[tess.numVertexes]);
    tess.texCoords[tess.numVertexes][0][0] = 0;
    tess.texCoords[tess.numVertexes][0][1] = 0;
    tess.vertexColors[tess.numVertexes][0] = backEnd.currentEntity->e.shaderRGBA[0] * 0.25;
    tess.vertexColors[tess.numVertexes][1] = backEnd.currentEntity->e.shaderRGBA[1] * 0.25;
    tess.vertexColors[tess.numVertexes][2] = backEnd.currentEntity->e.shaderRGBA[2] * 0.25;
    tess.numVertexes++;

    VectorMA(start, spanWidth2, up, tess.xyz[tess.numVertexes]);
    tess.texCoords[tess.numVertexes][0][0] = 0;
    tess.texCoords[tess.numVertexes][0][1] = 1;
    tess.vertexColors[tess.numVertexes][0] = backEnd.currentEntity->e.shaderRGBA[0];
    tess.vertexColors[tess.numVertexes][1] = backEnd.currentEntity->e.shaderRGBA[1];
    tess.vertexColors[tess.numVertexes][2] = backEnd.currentEntity->e.shaderRGBA[2];
    tess.numVertexes++;

    VectorMA(end, spanWidth, up, tess.xyz[tess.numVertexes]);

    tess.texCoords[tess.numVertexes][0][0] = t;
    tess.texCoords[tess.numVertexes][0][1] = 0;
    tess.vertexColors[tess.numVertexes][0] = backEnd.currentEntity->e.shaderRGBA[0];
    tess.vertexColors[tess.numVertexes][1] = backEnd.currentEntity->e.shaderRGBA[1];
    tess.vertexColors[tess.numVertexes][2] = backEnd.currentEntity->e.shaderRGBA[2];
    tess.numVertexes++;

    VectorMA(end, spanWidth2, up, tess.xyz[tess.numVertexes]);
    tess.texCoords[tess.numVertexes][0][0] = t;
    tess.texCoords[tess.numVertexes][0][1] = 1;
    tess.vertexColors[tess.numVertexes][0] = backEnd.currentEntity->e.shaderRGBA[0];
    tess.vertexColors[tess.numVertexes][1] = backEnd.currentEntity->e.shaderRGBA[1];
    tess.vertexColors[tess.numVertexes][2] = backEnd.currentEntity->e.shaderRGBA[2];
    tess.numVertexes++;

    tess.indexes[tess.numIndexes++] = vbase;
    tess.indexes[tess.numIndexes++] = vbase + 1;
    tess.indexes[tess.numIndexes++] = vbase + 2;

    tess.indexes[tess.numIndexes++] = vbase + 2;
    tess.indexes[tess.numIndexes++] = vbase + 1;
    tess.indexes[tess.numIndexes++] = vbase + 3;
}

static void DoRailDiscs(int numSegs, const vec3_t start, const vec3_t dir, const vec3_t right, const vec3_t up)
{
    int i;
    vec3_t pos[4];
    vec3_t v;
    int spanWidth = r_railWidth->integer;
    float c, s;
    float scale;

    if (numSegs > 1)
        numSegs--;
    if (!numSegs)
        return;

    scale = 0.25;

    for (i = 0; i < 4; i++) {
        _builtin_fsca(8192 + i * 16384, &s, &c);
        v[0] = (right[0] * c + up[0] * s) * spanWidth * scale;
        v[1] = (right[1] * c + up[1] * s) * spanWidth * scale;
        v[2] = (right[2] * c + up[2] * s) * spanWidth * scale;
        VectorAdd(start, v, pos[i]);

        if (numSegs > 1) {
            VectorAdd(pos[i], dir, pos[i]);
        }
    }

    for (i = 0; i < numSegs; i++) {
        int j;

        RB_CHECKOVERFLOW(4, 6);

        for (j = 0; j < 4; j++) {
            VectorCopy(pos[j], tess.xyz[tess.numVertexes]);
            tess.texCoords[tess.numVertexes][0][0] = (j < 2);
            tess.texCoords[tess.numVertexes][0][1] = (j && j != 3);
            tess.vertexColors[tess.numVertexes][0] = backEnd.currentEntity->e.shaderRGBA[0];
            tess.vertexColors[tess.numVertexes][1] = backEnd.currentEntity->e.shaderRGBA[1];
            tess.vertexColors[tess.numVertexes][2] = backEnd.currentEntity->e.shaderRGBA[2];
            tess.numVertexes++;

            VectorAdd(pos[j], dir, pos[j]);
        }

        tess.indexes[tess.numIndexes++] = tess.numVertexes - 4 + 0;
        tess.indexes[tess.numIndexes++] = tess.numVertexes - 4 + 1;
        tess.indexes[tess.numIndexes++] = tess.numVertexes - 4 + 3;
        tess.indexes[tess.numIndexes++] = tess.numVertexes - 4 + 3;
        tess.indexes[tess.numIndexes++] = tess.numVertexes - 4 + 1;
        tess.indexes[tess.numIndexes++] = tess.numVertexes - 4 + 2;
    }
}

void RB_SurfaceRailRings(void)
{
    refEntity_t *e;
    int numSegs;
    int len;
    vec3_t vec;
    vec3_t right, up;
    vec3_t start, end;

    e = &backEnd.currentEntity->e;

    VectorCopy(e->oldorigin, start);
    VectorCopy(e->origin, end);

    VectorSubtract(end, start, vec);
    len = VectorNormalize(vec);
    MakeNormalVectors(vec, right, up);
    numSegs = (len) / r_railSegmentLength->value;
    if (numSegs <= 0) {
        numSegs = 1;
    }

    VectorScale(vec, r_railSegmentLength->value, vec);

    DoRailDiscs(numSegs, start, vec, right, up);
}

void RB_SurfaceRailCore(void)
{
    refEntity_t *e;
    int len;
    vec3_t right;
    vec3_t vec;
    vec3_t start, end;
    vec3_t v1, v2;

    e = &backEnd.currentEntity->e;

    VectorCopy(e->oldorigin, start);
    VectorCopy(e->origin, end);

    VectorSubtract(end, start, vec);
    len = VectorNormalize(vec);

    VectorSubtract(start, backEnd.viewParms.or.origin, v1);
    VectorNormalize(v1);
    VectorSubtract(end, backEnd.viewParms.or.origin, v2);
    VectorNormalize(v2);
    CrossProduct(v1, v2, right);
    VectorNormalize(right);

    DoRailCore(start, end, right, len, r_railCoreWidth->integer);
}

void RB_SurfaceLightningBolt(void)
{
    refEntity_t *e;
    int len;
    vec3_t right;
    vec3_t vec;
    vec3_t start, end;
    vec3_t v1, v2;
    int i;

    e = &backEnd.currentEntity->e;

    VectorCopy(e->oldorigin, end);
    VectorCopy(e->origin, start);

    VectorSubtract(end, start, vec);
    len = VectorNormalize(vec);

    VectorSubtract(start, backEnd.viewParms.or.origin, v1);
    VectorNormalize(v1);
    VectorSubtract(end, backEnd.viewParms.or.origin, v2);
    VectorNormalize(v2);
    CrossProduct(v1, v2, right);
    VectorNormalize(right);

    for (i = 0; i < 4; i++) {
        vec3_t temp;

        DoRailCore(start, end, right, len, 8);
        RotatePointAroundVector(temp, vec, right, 45);
        VectorCopy(temp, right);
    }
}

static void LerpMeshVertexes(md3Surface_t *surf, float backlerp)
{
    short *oldXyz, *newXyz, *oldNormals, *newNormals;
    float *outXyz, *outNormal;
    float oldXyzScale, newXyzScale;
    float oldNormalScale, newNormalScale;
    int vertNum;
    unsigned lat, lng;
    int numVerts;

    outXyz = tess.xyz[tess.numVertexes];
    outNormal = tess.normal[tess.numVertexes];

    newXyz = (short *)((byte *)surf + surf->ofsXyzNormals)
        + (backEnd.currentEntity->e.frame * surf->numVerts * 4);
    newNormals = newXyz + 3;

    newXyzScale = MD3_XYZ_SCALE * (1.0 - backlerp);
    newNormalScale = 1.0 - backlerp;

    numVerts = surf->numVerts;

    if (backlerp == 0) {
        for (vertNum = 0; vertNum < numVerts; vertNum++,
            newXyz += 4, newNormals += 4,
            outXyz += 4, outNormal += 4) {

            outXyz[0] = newXyz[0] * newXyzScale;
            outXyz[1] = newXyz[1] * newXyzScale;
            outXyz[2] = newXyz[2] * newXyzScale;

            lat = (newNormals[0] >> 8) & 0xff;
            lng = (newNormals[0] & 0xff);
            lat *= (FUNCTABLE_SIZE / 256);
            lng *= (FUNCTABLE_SIZE / 256);

            outNormal[0] = tr.sinTable[(lat + (FUNCTABLE_SIZE / 4)) & FUNCTABLE_MASK] * tr.sinTable[lng];
            outNormal[1] = tr.sinTable[lat] * tr.sinTable[lng];
            outNormal[2] = tr.sinTable[(lng + (FUNCTABLE_SIZE / 4)) & FUNCTABLE_MASK];
        }
    } else {
        oldXyz = (short *)((byte *)surf + surf->ofsXyzNormals)
            + (backEnd.currentEntity->e.oldframe * surf->numVerts * 4);
        oldNormals = oldXyz + 3;

        oldXyzScale = MD3_XYZ_SCALE * backlerp;
        oldNormalScale = backlerp;

        for (vertNum = 0; vertNum < numVerts; vertNum++,
            oldXyz += 4, newXyz += 4, oldNormals += 4, newNormals += 4,
            outXyz += 4, outNormal += 4) {
            vec3_t uncompressedOldNormal, uncompressedNewNormal;

            outXyz[0] = oldXyz[0] * oldXyzScale + newXyz[0] * newXyzScale;
            outXyz[1] = oldXyz[1] * oldXyzScale + newXyz[1] * newXyzScale;
            outXyz[2] = oldXyz[2] * oldXyzScale + newXyz[2] * newXyzScale;

            lat = (newNormals[0] >> 8) & 0xff;
            lng = (newNormals[0] & 0xff);
            lat *= 4;
            lng *= 4;
            uncompressedNewNormal[0] = tr.sinTable[(lat + (FUNCTABLE_SIZE / 4)) & FUNCTABLE_MASK] * tr.sinTable[lng];
            uncompressedNewNormal[1] = tr.sinTable[lat] * tr.sinTable[lng];
            uncompressedNewNormal[2] = tr.sinTable[(lng + (FUNCTABLE_SIZE / 4)) & FUNCTABLE_MASK];

            lat = (oldNormals[0] >> 8) & 0xff;
            lng = (oldNormals[0] & 0xff);
            lat *= 4;
            lng *= 4;

            uncompressedOldNormal[0] = tr.sinTable[(lat + (FUNCTABLE_SIZE / 4)) & FUNCTABLE_MASK] * tr.sinTable[lng];
            uncompressedOldNormal[1] = tr.sinTable[lat] * tr.sinTable[lng];
            uncompressedOldNormal[2] = tr.sinTable[(lng + (FUNCTABLE_SIZE / 4)) & FUNCTABLE_MASK];

            outNormal[0] = uncompressedOldNormal[0] * oldNormalScale + uncompressedNewNormal[0] * newNormalScale;
            outNormal[1] = uncompressedOldNormal[1] * oldNormalScale + uncompressedNewNormal[1] * newNormalScale;
            outNormal[2] = uncompressedOldNormal[2] * oldNormalScale + uncompressedNewNormal[2] * newNormalScale;

            VectorNormalize(outNormal);
        }
    }
}

void RB_SurfaceMesh(md3Surface_t *surface)
{
    int j;
    float backlerp;
    int *triangles;
    float *texCoords;
    int indexes;
    int Bob, Doug;
    int numVerts;

    if (backEnd.currentEntity->e.oldframe == backEnd.currentEntity->e.frame) {
        backlerp = 0;
    } else {
        backlerp = backEnd.currentEntity->e.backlerp;
    }

    RB_CHECKOVERFLOW(surface->numVerts, surface->numTriangles * 3);

    LerpMeshVertexes(surface, backlerp);

    triangles = (int *)((byte *)surface + surface->ofsTriangles);
    indexes = surface->numTriangles * 3;
    Bob = tess.numIndexes;
    Doug = tess.numVertexes;
    for (j = 0; j < indexes; j++) {
        tess.indexes[Bob + j] = Doug + triangles[j];
    }
    tess.numIndexes += indexes;

    texCoords = (float *)((byte *)surface + surface->ofsSt);

    numVerts = surface->numVerts;
    for (j = 0; j < numVerts; j++) {
        tess.texCoords[Doug + j][0][0] = texCoords[j * 2 + 0];
        tess.texCoords[Doug + j][0][1] = texCoords[j * 2 + 1];
    }

    tess.numVertexes += surface->numVerts;
}

void RB_SurfaceFace(srfSurfaceFace_t *surf)
{
    int i;
    unsigned *indices, *tessIndexes;
    float *v;
    float *normal;
    int ndx;
    int Bob;
    int numPoints;
    int dlightBits;

    RB_CHECKOVERFLOW(surf->numPoints, surf->numIndices);

    dlightBits = surf->dlightBits;
    tess.dlightBits |= dlightBits;

    indices = (unsigned *)(((char *)surf) + surf->ofsIndices);

    Bob = tess.numVertexes;
    tessIndexes = tess.indexes + tess.numIndexes;
    for (i = surf->numIndices - 1; i >= 0; i--) {
        tessIndexes[i] = indices[i] + Bob;
    }

    tess.numIndexes += surf->numIndices;

    v = surf->points[0];

    ndx = tess.numVertexes;

    numPoints = surf->numPoints;

    if (tess.shader->needsNormal) {
        normal = surf->plane.normal;
        for (i = 0, ndx = tess.numVertexes; i < numPoints; i++, ndx++) {
            VectorCopy(normal, tess.normal[ndx]);
        }
    }

    for (i = 0, v = surf->points[0], ndx = tess.numVertexes; i < numPoints; i++, v += VERTEXSIZE, ndx++) {
        VectorCopy(v, tess.xyz[ndx]);
        tess.texCoords[ndx][0][0] = v[3];
        tess.texCoords[ndx][0][1] = v[4];
        tess.texCoords[ndx][1][0] = v[5];
        tess.texCoords[ndx][1][1] = v[6];
        *(unsigned int *)&tess.vertexColors[ndx] = *(unsigned int *)&v[7];
        tess.vertexDlightBits[ndx] = dlightBits;
    }

    tess.numVertexes += surf->numPoints;
}

static float LodErrorForVolume(vec3_t local, float radius)
{
    vec3_t world;
    float d;

    world[0] = local[0] * backEnd.or.axis[0][0] + local[1] * backEnd.or.axis[1][0] +
        local[2] * backEnd.or.axis[2][0] + backEnd.or.origin[0];
    world[1] = local[0] * backEnd.or.axis[0][1] + local[1] * backEnd.or.axis[1][1] +
        local[2] * backEnd.or.axis[2][1] + backEnd.or.origin[1];
    world[2] = local[0] * backEnd.or.axis[0][2] + local[1] * backEnd.or.axis[1][2] +
        local[2] * backEnd.or.axis[2][2] + backEnd.or.origin[2];

    VectorSubtract(world, backEnd.viewParms.or.origin, world);
    d = DotProduct(world, backEnd.viewParms.or.axis[0]);

    if (d < 0) {
        d = -d;
    }
    d -= radius;
    if (d < 1) {
        d = 1;
    }

    return r_lodCurveError->value / d;
}

void RB_SurfaceGrid(srfGridMesh_t *cv)
{
    int i, j;
    float *xyz;
    float *texCoords;
    float *normal;
    unsigned char *color;
    drawVert_t *dv;
    int rows, irows, vrows;
    int used;
    int widthTable[MAX_GRID_SIZE];
    int heightTable[MAX_GRID_SIZE];
    float lodError;
    int lodWidth, lodHeight;
    int numVertexes;
    int dlightBits;
    int *vDlightBits;
    qboolean needsNormal;

    dlightBits = cv->dlightBits;
    tess.dlightBits |= dlightBits;

    lodError = LodErrorForVolume(cv->lodOrigin, cv->lodRadius);

    widthTable[0] = 0;
    lodWidth = 1;
    for (i = 1; i < cv->width - 1; i++) {
        if (cv->widthLodError[i] <= lodError) {
            widthTable[lodWidth] = i;
            lodWidth++;
        }
    }
    widthTable[lodWidth] = cv->width - 1;
    lodWidth++;

    heightTable[0] = 0;
    lodHeight = 1;
    for (i = 1; i < cv->height - 1; i++) {
        if (cv->heightLodError[i] <= lodError) {
            heightTable[lodHeight] = i;
            lodHeight++;
        }
    }
    heightTable[lodHeight] = cv->height - 1;
    lodHeight++;

    used = 0;
    rows = 0;
    while (used < lodHeight - 1) {
        do {
            vrows = (SHADER_MAX_VERTEXES - tess.numVertexes) / lodWidth;
            irows = (SHADER_MAX_INDEXES - tess.numIndexes) / (lodWidth * 6);

            if (vrows < 2 || irows < 1) {
                RB_EndSurface();
                RB_BeginSurface(tess.shader, tess.fogNum);
            } else {
                break;
            }
        } while (1);

        rows = irows;
        if (vrows < irows + 1) {
            rows = vrows - 1;
        }
        if (used + rows > lodHeight) {
            rows = lodHeight - used;
        }

        numVertexes = tess.numVertexes;

        xyz = tess.xyz[numVertexes];
        normal = tess.normal[numVertexes];
        texCoords = tess.texCoords[numVertexes][0];
        color = (unsigned char *)&tess.vertexColors[numVertexes];
        vDlightBits = &tess.vertexDlightBits[numVertexes];
        needsNormal = tess.shader->needsNormal;

        for (i = 0; i < rows; i++) {
            for (j = 0; j < lodWidth; j++) {
                dv = cv->verts + heightTable[used + i] * cv->width
                    + widthTable[j];

                xyz[0] = dv->xyz[0];
                xyz[1] = dv->xyz[1];
                xyz[2] = dv->xyz[2];
                texCoords[0] = dv->st[0];
                texCoords[1] = dv->st[1];
                texCoords[2] = dv->lightmap[0];
                texCoords[3] = dv->lightmap[1];
                if (needsNormal) {
                    normal[0] = dv->normal[0];
                    normal[1] = dv->normal[1];
                    normal[2] = dv->normal[2];
                }
                *(unsigned int *)color = *(unsigned int *)dv->color;
                *vDlightBits++ = dlightBits;
                xyz += 4;
                normal += 4;
                texCoords += 4;
                color += 4;
            }
        }

        {
            int numIndexes;
            int w, h;

            h = rows - 1;
            w = lodWidth - 1;
            numIndexes = tess.numIndexes;
            for (i = 0; i < h; i++) {
                for (j = 0; j < w; j++) {
                    int v1, v2, v3, v4;

                    v1 = numVertexes + i * lodWidth + j + 1;
                    v2 = v1 - 1;
                    v3 = v2 + lodWidth;
                    v4 = v3 + 1;

                    tess.indexes[numIndexes] = v2;
                    tess.indexes[numIndexes + 1] = v3;
                    tess.indexes[numIndexes + 2] = v1;

                    tess.indexes[numIndexes + 3] = v1;
                    tess.indexes[numIndexes + 4] = v3;
                    tess.indexes[numIndexes + 5] = v4;
                    numIndexes += 6;
                }
            }

            tess.numIndexes = numIndexes;
        }

        tess.numVertexes += rows * lodWidth;

        used += rows - 1;
    }
}

void RB_SurfaceAxis(void)
{
    GL_Bind(tr.whiteImage);
    qglLineWidth(3);
    qglBegin(GL_LINES);
    qglColor3f(1, 0, 0);
    qglVertex3f(0, 0, 0);
    qglVertex3f(16, 0, 0);
    qglColor3f(0, 1, 0);
    qglVertex3f(0, 0, 0);
    qglVertex3f(0, 16, 0);
    qglColor3f(0, 0, 1);
    qglVertex3f(0, 0, 0);
    qglVertex3f(0, 0, 16);
    qglEnd();
    qglLineWidth(1);
}

void RB_SurfaceEntity(surfaceType_t *surfType)
{
    (void)surfType;
    switch (backEnd.currentEntity->e.reType) {
    case RT_SPRITE:
        RB_SurfaceSprite();
        break;
    case RT_BEAM:
        RB_SurfaceBeam();
        break;
    case RT_RAIL_CORE:
        RB_SurfaceRailCore();
        break;
    case RT_RAIL_RINGS:
        RB_SurfaceRailRings();
        break;
    case RT_LIGHTNING:
        RB_SurfaceLightningBolt();
        break;
    default:
        RB_SurfaceAxis();
        break;
    }
    return;
}

void RB_SurfaceBad(surfaceType_t *surfType)
{
    (void)surfType;
    Com_DPrintf("Bad surface tesselated.\n");
}

void RB_SurfaceFlare(srfFlare_t *surf)
{
    (void)surf;
}

void RB_SurfaceDisplayList(srfDisplayList_t *surf)
{
    (void)surf;
}

void RB_SurfaceSkip(void *surf)
{
    (void)surf;
}

void (*g_8c1073d0[])(void *) = {
    (void (*)(void *))RB_SurfaceBad,
    (void (*)(void *))RB_SurfaceSkip,
    (void (*)(void *))RB_SurfaceFace,
    (void (*)(void *))RB_SurfaceGrid,
    (void (*)(void *))RB_SurfaceTriangles,
    (void (*)(void *))RB_SurfacePolychain,
    (void (*)(void *))RB_SurfaceMesh,
    (void (*)(void *))RB_SurfaceBad,
    (void (*)(void *))RB_SurfaceFlare,
    (void (*)(void *))RB_SurfaceEntity,
    (void (*)(void *))RB_SurfaceDisplayList
};
