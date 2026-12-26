/* Shinobi syDds: sets the app root record that GDFS reads at boot, and exits to the boot ROM. */
typedef unsigned char Uint8;
typedef unsigned long Uint32;
typedef signed char Sint8;
typedef long Sint32;

/* boot ROM system call vector and its function numbers */
#define ROM_SYSCALL (*(void (**)(Sint32))0x8c0000e0)
#define ROM_EXIT 1
#define ROM_MENU 3
#define ROOT_NAME ((Sint8 *)0x8c0080f0)
#define ROOT_MODE (*(Sint8 *)0x8c0080fc)
#define ROOT_TRACK (*(Sint8 *)0x8c0080fd)
#define ROOT_RETURN (*(char **)0x8c000064)
#define ROOT_AREA ((char *)0x8c008000)
#define NAME_BYTES 12
#define FIRST_TRACK 4
#define LAST_TRACK 99

const char *const sygDdsBuild = "\nsyDds Ver 1.00 Build:Mar 19 1999 10:45:01\n";

Sint32 syDdsSetAppDir(const Sint8 *dir)
{
    const Sint8 *src = dir;
    Sint8 *dst = ROOT_NAME;
    volatile Sint32 i;

    for (i = 0; i < NAME_BYTES; i++) {
        *dst = *src;
        if (*src == 0) {
            break;
        }
        dst++;
        src++;
    }
    if (i >= NAME_BYTES) {
        return -1;
    }
    for (; i < NAME_BYTES; i++) {
        *dst = ' ';
        dst++;
    }
    ROOT_MODE = 1;
    return 0;
}

Sint32 syDdsSetAppTno(Sint8 track)
{
    if (track > LAST_TRACK || track < FIRST_TRACK) {
        return -1;
    }
    ROOT_TRACK = track;
    return 0;
}

void syDdsExit(void)
{
    Sint8 mode = ROOT_MODE;

    if (mode == ' ' || mode == 0) {
        ROM_SYSCALL(ROM_EXIT);
    } else {
        ROOT_RETURN = ROOT_AREA;
        ROM_SYSCALL(ROM_MENU);
    }
}
