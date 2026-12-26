/* CRI MPV: attributes of the current picture and sequence. */
#define NULL 0
#define ERR_PICTURE ((Sint32)0xff03020c)
#define ERR_BIT_RATE ((Sint32)0xff03020d)
#define ERR_LINK ((Sint32)0xff03020e)

typedef unsigned char Uint8;
typedef long Sint32;

typedef struct {
    Sint32 words[13];
} Picture;

typedef struct {
    Uint8 head[0x198];
    Picture picture;
    Uint8 middle[0x54];
    Sint32 bit_rate;
    Sint32 buffer_size;
    Sint32 constrained;
    Sint32 closed_group;
    Sint32 broken_link;
} Decoder;

Sint32 MPVLIB_CheckHn(Decoder *mpv);
Sint32 MPVERR_SetCode(Decoder *mpv, Sint32 code);

Sint32 MPV_GetPicAtr(Decoder *handle, Picture *picture)
{
    Decoder *mpv = handle;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(NULL, ERR_PICTURE);
    }
    *picture = mpv->picture;
    return 0;
}

Sint32 MPV_GetBitRate(Decoder *handle, Sint32 *rate)
{
    Decoder *mpv = handle;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(NULL, ERR_BIT_RATE);
    }
    *rate = mpv->bit_rate;
    return 0;
}

Sint32 MPV_GetLinkFlg(Decoder *handle, Sint32 *closed_group, Sint32 *broken_link)
{
    Decoder *mpv = handle;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(NULL, ERR_LINK);
    }
    *closed_group = mpv->closed_group;
    *broken_link = mpv->broken_link;
    return 0;
}
