/* Audio64 amerror: the last error code and its message. */
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;
typedef unsigned long size_t;
#define NULL 0
#define strcpy _builtin_strcpy
extern size_t strlen(const char *s);
extern char *strncpy(char *d, const char *s, size_t n);
extern void *memset(void *d, int c, size_t n);
#define AM_ERROR_TEXT 256

static struct {
    Sint32 unused;
    char text[AM_ERROR_TEXT];
    Sint32 code;
} amg_error;

void amErrorSet(Sint32 code, const char *msg)
{
    amg_error.code = code;
    if (msg == NULL) {
        strcpy(amg_error.text, "Internal Error: The Error Message Is NULL");
    } else if (strlen(msg) < AM_ERROR_TEXT - 1) {
        strcpy(amg_error.text, msg);
    } else {
        strncpy(amg_error.text, msg, AM_ERROR_TEXT - 1);
        amg_error.text[AM_ERROR_TEXT - 1] = 0;
    }
}

char *amErrorGetLast(void)
{
    return amg_error.text;
}

Bool amErrorExists(void)
{
    return amg_error.code != 0;
}

void amErrorClear(void)
{
    amg_error.code = 0;
    memset(amg_error.text, 0, AM_ERROR_TEXT);
}
