/* Hitachi SH C runtime (sh4nlfzn): tests whether n bytes are all zero. The member name is unknown. */

int fn_8c0e0fa0(char *p, int n)
{
    int i;

    for (i = 0; i < n; i++, p++) {
        if (*p != 0)
            return 0;
    }
    return 1;
}
