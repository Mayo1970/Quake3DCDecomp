/* Kamui2 (0xa8094).
   The dead if (0) block is inferred; the match needs it. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w[5];
} KmRec;

typedef struct {
    char pad00[0x0c];
    KMDWORD x0c;
    char pad10[0x14 - 0x10];
    KMDWORD x14;
    char pad18[0x1c - 0x18];
    KMDWORD x1c;
    KMDWORD x20;
    char pad24[0x34 - 0x24];
    KMDWORD x34;
    char pad38[0x44 - 0x38];
    KMDWORD x44;
    char pad48[0x4c - 0x48];
    KMDWORD x4c;
    char pad50[0x170 - 0x50];
    KmRec x170[2][8];
    char pad2b0[0x670 - 0x2b0];
    KMDWORD x670[0x58];
    KMDWORD x7d0;
    KMDWORD pad7d4;
    KMDWORD x7d8[2];
    char pad7e0[0x7f0 - 0x7e0];
    KMDWORD x7f0;
    char pad7f4[0x954 - 0x7f4];
    KMDWORD x954;
} KmGlobal;

typedef struct {
    char pad00[0x08];
    struct {
        char pad00[0x18];
        KMDWORD x18;
    } *x08;
    char pad0c[0x18 - 0x0c];
    KMDWORD x18;
} KmVtx;

typedef struct {
    KMDWORD x00;
    KMDWORD x04;
    char pad08[0x24 - 0x08];
    KmVtx *x24;
    char pad28[0x34 - 0x28];
    KMDWORD x34;
    char pad38[0x44 - 0x38];
    KMDWORD x44;
    char pad48[0x38];
} KmScene;

extern KmGlobal g_8c527644;

int fn_8c0cb5fc(void);
int fn_8c0cb770(void);
int kmyGetDisplayRegionSize(KMDWORD h, KMDWORD *w, KMDWORD *hh, KMDWORD x);
int kmySetPassDepth(KMDWORD h, KMDWORD w, KMDWORD hh, KMDWORD d);
int fn_8c0c83f4(KMDWORD h);
int kmySetBGPlane(KMDWORD h);
int fn_8c0c85a4(KMDWORD h, KMDWORD x);
int fn_8c0ca394(KMDWORD h, KMDWORD x);
int fn_8c0cbef2(KmVtx *v, KMDWORD x);

int fn_8c0b8094(KmScene *s)
{
    KMDWORD i;
    KMDWORD w;
    KMDWORD h;
    KMDWORD handle;
    int ret;
    KMDWORD state;
    KMDWORD pend;
    KmRec *base;
    KmRec *rec;

    if (s->x04 & 0x10) {
        if (g_8c527644.x7d0 == 0) {
            for (i = 0; i < 5; i++) {
                g_8c527644.x170[0][0].w[i] = g_8c527644.x670[i];
            }
            if (0) {
                handle = (KMDWORD)&base;
            }
            rec = base = g_8c527644.x170[0];
            rec[1].w[s->x44] = rec[0].w[s->x44];
            g_8c527644.x170[0][0].w[s->x44] = 0x10000000;
        }
        while (fn_8c0cb5fc() != 0) {
        }
    }
    if ((state = g_8c527644.x4c & 3) == 0) {
        g_8c527644.x4c &= ~3;
        g_8c527644.x4c |= 1;
        if ((pend = g_8c527644.x1c) != 0) {
            while (fn_8c0cb770() != 0) {
            }
            if (g_8c527644.x1c & 1) {
                for (i = 0; i < 2; i++) {
                    kmyGetDisplayRegionSize(g_8c527644.x0c, &w, &h, g_8c527644.x14);
                    kmySetPassDepth(g_8c527644.x7d8[i], w, h, s->x34);
                    fn_8c0c83f4(g_8c527644.x7d8[i]);
                    kmySetBGPlane(g_8c527644.x7d8[i]);
                }
            }
            if (g_8c527644.x1c & 2) {
                for (i = 0; i < 2; i++) {
                    handle = g_8c527644.x7d8[i];
                    fn_8c0c85a4(handle, g_8c527644.x14);
                    fn_8c0ca394(handle, g_8c527644.x20);
                }
            }
            g_8c527644.x1c = 0;
        }
        g_8c527644.x34 = 0;
        g_8c527644.x44 = 0;
        s->x24->x18 = (KMDWORD)((char *)s + 56);
        g_8c527644.x7f0 = 0;
        if (s->x04 & 0x10) {
            g_8c527644.x7f0 = 1;
            if (s->x04 & 0x100000) {
                s->x24->x08->x18 |= 4;
            }
        } else {
            s->x24->x08->x18 &= ~4;
        }
        if (s) {
            if (!(s->x04 & 0x20)) {
                g_8c527644.x954 = 1;
            } else {
                g_8c527644.x954 = 0;
            }
        }
        ret = fn_8c0cbef2(s->x24, g_8c527644.x7f0);
    } else {
        ret = 0xeeee;
    }
    return ret;
}
