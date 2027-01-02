/* Kamui2 kmGenerateStripHead01 (INTRO.BIN 0x3618): makes the polygon header words of an untextured strip with float
   colors. */
typedef struct {
    unsigned long src_blend;
    unsigned long dst_blend;
    int src_select;
    int dst_select;
    int fog;
    int color_clamp;
    int use_alpha;
    int ignore_texture_alpha;
    int flip_uv;
    int clamp_uv;
    int filter;
    int super_sample;
    int mipmap_adjust;
    int shading;
    unsigned long palette_bank;
    void *surface;
} KmImageControl;

typedef struct {
    unsigned long size;
    int list_type;
    int user_clip;
    int nShadowMode;
    int x10;
    int offset;
    int gouraud;
    int depth_mode;
    int culling;
    int z_write;
    int d_calc;
    int pad2c[9];
    KmImageControl image[1];
} KmStripContext;

typedef struct {
    unsigned long w[16];
} KmStripHead;

int kmGenerateStripHead01(KmStripHead *h, KmStripContext *d)
{
    int ret;
    unsigned long tbl[12] = {0xff, 0xff, 6, 2, 7, 3, 5, 3, 4, 2, 1, 0};
    unsigned long v;
    unsigned long s;
    unsigned long t;

    if (!h || !d) {
        ret = 7;
    } else if (d->size < 0x90) {
        ret = 9;
    } else {
        h->w[0] = ((d->list_type & 7) << 24) | ((d->user_clip & 3) << 16) | ((d->nShadowMode & 3) << 6)
                  | ((d->gouraud & 1) << 1) | 0x808c0110;
        h->w[1] = ((d->depth_mode & 7) << 29) | ((d->culling & 3) << 27) | ((d->z_write & 1) << 26) | 2;
        s = d->image[0].src_blend;
        t = d->image[0].dst_blend;
        if (s > 1 && t > 1) {
            v = (tbl[s] << 29) | (tbl[t] << 26);
        } else if (s == 0) {
            v = 0xb0000000;
        } else {
            v = 0x94000000;
        }
        h->w[2] = v | ((d->image[0].src_select & 1) << 25) | ((d->image[0].dst_select & 1) << 24)
                  | ((d->image[0].fog & 3) << 22) | ((d->image[0].color_clamp & 1) << 21)
                  | ((d->image[0].use_alpha & 1) << 20);
        ret = 0;
    }
    return ret;
}
