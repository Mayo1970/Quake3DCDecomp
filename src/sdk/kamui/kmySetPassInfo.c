/* Kamui2 (0xcb3a4): sets the command word of one entry in a native handle's list; KMY_ENTRY_NOT_LAST marks an entry
   that is not the last. */
typedef unsigned long KMDWORD;

#define KMY_ENTRY_NOT_LAST 0x10000000

typedef struct {
    KMDWORD cmd;
    KMDWORD arg;
} KmyEntry;

typedef struct {
    KMDWORD pad0[3];
    KMDWORD count;
    KMDWORD pad16[14];
    KmyEntry entry[1];
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);

int kmySetPassInfo(KmyHandle *h, KMDWORD i, KMDWORD cmd)
{
    KmyHandle *p;
    KMDWORD c;

    if (kmyiCheckNativeHandle(h) != 0) {
        p = h;
        if (i < p->count) {
            c = cmd;
            if (i + 1 != p->count) {
                c |= KMY_ENTRY_NOT_LAST;
            } else {
                c &= ~KMY_ENTRY_NOT_LAST;
            }
            p->entry[i].cmd = c;
            goto ok;
        }
    }
    return 0xeeee;
ok:
    return 0;
}
