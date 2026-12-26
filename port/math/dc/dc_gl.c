/* Functions that replace those of src/dc/dc_gl.c. */

void fn_8c056a92(void)
{
    shz_mat4x4_init_identity((shz_mat4x4_t *)CURMATRIX);
    g_8c301490 = 0;
}

void fn_8c056afc(const float *src)
{
    shz_xmtrx_load_unaligned_4x4(src);
    shz_xmtrx_store_4x4((shz_mat4x4_t *)CURMATRIX);
    g_8c301490 = 0;
}

void fn_8c056bb8(float left, float right, float bottom, float top, float zNear, float zFar)
{
    shz_mat4x4_t *m = (shz_mat4x4_t *)CURMATRIX;

    shz_xmtrx_load_4x4(m);
    shz_xmtrx_ortho(left, right, bottom, top, zNear, zFar);
    shz_xmtrx_store_4x4(m);
    PORT_SWAP_BANKS();
    g_8c301490 = 0;
}

void fn_8c056d1e(float x, float y, float z)
{
    shz_mat4x4_t *m = (shz_mat4x4_t *)CURMATRIX;

    shz_xmtrx_load_4x4(m);
    if (z) {
        shz_xmtrx_rotate_y_u16((long)(z * (65536.0f / 360.0f)));
    }
    if (y) {
        shz_xmtrx_rotate_x_u16((long)(y * (65536.0f / 360.0f)));
    }
    if (x) {
        shz_xmtrx_rotate_z_u16((long)(x * (65536.0f / 360.0f)));
    }
    shz_xmtrx_store_4x4(m);
    g_8c301490 = 0;
}

void fn_8c057224(float x, float y, float z)
{
    shz_mat4x4_t *m = (shz_mat4x4_t *)CURMATRIX;

    shz_xmtrx_load_4x4(m);
    shz_xmtrx_translate(x, y, z);
    shz_xmtrx_store_4x4(m);
    g_8c301490 = 0;
}

void fn_8c057590(int first, int count)
{
    dcvert_t *v = g_8c304c00;
    const char *src = g_8c303dfc;
    const int stride = g_8c303df8;
    const float scalex = g_8c301478, scaley = g_8c30147c, midx = g_8c301480, midy = g_8c301484;
    int i;

    (void)first;
    if (count >= 1024) {
        fn_8c05597c("qglDrawElements: vertex cache overflow - %d", count);
    }
    g_8c304010 = g_8c304014;
    if (!g_8c301490) {
        shz_xmtrx_load_4x4((shz_mat4x4_t *)g_8c312c00[0][g_8c301494[0]].m);
        shz_xmtrx_apply_reverse_4x4((shz_mat4x4_t *)g_8c312c00[1][g_8c301494[1]].m);
        g_8c301490 = 1;
    }
    g_8c303d84 = count;
    for (i = 0; i < count; i++, v++, src += stride) {
        const float *xyz = (const float *)src;
        const shz_vec4_t p = shz_xmtrx_transform_vec4(shz_vec4_init(xyz[0], xyz[1], xyz[2], 1.0f));

        SHZ_PREFETCH(src + stride);
        v->x = p.x;
        v->y = p.y;
        v->z = p.z;
        v->w = p.w;
        if (-p.w > p.z) {
            v->clip = 1;
        } else {
            const float oow = shz_invf_fsrra(p.w);

            v->clip = 0;
            v->sx = scalex * p.x * oow + midx;
            v->sy = scaley * p.y * oow + midy;
            v->oow = oow;
        }
    }
}
