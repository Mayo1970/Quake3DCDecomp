/* Shinobi ov: overlay library table (open counts by UUID) and module execution. */
typedef unsigned char Uint8;
typedef short Sint16;
typedef unsigned short Uint16;
typedef long Sint32;
typedef unsigned long Uint32;

#define NULL ((void *)0)
#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
/* table pointer and capacity, in entries, live in fixed low memory */
#define TABLE (*(Table **)0x8c00fff0)
#define TABLE_MAX (*(Sint32 *)0x8c00fff4)
#define DEFAULT_TABLE ((void *)0x8c00fc00)
#define DEFAULT_TABLE_MAX 120
#define UNCACHED 0xa0000000
#define E_OK 0
#define UUID_LEN 16
#define E_FORMAT (-1)
#define E_ID (-2)
#define E_HANDLE (-3)

typedef struct {
    Uint32 d1;
    Uint16 d2;
    Uint16 d3;
    Uint8 d4[8];
} UUID;

typedef struct {
    struct _ov_lif *lif;
    Uint8 ver;
    Uint8 revi;
    Sint16 rsv1;
    Sint32 rsv2;
    Sint32 rsv3;
    UUID lid;
} Lib;

typedef struct {
    Sint32 rsv[8];
    Lib libs[1];
} Module;

typedef struct {
    Sint32 count;
    Sint32 rsv;
    struct {
        Lib *lib;
        Sint32 ref;
    } e[1];
} Table;

int memcmp(const void *a, const void *b, unsigned long n);
void ovInit(void *tbl, Sint32 max);
Sint32 ovLibEntryTbl(Lib *lib);
Sint32 ovLibDeleteTbl(Lib *lib);

const char *const ovg_build = "\nov Ver.1.00Build:Sep 29 2000 10:24:53\n";
const char ovg_mdl_start_lidstr[16] = "Lib Handle Start";
const char ovg_mdl_end_lidstr[16] = "Lib Handle End  ";

/* ov's own entry in the module's library list, between the markers that strt1 places */
#pragma section SGLH
Lib ovg_libhdl = {NULL, 1, 0, 0, 0, 0, {0xba7e0a00, 0xbda9, 0x11d1, {0x8a, 0xeb, 0x00, 0x60, 0x08, 0x95, 0x62, 0x5f}}};
#pragma section

void ovLockCs(Sint32 *cs);
void ovUnlockCs(const Sint32 *cs);
Table *ovGetLibTbl(Sint32 *max);
Sint32 ovSearchLib(Lib *lib);
Sint32 ovSearchLibByUuid(UUID *id);

void ovLockCs(Sint32 *cs)
{
    *cs = get_imask();
    set_imask(15);
}

void ovUnlockCs(const Sint32 *cs)
{
    set_imask(*cs);
}

/* installs the default table if none is set */
Table *ovGetLibTbl(Sint32 *max)
{
    Table *t;

    t = TABLE;
    if (t == NULL)
        ovInit(DEFAULT_TABLE, DEFAULT_TABLE_MAX);
    t = TABLE;
    *max = TABLE_MAX;
    return t;
}

Sint32 ovSearchLib(Lib *lib)
{
    Sint32 max;
    Sint32 k;
    Table *t;

    t = ovGetLibTbl(&max);
    for (k = 0; k < t->count; k++) {
        if (lib == t->e[k].lib)
            return k;
    }
    return E_HANDLE;
}

Sint32 ovSearchLibByUuid(UUID *id)
{
    Sint32 max;
    Sint32 k;
    Table *t;
    Lib *lib;

    t = ovGetLibTbl(&max);
    for (k = 0; k < t->count; k++) {
        lib = t->e[k].lib;
        if (memcmp(id, &lib->lid, UUID_LEN) == 0)
            return k;
    }
    return E_ID;
}

void ovInit(void *tbl, Sint32 max)
{
    TABLE = tbl;
    TABLE_MAX = max;
}

