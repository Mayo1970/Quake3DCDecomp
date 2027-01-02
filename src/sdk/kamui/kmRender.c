/* Kamui2 (0xa8478): moves the render state from 1 to 2 and calls kmiFLWCTRLLaunchPacket(1, ...). */
typedef struct {
    unsigned long type;
    const char *copyright;
    const char *version;
    char pad0c[0x10 - 0xc];
    unsigned long dither;
    char pad14[0x30 - 0x14];
    unsigned long max_bank;
    char pad34[0x40 - 0x34];
    unsigned long VertexBank;
    char pad44[0x4c - 0x44];
    unsigned long list_flags;
    char pad50[0x958 - 0x50];
    unsigned long no_flip;
} KmGlobal;

extern KmGlobal kmiExtension;

long kmiFLWCTRLLaunchPacket(long a, long b, unsigned long c, long d);

long kmRender(long mode)
{
    long r;
    long b;

    if ((kmiExtension.list_flags & 3) == 1) {
        kmiExtension.list_flags &= ~3;
        kmiExtension.list_flags |= 2;
        if (mode == 1) {
            kmiExtension.no_flip = 1;
            b = 0;
        } else {
            kmiExtension.no_flip = 0;
            b = 1;
        }
        r = kmiFLWCTRLLaunchPacket(1, b, kmiExtension.dither, 0);
        kmiExtension.VertexBank += 1;
        kmiExtension.VertexBank = kmiExtension.VertexBank % kmiExtension.max_bank;
    } else {
        r = -1;
    }
    return r;
}
