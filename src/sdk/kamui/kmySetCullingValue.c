/* Kamui2 kmySetCullingValue (0xcf190): writes |value| to the culling register as raw float bits. */
typedef unsigned long KMDWORD;

#define CULLING_REG 0x78

int fn_8c0d9e50(KMDWORD off, KMDWORD val);

int kmySetCullingValue(float value)
{
    fn_8c0d9e50(CULLING_REG, *(KMDWORD *)&value & 0x7fffffff);
    return 0;
}
