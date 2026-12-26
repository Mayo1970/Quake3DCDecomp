/* The functions of src/dc/dc_math.s that the port uses, over sh4zam. The copy routines stay in assembly. */
#include "port_math.h"

typedef float vec3_t[3];

typedef struct {
    vec3_t normal;
    float dist;
    unsigned char type, signbits, pad[2];
} cplane_t;

float VectorNormalize(vec3_t v)
{
    const float square = shz_vec3_magnitude_sqr(PORT_VEC3(v));
    float inverse;

    if (square == 0.0f) {
        return 0.0f;
    }
    inverse = shz_inv_sqrtf_fsrra(square);
    PORT_STORE3(v, shz_vec3_scale(PORT_VEC3(v), inverse));
    return square * inverse;
}

float VectorNormalize2(const vec3_t v, vec3_t out)
{
    const float square = shz_vec3_magnitude_sqr(PORT_VEC3(v));
    float inverse;

    if (square == 0.0f) {
        /* The original clears only half of the vector. */
        PORT_STORE3(out, shz_vec3_fill(0.0f));
        return 0.0f;
    }
    inverse = shz_inv_sqrtf_fsrra(square);
    PORT_STORE3(out, shz_vec3_scale(PORT_VEC3(v), inverse));
    return square * inverse;
}

float VectorLength(const vec3_t v)
{
    return shz_sqrtf_fsrra_safe(shz_vec3_magnitude_sqr(PORT_VEC3(v)));
}

void CrossProduct(const vec3_t a, const vec3_t b, vec3_t out)
{
    PORT_STORE3(out, shz_vec3_cross(PORT_VEC3(a), PORT_VEC3(b)));
}

void MatrixMultiply(const vec3_t a[3], const vec3_t b[3], vec3_t out[3])
{
    /* sh4zam's matrices have columns where Q3's have rows, so the operands change places. */
    shz_xmtrx_load_apply_store_3x3((shz_mat3x3_t *)out, (const shz_mat3x3_t *)b, (const shz_mat3x3_t *)a);
    PORT_XMTRX_CHANGED();
}

#define SWAP(a, b) do { const float t = (a); (a) = (b); (b) = t; } while (0)

/* 1 if a corner is in front, 2 if one is behind. The sign bits give the two corners to test. */
int BoxOnPlaneSide(const vec3_t mins, const vec3_t maxs, const cplane_t *plane)
{
    const int bits = plane->signbits;
    shz_vec3_t low = PORT_VEC3(mins), high = PORT_VEC3(maxs);
    shz_vec2_t d;

    if (bits & 1) {
        SWAP(low.x, high.x);
    }
    if (bits & 2) {
        SWAP(low.y, high.y);
    }
    if (bits & 4) {
        SWAP(low.z, high.z);
    }
    d = shz_vec3_dot2(PORT_VEC3(plane->normal), high, low);

    return (d.x >= plane->dist) | (d.y < plane->dist) << 1;
}
