/* DC entry point, texture memory report and fatal error handler. */
#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

extern int dcgl_texMemFree;
extern int dcgl_texMemReady;

void DC_Printf(const char *fmt, ...);
void Sys_Quit(void);
void DC_RelocateStack(void *heap);
void DC_InitSystem(void);
void Com_Init(void);
int Q_vsnprintf(char *dest, const char *fmt, char *args, int size);

void DC_PrintTextureMemory(void)
{
    DC_Printf("\nTexture Memory\n----------------\n");
    DC_Printf("Free:       %d\n", dcgl_texMemFree);
    DC_Printf("Ready:      %d\n", dcgl_texMemReady);
}

void Sys_Error(const char *fmt, ...)
{
    char *argptr;
    char text[128];

    VA_START(argptr, fmt);
    if (fmt) {
        Q_vsnprintf(text, fmt, argptr, sizeof(text));
    } else {
        text[0] = 0;
    }
    DC_Printf("%s\n", text);
    Sys_Quit();
}

void main(void)
{
    DC_RelocateStack((void *)0x8d000000);
    DC_InitSystem();
    Com_Init();
    Sys_Quit();
}
