/* Kamui2 kmyAllocateAreaWithAddress: allocate in the heap that holds the address. */
typedef unsigned long KMDWORD;
typedef struct {
    KMDWORD pad00[6];
    KMDWORD base1;
} KmyHeap;

extern KmyHeap kmytex_TW;
int kmytex_ABSalloc(int flags, KMDWORD bytes, KMDWORD *address, int which);

int kmyAllocateAreaWithAddress(int flags, KMDWORD bytes, KMDWORD *address)
{
    int r;
    KMDWORD v = *address;

    if (v >= kmytex_TW.base1) {
        r = kmytex_ABSalloc(flags, bytes, address, 1);
    } else {
        r = kmytex_ABSalloc(flags, bytes, address, 0);
    }
    return r;
}
