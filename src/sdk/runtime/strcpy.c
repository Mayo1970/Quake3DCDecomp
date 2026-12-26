/* Hitachi SH C runtime (sh4nlfzn) strcpy: the built-in calls _slow_strcpy. */
char *_builtin_strcpy(char *s1, const char *s2);

char *strcpy(char *s1, const char *s2)
{
    return _builtin_strcpy(s1, s2);
}
