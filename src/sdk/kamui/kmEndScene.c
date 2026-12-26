/* Kamui2 kmEndScene (0xa83d4): clears the scene state bits and waits for vertical blank unless p is null or a
   flag forbids it. */
typedef struct {
    unsigned long mode;
    const char * copyright;
    const char * version;
    char pad0c[0x4c - 0xc];
    unsigned long x4c;
} KmGlobal;

extern KmGlobal g_8c527644;

typedef struct {
    unsigned long a0;
    unsigned long a4;
} KmArg;

extern unsigned long g_8c527f9c;

int kmWaitVBlank(void);
int fn_8c0cc538(void);

int kmEndScene(KmArg *p)
{
    KmGlobal *g = &g_8c527644;

    g->x4c &= ~3;
    if (p != 0 && (p->a4 & 32) == 0 && g_8c527f9c == 0) {
        kmWaitVBlank();
        if (fn_8c0cc538() == 0) {
            kmWaitVBlank();
        }
    }
    return 0;
}
