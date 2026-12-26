/* CRI ADX: nested critical section over the interrupt mask. */
typedef long Sint32;

Sint32 adxcrs_lvl = 0;
Sint32 adxcrs_msk = 0;

void ADXCRS_Init(void)
{
    adxcrs_lvl = 0;
}

void ADXCRS_Lock(void)
{
    if (adxcrs_lvl == 0) {
        Sint32 mask = _builtin_get_imask();

        _builtin_set_imask(15);
        adxcrs_msk = mask;
    }
    adxcrs_lvl++;
}

void ADXCRS_Unlock(void)
{
    adxcrs_lvl--;
    if (adxcrs_lvl == 0) {
        _builtin_set_imask(adxcrs_msk);
    }
}
