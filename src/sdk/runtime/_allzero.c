/* Hitachi SH C runtime (sh4nlfzn): tests whether n bytes are all zero. */

int _allzero(char *p, int n)
{
    int i;

    for (i = 0; i < n; i++, p++) {
        if (*p != 0)
            return 0;
    }
    return 1;
}
