/* Kamui2 (0xba094): stores the display mode, then hands 525-line non-interlaced sync timings,
   neither NTSC nor PAL, to the mode hook. */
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
    unsigned long mode;
    unsigned long format;
    void (*set)(KmySync *s);
    char pc[0xac - 0xc];
    long end;
    long start;
    long lines;
} KmyDev;

extern volatile KmyDev kmyDisplayExtension;

void kmyiSetScreenSize(unsigned long mode);

int kmyInitializeVGA(unsigned long mode)
{
    KmySync s;

    kmyDisplayExtension.mode = mode;
    kmyiSetScreenSize(mode);
    s.line_clocks = 0x359;
    s.lines = 0x20c;
    s.hblank_end = 126;
    s.hblank_start = 0x345;
    s.vblank_end = 40;
    s.vblank_start = 0x208;
    s.hsync_width = 63;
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
    if (mode & 16) {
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
    s.origin_x = 0xa8;
    s.origin_y1 = 40;
    s.origin_y2 = 40;
    kmyDisplayExtension.lines = 0x1e0;
    kmyDisplayExtension.end = s.vblank_end + kmyDisplayExtension.lines;
    kmyDisplayExtension.start = s.vblank_end;
    kmyDisplayExtension.set(&s);
    return 0;
}
