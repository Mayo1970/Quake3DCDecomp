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
    long strip_buffer;
    long strip_lines;
    long pal_sel;
    void (*cb)(void *p);
} KmyDev;

typedef struct {
    long x0;
    long nPALExtMode;
    KmyDev *dev;
} KmyHook;

extern volatile KmyDev kmyDisplayExtension;

int kmiWriteRegister(unsigned long off, unsigned long val);
unsigned long kmiReadRegister(unsigned long off);
void kmiInitFBControl(void);

/* The disc has tests of constant values. The unsigned KmyFrame fields and
   the 1UL make SHC keep them. */
#define VGA_MODE ((kmyDisplayExtension.mode & 1) == 1 ? 1UL : 0)
#define TWO_FIELDS ((kmyDisplayExtension.mode & 1) == 1 ? 0 : (kmyDisplayExtension.mode & 0x2c) ? 1UL : 0)
#define FLICKER_FREE ((kmyDisplayExtension.mode & 1) == 1 ? 0 : (kmyDisplayExtension.mode & 0x2c) == 0x20 ? 1UL : 0)

void kmySetSyncRegs(KmySync *s);

void _kmyiDefaultPALEXTCallbackFunc(KmyHook *h)
{
    h->nPALExtMode = 1;
}

void kmiInitializeDisplayModule(KmyHook *h)
{
    KmyDev *dev = h->dev;
    dev->set = kmySetSyncRegs;
    dev->strip_buffer = 0;
    dev->cb = (void (*)(void *))_kmyiDefaultPALEXTCallbackFunc;
    kmiInitFBControl();
}

void kmyWriteFrameRegs(void)
{
    kmiWriteRegister(0x68, kmyDisplayExtension.clip_x);
    kmiWriteRegister(0x6c, kmyDisplayExtension.clip_y);
    kmiWriteRegister(0x5c, kmyDisplayExtension.read_size);
    kmiWriteRegister(0x4c, kmyDisplayExtension.write_stride);
    kmiWriteRegister(0x118, kmyDisplayExtension.y_coeff);
    kmiWriteRegister(0xf4, kmyDisplayExtension.scaler);
    kmiWriteRegister(0x48, kmyDisplayExtension.write_ctrl);
    kmiWriteRegister(0x44, kmyDisplayExtension.read_ctrl & ~1UL);
    kmiWriteRegister(0xe8, kmyDisplayExtension.video_ctrl | 8);
}

void kmyPackFrameRegs(KmyFrame f)
{
    kmyDisplayExtension.clip_x = (f.min_x & 0x7ff) | ((f.max_x & 0x7ff) << 16);
    kmyDisplayExtension.clip_y = (f.min_y & 0x7ff) | ((f.max_y & 0x7ff) << 16);
    kmyDisplayExtension.burst = (f.video_burst & 15) | ((f.video_latency & 31) << 4) |
                       ((f.write_burst & 15) << 9);
    kmyDisplayExtension.fb_width = f.read_width;
    kmyDisplayExtension.fb_lines = f.read_lines;
    if (kmyDisplayExtension.off_y > 0) {
        kmyDisplayExtension.read_size = (f.read_width & 0x3ff) |
                               ((((long)f.read_lines - kmyDisplayExtension.off_y) & 0x3ff) << 10) |
                               ((f.modulus & 0x3ff) << 20);
    } else {
        kmyDisplayExtension.read_size = (f.read_width & 0x3ff) | ((f.read_lines & 0x3ff) << 10) |
                               ((f.modulus & 0x3ff) << 20);
    }
    kmyDisplayExtension.y_coeff = (unsigned char)f.filter_a | ((unsigned char)f.filter_b << 8);
    kmyDisplayExtension.scaler = (unsigned short)f.vertical_scale | ((f.half_width & 1) << 16) |
                        ((f.scaler_field & 1) << 18);
    kmyDisplayExtension.write_stride = f.write_stride & 0x1ff;
    kmyDisplayExtension.write_ctrl = (f.write_format & 7) | ((f.dither & 1) << 3) |
                            ((unsigned char)f.pad_value << 8) |
                            ((unsigned char)f.alpha_cutoff << 16);
    kmyDisplayExtension.read_ctrl = (f.read_enable & 1) | ((f.repeat_lines & 1) << 1) |
                           ((f.read_format & 3) << 2) | ((f.concat & 7) << 4) |
                           ((unsigned char)f.key_threshold << 8) |
                           ((f.strip_lines & 31) << 16) | ((long)(f.strip_buffer & 1) << 22) |
                           ((long)(f.full_clock & 1) << 23);
}

