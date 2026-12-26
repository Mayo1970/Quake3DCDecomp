/* Kamui2 (0xb9400): an empty hook, the init and reset that fill a 16-entry table with it, and the
   registration of the init. */
typedef struct {
    unsigned long a;
    unsigned long b;
} KmEntry;

typedef struct {
    unsigned long count;
    void (*fn)(void);
    KmEntry e[16];
} KmTable;

typedef struct KmOwner KmOwner;

struct KmOwner {
    char p00[0x08];
    KmTable *t;
    char p0c[0x14 - 0x0c];
    void (*reset)(KmOwner *o);
};

typedef struct {
    char pad00[0x0c];
    void (*init)(KmOwner *o);
} KmRegister;

extern char g_8c52ac48[];
extern int (*volatile g_8c52ac5c)(void *a, void *b, void *c);
extern volatile KmRegister g_8c527350;
extern char g_8c527368[];

void fn_8c0c9400(void)
{
}

void fn_8c0c9404(KmOwner *o)
{
    KmTable *t = o->t;
    unsigned long i;

    for (i = 0; i < 16; i++) {
        t->e[i].a = (unsigned long)t->fn;
        t->e[i].b = 0;
    }
}

void fn_8c0c9428(KmOwner *o)
{
    KmTable *t;
    unsigned long i;

    o->reset = fn_8c0c9404;
    t = o->t;
    t->count = 16;
    t->fn = fn_8c0c9400;
    for (i = 0; i < 16; i++) {
        t->e[i].a = (unsigned long)t->fn;
        t->e[i].b = 0;
    }
}

int fn_8c0c9458(void)
{
    g_8c527350.init = fn_8c0c9428;
    return (*g_8c52ac5c)(g_8c52ac48, (void *)&g_8c527350, g_8c527368);
}
