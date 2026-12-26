unsigned long ngRandom(unsigned long *seed)
{
    if (*seed == 0) {
        *seed = 1;
    }
    return *seed = *seed * 16807 % 0x7fffffff;
}
