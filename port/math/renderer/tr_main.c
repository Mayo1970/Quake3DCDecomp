/* Functions that replace those of src/renderer/tr_main.c. */

/* The frustum tests put the planes in XMTRX, so one FTRV gives all four distances. */
int R_CullLocalBox(vec3_t bounds[2])
{
    const cplane_t *f = tr.viewParms.frustum;
    const shz_vec3_t mins = PORT_VEC3(bounds[0]), maxs = PORT_VEC3(bounds[1]);
    const shz_vec3_t centre = shz_vec3_scale(shz_vec3_add(mins, maxs), 0.5f);
    const shz_vec3_t extent = shz_vec3_scale(shz_vec3_sub(maxs, mins), 0.5f);
    shz_vec3_t world;
    shz_vec4_t d, r;

    if (r_nocull->integer) {
        return CULL_CLIP;
    }

    world = shz_vec3_add(PORT_VEC3(tr.or.origin), PORT_AXES(centre.e, tr.or.axis));
    shz_xmtrx_load_rows_4x4((const shz_vec4_t *)&f[0], (const shz_vec4_t *)&f[1],
                            (const shz_vec4_t *)&f[2], (const shz_vec4_t *)&f[3]);
    d = shz_xmtrx_transform_vec4(shz_vec3_vec4(world, -1.0f));
    r = shz_vec4_abs(shz_xmtrx_transform_vec4(
        shz_vec3_vec4(shz_vec3_scale(PORT_VEC3(tr.or.axis[0]), extent.x), 0.0f)));
    r = shz_vec4_add(r, shz_vec4_abs(shz_xmtrx_transform_vec4(
        shz_vec3_vec4(shz_vec3_scale(PORT_VEC3(tr.or.axis[1]), extent.y), 0.0f))));
    r = shz_vec4_add(r, shz_vec4_abs(shz_xmtrx_transform_vec4(
        shz_vec3_vec4(shz_vec3_scale(PORT_VEC3(tr.or.axis[2]), extent.z), 0.0f))));
    PORT_XMTRX_CHANGED();

    if (!(d.x > -r.x && d.y > -r.y && d.z > -r.z && d.w > -r.w)) {
        return CULL_OUT;
    }
    return d.x > r.x && d.y > r.y && d.z > r.z && d.w > r.w ? CULL_IN : CULL_CLIP;
}

int R_CullPointAndRadius(vec3_t pt, float radius)
{
    const cplane_t *f = tr.viewParms.frustum;
    shz_vec4_t d;

    if (r_nocull->integer) {
        return CULL_CLIP;
    }

    shz_xmtrx_load_rows_4x4((const shz_vec4_t *)&f[0], (const shz_vec4_t *)&f[1],
                            (const shz_vec4_t *)&f[2], (const shz_vec4_t *)&f[3]);
    d = shz_xmtrx_transform_vec4(shz_vec3_vec4(PORT_VEC3(pt), -1.0f));
    PORT_XMTRX_CHANGED();

    if (d.x < -radius || d.y < -radius || d.z < -radius || d.w < -radius) {
        return CULL_OUT;
    }
    return d.x > radius && d.y > radius && d.z > radius && d.w > radius ? CULL_IN : CULL_CLIP;
}

void R_LocalNormalToWorld(vec3_t local, vec3_t world)
{
    const shz_vec3_t v = PORT_VEC3(local);

    PORT_STORE3(world, shz_vec3_add(shz_vec3_add(shz_vec3_scale(PORT_VEC3(tr.or.axis[0]), v.x),
                                                 shz_vec3_scale(PORT_VEC3(tr.or.axis[1]), v.y)),
                                    shz_vec3_scale(PORT_VEC3(tr.or.axis[2]), v.z)));
}

void R_LocalPointToWorld(vec3_t local, vec3_t world)
{
    const shz_vec3_t v = PORT_VEC3(local);
    shz_vec3_t sum = shz_vec3_add(PORT_VEC3(tr.or.origin), shz_vec3_scale(PORT_VEC3(tr.or.axis[0]), v.x));

    sum = shz_vec3_add(sum, shz_vec3_scale(PORT_VEC3(tr.or.axis[1]), v.y));
    PORT_STORE3(world, shz_vec3_add(sum, shz_vec3_scale(PORT_VEC3(tr.or.axis[2]), v.z)));
}

void R_WorldToLocal(vec3_t world, vec3_t local)
{
    PORT_STORE3(local, shz_vec3_dot3(PORT_VEC3(world), PORT_VEC3(tr.or.axis[0]), PORT_VEC3(tr.or.axis[1]),
                                     PORT_VEC3(tr.or.axis[2])));
}

