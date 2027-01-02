/* Kamui2 kmySetDMAErrorCallback (0xcb2dc): installs one of the two DMA error callbacks. */
typedef unsigned long KMDWORD;
typedef void (*KmyCallback)(void);

typedef struct {
    KMDWORD pad[4];
    KmyCallback error0;
    KmyCallback error1;
} KmyDMAState;

extern KmyDMAState kmyDMAGlobal;

int kmySetDMAErrorCallback(int type, KmyCallback cb)
{
    KmyDMAState *g;

    g = &kmyDMAGlobal;
    switch (type) {
    case 0:
        g->error0 = cb;
        break;
    case 1:
        g->error1 = cb;
        break;
    default:
        return 0xeeee;
    }
    return 0;
}
