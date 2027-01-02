/* Kamui2 (0xcf1b4): sets the punch-through alpha reference to the low byte of v. */
typedef unsigned long KMDWORD;

#define PT_ALPHA_REF 0x11c

int kmiWriteRegister(KMDWORD off, KMDWORD val);

int kmySetPunchThroughThreshold(KMDWORD v)
{
    kmiWriteRegister(PT_ALPHA_REF, v & 0xff);
    return 0;
}
