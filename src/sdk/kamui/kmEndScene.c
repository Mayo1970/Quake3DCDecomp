/* Kamui2 kmEndScene (0xa83d4): clears the scene state bits and waits for vertical blank unless p is null or a
   flag forbids it. */
typedef struct {
    unsigned long type;
    const char * copyright;
    const char * version;
    char pad0c[0x4c - 0xc];
    unsigned long list_flags;
} KmGlobal;

extern KmGlobal kmiExtension;

typedef struct {
    unsigned long size;
    unsigned long flags;
} KmArg;

extern unsigned long kmySkipEndSceneVBlankWait;

int kmWaitVBlank(void);
int kmiFLWCTRLCheckFreeNBuf(void);

int kmEndScene(KmArg *p)
{
    KmGlobal *g = &kmiExtension;

    g->list_flags &= ~3;
    if (p != 0 && (p->flags & 32) == 0 && kmySkipEndSceneVBlankWait == 0) {
        kmWaitVBlank();
        if (kmiFLWCTRLCheckFreeNBuf() == 0) {
            kmWaitVBlank();
        }
    }
    return 0;
}
