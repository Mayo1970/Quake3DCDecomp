/* Functions that replace those of src/renderer/tr_surface.c. */

/* sinTable has 1023 steps in a turn and a packed angle has 4 of them, so an angle is 256.25 of FSCA's units. */
static void LerpMeshVertexes(md3Surface_t *surf, float backlerp)
{
    const short *new = (const short *)((byte *)surf + surf->ofsXyzNormals)
        + backEnd.currentEntity->e.frame * surf->numVerts * 4;
    const short *old = (const short *)((byte *)surf + surf->ofsXyzNormals)
        + backEnd.currentEntity->e.oldframe * surf->numVerts * 4;
    const float newNormalScale = 1.0f - backlerp, newXyzScale = MD3_XYZ_SCALE * newNormalScale;
    const float oldXyzScale = MD3_XYZ_SCALE * backlerp;
    const int count = surf->numVerts;
    float *xyz = tess.xyz[tess.numVertexes], *normal = tess.normal[tess.numVertexes];
    int i;

    for (i = 0; i < count; i++, new += 4, old += 4, xyz += 4, normal += 4) {
        shz_vec3_t p = shz_vec3_scale(PORT_VEC3(new), newXyzScale);
        shz_sincos_t lat = shz_sincosu16(((unsigned short)new[3] >> 8) * 1025 >> 2);
        shz_sincos_t lng = shz_sincosu16((new[3] & 0xff) * 1025 >> 2);
        shz_vec3_t n = shz_vec3_init(lat.cos * lng.sin, lat.sin * lng.sin, lng.cos);

        if (backlerp != 0) {
            p = shz_vec3_add(p, shz_vec3_scale(PORT_VEC3(old), oldXyzScale));
            lat = shz_sincosu16(((unsigned short)old[3] >> 8) * 1025 >> 2);
            lng = shz_sincosu16((old[3] & 0xff) * 1025 >> 2);
            n = shz_vec3_add(shz_vec3_scale(n, newNormalScale),
                             shz_vec3_scale(shz_vec3_init(lat.cos * lng.sin, lat.sin * lng.sin, lng.cos), backlerp));
            n = shz_vec3_normalize_safe(n);
        }
        PORT_STORE3(xyz, p);
        PORT_STORE3(normal, n);
    }
}

static float LodErrorForVolume(vec3_t local, float radius)
{
    const shz_vec3_t v = PORT_VEC3(local);
    shz_vec3_t world = shz_vec3_sub(PORT_VEC3(backEnd.or.origin), PORT_VEC3(backEnd.viewParms.or.origin));
    float d;

    world = shz_vec3_add(world, shz_vec3_scale(PORT_VEC3(backEnd.or.axis[0]), v.x));
    world = shz_vec3_add(world, shz_vec3_scale(PORT_VEC3(backEnd.or.axis[1]), v.y));
    world = shz_vec3_add(world, shz_vec3_scale(PORT_VEC3(backEnd.or.axis[2]), v.z));
    d = shz_fabsf(shz_vec3_dot(world, PORT_VEC3(backEnd.viewParms.or.axis[0]))) - radius;

    return shz_divf_fsrra(r_lodCurveError->value, shz_fmaxf(d, 1.0f));
}
