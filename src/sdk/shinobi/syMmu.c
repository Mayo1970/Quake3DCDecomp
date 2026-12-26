/* Shinobi syMmu: TLB entry management. Same module version as Katana R11b. */
typedef unsigned long Uint32;
typedef unsigned char Uint8;
typedef signed char Sint8;

#define MMUCR (*(Uint32 *)0xff000010)
/* UTLB address and data arrays, one entry every 256 bytes */
#define TLB_ADDR(n) (*(Uint32 *)(0xf6000000 + ((n) << 8)))
#define TLB_DATA(n) (*(Uint32 *)(0xf7000000 + ((n) << 8)))
#define TLB_COUNT 64
#define TLB_VALID 0x100
/* V, PR=01, SZ0, C, D and SH: SZ0 is always set, so 1K maps as 4K, 64K as 1M */
#define TLB_FLAGS 0x13e
#define TLB_CACHE 9
#define TLB_NONE 0xff

#define MMUCR_AT 0x1
#define MMUCR_TI 0x4
#define MMUCR_URB_SHIFT 18

const char *const sygMmuBuild = "\nsyMmu Ver 1.50 Build:Sep 29 2000 10:23:35\n";
const Uint8 sygMmuVer[4] = {1, 5, 0, 0};

/* urb is ignored: URB is always 1 */
void syMmuInit(Uint8 urb)
{
    (void)urb;
    MMUCR = (1 << MMUCR_URB_SHIFT) | MMUCR_TI | MMUCR_AT;
}

Uint32 syMmuAddEntry(void *phys, void *virt, Sint8 size)
{
    Uint32 n;
    Uint32 keep;
    Uint32 sz;
    Uint32 tag;
    Uint32 ret;

    for (n = (MMUCR >> MMUCR_URB_SHIFT) & 63; n < TLB_COUNT; n++) {
        if ((TLB_ADDR(n) & TLB_VALID) != TLB_VALID)
            break;
    }
    if (n == TLB_COUNT) {
        ret = TLB_NONE;
        goto out;
    }
    tag = ((Uint32)virt & 0xfffffc00) | TLB_VALID;
    /* an unknown size leaves keep and sz unset, as on the disc */
    switch (size) {
    case 1: sz = 0x00; keep = 0x1ffffc00; break;
    case 2: sz = 0x10; keep = 0x1ffff000; break;
    case 3: sz = 0x80; keep = 0x1fff0000; break;
    case 4: sz = 0x90; keep = 0x1ff00000; break;
    }
    ret = ((Uint32)phys & keep) | sz | TLB_FLAGS;
    TLB_ADDR(n) = tag;
    TLB_DATA(n) = ret;
    ret = n;
out:
    return ret;
}

void syMmuDeleteEntry(Uint32 n)
{
    if (n >= TLB_COUNT) {
        return;
    } else {
        Uint32 tag = TLB_ADDR(n);
        tag &= ~TLB_VALID;
        TLB_ADDR(n) = tag;
        TLB_DATA(n) = 0;
    }
}

void syMmuCacheCtrl(Uint32 n, Sint8 mode)
{
    if (n < TLB_COUNT) {
        Uint32 d = TLB_DATA(n);
        TLB_DATA(n) = (d & ~TLB_CACHE) | mode;
    }
}
