/* ADX: the expander. It turns the 4-bit blocks into 16-bit samples. */
#define NULL 0
#define FALSE 0
#define TRUE 1
#define EXPANDERS 8
#define DEFAULT_CUTOFF 500
#define DEFAULT_RATE 44100

typedef signed char Sint8;
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;
typedef float Float;
typedef Sint32 Bool;

enum { STOPPED, READY, RUNNING, DONE };

typedef struct {
    Bool used;
    Sint32 number;
    Sint32 mode;
    Sint32 status;
    Sint32 blocks;
    Sint32 channels;
    Sint8 *data;
    Sint32 wanted;
    Sint16 *left;
    Sint16 *right;
    Sint16 history[2][2];
    Sint16 coefs[2];
} Expander;

void *memset(void *dst, int value, unsigned long size);
void ADX_GetCoefficient(Sint32 cutoff, Sint32 rate, Sint16 *coef0, Sint16 *coef1);
Sint32 ADX_DecodeMono2(Sint8 *data, Sint32 blocks, Sint16 *out, Sint16 *history, Sint16 coef0, Sint16 coef1);
Sint32 ADX_DecodeSteFloat(Sint8 *data, Sint32 blocks, Sint16 *left, Sint16 *left_history, Sint16 *right,
                          Sint16 *right_history, Sint16 coef0, Sint16 coef1);

Bool adxpd_internal_error = FALSE;
Expander adxpd_obj[EXPANDERS];

void ADXPD_Init(void)
{
    memset(adxpd_obj, 0, sizeof(adxpd_obj));
}

Expander *ADXPD_Create(void)
{
    Sint32 i;
    Expander *expander;

    for (i = 0; i < EXPANDERS; i++) {
        if (adxpd_obj[i].used == FALSE) {
            break;
        }
    }
    if (i == EXPANDERS) {
        return NULL;
    }
    expander = &adxpd_obj[i];
    memset(expander, 0, sizeof(*expander));
    expander->used = TRUE;
    expander->number = i;
    expander->mode = 0;
    expander->status = STOPPED;
    ADX_GetCoefficient(DEFAULT_CUTOFF, DEFAULT_RATE, &expander->coefs[0], &expander->coefs[1]);
    memset(expander->history, 0, sizeof(expander->history));
    return expander;
}

void ADXPD_SetCoef(Expander *expander, Sint32 rate, Sint32 cutoff)
{
    ADX_GetCoefficient(cutoff, rate, &expander->coefs[0], &expander->coefs[1]);
}

void ADXPD_Destroy(Expander *expander)
{
    if (expander != NULL) {
        expander->used = FALSE;
        memset(expander, 0, sizeof(*expander));
    }
}

void ADXPD_SetMode(Expander *expander, Sint32 mode)
{
    expander->mode = mode;
}

Sint32 ADXPD_GetStat(Expander *expander)
{
    return expander->status;
}

Bool ADXPD_EntryMono(Expander *expander, Sint8 *data, Sint32 blocks, Sint16 *out)
{
    if (expander->status == STOPPED) {
        expander->channels = 1;
        expander->data = data;
        expander->wanted = blocks;
        expander->left = out;
        expander->right = NULL;
        return TRUE;
    }
    return FALSE;
}

Bool ADXPD_EntrySte(Expander *expander, Sint8 *data, Sint32 blocks, Sint16 *left, Sint16 *right)
{
    if (expander->status == STOPPED) {
        expander->channels = 2;
        expander->data = data;
        expander->wanted = blocks;
        expander->left = left;
        expander->right = right;
        return TRUE;
    }
    return FALSE;
}

void ADXPD_Start(Expander *expander)
{
    if (expander->status == STOPPED) {
        expander->blocks = 0;
        expander->status = READY;
    }
}

void ADXPD_Stop(Expander *expander)
{
    expander->status = STOPPED;
    memset(expander->history, 0, sizeof(expander->history));
}

void ADXPD_Reset(Expander *expander)
{
    if (expander->status == DONE) {
        expander->status = STOPPED;
    }
}

Sint32 ADXPD_GetNumBlk(Expander *expander)
{
    return expander->blocks;
}

void adxpd_error(void)
{
    adxpd_internal_error = TRUE;
}

void ADXPD_ExecHndl(Expander *expander)
{
    if (expander->status == READY) {
        expander->status = RUNNING;
    }
    if (expander->status == RUNNING) {
        if (expander->channels == 1) {
            expander->blocks = ADX_DecodeMono2(expander->data, expander->wanted, expander->left,
                                               expander->history[0], expander->coefs[0], expander->coefs[1]);
        } else {
            expander->blocks = ADX_DecodeSteFloat(expander->data, expander->wanted, expander->left,
                                                  expander->history[0], expander->right, expander->history[1],
                                                  expander->coefs[0], expander->coefs[1]);
            if (expander->blocks % 2 == 1) {
                adxpd_error();
            }
        }
        expander->status = DONE;
    }
}

void ADXPD_ExecServer(void)
{
    Sint32 i;
    Expander *expander;

    for (i = 0; i < EXPANDERS; i++) {
        expander = &adxpd_obj[i];
        if (expander->used == TRUE) {
            ADXPD_ExecHndl(expander);
        }
    }
}
