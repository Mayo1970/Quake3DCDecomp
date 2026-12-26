/* Kamui2 kmFreeTexture (0xa8800): frees a texture's VQ slot or plain area; the shared result local stops the tail call. */
typedef struct {
    unsigned long type;
    unsigned long a4;
    unsigned long a8;
    unsigned long a12;
    unsigned long a16;
    unsigned long a20;
    unsigned long a24;
    unsigned long addr;
} KmTexture;

void *fn_8c0cded8(KmTexture *p);
int fn_8c0c89d8(void *a, unsigned long addr);
int fn_8c0c8860(unsigned long addr);

int kmFreeTexture(KmTexture *p)
{
    int r;

    if ((p->type & 0xffff) == 3) {
        r = fn_8c0c89d8(fn_8c0cded8(p), p->addr);
    } else {
        r = fn_8c0c8860(p->addr);
    }
    return r;
}
