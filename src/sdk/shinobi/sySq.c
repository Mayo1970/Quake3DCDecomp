/* Shinobi sySq: store queue address mapping. Built with -size, like the other Shinobi modules. */
typedef unsigned long Uint32;
typedef signed char Sint8;

#define MMUCR (*(Uint32 *)0xff000010)
#define MMUCR_AT 1
#define PAGE_1M 4
#define MB 0x100000
#define RAM_BASE 0x0c000000
#define RAM_END 0x0d000000
#define RAM_CACHED 0x8c000000
#define TA_POLY 0x10000000
#define TA_YUV 0x10800000
#define SQ_RAM 0xe0000000
#define SQ_POLY 0xe1000000
#define SQ_YUV 0xe1800000
/* bits 28..24 pick a 16 MB area */
#define AREA(a) (((a) >> 24) & 31)
#define LOW24(a) (((a) << 8) >> 8)

Uint32 syMmuAddEntry(void *phys, void *virt, Sint8 size);
void syMmuDeleteEntry(Uint32 n);

const char *const sygSqBuild = "\nsySq Ver 1.50 Build:Sep 29 2000 10:23:52\n";
const unsigned char sygSqVer[4] = {1, 5, 0, 0};

Uint32 sygSqMmuWorkRAMEntry[16];
Uint32 sygSqMmuTAFIFO_POLYEntry[8];
Uint32 sygSqMmuTAFIFO_YUVEntry[1];

/* with the MMU on, map RAM and the TA FIFOs into the store queue area in 1 MB pages */
void sySqInit(void)
{
    Uint32 base;
    Uint32 virt;
    Uint32 off;
    Uint32 k;

    if ((MMUCR & MMUCR_AT) == MMUCR_AT) {
        for (base = RAM_BASE, virt = SQ_RAM, off = 0, k = 0;
             base + off < RAM_END; off += MB, k++)
            sygSqMmuWorkRAMEntry[k] =
                syMmuAddEntry((void *)(base + off), (void *)(virt + off), PAGE_1M);
        for (base = TA_POLY, virt = SQ_POLY, off = 0, k = 0;
             base + off < TA_YUV; off += MB, k++)
            sygSqMmuTAFIFO_POLYEntry[k] =
                syMmuAddEntry((void *)(base + off), (void *)(virt + off), PAGE_1M);
        sygSqMmuTAFIFO_YUVEntry[0] = syMmuAddEntry((void *)TA_YUV, (void *)SQ_YUV, PAGE_1M);
    }
}

void sySqFinish(void)
{
    Uint32 k;

    for (k = 0; k < 16; k++)
        syMmuDeleteEntry(sygSqMmuWorkRAMEntry[k]);
    for (k = 0; k < 8; k++)
        syMmuDeleteEntry(sygSqMmuTAFIFO_POLYEntry[k]);
    for (k = 0; k < 1; k++)
        syMmuDeleteEntry(sygSqMmuTAFIFO_YUVEntry[k]);
}

void *sySqStart(void *dst)
{
    Uint32 a = (Uint32)dst;
    Uint32 low;

    if (AREA(a) < AREA(RAM_END)) {
        low = LOW24(a);
        a = SQ_RAM;
    } else {
        low = LOW24(a);
        a = SQ_POLY;
    }
    a |= low;
    return (void *)a;
}

void *sySqEnd(void *sq)
{
    Uint32 a = (Uint32)sq;
    Uint32 low = LOW24(a);

    if (a < SQ_POLY)
        a = RAM_CACHED;
    else
        a = TA_POLY;
    a |= low;
    return (void *)a;
}
