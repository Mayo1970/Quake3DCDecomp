typedef unsigned long size_t;
int fn_8c0e1ab4(void);
void srand(unsigned int seed);
void *calloc(size_t nmemb, size_t size);
void *malloc(size_t size);
void free(void *ptr);
void *realloc(void *ptr, size_t size);
int atoi(const char *nptr);
long strtol(const char *nptr, char **endptr, int base);
extern unsigned long _rnext;
int fn_8c0e1ab4(void)
{
    _rnext = (_rnext * 1103515245) + 12345;
    return (_rnext >> 16) & 32767;
}
