/* modem.lib dspdb.obj, C++ in the SDK: gives access to the data pump code database that the game supplies. */
typedef struct {
    void *(*openDspDb)(void);
    void *reserved;
    void (*closeDspDb)(void *db);
} OptApi;

static char ramHeader[] = "(c) Rockwell:23-Jul-1998:L8570A:CTL:4729 ";
unsigned short RamFlexPcmVersion = 0x4729;
unsigned short V90CtlRamModuleTableSize = 7;
unsigned short V90SpxRamModuleTableSize = 6;
OptApi *DspApiPtr;
static void *handle;

void *_DspDbInitDataBase__Fv(void)
{
    if (handle == 0) {
        handle = DspApiPtr->openDspDb();
        return handle;
    }
    return 0;
}

void _DspDbRelease__Fv(void)
{
    DspApiPtr->closeDspDb(handle);
    handle = 0;
}

unsigned short _DspDbGetRamFlexPcmVersion__Fv(void)
{
    return RamFlexPcmVersion;
}

char *_DspDbGetdpRamHeaderInfo__Fv(void)
{
    return ramHeader;
}

void _DspDbSetApi__FP22SegaOptionalInterface(OptApi *api)
{
    DspApiPtr = api;
}

/* A C++ static constructor; syStart runs it through the pointer at the end of this file. */
void _init_dspdb_cc_f__Fv(void)
{
    handle = 0;
}

#pragma section SG_INIT_
void (*__init_dspdbcc)(void) = _init_dspdb_cc_f__Fv;
#pragma section
