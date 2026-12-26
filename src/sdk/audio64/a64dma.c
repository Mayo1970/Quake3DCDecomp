/* Audio64 a64dma: G2 DMA suspend and resume for all channels; nonzero means success. */
typedef long Sint32;
typedef Sint32 Bool;
extern Sint32 syG2DmaResumeAll(void);
extern Sint32 syG2DmaSuspendAll(void);

Bool a64DmaResumeAll(void)
{
    return syG2DmaResumeAll() == 0;
}

Bool a64DmaSuspendAll(void)
{
    return syG2DmaSuspendAll() == 0;
}
