/* Functions that replace those of src/renderer/tr_shade_calc.c. */

static void GlobalVectorToLocal(const vec3_t in, vec3_t out)
{
    PORT_STORE3(out, shz_vec3_dot3(PORT_VEC3(in), PORT_VEC3(backEnd.or.axis[0]), PORT_VEC3(backEnd.or.axis[1]),
                                   PORT_VEC3(backEnd.or.axis[2])));
}

void RB_CalcFogTexCoords(float *st)
{
    const fog_t *fog = tr.world->fogs + tess.fogNum;
    const float *m = backEnd.or.modelMatrix, *v = tess.xyz[0];
    const shz_vec3_t local = shz_vec3_sub(PORT_VEC3(backEnd.or.origin), PORT_VEC3(backEnd.viewParms.or.origin));
    const int count = tess.numVertexes;
    shz_vec4_t distance, depth, zero = shz_vec4_fill(0.0f);
    float eyeT;
    int i;

    distance = shz_vec4_scale(shz_vec4_init(-m[2], -m[6], -m[10],
                                            shz_vec3_dot(local, PORT_VEC3(backEnd.viewParms.or.axis[0]))),
                              fog->tcScale);
    distance.w += 1.0f / 512;

    if (fog->hasSurface) {
        const shz_vec3_t surface = PORT_VEC3(fog->surface);

        depth = shz_vec3_vec4(shz_vec3_dot3(surface, PORT_VEC3(backEnd.or.axis[0]), PORT_VEC3(backEnd.or.axis[1]),
                                            PORT_VEC3(backEnd.or.axis[2])),
                              shz_vec3_dot(PORT_VEC3(backEnd.or.origin), surface) - fog->surface[3]);
        eyeT = shz_vec4_dot(shz_vec3_vec4(PORT_VEC3(backEnd.or.viewOrigin), 1.0f), depth);
    } else {
        /* The original leaves the depth plane unset here; 0 is full fog. */
        depth = shz_vec4_fill(0.0f);
        eyeT = 1;
    }

    shz_xmtrx_load_rows_4x4(&distance, &depth, &zero, &zero);
    PORT_XMTRX_CHANGED();
    for (i = 0; i < count; i++, v += 4, st += 2) {
        const shz_vec4_t d = shz_xmtrx_transform_vec4(shz_vec3_vec4(PORT_VEC3(v), 1.0f));
        float t = d.y;

        if (eyeT < 0) {
            t = t < 1.0f ? 1.0f / 32 : 1.0f / 32 + 30.0f / 32 * t * shz_invf_fsrra(t - eyeT);
        } else {
            t = t < 0 ? 1.0f / 32 : 31.0f / 32;
        }

        st[0] = d.x;
        st[1] = t;
    }
}

void RB_CalcEnvironmentTexCoords(float *st)
{
    const shz_vec3_t eye = PORT_VEC3(backEnd.or.viewOrigin);
    const float *v = tess.xyz[0], *normal = tess.normal[0];
    const int count = tess.numVertexes;
    int i;

    for (i = 0; i < count; i++, v += 4, normal += 4, st += 2) {
        const shz_vec3_t viewer = shz_vec3_normalize_safe(shz_vec3_sub(eye, PORT_VEC3(v)));
        const float d = shz_vec3_dot(PORT_VEC3(normal), viewer);

        st[0] = 0.5f + normal[1] * d - viewer.y * 0.5f;
        st[1] = 0.5f - normal[2] * d + viewer.z * 0.5f;
    }
}

void RB_CalcSpecularAlpha(unsigned char *alphas)
{
    const shz_vec3_t eye = PORT_VEC3(backEnd.or.viewOrigin), light = PORT_VEC3(lightOrigin);
    const float *v = tess.xyz[0], *normal = tess.normal[0];
    const int count = tess.numVertexes;
    int i;

    alphas += 3;
    for (i = 0; i < count; i++, v += 4, normal += 4, alphas += 4) {
        const shz_vec3_t xyz = PORT_VEC3(v), n = PORT_VEC3(normal);
        const shz_vec3_t dir = shz_vec3_normalize_safe(shz_vec3_sub(light, xyz)), viewer = shz_vec3_sub(eye, xyz);
        const shz_vec3_t reflected = shz_vec3_sub(shz_vec3_scale(n, 2.0f * shz_vec3_dot(n, dir)), dir);
        float l = shz_vec3_dot(reflected, viewer) * shz_vec3_magnitude_inv_fsrra(viewer);
        int b = 0;

        if (l >= 0) {
            l = l * l;
            l = l * l;
            b = l * 255;
            if (b > 255) {
                b = 255;
            }
        }
        *alphas = b;
    }
}

void RB_CalcDiffuseColor(unsigned char *colors)
{
    const trRefEntity_t *ent = backEnd.currentEntity;
    const int ambientLightInt = ent->ambientLightInt;
    const shz_vec3_t ambient = PORT_VEC3(ent->ambientLight), directed = PORT_VEC3(ent->directedLight);
    const shz_vec3_t dir = PORT_VEC3(ent->lightDir), full = shz_vec3_fill(255.0f);
    const float *normal = tess.normal[0];
    const int count = tess.numVertexes;
    int i;

    for (i = 0; i < count; i++, normal += 4, colors += 4) {
        const float incoming = shz_vec3_dot(PORT_VEC3(normal), dir);
        shz_vec3_t sum;

        if (incoming <= 0) {
            *(int *)colors = ambientLightInt;
            continue;
        }
        sum = shz_vec3_minv(shz_vec3_add(ambient, shz_vec3_scale(directed, incoming)), full);
        *(int *)colors = (int)sum.x | (int)sum.y << 8 | (int)sum.z << 16 | 255u << 24;
    }
}
