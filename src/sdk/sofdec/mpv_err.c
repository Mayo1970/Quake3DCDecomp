/* CRI MPV: error state of the video decoder, per handle and for calls without a handle. */
#define NULL 0
#define ERR_SET_FUNC ((Sint32)0xff030203)
#define ERR_GET_INFO ((Sint32)0xff030204)

typedef unsigned char Uint8;
typedef long Sint32;

typedef struct {
    void (*func)(void *obj, Sint32 code);
    void *obj;
    Sint32 code;
    Sint32 delimiter_errors;
    Sint32 other_errors;
} ErrorInfo;

typedef struct {
    Uint8 head[0x1cc];
    ErrorInfo err;
} Decoder;

ErrorInfo mpverrinf;

Sint32 MPVLIB_CheckHn(Decoder *mpv);
void MPVERR_InitErrInf(ErrorInfo *err);
Sint32 MPVERR_SetCode(Decoder *mpv, Sint32 code);
void mpverr_SetCodeSub(ErrorInfo *err, Sint32 code);

void MPVERR_Init(void)
{
    MPVERR_InitErrInf(&mpverrinf);
}

void MPVERR_InitErrInf(ErrorInfo *err)
{
    err->func = NULL;
    err->obj = NULL;
    err->code = 0;
    err->delimiter_errors = 0;
    err->other_errors = 0;
}

Sint32 MPV_SetErrFunc(Decoder *handle, void (*func)(void *obj, Sint32 code), void *obj)
{
    Decoder *mpv = handle;
    ErrorInfo *err;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(NULL, ERR_SET_FUNC);
    }
    err = &mpv->err;
    err->func = func;
    err->obj = obj;
    return 0;
}

Sint32 MPV_GetErrInf(Decoder *handle, ErrorInfo *out)
{
    Decoder *mpv = handle;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(NULL, ERR_GET_INFO);
    }
    *out = mpv->err;
    return 0;
}

Sint32 MPVERR_SetCode(Decoder *mpv, Sint32 code)
{
    if (mpv == NULL) {
        mpverr_SetCodeSub(&mpverrinf, code);
    } else {
        mpverr_SetCodeSub(&mpv->err, code);
    }
    return code;
}

void mpverr_SetCodeSub(ErrorInfo *err, Sint32 code)
{
    void (*func)(void *obj, Sint32 code);

    err->code = code;
    if (code != 0) {
        func = err->func;
        if (func != NULL) {
            func(err->obj, code);
        }
    }
}
