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
    KMDWORD VertexBank;
    char pad44[0xb0 - 0x44];
    KmRec current_ptr[8];
    char pad150[0x170 - 0x150];
    KmBufs list_base[2];
    char pad2b0[0x710 - 0x2b0];
    KMDWORD direct_list[0x30];
    KMDWORD separate_passes;
} KmGlobal;

typedef struct {
    char pad00[0x10];
    KMDWORD index;
    KMDWORD nMaxPass;
    KMDWORD flags;
} KmPass;

typedef struct {
    KmRec *rec;
    KMDWORD global;
    KmPass *pass;
    char pad0c[0x18 - 0x0c];
    KMDWORD pPassInfo;
} KmScene;

typedef struct {
    KMDWORD x00[0x11b0 / 4];
    KMDWORD latency_2v;
} KmQueue;

extern KmGlobal kmiExtension;
extern volatile KmQueue kmiFlowCTRLExtension;

int kmiFLWCTRLFinalizePass(KmScene *s);
int kmyEnableASyncCopy(int on);

int kmEndPass(KmScene *s)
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

    ret = kmiFLWCTRLFinalizePass(s);
    n = s->pass->index;
    s->pass->index = n + 1;
    s->pPassInfo += 56;
    next = s->pass->index;
    if (kmiExtension.separate_passes == 0) {
        if (next < s->pass->nMaxPass) {
            for (i = 0; i < 5; i++) {
                active = kmiExtension.VertexBank;
                bank = &kmiExtension.list_base[active];
                if (1 == kmiFlowCTRLExtension.latency_2v) {
                    if (i == kmiExtension.direct_list[next]) {
                        if (next < 7) {
                            if (i != kmiExtension.direct_list[n]) {
                                bank->r[next + 1].w[i] = kmiExtension.current_ptr[n].w[i];
                            } else {
                                /* home is volatile to match the disc's store to the stack. */
                                src = dst = home = bank;
                                dst->r[next + 1].w[i] = src->r[next].w[i];
                            }
                        }
                        kmiExtension.list_base[kmiExtension.VertexBank].r[next].w[i] = 0x10000000;
                    } else if (i != kmiExtension.direct_list[n]) {
                        bank->r[next].w[i] = kmiExtension.current_ptr[n].w[i];
                    }
                } else {
                    bank->r[next].w[i] = kmiExtension.current_ptr[n].w[i];
                }
            }
        }
    }
    if (4 & s->pass->flags) {
        kmyEnableASyncCopy(1);
    }
    return ret;
}
