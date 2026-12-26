/* Kamui2 (0xbb5ec): four stubs that return 120, then a DMA status check through fn_8c0da6a8 and kmyQueryFinishDMA. */
int fn_8c0da6a8(void);
int kmyQueryFinishDMA(int n);

int fn_8c0cb5ec(void)
{
    return 120;
}

int fn_8c0cb5f0(void)
{
    return 120;
}

int fn_8c0cb5f4(void)
{
    return 120;
}

int fn_8c0cb5f8(void)
{
    return 120;
}

int fn_8c0cb5fc(void)
{
    int r;

    if (kmyQueryFinishDMA(fn_8c0da6a8()) == 0x101) {
        r = 0;
    } else {
        r = 120;
    }
    return r;
}
