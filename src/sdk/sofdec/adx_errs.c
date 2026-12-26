/* CRI ADX: error callback, its message buffer and a decimal formatter. */
#define NULL ((void *)0)
#define DIGITS 32

typedef long Sint32;
typedef unsigned long Uint32;

void (*adxerr_func)(void *obj, char *msg) = NULL;
void *adxerr_obj = NULL;
char adxerr_msg[256];
static char adxerr_itoa_buf[DIGITS];

void *memset(void *dst, int c, Uint32 n);
Uint32 strlen(const char *s);
char *strncpy(char *dst, const char *src, Uint32 n);
char *strncat(char *dst, const char *src, Uint32 n);
void ADXERR_ItoA(Sint32 value, char *str, Sint32 size);

void ADXERR_Init(void)
{
    memset(adxerr_msg, 0, sizeof(adxerr_msg));
    adxerr_func = NULL;
    adxerr_obj = NULL;
}

void ADXERR_Finish(void)
{
    memset(adxerr_msg, 0, sizeof(adxerr_msg));
    adxerr_func = NULL;
    adxerr_obj = NULL;
}

void ADXERR_EntryErrFunc(void (*func)(void *obj, char *msg), void *obj)
{
    adxerr_func = func;
    adxerr_obj = obj;
}

void ADXERR_CallErrFunc1(char *text)
{
    strncpy(adxerr_msg, text, sizeof(adxerr_msg) - 1);
    if (adxerr_func != NULL) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
}

void ADXERR_CallErrFunc2(char *text, char *detail)
{
    strncpy(adxerr_msg, text, sizeof(adxerr_msg) - 1);
    strncat(adxerr_msg, detail, sizeof(adxerr_msg) - 1);
    if (adxerr_func != NULL) {
        adxerr_func(adxerr_obj, adxerr_msg);
    }
}

/* Original bug: the digits go to str, but the second loop reads the static buffer, which stays empty. */
void ADXERR_ItoA(Sint32 value, char *str, Sint32 size)
{
    Sint32 i;
    Sint32 len;
    Sint32 n;

    for (i = 0; i < DIGITS; i++) {
        str[i] = value % 10;
        value /= 10;
        if (value == 0) {
            str[i] = '\0';
            break;
        }
    }
    len = strlen(adxerr_itoa_buf);
    n = (len < size - 1) ? len : size - 1;
    for (i = 0; i < n; i++) {
        str[i] = adxerr_itoa_buf[n - i - 1];
    }
    str[i] = '\0';
}

/* Original bug: the last size is that of the pointer, not of the caller's buffer. */
void ADXERR_ItoA2(Sint32 first, Sint32 second, char *str, Sint32 size)
{
    ADXERR_ItoA(first, str, size);
    strncat(str, " ", size - strlen(str) - 1);
    ADXERR_ItoA(second, str + strlen(str), sizeof(str) - strlen(str));
}
