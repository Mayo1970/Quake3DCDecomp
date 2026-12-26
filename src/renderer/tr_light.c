/* tr_light.c; the DC renderer dlight transforms and entity lighting from the light grid. */
#define FUNCTABLE_SIZE 1024
#define FUNCTABLE_MASK (FUNCTABLE_SIZE - 1)

#define DLIGHT_AT_RADIUS 16
#define DLIGHT_MINIMUM_RADIUS 16

#define RF_LIGHTING_ORIGIN 128
#define RDF_NOWORLDMODEL 1

#define SF_FACE 2
#define SF_GRID 3
#define SF_TRIANGLES 4

typedef float vec_t;
typedef vec_t vec3_t[3];
typedef unsigned char byte;
typedef struct cvar_s {
    char pad0[28];
    float value;
    int integer;
} cvar_t;

typedef struct {
    vec3_t origin;
    vec3_t color;
    float radius;
    vec3_t transformed;
} dlight_t;

typedef struct {
    vec3_t origin;
    vec3_t axis[3];
} orientationr_t;

typedef struct {
    int reType;
    int renderfx;
    int hModel;
    vec3_t lightingOrigin;
    float shadowPlane;
    vec3_t axis[3];
    int nonNormalizedAxes;
    vec3_t origin;
    char pad80[60];
} refEntity_t;

typedef struct {
    refEntity_t e;
    float axisLength;
    int needDlights;
    int lightingCalculated;
    vec3_t lightDir;
    vec3_t ambientLight;
    int ambientLightInt;
    vec3_t directedLight;
} trRefEntity_t;

typedef struct {
    char pad0[92];
    int rdflags;
    char pad96[304];
    int num_dlights;
    dlight_t *dlights;
} trRefdef_t;

typedef struct {
    int surfaceType;
    char pad4[20];
    int dlightBits;
} srfSurfaceFace_t;

typedef struct {
    int surfaceType;
    int dlightBits;
} srfGridMesh_t;

typedef struct {
    int surfaceType;
    int dlightBits;
} srfTriangles_t;

typedef struct {
    char pad0[12];
    int *data;
} msurface_t;

typedef struct {
    vec3_t bounds[2];
    msurface_t *firstSurface;
    int numSurfaces;
} bmodel_t;

typedef struct {
    char pad0[188];
    vec3_t lightGridOrigin;
    vec3_t lightGridSize;
    vec3_t lightGridInverseSize;
    int lightGridBounds[3];
    byte *lightGridData;
} world_t;

typedef struct {
    char pad0[28];
    world_t *world;
    char pad32[1084];
    trRefEntity_t *currentEntity;
    char pad1120[696];
    float identityLight;
    int identityLightByte;
    char pad1824[4];
    orientationr_t or;
    char pad1876[476];
    int num_dlights;
    dlight_t *dlights;
    char pad2360[32];
    vec3_t sunDirection;
    char pad2404[24664];
    float sinTable[FUNCTABLE_SIZE];
    char pad31164[17408];
} trGlobals_t;

extern trGlobals_t g_8c4a83ec;
#define tr g_8c4a83ec

extern cvar_t *r_ambientScale;
extern cvar_t *r_directedScale;

float fn_8c0b72a0(float x);
vec_t VectorLength(const vec3_t v);
vec_t VectorNormalize(vec3_t v);
vec_t VectorNormalize2(const vec3_t v, vec3_t out);

#define DotProduct(x, y) ((x)[0] * (y)[0] + (x)[1] * (y)[1] + (x)[2] * (y)[2])
#define VectorSubtract(a, b, c) ((c)[0] = (a)[0] - (b)[0], (c)[1] = (a)[1] - (b)[1], (c)[2] = (a)[2] - (b)[2])
#define VectorCopy(a, b) ((b)[0] = (a)[0], (b)[1] = (a)[1], (b)[2] = (a)[2])
#define VectorClear(a) ((a)[0] = (a)[1] = (a)[2] = 0)

