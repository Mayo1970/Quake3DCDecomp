#define VA_START(ap, last) ((ap) = ((unsigned long)((char *)&(last) + 4) & 3) ? \
    (char *)&(last) + 8 : (char *)&(last) + 4)

extern int ngRawPrintf(int fd, char **out, const char *fmt, char *ap);

int ngSPrintf(char *buf, const char *fmt, ...)
{
    char *ap;

    VA_START(ap, fmt);
    return ngRawPrintf(0, &buf, fmt, ap);
}
