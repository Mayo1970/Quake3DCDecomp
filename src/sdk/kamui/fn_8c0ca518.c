/* Kamui2 video setup object (0xba518-0xbaec4), the Q3 form of SA2 video_kamui_lib.
   The dead if (0) and if (0.0f) blocks are inferred; the match needs them. */
typedef struct {
    long hblank_end;
    long hblank_start;
    long line_clocks;
    long vblank_end;
    long vblank_start;
    long lines;
    long hsync_width;
    long vsync_width;
    long broad_width;
    long equalize_width;
    long ntsc;
    long pal;
    long interlace;
    long hsync_pol;
    long vsync_pol;
    long blank_pol;
    long blank_out;
    long field_source;
    long drive_sync;
    long csync_on_hsync;
    long master_hsync;
    long master_vsync;
    long master_blank;
    long master_csync;
    long second_field;
    long compare_lines;
    long sync_lock;
    long repeat_pixels;
    long pixel_delay;
    long vint_start;
    long vint_end;
    long pad31[29];
    long origin_y1;
    long origin_y2;
    long origin_x;
} KmySync;

typedef struct {
    unsigned long read_width;
    unsigned long read_lines;
    unsigned long modulus;
    unsigned long half_width;
    unsigned long vertical_scale;
    unsigned long filter_a;
    unsigned long filter_b;
    unsigned long scaler_field;
    unsigned long read_enable;
    unsigned long interlace;
    unsigned long repeat_lines;
    unsigned long dither;
    unsigned long write_format;
    unsigned long pad_value;
    unsigned long alpha_cutoff;
    unsigned long read_format;
    unsigned long concat;
    unsigned long write_stride;
    unsigned long video_burst;
    unsigned long video_latency;
    unsigned long write_burst;
    unsigned long max_x;
    unsigned long min_x;
    unsigned long max_y;
    unsigned long min_y;
    unsigned long strip_buffer;
    unsigned long strip_lines;
    unsigned long full_clock;
    unsigned long key_threshold;
} KmyFrame;

typedef struct {
    unsigned long mode;
    long format;
    void (*set)(KmySync *s);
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
    long xb8;
    long xbc;
    long pal_sel;
    void (*cb)(void *p);
} KmyDev;

typedef struct {
    long x0;
    long x4;
    KmyDev *dev;
} KmyHook;

extern volatile KmyDev g_8c52aab0;

int fn_8c0d9e50(unsigned long off, unsigned long val);
unsigned long fn_8c0d9e5a(unsigned long off);
void fn_8c0c8628(void);

/* The disc has tests of constant values. The unsigned KmyFrame fields and
   the 1UL make SHC keep them. */
#define VGA_MODE ((g_8c52aab0.mode & 1) == 1 ? 1UL : 0)
#define TWO_FIELDS ((g_8c52aab0.mode & 1) == 1 ? 0 : (g_8c52aab0.mode & 0x2c) ? 1UL : 0)
#define FLICKER_FREE ((g_8c52aab0.mode & 1) == 1 ? 0 : (g_8c52aab0.mode & 0x2c) == 0x20 ? 1UL : 0)

void fn_8c0cabec(KmySync *s);

void fn_8c0ca518(KmyHook *h)
{
    h->x4 = 1;
}

void fn_8c0ca51e(KmyHook *h)
{
    KmyDev *dev = h->dev;
    dev->set = fn_8c0cabec;
    dev->xb8 = 0;
    dev->cb = (void (*)(void *))fn_8c0ca518;
    fn_8c0c8628();
}

void fn_8c0ca534(void)
{
    fn_8c0d9e50(0x68, g_8c52aab0.clip_x);
    fn_8c0d9e50(0x6c, g_8c52aab0.clip_y);
    fn_8c0d9e50(0x5c, g_8c52aab0.read_size);
    fn_8c0d9e50(0x4c, g_8c52aab0.write_stride);
    fn_8c0d9e50(0x118, g_8c52aab0.y_coeff);
    fn_8c0d9e50(0xf4, g_8c52aab0.scaler);
    fn_8c0d9e50(0x48, g_8c52aab0.write_ctrl);
    fn_8c0d9e50(0x44, g_8c52aab0.read_ctrl & ~1UL);
    fn_8c0d9e50(0xe8, g_8c52aab0.video_ctrl | 8);
}

