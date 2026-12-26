/* Kamui2 kmyGeneratePassInfo (0xca334, 52 bytes, speed): packs five 2-bit pass fields into one word and sets bit 20. */
typedef unsigned long KMDWORD;

int kmyGeneratePassInfo(KMDWORD *p, KMDWORD a, KMDWORD b, KMDWORD c, KMDWORD d, KMDWORD e)
{
    KMDWORD k;
    KMDWORD v;

    v = (a & 3) | ((b & 3) << 4) | ((c & 3) << 8) | ((d & 3) << 12) | ((e & 3) << 16);
    k = 0x100000;
    *p = k | v;
    return 0;
}