int kmySetupFrameFormat(long format, int aa)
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
    width = kmyDisplayExtension.width;
    height = kmyDisplayExtension.height;
    if (aa && !(kmyDisplayExtension.mode & 0x20)) {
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
        if (kmyDisplayExtension.mode & 0x20) {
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
        if (kmyDisplayExtension.mode & 0x20) {
            f.read_lines = height / 2 - 1;
            f.modulus = width * bits / 32 + 1;
            kmyDisplayExtension.field_off[0] = 0;
            kmyDisplayExtension.field_off[1] = bits / 8 * width;
        } else {
            f.read_lines = height - 1;
            kmyDisplayExtension.field_off[0] = 0;
            kmyDisplayExtension.field_off[1] = bits / 8 * width;
            f.modulus = 1;
        }
    } else if (kmyDisplayExtension.mode & 1) {
        f.read_lines = height - 1;
        kmyDisplayExtension.field_off[0] = 0;
        kmyDisplayExtension.field_off[1] = bits / 8 * width;
        f.modulus = 1;
    } else if (kmyDisplayExtension.mode & 0x20) {
        f.read_lines = height / 2 - 1;
        kmyDisplayExtension.field_off[0] = 0;
        kmyDisplayExtension.field_off[1] = bits / 8 * width;
        f.modulus = width * bits / 32 + 1;
    } else {
        f.read_lines = height - 1;
        kmyDisplayExtension.field_off[0] = 0;
        kmyDisplayExtension.field_off[1] = bits / 8 * width;
        f.modulus = 1;
    }
    if (aa) {
        aa = 2;
        f.half_width = 1;
        f.read_lines -= 2;
        if (kmyDisplayExtension.mode & 1) {
            f.vertical_scale = 0x401;
        } else {
            switch (kmyDisplayExtension.mode & ~0x13) {
            case 0x64:
            case 0x68:
                f.vertical_scale = pal_field[kmyDisplayExtension.pal_sel];
                f.modulus = width * bits / 32 + 1;
                break;
            case 0x60:
            case 0x40:
            case 0x44:
                kmyDisplayExtension.field_off[0] = 0;
                kmyDisplayExtension.field_off[1] = 0;
                f.vertical_scale = pal_double[kmyDisplayExtension.pal_sel];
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
                kmyDisplayExtension.field_off[0] = 0;
                kmyDisplayExtension.field_off[1] = 0;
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
            if ((kmyDisplayExtension.mode & 0x42) == 0x42) {
                f.vertical_scale = pal_double[kmyDisplayExtension.pal_sel];
            } else {
                f.vertical_scale = 0x800;
            }
            kmyDisplayExtension.field_off[0] = 0;
            kmyDisplayExtension.field_off[1] = 0;
            f.modulus = 1;
            f.read_lines--;
        } else if (kmyDisplayExtension.mode & 1) {
            f.vertical_scale = 0x400;
        } else if ((kmyDisplayExtension.mode & 0x42) == 0x42) {
            f.vertical_scale = pal_field[kmyDisplayExtension.pal_sel];
        } else if (kmyDisplayExtension.mode & 0x20) {
            f.vertical_scale = 0x401;
        } else {
            f.vertical_scale = 0x400;
        }
        aa = 1;
    }
    f.read_lines -= 1;
    f.filter_a = 64;
    f.filter_b = 128;
    kmyDisplayExtension.tiles_x = width / 32 * aa;
    kmyDisplayExtension.tiles_y = vfactor * fields * height / 32 + extra;
    if (kmyDisplayExtension.tiles_y > 15) {
        kmyDisplayExtension.tiles_y = 15;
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
    kmyPackFrameRegs(f);
    kmyDisplayExtension.skip = 0;
    kmyDisplayExtension.level = 0;
    return 0;
}

void kmySetSyncRegs(KmySync *s)
{
    kmyDisplayExtension.off_x = 0;
    kmyDisplayExtension.off_y = 0;
    kmyDisplayExtension.origin_x = s->origin_x;
    kmyDisplayExtension.origin_y1 = s->origin_y1;
    kmyDisplayExtension.origin_y2 = s->origin_y2;
    kmyDisplayExtension.sync_ctrl =
        (s->master_vsync << 1) | s->master_hsync | (s->master_csync << 2) | (s->sync_lock << 3) |
                           (s->interlace << 4) | (s->second_field << 5) | (s->ntsc << 6) |
                           (s->pal << 7) | (s->drive_sync << 8) | (s->csync_on_hsync << 9);
    kmyDisplayExtension.hblank = (s->hblank_start & 0x7ff) | ((s->hblank_end & 0x7ff) << 16);
    kmyDisplayExtension.hblank_int = (s->hblank_start & 0x7ff) << 16;
    kmyDisplayExtension.sync_load = (s->line_clocks & 0x7ff) | ((s->lines & 0x7ff) << 16);
    kmyDisplayExtension.vblank = (s->vblank_start & 0x7ff) | ((s->vblank_end & 0x7ff) << 16);
    kmyDisplayExtension.vblank_int = (s->vint_start & 0x7ff) | ((s->vint_end & 0x7ff) << 16);
    kmyDisplayExtension.sync_width =
        (s->hsync_width & 127) | ((s->vsync_width & 15) << 8) | ((s->broad_width & 0x3ff) << 12) |
                            ((s->equalize_width & 127) << 22);
    kmyDisplayExtension.video_ctrl = (s->hsync_pol & 1) | ((s->vsync_pol & 1) << 1) | ((s->blank_pol & 1) << 2) |
                            ((s->blank_out & 1) << 3) | ((s->field_source & 15) << 4) |
                            ((s->repeat_pixels & 1) << 8) | ((s->pixel_delay & 63) << 16);
    kmyDisplayExtension.start_x = kmyDisplayExtension.origin_x + kmyDisplayExtension.off_x;
    kmyDisplayExtension.start_y = (kmyDisplayExtension.origin_y1 + kmyDisplayExtension.off_y) |
                         ((kmyDisplayExtension.origin_y2 + kmyDisplayExtension.off_y) << 16);
    kmiWriteRegister(0x44, kmiReadRegister(0x44) & 0x800000);
    kmiWriteRegister(0x5c, 0);
    kmiWriteRegister(0xcc, kmyDisplayExtension.vblank_int);
    kmiWriteRegister(0xd0, kmyDisplayExtension.sync_ctrl);
    kmiWriteRegister(0xd4, kmyDisplayExtension.hblank);
    kmiWriteRegister(0xd8, kmyDisplayExtension.sync_load);
    kmiWriteRegister(0xdc, kmyDisplayExtension.vblank);
    kmiWriteRegister(0xe0, kmyDisplayExtension.sync_width);
    kmiWriteRegister(0xec, kmyDisplayExtension.start_x);
    kmiWriteRegister(0xf0, kmyDisplayExtension.start_y);
    kmiWriteRegister(0xe8, kmyDisplayExtension.video_ctrl | 8);
    kmiWriteRegister(0xc8, kmyDisplayExtension.hblank_int);
}

void kmyiSetScreenSize(unsigned long mode)
{
    if (mode & 0x20) {
        if ((mode & 0x42) == 0x42) {
            kmyDisplayExtension.height = 0x200;
        } else {
            kmyDisplayExtension.height = 0x1e0;
        }
    } else {
        if ((mode & 0x42) == 0x42) {
            kmyDisplayExtension.height = 0x100;
        } else {
            kmyDisplayExtension.height = 0xf0;
        }
    }
    if (mode & 0x10) {
        kmyDisplayExtension.width = 0x280;
    } else {
        kmyDisplayExtension.width = 0x140;
    }
}

int kmySetDisplayBpp(long format)
{
    kmyDisplayExtension.format = format;
    kmySetupFrameFormat(format, 0);
    kmyWriteFrameRegs();
    return 0;
}
