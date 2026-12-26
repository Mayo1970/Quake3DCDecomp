/* Shinobi syStart: C start-up after strt1. _INIT fills the stack, initializes the
 * sections and overlay libs, then calls main. Two other functions run the ctor/dtor tables. */
typedef unsigned char Uint8;
typedef unsigned long Uint32;
typedef void (*Fn)(void);

#define NULL ((void *)0)
/* the stack is filled with "SEGA" */
#define STACK_LO ((Uint32 *)0x8c00c000)
#define STACK_HI ((Uint32 *)0x8c00f400)
#define FILL 0x41474553
#define SKIP ((Fn)(-1))

extern const char __0ShinobiVersion[];
extern void *_DSGLH_BGN;
extern Uint32 *_B_BGN, *_B_END;
extern Uint8 *_D_BGN, *_D_END, *_D_ROM;
extern Uint8 *_BSG_BGN, *_BSG_END;
extern Uint8 *_DSG_BGN, *_DSG_END, *_DSG_ROM;
extern Fn *_PRESG_BGN, *_PRESG_END;
extern Fn *_PRE_BGN, *_PRE_END;
extern Fn *_POSTSG_BGN, *_POSTSG_END;
extern Fn *_POST_BGN, *_POST_END;

extern void main(void);
long ovMdlEntryTbl(void *m);
long ovMdlDeleteTbl(void *m);
void _INITLIBH(void);
void _FINISHLIBH(void);
void _INITSCT(void);

#pragma section SG
const char *sygStartBuild = "\nsyStart Ver 1.17 Build:Aug 08 2000 12:33:20\n";
#pragma section

void _INIT(void)
{
    /* volatile keeps the compiler from dropping this unread variable's store */
    const char *volatile ver;
    Uint32 *w;

    ver = __0ShinobiVersion;
    for (w = STACK_LO; w < STACK_HI; w++)
        *w = FILL;
    _INITSCT();
    _INITLIBH();
    main();
    _FINISHLIBH();
}

void _INITLIBH(void)
{
    ovMdlEntryTbl(_DSGLH_BGN);
}

void _FINISHLIBH(void)
{
    ovMdlDeleteTbl(_DSGLH_BGN);
}

void _INITSCT(void)
{
    Uint32 *w;
    Uint8 *d;
    Uint8 *s;

    for (w = _B_BGN; w < _B_END; w++)
        *w = 0;
    for (d = _D_BGN, s = _D_ROM; d < _D_END; d++, s++)
        *d = *s;
    for (d = _BSG_BGN; d < _BSG_END; d++)
        *d = 0;
    for (d = _DSG_BGN, s = _DSG_ROM; d < _DSG_END; d++, s++)
        *d = *s;
}

void syStartGlobalConstructor(void)
{
    volatile Fn *e;

    for (e = _PRESG_BGN; e < _PRESG_END; e++) {
        if (*e != NULL && *e != SKIP)
            (*e)();
    }
    for (e = _PRE_BGN; e < _PRE_END; e++) {
        if (*e != NULL && *e != SKIP)
            (*e)();
    }
}

void syStartGlobalDestructor(void)
{
    volatile Fn *e;

    for (e = _POSTSG_BGN; e < _POSTSG_END; e++) {
        if (*e != NULL && *e != SKIP)
            (*e)();
    }
    for (e = _POST_BGN; e < _POST_END; e++) {
        if (*e != NULL && *e != SKIP)
            (*e)();
    }
}
