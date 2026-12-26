/* modem.lib RamDownl.obj: loads code modules from the DSP database into the data pump's RAM. */
#ifdef __GNUC__
/* Host build only: the layout needs char bit-fields. */
#pragma GCC diagnostic ignored "-Wpedantic"
#endif
/* the pump's registers: one byte in each longword */
typedef union {
    unsigned char v;
    unsigned char pad[4];
} Reg;

typedef union {
    unsigned char v;
    struct {
        unsigned char : 6;
        unsigned char txRoom : 1;
        unsigned char : 1;
    } bit;
    unsigned char pad[4];
} StatusReg;

typedef struct {
    Reg r00[13];
    StatusReg r0d;
    Reg r0e[2];
    Reg txData;
    Reg r11[3];
    Reg abcode;
    Reg r15;
    Reg low, high;
    Reg r18[3];
    Reg echo;
} Pump;

typedef struct {
    unsigned char : 2;
    unsigned char loadV90 : 1;
    unsigned char : 1;
    unsigned char loadV34 : 1;
    unsigned char : 3;
} K56Flags;

typedef struct {
    unsigned short id;
    unsigned short tag;
    unsigned char checksum;
    unsigned char pad[3];
    unsigned long address;
    unsigned long end;
    unsigned long size;
    unsigned long offset;
} RamModule;

#define CONTROLLER_MODULES 7
#define SIGNAL_PROCESSOR_MODULES 6

/* the controller's modules come first, then the signal processor's */
typedef struct {
    RamModule modules[CONTROLLER_MODULES + SIGNAL_PROCESSOR_MODULES];
    unsigned char bytes[28276];
} RamDatabase;

extern volatile Pump *rcdpi;
extern K56Flags k56flags;
extern unsigned char MaxV90ReceiveSpeed;
extern unsigned char MaxV34ReceiveSpeed;
extern unsigned char MaxV34TransmitSpeed;

void *_DspDbInitDataBase__Fv(void);
void _DspDbRelease__Fv(void);
void _data_pump_error__Fv(unsigned long code);
void _write_dp_ram__FUsT1Uc(unsigned short address, unsigned short value, unsigned char size);
void _setup_timer__FPUlUl(unsigned long *when, unsigned long ticks);
char _timer_expired__FUl(unsigned long when);

char _RamDownload__FUcT1cT1T3(unsigned char bank, unsigned char id, char wait, unsigned char custom, char request);
static char LoadV90(void);

unsigned char K56SavedConf;
unsigned char K56SavedOrg;
unsigned char K56SavedEarc;
unsigned char K56SavedArc;
unsigned char K56SavedData;
unsigned char K56SavedAutomode;
unsigned char K56SavedTxSpeed;
static RamDatabase *database;

#define CLOSE() (_DspDbRelease__Fv(), database = 0)

char _InitialDownloadRamModule__Fv(void)
{
    database = _DspDbInitDataBase__Fv();
    if (!database) {
        _data_pump_error__Fv(20240);
        return 0;
    }
#define LOAD(bank, id, wait) \
    if (!_RamDownload__FUcT1cT1T3(bank, id, wait, 0, 1)) { \
        CLOSE(); \
        return 0; \
    }
    LOAD(1, 0xeb, 0)
    LOAD(1, 0xee, 0)
    LOAD(1, 0xec, 0)
    LOAD(1, 0x41, 0)
    LOAD(1, 0xea, 0)
    LOAD(0, 0xf2, 0)
    LOAD(0, 0xfd, 0)
    LOAD(0, 0xf7, 0)
    LOAD(0, 0xf8, 0)
    LOAD(0, 0x01, 1)
    LOAD(0, 0xf0, 1)
#undef LOAD
    CLOSE();
    return 1;
}

/* after V.8 the pump asks for module 0x43: 0 nothing to load or not asked yet, 1 loaded, 2 failed. An attempt
   clears its load flag, so a failure isn't retried. */
int _PostV8DownloadRamModule__Fv(void)
{
    if (k56flags.loadV90 && rcdpi->abcode.v == 0x43) {
        k56flags.loadV90 = 0;
        if (!LoadV90()) {
            return 2;
        } else {
            _write_dp_ram__FUsT1Uc(0x604, MaxV90ReceiveSpeed, 1);
            return 1;
        }
    } else if (k56flags.loadV34 && rcdpi->abcode.v == 0x43) {
        k56flags.loadV34 = 0;
        database = _DspDbInitDataBase__Fv();
        if (!database) {
            _data_pump_error__Fv(20260);
            return 2;
        }
        if (!_RamDownload__FUcT1cT1T3(1, 0x43, 1, 0, 0)) {
            CLOSE();
            return 2;
        } else {
            CLOSE();
            _write_dp_ram__FUsT1Uc(0x604, MaxV34ReceiveSpeed, 1);
            _write_dp_ram__FUsT1Uc(0x605, MaxV34TransmitSpeed, 1);
            return 1;
        }
    }
    return 0;
}

