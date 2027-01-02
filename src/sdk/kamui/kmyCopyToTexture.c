/* Kamui2 kmyCopyToTexture (0xb7f48): copies to texture memory. DMA needs dst and src 32-byte aligned and an
   interrupt mask of 0; it copies whole 32-byte blocks, and kmyMemCopy copies the rest. */
#define get_imask() _builtin_get_imask()
#define TEXTURE_BASE 0xa4000000

typedef void (*KmCopyDone)(int);

void kmyMemCopy(void *dst, void *src, unsigned long size);
int kmyIsEnabledASyncCopy(void);
int kmyGetInterruptLevel(void);
long kmyGetDMAHANDLE(int n);
int kmySetTextureDMA(long h, unsigned long dst, unsigned long src, unsigned long size);
void kmySetDMACallback(long h, KmCopyDone done);
long kmyRequestDMA(long h);
int kmyQueryFinishDMA(long h);

extern long kmyTextureCopyHandle;

int kmyCopyToTexture(unsigned long dst, unsigned long src, unsigned long size, KmCopyDone done)
{

    int imask;
    unsigned long aligned;
    long h;

    if (size == 0) {
        return 0xeeee;
    }
    imask = get_imask();
    if ((dst & 31) == 0 && (src & 31) == 0 && imask == 0 && kmyIsEnabledASyncCopy() != 0) {
        aligned = size & ~31UL;
        if (aligned != 0) {
            if (kmyGetInterruptLevel() == 0) {
                while ((h = kmyGetDMAHANDLE(1)) == 0) {
                }
            } else {
                if ((h = kmyGetDMAHANDLE(1)) == 0) {
                    kmyMemCopy((void *)(dst + TEXTURE_BASE), (void *)src, size);
                    if (done != 0) {
                        done(0);
                    }
                    goto out;
                }
            }
            kmySetTextureDMA(h, dst, src, aligned);
            if (done != 0) {
                kmySetDMACallback(h, done);
            }
            h = kmyRequestDMA(h);
            kmyTextureCopyHandle = h;
        }
        if ((size & 31) != 0) {
            kmyMemCopy((void *)(dst + aligned + TEXTURE_BASE), (void *)(src + aligned), size & 31);
        }
        if (done == 0 && kmyGetInterruptLevel() == 0 && kmyIsEnabledASyncCopy() == 0) {
            while (kmyQueryFinishDMA(h) != 0x101) {
            }
        }
    } else {
        kmyMemCopy((void *)(dst + TEXTURE_BASE), (void *)src, size);
        if (done != 0) {
            done(0);
        }
    }
out:
    return 0;
}
