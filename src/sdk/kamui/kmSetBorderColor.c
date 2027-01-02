/* Kamui2 (0xa8448): passes the packed color to 0x8c0ca260. SHC passes the struct on the stack. */
typedef struct {
    unsigned long packed;
} KMPACKEDARGB;

int kmySetBorderColor(unsigned long n);

int kmSetBorderColor(KMPACKEDARGB color)
{
    kmySetBorderColor(color.packed);
    return 0;
}
