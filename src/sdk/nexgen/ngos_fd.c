typedef struct {
    int pad0[2];
    int id;
} NGent;

extern NGent *ngFd_table[];

int ngFdAlloc(NGent *p)
{
    int i;

    for (i = 0; i < 32; i++) {
        if (ngFd_table[i] == 0) {
            ngFd_table[i] = p;
            return i;
        }
    }
    return -1;
}

void ngFdFree(unsigned int i)
{
    if (i > 32) {
        return;
    }
    ngFd_table[i] = 0;
}

NGent *ngFdGetPtr(unsigned int i, int id)
{
    NGent *r;

    if (i > 32) {
        return 0;
    }
    if (!ngFd_table[i] || (id && ngFd_table[i]->id != id)) {
        r = 0;
    } else {
        r = ngFd_table[i];
    }
    return r;
}
