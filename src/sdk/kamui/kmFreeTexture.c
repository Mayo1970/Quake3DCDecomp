/* Kamui2 kmFreeTexture (0xa8800): frees a texture's VQ slot or plain area; the shared result local stops the tail call. */
typedef struct {
    unsigned long type;
    unsigned long depth;
    unsigned long format;
    unsigned long width;
    unsigned long height;
    unsigned long size;
    unsigned long flags;
    unsigned long addr;
} KmTexture;

void *kmtex_ConfirmSmallVQ(KmTexture *p);
int kmyFreeSmallVQArea(void *a, unsigned long addr);
int kmyFreeArea(unsigned long addr);

int kmFreeTexture(KmTexture *p)
{
    int r;

    if ((p->type & 0xffff) == 3) {
        r = kmyFreeSmallVQArea(kmtex_ConfirmSmallVQ(p), p->addr);
    } else {
        r = kmyFreeArea(p->addr);
    }
    return r;
}
