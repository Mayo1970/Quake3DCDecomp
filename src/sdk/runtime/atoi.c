/* Hitachi SH C runtime (sh4nlfzn) atoi. */

long strtol(const char *s, char **end, int base);

int atoi(const char *s)
{
    return strtol(s, 0, 10);
}
