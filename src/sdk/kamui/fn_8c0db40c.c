/* Kamui2 (0xcb40c): stores a nonzero word at offset 20 of a native handle. */
typedef unsigned long KMDWORD;

typedef struct {
    KMDWORD pad[5];
    KMDWORD f20;
} KmyHandle;

int kmyiCheckNativeHandle(KmyHandle *h);

int fn_8c0db40c(KmyHandle *h, KMDWORD v)
{
    KmyHandle *p;

    if (kmyiCheckNativeHandle(h) == 0) {
        return 0xeeee;
    } else if (v == 0) {
        return 0xeeee;
    }
    p = h;
    p->f20 = v;
    return 0;
}
