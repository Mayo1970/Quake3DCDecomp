/* Kamui2 (0xb9a5c): sync timings of the VGA display mode. */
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

unsigned long kmyInitializeJAMMA31KHz(unsigned long mode)
{
    KmySync s;

    kmyDisplayExtension.mode = mode;
    kmyiSetScreenSize(mode);
    s.line_clocks = 0x353;
    s.lines = 0x211;
    s.hblank_end = 0x88;
    s.hblank_start = 0x343;
    s.vblank_end = 36;
    s.vblank_start = 0x208;
    s.hsync_width = 81;
    s.vsync_width = 3;
    s.broad_width = 0x319;
    s.equalize_width = 15;
    s.vint_start = 0x208;
    s.vint_end = 21;
    s.hsync_pol = 0;
    s.vsync_pol = 0;
    s.blank_pol = 0;
    s.blank_out = 0;
    s.field_source = 0;
    s.pixel_delay = 22;
    if (mode & 0x10) {
        s.repeat_pixels = 0;
    } else {
        s.repeat_pixels = 1;
    }
    s.ntsc = 0;
    s.pal = 0;
    s.interlace = 0;
    s.drive_sync = 1;
    s.csync_on_hsync = 0;
    s.master_hsync = 0;
    s.master_vsync = 0;
    s.master_blank = 0;
    s.master_csync = 0;
    s.sync_lock = 0;
    s.second_field = 0;
    s.compare_lines = 0x1e0;
    s.origin_x = 0x90;
    s.origin_y1 = 35;
    s.origin_y2 = 35;
    s.origin_x = 0xa5;
    s.origin_y1 = 36;
    s.origin_y2 = 36;
    kmyDisplayExtension.lines = 0x1e0;
    kmyDisplayExtension.end = s.vblank_end + kmyDisplayExtension.lines;
    kmyDisplayExtension.start = s.vblank_end;
    kmyDisplayExtension.set(&s);
    return 0;
}
