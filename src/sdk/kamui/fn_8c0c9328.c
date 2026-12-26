/* Kamui2 (0xb9328): with interrupts masked, clears the DMA state and installs the DMA interrupt handlers. */
#define get_imask() _builtin_get_imask()
#define set_imask(m) _builtin_set_imask(m)

typedef struct {
    unsigned long size;
    unsigned long on;
} KmDMAState;

extern KmDMAState g_8c549460;
extern KmDMAState *g_8c52734c;

void kmyZeroMemory(void *p, unsigned long n);
int fn_8c0c7e80(int n, int (*f)(unsigned long *event), void *arg);
int fn_8c0d9f28(unsigned long *event);
int fn_8c0da164(unsigned long *event);

int fn_8c0c9328(void)
{
    int old;

    old = get_imask();
    set_imask(15);
    g_8c52734c = &g_8c549460;
    kmyZeroMemory(&g_8c549460, 0x1840);
    g_8c549460.size = 0x1840;
    g_8c549460.on = 1;
    fn_8c0c7e80(17, fn_8c0d9f28, 0);
    fn_8c0c7e80(18, fn_8c0d9f28, 0);
    fn_8c0c7e80(19, fn_8c0d9f28, 0);
    fn_8c0c7e80(25, fn_8c0d9f28, 0);
    fn_8c0c7e80(24, fn_8c0d9f28, 0);
    fn_8c0c7e80(23, fn_8c0d9f28, 0);
    fn_8c0c7e80(22, fn_8c0d9f28, 0);
    fn_8c0c7e80(21, fn_8c0d9f28, 0);
    fn_8c0c7e80(28, fn_8c0da164, 0);
    fn_8c0c7e80(27, fn_8c0da164, 0);
    *(volatile unsigned long *)0xa05f6884 = 0;
    *(volatile unsigned long *)0xa05f6888 = 1;
    set_imask(old);
    return 0;
}
