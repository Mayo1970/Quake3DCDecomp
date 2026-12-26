/* Kamui2 fn_8c0df1d4: sets the texture stride to v texels. The register counts in units of 32,
   so only bits 5 to 9 of v are used. */
typedef unsigned long KMDWORD;

#define TEXT_CONTROL 0xe4

int fn_8c0d9e50(KMDWORD off, KMDWORD val);

int fn_8c0df1d4(int v)
{
    KMDWORD w;
    w = (v & 0x3e0) >> 5;
    fn_8c0d9e50(TEXT_CONTROL, w);
    return 0;
}
