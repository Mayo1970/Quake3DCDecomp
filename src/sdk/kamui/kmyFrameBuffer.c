/* Kamui2 frame buffer slots: claim a free slot, release it, set the two display start addresses.
   The dead if (0) block is inferred; the match needs it. */
typedef struct {
    unsigned long f00;
    unsigned long bits;
    unsigned long format;
    unsigned long width;
    unsigned long height;
    char p14[0x1c - 0x14];
    unsigned long addr;
    char p20[0x24 - 0x20];
    unsigned long f24;
    unsigned long used;
    unsigned long stride;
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
    unsigned long strip_buffer;
} KmyDev;

extern volatile KmyDev kmyDisplayExtension;
extern KmyFb kmyFBAttrib[4];
extern volatile unsigned long kmyDisplayWidth;
extern volatile unsigned long kmyDisplayHeight;

int kmiWriteRegister(unsigned long off, unsigned long val);
int kmyGetDisplayParametersInfo(long id, long sub, long *out);

void kmiInitFBControl(void)
{
    KmyFb *p;

    p = kmyFBAttrib;
    do {
        p->used = 0;
        p++;
    } while (p < &kmyFBAttrib[4]);
}

KmyFb *kmyGetFrameBufferHandle(unsigned long addr)
{
    int found = 0;
    long bpp[6] = {2, 2, 2, 2, 3, 4};
    KmyFb *p;
    long i;

    for (i = 0; i < 4; i++) {
        if (kmyFBAttrib[i].used == 0) {
            found = 1;
            p = &kmyFBAttrib[i];
            break;
        }
    }
    if (!found) {
        return 0;
    }
    p->used = 1;
    p->addr = addr;
    p->f24 = addr;
    p->f00 = 0;
    p->bits = bpp[(long)kmyDisplayExtension.bpp] << 3;
    p->format = kmyDisplayExtension.bpp;
    p->width = kmyDisplayWidth;
    p->height = kmyDisplayHeight;
    p->stride = (kmyDisplayWidth * p->bits) >> 6;
    return p;
}

int kmyGetFrameBufferAddress(KmyFb *fb, unsigned long *out)
{
    long i;
    int found = 0;

    if (out != 0) {
        for (i = 0; i < 4; i++) {
            if (&kmyFBAttrib[i] == fb) {
                found = 1;
            }
        }
        if (0) {
            out++;
        }
        if (found && fb->used) {
            *out = fb->addr;
        }
        return 0;
    }
    return 0xeeee;
}

int kmyReleaseFrameBufferHandle(KmyFb *h)
{
    int found = 0;
    long i;
    KmyFb *fb;

    if (h == 0) {
        return 0;
    }
    fb = h;
    for (i = 0; i < 4; i++) {
        if (&kmyFBAttrib[i] == fb) {
            found = 1;
        }
    }
    if (found && fb->used) {
        fb->used = 0;
    }
    return 0;
}

int kmySetDisplayFrameBuffer(KmyFb *a, KmyFb *b)
{
    unsigned long s0;
    unsigned long s1;

    if (((kmyDisplayExtension.mode & 1) == 1 ? 0 : (kmyDisplayExtension.mode & 44) == 32 ? 1UL : 0)
        || kmyDisplayExtension.strip_buffer == 1) {
        if (a != 0) {
            s0 = a->addr;
        } else {
            return 0xeeee;
        }
        if (b != 0) {
            s1 = b->addr;
        } else {
            return 0xeeee;
        }
        if (kmyDisplayExtension.strip_buffer == 1) {
            kmiWriteRegister(0x60, s0);
            kmiWriteRegister(0x64, s1);
        }
    } else {
        if (a != 0) {
            s0 = (unsigned long)((char *)a->addr + kmyDisplayExtension.field_off[0]);
            s1 = (unsigned long)((char *)a->addr + kmyDisplayExtension.field_off[1]);
        } else if (b != 0) {
            s0 = (unsigned long)((char *)b->addr + kmyDisplayExtension.field_off[0]);
            s1 = (unsigned long)((char *)b->addr + kmyDisplayExtension.field_off[1]);
        } else {
            return 0xeeee;
        }
    }
    kmiWriteRegister(0x50, s0);
    kmiWriteRegister(0x54, s1);
    return 0;
}

long kmyGetFrameBufferSize(long fmt)
{
    long tab[6] = {2, 2, 2, 2, 3, 4};
    long bpp;
    long w;
    long h;
    long size;

    bpp = tab[fmt];
    kmyGetDisplayParametersInfo(7, 0, &w);
    kmyGetDisplayParametersInfo(8, 0, &h);
    size = bpp * w * h;
    return size;
}
