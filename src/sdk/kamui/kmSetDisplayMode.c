/* Kamui2 kmSetDisplayMode (0xa7d80): stores the display mode and runs the setup handler for it and the global's type.
   Returns 1, changing nothing, if that type is neither 0 nor 0x10000. */
typedef struct {
    unsigned long type;
    char pad04[0x0c - 0x04];
    unsigned long mode;
    unsigned long dither;
    unsigned long antialias;
    unsigned long bpp;
    unsigned long flags;
    long vertical_scale_mode;
    int vertical_filter_mode;
    int flicker_filter;
    char pad2c[0x93c - 0x2c];
    int blanked;
    char pad940[0x964 - 0x940];
    unsigned long nDisplayMode;
    unsigned long nPALExtMode;
    unsigned long pal_ext_mode;
    unsigned long no_vsync_wait_at_mode_change;
} KmGlobal;

extern KmGlobal kmiExtension;

void kmyInitializeNTSC(int mode);
void kmyInitializeVGA(int mode);
void kmyInitializePAL(int mode);
void kmyInitializeJAMMA15KHz(int mode);
void kmyInitializeJAMMA31KHz(int mode);
int kmyRequestCallback(int n);
int kmyGetDefaultFilterMode(unsigned long mode, int aa, unsigned long *a, long *b);
int kmyWaitVBlank(void);
int kmySetDisplayBpp(int bpp);
int kmyBlankScreen(int n);

int kmSetDisplayMode(int mode, int bpp, int dither, int aa)
{
    void (*tab[4])(int);

    if (kmiExtension.type == 0) {
        tab[0] = kmyInitializeNTSC;
        tab[1] = kmyInitializeVGA;
        tab[2] = kmyInitializePAL;
        tab[3] = kmyInitializeVGA;
        if ((mode & 0x42) == 0x42) {
            kmiExtension.nDisplayMode = mode;
            kmyRequestCallback(11);
            kmiExtension.pal_ext_mode = kmiExtension.nPALExtMode;
        }
    } else if (kmiExtension.type == 0x10000) {
        tab[0] = kmyInitializeJAMMA15KHz;
        tab[1] = kmyInitializeJAMMA31KHz;
        tab[2] = kmyInitializeJAMMA15KHz;
        tab[3] = kmyInitializeJAMMA31KHz;
    } else {
        return 1;
    }
    kmiExtension.vertical_filter_mode = 1;
    kmiExtension.mode = mode;
    kmiExtension.bpp = bpp;
    kmiExtension.dither = dither;
    kmyGetDefaultFilterMode(kmiExtension.mode, aa, &kmiExtension.antialias, &kmiExtension.vertical_scale_mode);
    if (kmiExtension.vertical_scale_mode == 2 || kmiExtension.vertical_scale_mode == 10 ||
        (kmiExtension.vertical_scale_mode >= 30 && kmiExtension.vertical_scale_mode <= 34)) {
        kmiExtension.flicker_filter = 1;
    } else {
        kmiExtension.flicker_filter = 0;
    }
    kmiExtension.flags |= 3;
    if (kmiExtension.no_vsync_wait_at_mode_change == 0) {
        kmyWaitVBlank();
    }
    tab[mode & 3](mode);
    kmySetDisplayBpp(bpp);
    kmyBlankScreen(1);
    kmiExtension.blanked = 1;
    return 0;
}
