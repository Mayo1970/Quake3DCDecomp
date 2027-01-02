/* Kamui2 (0xa845c): stores the region clip that kmRenderRect applies, in 32-pixel tiles. */
typedef struct {
    unsigned long mode;
    const char * copyright;
    const char * version;
    char pad0c[0x818 - 0xc];
    unsigned long region_xmin;
    unsigned long region_ymin;
    unsigned long region_xmax;
    unsigned long region_ymax;
} KmGlobal;

extern KmGlobal kmiExtension;

int kmSetRegionClipping(unsigned long a, unsigned long b, unsigned long c, unsigned long d)
{
    kmiExtension.region_xmin = a;
    kmiExtension.region_xmax = c;
    kmiExtension.region_ymin = b;
    kmiExtension.region_ymax = d;
    return 0;
}
