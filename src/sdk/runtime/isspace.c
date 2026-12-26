/* Hitachi SH C runtime (sh4nlfzn) isspace. */
extern const unsigned char _ctype[];

int isspace(int c)
{
    return _ctype[(unsigned char)c] & 0x40;
}