void fn_8c0ca590(KmyFrame f)
{
    g_8c52aab0.clip_x = (f.min_x & 0x7ff) | ((f.max_x & 0x7ff) << 16);
    g_8c52aab0.clip_y = (f.min_y & 0x7ff) | ((f.max_y & 0x7ff) << 16);
    g_8c52aab0.burst = (f.video_burst & 15) | ((f.video_latency & 31) << 4) |
                       ((f.write_burst & 15) << 9);
    g_8c52aab0.fb_width = f.read_width;
    g_8c52aab0.fb_lines = f.read_lines;
    if (g_8c52aab0.off_y > 0) {
        g_8c52aab0.read_size = (f.read_width & 0x3ff) |
                               ((((long)f.read_lines - g_8c52aab0.off_y) & 0x3ff) << 10) |
                               ((f.modulus & 0x3ff) << 20);
    } else {
        g_8c52aab0.read_size = (f.read_width & 0x3ff) | ((f.read_lines & 0x3ff) << 10) |
                               ((f.modulus & 0x3ff) << 20);
    }
    g_8c52aab0.y_coeff = (unsigned char)f.filter_a | ((unsigned char)f.filter_b << 8);
    g_8c52aab0.scaler = (unsigned short)f.vertical_scale | ((f.half_width & 1) << 16) |
                        ((f.scaler_field & 1) << 18);
    g_8c52aab0.write_stride = f.write_stride & 0x1ff;
    g_8c52aab0.write_ctrl = (f.write_format & 7) | ((f.dither & 1) << 3) |
                            ((unsigned char)f.pad_value << 8) |
                            ((unsigned char)f.alpha_cutoff << 16);
    g_8c52aab0.read_ctrl = (f.read_enable & 1) | ((f.repeat_lines & 1) << 1) |
                           ((f.read_format & 3) << 2) | ((f.concat & 7) << 4) |
                           ((unsigned char)f.key_threshold << 8) |
                           ((f.strip_lines & 31) << 16) | ((long)(f.strip_buffer & 1) << 22) |
                           ((long)(f.full_clock & 1) << 23);
}

