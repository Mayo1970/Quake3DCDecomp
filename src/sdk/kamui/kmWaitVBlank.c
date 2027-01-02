/* Kamui2 kmWaitVBlank (0xbb658): waits for the frame counter at 0x940 to change; returns 0xeeee after 0x100000 polls.
   Returns 0 without waiting if kmyGetInterruptLevel() is nonzero. */
typedef struct {
    char pad0[0x940];
    unsigned long vblank_count;
} KmGlobal;

extern KmGlobal kmiExtension;

int kmyGetInterruptLevel(void);
int kmyRequestCallback(int n);

int kmWaitVBlank(void)
{
    volatile unsigned long *volatile left;
    volatile unsigned long *volatile frame;
    volatile unsigned long count;
    unsigned long start;
    int ret;

    if (kmyGetInterruptLevel() == 0) {
        start = kmiExtension.vblank_count;
        frame = &kmiExtension.vblank_count;
        count = 0x100000;
        left = &count;
        while (*frame == start && *left != 0) {
            kmyRequestCallback(7);
            kmyRequestCallback(12);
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
