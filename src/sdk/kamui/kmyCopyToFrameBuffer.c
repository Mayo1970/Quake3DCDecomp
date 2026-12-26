/* Kamui2 kmyCopyToFrameBuffer (0xca2c0): copies into the frame buffer through its uncached window. */
#define FRAME_BUFFER_BASE 0xa5000000

typedef unsigned long KMDWORD;

void kmyMemCopy(void *dst, void *src, KMDWORD size);

int kmyCopyToFrameBuffer(KMDWORD offset, void *src, KMDWORD size)
{
    if (size == 0) {
        return 0xeeee;
    }
    kmyMemCopy((void *)(offset + FRAME_BUFFER_BASE), src, size);
    return 0;
}
