/* Shinobi syCbl: the video cable type from the A/V connector pins. */
typedef unsigned short Uint16;
typedef unsigned long Uint32;

typedef enum { CABLE_VGA = 0, CABLE_RGB = 2, CABLE_VBS = 3 } SYE_CBL_CABLE;

/* PDTRA, port A data; bits 8 and 9 are the cable pins */
#define PDTRA (*(Uint16 *)0xff800030)
#define CABLE_BITS 0x300

const char *const sygCblBuild = "\nsyCbl Ver 1.10 Build:Sep 29 2000 10:23:59\n";

Uint32 syCblCheckCableType(void);

SYE_CBL_CABLE syCblCheckCable(void)
{
    SYE_CBL_CABLE type;

    type = (SYE_CBL_CABLE)((syCblCheckCableType() >> 8) & 3);
    return type;
}

Uint32 syCblCheckCableType(void)
{
    Uint16 bits;

    bits = PDTRA;
    return bits & CABLE_BITS;
}
