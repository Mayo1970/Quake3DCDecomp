/* Kamui2 kmyiCheckNativeHandle (0xcb784, 48 bytes, size): returns 1 if h points to one of the first count
   native handles, else 0. */
typedef unsigned long KMDWORD;

typedef struct {
    char data[0x8c];
} KmyNativeHandle;

typedef struct {
    KMDWORD pad0[3];
    KMDWORD count;
    KMDWORD pad16[2];
    KmyNativeHandle handles[1];
} KmyNativeState;

extern KmyNativeState kmyTAExtension;

int kmyiCheckNativeHandle(KmyNativeHandle *h)
{
    KmyNativeState *s;
    KMDWORD i;
    int found;
    KMDWORD one;

    s = &kmyTAExtension;
    one = 1;
    found = 0;
    for (i = 0; i < s->count; i++) {
        if (h == &s->handles[i]) {
            found = one;
            break;
        }
    }
    return found;
}
