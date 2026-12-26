/* Audio64 acg2: G2 bus access to AICA memory with DMA suspended and the FIFO drained. */
typedef long Sint32;
typedef unsigned long Uint32;
typedef unsigned char Uint8;
typedef Sint32 Bool;
#define NULL 0

extern void fn_8c0ce704(Sint32 code, const char *msg);
extern Sint32 acCkset_imask(Sint32 mask);
extern Bool a64DmaSuspendAll(void);
extern Bool a64DmaResumeAll(void);
volatile Uint32 g_8c10f390 = 0;

void fn_8c0bac72(void);

void fn_8c0babf8(void)
{
    Sint32 old;
    Uint32 i;

    old = acCkset_imask(4);
    a64DmaSuspendAll();
    fn_8c0bac72();
    for (i = 0; i < 0x200; i++) {
        *(volatile Uint32 *)(0xa0703bfc - i * 4) = 0;
        if (!((i + 1) % 8)) {
            if (i + 1 < 0x200) {
                fn_8c0bac72();
            }
        }
    }
    a64DmaResumeAll();
    _builtin_set_imask(old);
}

void fn_8c0bac72(void)
{
    g_8c10f390 = 0;
    while (*(volatile Uint32 *)0xa05f688c & 0x31) {
        g_8c10f390++;
    }
}

Bool acG2Fill(void *target, Uint8 value, Uint32 sizeInBytes)
{
    Uint32 b = value;
    Uint32 words = sizeInBytes >> 2;
    Uint32 v;
    Uint32 i;
    Sint32 old;

    if (target == NULL) {
        fn_8c0ce704(101, "acG2Fill - target is NULL");
        return 0;
    }
    if (((Uint32)target | sizeInBytes) & 3) {
        fn_8c0ce704(502, "acG2Fill - target/sizeInBytes must be dword aligned");
        return 0;
    }
    v = ((Uint32)b << 24) | ((Uint32)b << 16) | ((Uint32)b << 8) | b;
    old = acCkset_imask(4);
    a64DmaSuspendAll();
    fn_8c0bac72();
    for (i = 0; i < words; i++) {
        ((Uint32 *)target)[i] = v;
        if (!((i + 1) % 8)) {
            if (i + 1 < words) {
                fn_8c0bac72();
            }
        }
    }
    a64DmaResumeAll();
    _builtin_set_imask(old);
    return 1;
}

Bool acG2Read(void *target, void *source, Uint32 sizeInBytes)
{
    Uint32 words = sizeInBytes >> 2;
    Uint32 i;
    Sint32 old;

    if (target == NULL || source == NULL) {
        fn_8c0ce704(101, "acG2Read - target/source is NULL");
        return 0;
    }
    if (((Uint32)target | (Uint32)source | sizeInBytes) & 3) {
        fn_8c0ce704(502, "acG2Read - target/source/sizeInBytes must be dword aligned");
        return 0;
    }
    old = acCkset_imask(4);
    a64DmaSuspendAll();
    fn_8c0bac72();
    for (i = 0; i < words; i++) {
        ((Uint32 *)target)[i] = ((Uint32 *)source)[i];
    }
    a64DmaResumeAll();
    _builtin_set_imask(old);
    return 1;
}

Bool acG2ReadLong(volatile Uint32 *address, Uint32 *value)
{
    Sint32 old;

    if (address == NULL) {
        fn_8c0ce704(101, "acG2ReadLong - address is NULL");
        return 0;
    }
    if (value == NULL) {
        fn_8c0ce704(101, "acG2ReadLong - value is NULL");
        return 0;
    }
    if ((Uint32)address & 3) {
        fn_8c0ce704(502, "acG2ReadLong - address must be dword aligned");
        return 0;
    }
    old = acCkset_imask(4);
    a64DmaSuspendAll();
    fn_8c0bac72();
    value[0] = address[0];
    a64DmaResumeAll();
    _builtin_set_imask(old);
    return 1;
}

Bool acG2WriteLong(volatile Uint32 *address, Uint32 value)
{
    Sint32 old;

    if (address == NULL) {
        fn_8c0ce704(101, "acG2WriteLong - address is NULL");
        return 0;
    }
    if ((Uint32)address & 3) {
        fn_8c0ce704(502, "acG2WriteLong - address must be dword aligned");
        return 0;
    }
    old = acCkset_imask(4);
    a64DmaSuspendAll();
    fn_8c0bac72();
    *address = value;
    a64DmaResumeAll();
    _builtin_set_imask(old);
    return 1;
}

Bool acG2Write(void *target, void *source, Uint32 sizeInBytes)
{
    Uint32 words = sizeInBytes >> 2;
    Uint32 i;
    Sint32 old;

    if (target == NULL || source == NULL) {
        fn_8c0ce704(101, "acG2Write - target/source is NULL");
        return 0;
    }
    if (((Uint32)target | (Uint32)source | sizeInBytes) & 3) {
        fn_8c0ce704(502, "acG2Write - target/source/sizeInBytes must be dword aligned");
        return 0;
    }
    old = acCkset_imask(4);
    a64DmaSuspendAll();
    fn_8c0bac72();
    for (i = 0; i < words; i++) {
        ((Uint32 *)target)[i] = ((Uint32 *)source)[i];
        if (!((i + 1) % 8)) {
            if (i + 1 < words) {
                fn_8c0bac72();
            }
        }
    }
    a64DmaResumeAll();
    _builtin_set_imask(old);
    return 1;
}
