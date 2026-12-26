/* CRI MPV: the end of mpvadec.c. The compiler starts new code here because the PSGSFD02 part comes before it. */
typedef unsigned char Uint8;
typedef long Sint32;

/* D pictures are not supported. The data does not move, so MPVDEC_DecPicture would read the slice again and again. */
Sint32 mpvdec_DecDpicMb(void *mpv, Uint8 **data, Sint32 *size, Sint32 *consumed)
{
    (void)mpv;
    (void)data;
    (void)size;
    (void)consumed;
    return 0;
}
