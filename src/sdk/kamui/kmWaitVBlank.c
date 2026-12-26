/* Kamui2 kmWaitVBlank (0xbb658): waits for the frame counter at 0x940 to change; returns 0xeeee after 0x100000 polls.
   Returns 0 without waiting if fn_8c0da69c() is nonzero. */
typedef struct {
    char pad0[0x940];
    unsigned long x940;
} KmGlobal;

extern KmGlobal g_8c527644;

int fn_8c0da69c(void);
int fn_8c0ca1c4(int n);

int kmWaitVBlank(void)
{
    volatile unsigned long *volatile left;
    volatile unsigned long *volatile frame;
    volatile unsigned long count;
    unsigned long start;
    int ret;

    if (fn_8c0da69c() == 0) {
        start = g_8c527644.x940;
        frame = &g_8c527644.x940;
        count = 0x100000;
        left = &count;
        while (*frame == start && *left != 0) {
            fn_8c0ca1c4(7);
            fn_8c0ca1c4(12);
            (*left)--;
        }
        if (*left == 0) {
            ret = 0xeeee;
        } else {
            ret = 0;
        }
    } else {
        ret = 0;
    }
    return ret;
}
