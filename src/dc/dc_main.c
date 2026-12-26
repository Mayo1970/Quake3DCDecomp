/* DC entry point, texture memory report and fatal error handler. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

extern int g_8c303d7c;
extern int g_8c303d80;

void fn_8c057fa4(const char *fmt, ...);
void fn_8c054fb8(void);
void fn_8c057964(void *heap);
void fn_8c054fea(void);
void Com_Init(void);
int Q_vsnprintf(char *dest, const char *fmt, char *args, int size);

void fn_8c055950(void)
{
    fn_8c057fa4("\nTexture Memory\n----------------\n");
    fn_8c057fa4("Free:       %d\n", g_8c303d7c);
    fn_8c057fa4("Ready:      %d\n", g_8c303d80);
}

void fn_8c05597c(const char *fmt, ...)
{
    char *argptr;
    char text[128];

    VA_START(argptr, fmt);
    if (fmt) {
        Q_vsnprintf(text, fmt, argptr, sizeof(text));
    } else {
        text[0] = 0;
    }
    fn_8c057fa4("%s\n", text);
    fn_8c054fb8();
}

void main(void)
{
    fn_8c057964((void *)0x8d000000);
    fn_8c054fea();
    Com_Init();
    fn_8c054fb8();
}
