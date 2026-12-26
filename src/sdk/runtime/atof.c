/* Hitachi SH C runtime (sh4nlfzn) atof. fn_8c0c72e8 is strtod. */

double fn_8c0c72e8(const char *s, char **end);

double atof(const char *s)
{
    return fn_8c0c72e8(s, 0);
}
