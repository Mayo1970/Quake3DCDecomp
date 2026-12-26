/* Kamui2 (0xa8260): moves a scene to its next pass and copies the pass buffer addresses. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w[5];
} KmRec;

typedef struct {
    KmRec r[8];
} KmBufs;

typedef struct {
    char pad00[0x40];
    KMDWORD x40;
    char pad44[0xb0 - 0x44];
    KmRec xb0[8];
    char pad150[0x170 - 0x150];
    KmBufs x170[2];
    char pad2b0[0x710 - 0x2b0];
    KMDWORD x710[0x30];
    KMDWORD x7d0;
} KmGlobal;

typedef struct {
    char pad00[0x10];
    KMDWORD x10;
    KMDWORD x14;
    KMDWORD x18;
} KmPass;

typedef struct {
    KmRec *rec;
    KMDWORD x04;
    KmPass *pass;
    char pad0c[0x18 - 0x0c];
    KMDWORD x18;
} KmScene;

typedef struct {
    KMDWORD x00[0x11b0 / 4];
    KMDWORD x11b0;
} KmQueue;

extern KmGlobal g_8c527644;
extern volatile KmQueue g_8c527fb8;

int fn_8c0cc24c(KmScene *s);
int kmyEnableASyncCopy(int on);

int fn_8c0b8260(KmScene *s)
{
    KMDWORD i;
    KmBufs *bank;
    KMDWORD next;
    int ret;
    KMDWORD n;
    KMDWORD active;
    KmBufs *src;
    KmBufs *dst;
    KmBufs *volatile home;

    ret = fn_8c0cc24c(s);
    n = s->pass->x10;
    s->pass->x10 = n + 1;
    s->x18 += 56;
    next = s->pass->x10;
    if (g_8c527644.x7d0 == 0) {
        if (next < s->pass->x14) {
            for (i = 0; i < 5; i++) {
                active = g_8c527644.x40;
                bank = &g_8c527644.x170[active];
                if (1 == g_8c527fb8.x11b0) {
                    if (i == g_8c527644.x710[next]) {
                        if (next < 7) {
                            if (i != g_8c527644.x710[n]) {
                                bank->r[next + 1].w[i] = g_8c527644.xb0[n].w[i];
                            } else {
                                /* home is volatile to match the disc's store to the stack. */
                                src = dst = home = bank;
                                dst->r[next + 1].w[i] = src->r[next].w[i];
                            }
                        }
                        g_8c527644.x170[g_8c527644.x40].r[next].w[i] = 0x10000000;
                    } else if (i != g_8c527644.x710[n]) {
                        bank->r[next].w[i] = g_8c527644.xb0[n].w[i];
                    }
                } else {
                    bank->r[next].w[i] = g_8c527644.xb0[n].w[i];
                }
            }
        }
    }
    if (4 & s->pass->x18) {
        kmyEnableASyncCopy(1);
    }
    return ret;
}
