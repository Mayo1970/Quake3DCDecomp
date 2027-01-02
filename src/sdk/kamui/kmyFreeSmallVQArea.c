/* Kamui2 (0xb89d8): frees a VQ texture slot, releasing its page once empty (size strategy). */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD base;
    KMDWORD unit;
    KMDWORD first;
    KMDWORD size;
    KMDWORD count;
} KmyAreaInfo;

typedef struct KmyPage {
    unsigned short flags;
    struct KmyPage *next;
    KMDWORD offset;
    KMDWORD slot[16];
} KmyPage;

typedef struct {
    KMDWORD pad00[17];
    KmyPage *pages;
} KmyHeap;

extern KmyHeap kmytex_TW;

int kmytex_GetSmallVQprofile(KmyAreaInfo *a, int kind);
void kmytex_VQFreeEntry(KmyPage *p);
int kmyFreeArea(KMDWORD offset);

static int kmyFreeSmallVQSlot(KMDWORD offset, KmyAreaInfo a);
static void kmyUnlinkVQPage(KmyPage **first, KmyPage *page);

int kmyFreeSmallVQArea(int kind, KMDWORD offset)
{
    KmyAreaInfo a;

    kmytex_GetSmallVQprofile(&a, kind);
    return kmyFreeSmallVQSlot(offset, a);
}

static int kmyFreeSmallVQSlot(KMDWORD offset, KmyAreaInfo a)
{
    KmyPage *page;
    KmyPage *found;
    KMDWORD i;
    KMDWORD slot;
    int used;
    int status;
    KMDWORD address;

    found = 0;
    page = kmytex_TW.pages;
    if (page) {
        do {
            if ((page->flags & 0xf000) == a.base) {
                for (i = 0; i < a.count; i++) {
                    if (page->slot[i]) {
                        address = page->offset + i * (a.unit >> 2) * 4;
                        if (address == offset) {
                            found = page;
                            slot = i;
                            i = a.count;
                            page = 0;
                        }
                    }
                }
            }
            if (!found) {
                page = page->next;
            }
        } while (page);
    }
    if (found) {
        found->slot[slot] = 0;
        used = 0;
        for (i = 0; i < a.count; i++) {
            if (found->slot[i]) {
                used = 1;
            }
        }
        if (!used) {
            status = kmyFreeArea(found->offset);
            if (status) {
                return status;
            }
            kmyUnlinkVQPage(&kmytex_TW.pages, found);
            kmytex_VQFreeEntry(found);
        }
        return 0;
    }
    return 7;
}

static void kmyUnlinkVQPage(KmyPage **first, KmyPage *page)
{
    KmyPage *cursor = *first;
    KmyPage *previous = 0;

    if (cursor) {
        do {
            if (cursor->next == page) {
                previous = cursor;
                cursor = 0;
            } else {
                cursor = cursor->next;
            }
        } while (cursor);
    }
    if (*first == page) {
        *first = page->next;
    } else {
        previous->next = page->next;
    }
}
