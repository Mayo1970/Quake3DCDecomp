/* Kamui2 (0xb9328): with interrupts masked, clears the DMA state and installs the DMA interrupt handlers. */
#define get_imask() _builtin_get_imask()
#define set_imask(m) _builtin_set_imask(m)

typedef struct {
    unsigned long size;
    unsigned long on;
} KmDMAState;

extern KmDMAState kmyDMAGlobal;
extern KmDMAState *kmyDMAStatePtr;

void kmyZeroMemory(void *p, unsigned long n);
int kmyConnectInterrupt(int n, int (*f)(unsigned long *event), void *arg);
int kmiCallbackEndOf(unsigned long *event);
int kmiCallbackError(unsigned long *event);

int kmyInitDMADevice(void)
{
    int old;

    old = get_imask();
    set_imask(15);
    kmyDMAStatePtr = &kmyDMAGlobal;
    kmyZeroMemory(&kmyDMAGlobal, 0x1840);
    kmyDMAGlobal.size = 0x1840;
    kmyDMAGlobal.on = 1;
    kmyConnectInterrupt(17, kmiCallbackEndOf, 0);
    kmyConnectInterrupt(18, kmiCallbackEndOf, 0);
    kmyConnectInterrupt(19, kmiCallbackEndOf, 0);
    kmyConnectInterrupt(25, kmiCallbackEndOf, 0);
    kmyConnectInterrupt(24, kmiCallbackEndOf, 0);
    kmyConnectInterrupt(23, kmiCallbackEndOf, 0);
    kmyConnectInterrupt(22, kmiCallbackEndOf, 0);
    kmyConnectInterrupt(21, kmiCallbackEndOf, 0);
    kmyConnectInterrupt(28, kmiCallbackError, 0);
    kmyConnectInterrupt(27, kmiCallbackError, 0);
    *(volatile unsigned long *)0xa05f6884 = 0;
    *(volatile unsigned long *)0xa05f6888 = 1;
    set_imask(old);
    return 0;
}
