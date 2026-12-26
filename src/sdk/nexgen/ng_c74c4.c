typedef struct {
    void *(*alloc)(int size);
    void (*free)(void *p);
} NGmemfns;

typedef struct {
    int id;
    void *buf;
} NGbufdesc;

extern void *(*g_8c117f24)(int size);
extern void (*g_8c117f28)(void *p);
extern void *g_8c117f3c;
extern void *g_8c117f58;
extern void *g_8c1180ac;
extern void *g_8c1180b0;
extern void *g_8c1180b4;
extern void *g_8c1180b8;
extern void *g_8c118264;
extern NGbufdesc g_8c1180bc[];
extern int g_8c5292f4;
extern int g_8c52962c;
extern void *g_8c52983c;
const char g_8c0fcd34[] = "pppModem";
extern int ngInit(NGbufdesc *tab);
extern void *ngIfGetPtr(char *name);

int fn_8c0d74c4(NGmemfns *mf)
{
    NGbufdesc *d;
    int err;

    g_8c117f24 = mf->alloc;
    g_8c117f28 = mf->free;
    g_8c117f3c = g_8c117f24(0x800);
    g_8c117f58 = g_8c117f24(0x100);
    g_8c1180ac = g_8c117f24(0x800);
    g_8c1180b0 = g_8c117f24(0x800);
    g_8c1180b4 = g_8c117f24(0x4a0);
    g_8c1180b8 = g_8c117f24(0x6a0);
    g_8c118264 = g_8c117f24(0x4000);
    d = g_8c1180bc;
    if (d->id != 0xffff) {
        do {
            switch (d->id) {
            case 0xfe06:
                d->buf = g_8c1180b4;
                break;
            case 0x421:
                d->buf = g_8c1180b8;
                break;
            case 16:
                d->buf = g_8c1180ac;
                break;
            case 18:
                d->buf = g_8c1180b0;
                break;
            }
            d++;
        } while (d->id != 0xffff);
    }
    g_8c5292f4 = 0;
    err = g_8c52962c = ngInit(g_8c1180bc);
    if (err)
        return err;
    g_8c52983c = ngIfGetPtr((char *)g_8c0fcd34);
    if (!g_8c52983c)
        return -10010;
    return 0;
}