int fn_8c0ca734(long format, int aa)
{
    KmyFrame f;
    long pixel_bits[6] = {16, 16, 16, 16, 24, 32};
    long pal_field[5] = {990, 959, 930, 903, 877};
    long pal_double[5] = {1981, 1920, 1861, 1807, 1755};
    long height;
    long extra;
    long fields;
    long width;
    long vfactor;
    long bits;
    long interlace;
    bits = pixel_bits[format];
    if (TWO_FIELDS) {
        interlace = 1;
    } else {
        interlace = 0;
    }
    width = g_8c52aab0.width;
    height = g_8c52aab0.height;
    if (aa && !(g_8c52aab0.mode & 0x20)) {
        vfactor = 2;
    } else {
        vfactor = 1;
    }
    f.read_enable = 1;
    f.alpha_cutoff = 0;
    f.pad_value = 0;
    f.concat = 0;
    f.key_threshold = 0;
    f.strip_lines = 0;
    f.strip_buffer = 0;
    if (VGA_MODE) {
        f.full_clock = 1;
        fields = 1;
        extra = 0;
    } else {
        f.full_clock = 0;
        if (interlace == 1) {
            fields = 2;
            extra = 0;
        } else {
            fields = 1;
            extra = 1;
        }
    }
    switch (bits) {
    case 16:
        if (format == 3) {
            f.write_format = 3;
            f.read_format = 0;
        } else if (format == 0) {
            f.write_format = 1;
            f.read_format = 1;
        } else if (format == 1) {
            f.write_format = 0;
            f.read_format = 0;
        } else {
            f.write_format = 1;
            f.read_format = 1;
        }
        f.dither = 0;
        break;
    case 24:
        f.write_format = 4;
        f.read_format = 2;
        f.dither = 0;
        break;
    case 32:
        f.write_format = 6;
        f.read_format = 3;
        if (0) {
            width = bits;
        }
        f.dither = 0;
        break;
    }
    if (VGA_MODE) {
        if (g_8c52aab0.mode & 0x20) {
            f.repeat_lines = 0;
        } else {
            f.repeat_lines = 1;
        }
    } else {
        f.repeat_lines = 0;
    }
    f.interlace = interlace;
    f.scaler_field = 0;
    f.write_stride = width * bits / 64;
    f.read_width = width * bits / 32 - 1;
    if (interlace == 1) {
        if (g_8c52aab0.mode & 0x20) {
            f.read_lines = height / 2 - 1;
            f.modulus = width * bits / 32 + 1;
            g_8c52aab0.field_off[0] = 0;
            g_8c52aab0.field_off[1] = bits / 8 * width;
        } else {
            f.read_lines = height - 1;
            g_8c52aab0.field_off[0] = 0;
            g_8c52aab0.field_off[1] = bits / 8 * width;
            f.modulus = 1;
        }
    } else if (g_8c52aab0.mode & 1) {
        f.read_lines = height - 1;
        g_8c52aab0.field_off[0] = 0;
        g_8c52aab0.field_off[1] = bits / 8 * width;
        f.modulus = 1;
    } else if (g_8c52aab0.mode & 0x20) {
        f.read_lines = height / 2 - 1;
        g_8c52aab0.field_off[0] = 0;
        g_8c52aab0.field_off[1] = bits / 8 * width;
        f.modulus = width * bits / 32 + 1;
    } else {
        f.read_lines = height - 1;
        g_8c52aab0.field_off[0] = 0;
        g_8c52aab0.field_off[1] = bits / 8 * width;
        f.modulus = 1;
    }
    if (aa) {
        aa = 2;
        f.half_width = 1;
        f.read_lines -= 2;
        if (g_8c52aab0.mode & 1) {
            f.vertical_scale = 0x401;
        } else {
            switch (g_8c52aab0.mode & ~0x13) {
            case 0x64:
            case 0x68:
                f.vertical_scale = pal_field[g_8c52aab0.pal_sel];
                f.modulus = width * bits / 32 + 1;
                break;
            case 0x60:
            case 0x40:
            case 0x44:
                g_8c52aab0.field_off[0] = 0;
                g_8c52aab0.field_off[1] = 0;
                f.vertical_scale = pal_double[g_8c52aab0.pal_sel];
                f.modulus = 1;
                break;
            case 0x24:
            case 0x28:
                f.vertical_scale = 0x401;
                f.modulus = width * bits / 32 + 1;
                break;
            case 0x20:
            case 0:
            case 4:
                g_8c52aab0.field_off[0] = 0;
                g_8c52aab0.field_off[1] = 0;
                f.vertical_scale = 0x800;
                if (0.0f) {
                    height = interlace;
                }
                f.modulus = 1;
                break;
            }
        }
    } else {
        f.half_width = 0;
        f.read_lines--;
        if (FLICKER_FREE) {
            if ((g_8c52aab0.mode & 0x42) == 0x42) {
                f.vertical_scale = pal_double[g_8c52aab0.pal_sel];
            } else {
                f.vertical_scale = 0x800;
            }
            g_8c52aab0.field_off[0] = 0;
            g_8c52aab0.field_off[1] = 0;
            f.modulus = 1;
            f.read_lines--;
        } else if (g_8c52aab0.mode & 1) {
            f.vertical_scale = 0x400;
        } else if ((g_8c52aab0.mode & 0x42) == 0x42) {
            f.vertical_scale = pal_field[g_8c52aab0.pal_sel];
        } else if (g_8c52aab0.mode & 0x20) {
            f.vertical_scale = 0x401;
        } else {
            f.vertical_scale = 0x400;
        }
        aa = 1;
    }
    f.read_lines -= 1;
    f.filter_a = 64;
    f.filter_b = 128;
    g_8c52aab0.tiles_x = width / 32 * aa;
    g_8c52aab0.tiles_y = vfactor * fields * height / 32 + extra;
    if (g_8c52aab0.tiles_y > 15) {
        g_8c52aab0.tiles_y = 15;
    }
    f.video_latency = 9;
    f.video_burst = 6;
    if (bits == 16) {
        f.write_burst = 8;
    } else {
        f.write_burst = 11;
    }
    f.min_x = 0;
    f.max_x = width - 1;
    f.min_y = 0;
    if (FLICKER_FREE) {
        height /= 2;
    }
    f.max_y = height - 1;
    fn_8c0ca590(f);
    g_8c52aab0.skip = 0;
    g_8c52aab0.level = 0;
    return 0;
}

