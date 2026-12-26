#define strcpy _builtin_strcpy
char *strcpy(char *, const char *);
extern int ngSPrintf(char *, const char *, ...);

int ngInetNTOA(unsigned long addr, char *buf, int len)
{
    char tmp[sizeof("255.255.255.255")];
    unsigned char *p;

    p = (unsigned char *)&addr;
    if (ngSPrintf(tmp, "%u.%u.%u.%u", p[0], p[1], p[2], p[3]) > len)
        return -47;
    strcpy(buf, tmp);
    return 0;
}
