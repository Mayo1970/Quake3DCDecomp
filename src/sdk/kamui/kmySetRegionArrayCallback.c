/* Kamui2 (0xcb40c): stores a nonzero word at offset 20 of a native handle. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD pad[5];
    KMDWORD callback;
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);

int kmySetRegionArrayCallback(KmyHandle *h, KMDWORD v)
{
    KmyHandle *p;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    } else if (v == 0) {
        return 0xeeee;
    }
    p = h;
    p->callback = v;
    return 0;
}
