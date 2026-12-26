/* C library functions that SHC expands in line and GCC calls. */
char *strcpy(char *to, const char *from)
{
    char *start = to;

    while ((*to++ = *from++)) {
    }
    return start;
}

int strcmp(const char *a, const char *b)
{
    while (*a && *a == *b) {
        a++;
        b++;
    }
    return *(const unsigned char *)a - *(const unsigned char *)b;
}
