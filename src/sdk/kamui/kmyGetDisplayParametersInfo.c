/* Kamui2 display property query (0xca538). Kinds 0-3 read the device state, 4-6 the device mode and p, and 7-11
   the buffer description p, or the device state if p is NULL. */
typedef struct {
    unsigned long mode;
    long format;
    void (*set)(void *s);
    unsigned long clip_x;
    unsigned long clip_y;
    unsigned long burst;
    unsigned long read_size;
    unsigned long write_stride;
    unsigned long read_ctrl;
    unsigned long write_ctrl;
    long x28;
    long x2c;
    long x30;
    long x34;
    unsigned long sync_ctrl;
    unsigned long hblank_int;
    unsigned long vblank_int;
    unsigned long hblank;
    unsigned long sync_load;
    unsigned long vblank;
    unsigned long sync_width;
    unsigned long y_coeff;
    unsigned long scaler;
    unsigned long video_ctrl;
    unsigned long start_x;
    unsigned long start_y;
    long x68;
    long x6c;
    long width;
    long height;
    long off_x;
    long off_y;
    long fb_width;
    long fb_lines;
    long origin_x;
    long origin_y1;
    long origin_y2;
    unsigned long field_off[2];
    long tiles_x;
    unsigned long tiles_y;
    long skip;
    long level;
    long end;
    long start;
    long lines;
    long strip_buffer;
    long strip_lines;
    long pal_sel;
    void (*cb)(void *p);
} KmyDev;


typedef struct {
    unsigned long w[12];
} KmyBufferInfo;

extern volatile KmyDev kmyDisplayExtension;

int kmyGetDisplayRegionSize(unsigned long mode, unsigned long *w, unsigned long *h, KmyBufferInfo *p);

#define FLICKER_FREE ((kmyDisplayExtension.mode & 1) == 1 ? 0 : (kmyDisplayExtension.mode & 0x2c) == 0x20 ? 1UL : 0)

int kmyGetDisplayParametersInfo(unsigned long kind, KmyBufferInfo *p, long *out)
{
    long bpp[6] = {16, 16, 16, 16, 24, 32};
    unsigned long w;
    unsigned long h;

    switch (kind) {
    case 7:
        if (p) {
            KmyBufferInfo *q = p;
            *out = q->w[3];
        } else {
            goto width;
        }
        break;
    case 8:
        if (p) {
            KmyBufferInfo *q = p;
            *out = q->w[4];
        } else if (kmyDisplayExtension.strip_buffer == 0) {
            if (FLICKER_FREE) {
                *out = kmyDisplayExtension.height / 2;
            } else {
                goto height;
            }
        } else {
            *out = kmyDisplayExtension.strip_lines;
        }
        break;
    case 9:
        if (p) {
            KmyBufferInfo *q = p;
            *out = q->w[2];
        } else {
            goto format;
        }
        break;
    case 10:
        if (p) {
            KmyBufferInfo *q = p;
            *out = q->w[1];
        } else {
            goto bits;
        }
        break;
    case 11:
        if (p) {
            KmyBufferInfo *q = p;
            *out = q->w[11] * 8;
        } else {
            *out = kmyDisplayExtension.width * (bpp[kmyDisplayExtension.format] / 8);
        }
        break;
    case 0:
    width:
        *out = kmyDisplayExtension.width;
        break;
    case 1:
    height:
        *out = kmyDisplayExtension.height;
        break;
    case 2:
    format:
        *out = kmyDisplayExtension.format;
        break;
    case 3:
    bits:
        *out = bpp[kmyDisplayExtension.format];
        break;
    case 4:
        kmyGetDisplayRegionSize(kmyDisplayExtension.mode, (unsigned long *)out, 0, p);
        break;
    case 5:
        kmyGetDisplayRegionSize(kmyDisplayExtension.mode, 0, (unsigned long *)out, p);
        break;
    case 6:
        kmyGetDisplayRegionSize(kmyDisplayExtension.mode, &w, &h, p);
        *out = w * h;
        break;
    }
    return 0;
}