#define VectorScale(v, s, o) {vec_t _s = (s); (o)[0] = (v)[0] * _s; (o)[1] = (v)[1] * _s; (o)[2] = (v)[2] * _s;}
#define VectorMA(v, s, b, o) {vec_t _s = (s); (o)[0] = (v)[0] + (b)[0] * _s; (o)[1] = (v)[1] + (b)[1] * _s; (o)[2] = (v)[2] + (b)[2] * _s;}

void R_TransformDlights(int count, dlight_t *dl, orientationr_t *or)
{
    int i;
    vec3_t temp;

    for (i = 0; i < count; i++, dl++) {
        VectorSubtract(dl->origin, or->origin, temp);
        dl->transformed[0] = DotProduct(temp, or->axis[0]);
        dl->transformed[1] = DotProduct(temp, or->axis[1]);
        dl->transformed[2] = DotProduct(temp, or->axis[2]);
    }
}

void R_DlightBmodel(bmodel_t *bmodel)
{
    int i, j;
    dlight_t *dl;
    int mask;
    msurface_t *surf;

    R_TransformDlights(tr.num_dlights, tr.dlights, &tr.or);

    mask = 0;
    for (i = 0; i < tr.num_dlights; i++) {
        dl = &tr.dlights[i];

        for (j = 0; j < 3; j++) {
            if (dl->transformed[j] - bmodel->bounds[1][j] > dl->radius) {
                break;
            }
            if (bmodel->bounds[0][j] - dl->transformed[j] > dl->radius) {
                break;
            }
        }
        if (j < 3) {
            continue;
        }

        mask |= 1 << i;
    }

    tr.currentEntity->needDlights = (mask != 0);

    for (i = 0; i < bmodel->numSurfaces; i++) {
        surf = bmodel->firstSurface + i;

        if (*surf->data == SF_FACE) {
            ((srfSurfaceFace_t *)surf->data)->dlightBits = mask;
        } else if (*surf->data == SF_GRID) {
            ((srfGridMesh_t *)surf->data)->dlightBits = mask;
        } else if (*surf->data == SF_TRIANGLES) {
            ((srfTriangles_t *)surf->data)->dlightBits = mask;
        }
    }
}

static void R_SetupEntityLightingGrid(trRefEntity_t *ent)
{
    vec3_t lightOrigin;
    int pos[3];
    int i, j;
    byte *gridData;
    float frac[3];
    int gridStep[3];
    vec3_t direction;
    float totalFactor;

    if (ent->e.renderfx & RF_LIGHTING_ORIGIN) {
        VectorCopy(ent->e.lightingOrigin, lightOrigin);
    } else {
        VectorCopy(ent->e.origin, lightOrigin);
    }

    VectorSubtract(lightOrigin, tr.world->lightGridOrigin, lightOrigin);
    for (i = 0; i < 3; i++) {
        float v;

        v = lightOrigin[i] * tr.world->lightGridInverseSize[i];
        pos[i] = fn_8c0b72a0(v);
        frac[i] = v - pos[i];
        if (pos[i] < 0) {
            pos[i] = 0;
        } else if (pos[i] >= tr.world->lightGridBounds[i] - 1) {
            pos[i] = tr.world->lightGridBounds[i] - 1;
        }
    }

    VectorClear(ent->ambientLight);
    VectorClear(ent->directedLight);
    VectorClear(direction);

    gridStep[0] = 8;
    gridStep[1] = 8 * tr.world->lightGridBounds[0];
    gridStep[2] = 8 * tr.world->lightGridBounds[0] * tr.world->lightGridBounds[1];
    gridData = tr.world->lightGridData + pos[0] * gridStep[0]
        + pos[1] * gridStep[1] + pos[2] * gridStep[2];

    totalFactor = 0;
    for (i = 0; i < 8; i++) {
        float factor;
        byte *data;
        int lat, lng;
        vec3_t normal;

        factor = 1.0;
        data = gridData;
        for (j = 0; j < 3; j++) {
            if (i & (1 << j)) {
                factor *= frac[j];
                data += gridStep[j];
            } else {
                factor *= (1.0f - frac[j]);
            }
        }

        if (!(data[0] + data[1] + data[2])) {
            continue;
        }
        totalFactor += factor;
        ent->ambientLight[0] += factor * data[0];
        ent->ambientLight[1] += factor * data[1];
        ent->ambientLight[2] += factor * data[2];

        ent->directedLight[0] += factor * data[3];
        ent->directedLight[1] += factor * data[4];
        ent->directedLight[2] += factor * data[5];
        lat = data[7];
        lng = data[6];
        lat *= (FUNCTABLE_SIZE / 256);
        lng *= (FUNCTABLE_SIZE / 256);

        normal[0] = tr.sinTable[(lat + (FUNCTABLE_SIZE / 4)) & FUNCTABLE_MASK] * tr.sinTable[lng];
        normal[1] = tr.sinTable[lat] * tr.sinTable[lng];
        normal[2] = tr.sinTable[(lng + (FUNCTABLE_SIZE / 4)) & FUNCTABLE_MASK];

        VectorMA(direction, factor, normal, direction);
    }

    if (totalFactor > 0 && totalFactor < 0.99f) {
        totalFactor = 1.0f / totalFactor;
        VectorScale(ent->ambientLight, totalFactor, ent->ambientLight);
        VectorScale(ent->directedLight, totalFactor, ent->directedLight);
    }

    VectorScale(ent->ambientLight, r_ambientScale->value, ent->ambientLight);
    VectorScale(ent->directedLight, r_directedScale->value, ent->directedLight);

    VectorNormalize2(direction, ent->lightDir);
}

