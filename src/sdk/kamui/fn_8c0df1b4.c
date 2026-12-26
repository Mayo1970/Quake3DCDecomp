/* Kamui2 (0xcf1b4): sets the punch-through alpha reference to the low byte of v. */
typedef unsigned long KMDWORD;

#define PT_ALPHA_REF 0x11c

int fn_8c0d9e50(KMDWORD off, KMDWORD val);

int fn_8c0df1b4(KMDWORD v)
{
    fn_8c0d9e50(PT_ALPHA_REF, v & 0xff);
    return 0;
}
