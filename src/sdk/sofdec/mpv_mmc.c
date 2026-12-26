/* CRI MPV: monochrome motion compensation, left empty in this build. */
typedef long Sint32;

void MPVMMC_Intra(void *mpv)
{
    (void)mpv;
}

void MPVMMC_Forward(void *mpv)
{
    (void)mpv;
}

void MPVMMC_Backward(void *mpv)
{
    (void)mpv;
}

void MPVMMC_BiDirect(void *mpv)
{
    (void)mpv;
}

void MPVMMC_PpicSkipped(void *mpv, Sint32 count)
{
    (void)mpv;
    (void)count;
}

void MPVMMC_BpicSkipped(void *mpv, Sint32 count)
{
    (void)mpv;
    (void)count;
}
