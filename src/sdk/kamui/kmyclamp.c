/* Kamui2 kmyclamp (0xcf244): writes the colour clamp maximum and minimum registers. */
typedef unsigned long KMDWORD;

int fn_8c0d9e50(KMDWORD off, KMDWORD val);

int kmySetColorClampMAX(KMDWORD color)
{
    fn_8c0d9e50(0xbc, color);
    return 0;
}

int kmySetColorClampMIN(KMDWORD color)
{
    fn_8c0d9e50(0xc0, color);
    return 0;
}
