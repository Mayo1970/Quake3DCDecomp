/* Functions that replace those of src/qcommon/q_math.c. */

int DirToByte(vec3_t dir)
{
    int i, best = 0;
    float bestd = 0;
    shz_vec3_t v;

    if (!dir) {
        return 0;
    }

    v = PORT_VEC3(dir);
    for (i = 0; i < NUMVERTEXNORMALS; i += 3) {
        const shz_vec3_t d = shz_vec3_dot3(v, PORT_VEC3(bytedirs[i]), PORT_VEC3(bytedirs[i + 1]),
                                           PORT_VEC3(bytedirs[i + 2]));

        if (d.x > bestd) {
            bestd = d.x;
            best = i;
        }
        if (d.y > bestd) {
            bestd = d.y;
            best = i + 1;
        }
        if (d.z > bestd) {
            bestd = d.z;
            best = i + 2;
        }
    }

    return best;
}

void RotatePointAroundVector(vec3_t dst, const vec3_t dir, const vec3_t point, float degrees)
{
    PORT_STORE3(dst, shz_vec3_rotate_dir_u16(PORT_VEC3(point), (long)(degrees * (FSCA_TURN / 360.0f)),
                                             PORT_VEC3(dir)));
}

void ProjectPointOnPlane(vec3_t dst, const vec3_t p, const vec3_t normal)
{
    const shz_vec3_t n = PORT_VEC3(normal), point = PORT_VEC3(p);
    const float inverse = shz_invf_fsrra(shz_vec3_magnitude_sqr(n));

    /* The original also divides the normal, so the square of the inverse is correct. */
    PORT_STORE3(dst, shz_vec3_sub(point, shz_vec3_scale(n, shz_vec3_dot(n, point) * inverse * inverse)));
}

void MakeNormalVectors(const vec3_t forward, vec3_t right, vec3_t up)
{
    const shz_vec3_t f = PORT_VEC3(forward), side = shz_vec3_init(f.z, -f.x, f.y);
    const shz_vec3_t r = shz_vec3_normalize_safe(shz_vec3_sub(side, shz_vec3_scale(f, shz_vec3_dot(side, f))));

    PORT_STORE3(right, r);
    PORT_STORE3(up, shz_vec3_cross(r, f));
}

void VectorRotate(vec3_t in, vec3_t matrix[3], vec3_t out)
{
    PORT_STORE3(out, shz_vec3_dot3(PORT_VEC3(in), PORT_VEC3(matrix[0]), PORT_VEC3(matrix[1]), PORT_VEC3(matrix[2])));
}

float RadiusFromBounds(const vec3_t mins, const vec3_t maxs)
{
    const shz_vec3_t corner = shz_vec3_maxv(shz_vec3_abs(PORT_VEC3(mins)), shz_vec3_abs(PORT_VEC3(maxs)));

    return shz_sqrtf_fsrra_safe(shz_vec3_magnitude_sqr(corner));
}

vec_t Distance(const vec3_t p1, const vec3_t p2)
{
    return shz_sqrtf_fsrra_safe(shz_vec3_magnitude_sqr(shz_vec3_sub(PORT_VEC3(p2), PORT_VEC3(p1))));
}
