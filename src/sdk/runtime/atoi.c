/* Hitachi SH C runtime (sh4nlfzn) atoi. fn_8c0c76f0 is strtol. */

long fn_8c0c76f0(const char *s, char **end, int base);

int atoi(const char *s)
{
    return fn_8c0c76f0(s, 0, 10);
}
