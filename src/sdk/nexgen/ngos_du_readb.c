void ngYield(void);
int ngIofDevRead(int, void *, int, int);
int ngDevioReadByte(int fd, int flags)
{
    unsigned char ch;
    int n;
    ngYield();
    n = ngIofDevRead(fd, &ch, 1, flags);
    if (n < 0) {
        return n;
    }
    if (n == 0) {
        return -6;
    }
    return ch;
}
