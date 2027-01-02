/* Kamui2 kmGenerateStripHead03 (0xa8cf8): builds the PVR polygon header of a strip with one texture. */
typedef struct {
    unsigned long type;
    unsigned long depth;
    unsigned long format;
    unsigned long width;
    unsigned long height;
    unsigned long size;
    unsigned long flags;
    unsigned long addr;
} KmSurface;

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
    KmSurface *surface;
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

int kmGenerateStripHead03(KmStripHead *h, KmStripContext *d)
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
        ret = 0;
        h->w[0] = ((d->list_type & 7) << 24) | ((d->user_clip & 3) << 16) | ((d->nShadowMode & 3) << 6)
                  | ((d->offset & 1) << 2) | ((d->gouraud & 1) << 1) | 0x808c0108;
        h->w[1] = ((d->depth_mode & 7) << 29) | ((d->culling & 3) << 27) | ((d->z_write & 1) << 26)
                  | ((d->d_calc & 1) << 20) | 8;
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
                  | ((d->image[0].use_alpha & 1) << 20) | ((d->image[0].ignore_texture_alpha & 1) << 19)
                  | ((d->image[0].flip_uv & 3) << 17) | ((d->image[0].clamp_uv & 3) << 15)
                  | ((d->image[0].filter & 3) << 13) | ((d->image[0].super_sample & 1) << 12)
                  | ((d->image[0].mipmap_adjust & 15) << 8) | ((d->image[0].shading & 3) << 6);
        if (d->image[0].surface) {
            h->w[2] |= d->image[0].surface->flags & 63;
            if (!(d->image[0].surface->flags & 0x8000)) {
                h->w[3] = (d->image[0].surface->flags & 0xc6000000) | (d->image[0].surface->format & 0x38000000)
                          | (d->image[0].surface->addr >> 3);
            } else {
                h->w[3] = (d->image[0].surface->flags & 0xc0000000) | (d->image[0].surface->format & 0x38000000)
                          | ((d->image[0].palette_bank & 63) << 21) | (d->image[0].surface->addr >> 3);
            }
        } else {
            ret = 14;
        }
    }
    return ret;
}
