/* CRI MPV: decodes or skips one picture. */
#define NULL 0
#define ERR_DECODE ((Sint32)0xff030209)
#define ERR_SKIP ((Sint32)0xff03020a)
#define ERR_NO_DELIMITER ((Sint32)0xff030305)
/* Picture, group, sequence header and end codes. */
#define PICTURE_ENDS (4 | 8 | 64 | 128)

typedef unsigned char Uint8;
typedef long Sint32;

typedef struct {
    Uint8 *data;
    Sint32 size;
} Input;

typedef struct {
    Sint32 words[13];
} Picture;

typedef struct {
    Sint32 func[3];
    Sint32 delimiter_errors;
    Sint32 other_errors;
} ErrorInfo;

typedef struct {
    Sint32 frames[9];
    Picture *picture;
    Sint32 delimiter_errors;
    Sint32 other_errors;
} Request;

typedef struct {
    Uint8 head[0x198];
    Picture picture;
    ErrorInfo err;
    Uint8 middle[12];
    Request request;
} Decoder;

typedef struct {
    Sint32 words[21];
} FloatSave;

Sint32 MPVLIB_CheckHn(Decoder *mpv);
Sint32 MPVERR_SetCode(Decoder *mpv, Sint32 code);
void MPVCMC_InitMcOiRt(Decoder *mpv);
void MPVCMC_SetCcnt(Decoder *mpv);
Sint32 MPVDEC_DecPicture(Decoder *mpv, Uint8 *data, Sint32 size, Sint32 *used);
Uint8 *MPV_SearchDelim(Uint8 *data, Sint32 size, Sint32 mask);
void UTY_PushFr(FloatSave *save);
void UTY_PopFr(FloatSave *save);

Sint32 MPV_DecodeFrm(Decoder *handle, Input *input, Sint32 *used, Request *request)
{
    Decoder *mpv = handle;
    FloatSave save;
    ErrorInfo *err;
    Uint8 *data;
    Sint32 size;
    Sint32 delimiter_errors;
    Sint32 other_errors;
    Sint32 result;
    FloatSave *saved;

    if (MPVLIB_CheckHn(handle) != 0) {
        return MPVERR_SetCode(NULL, ERR_DECODE);
    }
    UTY_PushFr(&save);
    data = input->data;
    err = &mpv->err;
    size = input->size;
    delimiter_errors = err->delimiter_errors;
    other_errors = err->other_errors;
    mpv->request = *request;
    MPVCMC_InitMcOiRt(mpv);
    MPVCMC_SetCcnt(mpv);
    result = MPVDEC_DecPicture(mpv, data, size, used);
    *request->picture = mpv->picture;
    request->delimiter_errors = err->delimiter_errors - delimiter_errors;
    request->other_errors = err->other_errors - other_errors;
    saved = &save;
    UTY_PopFr(saved);
    return result;
}

Sint32 MPV_SkipFrm(Decoder *handle, Input *input, Sint32 *used)
{
    Decoder *mpv = handle;
    Uint8 *data;
    Sint32 size;
    Uint8 *end;
    Sint32 code;

    if (MPVLIB_CheckHn(mpv) != 0) {
        return MPVERR_SetCode(NULL, ERR_SKIP);
    }
    data = input->data;
    size = input->size;
    end = MPV_SearchDelim(data, size, PICTURE_ENDS);
    if (end == NULL) {
        *used = size;
        code = ERR_NO_DELIMITER;
    } else {
        *used = end - data;
        code = 0;
    }
    return MPVERR_SetCode(mpv, code);
}

void MPVFRM_Init(void)
{
}
