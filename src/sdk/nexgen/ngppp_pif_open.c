typedef struct NGpppif {
    int pad0[3];
    int flags;
    unsigned long addr;
    unsigned long dstaddr;
    char pad24[140];
    int f164;
    int f168;
    char pad172[12];
    int f184;
    int f188;
    char pad192[56];
    unsigned char f248;
    char pad249[3];
    int f252;
    char pad256[8];
    int f264;
    char pad268[48];
    int f316;
    char pad320[44];
    unsigned long f364;
    unsigned long f368;
    char pad372[24];
    int f396;
} NGpppif;

int ngPppifOpen(NGpppif *pif)
{
    if (pif->flags & 0x40) {
        return -10;
    }
    if (pif->addr == 0) {
        pif->f396 |= 0x2000;
    }
    if (pif->dstaddr == 0) {
        pif->f396 |= 0x1000;
    }
    pif->f364 = pif->addr;
    pif->f368 = pif->dstaddr;
    pif->f316 |= 0x180;
    pif->f164 = 1;
    pif->f168 = 0;
    pif->f184 = 0;
    pif->f188 = 0;
    pif->f252 = 0;
    pif->f264 = 0;
    pif->f248 = 0;
    pif->flags |= 0x40;
    return 0;
}
