/* modem.lib cmi.obj: CommonMemoryInformation, the serial port state shared by host and modem (C++ in the SDK). */
#ifdef __GNUC__
/* Host build only: the layout needs char bit-fields. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
typedef struct {
    unsigned char rxFlag, txFlag;
    unsigned short rxCount, txCount;
    unsigned char rxIndex, txIndex;
} Buffer_Descriptor_Pointer;

typedef struct {
    unsigned char ch, flags;
    unsigned char *pch, *pflags;
} cchar_t;

typedef struct {
    union {
        unsigned char value;
        struct {
            unsigned char : 6;
            unsigned char command : 1;
            unsigned char : 1;
        } bits;
    } u;
    unsigned char *pvalue;
} reg_t;

typedef struct {
    unsigned short state;
    unsigned char a, b;
    void *mem;
    int pad;
    cchar_t cchar[3];
    reg_t mode;
    reg_t mdMask;
    unsigned char lcr, ccharOn;
    Buffer_Descriptor_Pointer desc;
    Buffer_Descriptor_Pointer *bd;
    reg_t status;
    unsigned char flushOut, flushIn;
} CommonMemoryInformation;

void _Init_BD__25Buffer_Descriptor_PointerFv(Buffer_Descriptor_Pointer *bd);
void __com_memory_interrupt__Fv(void);

/* the SDK's inline member constructors; SHC schedules the stores differently if the caller writes them out */
#pragma inline(cchar_ct, reg_ct, reg_clear_ct)
static cchar_t *cchar_ct(cchar_t *c)
{
    c->pch = &c->ch;
    c->pflags = c->pch;
    c->pflags++;
    return c;
}

static void reg_ct(reg_t *r)
{
    r->pvalue = &r->u.value;
}

static reg_t *reg_clear_ct(reg_t *r)
{
    r->pvalue = &r->u.value;
    *r->pvalue = 0;
    return r;
}

CommonMemoryInformation *___ct__23CommonMemoryInformationFv(CommonMemoryInformation *cmi)
{
    cchar_ct(&cmi->cchar[0]);
    cchar_ct(&cmi->cchar[1]);
    cchar_ct(&cmi->cchar[2]);
    reg_clear_ct(&cmi->mode);
    reg_clear_ct(&cmi->mdMask);
    _Init_BD__25Buffer_Descriptor_PointerFv(&cmi->desc);
    reg_ct(&cmi->status);
    cmi->bd = &cmi->desc;
    cmi->state = 0;
    cmi->a = 0;
    cmi->b = 0;
    cmi->mem = 0;
    *cmi->mode.pvalue = 0;
    cmi->ccharOn = 0;
    cmi->mode.u.bits.command = 1;
    cmi->lcr = 0;
    cmi->flushOut = 0;
    cmi->flushIn = 0;
    return cmi;
}

void ___dt__23CommonMemoryInformationFv(CommonMemoryInformation *cmi)
{
    (void)cmi;
}

int _SendIntToDevice__23CommonMemoryInformationFv(CommonMemoryInformation *cmi)
{
    (void)cmi;
    __com_memory_interrupt__Fv();
    return 1;
}

void _Init_BD__25Buffer_Descriptor_PointerFv(Buffer_Descriptor_Pointer *bd)
{
    bd->rxCount = 0;
    bd->txCount = 0;
    bd->rxIndex = 0;
    bd->txIndex = 0;
    bd->rxFlag = 0;
    bd->txFlag = 0;
}

void _Init_Tx_BD__25Buffer_Descriptor_PointerFv(Buffer_Descriptor_Pointer *bd)
{
    bd->txCount = 0;
    bd->txIndex = 0;
    bd->txFlag = 0;
}
