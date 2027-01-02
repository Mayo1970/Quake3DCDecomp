/* Shinobi syInt: polled serial port I/O for the exception dump, over SCIF or SCI. */
typedef unsigned char Uint8;
typedef unsigned short Uint16;
typedef unsigned long Uint32;
typedef long Sint32;

/* SH-4 serial registers */
#define SCI(at) (*(volatile Uint8 *)(sci + (at)))
#define SCIF(at) (*(volatile Uint16 *)(scif + (at)))
#define SCIF8(at) (*(volatile Uint8 *)(scif + (at)))
#define SMR 0
#define BRR 4
#define SCR 8
#define TDR 12
#define SSR 16
#define RDR 20
#define SCI_SPTR 28
#define SCIF_FCR 24
#define SCIF_FDR 28
#define SCIF_SPTR 32
#define SCIF_LSR 36
#define STBCR (*(volatile Uint8 *)0xffc00004)

static Uint32 sci;
static Uint32 scif;
static Sint32 port;

/* sci is 0 until a call picks SCI, so until then the test reads address 28, not SCI's port register; as in the
   original */
Sint32 syIntAdrChk_init(void)
{
    volatile Sint32 i;

    STBCR &= ~1;
    i = STBCR;
    for (i = 0; i < 0x50000; i++)
        ;
    if (SCI(SCI_SPTR) & 4)
        port = 0;
    else
        port = 1;
    switch (port) {
    case 0: {
        volatile Sint32 n;

        scif = 0xffe80000;
        SCIF(SCR) = 0;
        SCIF(SCIF_FCR) = 6;
        SCIF(SCR) = 0;
        SCIF(SMR) = 0;
        SCIF8(BRR) = 40;
        for (n = 0; n < 0x80000; n++)
            ;
        SCIF(SCIF_FCR) = 0x308;
        SCIF(SCR) = 0x30;
        break;
    }
    case 1:
    default: {
        volatile Sint32 n;

        sci = 0xffe00000;
        SCI(SCR) = 0;
        SCI(SCR) = 0;
        SCI(SMR) = 0;
        SCI(BRR) = 40;
        for (n = 0; n < 0x80000; n++)
            ;
        SCI(SCR) = 0x30;
        break;
    }
    }
    return port;
}

void syIntAdrChk_putchar(const char c)
{
    switch (port) {
    case 0:
        while ((SCIF(SSR) & 0x20) != 0x20)
            ;
        SCIF8(TDR) = c;
        SCIF(SSR) &= ~0x20;
        SCIF(SSR) &= ~0x40;
        while ((SCIF(SSR) & 0x40) != 0x40)
            ;
        break;
    case 1:
        while ((SCI(SSR) & 0x80) != 0x80)
            ;
        SCI(TDR) = c;
        SCI(SSR) &= ~0x80;
        while ((SCI(SSR) & 4) != 4)
            ;
        break;
    }
}

char syIntAdrChk_getchar(void)
{
    char c;

    switch (port) {
    case 0:
        while (!(SCIF(SCIF_FDR) & 0xff))
            ;
        c = SCIF8(RDR);
        break;
    case 1:
        if ((SCI(SCI_SPTR) & 4) == 4)
            c = '\r';
        break;
    }
    return c;
}

void syIntAdrChk_finish(void)
{
    switch (port) {
    case 0:
        SCIF(SCR) = 0;
        SCIF(SCIF_FCR) = 6;
        SCIF(SMR) = 0;
        SCIF8(BRR) = 0xff;
        SCIF(SCR) = 0;
        SCIF(SSR) = 0;
        SCIF(SCIF_FCR) = 0;
        SCIF(SCIF_SPTR) = 0;
        SCIF(SCIF_LSR) = 0;
        break;
    case 1:
        break;
    }
    STBCR |= 1;
}

void syIntAdrChk_prints(const char *s)
{
    while (*s)
        syIntAdrChk_putchar(*s++);
}

void syIntAdrChk_printh(Uint32 v)
{
    Sint32 i;
    Uint8 d;

    for (i = 28; i >= 0; i -= 4) {
        d = (v >> i) & 15;
        if (d >= 10)
            d += 'A' - 10;
        else
            d += '0';
        syIntAdrChk_putchar(d);
    }
}
