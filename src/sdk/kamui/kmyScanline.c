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

extern volatile KmyDev kmyDisplayExtension;

int kmiWriteRegister(KMDWORD reg, KMDWORD value);
KMDWORD kmiReadRegister(KMDWORD reg);

KMDWORD kmyIsDisplayOddField(void)
{
    return (kmiReadRegister(0x10c) & 0x400) >> 10;
}

/* The SDK's display-mode tests in this file test a 1 loaded into a register; the variable one reproduces that. */
int kmySetHSyncInterruptLine(long line)
{
    KMDWORD one;
    long origin;
    long field_lines;
    long position;
    KMDWORD hblank;

    origin = kmyDisplayExtension.origin_y + kmyDisplayExtension.offset_y;
    one = 1;
    if ((kmyDisplayExtension.mode & one) != 1 && (kmyDisplayExtension.mode & 0x2c) && one) {
        field_lines = kmyDisplayExtension.sync_load >> 17;
    } else {
        field_lines = kmyDisplayExtension.sync_load >> 16;
    }
    if (!((kmyDisplayExtension.mode & one) == 1 ? one : 0) && (kmyDisplayExtension.mode & 0x20)) {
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
    hblank = kmyDisplayExtension.hblank & 0x3ff0000;
    hblank |= line;
    kmyDisplayExtension.hblank = hblank;
    kmiWriteRegister(0xc8, hblank);
    return 0;
}

int kmSetHSyncLine(long line)
{
    KMDWORD one;
    long origin;
    long field_lines;
    long position;
    KMDWORD hblank;

    origin = kmyDisplayExtension.origin_y + kmyDisplayExtension.offset_y;
    one = 1;
    if ((kmyDisplayExtension.mode & one) != 1 && (kmyDisplayExtension.mode & 0x2c) && one) {
        field_lines = kmyDisplayExtension.sync_load >> 17;
    } else {
        field_lines = kmyDisplayExtension.sync_load >> 16;
    }
    if (!((kmyDisplayExtension.mode & one) == 1 ? one : 0) && (kmyDisplayExtension.mode & 0x20)) {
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
    hblank = kmyDisplayExtension.hblank & 0x3ff0000;
    hblank |= line;
    kmyDisplayExtension.hblank = hblank;
    kmiWriteRegister(0xc8, hblank);
    return 0;
}

void kmGetCurrentScanline(long *line)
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
    status = kmiReadRegister(0x10c);
    position = status & 0x3ff;
    origin = kmyDisplayExtension.origin_y + kmyDisplayExtension.offset_y;
    visible = kmyDisplayExtension.visible;
    if ((kmyDisplayExtension.mode & one) != 1 && (kmyDisplayExtension.mode & 0x2c) && one) {
        origin += origin;
        if (kmyDisplayExtension.mode & 0x20) {
            scale = 1.0F;
        } else {
            scale = 0.5F;
        }
    } else {
        scale = 1.0F;
        /* ! applies to mode alone, so this test never passes */
        if (((!kmyDisplayExtension.mode) & 0x20) && ((kmyDisplayExtension.mode & one) == 1 ? one : 0)) {
            scale = 0.5F;
        }
    }
    field_lines = kmyDisplayExtension.sync_load >> 16;
    if ((kmyDisplayExtension.mode & one) != 1 && (kmyDisplayExtension.mode & 0x2c) && one) {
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
