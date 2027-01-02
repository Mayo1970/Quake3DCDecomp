/* Audio64 ac layer error state, the twin of amerror. */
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
extern AC_GLOBALS gAcSystem;

void acErrorSet(Sint32 code, const char *msg)
{
    gAcSystem.code = code;
    if (msg == NULL) {
        strcpy(gAcSystem.text, "Internal Error: The Error Message Is NULL");
    } else if (strlen(msg) < AC_ERROR_TEXT - 1) {
        strcpy(gAcSystem.text, msg);
    } else {
        strncpy(gAcSystem.text, msg, AC_ERROR_TEXT - 1);
        gAcSystem.text[AC_ERROR_TEXT - 1] = 0;
    }
}

char *acErrorGetText(void)
{
    return gAcSystem.text;
}

Bool acErrorIsSet(void)
{
    return gAcSystem.code != 0;
}

void acErrorClear(void)
{
    gAcSystem.code = 0;
    memset(gAcSystem.text, 0, AC_ERROR_TEXT);
}
