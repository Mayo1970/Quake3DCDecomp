/* mwSfd: the call that prepares the threads before the system starts. */
#define STACK_WORDS 0x800

typedef long Sint32;

void mwMngPreInit(void);

Sint32 mwsfdg_intStack[STACK_WORDS];

void mwPlyPreInitSofdec(void)
{
    mwMngPreInit();
}
