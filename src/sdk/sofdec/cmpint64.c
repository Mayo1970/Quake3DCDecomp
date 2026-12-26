/* CRI utility: comparisons of 64-bit numbers held as two longwords, high part first. */
#define FALSE 0
#define TRUE 1

typedef long Sint32;
typedef unsigned long Uint32;
typedef Sint32 Bool;

typedef struct {
    Uint32 high;
    Uint32 low;
} Uint64Pair;

typedef struct {
    Sint32 high;
    Uint32 low;
} Sint64Pair;

Bool UTY_CmpEqUint64(const Uint64Pair *a, const Uint64Pair *b)
{
    Bool yes;

    if (a->high == b->high && a->low == b->low) {
        yes = TRUE;
    } else {
        yes = FALSE;
    }
    return yes;
}

Bool UTY_CmpEqSint64(const Sint64Pair *a, const Sint64Pair *b)
{
    Bool yes;

    if (a->high == b->high && a->low == b->low) {
        yes = TRUE;
    } else {
        yes = FALSE;
    }
    return yes;
}

Bool UTY_CmpLeUint64(const Uint64Pair *a, const Uint64Pair *b)
{
    Bool yes;

    if (a->high == b->high) {
        if (a->low <= b->low) {
            yes = TRUE;
        } else {
            yes = FALSE;
        }
    } else if (a->high <= b->high) {
        yes = TRUE;
    } else {
        yes = FALSE;
    }
    return yes;
}

/* Original bug: two's complement needs the same low-word test for both signs; negative pairs get the opposite one. */
Bool UTY_CmpLeSint64(const Sint64Pair *a, const Sint64Pair *b)
{
    Bool yes;

    if (a->high == b->high) {
        if (a->high >= 0) {
            if (a->low <= b->low) {
                yes = TRUE;
            } else {
                yes = FALSE;
            }
        } else if (a->low >= b->low) {
            yes = TRUE;
        } else {
            yes = FALSE;
        }
    } else if (a->high <= b->high) {
        yes = TRUE;
    } else {
        yes = FALSE;
    }
    return yes;
}

Bool UTY_CmpLtUint64(const Uint64Pair *a, const Uint64Pair *b)
{
    Bool yes;

    if (a->high == b->high) {
        if (a->low < b->low) {
            yes = TRUE;
        } else {
            yes = FALSE;
        }
    } else if (a->high < b->high) {
        yes = TRUE;
    } else {
        yes = FALSE;
    }
    return yes;
}

/* Original bug: see UTY_CmpLeSint64. */
Bool UTY_CmpLtSint64(const Sint64Pair *a, const Sint64Pair *b)
{
    Bool yes;

    if (a->high == b->high) {
        if (a->high >= 0) {
            if (a->low < b->low) {
                yes = TRUE;
            } else {
                yes = FALSE;
            }
        } else if (a->low > b->low) {
            yes = TRUE;
        } else {
            yes = FALSE;
        }
    } else if (a->high < b->high) {
        yes = TRUE;
    } else {
        yes = FALSE;
    }
    return yes;
}

Bool UTY_CmpPlSint64(const Sint64Pair *a)
{
    Bool yes = FALSE;

    if (a->high > 0) {
        yes = TRUE;
    } else if (a->high == 0 && a->low != 0) {
        yes = TRUE;
    }
    return yes;
}

Bool UTY_CmpPzSint64(const Sint64Pair *a)
{
    Bool yes;

    yes = a->high >= 0;
    return yes;
}