void R_TransformModelToClip(const vec3_t src, const float *modelMatrix, const float *projectionMatrix,
                            vec4_t eye, vec4_t dst)
{
    shz_vec4_t v;

    shz_xmtrx_load_unaligned_4x4(modelMatrix);
    v = shz_xmtrx_transform_vec4(shz_vec3_vec4(PORT_VEC3(src), 1.0f));
    PORT_STORE3(eye, v.xyz);
    eye[3] = v.w;
    shz_xmtrx_load_unaligned_4x4(projectionMatrix);
    v = shz_xmtrx_transform_vec4(v);
    PORT_STORE3(dst, v.xyz);
    dst[3] = v.w;
    PORT_XMTRX_CHANGED();
}

void R_TransformClipToWindow(const vec4_t clip, const viewParms_t *view, vec4_t normalized, vec4_t window)
{
    const float inverse = shz_invf(clip[3]);

    normalized[0] = clip[0] * inverse;
    normalized[1] = clip[1] * inverse;
    normalized[2] = (clip[2] + clip[3]) * 0.5f * inverse;

    window[0] = (int)(0.5f * (1.0f + normalized[0]) * view->viewportWidth + 0.5f);
    window[1] = (int)(0.5f * (1.0f + normalized[1]) * view->viewportHeight + 0.5f);
    window[2] = normalized[2];
}

void R_RotateForEntity(const trRefEntity_t *ent, const viewParms_t *viewParms, orientationr_t *or)
{
    shz_mat3x4_t model;
    shz_vec3_t delta;
    float scale = 1.0f;

    if (ent->e.reType != RT_MODEL) {
        *or = viewParms->world;
        return;
    }

    VectorCopy(ent->e.origin, or->origin);
    AxisCopy((vec3_t *)ent->e.axis, or->axis);

    model.col[0] = PORT_VEC3(ent->e.axis[0]);
    model.col[1] = PORT_VEC3(ent->e.axis[1]);
    model.col[2] = PORT_VEC3(ent->e.axis[2]);
    model.col[3] = PORT_VEC3(ent->e.origin);
    shz_xmtrx_load_3x4(&model);
    shz_xmtrx_apply_reverse_unaligned_4x4(viewParms->world.modelMatrix);
    shz_xmtrx_store_unaligned_4x4(or->modelMatrix);
    PORT_XMTRX_CHANGED();

    if (ent->e.nonNormalizedAxes) {
        const float square = shz_vec3_magnitude_sqr(model.col[0]);

        scale = square ? shz_inv_sqrtf_fsrra(square) : 0.0f;
    }

    delta = shz_vec3_sub(PORT_VEC3(viewParms->or.origin), model.col[3]);
    PORT_STORE3(or->viewOrigin,
                shz_vec3_scale(shz_vec3_dot3(delta, model.col[0], model.col[1], model.col[2]), scale));
}

void R_RotateForViewer(void)
{
    const float *origin = tr.viewParms.or.origin;

    memset(&tr.or, 0, sizeof(tr.or));
    tr.or.axis[0][0] = 1;
    tr.or.axis[1][1] = 1;
    tr.or.axis[2][2] = 1;
    VectorCopy(origin, tr.or.viewOrigin);

    shz_xmtrx_load_unaligned_4x4(s_flipMatrix);
    shz_xmtrx_apply_transpose_3x3((const shz_mat3x3_t *)tr.viewParms.or.axis);
    shz_xmtrx_translate(-origin[0], -origin[1], -origin[2]);
    shz_xmtrx_store_unaligned_4x4(tr.or.modelMatrix);
    PORT_XMTRX_CHANGED();

    tr.viewParms.world = tr.or;
}

static void SetFarClip(void)
{
    shz_vec3_t origin, a, b;

    if (tr.refdef.rdflags & RDF_NOWORLDMODEL) {
        tr.viewParms.zFar = 2048;
        return;
    }

    /* The farthest corner is the farther side on each axis. */
    origin = PORT_VEC3(tr.viewParms.or.origin);
    a = shz_vec3_abs(shz_vec3_sub(PORT_VEC3(tr.viewParms.visBounds[0]), origin));
    b = shz_vec3_abs(shz_vec3_sub(PORT_VEC3(tr.viewParms.visBounds[1]), origin));
    tr.viewParms.zFar = shz_sqrtf_fsrra_safe(shz_vec3_magnitude_sqr(shz_vec3_maxv(a, b)));
}