void fn_8c0cabec(KmySync *s)
{
    g_8c52aab0.off_x = 0;
    g_8c52aab0.off_y = 0;
    g_8c52aab0.origin_x = s->origin_x;
    g_8c52aab0.origin_y1 = s->origin_y1;
    g_8c52aab0.origin_y2 = s->origin_y2;
    g_8c52aab0.sync_ctrl = (s->master_vsync << 1) | s->master_hsync | (s->master_csync << 2) | (s->sync_lock << 3) |
                           (s->interlace << 4) | (s->second_field << 5) | (s->ntsc << 6) |
                           (s->pal << 7) | (s->drive_sync << 8) | (s->csync_on_hsync << 9);
    g_8c52aab0.hblank = (s->hblank_start & 0x7ff) | ((s->hblank_end & 0x7ff) << 16);
    g_8c52aab0.hblank_int = (s->hblank_start & 0x7ff) << 16;
    g_8c52aab0.sync_load = (s->line_clocks & 0x7ff) | ((s->lines & 0x7ff) << 16);
    g_8c52aab0.vblank = (s->vblank_start & 0x7ff) | ((s->vblank_end & 0x7ff) << 16);
    g_8c52aab0.vblank_int = (s->vint_start & 0x7ff) | ((s->vint_end & 0x7ff) << 16);
    g_8c52aab0.sync_width = (s->hsync_width & 127) | ((s->vsync_width & 15) << 8) | ((s->broad_width & 0x3ff) << 12) |
                            ((s->equalize_width & 127) << 22);
    g_8c52aab0.video_ctrl = (s->hsync_pol & 1) | ((s->vsync_pol & 1) << 1) | ((s->blank_pol & 1) << 2) |
                            ((s->blank_out & 1) << 3) | ((s->field_source & 15) << 4) |
                            ((s->repeat_pixels & 1) << 8) | ((s->pixel_delay & 63) << 16);
    g_8c52aab0.start_x = g_8c52aab0.origin_x + g_8c52aab0.off_x;
    g_8c52aab0.start_y = (g_8c52aab0.origin_y1 + g_8c52aab0.off_y) |
                         ((g_8c52aab0.origin_y2 + g_8c52aab0.off_y) << 16);
    fn_8c0d9e50(0x44, fn_8c0d9e5a(0x44) & 0x800000);
    fn_8c0d9e50(0x5c, 0);
    fn_8c0d9e50(0xcc, g_8c52aab0.vblank_int);
    fn_8c0d9e50(0xd0, g_8c52aab0.sync_ctrl);
    fn_8c0d9e50(0xd4, g_8c52aab0.hblank);
    fn_8c0d9e50(0xd8, g_8c52aab0.sync_load);
    fn_8c0d9e50(0xdc, g_8c52aab0.vblank);
    fn_8c0d9e50(0xe0, g_8c52aab0.sync_width);
    fn_8c0d9e50(0xec, g_8c52aab0.start_x);
    fn_8c0d9e50(0xf0, g_8c52aab0.start_y);
    fn_8c0d9e50(0xe8, g_8c52aab0.video_ctrl | 8);
    fn_8c0d9e50(0xc8, g_8c52aab0.hblank_int);
}

void fn_8c0cae14(unsigned long mode)
{
    if (mode & 0x20) {
        if ((mode & 0x42) == 0x42) {
            g_8c52aab0.height = 0x200;
        } else {
            g_8c52aab0.height = 0x1e0;
        }
    } else {
        if ((mode & 0x42) == 0x42) {
            g_8c52aab0.height = 0x100;
        } else {
            g_8c52aab0.height = 0xf0;
        }
    }
    if (mode & 0x10) {
        g_8c52aab0.width = 0x280;
    } else {
        g_8c52aab0.width = 0x140;
    }
}

int fn_8c0cae60(long format)
{
    g_8c52aab0.format = format;
    fn_8c0ca734(format, 0);
    fn_8c0ca534();
    return 0;
}