void ovFinish(void)
{
}

Lib *ovLibOpen(UUID *id)
{
    Sint32 cs;
    Sint32 max;
    Sint32 k;
    Table *t;
    Lib *lib;

    ovLockCs(&cs);
    t = ovGetLibTbl(&max);
    k = ovSearchLibByUuid(id);
    if (k >= 0) {
        lib = t->e[k].lib;
        t->e[k].ref++;
    } else {
        lib = NULL;
    }
    ovUnlockCs(&cs);
    return lib;
}

void ovLibClose(UUID *id)
{
    Sint32 cs;
    Sint32 max;
    Sint32 k;
    Table *t;

    ovLockCs(&cs);
    t = ovGetLibTbl(&max);
    k = ovSearchLibByUuid(id);
    if (k >= 0)
        t->e[k].ref--;
    ovUnlockCs(&cs);
}

Sint32 ovLibEntryTbl(Lib *lib)
{
    Sint32 cs;
    Sint32 max;
    Sint32 k;
    Table *t;

    ovLockCs(&cs);
    t = ovGetLibTbl(&max);
    k = ovSearchLibByUuid(&lib->lid);
    if (k < 0) {
        k = t->count;
        t->e[k].lib = lib;
        t->e[k].ref = 0;
        t->count++;
    }
    ovUnlockCs(&cs);
    return E_OK;
}

Sint32 ovLibDeleteTbl(Lib *lib)
{
    Sint32 cs;
    Sint32 max;
    Sint32 k;
    Sint32 at;
    Sint32 rc;
    Table *t;

    ovLockCs(&cs);
    t = ovGetLibTbl(&max);
    at = ovSearchLib(lib);
    if (at >= 0) {
        t->count--;
        for (k = at; k < t->count; k++) {
            t->e[k].lib = t->e[k + 1].lib;
            t->e[k].ref = t->e[k + 1].ref;
        }
        t->e[k].lib = NULL;
        t->e[k].ref = 0;
        rc = E_OK;
    } else {
        rc = E_ID;
    }
    ovUnlockCs(&cs);
    return rc;
}

struct _ov_lif *ovLibGetLibIf(Lib *lib)
{
    return lib->lif;
}

void ovLibGetVersion(Lib *lib, Uint8 *ver, Uint8 *revi)
{
    *ver = lib->ver;
    *revi = lib->revi;
}

UUID *ovLibGetUuid(Lib *lib)
{
    return &lib->lid;
}

/* a module lists its libraries between the start and end marker records */
Sint32 ovMdlEntryTbl(Module *m)
{
    const char *first = ovg_mdl_start_lidstr;
    const char *last = ovg_mdl_end_lidstr;
    Lib *lib;
    Sint32 k;

    if (memcmp(&m->libs[0].lid, first, UUID_LEN) != 0)
        return E_FORMAT;
    for (k = 1;; k++) {
        lib = &m->libs[k];
        if (memcmp(&lib->lid, last, UUID_LEN) == 0)
            break;
        ovLibEntryTbl(lib);
    }
    return E_OK;
}

Sint32 ovMdlDeleteTbl(Module *m)
{
    const char *first = ovg_mdl_start_lidstr;
    const char *last = ovg_mdl_end_lidstr;
    Lib *lib;
    Sint32 k;

    if (memcmp(&m->libs[0].lid, first, UUID_LEN) != 0)
        return E_FORMAT;
    for (k = 1;; k++) {
        lib = &m->libs[k];
        if (memcmp(&lib->lid, last, UUID_LEN) == 0)
            break;
        ovLibDeleteTbl(lib);
    }
    return E_OK;
}

/* no return statement: the module's result is already in R0, the return register */
Sint32 ovMdlExec(Module *m)
{
    ((Sint32 (*)(Module *))((Uint32)m | UNCACHED))(m);
}
