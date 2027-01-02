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

extern char kmyDarknessObject[];
extern int (*volatile kmyDeviceRegisterFunc)(void *a, void *b, void *c);
extern volatile KmRegister kmyCallbackRegistration;
extern char kmyCallbackExtension[];

void kmyiDefaultCallback(void)
{
}

void kmyiUnloadCallback(KmOwner *o)
{
    KmTable *t = o->t;
    unsigned long i;

    for (i = 0; i < 16; i++) {
        t->e[i].a = (unsigned long)t->fn;
        t->e[i].b = 0;
    }
}

void kmyiInitializeCallback(KmOwner *o)
{
    KmTable *t;
    unsigned long i;

    o->reset = kmyiUnloadCallback;
    t = o->t;
    t->count = 16;
    t->fn = kmyiDefaultCallback;
    for (i = 0; i < 16; i++) {
        t->e[i].a = (unsigned long)t->fn;
        t->e[i].b = 0;
    }
}

int kmyInitializeCallback(void)
{
    kmyCallbackRegistration.init = kmyiInitializeCallback;
    return (*kmyDeviceRegisterFunc)(kmyDarknessObject, (void *)&kmyCallbackRegistration, kmyCallbackExtension);
}
