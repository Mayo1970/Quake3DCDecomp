/* Shinobi syBrd: broadcast standard from the boot ROM ID, and the display mode. */
typedef signed char Sint8;
typedef long Sint32;

typedef enum { CABLE_VGA = 0, CABLE_RGB = 2, CABLE_VBS = 3 } SYE_CBL_CABLE;
typedef enum { BRD_NTSC = 0, BRD_PAL = 1, BRD_PALM = 2, BRD_PALN = 3 } SYE_CBL_BROADCAST;
typedef enum { OUT_NTSC = 0, OUT_VGA = 1, OUT_PAL = 2 } SYE_CBL;

/* index into the ID */
#define ID_BROADCAST 12

Sint32 kbCfgIni(Sint32 which);
void *kbCfgGetId(void);
SYE_CBL_CABLE syCblCheckCable(void);

SYE_CBL_BROADCAST syCblCheckBroadcast(void)
{
    Sint8 *id;
    SYE_CBL_BROADCAST std;

    kbCfgIni(0);
    id = (Sint8 *)kbCfgGetId();
    switch (id[ID_BROADCAST]) {
    case '1':
        std = BRD_PAL;
        break;
    case '2':
        std = BRD_PALM;
        break;
    case '3':
        std = BRD_PALN;
        break;
    case '0':
    default:
        std = BRD_NTSC;
        break;
    }
    return std;
}

SYE_CBL syCblCheck(void)
{
    SYE_CBL_CABLE cable;
    SYE_CBL_BROADCAST std;

    cable = syCblCheckCable();
    std = syCblCheckBroadcast();
    if (cable == CABLE_VGA)
        return OUT_VGA;
    switch (std) {
    case BRD_PAL:
    case BRD_PALN:
        return OUT_PAL;
    case BRD_PALM:
    case BRD_NTSC:
    default:
        return OUT_NTSC;
    }
}
