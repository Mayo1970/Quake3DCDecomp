/* Kamui2 (0xcb090): read the current field, set the horizontal blank interrupt's line, and read the current
   scan line (size strategy). */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD mode;
    char pad04[0x3c - 0x04];
    KMDWORD hblank;
    char pad40[0x48 - 0x40];
    KMDWORD sync_load;
    char pad4c[0x74 - 0x4c];
    long visible;
    char pad78[0x7c - 0x78];
    long offset_y;
    char pad80[0x8c - 0x80];
    long origin_y;
} KmyDev;

extern volatile KmyDev g_8c52aab0;

int fn_8c0d9e50(KMDWORD reg, KMDWORD value);
KMDWORD fn_8c0d9e5a(KMDWORD reg);

KMDWORD fn_8c0db090(void)
{
    return (fn_8c0d9e5a(0x10c) & 0x400) >> 10;
}

/* The SDK's display-mode tests in this file test a 1 loaded into a register; the variable one reproduces that. */
int fn_8c0db0a6(long line)
{
    KMDWORD one;
    long origin;
    long field_lines;
    long position;
    KMDWORD hblank;

    origin = g_8c52aab0.origin_y + g_8c52aab0.offset_y;
    one = 1;
    if ((g_8c52aab0.mode & one) != 1 && (g_8c52aab0.mode & 0x2c) && one) {
        field_lines = g_8c52aab0.sync_load >> 17;
    } else {
        field_lines = g_8c52aab0.sync_load >> 16;
    }
    if (!((g_8c52aab0.mode & one) == 1 ? one : 0) && (g_8c52aab0.mode & 0x20)) {
        position = (line / 2) + origin;
    } else {
        position = line + origin;
    }
    if (position < 0) {
        position += field_lines;
    }
    if (position > field_lines) {
        position = field_lines;
    }
    if (position < 0) {
        position = 0;
    }
    line = position & 0x3ff;
    hblank = g_8c52aab0.hblank & 0x3ff0000;
    hblank |= line;
    g_8c52aab0.hblank = hblank;
    fn_8c0d9e50(0xc8, hblank);
    return 0;
}

int fn_8c0db132(long line)
{
    KMDWORD one;
    long origin;
    long field_lines;
    long position;
    KMDWORD hblank;

    origin = g_8c52aab0.origin_y + g_8c52aab0.offset_y;
    one = 1;
    if ((g_8c52aab0.mode & one) != 1 && (g_8c52aab0.mode & 0x2c) && one) {
        field_lines = g_8c52aab0.sync_load >> 17;
    } else {
        field_lines = g_8c52aab0.sync_load >> 16;
    }
    if (!((g_8c52aab0.mode & one) == 1 ? one : 0) && (g_8c52aab0.mode & 0x20)) {
        position = (line / 2) + origin;
    } else {
        position = line + origin;
    }
    if (position < 0) {
        position += field_lines;
    }
    if (position > field_lines) {
        position = field_lines;
    }
    if (position < 0) {
        position = 0;
    }
    line = position & 0x3ff;
    hblank = g_8c52aab0.hblank & 0x3ff0000;
    hblank |= line;
    g_8c52aab0.hblank = hblank;
    fn_8c0d9e50(0xc8, hblank);
    return 0;
}

void fn_8c0db1e8(long *line)
{
    /* register: status takes r4, as on the disc */
    register KMDWORD status;
    KMDWORD one;
    long position;
    long origin;
    long visible;
    long field_lines;
    float scale;

    one = 1;
    status = fn_8c0d9e5a(0x10c);
    position = status & 0x3ff;
    origin = g_8c52aab0.origin_y + g_8c52aab0.offset_y;
    visible = g_8c52aab0.visible;
    if ((g_8c52aab0.mode & one) != 1 && (g_8c52aab0.mode & 0x2c) && one) {
        origin += origin;
        if (g_8c52aab0.mode & 0x20) {
            scale = 1.0F;
        } else {
            scale = 0.5F;
        }
    } else {
        scale = 1.0F;
        /* ! applies to mode alone, so this test never passes */
        if (((!g_8c52aab0.mode) & 0x20) && ((g_8c52aab0.mode & one) == 1 ? one : 0)) {
            scale = 0.5F;
        }
    }
    field_lines = g_8c52aab0.sync_load >> 16;
    if ((g_8c52aab0.mode & one) != 1 && (g_8c52aab0.mode & 0x2c) && one) {
        if (status & 0x40000) {
            position++;
        }
    }
    position -= origin;
    position = (long)((float)position * scale);
    if (position <= visible) {
        *line = position;
    } else {
        *line = position - field_lines;
    }
}
