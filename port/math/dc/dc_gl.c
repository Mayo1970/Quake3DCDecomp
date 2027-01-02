/* Functions that replace those of src/dc/dc_gl.c. */

void qglLoadIdentity(void)
{
    shz_mat4x4_init_identity((shz_mat4x4_t *)CURMATRIX);
    dcgl_xmtrxValid = 0;
}

void qglLoadMatrixf(const float *src)
{
    shz_xmtrx_load_unaligned_4x4(src);
    shz_xmtrx_store_4x4((shz_mat4x4_t *)CURMATRIX);
    dcgl_xmtrxValid = 0;
}

void qglOrtho(float left, float right, float bottom, float top, float zNear, float zFar)
{
    shz_mat4x4_t *m = (shz_mat4x4_t *)CURMATRIX;

    shz_xmtrx_load_4x4(m);
    shz_xmtrx_ortho(left, right, bottom, top, zNear, zFar);
    shz_xmtrx_store_4x4(m);
    PORT_SWAP_BANKS();
    dcgl_xmtrxValid = 0;
}

void qglRotatef(float x, float y, float z)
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
    dcgl_xmtrxValid = 0;
}

void qglTranslatef(float x, float y, float z)
{
    shz_mat4x4_t *m = (shz_mat4x4_t *)CURMATRIX;

    shz_xmtrx_load_4x4(m);
    shz_xmtrx_translate(x, y, z);
    shz_xmtrx_store_4x4(m);
    dcgl_xmtrxValid = 0;
}

void qglLockArraysEXT(int first, int count)
{
    dcvert_t *v = dcgl_vertexes;
    const char *src = dcgl_vertexPointer;
    const int stride = dcgl_vertexStride;
    const float scalex = dcgl_viewScaleX, scaley = dcgl_viewScaleY, midx = dcgl_viewCenterX, midy = dcgl_viewCenterY;
    int i;

    (void)first;
    if (count >= 1024) {
        Sys_Error("qglDrawElements: vertex cache overflow - %d", count);
    }
    dcgl_arrayState = dcgl_clientState;
    if (!dcgl_xmtrxValid) {
        shz_xmtrx_load_4x4((shz_mat4x4_t *)dcgl_matrixStack[0][dcgl_matrixDepth[0]].m);
        shz_xmtrx_apply_reverse_4x4((shz_mat4x4_t *)dcgl_matrixStack[1][dcgl_matrixDepth[1]].m);
        dcgl_xmtrxValid = 1;
    }
    dcgl_numVertexes = count;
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
