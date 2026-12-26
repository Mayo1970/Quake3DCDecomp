/* Audio64 ac layer error state, the twin of amerror; the stock names are unknown, so fn_ names are used. */
typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;
typedef unsigned long size_t;
#define NULL 0
#define strcpy _builtin_strcpy
extern size_t strlen(const char *s);
extern char *strncpy(char *d, const char *s, size_t n);
extern void *memset(void *d, int c, size_t n);
#define AC_ERROR_TEXT 256

typedef struct {
    char other[0x1b8];
    char text[AC_ERROR_TEXT];
    Sint32 code;
} AC_GLOBALS;
extern AC_GLOBALS g_8c526c0c;

void fn_8c0ce704(Sint32 code, const char *msg)
{
    g_8c526c0c.code = code;
    if (msg == NULL) {
        strcpy(g_8c526c0c.text, "Internal Error: The Error Message Is NULL");
    } else if (strlen(msg) < AC_ERROR_TEXT - 1) {
        strcpy(g_8c526c0c.text, msg);
    } else {
        strncpy(g_8c526c0c.text, msg, AC_ERROR_TEXT - 1);
        g_8c526c0c.text[AC_ERROR_TEXT - 1] = 0;
    }
}

char *fn_8c0ce758(void)
{
    return g_8c526c0c.text;
}

Bool fn_8c0ce75e(void)
{
    return g_8c526c0c.code != 0;
}

void fn_8c0ce76a(void)
{
    g_8c526c0c.code = 0;
    memset(g_8c526c0c.text, 0, AC_ERROR_TEXT);
}
