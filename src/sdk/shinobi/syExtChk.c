/* Shinobi syExtChk 2.02: finds the modem and the G2 expansion devices at start-up. */
typedef unsigned char Uint8;
typedef long Sint32;
typedef unsigned long Uint32;
typedef enum { W8 = 1, W16 = 2, W32 = 4 } Width;
typedef enum { FIX, ADD, SUB } AdrMode;

#define set_imask(m) _builtin_set_imask(m)
#define get_imask() _builtin_get_imask()
#define DEV_REGS(n) (0xa1000000U + ((n) * 0x400U))
#define G2_ERR_STAT (*(Uint32 *)0xa05f6908)
#define G2_ERR_BUS 0x08000000U
/* "GAPS": the ID word of a GAPS bridge device */
#define GAPS_ID 0x53504147U

Sint32 syG2Read(void *g2, void *buf, Width w, Sint32 n, AdrMode src, AdrMode dst);
Sint32 syG2Write(void *buf, void *g2, Width w, Sint32 n, AdrMode src, AdrMode dst);

const char *sygExtChkBuild = "\nsyExtChk Ver 2.02 Build:Sep 29 2000 10:25:37\n";
static Sint32 ready = 0;
static Sint32 speed = -2;
static Sint32 country = -2;
static Sint32 modem = 0;
static Sint32 zip = 0;
static Sint32 usb = 0;
static Sint32 lan = 0;

static void clear_errors(void);
static Sint32 find_gaps(Uint32 base);
static Sint32 mask_interrupt(Uint32 base);
static Sint32 write_word18(Uint32 base);

Sint32 syExtChkInit(void)
{
    Uint8 info;
    Uint8 type;
    Uint8 spd;
    Uint8 cty;
    Sint32 st;

    if (ready) {
        return -1;
    }
    clear_errors();
    st = syG2Read((void *)0xa0600004, &type, W8, 1, FIX, FIX);
    if (st != 0) {
        return -1;
    }
    st = syG2Read((void *)0xa0600000, &info, W8, 1, FIX, FIX);
    if (st != 0) {
        return -1;
    }
    if (type == 0x10) {
        modem = -1;
        spd = info & 0xc0;
        if (spd == 0) {
            speed = 1;
        } else if (spd == 0x40) {
            speed = 2;
        } else {
            speed = -1;
        }
        cty = info & 0x0f;
        if (cty == 0) {
            country = 1;
        } else if (cty == 2) {
            country = 2;
        } else if (cty == 6) {
            country = 3;
        } else if (cty == 13) {
            country = 4;
        } else {
            country = -1;
        }
    }
    if (find_gaps(DEV_REGS(1)) == 1) {
        mask_interrupt(DEV_REGS(1));
        write_word18(DEV_REGS(1));
        zip = -1;
    }
    if (find_gaps(DEV_REGS(2)) == 1) {
        mask_interrupt(DEV_REGS(2));
        write_word18(DEV_REGS(2));
        usb = -1;
    }
    if (find_gaps(DEV_REGS(5)) == 1) {
        mask_interrupt(DEV_REGS(5));
        write_word18(DEV_REGS(5));
        lan = -1;
    }
    clear_errors();
    ready = -1;
    return 0;
}

Sint32 syExtChkExit(void)
{
    if (ready != -1) {
        return -1;
    }
    if (zip == -1) {
        mask_interrupt(DEV_REGS(1));
        write_word18(DEV_REGS(1));
    }
    if (usb == -1) {
        mask_interrupt(DEV_REGS(2));
        write_word18(DEV_REGS(2));
    }
    if (lan == -1) {
        mask_interrupt(DEV_REGS(5));
        write_word18(DEV_REGS(5));
    }
    clear_errors();
    ready = 0;
    speed = -2;
    country = -2;
    modem = 0;
    zip = 0;
    usb = 0;
    lan = 0;
    return 0;
}

Sint32 syExtChkConnect(Uint32 type)
{
    if (ready != -1) {
        return -2;
    }
    if (type == 1) {
        if (modem == -1) {
            return 0;
        }
        return -1;
    }
    if (type == 2) {
        if (zip == -1) {
            return 0;
        }
        return -1;
    }
    if (type == 3) {
        if (usb == -1) {
            return 0;
        }
        return -1;
    }
    if (type == 4) {
        if (lan == -1) {
            return 0;
        }
        return -1;
    }
    return -2;
}

Sint32 syExtChkModemCountry(void)
{
    return country;
}

Sint32 syExtChkModemSpeed(void)
{
    return speed;
}

static void clear_errors(void)
{
    Sint32 m;
    Uint32 st;

    m = get_imask();
    set_imask(15);
    st = G2_ERR_STAT;
    G2_ERR_STAT = st | G2_ERR_BUS;
    set_imask(m);
}

static Sint32 find_gaps(Uint32 base)
{
    Uint32 id = 0;
    Sint32 m;
    Uint32 err;
    Sint32 st;
    void *p;

    clear_errors();
    p = (void *)base;
    st = syG2Read(p, &id, W32, 1, ADD, ADD);
    if (st == 0) {
        m = get_imask();
        set_imask(15);
        err = G2_ERR_STAT;
        set_imask(m);
        if (err & G2_ERR_BUS) {
            clear_errors();
            return 0;
        }
        if (id == GAPS_ID) {
            return 1;
        }
    }
    return 0;
}

static Sint32 mask_interrupt(Uint32 base)
{
    Uint32 v = 0;
    Sint32 m;
    Sint32 st;

    m = get_imask();
    set_imask(15);
    st = syG2Write(&v, (void *)(base + 0x14), W32, 1, ADD, ADD);
    set_imask(m);
    if (st != 0) {
        return 0;
    }
    return 1;
}

static Sint32 write_word18(Uint32 base)
{
    Uint32 v = ((base & 0xff00U) << 8) | 0x5a00a500U;
    Sint32 m;
    Sint32 st;

    m = get_imask();
    set_imask(15);
    st = syG2Write(&v, (void *)(base + 0x18), W32, 1, ADD, ADD);
    set_imask(m);
    if (st != 0) {
        return 0;
    }
    return 1;
}