void R_SetupEntityLighting(const trRefdef_t *refdef, trRefEntity_t *ent)
{
    int i;
    dlight_t *dl;
    float power;
    vec3_t dir;
    float d;
    vec3_t lightDir;
    vec3_t lightOrigin;

    if (ent->lightingCalculated) {
        return;
    }
    ent->lightingCalculated = 1;

    if (ent->e.renderfx & RF_LIGHTING_ORIGIN) {
        VectorCopy(ent->e.lightingOrigin, lightOrigin);
    } else {
        VectorCopy(ent->e.origin, lightOrigin);
    }

    if (!(refdef->rdflags & RDF_NOWORLDMODEL) && tr.world->lightGridData) {
        R_SetupEntityLightingGrid(ent);
    } else {
        ent->ambientLight[0] = ent->ambientLight[1] = ent->ambientLight[2] = 0;
        ent->directedLight[0] = ent->directedLight[1] =
            ent->directedLight[2] = tr.identityLight * 150;
        VectorCopy(tr.sunDirection, ent->lightDir);
    }

    ent->ambientLight[0] += tr.identityLight * 32;
    ent->ambientLight[1] += tr.identityLight * 32;
    ent->ambientLight[2] += tr.identityLight * 32;

    d = VectorLength(ent->directedLight);
    VectorScale(ent->lightDir, d, lightDir);

    for (i = 0; i < refdef->num_dlights; i++) {
        dl = &refdef->dlights[i];
        VectorSubtract(dl->origin, lightOrigin, dir);
        d = VectorNormalize(dir);

        power = DLIGHT_AT_RADIUS * (dl->radius * dl->radius);
        if (d < DLIGHT_MINIMUM_RADIUS) {
            d = DLIGHT_MINIMUM_RADIUS;
        }
        d = power / (d * d);

        VectorMA(ent->directedLight, d, dl->color, ent->directedLight);
        VectorMA(lightDir, d, dir, lightDir);
    }

    for (i = 0; i < 3; i++) {
        if (ent->ambientLight[i] > tr.identityLightByte) {
            ent->ambientLight[i] = tr.identityLightByte;
        }
    }

    ((byte *)&ent->ambientLightInt)[0] = ent->ambientLight[0];
    ((byte *)&ent->ambientLightInt)[1] = ent->ambientLight[1];
    ((byte *)&ent->ambientLightInt)[2] = ent->ambientLight[2];
    ((byte *)&ent->ambientLightInt)[3] = 0xff;

    VectorNormalize(lightDir);
    ent->lightDir[0] = DotProduct(lightDir, ent->e.axis[0]);
    ent->lightDir[1] = DotProduct(lightDir, ent->e.axis[1]);
    ent->lightDir[2] = DotProduct(lightDir, ent->e.axis[2]);
}
