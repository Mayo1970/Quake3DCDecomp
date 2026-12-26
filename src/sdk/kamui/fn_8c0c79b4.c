/* Kamui2 (0xb79b4): sets the display start to its origin plus x and y, and recomputes the frame buffer read lines
   when y changes. Returns 18 if x or y puts the start out of range; an axis in range is still applied. */
typedef struct {
    unsigned long mode;
    char p04[0x18 - 0x04];
    unsigned long read_size;
    char p1c[0x20 - 0x1c];
    unsigned long read_ctrl;
    char p24[0x60 - 0x24];
    unsigned long start_x;
    unsigned long start_y;
    char p68[0x74 - 0x68];
    long pal_lines;
    unsigned long off_x;
    long off_y;
    char p80[0x84 - 0x80];
    long lines;
    long origin_x;
    long origin_y1;
    long origin_y2;
    char p94[0xa4 - 0x94];
    long skip;
} KmDisp;

extern volatile KmDisp g_8c52aab0;

int fn_8c0d9e50(unsigned long off, unsigned long val);

int fn_8c0c79b4(unsigned long x, long y, int c)
{
    int ret = 0;
    unsigned long m;
    unsigned long v;

    (void)c;
    if ((long)(g_8c52aab0.origin_x + x) > 10) {
        if (g_8c52aab0.off_x != x) {
            g_8c52aab0.off_x = x;
            g_8c52aab0.start_x = g_8c52aab0.origin_x + g_8c52aab0.off_x;
            fn_8c0d9e50(0xec, g_8c52aab0.start_x);
        }
    } else {
        ret = 18;
    }
    if (g_8c52aab0.origin_y1 + y > 0 && g_8c52aab0.origin_y2 + y > 0) {
        if (g_8c52aab0.off_y != y) {
            g_8c52aab0.start_y = (g_8c52aab0.origin_y1 + y) | ((g_8c52aab0.origin_y2 + y) << 16);
            fn_8c0d9e50(0xf0, g_8c52aab0.start_y);
            m = g_8c52aab0.read_size & 0xfff003ff;
            if (y > 0) {
                v = g_8c52aab0.lines;
                if (g_8c52aab0.skip < y) {
                    v -= y;
                } else {
                    v -= g_8c52aab0.skip;
                }
                if (y + v > (unsigned long)g_8c52aab0.lines) {
                    v = g_8c52aab0.lines - g_8c52aab0.skip;
                }
                if ((unsigned long)g_8c52aab0.lines < v) {
                    g_8c52aab0.lines = v;
                }
                if ((g_8c52aab0.mode & 3) == 1 && !(g_8c52aab0.mode & 0x20)) {
                    v = 0xf0 - ((0xf0 - v) >> 1);
                }
            } else if ((g_8c52aab0.mode & 3) == 1 && (g_8c52aab0.mode & 0x20)) {
                v = 0x1de;
            } else if ((g_8c52aab0.mode & 0x42) == 0x42) {
                if (g_8c52aab0.mode & 0x20) {
                    v = g_8c52aab0.pal_lines / 2 - 2;
                } else {
                    v = g_8c52aab0.pal_lines - 2;
                }
            } else {
                v = 0xee;
            }
            g_8c52aab0.read_size = ((v & 0x3ff) << 10) | m;
            g_8c52aab0.off_y = y;
            fn_8c0d9e50(0x44, g_8c52aab0.read_ctrl & ~1UL);
            fn_8c0d9e50(0x5c, g_8c52aab0.read_size);
            fn_8c0d9e50(0x44, g_8c52aab0.read_ctrl);
        }
    } else {
        ret = 18;
    }
    return ret;
}
