/* Kamui2 (0xb9844): sync timings of the NTSC RGB display mode. */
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

/* one is unsigned so that SHC still tests the constant this yields, as the code on the disc does. */
#define TWO_FIELDS(m) (((m) & one) == 1 ? 0 : ((m) & 0x2c) ? one : 0)

unsigned long kmyInitializeJAMMA15KHz(unsigned long mode)
{
    KmySync s;
    unsigned long one = 1;

    kmyDisplayExtension.mode = mode;
    kmyiSetScreenSize(mode);
    s.line_clocks = 0x353;
    if (TWO_FIELDS(kmyDisplayExtension.mode)) {
        s.lines = 0x218;
    } else {
        s.lines = 0x10c;
    }
    s.hblank_end = 0x8c;
    s.hblank_start = 0x334;
    if (TWO_FIELDS(kmyDisplayExtension.mode)) {
        s.vblank_end = 36;
        s.vblank_start = 0x214;
    } else {
        s.vblank_end = 18;
        s.vblank_start = 0x10a;
    }
    s.hsync_width = 87;
    if (kmyDisplayExtension.mode & 0x20) {
        s.vint_start = 0x104;
    } else {
        s.vint_start = 0x102;
    }
    s.vint_end = 21;
    if (TWO_FIELDS(kmyDisplayExtension.mode)) {
        s.vsync_width = 12;
    } else {
        s.vsync_width = 6;
    }
    if (TWO_FIELDS(kmyDisplayExtension.mode)) {
        s.broad_width = 0x16c;
    } else {
        s.broad_width = 0x319;
    }
    if (TWO_FIELDS(kmyDisplayExtension.mode)) {
        s.equalize_width = 31;
    } else {
        s.equalize_width = 15;
    }
    s.ntsc = one;
    s.pal = 0;
    if (TWO_FIELDS(kmyDisplayExtension.mode)) {
        s.interlace = one;
    } else {
        s.interlace = 0;
    }
    s.hsync_pol = 0;
    s.vsync_pol = 0;
    s.blank_pol = 0;
    s.blank_out = 0;
    s.field_source = 0;
    s.pixel_delay = 22;
    if (kmyDisplayExtension.mode & 0x10) {
        s.repeat_pixels = 0;
    } else {
        s.repeat_pixels = one;
    }
    s.drive_sync = one;
    s.csync_on_hsync = 0;
    s.master_hsync = 0;
    s.master_vsync = 0;
    s.master_blank = 0;
    s.master_csync = 0;
    s.sync_lock = 0;
    s.origin_x = 0xa0;
    s.compare_lines = 0x1e0;
    s.second_field = 0;
    if (TWO_FIELDS(kmyDisplayExtension.mode)) {
        s.origin_y1 = 23;
    } else {
        s.origin_y1 = 22;
    }
    s.origin_y2 = 23;
    kmyDisplayExtension.lines = 0xf0;
    kmyDisplayExtension.end = s.vblank_end / 2 + kmyDisplayExtension.lines;
    kmyDisplayExtension.start = s.vblank_end;
    kmyDisplayExtension.set(&s);
    return 0;
}
