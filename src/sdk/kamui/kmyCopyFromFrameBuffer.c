/* Kamui2 kmyCopyFromFrameBuffer (0xb7ee0): copies size bytes from offset in the frame buffer. */
#define FRAME_BUFFER_BASE 0xa5000000

void kmyMemCopy(void *dst, void *src, unsigned long size);

int kmyCopyFromFrameBuffer(void *dst, unsigned long offset, unsigned long size)
{
    if (size == 0) {
        return 0xeeee;
    }
    kmyMemCopy(dst, (void *)(offset + FRAME_BUFFER_BASE), size);
    return 0;
}
