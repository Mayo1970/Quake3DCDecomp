/* Kamui2 (0xa8448): passes the packed color to 0x8c0ca260. SHC passes the struct on the stack. */
typedef struct {
    unsigned long packed;
} KMPACKEDARGB;

int fn_8c0ca260(unsigned long n);

int fn_8c0b8448(KMPACKEDARGB color)
{
    fn_8c0ca260(color.packed);
    return 0;
}