static char LoadV90(void)
{
    unsigned long limit;

    database = _DspDbInitDataBase__Fv();
    if (!database) {
        _data_pump_error__Fv(20300);
        return 0;
    }
    if (!_RamDownload__FUcT1cT1T3(1, 0x43, 1, 0, 0)) {
        CLOSE();
        return 0;
    }
    _setup_timer__FPUlUl(&limit, 50);
    while (rcdpi->abcode.v != 0x4a) {
        /* on a timeout the SDK returns without closing the database */
        if (_timer_expired__FUl(limit)) {
            _data_pump_error__Fv(20120);
            return 0;
        }
    }
    if (!_RamDownload__FUcT1cT1T3(1, 0x4a, 1, 0, 0)) {
        CLOSE();
        return 0;
    }
    CLOSE();
    return 1;
}

/* Returns 1 when module id is loaded. bank: 1 controller, 0 signal processor. request: ask the pump first, else
   it must already ask for id. custom must be 0; wait has no effect. */
char _RamDownload__FUcT1cT1T3(unsigned char bank, unsigned char id, char wait, unsigned char custom, char request)
{
    unsigned char opened = 0;
    char ok;
    unsigned short count;
    unsigned short i;
    unsigned long sent;
    unsigned long limit;
    RamModule *table;
    RamModule *m;
    unsigned short address;
    unsigned char ask;

    if (!database) {
        opened = 1;
        database = _DspDbInitDataBase__Fv();
        if (!database) {
            _data_pump_error__Fv(20240);
            return 0;
        }
    }
    ok = 1;
    /* with custom set, table and count stay unset; no caller does that */
    if (bank == 1) {
        ask = 0x4f;
        if (!custom) {
            count = CONTROLLER_MODULES;
            table = &database->modules[0];
        }
    } else {
        ask = 0x5f;
        if (!custom) {
            count = SIGNAL_PROCESSOR_MODULES;
            table = &database->modules[CONTROLLER_MODULES];
        }
    }
    for (i = 0; i < count; i++) {
        if (id == table[i].id) {
            m = &table[i];
            break;
        }
    }
    if (i == count) {
        if (opened == 1) {
            CLOSE();
            opened = 0;
        }
        _data_pump_error__Fv(20140);
        ok = 0;
    } else {
        if (request) {
            rcdpi->abcode.v = ask;
            _setup_timer__FPUlUl(&limit, 50);
            while (ask != rcdpi->echo.v) {
                if (_timer_expired__FUl(limit)) {
                    if (opened == 1)
                        CLOSE();
                    _data_pump_error__Fv(20160);
                    return 0;
                }
            }
        } else {
            _setup_timer__FPUlUl(&limit, 2);
            while (!_timer_expired__FUl(limit)) {
            }
            if (rcdpi->abcode.v != id) {
                if (opened == 1)
                    CLOSE();
                _data_pump_error__Fv(20180);
                return 0;
            }
        }
        address = m->address;
        rcdpi->low.v = address;
        rcdpi->high.v = address >> 8;
        for (sent = 0; sent < m->size;) {
            if (rcdpi->r0d.bit.txRoom) {
                rcdpi->txData.v = database->bytes[m->offset + sent];
                sent++;
            }
        }
        _setup_timer__FPUlUl(&limit, 2);
        while (!_timer_expired__FUl(limit)) {
        }
        if (wait)
            rcdpi->abcode.v = 0;
        else
            rcdpi->abcode.v = 0;
        _setup_timer__FPUlUl(&limit, 50);
        while (rcdpi->high.v != 0xff) {
        }
        if (_timer_expired__FUl(limit)) {
            if (opened == 1)
                CLOSE();
            _data_pump_error__Fv(20200);
            return 0;
        }
        if (rcdpi->low.v != m->checksum) {
            _data_pump_error__Fv(20220);
            ok = 0;
        }
    }
    if (opened == 1)
        CLOSE();
    return ok;
}

/* C++ start-up code for the database pointer; syStart runs it through the pointer at the end of this file. */
void _init_RamDownl_cc_f(void)
{
    database = 0;
}

#pragma section SG_INIT_
void (*__init_RamDownlcc)(void) = _init_RamDownl_cc_f;
#pragma section
