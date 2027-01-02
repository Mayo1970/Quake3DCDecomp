/* Kamui2 (0xa8094).
   The dead if (0) block is inferred; the match needs it. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD w[5];
} KmRec;

typedef struct {
    char pad00[0x0c];
    KMDWORD mode;
    char pad10[0x14 - 0x10];
    KMDWORD antialias;
    char pad18[0x1c - 0x18];
    KMDWORD flags;
    KMDWORD vertical_scale_mode;
    char pad24[0x34 - 0x24];
    KMDWORD ListType;
    char pad38[0x44 - 0x38];
    KMDWORD nCurrentPass;
    char pad48[0x4c - 0x48];
    KMDWORD list_flags;
    char pad50[0x170 - 0x50];
    KmRec list_base[2][8];
    char pad2b0[0x670 - 0x2b0];
    KMDWORD bank_base[0x58];
    KMDWORD separate_passes;
    KMDWORD pad7d4;
    KMDWORD handle[2];
    char pad7e0[0x7f0 - 0x7e0];
    KMDWORD latency_2v;
    char pad7f4[0x954 - 0x7f4];
    KMDWORD wait_vsync;
} KmGlobal;

typedef struct {
    char pad00[0x08];
    struct {
        char pad00[0x18];
        KMDWORD flags;
    } *pCurrentListState;
    char pad0c[0x18 - 0x0c];
    KMDWORD pPassInfo;
} KmVtx;

typedef struct {
    KMDWORD size;
    KMDWORD flags;
    char pad08[0x24 - 0x08];
    KmVtx *desc;
    char pad28[0x34 - 0x28];
    KMDWORD nPassDepth;
    char pad38[0x44 - 0x38];
    KMDWORD nDirectTransferList;
    char pad48[0x38];
} KmScene;

extern KmGlobal kmiExtension;

int kmQueryFinishLastTextureDMA(void);
int kmiQueryFinishAllPacket(void);
int kmyGetDisplayRegionSize(KMDWORD h, KMDWORD *w, KMDWORD *hh, KMDWORD x);
int kmySetPassDepth(KMDWORD h, KMDWORD w, KMDWORD hh, KMDWORD d);
int kmyCreateRegionArray(KMDWORD h);
int kmySetBGPlane(KMDWORD h);
int kmyEnableHolizontalScaler(KMDWORD h, KMDWORD x);
int kmySetVirticalFilterMode(KMDWORD h, KMDWORD x);
int kmiFLWCTRLGetRenderPacket(KmVtx *v, KMDWORD x);

int kmBeginScene(KmScene *s)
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

    if (s->flags & 0x10) {
        if (kmiExtension.separate_passes == 0) {
            for (i = 0; i < 5; i++) {
                kmiExtension.list_base[0][0].w[i] = kmiExtension.bank_base[i];
            }
            if (0) {
                handle = (KMDWORD)&base;
            }
            rec = base = kmiExtension.list_base[0];
            rec[1].w[s->nDirectTransferList] = rec[0].w[s->nDirectTransferList];
            kmiExtension.list_base[0][0].w[s->nDirectTransferList] = 0x10000000;
        }
        while (kmQueryFinishLastTextureDMA() != 0) {
        }
    }
    if ((state = kmiExtension.list_flags & 3) == 0) {
        kmiExtension.list_flags &= ~3;
        kmiExtension.list_flags |= 1;
        if ((pend = kmiExtension.flags) != 0) {
            while (kmiQueryFinishAllPacket() != 0) {
            }
            if (kmiExtension.flags & 1) {
                for (i = 0; i < 2; i++) {
                    kmyGetDisplayRegionSize(kmiExtension.mode, &w, &h, kmiExtension.antialias);
                    kmySetPassDepth(kmiExtension.handle[i], w, h, s->nPassDepth);
                    kmyCreateRegionArray(kmiExtension.handle[i]);
                    kmySetBGPlane(kmiExtension.handle[i]);
                }
            }
            if (kmiExtension.flags & 2) {
                for (i = 0; i < 2; i++) {
                    handle = kmiExtension.handle[i];
                    kmyEnableHolizontalScaler(handle, kmiExtension.antialias);
                    kmySetVirticalFilterMode(handle, kmiExtension.vertical_scale_mode);
                }
            }
            kmiExtension.flags = 0;
        }
        kmiExtension.ListType = 0;
        kmiExtension.nCurrentPass = 0;
        s->desc->pPassInfo = (KMDWORD)((char *)s + 56);
        kmiExtension.latency_2v = 0;
        if (s->flags & 0x10) {
            kmiExtension.latency_2v = 1;
            if (s->flags & 0x100000) {
                s->desc->pCurrentListState->flags |= 4;
            }
        } else {
            s->desc->pCurrentListState->flags &= ~4;
        }
        if (s) {
            if (!(s->flags & 0x20)) {
                kmiExtension.wait_vsync = 1;
            } else {
                kmiExtension.wait_vsync = 0;
            }
        }
        ret = kmiFLWCTRLGetRenderPacket(s->desc, kmiExtension.latency_2v);
    } else {
        ret = 0xeeee;
    }
    return ret;
}
