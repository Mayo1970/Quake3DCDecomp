/* Kamui2 (0xcbef8, 288 bytes, size): fills in the area info for kinds 1 to 8, returning 0 for
   any other kind and 1 otherwise; and releases an area entry. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD base;
    KMDWORD unit;
    KMDWORD first;
    KMDWORD size;
    KMDWORD count;
} KmyAreaInfo;

typedef struct {
    unsigned short flags;
    char pad[74];
} KmyAreaEntry;

typedef struct {
    KMDWORD pad[3];
    KMDWORD nentries;
    KMDWORD pad10[14];
    KmyAreaEntry *entries;
} KmyAreaState;

extern KmyAreaState kmytex_TW;

int kmytex_GetSmallVQprofile(KmyAreaInfo *a, int kind)
{
    switch (kind) {
    case 1:
        a->base = 0x1000;
        a->unit = 0x80;
        a->first = 32;
        a->size = 0xf90;
        break;
    case 2:
        a->base = 0x2000;
        a->unit = 0x80;
        a->first = 32;
        a->size = 0xfa0;
        break;
    case 3:
        a->base = 0x3000;
        a->unit = 0x80;
        a->first = 64;
        a->size = 0xfc0;
        break;
    case 4:
        a->base = 0x4000;
        a->unit = 0x80;
        a->first = 96;
        a->size = 0xfe0;
        break;
    case 5:
        a->base = 0x5000;
        a->unit = 0x100;
        a->first = 0x100;
        a->size = 0x1000;
        break;
    case 6:
        a->base = 0x6000;
        a->unit = 0x200;
        a->first = 0x160;
        a->size = 0xf60;
        break;
    case 7:
        a->base = 0x7000;
        a->unit = 0x400;
        a->first = 0x400;
        a->size = 0x1000;
        break;
    case 8:
        a->base = 0x8000;
        a->unit = 0x800;
        a->first = 0x560;
        a->size = 0xd60;
        break;
    default:
        return 0;
        break;
    }
    a->count = 0x800 / a->unit;
    return 1;
}

void kmytex_VQFreeEntry(KmyAreaEntry *e)
{
    KMDWORD i;

    for (i = 0; i < kmytex_TW.nentries; i++) {
        if (&kmytex_TW.entries[i] == e) {
            kmytex_TW.entries[i].flags &= 0xfffe;
        }
    }
}
