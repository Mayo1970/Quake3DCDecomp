/* Kamui2 kmSetDisplayMode (0xa7d80): stores the display mode and runs the setup handler for it and the global's type.
   Returns 1, changing nothing, if that type is neither 0 nor 0x10000. */
typedef struct {
    unsigned long type;
    char pad04[0x0c - 0x04];
    unsigned long mode;
    unsigned long dither;
    unsigned long x14;
    unsigned long bpp;
    unsigned long flags;
    long x20;
    int x24;
    int x28;
    char pad2c[0x93c - 0x2c];
    int x93c;
    char pad940[0x964 - 0x940];
    unsigned long x964;
    unsigned long x968;
    unsigned long x96c;
    unsigned long x970;
} KmGlobal;

extern KmGlobal g_8c527644;

void fn_8c0c9b74(int mode);
void fn_8c0ca094(int mode);
void fn_8c0c9d6c(int mode);
void fn_8c0c9844(int mode);
void fn_8c0c9a5c(int mode);
int fn_8c0ca1c4(int n);
int fn_8c0c8ebc(unsigned long mode, int aa, unsigned long *a, long *b);
int kmyWaitVBlank(void);
int fn_8c0cae60(int bpp);
int fn_8c0c7e28(int n);

int kmSetDisplayMode(int mode, int bpp, int dither, int aa)
{
    void (*tab[4])(int);

    if (g_8c527644.type == 0) {
        tab[0] = fn_8c0c9b74;
        tab[1] = fn_8c0ca094;
        tab[2] = fn_8c0c9d6c;
        tab[3] = fn_8c0ca094;
        if ((mode & 0x42) == 0x42) {
            g_8c527644.x964 = mode;
            fn_8c0ca1c4(11);
            g_8c527644.x96c = g_8c527644.x968;
        }
    } else if (g_8c527644.type == 0x10000) {
        tab[0] = fn_8c0c9844;
        tab[1] = fn_8c0c9a5c;
        tab[2] = fn_8c0c9844;
        tab[3] = fn_8c0c9a5c;
    } else {
        return 1;
    }
    g_8c527644.x24 = 1;
    g_8c527644.mode = mode;
    g_8c527644.bpp = bpp;
    g_8c527644.dither = dither;
    fn_8c0c8ebc(g_8c527644.mode, aa, &g_8c527644.x14, &g_8c527644.x20);
    if (g_8c527644.x20 == 2 || g_8c527644.x20 == 10 ||
        (g_8c527644.x20 >= 30 && g_8c527644.x20 <= 34)) {
        g_8c527644.x28 = 1;
    } else {
        g_8c527644.x28 = 0;
    }
    g_8c527644.flags |= 3;
    if (g_8c527644.x970 == 0) {
        kmyWaitVBlank();
    }
    tab[mode & 3](mode);
    fn_8c0cae60(bpp);
    fn_8c0c7e28(1);
    g_8c527644.x93c = 1;
    return 0;
}
