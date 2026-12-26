typedef struct {
    char *base;
    int len;
} NGiov;

extern void *memcpy(void *dst, const void *src, unsigned long n);

void ngIovCpy(char *dst, NGiov *iov, int niov, int off, int len)
{
    int i;
    int pos;
    char *p;

    i = 0;
    pos = 0;
    while (pos < off) {
        if (off - pos > iov[i].len) {
            pos += iov[i].len;
            if (++i > niov) {
                return;
            }
        } else {
            pos = off - pos;
            break;
        }
    }
    p = iov[i].base + pos;
    pos = iov[i].len - pos;
    while (len > 0) {
        if (len > pos) {
            memcpy(dst, p, pos);
            len -= pos;
            if (++i > niov) {
                return;
            }
            p = iov[i].base;
            pos = iov[i].len;
        } else {
            memcpy(dst, p, len);
            return;
        }
    }
}
