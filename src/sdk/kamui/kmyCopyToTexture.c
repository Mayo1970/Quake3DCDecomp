/* Kamui2 kmyCopyToTexture (0xb7f48): copies to texture memory. DMA needs dst and src 32-byte aligned and an
   interrupt mask of 0; it copies whole 32-byte blocks, and kmyMemCopy copies the rest. */
#define get_imask() _builtin_get_imask()
#define TEXTURE_BASE 0xa4000000

typedef void (*KmCopyDone)(int);

void kmyMemCopy(void *dst, void *src, unsigned long size);
int fn_8c0da7a8(void);
int fn_8c0da69c(void);
long kmyGetDMAHANDLE(int n);
int fn_8c0db474(long h, unsigned long dst, unsigned long src, unsigned long size);
void fn_8c0db2d8(long h, KmCopyDone done);
long fn_8c0db00e(long h);
int kmyQueryFinishDMA(long h);

extern long g_8c52ac9c;

int kmyCopyToTexture(unsigned long dst, unsigned long src, unsigned long size, KmCopyDone done)
{

    int imask;
    unsigned long aligned;
    long h;

    if (size == 0) {
        return 0xeeee;
    }
    imask = get_imask();
    if ((dst & 31) == 0 && (src & 31) == 0 && imask == 0 && fn_8c0da7a8() != 0) {
        aligned = size & ~31UL;
        if (aligned != 0) {
            if (fn_8c0da69c() == 0) {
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
            fn_8c0db474(h, dst, src, aligned);
            if (done != 0) {
                fn_8c0db2d8(h, done);
            }
            h = fn_8c0db00e(h);
            g_8c52ac9c = h;
        }
        if ((size & 31) != 0) {
            kmyMemCopy((void *)(dst + aligned + TEXTURE_BASE), (void *)(src + aligned), size & 31);
        }
        if (done == 0 && fn_8c0da69c() == 0 && fn_8c0da7a8() == 0) {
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
