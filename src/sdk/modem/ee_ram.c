/* modem.lib ee_ram.obj: the modem's EEPROM image is a RAM buffer. */
unsigned char RamTable[512];

void _eeprom_write_data__FUcUs(unsigned char value, unsigned short at)
{
    RamTable[at] = value;
}

void _eeprom_read_data__FUsT1PUc(unsigned short at, unsigned short len, unsigned char *out)
{
    unsigned short n = 0;
    unsigned char *p = &RamTable[at];

    if (len > 0) {
        do {
            *out = *p;
            p++;
            out++;
            n++;
        } while (n < len);
    }
}

int _eeprom_save_complete__Fv(void)
{
    return 1;
}
