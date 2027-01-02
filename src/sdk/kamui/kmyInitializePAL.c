/* Kamui2 (0xb9d6c): sync timings of the PAL display modes, and the vertical size query hook.
   The dead if (0) blocks are inferred; the match needs them. */
typedef struct {
    unsigned long hblank_end;
    unsigned long hblank_start;
    unsigned long line_clocks;
    long vblank_end;
    unsigned long vblank_start;
    unsigned long lines;
    unsigned long hsync_width;
    unsigned long vsync_width;
    unsigned long broad_width;
    unsigned long equalize_width;
    unsigned long ntsc;
    unsigned long pal;
    unsigned long interlace;
    unsigned long hsync_pol;
    unsigned long vsync_pol;
    unsigned long blank_pol;
    unsigned long blank_out;
    unsigned long field_source;
    unsigned long drive_sync;
    unsigned long csync_on_hsync;
    unsigned long master_hsync;
    unsigned long master_vsync;
    unsigned long master_blank;
    unsigned long master_csync;
    unsigned long second_field;
    unsigned long compare_lines;
    unsigned long sync_lock;
    unsigned long repeat_pixels;
    unsigned long pixel_delay;
    unsigned long vint_start;
    unsigned long vint_end;
    unsigned long pad31[29];
    unsigned long origin_y1;
    unsigned long origin_y2;
    unsigned long origin_x;
} KmySync;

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
    long in;
    long out;
} KmyQuery;

extern volatile KmyDev kmyDisplayExtension;

void kmyiSetScreenSize(unsigned long mode);
long kmyiGetPALExtRatio(unsigned long mode);
void _kmyiDefaultPALEXTCallbackFunc(void *p);

/* 1UL makes the result unsigned; with it SHC keeps the tests of constants
   that the disc has. */
#define TWO_FIELDS(m) (((m) & 1) == 1 ? 0 : ((m) & 0x2c) ? 1UL : 0)

int kmyInitializePAL(unsigned long mode)
{
    KmySync s;

    kmyDisplayExtension.mode = mode;
    kmyiSetScreenSize(mode);
    if ((mode & 0x42) == 0x42) {
        long heights[5] = {0x1f0, 0x200, 0x210, 0x220, 0x230};
        kmyDisplayExtension.pal_sel = kmyiGetPALExtRatio(mode);
        kmyDisplayExtension.height = heights[kmyDisplayExtension.pal_sel];
        if (!(mode & 0x20)) {
            kmyDisplayExtension.height = kmyDisplayExtension.height / 2;
        }
    }
    s.line_clocks = 0x35f;
    s.hblank_end = 0x8d;
    s.hblank_start = 0x34b;
    s.hsync_width = 63;
    if (TWO_FIELDS(mode)) {
        s.lines = 0x270;
    } else {
        s.lines = 0x138;
    }
    if ((mode & 0x42) == 0x42) {
        if (0) { s.vblank_end = 44; }
        if (TWO_FIELDS(mode)) {
            s.vblank_end = 44;
            s.vblank_start = 0x26c;
        } else {
            s.vblank_end = 22;
            s.vblank_start = 0x134;
        }
        if (mode & 0x20) {
            s.vint_start = 0x136;
        } else {
            s.vint_start = 0x134;
        }
        if (0) { s.vint_start = 0x136; }
    } else {
        if (TWO_FIELDS(mode)) {
            s.vblank_end = 44;
            s.vblank_start = 0x26c;
        } else {
            s.vblank_end = 22;
            s.vblank_start = 0x134;
        }
        if (0) { s.vint_start = 0x136; }
        if (mode & 0x20) {
            s.vint_start = 0x136;
        } else {
            s.vint_start = 0x134;
        }
    }
    s.vint_end = 21;
    if (TWO_FIELDS(mode)) {
        s.broad_width = 0x16a;
        s.equalize_width = 31;
        s.vsync_width = 5;
        s.interlace = 1;
    } else {
        s.broad_width = 0x31f;
        s.equalize_width = 15;
        s.vsync_width = 3;
        s.interlace = 0;
    }
    s.hsync_pol = 0;
    s.vsync_pol = 0;
    s.blank_pol = 0;
    s.blank_out = 0;
    if (TWO_FIELDS(mode)) {
        s.field_source = 0;
    } else {
        s.field_source = 2;
    }
    s.pixel_delay = 22;
    if (mode & 0x10) {
        s.repeat_pixels = 0;
    } else {
        s.repeat_pixels = 1;
    }
    s.ntsc = 0;
    s.pal = 1;
    s.drive_sync = 1;
    s.csync_on_hsync = 0;
    s.master_hsync = 0;
    s.master_vsync = 0;
    s.master_blank = 0;
    s.master_csync = 0;
    s.sync_lock = 0;
    s.second_field = 0;
    s.compare_lines = 0xf0;
    s.origin_x = 0xae;
    if ((mode & 0x42) == 0x42) {
        long origins[5] = {42, 38, 34, 30, 26};
        s.origin_y2 = origins[kmyDisplayExtension.pal_sel];
        if (TWO_FIELDS(mode)) {
            s.origin_y1 = s.origin_y2 - 1;
        } else {
            s.origin_y1 = s.origin_y2;
        }
        if (mode & 0x20) {
            kmyDisplayExtension.lines = kmyDisplayExtension.height / 2;
        } else {
            kmyDisplayExtension.lines = kmyDisplayExtension.height;
        }
    } else {
        if (TWO_FIELDS(mode)) {
            s.origin_y1 = 45;
        } else {
            s.origin_y1 = 46;
        }
        s.origin_y2 = 46;
        kmyDisplayExtension.lines = 0.0f ? 0 : 0xf0;
    }
    kmyDisplayExtension.end = s.vblank_end / 2 + kmyDisplayExtension.lines;
    kmyDisplayExtension.start = s.vblank_end;
    kmyDisplayExtension.set(&s);
    return 0;
}

int kmyRegisterPALEXTCallback(void (*cb)(void *p))
{
    if (cb) {
        kmyDisplayExtension.cb = cb;
        return 0;
    } else {
        kmyDisplayExtension.cb = _kmyiDefaultPALEXTCallbackFunc;
        return 0xeeee;
    }
}

long kmyiGetPALExtRatio(unsigned long mode)
{
    KmyQuery q;

    q.in = mode;
    kmyDisplayExtension.cb(&q);
    if (q.out < 0 || q.out > 4) {
        q.out = 1;
    }
    return q.out;
}
