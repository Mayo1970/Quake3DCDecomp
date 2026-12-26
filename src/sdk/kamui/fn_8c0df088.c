/* Kamui2 fn_8c0df088: allocate in the heap that holds the address. */
typedef unsigned long KMDWORD;
typedef struct {
    KMDWORD pad00[6];
    KMDWORD base1;
} KmyHeap;

extern KmyHeap kmytex_TW;
int fn_8c0db954(int flags, KMDWORD bytes, KMDWORD *address, int which);

int fn_8c0df088(int flags, KMDWORD bytes, KMDWORD *address)
{
    int r;
    KMDWORD v = *address;

    if (v >= kmytex_TW.base1) {
        r = fn_8c0db954(flags, bytes, address, 1);
    } else {
        r = fn_8c0db954(flags, bytes, address, 0);
    }
    return r;
}
