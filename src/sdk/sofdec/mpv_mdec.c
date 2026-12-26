/* CRI MPV: monochrome block decoder, left empty in this build. */
typedef long Sint32;

Sint32 MPVMDEC_IntraBlocks(void *mpv)
{
    (void)mpv;
    return 0;
}

Sint32 MPVMDEC_NintraBlocks(void *mpv)
{
    (void)mpv;
    return 0;
}

Sint32 mpvmdec_AwayIntraYblock(void)
{
    return 0;
}

Sint32 mpvmdec_AwayIntraCblock(void)
{
    return 0;
}

Sint32 mpvmdec_AwayNintraBlock(void)
{
    return 0;
}
