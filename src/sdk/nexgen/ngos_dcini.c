#define strcpy _builtin_strcpy
char *strcpy(char *d, const char *s);
char *strcat(char *d, const char *s);
extern unsigned long syTmrGetCount(void);
extern int syChainAddHandler(int type, void *func, unsigned long pri, void *arg);

extern char ngVer_str[];
extern char *ngVer_NGOS;
extern char *ngVer_NGIP;
extern char *ngVer_NGPPP;
extern char *ngVer_NGPPPOE;
extern char *ngVer_NGUTILS;
extern char *ngVer_copyright;

void ngOSInit(void)
{
    strcpy(ngVer_str, ngVer_NGOS);
    strcat(ngVer_str, ", ");
    strcat(ngVer_str, ngVer_NGIP);
    strcat(ngVer_str, ", ");
    strcat(ngVer_str, ngVer_NGPPP);
    strcat(ngVer_str, ", ");
    strcat(ngVer_str, ngVer_NGPPPOE);
    strcat(ngVer_str, ", ");
    strcat(ngVer_str, ngVer_NGUTILS);
    strcat(ngVer_str, ", ");
    strcat(ngVer_str, ngVer_copyright);
}

void ngOSExit(int code)
{
    (void)code;
}

unsigned long ngOSClockGetTime(void)
{
    unsigned long t;
    t = syTmrGetCount();
    return t;
}

int ngOSIsrAttach(int a, void *b, void *c)
{
    syChainAddHandler(a, b, 1, c);
    return 0;
}

int ngOSIsrDetach(void)
{
    return 0;
}

int ngOSIntrCtl(int level)
{
    int old;
    if (level == 0x1001) {
        level = 15;
    } else if (level == 0x1000) {
        level = 0;
    }
    old = _builtin_get_imask();
    _builtin_set_imask(level);
    return old;
}

int ngOSMemKTOM(int v, int *p)
{
    *p = v;
    return 0;
}

int ngOSMemMTOK(int v, int a, int *p)
{
    (void)a;
    *p = v;
    return 0;
}
