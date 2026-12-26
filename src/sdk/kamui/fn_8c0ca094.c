/* Kamui2 (0xba094): stores the display mode, then hands 525-line non-interlaced sync timings,
   neither NTSC nor PAL, to the mode hook. */
typedef struct {
    long w0;
    long w1;
    long w2;
    long w3;
    long w4;
    long w5;
    long w6;
    long w7;
    long w8;
    long w9;
    long w10;
    long w11;
    long w12;
    long w13;
    long w14;
    long w15;
    long w16;
    long w17;
    long w18;
    long w19;
    long w20;
    long w21;
    long w22;
    long w23;
    long w24;
    long w25;
    long w26;
    long w27;
    long w28;
    long w29;
    long w30;
    long pad31[29];
    long w60;
    long w61;
    long w62;
} KmySync;

typedef struct {
    unsigned long mode;
    unsigned long x4;
    void (*set)(KmySync *s);
    char pc[0xac - 0xc];
    long end;
    long start;
    long lines;
} KmyDev;

extern volatile KmyDev g_8c52aab0;

void fn_8c0cae14(unsigned long mode);

int fn_8c0ca094(unsigned long mode)
{
    KmySync s;

    g_8c52aab0.mode = mode;
    fn_8c0cae14(mode);
    s.w2 = 0x359;
    s.w5 = 0x20c;
    s.w0 = 126;
    s.w1 = 0x345;
    s.w3 = 40;
    s.w4 = 0x208;
    s.w6 = 63;
    s.w7 = 3;
    s.w8 = 0x319;
    s.w9 = 15;
    s.w29 = 0x208;
    s.w30 = 21;
    s.w13 = 0;
    s.w14 = 0;
    s.w15 = 0;
    s.w16 = 0;
    s.w17 = 0;
    s.w28 = 22;
    if (mode & 16) {
        s.w27 = 0;
    } else {
        s.w27 = 1;
    }
    s.w10 = 0;
    s.w11 = 0;
    s.w12 = 0;
    s.w18 = 1;
    s.w19 = 0;
    s.w20 = 0;
    s.w21 = 0;
    s.w22 = 0;
    s.w23 = 0;
    s.w26 = 0;
    s.w24 = 0;
    s.w25 = 0x1e0;
    s.w62 = 0xa8;
    s.w60 = 40;
    s.w61 = 40;
    g_8c52aab0.lines = 0x1e0;
    g_8c52aab0.end = s.w3 + g_8c52aab0.lines;
    g_8c52aab0.start = s.w3;
    g_8c52aab0.set(&s);
    return 0;
}
