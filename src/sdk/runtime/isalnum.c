/* Hitachi SH C runtime (sh4nlfzn) isalnum. */
extern const unsigned char _ctype[];

int isalnum(int c)
{
    return _ctype[(unsigned char)c] & 7;
}
