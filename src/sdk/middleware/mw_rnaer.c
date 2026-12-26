/* mwRna: error callback and its message buffer. */
#define NULL 0
#define MESSAGE_SIZE 256

typedef char *va_list;
#define va_start(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

typedef void (*ErrorFunc)(void *obj, char *message);

ErrorFunc mwg_rna_err_func = NULL;
void *mwg_rna_err_obj = NULL;
char mwg_rna_err_msg[MESSAGE_SIZE];

void *memset(void *dst, int c, unsigned long n);
int vsprintf(char *dst, const char *format, va_list args);

void mwRnaErrEntryFunc(ErrorFunc func, void *obj)
{
    if (func == NULL) {
        mwg_rna_err_func = NULL;
        mwg_rna_err_obj = NULL;
    } else {
        mwg_rna_err_func = func;
        mwg_rna_err_obj = obj;
    }
    memset(mwg_rna_err_msg, 0, MESSAGE_SIZE);
}

void mwRnaErrCallFunc(const char *format, ...)
{
    va_list args;

    va_start(args, format);
    vsprintf(mwg_rna_err_msg, format, args);
    if (mwg_rna_err_func != NULL) {
        mwg_rna_err_func(mwg_rna_err_obj, mwg_rna_err_msg);
    }
}
