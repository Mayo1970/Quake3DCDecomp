/* CRI utility: true when count_a / scale_a <= count_b / scale_b, by 64-bit cross products. */
typedef long Sint32;
typedef unsigned long Uint32;

typedef struct {
    Sint32 high;
    Uint32 low;
} Sint64Pair;

void UTY_Dmuls(Sint32 a, Sint32 b, Sint64Pair *product);
Sint32 UTY_CmpLeSint64(Sint64Pair *a, Sint64Pair *b);

Sint32 UTY_CmpTime(Sint32 count_a, Sint32 scale_a, Sint32 count_b, Sint32 scale_b)
{
    Sint64Pair left;
    Sint64Pair right;
    Sint32 result;

    UTY_Dmuls(count_a, scale_b, &left);
    UTY_Dmuls(count_b, scale_a, &right);
    result = UTY_CmpLeSint64(&left, &right);
    return result;
}
