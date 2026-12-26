/* Kamui2 (0xa8838): calls fn_8c0c8b1c; the result local stops the tail call. */
int fn_8c0c8b1c(void);

int fn_8c0b8838(void)
{
    int r;

    r = fn_8c0c8b1c();
    return r;
}
