/* Kamui2 frame buffer slots: claim a free slot, release it, set the two display start addresses.
   The dead if (0) block is inferred; the match needs it. */
typedef struct {
    unsigned long f00;
    unsigned long f04;
    unsigned long f08;
    unsigned long f0c;
    unsigned long f10;
    char p14[0x1c - 0x14];
    unsigned long f1c;
    char p20[0x24 - 0x20];
    unsigned long f24;
    unsigned long used;
    unsigned long f2c;
    char p30[0x34 - 0x30];
} KmyFb;

typedef struct {
    unsigned long mode;
    unsigned long bpp;
    char p08[0x70 - 0x08];
    unsigned long width;
    unsigned long height;
    char p78[0x94 - 0x78];
    unsigned long field_off[2];
    char p9c[0xb8 - 0x9c];
    unsigned long direct;
} KmyDev;

extern volatile KmyDev g_8c52aab0;
extern KmyFb g_8c52ab78[4];
extern volatile unsigned long g_8c52ab20;
extern volatile unsigned long g_8c52ab24;

int fn_8c0d9e50(unsigned long off, unsigned long val);
int fn_8c0da538(long id, long sub, long *out);

void fn_8c0c8628(void)
{
    KmyFb *p;

    p = g_8c52ab78;
    do {
        p->used = 0;
        p++;
    } while (p < &g_8c52ab78[4]);
}

KmyFb *fn_8c0c863e(unsigned long addr)
{
    int found = 0;
    long bpp[6] = {2, 2, 2, 2, 3, 4};
    KmyFb *p;
    long i;

    for (i = 0; i < 4; i++) {
        if (g_8c52ab78[i].used == 0) {
            found = 1;
            p = &g_8c52ab78[i];
            break;
        }
    }
    if (!found) {
        return 0;
    }
    p->used = 1;
    p->f1c = addr;
    p->f24 = addr;
    p->f00 = 0;
    p->f04 = bpp[(long)g_8c52aab0.bpp] << 3;
    p->f08 = g_8c52aab0.bpp;
    p->f0c = g_8c52ab20;
    p->f10 = g_8c52ab24;
    p->f2c = (g_8c52ab20 * p->f04) >> 6;
    return p;
}

int fn_8c0c86ca(KmyFb *fb, unsigned long *out)
{
    long i;
    int found = 0;

    if (out != 0) {
        for (i = 0; i < 4; i++) {
            if (&g_8c52ab78[i] == fb) {
                found = 1;
            }
        }
        if (0) {
            out++;
        }
        if (found && fb->used) {
            *out = fb->f1c;
        }
        return 0;
    }
    return 0xeeee;
}

int fn_8c0c870a(KmyFb *h)
{
    int found = 0;
    long i;
    KmyFb *fb;

    if (h == 0) {
        return 0;
    }
    fb = h;
    for (i = 0; i < 4; i++) {
        if (&g_8c52ab78[i] == fb) {
            found = 1;
        }
    }
    if (found && fb->used) {
        fb->used = 0;
    }
    return 0;
}

int fn_8c0c875a(KmyFb *a, KmyFb *b)
{
    unsigned long s0;
    unsigned long s1;

    if (((g_8c52aab0.mode & 1) == 1 ? 0 : (g_8c52aab0.mode & 44) == 32 ? 1UL : 0)
        || g_8c52aab0.direct == 1) {
        if (a != 0) {
            s0 = a->f1c;
        } else {
            return 0xeeee;
        }
        if (b != 0) {
            s1 = b->f1c;
        } else {
            return 0xeeee;
        }
        if (g_8c52aab0.direct == 1) {
            fn_8c0d9e50(0x60, s0);
            fn_8c0d9e50(0x64, s1);
        }
    } else {
        if (a != 0) {
            s0 = (unsigned long)((char *)a->f1c + g_8c52aab0.field_off[0]);
            s1 = (unsigned long)((char *)a->f1c + g_8c52aab0.field_off[1]);
        } else if (b != 0) {
            s0 = (unsigned long)((char *)b->f1c + g_8c52aab0.field_off[0]);
            s1 = (unsigned long)((char *)b->f1c + g_8c52aab0.field_off[1]);
        } else {
            return 0xeeee;
        }
    }
    fn_8c0d9e50(0x50, s0);
    fn_8c0d9e50(0x54, s1);
    return 0;
}

long fn_8c0c87f2(long fmt)
{
    long tab[6] = {2, 2, 2, 2, 3, 4};
    long bpp;
    long w;
    long h;
    long size;

    bpp = tab[fmt];
    fn_8c0da538(7, 0, &w);
    fn_8c0da538(8, 0, &h);
    size = bpp * w * h;
    return size;
}
