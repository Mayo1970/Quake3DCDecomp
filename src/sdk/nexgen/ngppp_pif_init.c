typedef struct NGpppif {
    char pad0[164];
    int f164;
    int pad168;
    int f172;
    char pad176[44];
    int f220;
    int f224;
    int f228;
    int f232;
    int pad236;
    int f240;
    int f244;
    char pad248[12];
    int f260;
    char pad264[52];
    int f316;
    int pad320;
    union {
        unsigned long addr;
        int mask;
    } f324;
    char pad328[28];
    unsigned short f356;
    char pad358[22];
    int f380;
    int f384;
    char pad388[8];
    int f396;
    char pad400[16];
    int f416;
    unsigned char f420;
} NGpppif;

int ngPppifInit(NGpppif *pif)
{
    pif->f164 = 1;
    pif->f316 = 4;
    pif->f324.addr = 0;
    pif->f324.mask = -1;
    pif->f356 = 1500;
    pif->f220 = 3;
    pif->f224 = 10;
    pif->f228 = 10;
    pif->f232 = 15;
    pif->f172 = 0;
    pif->f240 = 0;
    pif->f244 = 0;
    pif->f260 = 0;
    pif->f396 = 0;
    pif->f380 = 0;
    pif->f384 = 0;
    pif->f416 = 0;
    pif->f420 = 0;
    return 0;
}
