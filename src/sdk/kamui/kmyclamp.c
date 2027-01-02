/* Kamui2 kmyclamp (0xcf244): writes the colour clamp maximum and minimum registers. */
typedef unsigned long KMDWORD;

int kmiWriteRegister(KMDWORD off, KMDWORD val);

int kmySetColorClampMAX(KMDWORD color)
{
    kmiWriteRegister(0xbc, color);
    return 0;
}

int kmySetColorClampMIN(KMDWORD color)
{
    kmiWriteRegister(0xc0, color);
    return 0;
}
