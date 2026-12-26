/* Kamui2 kmyCopyFromTexture (0xb7f14): copies size bytes from texture memory; src is an offset into it. */
#define TEXTURE_BASE 0xa4000000

void kmyMemCopy(void *dst, void *src, unsigned long size);

int kmyCopyFromTexture(void *dst, unsigned long src, unsigned long size)
{
    if (size == 0) {
        return 0xeeee;
    }
    kmyMemCopy(dst, (void *)(src + TEXTURE_BASE), size);
    return 0;
}
