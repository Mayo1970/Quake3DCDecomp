/* Shinobi syBt: the disc check, and the exit to the boot ROM or the app root. */
typedef unsigned char Uint8;
typedef unsigned long Uint32;
typedef long Sint32;

/* boot ROM system call vector and its function numbers */
#define ROM_SYSCALL (*(Sint32 (**)(Sint32))0x8c0000e0)
#define ROM_EXIT 1
#define ROM_DISC 2
#define ROM_MENU 3
/* mode and flag bytes of the app root record */
#define ROOT_MODE (*(Uint8 *)0x8c0080fc)
#define ROOT_FLAG (*(Uint8 *)0x8c0080fe)
#define ROOT_RETURN (*(char **)0x8c000064)
#define ROOT_AREA ((char *)0x8c008000)
#define ROOT_ENTRY ((void (*)(void))0x8c008300)
#define PVR_PT_ALPHA_REF (*(Uint32 *)0xa05f811c)

const char *const sygBtBuild = "\nsyBt Ver 1.07 Build:Sep 29 2000 10:23:54\n";

void syCachePurgeAll(void);

void syBtExit(void)
{
    PVR_PT_ALPHA_REF = 0xff;
    if (ROOT_MODE == 1) {
        if (ROOT_FLAG == 1) {
            ROOT_ENTRY();
        } else {
            ROOT_RETURN = ROOT_AREA;
            ROM_SYSCALL(ROM_MENU);
        }
    } else {
        ROM_SYSCALL(ROM_EXIT);
    }
}

Sint32 syBtCheckDisc(void)
{
    syCachePurgeAll();
    return ROM_SYSCALL(ROM_DISC);
}
