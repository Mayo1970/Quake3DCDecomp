/* Kamui2 kmySetStrideWidth: sets the texture stride to v texels. The register counts in units of 32,
   so only bits 5 to 9 of v are used. */
typedef unsigned long KMDWORD;

#define TEXT_CONTROL 0xe4

int kmiWriteRegister(KMDWORD off, KMDWORD val);

int kmySetStrideWidth(int v)
{
    KMDWORD w;
    w = (v & 0x3e0) >> 5;
    kmiWriteRegister(TEXT_CONTROL, w);
    return 0;
}
