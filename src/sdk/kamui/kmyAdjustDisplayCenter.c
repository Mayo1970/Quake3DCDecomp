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

extern volatile KmDisp kmyDisplayExtension;

int kmiWriteRegister(unsigned long off, unsigned long val);

int kmyAdjustDisplayCenter(unsigned long x, long y, int c)
{
    int ret = 0;
    unsigned long m;
    unsigned long v;

    (void)c;
    if ((long)(kmyDisplayExtension.origin_x + x) > 10) {
        if (kmyDisplayExtension.off_x != x) {
            kmyDisplayExtension.off_x = x;
            kmyDisplayExtension.start_x = kmyDisplayExtension.origin_x + kmyDisplayExtension.off_x;
            kmiWriteRegister(0xec, kmyDisplayExtension.start_x);
        }
    } else {
        ret = 18;
    }
    if (kmyDisplayExtension.origin_y1 + y > 0 && kmyDisplayExtension.origin_y2 + y > 0) {
        if (kmyDisplayExtension.off_y != y) {
            kmyDisplayExtension.start_y =
                (kmyDisplayExtension.origin_y1 + y) | ((kmyDisplayExtension.origin_y2 + y) << 16);
            kmiWriteRegister(0xf0, kmyDisplayExtension.start_y);
            m = kmyDisplayExtension.read_size & 0xfff003ff;
            if (y > 0) {
                v = kmyDisplayExtension.lines;
                if (kmyDisplayExtension.skip < y) {
                    v -= y;
                } else {
                    v -= kmyDisplayExtension.skip;
                }
                if (y + v > (unsigned long)kmyDisplayExtension.lines) {
                    v = kmyDisplayExtension.lines - kmyDisplayExtension.skip;
                }
                if ((unsigned long)kmyDisplayExtension.lines < v) {
                    kmyDisplayExtension.lines = v;
                }
                if ((kmyDisplayExtension.mode & 3) == 1 && !(kmyDisplayExtension.mode & 0x20)) {
                    v = 0xf0 - ((0xf0 - v) >> 1);
                }
            } else if ((kmyDisplayExtension.mode & 3) == 1 && (kmyDisplayExtension.mode & 0x20)) {
                v = 0x1de;
            } else if ((kmyDisplayExtension.mode & 0x42) == 0x42) {
                if (kmyDisplayExtension.mode & 0x20) {
                    v = kmyDisplayExtension.pal_lines / 2 - 2;
                } else {
                    v = kmyDisplayExtension.pal_lines - 2;
                }
            } else {
                v = 0xee;
            }
            kmyDisplayExtension.read_size = ((v & 0x3ff) << 10) | m;
            kmyDisplayExtension.off_y = y;
            kmiWriteRegister(0x44, kmyDisplayExtension.read_ctrl & ~1UL);
            kmiWriteRegister(0x5c, kmyDisplayExtension.read_size);
            kmiWriteRegister(0x44, kmyDisplayExtension.read_ctrl);
        }
    } else {
        ret = 18;
    }
    return ret;
}
