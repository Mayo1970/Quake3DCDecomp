/* Kamui2 (0xa8420): sets global word 0x82c to 30, or to 1 - n when n <= 0, and word 0x7f4 to |n| - 1. */
typedef struct {
    unsigned long mode;
    const char * copyright;
    const char * version;
    char pad0c[0x7f4 - 0xc];
    unsigned long wait_vsync_count;
    char pad7f8[0x82c - 0x7f8];
    unsigned long nCurrentTimeOutCount;
} KmGlobal;

extern KmGlobal kmiExtension;

int kmSetWaitVsyncCount(long n)
{
    kmiExtension.nCurrentTimeOutCount = 30;
    if (n <= 0) {
        n = -n;
        kmiExtension.nCurrentTimeOutCount = n + 1;
    }
    kmiExtension.wait_vsync_count = n - 1;
    return 0;
}
